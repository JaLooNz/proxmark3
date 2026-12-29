<a id="Top"></a>
# PM5: sniffing ISO14443-A, B and FeliCa together

`hf 14ab sniff` follows a reader that polls for both types. It listens to the reader for both
all the time; the card side follows the last polling command (REQA, WUPA, VASUP-A or REQB, WUPB,
VASUP-B). A timeout, HLTA, HLTB, DESELECT or a field reset needs no special case: the next polling
command switches, also in the middle of a card's answer.

```
hf 14ab sniff
hf 14ab list
trace export -t 14ab -f mytrace
```

`hf abc sniff` listens for FeliCa as well, in the same session:

```
hf abc sniff
hf abc list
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
| `client/src/hfsignal.c` | `hf abc signal` |
| `client/src/traceexport.c` | `trace export` |

212, 424 and 848 kbit/s are followed for both types and in both directions: the firmware reads the rates
out of the PPS or ATTRIB and sets them once the card confirmed them. A polling command ends them.

## Who does what
Sniffing on a PM5 is split between its FPGA, its processor (ARM) and the PC. What they pass on has five levels, each made out of the one before:

- 🟠 **RF field**: the reader's power, on or off.
- 🟣 **Signal**: the small, fast changes of that field by which reader and card talk.
- 🔵 **Bits**: the zeros and ones read out of the signal.
- 🟢 **Frames**: all the bytes that one side sends in one go, with a checksum (CRC).
- 🟤 **APDUs**: the commands and answers inside the frames. One can be spread over several frames, only the PC puts them together.

The same small example at each level, with made-up bytes:

```mermaid
flowchart TB
    f["🟠 <b>RF field</b>: reader power<br/>on, off for 5 ms, on<br/>▇▇▇▇▇▁▁▁▇▇▇▇▇"]
    s["🟣 <b>Signal</b>: small and fast<br/>changes of the field<br/>▇▇▁▇▇▇▇▁▇▇▁▇"]
    b["🔵 <b>Bits</b>: zeros and ones<br/>0100 0000 = the byte 02"]
    r["🟢 <b>Frame</b>: bytes sent in one go<br/>02 · 00 B0 00 00 04 · 5D 18<br/>02: number of the block<br/>5D 18: checksum (CRC)"]
    a["🟤 <b>APDU</b>: a command<br/>or answer, out of one or more frames<br/>00 B0 00 00 04<br/>= read 4 bytes"]
    f ==>|"reader and card talk,<br/>PM5 FPGA measures"| s
    s ==>|"PM5 FPGA or firmware<br/>decides 0 or 1"| b
    b ==>|"PM5 firmware<br/>finds start and end"| r
    r ==>|"PC only: client,<br/>trace export, ProxView"| a
    classDef field fill:#fed7aa,stroke:#c2410c,stroke-width:2px,color:#111
    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef bits fill:#bfdbfe,stroke:#1d4ed8,stroke-width:2px,color:#111
    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef apdu fill:#e7d3c4,stroke:#78350f,stroke-width:2px,color:#111
    class f field
    class s signal
    class b bits
    class r frames
    class a apdu
    linkStyle 0,1,2,3 stroke:#64748b
