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
// Export of ISO14443 traces to the frame list, FrameLayer and HigherLayer file
// formats of contactless test tools. Times there are in quarters of a carrier
// cycle, and in microseconds with one decimal.
//-----------------------------------------------------------------------------
#include "traceexport.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#include "cmdhflist.h"
#include "commonutil.h"
#include "crc16.h"
#include "fileutils.h"
#include "pm3_cmd.h"
#include "protocols.h"
#include "ui.h"

#define EXPORT_WRITER "Proxmark3.Client.TraceExport"
#define EXPORT_VERSION "1.0.0"
#define T_VAL "SerializableTypes."
#define T_NF "NearField.Core."

typedef struct {
    uint8_t *data;
    size_t len;
    bool response;
    bool deselect;
    bool activation;        // the first APDU after a RATS or an ATTRIB
    uint64_t start;
    uint64_t end;
} xapdu_t;

// tenths of a microsecond, rounded
static uint64_t tenth_us(uint64_t q) {
    return (q * 1000 + 2712) / 5424;
}

static void us_plain(char *s, size_t n, uint64_t q) {
    uint64_t t = tenth_us(q);
    snprintf(s, n, "%" PRIu64 ".%" PRIu64, t / 10, t % 10);
}

// 1,234,567.8
static void us_grouped(char *s, size_t n, uint64_t q) {
    uint64_t t = tenth_us(q);
    char d[24];
    int len = snprintf(d, sizeof(d), "%" PRIu64, t / 10);
    size_t o = 0;
    for (int i = 0; i < len && o + 2 < n; i++) {
        if (i && (len - i) % 3 == 0) {
            s[o++] = ',';
        }
        s[o++] = d[i];
    }
    snprintf(s + o, n - o, ".%" PRIu64, t % 10);
}

static void put_hex(FILE *f, const uint8_t *d, size_t n, bool upper) {
    for (size_t i = 0; i < n; i++) {
        fprintf(f, upper ? "%02X" : "%02x", d[i]);
    }
}

static void put_instant(FILE *f, const char *ind, const char *tag, const char *kind, uint64_t q) {
    fprintf(f, "%s<Tag name=\"%s\" value=\"" T_NF "%s {&quot;FrequencyInHertz&quot;:13560000,&quot;Samples&quot;:%" PRIu64 "}\" />\n", ind, tag, kind, q);
}

static void put_micros(FILE *f, const char *ind, const char *tag, uint64_t q) {
    char s[32];
    us_plain(s, sizeof(s), q);
    fprintf(f, "%s<Tag name=\"%s\" value=\"" T_VAL "NumericValue %s\" />\n", ind, tag, s);
}

static void put_name(FILE *f, const char *ind, const char *name) {
    if (name[0]) {
        fprintf(f, "%s<Tag name=\"Generic.Name\" value=\"" T_VAL "StringValue &quot;%s&quot;\" />\n", ind, name);
    }
}

// ISO/IEC 14443-4 blocks, the same for both types. Empty when it is none
static const char *block_name(const uint8_t *d, uint16_t len) {
    if (len < 3) {
        return "";
    }
    if ((d[0] & 0xE2) == 0x02) {
        return "I-block";
    }
    if ((d[0] & 0xE6) == 0xA2 && len <= 4) {
        return (d[0] & 0x10) ? "R(NAK)" : "R(ACK)";
    }
    if ((d[0] & 0xF7) == 0xC2 && len <= 4) {
        return "S(DESELECT)";
    }
    if ((d[0] & 0xF7) == 0xF2 && len <= 5) {
        return "S(WTX)";
    }
    if ((d[0] & 0xF7) == 0xF0) {
        return "S(PARAMETERS)";
    }
    return "";
}

