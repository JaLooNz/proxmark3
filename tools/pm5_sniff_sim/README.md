# Test bench of the combined sniffer of the Proxmark5

Runs the sniffer without a device: a signal generator makes what the ADC sees, the FPGA sources run in
Verilator together with the decoders of the firmware, taken out of `armsrc`. When the firmware sets a bit
rate the FPGA gets it, some words are lost meanwhile, as on the device.

```
signal_gen  -> adc.hex    ->  testbench ( FPGA <-> decoders of the firmware )  -> frames, sim.trace
            -> expect.txt, the frames that are in it
```

Needs a C and a C++ compiler, Python 3 and Verilator (it is in the OSS CAD Suite):

```
make                                 # build/signal_gen, testbench
./bench.py -s 1                      # one seed of each condition, about a minute on two cores
./bench.py -o before.json            # all, keep the results
./bench.py -c before.json            # after a change: which conditions became better or worse
./test_scenarios.py                  # what a PM5 met at two readers, half a minute
./test_ranges.py                     # the same over ranges, `-v` tells where frames are lost, two minutes
./test_felica.py                     # FeliCa in the middle of a type A or B session, half a minute
./test_live.py                       # live capture, needs the client
./test_signal.py                     # `hf abc signal`, needs the client and build/signal_gen
```

One session by hand, a type B card at 106 kbit/s and a reader with a modulation index of 70 %:

```
mkdir -p /tmp/s && cd /tmp/s
G=1200 Q=20 BMI=0.7 $PM3/tools/pm5_sniff_sim/build/signal_gen 1 20 20 1.5 B00
$PM3/tools/pm5_sniff_sim/build/testbench       # `testbench 1181` with FeliCa
```

`signal_gen.c` tells what can be set. `sim.trace` opens in the client with `trace load`.

Instead of rates the plan can name a scenario, run it with `testbench 1181`:

| Plan | What |
|---|---|
| `full` | type A activation, an EMV transaction, type B, field resets |
| `uid4`, `uid7`, `uid10` | type A activation with that UID length, two EMV commands |
| `errors` | wrong CRC, wrong parity, a lost answer |
| `random` | random sessions with some of these errors |
| `collide` | two to five cards at once, type A and B |
| `felica` | polling, services, read, write, system code |
| `lengths` | a type A card with answers of 22, 37, 46, 74, 119, 134, 163, 191 and 256 bytes, made-up data |
| `rounds` | a PC/SC reader with a card that stays on it: WUPA, ANTICOLLISION and SELECT, silence, a WUPA that the selected card does not answer, HLTA. The field stays on. `ROUNDS`, `QUIET` ms a round |
| `pay_a`, `pay_b` | a payment, the card answers up to `LATE` ms late, with records of 199 and 256 bytes and S(WTX) (type A) |
| `polling` | a payment reader without a card: REQB, WUPA and VASUP in its order or that of `ORDER`, the field off once a round |
| `pcsc` | a round of a PC/SC reader without a card: type A and B, FeliCa, Innovatron and PicoPass, the field off three times |
| `removed` | the card is taken away in the middle of an answer and comes back after a reset of the field |

`sim.field` tells when the field of the reader went on or off, as `sample:on:level`.

| File | What |
|---|---|
| `signal_gen.c` | signal generator: reader, card, antenna, AC coupling, ADC, noise |
| `testbench.cpp` | clock, ADC, SPI and SSC around the HF side of the FPGA image, and the loop to the decoders |
| `make_decoder.py` | takes the decoders out of the firmware sources |
| `bench.py` | the conditions and the count of the frames |
| `test_arm.py` | an ARM as slow as that of a PM5, see below |
| `test_felica.py` | FeliCa in the middle of a type A or B session |
| `test_scenarios.py` | the scenarios from real readers, see below |
| `test_ranges.py` | the same with the signal, the times and the order of the polling drawn from ranges |
| `test_live.py`, `live_host.c`, `live_air.c` | tests of `hf abc sniff --live`, sender and client, needs the client |
| `test_signal.py` | tests of `hf abc signal`: signals as `hf sniff` records them |

