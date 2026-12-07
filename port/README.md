# port/ — host-build scaffold

Compiles the already-matched game C in `../src` (read-only) for a host compiler against shim
implementations of the PS2 library surface, then reports which symbols are still missing.
Nothing here touches `src/`, `include/`, `tools/`, `try/am/` or the ninja build.

```
cd port && make          # build shims, compile game TUs, write build/port_report.txt
make stubs               # regenerate shims/stubs_*.c + include/ps2_shims.h from tools/symbols.txt
PORT_TRACE_STUBS=1 ...   # (at runtime) log first call to each no-op stub
```
Needs clang (Apple clang works) and python3.

## Layout
- `tools/symbols.txt`: the library boundary (from the port-readiness survey, READINESS.md, section 1): CRI ADX (21),
  flib (77), Tamsoft snd, ADX glue, sd*N sound driver (24), kernel, sceCd/Dma/Gs/Mc/Pad/UsbKb/Vu0/Sif,
  Com* modem, libgcc softfloat helpers, plus `[host*]` groups (libc/libm names the host runtime supplies).
  `name:r` sets the return type (i/v/f/d/p); a trailing `*` means a hand-written body in `shims/host_impl.c`.
- `tools/gen_stubs.py`: generates `shims/stubs_<group>.c` (no-op, return 0) and `include/ps2_shims.h`.
- `shims/host_math.c`: flib Math group (flmat*/flvec*/projection/viewport + scalar helpers; conventions in FLIB.md).
- `shims/host_impl.c`: real bodies: flMemcpy/flMemset, timing via
  gettimeofday, CreateSema, strupr/__assert, softfloat helpers (fptosi, dpmul, _dpfle...).
- `shims/host_mem.c`: flib Memory group (frame heap flAllocMemory/S + flGetFrame/flReleaseFrame, system memory
  handles, 2x 512 KB TmpBuff). `port_mem_init(size)` resizes the heap (default 0x1700000 on first use).
- `shims/host_time.c`: 60 Hz vsync pacing (`sceGsSyncV`, `sceGsSyncVCallback`, `ADXM_WaitVsync`),
  `sceCdReadClock`/`flMISCGetDate` from the host clock. 
- `shims/host_pad.c`: libpad (`scePadRead` 0x79 DualShock2 buffer, state/mode queries, `scePadSetActDirect`
  -> SDL rumble) fed by SDL2 controllers + keyboard (arrows, Z/X/C/A, S/D/Q/W, Enter, RShift). Built with
  SDL when `sdl2-config` is found. Test hooks `port_pad_test_state`/`port_pad_test_raw` override
  scePadGetState / the scePadRead buffer.
- `shims/host_paddec.c`: flib pad decode (tarPADInit/tarPADRead/PADRead_for_PS2 -> `tarpad_root`, port state
  machine, flupdate_pad_*, padconf_setup_depth); layouts in `include/port_pad.h` and FLIB.md "Pad decode".
- `shims/host_file.c`: CRI ADXF over `$PORT_DISC_DIR` (default `disc/PS2`) AFS archives (partition n =
  `AFS0n.AFS` unless rebound by `ADXF_LoadPartitionNw`; synchronous reads, 2048-byte sectors);
  `sceOpen/Lseek/Write/Close` to host paths (`host0:` as-is, `cdrom0:\X;1` under the disc dir);
  `sceMc*` to `$PORT_SAVE_DIR/mc<port>/` (default `save`), async calls complete at once and report via `sceMcSync`.
- `shims/host_iso.c` (P97): ISO 9660 lookups in the user's disc image (`port_iso_find`); with `PORT_DISC_IMAGE`
  set the disc dir defaults to `iso:/PS2` and `port_disc_fopen` opens `iso:/` paths at the file's offset in the image.
  Test: `tests/test_host_iso.c` (synthetic image; `PORT_REAL_ISO=IMAGE` checks the real one).
- `shims/host_mcglue.c`: flib memcard glue (ps2McModuleInit no-op, ps2McInit, ps2McSync retry/poll over `Ps2_card_work`,
  layout in `include/port_mc.h`); the ps2Mc* per-call wrappers are game code (pshl15).
