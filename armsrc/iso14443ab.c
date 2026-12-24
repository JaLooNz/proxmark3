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
// Combined ISO14443-A / ISO14443-B sniffer for the Proxmark5
//-----------------------------------------------------------------------------
#include "iso14443ab.h"

#if defined(PM5) && defined(PM5_SNIFF_EMBED)

#include <string.h>

#include "proxmark3_arm.h"
#include "appmain.h"
#include "BigBuf.h"
#include "cmd.h"
#include "commonutil.h"
#include "crc16.h"
#include "dbprint.h"
#include "fpga_apis.h"
#include "fpga_loader.h"
#include "iso14443a.h"
#include "pm5_sniffimg.h"
#include "protocols.h"
#include "ticks_apis.h"
#include "usb_cdc_apis.h"
#include "usb_read_ng.h"
#include "util.h"

//=============================================================================
// Combined ISO 14443 Type A / Type B sniffer
//
// It runs on an FPGA image of its own, loaded into the FPGA's SRAM for the time of the sniff.
// The FPGA slices the reader for both types all the time. It hands out the card side of one
// type only, the one of the last polling command it saw (REQA / WUPA / VASUP-A or REQB / WUPB /
// VASUP-B), and nothing before the first. See fpga/pm5/hi_iso14443ab.v for the format of the words.
//=============================================================================
#define SNIFF14AB_NONE    0
#define SNIFF14AB_A       1
#define SNIFF14AB_B       2

// carrier cycles
#define SNIFF14AB_WORD    64
#define SNIFF14AB_ANSWER  17    // words after the reader, no card answers before
#define SNIFF14AB_WEAK    5     // ADC steps, below them answers get lost
#define SNIFF14AB_ETU     128

// Two or more type A cards answer bit for bit in step. Where they differ the bit is modulated
// in both halves, that is all there is to tell them apart
#define SNIFF14AB_COLL_BYTES  8     // ATQA, UID + BCC
#define SNIFF14AB_COLL_MAX    24    // answers kept for the report

// Type A card at 106 kbit/s, from the amplitude of its subcarrier in slots of 16 carrier
// cycles, 8 a bit. A bit is a 1 with the subcarrier in its first half, a 0 in the second:
// the halves are weighed against each other, so the level of the signal does not matter.
#define SOFT_RING 16
typedef struct {
    uint16_t ring[SOFT_RING];   // amplitudes, newest at (slot - 1)
    uint32_t slot;              // slots so far
    uint16_t learned;           // slots since the reader went quiet
    uint16_t noise;             // strongest of the first of them
    uint8_t state;              // 0 learning, 1 waiting, 2 bits
    uint32_t next;              // the slot where the current bit ends
    uint32_t start;             // the slot where the start bit began
    uint16_t level;             // running level of a modulated half
    int16_t drift;              // of the mid bit edge
    uint16_t bits;
    uint16_t shift;
    uint8_t par;
    uint16_t len;
    uint8_t rest;               // bits of an incomplete last byte
    uint8_t *output;
    uint8_t *parity;
} sniff14ab_soft_t;

typedef struct {
    uint32_t time;
    uint8_t len;
    uint8_t data[SNIFF14AB_COLL_BYTES];     // as logged, a collided bit reads 1
    uint8_t mask[SNIFF14AB_COLL_BYTES];     // the collided bits
} sniff14ab_coll_t;

// Type B characters of a card, from bits. SOF, characters of start bit, 8 bits LSB first
// and stop bit, EOF: ten zeros. The FPGA times the characters one by one and leaves out the high
// level between them
typedef struct {
    uint8_t *output;
    uint16_t len;
    uint16_t shift;
    uint8_t bits;
    uint8_t quiet;      // words without a bit
    uint8_t state;      // 0 before the SOF, 3 characters
    uint32_t first;     // the first bit of this character
    uint32_t start;     // that of the SOF
    uint32_t last;      // the last bit
} sniff14ab_card_b_t;

// Type B reader at 106 kbit/s, 4 samples a bit
typedef struct {
    enum {
        UB_IDLE,
        UB_SOF_LOW,
        UB_GAP,             // SOF high, EGT
        UB_CHAR,
        UB_EOF
    } state;
    uint8_t pos;            // samples of the current bit
    uint8_t bits;
    uint16_t shift;
    uint32_t start;         // sample the SOF began at
    uint16_t len;
    uint8_t *output;
} sniff14ab_ub_t;

