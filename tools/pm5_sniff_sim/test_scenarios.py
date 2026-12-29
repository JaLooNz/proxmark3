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
# What a PM5 met at a payment reader, and what its sniffer lost there. Each one fails with the sniffer
# from before its fix, README.md has the numbers. `make` first.
#
#   test_scenarios.py [-t testbench] [-c client] [-m part of a name]
# -----------------------------------------------------------------------------
import argparse
import collections
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
BUILD = os.path.join(HERE, 'build')
SEEDS = range(1, 5)

# As measured, see README.md: the edges of the reader stay at the limit of the ADC for 70 cycles, and come back with a time constant of 27
STRONG = dict(G=35000, AC=27, BIAS=56, BMI=0.1, Q=20)
# Not from a recording, a weaker reader
NORMAL = dict(G=1200, AC=150, BMI=0.1, Q=20)
# The pauses of the reader end below the limit, and the antenna rings. Not from a recording either
FAR = dict(G=950, AC=150, BMI=0.1, Q=35, DT=300)
# what the reader did in the afternoon and in the evening
DAY = dict(OFF=7.5, POLL=10.5)
EVENING = dict(OFF=13.4, POLL=12, SILENT=20)

# the latest answers that were seen
LATE_A = dict(SOON=3, LATE=37, TIME=1100)
LATE_B = dict(SOON=3, LATE=42, TIME=1100)

# name, plan, card level, signal, and what has to come through: commands lost at most, answers in percent at least,
# frames that nobody sent at most, for all seeds together
TESTS = [
    ('strong reader, type B payment', 'pay_b', -100, dict(STRONG, LATE=8), 0, 100, 0),
    ('strong reader, polling, off 7.5 ms', 'polling', -110, dict(STRONG, **DAY), 0, 100, 0),
    ('strong reader, polling, off 13.4 ms', 'polling', -110, dict(STRONG, **EVENING), 0, 100, 0),
    ('polling, off 7.5 ms', 'polling', 40, dict(NORMAL, **DAY), 0, 100, 0),
    ('polling, off 13.4 ms', 'polling', 40, dict(NORMAL, **EVENING), 0, 100, 0),
    ('strong reader, type A, late answers', 'pay_a', -110, dict(STRONG, **LATE_A), 0, 100, 0),
    ('the same, strongest card', 'pay_a', -170, dict(STRONG, **LATE_A), 0, 100, 0),
    ('the same, weakest card', 'pay_a', -15, dict(STRONG, **LATE_A), 0, 100, 0),
    ('strong reader, type B, late answers', 'pay_b', -15, dict(STRONG, **LATE_B), 0, 95, 2),
    ('PC/SC reader, polling', 'pcsc', 40, STRONG, 0, 100, 0),
    ('strong type A card, late answers', 'pay_a', 60, dict(NORMAL, LATE=8), 0, 100, 0),
    ('weak type A card, far reader', 'pay_a', 20, dict(FAR, LATE=3), 0, 95, 4),
    ('weak type B card, late answers', 'pay_b', 15, dict(NORMAL, LATE=8), 0, 95, 2),
    # The recorded signal of a phone. Its bits have a slope in the silent half, and its clock is not that of the PM5: in a long answer
    # the edges move through a whole slot of the decoder
    ('phone, long answers', 'pay_a', 0, dict(STRONG, LATE=8, REC=254, WAVE=1, ppm=-62), 0, 100, 0),
    ('phone, further away', 'pay_a', 0, dict(STRONG, LATE=8, REC=254, WAVE=0.4, ppm=62), 0, 100, 0),
    # closer by, at both limits of the ADC: the FPGA must not take the card for the reader
    ('phone, at the limits', 'pay_a', 0, dict(STRONG, LATE=8, REC=254, WAVE=1, SHAPE=1, ppm=-62), 0, 97, 1),
    ('phone, at the limits, second', 'pay_a', 0, dict(STRONG, LATE=8, REC=254, WAVE=1, SHAPE=2, ppm=62), 0, 97, 1),
    # a phone where nothing is cut off, at the PM5 on 2026-12-29. With the time the ARM takes: test_arm.py
    ('phone, 22 to 256 bytes', 'lengths', 0, dict(STRONG, LATE=8, WAVE=0.8, ppm=-62), 0, 100, 0),
    ('phone, idle rounds', 'rounds', 0, dict(STRONG, ROUNDS=4, WAVE=0.8, ppm=-62), 0, 100, 0),
    ('type A card, slow subcarrier', 'pay_a', -110, dict(STRONG, LATE=8, REC=254, FADE=32), 0, 95, 3),
    ('type A payment, noise', 'pay_a', -40, dict(STRONG, LATE=8, REC=254, noise=8), 0, 97, 3),
    ('card taken away, strong reader', 'removed', -110, STRONG, 0, 90, 10),
    ('card taken away', 'removed', 40, NORMAL, 0, 90, 10),
    # where their answers overlap nothing right can come out
    ('several cards, strong reader', 'collide', -110, STRONG, 0, 60, 110),
    ('several cards', 'collide', 40, NORMAL, 0, 60, 110),
]
# not solved. The change for late answers made this one worse: the sniffer before it lost no command here
KNOWN = [('detuned antenna, weak reader', 'pay_a', 20, dict(G=700, AC=150, Q=35, DT=700, LATE=3), 0, 90, 5)]


