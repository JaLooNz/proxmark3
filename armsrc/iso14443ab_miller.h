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
// Type A reader above 106 kbit/s for the combined sniffer, goes on over missed pauses
//-----------------------------------------------------------------------------

#ifndef __ISO14443AB_MILLER_H
#define __ISO14443AB_MILLER_H

#include "common.h"

#define MILLER_FAST_MAX 256

typedef struct {
    uint8_t *output;
    uint8_t *parity;            // one bit a byte, left aligned, as LogTrace has it
    uint16_t len;
    uint8_t rate;               // 1 = 212, 2 = 424, 3 = 848 kbit/s
    uint8_t spb;                // slots a bit
    uint8_t last;               // level of the last slot
    bool active;
    int8_t shift;               // of the grid, -1 before the first data bit
    uint8_t pend;               // pause in this bit: 1 at its start, 2 in its middle
    uint8_t prev;               // last bit, 2 not known
    uint16_t rel;               // slots since the start of communication
    uint16_t bits;
    uint16_t end;               // bits at the first pause that is missing, 0 none is
    uint16_t budget;            // bytes the CRC may still go over, the next words wait meanwhile
    uint8_t ends;               // ends that were given up, another pause came
    struct {
        uint16_t bits;
        uint32_t last_pause;
    } gone[4];
    uint32_t end_pause;         // last pause before the end
    uint32_t start_time;
    uint32_t last_pause;
    uint32_t repaired;          // frames put right, not reset
    uint32_t broken;            // frames that could not be, not reset
    uint16_t one[MILLER_FAST_MAX];      // bits with a pause in the middle, 9 a byte
    uint16_t none[MILLER_FAST_MAX];     // bits without a pause
} miller_fast_t;

void MillerFastInit(miller_fast_t *m, uint8_t *output, uint8_t *parity);
void MillerFastSetRate(miller_fast_t *m, uint8_t rate);
void MillerFastReset(miller_fast_t *m);
// four levels of `slot` carrier cycles each, oldest first, 0 = pause. True when a frame is complete
bool MillerFastDecode(miller_fast_t *m, uint8_t nibble, uint32_t t, uint8_t slot);
void MillerFastTimes(const miller_fast_t *m, uint32_t *start, uint32_t *end);

#endif
