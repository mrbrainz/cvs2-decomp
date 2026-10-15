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
Call chain: `player_check` → `pl_ck_sub(atk, def)` (0x1463A0) → `hit_range_ck` ×3; `hit_checker` → `dm_data_set`/`gp_at_checker`; `hit_mark_set` → `hit_mark_head/body/foot` → `hit_mark_sub` (hit spark).
- **Box** (`HITBOX`, 8 bytes): s16 x, y (centre offset from PLW +0x3E/+0x42), s16 w, h (half-extents). x is negated when PLW +0xA4 (`dir`) ≠ 0. Overlap iff |dx| ≤ w1+w2 and |dy| ≤ h1+h2, compared as u16 (`hit_range_ck` 0x14D510, matched).
- **Attack boxes:** attacker PLW +0x170 → table of 32-byte `ATKBOX` (HITBOX at +0), indexed by `frame->atk_idx` (PLW +0xB8 → frame, byte +9; 0 = no attack). +0x0E and +0x1F are compared against defender +0x19D / +0x183 (meaning unknown).
- **Hurtboxes:** defender PLW +0x178 → u8[3] current indices (0 = part absent) into three HITBOX tables at +0x160 (head), +0x164 (body), +0x168 (foot). Part order proven by `hit_mark_head/body/foot` restoring hit_pos[0/1/2] (0x21C/0x224/0x22C).
- On overlap, `pl_ck_sub` sets attacker +0x143 bits (1 head, 2 body, 4 foot), copies the contact positions (defender +0x214..0x21A, written by hit_range_ck) to defender `hit_pos[i]` and stores |dx|+|dy| in `hit_dist[i]` (+0x234). `hit_mark_set` picks the part with the smallest distance for the spark.
- Pre-checks in pl_ck_sub (not yet named): attacker +0x0 == 1, +0x14C == 0, +0x15E == 0, `vs_no_hit_ck(def) == 1`, defender frame +0xD != -1 (unless attacker +0x15D), and a +0x157/+0x1CE/+0x183/+0x15A gate. `_isdip` debug path at the end.
- `atck_dist_calc` (em AI) uses the same atk box: x extent = x1 - x0 style from 0x170 table → distance for CPU attack choice.
- On a hit, `pl_ck_sub` sets defender `hit_atk` (+0x398, ATKBOX*) and `hit_from` (+0x39C). Debug: `_isdip(0, 6)` forces a hit with `atk_tbl[1]`. `at_shl_ck(wk)` = `wk+3 != 0xFF` (bypasses the +0x0E/+0x19D same-attack check).
- `hit_checker(p1, p2)` (per frame, from `player_check`): snapshots state into `keep_p1/2` (`hit_check_sub`), then for each player with `hit_atk` set calls `dm_data_set(attacker, defender)` and `gp_at_checker(attacker, defender, keep_def)`. Both set = trade (both directions).
- `dm_data_set(atk, def)`: `atemi_ok_flag = 0; damage_set()`; unless `atemi_ok_flag` got set (atemi = counter/parry, UNVERIFIED): `calc_main`, `hs_timer_set`, `shl_slow_ck`, `shock_set`, `hit_mark_set(def)`, `hit_flag_set`, `score_set(def)`; always `sp_point_set(def)`. `damage_set`/`calc_main` are splat "handwritten" (unusual instrs), not attempted.
- **Hitstop** (`hs_timer_set`): `ATKBOX+0x10` (s8) = row of `hs_timer_tbl` (0x381450, 35 rows × 4 bytes: atk, def frames; bytes 2-3 used when defender +0x187 == -1). Rows 0-31 are identity (level = frames); 32 = 2/2 (alt 4/4), 33 = 0/0 (alt 31/31), 34 = 0/12 (alt 0/12). Negative level = none. Result in PLW +0x14D for both. Defender +0x1A1 set ⇒ at least 16; attacker +0x15A set ⇒ both halved.
- **Damage** (`calc_main`, matched): early-out if `Sys` +0x13B/+0x13E/+0x32 or defender +0x144 < 0. Source = attacker, or `atk->owner` (+0x18) for projectiles (`at_shl_ck`). Base = `atck_level_tbl[(ATKBOX.level & 0x7F) * 32 + src+0x1DD] * 100` → `dm_buff` (s16). Unless `ATKBOX.kind == 2`: with attacker +0x15A: ×(10 − def+0x184)/10; else from def+0x184 ≥ 6: ×(24 − (n − 5))/24; floor 100. Defender +0x15F: ×120%. Switch on src+0x1E9 (−1..5; groove? UNVERIFIED): 0: gauge src+0x1E2 ≥56 ×101%, ≥112 ×102%, ==168 ×105%; 3: src+0x208 ×115%; 4: src+0x208 ×120%; 5: src+0x208 → kind 0 ×135%, kind 1 ×130%; kind 2 ×110%. Defender in group 5 with +0x208: −1/8 (floor 100). Then `atck_calc(src)`, `def_calc(def)`, `kezuri_calc` (chip) if def+0x187 == −1 (guarding), `vital_buff0[def+0x548] = dm`, `total_calc`, `calc_die_set` on KO.
- **damage_set** (0x148620, matched): (1) `blocking_ok_ck` → `blocking_set` (parry); (2) `jd_ok_ck` → `jd_set` (just defend); (3) switch on defender `frame+0x0D` (4..18, table anon_1134): character counters (`pl16_atemi_set`, `pl17_kaesi_set`, `pl17_sado_set`, `pl23_gatck_set`, `pl23_golf_set`, `pl29_crack_set`, `grd_special`, `pl_guard_sd`/`pl_atemi_sd`), gated on def `dir == +0x1B6`, attacker `hit_parts`, def+0x3B0 == attacker (opponent ptr), ATKBOX `kind` and +0x15 bit 0; each sets `atemi_ok_flag++` (dm_data_set then skips the hit pipeline). (4) Hit: stun counter from `pl_piyo_ctr_tbl`, copies ATKBOX +0x0A/+0x1C/+0x09/+0x19 to def +0x18B/+0x1B0/+0x188/+0x1CE; frame+0x0D < 0 or ≥ 4 or def +0x1A2/+0x1A1 → `no_guard_sub` (unguardable); else `grd_enable_ck` → guard: `auto_grd_time_set`, `Vib_req`, def+0x187 = −1, guard-crush value from ATKBOX +0x1A (or level & 0x7F) with the same groove modifiers as calc_main (table anon_1135), ×110% if attacker +0x157, −1/20, /4 with attacker +0x15A, /4 for kind 2, /2 with attacker +0x1AE, min 1 → subtracted from def +0x1A9 (guard bar?), zeroed by a per-player `Sys`+0x158 setting.
- **Damage modifiers** (all matched, applied in calc_main order; each `x N/100` truncates, then floor 100 if non-zero):
  - `atck_calc(src)`: src+0x15C (0..3): ×82/100/117/130%, level 3 vs opponent also 3 ×80%. Opponent char (+0x001) 8 and opp+0x3C1 == 0: ×125%; src char 8 (same gate): ×105%. src char 0x2D/0x2E with +0x549: ×150%. Attacker guts: vital (+0x144) ≤ 15% of max (+0x148) ×110%, ≤ 30% ×105%. `Sys`+0x3A (0..3): ×80/100/120/140% (damage setting? UNVERIFIED). src+0x15A: ×80%. src char 8: ×95%. Clamp ≤ 0x7FFF.
  - `def_calc(def)`: defender guts: vital ≤ 15% max ×75%, ≤ 30% ×90%.
  - `kezuri_calc(src, ab)` (chip, only when def+0x187 == −1): src+0x15E ⇒ unchanged; ATKBOX+0x12 == 0 ⇒ 0 chip; else dm/8 (min 100).
  - `total_calc(def, ab)`: `vital_buff0[slot] = dm`; unless `Sys`+0x30 == 0x40 or `Sys`+0x132[slot] == 3: vital −= dm. `vital_total[slot]` += dm (clamp 0x7FFF). Total > max/4 ⇒ `Sys`+0x150 = 300 and announcer voice 0x8E (once). Vital clamped to ≥ 0 (no KO) if ATKBOX.level bit 7, `Sys`+0x136, `Sys`+0x132[slot] ∈ 1..3, or ATKBOX.kind == 3.
  - So PLW +0x144 = current vital, +0x148 = max vital (UNVERIFIED names; guts thresholds + KO on < 0).
