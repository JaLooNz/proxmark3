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
    [R_WTX]         = {"both",   "S(WTX)",                           "14443-4 7.4",        "10.2.2"},
};

typedef struct {
    uint32_t checked[R_COUNT][2];   // [0] ISO, [1] EMV
    uint32_t failed[R_COUNT][2];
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

// Of the card being talked to
typedef struct {
    bool active;            // ISO14443-4, blocks
    bool ats, pps_ok;       // a PPS may come
    uint8_t ta;
    uint8_t cid;
    uint8_t rate_pcd, rate_picc;
    uint8_t want_pcd, want_picc;
    uint32_t fsc, fsd;
    uint32_t fwt;           // carrier cycles
    uint32_t wtx;           // multiplier for the next answer
    uint32_t sfgt;          // to keep before the next reader frame
    int8_t num_pcd;         // block number of the last I-block, -1 none
    uint8_t wtxm;           // asked for, to be echoed
    bool have_atqb;
    uint8_t atqb[14];
    uint32_t tr2;
    bool tr_reduced;        // ATTRIB allowed a shorter TR0 or TR1
    uint8_t uid[5];
    bool have_uid;
    bool uid_open;          // more cascade levels follow
} card_t;

static void card_reset(card_t *c) {
    memset(c, 0, sizeof(*c));
    c->num_pcd = -1;
    c->fsc = 32;
    c->fsd = 256;
    c->fwt = 65536;
    c->tr2 = 1792;
    c->wtx = 1;
}

static void check_reader(result_t *r, card_t *c, const xframe_t *fr, size_t i) {
    const xframe_t *x = &fr[i];
    const uint8_t *d = x->data;
    char s[120];

    if (is_poll(x)) {
        const bool b = x->type_b;
        check(r, R_POLL_CMD, STD_EMV, (is(x, "WUPA") || is(x, "WUPB")) ? 0 : STD_EMV, i, x, "REQA / REQB instead");

        // the reader frame before, and whether it was answered
        if (i) {
            const xframe_t *p = &fr[i - 1];
            const uint32_t gap = (x->start > p->end) ? (x->start - p->end) / 4 : 0;
            const bool again = (p->response == false) && strcmp(p->name, x->name) == 0;
            // ISO/IEC 14443-3: 7000/fc from start to start of two REQA / WUPA
            const uint32_t between = (x->start - p->start) / 4;
            const bool iso = again && b == false;
            // EMV: tP of 5.1 ms unmodulated carrier, a retransmission after 3 ms
            const uint32_t need = again ? US(3000) : US(5100);
            uint8_t bad = (iso && between + TOL_A < 7000) ? STD_ISO : 0;
            bad |= (gap + TOL_B < need) ? STD_EMV : 0;
            snprintf(s, sizeof(s), "%u cycles, %u needed", (bad & STD_EMV) ? gap : between, (bad & STD_EMV) ? need : 7000);
            check(r, R_GUARD, (iso ? STD_ISO : 0) | STD_EMV, bad, i, x, s);
        }
        card_reset(c);
    }

    if (x->bits == 7) {
        return;
    }

    // the time since the card's last frame
    if (i && fr[i - 1].response && is_poll(x) == false) {
        const xframe_t *p = &fr[i - 1];
        uint32_t end = 0;
        // the trace has a type A frame end after its end of communication, a type B one after EOF
        if (x->type_b) {
            end = 1280 >> c->rate_picc;
        } else if (c->rate_picc == 0) {
            end = last_bit(p) ? 128 : 64;
        }
        const uint64_t from = p->end / 4 - end;
        const uint32_t gap = (x->start / 4 > from) ? x->start / 4 - from : 0;
        const uint32_t tol = (c->rate_picc || c->rate_pcd) ? TOL_HBR : x->type_b ? TOL_B : TOL_A;
        const uint32_t iso = x->type_b ? c->tr2 : 1172;
        uint8_t bad = (gap + tol < iso) ? STD_ISO : 0;
        bad |= (gap + tol < 6780) ? STD_EMV : 0;
        snprintf(s, sizeof(s), "%u cycles, %u needed", gap, (bad & STD_ISO) ? iso : 6780);
        check(r, x->type_b ? R_FDT_B_PCD : R_FDT_A_PCD, STD_BOTH, bad, i, x, s);

        if (c->sfgt) {
            snprintf(s, sizeof(s), "%u cycles, %u asked for", gap, c->sfgt);
            check_both(r, R_SFGT, gap + tol >= c->sfgt, i, x, s);
            c->sfgt = 0;
        }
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

static void check_card(result_t *r, card_t *c, const xframe_t *fr, size_t i, bool broken) {
    const xframe_t *x = &fr[i];
    const xframe_t *q = &fr[i - 1];     // the reader's
    const uint8_t *d = x->data;
    char s[120];
    const bool hbr = c->rate_pcd || c->rate_picc;
    const uint32_t fdt = (x->start > q->end) ? (x->start - q->end) / 4 : 0;

    if (is(q, "HLTA")) {
        check_both(r, R_HALT, fdt > US(1000), i, x, "an answer within 1 ms, that means not halted");
        return;
    }

    // ---- timing
    if (x->type_b) {
        if (c->tr_reduced == false) {
            uint32_t iso_max = is(x, "ATQB") ? 4096 + 3200 : 0;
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
    if (c->active || is(x, "ATS") || is(x, "ATTRIB response")) {
        // S(DESELECT) has a waiting time of its own, as long as the activation's
        const uint64_t lim = ((c->active || x->type_b) && is(q, "S(DESELECT)") == false) ? (uint64_t)c->fwt * c->wtx : 65536;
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
    if (is(x, "SAK") && x->len == 3) {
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
        c->active = true;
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
        c->fsc = frame_size(fsci);
        c->fwt = 4096U << ((fwi == 15) ? 4 : fwi);
        c->sfgt = 0;
        c->tr2 = tr2[(prot >> 1) & 0x03];
        return;
    }
    if (is(x, "ATTRIB response")) {
        check_both(r, R_ATTRIB_RESP, (d[0] & 0x0F) == c->cid, i, x, "another CID than in ATTRIB");
        c->rate_pcd = c->want_pcd;
        c->rate_picc = c->want_picc;
        c->active = true;
        return;
    }
}

// ISO14443-4 blocks, both sides
static void check_block(result_t *r, card_t *c, const xframe_t *x, const xframe_t *q, size_t i) {
    const uint8_t pcb = x->data[0];
    const uint32_t room = x->response ? c->fsd : c->fsc;
    char s[120];

    if (x->len < 3) {
        return;
    }

    const bool iblock = (pcb & 0xE2) == 0x02;
    const bool rblock = (pcb & 0xE6) == 0xA2;
    const bool sdes = (pcb & 0xF7) == 0xC2;
    const bool swtx = (pcb & 0xF7) == 0xF2;
    snprintf(s, sizeof(s), "PCB %02X", pcb);
    check_both(r, R_PCB, iblock || rblock || sdes || swtx || (pcb & 0xF7) == 0xF0, i, x, s);

    // EMV readers use neither CID nor NAD
    if ((iblock || rblock || sdes || swtx) && x->response == false) {
        snprintf(s, sizeof(s), "PCB %02X, CID or NAD used", pcb);
        check(r, R_PCB, STD_EMV, ((pcb & 0x08) || (iblock && (pcb & 0x04))) ? STD_EMV : 0, i, x, s);
    }

    snprintf(s, sizeof(s), "%u bytes, %u allowed", x->len, room);
    check_both(r, R_SIZE, x->len <= room, i, x, s);

    if (swtx && x->len >= 4) {
        const uint8_t wtxm = x->data[(pcb & 0x08) ? 2 : 1] & 0x3F;
        if (x->response) {
            snprintf(s, sizeof(s), "WTXM %u, 1 to 59 allowed", wtxm);
            check_both(r, R_WTX, wtxm >= 1 && wtxm <= 59, i, x, s);
            c->wtxm = wtxm;
        } else {
            snprintf(s, sizeof(s), "WTXM %u, the card asked for %u", wtxm, c->wtxm);
            check_both(r, R_WTX, wtxm == c->wtxm, i, x, s);
            c->wtx = MAX(1, wtxm);
        }
    }

    // the reader starts with 0 and toggles after an I-block or R(ACK) with its number,
    // the card answers with the number it got
    if (x->response == false && iblock) {
        if (c->num_pcd < 0) {
            check_both(r, R_BLOCKNUM, (pcb & 1) == 0, i, x, "the first I-block has number 1");
        }
        c->num_pcd = pcb & 1;
    } else if (x->response == false && rblock) {
        // R(ACK) in the card's chain carries the next number, R(NAK) the current
        if ((pcb & 0x10) == 0) {
            c->num_pcd = pcb & 1;
        }
    } else if (x->response && (iblock || (rblock && (pcb & 0x10) == 0)) && c->num_pcd >= 0 && q) {
        const bool to_nak = (q->data[0] & 0xF6) == 0xB2;
        if (to_nak == false) {
            snprintf(s, sizeof(s), "number %u in answer to %d", pcb & 1, c->num_pcd);
            check_both(r, R_BLOCKNUM, (pcb & 1) == c->num_pcd, i, x, s);
        }
    }
}

static const char *verdict(const result_t *r, uint8_t rule, uint8_t std, char *out, size_t n) {
    const char *ref = std ? rules[rule].emv : rules[rule].iso;
    if (ref == NULL) {
        snprintf(out, n, "%-13s", "no rule");
    } else if (r->checked[rule][std] == 0) {
        snprintf(out, n, "%-13s", "not seen");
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

    PrintAndLogEx(INFO, "------------- " _CYAN_("Findings") " -------------");
    PrintAndLogEx(INFO, "  Frame | Start / fc   | Violates  |");

    card_t c;
    card_reset(&c);
    for (size_t i = 0; i < n; i++) {
        const xframe_t *x = &fr[i];
        bool broken = false;

        // a 4 bit ACK / NAK, short frames and the ones of the anticollision loop have no CRC
        const bool no_crc = x->bits == 7 || is(x, "ATQA") || is(x, "ANTICOLLISION command") || is(x, "ANTICOLLISION response") || (x->response && x->len == 1);
        if (no_crc == false) {
            const bool ok = crc_ok(x);
            check_both(&r, R_CRC, ok, i, x, "wrong, a transmission or a sniffing error");
            broken |= (ok == false);
        }
        if (x->type_b == false && x->bits == 0 && x->len > 1) {
            uint16_t bad = 0;
            for (uint16_t k = 0; k < x->len; k++) {
                bad += (((x->parity[k >> 3] >> (7 - (k & 7))) & 1) != oddparity8(x->data[k]));
            }
            check_both(&r, R_PARITY, bad == 0, i, x, "wrong, a collision, a transmission or a sniffing error");
            broken |= (bad != 0);
        }

        const xframe_t *q = (i && fr[i - 1].response == false && fr[i - 1].type_b == x->type_b) ? &fr[i - 1] : NULL;
        const bool blocks = c.active;
        if (x->response) {
            if (q) {
                check_card(&r, &c, fr, i, broken);
            }
        } else if (broken == false) {
            check_reader(&r, &c, fr, i);
        }
        if (blocks && c.active && broken == false && is(x, "PPS") == false && is(x, "PPS response") == false && is(x, "ATTRIB") == false) {
            check_block(&r, &c, x, q, i);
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
    PrintAndLogEx(INFO, "Not in a trace: field strength, modulation index and pulse shapes, load modulation,");
    PrintAndLogEx(INFO, "carrier frequency, EGT, SOF and EOF lengths. This is no conformance test");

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
