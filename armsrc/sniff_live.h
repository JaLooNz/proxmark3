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
// Sends the trace of a running sniff to the host
//-----------------------------------------------------------------------------

#ifndef __SNIFF_LIVE_H
#define __SNIFF_LIVE_H

#include "common.h"
#include "pm3_cmd.h"

// What goes with the records of a packet
typedef struct {
    void (*signal)(sniff_signal_t *);                   // how good it is, for each packet
    uint32_t (*more_pending)(void);                     // more to send, NULL if there never is
    uint32_t (*more_take)(uint8_t *to, uint32_t max);   // up to max bytes of it, that stand behind the records
} sniff_live_source_t;

// cmd: of the packets. False if the host is not on USB, BLE or Wi-Fi
bool SniffLiveStart(uint16_t cmd, const sniff_live_source_t *source);
// Whenever there is nothing else to do. It never waits, and takes some microseconds
void SniffLivePump(void);
// USB only: nobody takes the packets, the client was killed
bool SniffLiveHostGone(void);
// LogTrace() had no room for a frame
void SniffLiveLost(void);
// What is left. Nothing else may be sent between start and stop
void SniffLiveStop(void);

#endif
