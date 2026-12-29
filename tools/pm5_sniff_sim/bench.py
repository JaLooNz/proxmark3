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
# Decodes simulated sessions under many conditions with the FPGA image and the decoders of this
# checkout and counts the frames. `make` first.
#
#   bench.py                          everything, some minutes on two cores
#   bench.py -s 1 -m Overdriven       one seed, only the conditions with this in their name
#   bench.py -o new.json              keep the results
#   bench.py -c old.json              compare with kept ones: what became better or worse
#
# A frame counts if type, sender and every byte are right. False ones are frames nobody sent,
# broken ones too.
# -----------------------------------------------------------------------------
import argparse
import collections
import json
import os
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
BUILD = os.path.join(HERE, 'build')
ROOT = os.path.join(HERE, '..', '..')
HAS_FELICA = os.path.exists(os.path.join(ROOT, 'armsrc', 'felica_sniff.c'))
with open(os.path.join(ROOT, 'armsrc', 'iso14443ab.c')) as f:
    HAS_FAST = 'sniff14ab_hbr_init' in f.read()

# see signal_gen.c for the names and the plans
base = dict(G=1200, Q=20, DT=0, AC=150, APP=1, APC=0, SPEC=0, mod=20, noise=1.5, ppm=20)
P = ['A00', 'B00', 'A11', 'A22', 'A33', 'B11', 'B22', 'B33', 'C11', 'C22']
C = []


def add(group, name, plans=P, **k):
    C.append((group, name, plans, dict(base, **k)))


add('Normal', 'plain')
for g in (300, 450, 600, 700, 800, 1000):
    add('Weak signal', f'gain {g}', G=g)
for g in (1500, 2500, 5000, 12000):
    add('Strong signal', f'gain {g}', G=g)
for q in (35, 60, 90):
    add('High-Q antenna', f'Q {q}', Q=q)
add('Damped antenna', 'Q 8', Q=8)
for d in (300, 700, 1200):
    add('Detuned antenna', f'{d} kHz', DT=d, Q=35)
for a in (60, 400, 1500):
    add('AC coupling', f'{a}', AC=a)
for m in (4, 8, 60):
    add('Card level', f'{m}', mod=m)
for m in (80, 110):
    for g in (1200, 10000):
        add('Strong card', f'{m} G{g}', mod=m, G=g)
for m in (20, 40, 90):
    for n in (5, 10, 20):
        add('Noise', f'{m} n{n}', mod=m, noise=n)
for a in (0.1, 0.25):
    for g in (1500, 4000):
        add('Card approaching', f'{a} G{g}', APP=a, G=g, mod=40)
for a in (0.2, 0.5):
    for g in (800, 2000):
        add('Reader power steps', f'{a} G{g}', APC=a, G=g)
for k in (100, 300, 500, 800):
    add('Clock off', f'{k} ppm', ppm=k)
AB = P[:8]
add('Limits of ISO/EMV', 'limits', AB, SPEC=1)
add('Limits of ISO/EMV', '500ppm', AB, SPEC=1, ppm=500)
add('Limits of ISO/EMV', 'G600 Q35', AB, SPEC=1, G=600, Q=35)
add('Limits of ISO/EMV', 'approach', AB, SPEC=1, APP=0.25, G=3000, mod=30)
add('Limits of ISO/EMV', 'power', AB, SPEC=1, APC=0.3)
for ac in (400, 1500):
    add('Overdriven + slow recovery', f'AC {ac}', G=5000, AC=ac)
for g in (1200, 5000):
    for m in (0.2, 0.3, 0.4, 0.7, 1.0):
        add(
            'Modulation index over spec, ' + ('normal' if g == 1200 else 'overdriven'),
            f'B {m}',
            ['B00', 'B11', 'B22', 'B33'],
            BMI=m,
            G=g,
        )
    for m in (0.4, 0.7, 1.0):
        add('Modulation index over spec, ' + ('normal' if g == 1200 else 'overdriven'), f'C {m}', ['C11', 'C22'], MI=m, G=g)
for g in (300, 1200):
    add('Modulation index under spec', 'B', ['B00', 'B11', 'B22', 'B33'], BMI=0.04, G=g)
    add('Modulation index under spec', 'C', ['C11', 'C22'], MI=0.05, G=g)