static struct {
    uint32_t words;             // periods of 64 carrier cycles
    sniff14ab_soft_t sa;
    sniff14ab_ub_t ub;
    bool have_first;            // the first of two words is in s_ab.first
    uint16_t first;
    uint8_t lv_n;               // level symbols to come
    uint8_t lv;
    uint32_t lv_cnt[2];            // answers with a level, type A and B
    uint8_t idle;               // words since the reader sent
    uint32_t waits;             // times a card could answer
    uint32_t waits_pinned;      // and the ADC was at its rail
    uint32_t lv_sum[2];
    uint32_t lv_min[2];
    uint32_t lv_max[2];
    uint32_t rate_changes;      // asked for by a PPS or ATTRIB
    sniff14ab_card_b_t tx;       // type B card
    uint32_t fragments;     // of cards, too short for a frame: noise before an answer (EMD)
    uint32_t frames_a;
    uint32_t frames_b;
    uint32_t switches;
    uint32_t ignored;       // reader frames of the type not selected
    uint32_t collisions;    // type A answers with bits modulated in both halves
    sniff14ab_coll_t coll[SNIFF14AB_COLL_MAX];
    uint8_t mask[SNIFF14AB_COLL_BYTES];     // of the answer being received
    uint16_t prev;          // word before this one
    uint8_t type;
    bool tag_active;
    bool reader_a_active;
    bool reader_b_active;
} s_ab;

static void sniff14ab_store_collision(const uint8_t *data, uint16_t len, uint32_t time) {
    uint8_t any = 0;
    for (uint8_t i = 0; i < SNIFF14AB_COLL_BYTES; i++) {
        any |= s_ab.mask[i];
    }
    if (any) {
        if (s_ab.collisions < SNIFF14AB_COLL_MAX) {
            sniff14ab_coll_t *c = &s_ab.coll[s_ab.collisions];
            c->time = time;
            c->len = MIN(len, SNIFF14AB_COLL_BYTES);
            memcpy(c->data, data, c->len);
            memcpy(c->mask, s_ab.mask, sizeof(c->mask));
        }
        s_ab.collisions++;
    }
}

static void sniff14ab_print_collisions(void) {
    for (uint32_t i = 0; i < MIN(s_ab.collisions, SNIFF14AB_COLL_MAX); i++) {
        const sniff14ab_coll_t *c = &s_ab.coll[i];
        uint8_t zero[SNIFF14AB_COLL_BYTES] = {0};
        uint8_t bits = 0;
        for (uint8_t j = 0; j < c->len; j++) {
            zero[j] = c->data[j] & ~c->mask[j];
            for (uint8_t k = 0; k < 8; k++) {
                bits += (c->mask[j] >> k) & 1;
            }
        }
        Dbprintf("  Collision at %u, %u bits differ", c->time, bits);
        Dbprintf("    all 1.. %*D", c->len, c->data, " ");
        Dbprintf("    all 0.. %*D", c->len, zero, " ");
        Dbprintf("    mask... %*D", c->len, c->mask, " ");
    }
}

static void sniff14ab_card_b_reset(sniff14ab_card_b_t *h) {
    h->len = 0;
    h->shift = 0;
    h->bits = 0;
    h->quiet = 0;
    h->state = 0;
}

// one bit that ended at t, true when a frame is complete
static RAMFUNC bool sniff14ab_card_b_bit(sniff14ab_card_b_t *h, uint8_t bit, uint32_t t) {
    h->quiet = 0;
    h->last = t;
    if (h->bits == 0) {
        h->first = t;
    }
    h->shift = (h->shift >> 1) | (bit ? 0x200 : 0);
    if (++h->bits < 10) {
        return false;
    }

    uint16_t c = h->shift;
    h->bits = 0;
    h->shift = 0;

    if (c == 0) {
        if (h->state == 3 && h->len) {
            h->state = 0;
            return true;                // EOF
        }
        h->state = 3;                   // SOF
        h->start = h->first;
        h->len = 0;
        return false;
    }
    if (h->state != 3 || (c & 0x200) == 0 || (c & 0x001)) {
        h->state = 0;                   // no character
        h->len = 0;
        return false;
    }
    if (h->len < MAX_FRAME_SIZE) {
        h->output[h->len++] = (c >> 1) & 0xFF;
    }
    return false;
}

