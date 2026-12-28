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
./test_scenarios.py                  # what a PM5 met at a payment reader, half a minute
./test_check.py                      # the rules of `trace check`, needs the client
./test_live.py                       # live capture, needs the client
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
| `exceptions` | malformed, too long and out of sequence frames of the reader |
| `pcd_exceptions` | the same of the card, and a reader that refuses them. With `PCDX=1` one that goes on as if they were good. One answer comes after the waiting time |
| `pay_a`, `pay_b` | a payment, the card answers up to `LATE` ms late, with records of 199 and 256 bytes and S(WTX) (type A) |
| `polling` | a payment reader without a card: REQB, WUPA and VASUP in its order, the field off once a round |
| `removed` | the card is taken away in the middle of an answer and comes back after a reset of the field |

`sim.field` tells when the field of the reader went on or off, as `sample:on:level`.

| File | What |
|---|---|
| `signal_gen.c` | signal generator: reader, card, antenna, AC coupling, ADC, noise |
| `testbench.cpp` | clock, ADC, SPI and SSC around the HF side of the FPGA image, and the loop to the decoders |
| `make_decoder.py` | takes the decoders out of the firmware sources |
| `bench.py` | the conditions and the count of the frames |
| `test_scenarios.py` | the scenarios from a real reader, see below |
| `test_live.py`, `live_host.c`, `live_air.c` | tests of `hf abc sniff --live`, sender and client, needs the client |
| `test_check.py` | tests of `trace check`, with what it has to find in `test_check*.txt` |

## Scenarios from a real reader

On 2026-12-28 a PM5 sniffed a payment reader with a type A and a type B card and lost frames that `bench.py` had not
missed. `test_scenarios.py` has signals that show the same. Frames right of four seeds each, commands / answers:

| Signal | before `adb6d87` | before `8aec475` | before `d33425d` | now |
|---|---|---|---|---|
| Strong reader, type B payment | **4 / 4** of 56 / 56 | all | all | all |
| Strong reader, polling | **44** of 148 | all | all | all |
| Strong type A card that answers up to 8 ms late | 80 / **32** of 80 / 80 | 80 / **32** | 80 / 78 | 80 / 78 |
| Weak type A card, pauses of the reader below the limit of the ADC | 80 / 49 of 80 / 80 | 80 / 49 | **64** / 60 | 80 / 58 |

`-t` runs the tests with the test bench of another version. The other scenarios, the field off without a strong reader, a card
that is taken away and several cards, had no fault of their own, they are there to keep it that way.

What is from the PM5: a reader that drives the ADC to its limit at every edge of type B and takes about 100 cycles to come back,
a type A card whose answers were lost when they came later than about 1 ms, the lengths of the records, the order and the times of the polling, the field
off for 7.5 or 13.2 ms, and commands that broke with a card further away. **Found by trying** until the simulated sniffer
lost the same frames: `G`, `AC`, `BMI`, `Q`, `DT`, the card level, the noise and how late each answer comes. The bytes are made up.

Not solved: with an antenna that is 700 kHz off, a Q of 35 and a weak reader (`G=700`) the sniffer loses every type A command. Before
`8aec475` it lost none. A type A edge near the limit of the ADC makes it ask for pauses that go to the top 1/16 of the range, and here they
do not. The test shows it, but does not count it. Not seen on a device.

These scripts go further. All but the last two need the core of the viewer, with its decoder and its conformance
tests, compiled into `build/viewer.jar`:

```
CLASSPATH=kotlinx-coroutines-core-jvm.jar ./build_viewer.sh <checkout of the viewer>
```

| Script | What |
|---|---|
| `run_all_via_siggen.sh` | which conformance cases the simulated signal can show |
| `stress_siggen.sh` | random signals, does every stage come through |
| `decoder_crosscheck.sh` | do viewer and firmware decode the same frames |
| `analog_tests.sh` | how far off, weak or noisy a signal still decodes |
| `make_trace.sh` | writes a trace to open in the viewer |

The model is a simple one: one resonant circuit, load modulation in amplitude only, no phase, no coupling back
to the reader. It shows what breaks a decoder and whether a change helps, it is no proof for a real antenna.
