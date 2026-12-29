//-----------------------------------------------------------------------------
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
// The firmware's armsrc/sniff_live.c with a USB host that can be slow, stall, or not read at all.
// test_live.py puts the source in at SOURCE and compiles it
//
//   live_host                                     400 random sniffs, prints the bad ones
//   live_host <trace> <wire> <repeat> <stall>     what goes over USB for a trace, sent `repeat` times. The
//                                                 host reads nothing during the first `stall` of them
//-----------------------------------------------------------------------------
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PACKED __attribute__((packed))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define WDT_HIT()
#define PM3_CMD_DATA_SIZE 4064
#define PM3_FPC_MAX_DATA 2048
#define PM3_SUCCESS 0
#define PM3_REASON_UNKNOWN -1
#define RESPONSENG_PREAMBLE_MAGIC 0x62334d50
#define RESPONSENG_POSTAMBLE_MAGIC 0x3362
//TYPES
#define TRACELOG_HDR_LEN sizeof(tracelog_hdr_t)
#define TRACELOG_PARITY_LEN(x) (((x)->data_len - 1) / 8 + 1)

static bool g_reply_via_usb = true, g_reply_via_fpc = false;
#define TM 60000
static uint8_t big[TM];
static uint32_t tl;
static bool tracing = true;
static uint32_t now_us;
static uint8_t* BigBuf_get_addr(void) {
    return big;
}
static uint32_t BigBuf_get_traceLen(void) {
    return tl;
}
static uint32_t BigBuf_max_traceLen(void) {
    return TM;
}
static void set_tracelen(uint32_t v) {
    tl = v;
}
static void clear_trace(void) {
    tl = 0;
}
static void set_tracing(bool b) {
    tracing = b;
}
static uint32_t GetTickCount(void) {
    return now_us / 1000;
}
static uint32_t GetTickCountDelta(uint32_t t) {
    return GetTickCount() - t;
}
static uint8_t ub[64];
static int un;
static uint32_t busy_until;
static int speed;
static uint8_t* wire;
static uint32_t wn;
static int last = 64;
static int async_usb_write_start(void) {
    return 0;
}
static void async_usb_write_discard(void) {
    un = 0;
}
static int async_usb_write_stop(void) {
    return 0;
}
static void async_usb_write_pushByte(uint8_t b) {
    assert(un < 64);
    ub[un++] = b;
}
static bool async_usb_write_requestWrite(void) {
    if (speed < 0) {
        now_us++;
        return false;
    }
    if (now_us < busy_until) {
        now_us++;
        return false;
    }
    memcpy(wire + wn, ub, un);
    wn += un;
    last = un;
    busy_until = now_us + speed + (rand() % 50 == 0 ? rand() % 3000 : 0);
    un = 0;
    return true;
}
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
// one USB packet of 64 bytes at a time and only when the endpoint is free. When all of it is out and the
// memory is half full the trace starts over at its beginning. If the host is too slow the memory gets
// full: then frames are lost and counted, the sniff itself goes on.
//-----------------------------------------------------------------------------

#include <string.h>

