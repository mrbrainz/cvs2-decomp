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
- Flags: **`-O3,p`** (= `-opt level=3,speed`), default sdata threshold (8). See "Compiler flags".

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

### MWCC PS2 Register Move Codegen: `paddub` (D02 findings)
- **`paddub rd, rs, $zero` (0x70000028) is MWCC's standard 128-bit GPR move instruction.**
  On the Sony Emotion Engine (R5900), all 32 GPRs are 128 bits wide. To copy an entire 128-bit register without truncating to 32 bits (like `addu`) or 64 bits (like `daddu`), MWCC PS2 emits `paddub rd, rs, $zero` (parallel add unsigned bytes with 0).
- **Does NOT require 64-bit or 128-bit (`u128`) argument types (hypothesis in D02 disproved).**
  Ordinary 32-bit `int`, pointer, or 64-bit types all emit `paddub` whenever a register-to-register move is required:
  - Return / argument pass: `int f(int a) { return a; }` emits `jr $ra; paddub $v0, $a0, $zero`.
  - Zeroing a register: `int f(void) { return 0; }` emits `jr $ra; paddub $v0, $zero, $zero`.
  - Passing constant zero: `void call(void) { g(0); }` emits `jal g; paddub $a0, $zero, $zero`.
  - Caller-saved register copy across calls: `void f(void *p) { g(p); g(p); }` emits `paddub $s0, $a0, $zero; ...; paddub $a0, $s0, $zero`.
- **Diagnosis of `if_read7` / `sw_read7` / `es_read7` "target-only paddub" diff:**
  - In `if_read7`, the C implementation is:
    ```c
    void if_read7(PLW *wk) {
        a0_work_calc(1);
        if_read_sub(wk);
    }
    ```
  - In the target binary, `$a0` (`wk`) is saved into `$v0` across `jal a0_work_calc` via `paddub $v0, $a0, $zero`.
  - MWCC only chose `$v0` (instead of saving `$s0` on the stack) because `a0_work_calc` is a `static` function in the same TU whose body only touches `$a0` and `$v1`. Interprocedural register allocation in MWCC knew `$v0` was preserved across `a0_work_calc`.
  - In earlier permuter/automatch attempts, `if_read7` was decompiled by m2c as `if_read_sub(a0_work_calc(1));` because m2c mistook `$v0` after `a0_work_calc` for its return value.
  - As a result, the m2c draft never used incoming `wk`, omitting the entry copy `paddub $v0, $a0, $zero` (reported as `target-only paddub; similarity 0.958`, diff=1). The permuter could never bridge the gap because the underlying call graph was wrong.
  - Fully resolved in R71 (commit 52d8178) by defining `a0_work_calc` as `static` in `em_184520.c`, matching `es_read7`, `if_read7`, and `sw_read7` byte-for-byte.

### MWCC PS2 `helper_use_regs[0]` leak across multi-file builds (D19 / D23 / D27 findings)
- **Root cause of the ~61-function `a2/a3/t0` vs `a0/a1/a2` register-shift cluster:**
  - In `mwccps2.exe` (`2.4.1.01`, `mwcps2-2.4-001213`), PS2 MIPS CodeGen records synthesized runtime-helper argument registers in static `helper_use_regs[7]` at VA `0x5355C8` (`[0]` GPR mask at `0x5355C8`, `[1]` FPR mask at `0x5355CC`).
  - `setup_helper_arg` (`VA 0x4A2500`) ORs GPR argument bits into `0x5355C8` (`0x4A259D`, e.g. `0x30` = `$a0 | $a1` for 2-arg `double` helpers `dpadd`/`dpsub`/`dpmul`/`dpdiv`/`_dpf*`) and FPR bits into `0x5355CC` (`0x4A25F7`, `$f12` for `(s32)`/`(s16)` float casts -> `fptosi` at `VA 0x49EC40` and `(u32)` -> `fptoui`).
  - `emit_runtime_helper_jal` (`VA 0x4A24D0`) passes `0x5355C8` to `emit_jal` (`VA 0x4A1700`), which marks every bit in `0x5355C8` as `OPERAND_USE` (`0x4A1939`), and `0x4A24EB..0x4A24F6` contains an empty `0..6` loop that never clears `0x5355C8`.
  - In a multi-file `mwccps2.exe -O3,p -c a.c b.c ...` build (CodeWarrior IDE batch compile), once an earlier TU emits a 2-GPR-arg `double` helper (`set_136DB0` `0x136DB0` `dpadd`, `plmatinit` `0x1399E0` `dpmul`, `draw_13D3E0` `0x13D3E0` `_dpflt`), `0x5355C8` remains `0x30` (`$a0 | $a1`) for every subsequent TU in that process. Every later synthesized `fptosi`/`fptoui`/`litodp`/`_dpfle` call (from C casts/conversions, *not* explicit `fptosi()` C calls) therefore marks `$a0` and `$a1` used, making them live backward up to the preceding `jal` or function entry.
  - Same-TU siblings without float-to-int casts (`pls26` `type08_int`/`type0D_int`) and all 159 already-matched `fptosi`/`fptoui` functions in `src/` (0 CFG counterexamples writing a non-arg `$a0`/`$a1` temp on a `jal`-free path to `fptosi`/`fptoui`) are unaffected (`0` byte changes across 131 functions in `pls26`, `move_284F70`, `bat`, `pls1a`; 11/11 tested D19/D26 targets score `MATCH` in `try/scratch/d19_h12/repro_0x5355c8.py`).
- **Build reproduction (D27, 2026-11-24):** `tools/mwcc_seeded.py` compiles every TU linked after `set_136DB0` in `config/cvs2.yaml` (402 TUs) as `wibo mwccps2.exe FLAGS -o TMP/ __mwcc_seed.c SRC`, where `__mwcc_seed.c` is one `double` addition (emits `dpadd`, leaving `0x5355C8 = 0x30`) and its object is discarded; `configure.py`, `tools/tucmp.py` and `tools/cmpfn.py` pick it per TU (`MWCC_SEED=0/1` forces it off/on for experiments). Full build byte-identical with it; 60 of the 61 register-shift targets then matched with plain C casts (832 -> 772 game INCLUDE_ASM). Draft rule for these TUs: write float->int conversions as `(s32)`/`(s16)`/`(u32)` casts, never as explicit `fptosi()`/`fptoui()` calls.