```

Who makes what, for every card type. The colour of a box is the level that leaves it:

```mermaid
%%{init: {"flowchart": {"nodeSpacing": 14, "rankSpacing": 30, "padding": 8, "subGraphTitleMargin": {"top": 4, "bottom": 32}}}}%%
flowchart LR
    subgraph fpga ["<b>PM5 FPGA</b><br/>in: 10 bits, 13.56 MHz"]
        w1["<b>RF field</b><br/>not measured here"]
        a1["<b>Type A</b><br/>Reader: 🟣 on or off,<br/>212 to 848 kbit/s ○<br/>Card, 106 kbit/s:<br/>🟣 strength<br/>Card, 212 to 848 kbit/s:<br/>🔵 bits ○"]
        b1["<b>Type B</b><br/>Reader, 106 kbit/s:<br/>🟣 on or off<br/>Reader, 212 to 848 kbit/s:<br/>🔵 bits ○<br/>Card: 🔵 bits"]
        f1["<b>FeliCa</b><br/>212 and 424 kbit/s<br/>Both sides: 🔵 bits"]
        i1["<b>Innovatron, type B’</b><br/>Reader: 🟣 on or off<br/>Card: – not decoded"]
        p1["<b>PicoPass</b><br/>Reader: 🟣 on or off<br/>Card: – not decoded"]
        r1["<b>Any, raw recording</b><br/>🟣 8 bit samples,<br/>1.7 MB/s"]
    end
    subgraph arm ["<b>PM5 firmware</b><br/>in: 16 bits per 4.7 us"]
        w2["Voltage of the<br/>antenna: 🟠 on, off"]
        a2["🔵 Bits, then<br/>🟢 frames of both"]
        b2["🔵 Bits, then<br/>🟢 frames of both"]
        f2["🟢 Frames of both,<br/>from a card ○"]
        i2["🟢 Polls after a type<br/>B one, ▲ all (15)"]
        p2["🟢 Polls after a type<br/>B one, ▲ all (15)"]
        r2["🟣 0.22 s, then<br/>memory is full"]
    end
    subgraph pc ["<b>PC</b><br/>in: USB 1.2 MB/s"]
        w3["Tells 🟠 on, off<br/>▲ in the trace (11)"]
        a3["🟢 Checks frames<br/>🟤 APDUs"]
        b3["🟢 Checks frames<br/>🟤 APDUs"]
        f3["🟢 Checks frames<br/>No APDUs"]
        i3["🟢 Checks and<br/>names the poll"]
        p3["🟢 ▲ Names<br/>the poll (15)"]
        r3["🟣 Picture,<br/>report"]
    end
    w1 ~~~ w2 ==> w3
    a1 ==> a2 ==> a3
    b1 ==> b2 ==> b3
    f1 ==> f2 ==> f3
    i1 ==> i2 ==> i3
    p1 ==> p2 ==> p3
    r1 ==> r2 ==> r3
    key["<b>Key</b>: colour = what goes on<br/>🟠 RF field: on, off 5 ms, on<br/>🟣 Signal: ▇▇▁▇▇▇▇▁▇<br/>🔵 Bits: 0100 0000<br/>🟢 Frames: 02 00 B0 … 18<br/>🟤 APDUs: 00 B0 00 00 04<br/>– not decoded: heard, but<br/>nothing here can read it<br/>○ not tried with a card<br/>on a PM5 yet<br/>▲ (15) comes with open<br/>pull request 15, others<br/>the same, not merged<br/>✕ What is dropped: in the<br/>pictures for each type"]
    classDef field fill:#fed7aa,stroke:#c2410c,stroke-width:2px,color:#111
    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef bits fill:#bfdbfe,stroke:#1d4ed8,stroke-width:2px,color:#111
    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef apdu fill:#e7d3c4,stroke:#78350f,stroke-width:2px,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    classDef none fill:#e5e7eb,stroke:#6b7280,stroke-width:2px,stroke-dasharray:2 4,color:#111
    class w1 none
    class a1,i1,p1,r1,r2,r3 signal
    class b1,f1 bits
    class w2,w3 field
    class a2,b2,f2,i2,p2,f3,i3,p3 frames
    class a3,b3 apdu
    class fpga,arm,pc box
    class key key
    linkStyle 1,2,3,4,5,6,7,8,9,10,11,12,13 stroke:#64748b
