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
// Recorded gap to the answer slot of a simulated card. See em_gap.h.
//-----------------------------------------------------------------------------

#include "em_gap.h"

uint16_t em_gap_to_fdt_n(uint32_t gap_fc) {

    // a gap of a millisecond or less: the frame delay of the standard
    if (gap_fc <= EM_GAP_ONE_MS_FC || gap_fc <= EM_GAP_BASE_FC) {
        return EM_GAP_FDT_N_BASE;
    }

    // the slot above the base that comes nearest the recorded gap
    uint32_t steps = (gap_fc - EM_GAP_BASE_FC + EM_GAP_STEP_FC / 2) / EM_GAP_STEP_FC;
    uint32_t n = EM_GAP_FDT_N_BASE + steps;

    if (n > EM_GAP_FDT_N_MAX) {
        return EM_GAP_FDT_N_MAX;
    }
    return (uint16_t)n;
}

uint32_t em_gap_b_ticks(uint32_t gap_fc) {

    // a gap of a millisecond or less: leave the simulator its own TR0
    if (gap_fc <= EM_GAP_ONE_MS_FC) {
        return 0;
    }
    return gap_fc / EM_GAP_B_FC_PER_TICK;
}
