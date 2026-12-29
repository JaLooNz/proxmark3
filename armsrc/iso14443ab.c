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
#include "felica_sniff.h"
#include "fpga_apis.h"
#include "fpga_loader.h"
#include "iso14443a.h"
#include "iso14443ab_miller.h"
#include "pm5_sniff_hbr.h"
#include "pm5_sniffimg.h"
#include "protocols.h"
#include "sniff_field.h"
#include "sniff_live.h"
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
#define SNIFF14AB_C       3     // FeliCa, felica_sniff.c

// carrier cycles
#define SNIFF14AB_WORD    64
#define SNIFF14AB_ETU     128
// the answer to a PPS or an ATTRIB is over by then, words after the command. The reader's next command is not there yet
#define SNIFF14AB_NEGO_A  94
#define SNIFF14AB_NEGO_B  195
#define SNIFF14AB_ANSWER  17    // words after the reader, no card answers before
#define SNIFF14AB_TAG_A_DELAY (3 + 14 + 8)  // as DELAY_TAG_AIR2ARM_AS_SNIFFER in iso14443a.c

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
    uint32_t noise;             // sum of the first of them, then the mean of four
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
    uint8_t low;                // amplitudes up to this can't make a start bit
    uint32_t need;              // four slots with less than this are no start bit
    bool many;                  // the command was for all cards, two may answer at once
    bool split;                 // it has a part of the UID that ends within a byte, the answer has the rest
    uint8_t *output;
    uint8_t *parity;
} sniff14ab_soft_t;

typedef struct {
    uint32_t time;
    uint8_t len;
    uint8_t data[SNIFF14AB_COLL_BYTES];     // as logged, a collided bit reads 1
    uint8_t mask[SNIFF14AB_COLL_BYTES];     // the collided bits
} sniff14ab_coll_t;

// Type B characters above 106 kbit/s, from bits. SOF, characters of start bit, 8 bits LSB first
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
} sniff14ab_hbr_b_t;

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
    uint8_t rate_tag;           // 0 = 106, 1 = 212, 2 = 424, 3 = 848 kbit/s
    uint8_t rate_rdr;
    bool have_first;            // the first of two words is in s_ab.first
    bool two;                   // the last one was the second of two
    uint16_t next;              // word of the DMA buffer to read
    uint16_t dma_at;            // where the DMA was, to notice when it goes round
    uint32_t behind;            // words it is ahead, more than the buffer has if it overtook us
    uint32_t most_behind;
    uint32_t overruns;          // times it did
    uint32_t overrun_words;
    uint32_t overrun_periods;   // estimated, of 64 carrier cycles
    uint16_t first;
    int16_t nego;               // rates asked for: bits 3:2 reader, 1:0 card, -1 none
    uint8_t nego_id;            // PPSS or CID the card has to answer with
    uint32_t nego_at;           // word they were asked for at
    bool guess;                 // in use, but the card's answer did not come through and nothing proved them yet
    uint32_t guesses;
    uint32_t guess_wrong;
    bool nego_set;              // send them to the FPGA
    bool hbr_seen;              // the FPGA uses them
    uint8_t lv_n;               // level symbols to come
    uint8_t lv;
    uint32_t lv_cnt[2];         // answers with a level, type A and B
    uint32_t lv_sum[2];
    uint32_t lv_min[2];
    uint32_t lv_max[2];
    uint32_t lv_told[2];        // lv_cnt and lv_sum at the last live packet
    uint32_t lv_sum_told[2];
    uint8_t idle;               // words since the reader sent
    uint32_t waits;             // times a card could answer
    uint32_t waits_pinned;      // and the ADC was at its rail
    uint32_t rate_changes;
    sniff14ab_hbr_b_t rx;       // type B reader
    sniff14ab_hbr_b_t tx;       // type B card
    miller_fast_t mh;           // type A reader
    tBpskHbr bh;                // type A card
    uint32_t fragments;     // of cards, too short for a frame: noise before an answer (EMD)
    uint32_t frames_a;
    uint32_t frames_b;
    uint32_t switches;
    uint32_t ignored;       // reader frames of the type not selected
    uint32_t collisions;    // type A answers with bits modulated in both halves
    sniff14ab_coll_t coll[SNIFF14AB_COLL_MAX];
    uint8_t mask[SNIFF14AB_COLL_BYTES];     // of the answer being received
    uint16_t prev;          // word before this one
    felica_sniff_t fel;
    bool in_felica;             // the FPGA sends the bits of a FeliCa frame, type and rates are those of before
    uint8_t type;
    bool tag_active;
    bool reader_a_active;
    bool reader_b_active;
} s_ab;

// is a type A half bit modulated, the rule of the decoder: three or four of four samples
static bool sniff14ab_half(uint32_t v) {
    v &= 0x0F;
    return v == 0x07 || v == 0x0B || v == 0x0D || v == 0x0E || v == 0x0F;
}

// position: of the bit just decoded, before it went in
static void sniff14ab_note_collision(const tDemod14a *da, uint16_t pos_byte, uint16_t pos_bit) {
    if (pos_byte >= SNIFF14AB_COLL_BYTES || pos_bit > 7) {
        return;     // the parity bit collides too, no news
    }
    uint32_t v = da->twoBits >> da->syncBit;
    if (sniff14ab_half(v >> 4) && sniff14ab_half(v)) {
        s_ab.mask[pos_byte] |= (1 << pos_bit);
    }
}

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

static void sniff14ab_hbr_b_reset(sniff14ab_hbr_b_t *h) {
    h->len = 0;
    h->shift = 0;
    h->bits = 0;
    h->quiet = 0;
    h->state = 0;
}

