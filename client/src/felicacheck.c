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
// Checks the FeliCa frames of a trace, a part of `trace check`: how the frames
// are made, and when a card answers. EMV Contactless has no FeliCa, so there is
// no verdict for it. This is no conformance test.
//
// The frames here start with the sync code: B2 4D, length, code, ..., CRC
//-----------------------------------------------------------------------------
#include "felicacheck.h"

#include <inttypes.h>
#include <string.h>

#include "commonutil.h"
#include "crc16.h"
#include "protocols.h"
#include "ui.h"

#define MAX_LISTED  40
#define MAX_CARDS   16

// Carrier cycles. The time stamps are good for some +-70, from simulated signals
#define TOL             160
#define SLOT_FIRST      (512 * 64)      // from the end of a polling to the first time slot
#define SLOT            (256 * 64)
#define RESPONSE_UNIT   (256 * 16)      // T of the maximum response time

#define OFS_LEN     2
#define OFS_CODE    3
#define OFS_IDM     4
#define OFS_PMM     12
#define OFS_DATA    12

typedef enum {
    F_CRC,
    F_LENGTH,
    F_TSN,
    F_CODE,
    F_IDM,
    F_RATE,
    F_ONE,
    F_SLOT,
    F_POLL_RES,
    F_TIME,
    F_WAIT,
    F_BLOCKS,
    F_COUNT
} frule_t;

static const struct {
    const char *side;
    const char *name;
} rules[F_COUNT] = {
    [F_CRC]      = {"both",   "CRC"},
    [F_LENGTH]   = {"both",   "length byte"},
    [F_TSN]      = {"reader", "polling, number of time slots"},
    [F_CODE]     = {"card",   "answer code is the one of the command + 1"},
    [F_IDM]      = {"card",   "answer has the IDm of the command"},
    [F_RATE]     = {"card",   "answer at the bit rate of the command"},
    [F_ONE]      = {"card",   "one answer to a command"},
    [F_SLOT]     = {"card",   "polling answers in the time slots"},
    [F_POLL_RES] = {"card",   "polling answer length"},
    [F_TIME]     = {"card",   "answers in the time its PMm tells"},
    [F_WAIT]     = {"reader", "waits for the time the PMm tells"},
    [F_BLOCKS]   = {"card",   "blocks read as many as asked for"},
};

typedef struct {
    uint32_t checked[F_COUNT];
    uint32_t failed[F_COUNT];
    uint32_t findings;
    FILE *csv;
    bool verbose;
    uint8_t cards[MAX_CARDS][16];   // IDm and PMm
    uint8_t cards_n;
} fcheck_t;

static uint32_t cycles(uint64_t from, uint64_t to) {
    return (to <= from) ? 0 : (uint32_t)MIN((to - from) / 4, 0xFFFFFFFFULL);
}

static void check(fcheck_t *c, frule_t rule, bool ok, size_t i, const xframe_t *x, const char *what) {
    c->checked[rule]++;
    if (ok) {
        return;
    }
    c->failed[rule]++;
    c->findings++;
    if (c->csv) {
        fprintf(c->csv, "%zu;%" PRIu64 ";%s;%s;FeliCa;%s;%s\n", i + 1, x->start / 4, x->response ? "card" : "reader", x->name, rules[rule].name, what);
    }
    if (c->verbose || c->findings <= MAX_LISTED) {
        PrintAndLogEx(INFO, "  %5zu | %12" PRIu64 " | %s: %s", i + 1, x->start / 4, rules[rule].name, what);
    } else if (c->findings == MAX_LISTED + 1) {
        PrintAndLogEx(INFO, "  ... more, `" _YELLOW_("-v") "` lists all");
    }
}

// the ones with the IDm in the clear, in the command and in the answer
static bool has_idm(const xframe_t *x) {
    if (x->len < OFS_IDM + 8 + 2) {
        return false;
    }
    switch (x->data[OFS_CODE] & 0xFE) {
        case FELICA_REQUEST_SERVICE_REQ:
        case FELICA_REQUEST_RESPONSE_REQ:
        case FELICA_READ_WITHOUT_ENCRYPTION_REQ:
        case FELICA_WRITE_WITHOUT_ENCRYPTION_REQ:
        case FELICA_SEARCH_SERVICE_CODE_REQ:
        case FELICA_REQUEST_SYSTEM_CODE_REQ:
        case FELICA_AUTHENTICATION1_REQ:
            return true;
        default:
            return false;
    }
}

static const uint8_t *find_pmm(const fcheck_t *c, const uint8_t *idm) {
    for (uint8_t i = 0; i < c->cards_n; i++) {
        if (memcmp(c->cards[i], idm, 8) == 0) {
            return c->cards[i] + 8;
        }
    }
    return NULL;
}

