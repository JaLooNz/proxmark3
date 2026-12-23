<a id="Top"></a>
# PM5: sniffing ISO14443-A and B together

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

The sniffer is an FPGA image of its own, `fpga_pm5_hf_14ab`. The firmware carries it and loads it
into the FPGA's SRAM for the time of the sniff. The FPGA's flash is not written, and the image in it
is the stock one.

| File | What |
|---|---|
| `fpga/pm5/fpga_pm5_hf_14ab.v` | top of the image, commands from the ARM |
| `fpga/pm5/hi_iso14443ab.v` | reader slicers, polling command detectors, link to the ARM (the word format is there) |
| `fpga/pm5/hi_iso14443ab_demod.v` | card demodulators |
| `armsrc/iso14443ab.c` | decoders, trace |
| `client/src/tracecheck.c` | `trace check` |
| `client/src/traceexport.c` | `trace export` |

A reader that asks for more than 106 kbit/s (PPS, ATTRIB) is noticed and reported, the higher rates are
not followed. The next polling command is seen again.

## Results so far

All of it is from simulated signals, the FPGA sources run in Verilator and the decoders are those of
the firmware. **It has not run on a device yet.**

## The sniffer against the signal limits of the standards

Compared with ISO/IEC 14443-2:2020, ISO/IEC 14443-3:2018, ISO/IEC 10373-6:2025 and the EMV
Contactless Interface Specification v4.0 (January 2026). *Tested* means in simulation.

| Property | Limits | Sniffer |
|---|---|---|
| Carrier frequency | 13.56 MHz +- 7 kHz (516 ppm) | meets, tested to 800 ppm. At 500 ppm 1 % of the frames or less is lost |
| Type A pause, 106 kbit/s | t1 28 - 41 / fc, rise and fall times | meets, tested with random values |
| Type A overshoot after a pause | to 10 % | not tested |
| Type B modulation index | 7 - 15 % | meets, tested from 8 to 14 % |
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
