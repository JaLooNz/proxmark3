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

// cmd: of the packets, signal: fills in how good it is, called for each packet. False if the host is not on USB, BLE or Wi-Fi
bool SniffLiveStart(uint16_t cmd, void (*signal)(sniff_signal_t *));
// Whenever there is nothing else to do. It never waits, and takes some microseconds
void SniffLivePump(void);
// LogTrace() had no room for a frame
void SniffLiveLost(void);
// What is left. Nothing else may be sent between start and stop
void SniffLiveStop(void);

#endif
