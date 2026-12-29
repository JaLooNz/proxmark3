<a id="Top"></a>
# PM5: sniffing ISO14443-A, B and FeliCa together

`hf 14ab sniff` follows a reader that polls for both types. It listens to the reader for both
all the time; the card side follows the last polling command (REQA, WUPA, VASUP-A or REQB, WUPB,
VASUP-B). A timeout, HLTA, HLTB, DESELECT or a field reset needs no special case: the next polling
command switches, also in the middle of a card's answer.

```
hf 14ab sniff
hf 14ab list
trace check -t 14ab
trace export -t 14ab -f mytrace
```

`hf abc sniff` listens for FeliCa as well, in the same session:

```
hf abc sniff
hf abc list
trace check -t abc
trace export -t abc -f mytrace
```

The sniffer is an FPGA image of its own, `fpga_pm5_hf_abc`. The firmware carries it and loads it
into the FPGA's SRAM for the time of the sniff. The FPGA's flash is not written, and the image in it
is the stock one.

| File | What |
|---|---|
| `fpga/pm5/fpga_pm5_hf_abc.v` | top of the image, commands from the ARM |
| `fpga/pm5/hi_iso14443ab.v` | reader slicers, polling command detectors, link to the ARM (the word format is there) |
| `fpga/pm5/hi_iso14443ab_demod.v` | card demodulators |
| `fpga/pm5/hi_flite_sniff.v` | FeliCa, reader and card |
| `armsrc/iso14443ab.c` | decoders, trace |
| `armsrc/felica_sniff.c` | FeliCa frames |
| `armsrc/sniff_live.c`, `client/src/snifflive.c` | live capture |
| `client/src/tracecheck.c` | `trace check` |
| `client/src/felicacheck.c` | its FeliCa part |
| `client/src/traceexport.c` | `trace export` |

212, 424 and 848 kbit/s are followed for both types and in both directions: the firmware reads the rates
out of the PPS or ATTRIB and sets them once the card confirmed them. A polling command ends them.

## FeliCa

212 and 424 kbit/s, the rate is found per frame. Reader and card send the same frames and neither has
a subcarrier, so there is one receiver for both, and it needs no polling command: it locks to the
preamble, in either polarity, and starts with the sync code B2 4D. While a frame runs the type A and B
decoders are off. A command has an even code and an answer an odd one, that is how the trace tells
them apart. The time of a frame counts from 48 bits before the sync code; a longer preamble does not show.

FeliCa was never tested with a card on a device. In simulation all frames came through at 212 and 424 kbit/s, 500 ppm off, with a modulation index of
8 to 30 %, an approaching card and power steps, also in sessions that change between A, B and FeliCa.
Frames are lost with a card at the edge of the ADC's resolution and with an antenna of a high Q, see the table below.

`trace check` holds the FeliCa frames against JIS X 6319-4: length and CRC, answer code, IDm, bit rate,
time slots of a polling, the maximum response time out of the card's PMm, and the number of blocks read.
EMV Contactless has no FeliCa, so there is no verdict for it. Encrypted commands are not looked into.

## The FPGA image

It fills 84 % of the FPGA. It is synthesized without wide multiplexers, the placer finds no end with them.
The firmware flash has no room for a third image, so this one replaces the one for A and B only.

## Results so far

### On a PM5

Tested on 2026-12-28 with one PM5, one payment reader, one type A and one type B card, all at 106 kbit/s. The type B
frames came only with a fix for readers that drive the ADC to its limit, the late answers of the type A card with a second one.
Both are in.

| Test | Firmware | Result |
|---|---|---|
| Type B, card and PM5 at the reader | with the first fix | 360, 418 and 529 type B frames in 10 s each, before it 2 in 8 s and 0 in 10 s |
| Type A card some distance away | with both | 116 of 118 answers after the selection complete, in 17 activations |
| Type B card some distance away | with both | 233 of 264, in 36 activations. 27 are missing, 18 of them to the last command of an activation |
| Type A card close to the reader | the second fix without its last correction | 20 of 21 |
| Reader polls without a card or with one | several | less than 1 % of the REQA lost, counted by the VASUP-A that follows each |

*Complete* is with a right CRC. The distances were not measured.

