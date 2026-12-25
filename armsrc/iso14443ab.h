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
// Combined ISO14443-A / ISO14443-B sniffer for the Proxmark5
//-----------------------------------------------------------------------------
#ifndef ISO14443AB_H__
#define ISO14443AB_H__

#include "common.h"

#if defined(PM5) && defined(PM5_SNIFF_EMBED)
// felica: also FeliCa at 212 and 424 kbit/s
// live: the frames go to the client while it runs
int SniffIso14443ab(bool felica, bool live);
#endif

#endif
