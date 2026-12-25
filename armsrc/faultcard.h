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
// A card that breaks the rules of ISO/IEC 14443 on purpose, one fault per
// activation, and is sound otherwise. No hardware in here: the simulators of
// iso14443a.c and iso14443b.c put it on air, tools/faultcard_test runs it on a PC.
//-----------------------------------------------------------------------------

#ifndef __FAULTCARD_H
#define __FAULTCARD_H

#include "common.h"
#include "pm3_cmd.h"

// longest answer, ATS_LONG and OVERLONG for a reader that takes 256 bytes
#define FAULTCARD_TX_MAX    300
#define FAULTCARD_RX_MAX    256

// FWI 7, the most a payment card may have: 4096 * 2^7 carrier periods, rounded up
#define FAULTCARD_FWI       7
#define FAULTCARD_FWT_MS    39

// Answers of the activation. Their frame delay is too short to code them in it
typedef enum {
    FC_FIX_ATQA = 0,
    FC_FIX_ATQA_10B,
    FC_FIX_UID,
    FC_FIX_UID_BCC,
    FC_FIX_UID_SHORT,
    FC_FIX_UID_LONG,
    FC_FIX_UID_L1,
    FC_FIX_UID_L2,
    FC_FIX_UID_L3,
    FC_FIX_SAK,
    FC_FIX_SAK_CASCADE,
    FC_FIX_SAK_LONG,
    FC_FIX_A_COUNT,
    FC_FIX_ATQB = FC_FIX_A_COUNT,
    FC_FIX_ATQB_SHORT,
    FC_FIX_ATQB_LONG,
    FC_FIX_COUNT,
    FC_FIX_NONE = FC_FIX_COUNT
} faultcard_fixed_t;

typedef enum { FC_IDLE = 0, FC_READY, FC_PROTOCOL, FC_HALT } faultcard_state_t;

typedef struct {
    bool type_b;
    uint32_t faults;
    uint16_t late_ms;
    uint16_t after;

    faultcard_state_t state;
    uint8_t fault;              // of this activation
    bool done;                  // it was sent
    bool selected;              // the reader took the card
    uint8_t tries;              // times it did, but never got to the fault

    uint8_t bn;                 // block number
    uint16_t fsd;
    uint16_t blocks;            // I-blocks answered in this activation
    uint32_t chain_left;        // bytes of a chained answer still to send
    bool wtx;                   // S(WTX) sent, the answer waits for the reader's

    bool pending;               // a fault was sent, the reader has not reacted yet
    uint8_t pending_fault;
    uint8_t asked[FAULTCARD_RX_MAX];  // the frame it answered
    uint16_t asked_len;

    uint8_t last[FAULTCARD_TX_MAX];   // the block to repeat for R(NAK)
    uint16_t last_len;

    uint8_t tx[FAULTCARD_TX_MAX];
    uint16_t tx_len;            // 0: no answer
    uint8_t tx_fixed;           // faultcard_fixed_t to send in place of tx
    uint16_t tx_delay_ms;       // 0: at once

    hf14_faultsim_resp_t result;
} faultcard_t;

// false if none of the faults is one of this card type
bool faultcard_init(faultcard_t *c, bool type_b, const hf14_faultsim_t *param);

// builds a fixed answer, returns its length
uint16_t faultcard_fixed(uint8_t which, uint8_t *out);

// takes a frame of the reader and sets tx_*. bits: 7 for a short frame
void faultcard_receive(faultcard_t *c, const uint8_t *rx, uint16_t len, uint8_t bits);

void faultcard_field_lost(faultcard_t *c);

// call before the result is read
void faultcard_end(faultcard_t *c);

#endif
