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
# Tests the rules of `trace check` with made up traces: sessions that keep them, and others that
# break one each. Prints what the client finds and compares it with test_check*.txt.
#
#   test_check.py [client]      compare, the client is ../../client/proxmark3
#   test_check.py -w [client]   write the files anew
# -----------------------------------------------------------------------------
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
args = [a for a in sys.argv[1:] if a != '-w']
CLIENT = os.path.abspath(args[0]) if args else os.path.join(HERE, '..', '..', 'client', 'proxmark3')
HAS_FELICA = os.path.exists(os.path.join(HERE, '..', '..', 'armsrc', 'felica_sniff.c'))
report = []


def say(*a):
    report.append(' '.join(map(str, a)))


def check(trace, kind):
    with tempfile.TemporaryDirectory() as d:
        n = os.path.join(d, 'x.trace')
        with open(n, 'wb') as f:
            f.write(trace)
        o = subprocess.run(
            [CLIENT, '-c', 'trace load -f %s; trace check -1 -t %s -v' % (n, kind)], capture_output=True, text=True
        ).stdout
    return re.sub(r'\x1b\[[0-9;]*m', '', o)


def finish(name):
    n = os.path.join(HERE, name)
    text = '\n'.join(report) + '\n'
    report.clear()
    if '-w' in sys.argv:
        with open(n, 'w') as f:
            f.write(text)
        return True
    with open(n) as f:
        same = f.read() == text
    print(name, 'ok' if same else 'DIFFERENT:\n' + text)
    return same


# ---- ISO14443-A and B: ra / rb is a frame of the reader, ca / cb one of a card, as hexadecimal without CRC
def crca(d, b=0):
    c = 0xFFFF if b else 0x6363
    for x in d:
        x ^= c & 255
        x = (x ^ (x << 4)) & 255
        c = (c >> 8) ^ (x << 8) ^ (x << 3) ^ (x >> 4)
    if b:
        c ^= 0xFFFF
    return bytes([c & 255, c >> 8])


