<a id="Top"></a>
# PM5: the sniffer stage by stage

For the overview and the commands see [PM5-14AB-SNIFF.md](PM5-14AB-SNIFF.md). [What gets dropped](#what-gets-dropped) has the details as a table.

What goes in and out of each stage, what it does in between, and in red what never gets to the user. *Silent* means that nothing tells about it,
*counted* that the summary at the end of the sniff does. Frames with a wrong CRC or parity are not dropped, the list marks them.

Colours are the five [levels](PM5-14AB-SNIFF.md#who-does-what): 🟠 RF field, 🟣 signal, 🔵 bits, 🟢 frames, 🟤 APDUs. ✕ is dropped, – not decoded: heard, but
nothing here can read it.

▲ in an open pull request, its number in brackets. ○ not tried with a card on a PM5. Rates are in kbit/s, a cycle is one of the 13.56 MHz.

## RF field, any type

The voltage at the antenna is no measure of the field's strength, it depends on the place and the tuning too.

```mermaid
flowchart TB
    x0(["<b>RF field of the reader</b><br/>🟠 voltage at the antenna"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 firmware</b>"]
        b1["Measures the voltage<br/>while no signal waits<br/>to be decoded"]
        d1["<b>✕ dropped, silent</b><br/>🟠 Off for under 0.4 ms,<br/>and many of 5 to 13 ms<br/>between polls ▲ (11)"]
        b2["On above 1.0 V, off<br/>below 0.7 V, notes<br/>larger steps"]
        d2["<b>✕ dropped, silent</b><br/>🟠 Smaller steps of<br/>the voltage"]
    end
    x1(["🟠 <b>On, off, or a step</b><br/>right to 0.1 ms"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>Live, on the PC</b>"]
        b3["Client: tells on and off.<br/>ProxView: shows each<br/>change"]
        d3["<b>✕ dropped, client, live</b><br/>🟠 Off for under 0.5 s<br/>while a reader polls"]
    end
    x2(["🟠 <b>“Reader field is off”</b><br/>at the end: how often"])
    subgraph g3 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>Trace ▲ (11)</b>"]
        b4["Firmware writes a record<br/>for each on and off"]
        d4["<b>✕ dropped</b><br/>🟠 The voltage"]
    end
    x3(["🟠 <b>Lines in the list</b><br/>RF OFF<br/>RF ON (off for 7.2 ms)"])
    key["<b>Key</b><br/>🟠 RF field, such as<br/>on, off 5 ms, on<br/>✕ dropped on the way,<br/>red dashed border<br/>silent: nothing tells you<br/>▲ (11) comes with open<br/>pull request 11,<br/>not merged"]

    x0 ==> b1
    b1 -.-> d1
    b1 ==> b2
    d1 ~~~ b2
    b2 -.-> d2
    b2 ==> x1
    d2 ~~~ x1
    x1 ==> b3
    b3 -.-> d3
    b3 ==> x2
    d3 ~~~ x2
    x2 ~~~ b4
    b4 -.-> d4
    b4 ==> x3
    d4 ~~~ x3
    x3 ~~~ key

    classDef field fill:#fed7aa,stroke:#c2410c,stroke-width:2px,color:#111
    classDef dfield fill:#fed7aa,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    class x0,x1,x2,x3 field
    class g1,g2,g3 box
    class b1,b2,b3,b4 block
    class d1,d2,d3,d4 dfield
    class key key
    linkStyle 0,2,5,7,9,13 stroke:#64748b
    linkStyle 1,4,8,12 stroke:#b91c1c
```

## Type A, reader

```mermaid
flowchart TB
    x0(["<b>Type A, reader</b><br/>🟣 from the antenna,<br/>10 bits at 13.56 MHz"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 FPGA</b>"]
        b1["Finds edges: compares<br/>with 16 cycles before"]
        d1["<b>✕ dropped, silent</b><br/>🟣 Level, wave shape"]
        b2["Keeps edges that are<br/>large and last"]
        d2["<b>✕ dropped, silent</b><br/>🟣 Steps under a quarter<br/>of the largest, ringing"]
        b3["Spots a type A poll:<br/>turns the card side on"]
    end
    x1(["🟣 <b>Signal, on or off</b><br/>every 16 cycles, or 8<br/>at 848 kbit/s.<br/>212 to 848 ○"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 firmware</b>"]
        b4["Miller decoding:<br/>🔵 bits from the places<br/>of the pauses"]
        d4["<b>✕ dropped, silent</b><br/>🟢 Impossible pattern"]
        b5["Bytes and parity,<br/>ends without a pause"]
        d5["<b>✕ dropped, counted</b><br/>🟢 While another type<br/>is selected"]
    end
    x2(["🟢 <b>Frames</b><br/>bytes, start, length<br/>and parity"])
    subgraph g3 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PC client</b>"]
        b6["Checks CRC and parity"]
        b7["Names the command"]
        d7["<b>✕ dropped, live only</b><br/>🟢 Polls without an answer:<br/>a count instead. The<br/>trace has them"]
    end
    x3(["🟢 <b>Lines in the list</b><br/>errors are marked,<br/>an 🟤 APDU gets its name"])
    key["<b>Key</b><br/>🟣 Signal, such as<br/>▇▇▁▇▇▇▇▁▇<br/>🔵 Bits, such as<br/>0100 0000<br/>🟢 Frames, such as<br/>02 00 B0 … 18<br/>🟤 APDUs, such as<br/>00 B0 00 00 04<br/>✕ dropped on the way,<br/>red dashed border<br/>silent: nothing tells you<br/>counted: the summary<br/>at the end tells how many<br/>○ not tried with a card<br/>on a PM5 yet<br/>cycle: of the 13.56 MHz"]

    x0 ==> b1
    b1 -.-> d1
    b1 ==> b2
    d1 ~~~ b2
    b2 -.-> d2
    b2 ==> b3
    d2 ~~~ b3
    b3 ==> x1
    x1 ==> b4
    b4 -.-> d4
    b4 ==> b5
    d4 ~~~ b5
    b5 -.-> d5
    b5 ==> x2
    d5 ~~~ x2
    x2 ==> b6
    b6 ==> b7
    b7 -.-> d7
    b7 ==> x3
    d7 ~~~ x3
    x3 ~~~ key

    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef dsignal fill:#ddd6fe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dframes fill:#bbf7d0,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    class x0,x1 signal
    class g1,g2,g3 box
    class b1,b2,b3,b4,b5,b6,b7 block
    class d1,d2 dsignal
    class d4,d5,d7 dframes
    class x2,x3 frames
    class key key
    linkStyle 0,2,5,7,8,10,13,15,16,18 stroke:#64748b
    linkStyle 1,4,9,12,17 stroke:#b91c1c
```

## Type A, card

```mermaid
flowchart TB
    x0(["<b>Type A, card</b><br/>🟣 from the antenna,<br/>10 bits at 13.56 MHz"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 FPGA</b>"]
        b1["Shuts the card out<br/>while the reader sends"]
        d1["<b>✕ dropped, silent</b><br/>🟣 A clipping card, taken<br/>for the reader ▲ (21) ○"]
        b2["Compares with the<br/>subcarrier, 16 cycles<br/>at a time"]
        d2["<b>✕ dropped, silent</b><br/>🟣 Phase, wave shape"]
        b3["106 kbit/s:<br/>strength in 16 steps<br/>212 to 848 kbit/s:<br/>bits, by the phase ○"]
    end
    x1(["🟣 <b>Strength at 106 kbit/s</b><br/>4 bits every 16 cycles<br/>🔵 <b>Bits at 212 to 848</b> ○"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 firmware</b>"]
        b4["Learns the noise,<br/>waits for a start bit"]
        d4["<b>✕ dropped, silent</b><br/>🟢 Answers too weak<br/>for it ▲ (13) ○"]
        b5["Manchester decoding:<br/>compares the halves<br/>of a 🔵 bit"]
        d5["<b>✕ dropped, silent</b><br/>🔵 Strength of each bit,<br/>signal in both halves<br/>after the 8th byte<br/>▲ (20)"]
        b6["Follows the clock,<br/>bytes and parity,<br/>ends without subcarrier"]
        d6["<b>✕ dropped, counted</b><br/>🟢 Pieces of 1 to 3 bits,<br/>mostly noise"]
    end
    x2(["🟢 <b>Frames</b><br/>bytes, start, length<br/>and parity"])
    subgraph g3 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PC client</b>"]
        b7["Checks CRC and parity"]
        b8["Names some answers"]
    end
    x3(["🟢 <b>Lines in the list</b><br/>errors are marked,<br/>the status of an 🟤 APDU"])
    key["<b>Key</b><br/>🟣 Signal, such as<br/>▇▇▁▇▇▇▇▁▇<br/>🔵 Bits, such as<br/>0100 0000<br/>🟢 Frames, such as<br/>02 00 B0 … 18<br/>🟤 APDUs, such as<br/>00 B0 00 00 04<br/>✕ dropped on the way,<br/>red dashed border<br/>silent: nothing tells you<br/>counted: the summary<br/>at the end tells how many<br/>○ not tried with a card<br/>on a PM5 yet<br/>▲ (13) comes with open<br/>pull request 13,<br/>not merged<br/>▲ (20) comes with open<br/>pull request 20,<br/>not merged<br/>▲ (21) comes with open<br/>pull request 21,<br/>not merged<br/>cycle: of the 13.56 MHz"]

    x0 ==> b1
    b1 -.-> d1
    b1 ==> b2
    d1 ~~~ b2
    b2 -.-> d2
    b2 ==> b3
    d2 ~~~ b3
    b3 ==> x1
    x1 ==> b4
    b4 -.-> d4
    b4 ==> b5
    d4 ~~~ b5
    b5 -.-> d5
    b5 ==> b6
    d5 ~~~ b6
    b6 -.-> d6
    b6 ==> x2
    d6 ~~~ x2
    x2 ==> b7
    b7 ==> b8
    b8 ==> x3
    x3 ~~~ key

    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef dsignal fill:#ddd6fe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dbits fill:#bfdbfe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dframes fill:#bbf7d0,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    class x0,x1 signal
    class g1,g2,g3 box
    class b1,b2,b3,b4,b5,b6,b7,b8 block
    class d1,d2 dsignal
    class d4,d6 dframes
    class d5 dbits
    class x2,x3 frames
    class key key
    linkStyle 0,2,5,7,8,10,13,16,18,19,20 stroke:#64748b
    linkStyle 1,4,9,12,15 stroke:#b91c1c
```

## Type B, reader. Innovatron and PicoPass polls come this way

```mermaid
flowchart TB
    x0(["<b>Type B, reader</b><br/>🟣 from the antenna,<br/>10 bits at 13.56 MHz"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 FPGA</b>"]
        b1["Finds edges: compares<br/>with 16 cycles before"]
        d1["<b>✕ dropped, silent</b><br/>🟣 Level, wave shape"]
        b2["Keeps edges that are<br/>large and last"]
        d2["<b>✕ dropped, silent</b><br/>🟣 Steps under a quarter<br/>of the largest, ringing"]
        b3["Spots a type B poll:<br/>turns the card side on<br/>212 to 848 kbit/s:<br/>also decides bits ○"]
    end
    x1(["🟣 <b>On or off at 106 kbit/s</b><br/>every 32 cycles<br/>🔵 <b>Bits at 212 to 848</b> ○"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 firmware</b>"]
        b4["106 kbit/s: 🔵 bits.<br/>Finds the start of frame"]
        d4["<b>✕ dropped, silent</b><br/>🔵 A low that is too<br/>short or too long"]
        b5["Takes characters:<br/>start bit, 8 bits, stop bit"]
        d5["<b>✕ dropped, silent</b><br/>🟢 With a broken<br/>character"]
        b6["End of frame"]
        d6["<b>✕ dropped, counted</b><br/>🟢 After a type A poll:<br/>also Innovatron and<br/>PicoPass polls ▲ (15)"]
    end
    x2(["🟢 <b>Frames</b><br/>bytes, start, length"])
    subgraph g3 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PC client</b>"]
        b7["Checks the CRC"]
        b8["Names the command"]
        d8["<b>✕ dropped, live only</b><br/>🟢 Polls without an answer:<br/>a count instead. The<br/>trace has them"]
    end
    x3(["🟢 <b>Lines in the list</b><br/>errors are marked"])
    key["<b>Key</b><br/>🟣 Signal, such as<br/>▇▇▁▇▇▇▇▁▇<br/>🔵 Bits, such as<br/>0100 0000<br/>🟢 Frames, such as<br/>02 00 B0 … 18<br/>✕ dropped on the way,<br/>red dashed border<br/>silent: nothing tells you<br/>counted: the summary<br/>at the end tells how many<br/>○ not tried with a card<br/>on a PM5 yet<br/>▲ (15) comes with open<br/>pull request 15,<br/>not merged<br/>cycle: of the 13.56 MHz"]

    x0 ==> b1
    b1 -.-> d1
    b1 ==> b2
    d1 ~~~ b2
    b2 -.-> d2
    b2 ==> b3
    d2 ~~~ b3
    b3 ==> x1
    x1 ==> b4
    b4 -.-> d4
    b4 ==> b5
    d4 ~~~ b5
    b5 -.-> d5
    b5 ==> b6
    d5 ~~~ b6
    b6 -.-> d6
    b6 ==> x2
    d6 ~~~ x2
    x2 ==> b7
    b7 ==> b8
    b8 -.-> d8
    b8 ==> x3
    d8 ~~~ x3
    x3 ~~~ key

    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef dsignal fill:#ddd6fe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dbits fill:#bfdbfe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dframes fill:#bbf7d0,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    class x0,x1 signal
    class g1,g2,g3 box
    class b1,b2,b3,b4,b5,b6,b7,b8 block
    class d1,d2 dsignal
    class d4 dbits
    class d5,d6,d8 dframes
    class x2,x3 frames
    class key key
    linkStyle 0,2,5,7,8,10,13,16,18,19,21 stroke:#64748b
    linkStyle 1,4,9,12,15,20 stroke:#b91c1c
```

## Type B, card

```mermaid
flowchart TB
    x0(["<b>Type B, card</b><br/>🟣 from the antenna,<br/>10 bits at 13.56 MHz"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 FPGA</b>"]
        b1["Compares with the<br/>subcarrier, 16 cycles<br/>at a time"]
        d1["<b>✕ dropped, silent</b><br/>🟣 Wave shape"]
        b2["Locks on the phase<br/>of the preamble"]
        d2["<b>✕ dropped, silent</b><br/>🟣 No steady preamble,<br/>another type selected"]
        b3["Decides bits by the<br/>phase, follows it"]
        d3["<b>✕ dropped, silent</b><br/>🔵 How clear each bit is"]
    end
    x1(["🔵 <b>Bits</b><br/>and the strength,<br/>once an answer"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 firmware</b>"]
        b4["Finds start of frame,<br/>takes characters"]
        d4["<b>✕ dropped, silent</b><br/>🟢 With a broken character"]
        b5["Knows type B<br/>characters only"]
        d5["<b>– not decoded</b><br/>Answers of Innovatron<br/>and PicoPass cards"]
        b6["End of frame, or<br/>no more subcarrier"]
        d6["<b>✕ dropped, counted</b><br/>🟢 Pieces without<br/>a whole byte"]
    end
    x2(["🟢 <b>Frames</b><br/>bytes, start, length"])
    subgraph g3 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PC client</b>"]
        b7["Checks the CRC"]
    end
    x3(["🟢 <b>Lines in the list</b><br/>errors are marked"])
    key["<b>Key</b><br/>🟣 Signal, such as<br/>▇▇▁▇▇▇▇▁▇<br/>🔵 Bits, such as<br/>0100 0000<br/>🟢 Frames, such as<br/>02 00 B0 … 18<br/>✕ dropped on the way,<br/>red dashed border<br/>– not decoded: heard, but<br/>nothing here can read it<br/>silent: nothing tells you<br/>counted: the summary<br/>at the end tells how many<br/>cycle: of the 13.56 MHz"]

    x0 ==> b1
    b1 -.-> d1
    b1 ==> b2
    d1 ~~~ b2
    b2 -.-> d2
    b2 ==> b3
    d2 ~~~ b3
    b3 -.-> d3
    b3 ==> x1
    d3 ~~~ x1
    x1 ==> b4
    b4 -.-> d4
    b4 ==> b5
    d4 ~~~ b5
    b5 -.-> d5
    b5 ==> b6
    d5 ~~~ b6
    b6 -.-> d6
    b6 ==> x2
    d6 ~~~ x2
    x2 ==> b7
    b7 ==> x3
    x3 ~~~ key

    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef bits fill:#bfdbfe,stroke:#1d4ed8,stroke-width:2px,color:#111
    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef dsignal fill:#ddd6fe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dbits fill:#bfdbfe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dframes fill:#bbf7d0,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    classDef none fill:#e5e7eb,stroke:#6b7280,stroke-width:2px,stroke-dasharray:2 4,color:#111
    class x0 signal
    class g1,g2,g3 box
    class b1,b2,b3,b4,b5,b6,b7 block
    class d1,d2 dsignal
    class d3 dbits
    class x1 bits
    class d4,d6 dframes
    class d5 none
    class x2,x3 frames
    class key key
    linkStyle 0,2,5,8,10,12,15,18,20,21 stroke:#64748b
    linkStyle 1,4,7,11,14,17 stroke:#b91c1c
```

## FeliCa, reader and card

```mermaid
flowchart TB
    x0(["<b>FeliCa, both sides</b><br/>🟣 from the antenna,<br/>10 bits at 13.56 MHz"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 FPGA</b>"]
        b1["Compares the halves<br/>of a bit"]
        d1["<b>✕ dropped, silent</b><br/>🟣 Level, wave shape"]
        b2["Finds preamble and<br/>bit rate, 212 or<br/>424 kbit/s"]
        d2["<b>✕ dropped, silent</b><br/>🟣 Length of the preamble"]
        b3["Finds the sync code,<br/>decides bits"]
        d3["<b>✕ dropped, silent</b><br/>🟣 Type A and B cards until<br/>the next A or B poll,<br/>▲ (25) ○ only while a<br/>FeliCa frame runs"]
    end
    x1(["🔵 <b>Bits</b><br/>after the sync code"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 firmware</b>"]
        b4["Takes bytes, the first<br/>one is the length"]
        d4["<b>✕ dropped, counted</b><br/>🟢 Cut within 2 bytes"]
        b5["Code even: reader<br/>Code odd: card ○"]
    end
    x2(["🟢 <b>Frames</b><br/>bytes, start, length"])
    subgraph g3 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PC client</b>"]
        b6["Checks the CRC"]
        b7["Names the command"]
        d7["<b>✕ dropped, live only</b><br/>🟢 Polls without an answer:<br/>a count instead. The<br/>trace has them"]
    end
    x3(["🟢 <b>Lines in the list</b><br/>errors are marked"])
    key["<b>Key</b><br/>🟣 Signal, such as<br/>▇▇▁▇▇▇▇▁▇<br/>🔵 Bits, such as<br/>0100 0000<br/>🟢 Frames, such as<br/>02 00 B0 … 18<br/>✕ dropped on the way,<br/>red dashed border<br/>silent: nothing tells you<br/>counted: the summary<br/>at the end tells how many<br/>▲ (25) comes with<br/>pull request 25<br/>○ not tried with a card<br/>on a PM5 yet"]

    x0 ==> b1
    b1 -.-> d1
    b1 ==> b2
    d1 ~~~ b2
    b2 -.-> d2
    b2 ==> b3
    d2 ~~~ b3
    b3 -.-> d3
    b3 ==> x1
    d3 ~~~ x1
    x1 ==> b4
    b4 -.-> d4
    b4 ==> b5
    d4 ~~~ b5
    b5 ==> x2
    x2 ==> b6
    b6 ==> b7
    b7 -.-> d7
    b7 ==> x3
    d7 ~~~ x3
    x3 ~~~ key

    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef bits fill:#bfdbfe,stroke:#1d4ed8,stroke-width:2px,color:#111
    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef dsignal fill:#ddd6fe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dframes fill:#bbf7d0,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    class x0 signal
    class g1,g2,g3 box
    class b1,b2,b3,b4,b5,b6,b7 block
    class d1,d2,d3 dsignal
    class x1 bits
    class d4,d7 dframes
    class x2,x3 frames
    class key key
    linkStyle 0,2,5,8,10,12,14,15,16,18 stroke:#64748b
    linkStyle 1,4,7,11,17 stroke:#b91c1c
```

## Raw recording, any type

```mermaid
flowchart TB
    x0(["<b>Raw recording, hf sniff</b><br/>🟣 from the antenna,<br/>10 bits at 13.56 MHz"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 FPGA</b>"]
        b1["Takes a sample<br/>every 8 cycles"]
        d1["<b>✕ dropped</b><br/>🟣 7 of 8 samples, the<br/>lowest 2 of 10 bits"]
    end
    x1(["🟣 <b>Signal as samples</b><br/>8 bits, 1.7 MB/s"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PM5 firmware</b>"]
        b2["Waits for a field"]
        d2["<b>✕ dropped</b><br/>🟣 All before it"]
        b3["Fills its memory"]
        d3["<b>✕ dropped</b><br/>🟣 All after 0.22 s"]
    end
    x2(["🟣 <b>Signal as samples</b><br/>sent afterwards, USB<br/>1.2 MB/s at most"])
    subgraph g3 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PC client</b>"]
        b4["Shows and saves it"]
        b5["hf abc signal ▲ (22):<br/>finds frames, measures<br/>levels, times, clock,<br/>🟠 field off times"]
        d5["<b>✕ dropped</b><br/>🟢 Their bytes, on purpose:<br/>only numbers printed"]
    end
    x3(["🟣 <b>Report</b><br/>card, reader, verdict"])
    key["<b>Key</b><br/>🟠 RF field, such as<br/>on, off 5 ms, on<br/>🟣 Signal, such as<br/>▇▇▁▇▇▇▇▁▇<br/>🟢 Frames, such as<br/>02 00 B0 … 18<br/>✕ dropped on the way,<br/>red dashed border<br/>▲ (22) comes with open<br/>pull request 22,<br/>not merged<br/>cycle: of the 13.56 MHz"]

    x0 ==> b1
    b1 -.-> d1
    b1 ==> x1
    d1 ~~~ x1
    x1 ==> b2
    b2 -.-> d2
    b2 ==> b3
    d2 ~~~ b3
    b3 -.-> d3
    b3 ==> x2
    d3 ~~~ x2
    x2 ==> b4
    b4 ==> b5
    b5 -.-> d5
    b5 ==> x3
    d5 ~~~ x3
    x3 ~~~ key

    classDef signal fill:#ddd6fe,stroke:#6d28d9,stroke-width:2px,color:#111
    classDef dsignal fill:#ddd6fe,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef dframes fill:#bbf7d0,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    class x0,x1,x2,x3 signal
    class g1,g2,g3 box
    class b1,b2,b3,b4,b5 block
    class d1,d2,d3 dsignal
    class d5 dframes
    class key key
    linkStyle 0,2,4,6,9,11,12,14 stroke:#64748b
    linkStyle 1,5,8,13 stroke:#b91c1c
```

## APDUs, type A and B

```mermaid
flowchart TB
    x0(["<b>APDUs, type A and B</b><br/>🟢 two frames, such as<br/>12 00 D6 00 00 04 11 22 …<br/>03 33 44 …"])
    subgraph g1 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>trace export, ProxView</b>"]
        b1["Keeps the blocks with<br/>content (I-blocks)"]
        d1["<b>✕ dropped, silent</b><br/>🟢 Other blocks, and<br/>those with a wrong CRC"]
        b2["Takes the content out"]
        d2["<b>✕ dropped, silent</b><br/>🟢 Block number, CRC,<br/>addresses (CID, NAD)"]
        b3["Joins the pieces of<br/>a chain"]
        d3["<b>✕ dropped, silent</b><br/>🟢 A block sent again<br/>after an error"]
    end
    x1(["🟤 <b>APDU, whole</b><br/>00 D6 00 00 04 11 22 33 44<br/>ProxView also explains it"])
    subgraph g2 ["&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<b>PC client, list</b>"]
        c1["Takes the same frames,<br/>type A only: names the<br/>APDU in its first block,<br/>joins nothing"]
    end
    x2(["🟢 <b>Line in the list</b><br/>APDU CLA 00 INS D6<br/>(chained)"])
    key["<b>Key</b><br/>🟢 Frames, such as<br/>02 00 B0 … 18<br/>🟤 APDUs, such as<br/>00 B0 00 00 04<br/>✕ dropped on the way,<br/>red dashed border<br/>silent: nothing tells you<br/>No APDUs: FeliCa, and<br/>cards without I-blocks,<br/>as MIFARE Classic, NTAG"]

    x0 ==> b1
    b1 ==> b2
    b2 ==> b3
    b3 ==> x1
    x1 ~~~ c1
    c1 ==> x2
    b1 -.-> d1
    b2 -.-> d2
    b3 -.-> d3
    d1 ~~~ b2
    d2 ~~~ b3
    d3 ~~~ x1
    x2 ~~~ key

    classDef frames fill:#bbf7d0,stroke:#15803d,stroke-width:2px,color:#111
    classDef apdu fill:#e7d3c4,stroke:#78350f,stroke-width:2px,color:#111
    classDef dframes fill:#bbf7d0,stroke:#b91c1c,stroke-width:3px,stroke-dasharray:6 4,color:#111
    classDef block fill:#fff,stroke:#64748b,color:#111
    classDef box fill:#f1f5f9,stroke:#64748b,color:#111
    classDef key fill:#fff,stroke:#64748b,color:#111,text-align:left
    class x0,x2 frames
    class x1 apdu
    class d1,d2,d3 dframes
    class b1,b2,b3,c1 block
    class g1,g2 box
    class key key
    linkStyle 0,1,2,3,5 stroke:#64748b
    linkStyle 6,7,8 stroke:#b91c1c
```

## What gets dropped

| Level | What | Where | On purpose | Told | Open pull request |
|---|---|---|---|---|---|
| 🟠 RF field | Off for less than 0.4 ms | firmware, `SniffFieldWatch()` | a limit, 16 readings of 20 us | no | |
| 🟠 RF field | Many off times of 5 to 13 ms between polls | firmware, it measures only while no signal waits | loss | no | 11 |
| 🟠 RF field | Off for less than 0.5 s while a reader polls | client, live, `tell_field()` | yes, that is no news | the count at the end has them | |
| 🟣 Signal | Level and wave shape, only edges, strengths and bits go on | FPGA, all types | yes, the link and the ARM could not take it | no. The level of a card is measured apart, the summary has it | 22 measures a recording |
| 🟣 Signal | Steps under a quarter of the largest one lately, ringing after an edge | FPGA, `hi_iso14443ab` | yes, but the edges of a reader that gets much weaker can go with them | no | |
| 🟣 Signal | What a type A card sends while the reader seems to send | FPGA, `hi_iso14443ab_demod` | yes. A loss when a card at the limit of the ADC is taken for the reader | *Signal too strong* tells of a reader at the limit, not of this | 21 |
| 🟣 Signal | Cards of a type that is not selected, all cards before the first poll | FPGA, `hi_iso14443ab` | yes, one card side for all | no | |
| 🟣 Signal | Type A and B cards after a FeliCa frame, until the next type A or B poll | FPGA, `fpga_pm5_hf_abc` | loss, a session can go on without a poll | no | 25: only while the frame runs |
| 🟣 Signal | 7 of 8 samples, 2 of 10 bits, all but 0.22 s | `hf sniff`, FPGA and `HfSniff()` | a limit of link and memory | no | |
| 🟣 🔵 Words of the FPGA | What comes while the ARM is behind | `SniffIso14443ab()` | loss | no | 16: none lost without a card, and it counts and tells what is lost. With a phone long answers were still lost |
| 🟣 🔵 Words of the FPGA | A few at a change of the bit rate, the times are put right | `SniffIso14443ab()` | a side effect | no | |
| 🔵 Bits | How clear a bit was | ARM for type A at 106, `sniff14ab_soft_slot()`, else FPGA | yes | no | |
| 🔵 Bits | Signal in both halves of a type A bit, a sign of two cards | `sniff14ab_soft_slot()` | after the 8th byte, yes | the first 8 bytes: collisions are counted and shown | 20: only where two cards can answer |
| 🟢 Frames | Type A answers that do not stand out of the noise | `sniff14ab_soft_slot()` | loss | *Type A card too weak*, if others came through | 13 |
| 🟢 Frames | Type A pieces of 1 to 3 bits, type B pieces without a whole byte | `sniff14ab_soft_slot()`, `sniff14ab_word_hbr()` | yes, noise before an answer | counted, *Card fragments* | |
| 🟢 Frames | Reader frames with an impossible pattern or a broken character, at 106 kbit/s | `MillerDecoding()`, `sniff14ab_ub_sample()` | loss | no. Above 106, type A ones are kept and counted | |
| 🟢 Frames | Type B card answers with a broken character | `sniff14ab_hbr_b_bit()` | loss | no | |
| 🟢 Frames | Reader frames of a type that is not selected, or while a card answers | `sniff14ab_word()`, `sniff14ab_reader_b()` | yes, mostly the other type misread | counted, *Ignored reader frames* | 15: Innovatron and PicoPass polls are kept |
| 🟢 Frames | – Not decoded: answers of Innovatron and PicoPass cards | no decoder for them | not supported | no | |
| 🟢 Frames | FeliCa frames that end within 2 bytes after the sync code. Longer ones are kept | `felica_sniff_log()` | yes | counted, *FeliCa frames cut* | |
| 🟢 Frames | Bytes after the 256th of a type A or B frame | all decoders | a limit | no | |
| 🟢 Frames | All after the memory is full | `LogTrace()` | loss | *Trace full*, the sniff stops. Live it goes on, lost frames are counted and warned of | |
| 🟢 Frames | Polls without an answer, live | client, `sniff_live_print()` | yes | their number is shown. The trace has them, `--all` shows them | |
| 🟢 Frames | The bytes of a recording | client, `hf abc signal` | yes, a recording can hold card data | the help says so | 22 |
| 🟢 Frames | Block number, CID, NAD and CRC, repeated blocks, blocks with a wrong CRC | `trace export` and ProxView, only when they join APDUs | yes | no. The frames are still in the trace | |
