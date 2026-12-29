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
# FeliCa in the middle of a type A or B session: the session goes on after it, at its bit rates and without a polling
# command. `make` in this directory first.
#
#   test_felica.py [testbench]
# -----------------------------------------------------------------------------
import collections
import os
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

BUILD = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'build')
TESTBENCH = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(BUILD, 'testbench')


def sniff(d):
    """start, end, answer or command, bytes"""
    subprocess.run([TESTBENCH, '1181'], cwd=d, check=True, capture_output=True)
    with open(os.path.join(d, 'sim.trace'), 'rb') as f:
        trace = f.read()
    out, at = [], 0
    while at < len(trace):
        start, time, n = struct.unpack_from('<IHH', trace, at)
        size = n & 0x7FFF
        out.append((start, start + time, n >> 15, trace[at + 8 : at + 8 + size].hex()))
        at += 8 + size + (size + 7) // 8
    return out


def signal(d, plan, seed, gain):
    os.mkdir(d)
    env = dict(os.environ, G=str(gain), Q='20', AC='150')
    subprocess.run([os.path.join(BUILD, 'signal_gen'), str(seed), '20', '20', '1.5', plan], cwd=d, env=env, check=True, capture_output=True)
    with open(os.path.join(d, 'adc.hex')) as f:
        return f.read().split(), sniff(d)


def run(job):
    plan, other, seed, gain, cut_short = job
    with tempfile.TemporaryDirectory(dir='/dev/shm' if os.path.isdir('/dev/shm') else None) as d:
        a, frames = signal(os.path.join(d, 'a'), plan, seed, gain)
        c, felica = signal(os.path.join(d, 'c'), other, seed, gain)
        felica = [x for x in felica if x[3].startswith('b24d')]
        end = felica[-1][1] + 1500
        if cut_short:
            # the last frame stops halfway
            end = (felica[-1][0] + felica[-1][1]) // 2 + 1500
            felica.pop()
        # after an answer in the middle of the session. A polling command follows at its end only
        k = [i for i in range(len(frames) - 1) if frames[i][2] and not frames[i + 1][2]]
        k = k[len(k) // 2]
        cut = (frames[k][1] + frames[k + 1][0]) // 2
        s = os.path.join(d, 's')
        os.mkdir(s)
        with open(os.path.join(s, 'adc.hex'), 'w') as f:
            f.write('\n'.join(a[:cut] + c[max(0, felica[0][0] - 3000) : end] + a[cut:]) + '\n')
        got = collections.Counter(x[2:] for x in sniff(s))
    right = []
    for want in (frames, felica):
        n = sum(min(m, got[x]) for x, m in collections.Counter(x[2:] for x in want).items())
        right += [n, len(want)]
    return right + [sum(got.values()) - right[0] - right[2]]


def main():
    bad = 0
    print('%-30s %-14s %-14s %s' % ('', 'type A / B', 'FeliCa', 'not sent'))
    for plan in ('A00', 'A11', 'A22', 'A33', 'B00', 'B11', 'B22', 'B33'):
        for cut_short in (False, True):
            jobs = [(plan, other, seed, gain, cut_short) for other in ('C11', 'C22') for seed, gain in ((1, 1200), (2, 600), (3, 2500))]
            with ThreadPoolExecutor(os.cpu_count()) as ex:
                r = [sum(x) for x in zip(*ex.map(run, jobs))]
            # a broken frame at each place where the signals are put together
            ok = r[0] >= r[1] - 2 and r[2] == r[3] and r[4] <= 2 + len(jobs) * cut_short
            bad += not ok
            name = '%s, FeliCa%s' % (plan, ', last frame cut' if cut_short else '')
            print('%-30s %-14s %-14s %-8d %s' % (name, '%d of %d' % (r[0], r[1]), '%d of %d' % (r[2], r[3]), r[4], 'ok' if ok else 'FAILED'), flush=True)
    print('%d failed' % bad)
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