static const char *frame_name(const xframe_t *x, const char *last_cmd) {
    const uint8_t *d = x->data;
    const uint16_t len = x->len;

    if (x->response) {
        static const char *const answers[][2] = {
            {"REQA", "ATQA"}, {"WUPA", "ATQA"}, {"ANTICOLLISION command", "ANTICOLLISION response"},
            {"SELECT", "SAK"}, {"RATS", "ATS"}, {"PPS", "PPS response"},
            {"REQB", "ATQB"}, {"WUPB", "ATQB"}, {"Slot-MARKER", "ATQB"},
            {"ATTRIB", "ATTRIB response"}, {"HLTB", "HLTB response"},
        };
        for (size_t i = 0; i < ARRAYLEN(answers); i++) {
            if (strcmp(last_cmd, answers[i][0]) == 0) {
                return answers[i][1];
            }
        }
        return block_name(d, len);
    }

    if (x->type_b) {
        if (len == 5 && d[0] == ISO14443B_REQB) {
            return (d[2] & 0x08) ? "WUPB" : "REQB";
        }
        if (len == 3 && (d[0] & 0x0F) == 0x05) {
            return "Slot-MARKER";
        }
        if (len >= 11 && d[0] == ISO14443B_ATTRIB) {
            return "ATTRIB";
        }
        if (len == 7 && d[0] == ISO14443B_HALT) {
            return "HLTB";
        }
        if (len > 3 && d[0] == ECP_HEADER) {
            return "VASUP-B";
        }
        return block_name(d, len);
    }

    if (x->bits == 7) {
        return (d[0] == ISO14443A_CMD_REQA) ? "REQA" : (d[0] == ISO14443A_CMD_WUPA) ? "WUPA" : "";
    }
    if (len > 3 && d[0] == ECP_HEADER) {
        return "VASUP-A";
    }
    if (len == 4 && d[0] == ISO14443A_CMD_HALT && d[1] == 0x00) {
        return "HLTA";
    }
    if (len >= 2 && (d[0] == 0x93 || d[0] == 0x95 || d[0] == 0x97)) {
        if (d[1] == 0x70 && len == 9) {
            return "SELECT";
        }
        if (d[1] >= 0x20 && d[1] < 0x70) {
            return "ANTICOLLISION command";
        }
    }
    if (len == 4 && d[0] == ISO14443A_CMD_RATS) {
        return "RATS";
    }
    if (len >= 4 && len <= 5 && (d[0] & 0xF0) == ISO14443A_CMD_PPS) {
        return "PPS";
    }
    return block_name(d, len);
}

// names of ISO/IEC 7816-4 instructions. The classes with a meaning of their own share them
static const char *ins_name(const uint8_t *d, size_t len) {
    static const struct {
        uint8_t ins;
        const char *name;
    } names[] = {
        {0x04, "DEACTIVATE FILE"}, {0x0E, "ERASE BINARY"}, {0x0F, "ERASE BINARY"}, {0x10, "PERFORM SCQL OPERATION"},
        {0x20, "VERIFY"}, {0x21, "VERIFY"}, {0x22, "MANAGE SECURITY ENVIRONMENT"}, {0x24, "CHANGE REFERENCE DATA"},
        {0x2A, "PERFORM SECURITY OPERATION"}, {0x2C, "RESET RETRY COUNTER"}, {0x44, "ACTIVATE FILE"},
        {0x46, "GENERATE ASYMMETRIC KEY PAIR"}, {0x70, "MANAGE CHANNEL"}, {0x82, "EXTERNAL AUTHENTICATE"},
        {0x84, "GET CHALLENGE"}, {0x86, "GENERAL AUTHENTICATE"}, {0x87, "GENERAL AUTHENTICATE"},
        {0x88, "INTERNAL AUTHENTICATE"}, {0xA0, "SEARCH BINARY"}, {0xA1, "SEARCH BINARY"}, {0xA2, "SEARCH RECORD"},
        {0xA4, "SELECT"}, {0xB0, "READ BINARY"}, {0xB1, "READ BINARY"}, {0xB2, "READ RECORD"}, {0xB3, "READ RECORD"},
        {0xC0, "GET RESPONSE"}, {0xC2, "ENVELOPE"}, {0xC3, "ENVELOPE"}, {0xCA, "GET DATA"}, {0xCB, "GET DATA"},
        {0xD0, "WRITE BINARY"}, {0xD1, "WRITE BINARY"}, {0xD2, "WRITE RECORD"}, {0xD6, "UPDATE BINARY"},
        {0xD7, "UPDATE BINARY"}, {0xDA, "PUT DATA"}, {0xDB, "PUT DATA"}, {0xDC, "UPDATE RECORD"},
        {0xDD, "UPDATE RECORD"}, {0xE0, "CREATE FILE"}, {0xE2, "APPEND RECORD"}, {0xE4, "DELETE FILE"},
        {0xE6, "TERMINATE DF"}, {0xE8, "TERMINATE EF"}, {0xEE, "DELETE DATA"}, {0xFE, "TERMINATE CARD USAGE"},
    };
    if (len >= 4) {
        for (size_t i = 0; i < ARRAYLEN(names); i++) {
            if (names[i].ins == d[1]) {
                return names[i].name;
            }
        }
    }
    return "";
}

