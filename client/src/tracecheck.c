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
// Checks an ISO14443 trace against ISO/IEC 14443-3/-4 and EMV Contactless
// Interface Specification (Level 1) v4.0, as far as a sniffer can tell: the
// timing of the frames and what is in them.
//
// It is no conformance test. ISO/IEC 10373-6 and the EMV test cases need
// calibrated coils and a tester that provokes the error cases. Not in a trace,
// and so never judged here: field strength, modulation index and pulse shapes,
// load modulation amplitude and phase, carrier frequency, EGT, the lengths of
// SOF and EOF, TR0 and TR1 apart.
//-----------------------------------------------------------------------------
#include "tracecheck.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commonutil.h"
#include "crc16.h"
#include "felicacheck.h"
#include "fileutils.h"
#include "parity.h"
#include "protocols.h"
#include "traceexport.h"
#include "ui.h"

#define STD_ISO     0x01
#define STD_EMV     0x02
#define STD_BOTH    (STD_ISO | STD_EMV)

// Everything in carrier cycles. What the time stamps of the sniffer are good for, from
// simulated signals: type A at 106 kbit/s +-13, type B and the higher bit rates +-60
#define TOL_A       18
#define TOL_B       64
#define TOL_HBR     160

#define US(x)       ((uint32_t)((x) * 13.56))

typedef enum {
    R_CRC,
    R_PARITY,
    R_POLL_CMD,
    R_WUPB,
    R_GUARD,
    R_FDT_A_GRID,
    R_FDT_A_FIXED,
    R_FDT_A_PCD,
    R_FDT_B_PICC,
    R_FDT_B_PCD,
    R_SFGT,
    R_FWT,
    R_ANTICOLL,
    R_BCC,
    R_SAK,
    R_HALT,
    R_RATS,
    R_ATS,
    R_PPS,
    R_ATQB,
    R_ATTRIB,
    R_ATTRIB_RESP,
    R_PCB,
    R_BLOCKNUM,
    R_SIZE,
    R_WTX,
    R_SEQ,
    R_CHAIN,
    R_TIMEOUT,
    R_PRESENCE,
    R_DESELECT,
    R_LENGTH,
    R_EMD,
    R_COUNT
} rule_id_t;

static const struct {
    const char *side;       // who is checked
    const char *name;
    const char *iso;        // NULL: no such rule
    const char *emv;
} rules[R_COUNT] = {
    [R_CRC]         = {"both",   "CRC",                              "14443-3 6.2, 7.2", "5.2, 6.2"},
    [R_PARITY]      = {"both",   "odd parity, type A",               "14443-3 6.2.3.2",    "4.7.1"},
    [R_POLL_CMD]    = {"reader", "polls with WUPA and WUPB",         NULL,                 "9.2"},
    [R_WUPB]        = {"reader", "REQB / WUPB parameters",           "14443-3 7.7",        "6.3.1"},
    [R_GUARD]       = {"reader", "guard time before a poll",         "14443-3 6.2.2",      "9.2, A.5"},
    [R_FDT_A_GRID]  = {"card",   "type A answers on the bit grid",   "14443-3 6.2.1.1",    "4.8.1"},
    [R_FDT_A_FIXED] = {"card",   "type A anticollision FDT, n = 9",  "14443-3 6.2.1.1",    "4.8.1"},
    [R_FDT_A_PCD]   = {"reader", "type A frame delay after a card",  "14443-3 6.2.1.2",    "4.8.2, A.4"},
    [R_FDT_B_PICC]  = {"card",   "type B TR0 + TR1",                 "14443-3 7.1.6",      "4.8.1, A.4"},
    [R_FDT_B_PCD]   = {"reader", "type B frame delay (TR2)",         "14443-3 7.1.7",      "4.8.2, A.4"},
    [R_SFGT]        = {"reader", "start-up frame guard time",        "14443-4 5.3.5",      "4.8.2"},
    [R_FWT]         = {"card",   "answers within the waiting time",  "14443-4 7.3",        "4.8.1, A.4"},
    [R_ANTICOLL]    = {"reader", "anticollision and SELECT",         "14443-3 6.5.3",      "5.4, 5.5"},
    [R_BCC]         = {"card",   "BCC of the UID",                   "14443-3 6.5.3",      "5.4"},
    [R_SAK]         = {"card",   "SAK tells ISO14443-4",             NULL,                 "5.5.2"},
    [R_HALT]        = {"card",   "no answer to HLTA",                "14443-3 6.4",      "5.6"},
    [R_RATS]        = {"reader", "RATS parameters",                  "14443-4 5.2",        "5.7.1"},
    [R_ATS]         = {"card",   "ATS",                              "14443-4 5.3",        "5.7.2"},
    [R_PPS]         = {"reader", "PPS",                              "14443-4 5.4, 5.7.2", "5.8.1"},
    [R_ATQB]        = {"card",   "ATQB protocol info",               "14443-3 7.9.4",      "6.3.2"},
    [R_ATTRIB]      = {"reader", "ATTRIB parameters",                "14443-3 7.10",       "6.4.1"},
    [R_ATTRIB_RESP] = {"card",   "answer to ATTRIB",                 "14443-3 7.11",       "6.4.2"},
    [R_PCB]         = {"both",   "block PCB coding",                 "14443-4 7.2.2",      "10.1"},
    [R_BLOCKNUM]    = {"both",   "block numbers",                    "14443-4 7.6.4",      "10.3.3"},
    [R_SIZE]        = {"both",   "frame sizes",                      "14443-4 5.2, 5.3.3", "4.7.4"},
    [R_WTX]         = {"both",   "S(WTX), pairs and WTXM",           "14443-4 7.4",        "10.2.2, 10.3.4"},
    [R_SEQ]         = {"both",   "order of activation",              "14443-3 6.3, 7.4",   "9.3, 9.4"},
    [R_CHAIN]       = {"both",   "chaining",                         "14443-4 7.6",        "10.3.2, 10.3.4"},
    [R_TIMEOUT]     = {"reader", "waits and repeats after a timeout", "14443-4 7.6.5.2",   "4.8.1, 10.3.5"},
    [R_PRESENCE]    = {"both",   "presence check, R(NAK)",           "14443-4 7.6",        "9.5.2, 10.3.4"},
    [R_DESELECT]    = {"both",   "S(DESELECT)",                      "14443-4 8",          "10.3.6"},
    [R_LENGTH]      = {"both",   "type B frame length, EGT",         "14443-3 7.1",        "4.5, A.4"},
    [R_EMD]         = {"card",   "quiet before the answer (EMD)",    "14443-3 8.2",        "4.9.1, A.4"},
};

typedef struct {
    uint32_t checked[R_COUNT][2];   // [0] ISO, [1] EMV
    uint32_t failed[R_COUNT][2];
    uint32_t by[R_COUNT][2][2];     // failed, by the sender: [0] reader, [1] card
    // for the profile of the reader
    uint32_t polls_a, polls_b;
    uint32_t halt_poll;             // HLTA right after an ATQA, the polling of EMV
    uint32_t ppse;                  // SELECT of the payment system environment
    uint32_t presence;              // presence checks with R(NAK)
    uint32_t presence_i;            // with an empty I-block
    uint32_t deselects;
    uint32_t chains[2];             // chained I-blocks, by sender
    uint32_t wtx;
    uint32_t wtx_row, wtx_max;      // requests in a row
    uint32_t emd;                   // fragments
    uint32_t emd_quiet;             // shortest time from a fragment to the answer
    uint32_t activations;
    uint32_t findings;
    bool verbose;
    FILE *csv;
} result_t;

