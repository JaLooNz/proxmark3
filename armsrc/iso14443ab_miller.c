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
//
// Modified Miller: a 1 has a pause in the middle of the bit, a 0 one at its start, or none after
// a 1. So a bit without a pause after a 0 is the end of the frame, or a pause was missed. The
// frame goes on for a while, and ends there if no other pause comes.
//
// A missed pause leaves a bit open, 0 or 1. The parity bit of its byte settles that, and the CRC has to
// agree in the end. If it does not, the frame is given out as it is: one broken frame, not its pieces.
//-----------------------------------------------------------------------------
#include "common.h"
#include "iso14443ab_miller.h"

#include <string.h>

#include "commonutil.h"
#include "crc16.h"

#define SILENCE     512     // carrier cycles without a pause, no card answers that fast
#define BAD_BYTES   4       // bytes that are tried
#define CANDIDATES  4       // for one of them
#define BUDGET      6000    // bytes through the CRC for one frame, a good part of a ms

// from a pause's slot back to its start, and its width, in carrier cycles. By simulation
static const uint16_t lag[3] RAMTABLE = {23, 22, 14};
static const uint16_t width[3] RAMTABLE = {28, 19, 10};

void MillerFastInit(miller_fast_t *m, uint8_t *output, uint8_t *parity) {
    m->output = output;
    m->parity = parity;
    m->last = 1;
    m->repaired = 0;
    m->broken = 0;
    MillerFastSetRate(m, 1);
    MillerFastReset(m);
}

void MillerFastSetRate(miller_fast_t *m, uint8_t rate) {
    m->rate = (rate >= 1 && rate <= 3) ? rate : 1;
    m->spb = (m->rate == 1) ? 4 : 2;
}

void MillerFastReset(miller_fast_t *m) {
    m->active = false;
    m->len = 0;
    m->shift = -1;
    m->pend = 0;
    m->prev = 0;
    m->rel = 0;
    m->bits = 0;
    m->end = 0;
    m->ends = 0;
}

static RAMFUNC void add_bit(miller_fast_t *m, uint8_t pause) {
    const uint16_t byte = m->bits / 9;
    const uint8_t bit = m->bits % 9;
    if (byte >= MILLER_FAST_MAX) {
        return;
    }
    if (bit == 0) {
        m->one[byte] = 0;
        m->none[byte] = 0;
    }
    if (pause == 2) {
        m->one[byte] |= 1 << bit;
    } else if (pause == 0) {
        m->none[byte] |= 1 << bit;
    }
    m->bits++;
}

static uint8_t odd(uint16_t v) {
    v ^= v >> 8;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return v & 1;
}

// pauses that were missed if the byte is v, prev: the bit before it
static uint8_t missed(uint16_t v, uint16_t none, uint8_t prev, uint8_t bits) {
    uint8_t n = 0;
    for (uint8_t i = 0; i < bits; i++) {
        const uint8_t b = (v >> i) & 1;
        if (((none >> i) & 1) && (b || prev == 0)) {
            n++;
        }
        prev = b;
    }
    return n;
}

static void put(miller_fast_t *m, uint16_t i, uint16_t v) {
    m->output[i] = v & 0xFF;
    const uint8_t mask = 0x80 >> (i & 7);
    if (v & 0x100) {
        m->parity[i / 8] |= mask;
    } else {
        m->parity[i / 8] &= ~mask;
    }
}

typedef enum {
    NO_FRAME,
    BROKEN,
    REPAIRED,
    GOOD
} result_t;