//SOURCE
static uint32_t tw, tp;
static uint8_t tl_a;
static void signal_(sniff_signal_t *s) {
    s->waits = tw;
    s->pinned = tp;
    s->level[0] = tl_a;
    s->level[1] = 0;
}
// what goes behind the records: here the frames so far, a number each
static uint32_t more_n, more_first;
// and the measurements of a card, stream() only
static sniff_card_t card;
static uint32_t more_pending_(void) {
    return more_n + card.answers;
}
static uint32_t more_take_(uint8_t *to, uint32_t max) {
    if (card.answers) {
        const uint32_t len = more_n ? 2 + 6 * more_n : 0;
        card.magic = SNIFF_CARD_MAGIC;
        memcpy(to + len, &card, sizeof(card));
        card.answers = 0;
        return (more_n ? more_take_(to, max) : 0) + sizeof(card);
    }
    const uint32_t n = MIN(more_n, (max - 2) / 6);
    to[0] = 0x46;
    to[1] = n;
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t v = more_first++;
        memcpy(to + 2 + 6 * i, &v, 4);
        // the field: on, 5200 mV
        to[2 + 6 * i + 4] = 0x08;
        to[2 + 6 * i + 5] = 0x82;
    }
    more_n -= n;
    return 2 + 6 * n;
}
static const sniff_live_source_t source_ = {signal_, more_pending_, more_take_};
static uint8_t* ref;
static uint32_t rn;
static uint32_t lost_true;
static bool logf_(int n) {
    uint32_t e = TRACELOG_HDR_LEN + n + (n - 1) / 8 + 1;
    if (!tracing) {
        return false;
    }
    if (tl >= TM || e >= TM - tl) {
        tracing = false;
        return false;
    }
    tracelog_hdr_t* h = (tracelog_hdr_t*)(big + tl);
    h->timestamp = now_us;
    h->duration = n;
    h->data_len = n;
    h->isResponse = rand() & 1;
    for (int i = 0; i < n + (n - 1) / 8 + 1; i++) {
        h->frame[i] = rand();
    }
    memcpy(ref + rn, h, e);
    rn += e;
    tl += e;
    return true;
}
static int stress(void) {
    int bad = 0;
    for (int t = 0; t < 400; t++) {
        srand(t);
        tl = 0;
        tracing = true;
        now_us = 0;
        busy_until = 0;
        un = 0;
        wn = rn = 0;
        lost_true = 0;
        more_n = more_first = 0;
        uint32_t more_all = 0, more_got = 0;
        speed = (int[]){20, 60, 400, 3000, -1}[t % 5];
        int rate = (int[]){100, 700, 5000, 30000}[(t / 5) % 4];
        wire = malloc(1 << 25);
        ref = malloc(1 << 25);
        if (!SniffLiveStart(0x1425, &source_)) {
            return 1;
        }
        uint32_t next = 0;
        int fr = 0, N = (rate < 1000) ? 6000 : 400;
        while (fr < N) {
            if (now_us >= next) {
                int n = 1 + rand() % (rand() % 8 ? 20 : 270);
                if (!logf_(n)) {
                    lost_true++;
                    SniffLiveLost();
                }
                fr++;
                if (t % 3 && rand() % 4 == 0 && more_n < 32) {
                    more_n++;
                    more_all++;
                }
                next = now_us + rand() % (2 * rate);
            } else {
                SniffLivePump();
                now_us += 3;
            }
        }
        // a host that takes nothing is gone, one that is slow is not
        while (speed < 0 && now_us < 13000000) {
            SniffLivePump();
            now_us += 100;
        }
        const bool gone_ok = SniffLiveHostGone() == (speed < 0);
        SniffLiveStop();
        uint32_t p = 0, q = 0, seq = 0, lost = 0;
        uint8_t* got = malloc(1 << 25);
        int np = 0;
        while (p + 20 <= wn) {
            PacketResponseNGPreamble* h = (void*)(wire + p);
            assert(h->magic == RESPONSENG_PREAMBLE_MAGIC && h->ng && h->cmd == 0x1425);
            sniff_live_t* l = (void*)(h + 1);
            if (p + 10 + h->length + 2 > wn) {
                break;
            }
            assert(l->seq == seq);
            seq++;
            lost = l->lost;
            const uint32_t behind = h->length - sizeof(*l) - l->len;
            const uint8_t *m = (const uint8_t *)(l + 1) + l->len;
            if (behind > 1) {
                assert(m[0] == 0x46 && behind - (2 + 6 * m[1]) <= 1);
                for (int i = 0; i < m[1]; i++, more_got++) {
                    assert(!memcmp(m + 2 + 6 * i, &more_got, 4));
                }
            }
            assert(h->length <= 4064);
            uint32_t tot = 10 + h->length + 2;
            assert(tot % 64);
            memcpy(got + q, l + 1, l->len);
            q += l->len;
            assert(wire[p + tot - 2] == 0x62 && wire[p + tot - 1] == 0x33);
            p += tot;
            np++;
        }
        bool ok = gone_ok && (speed < 0 || (p == wn && q == rn && !memcmp(got, ref, q) && lost == lost_true && more_got == more_all));
        if (!ok) {
            bad++;
            printf("t%d speed%d rate%d q%u rn%u lost %u/%u p%u wn%u\n", t, speed, rate, q, rn, lost, lost_true, p, wn);
        }

        free(wire);
        free(ref);
        free(got);
    }
    printf("%d bad of 400\n", bad);
    return bad;
}
static uint32_t c_more;
static sniff_card_t c_card;
static int stream(char** v) {
    speed = 20;
    wire = malloc(1 << 26);
    ref = malloc(1 << 26);
    FILE* f = fopen(v[1], "rb");
    static uint8_t in[1 << 24];
    int n = fread(in, 1, sizeof in, f);
    int rep = atoi(v[3]), stall = atoi(v[4]);
    // the signal: times a card could answer, of them pinned, level
    tw = atoi(v[5]);
    tp = atoi(v[6]);
    tl_a = atoi(v[7]);
    more_n = c_more;
    card = c_card;
    SniffLiveStart(0x1425, &source_);
    for (int r = 0; r < rep; r++) {
        for (int p = 0; p < n;) {
            tracelog_hdr_t* h = (void*)(in + p);
            uint32_t e = TRACELOG_HDR_LEN + h->data_len + (h->data_len - 1) / 8 + 1;
            if (!tracing || e >= TM - tl) {
                lost_true++;
                tracing = false;
                SniffLiveLost();
            } else {
                memcpy(big + tl, h, e);
                tl += e;
            }
            p += e;
            if (r >= stall) {
                for (int k = 0; k < 200; k++) {
                    SniffLivePump();
                    now_us += 10;
                }
            }
        }
    }
    SniffLiveStop();
    f = fopen(v[2], "wb");
    fwrite(wire, 1, wn, f);
    fclose(f);
    printf("%u\n", lost_true);
    return 0;
}
int main(int c, char** v) {
    c_more = c > 8 ? atoi(v[8]) : 0;
    if (c > 13) {
        c_card = (sniff_card_t) {.answers = atoi(v[9]), .on = atoi(v[10]), .off = atoi(v[11]), .clock = atoi(v[12]), .clock_bits = atoi(v[13])};
    }
    return c > 7 ? stream(v) : stress();
}
