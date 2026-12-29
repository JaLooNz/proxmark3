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
// Runs the HF side of the sniffer's FPGA image in Verilator, and the decoders of the firmware on what it sends
//
//   testbench [mode]
//
//   adc.hex   from signal_gen
//   mode      the configuration word, hexadecimal: 1180, 1181 with FeliCa
//
// Prints the frames and writes sim.trace. The bit rates go back to the FPGA as in the firmware.
//-----------------------------------------------------------------------------
#include <cstdlib>
#include "Vfpga_hf.h"
#include "verilated.h"
#include <cstdio>
#include <vector>
extern "C" {
void decoder_init(void);
int decoder_word(unsigned w);
int decoder_read(const unsigned short* ring, unsigned at, int* rate, double* time);
void decoder_lost(unsigned n);
void decoder_end(void);
}

#define PERIOD 64          // carrier cycles a word, or two
#define RATE_DELAY 60      // from a word to the command, and
#define RATE_LOST 4        // periods the ARM misses meanwhile
#define CMD_RATE 0xA000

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
    decoder_init();
    // the SSC of the ARM: 16 bits, taken on the falling edge, a frame pulse with the last
    int ps = 0, nb = -1, rate = -1;
    size_t rate_at = 0, begin = 0, prev = 0;
    bool away = false;
    unsigned sh = 0, bad = 0;
    // COST: carrier cycles that the ARM takes for a word, it reads them from the ring of its DMA then. Without it has all the time.
    // ARM: it takes as long as that of a PM5, times this. See TIMES in make_decoder.py
    const double arm = getenv("ARM") ? atof(getenv("ARM")) : 0;
    const double cost = arm ? arm : getenv("COST") ? atof(getenv("COST")) : 0;
    static unsigned short ring[512];
    unsigned at = 0;
    double busy = 0;
    for (size_t i = 0; i < a.size(); i++) {
        if (rate >= 0 && i >= rate_at) {
            spi(CMD_RATE | rate);
            rate = -1;
        }
        while (cost && busy <= i) {
            int c;
            double time = 0;
            const int n = decoder_read(ring, at, &c, &time);
            if (n == 0) {
                break;
            }
            busy = (busy > i - 1. ? busy : i) + (arm ? arm * time : (n > 1 ? 2 + n / 16. : 1) * cost);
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
                        if (away) {
                            // back at the start of a period, and at an even one: the decoders take pairs
                            const bool first = (sh & 0x03F8) == 0x0208 || i - prev > PERIOD / 2 + 8;
                            const size_t n = (i - begin + PERIOD / 2) / PERIOD;
                            if (first && n > RATE_LOST && (n & 1)) {
                                decoder_lost(n - 1);
                                away = false;
                            }
                        }
                        prev = i;
                        if (cost) {
                            ring[at] = sh;
                            at = (at + 1) % 512;
                        } else if (away == false) {
                            const int c = decoder_word(sh);
                            if (c >= 0) {
                                rate = c;
                                rate_at = i + RATE_DELAY;
                                begin = i;
                                away = true;
                            }
                        }
                    } else if (nb >= 0) {
                        bad++;
                    }
                    nb = 0;
                }
            }
            ps = s;
        }
    }
    decoder_end();
    if (bad) {
        fprintf(stderr, "bad words %u\n", bad);
    }
    return 0;
}