// the bits of a word: a 1, then up to 5 bits, right aligned
static uint8_t sniff14ab_bits(uint8_t q) {
    uint8_t n = 5;
    while (n && (q & (1 << n)) == 0) {
        n--;
    }
    return n;
}

static void sniff14ab_select(uint8_t type) {
    if (type != s_ab.type) {
        s_ab.type = type;
        s_ab.switches++;
    }
    s_ab.tag_active = false;
}

// Notice higher bit rates being asked for, a PPS (type A) or an ATTRIB (type B): they are not followed
static void sniff14ab_nego_reader(const uint8_t *d, uint16_t len, uint8_t type) {
    bool fast = false;
    if (type == SNIFF14AB_A) {
        // PPSS, PPS0 with PPS1 following, PPS1: DSI (card) and DRI (reader)
        fast = (len == 5 && (d[0] & 0xF0) == ISO14443A_CMD_PPS && d[1] == 0x11 && (d[2] & 0x0F) && check_crc(CRC_14443_A, d, len));
    } else {
        // Param 2: b8 b7 card to reader, b6 b5 reader to card
        fast = (len >= 11 && d[0] == ISO14443B_ATTRIB && (d[6] & 0xF0) && check_crc(CRC_14443_B, d, len));
    }
    s_ab.rate_changes += fast;
}

static void sniff14ab_ub_reset(void) {
    s_ab.ub.state = UB_IDLE;
    s_ab.ub.len = 0;
}

// One sample of the type B reader, t: its number. True when a frame is complete
static RAMFUNC bool sniff14ab_ub_sample(uint8_t bit, uint32_t t) {
    sniff14ab_ub_t *u = &s_ab.ub;

    switch (u->state) {
        case UB_IDLE:
            if (bit == 0) {
                u->state = UB_SOF_LOW;
                u->start = t;
            }
            return false;

        case UB_SOF_LOW: {
            const uint32_t low = t - u->start;
            if (bit) {
                // 10 to 11 etu, the slicer moves the edges a little
                u->state = (low >= 37 && low <= 48) ? UB_GAP : UB_IDLE;
                u->pos = 0;
                u->len = 0;
            } else if (low > 50) {
                u->state = UB_IDLE;
            }
            return false;
        }

        case UB_GAP:
            if (bit) {
                // SOF high 2 to 3 etu, EGT up to 6
                if (++u->pos > 27) {
                    u->state = UB_IDLE;
                }
            } else {
                u->state = UB_CHAR;
                u->pos = 0;
                u->bits = 0;
                u->shift = 0;
            }
            return false;

        case UB_EOF:
            // to the end of the low, the times count from there. 10 to 11 etu, 9.5 are over
            if (bit || ++u->pos == 8) {
                u->state = UB_IDLE;
                return true;
            }
            return false;

        default:
            break;
    }

    if (++u->pos == 2) {
        u->shift = (u->shift >> 1) | (bit ? 0x200 : 0);
        u->bits++;
    }
    u->pos &= 3;
    if (u->bits < 10) {
        return false;
    }

    if ((u->shift & 0x200) && (u->shift & 0x001) == 0) {
        if (u->len < MAX_FRAME_SIZE) {
            u->output[u->len++] = (u->shift >> 1) & 0xFF;
        }
        u->state = UB_GAP;
        u->pos = 0;
        return false;
    }
    u->state = UB_IDLE;
    if (u->shift == 0) {
        if (u->len) {
            u->state = UB_EOF;
            u->pos = 0;
            return false;
        }
        // the first character cannot be one: a step of the field was taken for the SOF, this is it
        u->state = UB_SOF_LOW;
        u->start = t - 38;
    }
    return false;
}

static bool sniff14ab_is_poll_a(const tUart14a *ua) {
    if (ua->len == 1) {
        return (ua->bitCount == 7) && (ua->output[0] == ISO14443A_CMD_REQA || ua->output[0] == ISO14443A_CMD_WUPA);
    }
    return (ua->len > 2) && (ua->output[0] == ECP_HEADER) && check_crc(CRC_14443_A, ua->output, ua->len);
}

