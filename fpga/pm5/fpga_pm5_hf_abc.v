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
// HF side of the combined ISO14443-A/B and FeliCa sniffer image (fpga_pm5_hf_abc)
//
// Built with `make -C fpga fpga_pm5_hf_abc`, embedded in the firmware and loaded
// into the FPGA's SRAM by `hf abc sniff`. It takes the place of
// fpga_pm5_hf.v: one major mode and nothing that transmits, the image in the
// FPGA's flash runs all the others.
//-----------------------------------------------------------------------------

module fpga_hf(
    input ck_1356meg,
    input spck,
    input ncs,
    input [7:0] adc_d,
    input mosi,
    input ssp_dout,
    input ce,
    input [9:0] adc_d10,    // all 10 ADC bits

    output ssp_din,
    output ssp_frame,
    output ssp_clk,
    output adc_clk,
    output miso,
    output pwr_lo,
    output pwr_hi,
    output pwr_oe1,
    output pwr_oe2,
    output pwr_oe4,
    output dbg,
    output reg [11:0] pwm_duty = 12'h800
);

assign miso = 1'bZ;
assign pwr_lo = 1'b0;
assign pwr_hi = 1'b0;
assign pwr_oe1 = 1'b0;
assign pwr_oe2 = 1'b0;
assign pwr_oe4 = 1'b0;
assign dbg = 1'b0;

// commands of the ARM, 16 bits, 4 of them the command
reg [15:0] shift_reg;
always @(posedge spck)
    if (~ncs & ce)
        shift_reg <= {shift_reg[14:0], mosi};

reg [8:0] conf_word = 9'h1FF;
reg [5:0] threshold = 6'd7;
reg [5:0] threshold_high = 6'd20;
reg [1:0] sc_rate_tag = 2'd0;
reg [1:0] sc_rate_rdr = 2'd0;
reg sc_toggle = 1'b0;       // a rate command came

always @(posedge ncs)
    if (ce)
        case (shift_reg[15:12])
            `FPGA_CMD_SET_CONFREG: conf_word <= shift_reg[8:0];
            `FPGA_CMD_SET_EDGE_DETECT_THRESHOLD:
            begin
                threshold <= shift_reg[5:0];
                threshold_high <= shift_reg[11:6];
            end
            `FPGA_CMD_SET_PWR_PWM_LOW_COUNT: pwm_duty <= shift_reg[11:0];
            `FPGA_CMD_PM5_SNIFF_RATE:
            begin
                sc_rate_tag <= shift_reg[1:0];
                sc_rate_rdr <= shift_reg[3:2];
                sc_toggle <= ~sc_toggle;
            end
        endcase