### MWCC float-literal `hascall` garbage reorders call arguments (D30 findings, 2026-11-24)
- **Symptom:** splicing a matched C function in front of another C function can rotate the next function's float-constant argument loads (nfDisp `f12/f13/f14` order) with `#pragma schedule off` too, so it happens at code selection, not in the scheduler. Seen on cs_menu_007 -> dc00_mes_disp, tk_dialog_mv04_0032E5A0 -> tk_disp_user03, omake_window -> omake_sub_mess00, and tk_eff_mv_00329FF0's own first call. MWCC_SEED=0 changes nothing.
- **Root cause (mwccps2.exe 2.4.1.01, Ghidra on a scratch copy):**
  - The primary-expression parser `FUN_00467e40` (CExpr.c range), token -2 (float literal) at VA `0x467F90`: allocates the ENode with the local-heap bump allocator `FUN_00432aa0(0x28)` (never clears) and writes only type `0x33` (EFLOATCONST), cost, flags, rtype and value (`0x467F9A..0x467FBD`); bytes +4 (ignored) and +5 (`hascall`) keep whatever the local heap held.
  - The hascall pass `FUN_004b4990` (COptimizer.c range), case EFLOATCONST at `FUN_004b4270`: returns early when `DAT_00572c09 == 0` (float constants as immediates, the PS2 lui/ori case), so hascall is never written for float literals (EINTCONST gets an explicit 0).
  - FunctionCalls.c `FUN_004a1ad0`, loop at `0x4A1BA0..0x4A1BC7` (`cmp byte [ecx+5],0` at `0x4A1BA3`): arguments whose ENode hascall is non-zero are evaluated first, in list order; the rest are loaded afterwards. A stale non-zero byte on, say, the last float literal therefore emits `f14` before `f12`/`f13`.
  - The local heap `0x545712` is rewound without clearing by `FUN_00432b90` (from the parser's `FUN_00431720` after each top-level declaration), so the stale byte comes from the previous function's compile. In tk_32E530 an empty `void zz(s32 a) {}` before the neighbour flips it, `zz(void)` or `zz(s32, s32)` does not, 5 or more parameters always flip; declaration order and local names have no effect.
- **Proof:** scratch copies of the compiler (never tools/compilers): skipping the early-evaluation branch (`0x4A1BA7` je -> jmp) or making the literal constructor clear +4/+5 (`mov dword [ebx],0x33; mov word [ebx+4],0`) gives f12, f13, f14 in every state (try/scratch/d30/pmw/, cc.sh).
- **Consequence:** Capcom's build had the same bug, so the correct order depends on heap leftovers of the real preceding source; there is no source rule to recover. A match needs an equivalent spelling of the preceding function whose compile leaves zero (or a prefix-consistent set) at the neighbour literals' heap offsets. 150 equivalent rewrites of tk_dialog_mv04 (x++/+=1, |=, != 0, literal spellings) and 16 declaration placements found none (try/scratch/d30/vsearch.py, both.sh).

## Memory map (vram, from crt0 + symbols)
| Range | Content | Evidence |
|---|---|---|
| 0x100000–0x1000D0 | crt0 (entry 0x100008) | ELF entry, disasm |
| 0x1000D0–~0x36B044 | code, 13,900 named functions | .symtab STT_FUNC |
| 0x36B080–0x37C780 | **VU microcode** (~70 KB, 64-bit lower/upper pairs, NOP = 8000033C/000002FF) | byte pattern; no symbols. Kept as bin. |
| 0x37C780–0x3BF900 | .data (MWCC puts switch jump tables here too, e.g. pl22_win_tbl 0x390420) | first GCC `.data` marker 0x37C780 |
| 0x3BF900–0x3EFC04 | .rodata (+ pad to 0x3EFD00) | first GCC `.rodata` marker; `__data_end` 0x3EFC04 |
| 0x3EFD00–0x3F1F00 | .sdata | lowest `%gp_rel` symbol `MeltBuff`; `_fbss` |
| 0x3F1F00–0x3F29A4 | .sbss | `_fbss`, `__bss_start` |
| 0x3F29A4–0x56B300 | .bss (crt0 clears with `sq` loop). splat segment starts 0x3F29B0 (16-aligned; first symbol 0x3F2A00) | `__bss_start`, `_end` |
| 0x56B300– | heap | `heap` section |
- `$gp` = **0x3F7C70** (crt0 `move $gp,$a0`). Globals like `Sys` accessed via `%gp_rel`.

## Compiler flags (pinned 2026-10-14): `-O3,p`
Test cases in `tools/flagtests/` (compare with `tools/cmpfn.py <fn>.s <fn>.c "-c <flags>"`):
| case | -O3,p | -O4,p | -O3 | evidence |
|---|---|---|---|---|
| atck_dist_calc (em_184520) | match | no | match | `-O4` = level 4 **+ intrinsics** and inlines `abs()` (slt/neg/movz); game code has real `jal abs` (also pl_ukemi_set, em_jatck_ck) |
| count_byte_kana_buf (dm15) | match | match | no | `p` (`-opt speed`) gives the `blez` loop guard and the R5900 short-loop `nop`s before the back-branch |
| get_tbl_num (dm03), cmd_sp_upper_ck, pl22_win* | match | match | match | – |
- `-O4,p -opt nointrinsics` also matches everything so far; level 3 vs 4-without-intrinsics is not distinguished yet. Using -O3,p (simpler). Revisit if a function fails only at -O3.
- -O2 keeps a stack frame for tail calls; no scheduling.
- sdata: MWCC default puts objects ≤ 8 bytes in .sdata/.sbss (incl. statics), consts in .rodata. Game: every gp-relative object is ≤ 8 bytes. No `-sdatathreshold` needed.
- Libraries (sce, CRI, GCC libc) may use other flags; only game code tested.
- wibo hangs if stdin is an inherited tty/pipe: run MWCC with `</dev/null` in ad-hoc scripts (ninja is fine).

## splat
- `config/cvs2.yaml`; symbols from ELF via `tools/elf_syms.py` → `config/symbol_addrs.txt` (names only, 24,074 entries). Duplicate local names get `_ADDR` suffix.
- Code split into 570 `c` subsegments (one per inferred TU, `src/<name>.c`); generated from `tools/find_files.py` (see "File boundaries"). `section_order` set so splat accepts sdata/sbss.

## Build pipeline (configure.py → build.ninja)
- C: `mwccgap` (vendored submodule, pinned) runs MWCC via wibo; INCLUDE_ASM functions assembled with GNU as (`-march=r5900 -mabi=o64`, prelude `include/gap_prelude.inc` sets `noreorder`) and spliced in.
- Data/bins: GNU as `-mabi=eabi` (must match MWCC's ELF flags `eabi64, 5900`, else ld "32-bit with 64-bit" error). Bins via `.incbin`.
- Link: GNU ld with splat's script; `objcopy -O binary`; `tools/check.py` compares to `disc/SLUS_202.46`.
- `tools/fix_vu0.py`: COP2 (VU0 macro) instrs → `.word` (spimdisasm syntax rejected by GNU as; 24 funcs). Byte-identical.
- Symbol names: `$` → `__`, `@` → `anon_` (MWCC static locals/anonymous consts; invalid for GNU as/ld). Duplicate locals get `_ADDR` suffix.
- Static locals named `name.N` in the ELF are renamed `name_N` in symbol_addrs.txt (s88, 16 symbols) so C can `extern` them; a draft must not redeclare them as `static` (asm .sbss/.bss owns the storage; ld "defined in discarded section").
- Full build ~48 s (ninja -j); one changed file + link + check ~2.5 s.
- `tools/fix_jtbl.py` (run after split): jump-table entries in asm/data → raw `.word 0x…`, and `include/gap_prelude.inc` redefines `jlabel` as a plain local label. Global jlabels made GNU as emit R_MIPS_PC16 relocs for branches, which overflow at link ("relocation truncated"). splat regenerates `include/macro.inc`, so overrides go in gap_prelude.inc.
- splat re-split regenerates `asm/nonmatchings/*/<fn>.s` for matched functions too; harmless (unreferenced) but delete if it gets confusing.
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

## Hit detection model (Phase 2, evidence: TU `dm`)
Moved to [docs/mechanics.md](docs/mechanics.md).

## Character data files (Phase 2, 2026-10-14)
Moved to [docs/chardata.md](docs/chardata.md).

## Ghidra scripting
- `tools/ghidra.sh <Script.java> args…` runs scripts from `tools/ghidra/` against a read-only snapshot (works while GUI is open). `Decomp.java fn…` prints C and references.

## File boundaries (Phase 1, 2026-10-14; v2)
Generated by `tools/find_files.py disc/SLUS_202.46 --yaml` (rewrites the .text subsegments of config/cvs2.yaml; `-v` prints stats, `--dump LO-HI` raw evidence). 570 files incl. `crt0`.
- **Objects:** the MW linker writes local symbols (symtab idx 1..20358) grouped per object, in link order; globals (20359+) are hash-ordered. Link order == address order in every section, so a cut between symtab positions is allowed only if, for every section (text/data/rodata/sdata/sbss/bss), all locals before it lie below all locals after it. Only STT_FUNC/STT_OBJECT are used: GCC objects' empty-section markers share addresses with the next object.
- That partition over-splits (an object whose statics happen to be listed in ascending order looks like several), so groups are merged when (a) one function references statics of both, via `.relmain` (109,794 REL entries, symbol indices intact), since statics are TU-private; or (b) their text interleaves (A's code resumes after B's), since an object's .text is contiguous. 689 groups → 462 TUs with evidence; 0 conflicts.
- **Ownership:** local function → its group; global function → group of the statics it references. 10,169 of 13,902 functions owned. GCC lib objects: `.text` STT_SECTION markers are exact starts (188).
- **Unowned** functions between owners A≠B: the cut goes where name prefixes fit best (ties → earliest). These cut positions are the only heuristic part.
- v1 (text-local runs only, 718 files) was wrong in places: 234 of its cuts are contradicted by the evidence above (e.g. it split `st00` into 3 pieces; statics prove one TU).
- **Not evidence:** padding (MWCC aligns every function to 16 inside a file); `.mwcats` (one 8/12-byte record per function: kind, size, addr; ascending, no object delimiters).
- **Big files:** `lobby` (421 funcs, 0x314550) and `em_184520` (258) are each **one TU**: all evidence points to a single group. `pl_266FC0` (281, 0x266FC0–0x2751E0: player/damage/dm_*) has evidence for one group only (51 funcs); the rest have no statics, so any further split there would be a guess. Names = most common name prefix (+ address if repeated), UNVERIFIED.

### Per-TU data (step 2)
- `find_files.py` also assigns every data/rodata/sdata/sbss/bss symbol to a TU (928 asm files `asm/data/<tu>.<section>.s`). Link order is the same in every section, so each section is labelled monotonically (max-weight chain over a Fenwick tree).
- Evidence, strongest first: a static is pinned to its object; a data symbol whose initializer points at a static (`.relmain` data→local reloc) is pinned to that object; references from a TU's code to global data are votes. Unreferenced/unvoted data stays with the preceding TU (heuristic).
- A symbol pinned to two groups proves they are one TU (merged). GCC objects: statics listed right after a `.text` marker belong to that object.
- 29 data-only TUs (`<prev>_d<addr>`): groups with statics but no code. Some may be genuine data-only .c files. One SCE lib table (`isclr` 0x37C810) has markers after its statics and stays with its neighbour.
- Build: asm data objects get `--set-section-alignment …=1` (configure.py `DATA_ALIGN1`); the bytes already carry the original padding, and GNU as's default align 16 would pad between objects. splat `migrate_rodata_to_functions: False` (rodata named like a C file otherwise needs `.rodata` migration).
- When a function with a switch/static table is matched, add its symbol to `config/c_data.txt`. `tools/strip_c_data.py` splits the surrounding assembly data, `tools/name_c_data.py` names the compiler-emitted section, and `configure.py` interleaves it at the original position; preceding tables can remain in assembly. Verify every jump-table entry and the complete ELF: `pl_dm43` table `anon_2800` at 0x3CFF40 and `down_esc_ck` table `anon_3743` at 0x3CFFA0 passed byte-identical integration in 2026-11-11 (e357b977).
- `strip_c_data.py` preserves later alignment using explicit padding based on the original address at the cut; dropping later `.align` directives shifts data in `mc.rodata` after `anon_198_003E13E0`. `pls1b_set` also showed isolated `tucmp` MATCH can hide wrong branch destinations; its nested switch needs explicit jumps to the shared exit, verified by the ELF gate.
- Function-local statics are named `name$N` by MWCC (N = internal counter, ours differs from the original's, e.g. `pl22_win_tbl$4` vs `$42`). Only bytes matter; `__N` names in symbol_addrs are the originals with `$`→`__`.
- pl22_win is not a switch: it indexes a static function-pointer table (`pl22_win_tbl`). MWCC emits each function's statics in a separate 16-aligned .data section.

## Batch matching (automatch, 2026-10-14)
- TD-012 (s109): pure source transformations and the ordered eager candidate registry live in `tools/automatch_variants.py`. `automatch.py` re-exports existing helper names for callers; registry evaluation receives the active caller globals explicitly. Mutable OUT/WORK paths, symbol/header caches and file-dependent variants stay in automatch, so CLI `__main__` and imported-worker execution use their own single state instance. There is no reverse import from the variants module.
- `tools/candidates.py [--game] [--max N] [--tu GLOB]`: unmatched functions (INCLUDE_ASM) by instruction count; `--game` drops SDK/CRI/libc TUs.
- `tools/automatch.py try --max N [--tu GLOB]`: per function, m2c (`tools/m2c`, real matt-kempster/m2c, gitignored clone; `--valid-syntax`, context = clang -E of common.h + plw.h + m2c.h + every prototype/extern in src/) -> fixups -> MWCC -> `cmpfn.py`. Best of up to 3 context variants: TU functions guessed `void f(PLW *wk)`; plain; "pass-through" (unknown callees get void* params up to the highest $aN set, the function gets the $aN it never writes). Results register: logical path try/am/results.txt, stored in matching.db (`extra_json._am`, R144), read/written via tools/match_results.py (MATCH / diff=N / compile / m2c / asm). `apply`: one function at a time into src/, `ninja`, keep only if byte-identical (try/am/applied.txt).
- gp-relative globals (.sdata, <= 8 bytes) must be declared SIZED: fn tables `void (*X[2])()`, M2C_FIELD-only globals `T X[8/sizeof T]`; small scalars addressed with %hi -> `T X[]`. Unsized/M2C_UNK decls cost 3 diff lines (fixed 262 near misses).
- Asm rewrites for m2c only: tail call `j f` -> call + return; `jr $reg` (not $ra) -> `jalr` + return (function-pointer tables like plNN_sp_tbl).
- Fixups: `?` -> s32; unknown large globals only used by field -> `extern T X[]` + `X[i]` (same element type: MWCC folds the offset into %lo(X+off); a cast does not), else `extern u8 X[]`; `*(&X + (i * 4))()` -> `void (*X[])()` table call. `include/m2c.h` holds M2C_UNK*/M2C_FIELD/M2C_BITWISE for drafts (to be cleaned up into real types later).
- Applied drafts are byte-identical but raw m2c style (M2C_FIELD, unkXX names): they count as matched, cleanup is separate. syscall stubs stay asm.
- First run (<= 10 instructions): 394 applied in one go (commit 912e1a8).
- `ctx_decls()` (session 5): m2c prints no `extern` for globals it knows from context (declared in ANOTHER TU), so the draft failed alone and in its own TU (228 of 525 `compile`). Now the cross-TU decl is added to the draft; a `?` -> `extern s32 X;` guess is replaced by the real decl. `NULL` -> `0`.
- m2c sign-extension idiom `((s64) ((s64) x << 0x30) >> 0x30)` makes MWCC emit dsll32/dsra32 TWICE; fixup rewrites it to `(s16) x` (0x38 -> s8, 0x20 -> s32). Fixed 92 of 132 such near misses.
- Reading compile errors: try/am_diag3.py splices each `compile` draft into its TU, runs ninja, restores (~525 drafts/1 h). Group with try/diag3_group.py. Drafts OK in their TU can be marked MATCH in results.txt.
- CRI middleware TUs (srd, svm, dtr; maybe tk_306FE0) look GCC-built: `lui v1; jr ra; lw v0,36(v1)` / `lui v0; addiu v0,v0,0; lbu 9(v0)` where MWCC gives `lui at` at every -O level and decl shape. Not fixable in fixup(); exclude from near-miss stats.
- `returns_value()`: the `void f(PLW *wk)` guess is not applied to the function itself when its asm writes $v0 at `jr $ra` (m2c then drops the body; an EMPTY draft could win on diff count, e.g. get_gp_pts). ~8 near misses; re-try gave bodies but no new matches.
- Game near misses <= 30 (1,277, try/nm_game.py) have no single cause left: wrong arg guess (com_load_set arg is not PLW*), cross-TU decl with the wrong element type (bg_color_tbl u8[] read as s32), regalloc (load_feplib), args not passed through (cmd_236236p_check -> command_check). Permuter/manual territory.
- Switch jump tables (session 6): switch functions are the ones with `jr $reg` + `jlabel` targets (216 game functions; 55 at <= 50 instrs). `jtables()` reads the table from asm/data/<tu>.{rodata,data}.s (fix_jtbl.py keeps each entry's `/* .Lxxx */`) and appends it to the m2c input renamed `jtbl_<sym>` (m2c only takes jtbl_/jpt_ names), so m2c emits a `switch`; a leaked `f(&jtbl_X)` arg becomes `f()`. `default_last()` variant: m2c's mid-switch `default: block_N: return X;` moved after the switch (`goto block_N` -> `break`); MWCC lays it out last (em*_special_ck family). `apply` moves each table to C: appends it to config/c_data.txt, runs strip_c_data.py + configure.py (undone if the build fails). <= 50: 55 `compile` -> 23 MATCH applied, 30 diff, 2 compile. Not tried yet: the 161 switch functions > 50 instrs (next `--max 100` sweep).
- Session 6 (float / --max 100): `compound()` variant: m2c's `X = (f32) (X op Y);` (also narrow ints `(u8)`/`(s16)`...) -> `X op= Y;`. MWCC keeps X as the first add.s/sub.s operand only for the compound form, and loads a u8 X with lb (signed) for the cast form. A variant, not a blanket rewrite, so existing matches cannot regress. `returns_value()` also checks $f0 (float returns lost their body under the void guess, e.g. dmNN_calc_point).
- "Read from unset register $X" (M2C_ERROR) was ~all of the 547 `m2c` results: (a) $v0 at return = original returned an UNINITIALIZED local (MWCC `movz $v0, $zero, $a0`); fixup declares `s32 uninit_v0;` (exop_gauge_sub matches as `switch` with cases 0,2,3 and an uninit r). (b) $aN/$tN read after a `jal`: MWCC keeps caller-saved regs live across calls to known TU functions (IPA); m2c clobbers them. Not fixed - an m2c patch (no clobber across calls to same-TU callees) is the next generator win. `m2c` results now 28.
- s64 params only read as `(s64) (argN << 0x30) >> 0x30` -> narrow param type (s16/s8/s32); 55 drafts had it, none matched before.
- Results: pl* --max 100 re-try of all non-MATCH: +229; first pl* pass +173; other game TUs +74.
- Remaining game TUs after session 6 (try/am/results.txt, by instrs): <=30: 4588 MATCH, 487 diff<=5, 441 diff 6-20, 155 diff>20, 212 compile. 31-50: 850 MATCH, 428/500/689 diff, 582 compile. 51-100: 195 MATCH, 130/354/652 diff, 629 compile.
- "Address CSE into delay slot" (SOLVED session 10): a store through a cast (`M2C_FIELD(p, T *, off) = x`, any `*(T *)((u8 *)p + off)`) makes MWCC hoist `addiu tmp, p, off` into the branch delay slot and store via `0(tmp)`; through a POINTER VARIABLE of a struct type it uses `off(p)` directly (a cast to a struct pointer inside the expression is not enough). automatch `field_alias()` variant: per stored (base, off) declare `struct { s8 p[off]; T v; } *fa_base_off;`, assign it after every `base = ...;` (or first thing for a param), use `fa->v`. Bulk on 2,527 saved diff drafts: 116 MATCH (110 applied), 288 better, 180 worse (variant: best-of keeps the old draft). Long-term the same fix is a real member in PLW (e.g. 0x14 inside unk_008[]).
- Permuter batches: `tools/permute_batch.py LIST --time 300 --par 4 -j 2 --out try/perm/batchN.out` (LIST = fn per line; try/perm/nm5_game.txt = game diff<=5 sorted by diff, instrs), then `tools/permute_splice.py try/perm/batchN.out` (function + new static helpers from the clang -E'd output back into try/am/fn.c, re-check, results row -> MATCH), then `automatch.py apply`. permute.py no longer `pkill`s wibo (kills only its own process group). Pass permuter flags as `--extra=--stop-on-zero` (with a space argparse rejects it and every run exits at once).
- Session 14 variants (all best-of, scored in bulk with try/am_bulk.py): `switch_break()`: void function ending in a switch with `return;` cases -> `break;` (MWCC keeps a dead copy of the hoisted delay-slot insn only for break: pls01_set, exp10_set, pl*_sit_k00/p00); 123 MATCH. `ne_chain_switch()`: `if (v != K1) { if (v != K2) { D } else { B2 } } else { B1 }` -> `switch (v) { case 0: default: D; case K..: }` ascending (fills the beq delay slot with the next li; CS_PauseMove*). `trim_args()`: trim_call_args on all drafts with prototypes()/call_params.json (75 MATCH; 566 drafts got worse, so variant only). Remaining diff<=2: v0 kept across a jal to a callee that never writes it (es_read7: not reproducible with MWCC from C so far), chained global stores (`p[0] = p[1] = G`).
- Session 18 variants (best-of, try/am_bulk.py; `FUNC:ARG` passes an extra arg): `scaled_loads()` (u8-table scaled reads -> `((s32 *)T)[i]`/s16; 45 MATCH), `add_wk_arg(only=None)` (re-pass wk to bare `f();`, undoes over-trimming; 44), `u8_view()` (s8 field read as `(*(u8 *)&p->f)` for lbu, incl. `-=`/`+=` form; 10), `chained_store(rev=False)` (`b = a = G;`; 5), `const_args(code, asm_text)` (`f(N)` from `addiu a0,zero,N` at every `jal f`; 3). Per-callee add_wk_arg on the common callees gave nothing extra.
- Session 19 variants (diff 3-5 classes, grouped by first differing insn; all scored with try/am_bulk.py, MATCH+better written): `dup_return()` (drop m2c's `/* Duplicate return node */ return X;` when the same return follows the block; extra `b`+`paddub v0`; 84 MATCH, 0 worse), `tbl_wk_arg()` (`tbl[wk->step]();` -> `(wk)`; *_nage; 82), `sink_store()` (`var_x = E;` per branch + one `LHS = var_x;` -> store in each branch; 126), `plw_byte_off()` (`p + 0x3C0` on PLW* -> `(u8 *)p + 0x3C0`; 26), `global_view()` (`M2C_FIELD(G, T *, N)` on an extern array -> retype decl to `T G[]`, `G[N/size]`: %lo(G+N) folding; 50), `cast_deref()` (`(s32) *(T + E)` -> `*(s32 *)(T + E)`; 9), `goto_return()` (goto to a `return X;` label -> return, then dup_return; 59), `default_else()` (`x = A; if (c) { x = B; }` -> if/else; 30, 121 worse so variant only), `pair_table()` (8-byte u8-table records -> `extern struct { s32 a; s32 b; } T[]`, `T[E].a/.b`: %lo(T+4) base; rekka*_rate_set; 15). _apply_one: an unprototyped `void f();` at file top when the TU calls f above the draft (implicit int clash), stale full protos replaced by `f();`. Still failing in TU: drafts with s8/void* params whose TU callers pass ints (free_set_* in pls1x, pl07_sp46...).
- Session 28 variants (diff 3-8; try/am_bulk.py): `rec_table()` (generalised pair_table: record size 12-64, `T[E].fK`, `t = E * S` temps folded; 19), `fp_protos()` (`s32 fptosi(f32);` when undeclared: K&R double promotion adds a call; 14 MATCH, 144 better), `goto_store_sink()` (`var = E; goto L;` ... `L: LHS = var;` -> `LHS = E;` per path; narrow var dsll32/dsra32; 14), `goto_dup_stmt()` (copy a label's single store before each goto -> store in the `b` delay slot; 54), `flip_cmp()` (`if (a->x < b->y)` -> `if (b->y > a->x)`: load order; 11, 70 worse so variant only), `sdiv_pow2()` (m2c's `t>>N; if (t<0) (t+M)>>N` -> `/ 2^N`; 12), `u8_tbl_word()` (`*(s32 *)(T + E)`; 4).
- Session 29 (diff 3-8 regroup, try/grp.py rewritten: 601 drafts, 308 classes, top class only 18): `ne_chain_case()` (m2c's `t = E; v = K0; if (t != C0) { v = K1; if (t != C1) ...` value-select chain with `LHS = v;` per path -> `switch (E) { case C: LHS = K; break; }`; 13 MATCH, 9 worse so variant only), `u8_dec()` (`t = X - 1; X = t; if (!(t & 0xFF))` on an s8 field -> `if (--*(u8 *)&X == 0)` for lbu; 2 MATCH, 18 better: pshl*_mov still differ in `b`/`lq ra` epilogue placement). Fail rows: clashing extern element types (scroll_work s16 vs s32) need a union decl `extern union { s32 w[..]; s16 h[..]; } X;` (a cast view does not fold into %lo; kabe_jmp1/3, pl08_sp61); two identical anonymous-struct externs clash (pl04_sp53: keep one decl above the first user); arg-less call vs TU prototype (pl03_jnage2). hit_back_sub clean C is 22 lines off (a1/a2 swap for hit_back_kind/hit_keeper/hit_back_tbl bases only; permuter 600 s: nothing); draft in try/am/hit_back_sub.c, semantics in docs/mechanics.md "Hitstun".
- Session 30 (GPT-6, fail-row retry): `_apply_one` now uses size-checked union array views for conflicting scalar element types (and reuses existing union members), hoists/deduplicates identical anonymous-struct externs, and restores `wk` to bare calls when the draft has `PLW *wk` and the TU has a one-PLW-pointer prototype. `apply --only FILE` now retries named failures without clearing applied.txt. Baseline diagnostic: 211 still-unmatched fail rows, 187 compile errors / 24 byte differences (`try/session30_diag.log`); pattern coverage before changes: 2 plain-array clashes, 0 identical struct duplicates, 17 prototype/bare-call candidates. Retry (`try/session30_fail.txt`, `try/session30_apply.log`): +16 = both union cases (CS_SoundDefault, Send_UserDirectMail) +14 wk cases; 195 remain. Five scratch regression checks cover both union users, later union reuse, struct hoisting, wk insertion and void-prototype exclusion. Full build byte-identical and coverage --check passed; 6,962 -> 6,946 INCLUDE_ASM. Optional hit_back_sub / diff-class work deferred.
- Session 36 (GPT-6, signature/caller fail rows): inspected all 195 remaining session-30 diagnostics against latest applied.txt statuses; 103 had redeclaration errors. `_apply_one` now preserves the draft definition's full parameter list in its own forward declarations instead of emitting `f()`: MWCC rejects an unprototyped declaration followed by an s8/s16 parameter definition because of default argument promotions (e.g. next_auto_load, staff_model_sub family). Retry accepted 56/103, including callers remaining byte-identical; 6,946 -> 6,890 INCLUDE_ASM. Fresh splice/build/restore diagnostics for all 139 remaining rows: 47 pointer conversions, 37 redeclarations (mostly callee signatures), 23 call mismatches, 24 byte differences, 8 other compile (categories in that precedence). Scratch: try/session36_signatures.txt, session36_apply.log, session36_diag.py/log. Next: callee declaration consistency (CS_PauseMove031, ef_zanzo_mov), then pointer/int argument conflicts; do not blanket-cast or change signatures without whole-build byte verification. Ninja, explicit check.py and coverage --check pass.
- Session 37 (Claude Opus 5.5, fail-row decl consistency): `tools/failfix.py TU:FN ...` splices try/am/FN.c, builds, and on MWCC `identifier 'X' redeclared` replaces the draft's decl of X with the TU's own return type as `RET X();` (then the TU's full prototype if that still clashes; variables get the TU's `extern`); if FN itself is redeclared, earlier TU forward decls are rewritten to the draft's header. Keeps only byte-identical builds (KEEP=1 leaves the failed splice for inspection). CS_PauseMove03 / ef_zanzo_mov00-04 needed unprototyped `void X();` (callers pass 0 or 3 args; ef_zanzo_mov04's bogus `void *M2C_FIELD();` decl dropped). +28, 6,890 -> 6,862. Remaining BYTE class: the TU has a narrow prototype above (e.g. `SetSendData16(u8 *, u16)`) while the original call passed an unmasked int (`andi 0xFFFF` vs `move`; Send_Req_LobbyJoin family); int->pointer caller conflicts (pls* free_set_*) untouched. Logs try/s37_auto*.log.
- Session 52 (Claude Opus 5.5): 20/21 BYTE fail rows fixed: widen narrow callee params (u8/s16 -> s32, cast inside the callee when it sign-extends), fix global signedness (lhu => u16), s8 returns -> s32. Find the culprit from the first differing ELF byte (vram = bin off - 0x80 + 0x100000). pl2f_nml_k00 left (branch threading).
- Session 37b (Claude Opus 5.5): lobby `SetSendData16` decls widened to `(u8 *, s32)` (the u16 prototype added `andi 0xFFFF` where originals pass a plain int; existing callers cast explicitly). failfix.py now also handles `illegal implicit conversion` errors: on a draft line it casts pointer args to the callee prototype's param types; on a TU caller line it drops the draft's conflicting callee prototype (e.g. `CpSnd_cm_vo_Req(s32, ...)` vs callers passing `wk`) or casts the caller's args to the draft's prototype (pls* free_set_*). +32, 6,862 -> 6,830. Left (~79): 21 BYTE, pointer/array-required, unsigned/signed char* conversions inside expressions, arity mismatches (pl_rate_add, pl09_jump_sub, gc_bound_set). Logs try/s37_ptr*.log, s37_rest.log.
- Speed (session 7): `retry-changed` = re-try only drafts the current pipeline would change (no-op right after a sweep: checked 93 pl_266FC0, changed 0).
- m2c IPA patch (session 7, tools/m2c-call-clobbers.patch on m2c 708d2d2): arch_mips `jal` clobbers only the regs listed for the callee in $M2C_CALL_CLOBBERS (json name -> written temps; outputs v0/v1/f0 always), translate.make_function_call keeps the rest live. Map: tools/call_clobbers.py (dest operand of every non-store/branch insn, mtc1-style 2nd operand, at/hi/lo always; transitive over jal/j; jalr/jr-reg or unknown callee = not in map = full clobber). super_nando: `uninit_a2` -> `arg0`, but m2c then also passes the live $a2 as an extra arg to nando_calc. Second m2c run only; +11 MATCH.
- Session 54 (conversion rows): "illegal implicit conversion" in lobby came from prototyped GetRecvData8/16/32/String. Making their definitions K&R (`s32 f(a, b) s32 *a; u8 *b; {`) and the drafts' forward decls `()` lets callers pass any pointer; codegen unchanged. Same trick as s53 no-arg callers. Signed global used as index: cast `(u8)` when the target loads with lbu. pl_com_clr(byte array) -> `(PLW *)` cast; `return void_call();` -> plain call.
- Session 57 (pointer/array rows): m2c writes `wk->timer[6]` for a byte store past a scalar field; the index is a BYTE offset (timer 0x1C + 6 = sb 0x22), so rewrite to `M2C_FIELD(wk, s8 *, field_off + idx)` (tools/m2c_byteidx.py FN..., keeps try/am/FN.c.orig). Globals read at sym+4 via gp_rel need a struct type (lobby crule), not `M2C_FIELD(&g, ...)` (that builds the address first). If target calls a void helper with $a0 holding an unrelated temp, the original call had no args (eye_reset: `a0_work_clear()`).


- Session 58 (byte-index scan + remaining targets): scanned all 17 still-INCLUDE_ASM rows in try/s53_rows.txt; only em_mv20/pl_bdash_set had scalar byte indices (timer[6] -> s8 at 0x22); both match with forward declarations, pl_bdash_set also needs the established pl_com_clr((PLW *)...) conversion. exbs_set_move07 matches with K&R s32 parameters and an unprototyped void declaration at its pointer caller. Acc_RankRanking needs `(u8)top_rank_now` (target 0x323C00 lbu, existing global is s8). pl2f_nml_k00 matches by replacing its three if/else value selections with ternary assignments: preserves local branch joins at 0x2622C4/0x262320 instead of threading to the final call. CAUTION: tucmp reports MATCH for the wrong destinations because cmpfn normalization erases branch operands; always verify the full ELF. +5, 6,768 -> 6,763.


- Session 58 continuation (s53 fail list cleared): next_read0/em_read call a0_work_clear() without args; its unused-parameter definition changed to unprototyped `void a0_work_clear()` (all TU callers byte-identical). free_set_00275780/00276950/0028DD70 and Work_move needed an actual m2c.h include in the TU: failfix discards the draft header, so otherwise M2C_FIELD/M2C_UNK are undefined. Used s32 for unknown scratch types. ty02_app00_001E1F60/vs0a_appear0 require one hoisted 12-byte record struct declaration for pl_init_pos_tbl (existing byte-pointer accesses stay valid). Send_Req_TopRankingSuu/action_set use K&R definitions plus unprototyped void forward declarations. mc_card_move_0000: vm_disp_ck(arg0), s32 op_dead_check() (0x1A5C40 returns 0/1 in v0), preserve the live a1 argument without a narrow prototype. cm_1line_font: replace bogus extern u8 function array with void function declaration. All 12 remaining s53 rows match; +12, 6,763 -> 6,751, full ELF/coverage checks pass.

- Session 59 (diff 3–8 regroup): 591 still-unmatched game drafts, 307 first-hunk classes (`try/s59_groups.txt`). hit_back_sub: 30 explicit table-base/local-order variants all remain 22 lines off; no new permuter run. Win byte tables (six-byte symbols at 0x3F04F0/0x3F0570/0x3F06F0/0x3F08A0/0x3F0C28) need sized u8 arrays and byte indexing, not M2C_UNK scalar arithmetic: pl02/pl04/pl0a/pl1f_win2 + pl11_win20 (+ compound scratch increment and C switch-table registration). `scalar_table(code, element)` now generalizes this with symbol sizes, balanced index parsing and scored u8/s8/s16/u16 variants; u8 sweep <=8 found six further full-build matches: get_gp_pts, rank_demo03, pl08_spa0, pl16_sp33, pl_nage_set, pl_guard_set; 19 improved drafts saved. `u8_inc` handles PLW byte self-add assignments; `if_ternary` reverses simple value-select if/else (58 drafts: 0 MATCH, 1 better, 34 worse; keep variant only).
- Session 59 table evidence: pl_tame_pos_tbl 0x3D14C0 and hosei_tbl__734 0x395170 use four-byte records with signed halfwords at +0/+2 (ef_tame_pos_set/pshl27_hosei target lh loads). dm21_cam_tbl 0x386810 uses eight-byte records (s16 +0, s8 +6/+7); dm24_time_tbl 0x387770 and dm25_time_tbl 0x387B70 use four-byte records (s16 +0, s8 +2/+3). Existing wait functions must also use the record voice member: casts to u8* lose %lo(table+offset) folding and change six ELF bytes. move functions need CpSnd_sl_vo_Req(..., 8, 0). pl22_sp11/sp33 need unsigned compound increments at PLW+0x1D6. pl_dm_init2 combines a signed-halfword view of pl_yure_tbl 0x3C70B0 with a pointer-variable struct alias at PLW+0x20C. `field_alias()` currently inserts its pointer initialization before local declarations in this draft; move it below declarations manually (tool unchanged). All +19 verified byte-identical, 6,751 -> 6,732.
- Session 59 next: inspect the saved scalar_table u8 improvements (`try/s59_scalar_u8.log`; try/am drafts/results updated); try alternative element types from original drafts where u8 already replaced the scalar declaration. pl29_win_type1 is now a one-line standalone near miss in try/s59half/pl29_win_type1/pl29_win_type1.c (compound scratch increment fixed lbu; dead timer decrement still missing). pl_dm45 halfword-table rewrite worsens regalloc (try/s59_half.log), not applied. Full ELF check remains authoritative; normalized MATCH is provisional.
- Session 60 (typed-table retry): try/s60/retry.py re-scored the 19 saved scalar_table-improved drafts with every u8/s8 table combination plus single variants on top. +7 full-build matches: s8 tables pl2f_sp53_e1, pl2f_sp01, pshl29_die, pause_se; pair_table pl04_sp61, pl0a_sp0a0; switch_break pit00_mv. Still off (unchanged): em_read0/1/2/3 (2), em_read5/6 (6), ef_mark_comn + _002C5330 (5), pl_atck_set (3), dm20_mes_init, pl0a_sp0b3, pl22_appear1 (2). u16/s16 swaps not tried on saved drafts (would need index rescaling). pl29_win_type1: 5 more case-1 shapes (flip, direct timer2--, early return) stay 1 line or worse; the missing insn is the dead `addiu v0,-1` MWCC leaves after a bgtzl delay-slot copy.
- Session 61 (call-shape fixes): +20 (6725 -> 6705). Recurring m2c error class is call/arg shape, not codegen: em_read0-6 need `*(s16 *)&em_err_w2[i*2] = t` + s32 temp + the TU's error_to_taiki(void *, s8) prototype (draft prototypes conflicting with the TU = apply `0/N ok`); em_read71/62b kakuritu_sub(wk, tbl); pl_atck_set cancel_time_set(wk) (m2c passed the reused constant); ef_mark_comn(+_002C5330) 5th arg (uninit_t0); dm21/22_init load(0x18/0x19) in a jal delay slot; table widths for dm20_mes_init (s32 *[]), pl0a_sp0b3, pl22_appear1. tools/fix_uninit_args.py (uninit_<argreg> -> param, +3 of 39) and tools/fix_call_args.py (missing const a0, +1 of 790). Parked: em_read603/reada03/629 (dead (s16)/(u8) cast of a0_read return kept by target), rate_add_sub (mul.s operand order, both swaps tried), em_read7/9/a/_sub (6-9).
- Session 65 (plt_move closure, set_29A050): +6 by hand (6705 -> 6699): nml_col_set, plt_chg_check, plt_sub_reset, plt_reset, plt_chg, plt_move. Idioms: unrotated `b`-to-test loop with short-loop nops = `goto check; body: ... check: if (i < N) goto body;` (for/while get rotated or peeled); `s8 v` compared `>= 8` gives slti/xori/beqz, `s32 v` with `> 7` gives slti/bnez; `if (a == b) return;` gives xor/sltiu/bnez; plt_move needs `for (i...) { wk = &player_work[i]; }` (pointer step swaps s0/s1). status_col_tbl 0x394370 = 14 x {u16 col, s8 set_type, s8 calc_type} (calc_col_00 lhu +0; plt_chg lb +2 -> fade_col_set type, lb +3 -> calc_col_tbl[4] index), set_col_tbl[7] u16 (*)(u16, u16) (set_col_00 andi both args). NOT matched: fade_col_set (0x29A900), 30 diff lines, regalloc only: target src=s0 d=s1 i=s2 arg=s3 fn=s4, ours i=s0 src=s3 arg=s2; decl orders, param/table types and a hoisted fn pointer all stay 30; 600 s permuter: none. Draft try/fade_col_set_close.c (gitignored).

## Survey: unmatched game functions > 30 instrs (2026-10-14)
Script: `tools/matching_survey.py` (same TU filter as `candidates.py --game`). 5,943 functions, ~426k instructions.

| instrs | funcs | instrs total |
|---|---|---|
| 31-50 | 3,060 | 118,942 |
| 51-100 | 1,974 | 135,904 |
| 101-200 | 682 | 92,740 |
| 200+ | 227 | 78,356 |

Top TUs (funcs/instrs): lobby 180/15.8k, pl_266FC0 137/12.3k, em_184520 106/4.8k, pl2f 87, pl24 79, esel 78/10.1k, pl08 77, pl0c_1E9D90 71, pl10 69, pl0a 68, pl0e 68, pl1a 67, ce 64/5.2k, pl29 61, pl17 59, pl0b 57, pl2c 57, pl2e 57, pl2d 56, pl04 56. The pl* character TUs are ~55-90 each and look alike.

Patterns (all >30 / only 31-100): float ops (COP1, .s, mtc1) 1,448 / 1,011; jr-not-$ra jump tables 233 / 120; >=15 jal 210 / 26; real MMI (non-$sp lq/sq, pext/pcpy/...) 21 / 14; frames >= 0x100 16 / 3; varargs ~3. None of these: 4,184 / 3,894.
Caveat: `lq/sq ($sp)` saves and `paddub rd, rs, $zero` (MWCC's 128-bit `move`) show up in nearly every function. That is ordinary codegen, not MMI.

Recommendations:
- Next sweep: `try --max 50` on `--tu 'pl*'`, then on the rest. That is 3k functions, and most have none of the patterns above. Then do `--max 100`.
- Generator fix first: **float**. It affects ~24% of functions, and 1k of them are <=100 instrs. Check float literal/`.rodata` constants, f32 vs double promotion, and mtc1/cvt patterns on a few diff>0 results before the 51-100 sweep.
- Jump tables (233) are next. The `jr`->`jalr` rewrite only fits fn-pointer tables, so switch `jtbl` tables need m2c `--jump-table` handling or a rodata decl fixup.
- Leave lobby/esel/ce (big, UI/network, many callees) and the 200+ bucket for manual or permuter work. MMI, varargs and big stacks are too rare to be worth generator work.
- Do one pl* TU end to end first: the character TUs share code shapes, so a fix that wins there carries over to ~40 TUs.

## CRI ADX: EE-GCC match (2026-10-15)
- **Compiler: ee-gcc 2.9-ee-991111 (decomp.me `ee-gcc2.9-991111`; `-991111-01` identical on trials), `-O2`.** ADXT_SetOutVol, ADXT_Stop, ADXF_GetFsizeSct all MATCH (tools/libmatch/adx/*.c).
- ee-gcc 2.96 (2.96-ee-001003-1): no — always builds a frame, different reg alloc (10/20 diff lines). `-O1`: 6 diff lines on 2 of 3.
- Not yet discriminated: -O2 vs -O3 (no inlining in trials), -G0 vs -G8 (no small-data access in trials); 991111 vs 991111-01. Pick a function touching .sdata/statics to settle -G.
- Tooling: `tools/libmatch/gcccmp.py <asm.s> <file.c> ee-gcc2.9-991111 "-O2 -G0" [-v]` (cmpfn normalization; compiles+assembles with the compiler's bundled `as` in Docker image `eegcc` built from tools/libmatch/Dockerfile = amd64 debian + libc6:i386). Compilers extracted to `~/.cache/eegcc/<name>/` from github.com/decompme/compilers releases. Docker (Colima) cannot see /tmp — keep compilers and sources under $HOME.
- Integrating into the build needs a separate GCC rule for src/adx*.c (not done; no ninja/src edits).

## Sony SCE SDK libs: EE-GCC match (2026-10-15)
ee-gcc 2.9-ee-991111, `-O2 -G0` (same as CRI ADX). Evidence: sceDmaGetChan, sceMcMkdir, scePadGetSlotMax, sceGsSetHalfOffset match; `-G0` settled by sceMcMkdir (`mcRunCmdNo` via lui/%lo, `-G8` emits gp_rel); -O2 vs -O3 not discriminated (-O2 assumed, as Sony makefiles). Kernel syscall stubs stay hand asm. Repro and per-flag table: tools/libmatch/sdk/NOTES.md.

## libgcc / newlib: EE-GCC match (2026-10-15, kept 2026-11-20)
142 functions MATCH with ee-gcc 2.9-ee-991111 `-O2 -G0 -Wa,-mips4` (softfloat, libgcc2, newlib 1.8.2). All library-match trials (ADX, SCE, libgcc) live in tools/libmatch/ (not built; libraries stay asm): README there has sources, re-run steps and near misses.

## Asset formats (host tools: tools/melt.py, tex.py, snd.py, clay.py)
Moved to [docs/assets.md](docs/assets.md).
