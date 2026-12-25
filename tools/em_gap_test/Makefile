# Host test of armsrc/em_gap.c. Does not need a Proxmark.
#   make -C tools/em_gap_test && tools/em_gap_test/test_em_gap
CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra
ROOT = ../..
test_em_gap: test_em_gap.c $(ROOT)/armsrc/em_gap.c $(ROOT)/armsrc/em_gap.h
	$(CC) $(CFLAGS) -I$(ROOT)/armsrc -I$(ROOT)/include -o $@ test_em_gap.c $(ROOT)/armsrc/em_gap.c
clean:
	rm -f test_em_gap
.PHONY: clean
