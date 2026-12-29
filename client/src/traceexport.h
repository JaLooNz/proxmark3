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
// formats of contactless test tools
//-----------------------------------------------------------------------------

#ifndef TRACEEXPORT_H__
#define TRACEEXPORT_H__

#include "common.h"
#include "pm3_cmd.h"

#define TRACE_EXPORT_CSV     0x01   // <name>.csv
#define TRACE_EXPORT_STAT    0x02   // stat_<name>.csv
#define TRACE_EXPORT_FRAME   0x04   // <name>_FrameLayer.xml
#define TRACE_EXPORT_HIGHER  0x08   // <name>_HigherLayer.xml
#define TRACE_EXPORT_ALL     0x0F

typedef struct {
    const uint8_t *data;
    const uint8_t *parity;  // of the trace, one bit a byte, MSB first
    uint16_t len;
    uint8_t bits;           // of a short frame, else 0
    bool type_b;
    bool felica;            // from the sync code on, type_b is false then
    bool other;             // a poll for PicoPass or Innovatron cards, type_b is true then
    bool response;
    bool long_frame;        // the trace has no duration for it, the end is estimated for 106 kbit/s
    uint64_t start;         // in quarters of a carrier cycle
    uint64_t end;
    char name[32];
} xframe_t;

// a FeliCa frame in a trace that has ISO14443 as well. No ISO14443 frame of 4 bytes or more starts so:
// B2 is an R(NAK) block, that has its CRC and nothing else
bool trace_is_felica(const uint8_t *frame, uint16_t len);

// A reader's poll for cards that are neither type A nor B, in a trace of the combined sniffer: its name, else NULL
const char *trace_other_poll(const tracelog_hdr_t *hdr);

// the frames of a trace, the caller frees them. They point into the trace
int trace_parse_frames(const uint8_t *trace, uint32_t trace_len, uint8_t protocol, xframe_t **out, size_t *count);

// protocol: ISO_14443A, ISO_14443B, PROTO_14443AB or PROTO_ABC, with FeliCa
int trace_export(const uint8_t *trace, uint32_t trace_len, uint8_t protocol, const char *name, uint8_t what);

#endif
