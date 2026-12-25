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
// A card that breaks the rules of ISO/IEC 14443. See faultcard.h.
//-----------------------------------------------------------------------------

#include "faultcard.h"

#include <string.h>
#include "commonutil.h"  // ARRAYLEN
#include "crc16.h"

#define FAULTS_B_ONLY   ((1u << FAULT_ATQB_SHORT) | (1u << FAULT_ATQB_LONG))
#define FAULTS_A_ONLY   ((1u << FAULT_ATQB_SHORT) - 1)

// activations in a row that may end before the fault, then the next one is tried
#define FC_TRIES        5

// a short APDU answers 256 bytes and SW1 SW2 at most, an extended one 65536
#define FC_CHAIN        600
#define FC_CHAIN_LONG   66000

static const uint8_t fc_uid[4] = { 0x04, 0x49, 0x03, 0x51 };

static uint16_t fc_add_crc(const faultcard_t *c, uint8_t *d, uint16_t n) {
    compute_crc(c->type_b ? CRC_14443_B : CRC_14443_A, d, n, d + n, d + n + 1);
    return n + 2;
}

uint16_t faultcard_fixed(uint8_t which, uint8_t *out) {
    // FSCI 8, FWI 7, CID supported
    static const uint8_t atqb[12] = { 0x50, 0x04, 0x49, 0x03, 0x51, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, (FAULTCARD_FWI << 4) | 0x01 };
    uint16_t n = 0;
    CrcType_t crc = CRC_NONE;

    switch (which) {
        case FC_FIX_ATQA:
        case FC_FIX_ATQA_10B:
            out[n++] = (which == FC_FIX_ATQA) ? 0x04 : 0x84;
            out[n++] = 0x00;
            break;
        case FC_FIX_UID:
        case FC_FIX_UID_BCC:
        case FC_FIX_UID_SHORT:
        case FC_FIX_UID_LONG:
            memcpy(out, fc_uid, 4);
            out[4] = fc_uid[0] ^ fc_uid[1] ^ fc_uid[2] ^ fc_uid[3];
            n = 5;
            if (which == FC_FIX_UID_BCC) {
                out[4] ^= 0x01;
            } else if (which == FC_FIX_UID_SHORT) {
                n = 3;
            } else if (which == FC_FIX_UID_LONG) {
                memset(out + 5, 0xA5, 4);
                n = 9;
            }
            break;
        case FC_FIX_UID_L1:
        case FC_FIX_UID_L2:
        case FC_FIX_UID_L3: {
            static const uint8_t uid10[3][4] = {
                { 0x88, 0x04, 0x49, 0x03 }, { 0x88, 0x53, 0x92, 0x9C }, { 0xAB, 0xD1, 0x4F, 0x80 }
            };
            const uint8_t *u = uid10[which - FC_FIX_UID_L1];
            memcpy(out, u, 4);
            out[4] = u[0] ^ u[1] ^ u[2] ^ u[3];
            n = 5;
            break;
        }
        case FC_FIX_SAK:
        case FC_FIX_SAK_CASCADE:
            out[n++] = (which == FC_FIX_SAK) ? 0x20 : 0x04;
            crc = CRC_14443_A;
            break;
        case FC_FIX_SAK_LONG:
            memset(out, 0x00, 5);
            out[0] = 0x20;
            n = 5;
            crc = CRC_14443_A;
            break;
        case FC_FIX_ATQB:
        case FC_FIX_ATQB_SHORT:
        case FC_FIX_ATQB_LONG:
            memset(out, 0xA5, 18);
            memcpy(out, atqb, sizeof(atqb));
            n = (which == FC_FIX_ATQB) ? 12 : (which == FC_FIX_ATQB_SHORT) ? 6 : 18;
            crc = CRC_14443_B;
            break;
        default:
            return 0;
    }

    if (crc != CRC_NONE) {
        compute_crc(crc, out, n, out + n, out + n + 1);
        n += 2;
    }
    return n;
}

static void fc_next_fault(faultcard_t *c) {
    do {
        c->fault = (c->fault + 1) % FAULT_COUNT;
    } while ((c->faults & (1u << c->fault)) == 0);
    c->done = false;
    c->tries = 0;
}