static bool sniff14ab_is_poll_b(const uint8_t *d, int len) {
    return (len > 2) && (d[0] == ISO14443B_REQB || d[0] == ECP_HEADER) && check_crc(CRC_14443_B, d, len);
}

// a type B reader sample, half: which of the two in the word. Returns false when the trace is full
// A type B frame of the reader began, with a whole SOF: its characters look like an ACK / NAK of a card
static RAMFUNC bool sniff14ab_no_ack(uint16_t len) {
    return len == 1 && s_ab.ub.state >= UB_GAP;
}

static RAMFUNC bool sniff14ab_reader_b(uint8_t bit, uint32_t half) {
    sniff14ab_ub_t *u = &s_ab.ub;
    const uint32_t t = s_ab.words * 2 + half;
    if (sniff14ab_ub_sample(bit, t) == false) {
        return true;
    }

    bool res = true;
    if (sniff14ab_is_poll_b(u->output, u->len)) {
        // also ends a card answer that never finished
        sniff14ab_select(SNIFF14AB_B);
    }

    if (s_ab.type == SNIFF14AB_B && s_ab.tag_active == false) {
        res = LogTrace(u->output, u->len, u->start * (SNIFF14AB_WORD / 2), t * (SNIFF14AB_WORD / 2), NULL, true);
        s_ab.frames_b++;
        sniff14ab_nego_reader(u->output, u->len, SNIFF14AB_B);
    } else {
        s_ab.ignored++;
    }
    sniff14ab_ub_reset();
    return res;
}

// The card side of a type B word. Returns false when the trace is full
static RAMFUNC bool sniff14ab_card_b(uint16_t w) {

    bool res = true;
    const uint32_t t = s_ab.words * SNIFF14AB_WORD;

    uint8_t q = w & 0x3F;
    uint8_t n = sniff14ab_bits(q);
    bool done = false;
    bool cut = false;
    for (int i = n - 1; i >= 0 && done == false; i--) {
        done = sniff14ab_card_b_bit(&s_ab.tx, (q >> i) & 1, t + SNIFF14AB_WORD - i * SNIFF14AB_ETU);
    }
    if (n == 0 && (s_ab.tx.state || s_ab.tx.bits) && ++s_ab.tx.quiet == 14) {
        // the subcarrier went off without an EOF
        done = (s_ab.tx.state == 3 && s_ab.tx.len > 0);
        cut = done;
        if (done == false) {
            s_ab.fragments++;
            sniff14ab_card_b_reset(&s_ab.tx);
        }
    }
    if (done) {
        res &= LogTrace(s_ab.tx.output, s_ab.tx.len, s_ab.tx.start - SNIFF14AB_ETU, cut ? s_ab.tx.last : t + SNIFF14AB_WORD, NULL, false);
        s_ab.frames_b++;
        sniff14ab_card_b_reset(&s_ab.tx);
    }
    return res;
}

// the reader sends: the next slots teach the noise again
static void sniff14ab_soft_reset(void) {
    s_ab.sa.state = 0;
    s_ab.sa.learned = 0;
    s_ab.sa.noise = 0;
}

static void sniff14ab_soft_begin(uint32_t first) {
    sniff14ab_soft_t *a = &s_ab.sa;
    a->state = 2;
    a->start = first;
    a->next = first + 16;       // the start bit is taken for granted
    a->bits = 0;
    a->shift = 0;
    a->par = 0;
    a->len = 0;
    a->rest = 0;
    a->drift = 0;
    memset(s_ab.mask, 0, sizeof(s_ab.mask));
}

#define SOFT(n) (a->ring[(n) & (SOFT_RING - 1)])

