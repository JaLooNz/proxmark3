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
// Checks the FeliCa frames of a trace, a part of `trace check`
//-----------------------------------------------------------------------------

#ifndef FELICACHECK_H__
#define FELICACHECK_H__

#include <stdio.h>

#include "common.h"
#include "traceexport.h"

// the others in fr are passed over. csv: file for the findings or NULL
void felica_check(const xframe_t *fr, size_t n, FILE *csv, bool verbose);

#endif