#define MAX_LISTED 25

static void note(result_t *r, rule_id_t rule, uint8_t fails, size_t frame, const xframe_t *x, const char *what) {
    r->findings++;
    const char *who = (fails == STD_BOTH) ? "ISO + EMV" : (fails == STD_ISO) ? "ISO" : "EMV";
    if (r->csv) {
        fprintf(r->csv, "%zu;%" PRIu64 ";%s;%s;%s;%s;%s\n", frame + 1, x->start / 4, x->response ? "card" : "reader", x->name, who, rules[rule].name, what);
    }
    if (r->verbose || r->findings <= MAX_LISTED) {
        PrintAndLogEx(INFO, "  %5zu | %12" PRIu64 " | " _YELLOW_("%-9s") " | %s: %s", frame + 1, x->start / 4, who, rules[rule].name, what);
    } else if (r->findings == MAX_LISTED + 1) {
        PrintAndLogEx(INFO, "  ... more, `" _YELLOW_("-v") "` lists all");
    }
}

// applies: the standards with an opinion here, fails: those violated
static void check(result_t *r, rule_id_t rule, uint8_t applies, uint8_t fails, size_t frame, const xframe_t *x, const char *what) {
    fails &= applies;
    for (uint8_t i = 0; i < 2; i++) {
        r->checked[rule][i] += (applies >> i) & 1;
        r->failed[rule][i] += (fails >> i) & 1;
        r->by[rule][i][x->response] += (fails >> i) & 1;
    }
    if (fails) {
        note(r, rule, fails, frame, x, what);
    }
}

// a wrong value, the same for both standards
static void check_both(result_t *r, rule_id_t rule, bool ok, size_t frame, const xframe_t *x, const char *what) {
    check(r, rule, STD_BOTH, ok ? 0 : STD_BOTH, frame, x, what);
}

static bool crc_ok(const xframe_t *x) {
    return x->len > 2 && check_crc(x->type_b ? CRC_14443_B : CRC_14443_A, x->data, x->len);
}

static bool is(const xframe_t *x, const char *name) {
    return strcmp(x->name, name) == 0;
}

static bool is_poll(const xframe_t *x) {
    return x->response == false && (is(x, "REQA") || is(x, "WUPA") || is(x, "REQB") || is(x, "WUPB"));
}

// the last bit of a type A frame, its parity but for short frames
static bool last_bit(const xframe_t *x) {
    if (x->bits == 7) {
        return (x->data[0] >> 6) & 1;
    }
    return oddparity8(x->data[x->len - 1]);
}

static uint32_t frame_size(uint8_t code) {
    static const uint16_t sizes[] = {16, 24, 32, 40, 48, 64, 96, 128, 256, 512, 1024, 2048, 4096};
    return sizes[MIN(code, ARRAYLEN(sizes) - 1)];
}

// Where the activation is
typedef enum {
    ST_IDLE,
    ST_READY_A,         // ATQA seen
    ST_UID,             // part of the UID received
    ST_ACTIVE_A,        // SAK, UID complete
    ST_READY_B,         // ATQB seen
    ST_PROTOCOL,        // ATS or answer to ATTRIB seen: blocks
    ST_HALTED
} stage_t;

// What the card has to send
typedef enum {
    EX_ANY,
    EX_I,
    EX_ACK,
    EX_REPEAT,
    EX_DESELECT
} expect_t;

// Of the card being talked to
typedef struct {
    stage_t stage;
    uint8_t level;          // cascade level, 1 to 3
    bool more_uid;          // the SAK says the UID goes on
    bool pps_ok;            // a PPS may come
    uint8_t ta;
    uint8_t cid;
    uint8_t rate_pcd, rate_picc;
    uint8_t want_pcd, want_picc;
    uint32_t fsc, fsd;
    uint32_t fwt;           // carrier cycles
    uint32_t wtx;           // multiplier for the next answer
    uint32_t sfgt;          // to keep before the next reader frame
    uint32_t sfgt_emv;
    uint8_t wtxm;           // asked for, to be echoed
    bool have_atqb;
    uint8_t atqb[14];
    uint32_t tr2;
    bool tr_reduced;        // ATTRIB allowed a shorter TR0 or TR1
    uint8_t uid[5];
    bool have_uid;
    // blocks
    bool first;             // no I-block yet
    uint8_t num_pcd;        // the reader's block number
    uint8_t num_card;       // the card's
    expect_t expect;
    bool chain_pcd;         // the last I-block of the reader was chained
    bool chain_card;        // the last one of the card
    const xframe_t *last;   // last block of the card
    const xframe_t *sent;   // last I-block of the reader
    uint8_t naks;           // R(NAK) without an answer, in a row
} card_t;

static void card_reset(card_t *c) {
    memset(c, 0, sizeof(*c));
    c->fsc = 32;
    c->fsd = 256;
    c->fwt = 65536;
    c->tr2 = 1792;
    c->wtx = 1;
    c->first = true;
    c->num_card = 1;
}

static bool is_iblock(uint8_t pcb) {
    return (pcb & 0xE2) == 0x02;
}

static bool is_rblock(uint8_t pcb) {
    return (pcb & 0xE6) == 0xA2;
}

static bool is_ack(uint8_t pcb) {
    return (pcb & 0xF6) == 0xA2;
}

static bool is_nak(uint8_t pcb) {
    return (pcb & 0xF6) == 0xB2;
}

static bool is_deselect(uint8_t pcb) {
    return (pcb & 0xF7) == 0xC2;
}

static bool is_wtx(uint8_t pcb) {
    return (pcb & 0xF7) == 0xF2;
}

// bytes of the information field
static uint16_t inf_len(const xframe_t *x) {
    const uint8_t pcb = x->data[0];
    const uint16_t used = 3 + ((pcb & 0x08) ? 1 : 0) + ((is_iblock(pcb) && (pcb & 0x04)) ? 1 : 0);
    return (x->len > used) ? x->len - used : 0;
}

static bool same_frame(const xframe_t *a, const xframe_t *b) {
    return a && b && a->len == b->len && memcmp(a->data, b->data, a->len) == 0;
}

// the end of the last modulation of a card (type A), the start of its EOF (type B). The trace
// has a type A frame end after its end of communication, a type B one after EOF
static uint64_t card_end(const card_t *c, const xframe_t *x) {
    uint32_t tail = 0;
    if (x->type_b) {
        tail = 1280 >> c->rate_picc;
    } else if (c->rate_picc == 0) {
        tail = last_bit(x) ? 128 : 64;
    }
    return x->end / 4 - tail;
}

static uint32_t cycles(uint64_t from, uint64_t to) {
    return (to > from) ? (uint32_t)MIN(to - from, 0xFFFFFFFFULL) : 0;
}

// The trace holds 65534 cycles at most as the duration of a frame, 56 bytes at 106 kbit/s. Type A has
// no gaps, so the end follows from the length: of the last pause (reader) or as the sniffer logs it
// (card). With type B it is not known, there can be an EGT after each character
static void fix_end(const card_t *c, xframe_t *x) {
    const uint8_t rate = x->response ? c->rate_picc : c->rate_pcd;
    if (x->long_frame == false) {
        return;
    }
    uint32_t len;
    if (x->type_b) {
        len = ((x->len * 10U + 22) * 128) >> rate;
    } else if (x->response) {
        len = rate ? 512 + ((x->len * 9U + 1) * 128 >> rate) : x->len * 9U * 128 + 192;
    } else {
        len = ((x->len * 9U + 1) * 128 >> rate) + (last_bit(x) ? 36 - 64 : 36);
    }
    x->end = x->start + (uint64_t)len * 4;
}

