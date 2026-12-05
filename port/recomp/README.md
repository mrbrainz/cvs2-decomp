# port/recomp: static recompilation spike (session 68)

Tool: PS2Recomp (github.com/ran-j/PS2Recomp, commit e5636981a1c9), cloned to tools/compilers/ps2recomp/ (gitignored).
Generated C++ is disc-derived: it lives only in a scratch dir, never in git. Results: port/READINESS.md 7.5.

## Build (macOS arm64, Homebrew cmake + ninja, AppleClang; deps via CMake FetchContent)
```
cd tools/compilers/ps2recomp
cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Release -DPS2X_BUILD_RUNTIME=ON -DPS2X_BUILD_TEST=OFF -DPS2X_BUILD_STUDIO=OFF
cmake --build out -j8
```
Session 69: with RUNTIME=ON the whole tree builds on arm64 with **no patches** (112 ninja steps, 8 warnings):
out/ps2xRuntime/libps2_runtime.a, out/ps2xIOP/libps2_iop.a, out/ps2xRuntime/ps2EntryRunner (+ raylib/imgui via FetchContent).

## Run
```
out/ps2xAnalyzer/ps2_analyzer build/SLUS_202.46.elf $SCRATCH/cfg.toml   # uses ELF symbols (11,889 + sub_*)
out/ps2xRecomp/ps2_recomp $SCRATCH/cfg.toml                             # ~5 s, 14,274 .cpp files
```
Session config (session 69): generate the TOML, then recompile with it:
```
python3 tools/recomp_cfg.py $SCRATCH/cfg.toml $SCRATCH/cfg2.toml --funcs $SCRATCH/output --output $SCRATCH/out2
out/ps2xRecomp/ps2_recomp $SCRATCH/cfg2.toml    # errors 0 (was 189 functions / 13,784 error lines)
```
`--funcs` is a previous ps2_recomp output dir (its NAME_0xADDR.cpp names give the function starts). The script puts
the 353 functions >= 0x36B080 in `skip` and adds to `stubs` (365 -> 376) the names in port/recomp/overrides.txt plus
every function holding an analyzer [mmio] access. The recompiler has no address-range option: skip by `name@0xADDR`.

Config notes for next time:
- Our ELF has one `.main` section (text + data). The analyzer emits 365 `sub_*` functions for 0x36B080..0x3F1E90
  (VU1 microcode + .data): all 189 error functions are there. Restrict to < 0x36B080 or skip those `sub_*`.
- The analyzer auto-stubs SDK names (sceGs*, _printf, ...) to runtime handlers and patches COP0/CACHE.
  Our override list (shim names) goes in `general.stubs`/`skip` the same way; guest->host ABI is still to be defined.

## Override ABI and linked init probe (session 70r)

[ABI.md](ABI.md) defines register, guest RAM, result, dispatch and synchronous
callback rules. Six implemented adapters + 24 named failure adapters cover the
30 flib boundaries in main's direct init graph. This is partial shim coverage;
flInitialize still needs guest heap/global initialization before boot can advance.
Generated direct tail calls require forwarding symbols as well as dispatch-map
entries: recomp_build.py emits those into ignored build output.

```
make -C port/recomp runtime                 # existing runtime target, no downloads
make -C port/recomp test                    # build and ABI checks, existing shim archive
make -C port/recomp probe GENERATED=/absolute/path/to/zero-error/output
```
The probe builds the pre-loop direct closure plus main, loads ELF PT_LOAD segments
into guest RAM (including BSS), sets sp=0x1FFF000 and gp=0x3F7C70, then calls main
0x1450E0. GP evidence: flInitialize 0x1350B4 stores flWidth 0x3F1F64 at gp-0x5D0C.
This deliberately bypasses crt0 and does not claim full kernel/IRQ initialization.
The headless probe does not initialize the graphics window or install tools.
All generated C++/objects/registration are ignored in port/build/recomp; never add
them to Git. `GENERATED` is existing local PS2Recomp output (run the config commands
above first). `make -C port test` maintains the existing shim regression coverage.

## FPU (P07)
EE FPU behaviour lives in our code; PS2Recomp is not edited.
- Round mode: probe.cpp sets FE_TOWARDZERO on the guest thread before EeScheduler::run (the EE chops). Under
  round-to-nearest 6 of the 10 cases below come out 1 ulp off.
  `CVS2_FPU_NEAREST=1` keeps round-to-nearest for A/B runs (the user saw the same live picture both ways, 2026-11-09;
  live fight 23-26 flips/s in both).
- port/recomp/ee_fpu.h, force-included into every generated body by tools/recomp_build.py (with -frounding-math,
  -ffp-contract=off): cvt.w.s truncates and saturates (host-independent, P27); div.s rounds to nearest (checked
  against PCSX2 by the P57 fog case: fog_enable_set 0x13FB10 start 0x44B1F0F1, chop would give 0x44B1F0F0); add/sub
  mask the smaller operand to one guard bit as PCSX2 does by default (UNVERIFIED: no case tells it from plain chop).
- flTan 0x125CF0, flArcTan 0x125C20 and flPow 0x125C90 run the game's newlib tanf/atanf/powf (they were host libm
  thunks in init_thunks.cpp). __ieee754_rem_pio2f 0x1116A0, __kernel_sinf 0x1135F0 and __kernel_cosf 0x112B48 were
  stubbed to host math by name (ps2_runtime_calls::isStubName): tools/recomp_regen.py gives the analyzer an ELF
  copy with those symbols renamed (GUEST_RENAMES) and recomp_cfg.py drops their stub entries, so they recompile.
  Concrete case: tan(0x3F7ADA3A) host rem_pio2f path = 0x3FBECC5A, PCSX2 = 0x3FBECC5B; sin(same) host 0x3F54978C,
  PCSX2 0x3F54978D.
- Test: `CVS2_FPU_TEST=port/recomp/fpu_cases.txt port/build/recomp-O1/probe build/SLUS_202.46.elf disc` calls the
  guest functions and compares f0 with PCSX2 values (10 cases: tan x6, pow, sin x2, cos), plus the fog start case
  (`w`/`m` lines write and check guest words); exit 0 when all match.
- Gated replay frame (try/scratch/p48/run.sh) changes b99a8139... -> 503b9100...: 320 of 286,720 pixels, on the
  ice mid-ground edge and Ryu's headband (vertex positions from flSin/flCos/flTan). Not compared with a PCSX2 frame.
- Not covered: per-vertex fog F (VU1 microcode in the runtime's VU1 core, which runs under FE_TOWARDZERO; a bit-exact
  check needs the same vertex w in PCSX2 and the recomp), flSqrt 0x125CC0
  (still a host sqrtf thunk; VU0 vsqrt on the PS2).

Session 71r adds guest FMS/TmpBuff bootstrap and flAllocMemory/flGetFrame.
flInitialize is still partial: it throws at the IOP initialization continuation
0x106648 (original call 0x1350EC), after initializing memory and default-mode
scalar globals. See ABI.md for verified layouts and the probe arena policy.

Session 74r: `make probe` passes `disc/` as the CD root (IRX/AFS lookups).
The probe exits 3 when the guest blocks on a thread/VSync wait (sceGsSyncV at
0x135754); the next step is running under EeScheduler.

## Player executable (P96)

`make -C port/recomp all OPT=1` builds both `port/build/recomp-O1/probe` and
`port/build/recomp-O1/cvs2`. Run `port/build/recomp-O1/cvs2` from the repository
root to use the local `disc/` tree. The player executable uses live keyboard and
gamepad input and runs until Escape or window close. It does not use the probe
watchdog or `CVS2_PROBE_*` capture and scripted input controls.

The first launch writes `game.ini` and `game.log` under `port_save_dir()` (the
per-user save directory, or `PORT_SAVE_DIR`/portable `save/`). Settings are
`disc`, `window=960x720`, `audio=on|off`, and `input=both|keyboard|gamepad`.
Command-line overrides `--disc DIR --window WxH --audio on|off --input ...`
are saved for later launches. A `save=` line belongs to the native game (P160, docs/native-port.md) and is kept
as it is. The disc directory must contain `SLUS_202.46`
and `PS2/`; the original SLUS-20246 ELF SHA-256 is checked before boot. Missing
data or a different ELF displays an SDL error dialog and is logged.

## Video options (P99)

The player presents the woven 640x448 frame (P58) with these `game.ini` settings; each also has a command-line
override (`--fullscreen on`, `--aspect stretch`, ...) that is saved like the others:

| Setting | Values (default first) | Effect |
|---|---|---|
| `window` | `960x720`, any WxH in points | windowed size; the size the window has on exit is saved |
| `fullscreen` | `off`, `on` | borderless desktop fullscreen (no macOS Space); **F11** or **Cmd+Ctrl+F** toggles it live, the state on exit is saved |
| `aspect` | `4:3`, `stretch` | 4:3 display aspect with black pillarbox/letterbox bars, or fill the window |
| `scale` | `fit`, `integer` | largest size that fits, or the largest whole multiple of the 448 lines (width 4:3 or k x 640); a window smaller than 448 lines falls back to fit |
| `filter` | `linear`, `nearest` | texture filter for the scale-up |
| `vsync` | `on`, `off` | host vsync on the renderer (P94 `PORT_VSYNC`) |
| `hidpi` | `on`, `off` | draw at the display's pixel density (Retina) or at point size |
| `deinterlace` | `adaptive`, `weave`, `field` | P58 motion-adaptive deinterlace, plain weave (`CVS2_DEINT=0`) or one 224-line field (`CVS2_WEAVE=0`) |
| `render_scale` | `auto`, `1`, `2`-`5`, `fit` | P143: above 1 the GS GPU backend draws and presents the frame at that multiple (`fit`: the smallest whole multiple of 448 lines covering the window's display, shrunk to fit, P141); `auto` takes the render plugin's (P141); see GS GPU backend at render scale N |

The settings reach `port_gfx_present_frame` (port/shims/host_render.c) as `PORT_FULLSCREEN`, `PORT_ASPECT`,
`PORT_SCALE`, `PORT_FILTER`, `PORT_VSYNC`, `PORT_HIDPI` and `PORT_WINDOW_SIZE`, read when the window opens; the
destination rectangle is `port_gfx_fit_rect` (unit test in test_host_gfx). Everything except `deinterlace` is
presentation only: the frame handed to the window, the PNG/RAW capture hooks and the state-trace frame hash come
before it. `deinterlace` picks which woven frame the player shows; the probe does not read game.ini and keeps the
P58 default (adaptive). Only key-down events are taken from the SDL queue, so quit/close still reach
`port_pad_quit_requested`. Enter is Start, so Alt+Enter is not a toggle.

Before P99 the player never hooked `render_on_flip` (P96 set `on_flip_post` for the probe only), so `cvs2` ran
without a window; it now presents like the probe, with the state trace and PNG/RAW hooks still probe-only.

Verified 2026-11-25 (macOS arm64, Retina density 2.0, O1 build, saves in try/scratch/p99/save_*): window captures
of the default (960x720, 1920x1440 px), `--aspect stretch` and 4:3 pillarbox in 1280x720, `--scale integer
--filter nearest` (macOS clamped the 1400x1000 window to 1400x859; 3x = 1344 lines, 1792 wide, centred, and
1400x859 was saved on exit), `--hidpi off` (density 1.0, visibly softer) and `--fullscreen on` (3024x1964
borderless, pillarboxed; window=1280x720 kept) each looked as set, and every value was written to game.ini.
The P68 pad run is unchanged by presentation: the headless record matches try/scratch/p68/run_a on all 2,600
flips (state and frame hashes); a windowed probe run with stretch, integer, nearest, HiDPI off and vsync off has a
trace.csv byte-identical to it; a windowed default run with `CVS2_PROBE_PNG_FLIP` at the nine run_a flips and
`CVS2_PROBE_RAW` reproduced all 18 PNG/RGBA files byte for byte (try/scratch/p99/run, run_win, run_raw).
The F11 / Cmd+Ctrl+F toggle was checked live by the user the same day: nine fullscreen on/off toggles logged
(`[video] fullscreen on|off`), no SDL errors, and Escape saved `fullscreen=off`, `window=960x720`
(try/scratch/p99/save_user).

## Disc image (P97)

`--disc` (and `disc=` in game.ini) also takes the disc image itself: `cvs2 --disc "PATH/your disc.iso"`. Any
regular file that is not an ELF is read as ISO 9660 (2048-byte sectors); nothing is extracted or copied. The
probe takes the image as both arguments (`probe IMAGE IMAGE`, `determinism.py record --elf IMAGE --disc IMAGE`).
- **Checks** (`check_disc_image`, port/recomp/disc_image.cpp): not ISO 9660, no `SLUS_202.46`, an ELF whose
  SHA-256 is not the retail SLUS-20246 one, or a missing `PS2/AFS00..03.AFS` stops with an error dialog naming
  the image. The whole image is then hashed (about 0.1 s): the Redump image (CRC32 79595100, SHA-256 61d80f07...)
  logs `SLUS-20246 retail image (Redump)`; another image with the retail ELF logs `unrecognised` and runs (data
  may differ, behaviour UNVERIFIED). The CvS2 Pro patch also changes the ELF, so a Pro image gets the generic
  error; its hashes are not recorded.
- **Guest CD reads**: `IoPaths::cdImage` is the image, so the runtime's own `sceCdRead` reads the LSNs it is
  given straight from it (PS2Recomp unchanged). `sceCdSearchFile` 0x10C600 is replaced: it looks the name up in
  the image's directory and writes the real LSN and size, where the folder route gets the runtime's synthetic
  LSNs (0x100000 up). The CD root is the image's folder.
- **Host reads** (port/shims/host_iso.c, port/include/port_iso.h): `PORT_DISC_IMAGE` turns the default disc dir
  into `iso:/PS2`; the ADXF opens (sound HLE AFS reads) and `port_elf_read` (sound tables) open `iso:/` paths at
  the file's offset in the image. Test: `make -C port test` (test_host_iso, synthetic image;
  `PORT_REAL_ISO=IMAGE` also checks the real layout).
- **IOP modules**: the runtime's IOP opens `cdrom0:` IRX paths as host files under the CD root, which an image does
  not have (the first image run stalled with `failed to open IRX`). In image mode our `sceSifLoadModule` 0x10B930
  override (init_thunks.cpp, already the P109 module filter) reads the IRX from the image into a borrowed guest
  RAM window at 0x1800000, loads it with the public `loadIopModuleBuffer` and restores the window. Module ids are
  the same (LIBSD 1, CRI_ADXI 2); the runtime's SIF reference table is skipped (P109 stops modules by id).
