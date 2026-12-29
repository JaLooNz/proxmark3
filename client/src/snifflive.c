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
// Shows the frames of a sniff while it runs, and keeps them in the client's trace buffer.
// The firmware's side is armsrc/sniff_live.c
//-----------------------------------------------------------------------------
#include "snifflive.h"

#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#include "cmdtrace.h"
#include "protocols.h"
#include "traceexport.h"
#include "ui.h"
#include "util_posix.h"

#define LINES       50      // before the next look at what came
#define STATUS_MS   250     // between two updates of the count of polling commands
#define FIELD_MS    500     // a reader that polls may turn its field off in between, that is no news
#define PLACES      5       // for an answer, before the signal is judged

// from the communication thread to the one that prints
static struct {
    pthread_mutex_t mutex;
    bool active;
    bool started;           // the device sends frames
    bool no_memory;
    uint32_t seq;           // the next packet
    uint32_t missing;
    uint32_t lost;
    uint32_t waits;         // of the device, and what was judged of them
    uint32_t pinned;
    uint32_t waits_seen;
    uint32_t pinned_seen;
    uint8_t level[2];       // the latest
    bool field;             // of the reader
    uint64_t field_at;      // when it came or went
    uint8_t *data;
    uint32_t len;
    uint32_t size;
} gs_live = { .mutex = PTHREAD_MUTEX_INITIALIZER };

void sniff_live_packet(const PacketResponseNG *resp) {
    sniff_live_t h;
    if (resp->length < sizeof(h)) {
        return;
    }
    memcpy(&h, resp->data.asBytes, sizeof(h));
    if (h.len > resp->length - sizeof(h)) {
        return;
    }

    pthread_mutex_lock(&gs_live.mutex);
    if (gs_live.active) {
        gs_live.started = true;
        if (h.seq > gs_live.seq) {
            gs_live.missing += h.seq - gs_live.seq;
        }
        gs_live.seq = h.seq + 1;
        gs_live.lost = h.lost;
        gs_live.waits = h.signal.waits;
        gs_live.pinned = h.signal.pinned;
        for (uint8_t i = 0; i < 2; i++) {
            if (h.signal.level[i]) {
                gs_live.level[i] = h.signal.level[i];
            }
        }

        // changes of the field behind the records, from a firmware that watches it
        const uint8_t *more = resp->data.asBytes + sizeof(h) + h.len;
        const uint32_t more_len = resp->length - sizeof(h) - h.len;
        sniff_field_t f;
        if (more_len > sizeof(f)) {
            memcpy(&f, more, sizeof(f));
            if (f.magic == SNIFF_FIELD_MAGIC && f.count && sizeof(f) + f.count * sizeof(sniff_field_change_t) <= more_len) {
                sniff_field_change_t c;
                memcpy(&c, more + sizeof(f) + (f.count - 1) * sizeof(c), sizeof(c));
                const bool on = (c.level & SNIFF_FIELD_ON);
                if (on != gs_live.field) {
                    gs_live.field_at = msclock();
                }
                gs_live.field = on;
            }
        }

        if (gs_live.len + h.len > gs_live.size) {
            const uint32_t size = 2 * (gs_live.len + h.len) + 65536;
            uint8_t *p = realloc(gs_live.data, size);
            if (p) {
                gs_live.data = p;
                gs_live.size = size;
            }
        }
        if (gs_live.len + h.len <= gs_live.size) {
            memcpy(gs_live.data + gs_live.len, resp->data.asBytes + sizeof(h), h.len);
            gs_live.len += h.len;
        } else {
            gs_live.no_memory = true;
        }
    }
    pthread_mutex_unlock(&gs_live.mutex);
}

