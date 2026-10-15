# Host build of the matched game C against port/ shims. Run from port/: `make` or `make report`.
# Reads ../src and ../include only; writes to port/build.
CC      ?= clang
PY      ?= python3
BUILD   := build
SRC     := ../src
# Game TUs: 32-bit ELF, freestanding (game headers assert 4-byte pointers; only repo headers are used).
GAME_TARGET ?= --target=i686-unknown-linux-gnu
CFLAGS  := $(GAME_TARGET) -ffreestanding -fno-pic -std=gnu89 -w -fno-builtin -fcommon -O0 -g -I../include -Iinclude -include include/host_compat.h
SHIM_CFLAGS := -std=c99 -O1 -g -Iinclude -fno-builtin

SHIM_SRCS := $(wildcard shims/*.c)
SHIM_OBJS := $(patsubst shims/%.c,$(BUILD)/shims/%.o,$(SHIM_SRCS))

all: report

$(BUILD)/shims/%.o: shims/%.c include/port_log.h
	@mkdir -p $(dir $@)
	$(CC) $(SHIM_CFLAGS) -c $< -o $@

$(BUILD)/libport_shims.a: $(SHIM_OBJS)
	rm -f $@; ar rcs $@ $^

stubs:
	$(PY) tools/gen_stubs.py

# Game TUs: compiled by the report script (some TUs fail on a host compiler; those are reported, not fatal).
report: $(BUILD)/libport_shims.a
	$(PY) tools/port_report.py --cc "$(CC)" --cflags "$(CFLAGS)" --build $(BUILD) --src $(SRC)

clean:
	rm -rf $(BUILD)

.PHONY: all report stubs clean