static void keep_card(fcheck_t *c, const uint8_t *idm_pmm) {
    uint8_t i = 0;
    while (i < c->cards_n && memcmp(c->cards[i], idm_pmm, 8)) {
        i++;
    }
    if (i == MAX_CARDS) {
        return;
    }
    memcpy(c->cards[i], idm_pmm, 16);
    if (i == c->cards_n) {
        c->cards_n++;
    }
}

// blocks a read or write names, 0 if the command is cut short
static uint8_t blocks_asked(const xframe_t *x) {
    if (x->len <= OFS_DATA + 2) {
        return 0;
    }
    const uint32_t at = OFS_DATA + 1 + 2U * x->data[OFS_DATA];
    return (at + 2 < x->len) ? x->data[at] : 0;
}

// The maximum response time in cycles, 0 if it is not known: T * [(B + 1) * n + (A + 1)] * 4 ^ E
static uint32_t response_time(const fcheck_t *c, const xframe_t *q) {
    if (has_idm(q) == false) {
        return 0;
    }
    const uint8_t *pmm = find_pmm(c, q->data + OFS_IDM);
    if (pmm == NULL) {
        return 0;
    }
    uint8_t p, n = 0;
    switch (q->data[OFS_CODE]) {
        case FELICA_REQUEST_SERVICE_REQ:
            p = pmm[2];
            n = (q->len > OFS_DATA + 2) ? q->data[OFS_DATA] : 0;
            break;
        case FELICA_REQUEST_RESPONSE_REQ:
        case FELICA_REQUEST_SYSTEM_CODE_REQ:
            p = pmm[3];
            break;
        case FELICA_READ_WITHOUT_ENCRYPTION_REQ:
            p = pmm[5];
            n = blocks_asked(q);
            break;
        case FELICA_WRITE_WITHOUT_ENCRYPTION_REQ:
            p = pmm[6];
            n = blocks_asked(q);
            break;
        default:
            return 0;
    }
    return RESPONSE_UNIT * ((((p >> 3) & 7) + 1U) * n + ((p & 7) + 1U)) << (2 * (p >> 6));
}

static uint32_t bit_time(const xframe_t *x) {
    return cycles(x->start, x->end) / (48 + x->len * 8U) < 48 ? 32 : 64;
}

static void check_answer(fcheck_t *c, const xframe_t *x, const xframe_t *q, bool first, size_t i) {
    char s[100];
    const uint8_t cmd = q->data[OFS_CODE];
    const uint8_t code = x->data[OFS_CODE];

    snprintf(s, sizeof(s), "%02X to the command %02X", code, cmd);
    check(c, F_CODE, code == cmd + 1, i, x, s);
    if (code != cmd + 1) {
        return;
    }
    if (x->long_frame == false && q->long_frame == false) {
        check(c, F_RATE, bit_time(x) == bit_time(q), i, x, "another rate");
    }

    const uint32_t gap = cycles(q->end, x->start);
    if (cmd == FELICA_POLLING_REQ) {
        if (q->len < 10) {
            return;
        }
        const uint8_t slots = q->data[7] + 1;
        const uint32_t end = SLOT_FIRST + slots * SLOT;
        snprintf(s, sizeof(s), "%u cycles after the command, %u slots last from %u to %u", gap, slots, SLOT_FIRST, end);
        // where a slot starts is not checked: a preamble may be longer than what the sniffer assumes
        check(c, F_SLOT, gap + TOL >= SLOT_FIRST && gap <= end + TOL, i, x, s);
        // without request data 18 bytes, with it 20, a card that does not know the request leaves it out
        const uint8_t len = x->data[OFS_LEN];
        snprintf(s, sizeof(s), "%u bytes to request code %u", len, q->data[6]);
        check(c, F_POLL_RES, len == 18 || (len == 20 && q->data[6] != 0), i, x, s);
        if (x->len >= OFS_PMM + 8 + 2) {
            keep_card(c, x->data + OFS_IDM);
        }
        return;
    }

    check(c, F_ONE, first, i, x, "one more answer to the same command");
    if (has_idm(q) && has_idm(x)) {
        check(c, F_IDM, memcmp(q->data + OFS_IDM, x->data + OFS_IDM, 8) == 0, i, x, "another IDm");
    }
    const uint32_t max = response_time(c, q);
    if (max && first && q->long_frame == false) {
        snprintf(s, sizeof(s), "%u cycles, %u at most", gap, max);
        check(c, F_TIME, gap <= max + TOL, i, x, s);
    }
    // status flags 00: then the number of blocks and 16 bytes each
    if (cmd == FELICA_READ_WITHOUT_ENCRYPTION_REQ && x->len >= OFS_DATA + 5 && x->data[OFS_DATA] == 0) {
        const uint8_t asked = blocks_asked(q), got = x->data[OFS_DATA + 2];
        snprintf(s, sizeof(s), "%u of %u, in a frame of %u bytes", got, asked, x->data[OFS_LEN]);
        check(c, F_BLOCKS, got == asked && x->data[OFS_LEN] == 13 + 16 * got, i, x, s);
    }
}

