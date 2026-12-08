# tools/libmatch — library code matched with ee-gcc (kept, not built)

Library and SDK code in the ELF stays as INCLUDE_ASM (user decision, see CONTEXT.md **Open decisions**).
This folder keeps the trials that showed it *can* be matched with GCC, so the work is not lost if that
decision changes. Nothing here is part of `ninja`, `configure.py` (which only builds `src/**`), the
matching queue or the game INCLUDE_ASM count.

| Path | What |
|---|---|
| `Dockerfile` | image `eegcc` (linux/amd64 + libc6:i386) that runs decomp.me ee-gcc builds from `$EEGCC_DIR` (default `~/.cache/eegcc`) |
| `gcccmp.py` | compile one C file, diff one function against a splat `.s` (cmpfn-style normalisation, assembled with the compiler's own gas). Importable: `target`, `objdump_fns`, `diff_count` |
| `adx/` | CRI ADX: 438 functions, one file each. 436 MATCH with exact relocation symbols (re-verified 2026-11-26); `ADXT_SetOutVol` and `ADXT_Stop` (2026-10 trials) match instructions but name a different callee than the asm (`ADXRNA_SetOutVol`, `ADXCRS_Unlock`) (NOTES.md, CRI ADX section) |
| `sdk/` | Sony SCE: 119 functions MATCH with exact relocation symbols (re-verified 2026-11-26; first four trials `sceDmaGetChan`, `sceMcMkdir`, `scePadGetSlotMax`, `sceGsSetHalfOffset`, see `sdk/NOTES.md`) |
| `matched.txt` | the 699 matched functions (`TRACK NAME`: 436 adx, 119 sdk, 144 libgcc); `tools/readme_progress.mjs` counts the ones still INCLUDE_ASM into the README library row. Update it when a match is added or dropped |
| `libgcc/` | libgcc + newlib: **144 functions MATCH** (`matched.txt`; table of the 142 from upstream sources `results.txt`) |
| `libgcc/sprint/` | `__sprint` / `__sbprintf` (TU `sprint`, classed library 2026-12-01): C written from the asm, both MATCH with ee-gcc 2.9 (D43) (`libgcc/sprint/README.md`) |

The 2026-11-26 additions (Gemini 4 Carbon) combine m2c (`mipsee-gcc-c` / `mipsel-gcc-c`) CPU sweeps (including `-O2` tentative `.sdata` `%gp_rel` globals and external tail-call `j` relocations up to 250 instructions) with bounded `lib-matcher-v2` closer waves, kept only when the instruction diff is 0 and the relocation symbol set equals the asm's; the first line of each file gives the flags when they differ from `-O2 -G0`. Re-check: compile each file in the `eegcc` image and compare with `gcccmp.diff_count` against `asm/nonmatchings/<tu>/<fn>.s`.

Compiler for all three: **ee-gcc 2.9-ee-991111** (decomp.me `ee-gcc2.9-991111`), `-O2 -G0`; libgcc/newlib
also need `-Wa,-mips4` (otherwise the bundled gas adds a hazard nop after `mfc1`).

## libgcc / newlib (from branch `claude/amazing-fermat-4f2dc5` @ daeca76f, 2026-10-15)

Upstream sources are **not committed** (third-party code). Fetch them into `libgcc/` before re-running;
`.gitignore` here keeps them out of git:

- **gcc-2.95.2**: copy `gcc/config/fp-bit.c`, `gcc/libgcc2.c`, `gcc/longlong.h` into `libgcc/`, the
  `gcc/ginclude/*.h` headers and `gcc/proto.h` into `libgcc/shim/` (keep our `shim/float.h`), then
  `patch -p0 -d libgcc < libgcc/fp-bit.sce.patch`.
- **newlib-1.8.2** (`https://sourceware.org/pub/newlib/newlib-1.8.2.tar.gz`): copy `newlib-1.8.2/newlib`
  to `libgcc/newlib`.
- Ours: `tconfig.h`, `defaults.h`, `machmode.h` (stubs for building libgcc2.c standalone), `sf-bit.c`
  (`#define FLOAT` + fp-bit.c), `shim/float.h`, `fp-bit.sce.patch`, `libcmp.py`, `newlib_batch.py`, `run_all.sh`.

Re-run: `tools/libmatch/libgcc/run_all.sh [asm/nonmatchings dir]` (rewrites `results.txt`).

Findings (UNVERIFIED beyond the 2026-10-15 run):
- **softfloat** (`fp-bit.c -DUS_SOFTWARE_GOFAST`, SCE names dpadd/fpadd/litodp…): 28/30 MATCH. SCE patch:
  `pack_d` writes through the bitfield struct unconditionally, `unpack_d` flushes denormals to CLASS_ZERO.
  Near: `__unpack_d` 1 extra nop (label alignment), `__unpack_f` 12.
- **libgcc2.c `-DL_<name>`**: `__divdi3 __moddi3 __udivdi3 __umoddi3 __muldi3 __fixunsdfdi __floatdidf` MATCH.
- **newlib**: stdio, reent wrappers, signal, mprec (all 17), dtoa + quorem, vfprintf helpers, mallocr
  `_free_r`/`_malloc_trim_r`/`_calloc_r`, malloc/free, libm sqrt/sin/cos/tan, wrappers, floor, scalbn, copysign, isnan…
  Some pair by code, not name (`__sigtramp` == compiled `raise`): use `results.txt` column 2.
- **Not stock newlib**: str*/mem* (14 funcs) are SCE EE-optimised (lq/psubb/pcpyud); no public source.
- **libm float near misses**: kf_cos/kf_sin assembled by a different gas (literal `cvt.w.s`); e_atan2,
  e_rem_pio2(f), ef_pow, kf_tan, atan(f) far (different fdlibm revision; try newlib 1.9/1.10).
- Other near: `_vfprintf_r` 70, `_vfiprintf_r` 32, `_malloc_r` 393, malloc_extend_top 7, rint 10.
- `libcmp.py` best-matches every function in one compiled file against each target `.s` (names ignored;
  `%lo`/`%gp_rel` zeroed, so data layout is not compared). `newlib_batch.py` maps newlib TU functions to
  source files (fdlibm `e_/ef_/k_/kf_/s_/sf_/w_/wf_` naming, else grep).

Target `.s` files come from the local `asm/` tree only; never copy them here (`.gitignore` blocks `*.s`).
