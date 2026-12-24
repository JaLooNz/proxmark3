# Test bench of the combined sniffer of the Proxmark5

Runs the sniffer without a device: a signal generator makes what the ADC sees, the FPGA sources run in
Verilator, and the decoders of the firmware, taken out of `armsrc`, turn the result into frames.

```
signal_gen  -> adc.hex ->  testbench (FPGA)  -> words.txt ->  decoder (firmware)  -> frames, sim.trace
            -> expect.txt, the frames that are in it
```

Needs a C and a C++ compiler, Python 3 and Verilator (it is in the OSS CAD Suite):

```
make                                 # build/signal_gen, testbench, decoder
./bench.py -s 1                      # one seed of each condition, about a minute on two cores
./bench.py -o before.json            # all, keep the results
./bench.py -c before.json            # after a change: which conditions became better or worse
./test_check.py                      # the rules of `trace check`, needs the client
```

One session by hand, a type B card at 106 kbit/s and a reader with a modulation index of 70 %:

```
mkdir -p /tmp/s && cd /tmp/s
G=1200 Q=20 BMI=0.7 $PM3/tools/pm5_sniff_sim/build/signal_gen 1 20 20 1.5 B00
$PM3/tools/pm5_sniff_sim/build/testbench && $PM3/tools/pm5_sniff_sim/build/decoder
```

`signal_gen.c` tells what can be set. `sim.trace` opens in the client with `trace load`.

| File | What |
|---|---|
| `signal_gen.c` | signal generator: reader, card, antenna, AC coupling, ADC, noise |
| `testbench.cpp` | clock, ADC, SPI and SSC around the HF side of the FPGA image |
| `make_decoder.py` | makes the decoder program out of the firmware sources |
| `bench.py` | the conditions and the count of the frames |
| `test_check.py` | tests of `trace check`, with what it has to find in `test_check*.txt` |

The model is a simple one: one resonant circuit, load modulation in amplitude only, no phase, no coupling back
to the reader. It shows what breaks a decoder and whether a change helps, it is no proof for a real antenna.
