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

`sim.field` tells when the field of the reader went on or off, as `sample:on:level`.

| File | What |
|---|---|
| `signal_gen.c` | signal generator: reader, card, antenna, AC coupling, ADC, noise |
| `testbench.cpp` | clock, ADC, SPI and SSC around the HF side of the FPGA image, and the loop to the decoders |
| `make_decoder.py` | takes the decoders out of the firmware sources |
| `bench.py` | the conditions and the count of the frames |
| `test_live.py`, `live_host.c`, `live_air.c` | tests of `hf abc sniff --live`, sender and client, needs the client |
| `test_check.py` | tests of `trace check`, with what it has to find in `test_check*.txt` |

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
