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
// When the Proxmark answers as a card (ISO/IEC 14443 type A), it normally
// answers in the fixed frame delay of the standard. A real card can take much
// longer when it has work to do, for example a cryptographic calculation. This
// turns a recorded gap - the time from the end of the reader's frame to the
// start of the card's answer - into the answer slot fdt_n of EmSendCmdFdt, so
// that a replay can reproduce the long waits of the card it stands in for.
//
// Only gaps longer than one millisecond are reproduced. A shorter gap is close
// to the frame delay of the standard and is left to the hardware, which places
// the answer exactly where a reader expects it; reproducing sub-millisecond
// jitter would only risk missing the window.
//-----------------------------------------------------------------------------

#ifndef __EM_GAP_H
#define __EM_GAP_H

#include "common.h"

// one carrier period is 1/13.56 MHz, so one millisecond is 13560 of them
#define EM_GAP_ONE_MS_FC       13560u

// the answer slot of the standard, the n of (n * 128 + 84) carrier periods
#define EM_GAP_FDT_N_BASE      9u

// EmSendCmdFdt counts the answer from here, in carrier periods after the end of
// the reader frame, and each step above the base is this many more
#define EM_GAP_BASE_FC         784u
#define EM_GAP_STEP_FC         128u

// the slot is a uint16_t, so this is as far as a gap can reach (about 0.6 s)
#define EM_GAP_FDT_N_MAX       0xFFFFu

// in the type B simulator an SSP clock tick is 32 carrier periods
#define EM_GAP_B_FC_PER_TICK   32u

/**
 * The answer slot fdt_n that reproduces a recorded gap.
 * @param gap_fc the gap in carrier periods (13.56 MHz)
 * @return EM_GAP_FDT_N_BASE for a gap of a millisecond or less, otherwise the
 *         slot that places the answer at the recorded gap, clamped to the range
 */
uint16_t em_gap_to_fdt_n(uint32_t gap_fc);

/**
 * The wait before a type B answer that reproduces a recorded gap, in SSP clock
 * ticks from the end of the reader frame.
 * @param gap_fc the gap in carrier periods (13.56 MHz)
 * @return 0 for a gap of a millisecond or less, which leaves the simulator its
 *         own frame delay TR0, otherwise the ticks to wait for the recorded gap
 */
uint32_t em_gap_b_ticks(uint32_t gap_fc);

#endif
