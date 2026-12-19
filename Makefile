# Build libprg without CMake: `make`, `make test`, `make clean`
CC      = gcc
CFLAGS  ?= -std=gnu11 -Wall -O2
CPPFLAGS = -Ilibprg/src/include

BUILD = build
SRCS  = $(wildcard libprg/src/libprg/*.c)
OBJS  = $(patsubst libprg/src/libprg/%.c,$(BUILD)/obj/%.o,$(SRCS))
LIB   = $(BUILD)/libprg.a

.PHONY: all test clean

all: $(LIB) $(BUILD)/hash_table_keys

$(BUILD)/obj/%.o: libprg/src/libprg/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(LIB): $(OBJS)
	$(AR) rcs $@ $^

$(BUILD)/hash_table_keys: examples/hash_table_keys.c $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIB) -o $@

$(BUILD)/smoke_test: tests/smoke_test.c $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIB) -o $@

test: $(BUILD)/smoke_test
	./$(BUILD)/smoke_test

clean:
	rm -rf $(BUILD)
