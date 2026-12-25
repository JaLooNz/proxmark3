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
// Host test of faultcard.c: readers that refuse each fault or go on, and noise.
//   test_faultcard [dir]    writes the sessions to dir as traces of the device
//-----------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crc16.h"
#include "../../armsrc/faultcard.h"

#define FC_PER_MS 13560

static faultcard_t card;
static bool type_b, careless, extended;
static uint8_t fsdi;
static FILE *trace;
static uint64_t now;
static uint8_t ans[FAULTCARD_TX_MAX];
static int failed = 0;

#define CHECK(cond, ...) do { if (!(cond)) { failed++; printf("FAIL %s:%d ", __func__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static void log_frame(const uint8_t *d, uint16_t n, bool response, bool shortf) {
    uint32_t dur = shortf ? 1000 : (type_b ? (n * 10 + 22) : (n * 9 + 1)) * 128;
    if (trace) {
        uint32_t t = now;
        uint16_t du = MIN(dur, 0xFFFF);
        uint16_t l = n | (response ? 0x8000 : 0);
        fwrite(&t, 4, 1, trace);
        fwrite(&du, 2, 1, trace);
        fwrite(&l, 2, 1, trace);
        fwrite(d, 1, n, trace);
        for (int i = 0; i < n; i += 8) {
            uint8_t p = 0;
            for (int j = i; j < i + 8 && j < n; j++) {
                p |= (__builtin_popcount(d[j]) & 1) ? 0 : (0x80 >> (j - i));
            }
            fputc(p, trace);
        }
    }
    now += dur;
}

// sends a frame, returns the length of the answer. wait: ms the reader waits for it, 0 for ever
static uint16_t xfer(const uint8_t *d, uint16_t n, bool crc, uint32_t wait) {
    uint8_t f[300];
    memcpy(f, d, n);
    bool shortf = n == 1 && crc == false;
    if (crc) {
        compute_crc(type_b ? CRC_14443_B : CRC_14443_A, f, n, f + n, f + n + 1);
        n += 2;
    }
    now += 7000;
    log_frame(f, n, false, shortf);
    faultcard_receive(&card, f, n, shortf ? 7 : 0);
    uint16_t len = card.tx_len;
    memcpy(ans, card.tx, len);
    if (card.tx_fixed != FC_FIX_NONE) {
        len = faultcard_fixed(card.tx_fixed, ans);
    }
    if (len == 0 || (wait && card.tx_delay_ms > wait)) {
        now += wait * FC_PER_MS;
        return 0;
    }
    now += card.tx_delay_ms ? card.tx_delay_ms * FC_PER_MS : 1300;
    log_frame(ans, len, true, false);
    return len;
}
#define X(crc, wait, ...) xfer((const uint8_t[]){__VA_ARGS__}, sizeof((const uint8_t[]){__VA_ARGS__}), crc, wait)

static bool good_crc(uint16_t n) {
    return n >= 3 && check_crc(type_b ? CRC_14443_B : CRC_14443_A, ans, n);
}

static uint16_t fsd_of(uint8_t i) {
    static const uint16_t t[] = {16, 24, 32, 40, 48, 64, 96, 128, 256};
    return t[i];
}

static void field_off(void) {
    faultcard_field_lost(&card);
    now += 20 * FC_PER_MS;
}