- `port/tools/determinism.py record --elf IMAGE` records the image's SLUS_202.46 hash (via bsdtar), so image and
  folder runs compare.
- The extracted-folder route is unchanged.

Verified 2026-11-25 (macOS arm64, O1 from the P98 clean build): the P68 pad from the Redump ISO and from the
extracted tree each matched `try/scratch/p68/run_a` over all 2,600 flips (title, menus, fight at 1773); the
image run's trace.csv is byte-identical to run_a (try/scratch/p97/run_iso3, run_tree). The guest saw the real
LSNs (AFS00 0xA81 ... AFS03 0x1A596) where the folder route has 0x100002 up, with no state or frame change. The
player ran 25 s headless from `--disc IMAGE` without errors. A zero-filled file, an ISO with another
SLUS_202.46 and an ISO without one each stopped with their message. `make -C port test` passes.

## Memory cards (P90)

The player executable configures the runtime's public `IoPaths.mcRoot` as
`port_save_dir()/mc0` before constructing `PS2Runtime`. The runtime maps the
second slot to the sibling `mc1` directory. `port_save_dir()` uses the SDL
preference directory, `PORT_SAVE_DIR`, or portable `save/` as configured by P30.
The probe keeps its cwd card fixtures unless `PORT_SAVE_DIR` is explicit; that
override lets save tests run in isolated scratch directories.

From an empty save directory, the game's YES prompt created
`mc0/BASLUS-20246SYS/BASLUS-20246SYS`; an option difficulty change saved through
the game's Memory Card menu and appeared after relaunch. A scratch-only probe
injected the game's `CS_Option_Work[0x4e]` secret flag before the same in-game
save flow; the flag was `1` again after relaunch. This verifies persistence of
that unlock field, not the gameplay condition that grants it. A one-byte
corruption of a scratch copy showed the game's `ERROR: Load failed!` prompt
and exited cleanly. Fresh player and probe runs created no cwd card files.
The P68 replay still matched all 2,600 state and frame hashes.

## Crash and freeze reports (P102)

The player keeps the whole session's pad input in memory (the `CVS2_PROBE_PAD_RECORD` run syntax
`flip:buttons:frames:port`, about 20 bytes a run; a replay starts at boot, so it needs every run since flip 0, not
only the last minutes) and copies `mc0`/`mc1` to `<save dir>/reports/.session-cards` before the runtime opens them.
On an `Unimplemented`, another exception, a stall (no `flFlip` for `CVS2_STALL_SECONDS`, default 10, once the first
frame is out), a scheduler stop without a quit, or a host crash signal (SIGSEGV/SIGBUS/SIGILL/SIGFPE/SIGABRT; best
effort, the writer is not signal-safe) it writes `<save dir>/reports/<YYYYMMDD-HHMMSS>-<kind>/`:

| file | what |
|---|---|
| `report.txt` | kind, message, address, flip, vsync tick, EE threads (pc, ra, status, wait), Sys/PLW hashes at the failure, build (`git rev-parse --short` at build time, `-dirty` when port/ differs), ELF sha256, test aid |
| `pad.txt` | the session's pad script, runs still held end at the failure flip (analog sticks are not recorded) |
| `mc0`, `mc1` | the cards as they were at start |
| `last_frame.png` | the last presented frame |
| `game.ini`, `game.log.tail` | settings and the last 256 KiB of game.log (it names the disc path) |

The error dialog names the folder. A stalled guest that never returns to the scheduler is not stoppable: the
report is written, and if `run()` has not returned 10 s later the player exits with code 3 (path in game.log).
`CVS2_NO_REPORTS=1` turns reports off; `CVS2_NO_DIALOG=1` skips the dialog (scripted tests). The probe writes the
same report to `CVS2_PROBE_REPORT=<dir>` on `Unimplemented` or its 3 s STALL (and then stops).