bool faultcard_init(faultcard_t *c, bool type_b, const hf14_faultsim_t *param) {
    memset(c, 0, sizeof(*c));
    c->type_b = type_b;
    c->faults = param->faults & ((1u << FAULT_COUNT) - 1) & ~(type_b ? FAULTS_A_ONLY : FAULTS_B_ONLY);
    c->late_ms = param->late_ms;
    c->after = param->after;
    c->tx_fixed = FC_FIX_NONE;
    c->result.pending = FAULT_COUNT;
    if (c->faults == 0) {
        return false;
    }
    c->fault = FAULT_COUNT - 1;
    fc_next_fault(c);
    return true;
}

// the fault goes out as the answer to rx
static void fc_sent(faultcard_t *c, const uint8_t *rx, uint16_t len) {
    c->done = true;
    c->pending = true;
    c->pending_fault = c->fault;
    c->asked_len = MIN(len, sizeof(c->asked));
    memcpy(c->asked, rx, c->asked_len);
    c->result.fault[c->fault].sent++;
}

// the reader left a chained answer before its end
static void fc_chain_left(faultcard_t *c) {
    if (c->chain_left) {
        c->chain_left = 0;
        c->result.fault[c->fault].sent++;
        c->result.fault[c->fault].refused++;
    }
}

void faultcard_field_lost(faultcard_t *c) {
    if (c->pending) {
        c->result.fault[c->pending_fault].refused++;
        c->pending = false;
    }
    fc_chain_left(c);
    c->state = FC_IDLE;
    c->tx_len = 0;
    c->tx_fixed = FC_FIX_NONE;
}

void faultcard_end(faultcard_t *c) {
    c->result.pending = c->pending ? c->pending_fault : FAULT_COUNT;
}

static bool fc_is_poll(const faultcard_t *c, const uint8_t *rx, uint16_t len, uint8_t bits) {
    if (c->type_b) {
        return len == 5 && rx[0] == 0x05;
    }
    return len == 1 && bits == 7 && (rx[0] == 0x26 || rx[0] == 0x52);
}

// what the reader made of the fault, by the first frame after it
static void fc_reaction(faultcard_t *c, const uint8_t *rx, uint16_t len, bool poll, bool good) {
    uint8_t f = c->pending_fault;
    bool nvb = (c->type_b == false) && len >= 2 && (rx[0] & 0xF1) == 0x91 && rx[1] >= 0x20 && rx[1] <= 0x70;
    bool block = good && c->state == FC_PROTOCOL;
    bool used = false;

    c->pending = false;

    if (poll || (len == c->asked_len && memcmp(rx, c->asked, len) == 0)) {
        c->result.fault[f].refused++;
        return;
    }

    if (good == false && nvb == false) {
        c->result.fault[f].other++;
        return;
    }

    switch (f) {
        case FAULT_UID_BCC:
        case FAULT_UID_SHORT:
        case FAULT_UID_LONG:
            used = nvb && rx[1] == 0x70;
            break;
        case FAULT_SAK_LONG:
        case FAULT_CASCADE:
            used = (nvb && rx[0] > c->asked[0]) || rx[0] == 0xE0;
            break;
        case FAULT_ATS_TL:
        case FAULT_ATS_LONG:
        case FAULT_ATS_RESERVED:
            used = block && ((rx[0] & 0xE2) == 0x02 || (rx[0] & 0xF0) == 0xD0);
            break;
        case FAULT_ATQB_SHORT:
        case FAULT_ATQB_LONG:
            used = rx[0] == 0x1D;
            break;
        case FAULT_WTX_0:
        case FAULT_WTX_63:
            used = block && (rx[0] & 0xF7) == 0xF2;
            break;
        default:
            // the next command or an R(ACK)
            used = block && ((rx[0] & 0xE2) == 0x02 || (rx[0] & 0xF6) == 0xA2);
            break;
    }

    if (used) {
        c->result.fault[f].used++;
    } else {
        c->result.fault[f].refused++;
    }
}