Pending, not tested on a device:

- both cards close to the reader with the firmware as it is now
- other readers and cards, and more than one PM5
- 212, 424 and 848 kbit/s
- FeliCa with a card. The reader sent no FeliCa polling that was seen
- whether a card next to the idle PM5 is found each time after a sniff. The field of the PM5 is turned off then, which was not measured
- how good the times and the limits of the signal messages are

Two cards at once were tried before the last correction: two of the same type garble each other's answers, of a type A and a type B card both
answers came.

### In simulation

All that follows is from simulated signals, the FPGA sources run in Verilator and the decoders are those of
the firmware. The tables were made before the two fixes above. `tools/pm5_sniff_sim` has the signal generator and the tests.

Frames decoded without an error, in percent, the same signals for each version. Most of the signals are far
worse than what a reader and a card should make. *First* is the first version of the sniffer, *before* the one
without the fixes below, *now* this one, in bold where it changed.

| Signal | 106: first | 106: before | 106: now | 212 - 848: first | 212 - 848: before | 212 - 848: now | FeliCa: before | FeliCa: now |
|---|---|---|---|---|---|---|---|---|
| Normal | 98.0 | 100.0 | 100.0 | 99.1 | 98.7 | **99.1** | 100.0 | 100.0 |
| Weak signal | 85.3 | 99.3 | 99.3 | 78.2 | 93.3 | **93.7** | 100.0 | 100.0 |
| Strong signal | 86.7 | 100.0 | 100.0 | 77.1 | 96.7 | **97.1** | 98.8 | **100.0** |
| High-Q antenna | 37.8 | 80.0 | **85.1** | 30.4 | 68.7 | **72.8** | 94.0 | **96.0** |
| Damped antenna | 100.0 | 100.0 | 100.0 | 99.6 | 99.8 | 99.8 | 100.0 | 100.0 |
| Detuned antenna | 49.8 | 96.4 | 96.4 | 47.0 | 82.0 | **82.7** | 91.4 | 91.4 |
| AC coupling | 90.4 | 99.8 | **100.0** | 93.6 | 96.3 | **97.0** | 100.0 | 100.0 |
| Card level | 77.6 | 85.3 | 85.3 | 64.6 | 75.5 | **76.0** | 96.9 | 96.9 |
| Card approaching | 64.0 | 87.7 | 87.7 | 55.1 | 84.8 | **85.5** | 97.9 | 97.9 |
| Reader power steps | 92.3 | 99.7 | 99.7 | 85.4 | 95.3 | **95.7** | 100.0 | 100.0 |
| Clock off | 89.5 | 98.8 | 98.8 | 84.1 | 92.6 | **93.1** | 100.0 | 100.0 |
| Limits of ISO/EMV | 76.7 | 96.3 | **96.5** | 68.4 | 87.2 | **87.5** | - | - |
| Overdriven + slow recovery | 98.3 | 93.0 | **99.7** | 81.7 | 84.8 | **87.3** | 99.6 | **100.0** |
| Modulation index over spec, normal | 100.0 | 100.0 | 100.0 | 93.8 | 98.6 | **99.5** | 100.0 | 100.0 |
| Modulation index over spec, overdriven | 95.7 | 91.7 | **100.0** | 82.6 | 85.1 | **98.6** | 95.7 | **100.0** |
| Modulation index under spec | 57.1 | 100.0 | 100.0 | 56.9 | 98.8 | **99.3** | 100.0 | 100.0 |
| Card noise before answer (EMD) | 97.7 | 100.0 | 100.0 | 76.5 | 98.2 | **98.8** | - | - |
| All | 82.1 | 95.8 | **96.7** | 73.3 | 89.8 | **91.1** | 98.3 | **98.8** |

Fixes, and the signals they help with:

- Type B readers with a deep modulation that overdrives the ADC: the way back from the rail was taken for a card's answer, in
  the SOF and inside a frame, and for an edge of the reader. An answer now needs a line that was idle for 1024 cycles, and the size
  of the last edge is kept for longer than a SOF. *Modulation index over spec, overdriven*.
- Type A pauses that reach the rail came out too long and got into the next half bit. They end after 44 cycles. *Overdriven + slow
  recovery*, *High-Q antenna*, *Limits of ISO/EMV*.
