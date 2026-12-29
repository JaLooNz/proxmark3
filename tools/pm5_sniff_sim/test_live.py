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
# Tests `hf abc sniff --live` without a device: the firmware's sender against a simulated USB host and a
# simulated wireless module, then the client against a stand-in for the device on a TCP port, with what
# that sender makes.
# `make` in this directory and the client first.
#
#   test_live.py [client]
# -----------------------------------------------------------------------------
import os
import pty
import re
import select
import socket
import struct
import subprocess
import sys
import tempfile
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
CLIENT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 and sys.argv[1] != '-v' else os.path.join(ROOT, 'client', 'proxmark3')
bad = 0


def result(name, ok, more=''):
    global bad
    bad += not ok
    print('%-34s %s %s' % (name, 'ok' if ok else 'FAILED', more), flush=True)


def read(*name):
    with open(os.path.join(ROOT, *name)) as f:
        return f.read()


def cc(source, out, *args):
    with open(out + '.c', 'w') as f:
        f.write(source)
    subprocess.run(['cc', '-O1', '-w', *args, '-o', out, out + '.c'], check=True)


class Device(threading.Thread):
    """answers like a PM5. wire: sent during a live sniff, wait: the sniff runs until the client stops it.
    pace: seconds between two packets, sent over and over until the client stops it, 10 s at most"""

    def __init__(self, caps, wire, wait=False, old=False, pace=0):
        super().__init__(daemon=True)
        self.caps, self.wire, self.wait, self.old, self.pace = caps, wire, wait, old, pace
        self.server = socket.create_server(('127.0.0.1', 0))
        self.port = self.server.getsockname()[1]
        self.stopped = False
        self.start()

    def reply(self, cmd, data=b''):
        self.c.sendall(struct.pack('<IHbbH', 0x62334D50, len(data) | 0x8000, 0, -1, cmd) + data + b'\x62\x33')

    def command(self):
        head = self.f.read(8)
        if len(head) < 8:
            return None, b''
        _, n, cmd = struct.unpack('<IHH', head)
        return cmd, self.f.read((n & 0x7FFF) + 2)[:-2]

    def busy(self):
        """True if the client stopped it"""
        packets, at = [], 0
        while at < len(self.wire):
            end = at + struct.unpack_from('<H', self.wire, at + 4)[0] % 0x8000 + 12
            packets.append(self.wire[at:end])
            at = end
        for seq in range(int(10 / self.pace)):
            p = packets[seq % len(packets)]
            self.c.sendall(p[:10] + struct.pack('<I', seq) + p[14:])
            if select.select([self.c], [], [], self.pace)[0]:
                return self.command()[0] == 0x0118
        return False

    def run(self):
        try:
            self.c, _ = self.server.accept()
            self.f = self.c.makefile('rb')
            while True:
                cmd, d = self.command()
                if cmd is None:
                    return
                if cmd == 0x0109:
                    self.reply(cmd, d)
                elif cmd == 0x0112:
                    self.reply(cmd, self.caps)
                elif cmd == 0x1424:
                    if self.pace:
                        self.stopped = self.busy()
                    elif d and d[0] & 2 and not self.old:
                        for i in range(0, len(self.wire), 64):
                            self.c.sendall(self.wire[i : i + 64])
                    if self.wait:
                        self.stopped = self.command()[0] == 0x0118
                    self.reply(cmd)
                else:
                    self.reply(cmd, bytes(4))
        except OSError:
            pass

    def gone(self):
        self.c.shutdown(socket.SHUT_RDWR)


def client(device, commands, cwd, enter=None, gone=None, freeze=0):
    m, s = pty.openpty()
    p = subprocess.Popen([CLIENT, 'tcp:127.0.0.1:%d' % device.port, '-c', commands], stdin=s, stdout=s, stderr=s, cwd=cwd)
    os.close(s)
    out, t0 = b'', time.time()
    time.sleep(freeze)  # nobody takes its output, a pty holds 4 kB
    while time.time() - t0 < 60:
        if select.select([m], [], [], 0.1)[0]:
            try:
                x = os.read(m, 65536)
            except OSError:
                break
            out += x
        if enter and time.time() - t0 > enter:
            os.write(m, b'\n')
            enter = None
        if gone and time.time() - t0 > gone:
            device.gone()
            gone = None
    ended = time.time() - t0 < 60
    p.kill()
    p.wait()
    return re.sub(r'\x1b\[[0-9;?]*[a-zA-Z]', '', out.decode(errors='replace')).replace('\r', ''), ended


def lines(text):
    return [x for x in text.split('\n') if re.match(r'\s+\d* +\|\s+\d* +\| ?(Rdr|Tag|   )', x)]


