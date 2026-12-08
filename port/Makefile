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
# SDL3 (window, pad/rumble, audio, GPU path) is optional: without it the pad shims return idle input, audio and
# the window are off and port_gpu_active() stays 0 (CPU rasteriser). One SDL only: SDL2 is not linked (P62).
SDL3_CFLAGS := $(shell pkg-config --cflags sdl3 2>/dev/null)
SDL3_LIBS   := $(shell pkg-config --libs sdl3 2>/dev/null)
ifneq ($(SDL3_LIBS),)
SHIM_CFLAGS += -DPORT_HAVE_SDL $(SDL3_CFLAGS)
GPU_CFLAGS  := -DPORT_HAVE_SDL3_GPU $(SDL3_CFLAGS)
SHIM_LIBS   := $(SDL3_LIBS)
endif

SHIM_SRCS := $(wildcard shims/*.c)
SHIM_OBJS := $(patsubst shims/%.c,$(BUILD)/shims/%.o,$(SHIM_SRCS))

all: report

$(BUILD)/shims/%.o: shims/%.c include/port_log.h include/port_host.h include/port_pad.h include/port_mc.h include/port_gfx.h include/port_asset.h include/port_snd.h include/port_motion.h include/port_hal.h
	@mkdir -p $(dir $@)
	$(CC) $(SHIM_CFLAGS) -c $< -o $@

# GPU backend + submitter: C11 (the rest of the shims are C99).
$(BUILD)/shims/host_gpu_sdl3.o $(BUILD)/shims/host_hal_batch.o: $(BUILD)/shims/%.o: shims/%.c include/port_hal.h shims/port_hal_shaders.h include/port_hal_rtz.h
	@mkdir -p $(dir $@)
	$(CC) -std=c11 -O1 -g -Iinclude -Ishims $(GPU_CFLAGS) -c $< -o $@

$(BUILD)/libport_shims.a: $(SHIM_OBJS)
	rm -f $@; ar rcs $@ $^

stubs:
	$(PY) tools/gen_stubs.py

# Game TUs: compiled by the report script (some TUs fail on a host compiler; those are reported, not fatal).
report: $(BUILD)/libport_shims.a
	$(PY) tools/port_report.py --cc "$(CC)" --cflags "$(CFLAGS)" --build $(BUILD) --src $(SRC)

# Host unit tests for the real shims (flib math in test_host_math; AFS reads, memory-card round-trip, pad, fileio).
# PORT_REAL_DISC=../disc/PS2 also checks an entry of the real AFS01.AFS.
test: $(BUILD)/test_pad_sdl $(BUILD)/test_host_io $(BUILD)/test_host_math $(BUILD)/test_host_pad $(BUILD)/test_host_gfx $(BUILD)/test_host_hal $(BUILD)/test_host_plugin $(BUILD)/test_host_asset $(BUILD)/test_host_ss $(BUILD)/test_host_motion $(BUILD)/test_host_clay $(BUILD)/test_host_snd $(BUILD)/test_host_parse $(BUILD)/test_host_iso $(BUILD)/test_hal_rtz $(BUILD)/test_pad_script $(BUILD)/test_texpack
	./$(BUILD)/test_host_io
	./$(BUILD)/test_host_math
	./$(BUILD)/test_host_pad
	./$(BUILD)/test_pad_sdl
	./$(BUILD)/test_host_gfx
	./$(BUILD)/test_host_hal
	./$(BUILD)/test_host_plugin
	./$(BUILD)/test_host_ss
	./$(BUILD)/test_host_motion
	./$(BUILD)/test_host_clay
	./$(BUILD)/test_host_snd
	./$(BUILD)/test_host_parse
	./$(BUILD)/test_host_iso
	./$(BUILD)/test_hal_rtz
	./$(BUILD)/test_pad_script
	$(PY) tools/test_texpack.py $(BUILD)/test_texpack
	$(PY) tools/test_rule_hooks.py
	$(PY) tools/test_guest_image.py
	$(PY) tools/test_release_check.py
	$(PY) tools/test_report_replay.py
	$(MAKE) wasmtest
	$(PY) tools/gen_asset_fixtures.py $(BUILD)/fixtures
	./$(BUILD)/test_host_asset $(BUILD)/fixtures

# P188: the rule-module interpreter (shims/host_wasm.c) against the C compiler on tests/wasm_fixture.c.
WASM_FIXTURE_EXPORTS := arith i64 float switch recurse stack data host indirect reenter select div peek
wasmtest: $(BUILD)/test_host_wasm
	$(PY) tools/rules_module.py build -o $(BUILD)/wasm_fixture.wasm --plain $(addprefix --export fx_,$(WASM_FIXTURE_EXPORTS)) tests/wasm_fixture.c -- -fwrapv
	./$(BUILD)/test_host_wasm $(BUILD)/wasm_fixture.wasm

$(BUILD)/test_host_wasm: tests/test_host_wasm.c tests/wasm_fixture.c shims/host_wasm.c include/port_wasm.h
	@mkdir -p $(dir $@)
	$(CC) -std=c99 -O2 -fwrapv -Wall -Iinclude -Itests tests/test_host_wasm.c shims/host_wasm.c -lm -o $@

$(BUILD)/test_host_plugin: tests/test_host_plugin.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# P104: round-toward-zero emulation for STQ sprites (port_hal_rtz.h) against the hardware mode.
$(BUILD)/test_hal_rtz: tests/test_hal_rtz.c include/port_hal_rtz.h
	@mkdir -p $(dir $@)
	$(CC) -std=c11 -O2 -frounding-math -ffp-contract=off -Iinclude $< -lm -o $@

$(BUILD)/test_host_hal: tests/test_host_hal.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_io: tests/test_host_io.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_iso: tests/test_host_iso.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/test_host_snd: tests/test_host_snd.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Malformed AFS/PTX/pack input and memory-card ".." paths (TD-027).
parsetest: $(BUILD)/test_host_parse
	./$(BUILD)/test_host_parse

$(BUILD)/test_host_parse: tests/test_host_parse.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# P198: texture pack loader and PNG reader on generated packs (tools/test_texpack.py), with sanitizers
$(BUILD)/test_texpack: tests/test_texpack.c tools/wasm_host_texpack.c tools/wasm_host_texpack.h include/port_json.h shims/host_disc_check.c shims/host_iso.c
	@mkdir -p $(dir $@)
	$(CC) -std=gnu11 -O1 -g -Wall -Wextra -fsanitize=address,undefined -fno-sanitize-recover=all -pthread -Iinclude -Itools tests/test_texpack.c tools/wasm_host_texpack.c shims/host_disc_check.c shims/host_iso.c -o $@

# P100: bindings, port assignment and hot-plug with SDL virtual gamepads
$(BUILD)/test_pad_sdl: tests/test_pad_sdl.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# P209: pad script writer and parser round trip
$(BUILD)/test_pad_script: tests/test_pad_script.c $(BUILD)/libport_shims.a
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

# Clay/VU1 tests: the test includes shims/host_clay.c (VU1 functions are static), so it does not take host_clay.o.
$(BUILD)/test_host_clay: tests/test_host_clay.c shims/host_clay.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

claytest: $(BUILD)/test_host_clay
	./$(BUILD)/test_host_clay

$(BUILD)/test_host_math: tests/test_host_math.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Hierarchy real-data check (needs disc/PS2): poses every AHI in AFS02 stage/effect entries, compares with motion_ref.py.
motiontest: $(BUILD)/motion_test
	cd .. && $(PY) port/tools/motion_ref.py $(ENTRIES)

$(BUILD)/motion_test: tools/motion_test.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Pad smoke (needs SDL3 + a display): `make smoke`, then press keys / pad buttons; Esc quits.
smoke: $(BUILD)/pad_smoke
	./$(BUILD)/pad_smoke

$(BUILD)/pad_smoke: tools/pad_smoke.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Sprite-set smoke (needs SDL3 + a display, and `tools/ss.py dump 433 assets/ss/433` first): cycles 8 frames.
# SS=path FIRST=n COUNT=n override; PORT_HEADLESS=1 + extra args to dump a PPM.
SS    ?= ../assets/ss/433/433.ss
FIRST ?= 0
COUNT ?= 8
spritetest: $(BUILD)/sprite_test
	./$(BUILD)/sprite_test $(SS) $(FIRST) $(COUNT)

$(BUILD)/sprite_test: tools/sprite_test.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# GPU front end (P60): the sprite set drawn by the CPU rasteriser and by the SDL3 GPU path (PORT_GPU=1, headless
# readback) must be byte-identical. Needs SDL3 and the same SS dump as spritetest.
GPU_FRAMES ?= 0 90 300 585
gputest: $(BUILD)/sprite_test
	@mkdir -p $(BUILD)/gputest; set -e; for f in $(GPU_FRAMES); do \
	  PORT_HEADLESS=1 ./$(BUILD)/sprite_test $(SS) $$f 1 1 1 $(BUILD)/gputest/cpu_$$f.ppm > /dev/null; \
	  PORT_HEADLESS=1 PORT_GPU=1 ./$(BUILD)/sprite_test $(SS) $$f 1 1 1 $(BUILD)/gputest/gpu_$$f.ppm > $(BUILD)/gputest/gpu.log 2>&1; \
	  grep -q '^\[gpu\] sdl3-gpu' $(BUILD)/gputest/gpu.log || { echo "gputest: GPU path did not start (CPU fallback)"; exit 1; }; \
	  cmp -s $(BUILD)/gputest/cpu_$$f.ppm $(BUILD)/gputest/gpu_$$f.ppm || { echo "gputest: frame $$f differs"; exit 1; }; \
	done; echo "gputest: OK ($(words $(GPU_FRAMES)) sprite frames identical)"

# Requires a working SDL3 GPU backend; no disc-derived assets.
$(BUILD)/test_host_gpu_mixed: tests/test_host_gpu_mixed.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@
gpumixedtest: $(BUILD)/test_host_gpu_mixed
	PORT_HEADLESS=1 ./$(BUILD)/test_host_gpu_mixed

# Audio: `make sndtest` plays AFS00 BGM 0 (SND=n SECS=s); PORT_HEADLESS=1 checks a rendered second instead.
sndtest: $(BUILD)/snd_test
	PORT_DISC_DIR=$${PORT_DISC_DIR:-../disc/PS2} ./$(BUILD)/snd_test $(or $(SND),0) $(or $(SECS),5)
setest: $(BUILD)/snd_test
	SE=$(or $(SE),0x10:0) PORT_DISC_DIR=$${PORT_DISC_DIR:-../disc/PS2} ./$(BUILD)/snd_test 0 $(or $(SECS),2)

$(BUILD)/snd_test: tools/snd_test.c $(BUILD)/libport_shims.a
	$(CC) $(SHIM_CFLAGS) $< $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# Renderer HAL replay (P23): `make halreplay` builds build/hal_replay with every GPU backend found:
# SDL3 GPU (pkg-config sdl3), OpenGL 4.1 (SDL3 context) and bgfx (BGFX_DIR, default ../tools/bin/bgfx, built with
# its own GENie makefile; shaders need its shaderc). Replay a capture: build/hal_replay cap.bin --backend sdl3 --png out.png
# (captures were recorded by the recomp GS backend before P202 removed it; none are made now). Linux: tools/hal_linux.sh.
BGFX_DIR ?= ../tools/bin/bgfx
HAL_SRCS    := tools/hal_replay.c shims/host_hal_batch.c shims/host_gpu_sdl3.c shims/host_fit.c shims/host_gpu_gl.c
HAL_DEFS    := -DPORT_HAVE_SDL3_GPU -DPORT_HAVE_GL
HAL_FW      := -framework OpenGL
BGFX_LIB    := $(BGFX_DIR)/bgfx/.build/osx-arm64/bin
BGFX_SHC    := $(BGFX_LIB)/shadercRelease
HAL_OBJS    := $(patsubst %.c,$(BUILD)/hal/%.o,$(HAL_SRCS))
ifneq ($(wildcard $(BGFX_LIB)/libbgfxRelease.a),)
HAL_DEFS    += -DPORT_HAVE_BGFX
HAL_OBJS    += $(BUILD)/hal/shims/host_gpu_bgfx.o
HAL_FW      += $(BGFX_LIB)/libbgfxRelease.a $(BGFX_LIB)/libbimgRelease.a $(BGFX_LIB)/libbxRelease.a -framework Metal \
               -framework QuartzCore -framework Cocoa -framework IOKit -framework CoreMedia -framework VideoToolbox -framework CoreVideo
endif
halreplay: $(BUILD)/hal_replay
$(BUILD)/hal/%.o: %.c include/port_hal.h include/port_gscap.h shims/port_hal_shaders.h include/port_hal_rtz.h include/port_gscap_hal.h
	@mkdir -p $(dir $@)
	$(CC) -std=c11 -O2 -Wall $(HAL_DEFS) $(SDL3_CFLAGS) -Iinclude -Ishims -c $< -o $@
$(BUILD)/hal_bgfx/%_hal_metal.bin: shims/hal_bgfx/%_hal.sc shims/hal_bgfx/varying.def.sc
	@mkdir -p $(dir $@)
	$(BGFX_SHC) -f $< -o $@ --type $(if $(filter vs,$*),vertex,fragment) --platform osx -p metal -i $(BGFX_DIR)/bgfx/src \
	  --varyingdef shims/hal_bgfx/varying.def.sc --bin2c $*_hal_metal
$(BUILD)/hal/shims/host_gpu_bgfx.o: shims/host_gpu_bgfx.cpp include/port_hal.h $(BUILD)/hal_bgfx/vs_hal_metal.bin $(BUILD)/hal_bgfx/fs_hal_metal.bin
	@mkdir -p $(dir $@)
	$(CXX) -std=c++20 -O2 $(HAL_DEFS) -DBX_CONFIG_DEBUG=0 -Iinclude -I$(BUILD)/hal_bgfx -I$(BGFX_DIR)/bgfx/include \
	  -I$(BGFX_DIR)/bx/include -I$(BGFX_DIR)/bx/include/compat/osx -c $< -o $@
$(BUILD)/hal_replay: $(HAL_OBJS)
	$(CXX) $^ -o $@ $(SDL3_LIBS) $(HAL_FW)

# Removes the port's own outputs except tools/build_game.py's game ($(BUILD)/game, P204);
# `make clean-all` removes everything under $(BUILD).
clean:
	find $(BUILD) -mindepth 1 -maxdepth 1 -not -path '$(BUILD)/game' -exec rm -rf {} +
clean-all:
	rm -rf $(BUILD)

.SECONDARY:
.PHONY: nativeall all report stubs savetest stageunlocktest videotest playertest padrecordtest app launchertest test parsetest claytest smoke spritetest motiontest sndtest setest clean

# Native game slice (64-bit host, real data): src/dm.c damage/reaction/guard path and pl_266FC0's dm_rate_set
# on the ELF's atck_level_tbl, dm_bound_tbl and dm_vector_tbl.
# Shadow plw.h/m2c.h (tools/host_headers.py) drop the PS2 offset checks and map M2C_FIELD offsets
# on PLW * to host offsets; tools/hole_stubs.py stubs every INCLUDE_ASM hole the slice links against.
NATIVE_INC    := $(BUILD)/hostinc
NATIVE_CFLAGS := -std=gnu89 -w -Wno-error=int-conversion -Wno-return-mismatch -fno-builtin -fcommon -fwrapv -O1 -g -I$(NATIVE_INC) -I../include -Iinclude -include include/host_compat.h
SLICE_DM_OBJS := $(BUILD)/native/dm.o $(BUILD)/native/pl_266FC0.o $(BUILD)/native/pl_2BD270.o $(BUILD)/native/slice_dm.o $(BUILD)/native/plw_offmap.o \
                 $(BUILD)/native/game/dm_holes.o $(BUILD)/native/game/nando_holes.o $(BUILD)/native/game/fx_holes.o $(BUILD)/native/game/frame_state.o $(BUILD)/native/scheduler_contract.o $(BUILD)/native/scheduler_matched.o \
                 $(BUILD)/native/scheduler_serifu.o $(BUILD)/native/serifu_real.o \
                 $(BUILD)/native/set_29A050.o $(BUILD)/native/game/plt_holes.o $(BUILD)/native/plt_test.o

$(NATIVE_INC)/plw_offmap.c: tools/host_headers.py ../include/plw.h ../include/m2c.h
	$(PY) tools/host_headers.py ../include $(NATIVE_INC)

# tools/live_args.py: 0-arg calls that relied on the live $$a0 (pl_to_sit(), sleep_param_set()) get the
# caller's first parameter; the copy keeps #line so diagnostics point at ../src.
$(BUILD)/native/src/%.c: ../src/%.c tools/live_args.py
	$(PY) tools/live_args.py ../src $< $@

# plt_chg_check reaches PLW+0x1D8 through a raw `struct { s8 p[0x1D8]; s8 v; } *` cast (PS2 layout);
# the host PLW is larger, so the native copy reads it through M2C_FIELD's host offset map instead.
$(BUILD)/native/src/set_29A050.c: ../src/set_29A050.c tools/live_args.py Makefile
	$(PY) tools/live_args.py ../src $< $@
	sed -i.bak 's/fa->v/M2C_FIELD(wk, s8 *, 0x1D8)/g' $@ && rm -f $@.bak
	grep -q 'M2C_FIELD(wk, s8 \*, 0x1D8)' $@

# dm.c na_check is matched C calling asm hole pl_na_check; slice_dm tests supply their own na_check double.
# grd_enable_ck is static in src/dm.c; slice_dm.c calls it from outside.
$(BUILD)/native/src/dm.c: ../src/dm.c tools/live_args.py Makefile
	$(PY) tools/live_args.py ../src $< $@
	sed -E -i.bak 's/[[:<:]]na_check[[:>:]]/dm_na_check/g' $@ && rm -f $@.bak
	grep -q 'dm_na_check' $@
	sed -i.bak 's/dm_na_check()/na_check()/g' $@ && rm -f $@.bak
	sed -E -i.bak 's/^static (s32 grd_enable_ck\()/\1/' $@ && rm -f $@.bak
	grep -q '^s32 grd_enable_ck(PLW \*wk' $@

# CpSnd_pl_vo_Req (0x2BD3F0) is matched C in pl_2BD270.c since 309ea772; slice_dm's recording double keeps the name.
# The pl_*_sd(s32 arg0) wrappers pass a work (CpSnd_cm_vo_Req's PLW *arg0): s32 would cut a 64-bit host pointer.
$(BUILD)/native/src/pl_2BD270.c: ../src/pl_2BD270.c tools/live_args.py Makefile
	$(PY) tools/live_args.py ../src $< $@
	sed -i.bak 's/^void CpSnd_pl_vo_Req(wk, arg1)/void src_CpSnd_pl_vo_Req(wk, arg1)/' $@ && rm -f $@.bak
	grep -q '^void src_CpSnd_pl_vo_Req(wk, arg1)' $@
	sed -E -i.bak 's/^(void pl_[a-z0-9_]+_sd)\(s32 arg0\)/\1(PLW *arg0)/' $@ && rm -f $@.bak
	grep -q '^void pl_kick0_sd(PLW \*arg0)' $@

$(BUILD)/native/%.o: $(BUILD)/native/src/%.c $(NATIVE_INC)/plw_offmap.c
	@mkdir -p $(dir $@)
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

# Native compile of every TU (no link): `make nativeall` lists the TUs that still fail on the host.
nativeall: $(NATIVE_INC)/plw_offmap.c
	$(PY) tools/live_args.py ../src --all $(BUILD)/native/all
	$(PY) tools/wasm_fix.py --host $(BUILD)/native/all $(if $(filter Darwin,$(shell uname -s)),_)
	@fail=0; n=0; \
	for f in $$(git -C .. ls-files 'src/*.c' | sed 's|^|../|'); do b=$$(basename $$f .c); n=$$((n+1)); \
	  $(CC) $(NATIVE_CFLAGS) -c $(BUILD)/native/all/$$b.c -o $(BUILD)/native/all/$$b.o 2>$(BUILD)/native/all/$$b.err \
	  || { fail=$$((fail+1)); echo "FAIL $$b"; }; done; echo "nativeall: $$((n-fail))/$$n TUs compile"; test $$fail -eq 0

$(BUILD)/native/slice_dm.o: tests/slice_dm.c $(NATIVE_INC)/plw_offmap.c
	@mkdir -p $(dir $@)
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

# port/game/: host bodies for asm holes on the slice path (weak; matched game C wins).
$(BUILD)/native/game/%.o: game/%.c $(NATIVE_INC)/plw_offmap.c
	@mkdir -p $(dir $@)
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/native/plw_offmap.o: $(NATIVE_INC)/plw_offmap.c
	@mkdir -p $(dir $@)
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/native/slice_dm_holes.c: $(SLICE_DM_OBJS) tools/hole_stubs.py
	$(PY) tools/hole_stubs.py ../config/symbol_addrs.txt $@ $(SLICE_DM_OBJS) -L $(BUILD)/libport_shims.a

$(BUILD)/slice_dm: $(SLICE_DM_OBJS) $(BUILD)/native/slice_dm_holes.c $(BUILD)/libport_shims.a
	$(CC) -w -c $(BUILD)/native/slice_dm_holes.c -o $(BUILD)/native/slice_dm_holes.o
	$(CC) $(SLICE_DM_OBJS) $(BUILD)/native/slice_dm_holes.o $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

slicetest: $(BUILD)/slice_dm
	./$(BUILD)/slice_dm $${PORT_ELF:-../disc/SLUS_202.46}

# P64 title-entry probe: matched demo state machine with explicit external boundaries.
$(BUILD)/native/title_matched.c: ../src/demo.c tools/fn_source.py Makefile
	@mkdir -p $(dir $@)
	$(PY) tools/fn_source.py $@ '#include "m2c.h"\nextern u16 Psw[];\nextern void (*main_demo_jmp__38[])();\nextern void (*demo_wait_jmp__145[])();\nextern s32 CS_ResetStop;\nM2C_UNK TitleLogoDispInit(), sdAllSeOffN(), sdOpenVoiceLoadN(), TitleLogoCamMove(), CreditSd(M2C_UNK);\ns32 CS_SoftResetCheck(M2C_UNK), copyright_disp(void);\nvoid demo_insert_disp(void), demo_credit_disp(void), patch_version_disp(void), draw_AdDemo(void);\n' ../src/demo.c:MainDemo ../src/demo.c:demo_wait ../src/demo.c:demo_wait00 ../src/demo.c:demo_wait01 ../src/demo.c:demo_wait02

$(BUILD)/native/title_matched.o: $(BUILD)/native/title_matched.c $(NATIVE_INC)/plw_offmap.c
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/native/title_draw_matched.c: ../src/draw_1788B0.c tools/fn_source.py Makefile
	@mkdir -p $(dir $@)
	$(PY) tools/fn_source.py $@ '#include "m2c.h"\nvoid draw_ambience_set(float), draw_bilinear_set(int);\ns32 cpSetTrnslMode(int, int);\nvoid camera_set_on_ad_demo_grid(int), camera_set_on_demo_grid(int), camera_set_on_cockpit_grid(void), draw_work_model(int);\n' ../src/draw_1788B0.c:draw_initialize ../src/draw_1788B0.c:draw_AdDemo ../src/draw_1788B0.c:draw_dm23

$(BUILD)/native/title_draw_matched.o: $(BUILD)/native/title_draw_matched.c $(NATIVE_INC)/plw_offmap.c
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/native/title_menu_matched.c: ../src/cs_151DB0.c ../src/replay.c ../src/net_1A1A30.c tools/fn_source.py Makefile
	@mkdir -p $(dir $@)
	$(PY) tools/fn_source.py $@ '#include "m2c.h"\ntypedef struct { f32 a,b,c,d; } V4f;\ntypedef struct { f32 x,y,z; } V3f;\ntypedef struct { s8 state,model,kind; u8 id; s8 pos; } MenuModel;\nextern CS_OPTION_WORK CS_Option_Work;\nextern s8 result_flag, cursor, mode_nml_tbl[], mode_sec_tbl[], modemax, *modetbl, CS_PadInfo[], enable_mode_tbl[];\nextern s8 *mode_udlr_tbl[];\nextern s16 lever;\nextern u16 Psw[];\nextern V4f op_argb_tbl[];\nextern V3f op_p3_tbl[], cs_menu_001_pos[], cs_menu_pos[];\nextern MenuModel menu_model_set00_tbl[3];\nextern u8 model_work[];\nextern void (*cs_menu_move_jp__432[])(), (*cs_main_menu_jmp__66[])();\nvoid cs_main_menu00(void), cs_main_menu01(void), cs_main_menu02(void), cs_main_menu03(void), draw_dm23(void);\nstatic void cs_menu_move(void *);\nvoid *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);\nvoid menu_model_set00(void), mode_cover_set(void), sel_item00_set(void), Replay_stop(void), CS_ConfigSet(void);\ns8 mode_enable_sub(s8, s8);\n' ../src/cs_151DB0.c:MainMenu ../src/cs_151DB0.c:cs_main_menu00 ../src/cs_151DB0.c:cs_main_menu01 ../src/cs_151DB0.c:cs_main_menu02 ../src/cs_151DB0.c:mode_enable_sub ../src/cs_151DB0.c:mode_cover_set ../src/cs_151DB0.c:cs_menu_move ../src/cs_151DB0.c:menu_model_set00 ../src/replay.c:Replay_stop ../src/net_1A1A30.c:CS_ConfigSet

$(BUILD)/native/title_menu_matched.o: $(BUILD)/native/title_menu_matched.c $(NATIVE_INC)/plw_offmap.c
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/native/title_menu_select_matched.c: ../src/cs_151DB0.c tools/fn_source.py Makefile
	@mkdir -p $(dir $@)
	$(PY) tools/fn_source.py $@ '#include "m2c.h"\ntypedef struct { f32 a,b,c,d; } V4f;\ntypedef struct { f32 x,y,z; } V3f;\nextern s8 cursor, modemax, *modetbl, CS_PadInfo[], enable_mode_tbl[], menu_up_tbl[], menu_down_tbl[], menu_left_tbl[], menu_right_tbl[], set01_arc_id[];\nextern u16 Psw[];\nextern V3f op_p3_tbl[], cs_submenu_pos2[], cs_submenu_pos3[];\nextern V4f op_argb_tbl[];\nextern u8 model_work[];\nextern char **menu_mes_tbl[];\nstatic s8 mode_pad_enable_sub(void), cs_menu_in_check(void);\nextern void (*cs_menu_move_jp__432[])();\nstatic void cs_menu_move(void *);\nvoid *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);\nvoid menu_model_set01(s32);\nvoid dc00_mes_disp(void);\nvoid nfSetColor(s32), nfDisp(char *, f32, f32, f32);\nvoid yes_no_disp_yu(s8, s32);\n' ../src/cs_151DB0.c:cs_main_menu03 ../src/cs_151DB0.c:mode_pad_enable_sub ../src/cs_151DB0.c:cs_menu_in_check ../src/cs_151DB0.c:joy_ok_ck_sub ../src/cs_151DB0.c:joy_ok_ck_each ../src/cs_151DB0.c:joy_cancel_ck_each ../src/cs_151DB0.c:joy_cancel_ck ../src/cs_151DB0.c:cs_menu_move ../src/cs_151DB0.c:menu_model_set01 ../src/cs_151DB0.c:dc00_mes_disp

$(BUILD)/native/title_menu_select_matched.o: $(BUILD)/native/title_menu_select_matched.c $(NATIVE_INC)/plw_offmap.c
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/title_slice: $(BUILD)/native/title_matched.o $(BUILD)/native/title_draw_matched.o $(BUILD)/native/title_menu_matched.o $(BUILD)/native/title_menu_select_matched.o tools/title_slice.c $(NATIVE_INC)/plw_offmap.c $(BUILD)/libport_shims.a
	$(CC) $(NATIVE_CFLAGS) tools/title_slice.c $(BUILD)/native/title_matched.o $(BUILD)/native/title_draw_matched.o $(BUILD)/native/title_menu_matched.o $(BUILD)/native/title_menu_select_matched.o $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

$(BUILD)/title_audio_slice: $(BUILD)/native/title_matched.o $(BUILD)/native/title_draw_matched.o $(BUILD)/native/title_menu_matched.o $(BUILD)/native/title_menu_select_matched.o tools/title_slice.c $(NATIVE_INC)/plw_offmap.c $(BUILD)/libport_shims.a
	$(CC) $(NATIVE_CFLAGS) -DPORT_TITLE_AUDIO tools/title_slice.c $(BUILD)/native/title_matched.o $(BUILD)/native/title_draw_matched.o $(BUILD)/native/title_menu_matched.o $(BUILD)/native/title_menu_select_matched.o $(BUILD)/libport_shims.a $(SHIM_LIBS) -lm -o $@

# P67 offline capture: raw 48 kHz stereo signed-16 PCM, ignored under scratch.
titleaudiotest: $(BUILD)/title_audio_slice
	@mkdir -p ../try/scratch/p67
	PORT_DISC_DIR=$${PORT_DISC_DIR:-../disc/PS2} PORT_HEADLESS=1 PORT_TITLE_OPTION_RAM=$${PORT_TITLE_OPTION_RAM:-../try/scratch/p71/pre_title_701.ram} PORT_TITLE_PCM_OUT=../try/scratch/p67/title_menu.pcm PORT_TITLE_START_PROBE=1 PORT_TITLE_MENU_ENTRY_PROBE=1 PORT_TITLE_MENU_INIT_PROBE=1 PORT_TITLE_MENU_SELECT_PROBE=1 ./$(BUILD)/title_audio_slice "$${PORT_TITLE_ENTRY:-../try/scratch/p70/title_a.txt}"

titletest: $(BUILD)/title_slice
	./$(BUILD)/title_slice

titlefixturetest: $(BUILD)/title_slice
	./$(BUILD)/title_slice "$${PORT_TITLE_ENTRY:?set PORT_TITLE_ENTRY to the ignored P70 capture path}"

# P66: one Start edge at title frame 48 through the host pad decoder into the MainMenu (mode 3) handoff.
titlestarttest: $(BUILD)/title_slice
	PORT_TITLE_START_PROBE=1 ./$(BUILD)/title_slice $${PORT_TITLE_ENTRY}

titlemenuentrytest: $(BUILD)/title_slice
	PORT_TITLE_START_PROBE=1 PORT_TITLE_MENU_ENTRY_PROBE=1 ./$(BUILD)/title_slice $${PORT_TITLE_ENTRY}

titlemenuselecttest: $(BUILD)/title_slice
	PORT_TITLE_START_PROBE=1 PORT_TITLE_MENU_ENTRY_PROBE=1 PORT_TITLE_MENU_INIT_PROBE=1 PORT_TITLE_MENU_SELECT_PROBE=1 ./$(BUILD)/title_slice $${PORT_TITLE_ENTRY}

# P65 native cold boot: matched boot-path TUs (tools/boot_tus.txt) + shims + ELF-initialised data + holes.
# `make boottest` runs it (PORT_BOOT_STRICT=1 stops at the first hole); a P70 capture as PORT_TITLE_ENTRY
# compares Sys/Psw at the title entry. Needs `make nativeall` objects for those TUs.
BOOT_ELF ?= ../disc/SLUS_202.46
bootslice: $(BUILD)/libport_shims.a $(NATIVE_INC)/plw_offmap.c
	tools/boot_link.sh $(BOOT_ELF) $(BUILD)/boot

boottest: bootslice
	PORT_HEADLESS=1 ./$(BUILD)/boot/boot_slice $(PORT_TITLE_ENTRY)

# P130: the same slice as wasm32 (needs Emscripten + node), the ILP32 route of docs/native-port.md. No SDL:
# headless shims. Runs until the title entry (demo_wait00) or PORT_BOOT_FRAMES frames.
WASM_BOOT ?= ../try/scratch/p130/wasm
bootslice-wasm:
	tools/wasm_boot.sh "$(WASM_BOOT)"

# The pad script and the empty memory cards are the ones of the P70 title-entry capture;
# PORT_TITLE_ENTRY=<capture> compares Sys/Psw. BOOT_CARDS=tests/cards starts from the saves in tests/cards/mc0 and mc1. Exit status is the slice's: 0 = title entry reached.
BOOT_PAD ?= 150:4000:4,700:0008:6
BOOT_CARDS ?=
# $(call boot_run,DIR,COMMAND): the slice in DIR with fresh memory cards (empty, or copies of $(BOOT_CARDS)/mc0,1) and
# no shots, dumps or trace of an earlier run (TD-114)
boot_run = rm -rf $(1)/save && mkdir -p $(1)/save/mc0 $(1)/save/mc1 && \
	rm -f $(1)/shot_*.ppm $(1)/ram_[0-9]*.ram $(1)/trace.csv && \
	$(if $(BOOT_CARDS),cp -R $(BOOT_CARDS)/mc0/. $(1)/save/mc0/ && cp -R $(BOOT_CARDS)/mc1/. $(1)/save/mc1/ &&) \
	$(if $(PORT_TITLE_ENTRY),cp "$(PORT_TITLE_ENTRY)" $(1)/capture.txt &&) \
	{ ( cd $(1) && PORT_HEADLESS=1 PORT_SAVE_DIR=save PORT_DISC_DIR="$(CURDIR)/../disc/PS2" PORT_BOOT_PAD=$(BOOT_PAD) \
	  PORT_BOOT_DUMP=dump.txt $(2) $(if $(PORT_TITLE_ENTRY),capture.txt) > run.log 2>&1 ); rc=$$?; \
	  grep -a '^\[boot\] stopped\|title entry\|guest P70\|^\[boot\]   \|^\[boot\] timing\|^\[host\]' $(1)/run.log; test $$rc = 0; }

boottest-wasm: bootslice-wasm
	$(PY) tools/test_wasm_boot.py
	$(PY) tools/test_parity.py
	$(PY) tools/test_rule_hooks.py
	$(PY) tools/test_guest_image.py
	$(PY) tools/test_ee_float.py
	$(call boot_run,$(WASM_BOOT),node boot_slice.js)

# P158/P200: the slice against the frozen title baseline (tools/parity_baseline.py; try/parity_baseline/title: the
# recomp's trace.csv, ram_<flip>.ram, frame_<flip>.png and sound.log of the same pad script, recorded before P202;
# docs/native-port.md "Parity baselines").
# PARITY_STRICT=1 fails on a difference the allow list (tools/parity_allow.txt) does not accept.
PARITY_FLIPS ?= 60,156,300,457,458,600,700,701
comma := ,
# shots of each flip and of 3 flips before it, which a recomp baseline PNG shows (tools/parity_check.sh, P154)
parity_shots = $(shell for f in $(subst $(comma), ,$(1)); do printf '%d,%d,' $$((f - 3)) $$f; done | sed 's/,$$//')
PARITY_BASE ?= $(CURDIR)/../try/parity_baseline
parity_env = PARITY_BASE="$(PARITY_BASE)"
paritytest: bootslice-wasm
	$(PY) tools/test_parity.py
	$(PY) tools/test_parity_baseline.py
	$(call boot_run,$(WASM_BOOT),PORT_BOOT_STATE_HASH=trace.csv PORT_BOOT_ADAPTERS=adapters_used.txt PORT_BOOT_RAMDUMP=ram PORT_BOOT_RAMDUMP_FRAMES=$(PARITY_FLIPS) PORT_BOOT_SHOTS=$(call parity_shots,$(PARITY_FLIPS)) PORT_SOUND_LOG=1 node boot_slice.js)
	$(PY) tools/parity.py adapters $(WASM_BOOT)/adapters_used.txt $(WASM_BOOT)/adapters.txt --objs $(WASM_BOOT) \
	  --objdump "$$(em-config LLVM_ROOT)/llvm-objdump"
	$(parity_env) tools/parity_check.sh title $(WASM_BOOT) $(WASM_BOOT)/boot_slice.wasm ../build/SLUS_202.46.map

# P200: the P68 fight script (tests/pads/p68_fight.pad from the cards in tests/cards/mc0,1, 2,600 flips) on the native
# executable against try/parity_baseline/p68: trace, RAM dumps, frames, sound requests and capture.
P68_FLIPS ?= 600,793,794,1554,1800,2200,2598
P68_OUT ?= ../try/scratch/p200/p68
parityfight: BOOT_CARDS = tests/cards
parityfight: BOOT_PAD = $(shell cat tests/pads/p68_fight.pad)
parityfight: bootslice-native
	mkdir -p $(P68_OUT)
	-$(call boot_run,$(P68_OUT),PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=2600 PORT_BOOT_STATE_HASH=trace.csv PORT_BOOT_RAMDUMP=ram PORT_BOOT_RAMDUMP_FRAMES=$(P68_FLIPS) PORT_BOOT_SHOTS=$(call parity_shots,$(P68_FLIPS)) PORT_SOUND_LOG=1 PORT_SND_PCM_OUT=sound.pcm "$(CURDIR)/$(NATIVE_BOOT)/boot_slice")
	grep -q 'stopped at frame 2600 (frame limit); 0 holes' $(P68_OUT)/run.log   # the run's exit is 0 only at the title entry
	$(parity_env) tools/parity_check.sh p68 $(P68_OUT) $(WASM_BOOT)/boot_slice.wasm ../build/SLUS_202.46.map

# P191: desktop saves on the native slice: autosave on leaving Options, reload, RESET SAVE DATA, reload
# (tools/save_roundtrip.sh; needs the disc image and a built $(NATIVE_BOOT)/boot_slice).
savetest:
	BIN="$(CURDIR)/$(NATIVE_BOOT)/boot_slice" tools/save_roundtrip.sh

# P199: the Options VIDEO settings, live, saved and at the next start (tools/video_roundtrip.sh; same needs).
videotest:
	BIN="$(CURDIR)/$(NATIVE_BOOT)/boot_slice" tools/video_roundtrip.sh

# P209: PORT_PAD_RECORD: the P68 script recorded through the live input path replays to the same state trace
# (tools/pad_record_test.sh; WINDOWED=1 records in a window). Needs the disc folder and a built $(NATIVE_BOOT)/boot_slice.
padrecordtest:
	BIN="$(CURDIR)/$(NATIVE_BOOT)/boot_slice" tools/pad_record_test.sh

# P224: stages 8 and 9 earned by two arcade runs of pad input from an empty save, then offered by the next boot
# (tools/arcade_bot.py check; about 90,000 flips, so PORT_GPU=1 where there is a GPU; needs a built $(NATIVE_BOOT)/boot_slice)
UNLOCK_OUT ?= ../try/scratch/P224/check
stageunlocktest:
	$(PY) tools/arcade_bot.py check --bin $(NATIVE_BOOT)/boot_slice --out $(UNLOCK_OUT)

# P160: the native player's settings (game.ini, --disc, --save) and its trap and freeze reports, headless; P208: the
# reports replay to the same failure (tools/report_replay.py)
playertest:
	BIN="$(CURDIR)/$(NATIVE_BOOT)/boot_slice" tools/player_test.sh

# P105: build/app/CvS2.app, the launcher (port/launcher: disc, mods, play) with the native game from
# bootslice-native inside it (run that first; it is not rebuilt here). Contains code derived from your disc: never
# publish or commit it. launchertest: the launcher's file operations (cargo test, generated fixtures; the P206 disc check also accepts
# the real disc when it is at the repo root).
app:
	if [ "$$(uname -s)" = Darwin ]; then tools/make_app.sh; else tools/make_package.sh; fi
launchertest:
	iso="$(CURDIR)/../Capcom vs SNK 2 PS2.iso"; if [ -f "$$iso" ]; then export PORT_REAL_ISO="$$iso"; fi; \
	  cd launcher && cargo test --offline -q

# P151: the same module translated to C ahead of time and built for this host (tools/wasm_native.sh;
# WASM_TRANSLATOR=wasm2c from wabt, or w2c2). Passes when the dumped state equals the node run's.
WASM_TRANSLATOR ?= wasm2c
NATIVE_BOOT ?= ../try/scratch/p151/$(WASM_TRANSLATOR)
bootslice-native: bootslice-wasm
	tools/wasm_native.sh "$(WASM_BOOT)/boot_slice.wasm" "$(NATIVE_BOOT)" $(WASM_TRANSLATOR)

# P156: tests/fpu_cases.txt (PCSX2 values) against the wasm32 build's float code, under node and natively.
FPU_CASES ?= tests/fpu_cases.txt
FPU_OUT ?= ../try/scratch/p156/fpu
fputest:
	tools/wasm_fpu_test.sh $(FPU_OUT) $(FPU_CASES) $(WASM_TRANSLATOR)

# D63: frame data on the native slice (tools/fd_harness.c, fd_harness.py): Ryu far HP and Shoryuken L/M/H from the P68
# menu prefix, on whiff, hit and block, checked against the D12 live check (docs/chardata.md). Runs in FD_OUT.
FD_OUT ?= ../try/scratch/d63/check
fdtest: bootslice-native
	$(PY) tools/test_fd_harness.py
	$(PY) tools/fd_harness.py check --bin $(NATIVE_BOOT)/boot_slice --out $(FD_OUT)

# D64: every exported move on hit and block (tools/framedata_measure.py), result in try/framedata_measured.json
fdmeasure: bootslice-native
	cd .. && $(PY) tools/framedata_measure.py --bin $(abspath $(NATIVE_BOOT))/boot_slice

# P88: every fighter's walks, jumps, normals, specials and super levels as P1 and P2 from generated input, then the
# recorded pad scripts again on the game alone with equal state traces (tools/char_sweep.py; hours; resumes in try/char_sweep)
charsweep: bootslice-native
	$(PY) tools/test_char_sweep.py
	$(PY) tools/char_sweep.py run --bin $(NATIVE_BOOT)/boot_slice --jobs 3
	$(PY) tools/char_sweep.py replay --bin $(NATIVE_BOOT)/boot_slice --jobs 3
	$(PY) tools/char_sweep.py report -v
	$(PY) tools/char_sweep.py run --vs --bin $(NATIVE_BOOT)/boot_slice --jobs 3
	$(PY) tools/char_sweep.py replay --vs --bin $(NATIVE_BOOT)/boot_slice --jobs 3
	$(PY) tools/char_sweep.py report --vs -v

boottest-native: boottest-wasm bootslice-native fputest
	$(PY) tools/test_wasm_native.py
	$(call boot_run,$(NATIVE_BOOT),"$(abspath $(NATIVE_BOOT))/boot_slice")
	cmp $(WASM_BOOT)/dump.txt $(NATIVE_BOOT)/dump.txt
	@echo 'boottest-native: dumped state equals the node run'

# P74: both paths execute the same P70 title entry twice; CPU raw frames are the
# local comparison baseline. All PNG/RGBA outputs stay under ignored scratch.
TITLE_GPU_OUT ?= ../try/scratch/p74
titlegputest: $(BUILD)/title_slice
	@mkdir -p "$(TITLE_GPU_OUT)/cpu" "$(TITLE_GPU_OUT)/gpu"
	PORT_HEADLESS=1 PORT_GPU=0 PORT_TITLE_RAW=1 PORT_TITLE_FRAMES_DIR="$(TITLE_GPU_OUT)/cpu" ./$(BUILD)/title_slice "$${PORT_TITLE_ENTRY:?set PORT_TITLE_ENTRY to the ignored P70 capture path}" > "$(TITLE_GPU_OUT)/cpu.log" 2>&1
	PORT_HEADLESS=1 PORT_GPU=1 PORT_TITLE_RAW=1 PORT_TITLE_COMPARE_DIR="$(TITLE_GPU_OUT)/cpu" PORT_TITLE_FRAMES_DIR="$(TITLE_GPU_OUT)/gpu" ./$(BUILD)/title_slice "$${PORT_TITLE_ENTRY:?set PORT_TITLE_ENTRY to the ignored P70 capture path}" > "$(TITLE_GPU_OUT)/gpu.log" 2>&1
	@grep -q '^\[gpu\] sdl3-gpu' "$(TITLE_GPU_OUT)/gpu.log" || { echo 'titlegputest: HAL GPU did not start'; exit 1; }
	@echo "titlegputest: 60 CPU and HAL frames captured and compared in $(TITLE_GPU_OUT)"

# Matched scheduler only: eleven explicit doubles live in scheduler_contract.c.
$(BUILD)/native/scheduler_matched.c: ../src/body.c tools/scheduler_source.py
	@mkdir -p $(dir $@)
	$(PY) tools/scheduler_source.py $< $@

$(BUILD)/native/scheduler_matched.o: $(BUILD)/native/scheduler_matched.c $(NATIVE_INC)/plw_offmap.c
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

# Session 61p/q/66q/70p/71p: same scheduler with SerifuMove, fog_move, plt_move, ScrollMainMove, check, oshi_move and Hitck_move real
# (check 0x1460A0 / oshi_move 0x14C8D0 from src/dm.c as serifu_check / serifu_oshi_move, dm.o keeps the names;
# their direct callees, incl. oshi_check, are test doubles)
# (Hitck_move 0x2D8580 from src/pull.c; walks Hitck_chain_top[0])
# (ScrollMainMove 0x2C0CD0 from src/scr.c; scr_main_jmp__38 0x3957D8 entries are test doubles) (plt_move links set_29A050.o) (matched src/serifu.c +
# screen_fade_ck); serifu_move_sub stays an explicit double (asm hole).
# Keep generated sources/objects (make otherwise deletes them as intermediates).
.SECONDARY: $(BUILD)/native/scheduler_serifu.c $(BUILD)/native/serifu_real.c $(BUILD)/native/scheduler_serifu.o $(BUILD)/native/serifu_real.o
$(BUILD)/native/scheduler_serifu.c: ../src/body.c tools/scheduler_source.py Makefile
	@mkdir -p $(dir $@)
	$(PY) tools/scheduler_source.py $< $@ SerifuMove,fog_move,plt_move,ScrollMainMove,check=serifu_check,oshi_move=serifu_oshi_move,Hitck_move game_move_sub_serifu_real

$(BUILD)/native/serifu_real.c: ../src/serifu.c ../src/screen.c ../src/em_190AB0.c ../src/scr.c ../src/dm.c ../src/pull.c tools/fn_source.py Makefile
	@mkdir -p $(dir $@)
	$(PY) tools/fn_source.py $@ '#define serifu_move_sub contract_serifu_move_sub\n#include "plw.h"\nextern CS_PAUSE_WORK CS_Pause_Work;\nextern s32 ScreenWork[];\nvoid contract_serifu_move_sub(s32);\nextern void (*scr_main_jmp__38[])(void *);\n#include "m2c.h"\n#define check serifu_check\n#define player_check contract_player_check\n#define pshl_pshl_check contract_pshl_pshl_check\n#define pshl_pl_check contract_pshl_pl_check\n#define dist_init contract_dist_init\n#define na_check contract_na_check\n#define CpSnd_na_vo_Req contract_CpSnd_na_vo_Req\nextern s8 auto_grd_timer[2];\nvoid player_check(void), pshl_pshl_check(void), pshl_pl_check(void), dist_init(PLW *), CpSnd_na_vo_Req(s32, s32);\ns8 na_check(void);\n#define oshi_move serifu_oshi_move\n#define oshi_check contract_oshi_check\nvoid oshi_check(PLW *, PLW *);\nextern void *Hitck_chain_top;\n' ../src/serifu.c:SerifuMove ../src/screen.c:screen_fade_ck ../src/em_190AB0.c:fog_move ../src/scr.c:@scroll_work_W ../src/scr.c:ScrollMainMove ../src/dm.c:check ../src/dm.c:oshi_move ../src/pull.c:Hitck_move

$(BUILD)/native/scheduler_serifu.o: $(BUILD)/native/scheduler_serifu.c $(NATIVE_INC)/plw_offmap.c
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/native/serifu_real.o: $(BUILD)/native/serifu_real.c $(NATIVE_INC)/plw_offmap.c
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

# Session 66p: real plt_move closure (src/set_29A050.c) with host fade_col_set/calc_col_00 bodies.
$(BUILD)/native/plt_test.o: tests/plt_test.c $(NATIVE_INC)/plw_offmap.c
	@mkdir -p $(dir $@)
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@

$(BUILD)/native/scheduler_contract.o: tests/scheduler_contract.c $(NATIVE_INC)/plw_offmap.c
	@mkdir -p $(dir $@)
	$(CC) $(NATIVE_CFLAGS) -c $< -o $@
