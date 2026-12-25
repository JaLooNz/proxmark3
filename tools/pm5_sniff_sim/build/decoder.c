#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define RAMFUNC
#define LED_A_ON()
#define LED_A_OFF()
#define LED_B_ON()
#define LED_B_OFF()
#define LED_C_ON()
#define LED_C_OFF()
#define LED_D_ON()
#define LED_D_OFF()
#define ABS(a) ((a)<0?-(a):(a))
#define ARRAYLEN(x) (sizeof(x)/sizeof((x)[0]))
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
#define MAX_FRAME_SIZE 256
#define MAX_PARITY_SIZE 33
#ifndef DROP
#define DROP 4
#endif
#define ISO14443A_CMD_REQA 0x26
#define ISO14443A_CMD_WUPA 0x52
#define ECP_HEADER 0x6A
#define ISO14443B_REQB 5
#define CRC_14443_A 0
#define CRC_14443_B 1
typedef int CrcType_t;
#define SSP_CLK_RX_READY_TICK 0
static uint32_t GetCountSspClk(void){return 0;}
static bool check_crc(int t,const uint8_t*d,int n){uint16_t c=t?0xffff:0x6363;n-=2;for(int i=0;i<n;i++){uint8_t b=d[i]^(c&0xff);b^=b<<4;c=(c>>8)^(b<<8)^(b<<3)^(b>>4);}if(t)c=~c;return d[n]==(c&0xff)&&d[n+1]==c>>8;}
#define MAX_14B_TIMEOUT 40542464
static uint32_t s_iso14b_timeout;
#include <stdarg.h>
static void Dbprintf(const char*f,...){va_list a;va_start(a,f);const char*q=strstr(f,"%*D");if(!q){vprintf(f,a);puts("");}else{int n=va_arg(a,int);uint8_t*d=va_arg(a,uint8_t*);printf("%.*s",(int)(q-f),f);while(n--)printf("%02X ",*d++);puts("");}}
static uint8_t cur(void);
static FILE*tr;
static bool LogTrace(const uint8_t*d,uint16_t n,uint32_t s,uint32_t e,const uint8_t*p,bool r){printf("%c %c",cur(),r?'R':'C');for(int i=0;i<n;i++)printf(" %02X",d[i]);printf("\n");
 uint16_t du=e-s>65535?65535:e-s,l=n|(r?0:0x8000);uint8_t z[33]={0};fwrite(&s,4,1,tr);fwrite(&du,2,1,tr);fwrite(&l,2,1,tr);fwrite(d,1,n,tr);fwrite(p?p:z,1,(n+7)/8,tr);return true;}

#define PM5
#define PM5_SNIFF_EMBED
static bool LogTrace(const uint8_t *d, uint16_t n, uint32_t s, uint32_t e, const uint8_t *p, bool r);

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
// FeliCa frames for the combined sniffer of the Proxmark5
//-----------------------------------------------------------------------------
#ifndef FELICA_SNIFF_H__
#define FELICA_SNIFF_H__



#if defined(PM5) && defined(PM5_SNIFF_EMBED)

// sync code, length byte with up to 255 bytes, CRC
#define FELICA_SNIFF_MAX    (2 + 255 + 2)

typedef struct {
    uint8_t *output;        // FELICA_SNIFF_MAX bytes
    bool active;            // a sync code came
    bool fast;              // 424 kbit/s
    uint16_t bits;          // after the sync code
    uint16_t need;          // of the whole frame, 0 while the length is not in
    uint8_t shift;
    uint8_t quiet;          // words without a bit
    uint32_t start;
    uint32_t last;          // end of the last bit
    uint32_t frames;        // whole ones, with a correct CRC or not
    uint32_t cards;         // of these from cards
    uint32_t cut;           // ended before their length said
    uint32_t frames_fast;
} felica_sniff_t;

void FelicaSniffInit(felica_sniff_t *f, uint8_t *output);

// The FeliCa part of a word of the FPGA, see fpga/pm5/fpga_pm5_hf_abc.v. t: carrier cycles at the
// start of the word. False when the trace is full
bool FelicaSniffWord(felica_sniff_t *f, uint16_t w, uint32_t t);

#endif
#endif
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
// FeliCa frames for the combined sniffer of the Proxmark5
//-----------------------------------------------------------------------------


#if defined(PM5) && defined(PM5_SNIFF_EMBED)






#define SYNC_BITS       16
#define PREAMBLE_BITS   48      // at least, more is not seen
#define WORD_CYCLES     64
// from the end of a bit on air to its word, simulated
#define FELICA_SNIFF_DELAY(fast)    ((fast) ? 24 : 44)

static uint32_t bit_cycles(const felica_sniff_t *f) {
    return f->fast ? 32 : 64;
}

void FelicaSniffInit(felica_sniff_t *f, uint8_t *output) {
    memset(f, 0, sizeof(*f));
    f->output = output;
}

// Commands have an even code, answers an odd one, both sides look the same otherwise
static bool felica_sniff_log(felica_sniff_t *f) {
    const uint16_t len = 2 + f->bits / 8;
    f->active = false;
    if (len < 4) {
        f->cut++;
        return true;
    }
    const bool card = f->output[3] & 1;
    f->frames++;
    f->cards += card;
    f->frames_fast += f->fast;
    return LogTrace(f->output, len, f->start, f->last, NULL, card == false);
}

RAMFUNC bool FelicaSniffWord(felica_sniff_t *f, uint16_t w, uint32_t t) {

    bool res = true;
    uint8_t q = w & 0x3F;
    uint8_t n = 5;
    while (n && (q & (1 << n)) == 0) {
        n--;
    }

    if (w & 0x80) {
        if (f->active) {
            // the one before never ended
            f->cut++;
            res &= felica_sniff_log(f);
        }
        f->active = true;
        f->fast = (w >> 6) & 1;
        f->bits = 0;
        f->need = 0;
        f->quiet = 0;
        f->shift = 0;
        f->output[0] = 0xB2;
        f->output[1] = 0x4D;
        // the first data bit ends with this word or the next
        f->last = t + WORD_CYCLES - n * bit_cycles(f) - FELICA_SNIFF_DELAY(f->fast);
        f->start = f->last - (SYNC_BITS + PREAMBLE_BITS) * bit_cycles(f);
    }
    if (f->active == false) {
        return res;
    }

    if (n == 0) {
        if (++f->quiet == 8) {
            f->cut++;
            res &= felica_sniff_log(f);
        }
        return res;
    }
    f->quiet = 0;

    for (int i = n - 1; i >= 0; i--) {
        f->shift = (f->shift << 1) | ((q >> i) & 1);
        f->last += bit_cycles(f);
        if ((++f->bits & 7) == 0) {
            f->output[1 + f->bits / 8] = f->shift;
            if (f->bits == 8) {
                // the length counts itself
                if (f->shift < 2) {
                    f->active = false;
                    f->cut++;
                    return res;
                }
                f->need = (f->shift + 2) * 8;
            }
        }
        if (f->need && f->bits == f->need) {
            return res & felica_sniff_log(f);
        }
    }
    return res;
}

#endif

#define PM5
#define ISO14443A_CMD_PPS 0xD0
#define ISO14443B_ATTRIB 0x1D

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
// Proxmark5 14a sniffer at 212 / 424 / 848 kbit/s: decoders for the bytes the 14a sniffer image sends - see
// pm5_sniff_hbr.c. No hardware access.
//-----------------------------------------------------------------------------
#ifndef PM5_SNIFF_HBR_H__
#define PM5_SNIFF_HBR_H__

#include <stdint.h>
#include <stdbool.h>

#define PM5_SNIFF_HBR_MAX_FRAME  256

// Reader -> tag, modified Miller, from the reader nibble (4 slots of 16 fc, 1 = carrier, oldest slot in bit 3)
typedef struct {
    uint8_t  *output;
    uint8_t  *parity;           // as the 106 decoders: 8 parity bits per byte, MSB first
    uint16_t output_len;
    uint16_t len;
    uint32_t startTime;         // in the units of MillerHbrDecode's t
    uint32_t endTime;
    uint32_t lastPause;         // the frame's last pause start
    uint8_t  state;             // 0 waiting for a pause, 1 in a frame
    uint8_t  last;              // previous slot's level
    int8_t   shift;             // the frame's slot grid offset: -1 not known yet
    uint8_t  pend;              // pause start seen in the current bit: 0 none, 1 Z, 2 X
    uint16_t rel;               // slots since the start of communication
    uint8_t  spb;               // slots per bit: 4 at 212 kbit/s, 2 at 424
    uint8_t  prevbit;
    uint16_t shiftReg;
    uint8_t  bitCount;
    uint8_t  parityBits;
    uint8_t  parityLen;
} tMillerHbr;

// Tag -> reader, BPSK, from the tag nibble {valid, bit, valid, bit} (the FPGA decides the bits)
typedef struct {
    uint8_t  *output;
    uint8_t  *parity;
    uint16_t output_len;
    uint16_t len;
    uint32_t startTime;         // the first data bit's half of its byte
    uint32_t endTime;
    uint8_t  state;             // 0 idle, 1 in a frame
    uint8_t  quiet;             // bytes without a bit
    uint16_t shiftReg;
    uint8_t  bitCount;
    uint8_t  par[PM5_SNIFF_HBR_MAX_FRAME];
} tBpskHbr;

void MillerHbrInit(tMillerHbr *m, uint8_t *output, uint8_t *parity, uint16_t output_len);
void MillerHbrReset(tMillerHbr *m);
void MillerHbrSetRate(tMillerHbr *m, uint8_t rate);   // FPGA rate code: 1 = 212, 2 = 424, 3 = 848 kbit/s
// one byte's reader nibble; t = time of its first slot, slot = a slot's length (the ARM: fc, 16, 8 at 848). True
// when a frame is complete.
bool MillerHbrDecode(tMillerHbr *m, uint8_t nibble, uint32_t t, uint8_t slot);

void BpskHbrInit(tBpskHbr *b, uint8_t *output, uint8_t *parity, uint16_t output_len);
void BpskHbrReset(tBpskHbr *b);
// one byte's tag nibble; t, slot as for MillerHbrDecode
bool BpskHbrDecode(tBpskHbr *b, uint8_t nibble, uint32_t t, uint8_t slot);

// a complete frame's times on the air, as the 106 kbit/s edge times (t in fc; rate: FPGA rate code 1 .. 3): the reader's
// first pause start and last pause end, the card's first modulation (its preamble) and end
void MillerHbrAirTimes(const tMillerHbr *m, uint8_t rate, uint32_t *start, uint32_t *end);
void BpskHbrAirTimes(const tBpskHbr *b, uint8_t rate, uint32_t *start, uint32_t *end);

#endif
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
// Proxmark5 14a sniffer at 212 / 424 / 848 kbit/s: decoders for the bytes the 14a sniffer image sends after a PPS.
// Reader: modified Miller, 4 slots a bit at 212 kbit/s (2 at 424 / 848); the first pause in data bit 0 fixes the grid.
// Tag: the FPGA's bits without preamble and start bit; bytes LSB first with odd parity, the last without, then an end
// bit; a frame ends after 2 bytes without a bit. See doc/md/PM5_Start_Here/PM5-14A-SNIFF.md, 5.3.
//-----------------------------------------------------------------------------


static uint8_t odd_parity8(uint8_t v) {
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (~v) & 1;
}

void MillerHbrInit(tMillerHbr *m, uint8_t *output, uint8_t *parity, uint16_t output_len) {
    m->output = output;
    m->parity = parity;
    m->output_len = output_len;
    m->last = 1;
    m->spb = 4;
    MillerHbrReset(m);
}

// 424 / 848 kbit/s: a bit is 2 slots, a half bit one (848: the FPGA sends bytes twice as often, slots of 8 samples), so
// pauses sit on the slot grid (the FPGA puts their starts mid-slot)
void MillerHbrSetRate(tMillerHbr *m, uint8_t rate) {
    m->spb = (rate == 2 || rate == 3) ? 2 : 4;
}

void MillerHbrReset(tMillerHbr *m) {
    m->state = 0;
    m->len = 0;
    m->shift = -1;
    m->pend = 0;
    m->rel = 0;
    m->prevbit = 0;
    m->shiftReg = 0;
    m->bitCount = 0;
    m->parityBits = 0;
    m->parityLen = 0;
}