// PCB and CID of an answer to rx
static uint16_t fc_header(uint8_t *out, uint8_t pcb, const uint8_t *rx) {
    out[0] = pcb;
    if (rx[0] & 0x08) {
        out[0] |= 0x08;
        out[1] = rx[1] & 0x0F;
        return 2;
    }
    return 1;
}

static void fc_repeatable(faultcard_t *c) {
    memcpy(c->last, c->tx, c->tx_len);
    c->last_len = c->tx_len;
}

static void fc_good_answer(faultcard_t *c, const uint8_t *rx) {
    uint16_t n = fc_header(c->tx, 0x02 | c->bn, rx);
    c->tx[n++] = 0x90;
    c->tx[n++] = 0x00;
    c->tx_len = fc_add_crc(c, c->tx, n);
    fc_repeatable(c);
}

static void fc_chain_block(faultcard_t *c, const uint8_t *rx) {
    uint16_t n = fc_header(c->tx, 0x02 | c->bn, rx);
    uint32_t room = c->fsd - n - 2;
    bool more = c->chain_left > room;
    if (more) {
        c->tx[0] |= 0x10;
    } else {
        room = c->chain_left;
    }
    memset(c->tx + n, 0x00, room);
    n += room;
    c->chain_left -= room;
    if (more == false) {
        c->tx[n - 2] = 0x90;
    }
    c->tx_len = fc_add_crc(c, c->tx, n);
    fc_repeatable(c);
}

// the wrong answer to an I-block. False if it cannot be made for this reader
static bool fc_wrong_block(faultcard_t *c, const uint8_t *rx) {
    uint16_t n;

    // the sound answer is kept for a reader that asks again
    fc_good_answer(c, rx);

    switch (c->fault) {
        case FAULT_OVERLONG:
            if (c->fsd + 44 > FAULTCARD_TX_MAX) {
                return false;
            }
            n = fc_header(c->tx, 0x02 | c->bn, rx);
            for (uint16_t i = n; i < c->fsd + 42; i++) {
                c->tx[i] = i;
            }
            c->tx_len = fc_add_crc(c, c->tx, c->fsd + 42);
            break;
        case FAULT_PCB:
            // no block has this one
            c->tx[0] = 0x40;
            c->tx[1] = 0x90;
            c->tx[2] = 0x00;
            c->tx_len = fc_add_crc(c, c->tx, 3);
            break;
        case FAULT_NAK:
            n = fc_header(c->tx, 0xB2 | c->bn, rx);
            c->tx_len = fc_add_crc(c, c->tx, n);
            break;
        case FAULT_DESELECT:
            n = fc_header(c->tx, 0xC2, rx);
            c->tx_len = fc_add_crc(c, c->tx, n);
            break;
        case FAULT_CRC:
            c->tx[c->tx_len - 1] ^= 0x01;
            break;
        case FAULT_BLOCKNUM:
            c->tx[0] ^= 0x01;
            c->tx_len = fc_add_crc(c, c->tx, c->tx_len - 2);
            break;
        case FAULT_WTX_0:
        case FAULT_WTX_63:
            n = fc_header(c->tx, 0xF2, rx);
            c->tx[n++] = (c->fault == FAULT_WTX_0) ? 0 : 63;
            c->tx_len = fc_add_crc(c, c->tx, n);
            c->wtx = true;
            break;
        case FAULT_LATE:
            c->tx_delay_ms = FAULTCARD_FWT_MS + c->late_ms;
            break;
        case FAULT_MUTE:
            c->tx_len = 0;
            break;
        default:
            return false;
    }
    return true;
}

