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
# The runs of a PM5 with a phone beside a PC/SC reader, 2026-12-29, with an ARM that takes as long as that one: does it keep up?
# The signals are made up from what was measured there, README.md tells what that is and what is assumed.
#
#   test_arm.py [-t testbench]      of another version of the sniffer: make ROOT=<its checkout> FPGA=<its checkout>/fpga BUILD=<directory>
# -----------------------------------------------------------------------------
import argparse
import collections
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

BUILD = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'build')
READER = dict(G=35000, AC=27, BIAS=68, Q=20)
PPM = -62
# where the phone was: its signal without a limit of the ADC, stronger, and at both limits
SPOTS = [('phone, 0.8', dict(WAVE=0.8)), ('phone, 1', dict(WAVE=1)), ('phone, clipping', dict(WAVE=1, SHAPE=1)), ('phone, clipping, second', dict(WAVE=1, SHAPE=2))]
ROUNDS = 6


def sniff(job):
    """what was sent and what came through, and the times data was lost"""
    testbench, arm, plan, signal, seed = job
    with tempfile.TemporaryDirectory(dir='/dev/shm' if os.path.isdir('/dev/shm') else None) as d:
        env = dict(os.environ, ARM=str(arm), **{k: str(v) for k, v in dict(READER, **signal).items()})
        subprocess.run([os.path.join(BUILD, 'signal_gen'), str(seed), str(PPM), '0', '1', plan], cwd=d, env=env, check=True, capture_output=True)
        r = subprocess.run([testbench, '1181'], cwd=d, env=env, check=True, capture_output=True, text=True)
        with open(os.path.join(d, 'expect.txt')) as f:
            sent = [x.strip() for x in f]
    got = collections.Counter(x.strip() for x in r.stdout.splitlines() if re.match('[ABC-] [RC]', x))
    seen = []
    for x in sent:
        seen.append((x, got[x] > 0))
        got[x] -= got[x] > 0
    overruns, periods, used = [int(x) for x in re.search(r'overruns (\d+), (\d+) periods, buffer (\d+)', r.stderr).groups()]
    return seen, sum(got.values()), overruns, periods * 64 / 13560, used


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-t', '--testbench', default=os.path.join(BUILD, 'testbench'))
    ap.add_argument('-a', '--arm', type=float, default=1, help='it takes this times as long')
    ap.add_argument('-n', '--sessions', type=int, default=4)
    a = ap.parse_args()
    a.testbench = os.path.abspath(a.testbench)
    tests = [('payment, ' + name, 'lengths', dict(s, SOON=20, LATE=60, TIME=900), a.sessions) for name, s in SPOTS]
    tests += [('rounds, ' + name, 'rounds', dict(s, ROUNDS=ROUNDS, TIME=88 * ROUNDS + 20), 1) for name, s in SPOTS]
    bad = 0
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        todo = [[ex.submit(sniff, (a.testbench, a.arm, plan, s, i + 1)) for i in range(n)] for _, plan, s, n in tests]
        for (name, plan, _, _), t in zip(tests, todo):
            r = [x.result() for x in t]
            count = lambda c: '%d of %d' % (sum(ok for x in r for f, ok in x[0] if f[2] == c), sum(f[2] == c for x in r for f, _ in x[0]))
            overruns, ms, used, more = sum(x[2] for x in r), sum(x[3] for x in r), max(x[4] for x in r), sum(x[1] for x in r)
            ok = overruns == 0 and more == 0 and all(ok for x in r for _, ok in x[0])
            bad += not ok
            print('%-34s commands %-10s answers %-10s wrong %d  data lost %3d times, %5.1f ms  buffer %3d  %s' % (
                name, count('R'), count('C'), more, overruns, ms, used, 'ok' if ok else 'FAILED'), flush=True)
            if plan == 'lengths':
                by = collections.OrderedDict()
                for x in r:
                    for f, good in x[0]:
                        n = len(f.split()) - 2
                        if f[2] == 'C' and n > 20:
                            c = by.setdefault(n, [0, 0])
                            c[0] += good
                            c[1] += 1
                print('    answers by length: ' + '  '.join('%d: %d/%d' % (n, *c) for n, c in by.items()))
    print('%d failed' % bad)
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
