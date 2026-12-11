# Native source port plan (P130)

Target (user, 2026-11-24/26): the decompiled game C compiled for the host with our own shims and **no
PS2Recomp**. The recomp hybrid (port/recomp/) was the runtime until the native port replaced it; the user removed it
on 2026-12-05/06 (P200 baselines, P201 audit, P202 removal: its last tree is commit 0069085d). Recomp mentions below
are the history of how the native port was checked.
Open work is in docs/port-backlog.js (phase Q11).

## 1. Pointer width: decision

**Compile the game as ILP32, with wasm32 as the first ILP32 target.** The same source rule ("ILP32-clean C",
no 64-bit pointer cleanup) then serves every host:

| Host | How the ILP32 build runs |
|---|---|
| macOS arm64 | wasm32 build, translated ahead of time to native code with wabt's wasm2c (P151, section 3). Guest pointers become offsets into one linear memory; the compiler does that, not a source transform. Node runs the same module for development (spike below). |
| Linux / Windows x86-64 | the same wasm route (decided in P151, section 3); neither is built yet, **UNVERIFIED** |
| PSP (P13) | native ILP32 MIPS |

### Options compared

| Option | Result |
|---|---|
| Native ILP32 (i686, armv7, PSP) | No source change. macOS has run no 32-bit processes since 10.15, and clang's `arm64_32` output targets watchOS only (it compiles here; macOS cannot run it). Good for PSP and x86, not for the main host. |
| Low-4 GB arena in an LP64 build | Not available on macOS arm64: a fixed low `mmap` fails and a binary linked with `-pagezero_size` 0x1000, 0x4000 or 0x100000 is killed (exit 137), tested 2026-11-27 and in P65. An x86-64 build under Rosetta could map 0x20000000, but Apple has announced Rosetta's phase-out (UNVERIFIED here). Linux `MAP_32BIT` / Windows low allocation: UNVERIFIED. Also **not sufficient**: it fixes `s32` truncation but 8-byte pointer members still move every PS2 struct offset (`include/plw.h` asserts fail), which is why the LP64 slices need rewritten headers (`tools/host_headers.py`). |
| Source transform, guest pointers to arena offsets (LP64) | Every cast, pointer member and pointer table in 570 TUs, kept in step with the matching source. It is what a wasm32 compiler already does mechanically. |
| wasm32, then native | ILP32 layout and `s32` pointers work unchanged; portable; Emscripten is installed. Costs: wasm checks call signatures (below), the module has no rounding-mode control of its own (the translated code follows the host mode, section 3), and address 0 is writable (NULL bugs do not trap). |

A later LP64 cleanup of the source is possible but is not a precondition for the port.

## 2. Spike: boot_slice on wasm32 (P130, title entry in P149, 2026-11-27)

`make -C port boottest-wasm [PORT_TITLE_ENTRY=<P70 capture>]` (needs Emscripten and node). Same harness as the
P65 native slice (`port/tools/boot_slice.c`, the TUs of `tools/boot_tus.txt`, shims without SDL,
asm-side data at its PS2 addresses (below), holes), with the pad script and the empty memory cards of the recomp
P70 capture. Since P161 the build links every game TU (below), not the TUs of `boot_tus.txt`, which is now only the
64-bit slice's list.

- The P65 native build died at frame 0 in `Work_init` (host pointer cut to `s32`). The wasm32 build runs the
  whole cold boot, the memory-card auto load and the ranking attract demo to the title entry (`demo_wait00`) at
  frame 701, the recomp's flip 701 (frame 702 until P158 found the slice's pad script one frame late). Two runs
  dump identical state.
- Against the P70 capture, `Psw` matches. `Sys` differs in one byte, `Sys`+0x54 (0 for 2: `nwInit_WorkReset` is a
  hole, so `nwInit_UserProfile` never calls `net_rule_set`, which writes it; from the source, not traced). Until
  P158, `Sys`+0x18 (VBlank counter) was one more too; per-flip comparison: below, "Parity baselines".
- No byte below 0x1000 changes (checked every frame), and a `-sSAFE_HEAP=1` build (`WASM_SAN`) traps nothing at
  address 0. SAFE_HEAP sees only address 0, and the page check does not see reads.
- 10 holes are on the path (13 before P161, 17 before P153): `AR_texture_work_start`, `camera_init`,
  `camera_set_on_cockpit_grid`, `nfDisp_Sprite`, `FontPut` (INCLUDE_ASM), `CS_Network_init`, `nwInit_WorkReset`
  (library TU `lobby`), `plAMOGetMaterialNum`, `plAMOGetModelNum` (library TU `convertmodelmeshamo`), and a stand-in
  for `draw_work_model_sub` (without model parsing it reads null pointers).

### Every game TU (P161, 2026-11-28)

`tools/game_tus.py` lists the TUs of the build: the 316 tracked TUs that `tools/library.py` does not class
as library, plus `flcreatetexturefrommemory`. All of them compile and link; all 570 `src/` TUs also compile for the
64-bit slice (`make nativeall`; 558 before). The title entry is still frame 702 and `dump.txt` is byte-identical to
the 37-TU build, with empty cards and with `BOOT_CARDS=tests/cards`, under node, wasm2c and w2c2 (w2c2: empty cards).

Fixes on build copies that the other 279 TUs needed (source fixes are P150):

| Issue | Handling |
|---|---|
| externs of one name with different types (`dm15 dm20_1701B0 dm20_170F70 dm22 dm23 ge mc op_1A4C40 pl_1B4C80`) | each extern after the first gets its own C name bound to the symbol (`wasm_fix.ALIASES`) |
| block prototypes of `nfDisp` in a different argument order (`ce`; its calls are reordered), a call with one argument more than the definition (`pit01`) | `wasm_fix.REDECL` |
| `static` after another declaration on one line stayed unexported (`adj`) | exported |
| `live_args.py` added an argument to block declarations `extern s32 f();` (`go`) | declarations skipped |
| an argument added to a call through a `(void)` table (`pls17`) | table left alone |
| the game's data symbol `signal` (`search`) met libc's function: `wasm-ld` crashed (SIGSEGV) instead of reporting it | bound to `D_003F27D8` (`wasm_fix.LIBC_CLASHES`) |
| splat data names `D_XXXXXXXX`, not in `symbol_addrs.txt`, got function stubs | placed in the data block by the address in the name |

**Signature adapters.** `tools/wasm_sig.py` reads every object's function symbols (definitions and direct calls), so
all clashes are found before the first link; one more round settles what only `wasm-ld` sees. Waiting for its
warnings, one clash per symbol and link, had not converged after 64 rounds. 854 adapters, none unresolved: 155 stand
in front of a hole, 39 in front of a definition fill at least one argument with 0, and in 585 the only certain
difference counted is a result the definition does not return (0 is returned). The rest convert or drop arguments.
Counted from `adapters.txt`; the ones the title path calls are reviewed in "Parity baselines" (P158).

**Shim wins.** Where a game TU and a shim define one name, outside callers reach the shim; calls inside the TU still
reach the matched body (`d`: soft-float compares; `esel`: `flCreateTextureFrom*_2`; `mflinit`: pad functions;
`set_136DB0`: pad conversion; `st09`: `flMeltTrans*`; `vib`: `flMISCGet*`). On the title path their results are
compared only through the game data they write (P158, below).

**Holes.** `tools/hole_report.py` classifies every function stub into `hole_report.txt` and stops the build if one
is anything else, such as matched C of a linked TU. A stub exists only for a name the link references.

| Kind | Functions | Where |
|---|---|---|
| INCLUDE_ASM in a linked TU | 177 | 87 TUs with the next row |
| MWCC `asm` body in a linked TU (`CS_PauseMove072`, `CS_PauseMove082`) | 2 | `cs_2DACE0` (P150) |
| INCLUDE_ASM in a library TU | 267 | 35 TUs, mostly `lobby`, `flps2addmatrix`, the CRI TUs, `svm`, `ad_*`, the modem TUs |
| matched C in a library TU that is not linked (no shim) | 220 | 21 TUs: `lobby` 114, modem/socket/network 43, dictionary 24, game code in `ad_* here svm sceusbkbsetreadmode` 17 (P162), the rest USB keyboard and model/bitmap parsing |
| guest names the module's libc defines | 24 | the host C runtime group of section 5; not holes |

### Host main and frame loop (P153, 2026-11-27)

The program owns `main()` and calls the guest's `main` 0x1450E0 as `port_guest_main()`: the matched C of
`flcreatetexturefrommemory`, which also holds `CS_System_Init`, `Palette_Init`, `Texture_Init` and the render
begin and end. The spike's transcriptions of `main` and `CS_System_Init` are gone.

- `include/port_guest_renames.h`, added to that TU's build copy, renames its `main`, `flInitialize` and `flFlip`.
- `game/guest_main.c` supplies the last two: what the retail `flInitialize` sets up beyond the shim (pad init,
  `plmalloc`/`plfree`). It also read the pads after `flFlip`; the retail `flFlip` (0x1358F8) reads none, the game
  reads them once a frame in `CS_IORead`, and the second read hid every new press (`trg`): removed in P158.
- The guest loop never returns. The program defines four hooks (`include/port_guest_main.h`: after init, before the
  flip, after the flip (input), end of frame) and leaves by `exit`; `boot_slice.c` is such a program.
- The dumps are the same as before the change, with both card states.
- `nativeall` now applies the redeclaration fixes to its copies (`wasm_fix.py --host`). The parked 64-bit slice had
  linked only because object files older than the sources were left in the build directory.

What the host compiler needed that MWCC did not (done on build copies, `src/` untouched):

| Issue | Spike handling | Real fix |
|---|---|---|
| 3 of the first 37 TUs rejected: clashing redeclarations (`check_310540`, `key`) and MWCC `asm` functions (`cs_2DACE0`) | `tools/wasm_fix.py` | P150 |
| functions declared as data (`extern u8 f[];` to take the address) | `wasm_fix.py` rewrites the declaration | P150 |
| `static` matched functions named by asm-side jump tables became holes (`rank_demo00`) | exported | P150 |
| dispatchers `table[i]();` rely on `$a0` still holding `wk`: the callee got 0 | first parameter passed | P150 |
| wrappers matched as `void f() { g(); }` whose callers read `g`'s result (15 `bup*`): the auto load looped | return the result (`vms` only; other TUs not audited) | P150 |
| call signature mismatches (854 adapters over all game TUs, P161): prototypes disagree between TUs, shims and holes | generated adapters (`tools/wasm_link.py`, list in `adapters.txt`): arguments matched per register file, missing ones 0 | P150, P158 |
| indirect calls through differently typed tables | `-sEMULATE_FUNCTION_POINTER_CASTS` (slower) | P150 |
| asm-side data holds PS2 addresses | the data block is at its PS2 addresses (below) | done, P152 |

Two harness faults found on the way: `SystemWork` sized from the partial `SYS` struct let the game overwrite the
heap (it is 0x204 bytes), and `flInitialize`'s pad setup and `plmalloc`/`plfree` were missing. One shim fault:
`host_paddec.c` had the good-read pad state inverted, so game code ignored all input.

The adapters and rewrites make the program run; beyond the state compared above they are not proof the behaviour
matches. MIPS let a callee read whatever a register held, so each such site is a place the host can differ (P158).

### Asm-side data at its PS2 addresses (P152, 2026-11-27; user decision)

`port/tools/guest_image.py` puts the game's data and bss, `0x37C780`-`0x56B300` (2.0 MB), into linear memory at the
same addresses: one block, first in the link with `-sGLOBAL_BASE` at its address (a start-up check stops if it
moved), and an alias symbol for every asm-side data name the C uses. A data pointer, a packed number that looks
like one and an index past the end of a symbol all mean what they meant on the PS2, so no table needs typing.

**The module holds no disc data (P216, 2026-12-07).** The block is zeros in the wasm module and the executable. At
start-up `port_guest_image_init` reads its initialised part, `0x37C780`-`0x3F1F00` (481,152 bytes), from `SLUS_202.46`
in the image or disc folder (`port_elf_read`) and checks its SHA-256, then writes the words below. The player has
checked the disc before that (P206); a harness run with a missing or changed `SLUS_202.46` stops with exit 2. Cost:
under 2 ms of a 177 ms headless start to flip 1. What the executable still shares with the ELF is about 3 KB of
tables and names written in our sources (newlib `two_over_pi` 792 and 264 bytes, pad and GS swizzle tables in the
shims, short tables and strings in `src/`; runs of 24 bytes or more).

**Release check (P218).** `python3 port/tools/release_check.py PACKAGE... [--objects WASM_OUT]` opens packages (folders,
zip, tar, PBP) and lists every run of 24 bytes or more that a file shares with the disc's files or the unpacked AFS02
parts, by source file. Any run not in `port/tools/release_allow.txt` fails (the matches the user accepted for the desktop
packages on 2026-12-07; addresses only, not the PSP EBOOT). A new one needs the user's yes. `--no-disc` is the CI part: disc file names, PBP sections for disc data, and hashes of pieces of the data block
(`port/tools/release_anchors.txt`). It cannot see data in a changed form (recoded or compressed another way).

Written at start-up (`port_guest_image_init`):

- **Function pointers** (10,208 in the block): a host function address is a table index. A word equal to a function
  address counts when the matching build has an `R_MIPS_32` relocation there (the build's objects relinked with
  `--emit-relocs` into the output directory), or when its symbol holds only function addresses and zeros (static
  functions have no relocation). Functions not in the link are holes.
- **Data C defines** (a C or shim definition replaces the copy in the block): a relocated word equal to such a
  symbol is pointed at the definition. None exists today.

Why not relocate data pointers: splat's pointer marks have false positives (packed halfwords and strings written
as `symbol + offset`). Six such words point into a symbol defined outside the block; each is listed with its
reason in `guest_image.NOT_POINTERS`. With every `src/` object's and the shims' definitions taken as moved, the
unresolved list is empty (50 global and 19 static data names); a new case appears in `port_data_unresolved[]`
and the boot log. Static C data cannot be named from the fix-ups, so a pointer to one would be listed, not fixed.

The old data copies broke the memory-card auto load: with a save on the card the slice did not find it. It now
loads it as the recomp does (`BOOT_CARDS=tests/cards`: `Sys` equals today's recomp run except the two bytes below,
including +0x4c = 1). The P70 capture was taken with empty cards, which the test now uses.

**No disc, matching build or MW compiler needed to build (P217, 2026-12-07).** `config/guest_pointers.txt` (352 KB,
generated) lists the pointer words by address and target symbol, with the size and SHA-256 of the initialised bytes;
no data words. 10,195 point at functions, 5,773 at the start of a data symbol, 659 into one. "Moved" is worked out in
each build from what C and the shims define. `python3 port/tools/guest_image.py update` writes the list; `wasm_boot.sh`
runs `check`, which compares it with the matching build where there is one and stops on a difference (after a rename
in config/symbol_addrs.txt, for example). `hole_report.py` gets TU addresses from config/cvs2.yaml, and `live_args.py`
reads include/plw.h: it used to read the copy in `port/build/hostinc`, and without that folder `dm` and `pl15` were
rewritten differently. The relinked ELF is temporary; no build output holds it. The module still depends on the host:
`hole_stubs.py` asks the host's libc and libm which names exist.

Costs: the module grew from 0.27 MB
to 3.0 MB (the block with its zeros, and 8,216 hole stubs for the functions the tables name). With every game TU
linked (P161) it is 5.4 MB and 666 stubs. The 64-bit P65 slice
still uses `data_init.py`.

### Native picture: first measurement (P154, 2026-11-28)

`PORT_BOOT_SHOTS=f1,f2,...` writes the shims' software frame buffer before those flips as `shot_NNNN.ppm`;
`PORT_BOOT_PAST_TITLE=1` runs on past the title entry (1500 frames ran to the frame limit).

- Every sampled frame is black: frames 1, 4, ... 1498 (500 shots), same pad script as `boottest-wasm`.
- Of 17 probed draw, texture and state functions, over 1000 frames only `flps0D00`, `flCreateTextureFromTIM2_2`,
  `flClear`, `flSetRenderState` and `flBeginRender` ran (temporary probes counting in steps of 100, not committed).
  No `flps0F00`, `flTransSS` or clay call. What the `flps0D00` quads contain is UNVERIFIED.
- `flCreateTextureFromTIM2_2` is the `stubs_flib.c` stub, which shadows the matched C in `esel` (P164).
- `nfDisp_Sprite` and `FontPut` are asm holes, and `draw_work_model_sub` is a stand-in (P166, P167).

Calls made directly by linked game TUs to `fl*`, `pl*`, `ml*` and `sce{Gs,Dma,Vu}*` names (object symbol tables,
2026-11-28): shims with a body serve most of math, memory, textures handles, sprite sets, motion, clay and render
state; 8 reach `stubs_flib.c` stubs (`flCreateTextureFrom*_2`, `flMeltTrans*`); holes are the TIM2/PIC/BMP parsers,
`flPS2CreateTextureHandle`, `flPS2CreatePaletteHandle`, the AMO parsers, `plVertexGetSize`,
`plClayGetPrimitiveSize`, `plCalcAddress` and `plDrawPixel`.

**Render route (user decision 2026-11-28): `port_hal`.** The shims already turn `fl*` calls into HAL batches of
plain screen-space vertices (`port_hal.h`), so the module needs only a few imports for textures and batches, with no
guest structs crossing. Emitting GS packets for the recomp's `gs_gpu` would reuse render scale, texture packs and
plugins as they are, but means writing flib's packet builders, which the shims replace.

### Native textures (P164, 2026-11-28)

- `stubs_flib.c` no longer defines `flCreateTextureFrom{TIM2,PIC,BMP}_2` or `flMeltTrans*` (`port/tools/symbols.txt`),
  so the matched C in `src/esel.c` and `src/st09.c` runs. Its callees from library TUs, which are not linked, have
  host bodies: `port/shims/host_image.c` (TIM2 header/picture/CLUT walk, `plTIM2*`, `plPIC*`, `plBMP*`, from
  `asm/nonmatchings/plmatinit` and the matched `src/plmatinit.c`, `src/plbmp*.c`) and `flPS2CreateTextureHandle` /
  `flPS2CreatePaletteHandle` in `host_tex.c` (the PS2 queues a VRAM load for flags other than 1 and 4; the host
  marks the entry dirty). `AR_texture_work_start` (asm in `ar`) has a weak host body, `port/game/ar_holes.c`.
- **`live_args.py` bug.** `drop_block_protos` read any indented `return f(a, b);` (no nested parentheses, `f`
  declared at file scope) as a block prototype of type `return` and blanked it: 149 statements in 68 TUs of the
  wasm and 64-bit builds. `AR_load_texture_from_memory` lost `case 0`'s `return flCreateTextureFromMemory(...)` and
  fell through to the TIM2 case, so `nfInit_Texture`'s ten 256x256 CT16 textures were parsed as TIM2 from 0xFF.
- **`live_args.py` and K&R bodies (P211, 2026-12-06).** `bodies()` saw only prototype definitions, so a
  zero-argument call inside a K&R definition kept no argument. In `pl15.c` `sp8_rate_sub(arg0) PLW *arg0;` calls
  `pl_jump_sub()`; that bare call made the TU import `pl_jump_sub` as `() -> i32`, and `wasm_link.py` routed all 11
  `pl15` calls through `pl_jump_sub__as__i32(void) { return pl_jump_sub(0); }`. Kim's jump physics ran on address 0:
  hangetu 214K (`pl15_sp12`, routine 7 step 2) and houou 21416K kept vel_y 0x30000 and pos_y 0 and never landed, and
  the harness skipped every move after them (try/scratch/p211 RAM dumps at PLW 0x481780). `bodies()` now yields K&R
  definitions too (a float first parameter, in `$f12`, is skipped). New sites in the whole tree: 4, each checked in
  the PS2 object (`$a0` is the first parameter at the call): `pl15` `sp8_rate_sub` -> `pl_jump_sub`, `pl_266FC0`
  `dm_kuzure` -> `dm_chr_dir_set`, `exbs` `exbs_set_move07` -> `comn_dead_ck`, `Push_work`. The same IR scan
  (calls passing more arguments than their adapter takes) leaves only callees that take fewer, plus `sprintf` in
  `Replay_record` / `Dc13_result_set` (variadic: arguments past the third are dropped; P212, next).