static void mhbr_bit(tMillerHbr *m, uint8_t bit) {
    m->shiftReg |= (uint16_t)bit << m->bitCount;
    m->prevbit = bit;
    if (++m->bitCount == 9) {
        if (m->len < m->output_len) {
            m->output[m->len++] = m->shiftReg & 0xFF;
            m->parityBits = (m->parityBits << 1) | ((m->shiftReg >> 8) & 1);
            if ((m->len & 7) == 0) {
                m->parity[m->parityLen++] = m->parityBits;
                m->parityBits = 0;
            }
        }
        m->shiftReg = 0;
        m->bitCount = 0;
    }
}

// end of communication; true when the frame had data. As the 106 decoder (MillerDecoding).
static bool mhbr_end(tMillerHbr *m) {
    m->state = 0;
    if (m->bitCount > 0) {
        m->bitCount--;                                  // the last 0 belongs to the end of communication
        m->shiftReg &= (1u << m->bitCount) - 1;
    }
    if (m->bitCount > 0 && m->len < m->output_len) {    // some bits of a last, short byte
        m->output[m->len++] = m->shiftReg & 0xFF;
        m->parityBits <<= 1;                            // a (void) parity bit
        m->parityBits <<= (8 - (m->len & 7));
        m->parity[m->parityLen++] = m->parityBits;
        return true;
    }
    if (m->len & 7) {
        m->parityBits <<= (8 - (m->len & 7));           // left align the remaining parity bits
        m->parity[m->parityLen++] = m->parityBits;
    }
    return m->len > 0;
}

bool MillerHbrDecode(tMillerHbr *m, uint8_t nibble, uint32_t t, uint8_t slot) {
    bool done = false;
    for (int k = 3; k >= 0; k--) {
        uint8_t level = (nibble >> k) & 1;
        bool start = (m->last == 1 && level == 0);
        m->last = level;
        uint32_t now = t + (3 - k) * slot;
        if (done) {
            continue;                       // a frame ended in this nibble: the next one cannot start in it
        }

        if (m->state == 0) {
            if (start) {
                MillerHbrReset(m);
                m->state = 1;
                m->startTime = now;
                m->lastPause = now;
            }
            continue;
        }

        m->rel++;
        if (start) {
            m->lastPause = now;
        }
        uint8_t spb = m->spb;
        if (m->shift < 0) {
            if (start) {
                // data bit 0's pause: Z at 4, X at 6 at 212 (one more if shifted); at 424 Z at 2, X at 3
                m->shift = (spb == 4) ? (m->rel & 1) : 0;
            } else if (m->rel > 2 * spb) {
                m->state = 0;               // no data bit: not a frame
                continue;
            }
        }
        if (m->shift < 0) {
            continue;
        }
        int rr = m->rel - m->shift;
        // a bit's window ends where the next one's starts: decide it before taking this slot's pause
        if (rr >= 2 * spb && (rr & (spb - 1)) == 0) {
            if (m->pend == 2) {
                mhbr_bit(m, 1);
            } else if (m->pend == 1) {
                mhbr_bit(m, 0);
            } else if (m->prevbit == 1) {
                mhbr_bit(m, 0);
            } else {
                m->endTime = now;
                done = mhbr_end(m);
                continue;
            }
            m->pend = 0;
        }
        if (start && rr >= spb) {
            m->pend = ((rr & (spb - 1)) >= spb / 2) ? 2 : 1;
        }
        if (m->len >= m->output_len) {
            m->endTime = now;
            done = mhbr_end(m);
        }
    }
    return done;
}

void BpskHbrInit(tBpskHbr *b, uint8_t *output, uint8_t *parity, uint16_t output_len) {
    b->output = output;
    b->parity = parity;
    b->output_len = output_len > PM5_SNIFF_HBR_MAX_FRAME ? PM5_SNIFF_HBR_MAX_FRAME : output_len;
    BpskHbrReset(b);
}

void BpskHbrReset(tBpskHbr *b) {
    b->state = 0;
    b->len = 0;
    b->quiet = 0;
    b->shiftReg = 0;
    b->bitCount = 0;
}

static bool bhbr_end(tBpskHbr *b) {
    b->state = 0;
    // under 3 bytes is noise: every block at these rates has its CRC (a card working on a command)
    if (b->len < 3) {
        return false;
    }
    // the last byte has no parity bit (its 9th bit is the end of frame): store the one it would have
    b->par[b->len - 1] = odd_parity8(b->output[b->len - 1]);
    for (uint16_t i = 0; i < (b->len + 7) / 8; i++) {
        b->parity[i] = 0;
    }
    for (uint16_t i = 0; i < b->len; i++) {
        b->parity[i / 8] |= b->par[i] << (7 - (i & 7));
    }
    return true;
}

bool BpskHbrDecode(tBpskHbr *b, uint8_t nibble, uint32_t t, uint8_t slot) {
    uint8_t got = 0;
    for (int k = 0; k < 2; k++) {
        uint8_t valid = (nibble >> (3 - 2 * k)) & 1;
        uint8_t bit = (nibble >> (2 - 2 * k)) & 1;
        if (valid == 0) {
            continue;
        }
        got++;
        if (b->state == 0) {
            BpskHbrReset(b);
            b->state = 1;
            b->startTime = t + k * 2 * slot;    // the second bit of a byte comes half a byte later
        }
        b->shiftReg |= (uint16_t)bit << b->bitCount;
        if (++b->bitCount == 9) {
            if (b->len < b->output_len) {
                b->output[b->len] = b->shiftReg & 0xFF;
                b->par[b->len] = (b->shiftReg >> 8) & 1;
                b->len++;
            }
            b->shiftReg = 0;
            b->bitCount = 0;
        }
        b->endTime = t + 4 * slot;      // the byte's end
    }
    if (b->state == 1) {
        if (got) {
            b->quiet = 0;
        } else if (++b->quiet == 2) {
            return bhbr_end(b);
        }
        if (b->len >= b->output_len) {
            return bhbr_end(b);
        }
    }
    return false;
}

// per FPGA rate code 1 .. 3 (212 / 424 / 848 kbit/s), in fc, measured on recorded captures replayed through the
// gateware: from a pause's slot time back to its half-height start, a pause's half-height width, and from a card's
// first data bit back to its answer's first modulation (the preamble, the start bit and the demodulator's lag)
static const uint16_t mhbr_lag[3] = {111, 110, 57};
static const uint16_t mhbr_width[3] = {28, 19, 10};
static const uint16_t bhbr_lag[3] = {687, 572, 563};

void MillerHbrAirTimes(const tMillerHbr *m, uint8_t rate, uint32_t *start, uint32_t *end) {
    uint8_t i = (rate >= 1 && rate <= 3) ? rate - 1 : 0;
    *start = m->startTime - mhbr_lag[i];
    *end = m->lastPause - mhbr_lag[i] + mhbr_width[i];
}

void BpskHbrAirTimes(const tBpskHbr *b, uint8_t rate, uint32_t *start, uint32_t *end) {
    uint8_t i = (rate >= 1 && rate <= 3) ? rate - 1 : 0;
    uint32_t bit = 128 >> (i + 1);                      // 64, 32, 16 fc
    *start = b->startTime - bhbr_lag[i];
    // a 512 fc preamble, the start bit, 9 bits a byte (the last byte's ninth is the end of frame)
    *end = *start + 512 + bit * (9 * b->len + 1);
}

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
// Type A reader above 106 kbit/s for the combined sniffer, goes on over missed pauses
//-----------------------------------------------------------------------------

#ifndef __ISO14443AB_MILLER_H
#define __ISO14443AB_MILLER_H



#define MILLER_FAST_MAX 256

typedef struct {
    uint8_t *output;
    uint8_t *parity;            // one bit a byte, left aligned, as LogTrace has it
    uint16_t len;
    uint8_t rate;               // 1 = 212, 2 = 424, 3 = 848 kbit/s
    uint8_t spb;                // slots a bit
    uint8_t last;               // level of the last slot
    bool active;
    int8_t shift;               // of the grid, -1 before the first data bit
    uint8_t pend;               // pause in this bit: 1 at its start, 2 in its middle
    uint8_t prev;               // last bit, 2 not known
    uint16_t rel;               // slots since the start of communication
    uint16_t bits;
    uint16_t end;               // bits at the first pause that is missing, 0 none is
    uint16_t budget;            // bytes the CRC may still go over, the next words wait meanwhile
    uint8_t ends;               // ends that were given up, another pause came
    struct {
        uint16_t bits;
        uint32_t last_pause;
    } gone[4];
    uint32_t end_pause;         // last pause before the end
    uint32_t start_time;
    uint32_t last_pause;
    uint32_t repaired;          // frames put right, not reset
    uint32_t broken;            // frames that could not be, not reset
    uint16_t one[MILLER_FAST_MAX];      // bits with a pause in the middle, 9 a byte
    uint16_t none[MILLER_FAST_MAX];     // bits without a pause
} miller_fast_t;

void MillerFastInit(miller_fast_t *m, uint8_t *output, uint8_t *parity);
void MillerFastSetRate(miller_fast_t *m, uint8_t rate);
void MillerFastReset(miller_fast_t *m);
// four levels of `slot` carrier cycles each, oldest first, 0 = pause. True when a frame is complete
bool MillerFastDecode(miller_fast_t *m, uint8_t nibble, uint32_t t, uint8_t slot);
void MillerFastTimes(const miller_fast_t *m, uint32_t *start, uint32_t *end);

#endif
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
// Type A reader above 106 kbit/s for the combined sniffer, goes on over missed pauses
//
// Modified Miller: a 1 has a pause in the middle of the bit, a 0 one at its start, or none after
// a 1. So a bit without a pause after a 0 is the end of the frame, or a pause was missed. The
// frame goes on for a while, and ends there if no other pause comes.
//
// A missed pause leaves a bit open, 0 or 1. The parity bit of its byte settles that, and the CRC has to
// agree in the end. If it does not, the frame is given out as it is: one broken frame, not its pieces.
//-----------------------------------------------------------------------------







#define SILENCE     512     // carrier cycles without a pause, no card answers that fast
#define BAD_BYTES   4       // bytes that are tried
#define CANDIDATES  4       // for one of them
#define BUDGET      6000    // bytes through the CRC for one frame, a good part of a ms

// from a pause's slot back to its start, and its width, in carrier cycles. By simulation
static const uint16_t lag[3] = {23, 22, 14};
static const uint16_t width[3] = {28, 19, 10};

void MillerFastInit(miller_fast_t *m, uint8_t *output, uint8_t *parity) {
    m->output = output;
    m->parity = parity;
    m->last = 1;
    m->repaired = 0;
    m->broken = 0;
    MillerFastSetRate(m, 1);
    MillerFastReset(m);
}

void MillerFastSetRate(miller_fast_t *m, uint8_t rate) {
    m->rate = (rate >= 1 && rate <= 3) ? rate : 1;
    m->spb = (m->rate == 1) ? 4 : 2;
}

void MillerFastReset(miller_fast_t *m) {
    m->active = false;
    m->len = 0;
    m->shift = -1;
    m->pend = 0;
    m->prev = 0;
    m->rel = 0;
    m->bits = 0;
    m->end = 0;
    m->ends = 0;
}

static RAMFUNC void add_bit(miller_fast_t *m, uint8_t pause) {
    const uint16_t byte = m->bits / 9;
    const uint8_t bit = m->bits % 9;
    if (byte >= MILLER_FAST_MAX) {
        return;
    }
    if (bit == 0) {
        m->one[byte] = 0;
        m->none[byte] = 0;
    }
    if (pause == 2) {
        m->one[byte] |= 1 << bit;
    } else if (pause == 0) {
        m->none[byte] |= 1 << bit;
    }
    m->bits++;
}

static uint8_t odd(uint16_t v) {
    v ^= v >> 8;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return v & 1;
}

