# NOTES.md — verified findings

## Disc (NTSC-U SLUS-20246, VER 1.01)
- Boot ELF: `SLUS_202.46` (4.85 MB), entry 0x100008. IOP modules in `MODULES/` (CRI ADX, Tamsoft sound, modem/HDD for network play).

## ELF
- **Not stripped**: .symtab has 13,902 functions + 10,172 data symbols with original names (e.g. `pl22_appear`, `pl22_win1`). No STT_FILE entries, so no per-object file list.
- Single loadable segment `main` 0x100000–0x3F1F00 (filesz), memsz to 0x56B300 (bss). `heap` starts 0x56B300.
- Extra sections: `.relmain` (relocations, 0xD6710 bytes), `.mwcats` (Metrowerks), `.reginfo`.
- Mostly plain C (only ~55 names contain `__`, mostly runtime/libs).

## Compiler
- `.comment`: **"MW MIPS C Compiler (2.4.1.01)"** = Metrowerks CodeWarrior for PS2, *not* EE-GCC.
- Libraries seen: sce libs (libcdvd etc.), CRI ADX (`ADXT_*`), GCC-built libc/fdlib pieces (`__gnu_compiled_c`).
- Flags: unknown (TBD).

## Arcade-port check
- Native EE code, not an emulator wrapper (character code e.g. `pl22_*` is compiled MIPS). Original is NAOMI (SH-4).

### Compiler binaries (user-supplied, gitignored)
- `mwcps2-2.4-001213` (decomp.me naming), extracted to `tools/compilers/mwcps2-2.4-001213/`.
- `mwccps2.exe` and `mwldps2.exe` embed **"MW MIPS C Compiler (2.4.1.01)"**, which matches the ELF `.comment` exactly.
- 32-bit Windows PE binaries; need wibo or Wine (x86) to run.
- SHA-256: mwccps2.exe 98d3fb6f…6c06294, mwldps2.exe 9d161412…40e2737, asm_r5900_elf.exe 6f215bcc…6683b3, LMGR326B.DLL bd9415ab…737e8

### Running the compiler
- `tools/mwcc.sh` → wibo 1.2.0 (`tools/bin/wibo-macos`, x86_64 Mach-O under Rosetta). **Runs natively on macOS, no Docker needed.**
- Smoke test OK: `-c -O4` on a trivial function emits an ELF32 MIPS-III relocatable. Codegen not yet compared to the game.
- Colima (vz + Rosetta) + Docker CLI also set up as a fallback (`linux/amd64` verified).

## Memory map (vram, from crt0 + symbols)
| Range | Content | Evidence |
|---|---|---|
| 0x100000–0x1000D0 | crt0 (entry 0x100008) | ELF entry, disasm |
| 0x1000D0–~0x36B044 | code, 13,900 named functions | .symtab STT_FUNC |
| 0x36B080–0x37C780 | **VU microcode** (~70 KB, 64-bit lower/upper pairs, NOP = 8000033C/000002FF) | byte pattern; no symbols. Kept as bin. |
| 0x37C780–0x3F1F00 | data/rodata/sdata (mixed; not yet split). First jumptable 0x3813A0 | splat hint |
| 0x3F1F00–0x56B300 | bss (crt0 clears with `sq` loop) | crt0 disasm |
| 0x56B300– | heap | `heap` section |
- `$gp` = **0x3F7C70** (crt0 `move $gp,$a0`). Globals like `Sys` accessed via `%gp_rel`.

## Compiler flags (in progress)
- `pl22_win1` (9 instrs, tail call `j pl_char_move`) matches with **-O3 or -O4**; -O2 keeps a stack frame. Need larger functions to pin down O3 vs O4 / scheduling / -sdata threshold.

## splat
- `config/cvs2.yaml`; symbols from ELF via `tools/elf_syms.py` → `config/symbol_addrs.txt` (names only, 24,074 entries). Duplicate local names get `_ADDR` suffix.
- All code in one `c` subsegment (`src/main.c`, INCLUDE_ASM per function) because the ELF has no file list. Splitting into real translation units comes later (watch for alignment padding between functions).

## Build pipeline (configure.py → build.ninja)
- C: `mwccgap` (vendored submodule, pinned) runs MWCC via wibo; INCLUDE_ASM functions assembled with GNU as (`-march=r5900 -mabi=o64`, prelude `include/gap_prelude.inc` sets `noreorder`) and spliced in.
- Data/bins: GNU as `-mabi=eabi` (must match MWCC's ELF flags `eabi64, 5900`, else ld "32-bit with 64-bit" error). Bins via `.incbin`.
- Link: GNU ld with splat's script; `objcopy -O binary`; `tools/check.py` compares to `disc/SLUS_202.46`.
- `tools/fix_vu0.py`: COP2 (VU0 macro) instrs → `.word` (spimdisasm syntax rejected by GNU as; 24 funcs). Byte-identical.
- Symbol names: `$` → `__`, `@` → `anon_` (MWCC static locals/anonymous consts; invalid for GNU as/ld). Duplicate locals get `_ADDR` suffix.
- Full build of `main.c` ~4–5 min (13,900 INCLUDE_ASM).
- objdiff: `objdiff.json`; `expected/` = snapshot of a matching build (`cp -r build expected/build` once check passes).
- Ghidra 12.1.4 (brew) + ghidra-emotionengine-reloaded v2.1.38 in `~/Library/ghidra/ghidra_12.1.4_PUBLIC/Extensions`. Headless needs `JAVA_HOME=/opt/homebrew/opt/openjdk@21`. Local project in `ghidra/` (ignored).

## Milestone: byte-identical rebuild (2026-10-14)
- `ninja` → `OK: byte-identical` against disc/SLUS_202.46. `expected/build` snapshot taken for objdiff.
- Fixes needed: per-function `.text` alignment (`tools/fix_align.py`: 16, or 8 for the 618 GCC-lib funcs at 8-aligned addresses), `emit_subalign: False`, case-insensitive name collisions (7 pairs, e.g. `type0A_move`/`type0a_move`) suffixed with `_ADDR`.
- After changing symbol names: delete `src/main.c` before `configure.py --split` (splat never overwrites C files).

## Player work struct (PLW) — evidence log
- `+0x07` (s8): sub-state step index. `pl22_win` switches on it (jump table 0x390420 → pl22_win1/2/3…); `pl22_win1`/`win2` increment it. **Likely** one of Capcom's `routine_no[]` bytes (UNVERIFIED naming).
- `+0xB3` (s8): sign tested in `pl22_win3` before `score_wait_set()`. Meaning unknown.
- `+0x1D9` (u8): index into `win_chr_tbl__57` in `pl22_win2`. Meaning unknown.
- `Sys` (gp-relative pointer) `+0x125` (s8): when non-zero, `pl22_win1` does not advance the step. Meaning unknown.

## Ghidra scripting
- `tools/ghidra.sh <Script.java> args…` runs scripts from `tools/ghidra/` against a read-only snapshot (works while GUI is open). `Decomp.java fn…` prints C and references.