- **Undeclared variadic calls (P212, 2026-12-06).** Under wasm32 a variadic call passes its fixed arguments and one
  pointer to a buffer of the rest, so an adapter for a *declared* variadic call loses nothing: svm.c
  `Dc13_result_set` declares `void sprintf(s8 *, const char *, ...)`, and `sprintf__as_i32i32i32_void` forwards the
  buffer pointer (only the return type is adapted). replay.c `Replay_record` calls sprintf undeclared: its 4 calls
  passed 6-9 arguments directly and `sprintf__as_i32i32i32i32i32i32_i32` forwarded three. `live_args.py`
  `variadic_protos()` now prepends the libc prototype (`HOST_VARIADIC`: sprintf, printf) to a TU that calls one
  without declaring it (before `#line`, so line numbers stay). `port/tools/adapter_scan.py WASM_OUT` is the P211
  scan, variadic-aware (a variadic call counts as fixed arguments + 1; exit 1 when a callee declared with `...`
  anywhere in src/, or in `HOST_VARIADIC`, loses one): 495 calls drop arguments, none to a variadic callee. Replay
  header in the native vs_replay_save card file equals the baseline's (`ULD=1000`, `RYURYUXXX011`, `KYOKYOXXX011`)
  apart from the clock date and the 13th character of each team string: native `'1'`, baseline `0x02`. That
  character is sprintf's 9th argument, an EABI 8-byte stack slot (replay.c.o +0x798 `lbu 0x28(ReplayWork)`, +0x84c
  `sd $6, 0($sp)`); `b[0x28]` = `b[0x2B]` = 1 in both files, so `'1'` is the PS2 result and the baseline's byte is
  the recomp's stack read (UNVERIFIED on PCSX2). The sweep does not hash ReplayWork, so it passes either way.
- **Check against the recomp.** `PORT_TEX_DUMP=<prefix>` writes each entry created by the two calls above. Recomp
  probe RAM at flip 100 (`CVS2_PROBE_PNG_FLIP=100,600`, `CVS2_PROBE_RAMDUMP`): SysFont `0x3F25A8` = `0x10001`, a
  256x256 8-bit TIM2 (128-byte aligned) loaded by `CS_InitLoad` to `RAM_KEEP_WORK_START`, with a 256-colour CT32 CLUT.
  Its pixels (system-memory handle 7, buffer found through `sysmemmgr` `0x54A8E0` as `plmemRetrieve` does) and its
  CLUT after `flPS2ConvertAlpha` (handle 8) are byte-identical to the native ones. At flip 600 all 9 used textures
  and 9 CLUTs (256x256 PSMT8 + 16x16 CT32) equal the native entries of the same handle numbers. The PS2 entries have
  +0x20 (VRAM state) 0, so the game copies the pixels linearly there too.
- **Dumps.** Title entry still at frame 702; `dump.txt` (Sys/Psw) is unchanged and node equals wasm2c. Holes reached
  10 -> 10: `AR_texture_work_start` is gone; `fog_enable_set` (3 calls at frame 0) is newly reached and
  `plAMOGetModelNum` runs twice instead of once. Both come from code behind the restored `return` statements. Frames
  with `PORT_BOOT_SHOTS` past the title are still black: the 2D draws are the `nfDisp_Sprite` / `FontPut` holes (P166).

### Native frames on the host renderer (P165, 2026-11-28)

- **Boundary.** In the wasm module `port_gpu_enable()` falls back to `port_hal_gpu_import()`
  (`port/shims/host_gpu_import.c`), a `PortHalGpu` whose eight calls are `env` imports `port_hal_host_*`. Only sizes,
  handles, RGBA8 texel arrays, `PortHalState` / `PortHalVertex` arrays (fixed-width fields, no pointers: 52 and 32
  bytes under ILP32 and LP64, asserted on both sides) and the readback buffer cross, as 32-bit offsets into the
  module memory. The host side is `port/tools/wasm_host_hal.c`, bound for wasm2c and w2c2, served by the SDL3 GPU
  backend (`host_gpu_sdl3.c`, linked by `wasm_native.sh` when `pkg-config` finds sdl3; `NATIVE_HAL=0` leaves it out).
  Under node the imports report no GPU (`tools/wasm_sleep.js`), so the module keeps its CPU raster.
  `PORT_HAL_TRACE=N` (with `PORT_HAL_TRACE_ALL` for untextured batches and frame markers) traces batches on the host.
- **Use.** `PORT_GPU=1` on the native executable: headless it reads every frame back into the module's frame buffer
  (the shots and dumps see the GPU result); with a display it opens a Metal window, and `PORT_GPU_READBACK=1` also
  reads back.
- **Two shim bugs had hidden every 2D layer.** The host `flClear` filled colour in mode 0. The PS2 packet
  (`flClear_prim__213` `0x380800`, recomp RAM) is one full-screen sprite with RGBAQ alpha 0 and Z 0 under TEST_1
  `0x3200F` (alpha test NOTEQUAL 0 fails, AFAIL ZB_ONLY), so mode 0 clears Z only; mode 1 (`0x30003`) writes
  colour and Z. The game clears after drawing its 2D layers, so the CRI logo was painted over. And the host
  `flInitialize` never stored the depth range at `flPs2State+0x30` (`0x4B7FFF28` = 16777000.0 on both branches of
  `flps2vraminit/flInitialize.s`), so `flPS2ConvScreenFZ` gave every vertex Z 0.
- **Result.** Frames 200-400 show the CRI ADX logo and copyright (two textured sprite batches, 256x256 textures
  through the module's texture cache), as the recomp's frame 300. The windowed wasm2c run and the headless wasm2c
  and w2c2 runs equal the CPU frames byte for byte at frames 1, 100, 150, 200, 300, 400, 450, 500, 600 and 701, with
  the same `dump.txt` (title entry frame 702, unchanged since P164). Against the recomp frames: 12,420 pixels differ
  by more than 8 on the logo frames (detail, P154); frame 100's memory-card box is solid white where the recomp's is
  black with a white border (P168), and its text is the `FontPut` hole (P166). Frames from 450 on are black where
  the recomp shows the title.

### Native 2D text (P166, 2026-11-28)

- **Host bodies.** `port/game/draw2d_holes.c` defines `FontPut` (0x13FC80), `nfDisp_Sprite` (0x13CC00) and
  `ExpandFont` (0x19A800, reached on a glyph-cache miss) as weak functions, from the matching queue's best drafts
  (`try/matching/matching.db`, best_diff 38, 54 and 6). `tools/tucmp.py` in their TUs: every remaining difference is
  a register name or the order of two independent instructions. They are not matched C; the matched definition wins
  once it exists. Built through `ee_float_ir.py` like the game TUs.
- **Float arguments through nfDisp.** The matched `nfDisp(PLW *wk)` (check_19A440) calls `nfDisp_Sprite(np, wk)`
  and leaves x, y, z in `$f12-$f14`; on the host they were lost (callers' adapters dropped them). `wasm_fix.py`
  names them in that TU (`nfDisp(PLW *, f32, f32, f32)`), and `nfDisp_Sprite` takes (nf, str, x, y, z).
  `hole_report.py` now counts `*_holes.o` as ours (it had flagged a host-bodied name as an unexplained libc import).
- **Dumps.** Title entry still at frame 702, `dump.txt` unchanged since P164, node = wasm2c. Holes reached 10 -> 8
  (`nfDisp_Sprite`, `FontPut` gone; no new ones).
- **Frames** (wasm2c, `PORT_BOOT_SHOTS`, against the P165 recomp frames). Frames 67-150 draw the memory-card warning
  text and 500-701 draw PRESS START BUTTON, where they were black. The recomp's text has the 224-field look (native
  stays 448 progressive). Frame 100's dialog box now equals the recomp outside the text block (0 pixels off by more
  than 8; P165: 98,224, P168). Cause: `nfDisp_Sprite` first calls `camera_set_on_cockpit2_grid` (matched C), which
  sets the camera the box is projected through. A build whose `nfDisp_Sprite` only made that call gave the same box.
  CPU and `PORT_GPU=1` differed by 1 in a channel on 2,103 glyph-edge pixels (fixed by P171, below). The title
  backdrop is the model path (P167).
- **CLUT entry order (P170).** The YES / NO cells drew opaque backgrounds: SysFont index 0x8E read CLUT entry 0x8E
  (opaque orange). `flPS2Set_TEX0_CLAMP_Register` (0x127EE0) never sets TEX0.CSM, so the GS reads entry i of an 8-bit
  texture's 16x16 CLUT at i with bits 3 and 4 swapped (recomp `gs_raster.cpp` `swizzleClutIndexCSM1`): 0x96, alpha 0.
  The palette bytes are in file order on both sides (`PaletteConvertRECtoNATIVE` is `flMemcpy` + `flPS2ConvertAlpha`),
  so `host_draw.c` `texel()` now swaps the T8 index (CPU raster and GPU upload). Against the recomp: frame 100's
  YES / NO region 1,271 -> 846 pixels off by more than 8 (the 224-field look), CRI logo frames 12,420 -> 7,650,
  and PRESS START BUTTON loses its orange cell bars. `dump.txt` unchanged.
- **GPU equal to the CPU raster (P171).** The 2,103 pixels were the bilinear filter, not blending: scaled glyphs
  (TEX1 linear) used the GPU's hardware filter on rasterizer-interpolated uv. `gpu_sprite()` now marks native bilinear
  sprites (`texel_floor` 2, `rules` 0) and passes `sprite()`'s own x/y and u/v; at 1x the SDL3 backend gives them flat
  sx/sy and the shader (snap 4) repeats `sprite()` + `sample()` step by step (`rl()` against fusing, `precise::divide`).
  Above 1x the old half-pixel shift is applied. Also, at the user's choice, native sprite batches that blend at 1x
  (not FIX 0 / 0x80) blend in the shader, `((A - B) * C >> 7) + D` from a copy of the target taken before each run
  of non-overlapping sprites (`PORT_HAL_XBLEND_STATS=1` counts the runs). It changed no pixel of the sampled frames;
  `gpumixedtest` checks it (half-alpha sprite over a gradient: 0 of 12,288 values off, 4,678 with fixed function).
  Frames 0-150 headless: median 24.6 ms a frame with and without it. Result: CPU = `PORT_GPU=1` byte for byte at
  all 12 sampled frames 1-701; `dump.txt` unchanged. The GLSL (Vulkan) copy is kept in step but not compiled here.
- **Past the title (2026-11-28).** `port/tests/pads/p68_fight.pad` with the `port/tests/cards/mc0`/`mc1` cards
  (`BOOT_CARDS`) and `PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=2600 PORT_BOOT_TRACE=1` drives the native slice
  (wasm2c, 44 s) through the same Sys mode changes as the recomp's P68 `trace.csv`, one frame earlier each
  (native frame N = recomp flip N+1), to character select (Sys 02 01 01 01, frame 793). Pad words arrive there
  (sw 0x0001 up, 0x0010 for the 0x4000 presses), but native stays in character select to frame 2600, where the
  recomp leaves at flip 1377 for the versus screen and fights from 1773. Holes reached: 13, the title's 8 plus
  `esel_init_sub`, `esel_work_mov13_01`, `esel_work_mov0e` (794-795), `camera_set_on_ad_demo_grid` (599) and
  `camera_set_on_demo_grid` (635), which the empty-card title run does not reach. The exit is `esel_ewait` (recomp flip 1335), asm and called from asm, so the
  native run never reaches it.
- **Asm reached on menus and in the fight** (recomp P68 coverage log `try/scratch/p68/cov_a.log`,
  `tools/recomp_boot_coverage.py --from-flip 702 --to-flip 2600`, classified against today's INCLUDE_ASM; bodies
  first reached before frame 702 are in the title list): 35 game asm. tucmp diff lines of the queue's best draft
  in brackets (`try/scratch/p166/drafts`); "c" = does not compile; none scored = no draft under 100.
  - Character select / order: esel_init_sub, esel_crsini_set, esel_work_mov13_01 [2, operand order of one
    `addu` only], esel_work_mov0e, esel_stg [33], esel_sel_col, esel_ewait, copy_col_setbuffer [33],
    dm03_id05_init [18], oder_sel_sub.
  - 2D HUD and messages: sign_control, sign_type00, sign_type01 [18], sign_type06 [c], push_q [41], pit01_mv03
    [29]; FontPut (done).
  - Cameras for the 2D grids: camera_set_on_stage_grid, camera_set_on_gauge_grid [c], camera_set_on_player_grid,
    camera_set_on_cockpit_grid (queue: submitted, no draft text).
  - Texture and pixel: plCalcAddress [43], plDrawPixel, net_patch_overlay_tbl [48].
  - 3D (P167): plClayGetPrimitiveSize, cptrans_shd, cpExecuteClay.
  - Fight logic, not draws: oshi_check, dm09_00_0005, dm09_00_0008, Vib_req [26], CpSnd_pl_vo_Req [41],
    gp_dm_sub [38], hit_back_sub, ef_back_dust_set [23].
  Only esel_work_mov13_01 is scored as register/order-only so far; the other scored drafts' diffs are not read yet.

### Native 3D on the title (P175, 2026-12-01)

- **Stand-in gone.** `wasm_fix.py` `STAND_INS` is empty and `boot_slice.c` no longer defines `draw_work_model_sub`:
  the matched C runs, with `host_amo.c` (P174) parsing the models. `boottest-wasm`: title entry at 701, 0 holes.
- **Clay create bug.** `ar.c` (`plAMOCreateClayFromImage` then `flCreateClayHandle(ml, 6)`) builds the ranking
  clays inside `flGetFrame` / `flReleaseFrame`. With flags & 4 the PS2 skips the MLCLAY copy, but `flPS2CreateClay`
  (`flPS2ConvClayData`, 0x1282E0) converts strips and vertices into the clay's own VU packet handle (+0x1C) at create,
  so the freed frame is never read again. The host draws from the MLCLAY itself and kept pointers into the freed
  frame: every vertex projected to the screen centre. `host_clay.c` now copies the MLCLAY for every flags value.
- **Parity.** `paritytest`: 3,505 of 3,505 trace fields equal on all 701 flips; the model work no longer differs from
  flip 458 (only `sysmemblock`, `sysmemmgr`, `flpad_root` `kind` and the title-entry hook, as before).
- **Picture.** Frames 458-700 draw the Groove Point ranking (diamond panels, logo, flames, scores) where they were
  text on black. Against the recomp's `title_458/600/700.png`, 117,399-228,644 of 286,720 pixels differ by more than 8
  (panel scroll phase and the 224-field look, not traced; P154).
- **CPU = `PORT_GPU=1` on 3D frames.** Two differences, both closed (20 sampled frames 1-700, byte for byte):
  - Blended triangles used fixed-function blending: 40-86k values off by 1 a frame in the translucent bars. Native
    (rules 0) triangle batches that blend at 1x now use the P171 shader blend. Runs split where a triangle meets a
    pixel of its own run: a per-row span of the CPU coverage stamps a run id (span from the edge crossings with a
    1/64-pixel margin; centres within the margin take port_draw_triangle_x's exact test, so shared strip edges with
    centres on them do not split). Consecutive triangle-blend batches continue the open run. The shader blend is
    now integer maths (`((A - B) * C >> 7) + D`), as `put()`.
  - 17-74 pixels a frame at triangle edges, and small texel differences: coverage and interpolation. `gpu_triangle`
    now sends the CPU raster's own values (`texel_floor` 3: x, y, raw GS z, normalised s, t, q; `PortHalState.zscale`,
    struct 52 -> 56 bytes, asserted on both sides of the module boundary) and the SDL3 backend at 1x draws the pixel
    bounding box with shader snap 5, which repeats port_draw_triangle_x step by step (edge weights by division and its
    tie rule, w2 = 1 - w0 - w1, truncated Gouraud colour and fog, (w * s) * q sums divided by q, sample() point or
    bilinear, Z = floor(z + 0.5) / zscale), each step through `rl()`. Scaled or fast-maths draws convert back to
    s * q and z / zscale. A region-clamped texture keeps the old path (none on the title).
- **Cost** (wasm2c, headless with readback every frame, so GPU time is serialised; frames 0-701, 3 runs each):
  24.2-24.4 s with `PORT_HAL_TRI_XBLEND=0` (fixed-function triangle blending; snap 5 still on) against 24.9-25.2 s
  exact: +0.6-1.0 s over the 243 3D frames, about 3 ms a frame at most, from 9,013 against 3,443 target copies.
  Snap 5 alone costs about 0.25 s; a first stamp that ran the exact test on every pixel cost 2.8 s. The fight cost is in
  "Native fight (P167)"; `PORT_HAL_TRI_XBLEND=0` turns the triangle shader blend off.
- **Makefile.** `port_hal.h` was a prerequisite of only two shim objects; `host_draw.o` and `host_gpu_front.o` kept
  the old 52-byte struct after the change. It is now a prerequisite of every shim object.

### Native fight (P167, 2026-12-01)

- **Reaches and finishes the P68 fight.** The native slice (wasm2c) runs the whole P68 script to frame 2600 with 0
  holes: Sys mode, fight nodes, the Sys hash and both PLW hashes equal the recomp's `trace.csv` on every flip (2,589
  flips compared; the PLW hashes since P176, below). Four causes stopped it before:
  - **System memory handles.** `host_mem.c` had 512; `mflInit` gives `plmemInit` 0x3000 (`src/mflinit.c`). The fight
    holds 686 at once (host clay copies every MLCLAY into one, P175). Now 0x3000; `PORT_BOOT_TRACE` prints the peak.
  - **Dispatch through a parameterless function.** `stage_wk_move(void) { stage_wk_jmp_tbl__170[stage_type](); }`
    leaves `Work_move`'s work in `$a0` for `st05_00_move(wk)`; natively it passed 0 and wrote address 2 (frame 1772).
    `live_args.py rewrite_indirect` gives such a function (first call a zero-argument table call, 68 in `src/`) a K&R
    parameter `port_a0` that it passes on.
  - **Calls through tables and pointers.** Every zero-argument `tbl[i]()` / `(*p)()` inside a function with an integer
    or pointer first parameter now passes it (1,569 sites; a float first parameter is in `$f12`, skipped), including
    `if (...)`/`return` forms and `(void)`-declared tables (unprototyped in the native copy). This replaces
    `wasm_fix.pass_dispatch_args`, which saw only statement calls and skipped `(void)` tables.
  - **Static functions.** The direct-call rule skipped `static` callers and callees: cmd.c `btn_check_next(arg0)` ->
    `check_until()` got `port_live_arg` 0 and wrote address 1 (frame 1856). Static definitions now take part per TU
    (2,237 direct sites, was 1,934), and a TU prototype `f(void);` of a rewritten callee becomes `f();`
    (`ad_35E570` `Push_work`).
- **PLW parity (P176).** The PLWs were never different in content: dumps at flips 1553-1557, 1600, 1780 and 2000
  (`PORT_BOOT_RAMDUMP` against `CVS2_PROBE_RAMDUMP`) differ only in frame-heap pointers, first PLW+0x54C `data_base`
  (`load_player`, `RAM_FREE_WORK_START` + slot * 0x180000 + 0x200000) at 1555, later +0xB8 `frame`, +0x160-0x178 box
  tables, +0x3A0-0x3A8, +0x4B4-0x4C0 (em_read 0x185060 script pointers), always native = recomp + 0x3BB8C0. Two causes:
  - **0x680 bytes missing from the frame heap.** The retail `ps2CriadxInit` (called by `flInitialize` at 0x135718)
    takes `flAllocMemory((0x20 + 1) * 40 + 0x140)` = 0x668 bytes (0x680 aligned) for the ADX file cache
    (`dv_fcprm`+0x8); the host shim (host_snd.c) never did, so everything after sat 0x680 lower (recomp
    `RAM_KEEP_WORK_START` 0x800680, `adxw` 0x1180680). `port_flInitialize` (guest_main.c) now takes the block.
  - **Host heap base.** The PS2 frame heap is 0x1700000 bytes from 0x800000 (recomp `flFMS` 0x45F1F0: mem 0x800000,
    top 0x1F00000); the native one is a host `malloc` block. `port_mem_guest_addr` (host_mem.c) maps a heap pointer
    to its PS2 address, and the slice's PLW hash applies it at the PLW pointer fields (PLW.txt types with `*`, plus
    +0x4B4-0x4C0). Only there: packed bytes such as Sys mode 0x01020102 or PLW+0x520 0x00FFFF03 fall in the host
    heap's range too, and mapping every word broke the Sys hash from flip 1. `parity.py ram` still leaves heap
    pointers uncompared.