- Bytes of a type B reader at 212 kbit/s could look like the type A polling command 6A, and the card side changed over. A low of 60
  cycles is no pause. All signals at 212 - 848 kbit/s, the normal one too.
- The first character of a REQB could show as a one byte answer of a type A card. *Mixed sessions A/B*, 5 false frames less in 5 sessions.
- FeliCa: the clock tracking overflowed near full scale and moved off the bits. *Strong signal*, *High-Q antenna*, *Modulation index
  over spec, overdriven*.

What does not work:

- Where the signal stays at the rail of the ADC until the card answers, the answer is not in the samples. That is an overdriven input
  that recovers slowly; more distance to the antenna helps.
- Type A at 848 kbit/s is the weakest, about 80 % over all signals, 91 % with the edges below. Broken frames at the higher bit rates come out as several short
  ones with a wrong CRC, a few more of them than before.
- An antenna with a Q of 90 smears the pauses and the higher bit rates into each other. A card of 4 ADC steps is at the limit of the resolution.
- Tried and dropped: an end after 44 cycles for all pauses of type A. It makes false frames out of noise where the signal is weak, so
  only the ones that reach the rail get it.

## Missed pauses, missed answers to a rate change

At 212 kbit/s and more a missed pause of a type A reader ended the frame, and what followed came out as
several short ones. `armsrc/iso14443ab_miller.c` goes on: a bit without its pause stays open, the parity bit of
its byte settles it, and the CRC has to agree. If it does not, there is one broken frame. The summary counts both.

Where the card's answer to a PPS or an ATTRIB gets lost, the rates are used all the same, most cards take
them. If the card refused and the reader goes on at 106 kbit/s, the first good frame of it sets 106 again; one
answer or two frames are lost then. The summary counts these too.

At 212 - 848 kbit/s, decoded frames and false ones, before -> now, 2120 sessions. The numbers in the table above are from before,
the section after this one has the next step:

| Signal | Decoded, % | False frames |
|---|---|---|
| Card level | 76.1 -> 83.8 | 149 -> 116 |
| Card approaching | 85.5 -> 90.4 | 87 -> 52 |
| High-Q antenna | 73.6 -> 77.5 | 888 -> 283 |
| Limits of ISO/EMV | 87.3 -> 90.1 | 669 -> 214 |
| Reader power steps | 95.7 -> 96.7 | 270 -> 42 |
| Overdriven + slow recovery | 87.3 -> 88.2 | 399 -> 94 |
| AC coupling | 97.0 -> 97.8 | 175 -> 31 |
| Weak signal | 93.7 -> 94.4 | 931 -> 161 |
| Strong signal | 97.1 -> 97.4 | 106 -> 38 |
| Detuned antenna | 82.7 -> 83.0 | 602 -> 135 |
| Clock off | 93.1 -> 93.0 | 342 -> 98 |
| All | 91.1 -> 92.7 | 4756 -> 1376 |

## Type A reader above 106 kbit/s: the edge of a pause

A pause at 848 kbit/s is 9 cycles long, the next one can come after 16. The carrier does not get back to its
level in between, and the AC coupling of the input moves all of it, so a threshold on the level missed pauses.
Now only the start of a pause counts, the steepest step in the signal (`rd_a_start` in `hi_iso14443ab.v`):

- The change over 3 cycles has to be more than half of what the last pauses made, three quarters of it for the first one of a frame.
  A card close by can make a step of more than half.
- No other start for 44, 22 or 11 cycles, at 212, 424 or 848 kbit/s.
- No start while a card's answer is decoded.
- The size to compare with fades while nobody sends, so a reader that lowers its power is found again.
- At 848 kbit/s the slots of the decoder follow the pauses, by a sample after 4 on the same side.

At 212 - 848 kbit/s, decoded frames and false ones, before -> now, the same sessions. 258 of them are better, 13 are worse.
106 kbit/s did not change.