// one slot, true when an answer is complete
static RAMFUNC bool sniff14ab_soft_slot(uint8_t amp) {
    // 16 * sqrt(2) ^ n
    static const uint16_t lin[16] = {16, 23, 32, 45, 64, 91, 128, 181, 256, 362, 512, 724, 1024, 1448, 2048, 2896};
    sniff14ab_soft_t *a = &s_ab.sa;
    const uint16_t v = lin[amp];
    SOFT(a->slot) = v;
    const uint32_t n = a->slot++;       // this one

    if (a->state == 0) {
        // no answer within 1172 cycles of the last pause, the reader is active for 256 after it
        a->noise = MAX(a->noise, v);
        // what is left of the pauses fades meanwhile
        if (a->learned == 24) {
            a->noise = 0;
        }
        if (++a->learned >= 46) {
            a->state = 1;
        }
        return false;
    }

    if (a->state == 1) {
        // the start bit: four slots with the subcarrier, then four without
        if (a->learned < 0xFFF0) {
            a->learned++;
        }
        const uint32_t on = SOFT(n - 7) + SOFT(n - 6) + SOFT(n - 5) + SOFT(n - 4);
        const uint32_t off = SOFT(n - 3) + SOFT(n - 2) + SOFT(n - 1) + v;
        const uint32_t before = SOFT(n - 8) + SOFT(n - 9);
        // a 0 follows with its second half on, a 1 with its first: slot n may be either edge
        if (on < 4 * 45 || on < 6 * a->noise || 2 * off > on || 4 * before > on) {
            return false;
        }
        // the grid: the first slot can be the tail of an edge, then the one after the fourth holds the rest of it
        uint32_t first = n - 7;
        if (SOFT(n - 3) > SOFT(n - 7)) {
            first++;
        }
        a->level = on;
        sniff14ab_soft_begin(first);
        return false;
    }

    // a bit is judged with one slot to spare, for the drift
    if (n < a->next) {
        return false;
    }
    const uint32_t b = a->next - 8;
    const uint32_t h1 = SOFT(b) + SOFT(b + 1) + SOFT(b + 2) + SOFT(b + 3);
    const uint32_t h2 = SOFT(b + 4) + SOFT(b + 5) + SOFT(b + 6) + SOFT(b + 7);
    const uint32_t hi = MAX(h1, h2);
    const uint32_t lo = MIN(h1, h2);

    if (3 * hi < a->level) {
        // no subcarrier in either half
        a->state = 1;
        a->rest = a->bits;
        if (a->bits) {
            if (a->len < MAX_FRAME_SIZE) {
                a->output[a->len++] = (a->shift >> (9 - a->bits)) & 0xFF;
                a->par <<= 1;
                a->bits = 0;
                a->parity[(a->len - 1) >> 3] = a->par << ((8 - (a->len & 7)) & 7);
            }
        } else if (a->len & 7) {
            a->parity[a->len >> 3] = a->par << (8 - (a->len & 7));
        }
        // 1 .. 3 bits are noise, an ACK has 4
        const bool frame = a->len > 1 || a->rest > 3 || (a->len == 1 && a->rest == 0);
        s_ab.fragments += (frame == false);
        return frame;
    }

    // both halves: two cards that differ here. A second card a third as strong still shows
    const bool both = (3 * lo > 2 * hi);
    const bool one = both || (h1 > h2);
    if (both && a->bits < 8 && a->len < SNIFF14AB_COLL_BYTES) {
        s_ab.mask[a->len] |= (1 << a->bits);
    }
    a->level += ((int32_t)hi - a->level) / 8;

    a->shift = (a->shift >> 1) | (one ? 0x100 : 0);
    if (++a->bits == 9) {
        if (a->len < MAX_FRAME_SIZE) {
            a->output[a->len++] = a->shift & 0xFF;
            a->par = (a->par << 1) | (a->shift >> 8);
            if ((a->len & 7) == 0) {
                a->parity[(a->len >> 3) - 1] = a->par;
                a->par = 0;
            }
        }
        a->bits = 0;
        a->shift = 0;
    }

    // the edge in the middle of the bit: early when it shows in the slot before, late in the one after
    if (both == false) {
        int32_t e = one ? (int32_t)SOFT(b + 2) - SOFT(b + 3) - SOFT(b + 4)
                    : (int32_t)SOFT(b + 3) + SOFT(b + 4) - SOFT(b + 5);
        // in parts of a slot, 64 is a whole one
        e = (e * 256) / (int32_t)(hi + 1);
        a->drift += (e - a->drift) / 8;
        if (a->drift > 40) {
            a->next--;
            a->drift -= 64;
        } else if (a->drift < -40) {
            a->next++;
            a->drift += 64;
        }
    }
    a->next += 8;
    return false;
}

