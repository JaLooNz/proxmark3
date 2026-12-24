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

#include "common.h"
#include "pm3_cmd.h"

typedef struct {
    uint8_t protocol;       // PROTO_14443AB or PROTO_ABC
    uint32_t missing;       // packets that did not get here, as told so far
    uint32_t lost;          // frames the device had no room for, as told so far
    uint32_t bytes;
    uint32_t printed;
} sniff_live_state_t;

// A packet of CMD_HF_ISO14443AB_LIVE. The communication thread calls it: whatever holds up the printing, a
// console where text is selected for one, the frames get in
void sniff_live_packet(const PacketResponseNG *resp);

void sniff_live_start(sniff_live_state_t *s, uint8_t protocol);
// Prints some of the frames that wait. 1 if there were any, 0 if not, PM3_EMALLOC
int sniff_live_print(sniff_live_state_t *s);
void sniff_live_end(sniff_live_state_t *s, bool ok, const char *group);

#endif