Replay: `python3 tools/recomp_report_replay.py REPORT_DIR` copies the folder, runs the O1 probe with its pad script
and cards (`PORT_SAVE_DIR`, `CVS2_PROBE_PAD=@pad.txt`, the report's `CVS2_FORCE_FAIL`) and compares kind, address,
flip, threads and the Sys/PLW hashes (not `vsync_tick`, which counts wall-clock vsyncs under the player's pacing).

Test aids: `CVS2_FORCE_FAIL=unimplemented@ADDR[:N]` or `stall@ADDR[:N]` fails at the Nth call of guest function ADDR
(a stall waits in host code until the report is written); `CVS2_GAME_TEST_PAD=@file` adds a pad script to the
player's live input (both are recorded).

2026-11-26 (macOS arm64, O1): `cvs2` with `CVS2_GAME_TEST_PAD=@modes/training.pad` and the port/recomp cards.
`unimplemented@0x151E50` (`cs_main_menu01`, reached after the 596/622 Start presses) reported at flip 635 (thread 1
pc 0x151E50 ra 0x151DEC); `stall@0x152070` (`cs_main_menu03`) reported at flip 676 after 10 s (thread 1 pc 0x2F0F20
ra 0x2F1460). Each replayed twice in the probe to the same kind, address, flip, threads and Sys/PLW hashes;
vsync_tick differed (1436 player, 708 probe). A SIGSEGV sent to a running player wrote a `crash` report at flip 322.
P68 trace: 2,600 state flips and frame hashes identical to the P104 step 3 baseline.

## Live input (P06)

`CVS2_PROBE_PAD=live make -C port/recomp probe OPT=1` (about 2.5x the frame rate of the default -O0 build, P34) feeds the probe from the host keyboard and SDL game
controllers (shims/host_pad.c: one SDL game-controller mapping for all OSes; keyboard drives pad 0: arrows,
Z/X/C = cross/circle/square, A/S/D = triangle/L1/R1, Q/W = L2/R2, Enter = Start, Right Shift = Select). The 20 s
watchdog is lifted (24 h); Escape or closing the window stops the run. Pad 0 only (the override hook is single-port).
The window needs a display and SDL; try it by hand (the scripted CVS2_PROBE_PAD path is verified, live mode is not yet).

## Title-entry state capture (P70)

`CVS2_PROBE_TITLE_ENTRY=path` wraps guest `demo_wait00` at `0x2D64B0`, captures state before its first write, runs the original body, then stops the scheduler. From the repository root:

```
make -C port/recomp OPT=1 all
mkdir -p try/scratch/p70
CVS2_PROBE_SECONDS=110 CVS2_PROBE_PAD=150:4000:4,700:0008:6 \
  CVS2_PROBE_TITLE_ENTRY=try/scratch/p70/title_a.txt \
  CVS2_PROBE_PNG=try/scratch/p70/title_a.png PORT_HEADLESS=1 \
  port/build/recomp-O1/probe disc/SLUS_202.46 disc >try/scratch/p70/run_a.log 2>&1
```

Repeat with `title_b.txt` and `run_b.log`, then `cmp` the two text files. They contain raw guest bytes and must remain in ignored scratch. The format is `p70-title-entry-v1`: capture flip, Sys pointer, FNV-1a hashes and hex bytes for 0x204 bytes of SystemWork and 0x50 bytes of Psw. `Sys` is loaded from the pointer at `0x3F2570`; the symbol table gives SystemWork `0x49D370` and Psw `0x49D5D0`. The full SystemWork region is captured because the C `SYS` type in `include/plw.h` is partial; host code must convert fields rather than copy the guest struct wholesale.

With the original disc ELF (SHA-256 `46ab088ecadb7b4542c397bdd63747931260dbc040f08fa2fca8593e3e1dad2d`), the O1 probe built 13,233 guest bodies and 9 boundary forwarders. Two runs captured at flip 701, just before `demo_wait00`: Sys pointer `0x49D370`, Sys hash `a54133cfa98e6e4d`, Psw hash `d4657e379f640e15`, and equal snapshot SHA-256 `c0f88aebe976d70fb1df4af6a5f2ea922d2645d7cf26179f139e789eeaf8654a`. Decoded fields: `Sys[0..3]=1,5,0,0`; `Sys+0x30=0x40`; `Sys+8` (s16) = 180; `Sys+0x46=0`; `Psw[2]=Psw[12]=0`. `Sys+2`, `Sys+8`, and `Sys+0x46` are the fields touched by `demo_wait00` (`src/demo.c`); Psw is included for the surrounding title update path. No raw bytes are committed.

## Boot-path coverage (P65)

`make -C port/recomp OPT=1 COVERAGE=1 all` builds a second probe into
`port/build/recomp-cov-O1`. Generated bodies are compiled with
`-DPS2_FUNCTION_LOG_TRACKER` and force-include `port/tools/boot_coverage.h`, which
replaces PS2Recomp's `PS_LOG_ENTRY` hook with a once-per-body record (PS2Recomp is
not edited). The header sits outside the recomp include directories, so the normal
build is not invalidated. Host overrides and boundary forwarders do not pass the hook
and are not listed. Run the P70 title-entry command with
`CVS2_BOOT_COVERAGE=<file>` and the coverage probe, then classify the bodies that ran
before the title entry:

```
CVS2_BOOT_COVERAGE=try/scratch/p65/boot_a.log CVS2_PROBE_SECONDS=110 \
  CVS2_PROBE_PAD=150:4000:4,700:0008:6 CVS2_PROBE_TITLE_ENTRY=try/scratch/p65/entry_a.txt \
  CVS2_PROBE_PNG=try/scratch/p65/title_a.png PORT_HEADLESS=1 \
  port/build/recomp-cov-O1/probe disc/SLUS_202.46 disc
python3 tools/recomp_boot_coverage.py try/scratch/p65/boot_a.log
```

2026-11-23: two runs wrote identical coverage logs, and both title entries were
byte-identical to `try/scratch/p70/title_a.txt` (the hook does not perturb the
guest). Before `demo_wait00` (flip 701), 708 generated bodies ran: 174 matched game
bodies (37 TUs), **48 game bodies still asm** (21 TUs), 486 library/SDK bodies
(82 TUs, `candidates.LIB`), none unmapped. The asm game bodies, by first flip:
flip 0 init (plmemRegisterAlign/plmemCompact, flpad_ram_clear, mlPADConfigSet,
mlPADGetALL, flPADACRConf, AR_texture_work_start, AR_camera_init, AR_light_init,
camera_init, light_set, fog_enable_set, CS_ConfDefault, net_rule_set, cpsprsyc,
LoadBin, LoadTask, flCreateTextureFromTIM2_2, camera_set_on_cockpit_grid); flip 4-5
loading (load_sub, nfInit, nfInit_Texture, AR_load_texture_once_memory); flip 67-83
memory card and font (Vms_check_unit, Vms_check_block, vms_file_exist_ck,
auto_load_disp, auto_load_window, yes_no_check, nfDisp_Sprite, nfCheck, nfSearch,
Sjis2Jis, ExpandFont, GTrPrint, FontPut, camera_set_on_cockpit2_grid); flip 156
draw_work_model, draw_work_sprite_sub; flip 457-458 ranking attract (load_req,
AR_set_model, sel_item00, dm08_id03_move, draw_work_model_exec, rank_demo01,
Set_rank_name, rank_set_sub, dm08_id04). Largest library groups: flmatmul33 38,
convertmodelmeshamo 28, cvfscallusrerrfn 22, adxstm 22, adxf 22, adxm 19, plmatinit
19. Logs are ignored scratch.

Host HLE overrides are logged too: the `init_thunks.cpp` and `sound_hle.cpp` bindings are `CVS2_OVR` wrappers
(`port/tools/override_log.h`) that write `<flip> override:<handler>_0x<address>` on first call; the classifier
lists them as `hle-override`. Probe instrumentation overrides (title-entry wrapper, draw trace, live pad) are
not logged. P70 captures now end with `plw_addr`, `plw_size` and `plw_hash` (player_work 0x481780, 0xBA0
bytes); `title_slice` accepts that tail. P65 closeout (2026-11-23, recomp hybrid): two coverage boots wrote
identical logs; title entry Sys a54133cfa98e6e4d, Psw d4657e379f640e15, PLW 8d037945681a3055, byte-identical
to the normal build. Before demo_wait00: 730 = 179 matched game, 43 game asm, 486 library, 22 HLE overrides.

## Same-state native title comparison (P75)

The P70 wrapper normally stops after `demo_wait00`. Set
`CVS2_PROBE_TITLE_ENTRY_CONTINUE=1` to continue the original body and capture
displayed frames; `CVS2_PROBE_RAW=1` writes raw RGBA next to each requested PNG.
From the repository root, with the original ELF and disc:

```
make -C port/recomp OPT=1 all
mkdir -p try/scratch/p75
CVS2_PROBE_SECONDS=110 CVS2_PROBE_PAD=150:4000:4,700:0008:6 \
  CVS2_PROBE_TITLE_ENTRY=try/scratch/p75/entry.txt \
  CVS2_PROBE_TITLE_ENTRY_CONTINUE=1 \
  CVS2_PROBE_STATE_HASH=try/scratch/p75/state.csv CVS2_PROBE_STOP_FLIP=761 \
  CVS2_PROBE_PNG_FLIP=702,760 CVS2_PROBE_RAW=1 \
  CVS2_PROBE_PNG=try/scratch/p75/ref.png PORT_HEADLESS=1 \
  port/build/recomp-O1/probe disc/SLUS_202.46 disc >try/scratch/p75/run.log 2>&1
PORT_TITLE_ENTRY=../try/scratch/p70/title_a.txt \
  make -C port titlegputest TITLE_GPU_OUT=../try/scratch/p75/native
python3 port/recomp/title_compare.py try/scratch/p75/ref_760.rgba \
  try/scratch/p75/native/cpu/frame_58.rgba \
  try/scratch/p75/native/gpu/frame_58.rgba
python3 -m unittest discover -s port/recomp -p test_title_compare.py
```

For a P83 GS field reference, the capture can wait for a framebuffer
transition before starting. Set `CVS2_GS_CAPTURE_START_FBP=0` and
`CVS2_GS_CAPTURE_AFTER_FBP=70` with
`CVS2_GS_CAPTURE_FLIP=760 CVS2_GS_CAPTURE_WINDOW=2` on the continuing title
probe. The resulting BASE and POST describe the first 640x224 base-0 field:
POST is snapped after the submitting run completes and before the next field
can clear that target. This captures the 1,567 base-0 draw records
byte-identically to `try/scratch/p82/sync_760.gscap`; the selection may omit
later base-70 draws. Keep the capture and probe PNG under ignored
`try/scratch/p83/`. `docs/port_hal_spike.md` records its measured comparison.

The capture at `demo_wait00` is flip 701, before its first guest write.
`demo_wait00` changes Sys+2 from 0 to 1, and `demo_wait01` runs on following
updates (`src/demo.c:221-272`). The recomp flip 702 state is therefore the
first post-initializer state (native frame 0); flip 760 is 58 updates later
(native frame 58). This is a **game-state alignment**. Presentation retains the
ranking scene during the early fade, so the visible images are not aligned by
content at flip 702. The P75 capture at flips 702 and 760 repeated byte for
byte, including the P70 entry bytes. Files under `try/scratch/p75/` are ignored.

At flip 760, the recomp displays the composed title logo, background and
copyright text. Against its 640x448 raw frame, native CPU frame 58 differs in
RGB at 285,179/286,720 pixels; native HAL frame 58 differs at 285,201 pixels.
CPU and HAL differ from each other at 161,743 pixels. The native title slice
only draws `draw_AdDemo`'s model chains with an UNVERIFIED host camera and PMD
material mapping (`port/tools/title_slice.c`); it counts `copyright_disp` and
the fade boundary without rendering them. This accounts for the missing legal
text and early transition, while the wrong logo/background geometry remains
at the model draw/material/projection boundary (its individual cause is
UNVERIFIED). CPU/HAL blend and target-alpha differences are measured in
`docs/port_hal_spike.md`; this reference comparison does not identify which
renderer is more accurate within the incomplete native composition.

## Determinism replay (P27)

`port/tools/determinism.py` records one trace per host with the same input script
(`port/tools/p27_boot_to_fight.pad`), initial memory cards and original disc ELF. Build the O1 probe
for each host and run from the repository root:

```
make -C port/recomp all OPT=1
python3 port/tools/determinism.py record --out try/scratch/p27/mac
python3 port/tools/determinism.py compare try/scratch/p27/mac try/scratch/p27/linux try/scratch/p27/windows
python3 port/tools/determinism.py compare --frames try/scratch/p27/mac try/scratch/p27/linux try/scratch/p27/windows
```

The recorder stops after 2100 flips and requires a fight scene before accepting
the run. Each trace contains Sys and both PLW hashes per flip, plus an optional
reference-renderer frame hash. The comparator checks the ELF and input digests,
complete flip sequence, and first differing state field; `--frames` also checks
the rendered output. Trace and log files stay under ignored `try/scratch/`.

## First fight loop (P68)

`port/recomp/p68_fight.pad` is the P27 boot script plus 42 fight presses from flip 1800 to 2517 (walk
forward/back, crouch, jump, Square/Cross/Triangle/Circle, crouching attacks). It has no port fields, so both pads
receive the same input and both fighters move. The script selects **Ryu (P1) vs Kyo (P2; D68: P2's damage animations are Kyo's, e.g. get-up 1/25 at anim + 0x2494; earlier notes said Ryo), both C-Groove, training
mode** (`TrainingControll`/`training_disp` run, timer shows infinity) on stage TU **st05** (glacier ice field with
a seal; the stage's display name is UNVERIFIED). The fight scene starts at flip 1773.

```
CVS2_PROBE_PNG_FLIP=1780,1850,1950,2050,2150,2250,2350,2450,2540 CVS2_PROBE_RAW=1 \
  python3 port/tools/determinism.py record --pad port/recomp/p68_fight.pad --out try/scratch/p68/run_a \
  --stop-flip 2600 --seconds 300
python3 port/tools/determinism.py compare --frames try/scratch/p68/run_a try/scratch/p68/run_b
```

2026-11-23 (macOS arm64, O1 probe): two runs from launch (run_a, run_b) matched all 2,600 flips of state and frame
hashes (827 fight flips), and the raw RGBA at all nine PNG flips was byte-identical. The PNGs show the stage, both
fighters and the HUD (1780 is the round-start wipe; Ryu jumps at 1950 and crouch-punches at 2450). Hits land from
flip 1996 (`damage_point_set`, `hit_efct_set`, `combo_nando` first run there). No `Unimplemented` override fired (any
one ends the probe with exit 2).

Fight-phase coverage: `CVS2_BOOT_COVERAGE_FROM=<flip>` re-arms every first-hit flag at that flip
(port/tools/boot_coverage.h, override_log.h), so each body that runs from then on is logged once more; without the
variable the log is unchanged. `--from-flip` selects that window:

```
CVS2_BOOT_COVERAGE=$PWD/try/scratch/p68/cov_a.log CVS2_BOOT_COVERAGE_FROM=1773 \
  python3 port/tools/determinism.py record --probe port/build/recomp-cov-O1/probe \
  --pad port/recomp/p68_fight.pad --out try/scratch/p68/cov_run_a --stop-flip 2600 --seconds 500
python3 tools/recomp_boot_coverage.py try/scratch/p68/cov_a.log --from-flip 1773
```

Two coverage runs wrote identical logs, and their state traces matched run_a (the hook does not perturb the guest).
A normal O1 rebuild with the new headers also matched run_a, including frame hashes. Flips 1773-2600: 660 bodies =
375 matched game (51 TUs; largest pl_266FC0 83, dm 43, cmd 34), **80 game asm** (31 TUs), 193 library (56 TUs;
flmatmul33 38, flupdatesspalette 14, adxm 11), 12 HLE overrides, none unmapped. The overrides are
vblank_interrupt, dma_send, display, h_sdRequestN, h_sdSoundServerN, square_root, copy, flip, make_load_image
(1776), h_sdStreamStartN (1923), thunk_flGetFrame and thunk_flAllocMemory (1925). The game asm bodies, grouped:
- player/fight core: pl_wait, player_move, sp_gauge_sub, vit_rcv_sub, pl_char_move, pl_yusen_set, land_pos_ck,
  hit_back_sub, pl_chr_tbl_sd, CpSnd_pl_vo_Req, body_main, pl_hp_recover, suv_disp_timer.
- damage and guard: super_calc, oshi_check, blocking_ok_ck, jd_ok_ck, shl_slow_ck, sp_point_set, super_add,
  damage_point_set, gp_at_sub, gp_dm_sub, gp_dm_calc, combo_nando, the dm09_00_0005/0008/0011 helpers and
  dm09_sp_calc_ss.
- training and pause: TrainingControll, training_disp, CS_PauseCheck, CS_PauseCheckSub.
- stage st05: st05_01_move and st05_05_move.
- HUD and messages: pit01_00/01/04, pit01_mv02_c0/mv03, pit02_mv01/mv04, sign_control, sign_type00/01/06,
  sign_type00_set, push_q, add_gp_calc, sign_mess_set, SerifuDraw, FontPut, draw_playe_name.
- draw and camera: scr_main, WorkStackSort, wipe_screen_mv, camera_set_on_{stage,gauge,player,cockpit}_grid,
  draw_work_model, draw_work_model_exec, draw_work_stack, draw_work_efct_model_exec, cptrans_sub, cptrans_shd,
  cpExecuteClay, flMeltTrans.
- effects: ef_jmp_move2, ef_back_dust_set, hit_efct_set, set02_ef_move.
- input, net and sync: mlPADGetALL, flPADACRConf, sw_data_conv_sub, cpsprsyc, akebono_pull.
- misc: no2code, LoadTask, Vib_req.
`--json` prints the full list. Logs stay in ignored try/scratch/p68/.

## Stage and groove sweep (P87)

`port/recomp/sweep/stNN_G.pad` (written by `tools/recomp_sweep_pads.py`) are nine scripted VS MODE > SINGLE MATCH
fights, Ryu (P1) vs Kyo (P2): one per selectable stage (st00-st07, st0a). The grooves rotate C, A, P, S, N, K so
each groove gets at least one fight. Each plays round 1 to its end (time-out or KO) with a super, the groove's
mechanic and P2 attacks to parry or just-defend. Menu facts and the button pairs are in the tool's docstring:
- stage_type 0x3F2564 starts at RANDOM (11). esel_sel_stg 0x2E5970 steps it once per player whose lever moves,
  so stage presses are P1-only.
- Stages 8 and 9 are missing from the VS mask 0xCFF unless Sys+0x179 bits 0/1 are set (0x2E59A8..0x2E59C0), so this
  save cannot pick them.
- L1+R2 starts the S charge (found by holding every two-button pair in turn).

```
python3 tools/recomp_sweep_pads.py                     # rewrite port/recomp/sweep/*.pad
for p in port/recomp/sweep/*.pad; do n=$(basename $p .pad)
  CVS2_PACE=0 CVS2_BOOT_COVERAGE=$PWD/try/scratch/p87/A/$n.cov CVS2_BOOT_COVERAGE_FROM=2400 \
    python3 port/tools/determinism.py record --probe port/build/recomp-cov-O1/probe --pad $p \
    --out try/scratch/p87/A/$n --stop-flip 8000 --seconds 1500 --min-fight-nodes 1
  CVS2_PACE=0 python3 port/tools/determinism.py record --pad $p --out try/scratch/p87/B/$n \
    --stop-flip 8000 --seconds 1500 --min-fight-nodes 1
done                                                   # one probe at a time
python3 tools/recomp_sweep_pads.py --report try/scratch/p87/A try/scratch/p87/B
```

`--min-fight-nodes 1` is needed because st05 has 50+ stage-layer nodes but other stages fewer (st00 at most 38).
`--report` checks each pad:
- the coverage-probe and plain-probe runs match in state and frame hashes;
- no `FIRST UNIMPLEMENTED` or `STALL`;
- these bodies ran: `pl00_win` (round 1 over), `pl_super_set`, and the groove's markers:
  - C/A: roll `pl_escape_vc`
  - P: parry `blocking_set`, step `pl_fstepe_sd`
  - S: dodge `pl_sake_vc`, charge `ef_tame_set`
  - N: roll, back dash `pl_bdash_set`
  - K: just defend `jd_set`, rage `ef_ikari_set`

2026-11-24, macOS arm64, O1 and coverage-O1 probes (`CVS2_PACE=0`), 8,000 flips each:

| pad | fight at | round 1 over | super | groove markers (first flip) |
|---|---|---|---|---|
| st00_C (festival) | 2520 | 7842 time | 4221 | roll 2952 |
| st01_A (Chinese hall) | 2516 | 7838 time | 3725 | roll 2948 |
| st02_P (desert) | 2512 | 5494 KO | 5167 | parry 4388, step 2964 |
| st03_S (windmills) | 2508 | 5332 KO | 4179 | dodge 2994, charge 2950 |
| st04_N (London bus) | 2504 | 7807 time | 5189 | roll 2936, back dash 3463 |
| st05_K (glacier/ship) | 2500 | 5482 KO | 5155 | just defend 4376, rage 3831 |
| st06_C (city dusk) | 2424 | 7746 time | 4125 | roll 2856 |
| st07_A (Osaka stadium) | 2420 | 7742 time | 3629 | roll 2852 |
| st0a_P (grid) | 2416 | 5398 KO | 5071 | parry 4292, step 2868 |

All nine: A/B state + frame hashes identical, no Unimplemented or STALL. The PNGs at flips 2900/4400/5900/7400/7950
show each stage, both fighters and the HUD (the game's PARRYING / JUST DEFENDED / FIRST ATTACK banners
included), with nothing visibly wrong. Stage names are from the screens, UNVERIFIED against game data.
Merged coverage of flips 2400 onward: 1,458 bodies (931 matched game in 76 TUs, 110 game asm in 45 TUs, 391 library,
26 HLE overrides, 0 unmapped), against 660 for the P68 fight.

## Test aid: one-hit KO (P89)

For playtesting and mode sweeps, the probe and the cvs2 player can keep one side at 1 vital so any hit KOs it, or
refill a side every frame so it never loses. Our code only (`test_hp_on_flip` in probe.cpp); off by default, never
saved to game.ini, and it changes the guest, so never use it in determinism or parity runs.

| control | effect |
|---|---|
| `CVS2_TEST_ONE_HP=p1\|p2\|both` or `cvs2 --one-hp p2` | that side's vital (PLW +0x144, s16) is clamped to 1 each flip |
| `CVS2_TEST_FULL_HP=p1\|p2\|both` or `cvs2 --full-hp p1` | that side's vital is refilled to its max (+0x148) each flip |

`player_work` 0x481780 holds two 0x5D0-byte PLW slots (slot 0 = P1 side, slot 1 = P2 side). The hook acts only while
`Sys[0] == 2` (the fight scene in the P87 traces) and only on a live vital (>= 0), so a KO (vital < 0, `calc_main`)
is never undone and the game's own round and team logic runs unchanged. With either variable set, stderr (game.log
for cvs2) gets one `[test]` line with the masks and one line per KO. In cvs2 the enemy in arcade is the side you did
not start on: `--one-hp p2` when you play P1.

2026-11-26, O1 probe, `port/recomp/sweep/st00_C.pad` with `CVS2_TEST_ONE_HP=p2`: P2's bar (RYO on the HUD; the P87 notes say Kyo) shows empty from the round
start, the first hit KOs P2 (flip 3048, round 1) and again in round 2 (3792), against a time-out at 7842 without the
aid (P87). P68 parity with the aid unset: 2,600 state flips and frame hashes match try/scratch/p68/run_a.

## Game-mode sweep (P89)

**Mode select** (`MainMenu` 0x151DB0, `cs_main_menu01` 0x151E50 init, `cs_main_menu03` 0x152070 confirm; src/cs_151DB0.c).
The selected mode id is `Sys`+0x46. `cs_main_menu01` picks `mode_nml_tbl` 0x3CAED0 = {0 arcade, 1 survival, 2 VS,
3 training, 6 color edit, 7 replay, 8 option}, or `mode_sec_tbl` 0x3CAED8 (adds 4 = groove edit) when
`CS_Option_Work`[0xD] (0x517B5D) != 0. Help text pointers: 0x3EFD60 (two lines per id). On screen it is a 3x3 diamond grid
that wraps: ARCADE / SURVIVAL / VS, TRAINING / (logo) / COLOR EDIT, REPLAY / OPTION / (CvS2 logo); the cursor skips both
logo tiles. **Network:** `cs_main_menu03` still has a case for id 5 (blank help text), but neither table lists 5, so
the network mode cannot be selected on this disc: hidden by the game itself, no override needed.

Runs (O1 probe, `CVS2_PACE=0`, one at a time; pads in port/recomp/modes/, screens in ignored try/scratch/p89/; boot presses are
596 Start, 622 Start, mode select from about 684, cursor moves 30-40 flips apart, P1 only). "Mash" = P1 holds Right
12 flips and taps Cross every 24 flips, which both confirms menus and attacks. Test aid: see the section above.

| mode | pad (port/recomp/modes) | aid | result |
|---|---|---|---|
| Arcade | arcade.pad: Cross, mash | p2 one, p1 full | 14 P2 KOs from 2381; boss Akuma at 19000 (KO 19227); ending text 21000; staff roll to 33097; name entry and GroovePoint RANKING (new rank 1, 1646.700) at 34000; attract from 36000. Two runs share the first 29,000 flips byte for byte. |
| Survival | survival.pad: Right, Cross, mash | p2 one | 48 P2 KOs; P1 vital drains between fights; RESULT 40 WINS, 3'25"00, GP 2224.003, then RANKING (Sys[0] 2 -> 1 at 54026). |
| Training | training.pad: Down, Cross, mash, Start | none | fight with the infinite timer; 1P PAUSE MENU (CONTINUE, RESTART, DUMMY SETTING, PLAYER SETTING, TRAINING OPTION, COMMAND LIST, CONTROLLER SETTINGS, CHARACTER SELECT, WINDOW OFF, EXIT); COMMAND LIST opens; EXIT asks "OK to quit the game and return back to the title? YES / NO" (default NO); Left, Cross -> title at 4171. |
| VS | vs.pad (P87 single-match menu path, both pads), mash | p2 one | 2-0 (KOs 3078, 3822); VS MODE result (WIN/LOSE, TOTAL WIN, WIN RATE) with CONTINUE / REPLAY SAVE / EXIT; CONTINUE -> character select. Two-pad fights: the P87 sweep. |
| Replay save | vs_replay_save.pad: result, Down, REPLAY SAVE, SLOT 1, file R01, Left + Cross on SAVE? | p2 one | "Save successful."; card gets BASLUS-20246RD0 (R01: SINGLE MATCH, Ryu vs Ryo, host date). |
| Replay | replay.pad, run with the cards that vs_replay_save.pad wrote (copy its mc0/mc1 into the run directory and start the probe there; determinism.py always copies the blank port/recomp cards): Down Down, Cross x8 | none | R01 loads and plays from 1485; "REPLAY DATA FINISHED. REPLAY RESULT / EXIT". With no file: "ERROR: No replay file found." A replay recorded with the aid on diverges in playback (P2 keeps its vital), as expected. |
| Color edit | color_edit.pad | none | memory-card warning, COLOR EDIT MODE (RGB bars, palette, COLOR CHANGE, CHARACTER CHANGE, DEFAULT COLOR, SAVE, LOAD, EXIT); Triangle backs out to mode select. |
| Option | option.pad, option_then_vs.pad | none | OPTION MODE: GAME OPTION, CONTROLLER SETTINGS, SOUND OPTION, DISPLAY ADJUST, MEMORY CARD (SAVE/LOAD: save, load, auto save), HISTORY (rankings, data clear), EXIT; every page opens and its EXIT returns; TIME LIMIT set to infinity applies to the next VS fight (timer shows infinity). Saving options to the card and reloading: P90. |
| Groove edit | groove_edit.pad: arcade.pad to the staff roll, Start x2 to mode select, Down, Right, Cross | p2 one, p1 full | the arcade clear unlocks it in the same run (body.c 0x1638..: boss char 13 or 25 sets `Sys`+0x176 bit 0; `auto_save00` in mc.c sets `CS_Option_Work`[0xD] = 1): mode select shows GROOVE EDIT MODE in the centre tile and groove select adds EX1/EX2-GROOVE. Memory-card warning, GROOVE EDIT MODE (EDIT, SAVE, LOAD, EXIT), EDIT -> EX1/EX2 slot choice; **Circle** cancels (Triangle does not; `joy_cancel_ck_each` tests decoded `Psw` bit 0x20), Cross on EXIT -> mode select at 38600. Which boss id is Akuma: UNVERIFIED. |

No run logged `Unimplemented` or `STALL`. After the staff roll the arcade run shows the CAPCOM logo over the grey landscape (32000), black (32500), then full-screen static (33000) before name entry; presumably the game's own transition, UNVERIFIED against PCSX2. The CONTROLLER SETTINGS defaults (for P100): Square LP, Triangle MP, R1 HP,
Cross LK, Circle MK, R2 HK, L1 three punches, L2 three kicks, vibrate off. The P87 notes call P2 "Kyo"; the HUD in
these runs shows RYO (same default cursor).

## Port credit in the staff roll (P140)

The ending staff roll opens with our entry, DECOMP & PORT (red heading) over MR BRAINZ and LLM VIBES (white names),
drawn by the game itself, then the game's own roll from CAPCOM VS. SNK 2 / STAFF on. Probe and cvs2 player alike
(probe.cpp, `install_staff_credit`); `CVS2_STAFF_CREDIT=0` turns it off. The disc and its data are untouched.

**How the roll works** (src/staff.c). `StaffrollMain` 0x2D2E40 runs `staff_roll_jmp__38` 0x3998F0[`Sys`[4]].
`staff_roll00` 0x2D2EA0 sets `staff_ptr` 0x3F25FC to `staff_tbl` 0x398B90 (0x834 bytes). `staff_roll01` 0x2D3040
emits one line each `wait_time_tbl` 0x398B60[`Sys`+0xCE] ticks (40 in this run) and draws each glyph as a work
object through `staff_name_set` 0x2D39A0 (atlas cell = code % 9, code / 9; `name_fad_tbl` 0x3993D0 colours,
`name_scl_tbl` 0x3F1668 sizes). Table codes:

| code | meaning |
|---|---|
| 0x00-0x19 | A-Z; 0x1A-0x33 a-z; 0x34-0x3D 0-9 |
| 0x3F-0x50 | `. , ' : ; ! ? ( ) & / _ — + ō @ ★ ♥` (0x48 = &; read off the rendered atlas, 2026-11-30); 0x3E a small mark, UNVERIFIED |
| 0x7F | space (advances the pen, draws nothing) |
| 0x80-0x8F | colour n for the rest of the line (each line starts at 0; 2 = red heading) |
| 0x90-0x9F | size n, kept across lines (0 names, 1 headings) |
| 0xA0-0xEF | centre the next n glyphs |
| 0xF1 | start the closing models (`staff_model_set2`) |
| 0xFE / 0xFF | end of line / end of roll (`staff_roll02` then waits `end_time_tbl__109`) |

**Insert.** We wrap `staff_roll01` (replaceFunction). On the first call of a roll (`staff_ptr` still at the table
start) the wrap copies our 44 bytes (7 lines: the opening blank, heading, blank, two names, two blanks) plus the
game's table, read from guest RAM at run time, to 0xC0000 (EE kernel area: below the ELF, above the runtime's
syscall mirror at 0x80000; the wrap checks the window is zero first and logs `[staff]` either way) and points
`staff_ptr` there. Nothing from the disc is stored in the repository.

