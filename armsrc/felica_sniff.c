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
#include "felica_sniff.h"

#if defined(PM5) && defined(PM5_SNIFF_EMBED)

#include <string.h>

#include "proxmark3_arm.h"
#include "BigBuf.h"

#define SYNC_BITS       16
#define PREAMBLE_BITS   48      // at least, more is not seen
#define WORD_CYCLES     64
// from the end of a bit on air to its word, simulated
#define FELICA_SNIFF_DELAY(fast)    ((fast) ? 24 : 44)

static uint32_t bit_cycles(const felica_sniff_t *f) {
    return f->fast ? 32 : 64;
}

void FelicaSniffInit(felica_sniff_t *f, uint8_t *output) {
    memset(f, 0, sizeof(*f));
    f->output = output;
}

// Commands have an even code, answers an odd one, both sides look the same otherwise
static bool felica_sniff_log(felica_sniff_t *f) {
    const uint16_t len = 2 + f->bits / 8;
    f->active = false;
    if (len < 4) {
        f->cut++;
        return true;
    }
    const bool card = f->output[3] & 1;
    f->frames++;
    f->cards += card;
    f->frames_fast += f->fast;
    return LogTrace(f->output, len, f->start, f->last, NULL, card == false);
}

RAMFUNC bool FelicaSniffWord(felica_sniff_t *f, uint16_t w, uint32_t t) {

    bool res = true;
    uint8_t q = w & 0x3F;
    uint8_t n = 5;
    while (n && (q & (1 << n)) == 0) {
        n--;
    }

    if (w & 0x80) {
        if (f->active) {
            // the one before never ended
            f->cut++;
            res &= felica_sniff_log(f);
        }
        f->active = true;
        f->fast = (w >> 6) & 1;
        f->bits = 0;
        f->need = 0;
        f->quiet = 0;
        f->shift = 0;
        f->output[0] = 0xB2;
        f->output[1] = 0x4D;
        // the first data bit ends with this word or the next
        f->last = t + WORD_CYCLES - n * bit_cycles(f) - FELICA_SNIFF_DELAY(f->fast);
        f->start = f->last - (SYNC_BITS + PREAMBLE_BITS) * bit_cycles(f);
    }
    if (f->active == false) {
        return res;
    }

    if (n == 0) {
        if (++f->quiet == 8) {
            f->cut++;
            res &= felica_sniff_log(f);
        }
        return res;
    }
    f->quiet = 0;

    for (int i = n - 1; i >= 0; i--) {
        f->shift = (f->shift << 1) | ((q >> i) & 1);
        f->last += bit_cycles(f);
        if ((++f->bits & 7) == 0) {
            f->output[1 + f->bits / 8] = f->shift;
            if (f->bits == 8) {
                // the length counts itself
                if (f->shift < 2) {
                    f->active = false;
                    f->cut++;
                    return res;
                }
                f->need = (f->shift + 2) * 8;
            }
        }
        if (f->need && f->bits == f->need) {
            return res & felica_sniff_log(f);
        }
    }
    return res;
}

#endif
