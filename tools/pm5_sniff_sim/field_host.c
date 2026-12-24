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
// The firmware's armsrc/sniff_field.c with a made-up antenna. test_live.py puts the source in at SOURCE
//-----------------------------------------------------------------------------
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pm3_cmd.h"
#undef MIN
#undef MAX
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define RAMFUNC
#define _YELLOW_(x) x
#define ADC_RSSI_CH_HF 0
#define Dbprintf(...) (printf(__VA_ARGS__), puts(""))

// a conversion takes 22 us, the voltage of its end counts. 1 step is 10 mV here
static uint32_t now, ready_at;
static uint32_t (*antenna)(uint32_t us);
static void AdcSetupRssiChannel(int ch) {
    ready_at = now + 300;
}
static bool AdcRssiDataReady(int ch) {
    return now >= ready_at;
}
static uint32_t AdcRssiDataRead(int ch) {
    return antenna(now / 13.56) / 10;
}
static void AdcRssiConversionStart(void) {
    ready_at = now + 298;
}
static uint32_t AdcRssiDataToMilliVolt(uint16_t v, int ch) {
    return v * 10;
}

//SOURCE

static sniff_field_change_t got[1000];
static int n;
static int bad;

static void run(const char *name, uint32_t (*a)(uint32_t), uint32_t ms, bool take) {
    antenna = a;
    now = 0;
    n = 0;
    SniffFieldStart();
    while (now < ms * 13560) {
        SniffFieldWatch(now);
        // the decoders are busy now and then
        now += rand() % 40 ? 64 : 640;
        if (take) {
            uint8_t b[64];
            uint32_t len;
            while ((len = SniffFieldTake(b, sizeof(b)))) {
                if (b[0] != SNIFF_FIELD_MAGIC || len != 2 + b[1] * 6u || len > sizeof(b)) {
                    bad++;
                }
                memcpy(got + n, b + 2, b[1] * 6);
                n += b[1];
            }
        }
    }
    printf("%s: %d changes\n", name, n);
}

static void expect(int i, double ms, bool on, uint32_t mv) {
    const double t = got[i].time / 13560.0;
    const uint32_t v = (got[i].level & 0x7FFF) * 10;
    if (i >= n || t < ms - 0.6 || t > ms + 0.6 || !!(got[i].level & SNIFF_FIELD_ON) != on || v + v / 6 + 60 < mv || v > mv + mv / 6 + 60) {
        printf("  %d: %.2f ms %d %u mV, not %.2f ms %d %u mV\n", i, t, !!(got[i].level & SNIFF_FIELD_ON), v, ms, on, mv);
        bad++;
    }
}

static void count(int want) {
    if (n != want) {
        printf("  not %d\n", want);
        bad++;
    }
}

static uint32_t nothing(uint32_t us) {
    return 40 + rand() % 80;
}
// off for 5.1 ms, the reset of EMV
static uint32_t reset(uint32_t us) {
    return (us < 20000 || (us >= 60000 && us < 65100)) ? nothing(us) : 5000 + rand() % 100;
}
// pauses of 3 us in frames of 1 ms, the antenna follows a part of the way
static uint32_t modulated(uint32_t us) {
    return 5000 - (us / 1000 % 3 == 0 && rand() % 3 == 0 ? 2500 : 0);
}
// a hand brings the antenna closer
static uint32_t closer(uint32_t us) {
    return 1500 + us / 100;
}
// at the limit between on and off
static uint32_t edge(uint32_t us) {
    return 850 + rand() % 140;
}
static uint32_t fast(uint32_t us) {
    return us / 2000 % 2 ? 5000 : 0;
}

int main(void) {
    run("no field", nothing, 200, true);
    count(1);
    expect(0, 0, false, 100);
    run("reset", reset, 100, true);
    count(4);
    expect(1, 20, true, 5000);
    expect(2, 60, false, 100);
    expect(3, 65.1, true, 5000);
    run("frames", modulated, 500, true);
    count(1);
    run("closer", closer, 500, true);
    if (n < 5 || n > 15 || (got[n - 1].level & 0x7FFF) < 500) {
        bad++;
    }
    run("edge", edge, 500, true);
    count(1);
    // the host takes nothing: the first ones stay, the last is how it is now
    run("host stalls", fast, 199, false);
    if (SniffFieldPending() != 32) {
        bad++;
    }
    uint8_t b[256];
    SniffFieldTake(b, sizeof(b));
    if (b[1] != 32 || (b[2 + 31 * 6 + 5] & 0x80) == 0) {
        bad++;
    }
    SniffFieldPrint();
    printf("%d bad\n", bad);
    return bad != 0;
}