// a session, as far as the reader takes it. A sound one leaves at the first fault, but asks again for a wrong block
static void session(void) {
    uint16_t n;
    now += 10 * FC_PER_MS;
    if (type_b) {
        n = X(true, 5, 0x05, 0x00, 0x08);
        if (careless == false && n != 14) {
            field_off();
            return;
        }
        n = X(true, 5, 0x1D, 0x04, 0x49, 0x03, 0x51, 0x00, fsdi, 0x01, 0x00);
        CHECK(n == 3, "ATTRIB %u", n);
    } else {
        n = X(false, 5, 0x52);
        CHECK(n == 2, "ATQA %u", n);
        uint8_t levels = (ans[0] >> 6) + 1;
        for (uint8_t l = 0;; l++) {
            n = X(false, 5, 0x93 + 2 * l, 0x20);
            if (careless == false && (n != 5 || (ans[0] ^ ans[1] ^ ans[2] ^ ans[3]) != ans[4])) {
                field_off();
                return;
            }
            if (n == 0) {
                field_off();
                return;
            }
            uint8_t sel[7] = {0x93 + 2 * l, 0x70, ans[0], ans[1], ans[2], ans[3], ans[4]};
            n = xfer(sel, 7, true, 5);
            if (careless == false && (n != 3 || (l + 1 == levels && (ans[0] & 0x04)))) {
                field_off();
                return;
            }
            if ((ans[0] & 0x04) == 0) {
                break;
            }
        }
        n = X(true, 5, 0xE0, fsdi << 4);
        CHECK(good_crc(n), "ATS %u", n);
        if (careless == false && (ans[0] != n - 2 || n > fsd_of(fsdi))) {
            field_off();
            return;
        }
    }
    uint8_t bn = 0;
    for (int cmd = 0; cmd < 3; cmd++) {
        uint8_t apdu[8] = {0x02 | bn, 0x00, 0xB0, 0x00, cmd, 0x00, 0x00, 0x00};
        n = xfer(apdu, extended ? 8 : 6, true, careless ? 0 : 45);
        uint32_t got = 0;
        int tries = 0;
        for (;;) {
            bool good = good_crc(n) && n <= fsd_of(fsdi) && (ans[0] & 0xEE) == 0x02 && (ans[0] & 1) == bn;
            if (good && careless == false && got + n - 3 > (extended ? 65538u : 258u)) {
                field_off();
                return;
            }
            if (good && (ans[0] & 0x10)) {
                got += n - 3;
                bn ^= 1;
                n = X(true, 45, 0xA2 | bn);
                continue;
            }
            if (good || (careless && (n == 0 || (ans[0] & 0xF7) != 0xF2))) {
                break;
            }
            if (careless) {
                // grants it
                uint8_t w[2] = {ans[0], ans[1]};
                n = xfer(w, 2, true, 0);
                continue;
            }
            if (++tries > 2) {
                field_off();
                return;
            }
            n = X(true, 45, 0xB2 | bn);
        }
        bn ^= 1;
    }
    X(true, 5, 0xC2);
    field_off();
}

static void start(bool b, uint32_t faults, uint16_t after) {
    type_b = b;
    hf14_faultsim_t p = {.faults = faults, .late_ms = 40, .after = after};
    CHECK(faultcard_init(&card, b, &p), "init");
}

static bool is_a(int f) {
    return f < FAULT_ATQB_SHORT || f > FAULT_ATQB_LONG;
}
static bool is_b(int f) {
    return f >= FAULT_ATQB_SHORT;
}

static void test_faults(void) {
    for (int b = 0; b < 2; b++) {
        for (careless = 0;; careless = 1) {
            for (fsdi = 0; fsdi <= 8; fsdi++) {
                for (int f = 0; f < FAULT_COUNT; f++) {
                    if (b ? !is_b(f) : !is_a(f)) {
                        continue;
                    }
                    extended = f == FAULT_CHAIN_LONG;
                    start(b, 1u << f, f % 3);
                    for (int i = 0; i < 4; i++) {
                        session();
                    }
                    faultcard_end(&card);
                    const char *who = careless ? "careless" : "sound";
                    // a reader that waits for ever never gives a mute card up by itself
                    CHECK(card.result.fault[f].sent == 4, "%c %s fsdi %u fault %d: sent %u", b ? 'B' : 'A', who, fsdi, f, card.result.fault[f].sent);
                    // the last command of a session: DESELECT follows, that is no use of the answer
                    uint16_t want = (careless && (f < FAULT_OVERLONG || f % 3 < 2)) || f == FAULT_ATS_RESERVED ? 4 : 0;
                    if (careless && (f == FAULT_WTX_0 || f == FAULT_WTX_63)) {
                        want = 4;
                    }
                    CHECK(card.result.fault[f].used == want, "%c %s fsdi %u fault %d: used %u refused %u other %u", b ? 'B' : 'A', who, fsdi, f,
                          card.result.fault[f].used, card.result.fault[f].refused, card.result.fault[f].other);
                    CHECK(card.result.pending == FAULT_COUNT, "pending %u", card.result.pending);
                }
            }
            if (careless) {
                break;
            }
        }
    }
    careless = extended = false;
}