bool trace_is_felica(const uint8_t *frame, uint16_t len) {
    return len >= 4 && frame[0] == 0xB2 && frame[1] == 0x4D;
}

const char *trace_other_poll(const tracelog_hdr_t *hdr) {
    const uint8_t *d = hdr->frame;
    if (hdr->isResponse) {
        return NULL;
    }
    // with SOF and EOF one byte of type B takes 32 etu, one of type A 10
    if (hdr->data_len == 1 && hdr->duration > 20 * 128) {
        return (d[0] == ICLASS_CMD_ACTALL) ? "ACTALL (PicoPass)" : (d[0] == ICLASS_CMD_READ_OR_IDENTIFY) ? "IDENTIFY (PicoPass)" : NULL;
    }
    if ((hdr->data_len == 5 || hdr->data_len == 6) && d[0] == ISO14443B_PRIME_VT_ADDR_DEFAULT && d[1] == ISO14443B_PRIME_CMD_APGEN &&
            check_crc(CRC_14443_B, d, hdr->data_len)) {
        return "APGEN (Innovatron)";
    }
    return NULL;
}

int trace_parse_frames(const uint8_t *trace, uint32_t trace_len, uint8_t protocol, xframe_t **out, size_t *count) {

    size_t cap = 256, n = 0;
    xframe_t *fr = calloc(cap, sizeof(xframe_t));
    if (fr == NULL) {
        return PM3_EMALLOC;
    }

    bool type_b = (protocol == ISO_14443B);
    uint32_t prev = 0;
    uint64_t wraps = 0;
    char last_cmd[32] = {0};
    uint32_t felica_bit = 64;
    annotateFelica_init();

    for (uint32_t pos = 0; pos + TRACELOG_HDR_LEN <= trace_len;) {
        const tracelog_hdr_t *hdr = (const tracelog_hdr_t *)(trace + pos);
        uint32_t size = TRACELOG_HDR_LEN + hdr->data_len + TRACELOG_PARITY_LEN(hdr);
        if (pos + size > trace_len) {
            break;
        }
        pos += size;
        if (hdr->data_len == 0) {
            continue;
        }

        if (n == cap) {
            cap *= 2;
            xframe_t *p = realloc(fr, cap * sizeof(xframe_t));
            if (p == NULL) {
                free(fr);
                return PM3_EMALLOC;
            }
            fr = p;
        }

        // the time stamp is a 32 bit count of carrier cycles, 5 minutes
        if (n && hdr->timestamp < prev && (prev - hdr->timestamp) > 0x80000000U) {
            wraps += 0x100000000ULL;
        }
        prev = hdr->timestamp;

        xframe_t *x = &fr[n];
        memset(x, 0, sizeof(*x));
        x->data = hdr->frame;
        x->len = hdr->data_len;
        x->parity = hdr->frame + hdr->data_len;
        x->response = hdr->isResponse;

        if (protocol == PROTO_ABC && trace_is_felica(x->data, x->len)) {
            // the sniffer counts from 48 bits before the sync code
            const uint32_t bits = 48 + x->len * 8U;
            uint32_t duration = hdr->duration;
            if (duration == 0xFFFF) {
                duration = bits * felica_bit;
                x->long_frame = true;
            } else {
                felica_bit = (duration < bits * 48) ? 32 : 64;
            }
            x->felica = true;
            x->start = (wraps + hdr->timestamp) * 4;
            x->end = x->start + (uint64_t)duration * 4;
            annotateFelica(x->name, sizeof(x->name), (uint8_t *)x->data, x->len, x->response);
            last_cmd[0] = 0;
            n++;
            continue;
        }

        // for other cards, sent as type B: what comes before and after goes on
        if (protocol == PROTO_14443AB || protocol == PROTO_ABC) {
            const char *other = trace_other_poll(hdr);
            if (other) {
                x->other = true;
                x->type_b = true;
                x->start = (wraps + hdr->timestamp) * 4;
                x->end = x->start + (uint64_t)hdr->duration * 4;
                snprintf(x->name, sizeof(x->name), "%s", other);
                last_cmd[0] = 0;
                n++;
                continue;
            }
        }

        // 7 bits and the start and end of communication are 1056 cycles or less, a byte is 1200
        bool is_short = (x->response == false) && (x->len == 1) && (hdr->duration < 1120);
        if ((protocol == PROTO_14443AB || protocol == PROTO_ABC) && x->response == false) {
            if (is_short) {
                type_b = false;
            } else if (x->len > 2 && (x->data[0] == ISO14443B_REQB || x->data[0] == ECP_HEADER)) {
                if (check_crc(CRC_14443_B, x->data, x->len)) {
                    type_b = true;
                } else if (check_crc(CRC_14443_A, x->data, x->len)) {
                    type_b = false;
                }
            }
        }
        x->type_b = type_b;
        x->bits = (is_short && type_b == false) ? 7 : 0;

        // the duration saturates in a long frame: at 106 kbit/s then
        uint32_t duration = hdr->duration;
        if (duration == 0xFFFF) {
            duration = type_b ? (x->len * 10U + 22) * 128 : (x->len * 9U + 1) * 128;
            x->long_frame = true;
        }
        x->start = (wraps + hdr->timestamp) * 4;
        x->end = x->start + (uint64_t)duration * 4;

        snprintf(x->name, sizeof(x->name), "%s", frame_name(x, last_cmd));
        // a fragment of a card before its answer: the answer still belongs to the command
        const bool fragment = x->response && x->len < 4 && (strcmp(last_cmd, "RATS") == 0 || strcmp(last_cmd, "PPS") == 0 || strcmp(last_cmd, "ATTRIB") == 0 || type_b)
                              && (x->len < 3 || check_crc(type_b ? CRC_14443_B : CRC_14443_A, x->data, x->len) == false);
        if (fragment) {
            x->name[0] = 0;
        } else {
            snprintf(last_cmd, sizeof(last_cmd), "%s", x->response ? "" : x->name);
        }
        n++;
    }
    *out = fr;
    *count = n;
    return PM3_SUCCESS;
}