int sniff_live_start(sniff_live_state_t *s, uint8_t protocol, const sniff_live_options_t *opt) {
    memset(s, 0, sizeof(*s));
    s->protocol = protocol;
    s->opt = *opt;

    if (strlen(opt->file)) {
        char *name = newfilenamemcopy(opt->file, ".trace");
        if (name == NULL) {
            return PM3_EMALLOC;
        }
        s->f = fopen(name, "wb");
        if (s->f == NULL) {
            PrintAndLogEx(WARNING, "Cannot write `" _YELLOW_("%s") "`", name);
            free(name);
            return PM3_EFILE;
        }
        PrintAndLogEx(INFO, "The frames go to `" _YELLOW_("%s") "`, `" _YELLOW_("trace load") "` reads it", name);
        free(name);
    }

    pthread_mutex_lock(&gs_live.mutex);
    gs_live.active = true;
    gs_live.started = false;
    gs_live.no_memory = false;
    gs_live.seq = 0;
    gs_live.missing = 0;
    gs_live.lost = 0;
    gs_live.waits = 0;
    gs_live.pinned = 0;
    gs_live.waits_seen = 0;
    gs_live.pinned_seen = 0;
    memset(gs_live.level, 0, sizeof(gs_live.level));
    gs_live.field = false;
    gs_live.field_at = 0;
    gs_live.len = 0;
    pthread_mutex_unlock(&gs_live.mutex);

    ClearTraceBuffer();
    PrintTraceStart(protocol, opt->us);
    return PM3_SUCCESS;
}

// What a reader sends over and over while there is no card. HLTA is the end of a session too: only after others
static bool is_poll(const tracelog_hdr_t *hdr, bool after_poll) {
    const uint8_t *d = hdr->frame;
    if (hdr->isResponse) {
        return false;
    }
    if (hdr->data_len == 1) {
        return d[0] == ISO14443A_CMD_REQA || d[0] == ISO14443A_CMD_WUPA;
    }
    if (trace_is_felica(d, hdr->data_len)) {
        return d[3] == FELICA_POLLING_REQ;
    }
    return (hdr->data_len == 5 && d[0] == ISO14443B_REQB) || (hdr->data_len > 2 && d[0] == ECP_HEADER) ||
           (after_poll && hdr->data_len == 4 && d[0] == ISO14443A_CMD_HALT && d[1] == 0);
}

// The count of polling commands stands in the last line of the console and changes there
static void tell_polls(sniff_live_state_t *s, bool final) {
    if (s->polls == 0) {
        return;
    }
    if (s->polls != s->polls_told && (final || msclock() - s->told_at > STATUS_MS)) {
        PrintAndLogEx(INPLACE, "%u polling commands without an answer", s->polls);
        s->polls_told = s->polls;
        s->told_at = msclock();
    }
    if (final) {
        PrintAndLogEx(NORMAL, "");
        s->polls = 0;
        s->polls_told = 0;
    }
}

static void drop_held(sniff_live_state_t *s) {
    if (s->held) {
        SkipTraceRecord(s->held_at);
        s->held = false;
        s->polls++;
    }
}

static void tell_signal(sniff_live_state_t *s, uint32_t waits, uint32_t pinned, const uint8_t *level) {
    if (waits) {
        // one of five to say so, none to take it back
        const bool strong = s->strong ? (pinned > 0) : (pinned * 5 >= waits);
        if (strong != s->strong) {
            tell_polls(s, true);
            if (strong) {
                PrintAndLogEx(WARNING, _YELLOW_("Signal too strong") ", answers get lost. Move the antenna away from the reader");
            } else {
                PrintAndLogEx(SUCCESS, "Signal is " _GREEN_("fine") " again");
            }
            s->strong = strong;
        }
    }
    for (uint8_t i = 0; i < 2; i++) {
        // some room between the two, or it would change all the time
        const bool weak = level[i] && level[i] < SNIFF_LEVEL_WEAK + (s->weak[i] ? 2 : 0);
        if (weak != s->weak[i]) {
            tell_polls(s, true);
            if (weak) {
                PrintAndLogEx(WARNING, _YELLOW_("Type %c card too weak") ", answers get lost. Move the antenna closer to the card", 'A' + i);
            } else {
                PrintAndLogEx(SUCCESS, "Type %c card is " _GREEN_("fine") " again", 'A' + i);
            }
            s->weak[i] = weak;
        }
    }
}

static void tell_field(sniff_live_state_t *s, bool on, uint64_t at) {
    if (on == s->field || ((s->polls || s->held) && msclock() - at < FIELD_MS)) {
        return;
    }
    tell_polls(s, true);
    PrintAndLogEx(INFO, "Reader field is %s", on ? _GREEN_("on") : _YELLOW_("off"));
    s->field = on;
}

