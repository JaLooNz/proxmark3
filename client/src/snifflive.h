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
// Shows the frames of a sniff while it runs, and keeps them
//-----------------------------------------------------------------------------

#ifndef SNIFFLIVE_H__
#define SNIFFLIVE_H__

#include <stdio.h>

#include "common.h"
#include "fileutils.h"
#include "pm3_cmd.h"

typedef struct {
    bool on;
    bool all;               // polling commands without an answer too
    bool us;                // times in microseconds
    char file[FILE_PATH_SIZE];      // the frames go there as they come, empty: no file
} sniff_live_options_t;

typedef struct {
    uint8_t protocol;       // PROTO_14443AB or PROTO_ABC
    sniff_live_options_t opt;
    FILE *f;
    uint32_t missing;       // packets that did not get here, as told so far
    uint32_t lost;          // frames the device had no room for, as told so far
    uint32_t bytes;
    uint32_t at;            // the next record
    bool held;              // a polling command that waits for its answer
    uint32_t held_at;
    uint32_t polls;         // without an answer since the last line
    uint32_t polls_told;
    uint64_t told_at;
    bool strong;            // the signal is told to be so
    bool weak[2];
    bool field;             // the reader's field is told to be on
    bool field_records;     // the trace itself tells of it
} sniff_live_state_t;

// A packet of CMD_HF_ISO14443AB_LIVE. The communication thread calls it: whatever holds up the printing, a
// console where text is selected for one, the frames get in
void sniff_live_packet(const PacketResponseNG *resp);

int sniff_live_start(sniff_live_state_t *s, uint8_t protocol, const sniff_live_options_t *opt);
// Prints some of the frames that wait. 1 if there were any, 0 if not, PM3_EMALLOC
int sniff_live_print(sniff_live_state_t *s);
void sniff_live_end(sniff_live_state_t *s, bool ok, const char *group);

#endif