// pauses that were missed if the byte is v, prev: the bit before it
static uint8_t missed(uint16_t v, uint16_t none, uint8_t prev, uint8_t bits) {
    uint8_t n = 0;
    for (uint8_t i = 0; i < bits; i++) {
        const uint8_t b = (v >> i) & 1;
        if (((none >> i) & 1) && (b || prev == 0)) {
            n++;
        }
        prev = b;
    }
    return n;
}

static void put(miller_fast_t *m, uint16_t i, uint16_t v) {
    m->output[i] = v & 0xFF;
    const uint8_t mask = 0x80 >> (i & 7);
    if (v & 0x100) {
        m->parity[i / 8] |= mask;
    } else {
        m->parity[i / 8] &= ~mask;
    }
}

typedef enum {
    NO_FRAME,
    BROKEN,
    REPAIRED,
    GOOD
} result_t;

// make the bytes out of the bits
static result_t assemble(miller_fast_t *m, uint16_t bits) {
    bits = MIN(bits, MILLER_FAST_MAX * 9);
    if (bits) {
        bits--;                     // the 0 of the end of communication
    }
    if (bits % 9 == 8) {
        bits++;                     // its pause was the one that is missing
    }
    m->len = bits / 9;
    if (bits == 0) {
        return NO_FRAME;
    }
    memset(m->parity, 0, (m->len + 8) / 8);

    uint16_t at[BAD_BYTES];
    uint16_t cand[BAD_BYTES][CANDIDATES];
    uint8_t num[BAD_BYTES];
    uint32_t bad = 0;
    bool open = false;              // a byte that nothing fits
    uint8_t prev = 0;

    for (uint16_t i = 0; i < m->len; i++) {
        uint16_t v = m->one[i];
        const uint16_t none = m->none[i];
        if (odd(v) == 0 || missed(v, none, prev, 9)) {
            uint8_t k = 0;
            // with one missed pause, or two
            for (uint8_t cost = 1; cost < 3 && k == 0 && bad < BAD_BYTES; cost++) {
                // all subsets of the bits without a pause
                uint16_t s = 0;
                do {
                    if (odd(v | s) && missed(v | s, none, prev, 9) == cost) {
                        if (k == CANDIDATES) {
                            open = true;
                            break;
                        }
                        cand[bad][k++] = v | s;
                    }
                    s = (s - none) & none;
                } while (s);
            }
            if (bad < BAD_BYTES) {
                at[bad] = i;
                num[bad] = k;
                if (k) {
                    v = cand[bad][0];
                } else {
                    open = true;
                }
            }
            bad++;
        }
        put(m, i, v);
        prev = (v >> 8) & 1;
    }

    // a short last byte
    if (bits % 9) {
        const uint8_t n = bits % 9;
        m->output[m->len] = m->one[m->len] & ((1 << n) - 1);
        m->len++;
        return BROKEN;
    }

    if (bad == 0) {
        return check_crc(CRC_14443_A, m->output, m->len) ? GOOD : BROKEN;
    }
    if (bad <= BAD_BYTES && open == false && m->len > 2) {
        uint8_t idx[BAD_BYTES] = {0};
        while (m->budget >= m->len) {
            m->budget -= m->len;
            if (check_crc(CRC_14443_A, m->output, m->len)) {
                return REPAIRED;
            }
            // the next combination
            uint8_t j = 0;
            while (j < bad) {
                idx[j] = (idx[j] + 1) % num[j];
                put(m, at[j], cand[j][idx[j]]);
                if (idx[j]) {
                    break;
                }
                j++;
            }
            if (j == bad) {
                break;
            }
        }
    }
    return BROKEN;
}

// True if there is a frame
static bool finish(miller_fast_t *m) {
    m->active = false;
    m->budget = BUDGET;
    result_t res = assemble(m, m->end);
    if (res == BROKEN) {
        // a glitch after the end, noise of the card, may have made it longer
        for (uint8_t i = 0; i < m->ends; i++) {
            res = assemble(m, m->gone[i].bits);
            if (res >= REPAIRED) {
                m->last_pause = m->gone[i].last_pause;
                break;
            }
            res = BROKEN;
        }
        if (res == BROKEN) {
            assemble(m, m->end);
        }
    }
    m->repaired += (res == REPAIRED);
    m->broken += (res == BROKEN);
    return res != NO_FRAME;
}

RAMFUNC bool MillerFastDecode(miller_fast_t *m, uint8_t nibble, uint32_t t, uint8_t slot) {
    bool done = false;
    const uint8_t spb = m->spb;
    for (int k = 3; k >= 0; k--) {
        const uint8_t level = (nibble >> k) & 1;
        const bool start = (m->last == 1 && level == 0);
        const uint32_t now = t + (3 - k) * slot;
        m->last = level;
        if (done) {
            continue;
        }
        if (m->active == false) {
            if (start) {
                MillerFastReset(m);
                m->active = true;
                m->start_time = now;
                m->last_pause = now;
            }
            continue;
        }

        m->rel++;
        if (start) {
            m->last_pause = now;
        }
        if (m->shift < 0) {
            if (start) {
                // the first data bit fixes the grid: at 212 its pause is at 4 or 6, one more if shifted
                m->shift = (spb == 4) ? (m->rel & 1) : 0;
            } else if (m->rel > 2 * spb) {
                m->active = false;          // a single pause is no frame
            }
        }
        if (m->shift < 0) {
            continue;
        }

        const int rr = m->rel - m->shift;
        // a bit ends where the next one starts: decide it before this slot's pause is taken
        if (rr >= 2 * spb && (rr & (spb - 1)) == 0) {
            if (m->pend == 0 && m->prev == 0 && m->end == 0) {
                m->end = m->bits;
                m->end_pause = m->last_pause;
            }
            add_bit(m, m->pend);
            // after a missed pause a 0 without one may follow
            m->prev = (m->pend == 2) || (m->pend == 0 && m->prev == 0);
            if (m->pend && m->end) {
                if (m->ends == ARRAYLEN(m->gone)) {
                    memmove(&m->gone[0], &m->gone[1], sizeof(m->gone) - sizeof(m->gone[0]));
                    m->ends--;
                }
                m->gone[m->ends].bits = m->end;
                m->gone[m->ends++].last_pause = m->end_pause;
                m->end = 0;
            }
            m->pend = 0;
        }
        if (start && rr >= spb) {
            m->pend = ((rr & (spb - 1)) >= spb / 2) ? 2 : 1;
        }
        if (m->bits >= MILLER_FAST_MAX * 9 || (uint32_t)(now - m->last_pause) >= SILENCE) {
            if (m->end == 0) {
                m->end = m->bits;
            }
            done = finish(m);
        }
    }
    return done;
}

void MillerFastTimes(const miller_fast_t *m, uint32_t *start, uint32_t *end) {
    *start = m->start_time - lag[m->rate - 1];
    *end = m->last_pause - lag[m->rate - 1] + width[m->rate - 1];
}

typedef struct {
    enum {
        DEMOD_14A_UNSYNCD,
        // DEMOD_14A_HALF_SYNCD,
        // DEMOD_14A_MOD_FIRST_HALF,
        // DEMOD_14A_NOMOD_FIRST_HALF,
        DEMOD_14A_MANCHESTER_DATA
    } state;
    uint16_t twoBits;
    uint16_t highCnt;
    uint16_t bitCount;
    uint16_t collisionPos;
    uint16_t syncBit;
    uint8_t  parityBits;
    uint8_t  parityLen;
    uint16_t shiftReg;
    uint16_t samples;
    uint16_t len;
    uint32_t startTime;
    uint32_t endTime;
    uint16_t output_len;
    uint8_t  *output;
    uint8_t  *parity;
} tDemod14a;

static inline bool iso14a_is_complete_frame(const tDemod14a *demod, uint16_t expected_len) {
    return expected_len > 0 && demod->len == expected_len
           && demod->bitCount == 0 && demod->collisionPos == 0
           && demod->parityLen == (expected_len + 7u) / 8u;
}

/*
typedef enum {
    MOD_NOMOD = 0,
    MOD_SECOND_HALF,
    MOD_FIRST_HALF,
    MOD_BOTH_HALVES
    } Modulation_t;
*/

typedef struct {
    enum {
        STATE_14A_UNSYNCD,
        STATE_14A_START_OF_COMMUNICATION,
        STATE_14A_MILLER_X,
        STATE_14A_MILLER_Y,
        STATE_14A_MILLER_Z,
        // DROP_NONE,
        // DROP_FIRST_HALF,
    } state;
    uint16_t shiftReg;
    int16_t bitCount;
    uint16_t len;
    //uint16_t byteCntMax;
    uint16_t posCnt;
    uint16_t syncBit;
    uint8_t  parityBits;
    uint8_t  parityLen;
    uint32_t fourBits;
    uint32_t startTime;
    uint32_t endTime;
    uint16_t output_len;
    uint8_t *output;
    uint8_t *parity;
} tUart14a;

#define DELAY_READER_AIR2ARM_AS_SNIFFER (2 + 3 + 8)

static tUart14a UartA;

// Lookup-Table to decide if 4 raw bits are a modulation.
// We accept the following:
// 0001  -   a 3 tick wide pause
// 0011  -   a 2 tick wide pause, or a three tick wide pause shifted left
// 0111  -   a 2 tick wide pause shifted left
// 1001  -   a 2 tick wide pause shifted right
// 1000  -   a 3 tick wide pause shifted right
static const bool Mod_Miller_LUT[] = {
    false,  true, false, true,  false, false, false, true,
    true,   true, false, false, false, false, false, false
};
#define IsMillerModulationNibble1(b) (Mod_Miller_LUT[(b & 0x000000F0) >> 4])
#define IsMillerModulationNibble2(b) (Mod_Miller_LUT[(b & 0x0000000F)])

tUart14a *GetUart14a(void) {
    return &UartA;
}

void Uart14aReset(void) {
    UartA.state = STATE_14A_UNSYNCD;
    UartA.shiftReg = 0;                  // shiftreg to hold decoded data bits
    UartA.bitCount = 0;
    UartA.len = 0;                       // number of decoded data bytes
    UartA.posCnt = 0;
    UartA.syncBit = 9999;
    UartA.parityBits = 0;                // holds 8 parity bits
    UartA.parityLen = 0;                 // number of decoded parity bytes
    UartA.fourBits = 0x00000000;         // clear the buffer for 4 Bits
    UartA.startTime = 0;
    UartA.endTime = 0;
}

void Uart14aInit(uint8_t *d, uint16_t n, uint8_t *par) {
    UartA.output_len = n;
    UartA.output = d;
    UartA.parity = par;
    Uart14aReset();
}