def record(t, response, data):
    parity = bytes(sum((bin(x).count('1') + 1 & 1) << 7 - i for i, x in enumerate(data[k : k + 8])) for k in range(0, len(data), 8))
    return struct.pack('<IHH', t, 1000, len(data) | response << 15) + data + parity


def bulk(rate, n=256):
    """a card that is read as fast as it goes at 106 kbit/s << rate"""
    out, t = b'', 0
    for _ in range(50):
        for response, size, pause in ((0, 10, 3000), (1, n, 7000)):
            d = size * 9 * (128 >> rate)
            x = record(t, response, bytes(size))
            out, t = out + x[:4] + struct.pack('<H', min(d, 65535)) + x[6:], t + d + pause
    return out


def air_source():
    """live_air.c with the firmware's sources"""
    forward = read('armsrc', 'bwm_forward.c')
    forward = forward[: forward.rindex('// -----', 0, forward.index('// Runtime baud negotiation.'))]
    source = (
        read('armsrc', 'bwm_uart_at32.h').split('void bwm_uart_init')[0]
        + '#endif\n'
        + read('armsrc', 'bwm_frame.h')
        + read('armsrc', 'bwm_forward.h')
        + read('armsrc', 'bwm_frame.c')
        + forward
        + 'bool bwm_fwd_negotiate_baud(uint32_t target) { return false; }\n'
        + read('armsrc', 'sniff_live.h')
        + read('armsrc', 'sniff_live.c')
    )
    return read('tools', 'pm5_sniff_sim', 'live_air.c').replace('//SOURCE', re.sub(r'#include ["<][^\n]*', '', source))


def polling(rounds):
    """a reader without a card, then a type A and a type B card. Returns it and the lines with an answer"""
    out, t = b'', 0
    for _ in range(rounds):
        for x in ('26', '500057cd', '05000071ff'):
            out, t = out + record(t, 0, bytes.fromhex(x)), t + 70000
    for x, y in (('26', '4400'), ('05000071ff', '50112233440000000033818180')):
        y = bytes.fromhex(y)
        if len(y) > 2:
            crc = 0xFFFF
            for b in y:
                b = (b ^ crc) & 0xFF
                b = (b ^ b << 4) & 0xFF
                crc = crc >> 8 ^ b << 8 ^ b << 3 ^ b >> 4
            y += struct.pack('<H', crc ^ 0xFFFF)
        out, t = out + record(t, 0, bytes.fromhex(x)) + record(t + 2000, 1, y), t + 70000
    return out