static void fc_block(faultcard_t *c, const uint8_t *rx, uint16_t len) {
    uint8_t pcb = rx[0];
    uint16_t hdr = 1 + ((pcb & 0x08) ? 1 : 0);

    if ((pcb & 0xF7) == 0xC2 && len == hdr + 2) {
        uint16_t n = fc_header(c->tx, 0xC2, rx);
        c->tx_len = fc_add_crc(c, c->tx, n);
        fc_chain_left(c);
        c->state = FC_HALT;
        return;
    }

    // it stays away for the rest of the activation
    if (c->fault == FAULT_MUTE && c->done) {
        return;
    }

    if ((pcb & 0xF7) == 0xF2) {
        if (c->wtx) {
            c->wtx = false;
            fc_good_answer(c, rx);
        }
        return;
    }

    if ((pcb & 0xE6) == 0xA2 && len == hdr + 2) {
        bool nak = pcb & 0x10;
        c->wtx = false;
        if ((pcb & 0x01) == c->bn && c->last_len) {
            memcpy(c->tx, c->last, c->last_len);
            c->tx_len = c->last_len;
        } else if (nak) {
            uint16_t n = fc_header(c->tx, 0xA2 | c->bn, rx);
            c->tx_len = fc_add_crc(c, c->tx, n);
        } else if (c->chain_left) {
            c->bn ^= 1;
            fc_chain_block(c, rx);
            // the reader could still stop until here
            if (c->chain_left == 0) {
                fc_sent(c, rx, len);
            }
        }
        return;
    }

    // S(PARAMETERS) and what is reserved
    if ((pcb & 0xE2) != 0x02) {
        return;
    }

    c->bn = pcb & 0x01;
    c->wtx = false;
    fc_chain_left(c);

    if (pcb & 0x10) {
        uint16_t n = fc_header(c->tx, 0xA2 | c->bn, rx);
        c->tx_len = fc_add_crc(c, c->tx, n);
        fc_repeatable(c);
        return;
    }

    if (c->fault >= FAULT_OVERLONG && c->done == false && c->blocks >= c->after) {
        if (c->fault == FAULT_CHAIN || c->fault == FAULT_CHAIN_LONG) {
            c->chain_left = (c->fault == FAULT_CHAIN) ? FC_CHAIN : FC_CHAIN_LONG;
            fc_chain_block(c, rx);
            c->done = true;
            return;
        }
        if (fc_wrong_block(c, rx)) {
            fc_sent(c, rx, len);
            return;
        }
    }
    c->blocks++;
    fc_good_answer(c, rx);
}

static void fc_ats(faultcard_t *c, const uint8_t *rx, uint16_t len) {
    // FSCI 8, 106 kbit/s only, FWI 7, SFGI 1, CID supported
    static const uint8_t ats[5] = { 0x05, 0x78, 0x80, (FAULTCARD_FWI << 4) | 0x01, 0x02 };
    uint16_t n = sizeof(ats);

    memcpy(c->tx, ats, n);

    if (c->fault == FAULT_ATS_TL) {
        c->tx[0] = 0xFF;
        fc_sent(c, rx, len);
    } else if (c->fault == FAULT_ATS_LONG) {
        // 256 bytes in all are still whole for a sniffer, a reader with 256 gets one more
        n = (c->fsd < 256) ? 254 : 255;
        c->tx[0] = n;
        for (uint16_t i = sizeof(ats); i < n; i++) {
            c->tx[i] = i;
        }
        fc_sent(c, rx, len);
    } else if (c->fault == FAULT_ATS_RESERVED) {
        c->tx[1] = 0x7F;    // FSCI 15
        c->tx[3] = 0xFF;    // FWI 15, SFGI 15
        fc_sent(c, rx, len);
    }
    c->tx_len = fc_add_crc(c, c->tx, n);
}

static void fc_protocol(faultcard_t *c, uint8_t fsdi) {
    static const uint16_t fsd[] = { 16, 24, 32, 40, 48, 64, 96, 128 };
    c->selected = true;
    c->fsd = (fsdi < ARRAYLEN(fsd)) ? fsd[fsdi] : 256;
    c->state = FC_PROTOCOL;
    c->bn = 1;
    c->blocks = 0;
    c->chain_left = 0;
    c->wtx = false;
    c->last_len = 0;
}