// use parameter non_real_time to provide a timestamp. Set to 0 if the decoder should measure real time
RAMFUNC bool MillerDecoding(uint8_t bit, uint32_t non_real_time) {

    if (UartA.len == UartA.output_len) {
        return true;
    }

    UartA.fourBits = (UartA.fourBits << 8) | bit;

    if (UartA.state == STATE_14A_UNSYNCD) {                                           // not yet synced
        UartA.syncBit = 9999;                                                 // not set

        // 00x11111 2|3 ticks pause followed by 6|5 ticks unmodulated         Sequence Z (a "0" or "start of communication")
        // 11111111 8 ticks unmodulation                                      Sequence Y (a "0" or "end of communication" or "no information")
        // 111100x1 4 ticks unmodulated followed by 2|3 ticks pause           Sequence X (a "1")

        // The start bit is one ore more Sequence Y followed by a Sequence Z (... 11111111 00x11111). We need to distinguish from
        // Sequence X followed by Sequence Y followed by Sequence Z     (111100x1 11111111 00x11111)
        // we therefore look for a ...xx1111 11111111 0xx1111xxxxxxx... pattern
        // (12 '1's, a '0', any two samples, 4 '1's): a pause can show in one
        // sample, split as 010, or a sample late
#define ISO14443A_STARTBIT_MASK       0x07FFCF00                            // mask is    00000111 11111111 11001111 00000000
#define ISO14443A_STARTBIT_PATTERN    0x07FF8F00                            // pattern is 00000111 11111111 10001111 00000000
        if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 0)) == ISO14443A_STARTBIT_PATTERN >> 0) UartA.syncBit = 7;
        else if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 1)) == ISO14443A_STARTBIT_PATTERN >> 1) UartA.syncBit = 6;
        else if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 2)) == ISO14443A_STARTBIT_PATTERN >> 2) UartA.syncBit = 5;
        else if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 3)) == ISO14443A_STARTBIT_PATTERN >> 3) UartA.syncBit = 4;
        else if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 4)) == ISO14443A_STARTBIT_PATTERN >> 4) UartA.syncBit = 3;
        else if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 5)) == ISO14443A_STARTBIT_PATTERN >> 5) UartA.syncBit = 2;
        else if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 6)) == ISO14443A_STARTBIT_PATTERN >> 6) UartA.syncBit = 1;
        else if ((UartA.fourBits & (ISO14443A_STARTBIT_MASK >> 7)) == ISO14443A_STARTBIT_PATTERN >> 7) UartA.syncBit = 0;

        if (UartA.syncBit != 9999) {                                              // found a sync bit
            // counted from the tick the byte was complete at, a byte read late
            // still gets its own time, not the one of the byte after it
            UartA.startTime = (non_real_time) ? non_real_time : ((GetCountSspClk() - SSP_CLK_RX_READY_TICK) & 0xfffffff8);
            UartA.startTime -= UartA.syncBit;
            UartA.endTime = UartA.startTime;
            UartA.state = STATE_14A_START_OF_COMMUNICATION;
        }

    } else {

        if (IsMillerModulationNibble1(UartA.fourBits >> UartA.syncBit)) {

            if (IsMillerModulationNibble2(UartA.fourBits >> UartA.syncBit)) {      // Modulation in both halves - error
                Uart14aReset();
            } else {                                                             // Modulation in first half = Sequence Z = logic "0"

                if (UartA.state == STATE_14A_MILLER_X) {                              // error - must not follow after X
                    Uart14aReset();
                } else {
                    UartA.bitCount++;
                    UartA.shiftReg = (UartA.shiftReg >> 1);                        // add a 0 to the shiftreg
                    UartA.state = STATE_14A_MILLER_Z;
                    UartA.endTime = UartA.startTime + 8 * (9 * UartA.len + UartA.bitCount + 1) - 6;

                    if (UartA.bitCount >= 9) {                                    // if we decoded a full byte (including parity)
                        UartA.output[UartA.len++] = (UartA.shiftReg & 0xff);
                        UartA.parityBits <<= 1;                                   // make room for the parity bit
                        UartA.parityBits |= ((UartA.shiftReg >> 8) & 0x01);        // store parity bit
                        UartA.bitCount = 0;
                        UartA.shiftReg = 0;
                        if ((UartA.len & 0x0007) == 0) {                          // every 8 data bytes
                            UartA.parity[UartA.parityLen++] = UartA.parityBits;     // store 8 parity bits
                            UartA.parityBits = 0;
                        }
                    }
                }
            }
        } else {

            if (IsMillerModulationNibble2(UartA.fourBits >> UartA.syncBit)) {      // Modulation second half = Sequence X = logic "1"

                UartA.bitCount++;
                UartA.shiftReg = (UartA.shiftReg >> 1) | 0x100;                    // add a 1 to the shiftreg
                UartA.state = STATE_14A_MILLER_X;
                UartA.endTime = UartA.startTime + 8 * (9 * UartA.len + UartA.bitCount + 1) - 2;

                if (UartA.bitCount >= 9) {                                        // if we decoded a full byte (including parity)

                    UartA.output[UartA.len++] = (UartA.shiftReg & 0xff);
                    UartA.parityBits <<= 1;                                       // make room for the new parity bit
                    UartA.parityBits |= ((UartA.shiftReg >> 8) & 0x01);            // store parity bit
                    UartA.bitCount = 0;
                    UartA.shiftReg = 0;

                    if ((UartA.len & 0x0007) == 0) {                              // every 8 data bytes
                        UartA.parity[UartA.parityLen++] = UartA.parityBits;         // store 8 parity bits
                        UartA.parityBits = 0;
                    }
                }

            } else {                                                             // no modulation in both halves - Sequence Y

                if (UartA.state == STATE_14A_MILLER_Z || UartA.state == STATE_14A_MILLER_Y) {    // Y after logic "0" - End of Communication

                    UartA.state = STATE_14A_UNSYNCD;
                    UartA.bitCount--;                                             // last "0" was part of EOC sequence
                    UartA.shiftReg <<= 1;                                         // drop it

                    if (UartA.bitCount > 0) {                                     // if we decoded some bits
                        UartA.shiftReg >>= (9 - UartA.bitCount);                   // right align them
                        UartA.output[UartA.len++] = (UartA.shiftReg & 0xff);        // add last byte to the output
                        UartA.parityBits <<= 1;                                   // add a (void) parity bit
                        UartA.parityBits <<= (8 - (UartA.len & 0x0007));           // left align parity bits
                        UartA.parity[UartA.parityLen++] = UartA.parityBits;         // and store it
                        return true;
                    }

                    if (UartA.len & 0x0007) {                                     // there are some parity bits to store
                        UartA.parityBits <<= (8 - (UartA.len & 0x0007));           // left align remaining parity bits
                        UartA.parity[UartA.parityLen++] = UartA.parityBits;         // and store them
                    }

                    if (UartA.len) {
                        return true;                                             // we are finished with decoding the raw data sequence
                    } else {
                        Uart14aReset();                                             // Nothing received - start over
                        return false;
                    }
                }

                if (UartA.state == STATE_14A_START_OF_COMMUNICATION) {                // error - must not follow directly after SOC
                    Uart14aReset();
                } else {                                                         // a logic "0"

                    UartA.bitCount++;
                    UartA.shiftReg >>= 1;                                         // add a 0 to the shiftreg
                    UartA.state = STATE_14A_MILLER_Y;

                    if (UartA.bitCount >= 9) {                                    // if we decoded a full byte (including parity)

                        UartA.output[UartA.len++] = (UartA.shiftReg & 0xff);
                        UartA.parityBits <<= 1;                                   // make room for the parity bit
                        UartA.parityBits |= ((UartA.shiftReg >> 8) & 0x01);        // store parity bit
                        UartA.bitCount = 0;
                        UartA.shiftReg = 0;

                        // Every 8 data bytes, store 8 parity bits into a parity byte
                        if ((UartA.len & 0x0007) == 0) {                          // every 8 data bytes
                            UartA.parity[UartA.parityLen++] = UartA.parityBits;     // store 8 parity bits
                            UartA.parityBits = 0;
                        }
                    }
                }
            }
        }
    }
    return false;    // not finished yet, need more data
}

//=============================================================================
// ISO 14443 Type A - Manchester decoder
//=============================================================================
// Basics:
// This decoder is used when the PM3 acts as a reader.
// The tag will modulate the reader field by asserting different loads to it. As a consequence, the voltage
// at the reader antenna will be modulated as well. The FPGA detects the modulation for us and would deliver e.g. the following:
// ........ 0 0 1 1 1 1 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 .......
// The Manchester decoder needs to identify the following sequences:
// 4 ticks modulated followed by 4 ticks unmodulated:     Sequence D = 1 (also used as "start of communication")
// 4 ticks unmodulated followed by 4 ticks modulated:     Sequence E = 0
// 8 ticks unmodulated:                                   Sequence F = end of communication
// 8 ticks modulated:                                     A collision. Save the collision position and treat as Sequence D
// Note 1: the bitstream may start at any time. We therefore need to sync.
// Note 2: parameter offset is used to determine the position of the parity bits (required for the anticollision command only)
static tDemod14a DemA;

// Lookup-Table to decide if 4 raw bits are a modulation.
// We accept three or four "1" in any position
static const bool Mod_Manchester_LUT[] = {
    false, false, false, false, false, false, false, true,
    false, false, false, true,  false, true,  true,  true
};

#define IsManchesterModulationNibble1(b) (Mod_Manchester_LUT[(b & 0x00F0) >> 4])
#define IsManchesterModulationNibble2(b) (Mod_Manchester_LUT[(b & 0x000F)])

tDemod14a *GetDemod14a(void) {
    return &DemA;
}
void Demod14aReset(void) {
    DemA.state = DEMOD_14A_UNSYNCD;
    DemA.twoBits = 0xFFFF;              // buffer for 2 Bits
    DemA.highCnt = 0;
    DemA.bitCount = 0;
    DemA.collisionPos = 0;              // Position of collision bit
    DemA.syncBit = 0xFFFF;
    DemA.parityBits = 0;
    DemA.parityLen = 0;
    DemA.shiftReg = 0;                  // shiftreg to hold decoded data bits
    DemA.samples = 0;
    DemA.len = 0;                       // number of decoded data bytes
    DemA.startTime = 0;
    DemA.endTime = 0;
    DemA.samples = 0;
}

void Demod14aInit(uint8_t *d, uint16_t n, uint8_t *par) {
    // No ISO14443-A frame can be longer than MAX_FRAME_SIZE (FSD/FSC max out at 256 bytes),
    // while callers happily pass PM3_CMD_DATA_SIZE sized receive buffers
    DemA.output_len = MIN(n, MAX_FRAME_SIZE);
    DemA.output = d;
    DemA.parity = par;
    Demod14aReset();
}

// use parameter non_real_time to provide a timestamp. Set to 0 if the decoder should measure real time
static RAMFUNC int ManchesterDecodingEx(uint8_t bit, uint16_t offset, uint32_t non_real_time, bool no_parity) {
    const uint8_t frame_bits = no_parity ? 8 : 9;

    if (DemA.len == DemA.output_len) {
        // Flush last parity bits
        DemA.parityBits <<= (8 - (DemA.len & 0x0007));    // left align remaining parity bits
        DemA.parity[DemA.parityLen++] = DemA.parityBits; // and store them
        return true;
    }

    DemA.twoBits = (DemA.twoBits << 8) | bit;

    if (DemA.state == DEMOD_14A_UNSYNCD) {

        if (DemA.highCnt < 2) {                                            // wait for a stable unmodulated signal
            if (DemA.twoBits == 0x0000) {
                DemA.highCnt++;
            } else {
                DemA.highCnt = 0;
            }
        } else {
            DemA.syncBit = 0xFFFF;            // not set
            if ((DemA.twoBits & 0x7700) == 0x7000) DemA.syncBit = 7;
            else if ((DemA.twoBits & 0x3B80) == 0x3800) DemA.syncBit = 6;
            else if ((DemA.twoBits & 0x1DC0) == 0x1C00) DemA.syncBit = 5;
            else if ((DemA.twoBits & 0x0EE0) == 0x0E00) DemA.syncBit = 4;
            else if ((DemA.twoBits & 0x0770) == 0x0700) DemA.syncBit = 3;
            else if ((DemA.twoBits & 0x03B8) == 0x0380) DemA.syncBit = 2;
            else if ((DemA.twoBits & 0x01DC) == 0x01C0) DemA.syncBit = 1;
            else if ((DemA.twoBits & 0x00EE) == 0x00E0) DemA.syncBit = 0;
            if (DemA.syncBit != 0xFFFF) {
                DemA.startTime = non_real_time ? non_real_time : (GetCountSspClk() & 0xfffffff8);
                DemA.startTime -= DemA.syncBit;
                DemA.bitCount = offset;            // number of decoded data bits
                DemA.state = DEMOD_14A_MANCHESTER_DATA;
            }
        }
    } else {

        if (IsManchesterModulationNibble1(DemA.twoBits >> DemA.syncBit)) {      // modulation in first half
            if (IsManchesterModulationNibble2(DemA.twoBits >> DemA.syncBit)) {  // ... and in second half = collision
                if (DemA.collisionPos == 0) {
                    DemA.collisionPos = (DemA.len << 3) + DemA.bitCount;
                }
            }                                                           // modulation in first half only - Sequence D = 1
            DemA.bitCount++;
            DemA.shiftReg = (DemA.shiftReg >> 1) | 0x100;             // in both cases, add a 1 to the shiftreg
            if (DemA.bitCount == frame_bits) {                                  // if we decoded a full byte (including parity)
                DemA.output[DemA.len++] = ((DemA.shiftReg >> (no_parity ? 1 : 0)) & 0xff);
                DemA.parityBits <<= 1;                                 // make room for the parity bit
                DemA.parityBits |= ((DemA.shiftReg >> 8) & 0x01);     // store parity bit
                DemA.bitCount = 0;
                DemA.shiftReg = 0;
                if ((DemA.len & 0x0007) == 0) {                        // every 8 data bytes
                    DemA.parity[DemA.parityLen++] = DemA.parityBits; // store 8 parity bits
                    DemA.parityBits = 0;
                }
            }
            DemA.endTime = DemA.startTime + 8 * (frame_bits * DemA.len + DemA.bitCount + 1) - 4;
        } else {                                                        // no modulation in first half
            if (IsManchesterModulationNibble2(DemA.twoBits >> DemA.syncBit)) {    // and modulation in second half = Sequence E = 0
                DemA.bitCount++;
                DemA.shiftReg = (DemA.shiftReg >> 1);                 // add a 0 to the shiftreg
                if (DemA.bitCount >= frame_bits) {                              // if we decoded a full byte (including parity)
                    DemA.output[DemA.len++] = ((DemA.shiftReg >> (no_parity ? 1 : 0)) & 0xff);
                    DemA.parityBits <<= 1;                             // make room for the new parity bit
                    DemA.parityBits |= ((DemA.shiftReg >> 8) & 0x01); // store parity bit
                    DemA.bitCount = 0;
                    DemA.shiftReg = 0;
                    if ((DemA.len & 0x0007) == 0) {                    // every 8 data bytes
                        DemA.parity[DemA.parityLen++] = DemA.parityBits;    // store 8 parity bits1
                        DemA.parityBits = 0;
                    }
                }
                DemA.endTime = DemA.startTime + 8 * (frame_bits * DemA.len + DemA.bitCount + 1);
            } else {                                                    // no modulation in both halves - End of communication

                if (DemA.bitCount > 0) {                               // there are some remaining data bits
                    DemA.shiftReg >>= (9 - DemA.bitCount);            // right align the decoded bits
                    DemA.output[DemA.len++] = (DemA.shiftReg & 0xff);  // and add them to the output
                    DemA.parityBits <<= 1;                             // add a (void) parity bit
                    DemA.parityBits <<= (8 - (DemA.len & 0x0007));    // left align remaining parity bits
                    DemA.parity[DemA.parityLen++] = DemA.parityBits; // and store them
                    return true;
                } else if (DemA.len & 0x0007) {                        // there are some parity bits to store
                    DemA.parityBits <<= (8 - (DemA.len & 0x0007));    // left align remaining parity bits
                    DemA.parity[DemA.parityLen++] = DemA.parityBits; // and store them
                }

                if (DemA.len) {
                    return true;                                        // we are finished with decoding the raw data sequence
                } else {                                                // nothing received. Start over
                    Demod14aReset();
                }
            }
        }
    }
    return false;    // not finished yet, need more data
}