| Signal | Decoded, % | False frames |
|---|---|---|
| Normal | 99.1 -> 99.8 | 1 -> 0 |
| Weak signal | 94.4 -> 99.0 | 161 -> 20 |
| Strong signal | 97.4 -> 98.1 | 38 -> 31 |
| High-Q antenna | 77.5 -> 87.4 | 283 -> 102 |
| Damped antenna | 99.8 -> 100.0 | 0 -> 0 |
| Detuned antenna | 83.0 -> 84.2 | 135 -> 141 |
| AC coupling | 97.8 -> 99.8 | 31 -> 0 |
| Card level | 83.8 -> 86.9 | 116 -> 76 |
| Card approaching | 90.4 -> 92.1 | 52 -> 28 |
| Reader power steps | 96.7 -> 99.6 | 42 -> 9 |
| Clock off | 93.0 -> 94.8 | 98 -> 69 |
| Limits of ISO/EMV | 90.1 -> 93.0 | 214 -> 124 |
| Overdriven + slow recovery | 88.2 -> 95.7 | 94 -> 37 |
| Modulation index over spec, normal | 99.5 -> 99.5 | 0 -> 0 |
| Modulation index over spec, overdriven | 98.6 -> 98.6 | 5 -> 5 |
| Modulation index under spec | 99.5 -> 99.5 | 0 -> 0 |
| Card noise before answer (EMD) | 98.8 -> 99.6 | 106 -> 103 |
| Higher rate refused | 86.4 -> 87.9 | 81 -> 81 |
| All | 92.6 -> 95.2 | 1457 -> 826 |

| Type and rate | Decoded, % | False frames |
|---|---|---|
| A, 212 kbit/s | 92.0 -> 95.3 | 361 -> 112 |
| A, 424 kbit/s | 91.2 -> 95.5 | 287 -> 111 |
| A, 848 kbit/s | 82.8 -> 91.4 | 485 -> 279 |
| B, 212 kbit/s | 97.8 -> 97.8 | 43 -> 43 |
| B, 424 kbit/s | 96.3 -> 96.3 | 58 -> 58 |
| B, 848 kbit/s | 94.6 -> 94.6 | 223 -> 223 |

What is still lost: an antenna with a Q of 90, one that is detuned by 700 kHz or more and rings as strong as the
signal, a card of 4 ADC steps, and long answers with a clock 500 ppm off. A limit of 3/8 instead of a half and
the steepest point instead of the first one above the limit made no difference, they are not in.

## Is the signal good?

When the sniff ends the summary tells:

- *Signal too strong*: at how many places for an answer the ADC was still at its limit, 1100 cycles after the
  reader. No decoder finds an answer there, the antenna has to go away from the reader. LED D is on meanwhile.
- *card too weak*: the card's subcarrier makes less than 5 ADC steps, answers get lost.
- *No card seen*: commands, but no answer to any.

In simulation the first one came up where answers were lost because of it, 6 of 7, and not with the same reader
where the signal recovers faster. The limit for a weak card is from simulation as well.

## The sniffer against the signal limits of the standards

Compared with ISO/IEC 14443-2:2020, ISO/IEC 14443-3:2018, ISO/IEC 10373-6:2025 and the EMV
Contactless Interface Specification v4.0 (January 2026). *Tested* means in simulation.

| Property | Limits | Sniffer |
|---|---|---|
| Carrier frequency | 13.56 MHz +- 7 kHz (516 ppm) | meets, tested to 800 ppm. At 500 ppm 1 % of the frames or less is lost at 106 kbit/s, 5 to 11 % above |
| Type A pause, 106 kbit/s | t1 28 - 41 / fc, rise and fall times | meets, tested with random values |
| Type A overshoot after a pause | to 10 % | not tested |
| Type B modulation index | 7 - 15 % | meets, tested from 4 to 100 % |
| FeliCa modulation index | 8 - 30 % | meets, tested from 5 to 100 % |
| Type B rise and fall time | to 17 / fc | meets, tested to 16 / fc |
| Type B SOF, EOF, EGT, TR0, TR1 | the ranges of EMV table A.6 | meets, tested with random values |
| Load modulation amplitude | 22 / sqrt(H) mV and up | depends on the antenna and the distance. The subcarrier needs about 30 of the ADC's 1024 steps, peak to peak |
| Load modulation phase | any mix of amplitude and phase, EMV asks for I/Q reception | **does not meet**: the front end is a peak detector. Where the load modulation is phase only, the card is not seen; move the antenna a little |
| Subcarrier phase drift | 30 / 40 degrees | expected to be met by type B and type A above 106 kbit/s (BPSK, up to 90 degrees), not tested. Type A at 106 kbit/s does not use the phase |
| EMD, noise of the card before its answer | ignored when it ends 1280 / fc before the answer (EMV) | met in simulation, for the test pattern of ISO/IEC 10373-6, two whole bytes, random pieces and one long piece: the answer is still decoded, in a few sessions at higher rates not. Pieces with a character in them are in the trace, `trace check` names them; smaller ones are counted at the end of the sniff. The level V(E) can not be measured |
| Reader power control, approaching card | not in the standards | tested, steps to 50 % and approach from a quarter of the coupling |

