#!/usr/bin/env python3
# -----------------------------------------------------------------------------
# Copyright (C) Proxmark3 contributors. See AUTHORS.md for details.
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# See LICENSE.txt for the text of the license.
# -----------------------------------------------------------------------------
# Makes C for the PC out of the decoders of the firmware, armsrc/iso14443ab.c and what it uses:
#
#   make_decoder.py <root of the repository> <output.c>
#
# testbench.cpp feeds it. It prints the frames and writes them to sim.trace, a file for `trace load`
# -----------------------------------------------------------------------------
import os
import re
import sys

root, out = sys.argv[1:3]


def read(name):
    with open(os.path.join(root, 'armsrc', name)) as f:
        return f.read()


def cut(s, start, end):
    i = s.index(start)
    return s[i : s.index(end, i)]


def no_includes(s):
    return re.sub(r'#include "[^"]*"', '', s)


# what the decoders need of the firmware
STUBS = r'''#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define RAMFUNC
#define RAMTABLE
#define LED_A_ON()
#define LED_A_OFF()
#define LED_B_ON()
#define LED_B_OFF()
#define LED_C_ON()
#define LED_C_OFF()
#define LED_D_ON()
#define LED_D_OFF()
#define ABS(a) ((a)<0?-(a):(a))
#define DMA_BUFFER_SIZE 512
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
#define ISO14443A_CMD_ANTICOLL_OR_SELECT 0x93
#define ISO14443A_CMD_ANTICOLL_OR_SELECT_2 0x95
#define ISO14443A_CMD_ANTICOLL_OR_SELECT_3 0x97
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
'''

iso14443a = read('iso14443a.c')
iso14443ab = read('iso14443ab.c')
header = read('iso14443a.h')

felica = os.path.exists(os.path.join(root, 'armsrc', 'felica_sniff.c'))
fast = 'sniff14ab_hbr_init' in iso14443ab

parts = [STUBS]
if felica:
    parts.append(
        '#define PM5\n#define PM5_SNIFF_EMBED\n'
        'static bool LogTrace(const uint8_t *d, uint16_t n, uint32_t s, uint32_t e, const uint8_t *p, bool r);\n'
    )
    parts.append(re.sub(r'#include ["<][^\n]*', '', read('felica_sniff.h') + read('felica_sniff.c')))
parts.append('#define PM5\n#define ISO14443A_CMD_PPS 0xD0\n#define ISO14443B_ATTRIB 0x1D\n')
parts.append(no_includes(read('pm5_sniff_hbr.h') + read('pm5_sniff_hbr.c')))
if os.path.exists(os.path.join(root, 'armsrc', 'iso14443ab_miller.c')):
    parts.append(re.sub(r'#include ["<][^\n]*', '', read('iso14443ab_miller.h') + read('iso14443ab_miller.c')))
parts.append(cut(header, 'typedef struct {\n    enum {\n        DEMOD_14A_UNSYNCD', '} tUart14a;') + '} tUart14a;\n')
parts.append(re.search(r'#define DELAY_READER_AIR2ARM_AS_SNIFFER.*', header).group(0) + '\n')
miller = cut(
    iso14443a,
    'static tUart14a Uart;',
    "//=============================================================================\n// Finally, a `sniffer'",
)
parts.append(re.sub(r'\bDemod\b', 'DemA', re.sub(r'\bUart\b', 'UartA', miller)))
end = '// for the live frames' if '// for the live frames' in iso14443ab else 'int SniffIso14443ab('
parts.append(cut(iso14443ab, '#define SNIFF14AB_NONE', end))

if fast:
    init = 'sniff14ab_hbr_init(y[0], y[1], y[2], y[3]);'
    rates = 'if (s_ab.nego_set) { s_ab.nego_set = false; return s_ab.rate_tag | (s_ab.rate_rdr << 2); }'
else:
    init = 's_ab.sa.output = x[2]; s_ab.sa.parity = x[3]; s_ab.tx.output = x[5];'
    rates = ''
if felica:
    init += ' FelicaSniffInit(&s_ab.fel, z);'

# what the firmware has to say about the signal
signal = ''
if 'waits_pinned' in iso14443ab:
    signal = ('fprintf(stderr, "at the rail %u of %u, level A %u B %u\\n", s_ab.waits_pinned, s_ab.waits, '
              's_ab.lv_cnt[0] ? s_ab.lv_sum[0] / s_ab.lv_cnt[0] : 0, s_ab.lv_cnt[1] ? s_ab.lv_sum[1] / s_ab.lv_cnt[1] : 0);')
lost = ring = ''
if 'sniff14ab_behind' in iso14443ab:
    ring = '''    *rate = -1;
    // as sniff14ab_run() does
    static unsigned left;
    bool full = false;
    if (left == 0) {
        left = sniff14ab_behind(at);
        if (left == 0) {
            return 0;
        }
        if (left == 1 && s_ab.have_first == false && (ring[s_ab.next] & 0x03F8) == 0x0208) {
            left = 0;
            return 0;
        }
        const unsigned n = (left > 1) ? sniff14ab_silence(ring, MIN(left, 64), &full) : 0;
        if (n) {
            s_ab.next &= DMA_BUFFER_SIZE - 1;
            left = 0;
            if (s_ab.nego_set) { s_ab.nego_set = false; *rate = s_ab.rate_tag | (s_ab.rate_rdr << 2); }
            return n;
        }
        left = MIN(left, s_ab.have_first ? 1 : 8);
    }
    left--;
    const unsigned w = ring[s_ab.next];
    s_ab.next = (s_ab.next + 1) & (DMA_BUFFER_SIZE - 1);
    s_ab.behind--;
    *rate = decoder_word(w);
    return 1;'''
    lost = ('fprintf(stderr, "overruns %u, %u periods, buffer %u\\n", s_ab.overruns, s_ab.overrun_periods, s_ab.most_behind);')
parts.append('''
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
    %s
    tr = fopen("sim.trace", "wb");
}

// one word of the FPGA. Returns the bit rates to set, or -1
int decoder_word(unsigned w) {
    sniff14ab_word(w);
    %s
    return -1;
}

// The decoder reads from the buffer of the DMA, at: the word that is written next. Returns how many it read,
// 0 when it has all of them. More than one: the reader and the card are silent.
// ring NULL: that version can't
int decoder_read(const unsigned short *ring, unsigned at, int *rate) {
%s
}

// periods of 64 cycles that went by while the rates were set
void decoder_lost(unsigned n) {
    s_ab.words += n;
}

void decoder_end(void) {
    fclose(tr);
    %s
}
''' % (init, rates, ring, signal + lost))

with open(out, 'w') as f:
    f.write('\n'.join(parts))