// APDUs out of the I-blocks, chained ones put together
static int parse_apdus(const xframe_t *fr, size_t n, xapdu_t **out, size_t *count) {

    xapdu_t *ap = calloc(n + 1, sizeof(xapdu_t));
    if (ap == NULL) {
        return PM3_EMALLOC;
    }
    size_t m = 0;
    bool open[2] = {false, false};      // an APDU goes on, [0] command, [1] response
    size_t idx[2] = {0, 0};
    int last_block[2] = { -1, -1};
    bool activation = false;

    for (size_t i = 0; i < n; i++) {
        const xframe_t *x = &fr[i];
        const int side = x->response ? 1 : 0;

        if (strcmp(x->name, "S(DESELECT)") == 0) {
            if (x->response) {
                ap[m].deselect = true;
                ap[m].end = x->end;
                m++;
            }
            open[0] = open[1] = false;
            last_block[0] = last_block[1] = -1;
            continue;
        }
        if (strcmp(x->name, "RATS") == 0 || strcmp(x->name, "ATTRIB") == 0) {
            activation = true;
            open[0] = open[1] = false;
            last_block[0] = last_block[1] = -1;
        }
        if (strcmp(x->name, "I-block")) {
            continue;
        }
        if (check_crc(x->type_b ? CRC_14443_B : CRC_14443_A, x->data, x->len) == false) {
            continue;
        }
        const uint8_t pcb = x->data[0];
        uint16_t h = 1 + ((pcb & 0x08) ? 1 : 0) + ((pcb & 0x04) ? 1 : 0);
        if (x->len < h + 2) {
            continue;
        }
        // the same block once more after an error
        if (last_block[side] == (pcb & 0x01) && i >= 2 && fr[i - 1].response != x->response
                && fr[i - 2].len == x->len && memcmp(fr[i - 2].data, x->data, x->len) == 0) {
            continue;
        }
        if (open[side] && strncmp(fr[i - 1].name, "I-block", 7) == 0 && fr[i - 1].response == x->response) {
            open[side] = false;
        }
        last_block[side] = pcb & 0x01;

        const uint16_t len = x->len - h - 2;
        if (open[side] == false) {
            idx[side] = m++;
            ap[idx[side]].response = x->response;
            ap[idx[side]].start = x->start;
            ap[idx[side]].activation = activation;
            activation = false;
        }
        xapdu_t *a = &ap[idx[side]];
        uint8_t *p = realloc(a->data, a->len + len + 1);
        if (p == NULL) {
            for (size_t k = 0; k < m; k++) {
                free(ap[k].data);
            }
            free(ap);
            return PM3_EMALLOC;
        }
        memcpy(p + a->len, x->data + h, len);
        a->data = p;
        a->len += len;
        a->end = x->end;
        open[side] = (pcb & 0x10) == 0x10;
    }
    *out = ap;
    *count = m;
    return PM3_SUCCESS;
}