- **grd_enable_ck(def, atk, ab)** (returns 1 = guards): never if def+0x1A2/+0x1A1/+0x15A or `Sys`+0x12E[slot] == 13. **Auto-guard** when `Sys`+0x12E[slot] ≠ 0 (3 = 50% via `Rnd()&1`, 8..12 = always; sets `auto_grd_timer[slot]`): if def+0x157 (in a guardable state per +0x1CF/+0x1D0/+0x1D1/+0x159/+0x187) and ATKBOX checks pass ⇒ 1; otherwise (neutral states) forces a guard animation `pl_char_set(def, 1, 12)` standing / `(1, 15)` crouching (+0x1B7 = 0/1), chosen by ATKBOX+0x15 bit 0/1 (bit 0 = must block low?, bit 1 = must block high? UNVERIFIED). Normal guard by frame attr (frame+0x0D): 0 = guard if holding back (def+0x500 bit 3, or CPU: `Rnd()&63 < def+0x1DD` when +0x549); 1 = guardable unless ATKBOX+0x15 bit 0; 2 = unless bit 1; 3 = guard only in +0x157 state. ATKBOX.kind == 2 or +0x18 ≠ 0 ⇒ unguardable in the auto/0/3 paths; at_shl_ck/attacker +0x157 also gate those.
- Hit spark (`hit_mark_sub`): PLW +0x24C/+0x24E = midpoint of the contact points; ATKBOX+0x1B ≥ 0 ⇒ `cam_shake_set`; guard ⇒ `ef_guard_set`(if ATKBOX+0x14 ≥ 0) + `pl_guard_sd`, guard crush (+0x1A1) ⇒ `ef_gcrush_set`; hit ⇒ `ef_hit_set` + `pl_hit_tbl_sd(ATKBOX+0x0F)`. `hit_mark_set` increments +0x1B8.
- `sizeof(PLW) == 0x5D0` (`player_work` 0x481780 is 0xBA0 bytes = 2 players; total_calc reads `player_work+0x1F7` and `+0x7C7`).
- `frame+0x0D` (PL_FRAME.unk_0D) = per-frame defense attribute: −1 not hittable, 0..3 guardable, 4..18 special counters.
- MWCC switch codegen: jump table `@N` in .rodata, `addi rX, rX, -min` (spimdisasm flags it "handwritten"; it's not). Small switches become compare chains. Matching a switch needs the table in C: add its name to config/c_data.txt.
- MWCC quirks seen while matching: `x = x / 4` and `x /= 4` compile differently (s16 x); compare-chain switches emit cases in an order that depends on source case order (damage_set needed `case 2:` first, then `case 0: case 3: case 1:`); `(s16)(u16)` cast reproduces a redundant sign-extension (calc_main).
- More MWCC quirks: `x = x * 1;` (not `x = x;` or `x *= 1`) keeps a load/store pair for an identity case (atck_calc); `if (!(x == 0)) return 1; else return 0;` gives `xor/sltiu/xori` with the return in the branch delay slot, `return x != 0` gives `sltu`; `if (c) return 0; break;` + `return 1;` after the switch for `case 1/2` (grd_enable_ck); `(u32)(x - 4) <= 2` reproduces `addiu -4; sltiu at, 3` range checks (`x >= 4 && x <= 6` does not); `a <= (s16)(b * 15 / 100)` (not a local) for def_calc's guts tests. Splitting a long `if` body at a label the asm shows (total_calc) beats guessing.
- `tools/cmpfn.py` normalizes objdump's `dli rX,N` alias back to `ori rX,zero,N`.
- MWCC emits `mult; nop; nop; mfhi` (hazard nops). objdump hides zero words unless `-z` (cmpfn uses -z).
- Scratch C for `tools/cmpfn.py` goes in `try/` (gitignored); `build/` is wiped by re-splits.
- PLW is generated: edit `include/fields/PLW.txt`, run `tools/gen_struct.py include/plw.h` (padding + `PLW_CHECK` offset asserts).

- **Hitstun / blockstun / pushback** (pl_266FC0): damage_set copies ATKBOX+0x09 → def+0x188 (stun/pushback strength, 0/1/2 = L/M/H for normals, up to 62), +0x0A → def+0x18B (airborne launch: `dm_rate_set` = `dm_vector_tbl[dm_bound_tbl[arg + 2*0x18B]]` → velocities PLW+0x90..0x9C, x negated by +0x185). def+0x187 = reaction type (dm_set_kihon copies frame+0x0D; dm_set_head0 = 3 standing, sit for crouching via +0x1B7; dm_set_tobi 12 air). `hit_back_sub(wk, guard)` (0x26F6F0): row = `hit_back_kind[0x188*2 + guard]` (0x3C71B0, s8[63][2]) → `hit_back_tbl[row]` (0x3C7DB0, 52 ptrs) → s16 list of per-frame pushback px, −1 terminated, step index +0x1B3; returns 1 at the terminator. `pl_dm01` (standing hit, guard=0) / `pl_dm11` (guard=1) call it each frame after `pl_char_move` and leave the reaction when it returns 1 ⇒ **stun = list length**, independent of the reaction animation. L/M/H = 12/17/21 frames, same on hit and guard. Pushback halved when attacker +0x15A (unless attacker +0x157 or ATKBOX+0x13 set); doubled if defender vital < 0; dir via +0x185; +0x1FA = frames to skip. dm_set_h_back overrides 0x188: ≥3 kept; attacker +0x157 → 0x20 (str 0) or 0 ; defender +0x15F (counter hit) → 0x22/0x23/0x24.
- **Reaction dispatch**: `pl_dm_init0` table (0x3922E0, by def+0x187): 0..11 and 16/17/34 `dm_normal`, 12 dm_tobi, 13/38 dm_down0, 14 dm_ashi, 15/28/29 dm_nage, 18 dm_down, 19/20 dm_fire, 21 dm_dfire, 22/23 dm_psy, 24 dm_dpsy, 25 dm_goro, 26/31 dm_guru, 27 dm_delec, 30/32 dm_sleep, 33 dm_kuzure, 35/36 dm_elec, 37 dm_poison, 39 dm_ranbu, 40/41 dm_pois, 42 dm_dpois, 43..47 dm_vec0..4, 48 dm_land, 49 dm_seiou. `dm_normal` plays `pl_char_set(1, damage_tbl[0x187])` and runs `damage0` → `pl_dm00..03` (hit). Guard runs `pl_dm10..14` (`pl_dm11` = `hit_back_sub(wk, 1)`, re-guards with anims 12/15 while back is held, def+0x500 bits 3/1). So crouching hit stun = standing (reaction types 3..5 head, 6..8 body, 9..11 crouch, from `dm_set_nml`: hit_dist head < body ⇒ head; ATKBOX+0x0D (`dm_kind`) 0/1/2 picks the variant).
- **Counter hit** (def+0x15F, also ×120% damage): `dm_set_h_back` maps strength 0/1/2 → 0x22/0x23/0x24 (only for ATKBOX.kind 0) ⇒ stun 14/20/25 (+2/+3/+4 vs normal hit). Attacker +0x157 forces 0x20 (light, 10 frames) or 0.
- Not yet checked against published frame data: mizuumi.wiki and srk.shib.live block automated fetches (2026-10-14); compare by hand / training mode.
- `framedata.py` prints `startup/active/recovery/total | hitstun blockstun adv` per attack animation (held 0x40 frame excluded, advantage when the first active frame connects; hitstop cancels for rows 0-31). UNVERIFIED ±1 vs in-game; also `counter` advantage.

## Character data files (Phase 2, 2026-10-14)
- **Loading** (`load_player` 0x199140 / `load_req_player`): character id = PLW+0x54A (copied to +0x001). Slot base = `RAM_FREE_WORK_START` + slot × 0x180000 + 0x200000 (PLW+0x54C). `LoadBin(file, dest, 1)` for `pl_pak_tbl[ch]` (→ base), `pl_tbl_tbl[ch]` (→ base+0x150000, animations), `pl_hit_tbl[ch]` (→ base+0x15A000, boxes), `em_tbl_tbl[ch]` (→ base+0x167000, CPU AI). Tables at 0x3CC150/1B0/210/270, 48 × u16 each (48 characters; files 347..490 in groups of 3, AI 299..346).
- **File numbers** (`LoadBin` 0x13C5C0): `(afs << 16) | entry`, afs 0 ⇒ 2, i.e. `ADXF_OpenAfs(2, entry)` = `disc/PS2/AFS02.AFS`. AFS header: `AFS\0`, count, then (offset, size) pairs. `disc/PS2/0FLIST.DIR` lists afs00..03. `tools/afs.py`.
- PLW+0xA0 = `CHAR_DATA*` = `&pl_table_bin[slot]` (64 bytes); `load_tex_player` (0x1407B0) sets +0x14 anim, +0x18 hit, +0x1C em to the load addresses. All file-internal pointers are u32 offsets from the file start.
- **Hit file** (`pl_type_set` 0x272A10): u32[0] → 4-byte entries (PLW+0x3A8, indexed by frame+0x0A); u32[1] → 8-byte **hurt sets** (PLW+0x174; bytes 0/1/2 = head/body/foot box index, 0 = none; bytes 3..7 unknown); u32[2] → u32[5] offsets: head, body, foot HITBOX tables (PLW+0x160/164/168), a 4th box table (PLW+0x16C, unknown use), ATKBOX table (PLW+0x170). u32[3..6] used elsewhere (not traced).
- **Anim file**: u32[0] → u32 kind offsets (PLW+0x3A0); kind → u32 offsets per animation number → 20-byte `PL_FRAME` records. pl00 has 12 kind slots but only 4 distinct lists (4..11 alias 0..3). `pl_char_set(wk, kind, no)` (0x1A31F0) stores kind/no at +0x210/+0x23C, `frame = anim + list[no]`, then `char_set3` (0x1A33C0) copies frame fields to PLW (+0xB0..0xB6), sets `hurt_idx = hurt_sets + hurt_set*8` and PLW+0x3A4, plays frame sound.
- **Playback** (`pl_char_move` 0x1A3110): if the current frame has flag 0x40, hold (+0xB3 = 0xFF). Else decrement +0xB2; at 0 advance 20 bytes; if the previous frame had flag 0x80 the record reached is a jump: `frame = anim + *(u32*)frame` (loops). Returns +0xB3 & 0x80 (animation ended).
- Guard animations: `pl_char_set(wk, 1, 12)` standing, `(1, 15)` crouching (grd_enable_ck auto-guard).
- Box coordinates: negative x = in front of the character in the data (attack boxes and leaning heads have x < 0); `dir` mirrors. Idle (kind 0 no 0) is a 6-frame loop; crouch (0/1) has lower boxes.
- **Character ids** (= PLW+0x001/+0x54A = index of pl_*_tbl = TU `plNN`): names from `up_name` (0x38AE30, 48 ptrs to 3-letter codes, used by Replay_record with ReplayWork team bytes). Codes use Japanese naming: `BAL` (8) = US Vega (claw; pl08 has `barcelona_set`), `VEG` (10) = US M. Bison (pl0a `cmd_psy_hand`), `BIS` (32) = US Balrog (pl20 turn punch `trnp`), `GOU` = Akuma, `RY2` = Evil Ryu (pl0f ashura), `SGK` (45) = Shin Akuma, `GOD` (46) = God/Ocean Rugal (UNVERIFIED), `ROL` (47) = Rolento (pl2f `delta`). Full list in tools/framedata.py. So atck_calc's char 8 = Vega (claw), 0x2D/0x2E = Shin Akuma / God Rugal.
- **Animation kinds** (pl_char_set kind; from constant call sites, `tools/charset_calls.py`):
  - **0 = movement/system** (shared code): 0 stand, 1 crouch, 2/3 walk, 10 turn, 16 jump start, 17 land, 21/24/27 guard (pl_guard_set), 30 escape/roll, 32/33 forward/back dash, 37/38 run, 52/53 ukemi, 58/59 throw (pl_nage_on), …
  - **1 = damage/guard reactions** (dm_*/pl_dm*): 12/15/18 guard reactions (standing/crouching/dm_grd_init), 36..42 dm_vec0..4, …
  - **2 = specials, supers, throws (per character)**. Special id = PLW+0x200, set by the TU's `cmd_<move>_ck` input checkers and dispatched via `plNN_sp_tbl` to `plNN_sp<id><step>`; strength PLW+0x142 (0/1/2 = L/M/H) is usually added to the animation number (`lbu 0x142` + K). Ryu: 0 Shoryuken (no 0-2), 1 Hadoken, 2/3 Tatsumaki (ground/air), 4 Shinku Hadoken, 5 Shinku Tatsumaki, 6 taunt, 7 guard cancel, 9 Shakunetsu, 10 Shin Shoryuken. (`cmd_sp_upper_ck` sets 3 for pl22.)
  - **3 = normals** via `pl_atck_nml(wk, no)` = `pl_char_set(wk, 3, no)`, shared layout (pl00 and pl0a checked): 0..11 close/far LP,MP,HP,LK,MK,HK; 12..17 crouch; 18..23 neutral jump; 24..29 diagonal jump; ≥30 command normals (per character; picked by PLW+0x206 bit 2 and distance PLW+0x202). Normal dispatch in `plNN_atck`: +0x1F8 crouch, +0x1F9 kick, +0x142 strength, +0x202 distance for close/far (Ryu LP < 0x20, MP < 0x2E, HP < 0x3A).
  - Check: Ryu kind 2 no 2 (H Shoryuken) has empty hurt sets for its first 8 frames (invincible) and the attack box on frame 5.
  - `tools/charset_calls.py` resolves call arguments by dataflow: constants, strength (`lbu 0x142`, also `<<1` = two animations per strength), `addiu`/`addu`/`sll`, values reaching a block through every branch into its label (incl. branch-likely delay slots), and `$s` registers set anywhere in the function (value sets, e.g. Ryu's Hadoken handler = `str+6|str+9`: base 6 for special 1, 9 for special 9 Shakunetsu). 2,889 of 3,073 call sites resolved; 51 of 1,568 special calls not (per-instance field loads, `movn`, tables).
  - `framedata.py` labels: kind 3 by the shared layout, specials by the `plNN_spXY` handler + the special ids that reach it (`plNN_sp_tbl`, indexed by PLW+0x200 in `plNN_special`) + the `cmd_*_ck` that sets each id, everything else by the shared function that starts it. Coverage over all 48 characters (2026-10-14, after the header-bound fix and table labels): kind 0 2434/3983, kind 1 1824/2478, kind 2 2620/3207, kind 3 1518/1597 animations (1551 after command normals; see tools/coverage_baseline.json). Kind 1 total dropped to 2431 when lists were also bounded by the frame data they point to.
- **Anim file header** (u32 offsets): [0] kind table (PLW+0x3A0), [2] projectile animation list (`pshlNN_*_int` → `shell_char_set(shell, anim + hdr[2], no)`), [3] effect list (`plsNN_char_set` → `ef_char_set`), [1]/[4]/[5] not traced. The projectile list can directly follow a kind list (Yun: kind 2 has 40 entries, hdr[2] starts right after), so framedata bounds kind lists by these offsets too. Earlier counts that included them were wrong.
- **Command normals** (kind 3 >= 30): chosen in `plNN_nml_p00/k00` (standing), `plNN_sit_p00/k00` (crouching), `plNN_jatck*` (air) by strength (PLW+0x142 compare chain) and **PLW+0x206** = held pad bits relative to facing (`pl_lever_set`: copy of +0x4F4 with bits 2/3 swapped when +0xA4): 1 up (UNVERIFIED), 2 down, 4 forward, 8 back (+0x500 = same layout, used for guarding). E.g. Ryu 30 f+MP, 31 f+MK, 33 f+HP; Zangief 34/35 db+MK/HK. `charset_calls.command_conditions` reads strength region + the nearest `0x206` mask test per constant; framedata labels `f+MP [fn]`. Coverage: 111/157 kind 3 >= 30 have a source, 68 with button+direction. Jump commands often lack a button (shared jatck_set). Some >= 30 numbers are follow-up steps of a normal (e.g. pl02_nml_k02), not separate commands.
- **Projectile list** (hdr[2]): 20-byte PL_FRAME records via `shell_char_set(shell, list, no)`; `pshlNN_set(wk, type)` (called from the character's special handlers) picks the `pshlNN_<type>_move` handler, which sets animations through `shell_char_set` or the `pshlNN_char_set(wk, no)` wrapper (`list = owner anim + hdr[2]`). framedata labels `proj` entries `<handler> <- <spawning special>`.
- **Effect list** (hdr[3]): **8-byte** records (s8 time, u8 flags 0x40 hold / 0x80 jump, 2 bytes, s16 sprite, s16 sound) via `ef_char_set` / `ef_char_move` (net_1A1A30). Set by `plsNN_*` (`plsNN_char_set(wk, no)`, number often from the object's +0x20, written by `plsNN_set` → `free_set(wk, arg)`) and by the attached-effect handlers (`efctNN_char_set`, `free*_char_set`, ~30 TUs) which play `PL_FRAME+0x12` of the owner's current frame (`eff_no`, 0 = none): e.g. Blanka Electricity (kind 2 no 12..17) attaches effects 1, 2, 3... per frame.
- Coverage after this (2026-10-14): projectiles 423/852, effects 794/1394 labelled (801 quoted earlier did not reproduce). charset_calls.list_calls resolves 495 projectile/effect call sites (87 unresolved), incl. interprocedural `arg_values` / `field_values` (object field written by the spawner from its argument, resolved at the spawner's callers).
- `catch_char_set(wk, n)` (thrown victim): frame n of kind 1 animation 0, not kind 2.
- Data-driven special sequences: `pl17_spa_L*` (Yamazaki Drill) = `dancing_tbl[str][+0x20][+0x1C]` (s32, 0-terminated, animations 60..100); pl1d_sp85 `dancing_tbl_003CF870`; pl2a_sp74 `pl2a_sp74_tbl0..2`; kind 1 reactions via `damage_tbl[0x187]`, `dm_down0_tbl`. `charset_calls.table_calls` labels these (whole table, so an over-approximation).
- charset_calls also resolves: blocks entered by falling through a conditional (non-likely) branch, and PLW fields stored earlier in the same function (`sb $r, 0x3CC($s)` → `lb`). 137 call sites still unresolved (win poses by `win_chr_tbl`, `0x3CC`-style state, per-character variants).
- Remaining unlabelled kind 2 animations with no code reference found (e.g. Cammy 60..98): probably unused data. No other routine writes PLW+0xB8/+0x23C besides pl_char_set/catch_char_set.
- `tools/framedata.py <ch> [kind]` dumps every animation (frames, durations, hurtboxes, attack boxes + raw ATKBOX bytes) from the AFS files. Output is disc-derived: keep it under `assets/` (gitignored).
  - `framedata.py all [outdir]` writes `assets/fd/<ch>.txt` for all 48 in one process (~4 s cold, <1 s warm; was ~170 s). Move labels are cached in `build/framedata_labels.pkl`, rebuilt when framedata.py/charset_calls.py/symbol_addrs.txt/the ELF or the asm tree (newest mtime, file count) change.
  - `tools/coverage.py [--check|--update]` prints labelled/total per list (kind 0-3, kind 3 >= 30, proj, eff; @0x0 excluded) over `assets/fd`; `--check` fails if a labelled count drops or a total changes vs `tools/coverage_baseline.json` (counts only). 2026-10-14: kind0 2434/3983, kind1 1824/2431, kind2 2620/3207, kind3 1551/1597 (>=30: 111/157), proj 423/852, eff 794/1394.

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
- When a function with a switch/static table is matched, its compiler-emitted table moves into C: add the symbol to `config/c_data.txt` (`tools/strip_c_data.py` drops it from asm/data after every split). `configure.py` (`patch_ld`) links `src/<tu>.c.o(.data/.rodata/.sdata/.sbss)` right before the TU's asm data, so this only works for data at the **start** of the TU's section; later data needs everything before it in C first.
- Function-local statics are named `name$N` by MWCC (N = internal counter, ours differs from the original's, e.g. `pl22_win_tbl$4` vs `$42`). Only bytes matter; `__N` names in symbol_addrs are the originals with `$`→`__`.
- pl22_win is not a switch: it indexes a static function-pointer table (`pl22_win_tbl`). MWCC emits each function's statics in a separate 16-aligned .data section.

## Batch matching (automatch, 2026-10-14)
- `tools/candidates.py [--game] [--max N] [--tu GLOB]`: unmatched functions (INCLUDE_ASM) by instruction count; `--game` drops SDK/CRI/libc TUs.
- `tools/automatch.py try --max N [--tu GLOB]`: per function, m2c (`tools/m2c`, real matt-kempster/m2c, gitignored clone; `--valid-syntax`, context = clang -E of common.h + plw.h + m2c.h + every prototype/extern in src/) -> fixups -> MWCC -> `cmpfn.py`. Best of up to 3 context variants: TU functions guessed `void f(PLW *wk)`; plain; "pass-through" (unknown callees get void* params up to the highest $aN set, the function gets the $aN it never writes). Results in try/am/results.txt (MATCH / diff=N / compile / m2c / asm). `apply`: one function at a time into src/, `ninja`, keep only if byte-identical (try/am/applied.txt).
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
- Speed (session 7): `retry-changed` = re-try only drafts the current pipeline would change (no-op right after a sweep: checked 93 pl_266FC0, changed 0).
- m2c IPA patch (session 7, tools/m2c-call-clobbers.patch on m2c 708d2d2): arch_mips `jal` clobbers only the regs listed for the callee in $M2C_CALL_CLOBBERS (json name -> written temps; outputs v0/v1/f0 always), translate.make_function_call keeps the rest live. Map: tools/call_clobbers.py (dest operand of every non-store/branch insn, mtc1-style 2nd operand, at/hi/lo always; transitive over jal/j; jalr/jr-reg or unknown callee = not in map = full clobber). super_nando: `uninit_a2` -> `arg0`, but m2c then also passes the live $a2 as an extra arg to nando_calc. Second m2c run only; +11 MATCH.

## Survey: unmatched game functions > 30 instrs (2026-10-14)
Script: `try/survey.py` (same TU filter as `candidates.py --game`). 5,943 functions, ~426k instructions.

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
- **Compiler: ee-gcc 2.9-ee-991111 (decomp.me `ee-gcc2.9-991111`; `-991111-01` identical on trials), `-O2`.** ADXT_SetOutVol, ADXT_Stop, ADXF_GetFsizeSct all MATCH (try/adxgcc/*.c).
- ee-gcc 2.96 (2.96-ee-001003-1): no — always builds a frame, different reg alloc (10/20 diff lines). `-O1`: 6 diff lines on 2 of 3.
- Not yet discriminated: -O2 vs -O3 (no inlining in trials), -G0 vs -G8 (no small-data access in trials); 991111 vs 991111-01. Pick a function touching .sdata/statics to settle -G.
- Tooling: `try/adxgcc/gcccmp.py <asm.s> <file.c> ee-gcc2.9-991111 "-O2 -G0" [-v]` (cmpfn normalization; compiles+assembles with the compiler's bundled `as` in Docker image `eegcc` built from try/adxgcc/Dockerfile = amd64 debian + libc6:i386). Compilers extracted to `~/.cache/eegcc/<name>/` from github.com/decompme/compilers releases. Docker (Colima) cannot see /tmp — keep compilers and sources under $HOME.
- Integrating into the build needs a separate GCC rule for src/adx*.c (not done; no ninja/src edits).

## Asset formats (host tools: tools/melt.py, tex.py, snd.py, clay.py)
Outputs are disc-derived: write them under `assets/` (gitignored). Run from the repo root (tools read `disc/PS2/AFS0n.AFS`).
- **Archives**: AFS00 = 38 CRI ADX streams (BGM/voice, `0x80` header); AFS01 = 67 Tamsoft sound packs (game file `0x10000 + n`); AFS02 = 518 game files (textures, sprites, anims, models); AFS03 = misc (PS2D icons, BOOT/PS2X text).
- **Meltw** (0x19FCB0, `tools/melt.py`): 16-bit-word LZ. Flag word (16 bits, MSB first): 0 = literal word; 1 = token `t`: `off = t & 0x7FF` words back, `n = t >> 11` (0 -> next word); off 0 = n zero words, off 0 n 0 = end. Used by `load_arc_texture`/`load_arc_sprite`/`load_tex_stage` (unpacks from RAM_FREE_WORK_START + offset into RAM_FREE_WORK_START).
- **Packed AFS02 entries**: u32 offset table (first offset = 4 * count), parts Meltw-packed (e.g. entry 17: 4 face TIM2s) or raw; other entries are one Meltw stream (sprite/texture archives: entry 10, 12...).
- **Texture archive** (after Meltw; `poladrs_change` 0x140750 relocates, `AR_load_texture_memory` loads): 16-byte records `{s16 w, s16 h, u16 1, u16 1, u32 offset of TIM2, u32 index}` terminated by w <= 0 (0xFFFF...), then the TIM2 files.
- **TIM2** (`flCreateTextureFromTIM2_2`, plTIM2*): standard Sony TIM2 (format 1 = 128-byte aligned), image types 4/5 (4/8-bit indexed, CLUT 32-bit, CSM1: 256-colour palettes have index bits 3/4 swapped), 16/24/32 direct. Pixels on disc are LINEAR. `flPS2Conv4_8_32` -> Conv4to32/Conv8to32 -> PageConv/BlockConv only rearranges PSMT4/PSMT8 for a PSMCT32 GS upload (port: upload linear, ignore). Alpha 0x80 = opaque (`flPS2ConvertAlpha`). `tex.py swizzle8/unswizzle8` = host reference of the PSMT8 layout (for VRAM dumps only).
- **PIC** (`flCreateTextureFromPIC_2`): Softimage PIC, magic 0x5380F634, BE, w/h at 0x5C/0x5E, channel packets from 0x60. **BMP** (`..._BMP_2`): 24 bpp only. **Memory/THD** (`flCreateTextureFromMemory`, plMEMSetContextFromThd): `{s16 w, s16 h, u32 fmt (low nibble 2/3/4 = 16/24/32-bit direct; 0x10/0x20 = indexed), u32 data}`. None of PIC/BMP was found in the AFS files; `tex.py` handles them anyway.
- `tex.py afs 2 assets/tex` exports every TIM2 found (container walk + Meltw + validated embedded-TIM2 search) -> PNG: 1,170 images, ~30 s; `tex.py png <file> <dir>` for one file.
- **Sound pack** (AFS01; `sdInitN` loads 0x10000/0x10001 into slots 1/5, `sdPlVoiceLoadN` 0x10002 + character into slots 3/4, via `LoadBin` + `tmsndPackLoad(buf, slot)` -> IOP RPC): 4 x `(u32 offset, u32 size)` at 0: [0] Sony HD bank header ("IECS" chunks Vers/Head/Vagi/Smpl/Sset/Prog; Head +0x0C hd size, +0x10 bd size, +0x14 prog, +0x18 sset, +0x1C smpl, +0x20 vagi), [1] BD = PS-ADPCM body, [2] Tamsoft `TSDRTseq` table (`RDSTqesT` on disc: per-id u32, low 24 bits offset, high byte flags), [3] 16-byte request records (unverified). Vagi: `IECSigaV`, size, max index, u32 offsets[max+1]; entry `{u32 bd offset, u16 rate, u8 loop}`. `snd.py packs assets/snd` -> one WAV per VAG; `snd.py adxs assets/snd` decodes AFS00 (ADX type 3, 4-bit, 18-byte frames).
- **AMO models** (stage/effect 3D; raw AFS02 entries 173..297 odd, 491..511 odd; `AR_set_model` 0x144020, `AR_set_material`, plAMO* 0x138050..0x138C40): header `{u32 amo off, u32 ?, u32 0x20 (reloc origin), u32 n, u32 render flags[n] from 0x20}`. AMO = chunks `{u32 type, u32 count, u32 size incl. 12-byte header}`: file flags (1 models, 2 materials, 4 textures, 0x10 version); model kind byte 2 = mesh with attribute chunks 0x100 prims (`u32 n | cull<<31, u32 idx[n]`, triangle strips), 0x200 material list, 0x400 per-prim material slot, 0x800 f32x3 vertices, 0x1000 normals, 0x4000 st, 0x8000 f32x4 colours, 0x80000 (unknown); material `{f32 diffuse[4], ambient[4], specular[4], power, s32 texture}`; texture `{u32 index, w, h}`. Textures likely come from the neighbouring (even) entry (UNVERIFIED: the ELF table pairing them is not decoded). `plAMOCreateClayFromImage` -> `ConvertModelMeshAMO*` -> `flCreateClayHandle`/`flPS2ConvClayData` build VU1 packets at runtime only; ports can render AMO directly. `clay.py info|obj <entry>`.
- Not yet covered: character sprite/animation archives beyond their TIM2s (layout in "Anim file" above), effect-model variant (`AR_set_effect_model`), weights/matrix chunks, ADX AHX.