wire enable = ce && (conf_word[8:6] == `FPGA_MAJOR_MODE_HF_ISO14443AB);

// the command lands at any instant of the sniffer's clock: re-timed, and taken once two samples
// agree, so that all its flops switch on one edge
reg [3:0] rate_s1 = 4'd0, rate_s2 = 4'd0, rate = 4'd0;
always @(posedge ck_1356meg)
begin
    rate_s1 <= {sc_rate_rdr, sc_rate_tag};
    rate_s2 <= rate_s1;
    if (rate_s2 == rate_s1)
        rate <= rate_s2;
end

// the demodulators sample half a cycle after the ADC's outputs were taken
assign adc_clk = ck_1356meg;
reg [9:0] adc_half;
always @(negedge ck_1356meg)
    adc_half <= adc_d10;

wire [5:0] cnt;
wire rd_a, rd_a_active, rd_a_slicer, rd_a_start, rd_a_level, b_reader, type_b, hbr, hbr_link;
wire [3:0] rd_a_samples, tag_a_samples, slot_amp;
wire slot_push, tag_push, tag_bit, tag_busy, tag_locked;
wire [15:0] tag_level;

hi_iso14443ab_demod demod(
    .ck_1356meg (ck_1356meg),
    .enable     (enable),
    .adc_d10    (adc_half),
    .rate_tag   (hbr ? rate[1:0] : 2'd0),
    .rate_rdr   ((hbr && ~type_b) ? rate[3:2] : 2'd0),
    .edge_detect_threshold ({5'b00000, threshold}),
    .edge_detect_threshold_high ({5'b00000, threshold_high}),
    .ab_type_b  (type_b),
    .ab_b_reader (b_reader),
    .ab_hbr     (hbr_link),
    .ab_reader_level (rd_a_slicer),
    .ab_reader_start (rd_a_start),
    .sync_cnt   (cnt),
    .reader_signal (rd_a),
    .reader_active (rd_a_active),
    .reader_level (rd_a_level),
    .reader_samples (rd_a_samples),
    .tag_samples (tag_a_samples),
    .slot_push  (slot_push),
    .slot_amp   (slot_amp),
    .tag_push   (tag_push),
    .tag_bit    (tag_bit),
    .tag_busy   (tag_busy),
    .tag_locked (tag_locked),
    .tag_level  (tag_level)
);

wire ab_poll, c_busy, c_sync, c_push, c_bit, c_fast;
reg type_c = 1'b0, c_start = 1'b0;
reg [5:0] c_bits = 6'd1;
reg [1:0] c_hold = 2'd0;         // words until the last bits are out

hi_iso14443ab sniff(
    .clk           (ck_1356meg),
    .enable        (enable),
    .cnt           (cnt),
    .rd_a          (rd_a),
    .rd_a_samples  (rd_a_samples),
    .tag_a_samples (tag_a_samples),
    .tag_a_mask    (rd_a_active),
    .rd_a_level    (rd_a_slicer),
    .rd_a_start    (rd_a_start),
    .adc_d         (adc_half),
    .rate_toggle   (sc_toggle),
    .rate_tag      (rate[1:0]),
    .rate_rdr      (rate[3:2]),
    .rd_a_slot     (rd_a_level),
    .slot_push     (slot_push),
    .slot_amp      (slot_amp),
    .tag_push      (tag_push),
    .tag_bit       (tag_bit),
    .tag_busy      (tag_busy),
    .tag_locked    (tag_locked),
    .tag_level     (tag_level),
    .hbr           (hbr),
    .hbr_link      (hbr_link),
    .b_reader      (b_reader),
    .ssp_din       (ssp_din),
    .ssp_frame     (ssp_frame),
    .ssp_clk       (ssp_clk),
    .locked        (),
    .type_b        (type_b),
    .poll          (ab_poll),
    .other_on      (type_c),
    .other_word    ({2'b01, c_start, c_fast, c_bits})
);

// FeliCa, conf_word[0]. Its sync code takes the card side of the words over until the frame ends, or a
// polling command of type A or B comes. Then type A or B goes on where it was, at its bit rates. The words have
//   [9:8] = 01, [7] a sync code came, [6] 424 kbit/s, [5:0] bits after it: a 1, then up to 5 bits
hi_flite_sniff flite(
    .clk           (ck_1356meg),
    .enable        (enable & conf_word[0]),
    .adc_d         (adc_half),
    .sync          (c_sync),
    .busy          (c_busy),
    .push          (c_push),
    .push_bit      (c_bit),
    .fast          (c_fast)
);

always @(posedge ck_1356meg)
begin
    if (~enable || ab_poll)
        type_c <= 1'b0;
    else if (c_sync)
        type_c <= 1'b1;
    else if (~c_busy && c_hold == 2'd0)
        type_c <= 1'b0;
    if (c_sync | c_busy)
        c_hold <= 2'd2;
    else if (cnt == 6'd4 && c_hold != 2'd0)
        c_hold <= c_hold - 1'b1;
    if (cnt == 6'd3)
    begin
        c_start <= c_sync;
        c_bits <= c_push ? {5'd1, c_bit} : 6'd1;
    end
    else
    begin
        if (c_sync)
            c_start <= 1'b1;
        if (c_push)
            c_bits <= {c_bits[4:0], c_bit};
    end
end

endmodule
