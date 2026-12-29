//-----------------------------------------------------------------------------
// Copyright (C) Jonathan Westhues, Nov 2006
// Copyright (C) Gerhard de Koning Gans - May 2008
// Copyright (C) Proxmark3 contributors. See AUTHORS.md for details.
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// See LICENSE.txt for the text of the license.
//-----------------------------------------------------------------------------
// Sends the trace of a running sniff to the host
//
// LogTrace() goes on as ever, the records are read from the trace memory and leave in response packets,
// 64 bytes at a time and only when they can go: USB takes them as a packet when the endpoint is free. For BLE and
// Wi-Fi they are put together to a frame, which goes to the module by DMA when it has room. When nearly all of it is out
// and the memory is half full, or when it gets full, what is left moves to its beginning. If the host is too slow the memory gets
// full: then frames are lost and counted, the sniff itself goes on.
//-----------------------------------------------------------------------------
#include "sniff_live.h"

#include <string.h>

#include "BigBuf.h"
#ifdef WITH_BWM_FORWARD
#include "bwm_forward.h"
#endif
#include "cmd.h"
#include "pm3_cmd.h"
#include "proxmark3_arm.h"
#include "ticks_apis.h"
#include "usb_cdc_apis.h"

#define CHUNK           64      // a USB packet
#define MORE_MAX        64      // bytes behind the records
#define DATA_MAX(size)  ((size) - sizeof(sniff_live_t) - MORE_MAX - 1)
#define ENOUGH          1024    // bytes that go at once, less of them
#define DELAY_MS        20      // after this time
#define DELAY_AIR_MS    100     // a frame costs more there
#define MOVE_MAX        2048    // bytes that move to the start of the memory at once, some microseconds
#define STUCK_MS        500     // at the end: the host takes nothing any more
#define GONE_MS         5000    // during the sniff: a client that runs takes a packet at once, even if its console is frozen
#define STUCK_AIR_MS    (BWM_FC_IDLE_RESET_MS + 3500)   // it goes on after lost acknowledgements, the module gives up after 3 s

typedef struct {
    PacketResponseNGPreamble pre;
    sniff_live_t live;
} PACKED live_head_t;

static struct {
    live_head_t head;
    uint16_t cmd;
    bool air;               // BLE or Wi-Fi, not USB
    sniff_live_source_t source;
    const uint8_t *data;
    uint32_t records_end;   // of the packet: head, records
    uint8_t more[MORE_MAX];
    uint32_t data_end;      // and this, a byte if needed, postamble
    uint32_t end;
    uint32_t at;            // sent so far, end when there is no packet
    bool loaded;            // USB: 64 bytes wait for the endpoint, air: the frame has begun
    uint32_t sent;          // of the trace
    bool moving;            // the rest goes to the start of the memory, piece by piece
    uint32_t moved;
    uint32_t seq;
    uint32_t lost;
    uint32_t last;          // time of the last packet
    uint32_t taken;         // USB: when the host last took something, or could
    bool restarted;         // the memory does not have all of the trace
} s_live;

// whole records from `sent` on, that fit in a packet
static uint32_t records(uint32_t pending) {
    const uint8_t *p = BigBuf_get_addr() + s_live.sent;
    const uint32_t max = s_live.air ? DATA_MAX(PM3_FPC_MAX_DATA) : DATA_MAX(PM3_CMD_DATA_SIZE);
    uint32_t n = 0;
    while (n < pending) {
        const tracelog_hdr_t *hdr = (const tracelog_hdr_t *)(p + n);
        const uint32_t len = TRACELOG_HDR_LEN + hdr->data_len + TRACELOG_PARITY_LEN(hdr);
        if (n + len > max) {
            break;
        }
        n += len;
    }
    return n;
}

static uint32_t more_pending(void) {
    return s_live.source.more_pending ? s_live.source.more_pending() : 0;
}

static void packet(uint32_t len) {
    live_head_t *h = &s_live.head;
    s_live.data = BigBuf_get_addr() + s_live.sent;
    s_live.records_end = sizeof(live_head_t) + len;
    // only behind the last of the records, or it would be ahead of its time
    const bool last = (s_live.sent + len == BigBuf_get_traceLen());
    s_live.data_end = s_live.records_end + ((last && more_pending()) ? s_live.source.more_take(s_live.more, MORE_MAX) : 0);
    // a USB transfer ends with a packet of less than 64 bytes
    const bool pad = (s_live.air == false) && ((s_live.data_end + sizeof(PacketResponseNGPostamble)) % CHUNK) == 0;
    s_live.end = s_live.data_end + pad + sizeof(PacketResponseNGPostamble);
    s_live.at = 0;

    h->pre.magic = RESPONSENG_PREAMBLE_MAGIC;
    h->pre.length = s_live.data_end - sizeof(PacketResponseNGPreamble) + pad;
    h->pre.ng = true;
    h->pre.status = PM3_SUCCESS;
    h->pre.reason = PM3_REASON_UNKNOWN;
    h->pre.cmd = s_live.cmd;
    h->live.seq = s_live.seq++;
    h->live.lost = s_live.lost;
    h->live.len = len;
    s_live.source.signal(&h->live.signal);

    s_live.sent += len;
    s_live.last = GetTickCount();
    s_live.taken = s_live.last;
}