static bool end_unknown(const xframe_t *x) {
    return x && x->long_frame && x->type_b;
}

// Type B: SOF, characters of 10 etu and the EGT after them, EOF. Only the sum is in the trace
static void check_length(result_t *r, const card_t *c, const xframe_t *x, size_t i) {
    const uint8_t rate = x->response ? c->rate_picc : c->rate_pcd;
    const uint32_t len = (x->end - x->start) / 4;
    if (x->type_b == false || x->long_frame) {
        return;
    }
    const uint32_t etu = 128 >> rate;
    // SOF 12 to 14 etu, EOF 10 to 11 (a card's is not measured, the trace has 10)
    const uint32_t tol = rate ? TOL_HBR : 96;
    const uint32_t min = (12 + 10 * x->len + 10) * etu;
    const uint32_t max_iso = (14 + 10 * x->len + (x->response ? 10 : 11)) * etu + x->len * (x->response ? 258 : 773);
    const uint32_t max_emv = (14 + 10 * x->len + (x->response ? 10 : 11)) * etu + x->len * (x->response ? 272 : 752);
    uint8_t bad = (len + tol < min || len > max_iso + tol) ? STD_ISO : 0;
    bad |= (len + tol < min || len > max_emv + tol) ? STD_EMV : 0;
    char s[120];
    snprintf(s, sizeof(s), "%u cycles for %u bytes, %u to %u", len, x->len, min, (bad & STD_ISO) ? max_iso : max_emv);
    check(r, R_LENGTH, STD_BOTH, bad, i, x, s);
}

// The order of the activation, before the stage changes
static void check_order(result_t *r, card_t *c, const xframe_t *x, const xframe_t *q, bool answered, size_t i) {
    const char *what = NULL;

    if (is(x, "ANTICOLLISION command") || is(x, "SELECT")) {
        const uint8_t level = (x->data[0] == 0x93) ? 1 : (x->data[0] == 0x95) ? 2 : 3;
        const uint8_t next = c->more_uid ? c->level + 1 : MAX(1, c->level);
        if (c->stage != ST_READY_A && c->stage != ST_UID) {
            what = "no ATQA before it";
        } else if (level != next && level != c->level) {
            what = "cascade level out of order";
        } else if (is(x, "SELECT") && c->have_uid == false) {
            // allowed for a UID known from before
            what = NULL;
        }
        c->level = level;
        c->more_uid = false;
    } else if (is(x, "RATS")) {
        what = (c->stage == ST_ACTIVE_A) ? NULL : (c->stage == ST_UID) ? "RATS before the UID is complete" : "RATS without a selected card";
    } else if (is(x, "ATTRIB")) {
        what = (c->stage == ST_READY_B) ? NULL : "ATTRIB without an ATQB";
    } else if (is(x, "HLTA")) {
        what = (c->stage == ST_PROTOCOL) ? "HLTA to a card in the block protocol, S(DESELECT) or a field reset ends it" : NULL;
        if (q && is_poll(q) && answered) {
            r->halt_poll++;
        }
    } else if (is_iblock(x->data[0]) && x->len > 2 && x->name[0] == 'I') {
        what = (c->stage == ST_PROTOCOL) ? NULL : (c->stage == ST_HALTED) ? "a block to a halted card" : "a block before the activation";
        if (c->stage != ST_PROTOCOL && x->type_b == false && c->stage != ST_HALTED) {
            // commands of cards without ISO14443-4 can look like it
            return;
        }
    } else {
        return;
    }
    check(r, R_SEQ, STD_BOTH, what ? STD_BOTH : 0, i, x, what ? what : "");
}