- `shims/host_render.c`: flib render state/frame (flSet/GetRenderState globals, flClear/flFlip on a host RGBA frame
  buffer presented with SDL2, flInitialize, flBegin/EndRender, clear colour, display offset); `PORT_HEADLESS=1` = no window.
- `shims/host_tex.c`: flib texture/palette handles (flTexture/flPalette tables, create-from-memory/context, lock/unlock,
  release, reload) with linear host pixels, plus the Conv4to32/Conv8to32 GS swizzles; layouts in `include/port_gfx.h`.
- `shims/host_draw.c`: flib 2D draw path (flps0F00 textured sprite, flps0D00 flat sprite, flps0600 textured triangle)
  rasterised into the host frame from the linear texture/palette pixels with MODULATE and the GS ALPHA blend chosen by
  flSystemRenderOperation (`port_alpha_reg`); flPS2ConvColor/ConvScreenF*; flpsAddQueue drops raw packets. FLIB.md "Draw path".
- `shims/host_motion.c`: flib hierarchy/init-motion-set handles (flCreateInitMotionSetHandle, flGetHierarchy*, plmatInvert);
  node layout in `include/port_motion.h`, FLIB.md "Hierarchy and motion sets". Also the AHI builders (plAHI*, plCreateInitMotionSetFromAHI). Test:
  `tests/test_host_motion.c`; real data: `make motiontest` (tools/motion_test.c + motion_ref.py, all 42 AHI entries).
- `tests/test_host_gfx.c` (`make test`): drawn quads (CT32/T8/T4 sprites, flipped UVs, display offset, opaque/blend/
  additive flat sprites, triangles with a shared edge), swizzles (permutation, column table, page tiling), sizes/VRAM blocks, handle
  lifecycle + lock, render-state bits, clear/flip/TmpBuff swap (headless).
- `tests/test_host_pad.c` (`make test`): synthetic 0x79 buffers -> tarpad_root (settle, edges, pressure threshold,
  opposing directions, sticks + dead zone, disconnect), flpad edges/hold counters.
- `tests/test_host_math.c` (`make test`): flib math vs hand-computed results.
- `tests/test_host_io.c` (`make test`): AFS reads, save round-trip, GetDir, fileio, memcard glue (round-trip, retries, bad port), pad buffer, RTC, flib memory (alignment, frame release, TmpBuff flush).
  `PORT_REAL_DISC=../disc/PS2 ./build/test_host_io` also compares AFS01 entry 0 with the real disc.
- Native slice (`make slicetest`): `src/dm.c` damage path built for the 64-bit host and run on the ELF's
  `atck_level_tbl` (`tests/slice_dm.c`); shadow headers from `tools/host_headers.py` (PLW offset map for
  M2C_FIELD), asm-hole traps from `tools/hole_stubs.py`, trimmed 0-arg calls fixed by `tools/live_args.py`
  (live $a0), host bodies for small asm holes in `game/` (weak). Also `dm_data_set` end to end, including the weak host `no_guard_set` reaction body (3,550 checks, including weak dizzy/combo and difficulty eligibility bodies; matched hit-voice bodies from `src/pl_2BD270.c`, observed through `port_sd_request_hook`).
  Live-argument audit: `LIVE_ARGS_REVIEW.md`. `make nativeall` snapshots tracked TUs once and fails on compile errors:
  native compile of all 570 TUs. READINESS.md section 6.
- `tools/port_report.py`: compiles each TU, collects symbols with `nm`, writes the report.

## How the game build works
- Game TUs are compiled with `--target=i686-unknown-linux-gnu -ffreestanding`: `include/plw.h`
  static-asserts 4-byte pointers (structs keep PS2 layout), so a 64-bit host compile fails. The objects
  are 32-bit ELF; they are checked symbolically, not linked into an executable. A runnable port needs
  a 32-bit target (Linux i686 / -m32) or pointer-width cleanup in the structs.
- `INCLUDE_ASM` expands to nothing, so only matched C functions are compiled. Anything a matched
  function calls that is still asm shows up as undefined.