2026-11-30, O1 probe, `try/scratch/p89/arcade_mash.pad` with `CVS2_TEST_ONE_HP=p2`, the same build with and without
the credit: the roll starts at flip 21127 in both; `[staff] flip 21128: ... credit added (44 + 2100 bytes at
0xC0000)`; the credit shows at 21500 above the game's title line; the game's entries come 280 flips (7 lines x 40)
later and the roll ends at 32754 against 32474; Sys and PLW state hashes are equal until flip 31929. P68 parity unchanged (2,600
state flips and frame hashes match try/scratch/p68/run_a). The roll's music is a fixed stream (36 STAFF ROLL); whether
its end still sits right against the 4.7 s longer roll was not listened to: UNVERIFIED. Screens: try/scratch/p140/
(ignored).

## VU1 execution trace and replay (P91)

`port/recomp/vu1_trace.cpp` records every VU1 microprogram execution and replays it; findings and the
microprogram table are in port/FLIB.md (Microprogram inventory and VU1 execution harness).

```
CVS2_VU1_TRACE=$PWD/try/scratch/p91/rec CVS2_VU1_TRACE_FLIPS=2050-2052 \
  python3 port/tools/determinism.py record --pad port/recomp/p68_fight.pad --out try/scratch/p91/run --stop-flip 2600
CVS2_VU1_REPLAY=$PWD/try/scratch/p91/rec PORT_HEADLESS=1 CVS2_SOUND=0 port/build/recomp-O1/probe disc/SLUS_202.46 disc
python3 tools/recomp_vu1_inventory.py build/SLUS_202.46.elf --trace try/scratch/p91/rec --markdown
```

`CVS2_VU1_TRACE` alone writes inventory.txt and one code_<fnv>.bin per code image (about 300 KB for the P68 run);
each recorded flip adds a run_<flip>.vu1x of about 8 MB. The replay exits 0 only if every compared execution gives
the same GIF packets, data memory and VU1State (without `cycles`); `CVS2_VU1_REPLAY_DIFF=1` prints the differing
VU1State bytes. Neither variable changes anything when unset; the P68 hashes match with recording on.

## Native VU1 microprograms (P92)

`tools/recomp_vu1_native.py` translates flib shader microprograms (read from their descriptors' MPG uploads, as
`recomp_vu1_inventory.py` does) into C++ in `port/build/vu1-native/vu1_programs.inc` (byte-derived, not committed).
`recomp_build.py` regenerates it when it is missing or older than the generator, and compiles
`port/recomp/vu1_native.cpp` (with `vu1_native_ops.h`) at -O2. `vu1_native_install` replaces PS2Memory's public
MSCAL/MSCNT callbacks (probe and player). Each execution identifies the code image (once per
`getVU1CodeGeneration()`), runs the matching program from its entry pc, and falls back to the stock
VU1Interpreter for an unknown image or entry pc. `CVS2_VU1_NATIVE=0` keeps the stock core.
The P91 trace records the stock core unless `CVS2_VU1_NATIVE=1`; the replay runs native unless it is `0`.

How the translation stays bit-identical to the stock core (ps2xRuntime/src/lib/vu, read 2026-11-24):
- **Arithmetic.** Every op repeats the stock code: operand normalisation, float result replaced from the long
  double result on zero/overflow/underflow, MAC/status/sticky flags (product sticky included), FTOI via double.
  The stock MADD/MSUB/OPMSUB compile to `llvm.fmuladd` (one rounding, `fneg` for MSUB), so the native code uses
  `std::fma`. Both run under FE_TOWARDZERO.