What this sniffer can not measure, because the signal is AC coupled and not calibrated: field strength
in A/m, the modulation index, the load modulation amplitude in mV, the Q factor of the antennas. The
card level it prints is in steps of the ADC and good for comparisons only.

## Checking a session: `trace check`

`trace check` holds a trace against ISO/IEC 14443-3/-4 and EMV Level 1, and prints for each rule
whether either is violated, by whom, and the clause:

```
 Who    | What                             | ISO/IEC 14443 | EMV L1 v4.0   | Clauses
--------+----------------------------------+---------------+---------------+------------------------
 reader | type A frame delay after a card  | ok ( 6 )      | 3 of 6 bad    | 14443-3 6.2.1.2; EMV 4.8.2, A.4
```

EMV is the stricter one. A reader or card that follows ISO/IEC 14443 and is not made for payment
fails it, for example with 1172 / fc instead of 6780 / fc between a card's answer and the next command,
with an anticollision loop, a CID or higher bit rates of the card.

Checked:

| | |
|---|---|
| Frames | CRC, parity, length of type B frames (all EGTs together), sizes against FSD and FSC |
| Anticollision and activation | the order of the steps, BCC, cascade levels, parameters of REQB, RATS, PPS, ATTRIB, ATS and ATQB |
| Reader timing | guard time before a poll, delay after an answer (FDT, TR2), SFGT, how long it waits for an answer and when it repeats |
| Card timing | FDT on the bit grid and exactly n = 9 in the anticollision, TR0 + TR1, activation and frame waiting time, S(WTX) extension for the next answer only, quiet time after its own noise (EMD) |
| Blocks | coding, CID and NAD, block numbers of both sides, chaining of both sides with R(ACK), full blocks in a reader's chain (EMV), repetition of the last block, S(WTX) in pairs with the same WTXM from 1 to 59 and the largest FWT |
| Presence check | R(NAK) with the right number, answered with R(ACK), 5.1 ms apart (EMV), no more than three without an answer |
| DESELECT | answered in kind and within 65536 / fc, no block after it. EMV readers do not use it |

At the end it says whether the reader and the card look like EMV or only like ISO/IEC 14443, and why. The
reader is judged by what breaks EMV rules but none of ISO/IEC 14443, and by habits of EMV readers: polling for
both types, HLTA right after the ATQA, SELECT of 2PAY.SYS.DDF01, presence check with R(NAK).

The time stamps are good for +- 18 / fc for type A at 106 kbit/s, +- 64 / fc for type B and +- 160 / fc
at higher rates. A violation smaller than that is not reported. A trace holds frame durations up to 65534 / fc,
so the times after type B frames of more than about 50 bytes at 106 kbit/s are not judged.

Not in a trace: a field reset, so neither its length nor a wait that ends in one. TR0 and TR1 apart, each EGT,
the lengths of SOF and EOF, pauses and slopes.

**It is no conformance test.** ISO/IEC 10373-6 and the EMV test plans need calibrated coils, defined
positions and a tester that provokes errors. A clean trace says that nothing was wrong in this session.
A wrong CRC can also be the sniffer's.

## Live capture

`hf abc sniff --live` and `hf 14ab sniff --live` show each frame as it comes, with the annotations of the list.
Enter or the button stops. The frames are in the client then: `hf abc list -1`, `trace save -1`, `trace check -1 -t abc`
and `trace export -1 -t abc` work on them. A sniff may be longer than the memory of the device. It works over USB, BLE and Wi-Fi.