RAMFUNC int ManchesterDecoding(uint8_t bit, uint16_t offset, uint32_t non_real_time) {
    return ManchesterDecodingEx(bit, offset, non_real_time, false);
}

// Thinfilm, Kovio mangles ISO14443A in the way that they don't use start bit nor parity bits.
// non_real_time is the sample count to timestamp with when called from a DMA sniff
// loop, where GetCountSspClk() has already run on past the frame.  0 = read the clock.
RAMFUNC int ManchesterDecoding_Thinfilm(uint8_t bit, uint32_t non_real_time) {

    if (DemA.len == DemA.output_len) {
        // Flush last parity bits.  Thinfilm has no parity bits and passes a NULL buffer
        if (DemA.parity != NULL) {
            DemA.parityBits <<= (8 - (DemA.len & 0x0007));    // left align remaining parity bits
            DemA.parity[DemA.parityLen++] = DemA.parityBits; // and store them
        }
        return true;
    }

    DemA.twoBits = (DemA.twoBits << 8) | bit;

    if (DemA.state == DEMOD_14A_UNSYNCD) {

        if (DemA.highCnt < 2) {                                            // wait for a stable unmodulated signal

            if (DemA.twoBits == 0x0000) {
                DemA.highCnt++;
            } else {
                DemA.highCnt = 0;
            }

        } else {
            DemA.syncBit = 0xFFFF;            // not set
            if ((DemA.twoBits & 0x7700) == 0x7000) DemA.syncBit = 7;
            else if ((DemA.twoBits & 0x3B80) == 0x3800) DemA.syncBit = 6;
            else if ((DemA.twoBits & 0x1DC0) == 0x1C00) DemA.syncBit = 5;
            else if ((DemA.twoBits & 0x0EE0) == 0x0E00) DemA.syncBit = 4;
            else if ((DemA.twoBits & 0x0770) == 0x0700) DemA.syncBit = 3;
            else if ((DemA.twoBits & 0x03B8) == 0x0380) DemA.syncBit = 2;
            else if ((DemA.twoBits & 0x01DC) == 0x01C0) DemA.syncBit = 1;
            else if ((DemA.twoBits & 0x00EE) == 0x00E0) DemA.syncBit = 0;

            if (DemA.syncBit != 0xFFFF) {
                DemA.startTime = non_real_time ? non_real_time : (GetCountSspClk() & 0xfffffff8);
                DemA.startTime -= DemA.syncBit;
                DemA.bitCount = 1;            // number of decoded data bits
                DemA.shiftReg = 1;
                DemA.state = DEMOD_14A_MANCHESTER_DATA;
            }
        }

    } else {

        if (IsManchesterModulationNibble1(DemA.twoBits >> DemA.syncBit)) {      // modulation in first half

            if (IsManchesterModulationNibble2(DemA.twoBits >> DemA.syncBit)) {  // ... and in second half = collision
                if (DemA.collisionPos == 0) {
                    DemA.collisionPos = (DemA.len << 3) + DemA.bitCount;
                }
            }                                                           // modulation in first half only - Sequence D = 1
            DemA.bitCount++;
            DemA.shiftReg = (DemA.shiftReg << 1) | 0x1;             // in both cases, add a 1 to the shiftreg

            if (DemA.bitCount == 8) {                                  // if we decoded a full byte
                DemA.output[DemA.len++] = (DemA.shiftReg & 0xFF);
                DemA.bitCount = 0;
                DemA.shiftReg = 0;
            }

            DemA.endTime = DemA.startTime + 8 * (8 * DemA.len + DemA.bitCount + 1) - 4;

        } else {                                                        // no modulation in first half

            if (IsManchesterModulationNibble2(DemA.twoBits >> DemA.syncBit)) {    // and modulation in second half = Sequence E = 0
                DemA.bitCount++;
                DemA.shiftReg = (DemA.shiftReg << 1);                 // add a 0 to the shiftreg
                if (DemA.bitCount >= 8) {                              // if we decoded a full byte
                    DemA.output[DemA.len++] = (DemA.shiftReg & 0xFF);
                    DemA.bitCount = 0;
                    DemA.shiftReg = 0;
                }
                DemA.endTime = DemA.startTime + 8 * (8 * DemA.len + DemA.bitCount + 1);

            } else {                                                    // no modulation in both halves - End of communication

                if (DemA.bitCount) {                               // there are some remaining data bits
                    DemA.shiftReg <<= (8 - DemA.bitCount);            // left align the decoded bits
                    DemA.output[DemA.len++] = DemA.shiftReg & 0xFF;  // and add them to the output
                    return true;
                }

                if (DemA.len) {
                    return true;                                        // we are finished with decoding the raw data sequence
                } else {                                                // nothing received. Start over
                    Demod14aReset();
                }
            }
        }
    }
    return false;    // not finished yet, need more data
}


#define SNIFF14AB_NONE    0
#define SNIFF14AB_A       1
#define SNIFF14AB_B       2
#define SNIFF14AB_C       3     // FeliCa, felica_sniff.c

// carrier cycles
#define SNIFF14AB_WORD    64
#define SNIFF14AB_ETU     128
// the answer to a PPS or an ATTRIB is over by then, words after the command. The reader's next command is not there yet
#define SNIFF14AB_NEGO_A  94
#define SNIFF14AB_NEGO_B  195
#define SNIFF14AB_ANSWER  17    // words after the reader, no card answers before
#define SNIFF14AB_TAG_A_DELAY (3 + 14 + 8)  // as DELAY_TAG_AIR2ARM_AS_SNIFFER in iso14443a.c

// Two or more type A cards answer bit for bit in step. Where they differ the bit is modulated
// in both halves, that is all there is to tell them apart
#define SNIFF14AB_COLL_BYTES  8     // ATQA, UID + BCC
#define SNIFF14AB_COLL_MAX    24    // answers kept for the report

// Type A card at 106 kbit/s, from the amplitude of its subcarrier in slots of 16 carrier
// cycles, 8 a bit. A bit is a 1 with the subcarrier in its first half, a 0 in the second:
// the halves are weighed against each other, so the level of the signal does not matter.
#define SOFT_RING 16
typedef struct {
    uint16_t ring[SOFT_RING];   // amplitudes, newest at (slot - 1)
    uint32_t slot;              // slots so far
    uint16_t learned;           // slots since the reader went quiet
    uint16_t noise;             // strongest of the first of them
    uint8_t state;              // 0 learning, 1 waiting, 2 bits
    uint32_t next;              // the slot where the current bit ends
    uint32_t start;             // the slot where the start bit began
    uint16_t level;             // running level of a modulated half
    int16_t drift;              // of the mid bit edge
    uint16_t bits;
    uint16_t shift;
    uint8_t par;
    uint16_t len;
    uint8_t rest;               // bits of an incomplete last byte
    uint8_t *output;
    uint8_t *parity;
} sniff14ab_soft_t;

typedef struct {
    uint32_t time;
    uint8_t len;
    uint8_t data[SNIFF14AB_COLL_BYTES];     // as logged, a collided bit reads 1
    uint8_t mask[SNIFF14AB_COLL_BYTES];     // the collided bits
} sniff14ab_coll_t;

// Type B characters above 106 kbit/s, from bits. SOF, characters of start bit, 8 bits LSB first
// and stop bit, EOF: ten zeros. The FPGA times the characters one by one and leaves out the high
// level between them
typedef struct {
    uint8_t *output;
    uint16_t len;
    uint16_t shift;
    uint8_t bits;
    uint8_t quiet;      // words without a bit
    uint8_t state;      // 0 before the SOF, 3 characters
    uint32_t first;     // the first bit of this character
    uint32_t start;     // that of the SOF
    uint32_t last;      // the last bit
} sniff14ab_hbr_b_t;

// Type B reader at 106 kbit/s, 4 samples a bit
typedef struct {
    enum {
        UB_IDLE,
        UB_SOF_LOW,
        UB_GAP,             // SOF high, EGT
        UB_CHAR,
        UB_EOF
    } state;
    uint8_t pos;            // samples of the current bit
    uint8_t bits;
    uint16_t shift;
    uint32_t start;         // sample the SOF began at
    uint16_t len;
    uint8_t *output;
} sniff14ab_ub_t;

static struct {
    uint32_t words;             // periods of 64 carrier cycles
    sniff14ab_soft_t sa;
    sniff14ab_ub_t ub;
    uint8_t rate_tag;           // 0 = 106, 1 = 212, 2 = 424, 3 = 848 kbit/s
    uint8_t rate_rdr;
    bool have_first;            // the first of two words is in s_ab.first
    uint16_t first;
    int16_t nego;               // rates asked for: bits 3:2 reader, 1:0 card, -1 none
    uint8_t nego_id;            // PPSS or CID the card has to answer with
    uint32_t nego_at;           // word they were asked for at
    bool guess;                 // in use, but the card's answer did not come through and nothing proved them yet
    uint32_t guesses;
    uint32_t guess_wrong;
    bool nego_set;              // send them to the FPGA
    bool hbr_seen;              // the FPGA uses them
    uint8_t lv_n;               // level symbols to come
    uint8_t lv;
    uint32_t lv_cnt[2];         // answers with a level, type A and B
    uint32_t lv_sum[2];
    uint32_t lv_min[2];
    uint32_t lv_max[2];
    uint32_t lv_told[2];        // lv_cnt and lv_sum at the last live packet
    uint32_t lv_sum_told[2];
    uint8_t idle;               // words since the reader sent
    uint32_t waits;             // times a card could answer
    uint32_t waits_pinned;      // and the ADC was at its rail
    uint32_t rate_changes;
    sniff14ab_hbr_b_t rx;       // type B reader
    sniff14ab_hbr_b_t tx;       // type B card
    miller_fast_t mh;           // type A reader
    tBpskHbr bh;                // type A card
    uint32_t fragments;     // of cards, too short for a frame: noise before an answer (EMD)
    uint32_t frames_a;
    uint32_t frames_b;
    uint32_t switches;
    uint32_t ignored;       // reader frames of the type not selected
    uint32_t collisions;    // type A answers with bits modulated in both halves
    sniff14ab_coll_t coll[SNIFF14AB_COLL_MAX];
    uint8_t mask[SNIFF14AB_COLL_BYTES];     // of the answer being received
    uint16_t prev;          // word before this one
    felica_sniff_t fel;
    uint8_t type;
    bool tag_active;
    bool reader_a_active;
    bool reader_b_active;
} s_ab;

