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
// The firmware's armsrc/sniff_live.c, bwm_forward.c and bwm_frame.c with the wireless module simulated: its
// UART at 1.5 Mbaud, 12 kB of buffer, a radio with a speed that stalls now and then, its acknowledgements.
// test_live.py puts the sources in at SOURCE and compiles it
//
//   live_air                                                 random sniffs, prints the bad ones
//   live_air <trace> <out> <seconds> <kB/s> <stall ms>       a trace again and again at its own pace. <out> is what the
//                                                            client gets. The radio stalls that long every 3 s
//-----------------------------------------------------------------------------
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "pm3_cmd.h"
#define WITH_BWM_FORWARD
static void tick(void);
#define WDT_HIT() tick()         // the clock goes on in SniffLiveStop()

#define TM 384000       // about what a PM5 has
static uint8_t big[TM];
static uint32_t tl;
static bool tracing;
static bool g_reply_via_usb = false, g_reply_via_fpc = true;
static uint8_t *BigBuf_get_addr(void) { return big; }
static uint32_t BigBuf_get_traceLen(void) { return tl; }
static uint32_t BigBuf_max_traceLen(void) { return TM; }
static void set_tracelen(uint32_t v) { tl = v; }
static void clear_trace(void) { tl = 0; }
static void set_tracing(bool b) { tracing = b; }
static int async_usb_write_start(void) { return PM3_EIO; }
static int async_usb_write_stop(void) { return PM3_SUCCESS; }
static void async_usb_write_discard(void) {}
static void async_usb_write_pushByte(uint8_t b) { assert(0); }
static bool async_usb_write_requestWrite(void) { return false; }

static uint64_t now_us;
static uint32_t GetTickCount(void) { return now_us / 1000; }
static uint32_t GetTickCountDelta(uint32_t t) { return GetTickCount() - t; }

////////////////////////////////////////////////////////////////////////////////
// The module
////////////////////////////////////////////////////////////////////////////////
#define BAUD        1500000
#define ESP_BUFFER  12288
typedef struct { uint64_t at; uint32_t len; uint32_t pos; } frame_t;
static frame_t queue[4096];
static uint32_t q_in, q_out;            // frames in its buffer
static uint32_t held;                   // bytes in it
static uint8_t *wire;                   // what the client gets
static uint32_t wn;
static uint8_t *store;                  // payloads that wait
static uint32_t sn;
static uint64_t radio_free, uart_done;
static const uint8_t *uart_data;
static uint32_t uart_len;
static uint32_t rate;                   // bytes a second
static uint32_t stall_ms, stall_every;
static uint64_t next_stall;
static bool ack_late;                   // module firmware that acknowledges after the radio
static int drop, lose_ack;              // one of so many
static bool gone;                       // the module does not answer
static uint32_t dropped;
static uint8_t rx[1 << 16];
static uint64_t rx_at[1 << 16];
static uint16_t rx_in, rx_out;
static bool live_runs;                  // nothing may wait
static bool tagged;
uint16_t bwm_crc16(const uint8_t *data, size_t len, uint16_t crc);

static void answer(uint64_t at, bool ok) {
    const uint16_t cmd = tagged ? 5001 : 5000;
    uint8_t f[16] = {0xD2, 0xD3, 8091 & 0xFF, 8091 >> 8, 6, 0, cmd & 0xFF, cmd >> 8};
    uint32_t n = 12;
    if (ok) {
        memcpy(f, (uint8_t[]) {0x2D, 0x3D, cmd & 0xFF, cmd >> 8, 0, 0}, 6);
        n = 6;
    }
    const uint16_t crc = bwm_crc16(f, n, 0xFFFF);
    f[n++] = crc & 0xFF;
    f[n++] = crc >> 8;
    for (uint32_t i = 0; i < n; i++) {
        rx_at[rx_in] = at + i * 10000000ULL / BAUD;
        rx[rx_in++] = f[i];
    }
}

static void module(void) {
    if (uart_len && now_us >= uart_done) {
        // the frame has to be as the module wants it
        if (uart_data[0] != 0x55) {
            const uint32_t len = uart_data[4] | uart_data[5] << 8;
            assert(uart_data[0] == 0x7C && uart_data[1] == 0xC7);
            assert((uart_data[2] | uart_data[3] << 8) == (tagged ? 5001 : 5000));
            assert(len + 8 == uart_len);
            assert(bwm_crc16(uart_data, uart_len - 2, 0xFFFF) == (uart_data[uart_len - 2] | uart_data[uart_len - 1] << 8));
            assert(tagged == false || uart_data[6] == 1);
            held += uart_len;
            assert(gone || held <= ESP_BUFFER);
            memcpy(store + sn, uart_data + 6 + tagged, len - tagged);
            queue[q_in++ % 4096] = (frame_t) {uart_done, len - tagged, sn};
            sn += len - tagged;
        }
        uart_len = 0;
    }
    while (gone == false && q_out != q_in && now_us >= radio_free) {
        const frame_t *f = &queue[q_out++ % 4096];
        uint64_t t = MAX(radio_free, f->at);
        if (stall_ms && t >= next_stall) {
            t += stall_ms * 1000ULL;
            next_stall = t + stall_every * 1000ULL;
        }
        held -= f->len + 8 + tagged;
        const uint64_t taken = t;
        radio_free = t + f->len * 1000000ULL / rate;
        const bool ok = drop == 0 || rand() % drop;
        if (ok) {
            memcpy(wire + wn, store + f->pos, f->len);
            wn += f->len;
        } else {
            dropped++;
        }
        if (lose_ack == 0 || rand() % lose_ack) {
            answer((ack_late || ok == false) ? radio_free : taken, ok);
        }
    }
}

