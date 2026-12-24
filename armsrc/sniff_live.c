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
// one USB packet of 64 bytes at a time and only when the endpoint is free. When nearly all of it is out
// and the memory is half full the trace starts over at its beginning. If the host is too slow the memory gets
// full: then frames are lost and counted, the sniff itself goes on.
//-----------------------------------------------------------------------------
#include "sniff_live.h"

#include <string.h>

#include "BigBuf.h"
#include "cmd.h"
#include "pm3_cmd.h"
#include "proxmark3_arm.h"
#include "ticks_apis.h"
#include "usb_cdc_apis.h"

#define USB_PACKET      64
#define DATA_MAX        (PM3_CMD_DATA_SIZE - sizeof(sniff_live_t) - 1)
#define ENOUGH          1024    // bytes that go at once, less of them
#define DELAY_MS        20      // after this time
#define MOVE_MAX        2048    // bytes not sent yet that move to the start of the memory, some microseconds
#define STUCK_MS        500     // at the end: the host takes nothing any more

typedef struct {
    PacketResponseNGPreamble pre;
    sniff_live_t live;
} PACKED live_head_t;

static struct {
    live_head_t head;
    uint16_t cmd;
    void (*signal)(sniff_signal_t *);
    const uint8_t *data;
    uint32_t data_end;      // of the packet: head, data, a byte if needed, postamble
    uint32_t end;
    uint32_t at;            // sent so far, end when there is no packet
    bool loaded;            // 64 bytes wait for the endpoint
    uint32_t sent;          // of the trace
    uint32_t seq;
    uint32_t lost;
    uint32_t last;          // time of the last packet
    bool restarted;         // the memory does not have all of the trace
} s_live;

// whole records from `sent` on, that fit in a packet
static uint32_t records(uint32_t pending) {
    const uint8_t *p = BigBuf_get_addr() + s_live.sent;
    uint32_t n = 0;
    while (n < pending) {
        const tracelog_hdr_t *hdr = (const tracelog_hdr_t *)(p + n);
        const uint32_t len = TRACELOG_HDR_LEN + hdr->data_len + TRACELOG_PARITY_LEN(hdr);
        if (n + len > DATA_MAX) {
            break;
        }
        n += len;
    }
    return n;
}

static void packet(uint32_t len) {
    live_head_t *h = &s_live.head;
    s_live.data = BigBuf_get_addr() + s_live.sent;
    s_live.data_end = sizeof(live_head_t) + len;
    // a transfer ends with a packet of less than 64 bytes
    const bool pad = ((s_live.data_end + sizeof(PacketResponseNGPostamble)) % USB_PACKET) == 0;
    s_live.end = s_live.data_end + pad + sizeof(PacketResponseNGPostamble);
    s_live.at = 0;

    h->pre.magic = RESPONSENG_PREAMBLE_MAGIC;
    h->pre.length = sizeof(sniff_live_t) + len + pad;
    h->pre.ng = true;
    h->pre.status = PM3_SUCCESS;
    h->pre.reason = PM3_REASON_UNKNOWN;
    h->pre.cmd = s_live.cmd;
    h->live.seq = s_live.seq++;
    h->live.lost = s_live.lost;
    h->live.len = len;
    s_live.signal(&h->live.signal);

    s_live.sent += len;
    s_live.last = GetTickCount();
}

static uint8_t byte_at(uint32_t i) {
    if (i < sizeof(live_head_t)) {
        return ((const uint8_t *)&s_live.head)[i];
    }
    if (i < s_live.data_end) {
        return s_live.data[i - sizeof(live_head_t)];
    }
    if (i + 2 == s_live.end) {
        return RESPONSENG_POSTAMBLE_MAGIC & 0xFF;
    }
    if (i + 1 == s_live.end) {
        return RESPONSENG_POSTAMBLE_MAGIC >> 8;
    }
    return 0;
}

// True if something happened
static bool pump(bool flush) {
    if (s_live.at < s_live.end) {
        if (s_live.loaded == false) {
            const uint32_t n = MIN(USB_PACKET, s_live.end - s_live.at);
            for (uint32_t i = 0; i < n; i++) {
                async_usb_write_pushByte(byte_at(s_live.at + i));
            }
            s_live.loaded = true;
        }
        if (async_usb_write_requestWrite() == false) {
            return false;
        }
        s_live.loaded = false;
        s_live.at = MIN(s_live.at + USB_PACKET, s_live.end);
        return true;
    }

    const uint32_t pending = BigBuf_get_traceLen() - s_live.sent;
    if (s_live.sent > BigBuf_max_traceLen() / 2 && pending <= MOVE_MAX) {
        memmove(BigBuf_get_addr(), BigBuf_get_addr() + s_live.sent, pending);
        set_tracelen(pending);
        s_live.sent = 0;
        s_live.restarted = true;
    }
    if (pending == 0) {
        return false;
    }
    if (flush == false && pending < ENOUGH && GetTickCountDelta(s_live.last) < DELAY_MS) {
        return false;
    }
    packet(records(pending));
    return true;
}

bool SniffLiveStart(uint16_t cmd, void (*signal)(sniff_signal_t *)) {
    memset(&s_live, 0, sizeof(s_live));
    if (g_reply_via_usb == false || g_reply_via_fpc || async_usb_write_start() != PM3_SUCCESS) {
        return false;
    }
    s_live.cmd = cmd;
    s_live.signal = signal;
    // an empty one tells the client that this firmware can do it
    packet(0);
    return true;
}

void SniffLivePump(void) {
    pump(false);
}

void SniffLiveLost(void) {
    s_live.lost++;
    // LogTrace() turned it off
    set_tracing(true);
}

void SniffLiveStop(void) {
    uint32_t start = GetTickCount();
    for (;;) {
        WDT_HIT();
        if (pump(true)) {
            start = GetTickCount();
            continue;
        }
        if (s_live.at == s_live.end && BigBuf_get_traceLen() == s_live.sent) {
            if (s_live.head.live.lost == s_live.lost) {
                break;
            }
            packet(0);      // for the count
        }
        if (GetTickCountDelta(start) > STUCK_MS) {
            async_usb_write_discard();
            break;
        }
    }
    async_usb_write_stop();
    // the client has all of it, half a trace would only mislead
    if (s_live.restarted) {
        clear_trace();
    }
}