- **Picture.** Frames 1780-2598 draw the ice stage (st05 clay: 90,618 `flExecuteClay` calls over frames 1772-2600;
  effect models through `cpExecuteClay`, 777 calls, 1,890 `flps0600` triangles; neither runs before the fight), both
  fighters (flTransSS tiles), the HUD and effects; the hit effects and the FIRST ATTACK sign are the recomp's three frames later: native `shot_N` (taken
  before flip N+1) shows what the probe's PNG of flip N+3 shows (native 1997 = recomp 2000: sign entering, spark and
  Ryu's pose; native 1776-1778 closest to recomp 1780). The game state is equal flip by flip, so this is where each
  side captures its picture, not a state difference (P176).
- **CPU = `PORT_GPU=1` in the fight.** Region-clamped and point-sampled textures had stayed on the interpolated GPU
  path: 232-741 pixels a fight frame differed on the fighters. Native sprites (snap 4) now repeat `sample()` for
  point sampling too, and region-clamped sprites and triangles (snap 4 and 5) send u, v as texels of the whole
  texture (u * w is exact for power-of-two sizes, so the shader's u0 + (u1 - u0) * r is the CPU's u * w bit for bit)
  with the region as `wrap_u`/`wrap_v` 2 and `umin..vmax`; each tap is clamped to the region and read from the
  region-only upload. 26 sampled P68 frames (800-2598, select, versus and fight) and 11 title frames: 0 pixels differ.
- **Frame time.** Each textured triangle hashed its whole texture byte by byte (`port_gpu_texture`): 145 ms of CPU
  work a fight frame. Lookups are now memoised until a texture call (`port_tex_epoch`, host_tex.c: create, lock,
  unlock, reload, release) and the hash takes 8-byte words: 4.2-5.5 ms. `PORT_BOOT_TIMING_FROM=1772` times the fight
  only (wasm2c, headless, readback every frame, 827 frames, 3 runs each): triangle shader blend on 5.2-5.5 ms median,
  p99 6.9-7.1; `PORT_HAL_TRI_XBLEND=0` 4.2-5.0 ms, p99 5.9-6.7; wall time 16.66-17.10 ms a frame in both (paced to the
  59.94 Hz tick). The blend keeps about 11 ms of headroom, so it stays on by default.
- **Run.** From `port/`, after `make bootslice-native`: a directory with `save/mc0`, `save/mc1` copied from
  `tests/cards/mc0`, `tests/cards/mc1`, then `PORT_HEADLESS=1 PORT_SAVE_DIR=save PORT_DISC_DIR=<disc/PS2>
  PORT_BOOT_PAD="$(cat tests/pads/p68_fight.pad)" PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=2600 PORT_BOOT_STATE_HASH=trace.csv
  <wasm2c>/boot_slice` (add `PORT_GPU=1`, `PORT_BOOT_SHOTS=...`, `PORT_BOOT_TIMING=1 PORT_BOOT_TIMING_FROM=1772`), and
  `tools/parity.py trace` against the recomp P68 `trace.csv`. `PORT_DISC_IMAGE=<iso>` in place of `PORT_DISC_DIR`
  runs from the disc image alone (P189). `WASM_SRC=<dir>` builds from a copy of `src/` when another
  session is editing it.

### Parity baselines (P158, 2026-11-28; the recomp until P202)

The slice records what the probe records, so one pad script run on both can be compared flip by flip.

- **Trace.** `PORT_BOOT_STATE_HASH=trace.csv` writes the probe's `CVS2_PROBE_STATE_HASH` columns (Sys mode, fight
  nodes, FNV-1a of Sys 0x15A bytes and of each PLW) before each flip, numbered from 1 like the probe's flips. A word
  that points into a symbol the host defines (SystemWork, Psw, ...) hashes as the PS2 address it stands for, and a
  PLW pointer field that points into the frame heap as its PS2 heap address (P176, "Native fight").
- **Dumps.** `PORT_BOOT_RAMDUMP=prefix PORT_BOOT_RAMDUMP_FRAMES=n,...` writes the data block 0x37C780-0x56B300 at
  its PS2 addresses with the live copy of each host-defined symbol at its own (`port_guest_shadows`, generated by
  `guest_image.py`), for the probe's `CVS2_PROBE_RAMDUMP` of the same flips.
- **Adapters.** `PORT_BOOT_ADAPTERS=file` logs the first call of each generated adapter (`wasm_link.py`).
- `port/tools/parity.py trace|ram|adapters` compares them. `ram` lists differing words by symbol and TU: a native
  table index equal to the recomp's function address, or a host address equal to the recomp's address of the same
  symbol, counts as equal; two pointers outside the block (allocators differ) are not compared; data of library TUs
  and unowned splat data is shim-owned state and only counted. `adapters --objs` disassembles the build's objects
  to see whether a caller uses a result an adapter fills with 0 (following callers that return it).
- `make -C port paritytest` runs the title comparison against the frozen baseline (below).

**Frozen baselines (P200, 2026-12-05).** The recomp was removed (user 2026-12-05; P202), so what the native tests
compared against was recorded once from the recomp build and is read from `try/parity_baseline/` (gitignored: RAM,
frames and sound come from the disc; never commit them). The baselines are a regression aid, not a target: the native
port may differ on purpose where it does better, and such a difference is accepted by an allow-list line with a
reason or by re-recording the entry from the native build, never by forcing native code back.

| Entry | Run | Files | Read by |
|---|---|---|---|
| `title` | cold boot, pad `150:4000:4,700:0008:6`, empty cards, to the title entry (701 flips) | `trace.csv`, `ram_<flip>.ram` and `frame_<flip>.png` at 60, 156, 300, 457, 458, 600, 700, 701, `sound.log`, `sound.pcm`, `entry.txt` | `make -C port paritytest` |
| `p68` | `port/tests/pads/p68_fight.pad`, cards `port/tests/cards`, 2,600 flips | as title, at 600, 793, 794, 1554, 1800, 2200, 2598 | `make -C port parityfight` (P155 sound, P154/P195 frames) |
| `modes/<mode>` | each `mode_sweep.sh` mode, same pad, cards, HP aid and stop flip | `trace.csv`, `sound.log`, `sound.pcm`, `cards_after/`, native pictures `frame_<flip>.ppm` at stop/4, stop/2 (color_edit 1320), 3*stop/4 and stop-2 (TD-115) | `port/tools/mode_sweep.sh` (P157, P193) |
| `inputs` | the start cards `port/tests/cards/mc0`, `mc1` (local, untracked; restore them from here) | `mc0/`, `mc1/` | re-recording |

`manifest.json` gives each entry what it holds, its source (`recomp` or `native`), the build's SHA-256, the ELF's, the
git commit, date, exact command (environment and probe arguments) and the reason; a re-recorded entry keeps the earlier
ones in `history`. `sound.log` is the run's `[snd]` lines: `req` (every `sdRequestN`, `CVS2_SOUND_LOG=1`) and the
recomp's `bgm start` notes; `sound.pcm` is the headless capture (48 kHz stereo s16le, one block a flip).

- **Re-record from the native build** for an intended change, from a native run directory (paritytest's
  `try/scratch/p130/wasm`, parityfight's `try/scratch/p200/p68`, the sweep's `try/scratch/modes/nat_<mode>`):
  `python3 port/tools/parity_baseline.py record-native modes/vs --from try/scratch/modes/nat_vs --reason "..."
  --bin try/scratch/p151/wasm2c/boot_slice`. The entry before is kept as `<entry>.previous`; `show [ENTRY]` prints
  the manifest and `check` that every file is there.
  `--pictures` replaces only the entry's pictures (after an intended change of the picture): trace, RAM and sound stay,
  and the manifest notes the pictures' build under `pictures`.
- **Allow list** `port/tools/parity_allow.txt` (tracked: reasons only, no disc data): `ENTRY CHECK SELECTOR REASON`,
  e.g. `modes/arcade trace *@17134- load latency (P183)`. `parity.py trace|ram|sound|frame --allow FILE --entry
  ENTRY` reports allowed differences apart; `--strict` (`PARITY_STRICT=1` on the make targets and the sweep) exits 1
  on any other. Without `PARITY_STRICT` the checks report as before.
- **Checks** (`port/tools/parity_check.sh ENTRY RUN_DIR WASM [MAP]`): `trace`, `ram` per dump, `frame` (a native
  `shot_NNNN.ppm` against the baseline PNG or PPM: pixels off by more than 8 in a channel), `sound` (the `req`
  sequence in code, id, pan, priority and flip; BGM starts once the native log has them, P193; RMS per 200-flip
  window and silence against the capture when both PCM files exist). The sweep compares traces at offset 0
  (`--window 0`), so allow rules name baseline flips.

Recorded 2026-12-05 from the recomp-O1 build of 2026-12-01 (1.0 GB). Every recomp trace equals the earlier live capture
(title P158; all ten modes of the 2026-12-02 sweep, whose groove_edit capture had stopped at 32,100), and the title
PNGs are byte-identical, so the checks give the live results. Results on the native build of 2026-12-06, strict:
paritytest passes with no recomp probe present (701 flips equal; RAM and frame differences all allow-listed);
parityfight passes (2,600 flips, all 13,000 fields equal; 74 sound requests equal, RMS equal in all 13 windows). The
mode sweep gives the table in "Every mode" below, with the load-latency rows allow-listed. Found on the way:

- **Hash artifact.** `guest_fnv` translated any Sys word inside a host copy; `Sys+0xC` 0xB30000 and `Sys+0x10`
  0xB3003B (P68 flip 1620; vs 1925, 3388, 4132; arcade 2023, 2688, ...) fall in the host copy of `flPalette` once the
  build moved it there, though the bytes are equal in the dumps (`try/scratch/p200/f1620`, `a2023`). Those offsets
  are now hashed as numbers (`boot_slice.c` `sys_numbers`).
- **Lost trace rows.** The last ~10 rows of a frame-limited run were not flushed (the wasm runtime's `exit`); now
  flushed in `finish()`.
- **Sound.** The sweep's request differences were the recomp's, not native ones (P193, "Native sound").
- **Frames.** The recomp PNG of a flip often shows another phase of the screen (title 457: the CRI logo fading; the
  P68 wipe at 1800) while the state is equal: capture timing, UNVERIFIED; allow-listed by pixel count (P154).

**Run against run, host against host (P210, 2026-12-07).** `python3 port/tools/determinism.py record --native --out DIR`
plays a pad script (default P68, 2,600 flips) on the native executable, headless, strict holes, from a fresh copy of
`port/tests/cards`, and writes `trace.csv` and `manifest.json` (host, ELF, pad, card and trace hashes; `--env
PORT_X=VALUE` for a test aid); `determinism.py compare DIR DIR ...` names the first flip and field that differ. Two
macOS arm64 recordings are equal on all 2,600 flips (fight at 1773).

**Title path (cold boot to `demo_wait00`, 701 flips).** Found and fixed on the way:

| Difference | Cause | Fix |
|---|---|---|
| every Sys mode change after the first press one frame late; title entry at frame 702, `Sys`+0x18 one more | the slice's `PORT_BOOT_PAD` counted from frame 0, the probe's `pad_on_flip` from flip 1 | count by flip (`boot_slice.c`) |
| `flpad_root` `old` already set on the frame a press is new, `trg` never seen | `port_flFlip` read the pads after the flip; the game reads them again in `CS_IORead` | read removed (`guest_main.c`) |
| `CpSnd_stream_play(arg0)` started stream 0 | it calls `sdStreamStartN()` with `arg0` still in `$a0` (`build/src/pl_2BD270.c.o`: no write to a0 before the jal); `live_args.py` knew only `src/` arities | `live_args.py` also reads shim definitions (4 sites, 1 linked) |

After the fixes, Sys mode, fight nodes and both PLW hashes are equal on all 701 flips and the title entry is at
701. Every game-TU data difference in the dumps (flips 60, 156, 300, 457, 458, 600, 700, 701) has a cause:

| Data | Cause | Ticket |
|---|---|---|
| `Sys`+0x54, `tmp_age` | `nwInit_WorkReset` hole: `nwInit_UserProfile` (check_310540.c:813) never runs | P172 |
| `CS_net_vsconf`, `CS_net_rule` | `CS_Network_init` hole | P172 |
| `cam_w`, `scroll_work`+0x4C | `camera_init` hole (asm 0x145AC0, 0x145B34 write them) | D25 |
| `flpad_root`/`flpad_conf` `kind` 0x73 against 0x60 | `host_paddec.c` / `host_pad.c` answer pad id `0x79` (`kind` `0x73`), which matches DualShock 2 hardware/PCSX2 (`ps2slot` `0x0045F260` `id=0x79`, `tarpad_root` `0x0045F6E0` `kind=0x73`, `flpad_root` `0x0054ABD0` `kind=0x73`, traced in PCSX2 2026-12-01); PS2Recomp's pad HLE returns `0x73` (analog, no pressure -> `kind=0x60`) | P173 (Done) |
| `sysmemblock`, `sysmemmgr` | `mfl*` handles are host `malloc` blocks (host_mem.c), by design | - |
| `demo_wait_jmp__145` | the slice's title-entry hook | - |
| from flip 458: `Global_work` model matrices, `ClayWork`, `MaterialWork`, `model_work`, `*WorkPtr` | ranking models: `plAMO*` holes, `draw_work_model_sub` stand-in; equal since P175 (host AMO parsing, P174) | P175 (Done) |

Library and splat data (CRI ADX, Tamsoft sound, flps2, lsc, makebuff, dtx; none unowned) is the shims' own state.

Adapters on the path: 92 of 845 called (91 of 844 once the `sdStreamStartN` adapter went). 74 return 0 for a result the definition does not give; in 69 the caller
drops it. Of the 5 others, the value is forwarded to a jump-table dispatcher that drops it (`main_loop_jmp__50[]()`,
main.c:74) or reaches users only through callers off the title path (`Work_init_all` adapters of the `ad_*` demos,
`fight_appear`, `cs_replay00_sub`, `dm23_mes_init`). `adapters.o` is built at -O0, so its own calls look used.
Of the 2 that pass 0 for an argument, `nfStartUp` never reads `wk` and `sdStreamStartN` is the live-argument site
above (its adapter is gone). The 3 widened results (`plAMOGetModelNum`, `plAHIGetModelNum`, `plAHIGetTreeNum`) are
sign-extended as on the EE, the 1 reordered call (`flmatrMakeProjection`) matches per register file, and the 17
that drop arguments or results are what MIPS did. Off the title path: P150.

**P68 fight script (`port/tests/pads/p68_fight.pad`, cards from `port/tests/cards/mc0,1`, 2,600 flips;** recomp side
`port/tools/determinism.py record --pad port/tests/pads/p68_fight.pad --stop-flip 2600` with `CVS2_PROBE_PNG_FLIP` and
`CVS2_PROBE_RAMDUMP` for dumps; native `PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=2600`). Sys mode, fight nodes and
both PLW hashes are equal through flip 793; Sys bytes are equal from 790 to 1334 (the game resets `Sys`+0x54 by
then). The first difference is at 794, the first frame of the `esel_work_mov13_01` / `esel_work_mov0e` holes after
`esel_init_sub` (793): character-select fields of both PLWs (+0x94, +0x51C-0x528, +0x538) stay 0. From 1377 the
native run stays in character select (Sys mode 01010102, the recomp 02010102) and never reaches the fight (fight
nodes 0 from 1770). The esel functions wait for their match (D38, user decision), then models (P167). 2026-11-30, with
`esel_init_sub` matched: Sys mode is equal to flip 1768 and both PLW hashes and fight nodes to 1554; the native run
leaves character select at frame 1376-1378 and then stays in order select at the `oder_sel_sub` hole (first frame
1554; native 01020102, recomp 02020102 from 1769). 2026-11-30, with `oder_sel_sub` matched (try/scratch/d38f/fight): order select completes (both order steps 3 at frame 1556); Sys mode equal to 1768, PLW hashes to 1554, Sys hash differs from 1726; native reaches the fight mode 02020102 at frame 2213 (recomp 1769, cause of the 444-frame delay not traced) and stops at 2217 on a write to address 0x2 after the fight holes `oshi_check`, `sign_control`, `camera_set_on_player_grid`, `cptrans_shd` (`dm03_id06_move` at 1941). The delay was `Game_demo_cut`, matched `void` so its result (the versus-screen skip) read 0 natively; with the demo_cut wrappers returning their value (eb9c3659; class D39) Sys mode and fight nodes are equal on every flip to 1771 and the run stops at 1772 on the same write. 2026-12-01 (P167): the run goes on to frame 2600 with Sys mode, fight nodes and the Sys hash equal on every flip ("Native fight (P167)"); 2026-12-01 (P176): both PLW hashes too. The figures above are the runs before those changes. New causes
in the dumps at 790-795, besides the title-path ones:

| Data | Cause |
|---|---|
| `cam_w` | `camera_set_on_demo_grid`, `camera_set_on_ad_demo_grid` holes (attract demo) |
| `vms` `table`, `target_fd` | memory-card directory dates (0x07EA = 2026) and file handle from the host card files |
| `LoadQArea` entry sizes, `nfreload` `rsct` | host file reads finish before the recomp's asynchronous ADXF reads; requests are the same and Sys/PLW stay equal, so the latency is not game-visible here |
| PLW +0x4EC | `&Psw[...]`: a host address natively; equal once normalised |

### Every mode (P157, 2026-12-02)

`port/tools/mode_sweep.sh` plays each mode pad (`port/tests/pads/modes/<mode>.pad`) on the native slice with strict holes
(`PORT_BOOT_STRICT=1`: the first hole aborts the run) with the same pad, cards and HP test aid
(`PORT_BOOT_ONE_HP`/`FULL_HP`) as the recomp probe had, then compares the state-hash traces. Since P200 the
reference is the frozen `try/parity_baseline/modes/<mode>` (until P202 the sweep could also run the probe), and
the sweep also compares the sound request logs and captures (`nat_<mode>/parity.txt`, `sound.txt`). Since TD-115
(2026-12-08) it exits 1 when a run does not reach its stop flip with 0 holes (the load-latency allow rules had accepted
the rows a trapped run lacks) and compares four pictures a mode with native ones (`PORT_GPU=1
PORT_NO_PACE=1` in the environment plays all ten modes in about 30 minutes; the CPU raster takes hours). `hole_report`
lists 0 game asm holes (asm-lib 198, lib-c 191, libc 24 are library bodies the shims or newlib supply). What it took:

- **Inline-asm game code**: `CS_PauseMove072`/`082` are MWCC `static asm` bodies that the wasm build drops; host bodies
  in `port/game/cs_holes.c` (weak). Parameterless forwarders that pass the caller's live `$a0` on (`ef_piyo_ers` to
  `Push_work`) get the argument through `live_args.py`. P185 (2026-12-04): a forwarder takes as many K&R
  parameters as its callee reads in `$a0`..`$a3` (`live_args.ARITY`, up to the first float parameter).
  `cmd_6321463214p_check(void)` / `..k_check` (cmd.c) pass `wk` and the command buffer on to
  `cmd_632163214p_check(a0, a1)`; with `$a0` alone the buffer was 0 and `command_check` wrote address 5, so Dhalsim,
  Nakoruru, Kyosuke, Athena and Chang (callers in `pl05`, `pl1e`, `pl25`-`pl27`; also `pl2d`, `pl2e`) stopped at frames 1779-1845 before the fight.
  Only these two forwarders read more than `$a0`.