// make the bytes out of the bits
static result_t assemble(miller_fast_t *m, uint16_t bits) {
    bits = MIN(bits, MILLER_FAST_MAX * 9);
    if (bits) {
        bits--;                     // the 0 of the end of communication
    }
    if (bits % 9 == 8) {
        bits++;                     // its pause was the one that is missing
    }
    m->len = bits / 9;
    if (bits == 0) {
        return NO_FRAME;
    }
    memset(m->parity, 0, (m->len + 8) / 8);

    uint16_t at[BAD_BYTES];
    uint16_t cand[BAD_BYTES][CANDIDATES];
    uint8_t num[BAD_BYTES];
    uint32_t bad = 0;
    bool open = false;              // a byte that nothing fits
    uint8_t prev = 0;

    for (uint16_t i = 0; i < m->len; i++) {
        uint16_t v = m->one[i];
        const uint16_t none = m->none[i];
        if (odd(v) == 0 || missed(v, none, prev, 9)) {
            uint8_t k = 0;
            // with one missed pause, or two
            for (uint8_t cost = 1; cost < 3 && k == 0 && bad < BAD_BYTES; cost++) {
                // all subsets of the bits without a pause
                uint16_t s = 0;
                do {
                    if (odd(v | s) && missed(v | s, none, prev, 9) == cost) {
                        if (k == CANDIDATES) {
                            open = true;
                            break;
                        }
                        cand[bad][k++] = v | s;
                    }
                    s = (s - none) & none;
                } while (s);
            }
            if (bad < BAD_BYTES) {
                at[bad] = i;
                num[bad] = k;
                if (k) {
                    v = cand[bad][0];
                } else {
                    open = true;
                }
            }
            bad++;
        }
        put(m, i, v);
        prev = (v >> 8) & 1;
    }

    // a short last byte
    if (bits % 9) {
        const uint8_t n = bits % 9;
        m->output[m->len] = m->one[m->len] & ((1 << n) - 1);
        m->len++;
        return BROKEN;
    }

    if (bad == 0) {
        return check_crc(CRC_14443_A, m->output, m->len) ? GOOD : BROKEN;
    }
    if (bad <= BAD_BYTES && open == false && m->len > 2) {
        uint8_t idx[BAD_BYTES] = {0};
        while (m->budget >= m->len) {
            m->budget -= m->len;
            if (check_crc(CRC_14443_A, m->output, m->len)) {
                return REPAIRED;
            }
            // the next combination
            uint8_t j = 0;
            while (j < bad) {
                idx[j] = (idx[j] + 1) % num[j];
                put(m, at[j], cand[j][idx[j]]);
                if (idx[j]) {
                    break;
                }
                j++;
            }
            if (j == bad) {
                break;
            }
        }
    }
    return BROKEN;
}

// True if there is a frame
static bool finish(miller_fast_t *m) {
    m->active = false;
    m->budget = BUDGET;
    result_t res = assemble(m, m->end);
    if (res == BROKEN) {
        // a glitch after the end, noise of the card, may have made it longer
        for (uint8_t i = 0; i < m->ends; i++) {
            res = assemble(m, m->gone[i].bits);
            if (res >= REPAIRED) {
                m->last_pause = m->gone[i].last_pause;
                break;
            }
            res = BROKEN;
        }
        if (res == BROKEN) {
            assemble(m, m->end);
        }
    }
    m->repaired += (res == REPAIRED);
    m->broken += (res == BROKEN);
    return res != NO_FRAME;
}

RAMFUNC bool MillerFastDecode(miller_fast_t *m, uint8_t nibble, uint32_t t, uint8_t slot) {
    bool done = false;
    const uint8_t spb = m->spb;
    for (int k = 3; k >= 0; k--) {
        const uint8_t level = (nibble >> k) & 1;
        const bool start = (m->last == 1 && level == 0);
        const uint32_t now = t + (3 - k) * slot;
        m->last = level;
        if (done) {
            continue;
        }
        if (m->active == false) {
            if (start) {
                MillerFastReset(m);
                m->active = true;
                m->start_time = now;
                m->last_pause = now;
            }
            continue;
        }

        m->rel++;
        if (start) {
            m->last_pause = now;
        }
        if (m->shift < 0) {
            if (start) {
                // the first data bit fixes the grid: at 212 its pause is at 4 or 6, one more if shifted
                m->shift = (spb == 4) ? (m->rel & 1) : 0;
            } else if (m->rel > 2 * spb) {
                m->active = false;          // a single pause is no frame
            }
        }
        if (m->shift < 0) {
            continue;
        }

        const int rr = m->rel - m->shift;
        // a bit ends where the next one starts: decide it before this slot's pause is taken
        if (rr >= 2 * spb && (rr & (spb - 1)) == 0) {
            if (m->pend == 0 && m->prev == 0 && m->end == 0) {
                m->end = m->bits;
                m->end_pause = m->last_pause;
            }
            add_bit(m, m->pend);
            // after a missed pause a 0 without one may follow
            m->prev = (m->pend == 2) || (m->pend == 0 && m->prev == 0);
            if (m->pend && m->end) {
                if (m->ends == ARRAYLEN(m->gone)) {
                    memmove(&m->gone[0], &m->gone[1], sizeof(m->gone) - sizeof(m->gone[0]));
                    m->ends--;
                }
                m->gone[m->ends].bits = m->end;
                m->gone[m->ends++].last_pause = m->end_pause;
                m->end = 0;
            }
            m->pend = 0;
        }
        if (start && rr >= spb) {
            m->pend = ((rr & (spb - 1)) >= spb / 2) ? 2 : 1;
        }
        if (m->bits >= MILLER_FAST_MAX * 9 || (uint32_t)(now - m->last_pause) >= SILENCE) {
            if (m->end == 0) {
                m->end = m->bits;
            }
            done = finish(m);
        }
    }
    return done;
}

void MillerFastTimes(const miller_fast_t *m, uint32_t *start, uint32_t *end) {
    *start = m->start_time - lag[m->rate - 1];
    *end = m->last_pause - lag[m->rate - 1] + width[m->rate - 1];
}