## The time the ARM takes

The decoders have 64 carrier cycles for each period of 64, of which there are 212000 a second. While a type A reader is silent, the FPGA
sends two words a period. If the decoders are slower, the DMA overtakes them and up to 512 words are lost. With `ARM=1` the
test bench takes as long for the words as the ARM of a PM5 did, `ARM=1.2` 1.2 times as long. `test_arm.py` runs a payment and the idle
rounds of a reader that way, for a phone at a spot without clipping, a stronger one and two with clipping. Any lost data fails.

An older version of the sniffer with today's bench: `make ROOT=<its checkout> FPGA=<its checkout>/fpga BUILD=<directory>`, then
`./test_arm.py -t <directory>/testbench`. It needs `sniff14ab_behind()`, versions before do not notice what they lose.

| Version | PM5, 4 payments, 32 answers | Here, the same 8 lengths, spot without clipping |
| --- | --- | --- |
| tables in the flash | 11 right: 22 bytes 4 of 4, 37, 46 and 74 2 of 4 each, 119 1 of 4, longer none. 380 to 574 losses a payment | 13 right: 3, 3, 2, 3, 1, then 1, 0, 0 of 4. 107 losses in four sessions |
| tables in RAM | 32 right, 49 to 76 losses a payment. Idle: one a round, 1.17 ms each | 28 right, 18 losses in four sessions. Idle: 5 in 6 rounds, 1.18 ms each |
| short way for silence | not run yet | 32 right, none lost, up to `ARM=1.2`. At 1.3 it loses data |

Measured on a PM5 on 2026-12-29, with a phone beside a PC/SC reader:

- the answers that came through by their length, how often data was lost, and for how long
- the times of the reader's commands in a round, from a recording, and about 88 to 100 ms a round, the field on all the time
- the phone's signal: 82 to 85 of 255 steps from top to bottom where nothing is cut off (`WAVE=0.8`), and the shapes at the limits of the ADC

Fitted to that, by trial:

- 64.9 cycles a period in silence for the version with its tables in RAM: it loses data once in about 90 ms
- what a word takes longer with the tables in the flash. The answers by length match that way, the number of losses is lower than on the PM5

Assumed:

- how the time of a period is split between its two words, and the time of each step of `sniff14ab_silence()`: from the
  instructions, times what the ARM took longer than its instructions in the version before. So the last row is a forecast, not a result
- how late the phone answers, 20 to 60 ms. Whether a loss hits an answer is chance: the version with its tables in RAM lost some here,
  and none of the 32 on the PM5
- all data, the UID included, is made up. The recordings are not part of this repository

## Scenarios from real readers

On 2026-12-28 a PM5 sniffed a payment reader with a type A and a type B card and lost frames that `bench.py` had not
missed. `test_scenarios.py` has signals that show the same. Frames right of four seeds each, commands / answers:

| Signal | before `adb6d87` | before `8aec475` | before `d33425d` | now |
|---|---|---|---|---|
| Strong reader, type B payment | **4 / 4** of 56 / 56 | all | all | all |
| Strong reader, polling | **44** of 148 | all | all | all |
| Strong reader, type A card that answers up to 37 ms late | 80 / **32** of 80 / 80 | 80 / **32** | 80 / 77 | 80 / 77 |
| The strongest card there | 80 / **0** of 80 / 80 | 80 / **0** | 80 / 74 | 80 / 74 |
| Weak type A card, pauses of the reader below the limit of the ADC | 80 / 54 of 80 / 80 | 80 / 54 | **65** / 60 | 80 / 63 |

The phone (`WAVE`) lost a third of its answers before the decoder went by the stronger half of a bit: a 0 whose edges were not where the
decoder looked for them had some signal in both halves and was taken for a 1, as if two cards had answered.

