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
//
// Combined ISO14443-A / ISO14443-B sniffer (PM5 only), the protocol side. The
// demodulators are in hi_iso14443ab_demod.v, the image's top in fpga_pm5_hf_abc.v
//
// Both reader slicers run all the time, one for the pauses of type A and one for
// the 10% modulation of type B. The card side follows the reader: it stays silent
// until a polling command was seen, then carries the answer of that type, until
// a polling command of the other type switches it over.
//
//   type A:  REQA 26(7), WUPA 52(7), VASUP-A 6A..
//   type B:  REQB / WUPB 05.., VASUP-B 6A..
//
// One 16 bit word every 64 carrier cycles, MSB first:
//
//   [15:12] type A reader samples, 16 cycles each, oldest first
//   [11:10] type B reader samples, 32 cycles each, oldest first
//   type B: [9:8] = 0, [7:6] level, [5:0] card bits, see below
//   else:   [9:5] = 10000
//           [ 4]    0 = no polling command seen yet, 1 = type A
//           [ 3: 0] card, type A: modulation detected, 16 cycles each, oldest first
//
// Bit rates above 106 kbit/s are set by the ARM once it saw them negotiated. A polling command
// of either type ends them here, both sides start over at 106.
// While they are in use two words come every 64 carrier cycles, 16 bits every 32:
//
//   first    as above with [9:5] = 10000, [4:3] = 01, [2:1] = 0, [0] = type B
//   second   type A: [15:8] reader level, 8 cycles a slot (848) or 16 (212, 424: [11:8])
//                    [ 5:0] card bits, or [3:0] as at 106 when only the reader is faster
//            type B: [15:10] reader bits, whole characters of 10, resynced at each start bit
//                    [ 9: 0] card: [5:0] bits
//            [7:6] of both: level, see below
//
//   Type A at 106, while the reader is quiet: two words as well, the first with [2:1] = 01, the
//   second the amplitude of the subcarrier in the last four slots of 16 cycles, oldest first,
//   4 bits each: 2 log2(amplitude / 16), so the ARM can weigh the halves of a bit
//
//   level    once per answer: 01, then exponent [3:2], [1:0], mantissa [3:2], [1:0] of its
//            amplitude: (16 + mantissa) << exponent >> 4, 00 otherwise
//
//            10 between answers: the signal was at the rail of the ADC, the strong side, all the period.
//            For type A at 106 that is bit [0] of the first word
//
//   bits     a 1, then up to 5 bits, oldest first, right aligned
//-----------------------------------------------------------------------------

module hi_iso14443ab(
    input clk,                  // the ADC's clock
    input enable,

    input [5:0] cnt,            // hi_iso14443ab_demod's, may do 13 -> 15 or 13 -> 13
    input rd_a,                 // type A reader signal, 0 = pause
    input [3:0] rd_a_samples,
    input [3:0] tag_a_samples,
    input tag_a_mask,           // reader is sending, no card data
    output rd_a_level,          // the type A reader slicer, for hi_iso14443ab_demod
    output reg rd_a_start,      // above 106 kbit/s: a pause starts

    input [9:0] adc_d,          // inverted: a stronger field is a lower value

    input rate_toggle,          // changes with every rate command
    input [1:0] rate_tag,       // 0 = 106, 1 = 212, 2 = 424, 3 = 848 kbit/s
    input [1:0] rate_rdr,
    input rd_a_slot,
    input slot_push,            // amplitude of the subcarrier in the last 16 cycles
    input [3:0] slot_amp,
    input tag_push,
    input tag_bit,
    input tag_busy,
    input tag_locked,
    input [15:0] tag_level,
    output reg hbr,             // the rates are in use
    output hbr_link,            // the link has two words a period
    output b_reader,            // the type B reader is sending

    output ssp_din,
    output reg ssp_frame,
    output reg ssp_clk,

    output reg locked,
    output reg type_b,

    // for another protocol beside these two
    output poll,                // a polling command of type A or B
    input other_poll,           // one of the other: type A and B let go of the card side
    input other_on,             // the card side of the words is the other's
    input [9:0] other_word
);

initial
begin
    locked = 1'b0;
    type_b = 1'b0;
    ssp_frame = 1'b0;
    ssp_clk = 1'b0;
end

reg rd_a_prev;
always @(posedge clk)
    rd_a_prev <= rd_a_level;