// is a type A half bit modulated, the rule of the decoder: three or four of four samples
static bool sniff14ab_half(uint32_t v) {
    v &= 0x0F;
    return v == 0x07 || v == 0x0B || v == 0x0D || v == 0x0E || v == 0x0F;
}

// position: of the bit just decoded, before it went in
static void sniff14ab_note_collision(const tDemod14a *da, uint16_t pos_byte, uint16_t pos_bit) {
    if (pos_byte >= SNIFF14AB_COLL_BYTES || pos_bit > 7) {
        return;     // the parity bit collides too, no news
    }
    uint32_t v = da->twoBits >> da->syncBit;
    if (sniff14ab_half(v >> 4) && sniff14ab_half(v)) {
        s_ab.mask[pos_byte] |= (1 << pos_bit);
    }
}

static void sniff14ab_store_collision(const uint8_t *data, uint16_t len, uint32_t time) {
    uint8_t any = 0;
    for (uint8_t i = 0; i < SNIFF14AB_COLL_BYTES; i++) {
        any |= s_ab.mask[i];
    }
    if (any) {
        if (s_ab.collisions < SNIFF14AB_COLL_MAX) {
            sniff14ab_coll_t *c = &s_ab.coll[s_ab.collisions];
            c->time = time;
            c->len = MIN(len, SNIFF14AB_COLL_BYTES);
            memcpy(c->data, data, c->len);
            memcpy(c->mask, s_ab.mask, sizeof(c->mask));
        }
        s_ab.collisions++;
    }
}

static void sniff14ab_print_collisions(void) {
    for (uint32_t i = 0; i < MIN(s_ab.collisions, SNIFF14AB_COLL_MAX); i++) {
        const sniff14ab_coll_t *c = &s_ab.coll[i];
        uint8_t zero[SNIFF14AB_COLL_BYTES] = {0};
        uint8_t bits = 0;
        for (uint8_t j = 0; j < c->len; j++) {
            zero[j] = c->data[j] & ~c->mask[j];
            for (uint8_t k = 0; k < 8; k++) {
                bits += (c->mask[j] >> k) & 1;
            }
        }
        Dbprintf("  Collision at %u, %u bits differ", c->time, bits);
        Dbprintf("    all 1.. %*D", c->len, c->data, " ");
        Dbprintf("    all 0.. %*D", c->len, zero, " ");
        Dbprintf("    mask... %*D", c->len, c->mask, " ");
    }
}

static void sniff14ab_hbr_b_reset(sniff14ab_hbr_b_t *h) {
    h->len = 0;
    h->shift = 0;
    h->bits = 0;
    h->quiet = 0;
    h->state = 0;
}

static void sniff14ab_hbr_reset(void) {
    sniff14ab_hbr_b_reset(&s_ab.rx);
    sniff14ab_hbr_b_reset(&s_ab.tx);
    MillerFastReset(&s_ab.mh);
    BpskHbrReset(&s_ab.bh);
}

// back to 106 kbit/s. The FPGA does so by itself on a polling command
static void sniff14ab_rate_106(void) {
    if (s_ab.rate_tag || s_ab.rate_rdr) {
        sniff14ab_hbr_reset();
    }
    s_ab.rate_tag = 0;
    s_ab.rate_rdr = 0;
    s_ab.hbr_seen = false;
    s_ab.nego = -1;
    s_ab.guess = false;
    s_ab.nego_set = false;
}

// one bit that ended at t, true when a frame is complete
static RAMFUNC bool sniff14ab_hbr_b_bit(sniff14ab_hbr_b_t *h, uint8_t bit, uint32_t t) {
    h->quiet = 0;
    h->last = t;
    if (h->bits == 0) {
        h->first = t;
    }
    h->shift = (h->shift >> 1) | (bit ? 0x200 : 0);
    if (++h->bits < 10) {
        return false;
    }

    uint16_t c = h->shift;
    h->bits = 0;
    h->shift = 0;

    if (c == 0) {
        if (h->state == 3 && h->len) {
            h->state = 0;
            return true;                // EOF
        }
        h->state = 3;                   // SOF
        h->start = h->first;
        h->len = 0;
        return false;
    }
    if (h->state != 3 || (c & 0x200) == 0 || (c & 0x001)) {
        h->state = 0;                   // no character
        h->len = 0;
        return false;
    }
    if (h->len < MAX_FRAME_SIZE) {
        h->output[h->len++] = (c >> 1) & 0xFF;
    }
    return false;
}

// the bits of a word: a 1, then up to 5 bits, right aligned
static uint8_t sniff14ab_bits(uint8_t q) {
    uint8_t n = 5;
    while (n && (q & (1 << n)) == 0) {
        n--;
    }
    return n;
}

static void sniff14ab_select(uint8_t type) {
    // every polling command comes at 106 kbit/s, both sides start over
    sniff14ab_rate_106();
    if (type != s_ab.type) {
        s_ab.type = type;
        s_ab.switches++;
    }
    s_ab.tag_active = false;
    Demod14aReset();
}

// Watch for the bit rates being negotiated: a PPS (type A) or an ATTRIB (type B), and its answer
static void sniff14ab_nego_reader(const uint8_t *d, uint16_t len, uint8_t type) {
    s_ab.nego = -1;
    s_ab.nego_at = s_ab.words;
    if (type == SNIFF14AB_A) {
        // PPSS, PPS0 with PPS1 following, PPS1: DSI (card) and DRI (reader)
        if (len == 5 && (d[0] & 0xF0) == ISO14443A_CMD_PPS && d[1] == 0x11 && check_crc(CRC_14443_A, d, len)) {
            s_ab.nego = ((d[2] & 0x03) << 2) | ((d[2] >> 2) & 0x03);
            s_ab.nego_id = d[0];
        }
    } else if (len >= 11 && d[0] == ISO14443B_ATTRIB && check_crc(CRC_14443_B, d, len)) {
        // Param 2: b8 b7 card to reader, b6 b5 reader to card. Param 4: CID
        s_ab.nego = (((d[6] >> 4) & 0x03) << 2) | (d[6] >> 6);
        s_ab.nego_id = d[8] & 0x0F;
    }
}

static void sniff14ab_nego_use(bool guess) {
    s_ab.rate_rdr = (s_ab.nego >> 2) & 0x03;
    s_ab.rate_tag = s_ab.nego & 0x03;
    s_ab.nego = -1;
    s_ab.nego_set = true;
    s_ab.hbr_seen = false;
    s_ab.guess = guess;
    s_ab.guesses += guess;
    s_ab.rate_changes++;
    sniff14ab_hbr_reset();
    MillerFastSetRate(&s_ab.mh, s_ab.rate_rdr);
}

// A reader frame at 106 while a higher rate is set. If that was a guess and the frame is a good one, the card
// refused the change: true, back to 106
static bool sniff14ab_guess_wrong(const uint8_t *d, uint16_t len, uint8_t type) {
    if (s_ab.guess == false || s_ab.rate_rdr == 0 || type != s_ab.type || len < 3 ||
            check_crc((type == SNIFF14AB_A) ? CRC_14443_A : CRC_14443_B, d, len) == false) {
        return false;
    }
    sniff14ab_rate_106();
    s_ab.nego_set = true;
    s_ab.guess_wrong++;
    return true;
}

static void sniff14ab_nego_card(const uint8_t *d, uint16_t len, uint8_t type) {
    // a broken frame may be noise of the card, the answer still comes
    if (s_ab.nego < 0 || len < 3 || check_crc((type == SNIFF14AB_A) ? CRC_14443_A : CRC_14443_B, d, len) == false) {
        return;
    }
    bool ok;
    if (type == SNIFF14AB_A) {
        ok = (len == 3) && (d[0] == s_ab.nego_id);
    } else {
        ok = ((d[0] & 0x0F) == s_ab.nego_id);
    }
    if (ok && s_ab.nego) {
        sniff14ab_nego_use(false);
    }
    s_ab.nego = -1;
}

static void sniff14ab_guess_right(const uint8_t *d, uint16_t len, CrcType_t crc) {
    if (s_ab.guess && len > 2 && check_crc(crc, d, len)) {
        s_ab.guess = false;
    }
}

static void sniff14ab_ub_reset(void) {
    s_ab.ub.state = UB_IDLE;
    s_ab.ub.len = 0;
}

// One sample of the type B reader, t: its number. True when a frame is complete
static RAMFUNC bool sniff14ab_ub_sample(uint8_t bit, uint32_t t) {
    sniff14ab_ub_t *u = &s_ab.ub;

    switch (u->state) {
        case UB_IDLE:
            if (bit == 0) {
                u->state = UB_SOF_LOW;
                u->start = t;
            }
            return false;

        case UB_SOF_LOW: {
            const uint32_t low = t - u->start;
            if (bit) {
                // 10 to 11 etu, the slicer moves the edges a little
                u->state = (low >= 37 && low <= 48) ? UB_GAP : UB_IDLE;
                u->pos = 0;
                u->len = 0;
            } else if (low > 50) {
                u->state = UB_IDLE;
            }
            return false;
        }

        case UB_GAP:
            if (bit) {
                // SOF high 2 to 3 etu, EGT up to 6
                if (++u->pos > 27) {
                    u->state = UB_IDLE;
                }
            } else {
                u->state = UB_CHAR;
                u->pos = 0;
                u->bits = 0;
                u->shift = 0;
            }
            return false;

        case UB_EOF:
            // to the end of the low, the times count from there. 10 to 11 etu, 9.5 are over
            if (bit || ++u->pos == 8) {
                u->state = UB_IDLE;
                return true;
            }
            return false;

        default:
            break;
    }

    if (++u->pos == 2) {
        u->shift = (u->shift >> 1) | (bit ? 0x200 : 0);
        u->bits++;
    }
    u->pos &= 3;
    if (u->bits < 10) {
        return false;
    }

    if ((u->shift & 0x200) && (u->shift & 0x001) == 0) {
        if (u->len < MAX_FRAME_SIZE) {
            u->output[u->len++] = (u->shift >> 1) & 0xFF;
        }
        u->state = UB_GAP;
        u->pos = 0;
        return false;
    }
    u->state = UB_IDLE;
    if (u->shift == 0) {
        if (u->len) {
            u->state = UB_EOF;
            u->pos = 0;
            return false;
        }
        // the first character cannot be one: a step of the field was taken for the SOF, this is it
        u->state = UB_SOF_LOW;
        u->start = t - 38;
    }
    return false;
}

static bool sniff14ab_is_poll_a(const tUart14a *ua) {
    if (ua->len == 1) {
        return (ua->bitCount == 7) && (ua->output[0] == ISO14443A_CMD_REQA || ua->output[0] == ISO14443A_CMD_WUPA);
    }
    return (ua->len > 2) && (ua->output[0] == ECP_HEADER) && check_crc(CRC_14443_A, ua->output, ua->len);
}

static bool sniff14ab_is_poll_b(const uint8_t *d, int len) {
    return (len > 2) && (d[0] == ISO14443B_REQB || d[0] == ECP_HEADER) && check_crc(CRC_14443_B, d, len);
}

// a type B reader sample, half: which of the two in the word. Returns false when the trace is full
// A type B frame of the reader began, with a whole SOF: its characters look like an ACK / NAK of a card
static RAMFUNC bool sniff14ab_no_ack(uint16_t len) {
    return len == 1 && s_ab.ub.state >= UB_GAP;
}

