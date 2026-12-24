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
#include "ui.h"

#define LINES   50          // before the next look at what came

// from the communication thread to the one that prints
static struct {
    pthread_mutex_t mutex;
    bool active;
    bool started;           // the device sends frames
    bool no_memory;
    uint32_t seq;           // the next packet
    uint32_t missing;
    uint32_t lost;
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

void sniff_live_start(sniff_live_state_t *s, uint8_t protocol) {
    memset(s, 0, sizeof(*s));
    s->protocol = protocol;

    pthread_mutex_lock(&gs_live.mutex);
    gs_live.active = true;
    gs_live.started = false;
    gs_live.no_memory = false;
    gs_live.seq = 0;
    gs_live.missing = 0;
    gs_live.lost = 0;
    gs_live.len = 0;
    pthread_mutex_unlock(&gs_live.mutex);

    ClearTraceBuffer();
    PrintTraceStart(protocol);
}

int sniff_live_print(sniff_live_state_t *s) {
    pthread_mutex_lock(&gs_live.mutex);
    const uint32_t missing = gs_live.missing;
    const uint32_t lost = gs_live.lost;
    bool ok = (gs_live.no_memory == false);
    if (gs_live.len) {
        ok = AppendTraceBuffer(gs_live.data, gs_live.len) && ok;
        s->bytes += ok ? gs_live.len : 0;
        gs_live.len = 0;
    }
    pthread_mutex_unlock(&gs_live.mutex);

    if (ok == false) {
        return PM3_EMALLOC;
    }
    if (missing != s->missing) {
        PrintAndLogEx(WARNING, "%u packets missing", missing - s->missing);
        s->missing = missing;
    }
    if (lost != s->lost) {
        PrintAndLogEx(WARNING, "%u frames lost, this computer is too slow", lost - s->lost);
        s->lost = lost;
    }
    if (s->printed == s->bytes) {
        return 0;
    }
    s->printed = PrintTraceRecords(s->printed, LINES, s->protocol);
    return 1;
}

void sniff_live_end(sniff_live_state_t *s, bool ok, const char *group) {
    while (sniff_live_print(s) == 1) {};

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
