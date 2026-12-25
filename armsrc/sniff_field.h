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
// Watches the field of the reader while a sniff runs
//-----------------------------------------------------------------------------

#ifndef __SNIFF_FIELD_H
#define __SNIFF_FIELD_H

#include "common.h"

// Before the sniff, it takes some 100 us
void SniffFieldStart(void);
// Whenever there is nothing else to do. It never waits. now: time of the trace, carrier periods
void SniffFieldWatch(uint32_t now);
// Changes that wait for the host
uint32_t SniffFieldPending(void);
// sniff_field_t and as many of the changes as fit in max bytes, returns their length. They are gone then
uint32_t SniffFieldTake(uint8_t *to, uint32_t max);
// After the sniff
void SniffFieldPrint(void);

#endif