// v: 8 x the swing of the subcarrier, in 10 bit ADC steps
static void sniff14ab_level_add(uint32_t v, uint8_t idx) {
    if (s_ab.lv_cnt[idx] == 0 || v < s_ab.lv_min[idx]) {
        s_ab.lv_min[idx] = v;
    }
    s_ab.lv_max[idx] = MAX(s_ab.lv_max[idx], v);
    s_ab.lv_sum[idx] += v;
    s_ab.lv_cnt[idx]++;
}

// The amplitude of a card's answer, two bits a word: 01, exponent, mantissa.
// Between answers 10: the ADC was at its rail. Returns true for that
static bool sniff14ab_level(uint8_t sym, uint8_t idx) {
    if (s_ab.lv_n == 0) {
        if (sym == 1) {
            s_ab.lv_n = 4;
            s_ab.lv = 0;
        }
        return sym == 2;
    }
    s_ab.lv = (s_ab.lv << 2) | sym;
    if (--s_ab.lv_n == 0) {
        // half of |I| + |Q| over 16 samples of a square wave
        sniff14ab_level_add(((16 + (s_ab.lv & 0x0F)) << (s_ab.lv >> 4)) >> 4, idx);
    }
    return false;
}

// Is the ADC still at its rail when a card may answer, 1100 cycles after the reader?
static RAMFUNC void sniff14ab_pinned(uint16_t w, uint8_t type, bool pinned) {
    const bool idle = (type == SNIFF14AB_A) ? ((w >> 12) == 0x0F) : ((w & 0x0C00) == 0x0C00);
    if (idle == false) {
        s_ab.idle = 0;
        return;
    }
    if (s_ab.idle > SNIFF14AB_ANSWER) {
        return;
    }
    if (s_ab.idle++ == SNIFF14AB_ANSWER) {
        s_ab.waits++;
        if (pinned) {
            s_ab.waits_pinned++;
            LED_D_ON();
        } else {
            LED_D_OFF();
        }
    }
}

// Process one word from the FPGA. Returns false when the trace is full
static RAMFUNC bool sniff14ab_word(uint16_t w) {

    // two words a period for a type A card
    bool soft = false;
    uint16_t w2 = 0;
    if (s_ab.have_first) {
        w2 = w;
        w = s_ab.first;
        s_ab.have_first = false;
        soft = true;
    } else if ((w & 0x03F8) == 0x0208) {
        s_ab.first = w;
        s_ab.have_first = true;
        return true;
    }

    bool res = true;

    uint8_t type = SNIFF14AB_B;
    bool pinned = false;
    if (soft) {
        type = SNIFF14AB_A;
        pinned = (w & 1);
    } else if (((w >> 5) & 0x1F) == 0x10) {
        type = (w & 0x10) ? SNIFF14AB_A : SNIFF14AB_NONE;
    }

    // the FPGA switched. SNIFF14AB_NONE only comes before the first polling command
    if (type != s_ab.type && type != SNIFF14AB_NONE) {
        sniff14ab_select(type);
    }

    if (type == SNIFF14AB_B) {
        pinned = sniff14ab_level((w >> 6) & 0x03, 1);
        res &= sniff14ab_card_b(w);
    }
    if (type == SNIFF14AB_A || type == SNIFF14AB_B) {
        sniff14ab_pinned(w, type, pinned);
    }

    // ---- Reader. Both types are always listened to: a polling command has to get
    //      through whatever the card side is doing, a card can time out, be halted
    //      or lose the field in the middle of an answer
    res &= sniff14ab_reader_b((w >> 11) & 0x01, 0);
    res &= sniff14ab_reader_b((w >> 10) & 0x01, 1);
    if (s_ab.type != SNIFF14AB_B || s_ab.tag_active == false) {
        s_ab.reader_b_active = (s_ab.ub.state > UB_SOF_LOW);
    }

    // the type A reader decoder takes two words at a time
    if (s_ab.words & 1) {

        // start of the pair, in units of 16 carrier cycles
        const uint32_t now_a = (s_ab.words - 1) * (SNIFF14AB_WORD / 16);

        tUart14a *ua = GetUart14a();
        if (MillerDecoding(((s_ab.prev >> 8) & 0xF0) | (w >> 12), now_a)) {

            if (sniff14ab_is_poll_a(ua)) {
                sniff14ab_select(SNIFF14AB_A);
            }

            if (s_ab.type == SNIFF14AB_A && s_ab.tag_active == false) {
                sniff14ab_nego_reader(ua->output, ua->len, SNIFF14AB_A);
                res &= LogTrace(ua->output, ua->len,
                                ua->startTime * 16 - DELAY_READER_AIR2ARM_AS_SNIFFER,
                                ua->endTime * 16 - DELAY_READER_AIR2ARM_AS_SNIFFER,
                                ua->parity, true);
                s_ab.frames_a++;
            } else {
                s_ab.ignored++;
            }
            Uart14aReset();
        }
        if (s_ab.type != SNIFF14AB_A || s_ab.tag_active == false) {
            s_ab.reader_a_active = (ua->state != STATE_14A_UNSYNCD);
        }
    }

    // ---- Card, type A. The word may still be of the other type
    if (type == SNIFF14AB_A && s_ab.type == SNIFF14AB_A) {

        if (soft == false) {
            // the reader sends
            sniff14ab_soft_reset();
            s_ab.tag_active = false;
        } else {
            sniff14ab_soft_t *a = &s_ab.sa;
            for (int i = 12; i >= 0; i -= 4) {
                if (sniff14ab_soft_slot((w2 >> i) & 0x0F) == false) {
                    continue;
                }
                if (sniff14ab_no_ack(a->len)) {
                    s_ab.fragments++;
                    continue;
                }
                const uint32_t bits = a->len * 9 - (a->rest ? 9 - a->rest : 0);
                const uint32_t end = (s_ab.words + 1) * SNIFF14AB_WORD - i * 4 - ((a->slot - a->next + 8) * 16);
                const uint32_t start = end - (a->next - 8 - a->start) * 16;
                sniff14ab_store_collision(a->output, a->len, start);
                res &= LogTrace(a->output, a->len, start, start + bits * 128 + 64 + 128, a->parity, false);
                s_ab.frames_a++;
                sniff14ab_level_add(a->level / 7, 0);      // to the unit of the others, by simulation
            }
            s_ab.tag_active = (a->state == 2);
        }
    }

    s_ab.prev = w;
    s_ab.words++;
    return res;
}