`-t` runs the tests with the test bench of another version. The other scenarios, the field off without a strong reader, a card
that is taken away and several cards, had no fault of their own, they are there to keep it that way.

`test_ranges.py` draws every session from ranges, those of the recordings and wider ones for other readers and cards. The same number of
sessions (`-n`) gives the same ones.

### What was measured

143 raw recordings of a payment reader and 81 traces, 50 raw recordings of a PC/SC reader without a card, one PM5. The numbers only, the recordings
have card data and are not here.

| | Measured | Here |
|---|---|---|
| Type B edge at the limit of the ADC | payment reader 48 to 72 cycles at the top, 56 to 104 at the bottom, PC/SC reader 32 to 48 | `EDGE` 48 to 72, by `G` |
| Way back from the limit | exponential, about 27 cycles, five edges read by hand | `AC` 24 to 32 |
| Level between frames | 20 to 96 ADC steps to the side of a strong field | `BIAS` |
| Card, peak to peak | 12 to 151 steps of 8 bits | card level 14 to 175 |
| Card, direction | it makes the field at the PM5 **stronger**: -102 at one side, +41 at the other | card level below 0 |
| A phone as the card | 43 long answers, one waveform for each pair of bits, its clock 62 ppm off | `WAVE`, the waveform is in `signal_gen.c`, 0.2 to 1.2 times as strong |
| The same phone closer by | two transactions, its answers reach both limits of the ADC | `SHAPE` 1 and 2, `WAVE` 0.6 to 1.1 |
| Noise | 0.9 to 2.6 ADC steps, standard deviation | noise 0.5 to 1.6 |
| Clock | the payment reader 7 to 11 ppm from the PM5, the PC/SC reader 62 ppm. One PM5 | `ppm`, -100 to 100 |
| Answers | type A up to 37 ms after the command, type B 42 ms | `LATE` |
| Field off | payment reader 7.1 to 8.5 and 13.4 ms, PC/SC reader 5.1 and 5.4 ms | `OFF`, plan `pcsc` |

**Not measured**: `Q`, `DT`, `BMI`, a weak reader, an antenna that is off, two cards at once. The bytes are made up.

### Not solved

- **A weak reader and an antenna that is 500 to 900 kHz off.** The sniffer loses half of the type A commands, and with `G=700 Q=35 DT=700` all of
  them. Before `8aec475` it lost none. A type A edge near the limit of the ADC makes it ask for pauses that go to the top 1/16 of the range
  (`&x_now[11:8]`), and here they do not. With the top quarter (`&x_now[11:10]`) all of them come through at `G=700`, and the signals as measured are as good as before.
  Cards that make the field weaker, which was not seen, lose answers then. Not seen on a device.
- **Type B edges that stay at the limit for more than about 80 cycles.** All type B commands are lost, a bit has 128 cycles. The payment reader has up to 72
  at the top, so there is little room.

- **A card much stronger than that phone.** From about 1.2 times its signal on, the bursts of the card stay at the limit as long as a pause of the reader
  begins, and the FPGA takes them for commands. Its answers are lost then, the commands of the reader are not.

They are in the tests, but do not count.

The simulation has all the time it needs. Whether the ARM keeps up shows on a device only.

These scripts go further. The first one needs the core of the viewer, with its decoder, compiled into `build/viewer.jar`:

```
CLASSPATH=kotlinx-coroutines-core-jvm.jar ./build_viewer.sh <checkout of the viewer>
```

| Script | What |
|---|---|
| `decoder_crosscheck.sh` | do viewer and firmware decode the same frames |
| `make_trace.sh` | writes a trace to open in the viewer |

The model is a simple one: one resonant circuit, load modulation in amplitude only, no phase, no coupling back
to the reader. It shows what breaks a decoder and whether a change helps, it is no proof for a real antenna.