## Report sections (build/port_report.txt)
1. Unmatched asm called from matched C, sorted by number of calling TUs: the port blocker list.
2. Library functions (type:func in config/symbol_addrs.txt) with no shim: add them to symbols.txt.
3. Data/unknown: globals still in asm/data (e.g. `Sys`), or functions in TUs that failed to compile.
4. Shim names now also defined by game C: game wins; drop the shim once that function is trusted.
5. TUs that fail to compile on clang (MWCC-only quirks).

First run (2026-10-15): 568/570 TUs compile, 5357 matched C functions, 8409 still INCLUDE_ASM;
2914 undefined after shims = 1141 unmatched-asm functions + 0 unshimmed lib functions + 1773 data.

## Build the game from your disc (P204)
The game is built from your own Capcom vs. SNK 2 disc image (SLUS-20246, NTSC-U), so it can never be shipped.
One command, from the repository root:
```bash
python3 tools/build_game.py --iso "PATH/TO/your disc.iso"
```
1. Checks the setup and names what to install if anything is missing: the newlib submodule (`git submodule update
   --init port/third_party/newlib`), `brew install pkg-config sdl3 emscripten wabt`, clang and make (Xcode command
   line tools), `bsdtar` (shipped with macOS) and, on macOS, tauri-cli for the app. No disc, MW compiler or splat:
   which data words are pointers comes from config/guest_pointers.txt (P217).
2. With `--iso`, checks the image's ELF: SHA-256 (`ELF_SHA256` in the script) and SHA-1 from config/cvs2.yaml. Another
   disc or region stops here. Nothing is extracted.
3. Only with `--matching` (decompilation work): extracts the ISO into `disc/`, then `configure.py` (splat) and `ninja`,
   the byte-identical matching build in `build/`, ending with tools/check.py OK. This also needs the venv with splat
   (`python3 -m venv .venv && .venv/bin/pip install -r requirements.txt`), all submodules, the MW PS2 compiler in
   `tools/compilers/mwcps2-2.4-001213/`, wibo in `tools/bin/` (NOTES.md "Compiler") and `brew install ninja
   mipsel-linux-gnu-binutils`.
4. `make -C port bootslice-native` into `port/build/game/wasm` and `port/build/game/native`: every game TU as
   wasm32, translated to C by wasm2c and built for this host with SDL3.
5. On macOS `make -C port app`: `build/app/CvS2.app`, the launcher with the game inside (docs/native-port.md
   "macOS app and launcher"). `--no-app` skips it.
6. Prints how to play: open the app, or run `port/build/game/native/boot_slice --disc "your disc.iso"` (player
   mode, docs/native-port.md "Native player config and reports").

Re-running the command (with or without `--iso`) keeps extracted files whose size matches, lets ninja skip what is
built and skips the native game while it is newer than every file in src/, include/, config/, port/{shims,tools,
game,include} and build/SLUS_202.46.map (`--rebuild` forces it). `--disc DIR` reads another extracted folder (linked
as `disc/`, which the matching build reads) and `--out DIR` moves the native build. It refuses to rebuild while
that game binary is running. `port/build/game` is separate from the developer builds in try/scratch.

Verified 2026-12-06 (macOS arm64) from a fresh clone in a folder with a space in its name, with only the compiler,
wibo, the venv and the submodules added (no disc/, asm/, build/ or PS2Recomp): the ISO extracted 39 files, splat
and ninja ended with check OK (about 2.5 min), the native game built in about 3 min and CvS2.app followed; a second
run finished in 3 s. That binary passed `make -C port playertest` and the strict P68 comparison against
try/parity_baseline/p68 (13,000 of 13,000 fields, 74 sound requests and 5 BGM starts equal).

## Build Systems (Makefile & CMake)
- **Makefile**: Legacy Unix makefile for fast local iterations on macOS/Linux: `make -C port test`.
- **CMake**: Cross-platform build configured in `port/CMakeLists.txt` for macOS, Linux, and Windows:
  ```bash
  cmake -B port/build -S port -DPORT_HEADLESS=1
  cmake --build port/build
  ctest --test-dir port/build --output-on-failure
  ```