static void test_turns(void) {
    fsdi = 8;
    for (int b = 0; b < 2; b++) {
        start(b, 0xFFFFFFFF, 0);
        for (int i = 0; i < 60; i++) {
            session();
        }
        for (int f = 0; f < FAULT_COUNT; f++) {
            uint16_t n = card.result.fault[f].sent;
            CHECK((n >= 2) == (b ? is_b(f) : is_a(f)), "%d fault %d sent %u", b, f, n);
        }
    }
    // a reader that never says RATS: the card goes to the next fault by itself
    start(false, (1u << FAULT_CRC) | (1u << FAULT_UID_BCC), 0);
    for (int i = 0; i < 40; i++) {
        X(false, 5, 0x52);
        X(false, 5, 0x93, 0x20);
        X(true, 5, 0x93, 0x70, ans[0], ans[1], ans[2], ans[3], ans[4]);
        field_off();
    }
    CHECK(card.result.fault[FAULT_UID_BCC].sent > 3, "stuck");

    hf14_faultsim_t none = {.faults = 1u << FAULT_ATQB_LONG};
    CHECK(faultcard_init(&card, false, &none) == false, "type B fault taken for type A");
}

// whatever comes, the answers stay in their buffer (the sanitizers tell)
static void test_noise(void) {
    for (int run = 0; run < 400; run++) {
        start(run & 1, (rand() & 7) ? 1u << (rand() % FAULT_COUNT) | 1u << FAULT_OVERLONG : 0xFFFFFFFF, rand() % 3);
        fsdi = rand() % 9;
        for (int i = 0; i < 300; i++) {
            uint8_t d[FAULTCARD_RX_MAX];
            uint16_t n = (rand() & 3) ? 1 + rand() % 12 : 1 + rand() % FAULTCARD_RX_MAX;
            static const uint8_t first[] = {0x26, 0x52, 0x93, 0x95, 0x97, 0xE0, 0x05, 0x1D, 0x02, 0x03, 0x0A, 0x12, 0xA2, 0xA3, 0xB2, 0xB3, 0xC2, 0xF2, 0xD0, 0x50};
            for (int j = 0; j < n; j++) {
                d[j] = rand();
            }
            d[0] = (rand() & 7) ? first[rand() % sizeof(first)] : d[0];
            if (n > 2 && (rand() & 3)) {
                compute_crc(type_b ? CRC_14443_B : CRC_14443_A, d, n - 2, d + n - 2, d + n - 1);
            }
            if (rand() % 40 == 0) {
                session();
            }
            // exactly sized, a read past the frame shows
            uint8_t *x = malloc(n);
            memcpy(x, d, n);
            faultcard_receive(&card, x, n, n == 1 ? 7 : 0);
            free(x);
            CHECK(card.tx_len <= FAULTCARD_TX_MAX && card.tx_fixed <= FC_FIX_NONE, "len %u", card.tx_len);
        }
    }
}

// every fault twice. Without the longest chain, it is 70 kB
static void write_traces(const char *dir) {
    for (int b = 0; b < 2; b++) {
        for (int bad = 0; bad < 2; bad++) {
            char name[500];
            snprintf(name, sizeof(name), "%s/faultcard_%c_%s.trace", dir, b ? 'b' : 'a', bad ? "careless" : "sound");
            trace = fopen(name, "wb");
            if (trace == NULL) {
                perror(name);
                exit(2);
            }
            now = 0;
            careless = bad;
            fsdi = 8;
            start(b, ~(1u << FAULT_CHAIN_LONG), 0);
            for (int i = 0; i < 2 * (b ? FAULT_COUNT - FAULT_ATQB_SHORT - 1 : FAULT_COUNT - 3); i++) {
                session();
            }
            fclose(trace);
        }
    }
    trace = NULL;
}

int main(int argc, char **argv) {
    if (argc > 1) {
        write_traces(argv[1]);
        return 0;
    }
    test_faults();
    test_turns();
    test_noise();
    printf("faultcard: %s\n", failed ? "FAILED" : "ok");
    return failed != 0;
}