// the samples for the ARM's decoder at 106 kbit/s while the reader has a higher rate, for the next polling command
reg [3:0] rd_a_106 = 4'hF;
always @(posedge clk)
    if (cnt[3:0] == 4'd0)
        rd_a_106 <= {rd_a_106[2:0], rd_a_level};

////////////////////////////////////////////////////////////////////////////////
// Reader slicers. The signal is AC coupled, its level says little: it depends on the field, the
// tuning and damping of the antennas and on what came before. So edges are used, the change over
// 16 cycles. That is one period of a card's subcarrier, which cancels out. Four samples are
// summed up against noise.
//
// An edge has to be more than a quarter of the largest one seen lately (the way back from a rail,
// or a card, make small ones), and the new level has to hold for a while.
// A detuned antenna rings after an edge: within RING cycles of one, the next has to be three
// quarters of its size.
//   type A: pauses of 100%, the largest edge fades within some ms
//   type B: 10% modulation, the largest edge is forgotten when the line is quiet, a type A
//           reader frame just before would hide it
////////////////////////////////////////////////////////////////////////////////
`define A_STEP      12'd96      // of 4092
`define B_STEP      12'd48
`define HOLD        4'd11
`define RING        6'd44
reg [39:0] x_in = 40'd0;
reg [9:0] x_old = 10'd0;            // leaves the sum
reg [11:0] x_sum = 12'd0;
// 16 cycles ago, from a block RAM (15 in it, 1 in its output register)
(* ram_style = "block" *) reg [11:0] x_ram [0:255];
reg [7:0] x_wp = 8'd0;
reg [11:0] x_then = 12'd0;
wire [7:0] x_rp = x_wp - 8'd15;
integer xi;
initial
    for (xi = 0; xi < 256; xi = xi + 1)
        x_ram[xi] = 12'd0;
reg [11:0] x_now = 12'd0;
reg signed [12:0] x_diff = 13'sd0;  // positive: the field gets stronger
wire [11:0] x_abs = x_diff[12] ? ~x_diff[11:0] : x_diff[11:0];

reg a_raw = 1'b1, b_raw = 1'b1;
reg [3:0] a_held = 4'd0, b_held = 4'd0;
reg [7:0] a_low = 8'd0;             // no modulation is that long, the field changed
// A pause that goes to the rail: the signal takes longer to come back, a pause of 36 cycles looks like
// 50 and gets into the next half bit. None is longer than 41, it ends there
reg a_rail = 1'b0, a_cap = 1'b0;
reg [10:0] b_same = 11'd0;          // cycles since the type B line changed
reg [11:0] a_peak = 12'd0, b_peak = 12'd0;
reg [12:0] a_fade = 13'd0;
reg [10:0] b_idle = 11'd0;          // cycles since the last step, longer than a SOF: the way back from a rail is no edge
reg rd_a_s = 1'b1, rd_b_s = 1'b1, rd_b_prev = 1'b1;
// The phase flips of a type B card make edges as well, the slicer would hand out its answer as the
// reader's. The polling command detector goes on listening
// Where the reader overdrives the ADC, the way back from the rail can pass for an answer. A true one goes
// on after the line was idle for 1024 cycles, TR0 and the start of TR1
reg b_card = 1'b0;
wire b_mute = type_b & tag_busy & b_card;
reg b_mute_q = 1'b0;
always @(posedge clk)
begin
    b_mute_q <= b_mute;
    b_card <= tag_busy & (b_card | (rd_b_s & b_same[10]));
end
wire b_free = b_mute_q & ~b_mute;   // the answer is over: start from the idle level
reg [11:0] a_last = 12'd0, b_last = 12'd0;  // size of the last edge
reg [5:0] a_since = 6'd63, b_since = 6'd63;
wire [11:0] a_ring = {1'b0, a_last[11:1]} + {2'b00, a_last[11:2]};
wire [11:0] b_ring = {1'b0, b_last[11:1]} + {2'b00, b_last[11:2]};
wire a_step = (x_abs > `A_STEP) && (x_abs > {2'b00, a_peak[11:2]});
wire b_step = (x_abs > `B_STEP) && (x_abs > {2'b00, b_peak[11:2]});
// and it has to last, a glitch of one sample is in four sums
reg [2:0] a_run = 3'd0, b_run = 3'd0;
wire a_cand = a_step && (a_raw == x_diff[12]) && (a_since >= `RING || x_abs > a_ring);
wire a_turn = a_cand && (a_run == 3'd5);
// above 106 kbit/s real edges come closer, 16 cycles at 848
wire [2:0] b_run_len = (hbr && rate_rdr == 2'd3) ? 3'd2 : 3'd5;
wire [5:0] b_ring_len = ~hbr ? `RING : (rate_rdr == 2'd3) ? 6'd12 : (rate_rdr == 2'd2) ? 6'd26 : `RING;
wire b_cand = b_step && (b_raw == x_diff[12]) && (b_since >= b_ring_len || x_abs > b_ring);
wire b_turn = b_cand && (b_run == b_run_len);
// The field going down (power control, a card moving in) looks like a falling edge. If a true one
// comes while the line is low, the low starts there: a short high goes in between
wire b_again = b_step && ~b_raw && x_diff[12] && (&b_since);
reg [2:0] b_arun = 3'd0;
reg [5:0] b_kick = 6'd0;
// A strong card's subcarrier starts with an edge as large as a pause's, but is back after 8 cycles
reg [11:0] a_ref = 12'd0;           // the level before the edge
reg [11:0] a_top = 12'd0;           // the highest since it began
wire [11:0] a_size = a_top - a_ref;
wire [11:0] a_near = {1'b0, a_size[11:1]} + {3'd0, a_size[11:3]};   // 5/8
wire signed [12:0] a_dev = $signed({1'b0, x_now}) - $signed({1'b0, a_ref});
wire a_back = ~a_raw && rd_a_s && (a_held != `HOLD) && (a_dev < $signed({1'b0, a_near}));
wire a_over = (a_low == 8'd200);    // a pause is 41 cycles at most
wire b_over = ~rd_b_s && (b_same == 11'd1600);  // 12.5 etu, SOF and EOF are 11

always @(posedge clk)
begin
    x_in <= {x_in[29:0], adc_d};
    x_old <= x_in[39:30];
    x_sum <= x_sum + {2'b00, x_in[9:0]} - {2'b00, x_old};
    x_wp <= x_wp + 1'b1;
    x_ram[x_wp] <= x_sum;
    x_then <= x_ram[x_rp];
    x_now <= x_sum;
    x_diff <= $signed({1'b0, x_then}) - $signed({1'b0, x_now});

    a_fade <= a_fade + 1'b1;
    if (x_abs > a_peak)
        a_peak <= x_abs;
    else if (&a_fade)
        a_peak <= a_peak - {3'd0, a_peak[11:3]};

    b_idle <= b_step ? 11'd0 : (&b_idle) ? b_idle : b_idle + 1'b1;
    if (&b_idle)
        b_peak <= 12'd0;
    else if (x_abs > b_peak)
        b_peak <= x_abs;

    if (~enable || a_over || a_back)
        a_raw <= 1'b1;
    else if (a_turn)
        a_raw <= ~a_raw;
    if (~enable || b_over || b_free)
        b_raw <= 1'b1;
    else if (b_turn)
        b_raw <= ~b_raw;

    a_low <= (rd_a_s || a_over) ? 8'd0 : a_low + 1'b1;
    // since the last change of the line, the other level is then still in rd_b_prev
    a_rail <= ~rd_a_s & (a_rail | (&x_now[11:4]));
    a_cap <= ~rd_a_s & (a_cap | (a_rail & (a_low == 8'd44)));
    b_same <= ((rd_b_s != rd_b_prev) || b_over) ? 11'd0 : (&b_same) ? b_same : b_same + 1'b1;

    a_run <= (a_cand && ~a_turn) ? a_run + 1'b1 : 3'd0;
    b_run <= (b_cand && ~b_turn) ? b_run + 1'b1 : 3'd0;
    b_arun <= b_again ? b_arun + 1'b1 : 3'd0;
    if (b_again && b_arun == 3'd5)
        b_kick <= 6'd48;
    else if (b_kick != 6'd0)
        b_kick <= b_kick - 1'b1;

    // the size of an edge is still growing when it is taken
    if (a_turn)
    begin
        a_last <= x_abs;
        a_since <= 6'd0;
        a_ref <= x_then;
    end
    else
    begin
        if (a_raw != x_diff[12] && a_since < 6'd20 && x_abs > a_last)
            a_last <= x_abs;
        if (~&a_since)
            a_since <= a_since + 1'b1;
    end
    if (b_turn || (b_again && b_arun == 3'd5))
    begin
        b_last <= x_abs;
        b_since <= 6'd0;
    end
    else
    begin
        if (b_raw != x_diff[12] && b_since < 6'd20 && x_abs > b_last)
            b_last <= x_abs;
        if (~&b_since)
            b_since <= b_since + 1'b1;
    end

    if ((a_raw && a_run == 3'd0) || x_now > a_top)
        a_top <= x_now;

    if (a_turn)
        a_held <= 4'd0;
    else if (a_held != `HOLD)
        a_held <= a_held + 1'b1;
    else
        rd_a_s <= a_raw;

    if (b_free || b_kick != 6'd0)
        rd_b_s <= 1'b1;
    else if (b_turn)
        b_held <= 4'd0;
    else if (b_held != `HOLD)
        b_held <= b_held + 1'b1;
    else
        rd_b_s <= b_raw;
    rd_b_prev <= rd_b_s;
end

////////////////////////////////////////////////////////////////////////////////
// Type A reader above 106 kbit/s. The pauses are as short as 9 cycles and 16 apart, the carrier does not get back
// to its level between them and the AC coupling moves all of it. Only the start of a pause counts, it is
// the steepest step there is: the change over 3 cycles, two samples summed up. One has to be more than half of what
// the last ones were, the first of a frame three quarters: a card close by can be more than half as strong. What the
// reader does in between, less power, is made up for by letting the old size fade while it is quiet.
////////////////////////////////////////////////////////////////////////////////
`define F_STEP      11'd24      // of 2046
reg signed [11:0] f_step = 12'sd0;
reg [10:0] f_peak = 11'd0;
reg [5:0] f_wait = 6'd0;        // no other one so soon after a start
wire [5:0] f_len = (rate_rdr == 2'd3) ? 6'd11 : (rate_rdr == 2'd2) ? 6'd22 : 6'd44;
reg [13:0] f_idle = 14'd0;       // cycles without the reader and without a card
wire f_fade = (f_idle[10:0] == 11'h7FF) && ~f_idle[13] && ~tag_busy;
reg [10:0] f_min = 11'd0;
wire f_new = ~f_step[11] && (f_step[10:0] > `F_STEP) && (f_step[10:0] > f_min) && (f_wait == 6'd0) && ~tag_busy;
always @(posedge clk)
begin
    f_step <= $signed({2'b00, adc_d}) + $signed({2'b00, x_in[9:0]}) - $signed({2'b00, x_in[29:20]}) - $signed({2'b00, x_in[39:30]});
    rd_a_start <= f_new;
    f_wait <= f_new ? f_len : (f_wait != 6'd0) ? f_wait - 1'b1 : 6'd0;
    f_min <= {1'b0, f_peak[10:1]} + (tag_a_mask ? 11'd0 : {2'd0, f_peak[10:2]});
    f_idle <= tag_a_mask ? 14'd0 : (tag_busy || f_idle[13]) ? f_idle : f_idle + 1'b1;
    if (~hbr)
        f_peak <= 11'd0;
    else if (f_new || f_fade)
        f_peak <= f_peak - {3'd0, f_peak[10:3]};
    else if (f_wait != 6'd0 && ~f_step[11] && f_step[10:0] > f_peak)
        f_peak <= f_step[10:0];
end

// two samples a word
reg b_smp0 = 1'b1, b_smp1 = 1'b1;
always @(posedge clk)
begin
    if (cnt == 6'd32)
        b_smp0 <= rd_b_s | b_mute;
    if (cnt == 6'd0)
        b_smp1 <= rd_b_s | b_mute;
end

////////////////////////////////////////////////////////////////////////////////
// Type A polling command. Modified Miller is decoded from the distance between
// the starts of two pauses, 128 cycles are one bit:
//
//   after a pause at the start of a bit (Z)   128: 0     192: 1
//   after a pause in the middle of a bit (X)  128: 1     192: 0 0     256: 0 1
//
// No pause for 2.5 bits ends the frame. If the last pause was a Z it belongs
// to the end of communication and is no data.
////////////////////////////////////////////////////////////////////////////////
reg [8:0] a_gap;                // cycles since the start of the last pause
reg a_active;
reg a_last_x;
reg [3:0] a_bits;
reg [8:0] a_sh;                 // LSB first, the newest bit is a_sh[8]

wire a_fall = rd_a_prev & ~rd_a_level;
wire a_end  = (a_gap == 9'd320);
wire a_d10  = (a_gap >= 9'd96)  && (a_gap < 9'd160);
wire a_d15  = (a_gap >= 9'd160) && (a_gap < 9'd224);
wire a_d20  = (a_gap >= 9'd224) && (a_gap < 9'd288);
wire a_two  = a_last_x && (a_d15 || a_d20);
wire a_new  = a_last_x ? (a_d10 || a_d20) : a_d15;

reg poll_a;

always @(posedge clk)
begin
    poll_a <= 1'b0;

    if (~enable)
    begin
        a_gap <= 9'd0;
        a_active <= 1'b0;
    end
    else if (a_fall && a_end)
    begin
        // idle before: start of communication, a Z
        a_gap <= 9'd1;
        a_active <= 1'b1;
        a_last_x <= 1'b0;
        a_bits <= 4'd0;
    end
    else if (a_fall && a_gap >= 9'd96)
    begin
        a_gap <= 9'd1;
        if ((a_d10 || a_d15 || (a_d20 && a_last_x)) && a_active && ~(&a_bits[3:1]))
        begin
            a_sh <= a_two ? {a_new, 1'b0, a_sh[8:2]} : {a_new, a_sh[8:1]};
            a_bits <= a_bits + (a_two ? 4'd2 : 4'd1);
            // half a bit more or less changes the half of the bit the pause is in
            a_last_x <= a_last_x ^ a_d15;
        end
        else
            // no Miller, or past the bits of interest: wait for the next frame
            a_active <= 1'b0;
    end
    else if (~a_end)
    begin
        // a second edge within 96 cycles is the same pause
        a_gap <= a_gap + 1'b1;
        if (a_gap == 9'd319)
        begin
            // short frames
            if (a_active && ((~a_last_x && a_bits == 4'd8 && a_sh[7:1] == 7'h26) ||
                             ( a_last_x && a_bits == 4'd7 && a_sh[8:2] == 7'h52)))
                poll_a <= 1'b1;
            a_active <= 1'b0;
        end
        // standard frame starting with 6A and its odd parity
        else if (a_active && a_bits == 4'd9 && a_sh == {1'b1, 8'h6A})
            poll_a <= 1'b1;
    end
    // no pause is that long, but a bit of a type B reader at 212 with a deep modulation is
    if (a_low == 8'd60)
        a_active <= 1'b0;
end

////////////////////////////////////////////////////////////////////////////////
// Type B polling command: SOF (10..11 etu low, 2..3 etu high), then the first
// character, start bit, 8 bits LSB first, stop bit. 1 etu = 128 cycles.
////////////////////////////////////////////////////////////////////////////////
`define B_IDLE  2'd0
`define B_LOW   2'd1
`define B_HIGH  2'd2
`define B_CHAR  2'd3

reg [1:0] b_state;
reg [10:0] b_cnt;
reg [9:0] b_sh;
reg poll_b;

wire b_fall = rd_b_prev & ~rd_b_s;

always @(posedge clk)
begin
    poll_b <= 1'b0;
    b_cnt <= b_cnt + 1'b1;

    if (~enable)
        b_state <= `B_IDLE;
    else
    case (b_state)
        `B_IDLE:
        begin
            b_cnt <= 11'd0;
            if (b_fall) b_state <= `B_LOW;
        end
        `B_LOW:
        begin
            if (rd_b_s)
            begin
                // 9.25 etu, the slicer shifts the edges a little
                b_state <= (b_cnt >= 11'd1184) ? `B_HIGH : `B_IDLE;
                b_cnt <= 11'd0;
            end
            else if (b_cnt == 11'd1536)     // 12 etu
                b_state <= `B_IDLE;
        end
        `B_HIGH:
        begin
            if (b_fall)
            begin
                b_state <= `B_CHAR;
                b_cnt <= 11'd0;
            end
            else if (b_cnt == 11'd512)      // 4 etu
                b_state <= `B_IDLE;
        end
        `B_CHAR:
        begin
            if (b_cnt[6:0] == 7'd64)
                b_sh <= {rd_b_s, b_sh[9:1]};
            if (b_cnt == {4'd9, 7'd65})     // the stop bit is in
            begin
                if (b_sh[9] && ~b_sh[0] && (b_sh[8:1] == 8'h05 || b_sh[8:1] == 8'h6A))
                    poll_b <= 1'b1;
                b_state <= `B_IDLE;
            end
        end
    endcase
end

always @(posedge clk)
begin
    if (~enable)
    begin
        locked <= 1'b0;
        type_b <= 1'b0;
    end
    else if (poll_a | poll_b)
    begin
        locked <= 1'b1;
        type_b <= poll_b;
    end
    else if (other_poll)
    begin
        locked <= 1'b0;
        type_b <= 1'b0;
    end
end
assign poll = poll_a | poll_b;

////////////////////////////////////////////////////////////////////////////////
// To the ARM. ssp_clk = 13.56 MHz / 4, 16 bits, TI mode: ssp_frame is high
// during the last bit. All events sit at odd counts because cnt can skip 14
// (or 46, ..) or stay a cycle longer at 13 when it follows the reader.
////////////////////////////////////////////////////////////////////////////////
assign rd_a_level = rd_a_s | a_cap;

wire [9:0] card_b;              // bits, below
wire [15:0] word_106 = { hbr ? rd_a_106 : rd_a_samples, b_smp0, b_smp1,
                        other_on ? other_word :
                        (locked & type_b) ? card_b
                                          : {5'b10000, locked, (locked & ~tag_a_mask) ? tag_a_samples : 4'b0000} };

reg [15:0] to_arm;

////////////////////////////////////////////////////////////////////////////////
// Bit rates
////////////////////////////////////////////////////////////////////////////////
reg [4:0] rt;
initial
begin
    rt = 5'd0;
    hbr = 1'b0;
end

always @(posedge clk)
begin
    rt <= {rt[3:0], rate_toggle};   // the rates themselves come through 3 registers
    if (~enable || poll_a || poll_b || other_poll)
        hbr <= 1'b0;
    else if (rt[4] ^ rt[3])
        hbr <= (rate_tag != 2'd0) || (rate_rdr != 2'd0);
end

// the type B reader sends: an edge within the last 512 cycles, or its EOF, a low that comes within
// 1024 cycles of the last edge (a card answers later than that). A strong field's level creeps back
// during the EOF, the card demodulator would take it for an answer
reg [10:0] b_quiet = 11'd1024;
reg b_eof = 1'b0;
// A low of 10 etu is a SOF or an EOF, in turns. After the EOF the edges are the card's: its noise
// before the answer, the start of its subcarrier. In step again when the line stays high after such
// a low, after a SOF the first start bit comes within 400 cycles. The reader waits 4096 cycles for an
// answer at least, a low that looks like a SOF before that is the card's as well
reg b_long = 1'b0, b_done = 1'b1;
reg [12:0] b_wait = 13'd4096;       // cycles since the EOF
wire b_was_long = b_quiet >= (11'd1216 >> (hbr ? rate_rdr : 2'd0));
assign b_reader = (b_quiet[10:9] == 2'd0) | b_eof;
always @(posedge clk)
begin
    if (rd_b_s ^ rd_b_prev)
        b_quiet <= 11'd0;
    else if (~&b_quiet[10:8])
        b_quiet <= b_quiet + 1'b1;
    if (rd_b_s & ~rd_b_prev)
        b_long <= b_was_long;
    if (rd_b_s & b_long & (b_quiet == 11'd480))
        b_done <= 1'b1;
    else if (rd_b_s & ~rd_b_prev & b_was_long)
        b_done <= ~(b_done & b_wait[12]);
    b_wait <= ~b_done ? 13'd0 : b_wait[12] ? b_wait : b_wait + 1'b1;
    if (rd_b_s | b_mute)
        b_eof <= 1'b0;
    else if (rd_b_prev)
        b_eof <= ~b_quiet[10] & ~b_done;
end

// Type B reader above 106 kbit/s: characters of 10 bits, each timed from its own falling edge.
// SOF and EOF come out as a character of zeros, the level has to go high before the next
reg [6:0] u_cnt;
reg [3:0] u_bit;
reg u_run = 1'b0, u_push = 1'b0, u_val;
wire [6:0] u_last = 7'd127 >> rate_rdr;
wire [6:0] u_mid = 7'd64 >> rate_rdr;

always @(posedge clk)
begin
    u_push <= 1'b0;
    // the phase flips of a card's answer look like a fast reader
    if (~hbr || ~type_b || rate_rdr == 2'd0 || tag_busy)
        u_run <= 1'b0;
    else if (~u_run)
    begin
        u_cnt <= 7'd1;
        u_bit <= 4'd0;
        u_run <= b_fall;
    end
    else
    begin
        u_cnt <= (u_cnt == u_last) ? 7'd0 : u_cnt + 1'b1;
        if (u_cnt == u_mid)
        begin
            u_push <= 1'b1;
            u_val <= rd_b_s;
            u_bit <= u_bit + 1'b1;
            if (u_bit == 4'd9)
                u_run <= 1'b0;
        end
    end
end

// bits since the last word
reg [5:0] q_rd = 6'd1, q_tag = 6'd1;
reg [7:0] a_lv = 8'hFF;
reg hdr = 1'b0;                 // this period has two words
reg [15:0] q_amp = 16'd0;
wire soft_a = locked & ~type_b & ~hbr & ~tag_a_mask;
reg [15:0] second;
assign hbr_link = hbr | hdr;
wire load = (cnt == 6'd3);

// at the rail for a whole period: no answer shows there
reg pinned = 1'b0, pin_all = 1'b0;
always @(posedge clk)
begin
    if (load)
        pinned <= pin_all;
    pin_all <= (load | pin_all) & ~|x_now[11:4];
end

// the level of an answer, two bits a word
reg [15:0] lv_sh = 16'd0;
reg [3:0] lv_exp = 4'd0;
reg [2:0] lv_n = 3'd0;          // symbols to go
reg lv_norm = 1'b0, lv_lock = 1'b0;
wire [1:0] lv_sym = (lv_n == 3'd5) ? 2'b01 : (lv_n == 3'd4) ? lv_exp[3:2] : (lv_n == 3'd3) ? lv_exp[1:0]
                  : (lv_n == 3'd2) ? lv_sh[14:13] : (lv_n == 3'd1) ? lv_sh[12:11] : {pinned, 1'b0};
always @(posedge clk)
begin
    lv_lock <= tag_locked;
    if (tag_locked & ~lv_lock)
    begin
        lv_sh <= tag_level;
        lv_exp <= 4'd15;
        lv_norm <= 1'b1;
        lv_n <= 3'd0;
    end
    else if (lv_norm)
    begin
        if (lv_sh[15] || lv_exp == 4'd0)
        begin
            lv_norm <= 1'b0;
            lv_n <= 3'd5;
        end
        else
        begin
            lv_sh <= {lv_sh[14:0], 1'b0};
            lv_exp <= lv_exp - 1'b1;
        end
    end
    else if (load && lv_n != 3'd0)
        lv_n <= lv_n - 1'b1;
end
assign card_b = {2'b00, lv_sym, q_tag};

always @(posedge clk)
begin
    q_rd  <= load ? (u_push ? {5'd1, u_val} : 6'd1)     : u_push   ? {q_rd[4:0], u_val}    : q_rd;
    q_tag <= load ? (tag_push ? {5'd1, tag_bit} : 6'd1) : tag_push ? {q_tag[4:0], tag_bit} : q_tag;
    if (slot_push)
        q_amp <= {q_amp[11:0], slot_amp};
    if (cnt[2:0] == 3'd0)
        a_lv <= {a_lv[6:0], rd_a_slot};

    // ssp_clk = 13.56 MHz / 2 with two words. cnt does not jump then, see ab_hbr in hi_iso14443ab_demod
    if (load)
    begin
        hdr <= hbr | soft_a;
        to_arm <= (hbr | soft_a) ? {word_106[15:10], 5'b10000, 2'b01, 1'b0, soft_a, soft_a ? pinned : type_b} : word_106;
        second <= soft_a ? q_amp : type_b ? {q_rd, card_b}
                         : {(rate_rdr == 2'd3) ? a_lv : {4'd0, rd_a_samples},
                            lv_sym, (rate_tag != 2'd0) ? q_tag : {2'd0, tag_a_mask ? 4'd0 : tag_a_samples}};
    end
    else if (hdr ? cnt[0] : (cnt[1:0] == 2'd3))
        to_arm <= (hdr && cnt == 6'd35) ? second : {to_arm[14:0], 1'b0};

    if (load || (hdr ? cnt[0] : (cnt[1:0] == 2'd3)))
        ssp_clk <= 1'b1;
    else if (hdr ? ~cnt[0] : (cnt[1:0] == 2'd1))
        ssp_clk <= 1'b0;

    if (load || (hdr && cnt == 6'd35))
        ssp_frame <= 1'b0;
    else if (hdr ? (cnt[4:0] == 5'd1) : (cnt == 6'd63))
        ssp_frame <= 1'b1;
end

assign ssp_din = to_arm[15];

endmodule
