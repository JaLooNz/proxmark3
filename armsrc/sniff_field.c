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
// Watches the field of the reader while a sniff runs
//
// The ADC of the processor measures the voltage of the antenna, beside the one of the FPGA that the frames
// come from. A conversion takes some 20 us, the strongest of 16 counts: the pauses of a type A reader and the
// modulation of the others are much shorter than that and no change of the field.
//-----------------------------------------------------------------------------
#include "sniff_field.h"

#include <string.h>

#include "dbprint.h"
#include "pm3_cmd.h"
#include "rssi_apis.h"

#define SAMPLES         16
#define ON_MV           1000    // more than an antenna without a field
#define OFF_MV          700     // some room between the two
#define STEP_MV         200     // a change of the strength is this and an eighth of it
#define STEP_TIME       135600  // 10 ms between two of them, a hand moves slowly
#define CHANGES         32

static struct {
    uint32_t begin;         // time of the first of the samples
    uint8_t n;
    uint16_t top;           // strongest of them
    bool known;
    bool on;
    uint32_t mv;            // told last
    uint32_t told;
    uint32_t went_off;
    uint32_t min;           // while it is on
    uint32_t max;
    sniff_field_change_t change[CHANGES];
    uint8_t first;
    uint8_t count;
} s_field;

static void field_tell(uint32_t mv) {
    sniff_field_change_t *c;
    if (s_field.count == CHANGES) {
        // nobody took them: the last one has to be right
        c = &s_field.change[(s_field.first + CHANGES - 1) % CHANGES];
    } else {
        c = &s_field.change[(s_field.first + s_field.count) % CHANGES];
        s_field.count++;
    }
    c->time = s_field.begin;
    c->level = (uint16_t)MIN(mv / 10, SNIFF_FIELD_ON - 1) | (s_field.on ? SNIFF_FIELD_ON : 0);
    s_field.mv = mv;
    s_field.told = s_field.begin;
}

void SniffFieldStart(void) {
    memset(&s_field, 0, sizeof(s_field));
    AdcSetupRssiChannel(ADC_RSSI_CH_HF);
}

RAMFUNC void SniffFieldWatch(uint32_t now) {
    if (AdcRssiDataReady(ADC_RSSI_CH_HF) == false) {
        return;
    }
    const uint16_t v = AdcRssiDataRead(ADC_RSSI_CH_HF);
    AdcRssiConversionStart();
    if (s_field.n == 0) {
        s_field.begin = now;
        s_field.top = 0;
    }
    s_field.top = MAX(s_field.top, v);
    if (++s_field.n < SAMPLES) {
        return;
    }
    s_field.n = 0;

    const uint32_t mv = AdcRssiDataToMilliVolt(s_field.top, ADC_RSSI_CH_HF);
    const bool on = mv >= (s_field.on ? OFF_MV : ON_MV);
    if (on) {
        s_field.min = s_field.min ? MIN(s_field.min, mv) : mv;
        s_field.max = MAX(s_field.max, mv);
    }
    if (s_field.known == false || on != s_field.on) {
        s_field.went_off += (s_field.known && on == false);
        s_field.known = true;
        s_field.on = on;
        field_tell(mv);
        return;
    }
    const uint32_t step = (mv > s_field.mv) ? mv - s_field.mv : s_field.mv - mv;
    if (on && step > STEP_MV + s_field.mv / 8 && s_field.begin - s_field.told > STEP_TIME) {
        field_tell(mv);
    }
}

uint32_t SniffFieldPending(void) {
    return s_field.count;
}

uint32_t SniffFieldTake(uint8_t *to, uint32_t max) {
    if (s_field.count == 0 || max < sizeof(sniff_field_t) + sizeof(sniff_field_change_t)) {
        return 0;
    }
    sniff_field_t h = { .magic = SNIFF_FIELD_MAGIC };
    uint32_t len = sizeof(h);
    while (s_field.count && len + sizeof(sniff_field_change_t) <= max) {
        memcpy(to + len, &s_field.change[s_field.first], sizeof(sniff_field_change_t));
        len += sizeof(sniff_field_change_t);
        s_field.first = (s_field.first + 1) % CHANGES;
        s_field.count--;
        h.count++;
    }
    memcpy(to, &h, sizeof(h));
    return len;
}

void SniffFieldPrint(void) {
    if (s_field.max == 0) {
        Dbprintf("  Reader field........... " _YELLOW_("none"));
        return;
    }
    Dbprintf("  Reader field........... min %u max %u mV at the antenna, off %u times", s_field.min, s_field.max, s_field.went_off);
}
