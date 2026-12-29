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
# An ARM that is too slow for the words of the FPGA: the DMA overtakes the decoders. The sniffer has to notice it each time, to go
# on after it, and to keep the times. `make` in this directory first.
# -----------------------------------------------------------------------------
import collections
import os
import re
import struct
import subprocess
import sys
import tempfile

BUILD = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'build')
SIGNAL = dict(G=35000, AC=27, BIAS=56, Q=20, LATE=8, REC=254, TIME=530)
ROUND = 512 * 64    # carrier cycles, at most


def frames(trace):
    out, at = [], 0
    while at < len(trace):
        start, _, n = struct.unpack_from('<IHH', trace, at)
        size = n & 0x7FFF
        out.append((n >> 15, trace[at + 8:at + 8 + size].hex(), start))
        at += 8 + size + (size + 7) // 8
    return out


def main():
    bad = 0
    for plan in ('pay_a', 'pay_b', 'polling'):
        with tempfile.TemporaryDirectory() as d:
            env = dict(os.environ, **{k: str(v) for k, v in SIGNAL.items()})
            subprocess.run([os.path.join(BUILD, 'signal_gen'), '1', '20', '-110', '1', plan], cwd=d, env=env, check=True, capture_output=True)

            def sniff(cost):
                r = subprocess.run([os.path.join(BUILD, 'testbench'), '1181'], cwd=d, env=dict(env, COST=str(cost)),
                                   check=True, capture_output=True, text=True)
                with open(os.path.join(d, 'sim.trace'), 'rb') as f:
                    return frames(f.read()), [int(x) for x in re.search(r'overruns (\d+), (\d+) periods, buffer (\d+)', r.stderr).groups()]

            want, _ = sniff(0)
            # carrier cycles for a word: it takes 32 while a type A card may answer, else 64. Much less for the words of a silence
            for cost in (20, 40, 66, 75, 90):
                got, (overruns, _, used) = sniff(cost)
                left = collections.defaultdict(list)
                for x in want:
                    left[x[:2]].append(x[2])
                wrong, late, off = 0, 0, 0     # the same bytes come more than once: go by the time, as far as it is off
                for x in got:
                    if left[x[:2]]:
                        near = min(left[x[:2]], key=lambda t: abs(t + off - x[2]))
                        left[x[:2]].remove(near)
                        off = x[2] - near
                        late = max(late, abs(off))
                    else:
                        wrong += 1
                lost = sum(map(len, left.values()))
                # none lost without a word about it, a broken frame or two at each hole, and the times stay
                ok = (overruns > 0 or (lost == 0 and wrong == 0)) and (overruns == 0 or used == 511)
                ok &= lost <= 4 * overruns and wrong <= overruns and late <= ROUND * overruns / 2
                # there is room for twice the time that a word is there for, as only a few need all of the decoders
                ok &= cost > (60 if plan != 'pay_b' else 40) or overruns == 0
                ok &= cost < 90 or overruns > 0
                bad += not ok
                print('%-8s %3d cycles a word: %3d overruns, %3d of %d frames lost, %2d wrong, times off by %5d cycles  %s' % (
                    plan, cost, overruns, lost, len(want), wrong, late, 'ok' if ok else 'FAILED'), flush=True)
    print('%d failed' % bad)
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