// q: the reader frame before, a: the card's answer to it or NULL, noise: fragments came instead
static void check_reader(result_t *r, card_t *c, const xframe_t *x, const xframe_t *q, const xframe_t *a, bool a_broken, bool noise, size_t i) {
    const uint8_t *d = x->data;
    char s[120];
    const uint32_t tol = (c->rate_picc || c->rate_pcd) ? TOL_HBR : x->type_b ? TOL_B : TOL_A;

    if (is_poll(x)) {
        const bool b = x->type_b;
        check(r, R_POLL_CMD, STD_EMV, (is(x, "WUPA") || is(x, "WUPB")) ? 0 : STD_EMV, i, x, "REQA / REQB instead");
        r->polls_a += (b == false);
        r->polls_b += b;

        if (q) {
            const uint32_t gap = cycles(MAX(q->end, a ? a->end : 0) / 4, x->start / 4);
            const bool again = (a == NULL) && strcmp(q->name, x->name) == 0;
            // ISO/IEC 14443-3: 7000/fc from start to start of two REQA / WUPA
            const uint32_t between = cycles(q->start / 4, x->start / 4);
            const bool iso = again && b == false;
            // EMV: tP of 5.1 ms unmodulated carrier. Once more without an answer: 3 ms for type A, FWT(ATQB) for B
            const uint32_t need = (again == false) ? US(5100) : b ? 7680 : US(3000);
            uint8_t bad = (iso && between + TOL_A < 7000) ? STD_ISO : 0;
            bad |= (gap + TOL_B < need) ? STD_EMV : 0;
            snprintf(s, sizeof(s), "%u cycles, %u needed", (bad & STD_EMV) ? gap : between, (bad & STD_EMV) ? need : 7000);
            check(r, R_GUARD, (iso ? STD_ISO : 0) | STD_EMV, bad, i, x, s);
        }
        card_reset(c);
    }

    check_length(r, c, x, i);
    if (x->bits == 7) {
        return;
    }
    check_order(r, c, x, q, a != NULL, i);

    // ---- the time since the card's last frame
    if (a && end_unknown(a) == false && is_poll(x) == false) {
        const uint32_t gap = cycles(card_end(c, a), x->start / 4);
        const uint32_t iso = x->type_b ? c->tr2 : 1172;
        uint8_t bad = (gap + tol < iso) ? STD_ISO : 0;
        bad |= (gap + tol < 6780) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "%u cycles, %u needed", gap, (bad & STD_ISO) ? iso : 6780);
        check(r, x->type_b ? R_FDT_B_PCD : R_FDT_A_PCD, STD_BOTH, bad, i, x, s);

        if (c->sfgt) {
            bad = (gap + tol < c->sfgt) ? STD_ISO : 0;
            bad |= (gap + tol < c->sfgt_emv) ? STD_EMV : 0;
            snprintf(s, sizeof(s), "%u cycles, %u asked for", gap, (bad & STD_ISO) ? c->sfgt : c->sfgt_emv);
            check(r, R_SFGT, STD_BOTH, bad, i, x, s);
            c->sfgt = 0;
        }
    }

    // ---- no answer: how long the reader waited. Before a poll the field may have been off, that
    //      is not in the trace
    const bool wait_known = q && end_unknown(q) == false && is_poll(q) == false && (c->stage == ST_PROTOCOL || is(q, "RATS") || is(q, "ATTRIB"));
    if (wait_known && a == NULL && is_poll(x) == false && is(q, "HLTA") == false) {
        const bool act = is(q, "RATS") || is(q, "PPS");
        const uint32_t fwt = (act || is(q, "S(DESELECT)")) ? 65536 : c->fwt * c->wtx;
        const uint32_t emv = act ? 71680 : fwt + 49152;
        const uint32_t gap = cycles(q->end / 4, x->start / 4);
        uint8_t bad = (gap + TOL_HBR < fwt) ? STD_ISO : 0;
        bad |= (gap + TOL_HBR < emv) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "%u cycles, %u needed%s", gap, (bad & STD_ISO) ? fwt : emv, noise ? ", it reacted to noise of the card" : "");
        check(r, R_TIMEOUT, STD_BOTH, bad, i, x, s);
        // and not for ever: + 16.4 ms and 10 ms
        const uint64_t late = (uint64_t)emv + US(26400);
        if (bad == 0 && c->stage == ST_PROTOCOL) {
            snprintf(s, sizeof(s), "%u cycles, %" PRIu64 " at most", gap, late);
            check(r, R_TIMEOUT, STD_EMV, (gap > late + TOL_HBR) ? STD_EMV : 0, i, x, s);
        }
    } else if (wait_known && a_broken && c->stage == ST_PROTOCOL && is_rblock(d[0])) {
        const uint32_t gap = cycles(card_end(c, a), x->start / 4);
        snprintf(s, sizeof(s), "%u cycles after a broken answer, %u at most", gap, US(10000));
        check(r, R_TIMEOUT, STD_EMV, (gap > US(10000) + TOL_HBR) ? STD_EMV : 0, i, x, s);
    }

    if (is(x, "REQB") || is(x, "WUPB")) {
        const uint8_t param = d[2];
        uint8_t bad = ((param & 0xE0) || (param & 0x07) > 4) ? STD_BOTH : 0;
        bad |= (d[1] || (param & 0x07)) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "AFI %02X, PARAM %02X", d[1], param);
        check(r, R_WUPB, STD_BOTH, bad, i, x, s);
        return;
    }

    if (is(x, "ANTICOLLISION command")) {
        // ISO allows part of the UID, EMV has no loop: a collision ends the attempt
        check(r, R_ANTICOLL, STD_BOTH, (d[1] != 0x20) ? STD_EMV : 0, i, x, "part of the UID sent, an anticollision loop");
        c->have_uid = false;
        return;
    }
    if (is(x, "SELECT")) {
        const bool bcc = (d[2] ^ d[3] ^ d[4] ^ d[5]) == d[6];
        check_both(r, R_ANTICOLL, bcc, i, x, "wrong BCC in SELECT");
        if (c->have_uid) {
            check_both(r, R_ANTICOLL, memcmp(c->uid, d + 2, 5) == 0, i, x, "selects another UID than the card sent");
        }
        return;
    }

    if (is(x, "RATS")) {
        const uint8_t fsdi = d[1] >> 4, cid = d[1] & 0x0F;
        uint8_t bad = (fsdi > 12 || cid > 14) ? STD_BOTH : 0;
        bad |= (fsdi < 8 || cid) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "FSDI %u, CID %u", fsdi, cid);
        check(r, R_RATS, STD_BOTH, bad, i, x, s);
        c->fsd = frame_size(fsdi);
        c->cid = cid;
        return;
    }
    if (is(x, "PPS")) {
        const uint8_t pps1 = (x->len == 5) ? d[2] : 0;
        const uint8_t dri = pps1 & 0x03, dsi = (pps1 >> 2) & 0x03;
        // TA(1): b1 - b3 reader to card, b5 - b7 card to reader, for 2, 4, 8 times the rate
        const bool offered = (dri == 0 || ((c->ta >> (dri - 1)) & 1)) && (dsi == 0 || ((c->ta >> (dsi + 3)) & 1));
        check_both(r, R_PPS, c->pps_ok, i, x, "not the first frame after the ATS");
        check_both(r, R_PPS, (d[0] & 0x0F) == c->cid, i, x, "another CID than in RATS");
        check_both(r, R_PPS, (pps1 & 0xF0) == 0, i, x, "RFU bits set");
        check_both(r, R_PPS, offered, i, x, "a bit rate the ATS did not offer");
        check_both(r, R_PPS, (c->ta & 0x80) == 0 || dri == dsi, i, x, "different rates, the ATS wants the same");
        check(r, R_PPS, STD_EMV, (c->ta & 0x77) ? 0 : STD_EMV, i, x, "sent to a card with 106 kbit/s only");
        c->want_pcd = dri;
        c->want_picc = dsi;
        return;
    }
    c->pps_ok = false;

    if (is(x, "ATTRIB")) {
        const uint8_t p1 = d[5], p2 = d[6], p3 = d[7], p4 = d[8];
        const uint8_t dri = (p2 >> 4) & 0x03, dsi = p2 >> 6;
        if (c->have_atqb) {
            check_both(r, R_ATTRIB, memcmp(d + 1, c->atqb + 1, 4) == 0, i, x, "PUPI is not that of the ATQB");
            const uint8_t ta = c->atqb[9];
            const bool offered = (dri == 0 || ((ta >> (dri - 1)) & 1)) && (dsi == 0 || ((ta >> (dsi + 3)) & 1));
            check_both(r, R_ATTRIB, offered, i, x, "a bit rate the ATQB did not offer");
        }
        uint8_t bad = ((p1 & 0x03) || (p3 & 0xF0) || (p4 & 0x0F) == 15 || (p4 & 0xF0) || (p2 & 0x0F) > 12) ? STD_BOTH : 0;
        bad |= ((p1 & 0xFC) || (p3 & 0x07) != 1 || (p4 & 0x0F) || (p2 & 0x0F) < 8) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "PARAM %02X %02X %02X %02X", p1, p2, p3, p4);
        check(r, R_ATTRIB, STD_BOTH, bad, i, x, s);
        c->fsd = frame_size(p2 & 0x0F);
        c->cid = p4 & 0x0F;
        c->want_pcd = dri;
        c->want_picc = dsi;
        c->tr_reduced = (p1 & 0xF0) != 0;
        return;
    }
}