int sniff_live_print(sniff_live_state_t *s) {
    pthread_mutex_lock(&gs_live.mutex);
    const uint32_t missing = gs_live.missing;
    const uint32_t lost = gs_live.lost;
    uint32_t waits = gs_live.waits - gs_live.waits_seen;
    const uint32_t pinned = gs_live.pinned - gs_live.pinned_seen;
    if (waits >= PLACES) {
        gs_live.waits_seen = gs_live.waits;
        gs_live.pinned_seen = gs_live.pinned;
    } else {
        waits = 0;
    }
    uint8_t level[2];
    memcpy(level, gs_live.level, sizeof(level));
    const bool field = gs_live.field;
    const uint64_t field_at = gs_live.field_at;
    bool ok = (gs_live.no_memory == false);
    if (gs_live.len) {
        ok = AppendTraceBuffer(gs_live.data, gs_live.len) && ok;
        s->bytes += ok ? gs_live.len : 0;
        if (s->f && (fwrite(gs_live.data, 1, gs_live.len, s->f) != gs_live.len || fflush(s->f))) {
            PrintAndLogEx(WARNING, "Cannot write to the file any more");
            fclose(s->f);
            s->f = NULL;
        }
        gs_live.len = 0;
    }
    pthread_mutex_unlock(&gs_live.mutex);

    if (ok == false) {
        return PM3_EMALLOC;
    }
    if (missing != s->missing) {
        tell_polls(s, true);
        PrintAndLogEx(WARNING, "%u packets missing", missing - s->missing);
        s->missing = missing;
    }
    if (lost != s->lost) {
        tell_polls(s, true);
        PrintAndLogEx(WARNING, "%u frames lost, this computer is too slow", lost - s->lost);
        s->lost = lost;
    }

    uint8_t lines = LINES;
    uint32_t next;
    const tracelog_hdr_t *hdr;
    while (lines && (hdr = GetTraceRecord(s->at, &next)) != NULL) {
        if (TRACELOG_IS_FIELD(hdr)) {
            // a reader that polls may turn its field off in between, that is no news
            if (s->opt.all || (s->held == false && s->polls == 0)) {
                PrintTraceRecord(s->at, s->protocol, s->opt.us);
                lines--;
            }
            s->field_records = true;
            s->at = next;
            continue;
        }
        if (s->opt.all == false && is_poll(hdr, s->held || s->polls)) {
            // the one before had no answer
            drop_held(s);
            s->held = true;
            s->held_at = s->at;
        } else {
            if (hdr->isResponse == false) {
                drop_held(s);
            }
            tell_polls(s, true);
            if (s->held) {
                PrintTraceRecord(s->held_at, s->protocol, s->opt.us);
                s->held = false;
            }
            PrintTraceRecord(s->at, s->protocol, s->opt.us);
            lines--;
        }
        s->at = next;
    }
    tell_polls(s, false);
    tell_signal(s, waits, pinned, level);
    // the trace of a newer firmware has it
    if (lines && s->field_records == false) {
        tell_field(s, field, field_at);
    }
    return (lines == 0) ? 1 : 0;
}

void sniff_live_end(sniff_live_state_t *s, bool ok, const char *group) {
    while (sniff_live_print(s) == 1) {};
    drop_held(s);
    tell_polls(s, true);
    if (s->f) {
        fclose(s->f);
        s->f = NULL;
    }

    pthread_mutex_lock(&gs_live.mutex);
    const bool started = gs_live.started;
    gs_live.active = false;
    free(gs_live.data);
    gs_live.data = NULL;
    gs_live.size = 0;
    gs_live.len = 0;
    pthread_mutex_unlock(&gs_live.mutex);

    PrintAndLogEx(NORMAL, "");
    if (started == false) {
        if (ok) {
            PrintAndLogEx(WARNING, "The firmware sent no live frames. Try `" _YELLOW_("%s list") "`", group);
        }
        return;
    }
    if (s->lost || s->missing) {
        PrintAndLogEx(WARNING, "Not all is here: " _RED_("%u") " frames and " _RED_("%u") " packets lost", s->lost, s->missing);
    }
    if (ok) {
        PrintAndLogEx(INFO, "Done!");
    }
    PrintAndLogEx(HINT, "Hint: The frames are in the client. `" _YELLOW_("%s list -1") "` lists them again, `" _YELLOW_("trace save -1 -f name") "` saves them", group);
}