int SniffIso14443ab(void) {

    LEDsoff();

    if (Pm5SniffImgLoadAB() == false) {
        DbpString(_RED_("The combined A/B sniffer FPGA image did not load"));
        return PM3_EIO;
    }
    Pm5SniffImgKeep(true);
    FpgaDownloadAndGo(FPGA_BITSTREAM_HF);
    Pm5SniffImgKeep(false);

    BigBuf_free();
    BigBuf_Clear_ext(false);
    clear_trace();
    set_tracing(true);

    uint8_t *cmd_a = BigBuf_calloc(MAX_FRAME_SIZE);
    uint8_t *cmd_a_par = BigBuf_calloc(MAX_PARITY_SIZE);
    uint8_t *resp_a = BigBuf_calloc(MAX_FRAME_SIZE);
    uint8_t *resp_a_par = BigBuf_calloc(MAX_PARITY_SIZE);
    uint8_t *cmd_b = BigBuf_calloc(MAX_FRAME_SIZE);
    uint8_t *resp_b = BigBuf_calloc(MAX_FRAME_SIZE);
    dmabuf16_t *dma = get_dma16();

    if (cmd_a == NULL || cmd_a_par == NULL || resp_a == NULL || resp_a_par == NULL ||
            cmd_b == NULL || resp_b == NULL || dma->buf == NULL) {
        if (g_dbglevel >= DBG_ERROR) DbpString("Sniff 14a/b: failed to allocate buffers");
        BigBuf_free();
        return PM3_EMALLOC;
    }

    memset(&s_ab, 0, sizeof(s_ab));
    Uart14aInit(cmd_a, MAX_FRAME_SIZE, cmd_a_par);
    s_ab.sa.output = resp_a;
    s_ab.sa.parity = resp_a_par;
    s_ab.ub.output = cmd_b;
    s_ab.tx.output = resp_b;

    SetAdcMuxFor(ADC_MUXSEL_HIPKD);
    FpgaWriteConfWord(FPGA_MAJOR_MODE_HF_ISO14443AB);
    SpinDelay(50);
    FpgaSetupSsc(FPGA_MAJOR_MODE_HF_ISO14443AB);

    if (FpgaSetupSscRxDmaRepeat((uint8_t *)dma->buf, DMA_BUFFER_SIZE) == false) {
        if (g_dbglevel >= DBG_ERROR) DbpString("FpgaSetupSscRxDmaRepeat failed. Exiting");
        switch_off();
        return PM3_EIO;
    }

    int res = PM3_SUCCESS;
    uint16_t *upTo = dma->buf;
    uint32_t start = GetTickCount();
    LED_A_ON();

    for (;;) {

        int behind_by = ((uint16_t *)FPGA_SSC_DMA_RX_Current_Address() - upTo) & (DMA_BUFFER_SIZE - 1);
        if (behind_by < 1) {
            // `hw fpga config` put another image into the SRAM: it sends nothing at all
            if (s_ab.words == 0 && GetTickCountDelta(start) > 500) {
                DbpString(_RED_("No data from the FPGA") ", its image lacks the combined A/B sniffer");
                res = PM3_ENOTIMPL;
                break;
            }
            continue;
        }

        if (sniff14ab_word(*upTo) == false) {
            DbpString("Trace full");
            break;
        }
        upTo++;

        // we have read all of the DMA buffer content
        if (upTo >= dma->buf + DMA_BUFFER_SIZE) {
            upTo = dma->buf;

            if (FPGA_SSC_DMA_RX_Done()) {
                FPGA_SSC_DMA_RX_Refresh_Repeat(dma->buf, DMA_BUFFER_SIZE);
                WDT_HIT();

                // USB only while neither side is mid-frame
                if (BUTTON_PRESS() ||
                        ((s_ab.reader_a_active == false) && (s_ab.reader_b_active == false) && (s_ab.tag_active == false) &&
                         (usb_read_ng_has_buffered_data() || data_available_fast()) && data_available())) {
                    DbpString("Sniff stopped");
                    break;
                }
            }
        }
    }

    FpgaDisableTracing();
    switch_off();

    Dbprintf("  Type A frames.......... " _YELLOW_("%u"), s_ab.frames_a);
    Dbprintf("  Type B frames.......... " _YELLOW_("%u"), s_ab.frames_b);
    Dbprintf("  Type A collisions...... %u", s_ab.collisions);
    sniff14ab_print_collisions();
    for (uint8_t i = 0; i < 2; i++) {
        if (s_ab.lv_cnt[i]) {
            Dbprintf("  Type %c card level...... min %u avg %u max %u ADC steps ( %u answers )", 'A' + i,
                     s_ab.lv_min[i] / 8, s_ab.lv_sum[i] / s_ab.lv_cnt[i] / 8, s_ab.lv_max[i] / 8, s_ab.lv_cnt[i]);
        }
    }
    // the card frames of A and B have a level each
    const uint32_t answers = s_ab.lv_cnt[0] + s_ab.lv_cnt[1];
    Dbprintf("  Commands............... %u, %u with an answer", s_ab.waits, answers);
    if (s_ab.waits_pinned * 20 > s_ab.waits) {
        Dbprintf(_YELLOW_("  Signal too strong") ", at the limit of the ADC in %u of %u places for an answer. Move the antenna away from the reader", s_ab.waits_pinned, s_ab.waits);
    }
    for (uint8_t i = 0; i < 2; i++) {
        if (s_ab.lv_cnt[i] && s_ab.lv_sum[i] / s_ab.lv_cnt[i] / 8 < SNIFF14AB_WEAK) {
            Dbprintf(_YELLOW_("  Type %c card too weak") ", answers get lost. Move the antenna closer to the card", 'A' + i);
        }
    }
    if (answers == 0 && s_ab.waits > 5) {
        DbpString(_YELLOW_("  No card seen") ", if there was one the antenna has to be closer to it");
    }
    if (s_ab.rate_changes) {
        Dbprintf(_YELLOW_("  Higher bit rates asked for %u times, not followed"), s_ab.rate_changes);
    }
    if (s_ab.fragments) {
        Dbprintf("  Card fragments......... %u ( noise before an answer, EMD )", s_ab.fragments);
    }
    Dbprintf("  Type switches.......... %u", s_ab.switches);
    Dbprintf("  Ignored reader frames.. %u", s_ab.ignored);
    Dbprintf("  Trace length........... " _YELLOW_("%u"), BigBuf_get_traceLen());
    return res;
}

#endif
