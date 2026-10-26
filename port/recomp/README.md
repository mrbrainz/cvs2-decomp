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

## Override ABI (milestone 2: not started, session 69 stopped at 73% usage)
Plan: guest RAM is one host array, guest addresses 32-bit; `general.stubs` entries bind to host handlers; thunks for the
383 global symbols in port/build/libport_shims.a. Override list = READINESS 7.2 MMIO/COP0 rows + VU1 users (to list).

## FPU gap (proposed patch, not applied)
Host FPU rounds to nearest; EE cvt.w.s truncates. The generated code uses nearbyintf (e.g. 0x2F4BF0). Proposal: emit
`(int32_t)truncf(x)` with EE saturation (NaN/+big -> 0x7FFFFFFF, -big -> 0x80000000) for cvt.w.s in the recompiler's
FPU emitter, or set the host round mode to toward-zero (fesetround(FE_TOWARDZERO)) around guest code. Apply only if needed.