static void stamp(char *s, size_t n) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    if (tm == NULL || strftime(s, n, "%Y-%m-%d-%H-%M-%S", tm) == 0) {
        s[0] = '\0';
    }
}

static void write_csv(FILE *f, const xframe_t *fr, size_t n) {
    char ts[32];
    stamp(ts, sizeof(ts));
    fprintf(f, "\xEF\xBB\xBF# Trace Proxmark3 Version: " EXPORT_VERSION " %s\n", ts);
    fprintf(f, "number;direction (P,L,none);frame name;frame bytes;modulation type (A,B,F,V,none);starting time (\xC2\xB5s);end time (\xC2\xB5s)\n");
    for (size_t i = 0; i < n; i++) {
        char a[40], b[40];
        us_grouped(a, sizeof(a), fr[i].start);
        us_grouped(b, sizeof(b), fr[i].end);
        fprintf(f, "%zu;%c;%s;", i + 1, fr[i].response ? 'L' : 'P', fr[i].name);
        put_hex(f, fr[i].data, fr[i].len, true);
        fprintf(f, ";%c;%s;%s\n", fr[i].felica ? 'F' : fr[i].type_b ? 'B' : 'A', a, b);
    }
}

static void write_xml_head(FILE *f, const char *layer) {
    fprintf(f, "\xEF\xBB\xBF<?xml version=\"1.0\" encoding=\"utf-8\"?>\n");
    fprintf(f, "<%s xmlns=\"urn:proxmark3:trace-export:%s:v1\">\n", layer, layer);
    fprintf(f, "  <Infrastructure>\n");
    fprintf(f, "    <Writer identifier=\"" EXPORT_WRITER "\" version=\"" EXPORT_VERSION "\" />\n");
    fprintf(f, "    <Pipeline>\n      <Processor identifier=\"" EXPORT_WRITER "\" version=\"" EXPORT_VERSION "\" />\n    </Pipeline>\n");
    fprintf(f, "  </Infrastructure>\n  <Items>\n");
}