- **CI & Disc Data Scope**: GitHub Actions workflow `.github/workflows/port-ci.yml` runs test builds and executes the 12 unit tests across `macos-latest`, `ubuntu-22.04`, and `windows-latest`.
  - **No Disc Data Required**: All 12 unit tests in `ctest` (`test_host_iso`, `test_host_io`, `test_host_math`, `test_host_pad`, `test_host_gfx`, `test_host_hal`, `test_host_ss`, `test_host_motion`, `test_host_clay`, `test_host_snd`, `test_host_parse`, `test_host_asset` with generated fixtures) execute in headless mode without disc files.
  - **Local-Only Disc Tests**: `motiontest` (AHI posing across AFS02), `PORT_REAL_DISC=../disc/PS2` in `test_host_io`, and `slicetest` (relying on local disc ELF) require a local disc rip and are documented as local-only developer tests.

## Limits
- Native source port: plan in docs/native-port.md. `make bootslice-wasm` / `boottest-wasm` build every game TU as wasm32 (Emscripten, node) and run the cold boot to the title entry.
- flFlip opens an SDL2 window and presents the frame buffer; the 2D flps* primitives draw into it, but their game
  callers (cpSprPut, FontPut, ...) are still asm, and models need the clay/AddMatrix pipeline (FLIB.md step 8). Sound (sd*N, ADXT_*) is still stubbed.
- Prototypes in ps2_shims.h are unprototyped `()` so they never clash with m2c declarations;
  argument types are not checked.
- Calls made only from asm are not visible, so the list grows as more functions are matched.
- `FLIB.md`: survey of the fl* middleware layer (groups, decompiled status, shim order).

## Platform layer: patterns from other ports (P29, 2026-11-06)

Read from source (GitHub, 2026-11-06), not memory:
- **sm64ex** (`src/pc/platform.c`, `src/pc/fs/fs.c`): the save/config dir is `SDL_GetPrefPath("", "sm64ex")` with an mkdir check; without SDL it falls back to `"."`. No per-OS branches for the write path. `--savepath` overrides it (`.` = cwd, `!` = exe dir). Directory listing is plain `dirent` with an `#ifdef _WIN32` `<direct.h>` include (mingw-style), so it does not avoid POSIX dirent either.
- **Zelda64Recomp** (`src/main/main.cpp`, `src/main/support.cpp`): SDL2 for window/audio/input; per-OS `#ifdef` only for window-handle and Metal, bundle path (`support_apple.mm`), Flatpak `/app/bin`; NFD for file dialogs; `std::filesystem` (C++). README documents saves under `%LOCALAPPDATA%`, `~/.config`, `~/Library/Application Support`, plus a `portable.txt` mode. Not read: where `get_app_folder_path` is defined.
- **PS2Recomp (ran-j)**: runtime README names no windowing/audio/save-path layer (GS/VU/file are stubs); CMake, MSVC-tested; Vita build uses SDL2 + raylib. Nothing to copy for the platform layer.

Takeaways: (1) both working ports lean on SDL for per-user dirs and windowing rather than hand-rolled OS code; (2) none solves directory listing portably beyond mingw/`std::filesystem`; (3) a portable/`--savepath` override is common.

Recommendation: keep `include/port_os.h` as the headless-test fallback (no SDL). When `PORT_HAVE_SDL` is set, take the save dir from `SDL_GetPrefPath` (with `PORT_SAVE_DIR` still overriding) and keep the existing disc dir override. Use `std::filesystem`-style or SDL enumeration for `sceMcGetDir` only if the shim moves to C++; otherwise keep `dirent` (mingw provides it). SDL3 vs SDL2: Makefile uses sdl2-config; the in-app pad_smoke linked SDL3 locally, so decide the version in the follow-up.

Implemented (P30): `port_save_dir()` in `shims/host_file.c` resolves `PORT_SAVE_DIR`, else an existing `./save` or `./portable.txt` (local saves), else `SDL_GetPrefPath("", "cvs2")` when built with `PORT_HAVE_SDL` (macOS `~/Library/Application Support/cvs2`), else `./save`. SDL version: the shims use the SDL2 API. On this machine `sdl2-config` is `sdl2-compat` (SDL2 API over SDL3), which is why `libSDL3` appears at run time; no SDL3 API migration is planned. `sceMcGetDir` keeps `dirent` (mingw provides it).
