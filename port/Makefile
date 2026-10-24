# Host build of the matched game C against port/ shims. Run from port/: `make` or `make report`.
# Reads ../src and ../include only; writes to port/build.
CC      ?= clang
PY      ?= python3
BUILD   := build
SRC     := ../src
# Game TUs: 32-bit ELF, freestanding (game headers assert 4-byte pointers; only repo headers are used).
GAME_TARGET ?= --target=i686-unknown-linux-gnu
CFLAGS  := $(GAME_TARGET) -ffreestanding -fno-pic -std=gnu89 -w -fno-builtin -fcommon -O0 -g -I../include -Iinclude -include include/host_compat.h
SHIM_CFLAGS := -std=c99 -D_DEFAULT_SOURCE -D_DARWIN_C_SOURCE -O1 -g -Iinclude -fno-builtin
# SDL2 (pad/rumble) is optional: without it the pad shims return idle input.
SDL_CONFIG ?= $(shell command -v sdl2-config 2>/dev/null)
ifneq ($(SDL_CONFIG),)
SHIM_CFLAGS += -DPORT_HAVE_SDL $(shell $(SDL_CONFIG) --cflags)
SHIM_LIBS   := $(shell $(SDL_CONFIG) --libs)
endif

SHIM_SRCS := $(wildcard shims/*.c)
SHIM_OBJS := $(patsubst shims/%.c,$(BUILD)/shims/%.o,$(SHIM_SRCS))

all: report

$(BUILD)/shims/%.o: shims/%.c include/port_log.h include/port_host.h include/port_pad.h include/port_mc.h include/port_gfx.h include/port_asset.h include/port_snd.h include/port_motion.h
	@mkdir -p $(dir $@)
	$(CC) $(SHIM_CFLAGS) -c $< -o $@

$(BUILD)/libport_shims.a: $(SHIM_OBJS)
	rm -f $@; ar rcs $@ $^

stubs:
	$(PY) tools/gen_stubs.py

# Game TUs: compiled by the report script (some TUs fail on a host compiler; those are reported, not fatal).
report: $(BUILD)/libport_shims.a
	$(PY) tools/port_report.py --cc "$(CC)" --cflags "$(CFLAGS)" --build $(BUILD) --src $(SRC)

# Host unit tests for the real shims (flib math in test_host_math; AFS reads, memory-card round-trip, pad, fileio).
# PORT_REAL_DISC=../disc/PS2 also checks an entry of the real AFS01.AFS.
test: $(BUILD)/test_host_io $(BUILD)/test_host_math $(BUILD)/test_host_pad $(BUILD)/test_host_gfx $(BUILD)/test_host_asset $(BUILD)/test_host_ss $(BUILD)/test_host_motion
	./$(BUILD)/test_host_io
	./$(BUILD)/test_host_math
	./$(BUILD)/test_host_pad
	./$(BUILD)/test_host_gfx
	./$(BUILD)/test_host_ss
	./$(BUILD)/test_host_motion
	$(PY) tools/gen_asset_fixtures.py $(BUILD)/fixtures
	./$(BUILD)/test_host_asset $(BUILD)/fixtures

$(BUILD)/test_host_io: tests/test_host_io.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_pad: tests/test_host_pad.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_gfx: tests/test_host_gfx.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_asset: tests/test_host_asset.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_ss: tests/test_host_ss.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_motion: tests/test_host_motion.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_math: tests/test_host_math.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Hierarchy real-data check (needs disc/PS2): poses every AHI in AFS02 stage/effect entries, compares with motion_ref.py.
motiontest: $(BUILD)/motion_test
	cd .. && $(PY) port/tools/motion_ref.py $(ENTRIES)

$(BUILD)/motion_test: tools/motion_test.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Pad smoke (needs SDL2 + a display): `make smoke`, then press keys / pad buttons; Esc quits.
smoke: $(BUILD)/pad_smoke
	./$(BUILD)/pad_smoke

$(BUILD)/pad_smoke: tools/pad_smoke.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Sprite-set smoke (needs SDL2 + a display, and `tools/ss.py dump 433 assets/ss/433` first): cycles 8 frames.
# SS=path FIRST=n COUNT=n override; PORT_HEADLESS=1 + extra args to dump a PPM.
SS    ?= ../assets/ss/433/433.ss
FIRST ?= 0
COUNT ?= 8
spritetest: $(BUILD)/sprite_test
	./$(BUILD)/sprite_test $(SS) $(FIRST) $(COUNT)

$(BUILD)/sprite_test: tools/sprite_test.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Audio: `make sndtest` plays AFS00 BGM 0 (SND=n SECS=s); PORT_HEADLESS=1 checks a rendered second instead.
sndtest: $(BUILD)/snd_test
	PORT_DISC_DIR=$${PORT_DISC_DIR:-../disc/PS2} ./$(BUILD)/snd_test $(or $(SND),0) $(or $(SECS),5)

setest: $(BUILD)/snd_test
	SE=$(or $(SE),0x10:0) PORT_DISC_DIR=$${PORT_DISC_DIR:-../disc/PS2} ./$(BUILD)/snd_test 0 $(or $(SECS),2)
$(BUILD)/snd_test: tools/snd_test.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all report stubs test smoke spritetest motiontest sndtest setest clean
