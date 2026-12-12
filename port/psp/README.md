# Capcom vs. SNK 2 — PSP Port (`port/psp`)

Relocatable PSP PRX (`EBOOT.PBP`, `MEMSIZE=1`, `PSP_HEAP_SIZE_KB(-1024)`), compiled as MIPS o32 Allegrex via Homebrew LLVM `clang` + PSPSDK `psp-gcc`, with `0` disc bytes in the binary (`port_guest_image` is `.bss` loaded at runtime from `SLUS_202.46`).

## Models

Every PSP with custom firmware runs the same `EBOOT.PBP`, and PPSSPP too. It picks a memory profile at boot ("PSP-1000" below): `psp2000+` on a PSP-2000 or later (the 64 MB models), `psp1000` on a PSP-1000 (32 MB), which turns on the PSP-1000 alternatives (spare and volatile memory, sprite sets without a copy, the analog nub as a d-pad). Checked on real hardware: a PSP-2003 (all modes, sleep and wake, saves) and a PSP-1000 (arcade, 3-on-3, sleep and autosave; the nine-stage VS sweep at the 2003's speed, P242). Released for both models in psp-v0.2.0.

## Build & Run (PPSSPP)

```bash
cmake -S port/psp -B build/port-psp -DCMAKE_TOOLCHAIN_FILE=port/cmake/psp-clang.cmake
cmake --build build/port-psp
python3 -m unittest port/psp/tools/test_psp_build.py

# Headless PPSSPP run (stages EBOOT.PBP + env.txt into ~/.config/ppsspp/PSP/GAME/cvs2/)
port/psp/tools/run_ppsspp.sh cvs2 build/port-psp/EBOOT.PBP <env_file> cvs2_psp.log <out_log> '\[host\] done rc=' 120
```

Optional CMake flag: `-DCVS2_PSP_HEAPMAP=ON` enables `psp_heapmap.c` (`malloc`/`calloc`/`realloc`/`memalign`/`free` caller tracking, disabled by default for 0 `.bss` overhead).

Optional runtime env vars (`env.txt`):
- `FRAMES=<N>` / `PORT_BOOT_FRAMES=<N>`
- `PORT_BOOT_PAST_TITLE=1`
- `PORT_BOOT_PAD=...` or `PORT_BOOT_PAD_FILE=ms0:/PSP/GAME/cvs2/pad.txt`
- `PORT_BOOT_ONE_HP=p1|p2|both`, `PORT_BOOT_FULL_HP=p1|p2|both`
- `PSP_FLFMS_KB=<KB>`, `PSP_TMPBUFF_KB=<KB>` (override right-sized defaults)

## Handheld UX & Settings (`P179`)

On first run, `psp_settings.c` creates `settings.txt` next to `EBOOT.PBP` (`PSP/GAME/CVS2/settings.txt`):
- `screen=stretch|fit` (default `stretch`)
- `widescreen=on|off` (default `on`, also for an older `settings.txt` without the line): with `screen=stretch` the 16:9 picture of the desktop port (854x448 on 480x272, right shapes, more of the stage; docs/native-port.md "Widescreen"); `off` pulls the 4:3 picture wide. `screen=fit` is 4:3 with black sides whatever it says. Scripted runs draw the pulled picture, as their baselines, unless `WIDESCREEN=1` in `env.txt`.
  Cost, late frames of 3,600 over the VS sweep pads off -> on (about 21 of them before the fight in every run; 0 audio underruns), 2026-12-12: PSP-2003 London 29 -> 29, Shanghai 31 -> 53, ice 26 -> 27, festival 26 -> 30, desert 25 -> 26, windmills 25 -> 26, rooftop 24 -> 27, arena 24 -> 24, training 23 -> 24 (GameTrans +1.0 to +2.2 ms); PSP-1000 within 3 of these but Shanghai 30 -> 50.
- `color=32|16` (default `32`, `GU_PSM_8888` vs `GU_PSM_5650`)
- `unlock=stock|all` (default `stock`; `all` enables Shin Akuma, Ultimate Rugal, EX characters, and stages 8–9 via `psp_1p_init()`)
- `buttons=stock|l_3p_r_3k|l_3k_r_3p|l_3p|r_3p|l_3k|r_3k` (default `stock`; maps L/R triggers to 3P/3K macros)
- `log=off|on` (default `off`: no `cvs2_psp.log`, and old ones are removed, unless the game exits with an error; crash reports are written all the same; `on` writes it and prints on screen). `LOG=1` in `env.txt` writes it in play whatever the setting; scripted and headless runs always log.
- `crash_prx=off|on` (default `off`: the game never writes `cvs2exc.prx`, and removes one left in the game folder; `on` writes and loads it, so CPU crashes are reported and freeze reports say where each thread is). A `settings.txt` from before this setting needs the line added.
- `run_txt=off|on` (default `off`: the game never writes `cvs2_run.txt`, and removes one left in the game folder; `on` keeps it while the game runs, so a session that just stopped is reported at the next start). An older `settings.txt` needs the line added.
- `nub=auto|on|off` (default `auto`: on for the PSP-1000): the analog nub moves like the d-pad, in eight directions; a pressed d-pad wins.
- `dpad_fix=off|on` (default `off`, every model; add the line to an older `settings.txt`): for a d-pad that skips its down diagonals. When down and left or right follow each other within 6 frames, the first frame of the second is sent as the diagonal, and an attack pressed on that frame comes one frame later. Measured 2026-12-11 with `PAD_LOG`: on the user's PSP-1000 none of 27 fireballs had a diagonal (1-3 neutral frames instead); on the PSP-2003 57 of 59 did.
- `L+R+Select` switches widescreen (or stretch) and fit in play. `pad_deadzone` does nothing (`psp_pad_analog` has no caller). `PAD_LOG=1` in `env.txt` writes `cvs2_pad.txt` at the end of a live run: frames per direction, and for each attack press the directions before it (numpad digits x frames, `n` = from the nub) and the vblanks lost so far. Scripted runs ignore `settings.txt` unless `SETTINGS=1`.
- CONTROLLER SETTINGS (Options and the pause menu, `psp_keycfg.c`) shows player 1 only: the face buttons, `R` (the game's R1, H punch) and `L` (R2, H kick). L1, L2 and VIBRATE are hidden.
- `VS MODE` and `REPLAY` are greyed out (`psp_1p.c`): one pad, and only VS MODE records replays.
  The d-pad moves are our own there, so every open mode can be reached, and the menu's layers are 6 times as far apart
  (the 16-bit depth buffer).

## Saves (`P226`)

In play, saves are the system's own: `ms0:/PSP/SAVEDATA/CVS2PSP00SYS` (options, records, unlocks, edits). The screens are the desktop ones (`port/shims/host_save.c`, `host_options.c`); `psp_saveui.c` is the storage and `psp_save.c` drives `sceUtilitySavedata`.
- **Boot** loads the system data with no window. With none there the game asks "Create save data?" (`host_save.c` `create_ask`): YES writes it, NO keeps saves in memory until the game closes and asks again next time. Old `save/` card files are not imported.
- **Autosave** runs in the background, a step a frame: the new image to `DATA.BAK` (thread), the utility's AUTOSAVE, `DATA.BAK` removed. An equal image is not written again. A `DATA.BAK` found at boot means a save was cut short, and is used. A failed save is tried again every 5 s, 5 times, and at the next autosave. The power switch waits for a save (`sceKernelPowerLock`), and so does HOME -> Exit.
- **Unreadable system data** is copied to `DATA.BAD` / `PARAM.BAD` in the slot before a fresh save replaces it.
- **No replays.** The list dialogs (`psp_saveui_dialog_start`) have no caller now; RESET SAVE DATA still removes `RD0`-`RD9` slots of earlier builds.
- `DATA.BIN` is 16 bytes longer than the data (encrypted, seen in PPSSPP): only the utility can read it.
- All utility calls are made with no GE list open (the flip, `psp_gu_2d_overlay`); after a dialog textures and models upload again.
- Pad-script and state-hash runs keep the PS2 card files in `<game folder>/save` (`PORT_SAVE_FLOW=desktop` or `card` in `env.txt` overrides). `PORT_SAVE_LOG=1` logs each load and save with the options block.
- Checked in PPSSPP only: the prompt (YES and NO), reload, reset, a cut-short save, damaged data, a failing write.

## Parity Suite (`P22`)

```bash
port/psp/tools/psp_parity.sh           # all 12 targets vs try/parity_baseline/
port/psp/tools/psp_parity.sh --list    # title p68 training color_edit option option_then_vs vs vs_replay_save replay arcade survival groove_edit
```

## Release Packaging & EBOOT Builder (`P181`, `P182`)

Release base EBOOTs are built with `-DCVS2_RELEASE=ON` so `0` disc bytes or XMB assets are embedded, and verified with `port/psp/tools/check_release_eboot.py` (checks `ICON0.PNG`, `ICON1.PMF`, `PIC0.PNG`, `PIC1.PNG`, `SND0.AT3`, and `DATA.PSAR` are empty).

**No disc or matching build needed (`P220`).** `psp_build.py` takes the pointer words from `config/guest_pointers.txt` (P217) and `config/psp_pointers.txt`: the 329 words the PSP relocates besides the "data" ones, and 11 it does not (addresses only). `python3 port/psp/tools/psp_pointers.py update` writes the second list; each build checks both against the matching build where there is one. A clean checkout needs the newlib submodule (`git submodule update --init port/third_party/newlib`), Homebrew LLVM and pspdev. The same commit and toolchain give the same EBOOT from any folder; another LLVM or pspdev version may not. `.github/workflows/psp-release.yml` follows this (manual runs only: `gh workflow run psp-release.yml --ref main` gives the packages as artifacts; `--ref <tag>` also drafts a release for that tag). It has not run yet; the same steps built the release EBOOT in a clean worktree on 2026-12-09.

- **Python packer (`P181`)**: `port/psp/pack/psp_pack.py` validates `/SLUS_202.46` from the player's own PS2 disc image (`.iso`, `.bin`/`.cue`, `.cso`/`.zso`, `.zip`), packs `DATA.PSAR`, embeds XMB art (`port/psp/tools/xmb_art.py`), and optionally encodes `SND0.AT3` using `cvs2-snd0` (`port/psp/snd0/`).
- **Go EBOOT Builder & Release Archives (`P182`)**: `port/psp/builder/` provides a standalone cross-platform GUI/CLI builder (`CvS2 EBOOT Builder`) with no Python dependency. `port/psp/release/package.sh <VER> <BASE_EBOOT> <OUTDIR>` (or `port/psp/release/draft.sh [VER]` for a local end-to-end build into `private/release-drafts/`) generates `windows.zip`, `macos.zip`, `linux-x64.tar.gz`, `linux-arm64.tar.gz`, `pypack.zip`, and `SHA256SUMS` with the app icon from `docs/images/app-icon.png` (`macicon`, `winres`).

## Profiling, Hardware Debug & Hot-Code Ordering (`P180`)

- **Frame profiler**: set `PROFILE=1` in `env.txt` (`psp_prof.c`) to log per-stage frame timings every 300 frames.
- **Crash reports (`P226`)**: `cvs2_crash.txt` in the game folder, whatever `log=` says. `host/psp_crash.c` (user mode, a report thread of its own) writes one for a CPU exception (registers, return addresses on the stack, last 4 KB of log, every thread, GE registers; then a screen, X exits), for a freeze (no game frame for 15 s; the game is left running; or at once when HOME, Exit finds it stuck for 3 s, which then ends it) and, at the next start, for a session that just stopped (`cvs2_run.txt`, written at each change of scene, is still there; `run_txt=on` in `settings.txt` only). Exceptions and thread positions need `crash_prx=on` in `settings.txt` (scripted runs: `SETTINGS=1` too), for `cvs2exc.prx` (`port/psp/exc/`, kernel mode): the EBOOT carries it, writes it to the game folder and loads it through kubridge; under `host0:` PSPLink's handler is used instead.
  - `python3 port/psp/tools/crash_report.py cvs2_crash.txt [ELF]` names the addresses; the ELF must be that build's `cvs2_psp.elf`, so keep it with each packed EBOOT.
  - Tests, in `env.txt`: `CRASHTEST=700` (with `THREAD=1`: off the main thread), `FREEZETEST=700` (game frame; with `HOME_EXIT=1` HOME, Exit follows by itself). PPSSPP has no exceptions: there `CRASHTEST` only checks the writing. On a PSP-2003 under ARK-4 `CRASHTEST` gives a full report (2026-12-08); the handler must go on as PSPLink's does (the thread's kernel stack and a system call context in its control block: a stack of its own hung the PSP). `FREEZETEST` is UNVERIFIED there. If it hangs, bars at the top of the screen say how far it got: red = caught, yellow = interrupts on.
- **Hot-routine link ordering**: `port/psp/tools/hot_order.py <ELF> <HOT.TXT...> -o port/psp/hot_order.ld` ranks called functions from `-DCVS2_PSP_HOTPROF=ON` runs so hot `.text.<name>` sections are packed first.
- **Real PSP over USB (PSPLink)**: `port/psp/tools/psplink.sh host` starts `usbhostfs_pc` on `build/psplink/host`; `port/psp/tools/psplink.sh run` launches `build/port-psp/cvs2_psp.prx`.

## P14 PRX Image Trim & RAM Budget (PSP-2000+, `MEMSIZE=1`)

### PRX Section Trim (`cvs2_psp.prx`)
- Avoided `--gc-sections` (which would strip symbol-aliased EE data).
- Replaced `host_clay.c` (`static FLClay clay[0x400]`, 2,804 KB `.bss`) with `psp_clay.c` (on-demand `FLClay*` array, 4 KB `.bss`) and excluded `host_hal_batch.c` (256 KB `.bss`) and other desktop-only shims.
- **`.bss`**: `0x522148` (5,382,472 B / 5.13 MB) -> `0x232198` (2,302,360 B / 2.20 MB), saving **2.93 MB**.
- **`.text`**: `0x278DB0` -> `0x2742F8` (-18.9 KB).
- **Loaded PRX image** (`[mem] prx image`): **4,917 KB** (`.text` 2,518 KB, `.rodata` 145 KB, `.data` 4 KB, `.bss` 2,248 KB).
- **Boot contiguous malloc heap** (`psp_largest_malloc_kb()`): **50,816–51,008 KB** (~49.6–49.8 MB), kernel free **764 KB** (largest 512 KB).

### Right-Sized Defaults (`psp_memprofile.c`)
- **`flFMS` frame heap**: **12,288 KB (12 MB)** (down from PS2's `0x1700000` = 23,552 KB / 23 MB; gives >2.4 MB margin above the 9,813 KB peak).
- **`TmpBuff`**: **2x 64 KB (128 KB)** (down from 2x 512 KB = 1,024 KB; 0 B used by host render path).
- Total saved vs Pass 1 defaults: **12,160 KB (~11.9 MB)** returned to the PSP-2000+ user heap.

### Pass 2 Measured High-Water Marks (`MEMSIZE=1`, `0` OOMs across all runs)

| Run | Frames | `flFMS` bottom/top/written | Handles live/peak (bytes) | `clay` / `tex` / `pal` peak | Arena floor (`flFMS`+handles+clay) | Malloc in use | Min largest free block |
|---|---|---|---|---|---|---|---|
| Title cold boot | 701 | 9,747 / 0 / 4,928 KB | 119 / 120 (1,473 KB) | 99 (271 KB) / 9 / 9 | 11,491 KB | 15,583 KB | **35,520 KB** (34.7 MB) |
| P68 3v3 fight | 2,600 | 9,762 / 0 / 7,328 KB | 686 / 686 (5,338 KB) | 480 (1,314 KB) / 131 / 65 | 16,414 KB | 21,200 KB | **29,888 KB** (29.2 MB) |
| VS 3v3 match | 14,400 | 9,785 / 0 / 7,908 KB | 144 / 606 (5,335 KB) | 402 (1,100 KB) / 17 / 12 | 16,220 KB | 15,790 KB | **30,080 KB** (29.4 MB) |
| Arcade multi-fight | 10,000 | 9,813 / 0 / 9,000 KB | 684 / 684 (5,653 KB) | 480 (1,314 KB) / 133 / 67 | 16,780 KB | 21,641 KB | **29,440 KB** (28.8 MB) |

### PSP-1000 (P234, P233; arcade runs on the PSP-1000)
Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. PSP-1000 support is a set of alternatives (P233, P235-P241), one switch each in `psp_memprofile.c` `switches[]`, on by default only in the `psp1000` profile. One becomes the 2000+ default only if the A/B below shows no degradation on the PSP-2003.

- **Profile**: `psp1000` when the boot heap is under 32 MB, else `psp2000+`; `PSP_PROFILE=1000|2000` in `env.txt` forces one. `PSP_HEAP_CAP_KB=17024` holds a bigger PSP (or PPSSPP) to the PSP-1000's boot heap, which then picks `psp1000`. `PSP_SW_<NAME>=0|1` forces one switch. The log prints `[mem] switch` and `[mem] profile` lines.
- **Switches**: `LAZY_FB`: the CPU frame and Z buffers are made on first use (`port_cpu_fb_lazy`, `host_render.c` / `host_draw.c`). The GE draws on the PSP, so they are never made: 2x 1,120 KB. `VOL_TEX` (P233, PSP-1000 only by the user's choice): the texture caches (`psp_tex_ge` RAM copies, `psp_gpu_bridge` staging) allocate from the volatile memory (`psp_vol_alloc`, the heap when it is full or given back); before a save or a sleep they are dropped (`psp_vol_drop_caches`) and made again on the next draw. PPSSPP capped to 17,024 KB: the 10,000-frame arcade run completes, pool peak 2,858 KB, no heap fallback. PSP-1000 (2026-12-10): the first fight starts (pool 2,323 KB) and plays past frame 1,800, then runs out at an 822 KB handle with 3,861 KB of handles live; about 1-1.5 MB still short. With the sound packs in the pool too (`psp_snd_drop_pool` / `psp_snd_reload_dropped`: dropped before a save or sleep, read from the disc again a frame after): several arcade fights play, handles reach 5,071 KB, the pool fills (4,077 KB, then 57,930 allocations fall back to the heap) and the run slows (GameTrans 22 ms, 1,574 late frames by flip 7,200) until a handle OOM near flip 7,200. Then RAM copies of textures not drawn for 240 frames are freed (`trim_stale_ram` in `psp_tex_ge.c`, VOL_TEX only; the slot is left dirty and converted again on its next bind): **the 10,000-frame arcade run completes on the PSP-1000** (no OOM, 0 audio underruns; handles 5,102 KB, clay 1,062 KB, pool peak 3,888 KB, 3,163 heap fallbacks, 52 copies freed). GameTrans 11.1 ms (flExecuteClay 5.1); late frames per 300 mostly 0-13, spikes of 22, 45 and 30 (flips 5,400, 8,100, 8,400; loads between fights UNVERIFIED).
  `SPARE_RAM` (P233, `psp_spare.c`): system memory handles go first into user RAM that sat unused: the widest hole between the symbols the port uses in `port_guest_image` (the PS2's `flPS2Clay`, 409 KB; `guest_gap` in `psp_build.py`) and 420 KB of the user partition outside newlib's heap. A 3v3 ran out at frame 2,067 in the user's hands (handles 5,260 KB) and at 1,769 from `p68_fight.pad` with `TWO_PADS=1`; with `SPARE_RAM` the same script plays 3,000 frames on the PSP-1000 (handles 5,338 KB, 829 KB of spare used, smallest largest-free block 256 KB, 0 underruns). `SS_SHARE` (P233, `host_ss.c`): a fighter's sprite set (about 1 MB a side) is drawn from the loaded file in `flFMS`, not from a copy; the 3v3 script then ends with 2,304 KB free at the least, and the user played a 3v3 with a sleep and an autosave (2026-12-11). On the desktop the file stayed equal to the copy through the arcade and VS mode pads.
- **PSP-1000 measured** (PSPLink, 2026-12-10): partition 2 (user) 24,576 KB, partition 5 (volatile, 0x08400000) 4,096 KB free. PRX image 5,958 KB (`.bss` 3,056 KB); largest malloc block at boot **17,024 KB**. Before P234 it aborted at boot (12 MB `flFMS` plus both CPU buffers). With the `psp1000` profile the title, menus and character select run; the first arcade fight runs out (`flPS2GetSystemMemoryHandle`, 2,076 KB of handles live). PPSSPP capped to 17,024 KB fails the same way (a 1.2 MB sprite set).
- **`flFMS`** (`FMS_LOG=1` logs each block of 32 KB or more and, at the end, how much of it was written; the heap starts zeroed) is the game's own layout, `CS_System_Init` (`src/flcreatetexturefrommemory.c`): `RAM_KEEP_WORK` 512 KB (392 written), `RAM_FREE_WORK` 8,192 KB (5,592 written, highest 7,964), `RAM_NEC_FONT` 960 KB (768 written, highest 960), `RAM_COM_EFCT` 64 KB, and 81 KB more (PPSSPP arcade, 10,000 frames). Only ~230 KB at the end of the free work is never touched, so `flFMS` is 10,240 KB in the `psp1000` profile (9,751 KB in use from the title on).
- **Handles** (`FMS_LOG=1` also prints `[handles]` per calling function; same run, peak 4,777 KB at once): `flCreateSSHandle` (character sprite sets) up to 2,241 KB in 2, `flCreateTextureFromMemory` 1,280 KB, `flCreateTextureFromTIM2_2` 1,232 KB, `flCreateTextureHandle` 768 KB, `flCreateClayHandle` 374 KB, TmpBuff 128 KB.
- **Port side at the PSP-1000's first fight** (`-DCVS2_PSP_HEAPMAP=ON`, dumped at abort; caller minus the printed `psp_heapmap_dump` address plus its ELF address, then `llvm-symbolizer`): GE texture copies in RAM (`psp_tex_ge_bind_tex`) 1,792 KB, clay 966 KB, sound banks (`pack_load_afs`) 924 KB, `port_gpu_texture` 576 KB, `psp_tex_ge_init` tables 528 KB.
- **Volatile memory** (P233, `psp_vol.c`; `VOL_PROBE=1|2` in `env.txt`, PSP-1000 from the Memory Stick, 2026-12-10): `sceKernelVolatileMemTryLock` gives 4,096 KB at `0x08400000` in user mode. Held: the power switch is refused (`[power] flags 800010e3`, the PSP stays awake) and every savedata call fails (`ffffffff`). Released before `sceUtilitySavedataInitStart` and taken back when the dialog ends: saves work; the utility writes 39 of 64 64 KB blocks loading and 8 saving. Unlocked inside the power callback: the game froze and a second flick crashed the PSP. Unlocked by the main thread in `psp_power_tick` once audio and GE are quiet, then `scePowerRequestSuspend()`: sleeps on the first flick and wakes; all 64 blocks are changed by the sleep. So only data that can be rebuilt goes there, and it is given back before every save and every sleep.
- **A/B check** before a switch becomes the 2000+ default, on the PSP-2003 with the switch off and then forced on (`PSP_SW_<NAME>=1`): late frames per 300 over the nine-stage VS sweep (`sweep.pad`) and Survival London (`PROFILE=1`); load times (title to fight, KO to next round); audio underruns; sleep and wake mid-fight; an autosave and the save dialog; `SHOT_AT` pictures at the same frames. Every figure equal or better, and the pictures equal or the differences accepted by the user.

## Real PSP-2003 Hardware Profile (`P180`, USB PSPLink)
- **Current (2026-12-07, `74066b03`, 32-bit colour, frames read back and looked at).** The older figures below were taken while the 3D stage drew black; don't compare with them.
  - p68 fight: `GameTrans` 9.2 ms a frame (`flExecuteClay` 4.5) with the extra debug counters on; was 11-12.
  - Nine stages, VS from the sweep pads (2,700-3,600 flips), `GameTrans` ms / late frames in 300, audio (1.5-1.7 ms a fill) not included: festival (st00) 10.3-10.7 / 2-3; Shanghai (st01) 12.1-12.5 / 9-12; desert (st02) 8.4-8.6 / 2-3; windmills (st03) 8.3-8.6 / 2; London (st04) 9.8-10.5 / 4-5; ice (st05) 8.4-8.6 / 2; st06 6.4-6.8, st07 6.6-6.8, st0a 5.0-5.2 / 0-2. No crash. These are from before `3cc38bee`; with it four stages measured again: 1-4 late in 300 (Shanghai 1-4, London 1-2).
  - `3cc38bee`, Survival London over 6,000 frames: about 130 late frames in the first fight before, a handful after; 0 audio underruns in every run (was 2-6). What it was: frames under 1 ms late lost a whole vblank (now shown at once up to 6 ms late, `psp_gu_present_late`); a 4 s looped sample decoded its whole loop again at each wrap (22 ms); `ADXF_ReadNw` and opening the image blocked the frame at a KO (20-37 ms each).
  - Image loads run on the `cvs2_loader` thread and the game polls, as on the PS2. Pad scripts and state hashes load synchronously so runs repeat; `ASYNC_LOAD=1` / `0` in `env.txt` overrides.
  - Sprites (`psp_ss.c`): `flTransSS` 3.9 -> 0.8 ms in London. Tiles draw from the game's 128x128 T4 cache textures in batches; filtered or other formats use the shared path.
  - The clipper cuts only past the GE's 4096-pixel guard band (Shanghai 7.2 -> 3.4 ms).
  - VS is greyed out on the PSP, so VS pad scripts (`port/tests/pads/sweep/`) need `TWO_PADS=1` in `env.txt`; without it they land in Survival London.
  - Over half of the CPU time was memory stall, mostly I-cache misses: `hot_order.ld` puts hot functions first. Regenerate: build with `-DCVS2_PSP_HOTPROF=ON`, run, then `tools/hot_order.py ELF hot.txt -o port/psp/hot_order.ld`.
  - `SHOT_AT=1800,2200` with `SHOT_DIR=host0:/` writes those frames; `PROFILE=1` also prints the late-frame count. `SHOT_NOSYNC=1` leaves the GE running as in play (each file then holds the frame before). With `PORT_BOOT_PAD=596:8:2` (START on the scoreboard), this showed the title's orange shards on the PSP with the depth fit from before `7448a806`, and none with it (2026-12-09).
  - Depth is 16-bit: `psp_gu_2d_depth` fits its far part to what the last frames drew (`fit_depth`, `psp_gu_2d.c`). A cut to another scene refits at once; the fight HUD's slice of depths is magnified (`PSP_GU_2D_HUD_Z`, its layers are one step apart). Compare with the desktop build's `PORT_BOOT_SHOTS` (same pad and cards): PPSSPP rounds finer than the GE. Layers missing or flickering: look for two draws on one depth step.
  - Never call `sceGuSync(0,0)` with a list open and a frame pending (deadlock): use `psp_gu_present_wait()`.
  - After a stop, `pspsh -n -e exprint` gives the exception; `Address` is the offset in `build/port-psp/cvs2_psp`.
- Run over USB `host0:` (`port/psp/tools/psplink.sh`, `-DCVS2_PSP_PROFILE=ON`, `NO_FRAME_SKIP=1`, `PROFILE=1`, `DRAWLOG=1`, `p68_fight.pad`):
  - **Initial `QUIT_AFTER=320` baseline (`GU_PSM_T8`/`T4` + 3D trim):** `Main_Loop` **555.90 ms -> 430.00 ms** (`PROFILE=2` pinpointed `404.32 ms` in `fnv1a_bytes` from `flReloadTexture` bumping global `port_tex_epoch`, plus `97.41 ms` in 3D `flExecuteClay` from per-frame `flReloadTexture`).
  - **Final `QUIT_AFTER=2600` (`color=16` / `COLOR16=1`, ~976 KB EDRAM cache):**
    - Boot / Title (`0..300`): **8.66 ms/frame** (~115 fps; `Main_Loop 5.42 ms`, `GameTrans 0.27 ms`, `flFlip 1.15 ms`, `other 1.82 ms`)
    - Menus (`300..600`): **3.98 ms/frame** (~251 fps; `Main_Loop 0.56 ms`, `GameTrans 0.71 ms`, `flFlip 0.92 ms`, `LoadTask 1.79 ms`)
    - Character Select & Stage Load (`600..1800`): **4.30–8.77 ms/frame** (~114–232 fps; `flExecuteClay 0.92–1.50 ms`)
    - 3D-Stage 3v3 Fight (`1800..2600`): **14.94–15.40 ms/frame** (~65–67 fps, well under 16.7 ms 60 Hz budget; `Main_Loop 0.41–0.43 ms`, `GameTrans 13.54–14.00 ms` incl. `flExecuteClay 4.87–5.05 ms`, `flFlip 0.86–0.88 ms`, `other 0.11 ms`)
    - `DRAWLOG hits=135376 misses=6216 (95.6% hit) evictions=76 ram_fallbacks=5459 clut_uploads=4237 edram=999424/999424`; `[gpu] draws=129422 tex_uploads=8060 flips=2600`; `[audio] fills=1108, mean 1579 us, underruns 0`; `0` OOMs (`20,864 KB` min largest free block); release `.bss = 3,053,760` B.
  - **Final `QUIT_AFTER=2600` (`color=32` / `COLOR16=0`, 432 KB EDRAM cache):**
    - 3D-Stage 3v3 Fight (`1800..2600`): **16.08–16.59 ms/frame** (~60.3–62.2 fps, also under 16.7 ms; `Main_Loop 0.41–0.44 ms`, `GameTrans 13.66–14.13 ms` incl. `flExecuteClay 4.92–5.10 ms`, `flFlip 1.90–1.92 ms`, `other 0.10–0.11 ms`); `[audio] fills=1265, mean 1517 us, underruns 0`; `0` OOMs.
