//-----------------------------------------------------------------------------
// Copyright (C) Proxmark3 contributors. See AUTHORS.md for details.
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// See LICENSE.txt for the text of the license.
//-----------------------------------------------------------------------------
// FeliCa (ISO/IEC 18092 passive, 212 and 424 kbit/s) for the combined sniffer, both directions
//
// Reader and card send the same: Manchester bits, MSB first, 64 carrier cycles each at 212, 32 at
// 424. At least 48 zeros, the sync code B2 4D, a length byte, data, CRC. The reader modulates the
// field by 8 - 30 %, the card changes it as little as a type A or B card does, but without a
// subcarrier. Either side can come in either polarity.
//
// A matched filter takes the difference of two halves of a bit: the last half against the one
// before it. At the end of a bit that is the bit, with the noise of 64 or 32 samples averaged; the
// level of the signal and slow changes cancel out. The zeros of the preamble make it swing with
// the half bits, which gives the rate, the timing and the size. The sync code tells which half
// belongs to which bit, and the polarity.
//-----------------------------------------------------------------------------

module hi_flite_sniff(
    input clk,
    input enable,
    input [9:0] adc_d,
    output reg sync,            // a sync code, the bits after it follow
    output busy,                // from the sync code to the end of the signal
    output reg push,            // a bit
    output reg push_bit,
    output reg fast             // 424 kbit/s, else 212
);

initial
begin
    sync = 1'b0;
    push = 1'b0;
    push_bit = 1'b0;
    fast = 1'b0;
end

// A tick is 4 cycles: 16 or 8 ticks a bit. The sums come out of a running total of all samples: with
// C(n) the total n ticks ago, the last half against the one before is C(0) - 2 C(4) + C(8) at 424
// and C(0) - 2 C(8) + C(16) at 212. The totals are in a block RAM, read one after the other
reg [1:0] div = 2'd0;
reg [15:0] tot = 16'd0, now = 16'd0;
(* ram_style = "block" *) reg [15:0] ml [0:255];
integer i;
initial
    for (i = 0; i < 256; i = i + 1)
        ml[i] = 16'd0;
