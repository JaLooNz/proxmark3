# Test bench of the combined sniffer of the Proxmark5, see README.md
ROOT      = ../..
FPGA      = $(ROOT)/fpga
VERILATOR ?= verilator
BUILD     = build

HDL  = $(FPGA)/pm5/hi_iso14443ab_demod.v $(FPGA)/pm5/hi_iso14443ab.v
HDL += $(wildcard $(FPGA)/pm5/hi_flite_sniff.v $(FPGA)/pm5/fpga_pm5_hf_14ab.v $(FPGA)/pm5/fpga_pm5_hf_abc.v)
ARM  = $(wildcard $(ROOT)/armsrc/iso14443a.[ch] $(ROOT)/armsrc/iso14443ab.c $(ROOT)/armsrc/pm5_sniff_hbr.[ch] $(ROOT)/armsrc/felica_sniff.[ch] $(ROOT)/armsrc/iso14443ab_miller.[ch])

all: $(BUILD)/signal_gen $(BUILD)/testbench

$(BUILD)/signal_gen: signal_gen.c | $(BUILD)
	$(CC) -O2 -Wall -o $@ $< -lm

$(BUILD)/testbench: testbench.cpp $(BUILD)/decoder.o $(HDL) | $(BUILD)
	rm -f $(BUILD)/verilator/Vfpga_hf
	$(VERILATOR) --cc --exe --build -O3 -Wno-fatal -Wno-lint -Wno-style --x-initial 0 --x-assign 0 -CFLAGS -O2 \
		-DPM5 -DWITH_TIMODE --top-module fpga_hf --Mdir $(BUILD)/verilator -I$(FPGA)/common \
		$(FPGA)/common/define.v $(HDL) $(CURDIR)/testbench.cpp $(abspath $(BUILD)/decoder.o) > $(BUILD)/verilator.log
	cp $(BUILD)/verilator/Vfpga_hf $@

$(BUILD)/decoder.o: make_decoder.py $(ARM) | $(BUILD)
	python3 make_decoder.py $(ROOT) $(BUILD)/decoder.c
	$(CC) -O2 -w -c -o $@ $(BUILD)/decoder.c

$(BUILD):
	mkdir -p $@

# a quick one, `./bench.py` runs everything
check: all
	python3 test_scenarios.py
	python3 test_ranges.py
	python3 test_overrun.py
	python3 test_arm.py
	python3 bench.py -s 1

clean:
	rm -rf $(BUILD)

.PHONY: all check clean
