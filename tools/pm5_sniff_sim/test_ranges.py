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
# The scenarios of a payment reader, see test_scenarios.py, over ranges instead of at single points: every session takes
# its signal and its timing at random, spread evenly over the ranges. The same number of sessions gives the same ones.
# `make` first.
#
#   test_ranges.py [-t testbench] [-n sessions of each] [-m part of a name] [-v]
#
#   -v   where in the ranges frames are lost, and the sessions that lost most, with the command that makes them again
# -----------------------------------------------------------------------------
import argparse
import math
import os
import random
import sys
from concurrent.futures import ThreadPoolExecutor

from test_scenarios import BUILD, session


def order(letters):
    """1 to 16 polling commands, see ORDER in signal_gen.c"""
    return lambda rnd: ''.join(rnd.choice(letters) for _ in range(rnd.randint(1, 16)))


def either_way(lo, hi):
    """a card that weakens the field at our antenna, or one that makes it stronger"""
    return lambda rnd: round(rnd.choice((-1, 1)) * lo * (hi / lo) ** rnd.random(), 3)


# (from, to) is spread by ratio, (from, to, 1) by difference. A function draws by itself.
# What 143 raw recordings and 81 traces of one PM5 at one payment reader have, README.md tells how the numbers were found
MEASURED = dict(
    level=(-14, -175),      # load modulation, steps of 8 bits
    noise=(0.5, 1.6),       # the same
    ppm=(-100, 100, 1),     # of the clock of the reader, measured 7 to 62 with one PM5
    EDGE=(48, 72, 1),       # cycles that a type B edge stays at the limit of the ADC, makes G
    AC=(24, 32, 1),         # cycles until the input is back in the middle
    BIAS=(20, 96, 1),       # ADC steps
    Q=(8, 25, 1),           # not measured
    BMI=(0.08, 0.14, 1),    # not measured
)
CARD_A = dict(LATE=(1, 37), REC=(20, 254, 1))
# the measured signal of a phone, weaker and stronger
PHONE = dict(CARD_A, WAVE=(0.2, 1.2))
# the same closer by, its answers reach both limits of the ADC
CLOSE = dict(CARD_A, WAVE=(0.6, 1.1), SHAPE=lambda rnd: rnd.choice((1, 2)))
CARD_B = dict(LATE=(1, 42), REC=(20, 254, 1))
FIELD = dict(OFF=(7.1, 13.5), RISE=(0.01, 0.6))
READER = dict(POLL=(7.2, 12.5), SILENT=(0.5, 60), ORDER=order('BbAa'))
# Further than that: weaker readers, an antenna a bit off, more noise
OTHER = dict(level=either_way(12, 200), noise=(0.5, 4), ppm=(-100, 100, 1), G=(1100, 12000), AC=(40, 200), BIAS=(-100, 100, 1),
             Q=(8, 30, 1), DT=(-200, 200, 1), BMI=(0.08, 0.14, 1))
OTHER_FIELD = dict(OFF=(0.5, 60), RISE=(0.01, 0.6))
OTHER_READER = dict(POLL=(5, 20), SILENT=(0.5, 60), ORDER=order('BbAaC'))
# the steps of FeliCa are smaller than those of the other types, and more so at 424 kbit/s
PCSC = dict(MEASURED, noise=(1, 1.9), MI=(0.012, 0.2))
# a weak reader and an antenna that is far off, both at once
DETUNED = dict(OTHER, G=(500, 1000), Q=(30, 40, 1), DT=(500, 900, 1))

# name, plan, ranges, and what has to come through: commands and answers in percent at least, and frames that nobody sent, in percent
# of the frames sent, at most
TESTS = [
    ('type A payment, as measured', 'pay_a', dict(MEASURED, **CARD_A), 100, 99, 1),
    ('phone, as measured', 'pay_a', dict(MEASURED, **PHONE), 100, 99, 1),
    ('phone, other signals', 'pay_a', dict(OTHER, **PHONE), 99, 97, 2),
    ('phone at the limits, as measured', 'pay_a', dict(MEASURED, **CLOSE), 100, 97, 1),
    ('reader of any strength', 'pay_a', dict(OTHER, **dict(CARD_A, LATE=(1, 8)), G=(800, 80000), AMI=(.85, 1, 1)), 100, 92, 2),
    ('type B payment, as measured', 'pay_b', dict(MEASURED, **CARD_B), 100, 98, 1),
    ('polling, as measured', 'polling', dict(MEASURED, **FIELD, **READER), 100, 90, 1),
    ('PC/SC reader polling, as measured', 'pcsc', PCSC, 100, 80, 1),
    ('card taken away, as measured', 'removed', dict(MEASURED, **FIELD), 99, 90, 8),
    ('type A payment, other signals', 'pay_a', dict(OTHER, **CARD_A), 99, 97, 2),
    ('type B payment, other signals', 'pay_b', dict(OTHER, **CARD_B), 99, 95, 2),
    ('polling, other signals', 'polling', dict(OTHER, **OTHER_FIELD, **OTHER_READER), 99, 85, 2),
    ('card taken away, other signals', 'removed', dict(OTHER, **OTHER_FIELD), 99, 88, 8),
]
# not solved, see README.md
KNOWN = [
    ('phone, stronger than measured', 'pay_a', dict(MEASURED, **dict(CLOSE, WAVE=(1.2, 3))), 100, 97, 1),
    ('type B, longer at the limit', 'pay_b', dict(MEASURED, **CARD_B, EDGE=(72, 104, 1)), 100, 98, 1),
    ('detuned antenna, weak reader', 'pay_a', dict(DETUNED, **CARD_A), 99, 88, 8),
]