def main():
    with tempfile.TemporaryDirectory() as d:
        host, trace = os.path.join(d, 'host'), os.path.join(d, 'sim.trace')
        header = read('include', 'pm3_cmd.h')
        types = 'typedef struct { uint16_t crc; } PACKED PacketResponseNGPostamble;\n'
        for name in ('PacketResponseNGPreamble', 'sniff_signal_t', 'sniff_live_t', 'sniff_card_t', 'tracelog_hdr_t'):
            end = header.index('} PACKED %s;' % name)
            types += header[header.rindex('typedef struct', 0, end) : end] + '} PACKED %s;\n' % name
        types += re.search(r'#define SNIFF_CARD_MAGIC.*\n', header)[0]
        source = re.search(r'typedef struct.*?sniff_live_source_t;\n', read('armsrc', 'sniff_live.h'), re.S)[0]
        source += re.sub(r'#include "[^"]*"\n', '', read('armsrc', 'sniff_live.c'))
        cc(read('tools', 'pm5_sniff_sim', 'live_host.c').replace('//TYPES', types).replace('//SOURCE', source), host)
        r = subprocess.run([host], capture_output=True, text=True)
        result('sender, 400 random sniffs', r.returncode == 0, r.stdout.strip().split('\n')[-1])

        field = os.path.join(d, 'field')
        include = ('-I' + os.path.join(ROOT, 'include'), '-I' + os.path.join(ROOT, 'common'))
        source = re.sub(r'#include "[^"]*"\n', '', read('armsrc', 'sniff_field.h') + read('armsrc', 'sniff_field.c'))
        cc(read('tools', 'pm5_sniff_sim', 'field_host.c').replace('//SOURCE', source), field, '-DPM5', *include)
        r = subprocess.run([field], capture_output=True, text=True)
        result('reader field', r.returncode == 0, r.stdout.strip().split('\n')[-1] + r.stderr)

        air = os.path.join(d, 'air')
        include = ('-I' + os.path.join(ROOT, 'include'), '-I' + os.path.join(ROOT, 'common'))
        cc(air_source(), air, '-O2', '-DPM5', *include)
        r = subprocess.run([air], capture_output=True, text=True)
        result('sender, BLE and Wi-Fi, 241 sniffs', r.returncode == 0, r.stdout.strip().split('\n')[-1])
        blocks = os.path.join(d, 'blocks')
        # kB/s and ms the radio stalls, every 3 s, for the fastest traffic of a minute
        for name, rate, speed, stall in (('106, slow', 0, 20, 300), ('424, BLE', 2, 80, 1500), ('848, BLE', 3, 100, 300), ('848, Wi-Fi', 3, 140, 300)):
            with open(blocks, 'wb') as f:
                f.write(bulk(rate))
            r = subprocess.run([air, blocks, blocks + '.wire', '60', str(speed), str(stall)], capture_output=True, text=True)
            frames, lost, most, _, ok = map(int, r.stdout.split())
            result('%s, %d kB/s' % (name, speed), ok and lost == 0, '%d frames, %d kB waited at most' % (frames, most // 1000))

        cc(
            '''#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "pm3_cmd.h"
int main(void) {
    capabilities_t c;
    memset(&c, 0, sizeof(c));
    c.version = CAPABILITIES_VERSION;
    c.is_pm5 = c.compiled_with_iso14443a = c.compiled_with_iso14443b = c.compiled_with_hfsniff = true;
    c.max_cmd_data_size = PM3_CMD_DATA_SIZE;
    c.em_size = 8192;
    fwrite(&c, 1, sizeof(c), stdout);
    return 0;
}''',
            os.path.join(d, 'caps'),
            '-DPM5',
            *include,
        )
        caps = subprocess.run([os.path.join(d, 'caps')], capture_output=True).stdout

        env = dict(os.environ, G='1200', Q='20')
        build = os.path.join(HERE, 'build')
        subprocess.run(
            [os.path.join(build, 'signal_gen'), '1', '20', '20', '1.5', 'A00C11B00C22'], cwd=d, env=env, capture_output=True
        )
        subprocess.run([os.path.join(build, 'testbench'), '1181'], cwd=d, capture_output=True)

        def wire(repeat, stall=0, records=trace, signal=(100, 0, 20), more=0, card=()):
            out = os.path.join(d, 'wire')
            lost = subprocess.run(
                [host, records, out, str(repeat), str(stall), *map(str, signal), str(more), *map(str, card)], capture_output=True, text=True
            ).stdout
            with open(out, 'rb') as f:
                return f.read(), int(lost)

        one, _ = wire(1)
        text, _ = client(Device(caps, one), 'hf abc sniff --live; hf abc list -1', d)
        x = lines(text)
        n = len(x) // 2
        result('live lines are those of the list', n > 0 and x[:n] == x[n:], '%d lines' % n)

        text, _ = client(Device(caps, wire(100)[0]), 'hf abc sniff --live; trace save -1 -f %s' % os.path.join(d, 'all'), d)
        with open(trace, 'rb') as f:
            want = f.read() * 100
        with open(os.path.join(d, 'all.trace'), 'rb') as f:
            result('long sniff, saved as it was', f.read() == want and 'lost' not in text, '%d bytes' % len(want))

        text, _ = client(Device(caps, wire(100)[0]), 'hf abc sniff --live; hf abc list -1', d, freeze=4)
        x = lines(text)
        result('console frozen for 4 s', len(x) == 200 * n and 'missing' not in text, '%d lines' % (len(x) // 2))

        data, lost = wire(80, 40)
        text, _ = client(Device(caps, data), 'hf abc sniff --live', d)
        result('host stalls, frames counted', lost > 0 and 'Not all is here: %d frames' % lost in text, '%d lost' % lost)

        # a packet of the middle is cut out
        size = struct.unpack_from('<H', one, 4)[0] % 0x8000 + 12
        size2 = size + struct.unpack_from('<H', one, size + 4)[0] % 0x8000 + 12
        text, _ = client(Device(caps, one[:size] + one[size2:]), 'hf abc sniff --live', d)
        result('a packet is missing', '1 packets missing' in text)

        poll = os.path.join(d, 'poll')
        with open(poll, 'wb') as f:
            f.write(polling(30))
        data = wire(1, records=poll)[0]
        text, _ = client(Device(caps, data), 'hf abc sniff --live; hf abc list -1', d)
        x = lines(text)
        result('unanswered polling is counted', '90 polling commands without' in text and len(x) == 4 + 94, '%d lines' % (len(x) - 94))
        text, _ = client(Device(caps, data), 'hf abc sniff --live --all', d)
        result('--all shows it', len(lines(text)) == 94 and 'polling commands without' not in text)
        text, _ = client(Device(caps, data), 'hf abc sniff --live --us', d)
        result('--us', 'microseconds' in text)

        file = os.path.join(d, 'live')
        client(Device(caps, wire(100)[0], wait=True), 'hf abc sniff --live -f ' + file, d, gone=4)
        with open(file + '.trace', 'rb') as f:
            result('file, the device goes away', f.read() == want)

        for name, signal, words in (
            ('signal is fine', (100, 0, 20), None),
            ('signal too strong', (100, 50, 20), 'Signal too strong'),
            ('card too weak', (100, 0, 3), 'Type A card too weak'),
        ):
            text, _ = client(Device(caps, wire(1, signal=signal)[0]), 'hf abc sniff --live', d)
            result(name, words in text if words else 'too' not in text)
        text, _ = client(Device(caps, wire(1, more=3)[0]), 'hf abc sniff --live; hf abc list -1', d)
        result('reader field is told', 'Reader field is on' in text and 'mV' not in text and len(lines(text)) == 2 * n)

        # a card's signal, behind the field and alone: answers, sums of the halves, slots the bits moved in so many bits
        for name, more, card, words in (
            ('card is told, reader slower', 3, (20, 1000, 200, 16, 32000), ('level 20 ADC steps, 20 % left', 'about 60 ppm, the reader is slower', 'field is on')),
            ('reader faster', 0, (20, 1000, 50, -16, 32000), ('20 ADC steps, 5 % left', 'about 60 ppm, the reader is faster')),
            ('no clear clock', 0, (20, 1000, 50, 3, 32000), ('none that is clear',)),
            ('too few long answers', 0, (20, 1000, 50, 5, 9000), ('not known',)),
        ):
            text, _ = client(Device(caps, wire(1, more=more, card=card)[0]), 'hf abc sniff --live', d)
            result(name, all(x in text for x in words) and 'Signal is fine' in text and len(lines(text)) == n and text.count(' ppm') in (0, 2))
        text, _ = client(Device(caps, one), 'hf abc sniff --live', d)
        counts = tuple(sum(who in x for x in lines(text)) for who in ('Rdr', 'Tag'))
        result('report without card figures', '%d commands, %d answers' % counts in text and 'Left after' not in text)

        # the same from the decoder: a simulated card, 62 ppm off
        jobs = []
        for seed in range(1, 9):
            at = os.path.join(d, 's%d' % seed)
            os.mkdir(at)
            env = dict(os.environ, G='20000', AC='27', REC='254', LATE='4', TIME='3000')
            script = '%s %d 62 -60 1 pay_a && %s 1181' % (os.path.join(build, 'signal_gen'), seed, os.path.join(build, 'testbench'))
            jobs.append((at, subprocess.Popen(script, shell=True, cwd=at, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)))
        records, sums = b'', [0] * 5
        for at, job in jobs:
            m = re.search(r'answers (\d+), on (\d+), off (\d+), clock (-?\d+) in (\d+)', job.communicate()[1])
            sums = [a + int(b) for a, b in zip(sums, m.groups())]
            with open(os.path.join(at, 'sim.trace'), 'rb') as f:
                records += f.read()
        with open(poll, 'wb') as f:
            f.write(records)
        text, _ = client(Device(caps, wire(1, records=poll, card=sums)[0]), 'hf abc sniff --live', d)
        ppm = re.search(r'Clock difference: about (\d+) ppm, the reader is slower', text)
        result('from the decoder, a card', ppm and 40 <= int(ppm[1]) <= 90, '%s ppm, %d answers' % (ppm and ppm[1], sums[0]))
        if '-v' in sys.argv:
            print(text)

        text, _ = client(Device(caps, one), 'hf abc sniff -f ' + file, d)
        result('--file without --live', 'This needs' in text)

        dev = Device(caps, one, wait=True)
        text, ended = client(dev, 'hf abc sniff --live', d, enter=2)
        result('Enter stops it', ended and dev.stopped and 'Done!' in text)
        # a busy reader: never 50 ms without a packet
        dev = Device(caps, one, pace=0.02)
        text, ended = client(dev, 'hf abc sniff --live', d, enter=2)
        result('Enter stops it, never a pause', ended and dev.stopped and len(lines(text)) >= n and 'missing' not in text)
        text, ended = client(Device(caps, one, wait=True), 'hf abc sniff --live', d, gone=2)
        result('the device goes away', ended and 'Sniffing failed' in text and 'Done!' not in text)
        text, _ = client(Device(caps, one, old=True), 'hf abc sniff --live', d)
        result('firmware without live frames', 'sent no live frames' in text)
        r = subprocess.run([air, trace, d + '/wire', '4', '80', '300'], capture_output=True, text=True)
        with open(d + '/wire', 'rb') as f:
            text, _ = client(Device(caps, f.read()), 'hf abc sniff --live', d)
        frames = int(r.stdout.split()[0])
        result('frames that came over BLE', sum('Rdr' in x or 'Tag' in x for x in lines(text)) == frames and 'lost' not in text, '%d frames' % frames)
        text, _ = client(Device(caps, one), 'hf 14ab sniff', d)
        result('without --live as before', 'Done!' in text and not lines(text))
    sys.exit(1 if bad else 0)


main()