static void sniff14ab_hbr_reset(void) {
    sniff14ab_hbr_b_reset(&s_ab.rx);
    sniff14ab_hbr_b_reset(&s_ab.tx);
    MillerFastReset(&s_ab.mh);
    BpskHbrReset(&s_ab.bh);
}

// back to 106 kbit/s. The FPGA does so by itself on a polling command
static void sniff14ab_rate_106(void) {
    if (s_ab.rate_tag || s_ab.rate_rdr) {
        sniff14ab_hbr_reset();
    }
    s_ab.rate_tag = 0;
    s_ab.rate_rdr = 0;
    s_ab.hbr_seen = false;
    s_ab.nego = -1;
    s_ab.guess = false;
    s_ab.nego_set = false;
}

// one bit that ended at t, true when a frame is complete
static RAMFUNC bool sniff14ab_hbr_b_bit(sniff14ab_hbr_b_t *h, uint8_t bit, uint32_t t) {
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
    // every polling command comes at 106 kbit/s, both sides start over
    sniff14ab_rate_106();
    if (type != s_ab.type) {
        s_ab.type = type;
        s_ab.switches++;
        // half a character of a type B card would go on when type B comes back
        sniff14ab_hbr_b_reset(&s_ab.tx);
    }
    s_ab.tag_active = false;
    Demod14aReset();
}

// Watch for the bit rates being negotiated: a PPS (type A) or an ATTRIB (type B), and its answer
static void sniff14ab_nego_reader(const uint8_t *d, uint16_t len, uint8_t type) {
    s_ab.nego = -1;
    s_ab.nego_at = s_ab.words;
    if (type == SNIFF14AB_A) {
        // PPSS, PPS0 with PPS1 following, PPS1: DSI (card) and DRI (reader)
        if (len == 5 && (d[0] & 0xF0) == ISO14443A_CMD_PPS && d[1] == 0x11 && check_crc(CRC_14443_A, d, len)) {
            s_ab.nego = ((d[2] & 0x03) << 2) | ((d[2] >> 2) & 0x03);
            s_ab.nego_id = d[0];
        }
    } else if (len >= 11 && d[0] == ISO14443B_ATTRIB && check_crc(CRC_14443_B, d, len)) {
        // Param 2: b8 b7 card to reader, b6 b5 reader to card. Param 4: CID
        s_ab.nego = (((d[6] >> 4) & 0x03) << 2) | (d[6] >> 6);
        s_ab.nego_id = d[8] & 0x0F;
    }
}

static void sniff14ab_nego_use(bool guess) {
    s_ab.rate_rdr = (s_ab.nego >> 2) & 0x03;
    s_ab.rate_tag = s_ab.nego & 0x03;
    s_ab.nego = -1;
    s_ab.nego_set = true;
    s_ab.hbr_seen = false;
    s_ab.guess = guess;
    s_ab.guesses += guess;
    s_ab.rate_changes++;
    sniff14ab_hbr_reset();
    MillerFastSetRate(&s_ab.mh, s_ab.rate_rdr);
}

// A reader frame at 106 while a higher rate is set. If that was a guess and the frame is a good one, the card
// refused the change: true, back to 106
static bool sniff14ab_guess_wrong(const uint8_t *d, uint16_t len, uint8_t type) {
    if (s_ab.guess == false || s_ab.rate_rdr == 0 || type != s_ab.type || len < 3 ||
            check_crc((type == SNIFF14AB_A) ? CRC_14443_A : CRC_14443_B, d, len) == false) {
        return false;
    }
    sniff14ab_rate_106();
    s_ab.nego_set = true;
    s_ab.guess_wrong++;
    return true;
}

static void sniff14ab_nego_card(const uint8_t *d, uint16_t len, uint8_t type) {
    // a broken frame may be noise of the card, the answer still comes
    if (s_ab.nego < 0 || len < 3 || check_crc((type == SNIFF14AB_A) ? CRC_14443_A : CRC_14443_B, d, len) == false) {
        return;
    }
    bool ok;
    if (type == SNIFF14AB_A) {
        ok = (len == 3) && (d[0] == s_ab.nego_id);
    } else {
        ok = ((d[0] & 0x0F) == s_ab.nego_id);
    }
    if (ok && s_ab.nego) {
        sniff14ab_nego_use(false);
    }
    s_ab.nego = -1;
}