reg [7:0] wp = 8'd0;
reg [15:0] rq = 16'd0;
wire [7:0] ra = wp - ((div == 2'd1) ? 8'd4 : (div == 2'd2) ? 8'd8 : 8'd16);
always @(posedge clk)
begin
    div <= div + 1'b1;
    tot <= tot + {6'd0, adc_d};
    if (div == 2'd0)
        now <= tot;
    if (div == 2'd1)
        ml[wp] <= now;
    rq <= ml[ra];
end

reg [15:0] part = 16'd0;
reg signed [13:0] d2 = 14'sd0, d4 = 14'sd0;     // 212, 424
reg dv = 1'b0;                                  // they are new
wire [15:0] add = part + rq;
wire [15:0] neg = now - {rq[14:0], 1'b0};
always @(posedge clk)
begin
    dv <= (div == 2'd0);
    if (div == 2'd2)            // C(4)
        part <= neg;
    if (div == 2'd3)            // C(8)
    begin
        d4 <= add[15:2];
        part <= neg;
    end
    if (div == 2'd0)            // C(16)
    begin
        d2 <= add[15:2];
        wp <= wp + 1'b1;
    end
end
wire [12:0] a2 = d2[13] ? ~d2[12:0] : d2[12:0];
wire [12:0] a4 = d4[13] ? ~d4[12:0] : d4[12:0];

////////////////////////////////////////////////////////////////////////////////
// Preamble: the filter crosses zero every half bit, with a peak of the same size in between
////////////////////////////////////////////////////////////////////////////////
`define FL_MIN2 13'd32          // 4 ADC steps
`define FL_MIN4 13'd20          // 5
reg s2 = 1'b0, s4 = 1'b0;
reg [3:0] iv2 = 4'd0, iv4 = 4'd0;       // ticks since the last crossing
reg [12:0] pk2 = 13'd0, pk4 = 13'd0;    // peak since then
reg [12:0] lp2 = 13'd0, lp4 = 13'd0;    // the one before
reg [4:0] ok2 = 5'd0, ok4 = 5'd0;       // half bits in a row that fit
wire x2 = d2[13] ^ s2;
wire x4 = d4[13] ^ s4;
wire fit2 = (iv2 >= 4'd6) && (iv2 <= 4'd8) && (pk2 > `FL_MIN2) && ({1'b0, pk2} > {2'b00, lp2[12:1]}) && ({1'b0, lp2} > {2'b00, pk2[12:1]});
wire fit4 = (iv4 >= 4'd2) && (iv4 <= 4'd4) && (pk4 > `FL_MIN4) && ({1'b0, pk4} > {2'b00, lp4[12:1]}) && ({1'b0, lp4} > {2'b00, pk4[12:1]});
wire lock2 = dv && x2 && fit2 && (ok2 == 5'd15);
wire lock4 = dv && x4 && fit4 && (ok4 == 5'd23);

reg run = 1'b0;
always @(posedge clk)
    if (~enable || run)
    begin
        ok2 <= 5'd0;
        ok4 <= 5'd0;
    end
    else if (dv)
    begin
        s2 <= d2[13];
        s4 <= d4[13];
        iv2 <= x2 ? 4'd0 : (&iv2) ? iv2 : iv2 + 1'b1;
        iv4 <= x4 ? 4'd0 : (&iv4) ? iv4 : iv4 + 1'b1;
        pk2 <= (x2 || a2 > pk2) ? a2 : pk2;
        pk4 <= (x4 || a4 > pk4) ? a4 : pk4;
        if (x2)
        begin
            lp2 <= pk2;
            ok2 <= fit2 ? ok2 + 1'b1 : 5'd0;
        end
        else if (iv2 > 4'd8)
            ok2 <= 5'd0;
        if (x4)
        begin
            lp4 <= pk4;
            ok4 <= fit4 ? ok4 + 1'b1 : 5'd0;
        end
        else if (iv4 > 4'd4)
            ok4 <= 5'd0;
    end

////////////////////////////////////////////////////////////////////////////////
// Bits, a sample every half bit
////////////////////////////////////////////////////////////////////////////////
wire signed [13:0] d = fast ? d4 : d2;
wire [12:0] a = fast ? a4 : a2;
reg [12:0] lvl = 13'd0;
reg [2:0] tmr = 3'd0;                   // ticks to the next sample
reg late = 1'b0;                        // the tick after a sample
reg [12:0] a_was = 13'd0, a_early = 13'd0;
reg s_was = 1'b0;
reg peak = 1'b0;                        // the last sample was a whole one, not one between two different bits
reg signed [3:0] vote = 4'sd0;
reg half = 1'b0;                        // which of the two
reg [23:0] sr0 = 24'd0, sr1 = 24'd0;
reg got = 1'b0, sel = 1'b0, inv = 1'b0; // the sync code came, on this half, inverted
assign busy = run & got;
reg faint = 1'b0;                        // the last sample
reg [1:0] loud = 2'd0;
wire samp = dv && run && (tmr == 3'd0);
wire bitv = ~d[13];
wire [23:0] srn = {half ? sr1[22:0] : sr0[22:0], bitv};
// between two different bits there is nothing but noise: on the right half all 24 samples are whole
wire whole = a > {1'b0, lvl[12:1]};
reg [4:0] run0 = 5'd0, run1 = 5'd0;
wire [4:0] runs = half ? run1 : run0;
wire hit_n = (srn == 24'h00B24D) && whole && (runs >= 5'd23), hit_i = (srn == 24'hFF4DB2) && whole && (runs >= 5'd23);
wire dim = a < {2'b00, lvl[12:2]};
wire big = ({2'b00, a} > {lvl, 2'b00});
wire [12:0] slack = fast ? {2'b00, lvl[12:2]} : {3'b000, lvl[12:3]};     // half a tick off
wire [2:0] step = fast ? 3'd3 : 3'd7;

always @(posedge clk)
begin
    sync <= 1'b0;
    push <= 1'b0;
    if (~enable)
        run <= 1'b0;
    else if (~run)
    begin
        if (lock2 || lock4)
        begin
            run <= 1'b1;
            fast <= lock4;
            lvl <= lock4 ? pk4 : pk2;
            // the crossing was up to a tick ago, the peak is half of a half bit after it
            tmr <= lock4 ? 3'd1 : 3'd3;
            late <= 1'b0;
            vote <= 4'sd0;
            half <= 1'b0;
            sr0 <= 24'h555555;
            sr1 <= 24'h555555;
            run0 <= 5'd0;
            run1 <= 5'd0;
            got <= 1'b0;
            faint <= 1'b0;
            loud <= 2'd0;
        end
    end
    else if (dv)
    begin
        a_was <= a;
        tmr <= (tmr == 3'd0) ? step : tmr - 1'b1;
        late <= (tmr == 3'd0);
        if (samp)
        begin
            a_early <= a_was;
            s_was <= d[13];
            peak <= whole;
            half <= ~half;
            if (half)
            begin
                sr1 <= srn;
                run1 <= ~whole ? 5'd0 : (&run1) ? run1 : run1 + 1'b1;
            end
            else
            begin
                sr0 <= srn;
                run0 <= ~whole ? 5'd0 : (&run0) ? run0 : run0 + 1'b1;
            end
            if (~got && (hit_n || hit_i))
            begin
                got <= 1'b1;
                sel <= half;
                inv <= hit_i;
                sync <= 1'b1;
            end
            if (got && half == sel)
            begin
                push <= 1'b1;
                push_bit <= bitv ^ inv;
            end
            // the end: two halves in a row without a signal, or another one four times as loud
            faint <= dim;
            loud <= big ? loud + 1'b1 : 2'd0;
            if ((dim && faint) || (big && loud == 2'd3))
                run <= 1'b0;
        end
        // the clocks of reader, card and sniffer differ: stay on the peak
        if (late && s_was == d[13] && peak)
        begin
            if ({1'b0, a} > {1'b0, a_early} + {1'b0, slack})
            begin
                if (vote == 4'sd5)
                begin
                    vote <= 4'sd0;
                    tmr <= tmr;                 // later
                end
                else
                    vote <= vote + 1'b1;
            end
            else if ({1'b0, a} + {1'b0, slack} < {1'b0, a_early})
            begin
                if (vote == -4'sd5)
                begin
                    vote <= 4'sd0;
                    tmr <= tmr - 2'd2;          // earlier
                end
                else
                    vote <= vote - 1'b1;
            end
        end
    end
end

endmodule