def draws(name, ranges, n):
    """n sessions: each range is cut into n parts, and each part is used once"""
    rnd = random.Random(name)
    out = [{} for _ in range(n)]
    for key, r in ranges.items():
        parts = list(range(n))
        rnd.shuffle(parts)
        for d, part in zip(out, parts):
            x = (part + rnd.random()) / n
            if callable(r):
                d[key] = r(rnd)
            elif len(r) == 3:
                d[key] = round(r[0] + x * (r[1] - r[0]), 3)
            else:
                d[key] = round(r[0] * (r[1] / r[0]) ** x, 3)
    return out


def split(d):
    """arguments and environment of signal_gen"""
    env = {k: v for k, v in d.items() if k not in ('level', 'noise', 'ppm')}
    if 'EDGE' in env:
        depth = 2 * d['BMI'] / (1 + d['BMI'])
        env['G'] = round(512 * math.exp(env.pop('EDGE') / d['AC']) / depth)
    # room for late answers and long breaks
    env['TIME'] = math.ceil(400 + 16 * d.get('LATE', 0) + 16 * d.get('POLL', 0) + d.get('OFF', 0) + d.get('SILENT', 0))
    return d['level'], d['noise'], d['ppm'], env


def by_range(ranges, done):
    """answers, or commands where the plan has none, in each third of a range"""
    side = 1 if sum(r[1][1] for _, r in done) > 2 * len(done) else 0
    for key, r in ranges.items():
        if callable(r):
            continue
        s = sorted(done, key=lambda x: x[0][key])
        line = []
        for i in range(3):
            part = s[len(s) * i // 3:len(s) * (i + 1) // 3]
            sent = sum(x[1][side][1] for x in part)
            line.append('%g..%g: %.1f %%' % (part[0][0][key], part[-1][0][key], 100 * sum(x[1][side][0] for x in part) / max(sent, 1)))
        print('    %-6s %s' % (key, '   '.join(line)))


def worst(plan, done):
    lost = lambda x: x[1][0][1] - x[1][0][0] + x[1][1][1] - x[1][1][0] + x[1][2]
    for seed, d, r in sorted(((i + 1, d, r) for i, (d, r) in enumerate(done)), key=lambda x: -lost(x[1:]))[:3]:
        if lost((d, r)):
            level, noise, ppm, env = split(d)
            print('    %d of %d, %d of %d, %d not sent: %s signal_gen %d %g %g %g %s' % (
                *r[0], *r[1], r[2], ' '.join('%s=%s' % x for x in env.items()), seed, ppm, level, noise, plan))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-t', '--testbench', default=os.path.join(BUILD, 'testbench'), help='of another version of the sniffer')
    ap.add_argument('-n', '--sessions', type=int, default=24)
    ap.add_argument('-m', '--match', default='')
    ap.add_argument('-v', '--verbose', action='store_true')
    a = ap.parse_args()
    a.testbench = os.path.abspath(a.testbench)
    bad = 0
    print('%-34s %-14s %-14s %s' % ('', 'commands', 'answers', 'not sent'))
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for t in TESTS + KNOWN:
            name, plan, ranges, cmds, answers, false = t
            if a.match not in name:
                continue
            d = draws(name, ranges, a.sessions)
            r = list(ex.map(session, [(a.testbench, plan, *split(x), i + 1) for i, x in enumerate(d)]))
            cmd, ans = [[sum(x[k][i] for x in r) for i in (0, 1)] for k in (0, 1)]
            more = sum(x[2] for x in r)
            ok = 100 * cmd[0] >= cmds * cmd[1] and 100 * ans[0] >= answers * ans[1] and 100 * more <= false * (cmd[1] + ans[1])
            if t in KNOWN:
                word = 'ok now, move it to the tests' if ok else 'not solved'
            else:
                word = 'ok' if ok else 'FAILED'
                bad += not ok
            print('%-34s %-14s %-14s %-8d %s' % (name, '%d of %d' % tuple(cmd), '%d of %d' % tuple(ans), more, word), flush=True)
            if a.verbose:
                by_range(ranges, list(zip(d, r)))
                worst(plan, list(zip(d, r)))
    print('%d failed' % bad)
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