static void sniff14ab_guess_right(const uint8_t *d, uint16_t len, CrcType_t crc) {
    if (s_ab.guess && len > 2 && check_crc(crc, d, len)) {
        s_ab.guess = false;
    }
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

// do all cards answer to this? With other commands there is only one
static bool sniff14ab_is_for_all(const tUart14a *ua) {
    const uint8_t *d = ua->output;
    return sniff14ab_is_poll_a(ua) ||
           (ua->len > 1 && d[1] < 0x70 && (d[0] == ISO14443A_CMD_ANTICOLL_OR_SELECT ||
                                           d[0] == ISO14443A_CMD_ANTICOLL_OR_SELECT_2 || d[0] == ISO14443A_CMD_ANTICOLL_OR_SELECT_3));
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

    sniff14ab_guess_wrong(u->output, u->len, SNIFF14AB_B);
    if (s_ab.type == SNIFF14AB_B && s_ab.tag_active == false && s_ab.rate_rdr == 0) {
        res = LogTrace(u->output, u->len, u->start * (SNIFF14AB_WORD / 2), t * (SNIFF14AB_WORD / 2), NULL, true);
        s_ab.frames_b++;
        sniff14ab_nego_reader(u->output, u->len, SNIFF14AB_B);
    } else {
        s_ab.ignored++;
    }
    sniff14ab_ub_reset();
    return res;
}

// The second word of a period, above 106 kbit/s. Returns false when the trace is full.
// Also the card side of a type B word at 106. Sets *tag, the modulation of a type A card at 106
static RAMFUNC bool sniff14ab_word_hbr(uint16_t w2, bool type_b, uint8_t *tag) {

    bool res = true;
    const uint32_t t = s_ab.words * SNIFF14AB_WORD;

    if (type_b) {

        const uint32_t etu_rdr = SNIFF14AB_ETU >> s_ab.rate_rdr;
        const uint32_t etu_tag = SNIFF14AB_ETU >> s_ab.rate_tag;

        if (s_ab.rate_rdr) {
            uint8_t q = w2 >> 10;
            uint8_t n = sniff14ab_bits(q);
            bool done = false;
            for (int i = n - 1; i >= 0; i--) {
                done |= sniff14ab_hbr_b_bit(&s_ab.rx, (q >> i) & 1, t + SNIFF14AB_WORD - i * etu_rdr);
            }
            // characters come back to back or a few etu apart: a long gap loses the frame
            if (n == 0 && s_ab.rx.quiet < 32 && ++s_ab.rx.quiet == 32) {
                sniff14ab_hbr_b_reset(&s_ab.rx);
            }
            if (done) {
                res &= LogTrace(s_ab.rx.output, s_ab.rx.len, s_ab.rx.start - etu_rdr, t + SNIFF14AB_WORD, NULL, true);
                sniff14ab_guess_right(s_ab.rx.output, s_ab.rx.len, CRC_14443_B);
                s_ab.frames_b++;
                s_ab.tag_active = false;
                sniff14ab_hbr_b_reset(&s_ab.rx);
                sniff14ab_hbr_b_reset(&s_ab.tx);
            }
        }

        {
            uint8_t q = w2 & 0x3F;
            uint8_t n = sniff14ab_bits(q);
            bool done = false;
            bool cut = false;
            for (int i = n - 1; i >= 0 && done == false; i--) {
                done = sniff14ab_hbr_b_bit(&s_ab.tx, (q >> i) & 1, t + SNIFF14AB_WORD - i * etu_tag);
            }
            if (n == 0 && (s_ab.tx.state || s_ab.tx.bits) && ++s_ab.tx.quiet == 14) {
                // the subcarrier went off without an EOF
                done = (s_ab.tx.state == 3 && s_ab.tx.len > 0);
                cut = done;
                if (done == false) {
                    s_ab.fragments++;
                    sniff14ab_hbr_b_reset(&s_ab.tx);
                }
            }
            if (done) {
                res &= LogTrace(s_ab.tx.output, s_ab.tx.len, s_ab.tx.start - etu_tag, cut ? s_ab.tx.last : t + SNIFF14AB_WORD, NULL, false);
                s_ab.frames_b++;
                sniff14ab_nego_card(s_ab.tx.output, s_ab.tx.len, SNIFF14AB_B);
                sniff14ab_hbr_b_reset(&s_ab.tx);
            }
        }

    } else {

        const bool slot8 = (s_ab.rate_rdr == 3);
        const uint8_t lv = w2 >> 8;

        if (s_ab.tag_active) {
            // a card answers at 106, its subcarrier is no reader
            MillerFastReset(&s_ab.mh);
        } else if (s_ab.rate_rdr && s_ab.bh.state == 0) {
            bool done;
            if (slot8) {
                done = MillerFastDecode(&s_ab.mh, lv >> 4, t, 8);
                if (done == false) {
                    done = MillerFastDecode(&s_ab.mh, lv & 0x0F, t + 32, 8);
                }
            } else {
                done = MillerFastDecode(&s_ab.mh, lv & 0x0F, t, 16);
            }
            if (done) {
                uint32_t ls, le;
                MillerFastTimes(&s_ab.mh, &ls, &le);
                sniff14ab_guess_right(s_ab.mh.output, s_ab.mh.len, CRC_14443_A);
                res &= LogTrace(s_ab.mh.output, s_ab.mh.len, ls, le, s_ab.mh.parity, true);
                s_ab.frames_a++;
                MillerFastReset(&s_ab.mh);
                BpskHbrReset(&s_ab.bh);
                Demod14aReset();
            }
        }

        if (s_ab.rate_tag == 0) {
            *tag = w2 & 0x0F;
        } else if (s_ab.mh.active == false) {
            uint8_t q = w2 & 0x3F;
            int n = sniff14ab_bits(q);
            // the decoder takes up to two bits at a time, {valid, bit, valid, bit}
            do {
                uint8_t nib = 0;
                if (n > 0) {
                    nib = 0x08 | (((q >> (n - 1)) & 1) << 2);
                }
                if (n > 1) {
                    nib |= 0x02 | ((q >> (n - 2)) & 1);
                }
                n -= 2;
                if (BpskHbrDecode(&s_ab.bh, nib, t, 16)) {
                    uint32_t ls, le;
                    BpskHbrAirTimes(&s_ab.bh, s_ab.rate_tag, &ls, &le);
                    // the words count from another point here, by simulation
                    static const uint8_t late[4] RAMTABLE = {0, 92, 38, 46};
                    ls += late[s_ab.rate_tag];
                    le += late[s_ab.rate_tag];
                    res &= LogTrace(s_ab.bh.output, s_ab.bh.len, ls, le, s_ab.bh.parity, false);
                    s_ab.frames_a++;
                    BpskHbrReset(&s_ab.bh);
                    MillerFastReset(&s_ab.mh);
                }
            } while (n > 0);
        }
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

// 16 * sqrt(2) ^ n
static const uint16_t soft_lin[16] RAMTABLE = {16, 23, 32, 45, 64, 91, 128, 181, 256, 362, 512, 724, 1024, 1448, 2048, 2896};

// for the start bit, that has to be more than so many halves of the noise above it
static void sniff14ab_soft_wait(uint32_t halves) {
    sniff14ab_soft_t *a = &s_ab.sa;
    a->state = 1;
    a->need = MAX(4 * 45, a->noise + halves * a->noise / 2);
    // amplitudes that are too small for it, whatever comes with them: up to 7, for a test of four at once
    uint8_t low = 0;
    while (low < 7 && 4 * soft_lin[low + 1] < a->need) {
        low++;
    }
    a->low = low;
}

static inline __attribute__((always_inline)) uint32_t sniff14ab_over(uint32_t v, uint32_t noise) {
    return (v > noise) ? v - noise : 0;
}

// one slot, true when an answer is complete
static RAMFUNC bool sniff14ab_soft_slot(uint8_t amp) {
    sniff14ab_soft_t *a = &s_ab.sa;
    const uint16_t v = soft_lin[amp];
    SOFT(a->slot) = v;
    const uint32_t n = a->slot++;       // this one

    if (a->state == 0) {
        // no answer within 1172 cycles of the last pause, the reader is active for 256 after it
        a->noise += v;
        // what is left of the pauses fades meanwhile
        if (a->learned == 24) {
            a->noise = 0;
        }
        if (++a->learned >= 46) {
            a->noise = a->noise * 4 / 21;
            sniff14ab_soft_wait(3);
        }
        return false;
    }

    if (a->state == 1) {
        // the start bit: four slots with the subcarrier, then four without
        // most answers come early, noise has more time to look like one later
        if (a->learned < 256 && ++a->learned == 256) {
            sniff14ab_soft_wait(6);
        }
        const uint32_t sum = SOFT(n - 7) + SOFT(n - 6) + SOFT(n - 5) + SOFT(n - 4);
        // this runs for every slot of a silence: what is the case most of the time comes first
        if (sum < a->need) {
            return false;
        }
        const uint32_t on = sniff14ab_over(sum, a->noise);
        const uint32_t off = sniff14ab_over(4 * (SOFT(n - 2) + SOFT(n - 1) + v) / 3, a->noise);
        const uint32_t before = sniff14ab_over(SOFT(n - 8) + SOFT(n - 9), a->noise / 2);
        // a 0 follows with its second half on, a 1 with its first: slot n may be either edge
        if (2 * off > on || 4 * before > on) {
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
    const uint32_t h1 = sniff14ab_over(SOFT(b) + SOFT(b + 1) + SOFT(b + 2) + SOFT(b + 3), a->noise);
    const uint32_t h2 = sniff14ab_over(SOFT(b + 4) + SOFT(b + 5) + SOFT(b + 6) + SOFT(b + 7), a->noise);
    const uint32_t hi = MAX(h1, h2);
    const uint32_t lo = MIN(h1, h2);

    if (3 * hi < a->level) {
        // no subcarrier in either half
        sniff14ab_soft_wait((a->learned < 256) ? 3 : 6);
        // what fades after the last bit of a frame can look like a 1 more
        if (a->bits == 1 && a->len && a->split == false) {
            a->bits = 0;
            a->next -= 8;
        }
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

    // Both halves: two cards that differ here, and in the middle of the halves as well. A second card a third as strong still
    // shows. One card alone does it too, where its edges are not where they are looked for: then the stronger half counts
    bool two = a->many && a->len < SNIFF14AB_COLL_BYTES && 3 * lo > 2 * hi;
    if (two) {
        const uint32_t low = MIN(MIN(SOFT(b + 1), SOFT(b + 2)), MIN(SOFT(b + 5), SOFT(b + 6)));
        const uint32_t high = MAX(MAX(SOFT(b + 1), SOFT(b + 2)), MAX(SOFT(b + 5), SOFT(b + 6)));
        two = 3 * low > high;
    }
    const bool one = two || (h1 > h2);
    if (two && a->bits < 8) {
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
    if (two == false) {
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

// Four amplitudes of the card, the words of this period are in s_ab.words
static RAMFUNC bool sniff14ab_soft_word(uint16_t w2) {
    bool res = true;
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
        sniff14ab_nego_card(a->output, a->len, SNIFF14AB_A);
    }
    s_ab.tag_active = (a->state == 2);
    return res;
}

// Frames of type A and B that were not complete go, the type and the bit rates stay
static void sniff14ab_forget(void) {
    Uart14aReset();
    Demod14aReset();
    sniff14ab_ub_reset();
    sniff14ab_soft_reset();
    sniff14ab_hbr_reset();
}

// Process one word from the FPGA. Returns false when the trace is full
static RAMFUNC bool sniff14ab_word(uint16_t w) {

    // two words a period above 106 kbit/s
    bool hbr = false;
    uint16_t w2 = 0;
    s_ab.two = s_ab.have_first;
    if (s_ab.have_first) {
        w2 = w;
        w = s_ab.first;
        s_ab.have_first = false;
        hbr = true;
    } else if ((w & 0x03F8) == 0x0208) {
        s_ab.first = w;
        s_ab.have_first = true;
        return true;
    }

    bool res = true;
    const uint8_t i5 = (w >> 5) & 0x1F;
    const uint8_t q5 = w & 0x1F;

    uint8_t type = SNIFF14AB_B;
    uint8_t tag_a = 0;
    bool pinned = false;
    if (hbr) {
        // at 106 the bit tells something else, and it is type A only
        type = ((w & 0x0007) == 1) ? SNIFF14AB_B : SNIFF14AB_A;
        pinned = ((w & 0x0007) == 3);
        s_ab.hbr_seen |= ((w & 0x0006) == 0);
    } else if (i5 == 0x10) {
        type = (q5 & 0x10) ? SNIFF14AB_A : SNIFF14AB_NONE;
        tag_a = q5 & 0x0F;
    }

    if (hbr == false && (w & 0x0300) == 0x0100) {
        type = SNIFF14AB_C;
        res &= FelicaSniffWord(&s_ab.fel, w, s_ab.words * SNIFF14AB_WORD);
        if (s_ab.in_felica == false) {
            // what type A and B made of the preamble
            s_ab.in_felica = true;
            sniff14ab_forget();
        }
        s_ab.tag_active = true;
    } else if (s_ab.in_felica) {
        // type A or B goes on where it was, a frame cut short ends here
        while (s_ab.fel.active) {
            res &= FelicaSniffWord(&s_ab.fel, 1, s_ab.words * SNIFF14AB_WORD);
        }
        s_ab.in_felica = false;
        sniff14ab_forget();
        s_ab.tag_active = false;
    }

    // the FPGA switched. SNIFF14AB_NONE only comes before the first polling command
    if (type != s_ab.type && type != SNIFF14AB_NONE && type != SNIFF14AB_C) {
        sniff14ab_select(type);
    }

    const bool soft = hbr && ((w & 0x0006) == 0x0002);
    if (soft) {
        hbr = false;
    }
    if (hbr) {
        if (s_ab.rate_tag || s_ab.rate_rdr) {
            res &= sniff14ab_word_hbr(w2, type == SNIFF14AB_B, &tag_a);
        }
        // the type A decoders look back at the last word
        w = (w & 0xFFF0) | tag_a;
    } else if (s_ab.hbr_seen && type != SNIFF14AB_C) {
        // the FPGA saw a polling command and went back to 106 kbit/s
        sniff14ab_rate_106();
    }

    if (type != SNIFF14AB_NONE) {
        if (hbr) {
            pinned = sniff14ab_level((w2 >> 6) & 0x03, type == SNIFF14AB_B);
        } else if (type == SNIFF14AB_B) {
            pinned = sniff14ab_level((w >> 6) & 0x03, 1);
            res &= sniff14ab_word_hbr(w & 0x3F, true, &tag_a);
        }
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

    // the type A decoders take two words at a time
    const bool pair = (s_ab.words & 1);
    // start of the pair, in units of 16 carrier cycles
    const uint32_t now_a = (s_ab.words - 1) * (SNIFF14AB_WORD / 16);

    if (pair) {

        tUart14a *ua = GetUart14a();
        if (MillerDecoding(((s_ab.prev >> 8) & 0xF0) | (w >> 12), now_a)) {

            if (sniff14ab_is_poll_a(ua)) {
                sniff14ab_select(SNIFF14AB_A);
            }

            s_ab.sa.many = sniff14ab_is_for_all(ua);
            s_ab.sa.split = s_ab.sa.many && ua->len > 1 && (ua->output[1] & 0x07);

            sniff14ab_guess_wrong(ua->output, ua->len, SNIFF14AB_A);
            if (s_ab.type == SNIFF14AB_A && s_ab.tag_active == false && s_ab.rate_rdr == 0) {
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
            if (s_ab.tag_active == false) {
                Demod14aReset();
            }
        }
        if (s_ab.type != SNIFF14AB_A || s_ab.tag_active == false) {
            s_ab.reader_a_active = (ua->state != STATE_14A_UNSYNCD);
        }
    }

    // ---- Card, the selected type only. The word may still be of the other type
    if (type == SNIFF14AB_A && s_ab.type == SNIFF14AB_A && s_ab.rate_rdr == 0 && s_ab.rate_tag == 0) {

        if (soft == false) {
            // the reader sends
            sniff14ab_soft_reset();
            s_ab.tag_active = false;
        } else {
            res &= sniff14ab_soft_word(w2);
        }

    } else if (type == SNIFF14AB_A && s_ab.type == SNIFF14AB_A) {

        if (pair && s_ab.rate_tag == 0 && (s_ab.reader_a_active == false || s_ab.rate_rdr)) {

            tDemod14a *da = GetDemod14a();
            const bool receiving = (da->state != DEMOD_14A_UNSYNCD);
            const uint16_t pos_byte = da->len;
            const uint16_t pos_bit = da->bitCount;
            const bool done = ManchesterDecoding(((s_ab.prev & 0x0F) << 4) | tag_a, 0, now_a);

            if (receiving) {
                sniff14ab_note_collision(da, pos_byte, pos_bit);
            } else {
                memset(s_ab.mask, 0, sizeof(s_ab.mask));
            }

            if (done && sniff14ab_no_ack(da->len)) {
                s_ab.fragments++;
                Demod14aReset();
            } else if (done) {
                sniff14ab_store_collision(da->output, da->len, da->startTime * 16 - SNIFF14AB_TAG_A_DELAY);
                res &= LogTrace(da->output, da->len,
                                da->startTime * 16 - SNIFF14AB_TAG_A_DELAY,
                                da->endTime * 16 - SNIFF14AB_TAG_A_DELAY,
                                da->parity, false);
                s_ab.frames_a++;
                sniff14ab_nego_card(da->output, da->len, SNIFF14AB_A);
                // leave the reader side alone, it may be in the next command already
                Demod14aReset();
            }
            s_ab.tag_active = (da->state != DEMOD_14A_UNSYNCD);
        }

    }

    // no good answer to a PPS or an ATTRIB: most cards take the rates, and they are needed for the next command
    if (s_ab.nego > 0 && s_ab.tag_active == false && s_ab.tx.state == 0 &&
            s_ab.words - s_ab.nego_at > ((s_ab.type == SNIFF14AB_A) ? SNIFF14AB_NEGO_A : SNIFF14AB_NEGO_B)) {
        sniff14ab_nego_use(true);
    }

    s_ab.prev = w;
    s_ab.words++;
    return res;
}

// A type A reader is silent, most of the time. Its decoder stays in one state then, and only the card is left, and the type B reader:
// an answer of a type A card can look like one. Takes the words up to the
// first that needs more than that, from s_ab.next on, n at most. Returns how many, full: the trace has no room for an answer
static RAMFUNC uint32_t sniff14ab_silence(const uint16_t *buf, uint32_t n, bool *full) {
    sniff14ab_soft_t *a = &s_ab.sa;
    const tUart14a *ua = GetUart14a();
    if (s_ab.type != SNIFF14AB_A || s_ab.in_felica || s_ab.have_first || s_ab.rate_tag || s_ab.rate_rdr || s_ab.hbr_seen || s_ab.nego > 0 ||
            s_ab.nego_set || s_ab.idle <= SNIFF14AB_ANSWER || ua->state != STATE_14A_UNSYNCD || ua->fourBits != 0xFFFFFFFF) {
        return 0;
    }

    // two words a period: the type A reader at its idle level and the soft decoder in use, then four amplitudes
    const uint16_t *first = buf + s_ab.next;
    const uint16_t *end = first + (MIN(n, (uint32_t)(DMA_BUFFER_SIZE - s_ab.next)) & ~1);
    const uint16_t *p = first;
    while (p < end && (p[0] & 0xF3FE) == 0xF20A) {

        // no answer, and none that starts: the decoder only counts. The last amplitudes may still be part of something
        const uint16_t top = soft_lin[a->low];
        if (a->state == 1 && a->learned >= 256 && s_ab.ub.state == UB_IDLE && SOFT(a->slot - 1) <= top && SOFT(a->slot - 2) <= top && SOFT(a->slot - 3) <= top) {
            const uint32_t add = (7 - a->low) * 0x1111;
            const uint16_t *q = p;
            while (q < end && (q[0] & 0xFFFE) == 0xFE0A && (((q[1] + add) | q[1]) & 0x8888) == 0) {
                q += 2;
            }
            const uint32_t periods = (q - p) / 2;
            if (periods) {
                p = q;
                s_ab.words += periods;
                a->slot += 4 * periods;
                // the decoder looks back at nine
                for (uint32_t i = 0; i < MIN(periods, 3U); i++) {
                    const uint16_t w2 = p[-1 - 2 * (int)i];
                    for (uint32_t k = 0; k < 4; k++) {
                        SOFT(a->slot - 1 - 4 * i - k) = soft_lin[(w2 >> (4 * k)) & 0x0F];
                    }
                }
                continue;
            }
        }

        const uint32_t frames = s_ab.frames_a + s_ab.frames_b + s_ab.ignored;
        bool res = true;
        if (s_ab.ub.state != UB_IDLE || (p[0] & 0x0C00) != 0x0C00) {
            res &= sniff14ab_reader_b((p[0] >> 11) & 0x01, 0);
            res &= sniff14ab_reader_b((p[0] >> 10) & 0x01, 1);
            if (s_ab.type != SNIFF14AB_B || s_ab.tag_active == false) {
                s_ab.reader_b_active = (s_ab.ub.state > UB_SOF_LOW);
            }
        }
        if (s_ab.type == SNIFF14AB_A) {
            res &= sniff14ab_soft_word(p[1]);
        }
        *full = (res == false);
        s_ab.words++;
        p += 2;
        // a frame may change more, the type and the bit rates
        if (*full || frames != s_ab.frames_a + s_ab.frames_b + s_ab.ignored) {
            break;
        }
    }

    n = p - first;
    if (n) {
        s_ab.prev = p[-2];
        s_ab.two = true;
        s_ab.next += n;
        s_ab.behind -= n;
    }
    return n;
}

static void sniff14ab_hbr_init(uint8_t *cmd, uint8_t *cmd_par, uint8_t *resp, uint8_t *resp_par) {
    MillerFastInit(&s_ab.mh, cmd, cmd_par);
    BpskHbrInit(&s_ab.bh, resp, resp_par, MAX_FRAME_SIZE);
    s_ab.rx.output = cmd;
    s_ab.tx.output = resp;
    s_ab.nego = -1;
    s_ab.sa.output = GetDemod14a()->output;
    s_ab.sa.parity = GetDemod14a()->parity;
    sniff14ab_hbr_reset();
}

// The DMA overtook the decoders: the words in the buffer are of two rounds. All of them go, frames in progress as well
static void sniff14ab_overrun(void) {
    uint32_t n = s_ab.behind;
    uint32_t periods = n;
    // words came in twos, as far as we know all of the time
    if (s_ab.have_first || s_ab.two) {
        n -= (n + s_ab.have_first) & 1;     // the next one is the first of two again
        periods = (n + s_ab.have_first) / 2;
    }
    s_ab.next = (s_ab.next + n) & (DMA_BUFFER_SIZE - 1);
    s_ab.behind -= n;
    s_ab.have_first = false;
    s_ab.words += periods;
    s_ab.overruns++;
    s_ab.overrun_words += n;
    s_ab.overrun_periods += periods;

    Uart14aReset();
    Demod14aReset();
    sniff14ab_ub_reset();
    sniff14ab_hbr_reset();
    sniff14ab_soft_reset();
    s_ab.lv_n = 0;
    s_ab.reader_a_active = false;
    s_ab.reader_b_active = false;
    s_ab.tag_active = false;
}

// Words to read from s_ab.next on. at: where the DMA writes. To be called more than once a round, that takes it 1.2 ms or longer
static RAMFUNC uint32_t sniff14ab_behind(uint16_t at) {
    s_ab.behind += (at - s_ab.dma_at) & (DMA_BUFFER_SIZE - 1);
    s_ab.dma_at = at;
    // the DMA goes on while a few words are read, sniff14ab_run() asks every 8
    if (s_ab.behind >= DMA_BUFFER_SIZE - 16) {
        s_ab.most_behind = DMA_BUFFER_SIZE - 1;
        sniff14ab_overrun();
    } else {
        s_ab.most_behind = MAX(s_ab.most_behind, s_ab.behind);
    }
    return s_ab.behind;
}

// for the live frames
static void sniff14ab_signal(sniff_signal_t *s) {
    s->waits = s_ab.waits;
    s->pinned = s_ab.waits_pinned;
    for (uint8_t i = 0; i < 2; i++) {
        const uint32_t n = s_ab.lv_cnt[i] - s_ab.lv_told[i];
        s->level[i] = n ? MAX(1, MIN(255, (s_ab.lv_sum[i] - s_ab.lv_sum_told[i]) / n / 8)) : 0;
        s_ab.lv_told[i] = s_ab.lv_cnt[i];
        s_ab.lv_sum_told[i] = s_ab.lv_sum[i];
    }
}

// In RAM with all it calls for each word: from the flash behind the first 128 KB everything takes much longer, and so do jumps
// from there to here. Returns why it stopped
static RAMFUNC const char *sniff14ab_run(const uint16_t *buf, bool live, int *res) {
    const char *why = "";
    const uint32_t start = GetTickCount();
    uint32_t left = 0;          // words to read before the DMA is asked again, that takes a while

    for (;;) {

        if (left == 0) {
            // the address is one past the end for a moment
            left = sniff14ab_behind(((const uint16_t *)FPGA_SSC_DMA_RX_Current_Address() - buf) & (DMA_BUFFER_SIZE - 1));
            // the second word of a period comes soon
            if (left == 1 && s_ab.have_first == false && (buf[s_ab.next] & 0x03F8) == 0x0208) {
                left = 0;
                continue;
            }
            bool full = false;
            if (left > 1 && sniff14ab_silence(buf, MIN(left, 64), &full)) {
                left = 0;
                if (full) {
                    if (live == false) {
                        why = "Trace full";
                        break;
                    }
                    SniffLiveLost();
                }
                goto next;
            }
            // the second word of a period first: the short way needs both
            left = MIN(left, s_ab.have_first ? 1U : 8U);
        }
        if (left == 0) {
            // `hw fpga config` put another image into the SRAM: it sends nothing at all
            if (s_ab.words == 0 && GetTickCountDelta(start) > 500) {
                why = _RED_("No data from the FPGA") ", its image lacks the combined sniffer";
                *res = PM3_ENOTIMPL;
                break;
            }
            SniffFieldWatch(s_ab.words * SNIFF14AB_WORD);
            if (live) {
                SniffLivePump();
                if (SniffLiveHostGone()) {
                    why = "Sniff stopped, nobody takes the live frames";
                    break;
                }
            }
            continue;
        }
        if (sniff14ab_word(buf[s_ab.next]) == false) {
            if (live == false) {
                why = "Trace full";
                break;
            }
            SniffLiveLost();
        }
        s_ab.next++;
        s_ab.behind--;
        left--;

next:
        if (s_ab.nego_set) {
            s_ab.nego_set = false;
            // the reader may send 1172 carrier cycles after the answer, 86 us
            uint8_t lost = FpgaSendCommandFrameSync(FPGA_CMD_PM5_SNIFF_RATE, s_ab.rate_tag | (s_ab.rate_rdr << 2));
            s_ab.words += (lost + 1) & ~1;      // the type A decoders work on pairs
        }

        // we have read all of the DMA buffer content
        if (s_ab.next >= DMA_BUFFER_SIZE) {
            s_ab.next = 0;

            if (FPGA_SSC_DMA_RX_Done()) {
                FPGA_SSC_DMA_RX_Done_Clear();
                WDT_HIT();

                // USB only while neither side is mid-frame
                if (BUTTON_PRESS() ||
                        ((s_ab.reader_a_active == false) && (s_ab.reader_b_active == false) && (s_ab.tag_active == false) &&
                         (usb_read_ng_has_buffered_data() || data_available_fast()) && data_available())) {
                    why = "Sniff stopped";
                    break;
                }
            }
        }
    }
    return why;
}

int SniffIso14443ab(bool felica, bool live) {

    LEDsoff();

    if (Pm5SniffImgLoadAB() == false) {
        DbpString(_RED_("The combined sniffer FPGA image did not load"));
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
    uint8_t *frame_c = BigBuf_calloc(FELICA_SNIFF_MAX);
    // above 106 kbit/s: the 106 decoders run on for the next polling command, with their own buffers
    uint8_t *hbr_cmd = BigBuf_calloc(MAX_FRAME_SIZE);
    uint8_t *hbr_par = BigBuf_calloc(MAX_PARITY_SIZE);
    uint8_t *hbr_resp = BigBuf_calloc(MAX_FRAME_SIZE);
    uint8_t *hbr_resp_par = BigBuf_calloc(MAX_PARITY_SIZE);
    dmabuf16_t *dma = get_dma16();

    if (cmd_a == NULL || cmd_a_par == NULL || resp_a == NULL || resp_a_par == NULL ||
            cmd_b == NULL || frame_c == NULL || hbr_cmd == NULL || hbr_par == NULL ||
            hbr_resp == NULL || hbr_resp_par == NULL || dma->buf == NULL) {
        if (g_dbglevel >= DBG_ERROR) DbpString("Sniff 14a/b: failed to allocate buffers");
        BigBuf_free();
        return PM3_EMALLOC;
    }

    memset(&s_ab, 0, sizeof(s_ab));
    Uart14aInit(cmd_a, MAX_FRAME_SIZE, cmd_a_par);
    Demod14aInit(resp_a, MAX_FRAME_SIZE, resp_a_par);
    s_ab.ub.output = cmd_b;
    FelicaSniffInit(&s_ab.fel, frame_c);
    sniff14ab_hbr_init(hbr_cmd, hbr_par, hbr_resp, hbr_resp_par);

    SetAdcMuxFor(ADC_MUXSEL_HIPKD);
    FpgaWriteConfWord(FPGA_MAJOR_MODE_HF_ISO14443AB | (felica ? FPGA_HF_ISO14443AB_FELICA : 0));
    SpinDelay(50);
    SniffFieldStart();
    FpgaSetupSsc(FPGA_MAJOR_MODE_HF_ISO14443AB);

    if (FpgaSetupSscRxDmaRepeat((uint8_t *)dma->buf, DMA_BUFFER_SIZE) == false) {
        if (g_dbglevel >= DBG_ERROR) DbpString("FpgaSetupSscRxDmaRepeat failed. Exiting");
        switch_off();
        return PM3_EIO;
    }
    // the decoders fall behind now and then, the buffer is there for that at its end as well
    FPGA_SSC_DMA_RX_Loop();

    const sniff_live_source_t source = {
        .signal = sniff14ab_signal,
        .more_pending = SniffFieldPending,
        .more_take = SniffFieldTake,
    };
    if (live && SniffLiveStart(CMD_HF_ISO14443AB_LIVE, &source) == false) {
        DbpString(_YELLOW_("Live frames need USB, BLE or Wi-Fi") ", they come at the end");
        live = false;
    }

    int res = PM3_SUCCESS;
    LED_A_ON();
    // nothing is printed before the live frames are out
    const char *why = sniff14ab_run(dma->buf, live, &res);

    FpgaDisableTracing();
    switch_off();
    if (live) {
        SniffLiveStop();
    }
    Dbprintf("%s", why);

    Dbprintf("  Type A frames.......... " _YELLOW_("%u"), s_ab.frames_a);
    Dbprintf("  Type B frames.......... " _YELLOW_("%u"), s_ab.frames_b);
    if (felica) {
        Dbprintf("  FeliCa frames.......... " _YELLOW_("%u") " ( %u of cards, %u at 424 kbit/s )", s_ab.fel.frames, s_ab.fel.cards, s_ab.fel.frames_fast);
        if (s_ab.fel.cut) {
            Dbprintf("  FeliCa frames cut...... %u", s_ab.fel.cut);
        }
    }
    Dbprintf("  Type A collisions...... %u", s_ab.collisions);
    sniff14ab_print_collisions();
    Dbprintf("  Bit rate changes....... %u", s_ab.rate_changes);
    if (s_ab.guesses) {
        Dbprintf("    without the answer... %u, %u of them wrong", s_ab.guesses, s_ab.guess_wrong);
    }
    if (s_ab.mh.repaired || s_ab.mh.broken) {
        Dbprintf("  Fast type A reader..... %u frames repaired ( missed pauses ), %u broken", s_ab.mh.repaired, s_ab.mh.broken);
    }
    for (uint8_t i = 0; i < 2; i++) {
        if (s_ab.lv_cnt[i]) {
            Dbprintf("  Type %c card level...... min %u avg %u max %u ADC steps ( %u answers )", 'A' + i,
                     s_ab.lv_min[i] / 8, s_ab.lv_sum[i] / s_ab.lv_cnt[i] / 8, s_ab.lv_max[i] / 8, s_ab.lv_cnt[i]);
        }
    }
    SniffFieldPrint();
    // the card frames of A and B have a level each
    const uint32_t answers = s_ab.lv_cnt[0] + s_ab.lv_cnt[1];
    Dbprintf("  Commands............... %u, %u with an answer", s_ab.waits, answers);
    if (s_ab.waits_pinned * 20 > s_ab.waits) {
        Dbprintf(_YELLOW_("  Signal too strong") ", at the limit of the ADC in %u of %u places for an answer. Move the antenna away from the reader", s_ab.waits_pinned, s_ab.waits);
    }
    for (uint8_t i = 0; i < 2; i++) {
        if (s_ab.lv_cnt[i] && s_ab.lv_sum[i] / s_ab.lv_cnt[i] / 8 < SNIFF_LEVEL_WEAK) {
            Dbprintf(_YELLOW_("  Type %c card too weak") ", answers get lost. Move the antenna closer to the card", 'A' + i);
        }
    }
    if (answers == 0 && s_ab.waits > 5) {
        DbpString(_YELLOW_("  No card seen") ", if there was one the antenna has to be closer to it");
    }
    if (s_ab.fragments) {
        Dbprintf("  Card fragments......... %u ( noise before an answer, EMD )", s_ab.fragments);
    }
    Dbprintf("  Buffer used............ " _YELLOW_("%d") " of %d words", s_ab.most_behind, DMA_BUFFER_SIZE);
    if (s_ab.overruns) {
        const uint32_t us = (uint64_t)s_ab.overrun_periods * SNIFF14AB_WORD * 100 / 1356;
        Dbprintf(_RED_("  Data lost") ".............. %u times, about %u.%u ms in all. Frames are missing there, the times are estimates after it",
                 s_ab.overruns, us / 1000, us / 100 % 10);
    }
    Dbprintf("  Type switches.......... %u", s_ab.switches);
    Dbprintf("  Ignored reader frames.. %u", s_ab.ignored);
    Dbprintf("  Trace length........... " _YELLOW_("%u"), BigBuf_get_traceLen());
    return res;
}

#endif