```

▲ in an open pull request, its number in brackets. ○ not tried with a card on a PM5. – not decoded: heard, but nothing here can read it. Rates are in kbit/s, a cycle is one of the 13.56 MHz.
FeliCa needs `hf abc sniff`, `hf 14ab sniff` has A and B only. Live frames go over BLE and Wi-Fi as well.

| | FPGA | ARM firmware | Client on the PC | What decides it |
|---|---|---|---|---|
| Raw signal, `hf sniff` | A sample of 8 bits every 8 carrier cycles, 1.695 MB/s | Fills its memory, about 0.22 s, then sends it | Shows and saves it, `hf abc signal` measures it | USB full speed carries 1.2 MB/s at most, so no live raw signal |
| Reader, type A and B | Finds pauses and edges, slices them to bits | Puts frames together | Names the commands | Edges need every carrier cycle |
| Card, type A at 106 kbit/s | Strength of the subcarrier, 4 values a bit half | Decides the bits, follows the clock of the card | | A wrong threshold in the FPGA could not be repaired later |
| Card, type B, and type A above 106 kbit/s | Demodulates to bits | Puts frames together | | One bit lasts 16 cycles at 848 kbit/s |
| FeliCa | Finds the preamble, gives bits | Puts frames together | Names the commands, checks them | |
| Type A or B | Switches the card side at a polling command | Chooses the decoder | Lists both in one trace | The answer to REQA starts 86 us after it, too soon for the PC |
| Bit rate after PPS or ATTRIB | Switches when it is told to | Reads the negotiation, tells the FPGA | | As above, so the ARM has to decode in any case |
| Two cards at once, type A | | Notes bits with signal in both halves | Shows them | |
| Signal at the limit of the ADC, card level | Measures them | Counts and averages, sends them with live frames | Warns live | |
| Reader's field, on, off and steps | | Its own ADC reads the antenna voltage | Tells it live | The signal to the FPGA is AC coupled, it has no absolute level |
| APDUs, type A and B | | | The list names the APDU in a first block, type A only. `trace export` and ProxView join the blocks | They need whole frames only, no speed |
| Trace, live frames | | Keeps the trace, sends it by USB, BLE or Wi-Fi | Prints, saves, tells what was lost | The ARM has 4.7 us for a word of the FPGA, sending comes second |
| CSV and XML | | | `trace export` | Not urgent, and the PC has the memory for it |
| Card and reader characteristics, verdict | | Live, type A card: adds up what it measures while it decodes | Live: tells changes, a report at the end. `hf abc signal`: details, from a raw recording | Details need the raw signal, which can not come live |

In open pull requests: RF OFF / ON in the trace (11), type A answers in noise (13), Innovatron and PicoPass polls (15), no loss while the ARM is behind (16),
type A bits by their stronger half (20), a card at the limit of the ADC (21).

What each stage does with a type, block by block, and what gets dropped on the way: [PM5-14AB-SNIFF-STAGES.md](PM5-14AB-SNIFF-STAGES.md).

## FeliCa

212 and 424 kbit/s, the rate is found per frame. Reader and card send the same frames and neither has
a subcarrier, so there is one receiver for both, and it needs no polling command: it locks to the
preamble, in either polarity, and starts with the sync code B2 4D. While a frame runs the type A and B
decoders are off. A command has an even code and an answer an odd one, that is how the trace tells
them apart. The time of a frame counts from 48 bits before the sync code; a longer preamble does not show.

The polls of a reader came through at both rates on a PM5, see below. A FeliCa card was never tried on a device.
In simulation all frames came through at 212 and 424 kbit/s, 500 ppm off, with a modulation index of
8 to 30 %, an approaching card and power steps, also in sessions that change between A, B and FeliCa.
Frames are lost with a card at the edge of the ADC's resolution and with an antenna of a high Q, see the table below.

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

A second reader, a PC/SC reader uTrust 4700 F that polls for FeliCa, Innovatron and PicoPass too, on 2026-12-28 and 29. These runs had the changes of
the pull requests 11, 13, 15 and 16, which are not merged yet:

| Test | Result |
|---|---|
| No card, 3 runs of 9 s with each of two compilers | no command lost, no broken frame, no false card frame. All FeliCa polls came, at 212 and at 424 kbit/s |
| No card, times the field is off | three a round, 5.1 to 5.4 ms, as in the raw signal |
| No card, live view with all polls, 3 runs of about 12 s | the same commands as without it |
| A phone with a test payment card, type A, 16 transactions with 4 versions of the decoder | 128 of 128 commands, but only 58 of 128 answers right. The long ones had wrong bits, pull request 20 is for that. The buffer almost certainly ran over as well, how much was lost and which frames that cost is not known |
| The same phone at a similar place, 4 transactions with the changes of 20 and a count of lost words | 32 of 32 commands, 11 of 32 answers. None of those that could be compared was wrong, but none of the 12 longest came: the processor is too slow for them, the summary tells of lost data |
| The same with the decoder loop in RAM as well | 32 of 32 commands, 32 of 32 answers. Losses of about 1 ms were still reported, also without a payment |
| The same phone after it was moved, its signal at the limits of the ADC | none of its answers logged as one, in 7 transactions. Pull request 21 is for that |

The loop in RAM and a change for the short losses are pull request 24, not merged yet either. Tested in simulation only: the change for the short losses,
and 21 with a signal at the limits of the ADC.

Pending, not tested on a device:

- both cards close to the reader with the firmware as it is now, and any plain card at the second reader
- more readers and cards, and more than one PM5
- 212, 424 and 848 kbit/s with type A and B
- a FeliCa card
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
| EMD, noise of the card before its answer | ignored when it ends 1280 / fc before the answer (EMV) | met in simulation, for the test pattern of ISO/IEC 10373-6, two whole bytes, random pieces and one long piece: the answer is still decoded, in a few sessions at higher rates not. Pieces with a character in them are in the trace; smaller ones are counted at the end of the sniff. The level V(E) can not be measured |
| Reader power control, approaching card | not in the standards | tested, steps to 50 % and approach from a quarter of the coupling |

What this sniffer can not measure, because the signal is AC coupled and not calibrated: field strength
in A/m, the modulation index, the load modulation amplitude in mV, the Q factor of the antennas. The
card level it prints is in steps of the ADC and good for comparisons only.

## Card and reader characteristics: `hf abc signal`

It takes a raw recording and tells what the signal of the reader and the card is like:

```
hf sniff; hf abc signal
hf sniff; data save -f myrecording
hf abc signal -f myrecording -v
```

| Reported | What it is |
|---|---|
| Swing, levels, time at a limit | how strong the card is, and how much of an answer is cut off at the limits of the ADC |
| Left after a bit | what remains of a modulated half at the end of the silent one after it, type A |
| Parity right | answers of a type A card without a parity error |
| Answers after | from the end of the command to the answer |
| Pauses, command to command, field off | of the reader. An edge at the limit of the ADC has no depth that can be read |
| Flat at the start | nothing came for so long after an edge at the very start. Up to 50 ms the field was probably off, no command before it proves that; a longer time can be a silent reader as well. It counts as field off if it is as long as the others in the recording |
| Reader against ours | difference of the two clocks, from the slow wave it makes in the silence. Which one is slower comes from a long answer |

The verdict says what to change, such as a card that is too strong. `-v` has a line for each frame, without its contents.

- 106 kbit/s, and FeliCa. Faster frames of type A and B are counted as others, or as the type they look like.
- There is no field strength in it, the signal is AC coupled.
- There are two samples in a period of the subcarrier. Where both fall on its zero crossings it hardly shows, with 62 ppm every 9.5 ms. Type A answers are
  read across that, by the shape of their bits. A weak one can be missed, and one of type B can seem to begin late.
- A recording with another sampling rate than that of `hf sniff` gets a warning and no verdict. So does one with mostly commands above 106 kbit/s.
- A direction of the clock needs a difference of about 32 ppm and an answer of 256 bytes, it has to move by more than a sample.
- The analysis takes the signal in blocks as it comes (`client/src/hfsignal.h`). Live, there is no raw signal to feed it with. `hf abc sniff --live` tells what the
  decoder measures instead, see [Live capture](#live-capture).

`tools/pm5_sniff_sim/test_signal.py` tests it with recordings from the signal generator. The analysis also ran on a PC, as a program of
its own, over real recordings at two readers: 58 with and without a phone, and 143 with and without plain cards, these after the fixes they led to
as well. Pending: the command straight after `hf sniff` on a PM5.

## Live capture

`hf abc sniff --live` and `hf 14ab sniff --live` show each frame as it comes, with the annotations of the list.
Enter or the button stops. The frames are in the client then: `hf abc list -1`, `trace save -1`
and `trace export -1 -t abc` work on them. A sniff may be longer than the memory of the device. It works over USB, BLE and Wi-Fi.

- A reader without a card polls all the time. Such commands without an answer are counted in one line,
  `90 polling commands without an answer`, the frames are in the client all the same. `--all` shows them.
- *Signal too strong* and *Type A card too weak* come up while it runs, so the antenna can be moved until they
  are taken back. Too strong: at the limit of the ADC in 1 of 5 places for an answer. Too weak: less than 5 ADC steps.
- The field of the reader: when it comes and goes. What it does between polling commands is left out.
- *Type A card: level 20 ADC steps, 23 % left after a bit* comes up when there is a card, and again when its level changes by half or what is left by 10 %.
  *Clock difference: about 70 ppm, the reader is slower* comes once, when it is clear.
- When the sniff ends there is a report of the card and the reader: frames, times to an answer, levels, what is left after a bit, places at the limit of the ADC,
  the clock difference, and whether the signal was fine.
- `-f <file>` writes each frame to a `.trace` file as it comes. It has all of them even if the client or the
  device goes away. `trace load` reads it.
- `--us` shows the times in microseconds.

Used on a PM5 at a reader, one capture with `--live` has a complete transaction of 11 commands and answers. At a reader without
a card the same commands came with and without `--live`. Pending: the same comparison with a card. BLE and Wi-Fi are tested without a device only.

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
- What the decoder measures of a type A card at 106 kbit/s stands behind the changes of the field, `sniff_card_t`, as sums since the start. The clock comes
  from how often the bits of an answer had to be moved by a slot of 16 cycles after its 32nd byte. It takes about 2 kB in long answers. In simulation it told 52 to 71 with
  clocks 62 ppm apart, and 0 to 6 with equal ones. With a phone at the limits of the ADC, which takes PR 21, that is 43 to 101 and 4 to 15. So less than 35 is not
  told, and `hf abc signal` is the one to measure it with.
  The percentage left after a bit is on another scale than that of `hf abc signal`. Tested in simulation, not used on a PM5 yet.
- After 316 s the 32 bit time stamps start over. The list shows that, `trace export` counts on.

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