static void check_card(result_t *r, card_t *c, const xframe_t *x, const xframe_t *q, size_t i, bool broken) {
    const uint8_t *d = x->data;
    char s[120];
    const bool hbr = c->rate_pcd || c->rate_picc;
    const bool active = (c->stage == ST_PROTOCOL);
    const uint32_t fdt = cycles(q->end / 4, x->start / 4);

    if (broken == false) {
        check_length(r, c, x, i);
    }
    if (is(q, "HLTA")) {
        check_both(r, R_HALT, fdt > US(1000), i, x, "an answer within 1 ms, that means not halted");
        return;
    }

    // ---- timing
    if (x->type_b) {
        if (c->tr_reduced == false && end_unknown(q) == false) {
            const uint32_t iso_max = is(x, "ATQB") ? 4096 + 3200 : 0;
            const uint32_t tol = hbr ? TOL_HBR : TOL_B;
            const bool early = fdt + tol < 1024 + 1280, late = iso_max && fdt > iso_max + tol;
            snprintf(s, sizeof(s), "%u cycles, %s", fdt, early ? "2304 at least" : "7296 at most");
            check_both(r, R_FDT_B_PICC, early == false && late == false, i, x, s);
        }
    } else if (c->rate_pcd == 0) {
        // (n * 128 + 84) / fc from the last pause after a 1, + 20 after a 0, 0.4 us late at most
        const uint32_t base = last_bit(q) ? 84 : 20;
        const uint32_t first = 9 * 128 + base;
        const bool fixed = is(x, "ATQA") || is(x, "ANTICOLLISION response") || is(x, "SAK");
        const uint32_t tol = c->rate_picc ? TOL_HBR : TOL_A;
        if (fixed) {
            snprintf(s, sizeof(s), "%u cycles, %u to %u needed", fdt, first, first + 5);
            check_both(r, R_FDT_A_FIXED, fdt + tol >= first && fdt <= first + 5 + tol, i, x, s);
        } else if (c->rate_picc == 0) {
            const int32_t off = (int32_t)((fdt + 64 + 128 - base) % 128) - 64;
            const bool early = fdt + tol < first;
            snprintf(s, sizeof(s), "%u cycles, %s", fdt, early ? "n is under 9" : "not n * 128 + 20 / 84");
            check_both(r, R_FDT_A_GRID, early == false && off >= -TOL_A && off <= 5 + TOL_A, i, x, s);
        }
    }

    // waiting time: activation 65536, blocks FWT, times WTXM
    if (end_unknown(q)) {
        // no telling when the time began
    } else if (active || is(x, "ATS") || is(x, "ATTRIB response")) {
        // S(DESELECT) has a waiting time of its own, as long as the activation's
        const uint64_t lim = ((active || x->type_b) && is(q, "S(DESELECT)") == false) ? (uint64_t)c->fwt * c->wtx : 65536;
        snprintf(s, sizeof(s), "%u cycles, %" PRIu64 " at most", fdt, lim);
        check_both(r, R_FWT, fdt <= lim + TOL_HBR, i, x, s);
    }
    c->wtx = 1;

    if (broken) {
        return;
    }

    // ---- contents
    if (is(x, "ANTICOLLISION response")) {
        if (x->len == 5) {
            check_both(r, R_BCC, (d[0] ^ d[1] ^ d[2] ^ d[3]) == d[4], i, x, "wrong BCC");
            memcpy(c->uid, d, 5);
            c->have_uid = true;
        }
        return;
    }
    if (is(x, "ATQA")) {
        c->stage = ST_READY_A;
        return;
    }
    if (is(x, "SAK") && x->len == 3) {
        c->more_uid = (d[0] & 0x04) != 0;
        c->stage = c->more_uid ? ST_UID : ST_ACTIVE_A;
        c->have_uid = false;
        if ((d[0] & 0x04) == 0) {
            snprintf(s, sizeof(s), "SAK %02X, no ISO14443-4", d[0]);
            check(r, R_SAK, STD_EMV, (d[0] & 0x20) ? 0 : STD_EMV, i, x, s);
        }
        return;
    }

    if (is(x, "ATS")) {
        const uint8_t tl = d[0];
        check_both(r, R_ATS, tl == x->len - 2, i, x, "TL is not its length");
        uint8_t t0 = 0x02, ta = 0, tb = 0x40;
        const uint8_t *p = d + 1, *end = d + x->len - 2;
        if (p < end) {
            t0 = *p++;
            ta = ((t0 & 0x10) && p < end) ? *p++ : 0;
            tb = ((t0 & 0x20) && p < end) ? *p++ : 0x40;
        }
        const uint8_t fsci = t0 & 0x0F, fwi = tb >> 4, sfgi = tb & 0x0F;
        uint8_t bad = ((t0 & 0x80) || fsci > 12 || fwi == 15 || sfgi == 15 || (ta & 0x08)) ? STD_BOTH : 0;
        bad |= (tl > 20 || (t0 & 0x70) != 0x70 || (ta & 0x77) || fwi > 7 || sfgi > 8 || fsci < 2) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "T0 %02X, TA %02X, FWI %u, SFGI %u%s", t0, ta, fwi, sfgi, (ta & 0x77) ? " (EMV cards: 106 kbit/s only)" : "");
        check(r, R_ATS, STD_BOTH, bad, i, x, s);
        c->fsc = frame_size(fsci);
        c->ta = (ta & 0x08) ? 0 : ta;
        c->fwt = 4096U << ((fwi == 15) ? 4 : fwi);
        c->sfgt = (sfgi && sfgi != 15) ? 4096U << sfgi : 0;
        c->sfgt_emv = c->sfgt + (384U << sfgi);
        c->stage = ST_PROTOCOL;
        r->activations++;
        snprintf(s, sizeof(s), "%u bytes, %u allowed", x->len, c->fsd);
        check_both(r, R_SIZE, x->len <= c->fsd, i, x, s);
        c->pps_ok = true;
        return;
    }
    if (is(x, "PPS response")) {
        check_both(r, R_PPS, d[0] == q->data[0], i, x, "PPSS is not echoed");
        c->rate_pcd = c->want_pcd;
        c->rate_picc = c->want_picc;
        return;
    }

    if (is(x, "ATQB") && x->len >= 14 && d[0] == 0x50) {
        const uint8_t rates = d[9], fsci = d[10] >> 4, prot = d[10] & 0x0F, fwi = d[11] >> 4;
        const uint8_t sfgi = (x->len == 15) ? d[12] >> 4 : 0;
        static const uint16_t tr2[] = {1792, 3328, 5376, 9472};
        uint8_t bad = ((rates & 0x08) || fsci > 12 || (prot & 0x08) || fwi == 15 || sfgi == 15) ? STD_BOTH : 0;
        bad |= ((rates & 0x77) || fsci < 2 || prot != 1 || fwi > 7 || sfgi > 8) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "protocol info %02X %02X %02X%s", d[9], d[10], d[11], (rates & 0x77) ? " (EMV cards: 106 kbit/s only)" : "");
        check(r, R_ATQB, STD_BOTH, bad, i, x, s);
        memcpy(c->atqb, d, sizeof(c->atqb));
        c->have_atqb = true;
        c->stage = ST_READY_B;
        c->fsc = frame_size(fsci);
        c->fwt = 4096U << ((fwi == 15) ? 4 : fwi);
        // comes after the answer to ATTRIB
        c->sfgt = (sfgi && sfgi != 15) ? 4096U << sfgi : 0;
        c->sfgt_emv = c->sfgt + (384U << sfgi);
        c->tr2 = tr2[(prot >> 1) & 0x03];
        return;
    }
    if (is(x, "ATTRIB response")) {
        check_both(r, R_ATTRIB_RESP, (d[0] & 0x0F) == c->cid, i, x, "another CID than in ATTRIB");
        c->rate_pcd = c->want_pcd;
        c->rate_picc = c->want_picc;
        c->stage = ST_PROTOCOL;
        r->activations++;
        return;
    }
}