static void tick(void) {
    module();
    now_us += 5;
}

static uint16_t bwm_uart_rx_available(void) {
    uint16_t n = 0;
    while ((uint16_t)(rx_out + n) != rx_in && rx_at[(uint16_t)(rx_out + n)] <= now_us) {
        n++;
    }
    return n;
}
static uint32_t bwm_uart_read(uint8_t *d, size_t len) {
    uint32_t n = 0;
    while (n < len && rx_out != rx_in && rx_at[rx_out] <= now_us) {
        d[n++] = rx[rx_out++];
    }
    return n;
}
static uint64_t last_tx;
static bool waking;
static void bwm_uart_write_start(const uint8_t *d, uint16_t len) {
    assert(uart_len == 0);
    uart_data = d;
    uart_len = len;
    uart_done = now_us + len * 10000000ULL / BAUD;
    last_tx = now_us;
}
static bool bwm_uart_tx_ready(void) {
    static const uint8_t wake[4] = {0x55, 0x55, 0x55, 0x55};
    module();
    if (uart_len) {
        return false;
    }
    if (waking) {
        waking = now_us - last_tx < 10000;
        return waking == false;
    }
    if (now_us - last_tx > 1000000) {
        bwm_uart_write_start(wake, 4);
        waking = true;
        return false;
    }
    return true;
}
static void bwm_uart_tx_wait(void) { assert(live_runs == false); }
static int bwm_uart_write(const uint8_t *d, size_t len) { assert(live_runs == false); return 0; }
static uint32_t bwm_uart_get_baud(void) { return BAUD; }
static int bwm_esp_set_forward_tagged(bool on, uint8_t *applied) { return PM3_EFAILED; }

//SOURCE

static void signal_(sniff_signal_t *s) {
    memset(s, 0, sizeof(*s));
    s->waits = 100;
    s->level[0] = 20;
}

static const sniff_live_source_t source_ = {.signal = signal_};

static uint8_t *ref;                    // what did fit in the memory
static uint32_t rn, lost_true, most;

static void record(uint32_t t, uint16_t duration, bool response, const uint8_t *data, uint32_t len) {
    const uint32_t e = TRACELOG_HDR_LEN + len + (len - 1) / 8 + 1;
    if (tracing == false || tl >= TM || e >= TM - tl) {
        tracing = false;
        lost_true++;
        SniffLiveLost();
        return;
    }
    tracelog_hdr_t *h = (tracelog_hdr_t *)(big + tl);
    h->timestamp = t;
    h->duration = duration;
    h->data_len = len;
    h->isResponse = response;
    memcpy(h->frame, data, e - TRACELOG_HDR_LEN);
    memcpy(ref + rn, h, e);
    rn += e;
    tl += e;
}

static void start(void) {
    memset(&s_tag_state, 0, sizeof(s_tag_state));
    s_tag_state = tagged ? TAG_ON : TAG_REFUSED;
    s_reply_ep = tagged ? BWM_EP_WIFI : BWM_EP_ANY;
    fc_reset();
    s_frame_end = 0;
    s_p.state = S_IDLE;
    tl = rn = wn = sn = lost_true = most = held = q_in = q_out = dropped = uart_len = 0;
    rx_in = rx_out = 0;
    now_us = 5000000;
    radio_free = last_tx = 0;
    waking = false;
    next_stall = now_us + rand() % 3000000;
    tracing = true;
    live_runs = true;
    assert(SniffLiveStart(CMD_HF_ISO14443AB_LIVE, &source_));
}

static void pump_(uint32_t us) {
    module();
    SniffLivePump();
    now_us += us;
    most = MAX(most, tl - s_live.sent);
}

static void stop(void) {
    SniffLiveStop();
    for (int i = 0; i < 1000000 && (uart_len || q_in != q_out); i++) {
        module();
        now_us += 100;
    }
}

