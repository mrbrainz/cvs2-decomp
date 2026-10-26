# port/recomp: static recompilation spike (session 68)

Tool: PS2Recomp (github.com/ran-j/PS2Recomp, commit e5636981a1c9), cloned to tools/compilers/ps2recomp/ (gitignored).
Generated C++ is disc-derived: it lives only in a scratch dir, never in git. Results: port/READINESS.md 7.5.

## Build (macOS arm64, Homebrew cmake + ninja, AppleClang; deps via CMake FetchContent)
```
cd tools/compilers/ps2recomp
cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Release -DPS2X_BUILD_RUNTIME=OFF -DPS2X_BUILD_TEST=OFF -DPS2X_BUILD_STUDIO=OFF
cmake --build out -j8
```
Runtime (ps2xRuntime/ps2xIOP) not built yet: it is only needed to link and run generated code (milestone 2).

## Run
```
out/ps2xAnalyzer/ps2_analyzer build/SLUS_202.46.elf $SCRATCH/cfg.toml   # uses ELF symbols (11,889 + sub_*)
out/ps2xRecomp/ps2_recomp $SCRATCH/cfg.toml                             # ~5 s, 14,274 .cpp files
```
Config notes for next time:
- Our ELF has one `.main` section (text + data). The analyzer emits 365 `sub_*` functions for 0x36B080..0x3F1E90
  (VU1 microcode + .data): all 189 error functions are there. Restrict to < 0x36B080 or skip those `sub_*`.
- The analyzer auto-stubs SDK names (sceGs*, _printf, ...) to runtime handlers and patches COP0/CACHE.
  Our override list (shim names) goes in `general.stubs`/`skip` the same way; guest->host ABI is still to be defined.
