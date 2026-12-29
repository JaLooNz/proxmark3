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
//   card_level  load modulation, in steps of 8 bits, 4 of the ADC. Below 0 the card makes the field at our antenna stronger
//   noise       peak, in the same steps, the standard deviation is 0.4 of it
//   plan        sessions of three characters: type A, B or C (FeliCa), rate of the reader, of the
//               card. A00 is type A at 106 kbit/s, B21 type B, reader 424, card 212 kbit/s.
//               C has 1 and 2 only. A00B00C11 are three sessions
//
// Files, in the current directory:
//   adc.hex     a sample per carrier cycle, 10 bit, low for a strong field
//   expect.txt  the frames in it: type, R reader or C card, bytes
//   other.txt   frames in it of other protocols, a decoder may leave them out, the same format
//   truth.txt   start and end of each, in samples
//
// From the environment:
//   G      ADC steps for the whole carrier (10000): size of the reader's modulation, 512 is full scale
//   Q, DT  Q of the antenna (12.6), detuning in kHz (0)
//   AC     time constant of the AC coupling in cycles (150)
//   BIAS   ADC steps between frames from the middle to the side of a strong field (0)
//   APP    the card and we come closer: coupling at the start, 1 at the end (1)
//   APC    the reader changes its power between frames, by up to this part (0)
//   SPEC   1: timing and edges within the limits of ISO/IEC 14443 and EMV, else nominal
//   AMI, AHMI, BMI, MI   modulation index of the reader, 0 to 1: type A at 106 (1), type A above (0.25),
//          type B (0.05), FeliCa (0.2)
//   EM     noise of the card before its answer (EMD): 1 two bits, 2 two bytes, 3 random pieces, 4 one
//          long piece. EG its distance to the answer (1280)
//   FADE   time constant of the card's subcarrier in cycles, it does not start and stop at once (0)
//   WAVE   type A card at 106 kbit/s: 1 is the measured signal of a phone, more is stronger. card_level does not count then (0).
//          The limits of the ADC cut it off. SHAPE 0 is that signal, 1 and 2 are the phone closer by, at the limits already
//   SOON, LATE  ms, how late the card answers in the plans pay_a, pay_b and lengths (a quarter of LATE, 8)
//   REC    bytes, their records have a random length up to this (fixed lengths)
//   POLL, OFF, SILENT  ms, of the plan polling: from one polling command to the next (10.5), the field is off (7.5) once a
//          round, and nothing is sent with the field on (40)
//   ORDER  what it sends in a round: B and b REQB with one slot and with two, A WUPA, each with the VASUP of its type, a REQA,
//          C a FeliCa polling (BbBbBbAABbBbBbAA). ROUNDS how many (1)
//   ROUNDS, QUIET  how many rounds in the plan rounds (10), ms from one to the next (88)
//   RISE   ms, time constant of the field that comes back (0, at once)
//   TIME   ms, room for the signal (383)
//   NORATE 1: the card does not answer when higher rates are asked for, both stay at 106 kbit/s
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
#define MS 13560.
static int max_samples = 5200000;  // 383 ms
static double ratio, mod;     // our clock to the reader's, depth of the load modulation
static void fill(double* b, double a, double z, double v) {
    for (int i = (int)ceil(a * ratio); i < z * ratio && i < max_samples; i++) {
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
static int keep_times = 0;     // the reader waits as long as EMV asks for, in the named scenarios
static double last_end = 0;    // of the frame before
static int last_card = 0;      // it was of the card
static void reader_waits(int poll) {
    double t = last_end + (poll ? 71000 : last_card ? 7300 : 0);  // 69156 before a poll, 6780 after an answer
    if (keep_times && last_end > 0 && now < t) {
        now = t;
    }
}
static int unheard = 0;        // a frame that does not get through to its end, nobody has to decode it
static void note(const char* w, const uint8_t* d, int n) {
    last_end = frame_end;
    last_card = w[2] == 'C';
    if (unheard) {
        return;
    }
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
    reader_waits(bits == 7);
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
static int superpose = 0;  // a second card's load modulation adds to the first (a collision)
static void subcarrier(double a, double z, int inv) {
    for (int i = (int)ceil(a * ratio); i < z * ratio && i < max_samples; i++) {
        double c = (i / ratio - phase) / 16;
        c -= floor(c);
        double v = ((c < .5) ^ inv) ? mod : 0;
        load[i] = (superpose && fabs(load[i]) > fabs(v)) ? load[i] : v;  // where either card loads, the field changes, up or down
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
// The answer of a phone at 106 kbit/s as the ADC had it, mean of 43 long answers at one reader. A sample every 2 cycles of a
// bit, in steps of 8 bits from the idle level, for the bit before and this one: 00, 01, 10, 11
// The second and third are of two transactions after it was moved. There it goes to both limits of the ADC
static const double WAVE[3][4][64] = {
    {
        {
            -12.2, -23.3, -30.9, -37.8, -40.1, -40.6, -40, -39, -37.6, -35.4, -33.2, -30.9, -29.2, -27.1, -25, -23,
            -21.7, -19.9, -18.3, -16.9, -15.8, -14.4, -13.1, -12.2, -11.4, -10.3, -9.3, -8.6, -8.1, -7.3, -6.4, -6.1,
            -5.2, 3.4, 26.3, 52.9, 65.9, 67.4, 53.5, 34.9, 20.3, 15.4, 27.9, 44.8, 53.8, 52.6, 37.5, 18.4,
            3.9, -0.2, 12.8, 30.5, 40, 39.8, 25.5, 7.3, -6.4, -10, 3.8, 22.3, 32.6, 32.7, 18.8, 1.2,
        },
        {
            -11.3, -15.1, -0.8, 17.2, 28.4, 28.8, 15, -1.9, -14.6, -18.2, -3.7, 14.6, 26, 26.5, 12.7, -3.9,
            -16.5, -19.9, -5.5, 13.1, 24.5, 25.2, 11.3, -5.1, -17.6, -21, -6.5, 12.4, 23.8, 24.6, 10.7, -5.7,
            -18.6, -29.9, -37.5, -43.5, -45.1, -45.5, -45.1, -43.5, -41.4, -39.2, -37.2, -34.5, -32.1, -29.9, -28.1, -25.8,
            -23.9, -22.2, -20.8, -19, -17.5, -16.2, -15.2, -13.9, -12.6, -11.6, -11, -10.1, -9.1, -8.3, -8, -7.2,
        },
        {
            -6.1, -5.5, -5.3, -4.7, -4.2, -3.7, -3.6, -3.3, -2.7, -2.4, -2.4, -2.1, -1.7, -1.4, -1.5, -1.2,
            -0.9, -0.7, -0.8, -0.6, -0.3, -0.2, -0.4, -0.3, 0.1, 0.2, 0.1, 0.1, 0.4, 0.5, 0.3, 0.4,
            1.1, 9, 31.5, 56.9, 70.3, 71.6, 56.7, 38.8, 24.4, 18.4, 30.6, 46.8, 56.3, 55, 38.9, 20.5,
            6.5, 1.3, 14.3, 31.3, 41.6, 41.1, 25.9, 8.5, -4.7, -9.1, 4.6, 22.5, 33.4, 33.4, 18.7, 2,
        },
        {
            -5.8, 3.9, 25.3, 50.1, 65.1, 65.8, 52.3, 36.5, 20.5, 15.3, 26.9, 43, 53.3, 51, 36.4, 20.1,
            4.2, -0.3, 12.1, 28.8, 39.7, 38.4, 24.4, 9, -6, -9.8, 3.1, 20.6, 32.2, 31.4, 17.7, 2.9,
            -12.2, -24.8, -32.2, -37.5, -40.3, -41.3, -41, -39.4, -38, -35.9, -34.2, -31.3, -29.6, -27.6, -25.8, -23.5,
            -22, -20.5, -19.2, -17.2, -16.1, -14.9, -14.1, -12.5, -11.7, -10.8, -10.2, -8.9, -8.4, -7.8, -7.3, -6.2,
        },
    },
    {
        {
            -86.4, -103.8, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110,
            -110, -110, -110, -108, -103, -100.4, -91.4, -84.2, -77.9, -75.6, -68.7, -63.2, -58.4, -56.7, -51.4, -47.4,
            -35.4, -10.9, 83, 137.2, 145, 145, 145, 145, 132.2, 103.3, 70.3, 120.6, 144.3, 145, 142.8, 64.1,
            -20.7, -37.5, 28.6, 115.6, 143.3, 145, 121.4, 18.2, -70.7, -82.7, -19, 96.1, 140.1, 144.4, 105.1, -12.1,
        },
        {
            -77.6, -92.6, -19.4, 77.8, 131.5, 141.1, 77.3, -18.4, -84.9, -100.1, -31.3, 67.4, 127.4, 138.7, 69.1, -27.6,
            -90, -103.7, -37.7, 61.4, 124.9, 136.6, 64.1, -32.9, -92.1, -106, -41.9, 57.4, 123.4, 135.1, 61.3, -35.7,
            -93.3, -109.6, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110,
            -110, -110, -110, -110, -109.1, -107, -100.1, -93.2, -86.5, -82.6, -75.6, -70, -64.9, -62.1, -56.7, -52.5,
        },
        {
            -46.5, -44.5, -40.6, -37.4, -34.8, -33.3, -30.4, -28, -26, -24.9, -22.7, -20.8, -19.3, -18.5, -16.8, -15.3,
            -14.3, -13.6, -12.4, -11.2, -10.4, -9.9, -9, -8.1, -7.5, -7.1, -6.5, -5.7, -5.3, -5.1, -4.5, -3.9,
            5, 39.3, 106.5, 140.5, 145, 145, 145, 145, 142.3, 108.5, 115.1, 121.6, 144.5, 145, 145, 127.5,
            20.1, 3.7, 34.4, 105, 142.3, 145, 115.6, 32.1, -56.7, -66.9, 4.4, 93.7, 137.6, 144, 93.8, 1.5,
        },
        {
            -37.5, 13, 83.5, 130.4, 145, 145, 145, 145, 129.3, 74.4, 97.4, 106.9, 143.7, 145, 141.3, 80.5,
            -8.3, -22.4, 41.6, 102.9, 141.7, 145, 109.4, 38.5, -60.5, -69.1, -3.7, 80.3, 134.4, 143.4, 89.6, 11,
            -76.5, -105.1, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110,
            -110, -110, -109.9, -108.7, -103.7, -98.3, -91.9, -85.7, -78.9, -73.9, -69.1, -64.4, -59.3, -55.4, -51.9, -48.3,
        },
    },
    {
        {
            -106.1, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110,
            -110, -110, -109.6, -107.1, -99.6, -92.4, -87, -82.1, -75, -69.5, -65.3, -61.7, -56.3, -52.1, -49, -46,
            -19, 74.2, 135.4, 145, 145, 145, 145, 145, 100.4, 43.2, 109, 142.1, 145, 145, 130.6, 50.4,
            -52.7, 2.5, 98.5, 139.8, 145, 141.8, 83.9, -13.7, -96.5, -46.4, 57.9, 127.9, 145, 131.8, 53.6, -45.9,
        },
        {
            -100.9, -78.2, 12.6, 115.9, 144.5, 127.9, 54.4, -55.4, -104.6, -87.8, -3.8, 106.4, 143.4, 122.5, 43.2, -64.8,
            -107.2, -92, -12.1, 100.6, 142.6, 118.8, 36, -70.5, -108.1, -94.6, -17.8, 96.7, 142, 116.5, 31.9, -73.2,
            -108.4, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110,
            -110, -110, -110, -109.9, -108.4, -103.2, -97.5, -91.2, -84.2, -78.1, -73.3, -68.5, -63.2, -58.7, -55, -51.4,
        },
        {
            -45.2, -42.1, -39.3, -36.8, -33.8, -31.6, -29.4, -27.5, -25.3, -23.6, -21.9, -20.5, -18.8, -17.6, -16.2, -15.2,
            -13.9, -13, -11.9, -11.2, -10.2, -9.6, -8.6, -8.2, -7.3, -6.9, -6.1, -5.8, -5.1, -4.9, -4.2, -3.9,
            11.9, 84.3, 135.7, 145, 145, 145, 145, 145, 133.5, 80.2, 107.9, 143.5, 145, 145, 144.9, 121.3,
            -6.2, -26.1, 72.1, 140.3, 145, 143.4, 104.3, 0.8, -83, -54.3, 41.8, 129.8, 145, 136.9, 76.2, -35.7,
        },
        {
            -32.4, 38, 124.6, 145, 145, 145, 145, 145, 121.6, 49.3, 94.5, 139.3, 145, 145, 136.6, 54.4,
            -45.2, -21.7, 80.8, 136.6, 145, 143.8, 96.2, -6.8, -87.9, -71.3, 37.1, 125.3, 145, 140, 69.2, -39.6,
            -102.3, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110, -110,
            -110, -110, -109.8, -107.7, -102.1, -94.7, -88.8, -82.6, -76.9, -71, -66.7, -61.9, -57.7, -53.1, -50.1, -46.3,
        },
    },
};
static double* direct;        // it goes to the ADC as it is, up is a weaker field
static double wave = 0;       // how strong, 1 as measured
static int wave_shape = 0;
static void wave_bit(double t, int before, int v, double len) {
    const double* w = WAVE[wave_shape][before << 1 | v];
    for (int i = (int)ceil(t * ratio); i < (t + len) * ratio && i < max_samples; i++) {
        double x = (i / ratio - t) / 2;
        int k = MIN((int)x, 62);
        direct[i] = 4 * wave * (w[k] + (w[k + 1] - w[k]) * MIN(x - k, 1));
    }
}
static double soon = 0, late = 0;  // ms, the card thinks for this long
static void take_time(void) {
    late = env("LATE", 8);
    soon = env("SOON", late / 4);
}
static double thinks(void) {
    return late > 0 ? uniform(soon, late) * 13560 : 0;
}
static void card_a(const uint8_t* d, int n, int crc) {
    uint8_t f[300];
    memcpy(f, d, n);
    if (crc) {
        uint16_t c = crc_a(f, n);
        f[n++] = c;
        f[n++] = c >> 8;
    }
    now = pause_end + 1172 + 64 * last_bit + 128 * floor(thinks() / 128);
    if (noise_kind && crc) {
        double t0 = now;
        card_noise(0);
        now = t0 + 128 * ceil((now - t0) / 128);
    }
    phase = now;
    frame_start = now;
    int before = 1;             // the bit before
    if (wave > 0) {
        wave_bit(now, 1, 1, 128);
    } else {
        subcarrier(now, now + 64, 0);
    }
    now += 128;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = 0; j < 9; j++) {
            int v = j < 8 ? (f[i] >> j & 1) : p;
            p ^= v;
            if (wave > 0) {
                wave_bit(now, before, v, 128);
                before = v;
            } else if (v) {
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
        if (wave > 0 && !before) {
            wave_bit(now, 0, 0, 64);    // the way back to the idle level
        }
    }
    note("A C", f, n);
    now += 256;
}
static void reader_b_raw(const uint8_t* f, int n) {  // without a CRC of its own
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
}
static void reader_b(const uint8_t* d, int n, int log) {
    reader_waits(n == 3 && d[0] == 0x05);
    uint8_t f[300];
    memcpy(f, d, n);
    uint16_t c = crc_b(f, n);
    f[n++] = c;
    f[n++] = c >> 8;
    reader_b_raw(f, n);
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
        now += PICK(1100, 1008, 3000) + thinks();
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
static int refuse = 0;  // the card does not answer to the PPS or the ATTRIB, 106 kbit/s goes on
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
    if (refuse) {
        r = g = 0;
    } else {
        card_a(BYTES(0xD0), 1);
    }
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
// a structured FeliCa transaction: Polling, Request Service, Read and Write Without Encryption, with
// the standard command/response codes, the card's IDm echoed back, and success status flags.
static void felica_txn(void) {
    const int T = 64;  // 212 kbit/s
    static const uint8_t idm[8] = {0x01, 0x2e, 0x3c, 0x11, 0x22, 0x33, 0x44, 0x55};
    uint8_t d[64];
    uint8_t pol[6] = {6, 0, 0xff, 0xff, 0, 0};
    felica_frame(0, pol, 6, T, 0);
    now += 2000;
    uint8_t a[18] = {18, 1, 0x01, 0x2e, 0x3c, 0x11, 0x22, 0x33, 0x44, 0x55, 1, 0x20, 0x22, 4, 0x27, 0x67, 0x4e, 0xff};
    felica_frame(1, a, 18, T, 0);  // Polling response: IDm + PMm
    now += 3000;
    // Request Service (0x02) / response (0x03): one node
    d[0] = 13; d[1] = 0x02; memcpy(d + 2, idm, 8); d[10] = 1; d[11] = 0x09; d[12] = 0x00;
    felica_frame(0, d, 13, T, 0); now += 2000;
    d[0] = 13; d[1] = 0x03; memcpy(d + 2, idm, 8); d[10] = 1; d[11] = 0xff; d[12] = 0xff;
    felica_frame(1, d, 13, T, 0); now += 3000;
    // Read Without Encryption (0x06) / response (0x07): one service, one block, success
    d[0] = 16; d[1] = 0x06; memcpy(d + 2, idm, 8); d[10] = 1; d[11] = 0x09; d[12] = 0x00; d[13] = 1; d[14] = 0x80; d[15] = 0x00;
    felica_frame(0, d, 16, T, 0); now += 2000;
    d[0] = 29; d[1] = 0x07; memcpy(d + 2, idm, 8); d[10] = 0x00; d[11] = 0x00; d[12] = 1;
    for (int i = 0; i < 16; i++) { d[13 + i] = i; }
    felica_frame(1, d, 29, T, 0); now += 3000;
    // Write Without Encryption (0x08) / response (0x09): success
    d[0] = 32; d[1] = 0x08; memcpy(d + 2, idm, 8); d[10] = 1; d[11] = 0x09; d[12] = 0x00; d[13] = 1; d[14] = 0x80; d[15] = 0x00;
    for (int i = 0; i < 16; i++) { d[16 + i] = 0xA0 + i; }
    felica_frame(0, d, 32, T, 0); now += 2000;
    d[0] = 12; d[1] = 0x09; memcpy(d + 2, idm, 8); d[10] = 0x00; d[11] = 0x00;
    felica_frame(1, d, 12, T, 0); now += 3000;
    // Request System Code (0x0c) / response (0x0d): one system code (0003)
    d[0] = 10; d[1] = 0x0c; memcpy(d + 2, idm, 8);
    felica_frame(0, d, 10, T, 0); now += 2000;
    d[0] = 13; d[1] = 0x0d; memcpy(d + 2, idm, 8); d[10] = 1; d[11] = 0x00; d[12] = 0x03;
    felica_frame(1, d, 13, T, 0);
    gap();
}
// WUPB, ATTRIB and four commands
static void session_b(int r, int g) {
    reader_b(BYTES(0x05, 0, 8), 1);
    card_b(BYTES(0x50, 0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0, 0x77, 0x81, 0xC1));
    gap();
    reader_b(BYTES(0x1D, 0x11, 0x22, 0x33, 0x44, 0, (g << 6 | r << 4 | 8), 1, 5), 1);
    if (refuse) {
        r = g = 0;
    } else {
        card_b(BYTES(0x05));
    }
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
// ---- full activation and part-4 scenarios ----------------------------------
// A plain A00/B00/C10 session never runs anticollision or a part-4 transaction, so a
// passive capture of it leaves the anticollision, activation, block protocol, EMV and
// field events unobserved. These scenarios drive those exchanges so the sniffer
// sees them. Frames carry a CRC where the standard asks for one and none where it does not
// (anticollision), matching reader_a/card_a's crc flag.
static int bn;  // part-4 block number, toggles each exchange
static uint8_t scratch[300];

// one cascade level: anticollision command and answer, then the full SELECT and its SAK
static void cascade_level(int sel, const uint8_t* cl5, int sak) {
    uint8_t ac[2] = {sel, 0x20};
    reader_a(ac, 2, 0, 0, 1);  // ANTICOLLISION command (no CRC)
    card_a((uint8_t*)cl5, 5, 0);  // UID + BCC (no CRC)
    uint8_t s[7] = {sel, 0x70, cl5[0], cl5[1], cl5[2], cl5[3], cl5[4]};
    reader_a(s, 7, 1, 0, 1);  // SELECT (CRC_A)
    uint8_t sk[1] = {sak};
    card_a(sk, 1, 1);  // SAK (CRC_A)
}

// type A activation to part 4: poll, anticollision over the UID length, RATS/ATS, PPS
static void activate_a(int uidlen, int iso4, int wup) {
    uint8_t poll[1] = {wup ? 0x52 : 0x26};
    reader_a(poll, 1, 0, 7, 1);  // REQA / WUPA short frame
    uint8_t atqa[2] = {uidlen == 4 ? 0x04 : uidlen == 7 ? 0x44 : 0x84, 0x00};
    card_a(atqa, 2, 0);  // ATQA (no CRC)
    static const uint8_t uid[10] = {0x04, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0xA8, 0x99};
    uint8_t cl[5];
    if (uidlen == 4) {
        cl[0] = uid[0]; cl[1] = uid[1]; cl[2] = uid[2]; cl[3] = uid[3];
        cl[4] = cl[0] ^ cl[1] ^ cl[2] ^ cl[3];
        cascade_level(0x93, cl, iso4 ? 0x20 : 0x00);
    } else if (uidlen == 7) {
        cl[0] = 0x88; cl[1] = uid[0]; cl[2] = uid[1]; cl[3] = uid[2];
        cl[4] = cl[0] ^ cl[1] ^ cl[2] ^ cl[3];
        cascade_level(0x93, cl, 0x04);  // cascade bit: more UID follows
        cl[0] = uid[3]; cl[1] = uid[4]; cl[2] = uid[5]; cl[3] = uid[6];
        cl[4] = cl[0] ^ cl[1] ^ cl[2] ^ cl[3];
        cascade_level(0x95, cl, iso4 ? 0x20 : 0x00);
    } else {
        cl[0] = 0x88; cl[1] = uid[0]; cl[2] = uid[1]; cl[3] = uid[2];
        cl[4] = cl[0] ^ cl[1] ^ cl[2] ^ cl[3];
        cascade_level(0x93, cl, 0x04);
        cl[0] = 0x88; cl[1] = uid[3]; cl[2] = uid[4]; cl[3] = uid[5];
        cl[4] = cl[0] ^ cl[1] ^ cl[2] ^ cl[3];
        cascade_level(0x95, cl, 0x04);
        cl[0] = uid[6]; cl[1] = uid[7]; cl[2] = uid[8]; cl[3] = uid[9];
        cl[4] = cl[0] ^ cl[1] ^ cl[2] ^ cl[3];
        cascade_level(0x97, cl, iso4 ? 0x20 : 0x00);
    }
    if (iso4) {
        gap();
        uint8_t rats[2] = {0xE0, 0x80};  // FSDI 8, CID 0
        reader_a(rats, 2, 1, 0, 1);
        uint8_t ats[4] = {0x04, 0x68, 0x41, 0x02};  // TL,T0(TB+TC,FSCI8),TB(FWI4,SFGI1),TC(CID)
        card_a(ats, 4, 1);
        now += 12000;  // start-up frame guard time after the ATS (exceeds SFGT for SFGI=1)
        gap();
        uint8_t pps[3] = {0xD0, 0x11, 0x00};  // PPS, PPS1 present, rates stay 106
        reader_a(pps, 3, 1, 0, 1);
        uint8_t ppsr[1] = {0xD0};
        card_a(ppsr, 1, 1);
    }
    bn = 0;
}

// no answer: the reader waits out FWI 4 and what EMV adds, 114688
static void no_answer(void) {
    now += 120000;
}

// one part-4 exchange: reader I-block command, card I-block answer, block number toggles
static void apdu_x(const uint8_t* c, int cn, const uint8_t* r, int rn) {
    scratch[0] = 0x02 | (bn & 1);
    memcpy(scratch + 1, c, cn);
    reader_a(scratch, cn + 1, 1, 0, 1);
    scratch[0] = 0x02 | (bn & 1);
    memcpy(scratch + 1, r, rn);
    card_a(scratch, rn + 1, 1);
    bn++;
    gap();
}

// as apdu_x, but the card asks for a waiting-time extension and the reader grants it
static void apdu_wtx(const uint8_t* c, int cn, const uint8_t* r, int rn) {
    scratch[0] = 0x02 | (bn & 1);
    memcpy(scratch + 1, c, cn);
    reader_a(scratch, cn + 1, 1, 0, 1);
    uint8_t w[2] = {0xF2, 0x01};  // S(WTX) request, WTXM = 1
    card_a(w, 2, 1);
    reader_a(w, 2, 1, 0, 1);  // S(WTX) grant, same multiplier
    scratch[0] = 0x02 | (bn & 1);
    memcpy(scratch + 1, r, rn);
    card_a(scratch, rn + 1, 1);
    bn++;
    gap();
}

static const uint8_t PPSE_C[] = {0x00, 0xA4, 0x04, 0x00, 0x0E, 0x32, 0x50, 0x41, 0x59, 0x2E, 0x53, 0x59, 0x53, 0x2E, 0x44, 0x44, 0x46, 0x30, 0x31, 0x00};
static const uint8_t PPSE_R[] = {0x6F, 0x04, 0x84, 0x02, 0x50, 0x50, 0x90, 0x00};
static const uint8_t AID_C[] = {0x00, 0xA4, 0x04, 0x00, 0x07, 0xA0, 0x00, 0x00, 0x00, 0x03, 0x10, 0x10, 0x00};
static const uint8_t AID_R[] = {0x6F, 0x06, 0x84, 0x04, 0xA0, 0x00, 0x00, 0x03, 0x90, 0x00};
static const uint8_t GPO_C[] = {0x80, 0xA8, 0x00, 0x00, 0x02, 0x83, 0x00, 0x00};
static const uint8_t GPO_R[] = {0x77, 0x05, 0x82, 0x02, 0x39, 0x00, 0x90, 0x00};
static const uint8_t GAC_C[] = {0x80, 0xAE, 0x80, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t GAC_R[] = {0x77, 0x04, 0x9F, 0x27, 0x01, 0x40, 0x90, 0x00};
// READ RECORD, as an AFL names them: SFI 1 record 1, SFI 2 records 1 and 2. P2 = (SFI << 3) | 4.
static const uint8_t RR1_C[] = {0x00, 0xB2, 0x01, 0x0C, 0x00};
static const uint8_t RR1_R[] = {0x70, 0x03, 0x5A, 0x01, 0x10, 0x90, 0x00};
static const uint8_t RR2_C[] = {0x00, 0xB2, 0x01, 0x14, 0x00};
static const uint8_t RR2_R[] = {0x70, 0x03, 0x57, 0x01, 0x20, 0x90, 0x00};
static const uint8_t RR3_C[] = {0x00, 0xB2, 0x02, 0x14, 0x00};
static const uint8_t RR3_R[] = {0x70, 0x03, 0x8C, 0x01, 0x30, 0x90, 0x00};

// chaining in both directions, acknowledged with R(ACK)
static void chaining_demo(void) {
    uint8_t p[24];
    p[0] = 0x12 | (bn & 1);  // reader I-block, chaining
    for (int i = 1; i < 24; i++) {
        p[i] = i;
    }
    reader_a(p, 24, 1, 0, 1);
    uint8_t ack[1] = {0xA2 | (bn & 1)};
    card_a(ack, 1, 1);  // R(ACK)
    bn++;
    uint8_t f[3] = {0x02 | (bn & 1), 0x5A, 0x00};
    reader_a(f, 3, 1, 0, 1);  // final block
    uint8_t q[24];
    q[0] = 0x12 | (bn & 1);  // card I-block, chaining
    for (int i = 1; i < 24; i++) {
        q[i] = 0x80 + i;
    }
    card_a(q, 24, 1);
    bn++;
    ack[0] = 0xA2 | (bn & 1);
    reader_a(ack, 1, 1, 0, 1);  // reader R(ACK), asks for the next block
    uint8_t g[3] = {0x02 | (bn & 1), 0x90, 0x00};
    card_a(g, 3, 1);
    bn++;
    gap();
}

static void deselect(void) {
    uint8_t d[1] = {0xC2};
    reader_a(d, 1, 1, 0, 1);  // S(DESELECT) request
    card_a(d, 1, 1);  // S(DESELECT) response
    gap();
}

// a reader command with a deliberately wrong parity bit, left unanswered
static void bad_parity_cmd(void) {
    uint8_t d[3] = {0x02 | (bn & 1), 0x00, 0xB4};
    int n = 3;
    uint16_t c = crc_a(d, n);
    uint8_t f[5];
    memcpy(f, d, n);
    f[n++] = c;
    f[n++] = c >> 8;
    int b[80], k = 0;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = 0; j < 8; j++) {
            b[k] = f[i] >> j & 1;
            p ^= b[k++];
        }
        b[k++] = i == 1 ? !p : p;  // flip the parity bit of the second byte
    }
    pauses_a(b, k);
    frame_end = pause_end;
    note("A R", f, n);
    no_answer();
    gap();
}

// a command whose CRC is wrong, left unanswered: drives "reaction to a broken frame"
static void bad_crc_cmd(void) {
    uint8_t f[6] = {0x02 | (bn & 1), 0x00, 0xB0, 0x00};
    int n = 4;
    uint16_t c = crc_a(f, n) ^ 0x0001;
    f[n++] = c;
    f[n++] = c >> 8;
    reader_a(f, n, 0, 0, 1);  // send with the broken CRC, no card answer
    no_answer();
    gap();
}

// a lost command: the card says R(ACK) with its last number to the R(NAK), and gets the command again
static void recovery(void) {
    uint8_t q[3] = {0x02 | (bn & 1), 0x00, 0xCA};
    reader_a(q, 3, 1, 0, 1);  // command, no card answer (lost)
    no_answer();
    uint8_t nak[1] = {0xB2 | (bn & 1)};
    reader_a(nak, 1, 1, 0, 1);  // R(NAK)
    uint8_t ack[1] = {0xA2 | ((bn + 1) & 1)};
    card_a(ack, 1, 1);  // R(ACK) resync
    reader_a(q, 3, 1, 0, 1);
    uint8_t ok[3] = {0x02 | (bn & 1), 0x90, 0x00};
    card_a(ok, 3, 1);
    bn++;
    gap();
}

static double fld_t[256];
static int fld_on[256];
static int fld_n = 0;
static void field_event(int on) {
    if (fld_n < 256) {
        fld_t[fld_n] = now * ratio;  // sample index, the trace's timebase
        fld_on[fld_n] = on;
        fld_n++;
    }
}
static void field_off(double dur) {
    field_event(0);
    fill(field, now, now + dur, 0.0);
    now += dur;
    field_event(1);
    const double rise = env("RISE", 0) * MS;
    for (int i = (int)ceil(now * ratio); rise > 0 && i < (now + 8 * rise) * ratio && i < max_samples; i++) {
        field[i] = 1 - exp((now - i / ratio) / rise);
    }
}

// a full type A transaction: activation, EMV selection, GPO, a WTX, chaining, deselect
static void emv_transaction(void) {
    now += 12000;  // start-up guard time after activation (exceeds SFGT for SFGI=1)
    gap();
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    apdu_x(AID_C, sizeof(AID_C), AID_R, sizeof(AID_R));
    apdu_wtx(GPO_C, sizeof(GPO_C), GPO_R, sizeof(GPO_R));
    // read the records named by the AFL
    apdu_x(RR1_C, sizeof(RR1_C), RR1_R, sizeof(RR1_R));
    apdu_x(RR2_C, sizeof(RR2_C), RR2_R, sizeof(RR2_R));
    apdu_x(RR3_C, sizeof(RR3_C), RR3_R, sizeof(RR3_R));
    // presence check: the reader polls the active card with an R-block, the card acknowledges
    uint8_t rchk[1] = {(uint8_t)(0xB2 | (bn & 1))};
    reader_a(rchk, 1, 1, 0, 1);
    uint8_t rack[1] = {(uint8_t)(0xA2 | ((bn - 1) & 1))};  // number of its last block
    card_a(rack, 1, 1);
    gap();
    apdu_x(GAC_C, sizeof(GAC_C), GAC_R, sizeof(GAC_R));
    chaining_demo();
    deselect();
}

// type B activation and two blocks that keep the protocol, session_b() sends random data
static void blocks_b(void) {
    reader_b(BYTES(0x05, 0, 8), 1);
    card_b(BYTES(0x50, 0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0, 0x00, 0x81, 0x41));  // 106 kbit/s, FSCI 8, FWI 4
    gap();
    reader_b(BYTES(0x1D, 0x11, 0x22, 0x33, 0x44, 0, 8, 1, 0), 1);
    card_b(BYTES(0x00));
    gap();
    for (int k = 0; k < 2; k++) {
        reader_b(BYTES(0x02 | k, 0x00, 0xB0, 0x00, k, 0x04), 1);
        card_b(BYTES(0x02 | k, 0x11, 0x22, 0x33, 0x44, 0x90, 0x00));
        gap();
    }
    reader_b(BYTES(0xC2), 1);  // S(DESELECT)
    card_b(BYTES(0xC2));
    gap();
}

static void scenario_full(void) {
    activate_a(7, 1, 0);
    emv_transaction();
    gap();
    blocks_b();  // type B activation and blocks, so both technologies are polled
    gap();
    field_off(220000);  // field power-off (~16 ms, longer than a reset)
    now += 100000;      // field on and idle before the first command (guard after the field came)
    activate_a(4, 1, 1);
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    deselect();
    gap();
    field_off(100000);  // field reset between sessions (~7.4 ms, inside the reset window)
    now += 100000;      // guard before the first command after the field returns
    activate_a(4, 1, 1);  // WUPA re-poll after the field returns
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    deselect();
}

static void emv_min(void) {
    gap();
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    apdu_x(AID_C, sizeof(AID_C), AID_R, sizeof(AID_R));
}

static void scenario_errors(void) {
    activate_a(4, 1, 0);
    gap();
    bad_crc_cmd();
    bad_parity_cmd();
    recovery();
    field_off(100000);
    now += 100000;      // guard before the first command after the field returns
    activate_a(4, 1, 1);
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    field_off(8000);
}

// randomised stress: random UID length, random faults and gaps, to fuzz decode + grading
static void scenario_random(void) {
    int sessions = 2 + rand() % 3;
    for (int s = 0; s < sessions; s++) {
        int ul = (int[]){4, 7, 10}[rand() % 3];
        activate_a(ul, 1, s > 0);
        gap();
        int cmds = 1 + rand() % 4;
        for (int k = 0; k < cmds; k++) {
            if (rand() % 4 == 0) {
                bad_crc_cmd();
            } else if (rand() % 4 == 0) {
                recovery();
            } else if (rand() % 3 == 0) {
                apdu_wtx(GPO_C, sizeof(GPO_C), GPO_R, sizeof(GPO_R));
            } else {
                apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
            }
        }
        if (rand() & 1) {
            chaining_demo();
        }
        deselect();
        field_off(3000 + rand() % 6000);
    }
}

// ---- two cards answering at once (a collision), for stress and the collision cases ----------------
// The sniffer sees one superimposed envelope, so two cards are modelled by writing both load
// modulations into load[] (the second with superpose set, so where either card loads, the field dips).
// dt offsets the second card in time (0 = same timing, large = different timing); dph shifts its
// subcarrier phase (a fraction of the 16-cycle subcarrier period).
static double emit_card_a(const uint8_t* f, int n, double start, double ph, int sup) {
    superpose = sup;
    phase = ph;
    double t = start;
    subcarrier(t, t + 64, 0);  // start of communication
    t += 128;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = 0; j < 9; j++) {
            int v = j < 8 ? (f[i] >> j & 1) : p;
            p ^= v;
            if (v) {
                subcarrier(t, t + 64, 0);
            } else {
                subcarrier(t + 64, t + 128, 0);
            }
            t += 128;
        }
    }
    superpose = 0;
    return t;
}
static void two_card_a(const uint8_t* d1, int n1, const uint8_t* d2, int n2, int crc, double dt, double dph) {
    uint8_t f1[300], f2[300];
    memcpy(f1, d1, n1);
    memcpy(f2, d2, n2);
    if (crc) {
        uint16_t c = crc_a(f1, n1);
        f1[n1++] = c;
        f1[n1++] = c >> 8;
        c = crc_a(f2, n2);
        f2[n2++] = c;
        f2[n2++] = c >> 8;
    }
    double t0 = pause_end + 1172 + 64 * last_bit;
    double e1 = emit_card_a(f1, n1, t0, t0, 0);               // card 1 writes the load
    double e2 = emit_card_a(f2, n2, t0 + dt, t0 + dt + dph, 1);  // card 2 superimposed, offset in time and phase
    frame_start = t0;
    frame_end = e1 > e2 ? e1 : e2;
    now = frame_end + 256;
    note("A C", f1, n1);  // the intended bytes of card 1; the FPGA decodes the superposition
}
// two type B cards answering together; dt offsets the second (fractional dt also shifts its BPSK phase)
static void two_card_b(const uint8_t* d1, int n1, const uint8_t* d2, int n2, double dt) {
    double save = now;
    card_b(d1, n1);
    double e1 = now;
    now = save + dt;
    superpose = 1;
    card_b(d2, n2);
    superpose = 0;
    if (e1 > now) {
        now = e1;
    }
}

// N cards answering together (a multi-card collision): card 0 writes the load, the rest superimpose,
// each offset in time by k*dt and in subcarrier phase by k*dph.
static void n_card_a(uint8_t cards[][7], const int* lens, int nc, int crc, double dt, double dph) {
    double t0 = pause_end + 1172 + 64 * last_bit;
    double emax = t0;
    for (int k = 0; k < nc; k++) {
        uint8_t f[16];
        int n = lens[k];
        memcpy(f, cards[k], n);
        if (crc) {
            uint16_t c = crc_a(f, n);
            f[n++] = c;
            f[n++] = c >> 8;
        }
        double e = emit_card_a(f, n, t0 + k * dt, t0 + k * dt + k * dph, k > 0);
        if (e > emax) {
            emax = e;
        }
    }
    frame_start = t0;
    frame_end = emax;
    now = emax + 256;
    note("A C", cards[0], lens[0]);
}

// build the 5-byte anticollision answer (UID + BCC) for a 4-byte UID
static void uid5(uint8_t* out, const uint8_t* u) {
    out[0] = u[0]; out[1] = u[1]; out[2] = u[2]; out[3] = u[3];
    out[4] = u[0] ^ u[1] ^ u[2] ^ u[3];
}

// the reader resolves nc cards one at a time: each round the still-present cards collide, the reader
// raises NVB to fix one card's UID (selects higher bits), selects and halts it, then re-polls. The last
// card answers alone (no collision). Models anticollision of 2..5 cards.
static void resolve_a(uint8_t uids[][4], int nc) {
    for (int sel = 0; sel < nc; sel++) {
        uint8_t req[1] = {sel == 0 ? 0x26 : 0x52};  // REQA first, WUPA after a halt
        reader_a(req, 1, 0, 7, 1);
        uint8_t atqa[2] = {0x44, 0x00};
        card_a(atqa, 2, 0);
        uint8_t ac[2] = {0x93, 0x20};
        reader_a(ac, 2, 0, 0, 1);
        int left = nc - sel;
        if (left > 1) {
            uint8_t resp[5][7];
            int lens[5];
            for (int k = 0; k < left; k++) {
                uid5(resp[k], uids[sel + k]);
                lens[k] = 5;
            }
            n_card_a(resp, lens, left, 0, 0, 0);  // the remaining cards collide
            uint8_t ac2[5] = {0x93, 0x50, uids[sel][0], uids[sel][1], uids[sel][2]};  // fix higher bits -> card `sel`
            reader_a(ac2, 5, 0, 0, 1);
            uint8_t rest[2] = {uids[sel][3], (uint8_t)(uids[sel][0] ^ uids[sel][1] ^ uids[sel][2] ^ uids[sel][3])};
            card_a(rest, 2, 0);
        } else {
            uint8_t u[5];
            uid5(u, uids[sel]);
            card_a(u, 5, 0);  // the last card, alone
        }
        uint8_t selc[7] = {0x93, 0x70, uids[sel][0], uids[sel][1], uids[sel][2], uids[sel][3],
                           (uint8_t)(uids[sel][0] ^ uids[sel][1] ^ uids[sel][2] ^ uids[sel][3])};
        reader_a(selc, 7, 1, 0, 1);  // full SELECT
        uint8_t sak[1] = {0x20};
        card_a(sak, 1, 1);
        uint8_t halt[2] = {0x50, 0x00};  // HALT the selected card, so the next round sees one fewer
        reader_a(halt, 2, 1, 0, 1);
        gap();
    }
}

// type B anticollision uses probabilistic time slots. `slots`: number of slots (1 = no slots). Two cards
// land in the same slot -> their ATQBs collide there; the reader steps slots with Slot-MARKER.
static void collision_b_slots(int slots) {
    uint8_t b1[12] = {0x50, 0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0, 0x77, 0x81, 0xC1};
    uint8_t b2[12] = {0x50, 0xAA, 0xBB, 0xCC, 0xDD, 0, 0, 0, 0, 0x55, 0x41, 0xC1};
    uint8_t b3[12] = {0x50, 0x12, 0x34, 0x56, 0x78, 0, 0, 0, 0, 0x33, 0x21, 0xC1};
    uint8_t req[3] = {0x05, 0x00, (uint8_t)(slots & 0x07)};  // REQB, PARAM low bits = slot-count code
    reader_b(req, 3, 1);
    if (slots <= 1) {
        two_card_b(b1, 12, b2, 12, 0);  // no slots: both answer at once -> ATQB collision
        gap();
        return;
    }
    // with slots: card 1 answers slot 1 cleanly; cards 2 and 3 collide in slot 2; reader steps slots
    card_b(b1, 12);
    uint8_t marker[1] = {0x05};  // Slot-MARKER (APn), advance to the next slot
    reader_b(marker, 1, 1);
    two_card_b(b2, 12, b3, 12, 0);  // two cards in the same slot collide
    reader_b(marker, 1, 1);
    card_b(b2, 12);  // after the reader narrows the slot, one answers alone
    gap();
}

// extended ATQB (REQB asks for it with PARAM bit 0x10): a 4th protocol-info byte carries SFGI.
// `collide`: two extended ATQBs answer at once.
static void collision_eatqb(int collide) {
    uint8_t req[3] = {0x05, 0x00, 0x10};  // REQB, extended-ATQB bit set
    reader_b(req, 3, 1);
    uint8_t e1[13] = {0x50, 0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0, 0x77, 0x81, 0xC1, 0x05};
    uint8_t e2[13] = {0x50, 0xAA, 0xBB, 0xCC, 0xDD, 0, 0, 0, 0, 0x55, 0x41, 0xC1, 0x03};
    if (collide) {
        two_card_b(e1, 13, e2, 13, 0);
    } else {
        card_b(e1, 13);
    }
    gap();
}

// collision in the ATQA: two type A cards answer REQA at once
static void collision_atqa(double dt, double dph) {
    uint8_t req[1] = {0x26};
    reader_a(req, 1, 0, 7, 1);
    uint8_t a1[2] = {0x44, 0x00}, a2[2] = {0x04, 0x00};
    two_card_a(a1, 2, a2, 2, 0, dt, dph);
    gap();
}
// collision in the anticollision UID answer: two cards with different UIDs
static void collision_uid(double dt, double dph) {
    uint8_t req[1] = {0x26};
    reader_a(req, 1, 0, 7, 1);
    uint8_t atqa[2] = {0x44, 0x00};
    card_a(atqa, 2, 0);
    uint8_t sel[2] = {0x93, 0x20};
    reader_a(sel, 2, 0, 0, 1);  // anticollision command
    uint8_t u1[5] = {0x11, 0x22, 0x33, 0x44, 0}, u2[5] = {0x11, 0x55, 0x66, 0x77, 0};
    u1[4] = u1[0] ^ u1[1] ^ u1[2] ^ u1[3];
    u2[4] = u2[0] ^ u2[1] ^ u2[2] ^ u2[3];
    two_card_a(u1, 5, u2, 5, 0, dt, dph);  // the UIDs diverge after the first byte -> a collision
    // the reader resolves it the ISO/IEC 14443-3 way: it repeats the anticollision with a higher NVB,
    // fixing the UID bits up to and including the collision (choosing card 1's values), so only card 1
    // answers the remaining bits; then a full SELECT (NVB 0x70) and the SAK.
    uint8_t ac2[5] = {0x93, 0x50, u1[0], u1[1], u1[2]};  // NVB 0x50: SEL, NVB and 3 UID bytes now valid
    reader_a(ac2, 5, 0, 0, 1);
    uint8_t rest[2] = {u1[3], u1[4]};  // card 1 answers with the bits above the collision
    card_a(rest, 2, 0);
    uint8_t selc[7] = {0x93, 0x70, u1[0], u1[1], u1[2], u1[3], u1[4]};  // NVB 0x70: the whole UID
    reader_a(selc, 7, 1, 0, 1);
    uint8_t sak[1] = {0x20};
    card_a(sak, 1, 1);
    gap();
}
// collision in the ATS: two cards answer RATS with different ATS
static void collision_ats(double dt, double dph) {
    uint8_t req[1] = {0x26};
    reader_a(req, 1, 0, 7, 1);
    uint8_t atqa[2] = {0x04, 0x00};
    card_a(atqa, 2, 0);
    uint8_t sel[2] = {0x93, 0x20};
    reader_a(sel, 2, 0, 0, 1);
    uint8_t uid[5] = {0x11, 0x22, 0x33, 0x44, 0};
    uid[4] = uid[0] ^ uid[1] ^ uid[2] ^ uid[3];
    card_a(uid, 5, 0);
    uint8_t selc[7] = {0x93, 0x70, 0x11, 0x22, 0x33, 0x44, uid[4]};
    reader_a(selc, 7, 1, 0, 1);
    uint8_t sak[1] = {0x20};
    card_a(sak, 1, 1);
    uint8_t rats[2] = {0xE0, 0x80};
    reader_a(rats, 2, 1, 0, 1);
    uint8_t ats1[4] = {0x04, 0x68, 0x80, 0x02}, ats2[5] = {0x05, 0x78, 0x80, 0x02, 0x00};
    two_card_a(ats1, 4, ats2, 5, 1, dt, dph);
    gap();
}
// collision in the ATQB: two type B cards answer a poll at once
static void collision_atqb(double dt) {
    uint8_t req[3] = {0x05, 0x00, 0x08};
    reader_b(req, 3, 1);
    uint8_t b1[12] = {0x50, 0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0, 0x77, 0x81, 0xC1};
    uint8_t b2[12] = {0x50, 0xAA, 0xBB, 0xCC, 0xDD, 0, 0, 0, 0, 0x55, 0x41, 0xC1};
    two_card_b(b1, 12, b2, 12, dt);
    gap();
}

// all collision scenarios: same timing, different timing, phase shifted, type A and B, at ATQA/UID/ATS/ATQB
static void scenario_collide(void) {
    collision_atqa(0, 0);        // same timing, same phase
    collision_atqa(0, 8);        // same timing, phase shifted 180 deg
    collision_atqa(600, 0);      // different timing
    collision_uid(0, 0);         // UID collision, same timing
    collision_uid(0, 4);         // UID collision, phase shifted
    collision_uid(900, 0);       // UID collision, different timing
    collision_ats(0, 0);
    collision_ats(0, 8);
    collision_atqb(0);           // type B, same timing
    collision_atqb(40);          // type B, offset (also a phase shift)
    // the reader resolves 2, 3, 4 and 5 cards, one at a time
    uint8_t u2[2][4] = {{0x11, 0x22, 0x33, 0x44}, {0x11, 0x55, 0x66, 0x77}};
    resolve_a(u2, 2);
    uint8_t u3[3][4] = {{0x21, 0x10, 0x20, 0x30}, {0x21, 0x40, 0x50, 0x60}, {0x21, 0x70, 0x80, 0x90}};
    resolve_a(u3, 3);
    uint8_t u4[4][4] = {{0x31, 1, 2, 3}, {0x31, 4, 5, 6}, {0x31, 7, 8, 9}, {0x31, 10, 11, 12}};
    resolve_a(u4, 4);
    uint8_t u5[5][4] = {{0x41, 1, 1, 1}, {0x41, 2, 2, 2}, {0x41, 3, 3, 3}, {0x41, 4, 4, 4}, {0x41, 5, 5, 5}};
    resolve_a(u5, 5);
    // type B collisions without and with time slots
    collision_b_slots(1);
    collision_b_slots(4);
    collision_eatqb(0);          // a clean extended ATQB
    collision_eatqb(1);          // two extended ATQBs colliding
}

// An answer of made-up bytes, as long as a record with a certificate. n: with the block header, without the CRC
static int record(uint8_t* f, int n) {
    int k = 0;
    f[k++] = 0x70;
    f[k++] = 0x81;
    f[k++] = n - 6;
    f[k++] = 0xC1;                  // a tag of the issuer's own
    f[k++] = 0x81;
    f[k++] = n - 9;
    for (int i = 0; k < n - 3; i++) {
        f[k++] = i * 37 + 11;
    }
    f[k++] = 0x90;
    f[k++] = 0x00;
    return k;
}
// An exchange with answers of certain lengths, with their CRC. The bytes are made up
static void scenario_lengths(void) {
    static const int LENGTHS[] = {22, 37, 46, 74, 119, 134, 163, 191, 256};
    uint8_t f[260];
    activate_a(4, 1, 1);
    take_time();
    now += 12000;
    for (int i = 0; i < 9; i++) {
        reader_a(BYTES(0x02 | (i & 1), 0x00, 0xB2, i + 1, 0x0C, 0x00), 1, 0, 1);
        f[0] = 0x02 | (i & 1);
        card_a(f, 1 + record(f + 1, LENGTHS[i] - 2), 1);
        gap();
    }
    late = 0;
}
// What a PC/SC reader does with a card that stays on it: it selects it, is silent, sends a WUPA that a selected card does not answer,
// halts it and starts again. The field stays on. QUIET: ms from round to round
static void scenario_rounds(void) {
    keep_times = 0;             // it keeps its own
    for (int i = env("ROUNDS", 10); i > 0; i--) {
        const double t = now;
        reader_a(BYTES(0x52), 0, 7, 1);
        card_a(BYTES(0x04, 0x00), 0);
        gap();
        reader_a(BYTES(0x93, 0x20), 0, 0, 1);
        const uint8_t uid[5] = {0x08, 0x11 * (i % 15), 0x22, 0x33, 0x08 ^ 0x11 * (i % 15) ^ 0x22 ^ 0x33};
        card_a(uid, 5, 0);
        gap();
        const uint8_t sel[7] = {0x93, 0x70, uid[0], uid[1], uid[2], uid[3], uid[4]};
        reader_a(sel, 7, 1, 0, 1);
        card_a(BYTES(0x20), 1);
        now = t + (env("QUIET", 88) - 10) * MS;
        reader_a(BYTES(0x52), 0, 7, 1);
        now += 2.4 * MS;
        reader_a(BYTES(0x50, 0x00), 1, 0, 1);
        now = t + env("QUIET", 88) * MS;
    }
}
static int some_length(int n) {
    const int most = env("REC", 0);
    return most ? (int)uniform(12, most) : n;
}
// A payment with a type A card that takes its time: long records, and S(WTX) before the cryptogram
static void scenario_pay_a(void) {
    uint8_t rec[260];
    activate_a(7, 1, 1);
    take_time();
    now += 12000;
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    apdu_x(AID_C, sizeof(AID_C), AID_R, sizeof(AID_R));
    apdu_x(GPO_C, sizeof(GPO_C), GPO_R, sizeof(GPO_R));
    apdu_x(RR1_C, sizeof(RR1_C), rec, record(rec, some_length(197)));     // 199 bytes with the CRC
    apdu_x(RR2_C, sizeof(RR2_C), rec, record(rec, some_length(254)));     // 256
    apdu_x(RR3_C, sizeof(RR3_C), RR3_R, sizeof(RR3_R));
    uint8_t wtx[2] = {0xF2, 0x01};
    scratch[0] = 0x02 | (bn & 1);
    memcpy(scratch + 1, GAC_C, sizeof(GAC_C));
    reader_a(scratch, sizeof(GAC_C) + 1, 1, 0, 1);
    for (int i = 0; i < 5; i++) {
        card_a(wtx, 2, 1);
        reader_a(wtx, 2, 1, 0, 1);
    }
    scratch[0] = 0x02 | (bn++ & 1);
    memcpy(scratch + 1, GAC_R, sizeof(GAC_R));
    card_a(scratch, sizeof(GAC_R) + 1, 1);
    gap();
    late = 0;
}
// The same with a type B card, 11 commands
static void apdu_b(const uint8_t* c, int cn, const uint8_t* r, int rn) {
    scratch[0] = 0x02 | (bn & 1);
    memcpy(scratch + 1, c, cn);
    reader_b(scratch, cn + 1, 1);
    scratch[0] = 0x02 | (bn++ & 1);
    memcpy(scratch + 1, r, rn);
    card_b(scratch, rn + 1);
    gap();
}
static void scenario_pay_b(void) {
    uint8_t rec[260];
    reader_b(BYTES(0x05, 0, 8), 1);
    card_b(BYTES(0x50, 0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0, 0x00, 0x81, 0x81));
    gap();
    reader_b(BYTES(0x1D, 0x11, 0x22, 0x33, 0x44, 0, 8, 1, 0), 1);
    card_b(BYTES(0x00));
    gap();
    take_time();
    bn = 0;
    apdu_b(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    apdu_b(AID_C, sizeof(AID_C), AID_R, sizeof(AID_R));
    apdu_b(GPO_C, sizeof(GPO_C), GPO_R, sizeof(GPO_R));
    for (int i = 0; i < 7; i++) {
        const uint8_t rr[5] = {0x00, 0xB2, i + 1, 0x0C, 0x00};
        apdu_b(rr, 5, rec, record(rec, some_length(30 + 12 * i)));
    }
    apdu_b(GAC_C, sizeof(GAC_C), GAC_R, sizeof(GAC_R));
    late = 0;
}
// A payment reader without a card: six times REQB and VASUP-B, one slot and two in turn, twice WUPA and VASUP-A, all of
// it again, then its field goes off for a moment
static const uint8_t VASUP[] = {0x6A, 0x02, 0xC8, 0x01, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static double poll_ms;
static void poll_step(char what) {
    const double t = now;
    if (what == 'B' || what == 'b') {
        reader_b(BYTES(0x05, 0x00, what == 'b'), 1);
        now = t + poll_ms / 2 * MS;
        reader_b(VASUP, sizeof(VASUP), 1);
    } else if (what == 'C') {
        felica_frame(0, BYTES(6, 0, 0xff, 0xff, 0, 0), 64, 0);
    } else if (what == 'a') {
        reader_a(BYTES(0x26), 0, 7, 1);
    } else {
        reader_a(BYTES(0x52), 0, 7, 1);
        now = t + poll_ms / 2 * MS;
        reader_a(VASUP, sizeof(VASUP), 1, 0, 1);
    }
    now = t + poll_ms * MS;
}
static void scenario_polling(void) {
    poll_ms = env("POLL", 10.5);
    keep_times = 0;             // it keeps its own
    const char* order = getenv("ORDER") ? getenv("ORDER") : "BbBbBbAABbBbBbAA";
    for (int i = env("ROUNDS", 1); i > 0; i--) {
        for (const char* p = order; *p; p++) {
            poll_step(*p);
        }
        now += env("SILENT", 40) * MS;
        field_off(env("OFF", 7.5) * MS);
        now += 5.5 * MS;
    }
    poll_step('B');
    poll_step('A');
}
// A round of a PC/SC reader without a card, as measured, start times in ms from the field on. It asks for ISO/IEC 14443 A and B, FeliCa,
// and with the framing of type B for two others, those go to other.txt
static void at_ms(double start, double t) {
    now = start + t * MS;
}
static void scenario_pcsc(void) {
    keep_times = 0;
    const double t = now;
    FILE* other = fopen("other.txt", "w");
    for (int i = 0; i < 2; i++) {
        at_ms(t, i ? 34.9 : 17.3);
        reader_b(BYTES(0x01, 0x0B, 0x3F, 0x80), 0);     // APGEN, Innovatron
        const uint16_t c = crc_b(BYTES(0x01, 0x0B, 0x3F, 0x80));
        fprintf(other, "B R 01 0B 3F 80 %02X %02X\n", c & 0xFF, c >> 8);
    }
    at_ms(t, 52.6);
    reader_b_raw(BYTES(0x0A));                          // ACTALL and IDENTIFY, PicoPass
    at_ms(t, 56.4);
    reader_b_raw(BYTES(0x0C));
    fprintf(other, "B R 0A\nB R 0C\n");
    fclose(other);
    at_ms(t, 67.0);
    field_off(5.1 * MS);
    static const struct {
        double at;
        int halt;
    } A1[] = {{82.6, 0}, {84.9, 1}, {92.7, 0}}, A2[] = {{130.9, 0}, {133.3, 1}, {141.0, 0}};
    for (int i = 0; i < 3; i++) {
        at_ms(t, A1[i].at);
        A1[i].halt ? reader_a(BYTES(0x50, 0x00), 1, 0, 1) : reader_a(BYTES(0x52), 0, 7, 1);
    }
    at_ms(t, 93.9);
    field_off(5.1 * MS);
    at_ms(t, 109.5);
    reader_b(BYTES(0x05, 0x00, 0x00), 1);
    at_ms(t, 111.4);
    reader_b(BYTES(0x50, 0, 0, 0, 0), 1);               // HLTB
    at_ms(t, 123.8);
    reader_b(BYTES(0x05, 0x00, 0x00), 1);
    for (int i = 0; i < 3; i++) {
        at_ms(t, A2[i].at);
        A2[i].halt ? reader_a(BYTES(0x50, 0x00), 1, 0, 1) : reader_a(BYTES(0x52), 0, 7, 1);
    }
    static const double C[] = {147.6, 154.1, 166.0, 172.9};
    for (int i = 0; i < 4; i++) {
        at_ms(t, C[i]);
        felica_frame(0, BYTES(6, 0, 0xff, 0xff, 0, 0), i < 2 ? 32 : 64, 0);
    }
    at_ms(t, 179.7);
    field_off(5.36 * MS);
    // its power comes back in 7 steps
    for (int i = 0; i < 7; i++) {
        fill(field, now, now + .25 * MS, (i + 1) / 8.);
        now += .25 * MS;
    }
    now += 5 * MS;
}
// The card is taken away in the middle of an answer. The reader asks again, turns its field off, polls, and the card is back
static void scenario_removed(void) {
    activate_a(4, 1, 1);
    now += 12000;
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
    scratch[0] = 0x02 | (bn & 1);
    memcpy(scratch + 1, AID_C, sizeof(AID_C));
    reader_a(scratch, sizeof(AID_C) + 1, 1, 0, 1);
    const double t = now;
    uint8_t rec[260];
    const int n = record(rec, 100);
    unheard = 1;
    card_a(rec, n, 1);
    unheard = 0;
    fill(load, t + uniform(0.2, 0.8) * (now - t), now, 0);
    for (int i = 0; i < 2; i++) {
        no_answer();
        reader_a(BYTES(0xB2 | (bn & 1)), 1, 0, 1);
    }
    no_answer();
    field_off(env("OFF", 7.5) * MS);
    now += 5.5 * MS;
    reader_a(BYTES(0x52), 0, 7, 1);
    reader_b(BYTES(0x05, 0, 0), 1);
    gap();
    activate_a(4, 1, 1);
    now += 12000;
    apdu_x(PPSE_C, sizeof(PPSE_C), PPSE_R, sizeof(PPSE_R));
}

int main(int c, char** v) {
    if (c != 6) {
        fprintf(stderr, "usage: %s seed ppm card_level noise plan\n", v[0]);
        return 1;
    }
    max_samples = lround(env("TIME", 5200000 / MS) * MS);
    refuse = env("NORATE", 0);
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
    field = malloc(max_samples * 8);
    load = calloc(max_samples, 8);
    direct = calloc(max_samples, 8);
    wave = env("WAVE", 0);
    wave_shape = MIN(abs((int)env("SHAPE", 0)), 2);
    for (int i = 0; i < max_samples; i++) {
        field[i] = 1;
    }
    expect = fopen("expect.txt", "w");
    now = 20000 + rand() % 997;
    field_event(1);  // the field is on at the start, so the first off/on cycle has a reference
    now += 100000;   // start-up guard before the first command after the field came on
    // plan: A21 = type A, reader 424, card 212; or a named scenario
    keep_times = pl[0] >= 'a';
    if (!strcmp(pl, "full")) {
        scenario_full();
    } else if (!strcmp(pl, "uid4")) {
        activate_a(4, 1, 0);
        emv_min();
    } else if (!strcmp(pl, "uid7")) {
        activate_a(7, 1, 0);
        emv_min();
    } else if (!strcmp(pl, "uid10")) {
        activate_a(10, 1, 0);
        emv_min();
    } else if (!strcmp(pl, "errors")) {
        scenario_errors();
    } else if (!strcmp(pl, "random")) {
        scenario_random();
    } else if (!strcmp(pl, "collide")) {
        scenario_collide();
    } else if (!strcmp(pl, "felica")) {
        felica_txn();
    } else if (!strcmp(pl, "lengths")) {
        scenario_lengths();
    } else if (!strcmp(pl, "rounds")) {
        scenario_rounds();
    } else if (!strcmp(pl, "pay_a")) {
        scenario_pay_a();
    } else if (!strcmp(pl, "pay_b")) {
        scenario_pay_b();
    } else if (!strcmp(pl, "polling")) {
        scenario_polling();
    } else if (!strcmp(pl, "pcsc")) {
        scenario_pcsc();
    } else if (!strcmp(pl, "removed")) {
        scenario_removed();
    } else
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
    fclose(expect);
    int M = (int)(now * ratio) + 3000;
    if (M > max_samples) {
        fprintf(stderr, "too long\n");
        return 1;
    }
    double Q = env("Q", 12.6), detune = env("DT", 0) /* kHz off tune */, AC = env("AC", 150), bias = env("BIAS", 0);
    const double fade = env("FADE", 0);
    if (fade > 0) {
        double e = 0;
        int since = 1000;       // cycles without load, half a period of the subcarrier has none
        for (int i = 0; i < M; i++) {
            since = load[i] != 0 ? 0 : since + 1;
            e += ((since <= 8) - e) / fade;
            double c = (i / ratio - phase) / 16;
            c -= floor(c);
            load[i] = c < .5 ? mod * e : 0;
        }
    }
    double tau = Q / M_PI, dw = 2 * M_PI * detune / 13560.;  // in carrier cycles
    double zr = 1, zi = 0, l = 1;
    double cr = 1 / tau, k = sqrt(cr * cr + dw * dw) / cr;  // |steady state| = 1/k, normalised
    if (edge > 1) {
        int L = edge;
        double a = L;
        double* q = malloc(max_samples * 8);
        for (int i = 0; i < max_samples; i++) {
            a += field[i] - (i >= L ? field[i - L] : 1);
            q[i] = a / L;
        }
        memcpy(field, q, max_samples * 8);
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
        double a = 512 + bias + gain * (x - l) - direct[i] + nn;
        int q = a < 0 ? 0 : a > 1023 ? 1023 : (int)a;
        fprintf(o, "%03x\n", 1023 - q);
    }
    fclose(o);
    // the firmware's field-watch channel: field on/off times from the antenna voltage, which the
    // AC-coupled sniff path cannot see. The generator holds the ground truth and writes it here, as
    // FieldFile expects (time:on:level), so the host can show the times of the field.
    FILE* ff = fopen("sim.field", "w");
    for (int i = 0; i < fld_n; i++) {
        fprintf(ff, "%.0f:%d:%d\n", fld_t[i], fld_on[i], fld_on[i] ? 1000 : 0);
    }
    fclose(ff);
    printf("%d\n", M);
    return 0;
}