static RAMFUNC bool sniff14ab_reader_b(uint8_t bit, uint32_t half) {
    sniff14ab_ub_t *u = &s_ab.ub;
    const uint32_t t = s_ab.words * 2 + half;
    if (sniff14ab_ub_sample(bit, t) == false) {
        return true;
    }

    bool res = true;
    if (sniff14ab_is_poll_b(u->output, u->len)) {
        // also ends a card answer that never finished
        sniff14ab_select(SNIFF14AB_B);
    }

    sniff14ab_guess_wrong(u->output, u->len, SNIFF14AB_B);
    if (s_ab.type == SNIFF14AB_B && s_ab.tag_active == false && s_ab.rate_rdr == 0) {
        res = LogTrace(u->output, u->len, u->start * (SNIFF14AB_WORD / 2), t * (SNIFF14AB_WORD / 2), NULL, true);
        s_ab.frames_b++;
        sniff14ab_nego_reader(u->output, u->len, SNIFF14AB_B);
    } else {
        s_ab.ignored++;
    }
    sniff14ab_ub_reset();
    return res;
}

// The second word of a period, above 106 kbit/s. Returns false when the trace is full.
// Also the card side of a type B word at 106. Sets *tag, the modulation of a type A card at 106
static RAMFUNC bool sniff14ab_word_hbr(uint16_t w2, bool type_b, uint8_t *tag) {

    bool res = true;
    const uint32_t t = s_ab.words * SNIFF14AB_WORD;

    if (type_b) {

        const uint32_t etu_rdr = SNIFF14AB_ETU >> s_ab.rate_rdr;
        const uint32_t etu_tag = SNIFF14AB_ETU >> s_ab.rate_tag;

        if (s_ab.rate_rdr) {
            uint8_t q = w2 >> 10;
            uint8_t n = sniff14ab_bits(q);
            bool done = false;
            for (int i = n - 1; i >= 0; i--) {
                done |= sniff14ab_hbr_b_bit(&s_ab.rx, (q >> i) & 1, t + SNIFF14AB_WORD - i * etu_rdr);
            }
            // characters come back to back or a few etu apart: a long gap loses the frame
            if (n == 0 && s_ab.rx.quiet < 32 && ++s_ab.rx.quiet == 32) {
                sniff14ab_hbr_b_reset(&s_ab.rx);
            }
            if (done) {
                res &= LogTrace(s_ab.rx.output, s_ab.rx.len, s_ab.rx.start - etu_rdr, t + SNIFF14AB_WORD, NULL, true);
                sniff14ab_guess_right(s_ab.rx.output, s_ab.rx.len, CRC_14443_B);
                s_ab.frames_b++;
                s_ab.tag_active = false;
                sniff14ab_hbr_b_reset(&s_ab.rx);
                sniff14ab_hbr_b_reset(&s_ab.tx);
            }
        }

        {
            uint8_t q = w2 & 0x3F;
            uint8_t n = sniff14ab_bits(q);
            bool done = false;
            bool cut = false;
            for (int i = n - 1; i >= 0 && done == false; i--) {
                done = sniff14ab_hbr_b_bit(&s_ab.tx, (q >> i) & 1, t + SNIFF14AB_WORD - i * etu_tag);
            }
            if (n == 0 && (s_ab.tx.state || s_ab.tx.bits) && ++s_ab.tx.quiet == 14) {
                // the subcarrier went off without an EOF
                done = (s_ab.tx.state == 3 && s_ab.tx.len > 0);
                cut = done;
                if (done == false) {
                    s_ab.fragments++;
                    sniff14ab_hbr_b_reset(&s_ab.tx);
                }
            }
            if (done) {
                res &= LogTrace(s_ab.tx.output, s_ab.tx.len, s_ab.tx.start - etu_tag, cut ? s_ab.tx.last : t + SNIFF14AB_WORD, NULL, false);
                s_ab.frames_b++;
                sniff14ab_nego_card(s_ab.tx.output, s_ab.tx.len, SNIFF14AB_B);
                sniff14ab_hbr_b_reset(&s_ab.tx);
            }
        }

    } else {

        const bool slot8 = (s_ab.rate_rdr == 3);
        const uint8_t lv = w2 >> 8;

        if (s_ab.tag_active) {
            // a card answers at 106, its subcarrier is no reader
            MillerFastReset(&s_ab.mh);
        } else if (s_ab.rate_rdr && s_ab.bh.state == 0) {
            bool done;
            if (slot8) {
                done = MillerFastDecode(&s_ab.mh, lv >> 4, t, 8);
                if (done == false) {
                    done = MillerFastDecode(&s_ab.mh, lv & 0x0F, t + 32, 8);
                }
            } else {
                done = MillerFastDecode(&s_ab.mh, lv & 0x0F, t, 16);
            }
            if (done) {
                uint32_t ls, le;
                MillerFastTimes(&s_ab.mh, &ls, &le);
                sniff14ab_guess_right(s_ab.mh.output, s_ab.mh.len, CRC_14443_A);
                res &= LogTrace(s_ab.mh.output, s_ab.mh.len, ls, le, s_ab.mh.parity, true);
                s_ab.frames_a++;
                MillerFastReset(&s_ab.mh);
                BpskHbrReset(&s_ab.bh);
                Demod14aReset();
            }
        }

        if (s_ab.rate_tag == 0) {
            *tag = w2 & 0x0F;
        } else if (s_ab.mh.active == false) {
            uint8_t q = w2 & 0x3F;
            int n = sniff14ab_bits(q);
            // the decoder takes up to two bits at a time, {valid, bit, valid, bit}
            do {
                uint8_t nib = 0;
                if (n > 0) {
                    nib = 0x08 | (((q >> (n - 1)) & 1) << 2);
                }
                if (n > 1) {
                    nib |= 0x02 | ((q >> (n - 2)) & 1);
                }
                n -= 2;
                if (BpskHbrDecode(&s_ab.bh, nib, t, 16)) {
                    uint32_t ls, le;
                    BpskHbrAirTimes(&s_ab.bh, s_ab.rate_tag, &ls, &le);
                    // the words count from another point here, by simulation
                    static const uint8_t late[4] = {0, 92, 38, 46};
                    ls += late[s_ab.rate_tag];
                    le += late[s_ab.rate_tag];
                    res &= LogTrace(s_ab.bh.output, s_ab.bh.len, ls, le, s_ab.bh.parity, false);
                    s_ab.frames_a++;
                    BpskHbrReset(&s_ab.bh);
                    MillerFastReset(&s_ab.mh);
                }
            } while (n > 0);
        }
    }
    return res;
}

// the reader sends: the next slots teach the noise again
static void sniff14ab_soft_reset(void) {
    s_ab.sa.state = 0;
    s_ab.sa.learned = 0;
    s_ab.sa.noise = 0;
}

static void sniff14ab_soft_begin(uint32_t first) {
    sniff14ab_soft_t *a = &s_ab.sa;
    a->state = 2;
    a->start = first;
    a->next = first + 16;       // the start bit is taken for granted
    a->bits = 0;
    a->shift = 0;
    a->par = 0;
    a->len = 0;
    a->rest = 0;
    a->drift = 0;
    memset(s_ab.mask, 0, sizeof(s_ab.mask));
}

#define SOFT(n) (a->ring[(n) & (SOFT_RING - 1)])

// one slot, true when an answer is complete
static RAMFUNC bool sniff14ab_soft_slot(uint8_t amp) {
    // 16 * sqrt(2) ^ n
    static const uint16_t lin[16] = {16, 23, 32, 45, 64, 91, 128, 181, 256, 362, 512, 724, 1024, 1448, 2048, 2896};
    sniff14ab_soft_t *a = &s_ab.sa;
    const uint16_t v = lin[amp];
    SOFT(a->slot) = v;
    const uint32_t n = a->slot++;       // this one

    if (a->state == 0) {
        // no answer within 1172 cycles of the last pause, the reader is active for 256 after it
        a->noise = MAX(a->noise, v);
        // what is left of the pauses fades meanwhile
        if (a->learned == 24) {
            a->noise = 0;
        }
        if (++a->learned >= 46) {
            a->state = 1;
        }
        return false;
    }

    if (a->state == 1) {
        // the start bit: four slots with the subcarrier, then four without
        if (a->learned < 0xFFF0) {
            a->learned++;
        }
        const uint32_t on = SOFT(n - 7) + SOFT(n - 6) + SOFT(n - 5) + SOFT(n - 4);
        const uint32_t off = SOFT(n - 3) + SOFT(n - 2) + SOFT(n - 1) + v;
        const uint32_t before = SOFT(n - 8) + SOFT(n - 9);
        // a 0 follows with its second half on, a 1 with its first: slot n may be either edge
        if (on < 4 * 45 || on < 6 * a->noise || 2 * off > on || 4 * before > on) {
            return false;
        }
        // the grid: the first slot can be the tail of an edge, then the one after the fourth holds the rest of it
        uint32_t first = n - 7;
        if (SOFT(n - 3) > SOFT(n - 7)) {
            first++;
        }
        a->level = on;
        sniff14ab_soft_begin(first);
        return false;
    }

    // a bit is judged with one slot to spare, for the drift
    if (n < a->next) {
        return false;
    }
    const uint32_t b = a->next - 8;
    const uint32_t h1 = SOFT(b) + SOFT(b + 1) + SOFT(b + 2) + SOFT(b + 3);
    const uint32_t h2 = SOFT(b + 4) + SOFT(b + 5) + SOFT(b + 6) + SOFT(b + 7);
    const uint32_t hi = MAX(h1, h2);
    const uint32_t lo = MIN(h1, h2);

    if (3 * hi < a->level) {
        // no subcarrier in either half
        a->state = 1;
        a->rest = a->bits;
        if (a->bits) {
            if (a->len < MAX_FRAME_SIZE) {
                a->output[a->len++] = (a->shift >> (9 - a->bits)) & 0xFF;
                a->par <<= 1;
                a->bits = 0;
                a->parity[(a->len - 1) >> 3] = a->par << ((8 - (a->len & 7)) & 7);
            }
        } else if (a->len & 7) {
            a->parity[a->len >> 3] = a->par << (8 - (a->len & 7));
        }
        // 1 .. 3 bits are noise, an ACK has 4
        const bool frame = a->len > 1 || a->rest > 3 || (a->len == 1 && a->rest == 0);
        s_ab.fragments += (frame == false);
        return frame;
    }

    // both halves: two cards that differ here. A second card a third as strong still shows
    const bool both = (3 * lo > 2 * hi);
    const bool one = both || (h1 > h2);
    if (both && a->bits < 8 && a->len < SNIFF14AB_COLL_BYTES) {
        s_ab.mask[a->len] |= (1 << a->bits);
    }
    a->level += ((int32_t)hi - a->level) / 8;

    a->shift = (a->shift >> 1) | (one ? 0x100 : 0);
    if (++a->bits == 9) {
        if (a->len < MAX_FRAME_SIZE) {
            a->output[a->len++] = a->shift & 0xFF;
            a->par = (a->par << 1) | (a->shift >> 8);
            if ((a->len & 7) == 0) {
                a->parity[(a->len >> 3) - 1] = a->par;
                a->par = 0;
            }
        }
        a->bits = 0;
        a->shift = 0;
    }

    // the edge in the middle of the bit: early when it shows in the slot before, late in the one after
    if (both == false) {
        int32_t e = one ? (int32_t)SOFT(b + 2) - SOFT(b + 3) - SOFT(b + 4)
                    : (int32_t)SOFT(b + 3) + SOFT(b + 4) - SOFT(b + 5);
        // in parts of a slot, 64 is a whole one
        e = (e * 256) / (int32_t)(hi + 1);
        a->drift += (e - a->drift) / 8;
        if (a->drift > 40) {
            a->next--;
            a->drift -= 64;
        } else if (a->drift < -40) {
            a->next++;
            a->drift += 64;
        }
    }
    a->next += 8;
    return false;
}

