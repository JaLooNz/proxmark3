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
// come from. A conversion takes some 20 us, and most of the last 16 decide: the pauses of a type A reader and the
// modulation of the others are much shorter than that and no change of the field, single spikes of an antenna
// without a field are none either. The voltage depends on the place and the tuning of the antenna as well: it
// shows steps of the field, but is no measure of its strength.
//-----------------------------------------------------------------------------
#include "sniff_field.h"

#include <string.h>

#include "BigBuf.h"
#include "dbprint.h"
#include "pm3_cmd.h"
#include "rssi_apis.h"

#define SAMPLES         16
#define ENOUGH          11      // of them for a change
#define ON_MV           1000    // more than an antenna without a field
#define OFF_MV          700     // some room between the two, for a weak field only: noise gets above it
#define STRONG          8       // an eighth of the field is the limit, between these two
#define STEP_MV         200     // a change of the strength is this and an eighth of it
#define STEP_TIME       135600  // 10 ms between two of them, a hand moves slowly
#define CHANGES         32

static struct {
    // the last samples, a ring
    uint16_t value[SAMPLES];
    uint32_t time[SAMPLES];
    bool over[SAMPLES];     // enough for a field
    uint8_t at;             // the oldest, the next one goes there
    uint8_t filled;
    uint8_t overs;
    // for changes of the strength
    uint32_t begin;         // time of the first of 16
    uint8_t n;
    uint16_t top;           // strongest of them
    bool known;
    bool on;
    uint16_t limit;         // of a sample, in steps of the ADC: a division for each takes too long
    uint32_t mv;            // told last
    uint32_t told;
    uint32_t went_on;
    uint32_t went_off;
    sniff_field_change_t change[CHANGES];
    uint8_t first;
    uint8_t count;
} s_field;

// the smallest sample that is a field
static void field_limit(void) {
    const uint32_t mv = s_field.on ? MIN(MAX(s_field.mv / STRONG, OFF_MV), ON_MV) : ON_MV;
    uint16_t low = 0, high = 0xFFF;
    while (low < high) {
        const uint16_t mid = (low + high) / 2;
        if (AdcRssiDataToMilliVolt(mid, ADC_RSSI_CH_HF) >= mv) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    s_field.limit = low;
}

static void field_tell(uint32_t mv, uint32_t time) {
    sniff_field_change_t *c;
    if (s_field.count == CHANGES) {
        // nobody took them: the last one has to be right
        c = &s_field.change[(s_field.first + CHANGES - 1) % CHANGES];
    } else {
        c = &s_field.change[(s_field.first + s_field.count) % CHANGES];
        s_field.count++;
    }
    c->time = time;
    c->level = (uint16_t)MIN(mv / 10, SNIFF_FIELD_ON - 1) | (s_field.on ? SNIFF_FIELD_ON : 0);
    s_field.mv = mv;
    s_field.told = time;
    field_limit();
}

void SniffFieldStart(void) {
    memset(&s_field, 0, sizeof(s_field));
    AdcSetupRssiChannel(ADC_RSSI_CH_HF);
    field_limit();
}

// Most of the samples say so. The change is where the fewest of them are on the wrong side of it
static RAMFUNC void field_change(bool on) {
    uint8_t split = 0;
    if (s_field.known) {
        int right = 0, best = 0;
        for (uint8_t i = 0; i < SAMPLES; i++) {
            right += (s_field.over[(s_field.at + i) % SAMPLES] == on) ? -1 : 1;
            if (right > best) {
                best = right;
                split = i + 1;
            }
        }
    }
    uint16_t top = 0;
    for (uint8_t i = split; i < SAMPLES; i++) {
        top = MAX(top, s_field.value[(s_field.at + i) % SAMPLES]);
    }
    // the first sample with the field, or the last one
    const uint8_t edge = (on || split == 0) ? split : split - 1;
    const uint32_t time = s_field.time[(s_field.at + edge) % SAMPLES];

    s_field.went_on += on;
    s_field.went_off += (s_field.known && on == false);
    // a field that is there from the start is no change
    if (s_field.known || on == false) {
        LogTraceField(on, time);
    }
    s_field.known = true;
    s_field.on = on;
    s_field.n = 0;
    field_tell(AdcRssiDataToMilliVolt(top, ADC_RSSI_CH_HF), time);
}

RAMFUNC void SniffFieldWatch(uint32_t now) {
    if (AdcRssiDataReady(ADC_RSSI_CH_HF) == false) {
        return;
    }
    const uint16_t v = AdcRssiDataRead(ADC_RSSI_CH_HF);
    AdcRssiConversionStart();

    const bool over = v >= s_field.limit;
    s_field.overs += over - s_field.over[s_field.at];
    s_field.value[s_field.at] = v;
    s_field.time[s_field.at] = now;
    s_field.over[s_field.at] = over;
    s_field.at = (s_field.at + 1) % SAMPLES;
    if (s_field.filled < SAMPLES && ++s_field.filled < SAMPLES) {
        return;
    }
    if (s_field.overs >= ENOUGH && (s_field.on == false)) {
        field_change(true);
        return;
    }
    if (s_field.overs <= SAMPLES - ENOUGH && (s_field.on || s_field.known == false)) {
        field_change(false);
        return;
    }
    if (s_field.on == false) {
        return;
    }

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
    const uint32_t step = (mv > s_field.mv) ? mv - s_field.mv : s_field.mv - mv;
    if (step > STEP_MV + s_field.mv / 8 && s_field.begin - s_field.told > STEP_TIME) {
        field_tell(mv, s_field.begin);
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
    if (s_field.went_on == 0) {
        Dbprintf("  Reader field........... " _YELLOW_("none"));
        return;
    }
    Dbprintf("  Reader field........... on %u times, off %u times", s_field.went_on, s_field.went_off);
}
