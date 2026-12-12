CC ?= cc
CFLAGS ?= -O0 -fno-stack-protector -Wall -Wextra -Wno-array-bounds
BIN_DIR := bin
TARGETS := $(BIN_DIR)/01_magic_header $(BIN_DIR)/02_checksum_parser

.PHONY: all test clean

all: $(TARGETS)

$(BIN_DIR):
	mkdir -p $@

$(BIN_DIR)/01_magic_header: 01_magic_header.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BIN_DIR)/02_checksum_parser: 02_checksum_parser.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -o $@

test: all
	python3 smoke_test.py

clean:
	rm -rf $(BIN_DIR)