// Every record has to come, once and in order, but for the frames that the module dropped
static bool check(void) {
    uint32_t p = 0, r = 0, seq = 0, missing = 0, lost = 0;
    while (p < wn) {
        const PacketResponseNGPreamble *h = (const void *)(wire + p);
        const sniff_live_t *l = (const void *)(h + 1);
        const uint8_t *d = (const void *)(l + 1);
        if (h->magic != RESPONSENG_PREAMBLE_MAGIC || h->ng == false || h->cmd != CMD_HF_ISO14443AB_LIVE ||
                h->length != sizeof(*l) + l->len || h->length > PM3_FPC_MAX_DATA || wire[p + 10 + h->length] != 0x62) {
            return false;
        }
        missing += l->seq - seq;
        const bool gap = l->seq != seq;
        seq = l->seq + 1;
        lost = l->lost;
        if (l->len) {
            // after a gap: where it goes on
            while (gap && r + l->len <= rn && memcmp(ref + r, d, l->len)) {
                r++;
            }
            if (r + l->len > rn || memcmp(ref + r, d, l->len)) {
                return false;
            }
            r += l->len;
        }
        p += 10 + h->length + 2;
    }
    // the very last one can be dropped as well
    return (lost == lost_true || dropped) && missing <= dropped && missing + 1 >= dropped && (dropped || r == rn);
}

static int stress(void) {
    int bad = 0;
    for (int t = 0; t < 240; t++) {
        srand(t);
        tagged = t & 1;
        ack_late = t & 2;
        rate = (uint32_t[]) {5000, 20000, 80000, 140000}[t / 4 % 4];
        stall_ms = (uint32_t[]) {0, 300, 2500}[t / 16 % 3];
        stall_every = 3000;
        drop = t % 5 == 4 ? 30 : 0;
        lose_ack = t % 7 == 6 ? 40 : 0;
        const uint32_t gap = (uint32_t[]) {150, 1000, 20000, 600000}[t / 48 % 4];
        start();
        const uint32_t n = gap < 5000 ? 20000 : gap < 100000 ? 1000 : 60;
        uint64_t next = now_us;
        for (uint32_t i = 0; i < n;) {
            if (now_us >= next) {
                uint8_t d[300];
                for (int k = 0; k < 300; k++) {
                    d[k] = rand();
                }
                record(now_us, 1, rand() & 1, d, 1 + rand() % (rand() % 8 ? 20 : 256));
                next = now_us + rand() % (2 * gap);
                i++;
            }
            pump_(7);
        }
        stop();
        const bool ok = check();
        // a lost ack holds back room for a while, not more
        if (ok == false) {
            bad++;
            printf("t%d rate %u stall %u gap %u drop %d ack %d: got %u of %u, lost %u\n", t, rate, stall_ms, gap, drop, lose_ack, wn, rn, lost_true);
        }
    }
    // the module does not answer any more: the sniff has to go on and end
    gone = true;
    tagged = ack_late = drop = lose_ack = stall_ms = 0;
    start();
    for (uint32_t i = 0; i < 20000; i++) {
        record(i, 1, 0, big, 100);
        pump_(500);
    }
    const uint64_t t0 = now_us;
    SniffLiveStop();
    if (now_us - t0 > 15000000) {
        printf("module gone: %u s to end\n", (uint32_t)((now_us - t0) / 1000000));
        bad++;
    }
    printf("%d bad of 241\n", bad);
    return bad;
}

static int stream(char **v) {
    FILE *f = fopen(v[1], "rb");
    static uint8_t in[1 << 24];
    const uint32_t n = fread(in, 1, sizeof(in), f);
    fclose(f);
    rate = atoi(v[4]) * 1000;
    stall_ms = atoi(v[5]);
    stall_every = 3000;
    start();
    const uint64_t t0 = now_us, end = now_us + atoi(v[3]) * 1000000ULL;
    uint32_t p = 0, base = 0, last = 0, frames = 0;
    while (now_us < end) {
        const tracelog_hdr_t *h = (const void *)(in + p);
        const uint32_t t = base + h->timestamp + h->duration;       // it is stored at its end
        if ((now_us - t0) * 13.56 >= t) {
            record(base + h->timestamp, h->duration, h->isResponse, h->frame, h->data_len);
            frames++;
            last = t;
            p += TRACELOG_HDR_LEN + h->data_len + TRACELOG_PARITY_LEN(h);
            if (p >= n) {
                p = 0;
                base = last + 7000;
            }
        }
        pump_(5);
    }
    stop();
    f = fopen(v[2], "wb");
    fwrite(wire, 1, wn, f);
    fclose(f);
    printf("%u %u %u %u %d\n", frames, lost_true, most, (uint32_t)(rn / atoi(v[3])), check());
    return 0;
}

int main(int c, char **v) {
    wire = malloc(1 << 28);
    store = malloc(1 << 28);
    ref = malloc(1 << 28);
    return c > 5 ? stream(v) : stress();
}
