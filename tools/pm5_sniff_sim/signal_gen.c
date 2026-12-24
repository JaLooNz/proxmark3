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
// Signal generator: what the ADC of a Proxmark5 sees between a reader and a card.
//
//   signal_gen seed ppm card_level noise plan
//
//   ppm         clock of the reader against ours
//   card_level  load modulation, in ADC steps
//   noise       peak, in ADC steps
//   plan        sessions of three characters: type A, B or C (FeliCa), rate of the reader, of the
//               card. A00 is type A at 106 kbit/s, B21 type B, reader 424, card 212 kbit/s.
//               C has 1 and 2 only. A00B00C11 are three sessions
//
// Files, in the current directory:
//   adc.hex     a sample per carrier cycle, 10 bit, low for a strong field
//   expect.txt  the frames in it: type, R reader or C card, bytes
//   truth.txt   start and end of each, in samples
//   cmds.txt    when the ARM sets the bit rates, and the command
//
// From the environment:
//   G      ADC steps for the whole carrier (10000): size of the reader's modulation, 512 is full scale
//   Q, DT  Q of the antenna (12.6), detuning in kHz (0)
//   AC     time constant of the AC coupling in cycles (150)
//   APP    the card and we come closer: coupling at the start, 1 at the end (1)
//   APC    the reader changes its power between frames, by up to this part (0)
//   SPEC   1: timing and edges within the limits of ISO/IEC 14443 and EMV, else nominal
//   AMI, AHMI, BMI, MI   modulation index of the reader, 0 to 1: type A at 106 (1), type A above (0.25),
//          type B (0.05), FeliCa (0.2)
//   EM     noise of the card before its answer (EMD): 1 two bits, 2 two bytes, 3 random pieces, 4 one
//          long piece. EG its distance to the answer (1280)
//
// The random numbers are those of the C library: the same seed gives the same signal with glibc.
//-----------------------------------------------------------------------------
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int at_limits = 0;  // timing drawn from the ranges of ISO/IEC 14443 and EMV, else nominal
static double uniform(double a, double b) {
    return a + (b - a) * (rand() / (double)RAND_MAX);
}
#define PICK(nom, lo, hi) (at_limits ? uniform(lo, hi) : (nom))
static double pause_len, low_b = .9;
#define MIN(a, b) ((a) < (b) ? (a) : (b))
static double *field, *load;  // the reader's carrier, 1 without modulation, and the card's load modulation, a sample each
static double now = 0;        // in carrier cycles of the reader
#define MAX_SAMPLES 5200000   // 383 ms
static double ratio, mod;     // our clock to the reader's, depth of the load modulation
static void fill(double* b, double a, double z, double v) {
    for (int i = (int)ceil(a * ratio); i < z * ratio && i < MAX_SAMPLES; i++) {
        b[i] = v;
    }
}
static double env(const char* name, double def) {
    const char* e = getenv(name);
    return e ? atof(e) : def;
}
static uint16_t crc_a(const uint8_t* d, int n) {
    uint16_t c = 0x6363;
    while (n--) {
        uint8_t b = *d++ ^ (c & 0xff);
        b ^= b << 4;
        c = (c >> 8) ^ (b << 8) ^ (b << 3) ^ (b >> 4);
    }
    return c;
}
static uint16_t crc_b(const uint8_t* d, int n) {
    uint16_t c = 0xffff;
    while (n--) {
        uint8_t b = *d++ ^ (c & 0xff);
        b ^= b << 4;
        c = (c >> 8) ^ (b << 8) ^ (b << 3) ^ (b >> 4);
    }
    return ~c;
}
static FILE* expect;
static double frame_start, frame_end;
static FILE* truth;
static void note(const char* w, const uint8_t* d, int n) {
    if (!truth) {
        truth = fopen("truth.txt", "w");
    }
    fprintf(truth, "%c %.0f %.0f\n", w[2], frame_start * ratio, frame_end * ratio);
    fflush(truth);
    fprintf(expect, "%s", w);
    for (int i = 0; i < n; i++) {
        fprintf(expect, " %02X", d[i]);
    }
    fprintf(expect, "\n");
}
static double pause_end;
static int last_bit;
static double low_a = 0, low_a_fast = 0.6;   // left in the pauses of type A, 106 and above
static void pauses_a(const int* b, int n) {  // data bits, SOC/EOC added
    int prev = 0;
    double PW = at_limits ? pause_len : 36;
    frame_start = now;
    fill(field, now, now + PW, low_a);
    pause_end = now + PW;
    now += 128;
    last_bit = b[n - 1];
    for (int i = 0; i <= n; i++) {
        int v = i < n ? b[i] : 0;
        if (v) {
            fill(field, now + 64, now + 64 + PW, low_a);
            pause_end = now + 64 + PW;
        } else if (!prev) {
            fill(field, now, now + PW, low_a);
            pause_end = now + PW;
        }
        prev = v;
        now += 128;
    }
    now += 128;
}
static void reader_a(const uint8_t* d, int n, int crc, int bits, int log) {
    uint8_t f[300];
    memcpy(f, d, n);
    if (crc) {
        uint16_t c = crc_a(f, n);
        f[n++] = c;
        f[n++] = c >> 8;
    }
    int b[3000], k = 0;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = 0; j < (bits ? bits : 8); j++) {
            b[k] = f[i] >> j & 1;
            p ^= b[k++];
        }
        if (!bits) {
            b[k++] = p;
        }
    }
    pauses_a(b, k);
    frame_end = pause_end;
    if (log) {
        note("A R", f, n);
    }
}
static double phase;
static void subcarrier(double a, double z, int inv) {
    for (int i = (int)ceil(a * ratio); i < z * ratio && i < MAX_SAMPLES; i++) {
        double c = (i / ratio - phase) / 16;
        c -= floor(c);
        load[i] = ((c < .5) ^ inv) ? mod : 0;
    }
}
static int noise_kind = 0;
static double noise_gap = 1280;
// noise of the card before its answer, from t: 1 two data bits (the test pattern), 2 two bytes, 3 subcarrier in random pieces, 4
// one long piece. t moves to its end + EG
static void card_noise(int b) {
    if (!noise_kind) {
        return;
    }
    phase = now;
    if (noise_kind == 3) {
        for (int i = 0; i < 10; i++) {
            double l = 16 * (1 + rand() % 6);
            if (rand() & 1) {
                subcarrier(now, now + l, rand() & 1);
            }
            now += l;
        }
    } else if (noise_kind == 4) {
        subcarrier(now, now + 900, 0);
        now += 900;
    } else if (b) {
        subcarrier(now, now + (noise_kind == 1 ? 256 : 1280), 0);
        now += noise_kind == 1 ? 256 : 1280;
        if (noise_kind == 1) {
            subcarrier(now, now + 128, 1);
            now += 128;
            subcarrier(now, now + 128, 0);
            now += 128;
        } else {
            subcarrier(now, now + 1280, 1);
            now += 1280;
            subcarrier(now, now + 256, 0);
            now += 256;
            for (int k = 0; k < 20; k++) {
                int v = k % 10 == 0 ? 0 : k % 10 == 9 ? 1 : rand() & 1;
                subcarrier(now, now + 128, !v);
                now += 128;
            }
        }
    } else {
        subcarrier(now, now + 64, 0);
        now += 128;
        for (int k = 0; k < (noise_kind == 1 ? 2 : 18); k++) {
            int v = noise_kind == 1 ? k : rand() & 1;
            if (v) {
                subcarrier(now, now + 64, 0);
            } else {
                subcarrier(now + 64, now + 128, 0);
            }
            now += 128;
        }
    }
    now += noise_gap;
}
static void card_a(const uint8_t* d, int n, int crc) {
    uint8_t f[300];
    memcpy(f, d, n);
    if (crc) {
        uint16_t c = crc_a(f, n);
        f[n++] = c;
        f[n++] = c >> 8;
    }
    now = pause_end + 1172 + 64 * last_bit;
    if (noise_kind && crc) {
        double t0 = now;
        card_noise(0);
        now = t0 + 128 * ceil((now - t0) / 128);
    }
    phase = now;
    frame_start = now;
    subcarrier(now, now + 64, 0);
    now += 128;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = 0; j < 9; j++) {
            int v = j < 8 ? (f[i] >> j & 1) : p;
            p ^= v;
            if (v) {
                subcarrier(now, now + 64, 0);
            } else {
                subcarrier(now + 64, now + 128, 0);
            }
            now += 128;
        }
    }
    {
        int last = 0;
        for (int j = 0; j < 8; j++) {
            last ^= f[n - 1] >> j & 1;
        }
        frame_end = now - (last ? 0 : 64);
    }
    note("A C", f, n);
    now += 256;
}
static void reader_b(const uint8_t* d, int n, int log) {
    uint8_t f[300];
    memcpy(f, d, n);
    uint16_t c = crc_b(f, n);
    f[n++] = c;
    f[n++] = c >> 8;
    frame_start = now;
    {
        double l = PICK(1280, 1280, 1416), h = PICK(256, 248, 392);
        fill(field, now, now + l, low_b);
        now += l + h;
    }
    for (int i = 0; i < n; i++) {
        int w = 0x200 | f[i] << 1;
        for (int j = 0; j < 10; j++) {
            if (!(w >> j & 1)) {
                fill(field, now, now + 128, low_b);
            }
            now += 128;
        }
        now += at_limits ? uniform(0, 1) * uniform(0, 752) : (i & 1) ? 64 : 0;
    }
    {
        double l = PICK(1280, 1280, 1416);
        fill(field, now, now + l, low_b);
        now += l;
    }
    frame_end = now;
    if (log) {
        note("B R", f, n);
    }
}
static void card_b_at(const uint8_t* d, int n, double T, int tr) {
    uint8_t f[300];
    memcpy(f, d, n);
    uint16_t c = crc_b(f, n);
    f[n++] = c;
    f[n++] = c >> 8;
    if (noise_kind) {
        now += 300;
        card_noise(1);
    } else {
        now += PICK(1100, 1008, 3000);
    }
    phase = now;
    double x = PICK(tr, 1264, 3216);
    x = 16 * floor(x / 16);
    subcarrier(now, now + x, 0);
    now += x;
    frame_start = now;  // phase flips on subcarrier edges
    x = T == 128 ? PICK(10 * T, 1264, 1424) : PICK(10 * T, 10 * T, 11 * T);
    x = 16 * floor(x / 16 + .5);
    subcarrier(now, now + x, 1);
    now += x;
    x = T == 128 ? PICK(2 * T, 240, 400) : PICK(2 * T, 2 * T, 3 * T);
    x = 16 * floor(x / 16 + .5);
    subcarrier(now, now + x, 0);
    now += x;
    for (int i = 0; i < n; i++) {
        int w = 0x200 | f[i] << 1;
        for (int j = 0; j < 10; j++) {
            subcarrier(now, now + T, !(w >> j & 1));
            now += T;
        }
        if (at_limits) {
            double g = 16 * floor(uniform(0, 1) * uniform(0, 272) * T / 128 / 16 + .5);
            subcarrier(now, now + g, 0);
            now += g;
        }
    }
    frame_end = now;
    subcarrier(now, now + 10 * T, 1);
    now += 10 * T;
    if (at_limits) {
        double g = 16 * floor(uniform(0, 272) / 16);
        subcarrier(now, now + g, 0);
        now += g;
    }
    note("B C", f, n);
}
static void card_b(const uint8_t* d, int n) {
    card_b_at(d, n, 128, 1280);
}