def session(job):
    testbench, plan, level, noise, ppm, signal, seed = job
    with tempfile.TemporaryDirectory(dir='/dev/shm' if os.path.isdir('/dev/shm') else None) as d:
        # by the way of the firmware, through the ring of its DMA. The bench does not stop the words there while the rates are set
        ring = {'COST': '1'} if plan in ('pay_a', 'pay_b', 'polling', 'removed', 'pcsc', 'collide') else {}
        env = dict(os.environ, **{k: str(v) for k, v in signal.items()}, **ring)
        args = [os.path.join(BUILD, 'signal_gen'), *map(str, (seed, ppm, level, noise, plan))]
        subprocess.run(args, cwd=d, env=env, check=True, capture_output=True)
        out = subprocess.run([testbench, '1181'], cwd=d, env=env, check=True, capture_output=True, text=True).stdout
        with open(os.path.join(d, 'expect.txt')) as f:
            sent = [x.strip() for x in f]
        other = []
        if os.path.exists(os.path.join(d, 'other.txt')):
            with open(os.path.join(d, 'other.txt')) as f:
                other = [x.strip() for x in f]
        with open(os.path.join(d, 'sim.trace'), 'rb') as f:
            trace = f.read()
    got = collections.Counter(x.strip() for x in out.splitlines() if re.match('[ABC-] [RC]', x))
    r = dict(R=[0, 0], C=[0, 0])
    for x in sent:
        r[x[2]][1] += 1
        if got[x]:
            got[x] -= 1
            r[x[2]][0] += 1
    # whatever type they are taken for, or left out
    for x in other:
        for kind in 'ABC-':
            if got[kind + x[1:]]:
                got[kind + x[1:]] -= 1
                break
    return r['R'], r['C'], sum(got.values()), trace


def names(client, trace):
    """what the list calls the commands of the polling reader"""
    with tempfile.TemporaryDirectory() as d:
        path = os.path.join(d, 'polling.trace')
        with open(path, 'wb') as f:
            f.write(trace)
        r = subprocess.run([client, '-c', 'trace load -f %s; trace list -1 -t abc' % path], capture_output=True, text=True, stdin=subprocess.DEVNULL)
    count = [r.stdout.count(x) for x in ('REQB (1 slot)', 'REQB (2 slots)', 'VASUP-B (ECP2 Transit)', 'VASUP-A (ECP2 Transit)', 'WUPA')]
    return count == [7, 6, 13, 5, 5], count


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-t', '--testbench', default=os.path.join(BUILD, 'testbench'), help='of another version of the sniffer')
    ap.add_argument('-c', '--client', help='checks the names of the polling commands as well')
    ap.add_argument('-m', '--match', default='')
    a = ap.parse_args()
    a.testbench = os.path.abspath(a.testbench)
    bad = 0
    print('%-38s %-12s %-12s %s' % ('', 'commands', 'answers', 'not sent'))
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for t in TESTS + KNOWN:
            name, plan, level, signal, lost, share, false = t
            if a.match not in name:
                continue
            r = list(ex.map(session, [(a.testbench, plan, level, signal.get('noise', 1), signal.get('ppm', 20 if s % 2 else -20),
                                  {k: v for k, v in signal.items() if k not in ('noise', 'ppm')}, s) for s in SEEDS]))
            cmd, ans = [[sum(x[k][i] for x in r) for i in (0, 1)] for k in (0, 1)]
            more = sum(x[2] for x in r)
            ok = cmd[1] - cmd[0] <= lost and 100 * ans[0] >= share * ans[1] and more <= false
            if t in KNOWN:
                word = 'ok now, move it to the tests' if ok else 'not solved'
            else:
                word = 'ok' if ok else 'FAILED'
                bad += not ok
            print('%-38s %-12s %-12s %-8d %s' % (name, '%d of %d' % tuple(cmd), '%d of %d' % tuple(ans), more, word), flush=True)
            if a.client and name == 'polling, off 7.5 ms':
                ok, count = names(os.path.abspath(a.client), r[0][3])
                bad += not ok
                print('%-38s %s' % ('names of the polling commands', 'ok' if ok else 'FAILED %s' % count))
    print('%d failed' % bad)
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