static uint8_t byte_at(uint32_t i) {
    if (i < sizeof(live_head_t)) {
        return ((const uint8_t *)&s_live.head)[i];
    }
    if (i < s_live.records_end) {
        return s_live.data[i - sizeof(live_head_t)];
    }
    if (i < s_live.data_end) {
        return s_live.more[i - s_live.records_end];
    }
    if (i + 2 == s_live.end) {
        return RESPONSENG_POSTAMBLE_MAGIC & 0xFF;
    }
    if (i + 1 == s_live.end) {
        return RESPONSENG_POSTAMBLE_MAGIC >> 8;
    }
    return 0;
}

static bool send_usb(void) {
    const uint32_t n = MIN(CHUNK, s_live.end - s_live.at);
    if (s_live.loaded == false) {
        for (uint32_t i = 0; i < n; i++) {
            async_usb_write_pushByte(byte_at(s_live.at + i));
        }
        s_live.loaded = true;
    }
    if (async_usb_write_requestWrite() == false) {
        return false;
    }
    s_live.loaded = false;
    s_live.at += n;
    s_live.taken = GetTickCount();
    return true;
}

static bool send_air(void) {
#ifdef WITH_BWM_FORWARD
    if (s_live.loaded == false) {
        s_live.loaded = bwm_fwd_begin(s_live.end);
        return s_live.loaded;
    }
    uint8_t chunk[CHUNK];
    const uint32_t n = MIN(CHUNK, s_live.end - s_live.at);
    for (uint32_t i = 0; i < n; i++) {
        chunk[i] = byte_at(s_live.at + i);
    }
    bwm_fwd_add(chunk, n);
    s_live.at += n;
    s_live.loaded = s_live.at < s_live.end;
#endif
    return true;
}

// True if something happened
static bool pump(bool flush) {
    if (s_live.at < s_live.end) {
        return s_live.air ? send_air() : send_usb();
    }

    const uint32_t used = BigBuf_get_traceLen();
    const uint32_t pending = used - s_live.sent;
    if (s_live.moving) {
        // records that came meanwhile are at the end of it
        const uint32_t n = MIN(MOVE_MAX, pending - s_live.moved);
        memmove(BigBuf_get_addr() + s_live.moved, BigBuf_get_addr() + s_live.sent + s_live.moved, n);
        s_live.moved += n;
        if (s_live.moved == pending) {
            set_tracelen(pending);
            s_live.sent = 0;
            s_live.moving = false;
            s_live.restarted = true;
        }
        return true;
    }
    const uint32_t size = BigBuf_max_traceLen();
    if ((s_live.sent > size / 2 && pending <= MOVE_MAX) || (s_live.sent > size / 8 && used > size - size / 8)) {
        s_live.moving = true;
        s_live.moved = 0;
        return true;
    }
    if (pending == 0 && more_pending() == 0) {
        return false;
    }
    if (flush == false && pending < ENOUGH && GetTickCountDelta(s_live.last) < (s_live.air ? DELAY_AIR_MS : DELAY_MS)) {
        return false;
    }
    packet(records(pending));
    return true;
}

bool SniffLiveStart(uint16_t cmd, const sniff_live_source_t *source) {
    memset(&s_live, 0, sizeof(s_live));
#ifdef WITH_BWM_FORWARD
    s_live.air = g_reply_via_fpc;
#endif
    if (s_live.air == false && (g_reply_via_usb == false || g_reply_via_fpc || async_usb_write_start() != PM3_SUCCESS)) {
        return false;
    }
    s_live.cmd = cmd;
    s_live.source = *source;
    // an empty one tells the client that this firmware can do it
    packet(0);
    return true;
}

void SniffLivePump(void) {
    pump(false);
}

bool SniffLiveHostGone(void) {
    return s_live.air == false && s_live.at < s_live.end && GetTickCountDelta(s_live.taken) > GONE_MS;
}

void SniffLiveLost(void) {
    s_live.lost++;
    // LogTrace() turned it off
    set_tracing(true);
}

// At the end: ms without a sign of the host
static bool stuck(uint32_t start) {
#ifdef WITH_BWM_FORWARD
    if (s_live.air) {
        return GetTickCountDelta(start) > STUCK_AIR_MS;
    }
#endif
    return GetTickCountDelta(start) > STUCK_MS;
}

// USB takes a packet when the host reads. The module takes some whether or not it is alive, its answers count
static bool progress(bool pumped) {
#ifdef WITH_BWM_FORWARD
    if (s_live.air) {
        static uint32_t answers;
        bwm_fc_stats_t fc;
        bwm_fwd_fc_stats(&fc);
        const bool more = answers != fc.acks + fc.errors;
        answers = fc.acks + fc.errors;
        return more;
    }
#endif
    return pumped;
}

void SniffLiveStop(void) {
    uint32_t start = GetTickCount();
    bool last = s_live.air;     // the module can drop a frame, one more tells the client that it is missing
    for (;;) {
        WDT_HIT();
        const bool pumped = pump(true);
        if (progress(pumped)) {
            start = GetTickCount();
        }
        if (pumped) {
            continue;
        }
        if (s_live.at == s_live.end && BigBuf_get_traceLen() == s_live.sent && more_pending() == 0) {
            if (s_live.head.live.lost == s_live.lost && last == false) {
                break;
            }
            last = false;
            packet(0);      // for the count
        }
        if (stuck(start)) {
            if (s_live.air == false) {
                async_usb_write_discard();
            }
            break;
        }
    }
    if (s_live.air == false) {
        async_usb_write_stop();
    }
    // the client has all of it, half a trace would only mislead
    if (s_live.restarted) {
        clear_trace();
    }
}