#define BYTES(...) (uint8_t[]){__VA_ARGS__}, sizeof((uint8_t[]){__VA_ARGS__})
static double power_step[4000];
static int power_steps = 0;
// to the next command, the power of the reader may change in it
static void gap(void) {
    double g = 6000 + rand() % 3000;
    power_step[power_steps++] = now + 500 + rand() % (int)(g - 900);
    now += g;
}

static FILE* rate_file;
static void set_rates(int rate_reader, int rate_card) {  // the ARM's rate command, some time after the answer
    fprintf(rate_file, "%d %x\n", (int)((now + 420) * ratio), 0xA000 | rate_reader << 2 | rate_card);
}
static int PAUSE[4] = {36, 26, 17, 9};
static void reader_a_fast(const uint8_t* d, int n, int r) {  // type A reader, rate r
    uint8_t f[300];
    memcpy(f, d, n);
    uint16_t c = crc_a(f, n);
    f[n++] = c;
    f[n++] = c >> 8;
    double T = 128 >> r;
    int w = PAUSE[r];
    double lv = low_a_fast;
    int prev = 0;
    frame_start = now;
    fill(field, now, now + w, lv);
    pause_end = now + w;
    now += T;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = 0; j < 9; j++) {
            int v = j < 8 ? (f[i] >> j & 1) : p;
            p ^= v;
            if (v) {
                fill(field, now + T / 2, now + T / 2 + w, lv);
                pause_end = now + T / 2 + w;
            } else if (!prev) {
                fill(field, now, now + w, lv);
                pause_end = now + w;
            }
            prev = v;
            now += T;
        }
    }
    if (!prev) {
        fill(field, now, now + w, lv);
        pause_end = now + w;
    }
    now += 2 * T;
    frame_end = pause_end;
    note("A R", f, n);
}
static void card_a_fast(const uint8_t* d, int n, int r) {
    uint8_t f[300];
    memcpy(f, d, n);
    uint16_t c = crc_a(f, n);
    f[n++] = c;
    f[n++] = c >> 8;
    double T = 128 >> r;
    now = pause_end + 1172 + rand() % 300;
    if (noise_kind) {
        card_noise(0);
    }
    phase = now;
    frame_start = now;
    subcarrier(now, now + 512, 0);
    now += 512;
    subcarrier(now, now + T, 1);
    now += T;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = 0; j < 9; j++) {
            int v = j < 8 ? (f[i] >> j & 1) : p;
            p ^= v;
            if (j == 8 && i == n - 1) {
                v = 0;
            }
            subcarrier(now, now + T, !v);
            now += T;
        }
    }
    frame_end = now;
    note("A C", f, n);
    now += 200;
}
static void reader_b_fast(const uint8_t* d, int n, int r) {
    uint8_t f[300];
    memcpy(f, d, n);
    uint16_t c = crc_b(f, n);
    f[n++] = c;
    f[n++] = c >> 8;
    double T = 128 >> r;
    fill(field, now, now + 10 * T, low_b);
    now += 12 * T;
    for (int i = 0; i < n; i++) {
        int w = 0x200 | f[i] << 1;
        for (int j = 0; j < 10; j++) {
            if (!(w >> j & 1)) {
                fill(field, now, now + T, low_b);
            }
            now += T;
        }
        now += (i % 3 == 1) ? T : (i % 3 == 2) ? T * 1.5 : 0;
    }
    fill(field, now, now + 10 * T, low_b);
    now += 10 * T;
    note("B R", f, n);
}
static void card_b_fast(const uint8_t* d, int n, int r) {
    card_b_at(d, n, 128 >> r, 1280);
}
static uint8_t rnd_buf[300];
static uint8_t* random_bytes(int n) {
    for (int i = 0; i < n; i++) {
        rnd_buf[i] = rand();
    }
    return rnd_buf;
}
// REQA, RATS, PPS and four commands with their answers. r: rate of the reader, g: of the card,
// 0 is 106 kbit/s, 1 212, 2 424, 3 848
static void session_a(int r, int g) {
    reader_a(BYTES(0x26), 0, 7, 1);
    card_a(BYTES(0x04, 0x00), 0);
    gap();
    reader_a(BYTES(0xE0, 0x80), 1, 0, 1);
    card_a(BYTES(0x06, 0x75, 0x77, 0x81, 0x02, 0x80), 1);
    gap();
    reader_a(BYTES(0xD0, 0x11, (g << 2 | r)), 1, 0, 1);
    card_a(BYTES(0xD0), 1);
    set_rates(r, g);
    gap();
    for (int k = 0; k < 4; k++) {
        int a = k == 3 ? 60 : 4 + rand() % 12;
        if (r) {
            rnd_buf[0] = 2 + (k & 1);
            random_bytes(a);
            reader_a_fast(rnd_buf, a, r);
        } else {
            reader_a(random_bytes(a), a, 1, 0, 1);
        }
        a = k == 2 ? 100 : 3 + rand() % 14;
        if (g) {
            card_a_fast(random_bytes(a), a, g);
        } else {
            card_a(random_bytes(MIN(a, 40)), MIN(a, 40), 1);
        }
        gap();
    }
}
static uint16_t crc_felica(const uint8_t* d, int n) {
    uint16_t c = 0;
    while (n--) {
        c ^= *d++ << 8;
        for (int i = 0; i < 8; i++) {
            c = c & 0x8000 ? c << 1 ^ 0x1021 : c << 1;
        }
    }
    return c;
}
static void felica_frame(int card, const uint8_t* d, int n, int T,
                         int pol) {  // one frame: preamble, sync, d (with length byte), crc
    uint8_t f[300] = {0xB2, 0x4D};
    memcpy(f + 2, d, n);
    uint16_t c = crc_felica(d, n);
    f[n + 2] = c >> 8;
    f[n + 3] = c;
    n += 4;
    frame_start = now;
    double mi = env("MI", 0.2);
    double lo = (1 - mi) / (1 + mi);
    for (int i = -48; i < n * 8; i++) {
        int v = i < 0 ? 0 : f[i / 8] >> (7 - i % 8) & 1;
        v ^= pol;  // 1: first half high
        double a = v ? now + T / 2. : now, b = v ? now + T : now + T / 2.;
        if (card) {
            fill(load, a, b, mod);
        } else {
            fill(field, a, b, lo);
        }
        now += T;
    }
    frame_end = now;
    note(card ? "C C" : "C R", f, n);
}
// A polling and five commands, 1 is 212 kbit/s, 2 424
static void session_c(int r, int cr) {
    int T = r == 2 ? 32 : 64, T_card = cr == 2 ? 32 : 64;
    int pr = rand() & 1, pc = rand() & 1;
    uint8_t d[260];
    uint8_t pol[6] = {6, 0, 0xff, 0xff, 0, 0};
    felica_frame(0, pol, 6, T, pr);
    now += 32768 + 200;
    uint8_t a[18] = {18, 1, 1, 0x2e, 0x3c, 0x11, 0x22, 0x33, 0x44, 0x55, 1, 0x20, 0x22, 4, 0x27, 0x67, 0x4e, 0xff};
    felica_frame(1, a, 18, T_card, pc);
    now += 8000 + rand() % 4000;
    for (int k = 0; k < 5; k++) {
        int n = 12 + rand() % (k == 3 ? 200 : 30);
        for (int i = 0; i < n; i++) {
            d[i] = rand();
        }
        d[0] = n;
        d[1] = (rand() & 0x3e) | 2;
        memcpy(d + 2, a + 2, 8);
        felica_frame(0, d, n, T, pr);
        now += 6000 + rand() % 20000;
        n = 12 + rand() % (k == 2 ? 230 : 40);
        uint8_t c = d[1] + 1;
        for (int i = 0; i < n; i++) {
            d[i] = rand();
        }
        d[0] = n;
        d[1] = c;
        memcpy(d + 2, a + 2, 8);
        felica_frame(1, d, n, T_card, pc);
        now += 8000 + rand() % 4000;
    }
    gap();
}
// WUPB, ATTRIB and four commands
static void session_b(int r, int g) {
    reader_b(BYTES(0x05, 0, 8), 1);
    card_b(BYTES(0x50, 0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0, 0x77, 0x81, 0xC1));
    gap();
    reader_b(BYTES(0x1D, 0x11, 0x22, 0x33, 0x44, 0, (g << 6 | r << 4 | 8), 1, 5), 1);
    card_b(BYTES(0x05));
    set_rates(r, g);
    gap();
    for (int k = 0; k < 4; k++) {
        int a = k == 3 ? 60 : 4 + rand() % 12;
        if (r) {
            reader_b_fast(random_bytes(a), a, r);
        } else {
            reader_b(random_bytes(MIN(a, 40)), MIN(a, 40), 1);
        }
        a = k == 2 ? 120 : 3 + rand() % 14;
        if (g) {
            card_b_fast(random_bytes(a), a, g);
        } else {
            card_b(random_bytes(MIN(a, 40)), MIN(a, 40));
        }
        gap();
    }
}
int main(int c, char** v) {
    if (c != 6) {
        fprintf(stderr, "usage: %s seed ppm card_level noise plan\n", v[0]);
        return 1;
    }
    noise_kind = env("EM", 0);
    noise_gap = env("EG", 1280);
    if (getenv("AMI")) {
        double m = atof(getenv("AMI"));
        low_a = (1 - m) / (1 + m);
    }
    if (getenv("AHMI")) {
        double m = atof(getenv("AHMI"));
        low_a_fast = (1 - m) / (1 + m);
    }
    srand(atoi(v[1]));
    at_limits = env("SPEC", 0);
    if (at_limits) {
        pause_len = uniform(28, 40.5);
        low_b = 1 - 2 * uniform(.08, .14);
    }
    if (getenv("BMI")) {
        double m = atof(getenv("BMI"));
        low_b = (1 - m) / (1 + m);
    }
    double edge = at_limits ? uniform(0, 16) : 0;
    ratio = 1 + atof(v[2]) * 1e-6;
    double gain = env("G", 10000);
    mod = atof(v[3]) * 4 / gain;
    double noise = atof(v[4]);
    const char* pl = v[5];
    field = malloc(MAX_SAMPLES * 8);
    load = calloc(MAX_SAMPLES, 8);
    for (int i = 0; i < MAX_SAMPLES; i++) {
        field[i] = 1;
    }
    expect = fopen("expect.txt", "w");
    rate_file = fopen("cmds.txt", "w");
    now = 20000 + rand() % 997;
    // plan: A21 = type A, reader 424, card 212
    for (; *pl; pl += 3) {
        if (*pl == 'A') {
            session_a(pl[1] - '0', pl[2] - '0');
        } else if (*pl == 'C') {
            session_c(pl[1] - '0', pl[2] - '0');
        } else {
            session_b(pl[1] - '0', pl[2] - '0');
        }
    }
    reader_a(BYTES(0x26), 0, 7, 1);
    card_a(BYTES(0x04, 0x00), 0);
    gap();
    fprintf(rate_file, "99999999 0\n");
    fclose(rate_file);
    fclose(expect);
    int M = (int)(now * ratio) + 3000;
    if (M > MAX_SAMPLES) {
        fprintf(stderr, "too long\n");
        return 1;
    }
    double Q = env("Q", 12.6), detune = env("DT", 0) /* kHz off tune */, AC = env("AC", 150);
    double tau = Q / M_PI, dw = 2 * M_PI * detune / 13560.;  // in carrier cycles
    double zr = 1, zi = 0, l = 1;
    double cr = 1 / tau, k = sqrt(cr * cr + dw * dw) / cr;  // |steady state| = 1/k, normalised
    if (edge > 1) {
        int L = edge;
        double a = L;
        double* q = malloc(MAX_SAMPLES * 8);
        for (int i = 0; i < MAX_SAMPLES; i++) {
            a += field[i] - (i >= L ? field[i - L] : 1);
            q[i] = a / L;
        }
        memcpy(field, q, MAX_SAMPLES * 8);
        free(q);
    }
    FILE* o = fopen("adc.hex", "w");
    double approach = env("APP", 1), power = env("APC", 0);
    int si = 0;
    double pw = 1, pt = 1;  // approach, power control
    // settle
    zr = 1 / (1 + (dw / cr) * (dw / cr));
    zi = (dw / cr) * zr;
    zr *= approach;
    zi *= approach;
    l = sqrt(zr * zr + zi * zi) * k;
    for (int i = 0; i < M; i++) {
        while (si < power_steps && i >= power_step[si] * ratio) {
            si++;
            pt = 1 - power * (rand() / (double)RAND_MAX);
        }
        pw += (pt - pw) / 40;  // the driver settles in 3 us
        double A = (approach + (1 - approach) * i / (double)M) * pw;
        double r = A * field[i] * (1 - load[i] * (approach < 1 ? A : 1));
        for (int u = 0; u < 4; u++) {
            double dr = (cr * (r - zr) - dw * zi) / 4, di = (-cr * zi + dw * zr) / 4;
            zr += dr;
            zi += di;
        }
        double x = sqrt(zr * zr + zi * zi) * k;
        l += (x - l) / AC;
        double nn = 4 * noise * ((rand() / (double)RAND_MAX + rand() / (double)RAND_MAX) - 1);
        double a = 512 + gain * (x - l) + nn;
        int q = a < 0 ? 0 : a > 1023 ? 1023 : (int)a;
        fprintf(o, "%03x\n", 1023 - q);
    }
    fclose(o);
    printf("%d\n", M);
    return 0;
}