// v: 8 x the swing of the subcarrier, in 10 bit ADC steps
static void sniff14ab_level_add(uint32_t v, uint8_t idx) {
    if (s_ab.lv_cnt[idx] == 0 || v < s_ab.lv_min[idx]) {
        s_ab.lv_min[idx] = v;
    }
    s_ab.lv_max[idx] = MAX(s_ab.lv_max[idx], v);
    s_ab.lv_sum[idx] += v;
    s_ab.lv_cnt[idx]++;
}

// The amplitude of a card's answer, two bits a word: 01, exponent, mantissa.
// Between answers 10: the ADC was at its rail. Returns true for that
static bool sniff14ab_level(uint8_t sym, uint8_t idx) {
    if (s_ab.lv_n == 0) {
        if (sym == 1) {
            s_ab.lv_n = 4;
            s_ab.lv = 0;
        }
        return sym == 2;
    }
    s_ab.lv = (s_ab.lv << 2) | sym;
    if (--s_ab.lv_n == 0) {
        // half of |I| + |Q| over 16 samples of a square wave
        sniff14ab_level_add(((16 + (s_ab.lv & 0x0F)) << (s_ab.lv >> 4)) >> 4, idx);
    }
    return false;
}

// Is the ADC still at its rail when a card may answer, 1100 cycles after the reader?
static RAMFUNC void sniff14ab_pinned(uint16_t w, uint8_t type, bool pinned) {
    const bool idle = (type == SNIFF14AB_A) ? ((w >> 12) == 0x0F) : ((w & 0x0C00) == 0x0C00);
    if (idle == false) {
        s_ab.idle = 0;
        return;
    }
    if (s_ab.idle > SNIFF14AB_ANSWER) {
        return;
    }
    if (s_ab.idle++ == SNIFF14AB_ANSWER) {
        s_ab.waits++;
        if (pinned) {
            s_ab.waits_pinned++;
            LED_D_ON();
        } else {
            LED_D_OFF();
        }
    }
}

// Process one word from the FPGA. Returns false when the trace is full
static RAMFUNC bool sniff14ab_word(uint16_t w) {

    // two words a period above 106 kbit/s
    bool hbr = false;
    uint16_t w2 = 0;
    if (s_ab.have_first) {
        w2 = w;
        w = s_ab.first;
        s_ab.have_first = false;
        hbr = true;
    } else if ((w & 0x03F8) == 0x0208) {
        s_ab.first = w;
        s_ab.have_first = true;
        return true;
    }

    bool res = true;
    const uint8_t i5 = (w >> 5) & 0x1F;
    const uint8_t q5 = w & 0x1F;

    uint8_t type = SNIFF14AB_B;
    uint8_t tag_a = 0;
    bool pinned = false;
    if (hbr) {
        // at 106 the bit tells something else, and it is type A only
        type = ((w & 0x0007) == 1) ? SNIFF14AB_B : SNIFF14AB_A;
        pinned = ((w & 0x0007) == 3);
        s_ab.hbr_seen |= ((w & 0x0006) == 0);
    } else if (i5 == 0x10) {
        type = (q5 & 0x10) ? SNIFF14AB_A : SNIFF14AB_NONE;
        tag_a = q5 & 0x0F;
    }

    if (hbr == false && (w & 0x0300) == 0x0100) {
        type = SNIFF14AB_C;
        res &= FelicaSniffWord(&s_ab.fel, w, s_ab.words * SNIFF14AB_WORD);
        s_ab.tag_active = s_ab.fel.active;
    }

    // the FPGA switched. SNIFF14AB_NONE only comes before the first polling command
    if (type != s_ab.type && type != SNIFF14AB_NONE) {
        sniff14ab_select(type);
    }

    const bool soft = hbr && ((w & 0x0006) == 0x0002);
    if (soft) {
        hbr = false;
    }
    if (hbr) {
        if (s_ab.rate_tag || s_ab.rate_rdr) {
            res &= sniff14ab_word_hbr(w2, type == SNIFF14AB_B, &tag_a);
        }
        // the type A decoders look back at the last word
        w = (w & 0xFFF0) | tag_a;
    } else if (s_ab.hbr_seen) {
        // the FPGA saw a polling command and went back to 106 kbit/s
        sniff14ab_rate_106();
    }

    if (type != SNIFF14AB_NONE) {
        if (hbr) {
            pinned = sniff14ab_level((w2 >> 6) & 0x03, type == SNIFF14AB_B);
        } else if (type == SNIFF14AB_B) {
            pinned = sniff14ab_level((w >> 6) & 0x03, 1);
            res &= sniff14ab_word_hbr(w & 0x3F, true, &tag_a);
        }
    }

    if (type == SNIFF14AB_A || type == SNIFF14AB_B) {
        sniff14ab_pinned(w, type, pinned);
    }

    // ---- Reader. Both types are always listened to: a polling command has to get
    //      through whatever the card side is doing, a card can time out, be halted
    //      or lose the field in the middle of an answer
    res &= sniff14ab_reader_b((w >> 11) & 0x01, 0);
    res &= sniff14ab_reader_b((w >> 10) & 0x01, 1);
    if (s_ab.type != SNIFF14AB_B || s_ab.tag_active == false) {
        s_ab.reader_b_active = (s_ab.ub.state > UB_SOF_LOW);
    }

    // the type A decoders take two words at a time
    const bool pair = (s_ab.words & 1);
    // start of the pair, in units of 16 carrier cycles
    const uint32_t now_a = (s_ab.words - 1) * (SNIFF14AB_WORD / 16);

    if (pair) {

        tUart14a *ua = GetUart14a();
        if (MillerDecoding(((s_ab.prev >> 8) & 0xF0) | (w >> 12), now_a)) {

            if (sniff14ab_is_poll_a(ua)) {
                sniff14ab_select(SNIFF14AB_A);
            }

            sniff14ab_guess_wrong(ua->output, ua->len, SNIFF14AB_A);
            if (s_ab.type == SNIFF14AB_A && s_ab.tag_active == false && s_ab.rate_rdr == 0) {
                sniff14ab_nego_reader(ua->output, ua->len, SNIFF14AB_A);
                res &= LogTrace(ua->output, ua->len,
                                ua->startTime * 16 - DELAY_READER_AIR2ARM_AS_SNIFFER,
                                ua->endTime * 16 - DELAY_READER_AIR2ARM_AS_SNIFFER,
                                ua->parity, true);
                s_ab.frames_a++;
            } else {
                s_ab.ignored++;
            }
            Uart14aReset();
            if (s_ab.tag_active == false) {
                Demod14aReset();
            }
        }
        if (s_ab.type != SNIFF14AB_A || s_ab.tag_active == false) {
            s_ab.reader_a_active = (ua->state != STATE_14A_UNSYNCD);
        }
    }

    // ---- Card, the selected type only. The word may still be of the other type
    if (type == SNIFF14AB_A && s_ab.type == SNIFF14AB_A && s_ab.rate_rdr == 0 && s_ab.rate_tag == 0) {

        if (soft == false) {
            // the reader sends
            sniff14ab_soft_reset();
            s_ab.tag_active = false;
        } else {
            sniff14ab_soft_t *a = &s_ab.sa;
            for (int i = 12; i >= 0; i -= 4) {
                if (sniff14ab_soft_slot((w2 >> i) & 0x0F) == false) {
                    continue;
                }
                if (sniff14ab_no_ack(a->len)) {
                    s_ab.fragments++;
                    continue;
                }
                const uint32_t bits = a->len * 9 - (a->rest ? 9 - a->rest : 0);
                const uint32_t end = (s_ab.words + 1) * SNIFF14AB_WORD - i * 4 - ((a->slot - a->next + 8) * 16);
                const uint32_t start = end - (a->next - 8 - a->start) * 16;
                sniff14ab_store_collision(a->output, a->len, start);
                res &= LogTrace(a->output, a->len, start, start + bits * 128 + 64 + 128, a->parity, false);
                s_ab.frames_a++;
                sniff14ab_level_add(a->level / 7, 0);      // to the unit of the others, by simulation
                sniff14ab_nego_card(a->output, a->len, SNIFF14AB_A);
            }
            s_ab.tag_active = (a->state == 2);
        }

    } else if (type == SNIFF14AB_A && s_ab.type == SNIFF14AB_A) {

        if (pair && s_ab.rate_tag == 0 && (s_ab.reader_a_active == false || s_ab.rate_rdr)) {

            tDemod14a *da = GetDemod14a();
            const bool receiving = (da->state != DEMOD_14A_UNSYNCD);
            const uint16_t pos_byte = da->len;
            const uint16_t pos_bit = da->bitCount;
            const bool done = ManchesterDecoding(((s_ab.prev & 0x0F) << 4) | tag_a, 0, now_a);

            if (receiving) {
                sniff14ab_note_collision(da, pos_byte, pos_bit);
            } else {
                memset(s_ab.mask, 0, sizeof(s_ab.mask));
            }

            if (done && sniff14ab_no_ack(da->len)) {
                s_ab.fragments++;
                Demod14aReset();
            } else if (done) {
                sniff14ab_store_collision(da->output, da->len, da->startTime * 16 - SNIFF14AB_TAG_A_DELAY);
                res &= LogTrace(da->output, da->len,
                                da->startTime * 16 - SNIFF14AB_TAG_A_DELAY,
                                da->endTime * 16 - SNIFF14AB_TAG_A_DELAY,
                                da->parity, false);
                s_ab.frames_a++;
                sniff14ab_nego_card(da->output, da->len, SNIFF14AB_A);
                // leave the reader side alone, it may be in the next command already
                Demod14aReset();
            }
            s_ab.tag_active = (da->state != DEMOD_14A_UNSYNCD);
        }

    }

    // no good answer to a PPS or an ATTRIB: most cards take the rates, and they are needed for the next command
    if (s_ab.nego > 0 && s_ab.tag_active == false && s_ab.tx.state == 0 &&
            s_ab.words - s_ab.nego_at > ((s_ab.type == SNIFF14AB_A) ? SNIFF14AB_NEGO_A : SNIFF14AB_NEGO_B)) {
        sniff14ab_nego_use(true);
    }

    s_ab.prev = w;
    s_ab.words++;
    return res;
}

static void sniff14ab_hbr_init(uint8_t *cmd, uint8_t *cmd_par, uint8_t *resp, uint8_t *resp_par) {
    MillerFastInit(&s_ab.mh, cmd, cmd_par);
    BpskHbrInit(&s_ab.bh, resp, resp_par, MAX_FRAME_SIZE);
    s_ab.rx.output = cmd;
    s_ab.tx.output = resp;
    s_ab.nego = -1;
    s_ab.sa.output = GetDemod14a()->output;
    s_ab.sa.parity = GetDemod14a()->parity;
    sniff14ab_hbr_reset();
}



static uint8_t cur(void) {
    return "-ABC"[s_ab.type == SNIFF14AB_A ? 1 : s_ab.type == SNIFF14AB_B ? 2 : s_ab.type == SNIFF14AB_NONE ? 0 : 3];
}

void decoder_init(void) {
    static uint8_t x[6][300], y[4][300], z[300];
    (void)y;
    (void)z;
    Uart14aInit(x[0], 256, x[1]);
    Demod14aInit(x[2], 256, x[3]);
    s_ab.ub.output = x[4];
    sniff14ab_hbr_init(y[0], y[1], y[2], y[3]); FelicaSniffInit(&s_ab.fel, z);
    tr = fopen("sim.trace", "wb");
}

// one word of the FPGA. Returns the bit rates to set, or -1
int decoder_word(unsigned w) {
    sniff14ab_word(w);
    if (s_ab.nego_set) { s_ab.nego_set = false; return s_ab.rate_tag | (s_ab.rate_rdr << 2); }
    return -1;
}

// periods of 64 cycles that went by while the rates were set
void decoder_lost(unsigned n) {
    s_ab.words += n;
}

void decoder_end(void) {
    fclose(tr);
    fprintf(stderr, "at the rail %u of %u, level A %u B %u\n", s_ab.waits_pinned, s_ab.waits, s_ab.lv_cnt[0] ? s_ab.lv_sum[0] / s_ab.lv_cnt[0] : 0, s_ab.lv_cnt[1] ? s_ab.lv_sum[1] / s_ab.lv_cnt[1] : 0);
}