- **Packed words equal to a function address** (`guest_image.py` `NOT_POINTERS`): `load_adrs_tbl` offsets
  (0x38A590, 0x38A5DC) and dm20/dm23/dc11 table words carry a relocation but are numbers. Writing them as table indices
  sent the arcade `dm01` texture load out of bounds (`load_tex_dm01`, `AR_set_material`) and trapped `vs_replay_save`.
- **`$v0` of void handlers** (`wasm_fix.py` `TAIL_RESULTS`): the `cmd` dispatcher reads the result of 29 void check
  handlers, which on the EE is whatever their tail call left in `$v0`; natively they return it. Without it the back
  dash never registered (PLW+0x1AD in vs).
- **Missing returns** (P213, `wasm_fix.py` `LAST_RESULTS`): a function matched without `return` leaves its last call's
  result in `$v0`; natively the value is undefined, and clang turned `if (em2f_sp_move() != 0)` into a trap (CPU Rolento,
  survival flip 27865). clang `-Wreturn-type` lists 83 such functions. Two have a caller that acts on the value and now
  return it: `em2f_sp_move` (its table's handler) and `efct_set_00280BF0` (Pull_work's effect, which `efct_set_k` links;
  src/pls1b.c). A third comes from the bare `return;` warnings: `chg_ck_shot` on a timed-out charge (`check_reset`'s
  result). For the rest no caller uses the value, or only passes it up to one that drops it (`ef_gr_hit_public`,
  `pl_at_mv_x`, `CpSnd_cm_vo_Req`, `CpSnd_cw_vo_Req`, `sw_data_conv_sub`, `Replay_record_main`, `Replay_play_main`,
  `sdVolumeSetN`).
- **Short K&R calls** (`wasm_fix.py` `SHORT_CALLS`): `gp_fko_sub` reads `$a2` that its caller `gp_at_checker` leaves
  holding `keep` (arcade finish bonus 2000 instead of 5000), and `chg_ck_move` gets its caller's `a1`/`a2`.
- **Parity hash**: `guest_fnv` translates heap addresses only at PLW pointer offsets, now including +0x4C4 and +0x4C8
  (script pointers in arcade CPU fights; +0x4C8 meaning UNVERIFIED).

Final build, 2026-12-02 (frames are the stop flip; equal = Sys mode, fight nodes, Sys and both PLW hashes on every
flip except the last row, which the native run does not write):

| Mode | Frames | Holes | Parity with the recomp |
|---|---|---|---|
| training | 4,300 | 0 | equal |
| color_edit | 2,200 | 0 | equal |
| option | 3,700 | 0 | equal |
| option_then_vs | 5,500 | 0 | equal |
| vs | 14,400 | 0 | equal |
| replay (cards from vs_replay_save) | 3,000 | 0 | equal |
| vs_replay_save | 6,200 | 0 | Sys hash differs on 5639-5646 only (card save latency, below) |
| arcade | 37,000 | 0 | equal to 17133 (3690 before P177); then load latency, below |
| groove_edit | 39,000 | 0 | as arcade (same fights), equal to 17133 |
| survival | 54,600 | 0 | equal to 1102; each new fight starts about 24 flips earlier natively (load latency, below) |

The arcade line in the strict sweep ran on the build before the short-call fix; the same build as the table, without
strict holes, also reached no hole. Arcade, groove_edit and survival rows are the P177 build (2026-12-02).
All ten modes ran again to their last frame with strict holes and strict parity on the P213 build (2026-12-07).

**Fixed clock (P194, 2026-12-07).** The input that varied from run to run after the arcade ending is the host's wall
clock, read by `flMISCGetMicroSecond` (`host_impl.c`): `AdDemoMain` 0x3675B0 (attract demo, entered from the title)
times its scenes by `ck_sec` 0x3F296C, the microseconds since `keep_msec` 0x3F297C. Retail has no wall clock there:
`flMISCGetMicroSecond` 0x34CAE0 returns `acr_timer` 0x3F259C (and `flMISCGetTimeOfDay` 0x34CAC0 stores it in both
words of its argument, P223), which `VBlankInIrq` 0x13C050 steps by 0x411B (16,667)
a frame. `PORT_FIXED_CLOCK=1` (test aid, off by default; `host_time.c`) counts that clock by vsync in the same steps,
and the RTC (`sceCdReadClock`, `flMISCGetDate`) from 2001-09-13 00:00. `mode_sweep.sh` and `determinism.py` set it.
Two `NATIVE_ONLY=1 mode_sweep.sh arcade` runs now give byte-identical traces over all 37,000 flips (the run returns to
the title at 33098 and enters the attract demo at 34387; the old difference began at 34786).

**Attract and here-come (P163, 2026-12-07).** `NATIVE_ONLY=1 port/tools/mode_sweep.sh attract here_come
here_come_select` (pads of those names, no baseline), strict holes, 0 reached. Flips from a build that prints the
first call of each function:

- `attract` (no input, 12,000 flips): ranking, `AdDemoMain` 1856-5667 (scenes `ad_demo_move00` 2097 to
  `ad_demo_move0b` 4617), ranking, the CPU play demo (`demo_play` 0x2D5F00) 6956-8756, the title again at 8757 and a
  second `AdDemoMain` from 10046.
- `here_come` (P2 Start at 3000 in an arcade fight, 8,000 flips): `pl_wait` 0x19DDF0 takes the press,
  `GameMainMove` 0x191170 runs `HereDemoMain` 0x198300 from 3001 (`here_demo00` 0x198330 to `here_demo05` 0x1984E0,
  entered at 3134); it leaves at 3313 to a two-player select, and the two-player match starts at 4514.
- `here_come_select` (P2 Start at 1000 in P1's character select, 6,000 flips): the same through `sel_main` 0x1B5230,
  1001-1312, match at 2514.

**Every fighter's moves (P88, 2026-12-07; versus P225, 2026-12-08).** `make -C port charsweep` (`port/tools/char_sweep.py`,
results in `try/char_sweep`) plays every fighter as P1 and P2 in C groove training, proves each move from game state and
replays every boot's pad script with equal state traces. `--vs` plays the moves that fight leaves out, in a VS MODE
single match with both pads:

- **Start moves (53)**: a taunt is Start pressed while LK is held (`cmd_start_check` 0x2941A0: lever2_trg 0x8000 and
  lever2 0x10); Dan's 236/214/236236+Start ask the same (`cmd_st_ck_shot` 0x295170). Start alone pauses;
  `CS_PauseCheckSub` 0x2DAF30 ignores it while LK is held, in training too. Dan's Chohatsu Densetsu needs gauge: the opponent's
  taunts fill it (`provoke_gauge_up` 0x14C070).
- **Haohmaru 3/30, 3/31**: far and close HP in an A groove custom combo (`pl2b_nml_p00` 0x2537C0, PLW+0x15A != 0), the gauge
  filled the same way.
- **Vega 3/32-3/34**: LP without his claw (`pl08_nml_p00` 0x1DAC20, PLW+0x3C0 == 0). Hits and guarded hits count
  (`pl_dm_init0` 0x26CEA0 sets PLW+0x3C2); after eight, each one drops the claw one time in four
  (`efct08_nail_mov` 0x17C2A0, `nail_remove_ck` 0x17C3F0). He picks it up by standing on it (`nail_mv1` 0x17C7F0).
- **Test aid**: Shin Akuma and God Rugal are unlocked for the select screen (`PORT_FD_UNLOCK`), so their second run is
  through the harness too. Nothing else is written; every other second run is the pad script on the game alone.

**22K after a walk is input timing** (Kim `cmd_haki_ck` 0x20B4E0). `cmd_22k_tbl` 0x394070 is neutral, down, neutral,
down, kick. `cmd_ck_init` 0x2942F0 takes the first neutral at once and `cmd_check_next` 0x295E10 gives the next step 12 updates;
`cmd_ck_move` 0x2943E0 resets on the 12th without reading the lever and the 13th is `cmd_ck_init` again, so a first
down on either is lost. The code therefore drops the motion after 12, 13, 25 or 26 updates of neutral. Measured in training with
turbo off (one update a flip), back held 14 flips, then 9 to 27 flips of neutral: exactly those four miss. With turbo on
10, 20 and 21 flips miss, and so did all ten walk-ins, whose wait is about 10 flips; with turbo off all ten came out.

**Stages 8 and 9 (P129, 2026-12-07).** Stage select offers stage 8 with Sys+0x179 bit 0 and stage 9 with bit 1
(`esel_sel_stg` 0x2E5970); `CS_GameConfigSet` 0x1A1AF0 copies the byte from `CS_Option_Work`+0x1F (0x517B6F), which the
save keeps. The unlock route, read from the code and played by pad (P224):

1. The midboss, M. Bison (10) or Geese (22): after the fourth stage win `CpuHereCheck` 0x14DD10 puts him in (Sys+0x11E)
   when the human has no time over (PLW+0x545, set by `pl_time_over` 0x272640, won or lost), was hit first by the CPU in
   fewer than 6 rounds (PLW+0x543, `no_guard_set` 0x1477E0 and `catch_out` 0x2968F0) and lost fewer than 3 rounds to a
   super (Sys+0x17A, below). Sys+0x17E picks the pair, random without a taunt, else (taunts PLW+0x544 - 1) & 3: 0 Bison
   and Akuma, 1 Geese and Akuma, 2 Bison and Rugal, 3 Geese and Rugal. PLW+0x54B bit 0 = met (`win_demo01` 0x14E660), 0x20 and 0x40 = beaten (`body_exit` 0x1931A0).
2. `BossBattleCheck` 0x14DF10 runs after the win at the fifth arcade stage and grants the final boss for two of three
   conditions. Shin Akuma (45) or God Rugal (46), on stage 9, is tried first: the midboss beaten; GP (PLW+0x530 +
   PLW+0x4E4) of 1,500,000; a Finest KO (Sys+0x14C above 0). Else Akuma (13) or Rugal (25), on stage 8: the midboss met;
   GP of 1,000,000; Sys+0x14A + Sys+0x14C of 4 or Sys+0x17C of 2. `BossBattleSet` 0x14E170 sets the stage.
3. Beating the boss: `ending_set` 0x195BC0 sets Sys+0x176 bit 0 (13 or 25, while `CS_Option_Work`+0xD is 0) or bit 1
   (45 or 46, while that character is locked in Sys+0x168). One run meets one boss, so both stages take two runs.
4. After the ending, the staff roll and the game over screen `auto_save00` 0x33E400 turns bit 0 into
   `CS_Option_Work`+0x1F bit 0 and bit 1 into bit 1.

**The finish counters** (P224), one byte per slot, counted by `sign_control` 0x2C89C0 at each round's KO, capped at 99,
cleared by `to_game_init` 0x19F5F0. `fko_mark_add` 0x147060 leaves the finish in PLW+0x53B: 5 (a Finest KO) when the KO
bonus is over 50,000, else the last hit's ATKBOX.kind (2 super), or 4 in a custom combo.
- Sys+0x14A: KOs by a super or in a custom combo that are not a Finest KO. Sys+0x14C: Finest KOs.
- Sys+0x17C: both kinds, K groove only. Sys+0x17A: both kinds scored by the CPU against this slot.
- The bonus is `fko_level_tbl` 0x3C6940 [finish][what the loser was doing]. The column comes from `keep_p1`/`keep_p2`,
  the loser's routine before the combo began (`hit_check_sub` 0x146800 does not update it while he is being hit), so over
  50,000 means: a level 3 super on an opponent in a special move; a super of any level or a custom combo on an
  opponent in a super; a special move on a super whose attack box is out.

**Played by pad (P224, 2026-12-08).** `PORT_GPU=1 make -C port stageunlocktest` (`port/tools/arcade_bot.py check`) starts
from an empty save folder in the desktop save flow, with no test aid:

| Boot | Arcade run | Saved +0x1F |
|---|---|---|
| port/tests/pads/unlock/st08.pad, empty save | Bison, 4 super finishes, then Rugal (25) on stage 8 | 1 |
| port/tests/pads/unlock/st09.pad, from that save | Bison, 1 Finest KO, then God Rugal (46) on stage 9 | 3 |

The next boot's training stage select offers 0-11 and starts a fight on 8 and on 9; an empty save offers neither. Both
pads play Ryu, C groove, SINGLE MATCH; the first sets DIFFICULTY lowest, TIME LIMIT none and ROUNDS (1P SINGLE) 1 in
Options. `arcade_bot.py play` made them: a player program that reads the fighters through `port/tools/pad_pipe.c`
(`PORT_PAD_PIPE`, no command writes memory) and holds the pad. The pads hold about 43,000 flips each of fixed input: a
change to the game's random numbers or load timing breaks them, and `play` has to make them again
(st08 took seed 10, st09 seed 1).

`download_data_set(0)` 0x1A21E0 also opens everything (`CS_SecretOpen` 0x1A1FA0); it is network code. Survival plays
Evil Ryu (15) and Orochi Iori (31) on stage 8 and 45 and 46 on stage 9 without the unlock (`suv_stage_set` 0x300CE0).

The sweep does not earn it, to stay short: `PORT_BOOT_UNLOCK_STAGES=3` (test aid, `boot_slice.c`) sets the two bits of 0x517B6F, and
`port/tests/pads/sweep/st08_S.pad` and `st09_N.pad` pick the stages (three and two Ups from RANDOM; both need the
aid at 3, or they pick other stages). Run: `python3 port/tools/determinism.py record --native --pad
port/tests/pads/sweep/st08_S.pad --env PORT_BOOT_UNLOCK_STAGES=3 --stop-flip 8000 --min-fight-nodes 1 --seconds 3600
--out DIR`. Each pad ran twice (once on the
first-call build) with equal traces on all 8,000 flips, 0 holes, and stage_type 0x3F2564 read 8 and 9 at flip 2700:

| Pad | Fight | Groove markers | Super (`pl_super_set`) | Round 1 won (`pl00_win`) |
|---|---|---|---|---|
| st08_S | 2460 | charge `ef_tame_set` 2903, dodge `pl_sake_vc` 2947 | 4132 | 5286 |
| st09_N | 2456 | roll `pl_escape_vc` 2889, `pl_bdash_set` 3416 | 5142 | 7760 |

**After loads (P177, 2026-12-02).** One game difference, fixed: the pet of character 0x1E (src/pet1e.c) dispatches
through tables with the owner left in `$a1` (and `owner->opp` in `$a2`): `pet1e_move` loads both before its `jalr`
(pet1e.c.o +0x8/+0xC/+0x74), and the `pet1e_mvNN` dispatchers tail-jump with `$a0`/`$a1` untouched (`pet1e_mv00`
+0x14). Natively `pet1e_mov` got owner 0 and erased the pet every frame (arcade 3690: one object fewer drawn, Sys+0x28
2 vs 3 (the per-frame draw count, src/draw_1788B0.c), and owner+0x3C9 never set by `mv00_00`). `wasm_fix.py`
`SHORT_CALLS` forwards them. A survey of every table call passing fewer arguments than a callee declares found no
other case where the caller still holds the value (the `plNN_np/nk_tbl` normal-attack callees read their second
argument only in a `default:` branch).