void felica_check(const xframe_t *fr, size_t n, FILE *csv, bool verbose) {
    fcheck_t c = {0};
    c.csv = csv;
    c.verbose = verbose;

    PrintAndLogEx(INFO, "------------- " _CYAN_("FeliCa findings") " -------------");

    const xframe_t *q = NULL;       // last command, a whole one
    bool answered = false;
    uint32_t count[2][2] = {{0}};   // [card][424 kbit/s]
    uint32_t gap_card = 0xFFFFFFFF, gap_reader = 0xFFFFFFFF;
    uint64_t card_end = 0;

    for (size_t i = 0; i < n; i++) {
        const xframe_t *x = &fr[i];

        // any frame of the reader ends the wait for an answer
        if (x->response == false && q && answered == false && q->long_frame == false) {
            const uint32_t max = response_time(&c, q);
            if (max) {
                char s[80];
                const uint32_t gap = cycles(q->end, x->start);
                snprintf(s, sizeof(s), "next command after %u cycles without an answer, the card may take %u", gap, max);
                check(&c, F_WAIT, gap + TOL >= max, i, x, s);
            }
        }
        if (x->felica == false) {
            if (x->response == false) {
                q = NULL;
                card_end = 0;
            }
            continue;
        }

        if (x->long_frame == false) {
            count[x->response][bit_time(x) == 32]++;
        }
        char s[60];
        const uint8_t len = x->data[OFS_LEN];
        snprintf(s, sizeof(s), "it says %u, the frame has %u", len, x->len - 4);
        const bool whole = (len >= 2 && len + 4 == x->len);
        check(&c, F_LENGTH, whole, i, x, s);
        // the CRC does not cover the sync code
        const bool crc = whole && check_crc(CRC_FELICA, x->data + 2, x->len - 2);
        if (whole) {
            check(&c, F_CRC, crc, i, x, "wrong, a collision, a transmission or a sniffing error");
        }

        if (x->response) {
            if (q && crc) {
                gap_card = MIN(gap_card, cycles(q->end, x->start));
                check_answer(&c, x, q, answered == false, i);
            }
            // a broken one is an answer as well
            answered = true;
            card_end = x->end;
            continue;
        }

        if (card_end) {
            gap_reader = MIN(gap_reader, cycles(card_end, x->start));
            card_end = 0;
        }
        q = crc ? x : NULL;
        answered = false;
        if (crc && x->data[OFS_CODE] == FELICA_POLLING_REQ && x->len >= 10) {
            const uint8_t tsn = x->data[7];
            snprintf(s, sizeof(s), "time slot number %02X", tsn);
            check(&c, F_TSN, tsn == 0 || tsn == 1 || tsn == 3 || tsn == 7 || tsn == 15, i, x, s);
        }
    }
    if (c.findings == 0) {
        PrintAndLogEx(INFO, "  none");
    }

    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "------------- " _CYAN_("FeliCa, JIS X 6319-4") " -------------");
    PrintAndLogEx(INFO, " Who    | What                                      | FeliCa");
    PrintAndLogEx(INFO, "--------+-------------------------------------------+---------------");
    uint32_t bad = 0, seen = 0;
    for (uint8_t i = 0; i < F_COUNT; i++) {
        char t[64] = "not seen";
        if (c.failed[i]) {
            snprintf(t, sizeof(t), _RED_("%u of %u bad"), c.failed[i], c.checked[i]);
        } else if (c.checked[i]) {
            snprintf(t, sizeof(t), _GREEN_("ok ( %u )"), c.checked[i]);
        }
        PrintAndLogEx(INFO, " %-6s | %-41s | %s", rules[i].side, rules[i].name, t);
        bad += (c.failed[i] != 0);
        seen += (c.checked[i] != 0);
    }
    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(bad ? WARNING : SUCCESS, "FeliCa         %u of %u rules seen are violated. EMV Contactless has none for it", bad, seen);
    PrintAndLogEx(INFO, "Seen    reader %u frames at 212 and %u at 424 kbit/s, cards %u and %u, %u different IDm",
                  count[0][0], count[0][1], count[1][0], count[1][1], c.cards_n);
    if (gap_card != 0xFFFFFFFF) {
        PrintAndLogEx(INFO, "        shortest delay of a card %u cycles", gap_card);
    }
    if (gap_reader != 0xFFFFFFFF) {
        PrintAndLogEx(INFO, "        shortest delay of the reader after a card %u cycles", gap_reader);
    }
    PrintAndLogEx(NORMAL, "");
}