static void write_frame_layer(FILE *f, const xframe_t *fr, size_t n) {
    static const char ind[] = "      ";
    write_xml_head(f, "FrameLayer");
    // ids count the items below a frame: its start, each bit or character bit, its end
    size_t id = 1;
    for (size_t i = 0; i < n; i++) {
        const xframe_t *x = &fr[i];
        const char *mod = x->felica ? "TypeF" : x->type_b ? "TypeB" : "TypeA";
        const char *role = x->response ? "Passive" : "Active";
        const char *elem = x->bits ? "ShortFrame" : "Frame";
        if (x->bits) {
            fprintf(f, "    <ShortFrame id=\"%zu\" modulation=\"%s\" numberOfBits=\"%u\" content=\"", id, mod, x->bits);
            put_hex(f, x->data, x->len, false);
            fprintf(f, "\" senderRole=\"%s\">\n", role);
            id += x->bits + 2;
        } else {
            fprintf(f, "    <Frame id=\"%zu\" additionalBits=\"\" content=\"", id);
            put_hex(f, x->data, x->len, false);
            fprintf(f, "\" isComplete=\"true\" modulation=\"%s\" senderRole=\"%s\">\n", mod, role);
            id += (size_t)x->len * (x->felica ? 8 : x->type_b ? 10 : 9) + 2;
        }
        // only between the two sides
        const bool delay = (i > 0) && (fr[i - 1].response != x->response) && (x->start >= fr[i - 1].end);
        const uint64_t d = delay ? x->start - fr[i - 1].end : 0;
        put_instant(f, ind, "Generic.Time.Start", "QuadSampledInstant", x->start);
        if (delay) {
            put_instant(f, ind, "Generic.Time.FrameDelay", "QuadSampledDuration", d);
        }
        put_instant(f, ind, "Generic.Time.End", "QuadSampledInstant", x->end);
        put_micros(f, ind, "Generic.Time.Start.AsMicros", x->start);
        if (delay) {
            put_micros(f, ind, "Generic.Time.FrameDelay.AsMicros", d);
        }
        put_micros(f, ind, "Generic.Time.End.AsMicros", x->end);
        put_name(f, ind, x->name);
        fprintf(f, "    </%s>\n", elem);
    }
    fprintf(f, "  </Items>\n</FrameLayer>\n");
}

static void write_higher_layer(FILE *f, const xapdu_t *ap, size_t m) {
    static const char ind[] = "      ";
    write_xml_head(f, "HigherLayer");
    uint64_t last = 0;
    for (size_t i = 0; i < m; i++) {
        const xapdu_t *a = &ap[i];
        if (a->deselect) {
            fprintf(f, "    <Deselect id=\"%zu\">\n", i + 1);
            put_instant(f, ind, "Generic.Time.End", "QuadSampledInstant", a->end);
            put_micros(f, ind, "Generic.Time.End.AsMicros", a->end);
            put_name(f, ind, "Deselect");
            fprintf(f, "    </Deselect>\n");
            last = a->end;
            continue;
        }
        const char *elem = a->response ? "Iso7816ResponseApdu" : "Iso7816CommandApdu";
        fprintf(f, "    <%s id=\"%zu\" content=\"", elem, i + 1);
        put_hex(f, a->data, a->len, false);
        fprintf(f, "\">\n");
        put_instant(f, ind, "Generic.Time.Start", "QuadSampledInstant", a->start);
        const uint64_t d = (a->start >= last) ? a->start - last : 0;
        if (a->response == false) {
            put_instant(f, ind, "Generic.Time.ApduDelay", "QuadSampledDuration", d);
        }
        put_instant(f, ind, "Generic.Time.End", "QuadSampledInstant", a->end);
        put_micros(f, ind, "Generic.Time.Start.AsMicros", a->start);
        if (a->response == false) {
            put_micros(f, ind, "Generic.Time.ApduDelay.AsMicros", d);
        }
        put_micros(f, ind, "Generic.Time.End.AsMicros", a->end);
        if (a->response == false) {
            put_name(f, ind, ins_name(a->data, a->len));
        }
        fprintf(f, "    </%s>\n", elem);
        last = a->end;
    }
    fprintf(f, "  </Items>\n</HigherLayer>\n");
}

typedef struct {
    uint32_t apdus;
    uint64_t t[4];      // reader sends, reader thinks, card sends, card thinks
} xstat_t;

static void put_stat(FILE *f, const char *label, const xstat_t *s) {
    fprintf(f, "%s;%u", label, s->apdus);
    for (int k = 0; k < 4; k++) {
        if (s->t[k]) {
            fprintf(f, ";%.3f", s->t[k] / 54240.0);
        } else {
            fprintf(f, ";0");
        }
    }
    fprintf(f, "\n");
}

