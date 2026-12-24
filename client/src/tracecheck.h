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
// Checks an ISO14443 trace against ISO/IEC 14443-3/-4 and EMV Contactless Level 1
//-----------------------------------------------------------------------------

#ifndef TRACECHECK_H__
#define TRACECHECK_H__

#include "common.h"

// protocol: ISO_14443A, ISO_14443B, PROTO_14443AB or PROTO_ABC, with FeliCa
// csv: file for the findings or NULL, verbose: list every finding
int trace_check(const uint8_t *trace, uint32_t trace_len, uint8_t protocol, const char *csv, bool verbose);

#endif