// ISO14443-4 blocks of the reader
static void check_block_pcd(result_t *r, card_t *c, const xframe_t *x, const xframe_t *q, const xframe_t *a, bool a_broken, size_t i) {
    const uint8_t pcb = x->data[0];
    const uint8_t num = pcb & 1;
    const bool ok = a && a_broken == false;     // the card answered
    char s[120];

    if (a_broken) {
        c->last = NULL;     // what it was is not known
    }

    // a chain of the card goes on with R(ACK), S(WTX) comes in pairs
    if (ok && is_wtx(a->data[0])) {
        check_both(r, R_WTX, is_wtx(pcb), i, x, "the card's S(WTX) is not answered with one");
    } else if (is_wtx(pcb)) {
        check_both(r, R_WTX, false, i, x, "S(WTX) without a request of the card");
    } else if (ok && c->chain_card && is_deselect(pcb) == false) {
        check_both(r, R_CHAIN, is_ack(pcb), i, x, "the card's chain is not continued with R(ACK)");
    }

    if (is_iblock(pcb)) {
        const bool again = same_frame(x, c->sent) && ok && is_ack(a->data[0]);
        if (c->first) {
            check_both(r, R_BLOCKNUM, num == 0, i, x, "the first I-block has number 1");
        } else if (again == false) {
            snprintf(s, sizeof(s), "I-block number %u, %u is next", num, c->num_pcd);
            check_both(r, R_BLOCKNUM, num == c->num_pcd, i, x, s);
        }
        c->first = false;
        c->num_pcd = num;
        c->num_card = num;          // the card toggles with every I-block
        c->sent = x;
        c->chain_pcd = (pcb & 0x10) != 0;
        c->chain_card = false;
        c->expect = c->chain_pcd ? EX_ACK : EX_I;
        c->wtx = 1;
        r->chains[0] += c->chain_pcd;
        if (c->chain_pcd) {
            // EMV: every block but the last is full
            const uint32_t full = MIN(c->fsc, 256);
            snprintf(s, sizeof(s), "%u bytes, a chained block has %u", x->len, full);
            check(r, R_CHAIN, STD_BOTH, (x->len < full) ? STD_EMV : 0, i, x, s);
        }
        if (inf_len(x) == 0 && c->chain_pcd == false && ok) {
            r->presence_i++;
        }
        static const uint8_t ppse[] = {0x00, 0xA4, 0x04, 0x00, 0x0E, '2', 'P', 'A', 'Y', '.', 'S', 'Y', 'S', '.', 'D', 'D', 'F', '0', '1'};
        const uint8_t skip = x->len - 2 - inf_len(x);
        if (inf_len(x) >= sizeof(ppse) && memcmp(x->data + skip, ppse, sizeof(ppse)) == 0) {
            r->ppse++;
        }
        c->naks = 0;
    } else if (is_ack(pcb)) {
        if (num != c->num_card) {
            check_both(r, R_CHAIN, c->chain_card, i, x, "R(ACK) without a chain of the card");
            snprintf(s, sizeof(s), "R(ACK) number %u, %u is next", num, c->num_pcd);
            check_both(r, R_BLOCKNUM, num == c->num_pcd, i, x, s);
            c->num_card = num;
            c->expect = EX_I;
        } else {
            check_both(r, R_CHAIN, ok == false, i, x, "asks for a block again that came through");
            c->expect = (a == NULL) ? EX_ANY : EX_REPEAT;
        }
        c->wtx = 1;
        c->naks = 0;
    } else if (is_nak(pcb)) {
        // the reader's number in both cases. A presence check after an answer, else for a repetition
        snprintf(s, sizeof(s), "R(NAK) number %u, the reader is at %u", num, c->num_pcd);
        check_both(r, R_PRESENCE, num == c->num_pcd, i, x, s);
        check_both(r, R_CHAIN, c->chain_card == false, i, x, "R(NAK) in a chain of the card, R(ACK) is due");
        const bool nak_before = q && is_nak(q->data[0]);
        if (ok) {
            const uint32_t gap = cycles(a->end / 4, x->start / 4);
            snprintf(s, sizeof(s), "%u cycles before it, %u needed", gap, US(5100));
            check(r, R_PRESENCE, end_unknown(a) ? 0 : STD_EMV, (gap + TOL_B < US(5100)) ? STD_EMV : 0, i, x, s);
            r->presence++;
            c->naks = 0;
            c->expect = (num != c->num_card) ? EX_ACK : EX_REPEAT;
        } else {
            c->expect = (a == NULL) ? EX_ANY : EX_REPEAT;
        }
        c->naks = (nak_before && ok == false) ? c->naks + 1 : 1;
        check(r, R_TIMEOUT, STD_EMV, (c->naks > 3) ? STD_EMV : 0, i, x, "more than three R(NAK) without an answer");
        c->wtx = 1;
    } else if (is_deselect(pcb)) {
        check(r, R_DESELECT, STD_BOTH, STD_EMV, i, x, "EMV readers end with a field reset, not with it");
        r->deselects++;
        c->expect = EX_DESELECT;
        c->wtx = 1;
    } else if (is_wtx(pcb) && inf_len(x) == 1) {
        const uint8_t b = x->data[x->len - 3];
        snprintf(s, sizeof(s), "WTXM %u, the card asked for %u", b & 0x3F, c->wtxm);
        check_both(r, R_WTX, (b & 0x3F) == c->wtxm, i, x, s);
        check_both(r, R_WTX, (b & 0xC0) == 0, i, x, "power level bits set in the answer");
        // FWT x WTXM, limited to the largest FWT. For the next answer only
        const uint32_t top = (4096U << 14) / c->fwt;
        c->wtx = MIN(MAX(1, b & 0x3F), MAX(1, top));
    }
}

// and of the card
static void check_block_card(result_t *r, card_t *c, const xframe_t *x, const xframe_t *q, size_t i) {
    const uint8_t pcb = x->data[0];
    const uint8_t num = pcb & 1;
    char s[120];

    if (is_wtx(pcb)) {
        r->wtx++;
        r->wtx_row = is_wtx(q->data[0]) ? r->wtx_row + 1 : 1;
        r->wtx_max = MAX(r->wtx_max, r->wtx_row);
        const bool repeat = (c->expect == EX_REPEAT) && same_frame(x, c->last) == false;
        check_both(r, R_WTX, repeat == false, i, x, "S(WTX) instead of a repeated block");
        check_both(r, R_WTX, c->expect != EX_DESELECT, i, x, "S(WTX) in answer to S(DESELECT)");
        snprintf(s, sizeof(s), "%u bytes of INF, 1 needed", inf_len(x));
        check_both(r, R_WTX, inf_len(x) == 1, i, x, s);
        if (inf_len(x) == 1) {
            c->wtxm = x->data[x->len - 3] & 0x3F;
            const uint64_t temp = (uint64_t)c->fwt * c->wtxm;
            uint8_t bad = (c->wtxm < 1 || c->wtxm > 59) ? STD_BOTH : 0;
            bad |= (temp > (4096U << 7)) ? STD_EMV : 0;
            snprintf(s, sizeof(s), "WTXM %u, 1 to 59 allowed, %" PRIu64 " cycles%s", c->wtxm, temp, (bad == STD_EMV) ? ", EMV cards 524288 at most" : "");
            check(r, R_WTX, STD_BOTH, bad, i, x, s);
        }
        c->last = x;
        return;         // what is due stays due
    }

    if (c->expect == EX_DESELECT) {
        check_both(r, R_DESELECT, is_deselect(pcb), i, x, "another answer than S(DESELECT)");
        if (is_deselect(pcb)) {
            check_both(r, R_DESELECT, (pcb & 0x08) == (q->data[0] & 0x08), i, x, "CID not as in the request");
            c->stage = ST_HALTED;
        }
        return;
    }
    if (is_deselect(pcb)) {
        check_both(r, R_DESELECT, false, i, x, "S(DESELECT) without a request");
        return;
    }
    check_both(r, R_PRESENCE, is_nak(pcb) == false, i, x, "a card never sends R(NAK)");

    const bool to_nak = is_nak(q->data[0]);
    if (c->expect == EX_REPEAT && c->last) {
        check_both(r, R_CHAIN, same_frame(x, c->last), i, x, "not the last block again");
    } else if (c->expect == EX_ACK) {
        const char *w = to_nak ? "the presence check is not answered with R(ACK)" : "a chained block is not answered with R(ACK)";
        check_both(r, to_nak ? R_PRESENCE : R_CHAIN, is_ack(pcb), i, x, w);
    } else if (c->expect == EX_I) {
        check_both(r, R_CHAIN, is_iblock(pcb), i, x, "R(ACK) where an I-block is due");
    }

    if (is_iblock(pcb) || is_ack(pcb)) {
        // a presence check is answered with the number of the last block, that is the other one
        if (c->expect == EX_ANY) {
            // the reader's block may not have come through, both numbers are possible
            c->num_card = num;
        } else {
            snprintf(s, sizeof(s), "number %u, the card is at %u", num, c->num_card);
            check_both(r, to_nak ? R_PRESENCE : R_BLOCKNUM, num == c->num_card, i, x, s);
        }
        if (num == c->num_pcd) {
            c->num_pcd ^= 1;
        }
    }
    if (is_iblock(pcb)) {
        c->chain_card = (pcb & 0x10) != 0;
        r->chains[1] += c->chain_card;
        if (c->chain_card) {
            check(r, R_CHAIN, STD_EMV, (inf_len(x) == 0) ? STD_EMV : 0, i, x, "a chained block without data");
        }
    }
    c->last = x;
    c->expect = EX_ANY;
}