- A reader without a card polls all the time. Such commands without an answer are counted in one line,
  `90 polling commands without an answer`, the frames are in the client all the same. `--all` shows them.
- *Signal too strong* and *Type A card too weak* come up while it runs, so the antenna can be moved until they
  are taken back. Too strong: at the limit of the ADC in 1 of 5 places for an answer. Too weak: less than 5 ADC steps.
- The field of the reader: when it comes and goes. What it does between polling commands is left out.
- `-f <file>` writes each frame to a `.trace` file as it comes. It has all of them even if the client or the
  device goes away. `trace load` reads it.
- `--us` shows the times in microseconds.

Used on a PM5 at a reader, one capture with `--live` has a complete transaction of 11 commands and answers. Pending: whether the sender disturbs the
capture. A sniff with and one without `--live` of the same reader have to give the same frames. BLE and Wi-Fi are tested without a device only.

- `armsrc/sniff_live.c`: whenever the decoders have caught up with the FPGA one USB packet of 64 bytes goes out, if the
  endpoint is free, nothing waits. Records are sent once there is 1 kB of them or after 20 ms, with the level of the signal. When the memory is half
  full, or gets full, what is not sent yet moves to its beginning. If the host is too slow frames are lost, counted and told; the sniff goes on.
  When it takes nothing for 5 s, as after the client was killed, the sniff ends. USB only.
- Over BLE and Wi-Fi the same packets go to the wireless module, `bwm_fwd_begin()` and `bwm_fwd_add()` in
  `armsrc/bwm_forward.c`. The frame leaves by DMA (`bwm_uart_write_start()`), and only when the module has room for it, so
  the sniffer never waits. `bwm_fwd_writebuffer_sync()`, which the other commands use, would wait for up to 1 s.
- `client/src/snifflive.c`: the communication thread stores the frames, so a console that is slow or frozen loses none.
- The packets are `CMD_HF_ISO14443AB_LIVE` with `sniff_live_t` and whole trace records, see `include/pm3_cmd.h`.
- `armsrc/sniff_field.c`: the ADC of the processor measures the antenna while the decoders are idle, 16 conversions of some 20 us, the
  strongest counts. On from 1.0 V, off below 0.7 V, a step from a change of 0.2 V and an eighth. The voltage
  depends on the place and the tuning of the antenna, it is good for steps but no field strength: the client tells on and off only. The changes stand behind the records of
  a packet, with the time of the trace: `sniff_field_t`. Clients that do not know them skip them. The time is that of the first or last
  conversion with a field, right to about 0.1 ms. A field that is off for less than 0.4 ms
  is not seen. The limits are from the driver's scale. On a PM5 they are **not good enough yet**: at a reader that turns its field off for 7 to 13 ms
  once a round most of that was missed. The sensor is read only when the decoders are idle, and without a field it has spikes above 0.7 V. With the
  field it reads about 30 V. A summary comes at the end of every sniff.
- After 316 s the 32 bit time stamps start over. The list shows that, `trace check` and `trace export` count on.

`tools/pm5_sniff_sim/test_live.py` tests both ends without a device: the sender against a host that is slow, stalls or
does not read and against a wireless module that stalls, drops frames or answers no more, the client against a stand-in for the device.

What waits while the radio stalls is in the trace memory, about 400 kB, and 11 kB in the module. A minute of a card that is read
as fast as it goes, blocks of 256 bytes without a pause, the radio stalls for 300 ms every 3 s. Lost frames, simulated:

| Speed of the link | 106 | 212 | 424 | 848 kbit/s |
|---|---|---|---|---|
| 140 kB/s, Wi-Fi | 0 | 0 | 0 | 0 |
| 100 kB/s, BLE | 0 | 0 | 0 | 0 |
| 80 kB/s, BLE, older module firmware | 0 | 0 | 0 | 13 % |
| 50 kB/s | 0 | 0 | 0 | 43 % |
| 20 kB/s | 0 | 11 % | 51 % | 73 % |

The first three speeds are those the changelog has for the module. A phone or a PC far away gets less. Not done: smaller records. In
this traffic they would save about 10 %, which changes little.

Next: one JSON line a frame to a file or a TCP port for other programs, and a GUI on top of it.