static void fc_select(faultcard_t *c, const uint8_t *rx, uint16_t len) {
    bool cascade = c->fault == FAULT_CASCADE;

    if (rx[1] == 0x20 && len == 2) {
        if (cascade) {
            // a level that does not exist is not answered, `hf 14a antifuzz` does that
            if (rx[0] <= 0x97) {
                c->tx_fixed = FC_FIX_UID_L1 + ((rx[0] - 0x93) >> 1);
            }
        } else if (rx[0] == 0x93) {
            c->tx_fixed = FC_FIX_UID;
            if (c->fault <= FAULT_UID_LONG && c->done == false) {
                c->tx_fixed = FC_FIX_UID_BCC + (c->fault - FAULT_UID_BCC);
                fc_sent(c, rx, len);
            }
        }
        return;
    }

    if (rx[1] == 0x70 && len == 9 && check_crc(CRC_14443_A, rx, len)) {
        if (cascade) {
            if (rx[0] <= 0x97) {
                c->tx_fixed = FC_FIX_SAK_CASCADE;
            }
            if (rx[0] == 0x97) {
                fc_sent(c, rx, len);
            }
        } else if (rx[0] == 0x93) {
            c->selected = true;
            c->tx_fixed = FC_FIX_SAK;
            if (c->fault == FAULT_SAK_LONG && c->done == false) {
                c->tx_fixed = FC_FIX_SAK_LONG;
                fc_sent(c, rx, len);
            }
        }
    }
}

void faultcard_receive(faultcard_t *c, const uint8_t *rx, uint16_t len, uint8_t bits) {
    c->tx_len = 0;
    c->tx_fixed = FC_FIX_NONE;
    c->tx_delay_ms = 0;

    if (len == 0) {
        return;
    }

    bool good = len >= 3 && check_crc(c->type_b ? CRC_14443_B : CRC_14443_A, rx, len);
    bool poll = fc_is_poll(c, rx, len, bits) && (c->type_b == false || good);

    if (c->pending) {
        fc_reaction(c, rx, len, poll, good);
    }

    if (poll) {
        bool wake = c->type_b ? (rx[2] & 0x08) : (rx[0] == 0x52);
        if (c->state == FC_HALT && wake == false) {
            return;
        }
        fc_chain_left(c);
        if (c->done || (c->selected && ++c->tries >= FC_TRIES)) {
            fc_next_fault(c);
        }
        c->selected = false;
        c->state = FC_READY;
        if (c->type_b) {
            c->tx_fixed = FC_FIX_ATQB;
            if (c->fault == FAULT_ATQB_SHORT || c->fault == FAULT_ATQB_LONG) {
                c->tx_fixed = (c->fault == FAULT_ATQB_SHORT) ? FC_FIX_ATQB_SHORT : FC_FIX_ATQB_LONG;
                fc_sent(c, rx, len);
            }
        } else {
            c->tx_fixed = (c->fault == FAULT_CASCADE) ? FC_FIX_ATQA_10B : FC_FIX_ATQA;
        }
        return;
    }

    if (c->state == FC_READY && c->type_b == false && len >= 2 && (rx[0] & 0xF1) == 0x91 && rx[0] >= 0x93) {
        fc_select(c, rx, len);
        return;
    }

    if (good == false) {
        return;
    }

    if (c->state == FC_READY) {
        if (c->type_b == false && rx[0] == 0xE0 && len == 4) {
            fc_protocol(c, rx[1] >> 4);
            fc_ats(c, rx, len);
        } else if (c->type_b && rx[0] == 0x1D && len >= 11 && memcmp(rx + 1, fc_uid, 4) == 0) {
            fc_protocol(c, rx[6] & 0x0F);
            c->tx[0] = rx[8] & 0x0F;
            c->tx_len = fc_add_crc(c, c->tx, 1);
        } else if (c->type_b && rx[0] == 0x50 && len == 7) {
            c->tx[0] = 0x00;
            c->tx_len = fc_add_crc(c, c->tx, 1);
            c->state = FC_HALT;
        } else if (c->type_b == false && rx[0] == 0x50 && len == 4) {
            c->state = FC_HALT;
        }
        return;
    }

    if (c->state == FC_PROTOCOL) {
        if (c->type_b == false && (rx[0] & 0xF0) == 0xD0 && c->blocks == 0) {
            c->tx[0] = rx[0];
            c->tx_len = fc_add_crc(c, c->tx, 1);
        } else if (c->type_b == false && rx[0] == 0x50 && rx[1] == 0x00 && len == 4) {
            c->state = FC_HALT;
        } else {
            fc_block(c, rx, len);
        }
    }
}