// what is the same for both sides
static void check_block(result_t *r, const card_t *c, const xframe_t *x, size_t i) {
    const uint8_t pcb = x->data[0];
    const uint32_t room = x->response ? c->fsd : c->fsc;
    char s[120];

    const bool known = is_iblock(pcb) || is_rblock(pcb) || is_deselect(pcb) || is_wtx(pcb);
    snprintf(s, sizeof(s), "PCB %02X", pcb);
    check_both(r, R_PCB, known || (pcb & 0xF7) == 0xF0, i, x, s);

    if (known) {
        snprintf(s, sizeof(s), "PCB %02X, CID or NAD used", pcb);
        const bool addr = (pcb & 0x08) || (is_iblock(pcb) && (pcb & 0x04));
        if (x->response == false) {
            // EMV readers use neither
            check(r, R_PCB, STD_EMV, addr ? STD_EMV : 0, i, x, s);
        }
        if (pcb & 0x08) {
            snprintf(s, sizeof(s), "CID %u, assigned is %u", x->data[1] & 0x0F, c->cid);
            check_both(r, R_PCB, (x->data[1] & 0x0F) == c->cid, i, x, s);
        }
        if (is_rblock(pcb)) {
            check_both(r, R_PCB, inf_len(x) == 0, i, x, "an R-block with data");
        }
    }

    snprintf(s, sizeof(s), "%u bytes, %u allowed", x->len, room);
    check_both(r, R_SIZE, x->len <= room, i, x, s);
}

// A fragment of a card came before this answer: the time in between
static void check_quiet(result_t *r, const card_t *c, const xframe_t *x, const xframe_t *q, uint64_t noise_end, size_t i) {
    const uint32_t fdt = cycles(q->end / 4, x->start / 4);
    const uint32_t quiet = cycles(noise_end, x->start / 4);
    uint32_t need, is_quiet = quiet;
    if (x->type_b) {
        // counts to the start of TR1, which is 1264 at least and not in the trace. A longer one
        // makes it worse for the card, so this is the best case
        const uint32_t tr0 = (fdt > 1264) ? fdt - 1264 : 0;
        is_quiet = (quiet > 1264) ? quiet - 1264 : 0;
        need = MIN((tr0 > 1008) ? tr0 - 1008 : 0, 1408);
    } else {
        const uint32_t min = 9 * 128 + (last_bit(q) ? 84 : 20);
        need = MIN((fdt + 128 > min) ? fdt + 128 - min : 0, 1408);
    }
    char s[120];
    snprintf(s, sizeof(s), "%u cycles, %u needed", is_quiet, need);
    check(r, R_EMD, STD_EMV, (is_quiet + (c->rate_picc ? TOL_HBR : TOL_B) < need) ? STD_EMV : 0, i, x, s);
    r->emd_quiet = MIN(r->emd_quiet, is_quiet);
}

// Does it look like an EMV reader or card? Whatever breaks a rule of EMV and none of ISO/IEC 14443 speaks against it
static void profile(const result_t *r) {
    char why[2][400] = {{0}, {0}};
    uint32_t emv_only[2] = {0}, both[2] = {0};
    for (uint8_t i = 0; i < R_COUNT; i++) {
        if (i == R_CRC || i == R_PARITY) {
            continue;
        }
        for (uint8_t k = 0; k < 2; k++) {
            both[k] += (r->by[i][0][k] != 0);
            if (r->by[i][1][k] > r->by[i][0][k]) {
                emv_only[k]++;
                const size_t n = strlen(why[k]);
                snprintf(why[k] + n, sizeof(why[k]) - n, "%s%s", n ? ", " : "", rules[i].name);
            }
        }
    }
    char signs[300] = {0};
    uint8_t count = 0;
    const struct {
        bool seen;
        const char *name;
    } emv[] = {
        {r->polls_a && r->polls_b, "polls for A and B"},
        {r->halt_poll != 0, "HLTA after the ATQA while polling"},
        {r->ppse != 0, "selects 2PAY.SYS.DDF01"},
        {r->presence && r->presence_i == 0, "presence check with R(NAK)"},
    };
    for (size_t i = 0; i < ARRAYLEN(emv); i++) {
        if (emv[i].seen) {
            const size_t n = strlen(signs);
            snprintf(signs + n, sizeof(signs) - n, "%s%s", n ? ", " : "", emv[i].name);
            count++;
        }
    }

    PrintAndLogEx(INFO, "------------- " _CYAN_("ISO or EMV") " -------------");
    if (r->polls_a + r->polls_b == 0) {
        PrintAndLogEx(INFO, "Reader  no polling command in the trace, can't tell");
    } else if (emv_only[0] == 0 && count >= 2) {
        PrintAndLogEx(SUCCESS, "Reader  " _GREEN_("EMV") ", nothing speaks against it");
    } else if (emv_only[0] == 0) {
        PrintAndLogEx(INFO, "Reader  " _YELLOW_("could be either") ", nothing breaks EMV but little is typical for it");
    } else if (r->halt_poll || r->ppse) {
        PrintAndLogEx(INFO, "Reader  " _YELLOW_("polls like EMV but departs from it") ": %s", why[0]);
    } else {
        PrintAndLogEx(INFO, "Reader  " _YELLOW_("ISO/IEC 14443, not EMV") ": %s", why[0]);
    }
    if (count) {
        PrintAndLogEx(INFO, "        typical for EMV: %s", signs);
    }
    if (r->activations == 0) {
        PrintAndLogEx(INFO, "Card    not activated for ISO14443-4, can't tell");
    } else if (emv_only[1] == 0) {
        PrintAndLogEx(SUCCESS, "Card    " _GREEN_("fits EMV"));
    } else {
        PrintAndLogEx(INFO, "Card    " _YELLOW_("ISO/IEC 14443, not EMV") ": %s", why[1]);
    }
    for (uint8_t k = 0; k < 2; k++) {
        if (both[k]) {
            PrintAndLogEx(INFO, "        the %s also breaks %u rules of ISO/IEC 14443", k ? "card" : "reader", both[k]);
        }
    }
}

static const char *verdict(const result_t *r, uint8_t rule, uint8_t std, char *out, size_t n) {
    const char *ref = std ? rules[rule].emv : rules[rule].iso;
    if (ref == NULL) {
        snprintf(out, n, "%-13s", "no rule");
    } else if (r->checked[rule][std] == 0) {
        snprintf(out, n, "%-13s", (rule == R_EMD && std == 0) ? "not judged" : "not seen");
    } else if (r->failed[rule][std]) {
        char t[40];
        snprintf(t, sizeof(t), "%u of %u bad", r->failed[rule][std], r->checked[rule][std]);
        snprintf(out, n, _RED_("%-13s"), t);
    } else {
        char t[40];
        snprintf(t, sizeof(t), "ok ( %u )", r->checked[rule][std]);
        snprintf(out, n, _GREEN_("%-13s"), t);
    }
    return out;
}

