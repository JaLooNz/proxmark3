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
// Runs the HF side of the sniffer's FPGA image in Verilator
//
//   testbench [mode]
//
//   adc.hex, cmds.txt   from signal_gen
//   words.txt           what the ARM gets, 16 bits each
//   mode                the configuration word, hexadecimal: 1180, 1181 with FeliCa
//-----------------------------------------------------------------------------
#include <cstdlib>
#include "Vfpga_hf.h"
#include "verilated.h"
#include <cstdio>
#include <vector>
static Vfpga_hf* d;
static void ev() {
    d->eval();
}
static void spi(unsigned w) {
    d->ncs = 0;
    ev();
    for (int k = 15; k >= 0; k--) {
        d->mosi = w >> k & 1;
        ev();
        d->spck = 1;
        ev();
        d->spck = 0;
        ev();
    }
    d->ncs = 1;
    ev();
}
int main(int c, char** v) {
    Verilated::commandArgs(c, v);
    d = new Vfpga_hf;
    d->ck_1356meg = 0;
    d->spck = 0;
    d->ncs = 1;
    d->ce = 1;
    d->ssp_dout = 0;
    d->adc_d = 127;
    d->adc_d10 = 511;
    ev();
    unsigned mode = c > 1 ? strtoul(v[1], 0, 16) : 0x1180;
    std::vector<int> a;
    FILE* f = fopen("adc.hex", "r");
    int x;
    while (fscanf(f, "%x", &x) == 1) {
        a.push_back(x);
    }
    fclose(f);
    // sample rate and the thresholds of the edge detector, as SniffIso14443ab() sets them
    spi(0x11C0);
    spi(0x3507);
    spi(mode);
    f = fopen("cmds.txt", "r");
    int ct = 1 << 30;
    unsigned cw = 0;
    if (!f || fscanf(f, "%d %x", &ct, &cw) != 2) {
        ct = 1 << 30;
    }
    FILE* o = fopen("words.txt", "w");
    // the SSC of the ARM: 16 bits, taken on the falling edge, a frame pulse with the last
    int ps = 0, nb = -1;
    unsigned sh = 0, bad = 0;
    for (size_t i = 0; i < a.size(); i++) {
        while ((int)i >= ct) {
            spi(cw);
            if (fscanf(f, "%d %x", &ct, &cw) != 2) {
                ct = 1 << 30;
            }
        }
        for (int h = 1; h >= 0; h--) {
            d->ck_1356meg = h;
            ev();
            if (h) {
                d->adc_d10 = a[i];
                d->adc_d = a[i] >> 2;
                ev();
            }
            int s = d->ssp_clk;
            if (ps && !s) {
                if (nb >= 0) {
                    sh = (sh << 1 | d->ssp_din) & 0xffff;
                    nb++;
                }
                if (d->ssp_frame) {
                    if (nb == 16) {
                        fprintf(o, "%04x\n", sh);
                    } else if (nb >= 0) {
                        bad++;
                    }
                    nb = 0;
                }
            }
            ps = s;
        }
    }
    fclose(o);
    printf("bad frames %u\n", bad);
    return 0;
}