- **Timing.** The stock core stalls every VF/VI/ACC read until the producer's write lands, and stores land one
  cycle later, so those reads see program order. It does not stall upper-slot Q reads, MFP or the flag reads
  (FC*/FM*/FS*). The generator accepts a program only if each such read is at least the producer's latency in
  pairs after it on every path (DIV/SQRT 7, RSQRT 13, flags 4, EFU 11-54). Pairs are a lower bound on cycles, so
  the read always sees the committed value. A branch right after an IALU/LQI/SQI/MTIR write of its register reads
  the old value (the core's branch backup). Lower and upper of a pair read the pre-pair state, and an upper write
  suppresses the lower's write to the same VF register.
- **XGKICK.** The stock core flushes its pipelines and any running kick when a program stops (`run()` ->
  `flushPipelines`). A kick can only span executions when an execution uses the whole 65,536-cycle budget; the
  recorded fight executions take at most 2,934 cycles. A kick with no store or second kick before the stop sends
  the memory as it is at the kick, so the native code submits the packet there (PATH1, `submitGifPacket`).
- **Hidden state.** After a stop, the stock core's only state outside VU1State is its working clip, which
  `execute()` reloads and `resume()` keeps. Before a stock resume that follows a native execution or a replay
  state write, a one-pair dummy `execute()` reloads it and VU1State is restored. `cycles` is left alone.

2026-11-24, macOS arm64, O1: 6 of the 7 P68-path programs translate (0023/0025/0011_0006/0012_0006/002b/002f).
param_0031_0002 stayed stock: it stores after a mid-run XGKICK (translated since P110, below). With `--all`, 42 of 49 descriptors translate. The
rejected 7 are the multi-MPG clippers: 0007_0004, 0015, 0030, 0031, 0032 and 0500 store after a kick, and
0007_0002 reads Q 2 pairs after an RSQRT. The default build includes only the six programs that were verified.
D/T bits are accepted: such a program falls back while FBRST enables D or T stops.

```
CVS2_VU1_TRACE=$PWD/try/scratch/p92/rec CVS2_VU1_TRACE_FLIPS=2050-2052 \
  python3 port/tools/determinism.py record --pad port/recomp/p68_fight.pad --out try/scratch/p92/run --stop-flip 2600
CVS2_VU1_REPLAY=$PWD/try/scratch/p92/rec PORT_HEADLESS=1 CVS2_SOUND=0 port/build/recomp-O1/probe disc/SLUS_202.46 disc
CVS2_VU1_DIFF=6 CVS2_VU1_REPLAY=$PWD/try/scratch/p92/rec PORT_HEADLESS=1 CVS2_SOUND=0 port/build/recomp-O1/probe disc/SLUS_202.46 disc
python3 tools/recomp_vu1_native.py build/SLUS_202.46.elf --all --report --out /tmp/x.inc   # verdict per program
```

`CVS2_VU1_DIFF=<rounds>` runs each recorded execution from its recorded inputs on both cores and compares them.
Rounds after the first replace up to 24 float-looking data words (exponent 0x60-0x9F) with signed zeros,
denormals, FLT_MIN/MAX, Inf, NaN or near-overflow values.

Results (stock recordings of flips 640-642, 1780-1782 and 2050-2052; native replay):
- **Replay:** 0 differences in packets, data memory and VU1State over 2,853 executions and 2,135 packets.
- **Differential:** 0 differences over 9,324 executions (rec_f0 and rec_menu, 6 rounds); 2,401 of the rec_f0
  executions changed the stock output under mutation.
- **Full run:** P68 2,600-flip state and frame hashes match run_a with native on: 462,422 native executions,
  3,024 stock (param_0031_0002), 0 escapes. The stock recording run matches too.
- **Speed:** fight flips/s 47.8 stock -> 49.5 native (menus 58.8 both, vsync-bound; flips 1800-2600 from
  probe.log, `try/scratch/p93/rate.py`).
- **Profile** (`sample` 8 s at flip about 1,900):

| core | MSCAL/MSCNT callback | GsWorkerBackend::Sync wait | main-thread samples |
|---|---|---|---|
| stock | 2,074 (58%) | 35 | 3,548 |
| native | 146 (4.3%) | 1,880 (55%) | 3,432 |

With this change the fight became bound by the GS raster worker (writePixel, sampleTexture, lookupClut); P112 below.

### Clipper programs: kick guard (P110)

Six multi-MPG clippers store to VU memory after an XGKICK that may still be copying (0007_0004, 0015, 0030, 0031,
0032, 0500). The generator now translates them with a run-time kick guard (`Program::guard`) instead of rejecting
them:
- The stock core starts a kick at cycle c0 with one cycle of credit (`startXgkick`), so it copies qword j when it
  advances to c0 + 1 + 2j (`progressXgkick`). A store issued at cycle cs commits when the core advances to cs + 1,
  before that cycle's copy (`advanceOneCycle`: commitReadyPipelines, then progressXgkick), so it reaches qword j
  only if cs <= c0 + 2j. Every pair takes at least one cycle, so a store k pairs after the kick pair has
  cs >= c0 + k, and k > 2j proves it lands after the copy.
- Every SQ/SQI/SQD/ISW/ISWR in a guarded program calls `vu1n::kick_hit` first. A store into a qword of the running
  packet with k <= 2j is not proven (stalls are not modelled): the generated code returns -1, `run_native` restores
  the 16 KB data memory from its snapshot, and the execution runs on the stock core from the unchanged VU1State.
  A dropped kick (oversized tag) in a guarded program does the same.
- A second XGKICK stalls in the stock core until the first has finished, so it ends the first one's window.
- A guarded execution keeps its packets and submits them in kick order when it ends (nothing else uses the GIF during
  the MSCAL/MSCNT callback), so an aborted execution has sent nothing.

param_0007_0002 stays stock: its upper op at 0x818 reads Q 2 pairs after the RSQRT at 0x808 (latency 13). The stock
core does not stall that read, so the value it sees depends on the stall cycles in between; the generator has no
cycle model to prove which Q it reads. `--all` now translates 48 of 49 descriptors; the default build adds only
param_0031_0002 (the clipper on the P68 path, code image 50a36d2cc1c2b267, first run at flip 599). The other five
guarded clippers are not in the default build because no recorded run executes them yet.

2026-11-26, macOS arm64, O1:
- **Replay:** stock recording of flips 599-603 (`try/scratch/p110/rec31`): 590 executions compared (105 runs and
  315 resumes of param_0031_0002), 1,008 packets, 0 differences, 0 aborts.
- **Differential:** `CVS2_VU1_DIFF=6`: 3,570 executions over 6 rounds, 1,636 changed the stock output under
  mutation, 0 differences. One mutated execution stored into a running packet and went to the stock core.
- **Full run:** P68 2,600-flip state and frame hashes match run_a. Every execution is native: 465,446 executions,
  0 stock, 0 escapes, 0 kick-guard aborts (param_0031_0002: 756 runs, 2,268 resumes).
- **Tests:** `python3 tools/test_recomp_vu1_native.py` (guard emitted only after a kick with a later store).

### Programs off the P68 path (P111)

Inventory-only traces (`CVS2_VU1_TRACE`, no flips, stock core) of the arcade run (`modes/arcade.pad`, 36,000 flips,
`CVS2_TEST_ONE_HP=p2 CVS2_TEST_FULL_HP=p1`), the nine P87 sweep pads (8,000 flips each), training and color edit
(6,000 flips each), mapped with `tools/recomp_vu1_inventory.py --trace`. Only nine descriptors execute in all of
them: the seven P68-path programs plus param_001f_0002 and param_0027_0002. Both run only on stage 04
(`sweep/st04_N.pad`, from flip 2507; 21,980 + 159,778 runs there). The other 39 translated descriptors run in none
of these scenes and stay out of the default build. The default list adds the two stage 04 programs (nine in all).

2026-11-26, macOS arm64, O1, stock recordings `try/scratch/p111/rec_st04a` (flips 2507-2510) and `rec_st04b`
(4000-4002):

| recording | executions compared | 001f runs/resumes | 0027 runs/resumes | replay differences | `CVS2_VU1_DIFF=6` |
|---|---|---|---|---|---|
| rec_st04a | 1,506 (1,107 packets) | 16 / 32 | 106 / 330 | 0 | 9,060 executions, 3,448 changed by mutation, 0 different |
| rec_st04b | 1,089 (798 packets) | 12 / 24 | 93 / 276 | 0 | 6,552 executions, 2,456 changed by mutation, 0 different |

- **Full runs:** P68 2,600 flips state and frame hashes match run_a (465,446 native, 0 stock). st04_N.pad with every
  program native matches the stock-core traced run of the same pad over all 8,000 state flips and frame hashes.

## GS raster runs across CLUT loads (P112)

The GS worker (`gs_worker.h`) passes each run of consecutive draws to `GsRasterBackend::SubmitRun`, which splits
it into hazard-free pieces. A piece with at least 8,192 estimated pixels is drawn on all band threads
(`CVS2_GS_BANDS`, default cores - 3 = 7 here); a smaller one is drawn on the worker alone. Every VU1 kick in the
fight starts with a CLUT load (TEX0 CLD), and a LoadClut ended the run. So each kick's few triangles became their
own run, and 82% of the fight's draws were drawn on one thread. `CVS2_GS_STATS=1` counts this, per 200 fight flips:

| | runs | banded draws | single-thread draws | why runs end |
|---|---|---|---|---|
| before | 45,600 | 73,600 | 324,000 | 98% CLUT load |
| after | 1,100 | 382,000 | 15,000 | |

Changes (output unchanged; `CVS2_GS_JOIN=0` restores the P51 runs):
- **CLUT loads are run items.** `SubmitRun` runs each one at its place in the sequence and keeps a snapshot of the
  512-entry CLUT, and each draw reads the snapshot in force at its position (`t_clut`). A load whose CLUT source
  overlaps memory written earlier in the piece draws the piece first, so the load reads VRAM as in serial order.
- **Flush and TextureFlush no longer end a run.** `GSCpuBackend::Flush` is empty, and TextureFlush only
  invalidates the library's texture page cache, which our draws never read (they sample VRAM directly).
- **Distinct hazard ranges only.** The written/sampled range sets keep one entry per distinct range. Previously
  each draw appended to them, which made the hazard check quadratic in the piece length (about 950 worker samples
  in SubmitRun itself once runs were long).

A worker that waited up to 2 ms to gather larger batches was tried and dropped. It gave no gain: about 50
flips/s with or without it before the CLUT change, and 59.1 with it against 60.9 without after.

2026-11-24, macOS arm64, O1 probe, P68 pad script:

| run | fight flips/s | menus | P68 state + frame hashes |
|---|---|---|---|
| P92 (native VU1) | 49.5 | 58.8 | match |
| CLUT loads in runs | 59.1, 60.9 | 59.0 | match |
| + distinct hazard ranges (default) | 60.2, 60.4 | 58.9 | match |

`sample` (8 s at flip about 1,900, which slows the run) gave these main-thread waits in `GsWorkerBackend::Sync`
(the drain before each flip's present):

| run | main waits on GS | GS worker busy | band threads busy | vu1_run |
|---|---|---|---|---|
| before | 55% | 61% | about 21% each | |
| after | 29% | 51% | about 46% each | 7% |

At about 60 flips/s the fight runs near the NTSC rate; holding it exactly is P94.

## GS GPU backend at 1x: compare mode (P104, done 2026-11-27)

`CVS2_GS_GPU=compare` (off by default) draws every frame a second time on the SDL3 GPU through the renderer HAL
(`port_hal.h`, GS rules) and compares it with the CPU raster. The CPU raster stays the authority: VRAM, readbacks
and the presented picture are unchanged, so the P68 hashes match with the mode off and on. Code: `gs_gpu.cpp/.h`, hooks in
`gs_raster.cpp`; draw conversion shared with `hal_replay` (`port/include/port_gscap_hal.h`).

- **Recording.** Each draw is recorded on the GS worker just before the CPU raster draws it (Submit, or the hazard-free
  piece of a SubmitRun with its CLUT snapshot). Its texture is decoded with the raster's own sampler into a cache keyed
  by TEX0/TEXA/size (+ CLUT contents for indexed formats). Transfers, VRAM writes, clears and draw targets bump a
  generation per 8 KiB page, and a cached texture over a bumped page is decoded again.
- **Drawing.** `Present` (EE thread, worker drained) makes every SDL call. It draws the target most draws went to:
  first its VRAM contents at the frame's first draw, then the draws at scale 1. It reads the result back and compares RGB.
- **Log.** Every `CVS2_GS_GPU_LOG` frames (default 300) a line reports frames compared and exact, draws, off-screen
  draws, feedback draws, points/lines, RGB-different and >8 pixels per frame, max delta, texture decodes and GPU ms.
  `CVS2_GS_GPU_DUMP=<prefix> CVS2_GS_GPU_DUMP_FLIPS=a,b` writes GPU, CPU and diff PNGs, the draw list and the first
  textures. `CVS2_GS_GPU_NOCACHE=1` decodes every draw's texture (cache check).
- **HAL fixes found by it** (`host_hal_batch.c`, `host_gpu_sdl3.c`, `port_hal.h`):
  - TEST.AFAIL FB_ONLY/ZB_ONLY/RGB_ONLY are now two passes: the draw with failing pixels discarded, then the inverted
    alpha test writing only what AFAIL allows. The shader used to discard ZB_ONLY pixels, so the game's Z resets
    between layers (full-screen alpha-0 sprites) never happened, and the fighters' ice reflections covered the HUD.
  - STQ sprites (PRIM FST 0) take texel floor(uv * size) instead of the FST 1/16 snap (`PortHalState.texel_floor`).

2026-11-26, macOS arm64 (Metal), O1 probe, P68 pad (300-frame windows, 640x224 field targets of 143,360 px):

| frames | >8 px per frame (worst) | notes |
|---|---|---|
| title flip 760 | 9 | 38,405 RGB-different, max 114: P83 replay level (6 >8) |
| CRI/ADX logo 300-600 | 6,908 | STQ sprites minified 2:1, see below |
| menus 900-1800 | 36-115 (worst 475) | |
| fight 2100-2600 | 185-208 (worst 562) | was 1,000+ before the AFAIL fix |

Every frame is compared (no off-screen or feedback draws on the display target in P68; one off-screen draw in 900 frames).
Most RGB-different pixels are +1, from GPU blend rounding against the GS floor, the unsupported rule documented in P83.
GPU frame time is 1.3-1.8 ms on average, readback included. Texture decode on the GS worker is 0.8-0.9 ms a frame in the fight.

**STQ sprite texel rounding (step 2, e33c64bc).** The CPU raster computes an STQ sprite's texel as float steps under the
guest's round-toward-zero mode; on arm64 -O2 they are `fdiv` (pixel centre / span), `fmadd` (one rounding for the lerp),
`fdiv` (/ width, sampleTexture's argument), `fmul` (* width) and `fcvtzs`. Where the exact value is a whole texel the
result lands at k or just below it (98% below in `test_hal_rtz`'s exact-boundary cases), so no constant bias fits. The
HAL shader now repeats those steps for `texel_floor` sprites (shader `snap` 2): round toward zero comes from
round-to-nearest with fma error terms (division and product by the sign of an fma residual, the lerp through a TwoSum
chain), each intermediate XORed with a uniform zero so Metal's fast-math cannot fold the error terms away. The per-sprite
unclipped x0, span, u0f and du (and y) are flat vertex attributes computed in `host_gpu_sdl3.c` under the hardware mode
(`port_rtz_hw`), and the vertex s/q is rounded toward zero in `port_gscap_hal.h` (q of magnitude <= 1e-8 as 1, like
`fabsQ`). The C copy of the algorithm (`port/include/port_hal_rtz.h`) matches the hardware mode on 15.3M cases
(`port/tests/test_hal_rtz.c`, in `make -C port test`). The GLSL (Vulkan) copy is kept in step but is not compiled on macOS
(no glslang here); the GL measurement backend has its own shader without `texel_floor`.

2026-11-26 rerun, same pad (O1 probe, HD worker running, so GPU times are not a measurement):

| frames | >8 px per frame, step 1 | step 2 |
|---|---|---|
| 1-300 | 1,414 | 0 (272 of 300 frames exact) |
| CRI/ADX logo 301-600 | 5,775 (worst 6,908) | 2.7 (worst 31); flip 450 pixel-exact |
| title flip 760 | 9 | 9 |
| menus 900-1800 | 36-115 | 30-115 |
| fight 2100-2600 | 185-208 | 185-208; name labels at flip 2500 still 139 |

P68 frame and state hashes match the step-1 reference with the mode off and on.

**GS triangles and CLAMP regions (step 3, a7fa0112).** The menu and fight differences after step 2 were triangles:
the CPU raster covers a pixel when every barycentric weight at its centre is >= -1e-4 (edge centres included, where the
GPU's top-left rule leaves bottom and right edges out), and its texel, Gouraud colour and fog come from a chain of float
steps under round toward zero. GS triangles (rules 1) are now drawn as their pixel bounding box, and the shader (snap 3)
repeats `drawTriangle` per pixel (arm64 -O2: per row `B * (py - fy2)`, per pixel `fmadd`, `* winding`, `* 1/|denom|`,
w2 = (1 - w0) - w1; s, t, q, FST u/v, colour and fog as fma(a2, w2, fma(a0, w0, a1 * w1)) or the Gouraud form, then
truncation). The triangle setup is computed in `host_gpu_sdl3.c` under the hardware mode (`port_rtz_tri_setup`); the
vertex values travel as flat attributes. Depth is written as z2 + (z0 - z2) w0 + (z1 - z2) w1, so a constant Z stays
exact for GEQUAL/GREATER ties (the CPU computes Z in double and truncates). `test_hal_rtz` checks the triangle chain
against the hardware mode on 1.28M pixels.

The last fight cluster was the fighters: 16x8 STQ triangle tiles with GS CLAMP REGION_CLAMP to each tile's texel
rows. A tile's shared edge row samples texel row 64 exactly, which the region clamps to 63 (a transparent texel, so
the stage shows through); the HAL had approximated every region mode as clamp-to-edge. `PortHalState` now carries
WMS/WMT and MINU/MAXU/MINV/MAXV, and the shader wraps texel coordinates like the raster's `wrapCoord` (repeat, clamp,
region clamp, region repeat) for GS draws; rules 0 keeps the sampler.

2026-11-26 rerun, same pad (O1 probe):

| frames | >8 px per frame, step 1 | step 3 |
|---|---|---|
| 1-300 | 1,414 | 0 |
| CRI/ADX logo 301-600 | 5,775 | 0 (max delta 7) |
| title flip 760 | 9 | 0 (max delta 2) |
| menus 900-1800 | 36-115 | 0-1.8 (flip 1300: 0, max delta 2) |
| fight 2100-2600 | 185-208 | 3.4-6.3 (flip 2500: 7) |

That is the P83 replay bound (about 6 px >8 a frame); the remaining RGB-different pixels are mostly +1 from GPU blend
rounding against the GS floor, the unsupported rule documented in P83. P68 frame and state hashes match the step-1
reference with the mode off and on. Every P68 frame is compared (no off-screen or feedback draws on the display
target).

**GPU cost (2026-11-27, quiet machine, load average 2-4, O1 probe, headless).** Compare mode's GPU frame time is
the whole HAL frame on the EE thread at Present: vertex upload, draws, target readback and the fence wait. Texture decode
runs on the GS worker beside the CPU raster.

| run | GPU ms a frame (avg / worst window) | texture decode ms a frame | >8 px a frame |
|---|---|---|---|
| P68 title/logo 1-600 | 1.4-1.6 | 0.07-0.21 | 0 |
| P68 menus 900-1800 | 2.5-2.6 | 0.00-0.15 | 0-1.8 |
| P68 fight 2100-2600 | 3.1 | 0.75-0.86 | 3.4-6.3 |
| P87 st00 C fight 2700-5500 (heaviest stage in P95) | 4.4-5.0 | 0.9 | 10-14 |

Against the P95 profile of the st00 fight, where the EE main thread waits about 6 ms a tick (36% of 16.68 ms) for the
CPU raster workers at Sync and spends about 1.7 ms (10%) in GS present, the GPU draws the same frame in 4.4-5.0 ms
including a readback that a GPU-only backend does not need. One 99.9 ms worst frame in the st00 window 4501-4800 is
unexplained (single frame). The st00 fight is above the P83 bound: isolated single pixels over the stage's lights and
effects (flip 4500: 13 px, max delta 120). That stage set is P142's done_when.

## GS GPU backend at 1x: every stage and mode (P142, done 2026-11-27)

**Inventory.** Each compare-mode log line is followed by an inventory line for the same window: the targets drawn
(`F fbp/fbw/psm` and `Z zbp/psm` with draw counts), draws whose texture covers memory a draw rendered (render to
texture, by source buffer), transfers by direction (host-to-local, local-to-local, local-to-host with bytes) and how many
read rendered memory. Over the nine P87 stage pads (to flip 5500) and the P89 mode pads (arcade to 35,400, survival to
54,000, groove edit to 38,400, training, VS, replay save, replay, colour edit, option, option then VS) the game draws only
the two field buffers F0 and F70 (CT32, FBW 10, 640 wide) and the Z buffer Z140 (Z32), plus 3 boot draws with ZBP 0.
There is no render to texture, no local-to-local and no local-to-host transfer, and no upload over rendered memory. The
off-screen draws compare mode counts (0-6 a run) are draws across a field switch. So the target map, readback and
CPU/GPU coherence work described in P142 has no user in this game; nothing was built for it.

**Integer Z.** The remaining differences after P104 were Z ties: the CPU raster's triangle Z is
`(uint32_t)(z0 w0 + z1 w1 + z2 w2 + 0.5)` in double, and GEQUAL/GREATER compare those integers. At shared edges a
triangle lands at 717.985, stored as 718, and passes against 718 on the CPU but not with a float depth (st07 row 150,
the st05 map, scattered st00 pixels). The shader now writes floor of the exact sum + 0.5 (products split with fma error
terms, TwoSum), times 1 / Z range (`PortHalState.zfmt`); exact while vertex Z is below 2^24 (the largest seen is
9,227,350). Bilinear in the exact modes repeats the raster's `lerpChannel` chain. `test_hal_rtz` checks the integer Z
against the raster's double chain under round toward zero.

2026-11-27, O1 probe, compare mode, every frame compared, no Unimplemented:

| run | frames | >8 px a frame (worst 600-frame window) | max delta |
|---|---|---|---|
| P68 | 2,600 | 0 | 5 |
| P87 st00, st01, st02, st03, st04, st05, st06, st07, st0a (to 5500) | 5,400 each | 0 | 5 |
| arcade | 35,400 | 0 | 6 |
| survival | 54,000 | 0 | 7 |
| groove edit | 38,400 | 3.6 (flips 36001-36600) | 12 |
| training, VS, replay save, replay, colour edit, option, option then VS | 3,600-57,000 | 0 | 2-5 |

The groove edit window has two frames (36424/36425, the groove-point screen after the arcade clear) with about 1,080
px >8: fogged triangles whose blue channel is 11 higher on the GPU (cause UNVERIFIED; a FOGCOL or palette change between
the two frames is the guess). The other RGB-different pixels are the +1 GPU blend rounding documented in P83. P68 frame
and state hashes match with the mode off and on. `CVS2_GS_GPU_DUMP_OVER=N` (with `CVS2_GS_GPU_DUMP_FROM=flip`) dumps the
first four frames with more than N px >8. Replay mode needs the replay-save run's cards (`f_vs_replay_save/mc0`, `mc1`)
copied into the run directory and the probe started there.

## GS GPU backend at render scale N: present from the GPU (P143, done 2026-11-27)

`render_scale` in game.ini (`--render-scale`, default 1) above 1 sets `CVS2_GS_GPU=on CVS2_GS_SCALE=N`: the GS GPU
backend draws every frame on the SDL3 GPU (Metal) and presents it; at 1 the CPU raster presents as before. The probe
takes the same variables (`CVS2_GS_GPU=on` also works at 1x).
- **No CPU drawing.** With `CVS2_GS_GPU=on` the CPU raster skips its draws (`GsRasterBackend::drawPrimitive`); uploads
  and CLUT loads still reach VRAM, which the GPU path decodes textures from. P142 showed the game never reads rendered
  memory back. `CVS2_GS_CPU=1` keeps the CPU drawing too (VRAM frames, frame hashes, verification). Without it the
  state hashes are unchanged (2,600 P68 flips) and the frame hashes differ, since VRAM holds no frame.
- **Fields.** Each drawn field is kept on the GPU per frame buffer (`port_hal_sdl3_store`); the presenter weaves the
  buffer the runtime latched (`srcFbp`), as the CPU weave does. At 1x the P58 weave/adaptive/field modes run as a shader
  (`port_hal_weave_msl`). From 2x the fields are drawn at N x 2N (`PortHalTargetDesc.render_scale_y`), so each covers
  the whole 448N-line frame, and the newest is shown as it is, with no combing. The game draws the same geometry into
  both field buffers (XYOFFSET and vertex y identical across consecutive fields on the logo, menus and fight), so there
  is no half-line offset to restore: the first build shifted every other frame down by half a line and the user saw
  the ADX logo flicker (consecutive 4x logo frames now byte-identical). `deinterlace=weave` still interleaves the two
  buffers by line. Weaving N x N fields instead compressed each field vertically and doubled thin edges. The 1x weave
  parity without CPU drawing is the vsync-tick parity (P58); with the CPU drawing, the CPU weave's.
- **Present.** host_render creates the window's renderer on the GS GPU device (`SDL_CreateGPURenderer`, SDL 3.4) and
  wraps the presented `SDL_GPUTexture` as an `SDL_Texture` (`port_gfx_present_gpu`), so the P99 fit/aspect/filter/vsync
  options apply with no CPU frame copy. Boot frames before the first GS GPU frame come through SDL's own renderer; the
  window then moves to the GPU device. No fence wait when nothing is read back.
- **Shading above 1x.** The exact paths sample at sub-pixel centres (`pos / scale` per axis); at 1x that is the
  raster's pixel centre, so compare mode is unchanged (P68 0 px >8, max delta 2-5). Above 1x the round-toward-zero
  helpers take plain float maths (`CVS2_GS_EXACT=1` keeps them), while the integer triangle Z stays exact because Z ties
  decide layers.
- **fit** (P141, user 2026-11-27) picks the smallest whole N (1-5) whose 448N lines cover the display the window is on
  (`port_gfx_display_lines`; the main display before the window opens) and the presenter shrinks it to fit: 3x on
  1080 lines, 5x on 2160. P143 took the largest N that fits (2x on 1080, 4x on 2160); fractional scales are not built.

2026-11-27, macOS arm64 (Metal), O1 probe, P95 st00 C fight pad, paced (`CVS2_PACE=auto` windowed 960x720 at density
2.0 with host vsync; `CVS2_PACE=guest` headless), load average 2-4:

| run | fight flips/s | headroom a tick (mean sleep) | notes |
|---|---|---|---|
| CPU raster (render_scale 1), headless | 59.94 (one 59.23 window) | 1.0-1.7 ms | P95 live: 1.1-1.8 ms |
| GPU + CPU both drawing (first P143 build), headless | 42 / 38 / 28 at 1x / 2x / 4x | 0 | the GPU frame was added to the CPU raster |
| GPU only, headless | 59.94 at 1x, 2x and 4x | 5.0-5.3 ms | EE thread 1.0 ms a frame on the GPU path |
| GPU only, live window, 1x | 59.94 | 5.7 ms | |
| GPU only, live window, 2x | 59.7-60 (dips to 55-58) | 2.8-4.8 ms | exact shading at 2x |
| GPU only, live window, 4x, exact shading | about 30 in the heavy part | 0 | GPU-bound: 32x the 1x pixels with the RTZ emulation |
| GPU only, live window, 4x, fast shading | 59.94 | 5.6-5.7 ms | worst flip gap in play 18.6 ms, 0 host stalls |

Frames: at 1x the GPU frame equals the CPU frame (P68 flip 1300 byte-identical, others within 94 px from the adaptive
weave on float values); GPU-only 1x and 4x frames are byte-identical to the CPU-drawing runs at the title and fight flips
(menus pair fields by tick parity instead, a half-line difference on still menus). Box-downsampled, a 4x frame differs
from the 1x CPU frame on about 5-6% of pixels by more than 32: edges and sub-pixel texel choices. A 4x fight frame on
each of the nine P87 stages shows stage, fighters, HUD, effects and banners complete. The SPIR-V (Vulkan) weave and
shaders are not built on macOS; there the presenter falls back to the CPU frame.

## 4K render plugin with the original assets (P141)

Plugins are data folders installed and toggled by the launcher (P146), never code (format, paths and precedence in
docs/plugins.md). `cvs2` reads `<save dir>/plugins.json` at start (port/recomp/plugins.cpp, game_config.cpp); the
active render plugin supplies `render_scale` (used when game.ini says `auto`; game.ini writes `auto` for 1) and the
texture filter, passed to the GS GPU backend as `CVS2_GS_TEXFILTER`. `--plugins off` skips plugins once, `--plugins
list` prints them; game.log names each plugin decision and where the render scale came from. The 4K plugin
(`cvs2-4k-upscale`) sets `fit`, 2D `nearest`, 3D `bilinear` (1.0.0 had 2D `scale4x`). The probe never reads plugins, so the P68 run
is the vanilla reference: 2,600 state flips and frame hashes match run_a after P141.

- **Classes** (gs_gpu.cpp `record`): 2D = GS sprites, FST triangles and STQ triangles with one q on all three
  vertices; 3D = the rest. The first build split by PRIM alone and missed the fighters: they are STQ triangle strips
  at constant q (st00 fight: about 8 GS sprite draws a frame against about 2,000 triangles).
- **Scale2x at decode**: the decoded RGBA (already per CLUT) is upscaled once or twice (`Tex::k`), uploaded at k x
  the GS size, and sampled nearest at `wrap(texel) + sub-texel` (`wp0 = tex_scale` in the fragment uniforms); GS
  size, wrap modes and texel maths stay those of the GS texture. Every size the backend derives from a texture
  (STQ sprite setup, triangle setup) must use the GS size: the first build took the upscaled width there and the HUD
  name labels showed the whole font page.
- **Present mode only**: compare mode (`CVS2_GS_GPU=compare`) ignores the filters, so the 1x compare stays exact.
- **2D default (user, 2026-11-27)**: the user compared live at 3x and chose `nearest` for 2D: double Scale2x did not
  look good, and `bilinear` smeared the fighters and opened gaps at sprite edges (the 2D sprites are 16 x 16 cells in
  the SS cache pages, and bilinear samples across cell edges into neighbouring cells or transparent texels).
  Plugin 1.1.0 ships 2D `nearest`, 3D `bilinear`; the other modes stay available (`CVS2_GS_TEXFILTER`).

2026-11-27, macOS arm64 (Metal), O1 probe, 4x, headless paced (`CVS2_PACE=guest`), `port/recomp/sweep/st00_C.pad`
to flip 6000, load average about 3 (user active), one probe at a time:

| run | fight flips/s | mean sleep a tick | late ticks (of ~6,000) | decode + upscale a frame | GPU frame avg |
|---|---|---|---|---|---|
| 4x, filters native | 59.94 | 4.8-5.1 ms | 47 | 0.93-0.97 ms decode | 1.0 ms |
| 4x, plugin 1.0.0 (2D scale4x, 3D bilinear) | 59.94 | 3.6-3.8 ms | 517 (worst 23.5 ms late) | 1.9-2.0 ms (of which upscale 1.0) | 1.7 ms |

The fight decodes about 4.7 new textures a frame (fighter animation pages, at most 256 x 256), each upscaled to
1024 x 1024. 4x frames with the plugin's filters on the P68 menus (mode select, character select) and fight and on
all nine P87 stages (`sweep/st*.pad`, flip 4000) show stage, fighters, HUD, effects and banners complete with the
palettes intact (K-Groove rage tint included).

## HD texture packs in the GS GPU backend (P114, P144)

texpack.cpp loads the active texture pack (`CVS2_TEXPACK`, set by the player from the enabled texture-pack plugin;
format, index and matching in docs/plugins.md). `GsGpuShadow::applyPack` (gs_gpu.cpp) runs on each texture decode in
present mode: it finds pack tiles in the texture's palette indices and builds the scale x texture (`Tex::k`) the P141
upscale path already draws. `GsRasterBackend::decodeIndices` / `clutColour` give the indices and the live CLUT
colours. png_read.cpp decodes pack PNGs (zlib, no third-party decoder).

2026-11-27, macOS arm64, O1 probe, 4x, `sprite=scale4x,poly=bilinear`:
- **Matching**: the real pack (assets/hd/pack, 1,200 keys) draws HD menus, character select, portraits and the P68
  glacier stage; 0 fallbacks. A test pack (`tools/hd_test_pack.py`, Ryu and Kyo sets, stage, HUD and effect
  textures: 7,422 keys, 27,556 tiles) substitutes every fighter cell in the st00 fight; with the 2D filter at
  nearest the substituted cells are smooth and the rest square. The K-Groove rage tint (st05) shows on substituted
  Kyo cells (palettes live). A mixed pack (every third file missing) falls back per cell (48,204 tile fallbacks a
  log window) with no holes.
- **P68**: 2,600 state flips and frame hashes match run_a with no pack, the real pack and a wrong-game pack.
- **Cost** (st00 C fight to flip 6000, headless paced, one probe at a time):

| pack | fight flips/s | mean sleep a tick | late ticks | pack ms a frame | process peak |
|---|---|---|---|---|---|
| none | 59.94 | 3.4-3.8 ms | 536 | 0 | |
| real (63 images decoded, 213 MiB cache) | 59.2-59.9 | 2.5-2.6 ms | 1,297 (worst 88 ms) | 1.3 | 660 MiB |
| test (1,218 images, 37 MiB cache) | 59.0-60.0 | 2.3 ms | 1,401 (worst 44 ms) | 1.6-1.7 | 557 MiB |

The dips are first decodes on the GS thread: a 1024 x 1024 pack PNG takes about 16 ms to decode.

## Native matched bodies in the fight (P85)

Route step after P68: matched C replaces recompiled bodies only where pointer-safe. `tools/recomp_native_bodies.py`
reads the fight coverage (`recomp_boot_coverage.py --from-flip 1773 --json`) and checks each matched body twice:
- **Machine code** (ELF, mipsel objdump): a leaf (no jal/jalr/break/syscall or jump table), no `$gp`, no COP1/COP2
  (native float code would not round like the EE, P07), every load or store based on `$sp` or on a register derived
  only from a pointer parameter, no such pointer stored or returned in v0.
- **C**: the definition is extracted from `src/<tu>.c` and compiled alone with the TU's includes against a
  guest-layout `plw.h`, where every pointer member is `u32`. All 262 `PLW_CHECK` offset asserts pass on the
  64-bit host, while the original header fails 21. The object may define only the body and its wrapper and may
  reference nothing (`nm -u` empty), which catches globals, TU statics and tail calls.

v0 follows the machine code: a body whose C returns a value but which never writes v0 (`pl_at_mv_x`) is bound as
void, and a `void` body that writes v0 is rejected. The first P85 shadow run caught this: v0 differed on 3 calls
while RAM was identical. A generated C wrapper maps pointer arguments to rdram + guest address. In
`port/recomp/native_bodies.cpp` a null or non-RAM pointer argument goes to the recompiled body.
`tools/recomp_build.py` compiles that file with the generated table and links the objects listed in
`port/build/native-bodies/objects.txt`; only that file and the objects rebuild.

```
python3 tools/recomp_boot_coverage.py try/scratch/p68/cov_a.log --from-flip 1773 --json > try/scratch/p68/fight_cov.json
python3 tools/recomp_native_bodies.py --coverage try/scratch/p68/fight_cov.json --out port/build/native-bodies
make -C port/recomp OPT=1 all
CVS2_NATIVE_CHECK=16 python3 port/tools/determinism.py record --pad port/recomp/p68_fight.pad \
  --out try/scratch/p85/check2 --stop-flip 2600 --seconds 500
CVS2_NATIVE_BODIES=1 python3 port/tools/determinism.py record --pad port/recomp/p68_fight.pad \
  --out try/scratch/p85/native2 --stop-flip 2600 --seconds 400
python3 port/tools/determinism.py compare --frames try/scratch/p68/run_a try/scratch/p85/native2
```

`CVS2_NATIVE_BODIES=1` binds the bodies after the HLE overrides. `CVS2_NATIVE_CHECK=<n>` runs the recompiled
body on guest RAM and the native body on a copy for the first n calls of each body. It compares all RAM, except the
4 KB stack window below `$sp`, plus v0, and keeps the recompiled result. Without either variable nothing is bound.

2026-11-23 (macOS arm64, O1): of 375 matched fight bodies, **36 are bound (590 guest instructions)**: blocking_ck,
jd_ck, pl_atck_ck, Set_Interface_Type, oshi_set, CS_key_repeat, pl_at_mv_x, pl_walk_ck, pl_sit_ck, dist_init,
pl_fdash_ck, pl_bdash_ck, pl_rate_add_x, pl_rate_add_y, pl_com_clr, move1_exit_set, cancel_time_set, pl_turn_ck,
land_pos_set, at_shl_ck, check_until, st05_00_move, joke_ck, pl_screen_ck, pl_r_check, pl_type_changer,
yoke_checker, _isdip, fog_move, pit01_mv01, pit01_mv02_00, nfReload_Init, FontPutSysExit, pl_swalk_ck, water_sd_ck,
score_set. Rejected: call 149, gp 84, mem-not-arg 29, fpu-vu 23, jumptable 18, void-but-sets-v0 15,
c-references 10, no-c-definition 6, c-compile 3, returns-pointer-type 1, more-than-4-args 1.

Results: the shadow check (16 calls each) reached all 36 bodies with 0 RAM or v0 differences. Two native-only runs
and the check run matched run_a over all 2,600 flips of state and frame hashes, with about 61,000 native calls per
run. `fog_move` always fell back, because its pointer argument is never in RAM. The check compares RAM and v0
only. Caller-saved registers such as a0-a3, v1 and t* keep whatever the native code leaves, so a caller that
reads a leftover register (a live-arg site, port/LIVE_ARGS_REVIEW.md) is covered only by the whole-run hashes.

## Regenerating the PS2Recomp output (P32)
`python3 tools/recomp_regen.py` (add `--force` to redo) runs analyzer, pass 1, `recomp_cfg.py` and pass 2 from
build/SLUS_202.46.elf into port/build/recomp-gen/out2 (about 11 s, 14,277 functions, 0 errors; stubs 365 -> 376, skip 353).
`make -C port/recomp all` uses that folder by default (`GENERATED=` overrides). The first build after regenerating
recompiles every body (about 43 min at -j8, 483% CPU); objects are reused until sources change.
Verified 2026-11-06: probe links (12,915 bodies, 14 forwarders) and, with scripted Cross presses, passes the memory-card
prompt to the Groove Point ranking attract screen (flip 900).

Disc ELF input (P98, 2026-11-24): `--elf disc/SLUS_202.46` regenerates from the retail ELF, which is what
`tools/build_game.py` uses (port/README.md "Build the game from your disc"). The retail ELF keeps its linker
relocations (`.relmain`, SHT_REL). Through them ps2_recomp turned every call to an SDK or libc name (memset 254 bodies,
strlen 239, sprintf 124, sceGsSyncV, sceDmaSend, sceGsResetGraph ...; 541 bodies) into a direct `ps2_stubs::` call,
which bypasses runtime dispatch and therefore our HLE overrides. The ninja-built ELF has no relocation sections, so
there these calls dispatch through the runtime. `renamed_elf` now retypes SHT_REL/SHT_RELA headers to an unused
LOUSER type; loaded bytes are unchanged and the ninja-ELF output is unaffected. Compared with a fresh regen from the
ninja ELF (same day), all 13,907 functions below 0x36B080 that both routes generate are the same code once comments,
trailing alignment nops (the ninja ELF's symbol sizes include padding) and names are ignored: local names differ
(`Check_InputLever` against `Check_InputLever_0032DF60`), addresses do not. The ninja route has 21 more entries,
all analyzer `sub_*` functions at alignment padding.

## Complete game dispatch table (P86)

The build now links every generated function below the game-code end at
`0x36B080`, excluding the nine existing HLE direct-call boundaries. Those nine
remain lookup forwarders so direct generated calls reach the installed host
overrides. The analyzer's 353 generated entries at or above `0x36B080` are
data misidentified as code and stay out of the link. `tools/recomp_closure.py`
still reports observed direct and indirect coverage; it does not select build
inputs. The O1 link has **13,915 guest bodies plus nine HLE forwarders**
(13,924 generated addresses below the cutoff), compared with 13,232 bodies
and nine forwarders in the previous P85/P96 closure link. The old closure
omitted 794 below-cutoff bodies and included 111 above-cutoff analyzer entries.

On macOS arm64, adding the 794 bodies to an existing O1 object build took
154.6 s to compile and 1.7 s each to link the probe and game. A warm rebuild
took 2.6 s to check/compile and 1.7/1.6 s to link. The O1 probe is 53.8 MiB.
`CVS2_PROBE_DISPATCH_TEST=0x2f6b04` calls a harmless generated NOP body outside
the old closure; it returned with PC `0x2F6B08`. A fresh P68 2,600-flip run
matched `try/scratch/p68/run_a` in every state and frame hash. All measurements
use the local PS2Recomp runtime without edits.

## Frame rate (P34)
`make -C port/recomp all OPT=1` (or `python3 tools/recomp_build.py --opt 1 --generated ...`) compiles the generated
code at -O1 into port/build/recomp-O1 (24 min at -j8 against 43 min for -O0; probe 52 MB against 145 MB).
Same scripted headless run, flips per second: -O0 about 16.4, -O1 about 41 (flips 295/622/951/1279 at t+16..40 s).
At -O0 the Ps2* register helpers (`static inline`, not inlined) took 38% of busy samples; at -O1 they are gone and
the PS2Recomp IOP scheduler (beginNextReady, nextWakeCycle: 49%) and the software GS WritePixel (20%) dominate.

Tip: the runtime logs every sceSifSetDma to stderr (PS2X_ENABLE_AGRESSIVE_LOGS=ON in the local PS2Recomp cache);
`2>/dev/null` keeps the probe's own stdout lines readable. If the picture freezes the probe prints
`[probe] STALL: flips stuck ...` with every EE thread's pc/ra after 3 s (P35).

## Idle vsync wait (P93) and no IOP modules (P109)

Two overrides in `init_thunks.cpp`, both through PS2Recomp's public API (the library is unedited):

- **Vsync wait.** Every flFlip 0x1358F0 polls GS CSR VSINT at 0x1359D4..0x1359F8. Each pass charges the EE
  scheduler 32 cycles and steps the IOP a few cycles. The flFlip override records the vsync tick on entry.
  flPS2DmaWait 0x123EA0 (return 0x135908) posts a no-op `Dmac` event, so the spin's first checkpoint
  returns to the dispatcher at 0x1359D4. The override of that slot then calls `eeWaitVSyncTicks(1, 0x1359D4)`
  when VSINT is clear, no VBlank has happened since flFlip entry, and no other EE thread is Ready (the spin
  would starve it). The scheduler idles and charges the cycles up to the VBlank deadline in one step.
  `on_flip_post` still runs before VBlankStart is processed, as it did at the spin's deadline checkpoint.
  A rare earlier spin at 0x135940 (flPs2State+0x40 0x45EE10 set) is left as it is.
  `CVS2_IDLE_VSYNC=0` keeps the spin; `CVS2_IDLE_VSYNC_LOG=1` counts waits and the reason for each kept spin.
  In the P68 loop 2,399 of 2,411 counted flips waited (none kept).
- **No IOP modules (P109).** The game loads ten IRX modules before the first flip (SIO2MAN, PADMAN, MCMAN,
  MCSERV, LIBSD, MODHSYN, MODMIDI, MODMSIN, TSNDDRV, CRI_ADXI). Its pad, memory-card, disc and SIF calls are
  PS2Recomp host handlers (scePad*, sceMc*, sceCd*, sceSif* stubs) and the sound driver is our HLE (P05), so
  no module is used after boot, yet the IOP scheduler rescans every module thread at each EE checkpoint.
  The sceSifLoadModule 0x10B930 wrapper gives eight of them a fresh positive id without loading the image.
  Boot needs the other two: CRI's DTX_Init 0x2F92D8 (library asm) waits for the CRI_ADXI server, which runs
  on LIBSD (with nothing loaded the boot hangs there, 0 flips). Those two load and are stopped at flip 1 with
  `stopIopModule`, which ends their threads and RPC servers. The IOP is then left with 0 modules, 0 threads
  and 0 RPC servers. When the sound HLE is not bound (`CVS2_SOUND=0`, player `--audio off`) the sound
  modules load and stay. `CVS2_IOP_MODULES=all` loads and keeps every module as before.

2026-11-24, macOS arm64, O1 probe, P68 pad script (flips/s from the probe's per-second log; fight = flips 1800-2600):

| Run | menus | fight | P68 state + frame hashes | IOP share of fight main thread |
|---|---|---|---|---|
| before | 43.4 | 29.3 | match | 30% (1,071 / 3,522 samples) |
| idle vsync wait | 59.1 | 35.0 | match | |
| + six sound modules stopped at flip 1 (P93 interim) | 58.8 | 38.0 | match | 23% (798 / 3,432) |
| + all ten stopped at flip 1 (P93 diagnostic) | 59.0 | 41.4 | match | 16% (479 / 3,042), 4 threads left |
| no IOP modules (default, P109) | 58.8 | 46.9 | match | 4.7% (148 / 3,164), 0 threads |
| both off (`CVS2_IDLE_VSYNC=0 CVS2_IOP_MODULES=all`) | 42.7 | 28.2 | match | |

Menus are held at the 60 Hz vsync pace. In the fight the main thread is busy for the whole 8 s `sample` (EE-bound).
What is left of the IOP is `runCycles` at every EE checkpoint with nothing to run (timer and callback service
checks). About 60% of the main thread is now the VU1 path under sceDmaSend (P91/P92).

Card and boot checks with no modules (P109): from an empty `PORT_SAVE_DIR` the probe answered the create prompt
(pad script `700:80:4,740:4000:4`, Left then Cross) and wrote `mc0/BASLUS-20246SYS` (system file and icons);
a relaunch with that folder skipped the prompt and was at the title attract by flip 720. The player `cvs2`
(`--audio on`) boots past flip 700 with the same module log. `CVS2_SOUND=0` reaches flip 2600; its
`missing or duplicate flip 623` trace error and `title not reached` also occur with both P93 and P109 off.
Live pads with real controllers have not been checked by hand with no modules loaded (P108); scripted
input goes through the same scePadRead wrapper.


## Frame pacing (P94)

PS2Recomp's EeScheduler holds each VBlank to a host deadline with a fixed 16,667 us period (60.00 Hz) chained
from boot, so it cannot run at the NTSC field rate and runs missed ticks back to back after a slow stretch.
`port/recomp/frame_pacing.cpp` (our code; the library is unedited) sleeps in the guest VBlank handler override
0x1357C0 until `t0 + (tick - k0) / hz`. That period is never shorter than the library's, so only this deadline waits.

- **Rate.** A wrapper on sceGsResetGraph 0x1001A8 records interlace (a1) and omode (a2). flInitialize calls it
  at 0x135298/0x1352B0 with interlace 1 and omode 2 (NTSC), so the guest rate is 60000/1001 = 59.94 Hz (logged as
  `[pace] guest display mode NTSC ...`). The PAL and progressive rates in the table are PCSX2's values, UNVERIFIED.
- **Display lock (user decision 2026-11-24).** With a window, `CVS2_PACE=auto` (default) paces at the display's
  refresh rate when it is within 0.1 Hz of the guest rate: on a 60.00 Hz display the game runs 0.1% fast and
  every refresh gets a new frame. Other displays (and headless runs) pace at the guest rate. `CVS2_PACE=guest`
  forces 59.94, `CVS2_PACE=<hz>` a fixed rate, `CVS2_PACE=0` turns pacing off (library 60.00 Hz pacing only).
- **No skipped logic.** When a tick is more than two periods late, t0 is rebased, so the game slows down instead
  of catching up in a burst. Every flip is presented.
- **Host vsync.** host_render.c turns on SDL renderer vsync (`PORT_VSYNC=0` turns it off).
- **Logs.** `CVS2_PACE_LOG=1` prints a line every 600 ticks: ticks/s, flips/s, sleeps, late ticks, rebases,
  mean sleep (headroom) and worst lateness. `PORT_SND_STATS=1` (host_snd.c) prints every 10 s: the device pull
  rate, the level band against the previous window's rate, the longest callback gap, and late callbacks (gap over
  twice the device buffer plus 5 ms).

2026-11-24, macOS arm64, O1 probe, P68 pad script:

| Run | result |
|---|---|
| headless record, 2,600 flips | P68 state + frame hashes match run_a; paced at 59.94; menus 57.7, fight 60.2 flips/s (1 s samples) |
| windowed, 60.00 Hz display, 660 s | locked to 60.0000 Hz at tick 60; 10 s windows 60.00 when the host keeps up, 55-59.5 under load (82 rebases) |
| windowed fight, 240 s, vsync on / off | same pattern both ways; mean sleep 1-3 ms a tick (fight is near the budget); load average 8.5 -> 14.7 from other sessions |
| audio, all live runs | device 47,988.5 frames/s, level band within about -300..+470 frames (buffer 1,024), max gap 23.9 ms, 0 late callbacks |

In menus, flips run below ticks/s during loads (frames that take two vsyncs), as they did before pacing.

## Full speed acceptance (P95)

**Flip gaps.** With `CVS2_PACE_LOG=1`, each 600-tick pace line is followed by a flip-gap line, sampled at VBlank:
- the worst host time between new flips;
- how many flips came more than one period after their guest time (host gap > (guest ticks + 1) periods: a host stall);
- the worst guest ticks between flips;
- how many flips took more than two ticks (the game's own pauses: the fight load is 29-44 ticks with no flip, as on the PS2).

Each line gives the window and the totals since the first flip.

**Three-round match pad.** `python3 tools/recomp_sweep_pads.py --out F.pad --match STAGE GROOVE ROUND2 ROUND3` writes one
VS single match. Round 1 is the P87 fight input: P1 attacks, and P2 walks in and attacks in the defence cycles. In round 2
the roles swap (ports swapped, Left/Right mirrored), so P2 takes it. Round 3 is P1 again. ROUND2/ROUND3 are the flips
where each round's input starts. Read them from a first run: in the state trace, both PLW hashes stay frozen between
rounds. st00 C: round 1 times out at about 7842 (frozen 7885-7981), so the pad uses 8100 and 13250.

**Heaviest stage.** All nine P87 pads were run paced (`CVS2_PACE=guest CVS2_PACE_LOG=1`, headless, to flip 5500) on a
quiet machine (load average 3.4-7.5). The mean sleep per tick in the fight windows is the pacer's headroom:

| pad | headroom mean / min (ms a tick) | notes |
|---|---|---|
| st00_C festival | 1.80 / 1.36 | least headroom, no host stalls |
| st01_A Chinese hall | 2.36 / 1.56 | 4 rebases, single 35-48 ms frames |
| st04_N London bus | 2.65 / 1.79 | 5 rebases, single 34-37 ms frames |
| st06_C | 3.02 / 2.57 | |
| st03_S | 3.67 / 3.29 | |
| st07_A | 3.79 / 3.29 | |
| st05_K | 3.91 / 3.30 | |
| st02_P | 3.94 / 3.49 | |
| st0a_P | 5.09 / 4.67 | |

An unpaced run (`CVS2_PACE=0`) cannot rank stages: PS2Recomp's own 60.00 Hz deadline still caps every run, and a
neighbouring HD pipeline worker (load average above 20) made an earlier unpaced and paced sweep worthless. Measure only
on a quiet machine.

**Live match.** 2026-11-26, macOS arm64 (this Mac), O1 probe, windowed 960x720 with present (HiDPI, linear), host vsync on,
`CVS2_PACE=auto`. The display rate was not within 0.1 Hz of the guest rate, so the pacer held 59.94 Hz. Pad: st00 C, three
rounds (`port/recomp/sweep/match_st00_C.pad`), 19,500 flips, load average 5.0-5.1:

- All three rounds were played: round ends at about flip 7877, 13245 and 18545, fight over at 18863. No STALL, no Unimplemented.
- Every 10 s fight window ran at 59.94 flips/s, except two at 59.63 and 59.70. In each of those, one tick was 35-36 ms
  late, and the pacer rebased instead of catching up (rebases 2 -> 4 over the fight).
- Worst flip gap in play: 33.2 ms, under two vsyncs (33.37 ms). 0 host stalls in play. The only "over" counts are at the
  round loads: one at the 43-tick load into round 2, plus 2 in the menus.
- Mean headroom in the fight was 1.1-1.8 ms a tick. That is 89-93% of the 16.68 ms budget.
- With the counters on, the P68 record matches run_a (2,600 state flips, frame hashes).

**Profile.** `sample` of the st00 fight, 10 s, headless, paced (5,503 samples a thread):

| EE main thread | share |
|---|---|
| waiting for the GS raster workers at the flip (`GsWorkerBackend::Sync` in `latchHostPresentationFrame`) | 36% |
| GS present (`GsWorkerBackend::Present` / `GSCpuBackend::Present`) | 10% |
| sceDmaSend -> VIF1 -> native VU1 (P92) | 16% (13% VU1 code) |
| game draw code (`draw_game` stage + cockpit models, `draw_work_stack`) | about 10% |
| IOP `runCycles` | 6% |

The seven GS raster workers were each 55-63% busy: `writePixel`, `sampleTexture`, `lookupClut`, `drawTriangle`.
The CPU GS raster is the remaining cost on the critical path. P104 (GS draws through the HAL GPU) removes it, so no
further ticket was filed.

## Field weave and deinterlace (P58)
`weave_fields()` in probe.cpp interleaves the latest field of each parity (224 -> 448 lines). In the fight each
flip is one guest vsync, and the weave parity equals the vsync-tick parity on all 3,953 gated fight flips
(GS CSR FIELD reads 0 at flip time, so it cannot be used). Combing in motion therefore comes from real motion
between fields, not from mispairing. Motion-adaptive deinterlace: an older-field pixel outside the newer
field's neighbouring lines (+-24 per channel) is replaced by their average; still areas keep the weave.
`CVS2_DEINT=0` = plain weave (gated md5 503b9100...; adaptive gated md5 d46aef73...), `CVS2_WEAVE=0` = one field.
Live fight speed (2026-11-09 recording, 21 flips/s vs 30 gated): main thread ~99% busy, ~57% of it in the
library VU1 interpreter under sceDmaSend (P49), ~28% guest EE, ~6% IOP, ~4% present.

## Sound (P05)
port/recomp/sound_hle.cpp replaces the game's sound driver layer (the 26 sd*N entry points 0x3045B0..0x304F10 plus
adxf_open_ck 0x305AC0, asm TU sceusbkbsetreadmode) with port/shims/host_snd.c: Tamsoft SE packs, voice packs and ADX BGM
are decoded from the disc AFS files and mixed to SDL audio. Guest globals the original bodies read (s8): CS_Pause_Work
0x517AD0, player_work+0x1/+0x5D1, stage_type 0x3F2564. The probe sets PORT_DISC_DIR=<cd root>/PS2 and
PORT_ELF=<cd root>/SLUS_202.46 when unset. CVS2_SOUND=0 keeps the guest bodies (no sound); PORT_HEADLESS=1 opens no
audio device. stderr logs `[snd]` lines for init, voice loads and BGM starts; CVS2_SOUND_LOG=1 also logs every sdRequestN (code, id, flip). The guest still runs its own
ps2Tamsnd*/ps2Criadx* init against the unbound IOP RPC (harmless).

### Audio completeness (P101)

Tools:
- `CVS2_SND_CAPTURE=<file>` with `PORT_HEADLESS=1` (as `determinism.py record` sets): the probe renders the mixer once
  per flip into raw 48 kHz stereo s16le (800.8 frames a flip, 59.94 flips/s). The same pad gives the same bytes
  (two runs equal over their shared 1,940 flips). With an audio device open the device owns the mixer: no capture.
- `CVS2_SOUND_LOG=1` now also prints `[snd] miss code C id I slot S: no pack|no record|no seq` when a request
  finds nothing to play (checked: `SE=0x70:0` on `snd_test` reports "no pack").
- Scratch helpers (not tools): `try/scratch/p101/bgm_loop.c` (loop points of every AFS00 track with the port's
  decoder and mixer), `try/scratch/p101/pcm_windows.py` (RMS and max |L-R| of a capture over flip windows).

**Sound test** (OPTION -> SOUND OPTION -> SOUND TEST; Right steps the list, Cross plays, Cross again stops; input
after a stop is ignored for a short time, 110 flips was enough). The list has 29 entries, each played 150 flips and
stopped (`try/scratch/p101/st_all.pad`, capture st_all3.pcm): every entry starts its BGM, plays at RMS 2,079-9,493
and is digitally silent after the stop.

| list order | BGM id | sound test name |
|---|---|---|
| 1 | 12 | OPENING |
| 2 | 13 | GROOVE SELECT |
| 3 | 14 | PLAYER SELECT |
| 4 | 15 | PLAYER SELECT |
| 5 | 16 | RATIO SELECT |
| 6 | 17 | VS. |
| 7 | 0 | Location is Aomori |
| 8 | 1 | Location is Shanghai |
| 9 | 2 | Location is Nairobi |
| 10 | 3 | Location is Kinderdijk |
| 11 | 4 | Location is London |
| 12 | 5 | Location is Barentsburg |
| 13 | 6 | Location is New York |
| 14 | 7 | Location is Osaka |
| 15 | 11 | Theme of Training Stage |
| 16 | 18 | WIN |
| 17 | 19 | WIN |
| 18 | 20 | WIN |
| 19 | 21 | WIN |
| 20 | 28 | WIN noise |
| 21 | 26 | HERE COMES |
| 22 | 27 | HERE COMES |
| 23 | 22 | CONTINUE |
| 24 | 23 | NAME ENTRY |
| 25 | 24 | GAME OVER |
| 26 | 25 | RANKING (also the title screen) |
| 27 | 29 | MODE SELECT |
| 28 | 34 | ENDING |
| 29 | 36 | STAFF ROLL |

Not in the sound test, started by the game in the P87/P89/P111 runs: 8 (arcade, flip 18693, before the boss),
30 (arcade 14298), 31 (arcade 17966), 35 (arcade 19650, boss), 9, 10 and 37 (survival, flips 50524-52550).
Never started in any recorded run: **32 and 33** (scene UNVERIFIED; stages 8/9 are locked in VS, P129). Their
loop and decode check passes like the others.

**Loops** (`bgm_loop`, all 38 AFS00 tracks, 48 kHz stereo): 31 tracks loop over the whole track (loop start 0, loop
end = last sample + 1 from the v3 header); the join pcm[end-1] -> pcm[0] is below the track's own 99.9th-percentile
step on every one, and the mixer output at the loop end equals sample 0. Seven are one-shots with no loop
(the voice ends): 12 OPENING, 24 GAME OVER, 26/27 HERE COMES, 28 WIN noise, 30, 36 STAFF ROLL (189.5 s).

**Options** (SOUND OPTION: AUDIO STEREO/MONO, BGM ON/OFF, SE ON/OFF; there is no volume setting), each a VS fight
after `modes/option_then_vs.pad` with the sound page changed, against the unchanged pad:
- MONO: L and R differ by up to 24,554 before the change and are identical (max |L-R| 0) after it, in menus and
  in the fight (`try/scratch/p101/opt_mono.pad`).
- BGM OFF: no BGM starts after it (the baseline starts 15 PLAYER SELECT, 17 VS. and stage 0).
- SE OFF: the game sends no sdRequestN after it (baseline: 45 menu, 5 stage/announcer, 2 voice requests).
- Inputs on the page need about 45 flips after it opens (Right at flip 1790 was ignored, 1810 took).

**Voices and effects** (`CVS2_SOUND_LOG=1`): the arcade run (36,000 flips, every opponent, boss, ending, staff
roll, name entry) and sweep pads st00_C and st03_S make 1,325 requests (0x11 system 773, 0x22 stage/announcer 37,
0x33/0x34 P1 voice 267, 0x44 P2 voice 248): **0 misses**. No `[snd]` or `tmsnd` error in any of the 81 P87/P89/P111
probe logs; their only sound lines besides BGM/voice loads are the guest's own CRI/IOP driver messages (harmless,
above). P68 2,600 flips state and frame hashes match run_a with these changes.

The window has no "mute when unfocused" setting (game.ini keys, P99), so there is nothing to check for it.

**By ear** (2026-11-26, the user): a windowed probe run of `modes/arcade.pad` with sound (one-hit aid, menus, about
14 fights, boss, ending, staff roll, name entry, ranking) sounded right, including after switching the output
device mid-run (SDL3 default-device stream, `SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK`, follows the system default).
