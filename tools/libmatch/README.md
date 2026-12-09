# tools/libmatch — library code matched with ee-gcc (kept, not built)

Library and SDK code in the ELF stays as INCLUDE_ASM (user decision, see CONTEXT.md **Open decisions**).
This folder keeps the trials that showed it *can* be matched with GCC, so the work is not lost if that
decision changes. Nothing here is part of `ninja`, `configure.py` (which only builds `src/**`), the
matching queue or the game INCLUDE_ASM count.

| Path | What |
|---|---|
| `Dockerfile` | image `eegcc` (linux/amd64 + libc6:i386) that runs decomp.me ee-gcc builds from `$EEGCC_DIR` (default `~/.cache/eegcc`) |
| `gcccmp.py` | compile one C file, diff one function against a splat `.s` (cmpfn-style normalisation, assembled with the compiler's own gas). Importable: `target`, `objdump_fns`, `diff_count` |
| `gccscore.py` | byte-exact scorer (2026-12-09): compiles a file in the `eegcc` container (`cvs2_gccscore`), links its relocations against `build/SLUS_202.46.elf` (or `$GCCSCORE_ELF`) and compares the bytes, string literals and jump tables with the ELF. `--installed` re-checks every file in `adx/` and `sdk/`. Compilers: `ee-gcc2.9-991111` (default), `ee-gcc2.9-991111-01` (float code), `ee-gcc2.9-991111+as2.96` (2.9 compiler with ee-gcc2.96's gas, which fills delay slots with volatile loads/stores: sceDmaPause, sceDmaPutStallAddr, sceDmaReset, VSync); the first line of a file names it when not the default |
| `adx/` | CRI ADX: 723 functions, one file each, all byte-exact under `gccscore.py --installed` (2026-12-09; this includes `ADXT_SetOutVol` and `ADXT_Stop`, which the older name-based check missed as tail calls) |
| `sdk/` | Sony SCE: 346 functions, byte-exact under `gccscore.py --installed` (first four trials `sceDmaGetChan`, `sceMcMkdir`, `scePadGetSlotMax`, `sceGsSetHalfOffset`, see `sdk/NOTES.md`) |
| `matched.txt` | the 1,235 matched functions (`TRACK NAME`: 723 adx, 346 sdk, 166 libgcc); `tools/readme_progress.mjs` counts the ones still INCLUDE_ASM into the README library row. Update it when a match is added or dropped |
| `libgcc/` | libgcc + newlib: **166 functions MATCH** (`matched.txt`; tables: upstream sources `results.txt`, 24 byte-exact with patches/flags `held.txt`) |
| `libgcc/held.py` | re-verify `held.txt`: upstream + `fp-bit.sce.patch` + `newlib.sce.patch` in a gitignored work dir, each function scored byte-exact by `gccscore.py` |
| `libgcc/supplement/` | `supplement_crt0` (SCE crt0, not newlib): C written from the asm, MATCH |
| `libgcc/sprint/` | `__sprint` / `__sbprintf` (TU `sprint`, classed library 2026-12-01): C written from the asm, both MATCH with ee-gcc 2.9 (D43) (`libgcc/sprint/README.md`) |

The 2026-11-26 additions (Gemini 4 Carbon) combine m2c (`mipsee-gcc-c` / `mipsel-gcc-c`) CPU sweeps (including `-O2` tentative `.sdata` `%gp_rel` globals and external tail-call `j` relocations up to 250 instructions) with bounded `lib-matcher-v2` closer waves, kept only when the instruction diff is 0 and the relocation symbol set equals the asm's; the first line of each file gives the flags when they differ from `-O2 -G0`. Re-check: compile each file in the `eegcc` image and compare with `gcccmp.diff_count` against `asm/nonmatchings/<tu>/<fn>.s`.

Compiler for all three: **ee-gcc 2.9-ee-991111** (decomp.me `ee-gcc2.9-991111`), `-O2 -G0`; libgcc/newlib
also need `-Wa,-mips4` (otherwise the bundled gas adds a hazard nop after `mfc1`).

## libgcc / newlib (from branch `claude/amazing-fermat-4f2dc5` @ daeca76f, 2026-10-15)

Upstream sources are **not committed** (third-party code). Fetch them into `libgcc/` before re-running;
`.gitignore` here keeps them out of git:

- **gcc-2.95.2**: copy `gcc/config/fp-bit.c`, `gcc/libgcc2.c`, `gcc/longlong.h` into `libgcc/`, the
  `gcc/ginclude/*.h` headers, `gcc/glimits.h` as `limits.h` and `gcc/proto.h` (if present) into `libgcc/shim/`
  (keep our `shim/float.h`), then `patch -p0 -d libgcc < libgcc/fp-bit.sce.patch` (`run_all.sh` only; `held.py`
  patches its own copy).
- **newlib-1.8.2** (`https://sourceware.org/pub/newlib/newlib-1.8.2.tar.gz`): copy `newlib-1.8.2/newlib`
  to `libgcc/newlib`.
- Ours: `tconfig.h`, `defaults.h`, `machmode.h` (stubs for building libgcc2.c standalone), `sf-bit.c`
  (`#define FLOAT` + fp-bit.c), `shim/float.h`, `fp-bit.sce.patch`, `newlib.sce.patch`, `held.txt`, `held.py`,
  `supplement/`, `libcmp.py`, `newlib_batch.py`, `run_all.sh`.

Re-run: `tools/libmatch/libgcc/run_all.sh [asm/nonmatchings dir]` (rewrites `results.txt`, name-blind instruction
compare). Byte-exact check of the `held.txt` functions: `tools/libmatch/libgcc/held.py [FN...] [-v]` (container
`cvs2_gccscore`, symbols from `build/SLUS_202.46.elf` or `$GCCSCORE_ELF`; fetches nothing, exit 1 on any miss).

Findings (UNVERIFIED beyond the 2026-10-15 run):
- **softfloat** (`fp-bit.c -DUS_SOFTWARE_GOFAST`, SCE names dpadd/fpadd/litodp…): 30/30 MATCH. SCE patch:
  `pack_d` and `unpack_d` use the bitfield struct unconditionally; `unpack_d` flushes denormals to CLASS_ZERO
  as `if (fraction == 0 || 1)`, keeping the dead denormal arm (removing it costs `__unpack_d` a nop).
- **libgcc2.c `-DL_<name>`**: `__divdi3 __moddi3 __udivdi3 __umoddi3 __muldi3 __fixunsdfdi __floatdidf` MATCH.
- **newlib**: stdio, reent wrappers, signal, mprec (all 17), dtoa + quorem, vfprintf helpers, mallocr
  `_free_r`/`_malloc_trim_r`/`_calloc_r`, malloc/free, libm sqrt/sin/cos/tan, wrappers, floor, scalbn, copysign, isnan…
  Some pair by code, not name (`__sigtramp` == compiled `raise`): use `results.txt` column 2.
- **Not stock newlib**: str*/mem* (14 funcs) are SCE EE-optimised (lq/psubb/pcpyud); no public source.
- **2026-12-09 library swarm** (`held.txt`, 24 byte-exact): the libm float near misses are stock newlib-1.8.2
  built with `ee-gcc2.9-991111-01` (the float files, kf_cos/kf_sin included) and `-fno-builtin`; atan,
  e_atan2, e_rem_pio2, `_raise_r` are stock too. mallocr `-DMALLOC_ALIGNMENT=16 -DSIZE_T_SMALLER_THAN_LONG`
  (`_malloc_r`, `malloc_extend_top`). `newlib.sce.patch`: `vfprintf`/`vfiprintf` call CHECK_INIT themselves,
  not `_VFPRINTF_R`; `rint`'s `w` is not volatile. `__unpack_d`/`__unpack_f` need `fp-bit.sce.patch`.
  `supplement_crt0` is SCE crt0 code, written from the asm (`supplement/`).
- `libcmp.py` best-matches every function in one compiled file against each target `.s` (names ignored;
  `%lo`/`%gp_rel` zeroed, so data layout is not compared). `newlib_batch.py` maps newlib TU functions to
  source files (fdlibm `e_/ef_/k_/kf_/s_/sf_/w_/wf_` naming, else grep).

Target `.s` files come from the local `asm/` tree only; never copy them here (`.gitignore` blocks `*.s`).