for e in (1, 2, 3, 4):
    add('Card noise before answer (EMD)', f'EM{e}', AB, EM=e)
add('Higher rate refused', 'no answer', ['A22', 'A11', 'A33', 'B22', 'B11', 'B33'], NORATE=1)
add('Mixed sessions A/B', 'ab', ['A00B00', 'B00A00', 'A22B00', 'B22A11'])
add('Mixed sessions A/B/FeliCa', 'abc', ['A00C11B00C22', 'C22B11C12', 'B00C11A00C22B00', 'A33C22A00'])


def supported(plan):
    if 'C' in plan and not HAS_FELICA:
        return False
    return HAS_FAST or set(plan) <= set('ABC0')


def speed(plan):
    if len(plan) > 3:
        return 'mixed'
    return 'FeliCa' if plan[0] == 'C' else '106' if plan[1:] == '00' else 'fast'


def run(job):
    ci, plan, seed = job
    c = C[ci][3]
    env = dict(os.environ)
    env.update({k: str(v) for k, v in c.items() if k not in ('mod', 'noise', 'ppm')})
    ppm = c['ppm'] if seed % 2 else -c['ppm']
    with tempfile.TemporaryDirectory(dir='/dev/shm' if os.path.isdir('/dev/shm') else None) as d:

        def call(name, *args):
            return subprocess.run(
                [os.path.join(BUILD, name), *map(str, args)], cwd=d, env=env, check=True, capture_output=True, text=True
            ).stdout

        call('signal_gen', seed, ppm, c['mod'], c['noise'], plan)
        with open(os.path.join(d, 'expect.txt')) as f:
            sent = [x.strip() for x in f]
        got = collections.Counter(x.strip() for x in call('testbench', '1181' if HAS_FELICA else '1180').splitlines() if x[:1] in 'ABC-' and x[2:3] in 'RC')
    ok = 0
    for x in sent:
        if got[x] > 0:
            got[x] -= 1
            ok += 1
    return '%s|%s|%s|%d' % (C[ci][0], C[ci][1], plan, seed), [ok, len(sent), sum(got.values())]


def table(new, old):
    for sp in ('106', 'fast', 'FeliCa', 'mixed'):
        t = collections.OrderedDict()
        for k, r in new.items():
            group, _, plan, _ = k.split('|')
            if speed(plan) != sp or (old and k not in old):
                continue
            for g in (group, 'all'):
                a = t.setdefault(g, [0] * 6)
                for i in range(3):
                    a[i] += r[i]
                    a[i + 3] += old[k][i] if old else 0
        if not t:
            continue
        if 'all' in t:
            t.move_to_end('all')
        print('\n%-42s %s' % (sp, 'before -> now, false frames' if old else 'decoded, false frames'))
        for g, a in t.items():
            s = '%6.1f %%  %5d' % (100 * a[0] / a[1], a[2])
            if old:
                s = '%6.1f -> %5.1f %%  %5d -> %5d' % (100 * a[3] / a[4], 100 * a[0] / a[1], a[5], a[2])
            print('  %-40s %s' % (g, s))
    if old:
        both = [k for k in new if k in old]
        print(
            '\n%d sessions, %d better, %d worse'
            % (len(both), sum(new[k][0] > old[k][0] for k in both), sum(new[k][0] < old[k][0] for k in both))
        )


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-s', '--seeds', type=int, default=5)
    ap.add_argument('-m', '--match', default='')
    ap.add_argument('-o', '--output')
    ap.add_argument('-c', '--compare')
    ap.add_argument('-j', '--jobs', type=int, default=os.cpu_count())
    a = ap.parse_args()
    jobs = [
        (i, p, s)
        for s in range(1, a.seeds + 1)
        for i, c in enumerate(C)
        if a.match.lower() in c[0].lower()
        for p in c[2]
        if supported(p)
    ]
    print('%d sessions' % len(jobs), flush=True)
    with ThreadPoolExecutor(a.jobs) as ex:
        new = dict(ex.map(run, jobs))
    old = None
    if a.compare:
        with open(a.compare) as f:
            old = json.load(f)
    table(new, old)
    if a.output:
        with open(a.output, 'w') as f:
            json.dump(new, f, indent=0)


if __name__ == '__main__':
    main()