What remains is host I/O latency, the same requests in the same order: native host reads and card writes finish
at once; the recomp runs the recompiled CRI ADXF library on our sceCd HLE (neither is the PS2's disc timing).
- arcade/groove_edit 17134: `load_w` (0x470450) busy byte +5 is 0 natively, 1 on the recomp (one request queued);
  the native run advances Sys+7 a frame early, later screens and fights start earlier, and the frame-timed pad
  script then plays different fights (Sys mode from 18360, PLW1 from 18363).
- survival 1103: `SurvivalDemoMain` state 2 (src/svm.c:194) leaves on the skip button once `LoadBusyCheck()` is 0;
  native leaves about 24 flips earlier at every fight.
- vs_replay_save 5639-5646: `replay_save_move` state 9 (`gr_save_func`, src/gr.c:757) completes the card save in 1 flip natively and
  8 on the recomp (Sys+5 9, Sys+0x42 set); equal again from 5647.
Keeping traces aligned past loads needs a parity aid that holds the native load queue busy as long as the
recomp's (P183).

## 3. Native executable from the module (P151, 2026-11-27)

`make -C port boottest-native [PORT_TITLE_ENTRY=<P70 capture>] [WASM_TRANSLATOR=w2c2]` builds the slice, runs it
under node, translates the same `boot_slice.wasm` to C, compiles it for the host (`port/tools/wasm_native.sh`,
clang -O2) and runs that; it passes when the two `dump.txt` files are equal. `wasm2c` comes from wabt 1.0.42
(`brew install wabt`); w2c2 is a clone of github.com/turbolent/w2c2 (bc3fd9a, MIT) built with cmake in gitignored
`tools/compilers/w2c2`.

### Result

- Both translators reach the title entry at frame 702 with the node run's dump, log and saved memory cards.
- The whole linear memory at exit (`PORT_BOOT_MEMDUMP`, 59,375,616 bytes since P152) differed from node's only in
  clock readings, dates and file times (29 bytes with a save loaded). For this the guest sees only `PORT_*` variables and a
  fixed `argv[0]` (`wasm_env.js` and `wasm_host.c` alike).

### What the host supplies instead of Emscripten

libc itself, `printf`, `malloc` and the function pointer cast emulation are compiled into the module, so they come
along with the translation. Emscripten's JavaScript supplied 27 imports in the slice; `port/tools/wasm_host.c`
implements them (and two more the test module uses) over POSIX: file open, read, write, seek, stat, directory
listing, make and remove (guest paths are host paths, as with NODERAWFS), environment, clocks and time zone, heap
growth with the same growth rule, exit, abort, and the start-up sequence (stack set-up and cookies, constructors,
`argv`, exit handlers). `wasm_host_wasm2c.c` / `wasm_host_w2c2.c` bind them to each translator's names; an import
the module gains shows up as an undefined symbol at link time. `port/tools/test_wasm_native.py` runs a synthetic
module under node and natively.

- **Shims.** The slice's headless shims are still compiled into the module. The 32/64-bit boundary is the import
  list: host SDL3 shims have to be reached through new imports that translate guest offsets (P153-P155; none is
  written).
- **Waiting (P153).** The module sleeps to the 60 Hz tick through the import `port_host_sleep`
  (`tools/wasm_sleep.js` under node, `nanosleep` in `wasm_host.c`); it polled the clock before. The 702-frame run
  now uses 1.1 s of processor time in 11.9 s natively (it used the whole 11.9 s).

### EE float behaviour (P156, 2026-11-27)

**Explicit operations, not a host rounding mode.** wasm has no rounding mode, so a host mode would make node and
native differ; it would also chop the libm and `printf` compiled into the module and the doubles, which are
soft-float on the PS2 and round to nearest. P151's `WASM_FP_RZ` is removed. The module and its translation run
with the default round-to-nearest mode and `-ffp-contract=off`.

`port/tools/ee_float_ir.py` compiles guest code in two steps: LLVM IR before any optimisation, then every `float`
operation that differs is replaced by a call into `port/include/ee_float.h` and the IR is compiled (the calls
inline). A float operation it does not model (vectors, fused ops, 64-bit integer conversions) stops the build.
Rewritten: the matched TUs, `game/live_arg.c`, `shims/host_math.c` (flib math) and the libm below. Unchanged:
double work, compares, negation, the other shims, host libc.

| Operation | Behaviour (the recomp's ee_fpu.h, frozen in `port/tests/ee_float_ref.txt`) |
|---|---|
| add, sub | smaller operand masked to one guard bit, result chopped |
| mul, sqrt, int to float | chopped (`flSqrt` and `sqrt.s`) |
| div | rounded to nearest |
| exponent 255, denormals | PS2Recomp's: saturate / flush in the same cases. A host-range overflow of add, sub or mul stops at `0x7F7FFFFF`, as it does in the recomp |
| float to int, game code | the MWCC helpers `fptosi`/`fptoui` (TU `fpcmp` asm): NaN 0, saturating, `fptoui` of a negative 0; the shim bodies in `host_impl.c` do the same |
| float to int, library code | `cvt.w.s`: truncates, saturates by sign |
| double to float, library code | the NaN of `powf`'s error path becomes `0x7FB00000` (libgcc `dptofp`) |

**libm.** `tanf atanf sinf cosf powf sqrtf` and their kernels are newlib 1.9.0, a shallow submodule at
`port/third_party/newlib` (`git submodule update --init port/third_party/newlib`), built by `tools/wasm_libm.sh`
with `_XOPEN_MODE` (the retail `__fdlib_version` 0x3C0EB8 is 1) and linked in front of Emscripten's libm.

**Evidence.**

- `make -C port fputest` (part of `boottest-native`): the 13 checks of `port/tests/fpu_cases.txt` pass under node
  and natively with equal output. `fog_enable_set` 0x13FB10 is still asm, so the harness (`tools/fpu_test.c`)
  carries its arithmetic; the other cases call the `fl*` functions.
- 170,000 random `flTan`, `flSin`, `flCos`, `flArcTan`, `flPow` and `flSqrt` inputs (`flSqrt` non-negative finite
  only) gave the same output lines from the recomp (`CVS2_FPU_TEST`), node and wasm2c. One-off run, 2026-11-27.
- `tools/test_ee_float.py`: `ee_float.h` equals `ee_fpu.h` plus the PS2Recomp helpers bit for bit over 24 million
  add/sub/mul/div/sqrt/conversion comparisons on edge and random patterns. Since P202 the reference is frozen in
  `port/tests/ee_float_ref.txt` (every edge pair, and a hash per operation over the 3,000,000 random rounds).
- The title-entry slice dumps the same `Sys` and `Psw` as before the change, with both card states.

**Not covered / UNVERIFIED.** The slice reaches little float code, and guest float data has not been compared
with the recomp's memory. flib matrix and vector math in `host_math.c` now rounds like the EE but its operation
order has not been compared with the VU0 code. Other shims, double-precision libm calls and double to int are
host behaviour. Float constant expressions are folded by clang (nearest), assumed equal to MWCC's.

### Translator choice and frame time

Measured on the 37-TU build; not repeated since P161.

Apple silicon macOS, 702 frames, three runs each, load average 3-4. Time is one pass of the slice's loop without
`flFlip`, which waits for the tick (`PORT_BOOT_TIMING=1`).

| Build | work, 702 frames (ms) | median ms a frame | p95 ms a frame | traps bad addresses and indirect calls |
|---|---|---|---|---|
| node 26.13 | 1043-1057 | 0.51 | 4.5 | yes |
| **wasm2c** | 569-573 | 0.12 | 2.8 | yes (guard pages) |
| w2c2, `W2C2_RUNTIME_CHECKS=1` | 1115-1129 | 0.63 | 4.8 | yes |
| w2c2, no checks (its default) | 643-646 | 0.11-0.13 | 3.3-3.4 | no |

With the explicit float operations (P156, load average 4.5, three runs): wasm2c 600-637 ms, median 0.17 ms a
frame, p95 3.0; node 1088-1190 ms, median 0.57-0.59.

Sleeping between frames (P153) makes the same work take longer on this Mac: median 0.56-0.80 ms a frame, p95
5.4-5.7 (701 frames, the first no longer counted), against 0.17 and 3.1-3.3 for the same translation with a
busy wait. Raising the thread's QoS class did not change it; the likely cause is the clock rate of a mostly idle
core (UNVERIFIED). It is within the 16.7 ms frame. The table above and the P156 figures are busy-wait figures.

Each run also has one frame of about 67 ms (cause UNVERIFIED). **wasm2c is the default**: fastest, with checks, and
packaged. w2c2 stays as a second translator.

**Against the recomp** (O1 probe, headless, `CVS2_PACE=guest CVS2_PACE_LOG=1`, same pad script, to the title entry
at flip 701): mean pacer sleep over ticks 10-610 was 8.0-9.1 ms of 16.68 (six runs), so about 7.6-8.7 ms of work a
tick; the whole process used 16.6-17.3 s of CPU in 12.9 s. This is **not like for like**: the recomp decodes GS
packets and rasterises on the CPU, while the slice draws nothing (17 holes, headless shims). It shows that
translated game code is a small part of the frame budget (about 0.8 ms mean), not how fast a native build with a
picture will be (P154).

### Linux and Windows

**Same wasm route as macOS; no `-m32` build.** One ILP32 program with one set of semantics (the adapters, the live
argument rewrites and the parity evidence apply unchanged), wasm2c's output and runtime are portable C, and shims
stay ordinary 64-bit code. An i686 build would be a second target to keep in parity, where a mismatched call
signature is silent undefined behaviour instead of an adapter or a trap, and it needs 32-bit host libraries.

**Built on both (P103, 2026-12-07).** Same module and same `boot.c` as macOS; only the host is compiled per system.

- **Linux x86-64**: `port/tools/wasm_native.sh MODULE.wasm OUT` with `NATIVE_CC=gcc` or `clang`, SDL3 from pkg-config
  (Debian trixie has it). Take `wasm2c` from a wabt release: Debian's wabt package lacks two runtime `.inc` files.
- **Windows x86-64** (10 1903 or later): the same script in Git Bash with `NATIVE_CC=clang`, which builds for the MSVC
  target (the compiler and libraries of clang-cl) with lld. `SDL3_DIR` is an unpacked SDL3-devel-VC; `SDL3.dll` is
  copied next to `boot_slice.exe`. `wasm_host_win.[ch]` supplies the POSIX calls (files, directory descriptors,
  threads, clocks); settings and saves go to `%APPDATA%/cvs2`, as the launcher has it; `wasm_host.manifest` makes
  paths UTF-8. Frame waits use a high-resolution timer, since `Sleep` wakes on the 15.6 ms tick. wabt's fault handler
  is off there: it turns every access violation in the process into a trap, also those a graphics driver handles
  itself. Ours (`wasm_host_wasm2c.c`) takes only the main thread's accesses to guest memory.
- **Windows without Visual Studio** (2026-12-09, a Windows 11 ARM machine, x64 emulation): everything builds in Git Bash
  with llvm-mingw (`NATIVE_CC=x86_64-w64-mingw32-clang`; `wasm_native.sh` embeds the manifest with its windres), Rust's
  `x86_64-pc-windows-gnullvm` toolchain for the launcher (llvm-mingw on the PATH links it) and emsdk 7.0.0 for the module
  (`EMSDK_ARCH=amd64 emsdk install 7.0.0`: there is no Windows ARM64 build). Where `python3` is the Microsoft Store stub
  the module scripts use `python`; `hole_stubs.py` asks the UCRT and msvcrt which C names the host has (glibc's
  answer, plus `snprintf` and `clock_gettime`). `make_package.sh` adds `WebView2Loader.dll`, which the gnullvm launcher
  loads, and strips the DWARF a mingw game keeps in its exe. Times there: module 15 min, game 6 min, launcher 37 min
  the first time. The package passed `release_check.py`, ran 600 frames on Direct3D 11 from the disc and opened the
  launcher; CI still builds the module on Linux and the game for the MSVC target.
- **GPU**: Direct3D 11 on Windows (below), then Vulkan; Vulkan on Linux, with SPIR-V made from the GLSL in `port_hal_shaders.h` (`port/tools/hal_spirv.py`; tracked,
  so a build needs no shader compiler; CI checks it is current). There is no DXIL, so D3D12 is not used. Without
  a usable GPU the game falls back to the CPU raster, shown in the same window by SDL's 2D renderer (`port_hal_sdl3_cpu_window`),
  and says so in a dialog the first time (game.ini `no_gpu_notice=shown`). `SDL_GPU_DRIVER=none` tries this path anywhere.

| P68 script, 2,600 flips, against macOS arm64 | State hashes | Sound PCM | Title frame, 3 fight frames |
|---|---|---|---|
| Linux x86-64 GCC, CPU raster | equal | equal | equal |
| Linux x86-64 Clang, CPU raster | equal | equal | equal |
| Linux x86-64 GCC, Vulkan (Mesa lavapipe, software) | equal | equal | equal |

These ran in a Debian container under Rosetta on the Mac, not on an x86-64 processor. RAM dumps differ only in clock
bytes (0x1DA981-0x1DA98B) when the disc path is the same; another path length moves heap pointers. `test_wasm_native.py`
and `test_texpack.py` pass there too.

At 2X with a texture pack (P198's path, the test fixture pack) the Vulkan target differs slightly from Metal's: title
at most 4 of 255 levels; fight flip 1800 has 7 of 1,146,880 pixels more than 8 levels off, single pixels (edge coverage,
UNVERIFIED). Above 1X the shaders use plain float maths, not the exact path (P143).

**CI** (run 47930256717, 2026-12-07, GitHub's x86-64 machines, no disc): all five jobs pass. On Windows
`test_wasm_native.py` passes (one test skipped there: no `resource` module), and the full game builds for the MSVC
target, starts and reports a missing disc.

**Direct3D 11 on Windows (P103, 2026-12-08).** Vulkan comes with a GPU vendor's driver, and virtual machines have none;
Direct3D 11 comes with Windows. SDL's GPU API has no Direct3D 11 driver, so `port/shims/host_gpu_d3d11.c` implements the
45 SDL GPU calls `host_gpu_sdl3.c` makes, and `host_gpu_d3d11.h` sends them there: levels, filters and texture packs are the
same code. Feature level 10_0 or above, d3d11.dll loaded at run time. Order: Direct3D 11, Vulkan, CPU raster;
`SDL_GPU_DRIVER=direct3d11` or `vulkan` takes only that one. Shaders: `port/tools/hal_dxbc.py` turns `port_hal_spirv.h` into
the tracked `port_hal_dxbc.h` (Windows, SPIRV-Cross); run it after `hal_spirv.py`. CI checks that it is current.

Measured in a Windows 11 ARM VM (VMware Fusion, 2 cores, VMware SVGA 3D, feature level 11_0, x64 emulation; a local
llvm-mingw build, module of CI run 48058616576):

| Run | Result |
|---|---|
| Title frames 70-300 (5), against the CPU raster | equal |
| Title frames 400, 550, 700 and character select 1000 | 25-90 pixels differ, at most 2 of 255 levels (GPU division rounding, UNVERIFIED) |
| 3X against lavapipe, native filter, frames 200 and 400 | equal; at most 4 levels |
| 3X with SCALE2X sprites against lavapipe | glyph and logo edges differ: 3X samples a doubled texture exactly on texel borders |
| Training fight in a window (modes/training.pad, desktop saves), flips 2000-2999 | 16.7 ms a frame, work 7.4 ms median |
| Arcade desert stage in a window, flips 2400-3423 | 23.3 ms a frame: work 19.9 ms, of it under 2 ms in the GPU backend |
| The same training fight on lavapipe or the CPU raster | not run to the end; the title took 82 ms a frame on lavapipe |

Resize, minimise, maximise, fullscreen and vsync off ran without errors. A lost device (driver update while playing) stops
the picture; the game has to be restarted. lavapipe's generated code uses instructions that Windows' x64 emulation lacks
(crash 0xC000001D) unless `GALLIUM_OVERRIDE_CPU_CAPS=sse4.1` is set; only for tests.

**Not verified on Windows**: the P68 hashes against macOS, sound by ear, pads, an x86-64 PC with its own GPU. On Linux x86-64 a live
fight ran from the launcher with sound and keyboard (P146); a gamepad has not been tried. The user has only ARM machines
and accepts x86-64 results from emulation (2026-12-07). Open on P103.

### Native sound (P155, 2026-12-04)

- **Output.** `host_snd.c` is in the module without SDL, so nothing pulled its mixer. Once per flip, after the guest
  `flFlip` (`port_on_input`, as the recomp's `on_flip_post`), `port_snd_pump` renders that flip's frames and passes
  them to the import `port_snd_host_push`. The native host (`port/tools/wasm_host_audio.c`) queues them on an SDL3
  device stream without a callback, so the module is never entered from the audio thread, and answers with the frames
  still queued. The pump keeps about 2,400 frames (50 ms) queued with a correction of at most 40 frames a flip and a
  refill after a stall. `PORT_HEADLESS=1` opens no device (answer -1, no correction); `PORT_SND_PCM_OUT=FILE` writes
  every pushed frame as raw 48 kHz stereo s16le. Headless blocks are floor((n+1)R) - floor(nR) frames for flip n from
  1, R = 48000 * 1001 / 60000, the same phase as the recomp probe's `CVS2_SND_CAPTURE`. Under node the import returns
  -1 (`tools/wasm_sleep.js`).
- **Voice context and pause.** The recomp passes `player_work`+0x1/+0x5D1 (char ids), `stage_type` (0x3F2564) and
  `CS_Pause_Work` byte 0 (0x517AD0) to `host_snd` from guest RAM (`sound_hle.cpp`). Natively `host_snd.c` reads the
  game's own globals before `sdPlVoiceLoadN` / `sdStVoiceLoadN` and in `sdSoundServerN`. Before this every native
  fight loaded voice packs for char 0 on both sides and stage 0.
- **Against the recomp** (P68 script, recomp cards, 2,600 flips, headless): `PORT_SOUND_LOG=1` (native) and
  `CVS2_SOUND_LOG=1` (recomp) print every `sdRequestN`; the 74 requests are equal in code, id, pan, priority and flip.
  The captures are equal to flip 598 and have the same RMS in every 200-flip window (to 0.1%); 2.7% of samples differ,
  starting with isolated single samples where a resampled SE voice steps to its next source sample. A last-bit
  difference in the step or position arithmetic is the likely cause (UNVERIFIED: the arm64 recomp build may contract
  float operations that the wasm build keeps separate).
- **Every mode (P193, 2026-12-06).** `PORT_SOUND_LOG=1` also prints each BGM start (`[snd] bgm start N flip F`,
  `host_snd.c` `port_sd_stream_hook`), as the recomp's note does. `parity.py sound` aligns the two sequences and lists
  every event one side lacks or plays at another flip. Strict sweep against the P200 baselines: requests and BGM
  starts equal in training, color_edit, vs and replay; arcade, groove_edit and survival equal up to the load-latency
  point the state trace parts at (17134, 1103: P183, allow-listed), the captures never silent where the recomp's is
  (one arcade window after that point). The rest were recomp faults:
  - option, option_then_vs: the sound-option menu's SEs (`0x11/0x90`, `0x92` at 1864, 1924) go through
    `CpSnd_cm_sd_Req2`, which ends in `j sdRequestN` (0x2BD71C; `CpSnd_cm_sd_Req` uses `jal`). The recomp's HLE
    override of `sdRequestN` sees only calls, so every Req2 request is lost there; the state (cursor `Sys+0xC`) is
    equal on both. Native plays them. No other code tail-jumps to `sdRequestN` or `sdStreamStartN` (ELF scan).
  - vs_replay_save 5080 (`0x92`): the recomp's own runs differ; a rerun with RAM dumps plays it as native does, state
    equal (`try/scratch/p193/r5080`).
- Not yet done: listening in a native window (the device path is exercised only by `test_wasm_native.py`), and
  `ADXT`/`ADXF` paths outside the P68 script (BGM changes in other modes).

### Native disc image (P189, 2026-12-04)

- **The module runs from the user's ISO alone.** With `PORT_DISC_IMAGE=<iso>` and no `PORT_DISC_DIR`,
  `port_disc_dir()` (`host_file.c`) is `iso:PS2`, and every disc read in the module goes through `port_disc_fopen`
  (`host_iso.c`): ADXF files and AFS partitions, and `port_elf_read` for `Load_stage_tbl` 0x3B4230 (stage, select
  and demo voice tables) through `iso:PS2/../SLUS_202.46`, which `port_iso_find` resolves to the image's root ELF.
  `PORT_ELF` still overrides it. `sceOpen` takes host paths only; its one caller in the module is
  `flFileWrite`/`flFileAppend` (debug writes). No shim changed; `PORT_DISC_DIR` stays as a developer option.
- **Evidence.** P68 script (2,600 flips, recomp cards, headless, `PORT_SOUND_LOG=1`, `PORT_SND_PCM_OUT`): with only
  the image, `trace.csv`, the 74 `sdRequestN` lines, the PCM capture and the whole log are byte-identical to the
  `PORT_DISC_DIR` run. `port/tools/mode_sweep.sh` takes `DISC_IMAGE=<iso>` (native from the image) and
  `NATIVE_ONLY=1` (no recomp run): training is identical. Arcade, two runs each way: all four traces are equal on
  flips 0-34785; from 34786, after the ending, two directory runs differ from each other as much as from the image
  runs (sys_hash, then both PLW hashes from about 36722). That variance was the wall clock in the attract demo
  (P194, "Every mode", Fixed clock). `test_host_iso` checks the real image
  with `PORT_REAL_ISO=<iso> make -C port test`.

### Native disc check (P206, 2026-12-06)

The recomp's P97 check (`check_disc_image`, git show 0069085d:port/recomp/disc_image.cpp), natively in
port/shims/host_disc_check.c (`port_disc_check`, `port_disc_identify`, a portable SHA-256), called by the player
(port/tools/wasm_host_player.c `set_disc`) for `--disc` or game.ini `disc=`; harness runs that set `PORT_DISC_IMAGE`
or `PORT_DISC_DIR` themselves are not checked. The launcher applies the same rule in Rust (port/launcher/src/lib.rs
`check_disc`, its own ISO 9660 lookup and SHA-256; the crate builds offline), so Play stays off for a disc the
player would refuse.
- **Refused** (exit 2 with the reason, and a dialog in a windowed player), in this order: an image that is not ISO
  9660; no `SLUS_202.46` (image root, or the folder beside `PS2/`); a folder with no `PS2/`; no
  `PS2/AFS00.AFS`..`AFS03.AFS`; a `SLUS_202.46` whose SHA-256 is not the retail SLUS-20246 executable's
  (`46ab088e...`). A refused `--disc` is not saved in game.ini.
- **Named** in the log (`[host] disc: ...`), from a thread so the boot does not wait (the whole 214 MiB image takes
  about 1 s): the Redump image (SHA-256 `61d80f07...`) as `SLUS-20246 retail image (Redump)`; another image with the
  retail executable as `unrecognised SLUS-20246 image (...; data may differ, behaviour UNVERIFIED)`, which runs; a
  folder as `SLUS-20246 disc folder (retail executable)`. A CvS2 Pro patched image changes the executable, so it is
  refused as not retail until P131 names it.
- **Tests.** test_host_iso (`make -C port test`): SHA-256 vectors and the refusals on synthetic images and folders;
  `PORT_REAL_ISO=<iso>` also checks the real disc passes and is named as the Redump image. `make -C port playertest`
  cases 9-13: the image logged as Redump, the ./disc folder accepted, and a zero-filled file, a copy of the image with
  one ELF byte changed and one with its AFS02 record renamed refused (exit 2). `make -C port launchertest`: the same
  refusals on synthetic images and folders, and the real disc accepted and saved when it is at the repo root.

### Native live pad (P190, 2026-12-04)

- **Input** (bindings, ports and hot-plug: P100 below). `shims/host_pad_sdl.c` holds the SDL3 keyboard and gamepad map (first gamepad and the
  keyboard on pad 0, second gamepad on pad 1). The recomp's `host_pad.c` and the native host (`tools/wasm_host_pad.c`)
  both call it. In the module `port_pad_poll` asks the host through the import `port_pad_host_read` for both pads
  (per port a u32 libpad mask and four stick bytes, 16 bytes); -1 under node, with `PORT_HEADLESS=1` or without SDL3.
  `boot_slice` turns live input on only when `PORT_BOOT_PAD` is unset, so scripted runs never see it.
  `PORT_INPUT=keyboard|gamepad|split` (split: keyboard P1, first gamepad P2). Escape ends the run, as closing the window does.
- **Evidence.** The P68 trace is byte-identical with and without the change (both builds from the same HEAD);
  paritytest, fdtest, `test_wasm_native.py` (pad case: node and headless untouched, SDL3 fills all 16 bytes) and
  `make -C port test` pass; the recomp relinks. The user played a windowed run from the ISO with keyboard and gamepad
  (default and split). Found in that play: sprites glitch at the left wall (P195), sound glitches on the
  rotating-background stage (P196).
- **Play.** `<wasm2c>/boot_slice --disc <iso>` once; later just `<wasm2c>/boot_slice` (P160, section "Native player
  config and reports"). Before P160: `PORT_GPU=1 PORT_SAVE_DIR=save PORT_DISC_IMAGE=<iso> PORT_BOOT_PAST_TITLE=1
  PORT_BOOT_FRAMES=4294967295 <wasm2c>/boot_slice`.

### Controllers and keyboard (P100, 2026-12-07)

port/shims/host_pad_sdl.c turns SDL3 gamepads and the keyboard into the two pads' words. Keys and gamepad
buttons are set in the launcher (Controls tab, below), or in game.ini while the game is closed.

| Name | PS2 button (bit) | Gamepad default (SDL name) | P1 key | P2 key |
|---|---|---|---|---|
| `up` `down` `left` `right` | d-pad (0x10 0x40 0x80 0x20) | `dpup` `dpdown` `dpleft` `dpright`; also the left stick | `W` `S` `A` `D` | arrows |
| `lp` | square (0x8000) | `x` (left face button) | `U` | `Keypad 4` |
| `mp` | triangle (0x1000) | `y` (top) | `I` | `Keypad 5` |
| `hp` | R1 (0x800) | `rightshoulder` | `O` | `Keypad 6` |
| `lk` | cross (0x4000) | `a` (bottom) | `J` | `Keypad 1` |
| `mk` | circle (0x2000) | `b` (right) | `K` | `Keypad 2` |
| `hk` | R2 (0x200) | `righttrigger` | `L` | `Keypad 3` |
| `ppp` (all punches) | L1 (0x400) | `leftshoulder` | `P` | `Keypad +` |
| `kkk` (all kicks) | L2 (0x100) | `lefttrigger` | `;` | `Keypad Enter` |
| `lplk` `mpmk` `hphk` (punch + kick) | both buttons | none | none | none |
| `start` / `select` | 0x8 / 0x1 | `start` / `back` | `Return` / `Right Shift` | `Keypad 0` / `Keypad .` |
| `l3` / `r3` | 0x2 / 0x4 (the game ignores them) | `leftstick` / `rightstick` | none | none |

- **The layout is the PS2 default.** The game's own button config is `CS_Option_Work`+0x20 (0x517B70, eight u16 a
  player), filled from `option_init_tbl`+0x20 (0x39A5D0): 0..7 for both players. `sw_data_conv_sub` (0x19F8A0) takes
  button i of `init_key_tbl` (0x38AEF0) to `key_data_tbl`[config i] (0x38AF00): LP MP HP LK MK HK PPP KKK. The names
  above hold while that config is the default: the game's Options button config applies after these bindings, in fights
  only (`sw_set`); menus read the pad word as it is, so the host cannot simply undo the config.
- **Launcher.** Tabs: Play (disc, saves), Plugins, Controls. Controls (2026-12-09) lists the PS2 buttons, each with the
  move it has in the game's default Button Config, and sets one key or gamepad button per player. An input already in
  use moves from its old button: a key from either player, a gamepad input within its player. Only what differs from
  the defaults gets a game.ini line; "Reset to defaults" removes the lines of the device shown. Keys go by place on the
  keyboard and are shown with their US names. Not offered: Command and Windows keys, Caps Lock, the two keys SDL swaps
  on ISO Mac keyboards (`` ` `` and the one beside left Shift), and left stick directions (the stick is the lever already).
  Gamepad presses come from the game itself: `cvs2-game --pads` (`port_pad_sdl_watch_run`) prints connected gamepads and
  presses with game.ini's names, gamecontrollerdb.txt included, while the gamepad page shows; it ends when its stdin
  closes. `ACTIONS` in port/launcher/src/lib.rs repeats the defaults; `make -C port launchertest` compares the two.
  Tauri's CSP drops `style=""` attributes: use classes in ui/index.html.
  The arcade look is plain CSS and hand-drawn SVG with system fonts: no game art, logos or characters (user 2026-12-09).
- **Opposite directions** held together cancel (left + right, up + down), for keys and gamepad buttons.
- **Bindings.** `p1_pad_<name>=` and `p2_pad_<name>=` (the gamepad on that port), `p1_key_<name>=` and
  `p2_key_<name>=`; up to four inputs separated by `|`, or `none`. Example: `p1_pad_hk=b | rightx+`,
  `p1_key_start=Space`. Gamepad inputs are SDL's names, by position: those above, `guide`, `misc1`, `paddle1` to
  `paddle4`, `touchpad`, and stick directions `leftx-` `leftx+` `lefty-` (up) `lefty+` `rightx-` ... . Keys are SDL's
  key names (`Space`, `Left Shift`, `Keypad 1`, `,`); Escape (quit) and F11 (fullscreen) are refused. A default gives
  way to an input you bind elsewhere (the same player's gamepad, either player's keys), so a swap needs both lines. A
  bad line is ignored with a message in the log.
- **Stick.** The game reads the lever from the left stick when the d-pad is idle (`CS_IORead` 0x13BCD0) through its own
  eight-way table with a dead zone, so the host passes the stick on unchanged. Binding one of a stick's directions
  turns that stick into buttons only.
- **Which devices.** `input=both|keyboard|gamepad|split` (or `--input`, saved; `PORT_INPUT` wins). split: the keyboard
  plays P1 and the first gamepad goes to P2.
- **Ports.** The first gamepad is P1, the second P2. `p1_gamepad=` / `p2_gamepad=` keep a port for gamepads whose name
  contains the text (`auto` any, `none` no gamepad); the log names each one (`[pad] P1: ...`). Unplugged, a gamepad
  lets go of its buttons and the other player keeps their port; plugged back in (same serial number, else same
  connection, else same model) it gets its port back. Another gamepad plugged in takes the vacant port; a spare that
  was already connected takes it when one of its buttons is pressed. The game does not see the disconnection.
- **Unknown sticks.** SDL's mapping database covers Xbox, PlayStation, Switch Pro and most arcade sticks. For one it
  does not know the log gives the GUID; a `gamecontrollerdb.txt` (SDL's format) next to game.ini adds it
  (`PORT_GAMEPAD_DB`).
- **Tests.** tests/test_pad_sdl.c (`make -C port test`) uses SDL virtual gamepads and a poked keyboard state: each
  default, the P68 fight script played on two gamepads, keyboard + gamepad and keyboard alone (the words equal the
  script's every flip), the stick through the pad decoder, remapping, hot-plug, named ports, `input`, the mapping file.
  `make -C port playertest` case 7: the game.ini lines are applied on two launches and kept.

### Controller rumble (P230, 2026-12-09)

The game drives the motors itself: `Vib_req` (src/vib.c) queues a kind per player when the player's VIBRATE is ON
(Controller Settings; option byte 7, a bit per player) and `Vib_execute` sends `scePadSetActDirect` with the
small motor on (1) and the large at 255, then off after the kind's frames (vib_req_tbl__138 0x3BBFE0 on the disc:
4 to 80 frames). `Vib_execute` sends only while `Sys->unk_000[0]` is 2 (for a human player) or 3, or the pause
menu is open; which modes those are is UNVERIFIED.
- **Module.** shims/host_pad.c `scePadSetActDirect` calls the import `port_pad_host_rumble(port, small, large)`
  when the pads are live (`port_pad_live`), so a `PORT_BOOT_PAD` run never rumbles. SDL builds without the module
  call `port_pad_sdl_rumble` directly.
- **Host.** tools/wasm_host_pad.c `nh_pad_rumble` (both wasm2c and w2c2) calls `port_pad_sdl_rumble`
  (`SDL_RumbleGamepad` on the port's gamepad: small on = high-frequency motor full, large 0..255 scaled to 16 bits);
  nothing with `PORT_HEADLESS=1`, `PORT_PAD_REPLAY` or `PORT_PAD_RECORD_TEST`. Each command lasts at most 3 s (a
  backstop: the game sends the off), and the motors stop on exit. A port with no gamepad (keyboard) or one without
  motors says so once on stderr.
- **Strength.** game.ini `p1_rumble` / `p2_rumble`: a percent, 0 to 100 (an optional `%`, or off/on; default 100,
  no line), scaling both motors (host_pad_sdl.c `port_pad_sdl_rumble`). The launcher's Controls page, Gamepad, has a
  slider and a Test button per player on one row: Test writes `rumble <player> <percent>` to the running
  `cvs2-game --pads`, which reads game.ini (`input`, `p1_gamepad`, `p2_gamepad`), seats the gamepads as the game does
  at its start (rescan: first connected P1, second P2), shakes only that player's gamepad for half a second and
  answers `rumbled<TAB>player<TAB>percent<TAB>name` (no name: the port has no gamepad), which the page shows.
- **Default ON.** The desktop save flow (host_save.c auto_load, not the PSP or memory-card path) sets both VIBRATE
  bits before it builds the boot defaults, so a first run and RESET SAVE DATA start with VIBRATE ON. A save that
  exists keeps its own setting.
- **Tests.** port/tests/test_pad_sdl.c case `rumble` (a virtual gamepad's motor values at 100, 50 and 0%, bad
  values refused); port/launcher/tests/core.rs `rumble_strength`; port/tools/test_wasm_native.py `test_pad_rumble` (the import links and returns on node, wasm2c and w2c2,
  headless, live and under a stand-in). A PS4 controller took the command through `port_pad_sdl_rumble`
  (2026-12-09). Feeling it in a fight is the user's check.

### Recording live input as a pad script (P209, 2026-12-06)

`PORT_PAD_RECORD=<file>` makes the native executable write the run's live keyboard and gamepad input as a
`PORT_BOOT_PAD` script, both ports, from the first frame, on exit (window close, Escape, frame limit, a player
error; not after a crash signal or a freeze). The syntax is the recomp probe's `flip:mask:frames[:port]` (no port =
both pads), now in one place: port/shims/host_padscript.c (port/include/port_padscript.h) holds the parser the boot
program replays with (boot_slice.c `scripted_pad`) and the writer, and tests/test_pad_script.c round-trips random
recordings through both (`make -C port test`).
- **Exact replay.** The recorder is in the host (port/tools/wasm_host_pad.c). While recording it reads the devices
  once a frame and gives that word to every pad read of the frame, as a replayed script does (the script is applied
  once a frame in `port_on_input`); the buttons read in the frame the host counts as C (after C `port_host_frame`
  calls) are written at flip C. Sticks read as centred while recording: a script carries no stick bytes. Unchanged
  buttons extend the current entry, so the file is run-length (the P68 fight: 58 entries).
- **Replaying.** A pad script switches the save flow to the card screens (P191) and the staff credit off (P207), so
  replay a player recording with the player's defaults: `PORT_SAVE_FLOW=desktop PORT_STAFF_CREDIT=1
  PORT_BOOT_PAD="$(cat file)"`, from the saves the session started with. `PORT_PAD_RECORD` is ignored (with a log line)
  when `PORT_BOOT_PAD` is set. `PORT_PAD_REPLAY=file` (P208, "Native player config and reports") needs neither setting.
- **Test.** `make -C port padrecordtest` (port/tools/pad_record_test.sh): the P68 fight script goes in through the live
  path (`PORT_PAD_RECORD_TEST=<script>`, a test aid standing in for the devices, also headless) while recording; the
  recording replays to a state-hash trace byte-equal to the recorded run's, and both equal the plain scripted run
  (2,601 lines, card flow, tests/cards). `WINDOWED=1` records in a window on the GPU and replays headless: equal
  too (2026-12-06). paritytest and parityfight are unchanged by the shared parser. Not yet done with a person at the
  controls: the device read is the same `port_pad_sdl_read` the live game uses.

### Native sprites at the screen edge (P195, 2026-12-04)

A fighter walked to the left wall broke up in the native fight. flTransSS adds the GS drawing offset (flPs2State+0x384 and +0x388) to every tile corner, and `draw_tile` in port/shims/host_ss.c culls a tile whose sum leaves 0..0xFFFF. Retail `flInitialize` sets the offset to 0x800 - width/2 and 0x800 - height/2 (0x1350D8/0x1350E4); the port's `flInitialize` (port/shims/host_render.c) left it 0, so every tile crossing the left or top edge vanished. It now sets both, and port/tests/test_host_ss.c draws a sprite across the left edge (fails without the fix). The P68 trace and paritytest are unchanged; the user confirmed the wall in a windowed run. The other fight-frame differences seen then (sprite edges, tile seams, a paler Ryu) were the inverted texture filter (P154, "Native picture acceptance").

### Native sound keeps real time (P196, 2026-12-04)

- **Cause.** `port_snd_pump` (port/shims/host_snd.c) pushed one flip's share (about 800 frames) per flip, with a +-40 frame correction. A windowed fight that misses vsync runs at 30 flips a second, so the device drained between pushes. Windowed sweep fights (`PORT_GPU=1`, port/tests/pads/sweep/st00_C.pad and st01_A.pad, recomp cards, `PORT_BOOT_PAST_TITLE=1`): st00 (festival) ran at a 33.3 ms period in the fight and the queue was empty at about 570 pushes; st01 (Shanghai, the rotating-background stage the user heard) holds 16.7 ms with spikes to 34-43 ms and ran dry 4 times.
- **Fix.** `port_snd_pump_frames(nominal, queued, &target)`: below half the target the pump refills to it and raises the target by 1,600 frames (up to 4,800, 100 ms); above three quarters of a raised target it falls back one frame a push. A pump renders at most 4,096 frames in pushes of up to 2,048 (the static buffer stays 2,048 frames: a larger one moves the module layout and changed one P68 `sys_hash` row through a host pointer). The output keeps real time like the SPU2. After: st00 dry 4 times in the fight, st01 none. Headless runs (`queued` -1) are unchanged: P68 trace, PCM and the 74 requests are identical.
- **Logs.** Native host, stderr: `PORT_SND_STATS=1` (wasm_host_audio.c) every 5 s prints pushes, frames, the fewest frames queued at a push, the pushes that found it empty and the longest gap; `PORT_HAL_STATS=1` (wasm_host_hal.c) every 300 frames prints the frame period (median, p95, max), time in `end_frame` and texture creates/updates.
- **Frame rate (P197).** The game work is about 6 ms a frame; `end_frame` takes 13-21 ms on st00. At 1x every shader-blended run (`PORT_HAL_XBLEND_STATS=1`: about 269 a frame on st00, 212 on st01) ends the render pass and copies the whole render target (host_gpu_sdl3.c); scales 2 and up take none.

### Windowed GPU at 1x: shader blends by level (P197, 2026-12-05)

- **Cause.** Windowed sweep fights (`PORT_GPU=1`, scale 1, as P196) were GPU-bound: encoding took about 4.7 ms a frame and `SDL_WaitAndAcquireGPUSwapchainTexture` waited about 15 ms. st00 took about 330 target copies a frame (`PORT_HAL_XBLEND_STATS=1`, fight frames), each ending the render pass, copying and starting a new one. On the tile GPU every break stores and reloads the whole colour and depth targets. The stage models are the source: about 120 shader-blended triangle batches (about 4,000 triangles) a frame, GS blend `(Cs - Cd) * As >> 7 + Cd`, overlapping their own earlier triangles.
- **Tried first.** Copying only each run's box: end_frame stayed at about 19 ms (the breaks cost, not the copy). Continuing runs across batches: 332 -> 329 copies (the overlaps are real). Fixed function where it is exact (`ff_exact`: blend 0101 with every pixel's As 0 or 0x80, from one vertex alpha and the texture's alpha values, tracked per texture at create/update): 329 -> 309. Most stage batches filter a 0/0x80 alpha mask bilinearly or use vertex alpha 32 or 127, so they keep the shader blend.
- **Fix (host_gpu_sdl3.c).** Primitives whose pixels do not meet commute, so each primitive gets a level instead of a run: a shader-blended one one above the highest level among its pixels, any other the highest level itself. `s_end_frame` draws in level order (queue order within a level) with one copy before each level, covering that level's box. Coverage is a superset: P175 row spans for native triangles (computed once, ends trimmed with port_draw_triangle_x's test), `[floor, ceil)` boxes for native sprites, boxes one pixel wider for anything else. Nothing is stamped before the frame's first shader-blended draw. A batch whose primitives fall in several levels is regrouped by level. Its vertices are written to host memory first: reading the mapped transfer buffer back cost about 55% of the main thread.
- **After** (wasm2c, windowed, fight frames): st00 67 copies a frame (st01 53); end_frame 19-21 -> about 1 ms; period median 33.3 -> 16.67 ms; per-300-frame max 19-22 ms, one st00 window 31 ms (st01: no more 34-43 ms spikes). Period p95 is 17.4-18.9 ms. Pacing sleeps to absolute 59.94 Hz ticks (`port_wait_vsync`), so the period is tick-to-flip and varies with each frame's work. The guest slept before every st00 fight tick (minimum 0.13 ms, median 7.7 ms), so no frame missed one. The pre-fight menus at baseline had the same p95 spread (17.4-19.5 ms). Host work in the st00 fight is about 9 ms a frame (16.68 minus the median sleep) against about 6 ms in P196; the added cost is the level stamping (profile: `lv_prim`).
- **Equal to the CPU raster.** Headless readback (`PORT_HEADLESS=1`, `PORT_BOOT_SHOTS`): st00 and st01 fight frames 2600-4399 (10 each) and title frames 100-700 (11, including the 3D ranking) are byte-identical to `PORT_GPU=0`. `make -C port test`, `gputest`, `gpumixedtest` and `paritytest` pass.

### Native player config and reports (P160, 2026-12-05)

port/tools/wasm_host_player.c makes the native executable a player without touching the harness runs.
- **Player mode.** `--play`, `--disc` or `--save` on the command line, or no `PORT_*` variable in the environment
  (a desktop launch). Harness runs set `PORT_*` variables and keep their defaults (800 frames, stop at the title
  entry). The player sets, unless the environment does: `PORT_BOOT_PAST_TITLE=1`, `PORT_BOOT_FRAMES=4294967295`,
  `PORT_GPU=1`, `PORT_SAVE_DIR`, and `PORT_DISC_IMAGE` (a file) or `PORT_DISC_DIR` (`<folder>/PS2`). Options the host
  does not know are refused; the rest of argv (the P70 capture) goes to the guest.
- **game.ini** is in `port_save_dir` (where the recomp player kept it): `PORT_SAVE_DIR`, else ./save when ./save or
  ./portable.txt exists, else the per-user folder (macOS ~/Library/Application Support/cvs2, else
  $XDG_DATA_HOME/cvs2 or ~/.local/share/cvs2; what `SDL_GetPrefPath("", "cvs2")` gives). Keys: `disc=` (an .iso or
  a folder holding PS2/) and `save=` (where the saves go; game.ini stays put). The window keys are below (P205), the
  input keys above (P100). Other lines (the old recomp player's audio key) are kept as they are. `--disc` and `--save` are saved as
  absolute paths once the disc checks out. Precedence: environment, command line, game.ini, default (./disc; the
  game.ini folder). A missing disc exits 2 with a message (and a dialog in a windowed player).
- **Reports.** A wasm trap, a guest abort or stack overflow, a host signal (SIGABRT/SIGILL/SIGFPE/SIGTRAP; not
  SIGSEGV/SIGBUS, which the translated memory checks may use) or a freeze (no frame for `PORT_STALL_SECONDS`, default
  10, 0 = off, after the first frame; exit 3) writes `<save>/reports/<YYYYMMDD-HHMMSS>-<kind>/report.txt`: kind,
  message, frame, build (`git rev-parse --short` at build time, `-dirty` when port/ differs), translator, time and
  the `PORT_*` settings, plus a copy of game.ini. The guest reports its frame count after each frame through the
  import `port_host_frame` (port/tools/boot_slice.c; a no-op under node). The windowed player shows a dialog naming
  the folder (not for a freeze: the main thread is stuck). `PORT_NO_REPORTS=1` turns reports off,
  `PORT_NO_DIALOG=1` the dialogs.
- **What a player's report adds (P208, 2026-12-06).** Next to report.txt and game.ini, what a replay needs:

  | File | What |
  |---|---|
  | `pad.txt` | the session's buttons since boot, a pad script in the P209 syntax (no file when `PORT_BOOT_PAD` drives the pads: report.txt has that script) |
  | `sticks.txt` | stick bytes when a stick left the centre, `flip:port:frames:rrrrllll` a line (rx ry lx ly in hex) |
  | `saves/` | the `*.sav` files and `plugins.json` as they were at start (kept in memory; not the mc0/mc1 folders of `PORT_SAVE_FLOW=card`) |
  | `last_frame.png` | the last frame shown, at the render scale |
  | `game.log.tail` | the last 256 KiB of the log when stderr goes to a file (the launcher's last-run.log); harness reports too. It names the disc path |

  Recording is always on in player mode (off with `PORT_NO_REPORTS=1`): the devices are read at the first pad read of a
  frame, which is the game's own read just after the 60 Hz tick (`CS_IORead`). Sticks stay live, unlike under `PORT_PAD_RECORD`: the game takes the lever from
  the left stick when the d-pad is idle, and `Psw[6]`/`[7]` hold its raw x/y (src/cs_13B5A0.c `CS_IORead`). The last
  frame costs nothing while playing on the GPU: the render target is read back once, for the report, on its own thread
  with a 5 s limit in case the failure is inside the driver. The CPU raster's frame is copied at each flip (import
  `port_host_present`, player only).
- **Quitting (P231).** Escape opens a "Quit the game?" dialog (port/tools/wasm_host_hal.c `ask_quit`; the game waits and
  the freeze watchdog is held while it is open); F12 or closing the window quits at once. On the mode select, SELECT opens
  an EXIT GAME? YES/NO panel (port/shims/host_options.c `cs_main_menu03`, desktop only; a hint line sits right of the
  title bar), and YES fades out and quits through `port_hal_host_video` op 4. Escape, F11 and F12 cannot be bound.
- **Replaying a report (P208).** `python3 port/tools/report_replay.py REPORT_DIR [--runs N] [--disc ...] [--cpu]` copies
  saves/ to a work folder under try/scratch/p208, runs the native executable headless on it and compares kind and frame
  (exit 0 same, 1 different, 2 cannot be replayed). The input goes in through the live path (`PORT_PAD_REPLAY=pad.txt`,
  with the sticks.txt beside it), not `PORT_BOOT_PAD`, so the desktop save flow and staff credit stay on by themselves,
  sticks replay, and a long session need not fit in an environment variable. `PORT_NO_PACE=1` skips the 60 Hz waits:
  1,400 frames take about 7 s on the GPU, 56 s with `--cpu`. Enabled plugins are read from the player's own plugins
  folder (`--plugins` when the report was moved); reports do not copy them. A report from another build replays with
  a note.
- **Test.** `make -C port playertest` (port/tools/player_test.sh, headless, HOME in scratch): `--disc` written to
  game.ini and saves in the per-user folder; the next run takes the disc from game.ini; `--save` moves the saves and
  not game.ini; a missing `--disc` exits 2 and is not saved; `PORT_FORCE_FAIL=trap@120` gives exit 134 and a trap
  report at frame 120; `freeze@120` with `PORT_STALL_SECONDS=2` gives exit 3 and a freeze report at frame 120.
  P208: training.pad as live input to `trap@1400`, and with stick input to `freeze@1300`: the reports hold the input,
  the start saves and the frame, and two replays each give the same kind and frame, record the same input and end on
  the same picture (sessions on the CPU raster, replays on the GPU). Also run by hand in a window (2026-12-06): trap
  at 1x and freeze at 2x, both with the frame read back, both replayed.
  paritytest is equal (701 flips), `make -C port test`, savetest and test_wasm_native.py pass.

### Native window options (P205, 2026-12-06)

The recomp player's P99 video options, natively. The player (port/tools/wasm_host_player.c) reads them from game.ini,
each with a command-line override that is written back (other lines kept), and hands them to the window as
environment variables, which the SDL3 GPU backend reads when it opens the window (port/shims/host_gpu_sdl3.c
`open_window`). An environment variable already set wins (harness runs set them directly). A bad game.ini value is
ignored with a message; a bad option exits 2.

| game.ini key / option | Values (default first) | Variable | Effect |
|---|---|---|---|
| `window` / `--window` | `960x720`, WxH in points (320x240 to 7680x4320) | `PORT_WINDOW_SIZE` | windowed size; the size on exit is saved |
| `fullscreen` | `off`, `on` | `PORT_FULLSCREEN` 0/1 | borderless desktop fullscreen (no macOS Space); **F11** or **Cmd+Ctrl+F** toggles it live; the state on exit is saved |
| `aspect` | `4:3`, `stretch` | `PORT_ASPECT` | 4:3 with black bars, or fill the window |
| `scale` | `fit`, `integer` | `PORT_SCALE` | largest size that fits, or the largest whole multiple of the 448 lines (width 4:3 or k x 640); smaller than 448 lines falls back to fit |
| `filter` | `linear`, `nearest` | `PORT_FILTER` | filter of the scale-up blit |
| `vsync` | `on`, `off` | `PORT_VSYNC` 1/0 | swapchain present mode VSYNC, or IMMEDIATE (MAILBOX where that is missing); the game paces itself to 59.94 Hz either way (host_time.c) |
| `hidpi` | `on`, `off` | `PORT_HIDPI` 1/0 | draw at the display's pixel density (Retina) or at point size |

The frame is blitted from the render target into `port_gfx_fit_rect` of the swapchain (in 640x448 units, so integer
scale counts 448-line steps at any render scale), the rest cleared to black. `port_gfx_fit_rect` moved from
host_render.c to port/shims/host_fit.c so the native host links it (tools/wasm_native.sh, hal_replay). Presentation
only: the render target, its readback, headless frames and the state trace come before it, so paritytest is
unchanged. Key-downs reach the toggle from the host's event loop (wasm_host_hal.c); Enter is Start, so Alt+Enter is not
a toggle; Escape still quits (host_pad_sdl.c). The window size and fullscreen state are saved by an atexit handler in
player mode (quit, window close, frame limit; not after a crash signal or freeze). Deinterlace is dropped (native stays
448 progressive); render scale and texture filters are the game's Options ("VIDEO options" below). The window opens at
`[video] window ...` in the log, naming every setting.

Fullscreen at start goes through the same switch as F11, from the windowed size (fixed 2026-12-06, found in the user's
play): a window created fullscreen was a screen-wide window for its first 20 frames on macOS, which overwrote the saved
`window=` and came back on leaving fullscreen.

Test: `make -C port playertest` cases 7 and 8 (headless): game.ini values and options reach the variables (read from
a trap report's settings), options are written back with the other lines kept, `filter=bogus` is ignored with a
message, `PORT_HIDPI=0` in the environment wins over `--hidpi on`, and `--scale huge` exits 2.

### macOS app and launcher (P105 with P146, 2026-12-05)

`make -C port app` (port/tools/make_app.sh) writes `build/app/CvS2.app` (gitignored). It takes the native game that
`make -C port bootslice-native` built (it does not rebuild it) and prints that the bundle contains code derived from
the user's disc, so it is never published, uploaded or committed. The bundle has these parts:
- `Contents/MacOS/cvs2-launcher` is the launcher, a Tauri app in port/launcher. Its build output goes to
  build/launcher. `icons/` is generated from docs/images/app-icon.png (the user's art, 2026-12-08).
- `Contents/MacOS/cvs2-game` is the native game. It is relinked to `Contents/Frameworks/libSDL3.0.dylib`, a copy
  of Homebrew's library. The build checks that SDL3 needs only system libraries.
- `Contents/Resources/NOT-FOR-DISTRIBUTION.txt` is a notice saying the bundle must not be shared.
- Info.plist gets the controller keys from port/launcher/Info.plist (`GCSupportsControllerUserInteraction`,
  `GCSupportedGameControllers`).
- The whole bundle is signed ad hoc.

The launcher window has three parts:
- **Disc.** Pick an .iso or an extracted disc folder. It must pass the player's disc check (P206, "Native disc
  check" below; `check_disc` in port/launcher/src/lib.rs). The choice is saved as game.ini `disc=`, keeping every other line, as the
  player's `ini_set` does. Play stays off until the disc checks out. A Finder launch therefore never reaches the
  player's "No disc set" error.
- **Mods.** Import a `.cvs2plugin` or `.zip` (plugin.json at its top or inside one top folder) or a folder, with a
  picker or by drag-drop. The import is checked against the same rules as `host_gameplay.c` `apply_manifest`
  (format 1, game, id, name, version, `min_engine` <= 2, the kind's object). It is staged in
  `plugins/.staging-N` and installed after a confirm, which names any version it replaces. Zip entries that
  escape the folder are refused.
  - Each mod can be turned on or off (writes `plugins.json`, sorted) or removed (folder deleted after a dialog).
  - The list shows refusals and conflicts both ways. When two gameplay mods or two texture packs are on, it notes
    that only the first by id applies; render plugins are refused (P199: they are the game's VIDEO options).
- **Play.** Runs `cvs2-game --play` with the `PORT_*` environment cleared (except `PORT_SAVE_DIR`) and
  `PORT_NO_DIALOG=1`, in the game.ini folder, logging to `<save>/last-run.log`. The launcher hides while the game
  runs. When the game exits, the launcher comes back with any new report (crash or freeze kind, a Show report
  button) or the player's `[host]` message (exit 2).

Folders follow the player: game.ini in `PORT_SAVE_DIR` or the per-user folder; plugins and plugins.json in the
save dir (game.ini `save=`, else the same folder). Tests: `make -C port launchertest` covers game.ini editing, disc
checks, import from a folder and zips, refusals, unsafe zips, enable, disable, replace, remove and conflicts on
generated fixtures. The player test (port/tools/player_test.sh) passes on the bundled cvs2-game too.
Texture packs: docs/plugins.md "Texture packs" (P198).

**Windows and Linux (P146, 2026-12-08).** `port/tools/make_package.sh` (`make -C port app` off macOS) puts
`CvS2` (the launcher, the one program in sight) and `game/` (`cvs2-game` and SDL3) in `build/app/CvS2-<os>-<arch>/`,
with a .tar.gz or .zip, and runs `release_check.py --no-disc` on it.
- Linux ships the SDL3 that `port/tools/sdl3_linux.sh` builds from source: Debian's links about 40 system libraries.
  The launcher needs the system's WebKitGTK 4.1, and the glibc of the build system (Debian 13) or newer.
- Windows needs the WebView2 runtime (part of Windows 11). The launcher starts the game without a console window and
  writes `disc=` without the `\\?\` prefix.
- Plugin ids must be safe folder names on every system (no dot at either end, no Windows device name).
- CI (run 47942619226) on both: the 8 launcher tests, one of which starts the packaged game with no disc, and the
  launcher window open for 15 s.
- Linux x86-64 under Rosetta with the real disc: the launcher accepts it, Play reaches an arcade fight by keyboard, on
  Vulkan (lavapipe) with sound through PulseAudio, and the launcher returns when the game ends. Slow there.
- Not run: the launcher with the real disc on Windows.

### Saves like a desktop app (P191, 2026-12-05)

Native wasm32, and the PSP over its system savedata (port/psp/README.md "Saves"); port/shims/host_save.c overrides game functions (shim wins, the matched body stays as `<name>__matched`). `PORT_SAVE_FLOW=card`, or any `PORT_BOOT_PAD` script, keeps the PS2 card flow: those scripts were recorded against the recomp's card screens.
- **Storage.** The game still builds and checks its own images (`make_savedata`, `anal_vms_image`, src/vms.c). The bup/Vms calls are answered from plain files in `port_save_dir()` (per-user folder; `PORT_SAVE_DIR` overrides): system.sav (0x13A0: options, records, unlocks, colour and groove edits), replay0-9.sav, network.sav, written as `.tmp` then renamed. One save location; the second PS2 slot reads as absent.
- **Boot and autosave.** `auto_load` loads system.sav, or writes a fresh one, in one frame with no window. `AutoSave` writes at once and is always on. Unlock notices still show.
- **Options.** Entry 4 draws RESET SAVE DATA in the other entries' lettering, put together from their own sheets (AFS02 #184, host_options.c `label_draw`), where the MEMORY CARD model was drawn (`draw_work_model_sub`). It opens a yes/no screen (NO first); YES deletes the files and reloads the image `make_savedata` built before the first load (the boot defaults).
- **Edits.** `memory_card_move` saves or loads system data and edits at once. Leaving the colour editor (EXIT, CHARACTER CHANGE) with unsaved changes runs the game's own save step (`ce_save`) and then leaves, with no prompt. Leaving the groove editor with changes stores both edit grooves as `mode_save` does and writes system.sav, with no prompt. The mode select EDIT description (`menu_mes_tbl[14]`) says edits are saved on leaving, not that a System File must be on a Memory Card.
- **Replays.** The card picker goes; the ten slot headers are read and the replay mode's own slot screen follows.
- **Checks.** `make -C port savetest` (port/tools/save_roundtrip.sh: autosave on leaving Options, reload, RESET YES, reload). Headless frames (`PORT_BOOT_SHOTS`) of boot, Options, reset, colour edit exit and VS replay save/load show no card wording. `paritytest` is unchanged (card flow).

### VIDEO options (P199, 2026-12-07)

port/shims/host_options.c, desktop flow only. Options has a ninth entry, VIDEO, between DISPLAY ADJUST and RESET SAVE
DATA: cursor value 8, the game's own 0-7 unchanged. While EXTRA is locked the later entries move into its empty row; once
it is unlocked nine rows share the height of eight. DISPLAY ADJUST stays, but its offset has no effect in the SDL3 window
(`flPS2SetDispalyXY` is only read by the old SDL2 path).

- **Screen.** PICTURE (NORMAL, 4K CRISP, or CUSTOM when the rest matches neither), RENDER SCALE (1X-5X, FIT), SPRITES and
  3D STAGES (NATIVE, NEAREST, BILINEAR, SCALE2X, SCALE4X), WIDESCREEN (OFF, 16:9; P145, below), EXIT. LEFT/RIGHT change a value; cancel or EXIT leaves.
- **Applied at once.** The host (wasm_host_hal.c `nh_hal_video`, import `port_hal_host_video`) applies a change before the
  next frame: `port_hal_sdl3_set_video` remakes the colour, copy and depth targets and carries the picture over. The log
  names scale, filters and their source. Readback (headless frames) stays 640x448; `PORT_HAL_SHOTS=frame,...` writes the
  target at its own size (hal_N.ppm).
- **Stored** in game.ini on leaving (keys: docs/plugins.md); every other line stays.
- **Above 1x** sprites are drawn at their true edges, without the half pixel of the 1x rule, blends are fixed function and
  Z is not rounded, so a scaled frame is not a bit-exact enlargement. 1X/NATIVE is the vanilla path, unchanged.
- **Cost.** P68 fight headless (with readback), host time in end_frame: 8.3 ms at 1x, 10.2 ms at 5x 4K CRISP.
- **Texture packs** (P198) show above 1x only (docs/plugins.md "Texture packs").
- **Checks.** `make -C port videotest` (4X, 4K CRISP, NORMAL: live, saved, next start; NORMAL equals the vanilla frame; a
  render plugin is refused), `launchertest`.

### Widescreen (P145, 2026-12-08)

A true 16:9 picture: Options, VIDEO, WIDESCREEN or `widescreen=on` in game.ini; off by default. Desktop program with the GPU
path, and the PSP (below); the CPU raster stays 4:3 (`port_wide` is the constant 0 outside the wasm module).

- **Frame.** 854x448: 107 columns more on each side of the game's 640, same pixel shape (854/640 x 4/3 = 1.779). The game
  keeps its screen coordinates and projections; port/shims/host_wide.c adds the offset when a vertex goes to the HAL and
  opens the scissor. Clip space (`flPS2CLIPPROJ`) and the effect cull (`cpExecuteClay`, x -200 to 840) reach past the new
  edges. `port_hal_sdl3_set_width` remakes the targets live; a window of the old frame's shape follows.
- **Game state is untouched.** Only drawing functions are replaced: camera (`camera_move` 0x145DB0: x = 1.625 x scroll),
  scroll limits (`ScrollInit` 0x2C0D00: x +-0xC0, y 0 to 0x20) and fighters' walls (`pl_range_ck` 0x274A10: scroll +-0xA0)
  are the game's, so fighters still turn at the 4:3 edges. The P68 state trace is the same with the option on and off.
- **Fight HUD.** Drawn on the gauge grid (`draw_game`, src/draw_1788B0.c): each work moves to the frame edge on its side; the
  timer and round calls stay in the middle, and so does every work that lies inside the timer's diamond (columns 256 to 384:
  groove badge 0x21, groove points 0x3E). The top bars (gauge set ids 0 to 0x11: life, red, frame, grey, the green bar) are
  stretched by 365/258 about their inner end (column 280, right 360), so they still run into the diamond (user 2026-12-11). Names go with their bars (`FontPut` from `draw_playe_name`).
- **Fades, super flash.** A flat `flps0D00` quad over 0 to 640 covers the frame.
- **Diamond wipe and menu backdrop.** Enlarged evenly by 854/640 (wipe: chain 9, src/screen.c, about the centre; backdrop:
  permanent model set `model_work`+0x60 ids 0-6, about the bottom edge). Menus and text are centred at their own size; the
  mode select's and character select's bars and panels run out to the frame edge. Logo and system message screens are black at the sides.
- **Story scenes.** Arcade scenes built for 640 columns (dm20, the stage behind panels, and dm21 to dm25) stay 4:3 with black
  sides; the TV noise before the ranking does too. Opening, champion scene, staff roll and ranking fill the frame.
- **Stages** (`stage_type`). Where a stage's art ends inside the frame, the same art stretched to 854/640 of its width is
  drawn first and the Z buffer cleared (`stage_under`). The 4:3 picture is always covered, so the stretched one covers the
  frame. Widest strip filled this way, of 107 columns, measured with `PORT_BOOT_SCROLL` over the whole scroll range:

| Stage | Left | Right | What shows |
|---|---|---|---|
| st00, st01, st0a, training | 0 | 0 | own art everywhere |
| st02 desert | 79 | 78 | sky both sides; at the right end the dunes' mirror image, over torn mesh |
| st03 windmills | 76 | 61 | clouds left, ground at the right end |
| st04 London | 58 | 78 | fog, street front at the right end |
| st05 ice | 97 | 74 | ice wall at the left end, sky and a second iceberg right |
| st06 rooftop | 99 | 78 | building at each end, sky in the top corners |
| st07 arena | 87 | 67 | sky, at most 32 lines in the top corners |
| st08 castle roof | 71 | 71 | sky and town |
| st09 burning city | 85 | 79 | dark buildings, sky |

Only the two side strips take the stretched art (scissor), and the blend levels (P197) are stamped inside the scissor only.
Frame time headless with readback, a fight at the left end, off -> on: st00 15.3 -> 13.8 ms, st02 13.6 -> 13.4, st05 9.3 ->
13.9, st06 10.0 -> 14.0, st09 12.4 -> 13.1 (one run each). Not yet timed in a window.

The fill is the stage's own art, not new art: its joint shows at the ends of the scroll on st04, st05 and st08 (and faintly
in st08's sky elsewhere). Test aid: `PORT_BOOT_SCROLL=frame:ff00ff` steps the fight camera through its range and draws the
stage alone over that colour. `make -C port videotest` covers the option (live, saved, next start, off again).

**PSP** (2026-12-11; `widescreen=on` in settings.txt, the default; port/psp/README.md). The same rules in host_wide.c, but the GE
transforms the models, so a placement is a change of the screen mapping (`psp_gu_2d_set_view`), not of the vertices. A HUD
work's side comes from its last frame, or a first pass that only measures (`psp_gu_2d_measure`); panels whose ends move
alone go through the CPU (`psp_gu_mesh_warp`). The sides are not a second drawing of the stage (too slow on hardware: London
257 late frames of 3,600 against 29): after the stage, `port_wide_sides` copies the 4:3 picture stretched by 854/640 from the
frame buffer into the side strips where the depth is still 0 (`psp_gu_2d_copy_columns`), and desert and ice clear to a sky
colour (`port_wide_clear`) for the art's soft edges. A faint straight joint shows at their far edges. PPSSPP frames of the nine VS stages, arcade, survival, options and the selects were looked at beside the desktop's.

### Native picture acceptance (P154, 2026-12-06)

Every frame of `try/parity_baseline` compared with the native picture (one-off scripts, diff images and sheets in
`try/scratch/p154`: `fieldcmp.py`, `simcmp.py`, `fnew/`).

**How a baseline PNG relates to a native frame.** The PNG of flip N shows what native draws in flip N-3: the PS2 side
kicks its display list at `flFlip`, swaps buffers at the next vblank and the probe latches the shown buffer. This holds
on every frame with motion. The PNG is two 224-line fields woven by the probe (recomp `weave_fields`): the newer field
is exact, the other is stale or interpolated. The recomp drew both fields at the same half-line offset (identical HUD
rows), so its PNG sits up to one line off. `parity_check.sh` therefore compares the native shot of N-3 with one field
(`parity.py frame --woven`).

**Fixed in native:**

- **Texture filter inverted.** `flPS2SendRenderState_TEX1` (0x127C70) sends NEAREST when operation bit 0x10000 is set and
  LINEAR when it is clear; the host did the opposite. Fighters were blurred, with seam lines at tile edges and paler
  colours, while the stages, HUD and menus were point-sampled. This was all three P195 differences.
- **No clear at the buffer swap.** `flInitialize` passes clear = 1 to `sceGsSetDefDBuffDc` (0x1352DC), so every PS2 frame
  starts black with Z 0. The host kept the last picture: the memory-card box stayed four flips after its screen ended and
  showed under the CRI logo's fade.
- **Clear colour one frame late.** `flFlip` (0x1358F0) sends the clear packet before it kicks the list the frame built, so
  `bg_set` in `Main_Loop` applies to that same frame. `port_frame_clear` (host_render.c) clears before a frame's first
  draw. If a frame draws before it sets the colour, the new colour still shows one frame late.
- **`flMISCGetSerialID`** (0x34C8D0, the replay header's "P2") was the last game-called `fl*` stub.

**Result** (field pixels off by more than 8, of 143,360): title 60, 156, 457, 458 and p68 600, 793, 794: 0. CRI logo 377.
Ranking (title 600, 700, 701) 21,715-25,789, order select 8,413, fight 10,041-11,493 (were 33,841-38,580, 15,041 and
18,329-24,724).

**Intended:** what is left is native's 448 progressive lines against 224-line fields. With native drawn as a 224-line
field (temporary y / 2 in the CPU raster) the ranking falls to 1,352-1,861, order select to 595 and the fight to
1,727-2,036: single lines at edges and tile borders (rounding), no missing draw.

**Not covered by the recomp's baselines:** it left no mode picture (`last.png` of all ten modes was one boot frame, flip
150; dropped in TD-115). Menus and fights outside the P68 script were looked at in a replay of real play (5,131 flips,
39 frames). The mode pictures the sweep compares since TD-115 are native ones: they catch a change, not an old fault.

**Stubs and holes.** Of the `fl*`/`pl*`/`ml*` names linked game code takes from the shims (109), none is a hole and none a
no-op stub. The game-called holes left are lobby, modem, keyboard and dictionary code (library, not linked); the only
game-called no-op stubs are `modem_module_initialize`, `sceSifCallRpc` and `FlushCache`.

### Port credit in the staff roll (P207, 2026-12-06)

The recomp's P140 credit, natively: the ending staff roll opens with DECOMP & PORT (red heading) over MR BRAINZ and
LLM VIBES (white names), drawn by the game itself, then the game's own roll from CAPCOM VS. SNK 2 / STAFF on.
port/shims/host_staff.c defines `staff_roll01` 0x2D3040, which wins over the matched one (wasm_link "shim wins";
src/ unchanged) and calls it as `staff_roll01__matched`. On the roll's first call (`staff_ptr` 0x3F25FC still at
`staff_tbl` 0x398B90, set by `staff_roll00`) it points `staff_ptr` at our 44 bytes (7 lines: blank, heading, blank, two
names, two blanks) followed by a copy of the game's table up to its 0xFF (2,100 bytes, copied at run time; nothing
from the disc is stored), and logs `[staff] staff roll starts; credit added (44 + 2100 bytes)`. Table codes are in
the shim's header (as the recomp's README listed them: glyph codes, 0x8n colour, 0x9n size, 0xA0+n centre, 0xFE end
of line, 0xFF end of roll).

On by default; `PORT_STAFF_CREDIT=0` turns it off. Like the save flow (P191), it is off by default when
`PORT_BOOT_PAD` replays a script, so the arcade mode sweep keeps the baseline's timing past the ending
(`PORT_STAFF_CREDIT=1` turns it on there). The roll is 280 frames longer with the credit (7 lines x 40).

Checked 2026-12-06 (headless, port/tests/pads/modes/arcade.pad with the mode sweep's ONE_HP p2 / FULL_HP p1, cards
port/tests/cards, `PORT_BOOT_SHOTS=21300,21500,21780`, try/scratch/p207/, ignored): the roll starts at flip 21127 as
on the recomp, with the credit log line at 21128; at 21500 the frame shows DECOMP & PORT in red over MR BRAINZ and
LLM VIBES, with the game's CAPCOM VS. SNK 2 line coming in below; with `PORT_STAFF_CREDIT=0` frame 21500 shows the
game's CAPCOM VS. SNK 2 / STAFF and PLANNER, and the credit run shows the same at 21780 (280 frames later) with our
names above. The two state traces are byte-identical through flip 21800 (the hashes do not cover `staff_ptr`), and
the credit-off run against the frozen arcade baseline has no difference outside the allow list. paritytest and
`make -C port test` pass.

## 4. PS2Recomp services and their native replacements

The recomp was removed in P202 (2026-12-06; its files are in commit 0069085d). This table is the record of what
replaced each of its services; P201's note lists what players and developers got only from it and the tickets that
carry those gaps (P205-P210, P198, P199).

Evidence: the union of 31 coverage logs (P65 boot, P68 fight, P87 stage/groove sweep; 1,349 matched game, 55
asm game, 530 library bodies, 41 overrides ran), the recomp's `overrides.txt`, `init_thunks.cpp`, `sound_hle.cpp`,
and a scan of `jal` targets in the retail ELF. The P89 mode sweep has no coverage logs, so mode-only paths are
under-counted. The scan sees direct calls only.

**Game code (non-library TUs) calls 269 library functions directly: 136 have a real shim body, 57 are matched C,
3 are no-op stubs, 73 have neither.** Its only direct EE kernel / SIF calls are `FlushCache` and `sceSifCallRpc`.
Threads, semaphores, alarms, interrupt handlers and DMA are used by the libraries underneath, so a source port that
replaces the libraries at the API the game calls needs no EE scheduler.

| Service in the recomp | Native replacement | Ticket |
|---|---|---|
| Recompiled EE bodies, dispatch table (P86), runtime loader, crt0 | compiled `src/` (0 game holes, every mode; section 2 "Every mode") | P157 |
| Host `main`, init and frame loop (guest `main`, `CS_System_Init`, `flFlip` pacing P93/P94) | matched `main` under a host program, `host_time.c` pacing (section 2, done) | P153 |
| EE threads, semaphores, interrupts, INTC/DMAC handlers, alarms (`InitAlarm`, `mcHearAlarm`, `wait_alarm`) | none: no direct game caller. Their users (ADX, pad, card, net) are replaced above | none |
| VSync (`VSync`, `VSync2`, `vsync_spin`, `vblank_interrupt`, `vblank_e_handler`, `interrupt`) | the guest loop calls the game's VBlank work (`VBlankInIrq`); `sceGsSyncV[Callback]` in `host_time.c` (done) | P153 |
| `FlushCache`, `SyncDCache`, EE cache, COP0 | no-op | none |
| DMA / VIF / GIF (`dma_send`, `dma_wait`, `flPS2DmaInterrupt`, `flTransSS`) and scratchpad | none: only flib uses them; replaced at the `fl*` API | P154 |
| GS packet decode, CPU raster, GS GPU backend (`gs_raster`, `gs_gpu`, P104/P142/P143) | `fl*` draw calls to the host HAL (`host_draw`, `host_render`, `host_hal`); whether to keep a GS-packet layer and reuse `gs_gpu` is decided in P154 | P154 |
| `libgraph` / double buffer (`reset_graph`, `set_def_dbuff_dc`, `display`, `make_load_image`, `flip`) | host window and present | P154 |
| VU1 interpreter and translated microprograms (P92/P110/P111) | not used: `flExecuteClay` drawn by `host_clay` / `host_motion` | P154 |
| VU0 macro mode, MMI, `lq/sq` | no game use beyond struct copies; flib/libvu0 math is `host_math.c` | none |
| EE FPU rounding and special values (P07, `ee_fpu.h`), game libm (`tanf`, `atanf`, `powf`) | explicit operations and newlib (section 3, done) | P156 |
| flib init, heap and misc thunks (`flInitialize` and resume slots, `flAllocMemory`, `flGetFrame`, `copy`, `square_root`, `flMeltTransTerminate`, `BMP_2`/`PIC_2` refusals) | `host_mem.c`, shims | P154 |
| Texture packs and render plugins (P113/P114/P144) | same data formats at the new HAL | P154 |
| IOP, SIF, RPC, IRX loading (`sif_load_module`, P109) | none | none |
| Sound driver HLE (`sd*N`, `adxf_open_ck`; `sound_hle.cpp` over `host_snd.c`) | call `host_snd.c` directly | P155 |
| Pad (`scePad*` runtime handlers, `host_pad`) | `host_pad` / `host_padglue` | P155 |
| Memory card (`sceMc*`) | desktop save files, `host_save.c` (section 3 "Saves like a desktop app"); `host_mcglue` / `stubs_mc` for the card flow | P191 |
| CD and disc image (`sceCd*`, P97) | `host_file`, `host_iso` | P155 |
| Native matched bodies (P85) | all bodies are native | none |
| Config, launcher data, crash and freeze reports, determinism record (P96/P99/P102/P27) | disc/save settings and trap/freeze reports in the native host (section 3 "Native player config and reports"); parity harness against the recomp | P160, P158 |

## 5. Library TUs kept as asm: how each runs

All 254 TUs that `config/library_tus.txt` classes as library (2,645 functions) fall in one group below. "Hidden" means the
feature is not offered and the entry points return a failure; nothing is matched. Some of these TUs have matched C
already; it is compiled only where a group says so.

| Group | TUs | Native treatment | Ticket |
|---|---|---|---|
| Host C runtime: newlib stdio/string/malloc | `abort abs assert calloc close quorem errno fclose fflush cleanup fiprintf sflags fopen fputc fputs free_117340 fseek fstat sfvwrite fwalk setlocale lseek smakebuf malloc_1183D0 malloc_118408 mbtowc memchr memcmp memcpy memmove memset malloc_119208 balloc open printf read lflush sbrk init_11A580 kill sprintf sread strcasecmp strcat strchr strcmp strcpy strcspn strlen strncat strncmp strncpy strstr strupr vfiprintf vfprintf vsprintf swbuf write swsetup` | host libc; text formatting equals newlib's for every format the game has (below) | P155, P192 |
| libm and libgcc soft float / 64-bit | `ieee754_1102B0 ieee754_1105E8 ieee754_110B08 ieee754_110E10 ieee754_1116A0 ieee754_111A80 kernel_111BB8 kernel_111E08 kernel_112970 kernel_112B48 kernel_112CA0 kernel_1135F0 kernel_1136F8 atan copysign cos fabs floor isinf isnan matherr rint scalbn sin atanf copysignf cosf fabsf finitef floorf isnanf scalbnf sinf tanf atan2 sqrt powf sqrtf divdi3 fixunsdfdi floatdidf moddi3 muldi3 udivdi3 umoddi3 pack fpadd fpcmp` | compiler runtime for integer and double helpers; float libm is newlib with EE float operations (section 3) | P156 |
| Not needed: boot, kernel, SIF/IOP, debug (used only beneath replaced APIs) | `crt0 rfu000 sceresetttyinit scesdc disableintc topthread scedeci2open queueinit kputchar scesifsendcmd request scefs scesifinitiopheap lf scesifresetiop dintr supplement` | not linked; `FlushCache` no-op; `sceSifCallRpc`'s only linked caller is `Ave_SifCallRpc` (src/ave.c, the TCP/IP wrapper), never entered offline (below) | P159 |
| libgraph, libdma, libvu0 | `scegsresetgraph scegsresetpath scegssetdefdispenv scegsputdispenv scegszbufaddr scegssetdefdrawenv scegssetdefclear scegsputdrawenv scegssyncv scegssyncpath scegssetdefloadimage scegssetdefstoreimage scegsexecloadimage scegsexecstoreimage scegssyncvcallback scegssethalfoffset scegssetdefdrawenv2 scegssethalfoffset2 scegssetdefdbuffdc scegsswapdbuffdc memclr scevu0applymatrix` | `stubs_graph`, `stubs_dma`, `stubs_vu0`, `host_math`, `host_time`; bodies only where the game calls them | P154 |
| libcdvd, libpad, libmc | `scecd scecdread scecdgeterror scecdbreak scecdreadclock send scemcinit` | `host_file`/`host_iso`, `host_pad`, `host_mcglue` | P155 |
| flib (graphics, memory, math, asset parsing) | `flupdatesspalette flps2dmasend flmatmul33 flgethierarchynum flps2sendrenderstate flps2setmaterialdata flreleaseclayhandle flps2addmatrix flcreatetexturehandle flps2vraminit plahigetmodelnum convertmodelmeshamo plbmpsetcontextfromimage plbmpgetpixeladdressfromimage plmatinit plvertexgetsize` | host shims at the `fl*`/`pl*` API; missing today: `flPS2CreateTextureHandle`, `flPS2CreatePaletteHandle`, `plAMOGetMaterialList`, `plAMOCreateClayFromImage`, `plTIM2Set*`, `plPIC*`, `plVertexGetSize` | P154 |
| flib pad/card glue | `flinitphasestarted flupdate` | `host_padglue`; matched C where pointer-safe | P155 |
| CRI ADX, file system and stream joints | `ps2criadxinit adxamp adxb_2EA838 adxb_2EA8A0 adxb_2EB1C8 adxb_2EBC28 adxb_2EC7F0 adxb_2ECBA0 adxcrs adx_2ED4A0 adx_2EDA88 adxerr adxf_2EE458 adxf_2EE470 adxf_2EE5E8 adxt_2F0518 adxt_2F0540 adxm adxrna adxsjd adxstm adxps2_2F33C0 adxps2_2F3558 adxt_2F36B0 adxt_2F4EF0 adxt_2F5220 adxpd cvfscallusrerrfn srd dtr dtx dvci_2F9568 dvci_2F9D60 htci_2FA770 htci_2FB1D0 lsc_2FBDE0 lsc_2FC6A0 lsc_2FC6C8 lsc_2FC750 lsc_2FC878 ps2rna rnacrs sjcrs sjmem sjrbf sjuni sj sjrmt sjx` | replaced at the ADXT/ADXF calls by `host_snd` (ADX decode) and `host_file`; internals not linked. `svm` is listed below | P155 |
| Tamsoft sound | `ps2tamsndmoduleinit ps2tamsndinit ps2tamsndcontroll tmsndoutputmode tmsndportstop makebuff` | `host_snd` behind `sd*N`. `tmsndportstop` also holds `Adx_init`, `adxLoadPT`, `adxf_open_ck` | P155 |
| Game code inside library-classed TUs | `flcreatetexturefrommemory` (`main`, `CS_System_Init`, `Palette_Init`, `Texture_Init`, render begin/end), `svm` (`SurvivalDemoMain`, `dc13_*`), `here` (`HereDemoMain`), `sceusbkbsetreadmode` (`sd*N`), `ad_3591B0 ad_35B320 ad_35E570 ad_35F780 ad_363460 ad_3654C0 ad_3675B0` (`AdDemoMain`) | matched C compiled; reclassify as game code and match it (user decision 2026-11-27, D37); host bodies only until then. `flcreatetexturefrommemory` is done (P153) | P162, P163 |
| USB keyboard | `sceusbkbinit setresult usbkbdm` | hidden: no keyboard connected | P159 |
| Network, modem, lobby | `comsifcallrpc modem_19ADC0 modem_2DF580 lobby sock tcpinitialize pppgetstatus` | hidden: the retail menu cannot select network mode (P89) | P159 |
| Kana-kanji input dictionary | `apiask dic tmp api free_34CE70 free_356B90` | hidden with the network UI; no offline path enters it (below) | P159 |

### Refused calls (P159, 2026-12-07)

- **Nothing hidden is linked.** The link takes `tools/game_tus.py`'s TUs; `HIDDEN` in port/tools/native_trace.py lists
  the TUs of the four hidden or not-needed rows above, and test_native_trace.py fails if one is linked. What the linked
  network code names in them resolves to asm-hole stubs (logged, 0, abort under `PORT_BOOT_STRICT=1`).
- **Refused services.** The generated stubs of the modem, SIF, USB keyboard and kernel groups (`tools/gen_stubs.py`
  `REFUSED`) print `[refused] name` at their first call, fail (-1; `modem_module_initialize` 1, a failure with a dialog
  in `nwSetMenu_ModemRealize`, where 0 would wait for ever) and abort a strict run. `FlushCache` stays a no-op.
- **Strict runs.** The P68 fight and every mode of the sweep, `PORT_BOOT_STRICT=1`, on the traced
  build below: 0 holes, no `[refused]` line, parity accepted. The same runs enter none of 254 functions of the linked
  kana-kanji dictionary TUs (0x34CE70-0x358390), its key input, `ave`, `dialing` and `adns` (`WATCHED`; `OFFLINE` names
  the three functions of those TUs that do run offline and have nothing to do with the network or the dictionary:
  `kbd_reset_ck` answers 0 unless Sys+0x46 is 5, `plClayGetPrimitiveSize`, `AutoSaveInit`).

### Text formatting (P192, 2026-12-07)

port/tools/native_trace.py builds a traced copy of the native slice (the generated C is patched on its way to the
compiler; the normal build is untouched) and checks what it logged:

```
python3 port/tools/native_trace.py build <wasm>/boot_slice.wasm OUT     # then mode_sweep.sh with BIN=OUT/boot_slice PORT_NATIVE_TRACE=trace.txt
python3 port/tools/native_trace.py check try/scratch/modes/nat_*/trace.txt
python3 port/tools/native_trace.py formats ; python3 port/tools/native_trace.py protos <wasm>
```

- **formats** (static): 241 call sites of `sprintf`, `printf`, `GTrPrint`, `pause_pr`, `plReport` and `MMSG` in src/,
  109 formats read from the ELF. Conversions: `% 3d % 4d %+3d %02X %02d %03d %04d %08d %10u %1c %1d %2d %3d %3s %4d %5d
  %6d %8u %c %d %s`. No float, pointer or `long` conversion (a `long` is 64 bits on the EE, 32 here). Each format with
  edge arguments (0, limits, long and Shift-JIS strings with 0x5C bytes), 1,199 cases, gives the same bytes and count
  in musl and in newlib 1.9.0's own `vfprintf` (third_party/newlib, tools/newlib_fmt.c).
- **check** (what ran): over P68 and the sweep, 32 callers, 55 formats, 24,705 distinct calls: the text the game got
  equals newlib's every time. `PORT_GPU=1 PORT_NO_PACE=1` (still headless) makes the sweep several times faster.
- **protos**: all 236 calls of a variadic function in the guest IR are varargs calls, also where an adapter sits between.
  Through a `()` declaration with as many arguments as the callee has wasm parameters there would be no signature clash,
  so tools/adapter_scan.py would not see it.

## 6. Order of work

1. P149 (done): wasm32 slice at the title entry.
2. P151 and P152 (done, sections 3 and 2); P150 (needs the Match row).
3. P153 host main (done), P156 float parity (done) and P161 every game TU linked (done); then P160, P162, P163; P154 and P155 picture, sound, input, saves;
   P158 parity against the recomp.
4. P157 (done 2026-12-02): every mode runs natively with strict holes and none reached; P177 (done): the only game
   difference after loads (pet1e arguments) fixed, the rest is host I/O latency; load-latency parity aid P183.