class T:
    def __init__(s):
        s.o = b''
        s.t = 100000
        s.last = 0
        s.pe = 0
        s.ce = None

    def rec(s, resp, d, st, en, par):
        pb = bytearray((len(d) + 7) // 8)
        if par:
            for i, x in enumerate(d):
                if bin(x).count('1') % 2 == 0:
                    pb[i >> 3] |= 0x80 >> (i & 7)
        s.o += struct.pack('<IHH', st, min(65535, en - st), len(d) | (0x8000 if resp else 0)) + d + bytes(pb)

    def ra(s, h, crc=1, short=0, wait=7000):
        d = bytes.fromhex(h)
        d += crca(d) if crc else b''
        st = s.t + wait
        bits = 7 if short else 9 * len(d)
        lb = (d[0] >> 6) & 1 if short else (bin(d[-1]).count('1') % 2 == 0)
        en = st + 128 + bits * 128 + (-64 + 36 if lb else 36)
        s.rec(0, d, st, en, not short)
        s.t = en
        s.lb = lb
        return s

    def ca(s, h, crc=1, n=9, j=0):
        d = bytes.fromhex(h)
        d += crca(d) if crc else b''
        st = s.t + n * 128 + (84 if s.lb else 20) + j
        lb = bin(d[-1]).count('1') % 2 == 0
        en = st + 128 + 9 * len(d) * 128 - (64 if lb else 0)
        s.rec(1, d, st, en + (128 if lb else 64), 1)
        s.t = en
        return s

    def rb(s, h, wait=7000):
        d = bytes.fromhex(h)
        d += crca(d, 1)
        st = s.t + wait
        en = st + (12 + 10 * len(d) + 10) * 128
        s.rec(0, d, st, en, 0)
        s.t = en
        return s

    def cb(s, h, fdt=2600):
        d = bytes.fromhex(h)
        d += crca(d, 1)
        st = s.t + fdt
        eof = st + (12 + 10 * len(d)) * 128
        s.rec(1, d, st, eof + 1280, 0)
        s.t = eof
        return s


W = 71000


def emvA(extra_ats='0578807002'):
    x = T()
    x.ra('52', 0, 1, W).ca('0400', 0).ra('5000').rb('050008', W)
    x.ra('52', 0, 1, W).ca('0400', 0).ra('9320', 0).ca('1122334444', 0).ra('93701122334444').ca('20').ra('e080').ca(
        extra_ats, n=40
    )
    return x


def emvB():
    x = T()
    x.ra('52', 0, 1, W).rb('050008', W).cb('501122334400000000008171').rb('050008', W + 1300).cb('501122334400000000008171').rb(
        '1d1122334400080100'
    ).cb('00', 3000)
    return x


P = '00a404000e325041592e5359532e444446303100'


def run(name, x, show=()):
    o = check(x.o, '14ab')
    f = o[o.index('Findings') : o.index('ISO/IEC 14443 and')].split('\n')[2:]
    f = [re.sub(r'^\[=\]\s+(\d+) \|\s+\d+ \| *(\S.*?) *\| ', r'#\1 \2: ', l) for l in f if '|' in l or 'none' in l]
    p = [
        l[4:]
        for l in o.split('\n')
        if re.match(r'\[.\] (Reader|Card  |        typical|        the |Seen|   .*(presence|fragments))', l)
    ]
    say('==', name)
    for l in f:
        say('   ', l)
    for l in p:
        if any(k in l for k in show):
            say('      >', l)


S = ('Reader', 'Card', 'typical', 'Seen', 'presence', 'frag')
g = 5000  # sfgt ok


def body(x, a='ra', c='ca'):
    R = getattr(x, a)
    return x


# good A: chains both ways, wtx row, presence,
x = emvA('0578806002')
x.ra('02' + P, wait=9000).ca('02' + '6f10' + '11' * 20 + '9000', n=100)
x.ra('13' + '00' * 253).ca('a3', n=20).ra('12' + '00' * 253).ca('a2', n=20).ra('03' + '112233').ca('f201', n=20).ra('f201').ca(
    'f202', n=500
).ra('f202').ca('13' + 'aa' * 200, n=500).ra('a2').ca('12' + 'bb' * 200, n=30).ra('a3').ca('03' + 'cc9000', n=30)
x.ra('b2', wait=W).ca('a3', n=12).ra('b2', wait=W).ca('a3', n=12)
run('good A', x, S)
x = emvB()
x.rb('02' + P).cb('02' + '6f10' + '11' * 20 + '9000', 6000).rb('03' + '00' * 250).cb('f201', 5000).rb('f201').cb(
    '039000', 9000
).rb('b2', W + 1300).cb('a3', 3000)
run('good B', x, S)
# timeout, nak, repeat
x = emvA()
x.ra('02' + P, wait=9000).ra('b2', wait=524288 + 49152 + 3000).ca('a3', n=12).ra('02' + P).ca('029000', n=20).ra('0300b0').ra(
    'b3', wait=524288 + 49152 + 3000
).ca('039000', n=12)
run('timeout, R(NAK), both cases good', x)
# iso reader deselect and cid
x = T()
x.ra('26', 0, 1, 9000).ca('0400', 0).ra('9320', 0, wait=1300).ca('1122334444', 0).ra('93701122334444', wait=1300).ca('20').ra(
    'e051', wait=1300
).ca('0578807102', n=40).ra('0a0100b0', wait=9500).ca('0a019000', n=20).ra('ca01', wait=1300).ca('ca01', n=30)
run('ISO reader, CID, DESELECT', x, S)
bad = []


def B(n, f):
    x = emvA()
    x.ra('02' + P, wait=9000).ca('029000', n=100)
    f(x)
    run(n, x)


B('chained block short', lambda x: x.ra('13' + '00' * 100).ca('a3', n=20).ra('0211').ca('029000', n=20))
B('chain answered with I', lambda x: x.ra('13' + '00' * 253).ca('039000', n=20))
B('ack without chain', lambda x: x.ra('03aa').ca('a3', n=20))
B('wrong ack number', lambda x: x.ra('13' + '00' * 253).ca('a2', n=20))
B('card chain not continued', lambda x: x.ra('03aa').ca('13' + 'aa' * 50, n=20).ra('02bb').ca('029000', n=20))
B('ack wrong number in card chain', lambda x: x.ra('03aa').ca('13' + 'aa' * 50, n=20).ra('a3').ca('029000', n=20))
B('block number not toggled', lambda x: x.ra('02aa').ca('029000', n=20))
B('empty chained card block', lambda x: x.ra('03aa').ca('13', n=20).ra('a2').ca('029000', n=20))
B(
    'wtx: 0, 60, too long, other value back, unpaired',
    lambda x: x.ra('03aa')
    .ca('f200', n=20)
    .ra('f200')
    .ca('f23c', n=20)
    .ra('f23c')
    .ca('f202', n=20)
    .ra('f203')
    .ca('f201', n=20)
    .ra('02aa')
    .ca('029000', n=20),
)
B('wtx unasked', lambda x: x.ra('f201').ca('029000', n=20))
B('late answer after wtx', lambda x: x.ra('03aa').ca('f201', n=20).ra('f201').ca('039000', n=4500))
B(
    'presence too soon, wrong number, answered with I',
    lambda x: x.ra('b2', wait=9000).ca('029000', n=20).ra('b3', wait=W).ca('a2', n=20),
)
B('nak too early', lambda x: x.ra('03aa').ra('b3', wait=50000).ca('039000', n=20))
B('nak after broken', lambda x: x.ra('03aa').ca('0390000000', 0, n=20).ra('b3', wait=300000).ca('039000', n=20))
B('not the same block again', lambda x: x.ra('03aa').ca('0390000000', 0, n=20).ra('b3', wait=8000).ca('a3', n=20))
B('second answer', lambda x: (x.ra('03aa').ca('039000', n=20), setattr(x, 'lb', 0), x.ca('039000', n=20)))
B(
    'deselect answered wrong, block after deselect',
    lambda x: x.ra('c2').ca('029000', n=20).ra('c2').ca('c2', n=20).ra('0211').ca('029000', n=20),
)
B('hlta in protocol', lambda x: x.ra('5000'))
B('r block with data, foreign cid', lambda x: x.ra('0b0511').ca('0b059000', n=20))
B(
    'noise good and too close',
    lambda x: (
        x.ra('03aa').ca('5a', 0, n=9),
        setattr(x, 'lb', 0),
        x.ca('039000', n=30),
        x.ra('02aa').ca('5a', 0, n=20),
        setattr(x, 'lb', 0),
        x.ca('029000', n=4),
    ),
)
B('reader reacts to noise', lambda x: x.ra('03aa').ca('5a5a', 0, n=9).ra('b3', wait=9000).ca('039000', n=20))
x = T()
x.ra('52', 0, 1, W).ca('0400', 0).ra('95701122334444').ca('20').ra('e080')
run('order: level 2 first', x)
x = T()
x.ra('52', 0, 1, W).ca('4400', 0).ra('9320', 0).ca('8811223399', 0).ra('93708811223399').ca('24').ra('e080').ca(
    '0578807002', n=40
)
run('order: RATS with half a UID', x)
x = T()
x.rb('050008', W).cb('501122334400000000008171').rb('0200a4')
run('order: block without ATTRIB', x)
x = emvB()
x.rb('02' + P).cb('029000', 6000)
st = x.t + 9000
q = bytes.fromhex('0300b0')
q += crca(q, 1)
x.rec(0, q, st, st + (22 + 10 * len(q)) * 128 + 4000 + len(q) * 773, 0)
x.t = st + (22 + 10 * len(q)) * 128 + 7900
x.cb('039000', 3000)
run('B frame too long', x)

ok = finish('test_check.txt')


# ---- FeliCa
def crc_felica(d):
    c = 0
    for b in d:
        c ^= b << 8
        for _ in range(8):
            c = ((c << 1) ^ 0x1021 if c & 0x8000 else c << 1) & 0xFFFF
    return bytes([c >> 8, c & 255])


idm = bytes.fromhex('012E3C1122334455')
pmm = bytes.fromhex('0120220427674EFF')


class F:
    def __init__(s):
        s.t = 100000
        s.o = b''

    def f(s, card, p, gap, T=64, badcrc=0, cut=0):
        s.t += gap
        d = bytes([len(p) + 1]) + p
        d = b'\xb2\x4d' + d + crc_felica(d)
        if badcrc:
            d = d[:-1] + bytes([d[-1] ^ 1])
        if cut:
            d = d[:-cut]
        du = (48 + 8 * len(d)) * T
        s.o += struct.pack('<IHH', s.t, min(du, 65535), len(d) | (0x8000 if card else 0)) + d + bytes((len(d) + 7) // 8)
        s.t += du


rd = lambda n, i=idm: b'\x06' + i + b'\x01\x0b\x00' + bytes([n]) + b''.join(bytes([0x80, k]) for k in range(n))
ra = lambda n, i=idm: b'\x07' + i + b'\0\0' + bytes([n]) + bytes(16 * n)


def ok_session():
    t = F()
    t.f(0, bytes.fromhex('00FFFF0100'), 0)
    t.f(1, b'\x01' + idm + pmm + b'\x12\xfc', 32768)
    t.f(0, rd(4), 20000)
    t.f(1, ra(4), 9000)
    t.f(0, b'\x04' + idm, 20000)
    t.f(1, b'\x05' + idm + b'\0', 5000)
    t.f(0, b'\x08' + idm + b'\x01\x09\x00\x01\x80\x00' + bytes(16), 20000)
    t.f(1, b'\x09' + idm + b'\0\0', 20000)
    t.f(0, b'\x0c' + idm, 20000)
    t.f(1, b'\x0d' + idm + b'\x01\x12\xfc', 5000)
    return t


C = {
    'ok': lambda t: 0,
    'badcrc': lambda t: t.f(0, rd(1), 20000, badcrc=1),
    'cut': lambda t: t.f(0, rd(1), 20000, cut=4),
    'tsn': lambda t: t.f(0, bytes.fromhex('00FFFF0002'), 20000),
    'slot': lambda t: (t.f(0, bytes.fromhex('00FFFF0000'), 20000), t.f(1, b'\x01' + idm + pmm, 20000)),
    'pollen': lambda t: (t.f(0, bytes.fromhex('00FFFF0000'), 20000), t.f(1, b'\x01' + idm + pmm + b'\1\2', 32800)),
    'code': lambda t: (t.f(0, rd(1), 20000), t.f(1, b'\x09' + idm + b'\0\0', 9000)),
    'idm': lambda t: (t.f(0, rd(1), 20000), t.f(1, ra(1, b'\2' + idm[1:]), 9000)),
    'rate': lambda t: (t.f(0, rd(1), 20000), t.f(1, ra(1), 9000, T=32)),
    'two': lambda t: (t.f(0, rd(1), 20000), t.f(1, ra(1), 9000), t.f(1, ra(1), 9000)),
    'late': lambda t: (t.f(0, b'\x04' + idm, 20000), t.f(1, b'\x05' + idm + b'\0', 400000)),
    'wait': lambda t: (t.f(0, rd(4), 20000), t.f(0, rd(4), 3000), t.f(1, ra(4), 9000)),
    'blocks': lambda t: (t.f(0, rd(4), 20000), t.f(1, ra(3), 9000)),
    'status': lambda t: (t.f(0, rd(4), 20000), t.f(1, b'\x07' + idm + b'\xff\x70', 9000)),
}

if HAS_FELICA:
    for k, f in C.items():
        t = ok_session()
        f(t)
        o = check(t.o, 'abc')
        i = o.index('FeliCa findings')
        say('==', k)
        for l in o[i:].split('\n')[1:]:
            if re.match(r'\[=\]\s+(\d+ \||none)', l):
                say('   ', re.sub(r'\s+', ' ', l[4:]).strip())
    ok = finish('test_check_felica.txt') and ok

sys.exit(0 if ok else 1)
