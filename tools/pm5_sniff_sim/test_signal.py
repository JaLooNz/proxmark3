#!/usr/bin/env python3
"""Tests of `hf abc signal`: recordings from signal_gen as `hf sniff` makes them, what the client tells about them against what is in them.

  ./test_signal.py [-n sessions of each kind] [-v]

Needs the client and build/signal_gen, no Verilator."""
import argparse
import math
import os
import random
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
GEN = os.path.join(HERE, 'build', 'signal_gen')
with open(os.path.join(HERE, 'signal_gen.c')) as f:
    GEN_SOURCE = f.read()
CLIENT = os.path.join(HERE, '..', '..', 'client', 'proxmark3')
if not os.path.exists(CLIENT):
    CLIENT += '.exe'


def disturb(v, truth, kind, r):
    """What real recordings have and signal_gen does not, in samples of the recorder. Returns the times in ms of what is no answer"""
    fake = []
    ends = [(int(a) // 8, int(z) // 8, who) for who, a, z in truth]
    gaps = [z for (_, z, who), (a, _, _) in zip(ends, ends[1:]) if who == 'C' and a - z > 900]
    if kind == 'field comes back':
        # a drop to one side with a ripple, long enough for two bytes of a type A card, then for six
        for z in [z for (_, z, _), (a, _, _) in zip(ends, ends[1:]) if a - z > 1800]:
            at = z + 150
            depth, ripple = r.uniform(70, 125), r.uniform(8, 14)
            for bits in (19, 55):
                for i in range(min(bits * 16 + 6, len(v) - at)):
                    v[at + i] -= depth + ripple * math.sin(math.pi * i / 8)
                fake.append(at * 8 / 13560)
                at += bits * 16 + 150
    elif kind == 'slow end':
        # a slope of two bits comes after the last one
        for a, z, who in ends:
            if who == 'C':
                for i in range(26):
                    v[z + 4 + i] -= 22 * (1 - i / 26)
    elif kind == 'spikes':
        for at in [z + 500 for z in gaps] + [len(v) - 11000, len(v) - 2000]:
            for i, x in enumerate(r.choice(((45, 10, -30, 40), (45, 40, -25, -20, 30, 35, -20, 30, 45, 20)))):
                v[at + i] += x
            fake.append(at * 8 / 13560)
    elif kind == 'type B in parts':
        # stretches where the subcarrier does not show
        for a, z, who in ends:
            if who == 'C':
                for x in range(a - 200, z, 500):
                    part = [(v[i - 1] + 2 * v[i] + v[i + 1]) / 4 for i in range(x, min(x + 400, z))]
                    v[x:x + len(part)] = part
    return fake


def record(folder, ppm, ripple, first, kind, r):
    """adc.hex: 10 bit, a sample a cycle. The recorder keeps the upper 8 bits of every 8th. The carrier against the ADC's clock
    shows as a slow wave, which signal_gen leaves out"""
    with open(os.path.join(folder, 'adc.hex')) as f:
        adc = [int(x, 16) for x in f]
    hz = ppm * 13.56
    if kind == 'spikes':
        adc += [adc[-1]] * 240000
    step = {'half the rate': 16, 'twice the rate': 4}.get(kind, 8)
    take = range(first, len(adc), step)
    if kind == 'half the rate, mixed':
        # one command in six looks right, as in real recordings
        with open(os.path.join(folder, 'truth.txt')) as f:
            right = [(int(a) - 2000, int(z) + 2000) for w, a, z in map(str.split, f) if w == 'R'][::6]
        take, i = [], first
        while i < len(adc):
            take.append(i)
            i += 8 if any(a < i < z for a, z in right) else 16
    v = [adc[i] / 4 + ripple * math.cos(2 * math.pi * hz * i / 13.56e6) for i in take]
    with open(os.path.join(folder, 'truth.txt')) as f:
        fake = disturb(v, [x.split() for x in f], kind, r)
    with open(os.path.join(folder, 'x.pm3'), 'w') as f:
        for x in v:
            f.write('%d\n' % (max(0, min(255, int(x))) - 127))
    return fake


def session(kind, seed):
    r = random.Random('%s %d' % (kind, seed))
    ppm = r.choice((-1, 1)) * r.uniform(15, 80)
    env = {'AC': '%.0f' % r.uniform(24, 32), 'G': '%d' % r.choice((10000, 20000, 40000)), 'TIME': '3000'}
    level, plan = 0, 'pay_a'
    if kind == 'phone':
        env['WAVE'] = '%.2f' % r.uniform(0.6, 1.1)
    elif kind == 'phone at the limits':
        env['WAVE'] = '%.2f' % r.uniform(0.9, 1.1)
        env['SHAPE'] = str(r.choice((1, 2)))
    elif kind in ('type A card', 'field comes back', 'slow end', 'half the rate', 'twice the rate', 'half the rate, mixed'):
        level = -r.uniform(30, 90)
    elif kind == 'weak type A card':
        level = -r.uniform(9, 11)
    elif kind in ('type B card', 'spikes', 'type B in parts'):
        level, plan = -r.uniform(25, 90), 'pay_b'
    else:
        plan = 'pcsc'
    with tempfile.TemporaryDirectory() as d:
        subprocess.run([GEN, str(seed), '%.1f' % ppm, '%.1f' % level, '%.2f' % r.uniform(0.5, 1.6), plan], cwd=d, env={**os.environ, **env},
                       check=True, stdout=subprocess.DEVNULL)
        fake = record(d, ppm, r.uniform(1, 5), r.randrange(8), kind, r)
        # with the letter of the type, C is FeliCa there
        types = [x[0].replace('C', 'F') for x in open(os.path.join(d, 'expect.txt'))]
        truth = [x.split() + [t] for x, t in zip(open(os.path.join(d, 'truth.txt')), types)]
        out = subprocess.run([CLIENT, '--incognito', '-c', 'hf abc signal -v -f ' + os.path.join(d, 'x.pm3')], capture_output=True, text=True).stdout
    out = re.sub(r'\x1b\[[0-9;]*m', '', out)
    return {'kind': kind, 'seed': seed, 'ppm': ppm, 'env': env, 'level': level, 'truth': truth, 'fake': fake, 'out': out}


def judge(s):
    """what is wrong, as a list, and answers found, answers there"""
    out, wrong = s['out'], []
    rows = re.findall(r'^\[=\] +([\d.]+) \| (reader|card), (?:type )?([ABFo])[^|]*\|[^|]*\|[^|]*\| *(\d*) \| *(.*)$', out, re.M)
    verdict = out[out.find('Verdict'):]
    found = there = 0
    if ('fit no reader' in verdict) != ('the rate' in s['kind']):
        wrong.append('sampling rate')
    if 'the rate' in s['kind']:
        return wrong + (['a verdict'] if 'fine' in verdict else []), 0, 0
    for at in s['fake']:
        if any(w == 'card' and abs(float(t) - at) < 0.1 for t, w, *_ in rows):
            wrong.append('a card at %.1f ms' % at)
    if s['kind'] in ('spikes', 'type B in parts') and any(
            w == 'card' and k != t and int(a) / 13560 - 0.4 < float(at) < int(z) / 13560 for who, a, z, t in s['truth'] if who == 'C' for at, w, k, *_ in rows):
        wrong.append('the other type')
    for who, a, z, _ in s['truth']:
        if who != 'C' or s['kind'] == 'no card':
            continue
        there += 1
        found += any(w == 'card' and int(a) / 13560 - 0.4 < float(t) < int(z) / 13560 for t, w, *_ in rows)
    if len([1 for _, w, *_ in rows if w == 'card']) > there:
        wrong.append('answers that are not there')

    m = re.search(r'Reader against ours\.+ (\d+) ppm( slower| faster)?', out)
    if m is None:
        wrong.append('no clock')
    else:
        if abs(int(m.group(1)) - abs(s['ppm'])) > 4:
            wrong.append('clock %s' % m.group(1))
        if m.group(2) and (m.group(2) == ' slower') != (s['ppm'] > 0):
            wrong.append('clock the wrong way')
        # below, a long answer moves by less than a sample
        if m.group(2) is None and abs(s['ppm']) > 32 and s['kind'] in ('phone', 'phone at the limits', 'type A card'):
            wrong.append('clock without a direction')
    for text, kinds in (('too strong', ('phone at the limits',)), ('too weak', ('weak type A card',)), ('Reader is weak', ()), ('parity errors', ()),
                        ('recovers slowly', ('phone at the limits',)), ('No card', ('no card',))):
        if (text in verdict) != (s['kind'] in kinds):
            wrong.append('"%s" %s' % (text, 'missing' if s['kind'] in kinds else 'is not so'))
    if ('at risk' in verdict) != (abs(s['ppm']) * 0.295 >= 8) and abs(abs(s['ppm']) * 0.295 - 8) > 1:
        wrong.append('clock verdict')
    # commands and their type. FeliCa ones first: at 424 kbit/s they look like a card, at 212 like pauses
    there_c = [(int(x[1]) / 13560, x[3]) for x in s['truth'] if x[0] == 'R']
    for at, kind in there_c:
        near = [k for t, w, k, *_ in rows if w == 'reader' and abs(float(t) - at) < 0.4]
        if kind not in near:
            wrong.append('command of type %s at %.1f ms is %s' % (kind, at, near))
    # whole answers of a type A card
    for t, w, k, bits, bad in rows:
        if w == 'card' and k == 'A' and bits and (bad != '0' or (int(bits) % 9 and s['kind'] != 'slow end')) and s['kind'] != 'weak type A card':
            wrong.append('answer at %s ms has %s bits, parity %s' % (t, bits, bad))
    if s['kind'] == 'no card' and 'Field off.............. 3 times, 5.' not in out:
        wrong.append('field off')
    return wrong, found, there


def main():
    p = argparse.ArgumentParser()
    p.add_argument('-n', type=int, default=12)
    p.add_argument('-v', action='store_true')
    a = p.parse_args()
    # answers that have to be found, in percent. A weak card does not show where the ADC takes its samples at the zero crossings of the
    # subcarrier. One of type B may begin late or be missed for that, it has no parity to tell what it is
    kinds = {'phone': 99, 'phone at the limits': 99, 'type A card': 99, 'weak type A card': 60, 'type B card': 95, 'no card': 0,
             'field comes back': 99, 'slow end': 99, 'spikes': 95, 'type B in parts': 90, 'half the rate': 0, 'half the rate, mixed': 0, 'twice the rate': 0}
    if '"SHAPE"' not in GEN_SOURCE:
        print('this signal_gen has no measured phone, left out')
        kinds = {k: v for k, v in kinds.items() if not k.startswith('phone')}
    bad = 0
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        jobs = {k: [pool.submit(session, k, i + 1) for i in range(a.n)] for k in kinds}
        for k, least in kinds.items():
            res = [(j.result(), judge(j.result())) for j in jobs[k]]
            found, there = sum(x[1][1] for x in res), sum(x[1][2] for x in res)
            right = sum(not x[1][0] for x in res)
            ok = right >= 0.9 * a.n and (least == 0 or found * 100 >= there * least)
            bad += not ok
            print('%-20s %3d of %3d reports right, %4d of %4d answers found  %s' % (k, right, a.n, found, there, 'ok' if ok else 'FAILED'))
            for s, (wrong, f, t) in res:
                if a.v and (wrong or f < t):
                    print('    seed %d, %.0f ppm, level %.0f, %s: %s, %d of %d' % (s['seed'], s['ppm'], s['level'], s['env'], ', '.join(wrong) or 'right', f, t))
    print('%d failed' % bad)
    return bad != 0


if __name__ == '__main__':
    sys.exit(main())
