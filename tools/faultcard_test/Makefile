# Host test of armsrc/faultcard.c. Does not need a Proxmark.
#   make -C tools/faultcard_test check
CC ?= gcc
CFLAGS ?= -O2 -g -Wall -fsanitize=address,undefined -fno-sanitize-recover
ROOT = ../..
SRC = test_faultcard.c $(ROOT)/armsrc/faultcard.c $(ROOT)/common/crc16.c $(ROOT)/common/commonutil.c
test_faultcard: $(SRC) $(ROOT)/armsrc/faultcard.h $(ROOT)/include/pm3_cmd.h
	$(CC) $(CFLAGS) -iquote $(ROOT)/armsrc -I$(ROOT)/common -I$(ROOT)/include -o $@ $(SRC)
check: test_faultcard
	./test_faultcard
clean:
	rm -f test_faultcard
.PHONY: check clean