int trace_check(const uint8_t *trace, uint32_t trace_len, uint8_t protocol, const char *csv, bool verbose) {
    xframe_t *fr = NULL;
    size_t n = 0;
    int res = trace_parse_frames(trace, trace_len, protocol, &fr, &n);
    if (res != PM3_SUCCESS) {
        return res;
    }
    if (n == 0) {
        PrintAndLogEx(WARNING, "no frames in the trace");
        free(fr);
        return PM3_ENODATA;
    }

    result_t r = {0};
    r.verbose = verbose;
    if (csv) {
        r.csv = fopen(csv, "wb");
        if (r.csv == NULL) {
            PrintAndLogEx(WARNING, "can't write `" _YELLOW_("%s") "`", csv);
            free(fr);
            return PM3_EFILE;
        }
        fprintf(r.csv, "Frame;Time;Sender;Name;Standard;Rule;Finding\n");
    }

    size_t felica = 0;
    for (size_t i = 0; i < n; i++) {
        felica += fr[i].felica;
    }
    if (felica) {
        felica_check(fr, n, r.csv, verbose);
    }
    if (felica == n) {
        goto done;
    }

    PrintAndLogEx(INFO, "------------- " _CYAN_("Findings") " -------------");
    PrintAndLogEx(INFO, "  Frame | Start / fc   | Violates  |");

    card_t c;
    card_reset(&c);
    r.emd_quiet = 0xFFFFFFFF;
    const xframe_t *q = NULL;       // last reader frame
    const xframe_t *ans = NULL;     // the answer to it
    bool ans_broken = false;
    bool noise = false;             // fragments of a card since then
    uint64_t noise_end = 0;

    for (size_t i = 0; i < n; i++) {
        const xframe_t *x = &fr[i];
        if (x->felica) {
            continue;
        }
        fix_end(&c, &fr[i]);

        // a 4 bit ACK / NAK, short frames and the ones of the anticollision loop have no CRC
        const bool no_crc = x->bits == 7 || is(x, "ATQA") || is(x, "ANTICOLLISION command") || is(x, "ANTICOLLISION response") || (x->response && x->len == 1);
        const bool bad_crc = (no_crc == false) && (crc_ok(x) == false);
        uint16_t bad_parity = 0;
        const bool has_parity = x->type_b == false && x->bits == 0 && x->len > 1;
        for (uint16_t k = 0; has_parity && k < x->len; k++) {
            bad_parity += (((x->parity[k >> 3] >> (7 - (k & 7))) & 1) != oddparity8(x->data[k]));
        }
        const bool broken = bad_crc || bad_parity;

        // Less than 4 bytes with an error, not in the anticollision: that is noise a reader has to ignore
        const bool init = q && ((is_poll(q) && q->type_b == false) || is(q, "ANTICOLLISION command") || is(q, "SELECT"));
        if (x->response && q && init == false && q->type_b == x->type_b && ans == NULL && x->len < 4 && (broken || x->len < 3)
                && (c.stage == ST_PROTOCOL || is(q, "RATS") || is(q, "ATTRIB") || is_poll(q))) {
            r.emd++;
            noise = true;
            noise_end = x->end / 4 - ((x->type_b || c.rate_picc) ? 0 : 64);
            if (verbose) {
                PrintAndLogEx(INFO, "  %5zu | %12" PRIu64 " |           | noise of the card (EMD), %u bytes", i + 1, x->start / 4, x->len);
            }
            continue;
        }

        if (no_crc == false) {
            check_both(&r, R_CRC, bad_crc == false, i, x, "wrong, a transmission or a sniffing error");
        }
        if (has_parity) {
            check_both(&r, R_PARITY, bad_parity == 0, i, x, "wrong, a collision, a transmission or a sniffing error");
        }

        const bool blocks = (c.stage == ST_PROTOCOL) && broken == false && x->len > 2 && strncmp(x->name, "PPS", 3) != 0 && is(x, "ATTRIB") == false && is(x, "HLTA") == false;
        if (x->response) {
            if (q == NULL || q->type_b != x->type_b) {
                continue;
            }
            if (ans) {
                check_both(&r, R_SEQ, false, i, x, "a second answer to the same command");
                continue;
            }
            if (noise && end_unknown(q) == false) {
                check_quiet(&r, &c, x, q, noise_end, i);
            }
            check_card(&r, &c, x, q, i, broken);
            if (blocks) {
                check_block(&r, &c, x, i);
                check_block_card(&r, &c, x, q, i);
            }
            ans = x;
            ans_broken = broken;
        } else if (broken == false) {
            if (is_poll(x)) {
                r.wtx_row = 0;
            }
            check_reader(&r, &c, x, q, ans, ans_broken, noise, i);
            if (blocks && is_poll(x) == false) {
                check_block(&r, &c, x, i);
                check_block_pcd(&r, &c, x, q, ans, ans_broken, i);
            }
            q = x;
            ans = NULL;
            ans_broken = false;
            noise = false;
        }
    }
    if (r.findings == 0) {
        PrintAndLogEx(INFO, "  none");
    }

    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "------------- " _CYAN_("ISO/IEC 14443 and EMV Contactless Level 1") " -------------");
    PrintAndLogEx(INFO, " Who    | What                             | ISO/IEC 14443 | EMV L1 v4.0   | Clauses");
    PrintAndLogEx(INFO, "--------+----------------------------------+---------------+---------------+------------------------");
    uint32_t bad[2] = {0}, seen[2] = {0};
    for (uint8_t i = 0; i < R_COUNT; i++) {
        char a[64], b[64];
        PrintAndLogEx(INFO, " %-6s | %-32s | %s | %s | %s%s%s", rules[i].side, rules[i].name,
                      verdict(&r, i, 0, a, sizeof(a)), verdict(&r, i, 1, b, sizeof(b)),
                      rules[i].iso ? rules[i].iso : "", rules[i].iso ? "; EMV " : "EMV ", rules[i].emv ? rules[i].emv : "-");
        for (uint8_t k = 0; k < 2; k++) {
            bad[k] += (r.failed[i][k] != 0);
            seen[k] += (r.checked[i][k] != 0);
        }
    }
    PrintAndLogEx(NORMAL, "");
    for (uint8_t k = 0; k < 2; k++) {
        PrintAndLogEx(bad[k] ? WARNING : SUCCESS, "%-13s  %u of %u rules seen are violated", k ? "EMV L1 v4.0" : "ISO/IEC 14443", bad[k], seen[k]);
    }
    PrintAndLogEx(NORMAL, "");
    profile(&r);
    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "Seen    %u activations, chained blocks %u by the reader %u by the card, %u S(WTX) (%u in a row at most)",
                  r.activations, r.chains[0], r.chains[1], r.wtx, r.wtx_max);
    PrintAndLogEx(INFO, "        %u presence checks with R(NAK), %u with an empty I-block, %u S(DESELECT)", r.presence, r.presence_i, r.deselects);
    if (r.emd) {
        PrintAndLogEx(INFO, "        %u fragments of a card before its answer (EMD)", r.emd);
    }
    PrintAndLogEx(INFO, "Not in a trace: field strength, modulation index and pulse shapes, load modulation,");
    PrintAndLogEx(INFO, "carrier frequency, EGT, SOF and EOF lengths. This is no conformance test");

done:
    if (r.csv) {
        const bool werr = ferror(r.csv) != 0;
        if (fclose(r.csv) != 0 || werr) {
            PrintAndLogEx(WARNING, "error writing `" _YELLOW_("%s") "`", csv);
            res = PM3_EFILE;
        } else {
            PrintAndLogEx(SUCCESS, "saved " _YELLOW_("%s"), csv);
        }
    }
    free(fr);
    return res;
}
