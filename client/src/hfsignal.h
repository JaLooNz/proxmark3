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
// What a raw recording of `hf sniff` tells about the reader and the card
//-----------------------------------------------------------------------------

#ifndef HFSIGNAL_H__
#define HFSIGNAL_H__

#include "common.h"

#define HFSIGNAL_CYCLES     8       // carrier cycles from one sample to the next
#define HFSIGNAL_LOW        (-127)  // limits of the ADC
#define HFSIGNAL_HIGH       128

typedef struct hfsignal_s hfsignal_t;

// Takes the signal in blocks of any size, as it comes. The values are those of the graph buffer after `hf sniff`,
// up is a weaker field
hfsignal_t *hfsignal_new(void);
bool hfsignal_feed(hfsignal_t *s, const int32_t *v, size_t n);
// after the last block
bool hfsignal_end(hfsignal_t *s);
void hfsignal_print(const hfsignal_t *s, bool verbose);
void hfsignal_free(hfsignal_t *s);

#endif