// a transaction is what happens between an activation and the DESELECT or the next activation
static void write_stat(FILE *f, const xapdu_t *ap, size_t m) {
    char ts[32];
    stamp(ts, sizeof(ts));
    fprintf(f, "\xEF\xBB\xBF# Trace Proxmark3 Version: " EXPORT_VERSION " %s\n", ts);
    fprintf(f, "Transaction;APDUs;ReaderCommunication(ms);ReaderProcessing(ms);CardCommunication(ms);CardProcessing(ms)\n");
    xstat_t total = {0}, cur = {0};
    uint32_t nr = 0;
    const xapdu_t *last = NULL;
    for (size_t i = 0; i <= m; i++) {
        const xapdu_t *a = (i < m) ? &ap[i] : NULL;
        if (a == NULL || a->deselect || a->activation) {
            if (cur.apdus) {
                char label[16];
                snprintf(label, sizeof(label), "%u", ++nr);
                put_stat(f, label, &cur);
                total.apdus += cur.apdus;
                for (int k = 0; k < 4; k++) {
                    total.t[k] += cur.t[k];
                }
            }
            memset(&cur, 0, sizeof(cur));
            last = NULL;
            if (a == NULL || a->deselect) {
                continue;
            }
        }
        cur.t[a->response ? 2 : 0] += a->end - a->start;
        if (last && last->response != a->response && a->start >= last->end) {
            cur.t[a->response ? 3 : 1] += a->start - last->end;
        }
        if (a->response == false) {
            cur.apdus++;
        }
        last = a;
    }
    put_stat(f, "Total", &total);
}

static FILE *open_out(const char *path) {
    FILE *f = fopen(path, "wb");
    if (f == NULL) {
        PrintAndLogEx(WARNING, "can't write `" _YELLOW_("%s") "`", path);
    }
    return f;
}

int trace_export(const uint8_t *trace, uint32_t trace_len, uint8_t protocol, const char *name, uint8_t what) {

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
    xapdu_t *ap = NULL;
    size_t m = 0;
    res = parse_apdus(fr, n, &ap, &m);
    if (res != PM3_SUCCESS) {
        free(fr);
        return res;
    }

    // stat_ goes in front of the file name, not of its path
    const char *base = name;
    for (const char *p = name; *p; p++) {
        if (*p == '/' || *p == '\\') {
            base = p + 1;
        }
    }
    static const struct {
        uint8_t what;
        const char *pre;
        const char *post;
    } outs[] = {
        {TRACE_EXPORT_CSV, "", ".csv"},
        {TRACE_EXPORT_STAT, "stat_", ".csv"},
        {TRACE_EXPORT_FRAME, "", "_FrameLayer.xml"},
        {TRACE_EXPORT_HIGHER, "", "_HigherLayer.xml"},
    };
    for (size_t i = 0; i < ARRAYLEN(outs) && res == PM3_SUCCESS; i++) {
        if ((what & outs[i].what) == 0) {
            continue;
        }
        char path[FILE_PATH_SIZE + 64];
        snprintf(path, sizeof(path), "%.*s%s%s%s", (int)(base - name), name, outs[i].pre, base, outs[i].post);
        FILE *f = open_out(path);
        if (f == NULL) {
            res = PM3_EFILE;
            break;
        }
        switch (outs[i].what) {
            case TRACE_EXPORT_CSV:
                write_csv(f, fr, n);
                break;
            case TRACE_EXPORT_STAT:
                write_stat(f, ap, m);
                break;
            case TRACE_EXPORT_FRAME:
                write_frame_layer(f, fr, n);
                break;
            default:
                write_higher_layer(f, ap, m);
                break;
        }
        const bool bad = (ferror(f) != 0);
        if (fclose(f) != 0 || bad) {
            PrintAndLogEx(WARNING, "error writing `" _YELLOW_("%s") "`", path);
            res = PM3_EFILE;
        } else {
            PrintAndLogEx(SUCCESS, "saved " _YELLOW_("%s"), path);
        }
    }

    if (res == PM3_SUCCESS) {
        PrintAndLogEx(SUCCESS, _YELLOW_("%zu") " frames, " _YELLOW_("%zu") " APDUs and deselects", n, m);
    }
    for (size_t i = 0; i < m; i++) {
        free(ap[i].data);
    }
    free(ap);
    free(fr);
    return res;
}
