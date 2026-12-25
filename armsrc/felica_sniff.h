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
// FeliCa frames for the combined sniffer of the Proxmark5
//-----------------------------------------------------------------------------
#ifndef FELICA_SNIFF_H__
#define FELICA_SNIFF_H__

#include "common.h"

#if defined(PM5) && defined(PM5_SNIFF_EMBED)

// sync code, length byte with up to 255 bytes, CRC
#define FELICA_SNIFF_MAX    (2 + 255 + 2)

typedef struct {
    uint8_t *output;        // FELICA_SNIFF_MAX bytes
    bool active;            // a sync code came
    bool fast;              // 424 kbit/s
    uint16_t bits;          // after the sync code
    uint16_t need;          // of the whole frame, 0 while the length is not in
    uint8_t shift;
    uint8_t quiet;          // words without a bit
    uint32_t start;
    uint32_t last;          // end of the last bit
    uint32_t frames;        // whole ones, with a correct CRC or not
    uint32_t cards;         // of these from cards
    uint32_t cut;           // ended before their length said
    uint32_t frames_fast;
} felica_sniff_t;

void FelicaSniffInit(felica_sniff_t *f, uint8_t *output);

// The FeliCa part of a word of the FPGA, see fpga/pm5/fpga_pm5_hf_abc.v. t: carrier cycles at the
// start of the word. False when the trace is full
bool FelicaSniffWord(felica_sniff_t *f, uint16_t w, uint32_t t);

#endif
#endif
