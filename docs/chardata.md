# Character data files — verified findings

Moved from NOTES.md.

## Character data files (Phase 2, 2026-10-14)
- **Loading** (`load_player` 0x199140 / `load_req_player`): character id = PLW+0x54A (copied to +0x001). Slot base = `RAM_FREE_WORK_START` + slot × 0x180000 + 0x200000 (PLW+0x54C). `LoadBin(file, dest, 1)` for `pl_pak_tbl[ch]` (→ base), `pl_tbl_tbl[ch]` (→ base+0x150000, animations), `pl_hit_tbl[ch]` (→ base+0x15A000, boxes), `em_tbl_tbl[ch]` (→ base+0x167000, CPU AI). Tables at 0x3CC150/1B0/210/270, 48 × u16 each (48 characters; files 347..490 in groups of 3, AI 299..346).
- **File numbers** (`LoadBin` 0x13C5C0): `(afs << 16) | entry`, afs 0 ⇒ 2, i.e. `ADXF_OpenAfs(2, entry)` = `disc/PS2/AFS02.AFS`. AFS header: `AFS\0`, count, then (offset, size) pairs. `disc/PS2/0FLIST.DIR` lists afs00..03. `tools/afs.py`.
- PLW+0xA0 = `CHAR_DATA*` = `&pl_table_bin[slot]` (64 bytes); `load_tex_player` (0x1407B0) sets +0x14 anim, +0x18 hit, +0x1C em to the load addresses. All file-internal pointers are u32 offsets from the file start.
- **Hit file** (`pl_type_set` 0x272A10): u32[0] → 4-byte entries (PLW+0x3A8, indexed by frame+0x0A); u32[1] → 8-byte **hurt sets** (PLW+0x174; bytes 0/1/2 = head/body/foot box index, 0 = none; bytes 3..7 unknown); u32[2] → u32[5] offsets: head, body, foot HITBOX tables (PLW+0x160/164/168), a 4th box table (PLW+0x16C, unknown use), ATKBOX table (PLW+0x170). u32[3..6] used elsewhere (not traced). u32[7] → the **shell table** (D86): u32 offsets per shell type → 12-byte entries `{hurt sets, hurt table, ATKBOX table}` indexed by +0x144; `pshl_tbl_set` 0x299240 / `pshl_tbl_set2` put them in a shell's +0x174, +0x160 (`hurt_tbl[0]` only) and +0x170. Blanka, Vega, Cammy and Vice have none.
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
- `framedata.py export --json [out]` (default `try/framedata.json`, disc-derived, gitignored): every animation that has a frame summary (2,816 over 48 characters since D73; 2,804 before, 2,079 when first written) with label, startup (first active frame) and startup_community (frames before it, = startup − 1, the SuperCombo convention; D58, 2026-12-02), active/recovery/total, str, hitstun/blockstun, adv hit/block/counter, ATKBOX kind, and damage = `atck_level_tbl` (0x3C88C0, u8[128][32]) row for `ATKBOX+0x08 & 0x7F`, ×100: `col16` (== level) and min/max over the 32 columns (column = PLW+0x1DD: 16 for human players, verified in D59). Stun, guard damage and meter per move: section "Stun, meter and guard damage" below. Checked: the JSON reproduces all 2,079 `  = ` lines of `framedata.py all`, and `all`'s text output is unchanged.
- Code layout (D55, 2026-12-02): `tools/framedata.py` is the argparse CLI (`[dump] <char> [kind|proj|eff]`, `all`, `export --json`, `kyo-paths`) over four layers: `fd_disc.py` (ELF/AFS reads, roster, ATKBOX decoding, hit_back/damage/knockdown tables), `fd_labels.py` (code labels, command list, names, inputs, meter; label cache), `fd_timing.py` (`frame_numbers`, the `MEASURED` runs (D66), `kyo_path`, `CODE_DRIVEN`) and `fd_export.py` (`dump`, `export_json`). Each layer imports only lower ones (test_framedata `Layers`); `framedata` re-exports every name. Checked on the split: the export JSON and all 48 `all` text files are byte-identical to the pre-split output, and kyo-paths gives the same JSON for 4 argument pairs.
- **Per-record geometry** (D60, 2026-12-02): every exported move has `geometry` = `{records, end, loop_to}`. `records` are the animation's PL_FRAME records in list order as stored, not the code-driven timeline: `frame` (1-based first frame when played straight through), `t` (record byte 0, s8), `flags` (0x40 hold, 0x80 jump), `spr` (sprite frame in the character's sprite set, AFS02 349 + 3 × chr_id; negative = none), `hurt_set`, `hurt` (the head/body/foot boxes present) and `atk` (`{index, box}` or null). `end` is `hold` (last record 0x40), `loop` (0x80 jump; `loop_to` = record index when the target is inside the list, a self-loop being a hold in the timing model) or `cut` (list ran out). Boxes are `[x, y, w, h]`: centre and half-sizes relative to the character position, y up, x < 0 in front, x mirrored when PLW+0x0A4 `dir` is set (`hit_range_ck` 0x14D510, src/dm.c: hit when |dx| ≤ (u16)(w1 + w2) and |dy| ≤ (u16)(h1 + h2), so a negative half-size makes that axis always pass; 1 labelled list has one, Rolento proj 30). `frame` counts `t` the way `pl_char_move` 0x1A3110 does (s8 timer decremented to 0), so a record with t ≤ 0 lasts 256 + t frames played straight; in game a handler leaves those records (839 such records, mostly in unlabelled lists), and the timing summary sums them as signed, so `boxes[].frame` and `geometry` agree only for moves without `code` and without t ≤ 0 (2,822 boxes checked in test_framedata `Geometry`). Checked: framedata_diff before/after shows only `geometry` (2,804 → 2,804), every other field byte-identical in value and key order, and `framedata.py all` text identical for all 48 characters. Ryu H Shoryuken (2/2): records 0-1 have no hurtboxes, ATK 36 `[-39, 47, 19, 24]` from frame 5.

## Spot-check vs community frame data (2026-10-24)
Source: SuperCombo Wiki pages for Ryu, Terry and Sagat (wiki.supercombo.gg, read 2026-10-24 in the built-in browser). The model was revised after this check (see docs/mechanics.md "Hitstun / blockstun / pushback", timing). Ours = startup/active/recovery and adv hit/block after the fix:

| move | ours | wiki |
|---|---|---|
| Ryu cr.LP | 4/4/6, +5 | 3/4/6, +7 |
| Ryu cr.MK | 5/6/17, −3 | 4/6/17, −1 |
| Ryu far HP | 8/10/20, −6 | 7/10/20, 0 |
| Ryu close HP | 4/8/24, −8 | 3/8/24, −8 (1st hit) |
| Terry cl.LP | 3/4/6, +5 | 2/4/6, +5 |
| Terry far HP | 8/3/31, −10 | 7/3/31, −10 |
| Sagat 5LP | 3/3/6, +6 | 2/3/6, +6 |
| Sagat far HP | 7/8/20, −4 | 6/8/20, −4 |

- **Damage matches** in Ryu's four moves, so col16 (= level × 100) looks like the normal-play column of atck_level_tbl. Still UNVERIFIED: PLW+0x1DD's writer has not been traced.
- **Active frames match.** Startup is always ours − 1: the wiki counts the frames *before* the first active frame, and we report the first active frame. This is a convention difference, not a bug. Since D58 (2026-12-02) the export also carries `startup_community` in the wiki's convention, and the text summary shows it as `startup N (community N-1)`.
- **Recovery** now counts the 2 frames from entering the 0x40 hold record to the first actionable frame. It matches the wiki in 34 of 37 normals (misses: Ryu far LK, Terry far MK, Sagat cl.HP, each off by 1 or 2).
- **Advantage** = hit_back list length + 1 − remaining attacker frames, from the asm trace. It matches the Terry and Sagat pages exactly for 14 of 20 single-hit normals. The other 6 read 2 higher on the wiki (Terry far MP/cl.MP/far MK, Sagat LK/MK/HK). **The Ryu page reads 2 higher on almost every move.** That is a wiki convention difference, not game data: Ryu cl.LP and Terry cl.LP have identical data (3/4/6, str 0, hitstop row 10, the same 12-frame list), yet the wiki lists +7 vs +5. Ryu far HP (−6 vs 0) remains unexplained. **D68 (2026-12-03): game data after all.** Hitstop does not freeze records whose frame attribute has bit 0x01 (`hs_char_move`, "Advantage: harness vs export reconciled" above): Ryu cl.LP plays 2 hitstop frames (+7, Terry cl.LP none, +5), far HP 6 (0 = wiki), measured on the native harness.
- Multi-hit moves (Ryu close HP/far HK/cl.HK, Terry cl.HP) use the first hit's strength and the first active frame, so they don't compare directly.
- H Shoryuken has no summary. Kind 2 no 2 ends in a 0x80 jump into an airborne loop that ends on landing (code-driven, like L/M via kind 2 no 3), so the frame list alone gives no total. Not handled.

### Live check in PCSX2 (D12, 2026-11-23)
`framedata.py export --json` (2,804 moves) checked against the running game for a Ryu sample. Method: patched PCSX2 DebugServer, training save state (P1 Ryu W=0x481780, dummy far enough that nothing connected: no `dm_data_set`/`hs_timer_set` hit in any run), turbo switched off for the runs by writing Sys+0x117 = 0 (restored to 5 afterwards; turbo gives 5 updates per 4 frames, docs/mechanics.md D06). Driver `tools/pcsx2_timeline.py` (input injected at sw_set 0x19F808; scratch wrapper try/scratch/d12/live_check.py, log live_check.log, not committed).

Live definitions, F0 = press frame (the move's animation is set in F0, so its first record is live in frame 1 of the export's 1-based count): **startup** = first frame whose PL_FRAME record has atk_idx != 0 (byte 9); **active** = first to last such frame; **total** = frame index after `pl_to_normal` 0x2726C0 or **`pl_to_sit` 0x272720** runs, i.e. the first frame a neutral handler (`pl_mv001` standing / `pl_mv002` crouching, both run pl_atck_ck, pl_nage_ck, escape, ...) can act.

| move (kind/no) | input | live S/A/T | export S/A/T | exit |
|---|---|---|---|---|
| far LP (3/1) | 5+LP | 3/4/12 | 3/4/12 | pl_to_normal |
| far MP (3/3) | 5+MP | 6/6/28 | 6/6/28 | pl_to_normal |
| far HP (3/5) | 5+HP | 8/10/37 | 8/10/37 | pl_to_normal |
| far LK (3/7) | 5+LK | 5/8/18 | 5/8/18 | pl_to_normal |
| far MK (3/9) | 5+MK | 9/8/28 | 9/8/28 | pl_to_normal |
| far HK (3/11) | 5+HK | 5/12/34 | 5/12/34 | pl_to_normal |
| crouch LP (3/12) | 2,2+LP | 4/4/13 | 4/4/13 | pl_to_sit |
| crouch MP (3/13) | 2,2+MP | 5/7/20 | 5/7/20 | pl_to_sit |
| crouch HP (3/14) | 2,2+HP | 4/11/40 | 4/11/40 | pl_to_sit |
| crouch LK (3/15) | 2,2+LK | 4/4/15 | 4/4/15 | pl_to_sit |
| crouch MK (3/16) | 2,2+MK | 5/6/27 | 5/6/27 | pl_to_sit |
| crouch HK (3/17) | 2,2+HK | 7/6/47 | 7/6/47 | pl_to_sit |
| L shoryuken (2/0, code-driven arc) | 6,2,3+LP | 5/14/47 | 5/14/47 | pl_to_normal |

- **All 13 match.** That includes far LK, which the wiki spot-check above listed as a recovery miss: the export is right there, and the code-driven shoryuken total (air arc + landing, `CODE_DRIVEN`) is right too.
- **Crouch normals end crouched.** After the 0x40 hold record (crouch LP: entered F11, W+0xB3 = 0xFF at F12) `pl_to_sit` (ra 0x272768 for char_set3) puts the player in crouching neutral (W+4..7 = 1/0/0/2) and `pl_mv002` runs on the next frame (= export total). With down released it then stands up through `pl_mv01` (1/0/1/x, 8 frames) and reaches `pl_to_normal` from `pl_mv013` (ra 0x269334), so a check that waits for `pl_to_normal` reads 8 frames too many. The first run of this check did exactly that (live_check_run1.log).
- Not covered: close normals (distance-chosen, dummy was far), advantage/hitstun (nothing connected), jump normals, other characters, turbo > 0 timings beyond the D06 ratio.

### Native harness (D63, 2026-12-03)
The same measurement on the native source port (wasm32 slice translated by wasm2c), no emulator: `make -C port fdtest`
builds the slice and runs `port/tools/fd_harness.py check` (logs and per-flip JSON in try/scratch/d63/check, not
committed). `port/tools/fd_harness.c` is linked into boot_slice: it plays the P68 menu prefix (port/tests/pads/p68_fight.pad
flips < 1800: training, Ryu P1 vs Kyo P2 (D68: not Ryo), waits for flip 1950 (P1 first walks at flip ~1923) and 10 neutral flips,
walks P1 to a set gap (P2 pos_x − P1 pos_x), presses the move and writes one JSON line per flip for both players
(routine bytes, anim_kind/no and record, atk_idx, frm_time, pos_x, vital, +0x14D, +0x153, +0x187, +0x18E, +0x1A4).
Test aids, as in D12/D59: turbo off (Sys+0x117 = 0); for block, P2's training guard mode Sys+0x12E[1] = 3.
Definitions are D12's (F0 = the frame the move's anim is set; startup, active, total as above).

- **Guard modes** (`grd_enable_ck` src/dm.c, `cmd_gc_check`/`cmd_gc_r_check` src/cmd.c): 3 = auto guard on a 50% roll
  per check; 8..12 always guard but also guard cancel (8 GC attack, 9 random GC attack, 10/11 GC roll, 12 random roll).
  D59's mode 8 blocked far HP and then counter-hit P1 with a GC here, so the harness uses 3 and reports a case
  that was not guarded. Holding back on pad port 1 did not make the dummy guard.
- **Buttons** under port/tests/cards/mc0's config (each alone sets far normal 3/1..3/11): Square LP, Triangle MP, R1 HP,
  Cross LK, Circle MK, R2 HK (L1 = HP, L2 = HK too).
- **Hitstop does not freeze the attacker 1:1.** Far HP on hit sets +0x14D = 14 on both, but P1's record keeps stepping
  for 6 of those frames and holds for 8; the whole move is 8 frames longer than on whiff. The harness counts a frozen
  frame as one that starts with +0x14D > 0 and leaves P1's record and +0xB2 timer unchanged.

| move (kind/no) | gap | whiff S/A/T | hit S/A/T (frozen) | block S/A/T (frozen) | net of frozen | D12 |
|---|---|---|---|---|---|---|
| far HP (3/5) | 200 / 89 | 8/10/37 | 8/18/45 (8) | 8/18/45 (8) | 8/10/37 | 8/10/37 |
| L shoryuken (2/0) | 200 / 40 | 5/14/47 | 5/28/61 (14) | 5/28/61 (14) | 5/14/47 | 5/14/47 |
| M shoryuken (2/1) | 40 | – | 5/30/72 (14) | 5/30/72 (14) | 5/16/58 | – (export 5/16/58) |
| H shoryuken (2/2) | 40 | – | 5/32/83 (14) | 5/32/83 (14) | 5/18/69 | – (export 5/18/69) |

- **All equal to D12** (far HP and L shoryuken on whiff, hit and block). M and H have no D12 live value; their net
  numbers equal the export's.
- Defender, same runs (stun = flips from contact to the dummy's first neutral flip): far HP hit and block stun 38;
  shoryuken block stun 38; shoryuken hit is a knockdown (dm_kind 18, stun 121). Damage on hit 1470 / 1680 / 1785 /
  1995, chip on block 210 / 223 / 249 (C groove, training). D63 first reported advantage as defender's first neutral
  flip − attacker's (+1 far HP, −18 / −29 / −40 shoryuken block); D68 corrects the attacker side by one frame, below.

### Advantage: harness vs export reconciled (D68, 2026-12-03)
- **The dummy (P2) in the P68 prefix is Kyo, not Ryo** (port/recomp/README.md said Ryo). Its damage animations are
  Kyo's: get-up 1/25 at anim + 0x2494, six 4-frame records (Ryo's 1/25 is at 0x1EEC, five 5-frame records), and the
  knockdown lasts knockdown_exit(Kyo) = 106 dispatches (Ryo 107). Hitstun/blockstun lists are the same for every
  defender, so D63's numbers stand.
- **When each side can act.** Attacker: `pl_suki_move` 0x29A010 calls `pl_to_normal` 0x2726C0 on the frame it sees
  frm_flags < 0, which checks no input, so the attacker acts on the frame *after* its first neutral flip. Measured:
  after far HP whiff (total 37) a single LP press on frame 36 or 37 is dropped and on frame 38 starts 3/1
  (try/scratch/d68/press_*). Defender: `pl_move1_exit` 0x26F3F0 (routine 1/1/2, set by move1_exit_set on the frame
  before) runs escape/throw/attack/guard checks before `pl_to_normal`, so it acts *on* its first neutral flip.
  advantage = defender's first neutral flip − (attacker's + 1) (`fd_harness.py summary`).
- **Hitstop does not freeze every record.** `pl_move0` 0x268620 spends each hitstop frame in `hs_char_move`
  0x1A3090, which runs `pl_char_move` when the current record's `frame_attr[1]` has bit 0x01 (`frame_attr` = hit file
  + u32[0] + PL_FRAME[0x0A] × 4, set per record by `char_set3` 0x1A33C0; not the record flag byte). Ryu far HP's
  records 3 and 4 use attribute 4 (`00 01 00 00`): 1 + 4 ticks and the step into record 5 play during the 14 hitstop
  frames, record 5 (attribute 0) holds for the remaining 8: the 6/8 split D63 measured. The export assumed every
  normal freezes for the whole hitstop; `fd_timing.hs_steps` now counts these frames per box (hitstop from
  `hs_timer_tbl` 0x381450 by ATKBOX+0x10, rows 0..31 = lv on both sides), exported as `hitstop_played`.
- **Knockdowns** use `knockdown_numbers` (D − 2, convention above) for every box whose ATKBOX+0x0D knocks a grounded
  defender down, not only the freeze supers: move `adv_hit` = minimum over the 48 defenders, `knockdown.by_defender`
  per defender, `adv_counter` null.

| case | harness | export before | export now |
|---|---|---|---|
| far HP hit / block | 0 / 0 | −6 / −6 | **0 / 0** (6 frames played) |
| cl.LP hit / block (3/0) | +7 / +7 | +5 / +5 | **+7 / +7** (2 played) |
| cr.LP hit (3/12) | +7 | +5 | **+7** |
| cr.MP hit (3/13) | +6 | +4 | **+6** |
| cl.HP hit (3/4) | −8 | −8 | −8 (none played) |
| shoryuken L/M/H block | −19 / −30 / −41 | −19 / −30 / −41 | −19 / −30 / −41 |
| shoryuken L/M/H hit (on Kyo) | +64 / +53 / +42 | −19 / −30 / −41 (hitstun) | **KYO +64 / +53 / +42**; min over defenders +60 / +49 / +38 |

All equal; `make -C port fdtest` now also checks far HP hit/block, cl.LP hit and the three shoryuken blocks against
these advantages. Export (2,804 moves): timing unchanged; advantage changes on 860 moves: 671 with records played in
hitstop (41 characters; 430 of them +2, up to +14), 208 knockdown moves, and the six Yuri / Orochi Iori freeze supers'
`adv_hit_last` −1 (convention). Wiki effects: Terry far MP, cl.MP, far MK and Sakura st.LP / cr.LP were the "2-frame
residue" (+2 on SuperCombo); they now match. Ryu cl.LP is now +7, the wiki's value. Sakura far HP moves −1 → +1
against a wiki value that matched before (not measured; Sakura is not reachable from the P68 prefix); Sagat LK/MK/HK
keep their residue (no attribute bit).

### Wiki comparison after D68 (D69, 2026-12-03)
The SuperCombo pages could not be re-read this session (the site's bot check refuses automated fetches, and
browser access to it was not granted), so the comparison is rebuilt from the records above: the session-34 export
(try/framedata_session34_baseline.json) equals the pre-D68 export for all 108 normals of these six characters, so a
move recorded as matching has wiki value = pre-D68 export value, and the listed mismatches give the rest.
Hit/block advantage of the normals the comparisons counted (pre-D68 → now):

| character | compared | adv match before | adv match now | moved by D68 |
|---|---|---|---|---|
| Ryu (4 rows in the table above) | 4 | 1 | **4** (cr.LP +7, cr.MK −1, far HP 0, cl.HP −8) | 13 of 18 normals |
| Terry + Sagat (20 single-hit normals) | 20 | 14 | **17**, or fewer if any Terry move below was in the set | Terry 8, Sagat 0 |
| Guile + Sakura + Cammy (52 single-hit normals; per-character split not recorded) | 52 | 48 | **50**, or 49 if Sakura far HP was compared (below); left: Guile far MP, Cammy far HP (unchanged, per-box) | Guile 0, Cammy 0, Sakura 4 (close/far LP = the wiki's st.LP, cr.LP, far HP) |

- **Fixed:** Terry far MP / cl.MP / far MK and Sakura st.LP / cr.LP (the residue, now +2 = wiki); Ryu cr.LP, cr.MK and
  far HP. Every one has a 2-frame first-active record with frame attribute 4 (`00 01 00 00`), except Ryu far HP (two
  attribute-4 records, 6 played).
- **Measured, no wiki row recorded:** Ryu close MK +1 (records 2 and 3 both attribute 4, 5 played; was −4), far LP +7,
  far MK +2 on the native harness (try/scratch/d68/adv_*, gap 40 / 90 / 70), with D68's far HP, cl.LP, cr.LP, cr.MP,
  cl.HP: nine Ryu normals, all equal to the export. The other moved Ryu normals (far MP, close/far LK, close HK, cr.LK,
  cr.MK, cr.HK, +2 each, one attribute-4 record) were not measured.
- **UNVERIFIED against the wiki** (moved +2, one 2-frame attribute-4 record at the first box; not known whether they
  were among the 20 Terry/Sagat rows): Terry close HK (record 3) −2 → 0, cr.MP (record 2) +3 → +5, cr.HP (record 2)
  +4 → +6, cr.MK (record 2) −5 → −3, cr.HK (record 3) −10 → −8.
- **Sakura far HP** (record 2 attribute 4, 2 played) −1 → +1. The Guile/Sakura/Cammy check skipped Sakura "st.HP" as
  multi-hit, but neither close HP (3/4, one new hit over three boxes) nor far HP (3/5, one box) counts as multi-hit in
  the export, so which one was skipped is not recorded: if far HP was compared it matched at −1 and now differs by 2
  (UNVERIFIED).
- **Sagat LK / MK / HK residue (unchanged, no attribute bit):** all are two-hit moves in the data (the second box is a
  new hit, `adv_*_last`): LK last hit −1 = wiki (first −3 + 2); MK −12 and HK −7 vs the wiki's −13 / −8 (first + 2).
  So the wiki's LK row reads the second hit; MK/HK stay 1 off (UNVERIFIED which hit the wiki measured).
- Not done: a harness run on a non-Ryu attacker (the P68 menu prefix only reaches Ryu vs Kyo) and a fresh wiki read;
  both are D70.

### Stored wiki table and fresh comparison (D70, 2026-12-03)
The six pages were re-read in Chrome (user's permission) and their ground normals compared with an export (the stored
copy of the wiki table and its compare tool were removed on 2026-12-09, P215: wiki data is not kept here). Rows map by label (5X = far, clX = close, 2X = crouch); a multi-hit move matches on its first or last hit; `-DWN`/`KND`
rows compare block only; a wiki total that isn't its own startup + active + recovery is not compared (Terry far HK,
Sagat cr.HP / cr.MK, Guile far LK / far MK / cl.LK / cl.HK / cr.MK / cr.HK and Sakura cr.LK have such totals).
Advantage, export after D68 vs the stored wiki:

| character | rows | adv equal | left |
|---|---|---|---|
| Ryu | 18 | **18** | – |
| Terry | 18 | **18** | – |
| Sagat | 13 | **13** | – (LK, MK, HK equal on the last hit) |
| Guile | 18 | **17** | far MP +2 vs −3 (wiki row inconsistent, above) |
| Sakura | 15 | **15** | – |
| Cammy | 18 | **17** | far HP +9 vs +5 (second box +7, above) |

- **D69 UNVERIFIED rows settled against the stored values:** Terry close HK 0, cr.MP +5, cr.HP +6, cr.MK −3, cr.HK
  block −8: all equal. Sakura far HP +1 = wiki +1 (her page lists one 5HP). Sagat MK −12 / HK −7 = wiki (last hit; D69's
  "1 off" was the pre-D68 first-hit value + 2 reasoning, the export's last hit now equals the wiki). The Ryu normals
  that D69 left unmeasured (far MP, close/far LK, close HK, cr.LK, cr.MK, cr.HK) all equal the wiki.
- **Timing residue** (advantage equal, recovery/startup not): Ryu far LK rec 6 vs 5, Terry far MK 18 vs 16 and cr.HK 28
  vs 29, Sagat cl.HP 4/11/26 vs 3/8/27 and cr.HK rec 23 vs 27, Guile far HP 14 vs 18 (wiki inconsistent, above),
  cl.MP 15 vs 16, cr.LP 6 vs 5, Sakura far HP 6/8/17 vs 5/3(2)5/23, Cammy cl.LK rec 6 vs 8, cl.HK 6/10 vs 8/8. Not
  traced here; D71 below measures them.

### Timing residue measured on other attackers (D71, 2026-12-03)
`fd_harness.py run --p1 NAME` now selects the attacker (Ryu, Sakura, Terry, Guile, Sagat, Cammy; P2 stays the Kyo
dummy). Character select moves a free cursor 4 units per held frame (`point_lever_ck` 0x1B9320 reads the held Psw word,
`point2id` 0x1B8BE0 maps the point to an id); a press shorter than about 8 frames snaps back on release and input is read
from about flip 1018, so `SELECT` holds a direction for 8-44 frames and the prefix after the select Cross moves back to
make room (`select_shift`). Each path was checked by the P1 char_id (PLW+0x001) the harness now prints at its start.
The 11 residue normals, native harness (try/scratch/d71/residue.jsonl): whiff at the round-start gap, close normals on
hit at gap 40 (Sagat 56: he cannot walk closer) and compared net of the frames the hitstop froze:

| move | harness startup/active/total | export | wiki startup+1/active/total |
|---|---|---|---|
| Ryu far LK | 5/8/18 | 5/8/18 | 5/8/17 |
| Terry far MK | 10/6/33 | 10/6/33 | 10/6/31 |
| Terry cr.HK | 7/6/40 | 7/6/40 | 7/6/41 |
| Sagat cl.HP (hit, adv −13) | 5/11/41 | 5/11/41, −13 | 4/8/38, −13 |
| Sagat cr.HK | 8/8/38 | 8/8/38 | 8/8/42 (row total 44) |
| Guile far HP | 7/6/26 | 7/6/26 | 7/6/30 |
| Guile cl.MP (hit, adv +2) | 4/3/21 | 4/3/21, +2 | 4/3/22, +2 |
| Guile cr.LP | 4/4/13 | 4/4/13 | 4/4/12 |
| Sakura far HP | 7/8/31 | 7/8/31 | 6/10/– (3(2)5) |
| Cammy cl.LK (hit, adv +3) | 4/6/15 | 4/6/15, +3 | 4/6/17, +3 |
| Cammy cl.HK (hit, adv −1) | 7/10/31 | 7/10/31, −1 | 9/8/31, −1 |

All 11 equal the export, so the wiki rows are off on these timings (their advantage is right).

### Every exported move on the harness (D64, 2026-12-04)
`make -C port fdmeasure` builds the native slice and runs `tools/framedata_measure.py` (test
`tools/test_framedata_measure.py`) over all 48 characters: P1 is the character (`fd_harness.select_pad`), P2 the Kyo
training dummy. Every move with a decoded `input` is played on hit and on block (training guard mode 2, always guard:
dm.c sets `auto_grd_timer[1] = 2` every frame), many moves per boot (`PORT_FD_INPUT` takes `gap/tokens;...`). Output:
try/framedata_measured.json (gitignored; per move the export's numbers, the measured ones and a `check`); per-boot logs
in try/fd_measure. A full run takes 6-8 hours at 3 boots at once (about 15 minutes a character); `--redo` replays only the moves a previous run
listed, `--chars 0,18` limits the characters.
- **Inputs** come from the export's `input` (label suffix L/M/H gives the button): motions one frame per direction,
  `[4]6` holds 60 frames, `nj.`/`j.` jump then press 10 frames later. Far normals play at gap 90 (then 70, 60 when they
  miss), command normals on HP/HK at 90 (6HP at 40 is a throw), the rest at 40 (then 80, 120). A walk that stops
  changing the gap (pushboxes touch, Blanka/Zangief/Honda stop at 45) starts the move where it is; when a move leaves
  P1 on the right, the next walk and its pad masks are mirrored.
- **Test aids per move:** P2 guard bar +0x1A9 = its max +0x1A8 and stun counter +0x19E = 0 (no guard crush or dizzy
  from earlier moves in the boot); turbo off (Sys+0x117).
- **Numbers** as `fd_harness check` (D63/D68): on contact active and total are net of the frames hitstop froze;
  recovery = total − startup − active + 1. Timing equal = startup, active and total equal the export (jump normals:
  startup and active; they are measured on whiff only). Advantage equal = the measured value is one the export gives for
  that side: `adv_*`, `adv_*_last`, a later box's, or a knockdown value against Kyo.

Totals over 2,804 exported moves:

| | measured | timing = export | advantage = export |
|---|---|---|---|
| hit | 1,619 | 1,235 | 737 / 1,015 |
| block | 1,127 | 788 | 848 / 1,079 |

Listed instead of measured (whole move): no decoded input 505 (follow-ups, CPU-only, shared animations), projectiles
127, aliases 13, `LP LP 6 LK HP` (not one motion) 2, Start 1; jump normals are not blocked (564, whiff only). Per side:
- native slice stops before the fight for Dhalsim, Nakoruru, Kyosuke, Athena and Chang (`write below 0x1000 at 0x5`,
  frames 1779-1845; 192 hit / 132 block; port bug, P185);
- character select reaches Akuma (13) for Shin Akuma (45) and Orochi Iori (31) for God Rugal (46): the hidden versions
  need more than a cell (78 / 54);
- move never set 225 / 249: on hit 135 of them share their input with a measured move (the input starts a sibling
  animation: Yamazaki's drill levels, Kyo's 236P chain, Iori's yaotome parts); 90 have no measured sibling (guard
  cancels `6PK` need blockstun, `[2]8P`, Akuma's hyakki follow-ups, Geese 632146K);
- Kim: his first move never returns both players to neutral, so the other 46 never start (42 / 30 rows "not started");
  (D72 below: every never-set side now has a specific reason; Kim 35 hit / 22 block measured)
- no contact after every gap 10 / 15, not guarded 3.

Hit timing differences (384): specials 296 (67 ran past the 200-frame record, so no total: long supers and throws;
120 active, 85 total only, 16 startup), normals 88 (71 active, mostly multi-hit and jump normals whose active span
counts gaps differently, 16 total only, 1 startup). Examples: Ryu Shinkuu Tatsumaki 1/2/26 vs 1/2/14 (adv +59 hit vs
+10), Ryu and Evil Ryu 6MK total 38 vs 40, Joe close/far MK total 25 vs 29/34, Bison press 1/12/102 vs 1/1/3, Vega
6MK startup 25 vs 22. Not triaged here: D73 sorts them into export errors and measurement artefacts, D72 closes the
coverage gaps above.

| id | character | moves | listed | hit measured | timing = export | adv = export | block measured | timing = export | adv = export |
|---|---|---|---|---|---|---|---|---|---|
| 0 | Ryu | 41 | 2 | 39 | 35 | 22/25 | 27 | 23 | 23/27 |
| 1 | Ken | 53 | 8 | 42 | 36 | 21/28 | 30 | 24 | 24/28 |
| 2 | Chun-Li | 67 | 29 | 38 | 31 | 19/23 | 26 | 19 | 20/24 |
| 3 | Guile | 60 | 16 | 43 | 34 | 18/24 | 31 | 22 | 21/31 |
| 4 | Zangief | 57 | 20 | 37 | 35 | 21/25 | 25 | 23 | 23/25 |
| 5 | Dhalsim | 50 | 16 | 0 | 0 | 0/0 | 0 | 0 | 0/0 |
| 6 | E. Honda | 75 | 30 | 42 | 31 | 16/27 | 30 | 19 | 21/30 |
| 7 | Blanka | 44 | 9 | 34 | 34 | 17/19 | 19 | 19 | 19/19 |
| 8 | Vega (claw) | 69 | 29 | 35 | 34 | 21/23 | 23 | 22 | 23/23 |
| 9 | Sagat | 57 | 11 | 45 | 33 | 18/25 | 33 | 21 | 20/31 |
| 10 | M. Bison (dictator) | 72 | 17 | 44 | 32 | 20/26 | 32 | 20 | 20/30 |
| 11 | Sakura | 71 | 27 | 43 | 34 | 21/27 | 31 | 22 | 24/31 |
| 12 | Cammy | 42 | 13 | 29 | 23 | 17/24 | 24 | 18 | 21/24 |
| 13 | Akuma | 41 | 3 | 33 | 32 | 17/21 | 21 | 20 | 20/21 |
| 14 | Morrigan | 41 | 4 | 36 | 20 | 17/21 | 24 | 16 | 18/24 |
| 15 | Evil Ryu | 50 | 15 | 34 | 32 | 16/22 | 22 | 20 | 20/22 |
| 16 | Kyo | 81 | 9 | 53 | 32 | 22/35 | 44 | 26 | 28/44 |
| 17 | Iori | 56 | 5 | 44 | 26 | 22/26 | 32 | 17 | 26/32 |
| 18 | Terry | 50 | 7 | 43 | 37 | 21/28 | 31 | 25 | 25/31 |
| 19 | Ryo | 81 | 10 | 60 | 37 | 18/32 | 35 | 20 | 20/35 |
| 20 | Mai | 40 | 3 | 37 | 31 | 16/24 | 25 | 19 | 22/25 |
| 21 | Kim | 63 | 16 | 3 | 0 | 0/0 | 3 | 0 | 0/0 |
| 22 | Geese | 52 | 9 | 34 | 29 | 17/23 | 22 | 19 | 19/22 |
| 23 | Yamazaki | 115 | 23 | 47 | 42 | 27/38 | 34 | 30 | 31/34 |
| 24 | Raiden | 62 | 25 | 37 | 31 | 16/24 | 25 | 19 | 19/23 |
| 25 | Rugal | 47 | 7 | 35 | 32 | 17/20 | 23 | 20 | 19/23 |
| 26 | Vice | 60 | 20 | 34 | 30 | 17/23 | 22 | 18 | 18/22 |
| 27 | Benimaru | 56 | 9 | 40 | 34 | 21/28 | 28 | 22 | 22/28 |
| 28 | Yuri | 64 | 23 | 39 | 31 | 18/23 | 25 | 19 | 20/24 |
| 29 | King | 85 | 12 | 55 | 30 | 17/25 | 32 | 22 | 22/32 |
| 30 | Nakoruru | 47 | 3 | 0 | 0 | 0/0 | 0 | 0 | 0/0 |
| 31 | Orochi Iori | 65 | 11 | 47 | 29 | 23/29 | 35 | 20 | 28/35 |
| 32 | Balrog (boxer) | 130 | 75 | 43 | 30 | 20/26 | 30 | 17 | 20/30 |
| 33 | Dan | 47 | 13 | 34 | 26 | 17/23 | 27 | 19 | 21/25 |
| 34 | Joe | 59 | 14 | 43 | 30 | 15/27 | 31 | 18 | 18/27 |
| 35 | Eagle | 55 | 2 | 50 | 42 | 23/35 | 37 | 29 | 31/31 |
| 36 | Maki | 46 | 8 | 36 | 27 | 16/21 | 24 | 15 | 17/22 |
| 37 | Kyosuke | 54 | 19 | 0 | 0 | 0/0 | 0 | 0 | 0/0 |
| 38 | Athena | 37 | 2 | 0 | 0 | 0/0 | 0 | 0 | 0/0 |
| 39 | Chang | 47 | 3 | 0 | 0 | 0/0 | 0 | 0 | 0/0 |
| 40 | Todoh | 58 | 21 | 34 | 23 | 17/24 | 19 | 11 | 15/19 |
| 41 | Rock | 50 | 6 | 35 | 30 | 18/22 | 23 | 18 | 19/23 |
| 42 | Hibiki | 75 | 12 | 41 | 23 | 18/30 | 29 | 11 | 19/29 |
| 43 | Haohmaru | 45 | 3 | 39 | 23 | 14/23 | 27 | 11 | 19/24 |
| 44 | Yun | 56 | 11 | 41 | 21 | 9/26 | 29 | 9 | 11/27 |
| 45 | Shin Akuma | 40 | 3 | 0 | 0 | 0/0 | 0 | 0 | 0/0 |
| 46 | Ocean/God Rugal | 43 | 2 | 0 | 0 | 0/0 | 0 | 0 | 0/0 |
| 47 | Rolento | 48 | 13 | 31 | 31 | 17/20 | 19 | 19 | 19/19 |

### Harness vs export triage (D73, 2026-12-06)
Every D64 difference sorted into an export error (E) or a measurement artefact (A), from the kept boot logs
(try/fd_measure, including redo/). `python3 tools/framedata_measure.py --rescore --export EXPORT.json` re-derives
try/framedata_measured.json from those logs with the current definitions and re-checks it against an export, no boots
(19 sides, all Ken, lost their log to a later redo and keep their numbers). Counts below are sides with a check and no
`reason` flag (1,750 hit / 1,197 block), before → after:

| | timing = export | advantage = export |
|---|---|---|
| hit | 1,341 → **1,469** (D75 1,628, D78 **1,678**) | 807 → **832** of 1,106 (D76 888, D77 917, D75 1,024, D78 **1,048**) |
| block | 841 → **956** (D75 1,116, D78 **1,162**) | 919 → **962** of 1,164 (D75 1,119, D78 **1,155**) |

D75's and D78's gains are the 209 hit / 206 block sides the export now takes from the harness: equal by
construction, not a model confirmed (the rescore's `check.harness` marks them).

**Fixed**
- **A: active span net of the whole freeze** (runner). D64 subtracted every frame hitstop froze from the active span,
  but a move that hits on its last box frames steps to a boxless record and then freezes (Iori close MP: box frames
  8-10, record 10104 held frames 11-20), so active came out 3 − 9 = −6. `framedata_measure.span_freeze` now takes off
  only the frozen frames between the first and last box frame (test `test_active_net_of_span_freeze`). 72 hit and 73
  block timings.
- **E: same-frame exit** (export). The generic handlers `pl_atck_move` 0x298EA0 and `pl_suki_move` 0x29A010 test
  `(s8)frm_flags < 0` and then call `pl_char_move` 0x1A3110, so the move ends the frame after the 0x40 hold record is
  entered (END_FRAMES = 2; the hold frame shows frm_flags 0xFF in the logs). Handlers that call `pl_char_move` first
  (`pl2c_nml_p05` 0x2560B0, `pl27_sp11`, ...) end on the same frame: total −1, attacker acts one frame sooner,
  advantage +1. The handler is the plNN_atck / plNN_spN step-table entry for the step on the move's exit frame. Over
  the logs every move-first handler ends with no hold frame (47 moves) and every test-first one with it (651); 192
  moves whose handler was not resolved all show it. `fd_timing.SAME_FRAME_EXIT` lists the 47 (Evil Ryu close MP,
  Maki, Athena, Chang, Todoh, Hibiki, Haohmaru, Yun normals and specials, and supers such as Chun-Li Houyoku); moves
  not measured keep END_FRAMES (UNVERIFIED where their handler is move-first).
- **E: jump normal 0x80 record** (export). A jump normal's handler does not end on frm_flags < 0, so its final 0x80
  record plays out with its box live (`pl_char_move` follows the jump only when that record's timer runs out); the
  export stopped before it. 14 jump normals gain 4-7 active frames (Morrigan and Kyo nj./j.LP 18 → 22) and all 516
  measured jump normals now equal the export; 12 Cammy/Dan jump normals whose only box is in that record were not
  exported at all and are now (2,804 → 2,816 moves; not yet on the harness).
- **E: trip knockdown** (export, D76). Sweeps set ATKBOX+0x0D = 14: `dm_set_ashi` copies it to def+0x187 and
  `pl_dm_init0_jmp__2264[14]` = `dm_ashi` 0x26D0C0 calls `dm_down` 0x26D0D0 (0x186 = 4, `dm_down_init`), the same
  `pl_dm40..45` chain as dm_kind 18; only the first animation differs (`damage_tbl[14]`; Kyo 1/23, then 1/20, 1/21,
  1/22, 1/25 as for any knockdown). `KNOCKDOWN_187` now includes 0x0E, so sweeps get the knockdown advantage per
  defender instead of a hitstun one (Ryu crouch HK −15 → +38 minimum, +42 against Kyo = harness). All 56 measured
  trip sides now equal, none worse (hit advantage 832 → 888 of 1,106); 121 exported moves change (advantage and
  `knockdown` fields only). `knockdown_exit` with kind 14 agrees with the original MIPS of `pl_dm40..45` (session 51's
  interpreter, try/scratch/d76/trip_check.py) for every launch value trip boxes use (1, 5, 7, 23, 70) × 48 defenders:
  240/240.
- **E: the other knockdown and launch reactions** (export, D77). `pl_dm_init0_jmp__2264` 0x3922E0 by def+0x187:
  0x0D 13 `dm_set_down` → 13 `dm_down0` (0x186 = 4; first anim `dm_down0_tbl` 0x3CFF30[def+0x18B] while 0x18B ≤ 0xF,
  else `damage_tbl[13]`), 21 `dm_set_fdown` → `dm_dfire` and 26 `dm_set_guru` → `dm_guru` (0x186 = 4,
  `dm_down_init`; fire_set / pl_spin_sd are effects and sound) all run the `pl_dm40..45` chain, so they only needed
  `KNOCKDOWN_187` entries and their first animation. 12 `dm_set_tobi` goes to `dm_set_down` (13) when ATKBOX+0x13 ≠ 0
  (every measured case, e.g. Eagle golf) and otherwise to `dm_tobi` (0x186 = 3): `pl_dm30` sets frm_time 1 and
  `dm_rate_set` 0, `pl_dm31` falls (anim steps only while vel_y < 0) and calls `move1_exit_set` on landing: the
  defender lands on its feet (4 boxes: Rugal and God Rugal close HK, Kim close HP and its shared copy; none measured on that box: Rugal
  close HK connects with its first, hitstun box). 30
  `dm_set_sleep` → `dm_sleep` (0x186 = 7): `pl_dm70` sets timer 0x1E, `pl_dm71` counts it, then 0x186 = 4, step 4,
  down_timer + 8 and `pl_dm44/45`; it never runs `pl_dm42/43`, so no SAFE FALL or +15 (those fields equal the plain
  value). `down_timer` (0x1B0) is s8: ground time 126 + 8 wraps negative and the defender gets up at once (5 dm_guru
  boxes), now modelled. 16 `dm_set_hbokki` (and 17 `bbokki`) is hitstun (`dm_normal`, HEAD_H / BODY_H, crouch cleared)
  and needs no model: it skips `dm_set_h_back`, and all 9 such boxes with ATKBOX+0x13 = 0 are strength ≥ 3, where the
  export's counter and air-attacker cases do not apply. Checks: `knockdown_exit` agrees with the original MIPS
  (try/scratch/d77/react_check.py, from D76's interpreter, calling `pl_dm<0x186><step>`) for every (kind, launch,
  ground time) the export's boxes use × 48 defenders, 5,376/5,376, and the tobi path for 61 launches × 48, 2,928/2,928.
  29 hit sides now equal (Honda f+HK +59, Kyo f+HP +61, Mai Ryuuenbu +62, Yamazaki sp_yaki +40/+43/+44, Eagle golf,
  Dan Koryuken, Honda f_zutuki M, Cammy asn, Maki and Chang specials, Geese f+HP, Hibiki far MK, Yun close MK and far HK), none worse (hit advantage 888 → 917 of 1,106);
  432 exported moves change (advantage, knockdown and adv_counter fields only; adv_counter goes null on a first
  knockdown box as in D68).
- **E: chained animations → harness timings** (export, D75; user chose harness timings over per-handler sims or a MIPS
  attacker interpreter, 2026-12-06). A move whose step handlers `pl_char_set` into other animations (rekkas,
  landings, hit/block branches) runs past its own animation, which is all the disc export times.
  `framedata_measure.measured` now records each side's `chain` (the other P1 animations before the first neutral
  frame, in order), and `framedata.py export --harness MEASURED` (tools/fd_harness_timing.py) takes a side's
  startup/active/recovery/total and advantage from the harness where that side has a chain, a total, no `reason`
  flag and timing that differs from the disc numbers: 175 moves, 159 hit / 160 block sides. The disc numbers stay
  under `disc`; `harness` holds both sides, `harness.sides` the ones used, and `harness.handlers` the evidence: for
  every chained animation the functions in the character's own TU that call `pl_char_set` with it, resolved by
  `charset_calls` over the original asm (all 452 chained animations resolve, every function has an address; e.g. Kyo
  kototuki 2/34 goes 2/40 on hit and 2/37 on block, both from `pl10_sp44` 0x1FC9C0, total 92 / 47 vs 28 from the
  disc). Hit and block often differ, so the top-level timing is the first listed side's (hit when both) and the
  check compares each side with its own numbers (the disc ones when only the other side was taken). Limits:
  advantages from the harness are against Kyo (P2) only; moves the harness did not measure (no decoded input, ran
  past the 200-flip record) keep the first-animation numbers, UNVERIFIED where they chain; box-level fields stay
  disc-derived. The plain `framedata.py export --json` is unchanged (disc only); try/framedata.json is built with
  `--harness try/framedata_measured.json`. None of the 2,947 measured sides got worse; framedata_diff: only the 175
  moves (timing, advantage, `disc`, `harness`, `timing_source`).

- **E: own-animation timing → harness timings** (export, D78; same decision). Sides that stay in their own animation
  but whose timing differs from the records (code-driven specials: Balrog dash punches and headbutt, Honda
  f_zutuki and o_musou, Cammy asn and fgc, Yun zetu, Zangief rallies, Benimaru sp_koma, King sp_trap, Mai
  spshinobi, Yamazaki sp_kaesi, Vega f+MK, Bison crouch HK, Haohmaru close HP, Yun close HK; super-freeze specials:
  Sakura, Dan, Balrog ex_turn) take the harness numbers too (`harness.why` "own animation"): 50 moves, 50 hit / 46
  block sides. The super-freeze class is not a runner artefact: the attacker keeps stepping through the freeze
  (startup equals, 58 for Sakura sp_midare L) and the extra frames are a step handler holding a record (`pl0b_sp65`
  0x1E8250 keeps record 23 with its timer stopped for 21 frames before step 6). Evidence for every taken move
  (D75's too): `harness.steps`, the step-table functions for each (routine, step) the harness saw, from the
  `plNN_spN` table (or the table holding the handler named in the label; Ryo's are `_jp__`) or the `plNN_atck`
  table for the input's stance and button (all 225 moves resolve). `framedata_measure` records `steps` and `gap`
  per side; these timings hold at the harness gap (`harness.<side>.gap`), UNVERIFIED at others for moves that travel.
- **Advantage only → `adv_<side>_harness`** (export, D78). Where a side's timing equals the export but the harness
  advantage is none of the values the export's definition gives (`framedata_measure.adv_candidates`), the export
  keeps its values and adds the harness one: 27 hit / 7 block sides. Causes as seen then (D65 below traces each and corrects some):
  multi-hit knockdowns whose later hits land on an already airborne defender (the export models every hit on a
  grounded one: Ken, Akuma, Evil Ryu, Sagat uppercuts, Terry Rising Tackle, Rugal Genocide Cutter, Joe Tiger Kick,
  Mai Kagerou H, Athena f+MK, Ryo Zanretsuken, Orochi Iori reppa, Terry Crack Shoot H); a later box or frame
  connecting at the harness gap (Vega f+HK, Yun far MK, Sagat close HK, Guile and Rugal crouch normals, Raiden
  close/far HK, Chang far MK, Yun and Rolento f+MK, Ryo Tenchi H block).

**Open** (after D78; sides)

| class | hit | block | what is needed |
|---|---|---|---|
| ~~A ran past the 200-flip record: no measured total~~ (D72: 600-flip record; P211 fixed Kim's 214K / 21416K) | ~~72~~ 0 | ~~33~~ 0 | – |
| A jump normal on hit: the harness connects where its 10-frame delay puts the button in the arc, the export gives the deepest hit | 32 | – | none (definition; +1 Dhalsim nj.LP, D72) |
| ~~A Ken abise L/M block: its log was lost to a redo~~ (D72: Ken re-run from scratch) | – | ~~2~~ 0 | – |

Every other measured side equals the export or carries its harness value (`timing_source` harness, `adv_*_harness`).

### Coverage gaps closed (D72, 2026-12-06)
Runner changes (`tools/framedata_measure.py`, tests in `tools/test_framedata_measure.py`):
- **600-flip record** per move (was 200): the 72 hit / 33 block sides that ran past the record now have a total,
  except Kim's 214K / 21416K (below).
- **Hung moves go last**: a move whose players never return to neutral (`[fd] skip move N` after it) is moved to the
  end of the next boot with every strength of its motion and buys one more boot (at most 8 a side); its measurement
  carries `hangs` (measured file only, not the export).
- **Redo logs kept**: each redo boot takes a fresh `try/fd_measure/redo/<cid>_<side>_<n>` (a redo used to overwrite the
  previous one; Ken lost 19 logs that way); rescore takes the newest log per move. `--fresh IDS` re-measures
  characters from scratch inside a `--redo` (Ken, Kim this run). `--redo` also replays sides with no total and
  moves the export gained since the last run (the 12 Cammy / Dan jump normals: all 24 sides equal the export).
- **Specific reasons** for sides the input never sets (`never_set`; no side is left as plain "move never set"):
  `played inside K/N` when another measured move of the character plays it in its chain; the `NEVER_SET` table
  (handler and condition per move, below); `<input> plays K/N here (another branch of its handler)` when the
  same input starts a measured sibling; on block, `a part played on hit only` or the hit side's reason.

Export fix (`tools/fd_labels.py` `NML_CHAR`, `fd_export`, `fd_timing`): **Dhalsim**'s normals 12-29 play only with
back held (`pl05_sit_p00` / `pl05_sit_k00` test `lever_act & 8`; `pl05_jatck_set` adds 0x15 otherwise). Plain 2X is
30-35 (the kicks are slides, ended by `pl05_sit_k02` in 36-38), plain jump normals 39-50, back + jump normals 18-29.
The export labelled 12-29 as plain crouch / jump normals and had no 39-50: labels and inputs (`1X`, `nj.4X`, `j.4X`)
are now per animation and 39-50 are exported (2,816 → 2,828 moves). The harness confirms it (1LP plays 3/12, 2LP 3/30,
nj.LP 3/39).

Results (before → after; try/framedata_measured.json, try/framedata.json rebuilt with `--harness`):

| | measured | timing = export (old export) | timing = export (new export) | adv = export (new export) |
|---|---|---|---|---|
| hit | 1,750 → 1,843 | 1,678 → 1,764 | 1,841 | 1,161 / 1,222 |
| block | 1,197 → 1,228 | 1,162 → 1,194 | 1,227 | 1,220 / 1,227 |

No side got worse (try/scratch/d77/worse.py). 289 moves now carry harness timing (was 225): the newly totalled long
supers take their measured length and advantage (Ryu Shinkuu Tatsumaki 2/37 total 108 → 195, Bison 2/60-62 startup
one earlier). Advantage left unequal: 32 jump normals on hit (definition) and 29 hit / 7 block sides of the D78
"advantage only" class.

Per side, what is not measured and why (hit / block):
- **jump normals on block** 588: whiff only (definition, D64).
- **Shin Akuma (45), God Rugal (46)** (fixed by D79, 2026-12-06, below): character select picked Akuma / Orochi
  Iori because the harness cards leave both characters locked.
- **Kim** (fixed by P211, 2026-12-06): hangetu 214K and houou 21416K never landed in the native slice, and every
  move after them was skipped (the "round start" hang was those moves played first). Cause: a dropped argument in
  the wasm build (docs/native-port.md, "`live_args.py` and K&R bodies"). Re-measured from scratch: 43 hit / 27 block
  sides, all with a total, none worse; hangetu L/M/H total 57/60/64, houou 121. Tenbu (2363214K, 2/53-57) is never
  set: the harness input plays hangetu 2/10 (its trailing 214K wins), UNVERIFIED why the super checker misses it.
- **played inside another move** 23 / 44: measured as part of that move's chain.
- **another branch of the same input** 151 / 153: the input starts the measured sibling (strength, distance, timer or
  hit-check branches; Yamazaki drill levels, Kyo 236P chain, Iori yaotome parts, Bison U-drill parts).
- **hit only** – / 13: a later part that plays only on hit (the hit side has it).
- **NEVER_SET table** 61 / 61 (the 64 hit sides that had no sibling, by handler):
  guard cancels `6PK` (Dhalsim, Bison, Sakura, Morrigan, Ryo, Vice, Benimaru, King, Eagle, Chang, Rolento) need
  blockstun; Bison devil reverse dive (`pl0a_sp072`: a punch in the jump, `lever_chg & 0x700` above ground_y + 0x40);
  Akuma hyakki follow-ups (`pl0d_sp0e_p_check`); Geese / Rock Deadly Rave parts (`pl16_sp75` dead_sw_t / dead_chr_t,
  `pl29_sp85` rave_sw_tbl / rave_char_tbl: timed presses after the first hit); Geese atemi H (a counter: P2 never
  attacks); Nakoruru Mamahaha ride (`pl1e_sp63`, presses during the ride); Maki sp_kick H (`pl24_sp74` / `_sp75`,
  kick press); Rolento delta air attack (`pl2f_sp7_atck_set`, press in the air, UNVERIFIED); Yun tora (`pl2c_sp30`
  sets strength + 0x12 only at timer 0, else 0x15; UNVERIFIED which press clears it); hit_flag parts not reached on
  the harness hit (Vega `pl08_sp93`, Athena `pl26_sp32` / `pl26_sp84`, Todoh `pl28_sp56`, Yun `pl2c_sp93`;
  UNVERIFIED why); Rugal special 6 `pl19_sp60` not reached by its decoded 236P (UNVERIFIED); Dhalsim close MK (5MK
  picks far at every gap, UNVERIFIED); Kim tenbu (the Kim hang).
- **no contact** 12 / 17, **not guarded** – / 9: as D64.

### Shin Akuma and God Rugal unlocked on the harness (D79, 2026-12-06)
**Unlock.** The available-character mask is two words at Sys+0x164 / Sys+0x168 (SystemWork 0x49D370, so 0x49D4D4 /
0x49D4D8): src/esel.c skips a cell whose bit `((s32 *)Sys)[0x59 + id / 32] & 1 << id % 32` is clear, and
src/sel_1BE5D0.c tests 0x2000 (Shin Akuma, 45) and 0x4000 (God Rugal, 46) in Sys+0x168. A RAM dump at character
select (flips 1000 and 1030, PORT_BOOT_RAMDUMP) reads Sys+0x164 = 0xFFFFFFFF, Sys+0x168 = 0x00009FFF with the harness
cards (port/tests/cards): both bits clear. Test aid `PORT_FD_UNLOCK=mask` (port/tools/fd_harness.c) ORs the mask into
Sys+0x168 every frame from Sys[0] = 2 on (character select through the fight); `fd_harness.run_moves` sets it for
`p1` 45 / 46 only (`UNLOCK`), so the other characters' boots are unchanged. With it run.log shows `chars 45 16` /
`chars 46 16`.

**Results** (`framedata_measure --redo --fresh 45,46 --chars 45,46`, then `--rescore`; before → after over all
characters): hit measured 1,851 → 1,920, timing = export 1,844 → 1,914, adv = export 1,165/1,232 → 1,206/1,284;
block measured 1,233 → 1,278, timing = export 1,230 → 1,272, adv = export 1,223/1,233 → 1,264/1,278. No side got
worse (try/scratch/d77/worse.py; the full rescore also lifts 19 Kim checks from his P211 logs). Shin Akuma: 35 hit /
23 block measured; God Rugal: 34 / 22. The export (`--harness`) changes 11 moves of the two, e.g. God Rugal
jheaven 2/45-47 total 89 → 155-172 and gouki 2/65 total 93 → 519 (harness timing, as D72's long supers).

Not measured, with reasons (`NEVER_SET` in tools/framedata_measure.py; the 3 / 2 listed moves have no decoded input,
the 12 + 12 jump normals are whiff only on block, Shin Akuma far MK has no contact at gap 90):
- Shin Akuma 2/55, Tenma Shurettou landing (`pl2d_sp0e3`, step table `pl2d_sp0e_tbl` 0x391AB0): the decoded 22KK
  (2,2,2+LK+MK) plays crouch MK 3/16, and 2,2,2+KKK / PPP crouch HK / HP; with a neutral between the downs (2,5,2+KK
  or KKK) the move starts (2/53, `pl2d_sp0e0`) but step 1 `pl_suki_move` returns to neutral before the drop
  `pl2d_sp0e2` (condition UNVERIFIED).
- God Rugal special 6 `pl2e_sp60` (2/30-32): the decoded 236P plays 2/0-2/2, which are not export moves (as Rugal's
  `pl19_sp60`; UNVERIFIED). Special 3 `pl2e_sp31` (2/77): the decoded 623K plays 2/14, 2/17, 2/20 (not export
  moves; UNVERIFIED why).
  (D81 below: both explained and measured.)

### God Rugal's missing Destroyer Cutter, air specials and 22 motions (D81, 2026-12-06)
- **God Rugal 2/14-16 were not exported.** Rugal's Genocide Cutter has a code-driven arc sim (`rugal_total`,
  CODE_DRIVEN 25/2/14-16); God Rugal had none, so his frame list alone gave no total and `dump` dropped the moves. His
  handler differs (`pl2e_sp3_tbl` 0x391BB0 = sp30, sp31, sp32, pl_suki_move, sp34): sp30 gives H vy 0x50000 with acc
  -0x4000 (L/M 0x50000 / 0x70000, -0x6000), and `pl2e_sp31` at the apex sends H to 2/0x4D (vy 0x48000, acc -0x4000,
  step 4 `pl2e_sp34` rises until vy <= 0, then the fall in 2/0x4D and landing 2/0x16). New sim `god_rugal_total` (`MEASURED` runs since D66):
  totals 47 / 55 / 80, equal to the harness on hit and block. 2,828 → 2,831 moves.
- **2/77 is the H branch.** `strength_chain` now reads `bne $str, $k, L` whose fall-through sets the animation, and
  the label takes that strength (it fed only names before): God Rugal 2/77 H, and Ken 2/47-53 L/M/H, Sagat 2/28 H,
  Ryo 2/68 M, Rugal and God Rugal 2/53 H, Yuri 2/74 H. The runner now presses their button: Ken 2/50 and 2/53 are
  measured (equal to the export).
- **Air-only checkers take a jump** (`sp_air`, the +0x157 gate): the export input of an id that only air checkers
  set gets `j.`: Rugal and God Rugal Dark Smash `j.236P` (2/30-32), Kim Heavenly Phoenix Kick `j.2363214K` (2/53-57,
  the tenbu "hang" of P211 and the D80 note: on the ground the trailing 214K plays hangetu). The runner plays a `j.`
  special as an up-forward jump with the motion timed so the button comes JUMP_DELAY frames later, measured on hit
  and block (jump normals keep whiff-only block).
- **22 motions** get a neutral between the repeats (`2,5,2+KK`). It is the only such input (Shin Akuma 22KK,
  `cmd_22k_check` + `cmd_KKK_check`, special 0xE). It plays the teleport 2/53; the drop 2/54 and landing 2/55
  (`pl2d_sp0e2` / `sp0e3`) need step 2, which nothing on this path writes (`pl_suki_move` only returns to neutral;
  UNVERIFIED what sets it), so 2/55 stays never set with that reason.
- God Rugal's 236P plays 2/0-2/2, Reppuken (special 0 `pl2e_sp00`, 2/strength): a projectile thrower with no box of
  its own, exported as its projectiles (proj 0-2), as every other character's.

Results (`framedata_measure --redo --chars 1,21,25,28,45,46`, then `--rescore`): hit measured 1,920 → 1,938, timing =
export 1,914 → 1,926, adv = export 1,206/1,284 → 1,217/1,302; block measured 1,278 → 1,291, timing = export 1,272 →
1,285, adv = export 1,264/1,278 → 1,276/1,291; 24 checks better, none worse. With `--harness`, Dark Smash (25 and 46),
Kim's Heavenly Phoenix Kick, Yuri 2/74 and God Rugal 2/77 take the harness length (Dark Smash: the dive and landing
2/33 after the frame list's end).

### Follow-ups, Deadly Raves and air supers measured (D80, 2026-12-06)
**Follow-up inputs.** `FOLLOWUP` in tools/framedata_measure.py gives a move its own input: (input, strength,
tokens pressed after it, gap[, tokens before it]); `plan(m, cid)` uses it before the export input. Each was found
with a probe (try/scratch/d80/probe.py: the kind-2/3 animations P1 plays per candidate input):
- Bison devil reverse 2/24-26: `[2]8P`, any punch 12 flips on (`pl0a_sp072`); the stomp keeps the dive's strength.
- Akuma hyakki 2/63-65: `623K`, a punch while falling (`pl0d_sp0e3` -> `pl0d_sp0e_p_check`), window 26-38 flips.
- Maki Tesshinhou 2/45, 2/48: `236236K`, a kick 60-80 flips on (`pl24_sp74` / `sp75`).
- Rolento delta 2/28-30: `214P`, LP / MP / HP 8-14 flips on (`pl2f_sp7_atck_set`).
- Nakoruru Mamahaha ride 2/28, 29, 31, 32: `214K`, then LP / MP / LK / MK 24-32 flips on (`pl1e_sp63`).
  `com_tukamaru` (src/pl1e.c) also needs PLW+0x3C9 set, still clear at fight start, so these wait 120 flips first.
  Their totals run until she is back to neutral (about 375 flips, ride included).
- Vega Red Impact 2/38-39: charged in down-back (`[1]646P`); the `[4]` charge walks P1 back out of grab range.
- Deadly Rave (Geese 2/32-39 `pl16_sp75`, Rock 2/69-76 `pl29_sp85`): `632146LK` (`lk_sp_ck`), and after the dash
  hits (2/31, 2/68) each part needs a fresh press (`lever_trg ==`) of the next `dead_sw_t` 0x38ED20 /
  `rave_sw_tbl` 0x391070 entry (LP LP LK LK MP MK HP HK) while the frame's `frm_02` is set (`com_dead_sw`).
  Cycling all six buttons every 3 flips plays all eight parts. Each part's harness total runs to the end
  of the rave (the last part, 2/39, equals the disc: 7/4/25).

**Labels** (`tools/fd_labels.py`): a button-group check after `pl_special_set` only picks a variant, so the input
ignores it (Yun tora 214P, not 214PP). `lk_sp_ck` / `hp_sp_ck` join `BTN_GROUP` (Deadly Rave 632146LK, finisher
214HP). A checker that calls `pl_sp_ok_ck2` (0x297D80) or `super_ok_ck2` (0x297C50) and not their ground forms is
air-only (Athena arrow j.214K and j.236236K, Yun ranbu j.214214K; Ken's senpu calls both, so it stays 214K).
Dhalsim's even standing normals are `back X` (`pl05_nml_p00` / `k00` pick the even slot on +0x206 & 8).

**Confirmed reasons left** (`NEVER_SET`): guard cancels (6PK only in blockstun) and counters (Geese atemi
`pl16_sp13`, Todoh's catch `pl28_sp54` / `sp56` after the `pl28_sp52` wait) need P2 to attack, which the harness
cannot do. Yun 2/35 on block: `pl2c_sp93` bounces off (hit_flag < 0, 2/33) and the catch runs only on hit.
Shin Akuma 2/55 is still UNVERIFIED (step 2 of `pl2d_sp0e` is never written on the 22KK path). (D82 below: all measured.)

Results (`framedata_measure --redo --chars 5,8,10,13,22,30,36,38,41,44,47`, then `--redo --chars 30` for the
wait; old and new rescored against the same `--harness` export): hit measured 1,938 -> 1,979, block 1,291 -> 1,329,
none worse (try/scratch/d77/worse.py). The `--harness` export takes harness timing for 349 moves (was 315).

### Blanka 3/31 and Kyosuke 3/10, 3/11 (D83, 2026-12-08)
- **Blanka 3/31** = close 6MP / 4MP: `pl07_nml_p00` 0x1D7440 plays it for MP under distance 0x30 while +0x206 & 0xC.
- **Kyosuke 3/10** is not a standing normal and not unused: `pl25_sit_k00` 0x240980 plays it for crouching HK while
  +0x206 & 4 (3HK); its step 2 is `pl25_nml_k02` 0x240870 (jump cancel on hit). `pl25_nml_k00` 0x2407D0 plays 3/11
  for every standing HK, with no distance test, so 3/11 is `stand HK`, not `far HK`.
- Labels and inputs only (`fd_labels.NML_CHAR`): 2,834 moves before and after, no number changed. In all 48 characters
  no other standing slot (0-11) is left unplayed by the `nml_p00` / `nml_k00` handlers.

### Dhalsim's normals complete (D74, 2026-12-06)
D72 (crouch, jump) and D80 (standing) had already fixed the back-held inputs. This closes the rest:
- **Slides** 2LK / 2MK / 2HK (3/33-35) are exported: the handler is `pl05_sk_tbl` 0x38C8E8, its runs in `fd_timing.MEASURED` (D66)
  (`pl05_sit_k00` vel_x 8.0 / 9.5 / 11.0, acc -1.0 a frame while frm_03 is set; `pl05_sit_k02` sets 3/36-38 once
  vel_x < 0). Startup/active/recovery 4/9/10, 7/10/14, 10/12/21 (totals 22, 30, 42), advantage -4 / -4 / knockdown on
  hit, -4 / -4 / -9 on block: equal to the harness on both sides. 2,831 -> 2,834 moves.
- **Labels**: the odd standing slots are `stand X`, not `far X` (`pl05_nml_p00` / `k00` test back, never range).
- **Gaps**: 5MK (box from 118 px out) connects at gap 120. Back+HP misses at 89 and throws at 70, and connects at
  79, so the `near` gaps are now 90, 80.

Results (`--redo --chars 5` twice, then `--rescore`): hit measured 1,979 -> 1,984, block 1,329 -> 1,334, none worse.

### Guard cancels and counters: P2 attacks (D82, 2026-12-06)
**Harness** (port/tools/fd_harness.c / .py): a move's tokens after `|` are P2's pad, and for that move the dummy is
HUMAN: `CS_Train_Work`+2 = 4 (the live training action, src/traininginit.c; Sys+0x12C[1] is only its copy and
does nothing). `*w` holds a token until P1 is hit or guards. The runner's inputs are in `FOLLOWUP`. Needs a slice built
since D82 (`make -C port fdmeasure` builds it).
- **Guard cancels** (13 moves): `cmd_gc_check` (src/cmd.c) wants forward + a fresh MP+MK (`BTN_MM` 0x220) in blockstun.
  P1 guards P2's LP and cancels 13 flips later, when P2 is neutral again: no counter hit, and P2 can guard.
- **Counters** (src/dm.c, the defender frame's `DEF_ATTR_CNTR_*`): Geese's low atemi 2/8 catches 2LK; Todoh's Mind's
  Eye Slingshot 2/28-30 catches an LP after its super freeze.
- **Shin Akuma's 22PP / 22KK is a counter too**, which explains 2/55: its stances 2/52 and 2/53 carry attributes 17
  and 18 (`DEF_ATTR_CNTR_ARMOR_HIGH` / `_LOW`), and catching an attack does `step++`, which starts the drop 2/54 and
  the landing 2/55. Unattacked, `pl_suki_move` returns to neutral. P2 can guard the drop.

Results (`--redo` of 5,10,11,14,19,22,26,27,29,35,39,40,45,47, then `--rescore`): hit measured 1,984 -> 2,002, block
1,334 -> 1,347, none worse; 360 moves take harness timing (was 349). Guard cancels made of several animations (Bison,
Sakura, Morrigan, Ryo, Vice, Benimaru, King) now have whole-move totals. Geese's and Todoh's catches cannot be
guarded (`not guarded`). `NEVER_SET` is down to Yun 2/35 on block (hit only). The fd_harness check (D12, D68) is equal.

### Every harness vs export disagreement explained (D65, 2026-12-06)
Starting point: 2,002 hit / 1,347 block sides measured, 80 hit / 11 block advantages unequal, 360 moves taking harness
timing. Each side was replayed from its boot log (try/scratch/d65: events.py, juggle.py, timing.py, causes.py).

**Fixed: the export was wrong**
- **Hop normals.** Raiden 5HK close and far (3/10, 3/11: `pl18_nml_k02` sets `air_flag` = frm_03), Yun f+MK (3/30:
  `pl2c_nml_k02`) and Rolento f+MK (3/30: `pl2f_nml_k00`) are airborne when they hit, so `dm_set_h_back` (src/dm.c)
  gives the 12-frame hitstun: adv_hit 0 → −9, 0 → −9, +1 → −4, −20 → −25. D78 had put these down to a later frame.
- **`adv_hit_last` of juggling moves.** A later hit on a launched defender sets new velocities (`pl_dm40`,
  `dm_rate_set` 0x26F610) and leaves pos_y, so the fall starts from the height reached. `fd_timing.juggle_last` carries that
  height (reactions: `dm_set_jmp_jmp__537` 0x3815B0) and adds `knockdown.last_hit`. With the contact frames from
  the logs the defender's frame count is exact for every multi-hit knockdown in the list; on first-frame contacts the
  export alone now equals 17 more sides (Ken, Sagat, Akuma, Evil Ryu and Shin Akuma uppercuts, Terry Rising Tackle M/H,
  Rugal and God Rugal 623K, Joe 623K, Athena f+MK). 71 moves carry `last_hit`; the ones not measured are UNVERIFIED (does
  every hit connect on its first frame?).
- **Knockdown with hitstop 0.** `dm_normal` enters the reaction at once when both hitstop timers are 0; `dm_down_init`,
  `dm_down0` and `dm_sleep` do not and spend one `pl_dm_init1` frame: +1 for the attacker (Todoh 2/28-30, Yamazaki 2/101).
- **`j.` specials compared without their total.** Kim 2/53 on block kept the disc total 61 and +21; now 118 and −36.

**Fixed: the harness numbers were wrong**
- **Slow motion.** `slow_time_set` (src/dm.c) runs one game frame every 3 flips for 20 frames. Haohmaru close HP (3/4)
  and 2/30 on hit counted those flips as length; without them (`framedata_measure.real_rows`) both equal the disc
  (total 69 → 57, 165 → 153), so 358 moves take harness timing.
- **Guarded twice.** Where P2 recovers between two guarded hits the runner took the first recovery. `last_advantage` uses
  the last: Guile 2HK −39 → +8 (= export), Terry 2/36-38 −58/−63/−67 → −16/−16/−14, Rugal and God Rugal 2/46 −74 → −40,
  Maki 2/49 −46 → −26, Yun 2/24 −70 → −36.

**Left unequal: 57 hit / 9 block, all by definition** (the export means "first frame of the box, grounded defender")

| cause | hit | block | sides |
|---|---|---|---|
| Jump normal hit early in the arc | 39 | – | listed below |
| Box connects after its first frame: export + frames late | 4 | 7 | Sagat 5HK (3/10) hit and block, Terry 2/18 hit and block, Orochi Iori 2/62 hit and block, Chang 5MK (3/9) hit and block; block only: Ryo 2/73, Rugal and God Rugal 2HP (3/14) |
| The same on the third hit of a juggle (2-3 frames late) | 4 | – | Akuma 2/1, Evil Ryu 2/0, Shin Akuma 2/0, 2/1 |
| Per-box value is the minimum over defenders; Kyo is +4 | 3 | – | Vega f+HK (3/30), Yun 5MK (3/9), Todoh 2/30 |
| Defender already off the ground when this animation's hits start | 4 | – | Ryo 2/17 (`pl13_sp24` adds 3 to the defender's pos_y per marked frame), Mai 2/36 (hit by the part before), Yamazaki 2/101, 2/102 (the drill hits before) |
| The animation is the tail of a move whose hit came in the part before | 3 | 2 | Dhalsim 2/46 (box 100 of 2/45) and Shin Akuma 2/55 (box 124 of 2/54) hit and block, Shin Akuma 2/57 (box 126 of 2/56) |

Jump normals: advantage = export − (airborne flips from contact to landing, without hitstop) − 1 for 35 of the 39, − 2 for
Raiden and Kyosuke, whose landing animation 0/17 lasts 3 frames, not 2 (the harness waits for its end; the export counts
`pl_mv032` input on the frame after landing). The sides (harness advantage):
Dhalsim nj.LP −32; E. Honda j.LP −24; Sagat j.LK +2; Sakura nj.HK −18; Ryo nj.HK −16, j.HK −14; Mai nj.LK +3, j.LK +2;
Geese j.LK −24; Yamazaki nj.LP −1, j.LP +2, j.LK −1, j.HK −15; Raiden nj.LK −25, j.LK −23; Vice j.LK −2; Orochi Iori
nj.LP +5; Dan nj.LK −23; Eagle nj.LK −25, nj.MK −23, j.LK −24, j.MK −22, j.HK −17; Kyosuke nj.MK −25, j.MK −25; Chang
nj.HK −17, j.HK −15; Todoh nj.LK −23, j.LK −22; Hibiki nj.LK −27, j.HK −18; Shin Akuma j.LK −21; Ocean/God Rugal nj.LP
−3, nj.LK +4, nj.MK −10, j.LP +1, j.LK +5, j.MK −9; Rolento nj.MP −19.

**Moves with harness timing: 358 moves, 648 sides.** For every side, frames in its own animation + frames in the chained
ones + 1 = the harness total, hitstop excluded. Causes (sides):
- **A** (241) the animation plays to its last record, then the handler sets the next one.
- **B** (230) the handler leaves it early (a hit, landing or a timer) for another animation.
- **L** (39) its last record loops until the handler sees the landing or timer, then another animation.
- **H** (74) one animation, with a record held or cut by the handler (a dash, an arc, a landing wait).
- **S** (43) same-frame exit: the handler steps before it tests frm_flags (D73's rule), total −1.
- **M** (21) starts inside its first record (set and stepped on the same frame): one frame shorter.

Added letters: **h** a record is also held or cut on the way, **m** it also starts inside its first record. The function is the one that
sets the next animation (A, B, L) or runs at the held or last record (H, S, M); "hit" / "block" where only that side is taken or
the two differ.

- **Ryu**: 2/25 B `pl00_sp55` 0x1c4bd0. 2/26-27 A `pl00_sp55` 0x1c4bd0. 3/31 B `pl00_nml_k02` 0x1c33f0.
- **Ken**: 2/9 B `pl01_sp21` 0x1c6b60. 2/37 A `pl01_sp94` 0x1c7c10. 2/38 A `pl01_sp95` 0x1c7c80. 2/41 Ah `pl01_spa2`
  0x1c7fa0. 2/42-43 A `pl01_spa2` 0x1c7fa0.
- **Chun-Li**: 2/30-32 B `pl02_sp55` 0x1cae50. 2/35-36 S `pl02_sp36` 0x1ca7e0.
- **Guile**: 2/11, 13, 15 L `pl03_sp02` 0x1cc530. 2/23-24 L `pl03_sp26` 0x1cc940. 2/25 L `pl03_sp24` 0x1cc870. 2/27-29
  L `pl03_sp28` 0x1cca90.
- **Zangief**: 2/11-12 H `pl04_sp31` 0x1cf1f0, `pl04_sp32` 0x1cf260.
- **E. Honda**: 2/9-10 H `pl06_sp02` 0x1d51e0, `pl06_sp03` 0x1d52b0. 2/33-35 Bh `pl06_sp45` 0x1d5e70. 2/36 H
  `pl06_sp47` 0x1d5fa0, `pl06_sp48` 0x1d6050. 2/37-38 Bh `pl06_sp48` 0x1d6050. 2/41-43 Bh `pl06_sp14` 0x1d55a0.
- **Vega (claw)**: 2/38 hit B `pl08_sp93` 0x1de120. 2/39 hit S `pl08_sp96` 0x1de280. 3/31 H `pl08_nml_k03` 0x1dae30.
- **Sagat**: 2/12-14 Ah `pl09_sp32` 0x1e0950. 2/19-21 Ah `pl09_sp54` 0x1e0cc0. 2/25-26 Ah `pl09_sp58` 0x1e0ee0. 2/27 L
  `pl09_sp58` 0x1e0ee0. 2/32-34 A `pl09_sp65` 0x1e1200.
- **M. Bison (dictator)**: 2/1-2 Ah `pl0a_sp002` 0x1e34f0. 2/11-13 Ah `pl0a_sp064` 0x1e3e20. 2/14-16 Ah `pl0a_sp065`
  0x1e3f40. 2/27-29 Ah `pl0a_sp083` 0x1e4910. 2/57 B `pl0a_sp0c2` 0x1e58c0. 2/58 S `pl0a_sp0c3` 0x1e5930. 3/17 H
  `pl0a_sit_k03` 0x1e26a0.
- **Sakura**: 2/0 L `pl0b_spd2` 0x1e8f20. 2/30-32 H `pl0b_sp23` 0x1e7b40, `pl0b_sp65` 0x1e8250. 2/33-35 S `pl0b_sp74`
  0x1e8470. 2/85-86 L `pl0b_sp22` 0x1e7a80. 2/87 B `pl0b_sp22` 0x1e7a80.
- **Cammy**: 2/20-22 H `pl0c_sp12` 0x1eb2d0. 2/109-111 H `pl0c_les` 0x1ec2f0.
- **Akuma**: 2/9 B `pl0d_sp021` 0x1efaf0. 2/63 B `pl0d_sp0e11` 0x1f1ef0.
- **Morrigan**: 2/9-11 A `pl0e_sp033` 0x1f4040. 2/44-46 A `pl0e_sp0d5` 0x1f5a80. 2/49 A `pl0e_sp0e3` 0x1f5cb0.
- **Evil Ryu**: 3/31 B `pl0f_nml_k02` 0x1f7380.
- **Kyo**: 2/7-9 Lh `pl10_sp22` 0x1fc0d0. 2/34-36 B `pl10_sp44` 0x1fc9c0. 2/52-54 B `pl10_sp65` 0x1fd110. 2/56-57 A
  `pl10_sp66` 0x1fd190. 2/65-66 B `pl10_sp82` 0x1fd860. 2/73-75 B `pl10_sp92` 0x1fdda0.
- **Iori**: 2/30-32 B `pl11_sp54` 0x200f40. 2/40-42 B `pl11_sp63` 0x201280. 2/44-46 hit B `pl11_sp64` 0x2013a0.
- **Terry**: 2/27-29 B `pl12_sp66` 0x203d50. 2/36-37 A `pl12_sp72` 0x203f80. 2/38 Ah `pl12_sp72` 0x203f80.
- **Ryo**: 2/11-13 hit B `pl13_sp21` 0x205cf0; block A `pl13_sp21` 0x205cf0. 2/20-22 A `pl13_sp31` 0x205f50. 2/23-25
  Ahm `pl13_sp32` 0x205fc0. 2/36-38 hit Ah `pl13_sp44` 0x206350. 2/54-56 hit B `pl13_sp74` 0x2069d0; block A
  `pl13_sp74` 0x2069d0. 2/57 hit B `pl13_sp76` 0x206b90. 2/62-64 hit Ahm `pl13_sp78` 0x206ca0. 2/73 hit A `pl13_sp83`
  0x2070c0. 2/75-77 B `pl13_sp91` 0x207230. 2/94 Ahm `pl13_spb2` 0x2076f0.
- **Mai**: 2/19-21 M `pl_suki_move` 0x29a010.
- **Kim**: 2/10-12 Ah `pl15_sp12` 0x20be60. 2/49 hit B `pl15_sp76` 0x20cc00. 2/50-52 hit B `pl15_sp77` 0x20ccc0. 2/53
  B `pl15_sp83` 0x20d030. 2/55-57 hit Bh `pl15_sp84` 0x20d190. 2/62-64 block S `pl15_spa3` 0x20d430.
- **Geese**: 2/8 hit S `pl16_sp15` 0x20f4f0. 2/18-20 B `pl16_sp43` 0x20fc50. 2/32-37 B `pl16_sp75` 0x2101b0. 2/38 hit
  B `pl16_sp75` 0x2101b0; block S `pl16_sp75` 0x2101b0. 2/39 hit S `pl16_sp75` 0x2101b0.
- **Yamazaki**: 2/31-33 S `pl17_sp61` 0x2127e0. 2/50 hit B `pl17_sp99` 0x213530. 2/60-61 hit Am `pl17_spa9` 0x213e00.
  2/62 hit Am `pl17_spaa` 0x214840.
- **Raiden**: 2/30-32 A `pl18_sp73` 0x2174a0. 2/46-48 Ah `spc_level0` 0x218130.
- **Rugal**: 2/30 Bh `pl19_sp62` 0x21a880. 2/31-32 Ah `pl19_sp62` 0x21a880. 2/45-47 A `pl19_sp93` 0x21b6d0.
- **Vice**: 2/21-23 B `pl1a_sp41` 0x21ddf0. 2/38 hit B `pl1a_sp81` 0x21ebc0; block A `pl1a_sp81` 0x21ebc0. 2/79 hit B
  `pl1a_spd1` 0x21fec0; block L `pl1a_spd1` 0x21fec0.
- **Benimaru**: 2/24-26 M `pl1b_sp62` 0x222270. 2/33-35 A `pl1b_sp82` 0x222920. 2/59 A `pl1b_spb2` 0x2230d0.
- **Yuri**: 2/33-35 Ah `pl1c_sp41` 0x225730. 2/74 hit Am `pl1c_sp99` 0x226700. 2/75-76 hit Ahm `pl1c_sp95` 0x226530.
  3/30 Bh `pl1c_nml_k03` 0x223fa0.
- **King**: 2/6-8 Am `pl1d_sp13` 0x2283f0. 2/15-17 hit L `pl1d_sp42` 0x228b30. 2/18-20 hit M `pl_suki_move` 0x29a010.
  2/27-29 Bh `pl1d_sp65` 0x229000. 2/36-38 A `pl1d_sp72` 0x229270. 2/42-44 hit Lh `pl1d_sp74` 0x229400. 2/45 hit Bh
  `pl1d_sp84` 0x229700; block Ah `pl1d_sp84` 0x229700. 2/53-54, 56-57 hit Am `pl1d_sp85` 0x229860. 2/61, 73-74 hit Am
  `pl1d_sp87` 0x2299f0. 2/79 A `pl1d_spb2` 0x229df0. 2/80 hit A `pl1d_spb3` 0x229ec0.
- **Nakoruru**: 2/29, 31-32 B `pl1e_sp66` 0x22c7a0. 2/52 hit B `pl1e_spb7` 0x22d520. 2/56-57 hit A `pl1e_spb9`
  0x22d610.
- **Orochi Iori**: 2/30-32 B `pl1f_sp54` 0x22fa90. 2/40-42 B `pl1f_sp63` 0x22fdd0. 2/44-46 hit B `pl1f_sp64` 0x22fef0.
- **Balrog (boxer)**: 2/11-13 H `pl20_sp01` 0x231eb0. 2/34-36 H `pl20_sp43` 0x232270. 2/40 Ah `pl20_sp83` 0x2329c0.
  2/41-42 A `pl20_sp83` 0x2329c0. 2/46-48 H `pl20_sp85` 0x232b30. 2/49 H `pl20_sp74` 0x2327c0.
- **Dan**: 2/13-15 H `pl21_sp55` 0x234de0. 2/21-23 H `pl21_sp76` 0x235230.
- **Joe**: 2/8-10 Bh `pl22_sp22` 0x2376a0. 2/19-21 A `pl22_sp72` 0x238430. 2/43 B `pl22_sp46` 0x237d40. 2/44-45 A
  `pl22_sp46` 0x237d40. 2/46 B `pl22_sp47` 0x237db0. 2/47-48 A `pl22_sp47` 0x237db0. 3/8-9 B `pl22_nml_k03` 0x236760.
  3/11 B `pl22_nml_k02` 0x236710.
- **Eagle**: 2/33 hit B `pl23_sp54` 0x23a9f0. 2/35-37 B `pl23_sp63` 0x23ac80.
- **Maki**: 2/45 B `pl24_sp75` 0x23f800. 2/48 S `pl24_sp76` 0x23f8a0. 2/49-51 Ah `pl24_sp54` 0x23e9e0.
- **Kyosuke**: 2/12-14 B `pl25_sp32` 0x241b50. 2/39 hit B `pl25_sp73` 0x242730. 2/40 hit H `pl_suki_move` 0x29a010.
- **Athena**: 2/49-51 M `pl26_sp85` 0x2465a0.
- **Chang**: 2/24-26 hit B `pl27_sp66` 0x248c70. 2/28 hit S `pl27_sp67` 0x248ea0. 2/32 hit S `pl27_sp69` 0x248f70.
  2/37 S `pl27_sp91` 0x2493a0.
- **Rock**: 2/25 B `pl29_sp33` 0x24d6e0. 2/56-57 A `pl29_sp74` 0x24e850. 2/58 hit B `pl29_sp74` 0x24e850; block A
  `pl29_sp74` 0x24e850. 2/69-75 B `pl29_sp85` 0x24ede0. 2/76 S `pl29_sp85` 0x24ede0.
- **Hibiki**: 2/57 hit B `pl2a_sp63` 0x252600.
- **Haohmaru**: 2/6-8 Ah `pl2b_sp03` 0x254610. 2/24-26 Ah `pl2b_sp46` 0x254d40.
- **Yun**: 2/3-5 H `pl2c_sp12` 0x257820. 2/6 A `pl2c_sp25` 0x257bf0. 2/18-20 S `pl2c_sp31` 0x257d70. 2/24 Ah
  `pl2c_sp54` 0x258150. 2/28 S `pl2c_sp63` 0x258330. 2/35 hit H `pl2c_sp96` 0x258920, `pl2c_sp97` 0x258950. 3/10 H
  `pl2c_nml_k05` 0x256580.
- **Shin Akuma**: 2/9 B `pl2d_sp021` 0x25ab70. 2/57 block B `pl2d_sp126` 0x25cc60. 3/2 S `pl2d_nml_p03` 0x259410.
- **Ocean/God Rugal**: 2/30 Bh `pl2e_sp62` 0x25f2b0. 2/31-32 Ah `pl2e_sp62` 0x25f2b0. 2/45-47 A `pl2e_sp93` 0x260140.
  2/65 hit B `pl2e_spd3` 0x260bd0. 2/77 hit Ahm `pl2e_sp32` 0x25ea40.
- **Rolento**: 2/28-30 B `pl2f_sp73` 0x2655f0.

**Live check** (patched PCSX2, training, turbo off, Ryu v Kyo; try/scratch/d65/live.py, live2.py). Ryu f+MK (a B move), far HP
and 623LP, hit and guarded: total and advantage equal the harness in all six. One poked input per rule, predicted =
seen: `air_flag` 1 at contact on far HP, 0 → −9; hitstop level 0 on 623LP's box, +64 → +65; Kyo raised 31 / 64 px
during the hitstop of 623LP, +68 / +71. Other characters were not run live.

Results: advantage = export on hit 1,286 → 1,309 of 1,366, block 1,336 → 1,338 of 1,347; none worse
(try/scratch/d77/worse.py); 120 exported moves change (tools/framedata_diff.py). **For D66:** 47 of the 50 exported moves
timed by a handler sim were measured and equal the harness on both sides; Guile 3/33, Akuma 2/0 and Rugal 2/14 were not measured.

### Handler sims retired (D66, 2026-12-06)
- **The last three moves are measured** (`framedata_measure.FOLLOWUP`): Guile 3/33 with `6+LK` (`pl03_nml_k00`: LK with
  `lever_act & 0xC`); Akuma 2/0 and Rugal 2/14 with a 60-frame wait before the 623 (as the first move of a boot the
  motion was missed and a normal came out). All 50 sim-timed moves now equal the harness on hit and block: startup,
  active, total and the attack box index on every frame.
- **The harness runs replace the sims.** `fd_timing.MEASURED` holds each of the 50 moves as frames:box index runs without
  hitstop, the same from the hit and block logs. `_code_driven` builds the timeline from them, so the per-box frames,
  `adv_hit_last`, the 48-defender knockdowns and `juggle_last` are computed as before, and the plain export (no
  `--harness`) keeps every move. `framedata_measure.py --timelines` checks the table against the boot logs (0 of 100
  sides differ). Removed: `syoryu_total`, `guile_hop_total`, `sakura_total`, `dan_total`, `sagat_total`, `joe_total`,
  `terry_total`, `terry_crack_total`, `rugal_total`, `god_rugal_total`, `dhalsim_slide_total`, `super_freeze_path`,
  `land_frame` (last tree 38d44277).
- **Super freeze record** (Yuri 2/50-52, Orochi Iori 2/62-64): the set and release frames are the flips `super_freeze`
  (+0x1A4) goes 1 and back to 0 in the logs, 6 / 55 and 5 / 54, on both sides of all six.
- **Kept: `kyo_path`.** `input_paths` and the `kyo-paths` command answer any pair of input frames, which no measured row
  does. The three exported paths were played on the harness (try/scratch/d66/kyo.py; on hit, hitstop out): totals
  55 / 57 / 103, 2/86 set on 27, 2/87 on 41, 2/88 on 92, all equal.
- Not handler sims, unchanged: `knockdown_exit` and `juggle_last` (48 defenders; the harness has Kyo only), the
  jump-normal entries and D65's four hop entries (`air_btn` only).
- Result: the plain export has the same moves and values as before; with `--harness` the one change is
  `adv_hit_harness` 79 on Akuma 2/0 (export 74 vs Kyo; Evil Ryu 2/0, with the same box timeline, has the same pair: D65's
  "third hit of a juggle" row). Measured 2,005 hit / 1,350 block sides, none worse; unequal advantages 58 / 9.

### Guile, Sakura, Cammy (2026-10-24, after the 0x80 self-loop hold fix)
Same source and convention (wiki startup = ours − 1). Ground normals only (jump normals have no wiki recovery/adv). 52 single-hit normals compared (Guile cr.HK and Sakura st.HP are multi-hit and skipped; Guile cr.HK active span 5(28)5 = our 38 does match).
- Startup: 51/52 match. Active: 52/52. Damage: 52/52. Recovery: 48/52. Advantage: 48/52.
- Sakura: everything matches except the 2-frame residue on both jabs (st.LP, cr.LP), same class as Terry/Sagat.
- Mismatches:

| move | ours | wiki | note |
|---|---|---|---|
| Guile far MP | 5/5/18, −3 | 4/5/18, +2 | adv +5 off |
| Guile far HP | 7/6/14, +4 | 6/6/18, +4 | recovery 4 short |
| Guile far HK | 10/6/14, +4 | 15/6/14, +4 | startup; wiki total 35 is consistent with its 15 |
| Guile cl.MP | 4/3/15, +2 | 3/3/16, +2 | recovery 1 |
| Guile cr.LP | 4/4/6, +5 | 3/4/5, +5 | recovery 1 (ours longer) |
| Sakura st.LP | 3/4/5, +6 | 2/4/5, +8 | 2-frame residue |
| Sakura cr.LP | 4/4/6, +5 | 3/4/6, +7 | 2-frame residue |
| Cammy far HP | 4/10/9, +5 | 3/10/9, +9 | adv +4 off |
| Cammy cl.LK | 4/6/6, +3 | 3/6/8, +3 | recovery 2 short |

The self-loop hold rule gives correct numbers for these characters (no systematic offset vs Ryu/Terry/Sagat). Guile far MP and Cammy far HP (traced 2026-10-24): strength is not the cause. Both keep the same str through the active frames (raw[1] = 1 and 2). Both change hitbox partway through the active frames: Guile ATK 3 (far poke, lv 8) for 2f, then ATK 4 (high anti-air box, lv 6, the wiki's "800/600"); Cammy ATK 25 for 2f, then ATK 26 (longer reach) for 8f. framedata measures from the first active frame. Connecting on the second box shortens the remaining attacker frames by 2, giving Guile −1 (wiki +2) and Cammy +7 (wiki +9). Cammy then shows only the usual 2-frame residue. Guile is still 3 off; UNVERIFIED which box the wiki measured. Possible follow-up: report advantage per hitbox. **Resolved (session 27): not in the game data.** `pl03_nml_p00` (str 1, 0x202 >= 0x2E → anim 3) → `pl_atck_move` is the plain path, with no handler code changing the timing. Both boxes carry identical stun bytes (raw[1] = 1, hitstop 0x0C, group 0x0E = 2), so the hit_back list is the same 17 frames. The wiki row (4/5/18, total 27, +2/+2, re-read 2026-10-25) has exactly our timing (5/5/18/27), and the page marks it "(Note: Add 2nd hitbox)", so it describes the first box. Under the str-1 model that matches 48 of 52 Guile/Sakura/Cammy normals, total 27 gives −3 (1st box) / −1 (2nd). No str or box choice gives +2 (str 2 stun would give +1/+3). So the wiki's +2 doesn't fit its own frame counts: the same class as Guile far HP. Model unchanged.

### Open items resolved (2026-10-24, session 26; asm traces, wiki = SuperCombo)
- **Guile far HK startup (10 vs 15): code-driven hop.** `pl03_nml_k00` (dist 0x202 >= 0x36, strength 2) sets step 3, 0x157 = 1, vel_x 6.0 / vel_y 0x20000, acc_y −0x9C00. `pl03_nml_k03` only runs `pl_rate_add` + `land_pos_ck` (pos_y + frame byte 0x0B < ground_y; no `pl_char_move`), so record 0 is held until landing on frame 9. On landing it sets frm_time = 1 and record 1 starts. Result: startup 16 (wiki 15), total 35, +4. All match the wiki. framedata `CODE_DRIVEN` (`rec0` = landing − 1). **0x21 path = 4/6+LK Bazooka Knee (session 27):** strength 0 with `lever_act` & 0xC and PLW 0x1B5 == 0 → step 5, anim 3/0x21. `pl03_nml_k05` char_moves and jumps on the first record with frm_03 != 0 (vel_x 4.0, vel_y 3.0, acc_y −0x8000, `rate_x_dir`). `pl03_nml_k06` char_moves + `pl_rate_add` until vel_y < 0 and `land_pos_ck`, then `pl_char_set(3, 0x22)` (13+1 frames, no move that frame) and step 4 = `pl_suki_move`. Sim `guile_hop_total`: 7/5/20, total 31, −5 (wiki 6/5/20, 31, block −5: exact). **Hit −12 solved:** `dm_set_h_back` (dm.c, hit path only; guard never calls it) overrides def+0x188 when the attacker is airborne (+0x157) and the attack has str < 3 and ATKBOX.kind 0: light button (attacker 0x142 == 0) → 0x20 (10-frame list), otherwise 0 (12). A counter hit then finds 0x20 outside 0..2 and leaves it alone. `pl03_nml_k05` sets 0x157 on frame 3 and the box is out on frames 7–11, so the knee hits with 10 frames of stun: 10 − 22 = −12 (wiki −12), counter −12, block −5 unchanged. framedata `CODE_DRIVEN` key `air_btn`. The same rule applies to every hit landed while 0x157 is set (jump normals, air specials); framedata only applies it where `air_btn` is given, because jump-in advantage also depends on landing, which isn't modelled. The 4 vs 6 distance difference is in vel/rate_x_dir only and doesn't change timing.
- **Guile far HP recovery (14 vs 18): not in the game.** `pl03_nml_p00` → `pl_atck_move` (step 1) is the plain path: no code extends the frame list. The wiki's 18 contradicts its own +4 (21-frame stun, the same model that matches 48/52 normals gives 0 with 18), so the wiki row is internally inconsistent. Model unchanged.
- **Shoryuken / no-total moves: code-driven air arc.** `pl00_sp00` vel (L 4/5, M 6/7, H 8/9 × 0x10000), acc −0x8000/−0x6000. `sp01` waits for a record with frm_03 == 0. `sp02` runs `pl_rate_add` until vel_x == 0. `sp03` runs `pl_rate_add_y` until `land_pos_ck`, then `pl_char_set(2, 3 + str)` + `pl_char_move` in the same frame. `pl_suki_move` (step 4) exits on frm_flags < 0. Frame-step sim (`syoryu_total`): L 5/14/29, total 47, −19 (wiki 4/14/29, 47, −19); M 5/16/38, 58, −30 (wiki 4/16/39, 59, −30); H 5/18/47, 69, −41 (wiki 4/19/47, 70, −41). Block advantage is exact for all 3. Same handler (sp0 table = 4 steps + `pl_suki_move`, landing anim 2/(3 + str)) in Ken `pl01_sp00` (vel L 4/5, M 7.5/7.5, H 11/10; H also spawns pls01), Akuma `pl0d_sp000`, Evil Ryu `pl0f_sp000`, Shin Akuma `pl2d_sp000` (Ryu's speeds), all with acc −0x8000/−0x6000; now in `CODE_DRIVEN` (session 27). Sim: Ken 3/18/24 44 −18, 3/24/32 58 −32, 3/30/39 71 −45 hit / −54 block (later box); Akuma and Evil Ryu 3/16/28 46 −20, 3/18/37 57 −31, 3/20/46 68 −42; Shin Akuma 42/53/64 −16/−27/−38. Wiki check (built-in browser, 2026-10-24): startup (+1 convention), active, recovery and total match for every version of Ken, Akuma and Shin Akuma. The wiki's block advantage matches one of our per-box values exactly, but not always the same box: Ken L −18 (only hit), M −32 (1st box; our last −28), H −41 (last box; 1st −54, str 10 boxes); Akuma −18/−29/−40 and Shin Akuma −14/−25/−36 = the 2nd box (frame 5), not the 1st (−20/…) or the last (frame 9: −14/…). So the wiki's block numbers seem to come from whichever hit actually connected when it was measured (UNVERIFIED; on block, a later box may whiff once the attacker has risen past the defender). Evil Ryu's page doesn't add up (L 2+16+26 = 44, M total 47 < recovery 37, H 48/70), so it's ignored; the code is the same as Akuma's. Sakura/Dan/others' DP-type moves still unhandled.
- **Multi-hit and per-box advantage.** Re-hit rule: `pl_ck_sub` (dm.c) skips a box while def+0x19D == ATKBOX+0x0E. `damage_set` stores 0x0E & 0x7F (so bit 0x80 = can always re-hit), and `hit_type_clr` clears it on any attacker frame without a box. framedata now emits `boxes` (each box change: first frame, ATK, new_hit, adv if that box connects first), `hits` and `adv_*_last`. Checks: Ryu cl.HP / far HK = 1 hit with a box change (wiki "1200/1000", single entries), Ryu cl.HK 2 hits, last +2 (wiki "500+900", +2), Guile cr.HK last block +8 (wiki +8), Terry cl.HP last 0 (wiki +2 = the residue below). Guile far MP 2nd box −1 (wiki +2: wiki row inconsistent, see the Guile/Sakura/Cammy section), Cammy far HP 2nd box +7 (wiki +9).
- **2-frame residue: not in the data.** (D68: wrong for Terry far MP / cl.MP / far MK and Sakura st.LP / cr.LP: those records have frame attribute bit 0x01 and play 2 hitstop frames, so they now match the wiki; Terry cl.HK, cr.MP, cr.HP, cr.MK, cr.HK also moved +2 and were not rechecked against the wiki (UNVERIFIED); Sagat LK/MK/HK keep the residue. The attribute is in `frame_attr`, not the ATKBOX bytes compared here.) Residue and clean moves differ only in damage level, with identical ATKBOX bytes (str, hitstop, 0x0E group, kind) and frame timing: Sakura st.LP vs Terry cl.LP (`02 00 05 … 0a` vs `04 00 05 … 0a`, both 2/4/x jabs with a 0x80/0x40 end), and the same holds for Sagat LK vs Sagat LP. The `pl_rensya` rapid-fire window (record byte 3 < 0, read by `pl_atck_move`) doesn't line up: Terry's jabs have it and match, Terry far MP has none and shows the residue. The game data can't produce a 2-frame difference between these pairs, so the residue is on the measurement side (wiki pages/editors). Model unchanged.

### More DP-type handlers and jump normals (2026-10-25, session 28; asm/C traces, wiki = SuperCombo read in the built-in browser)
Same conventions: our startup = wiki + 1; block advantage per box (`boxes`). Frame-step sims in tools/framedata.py; each `_Anim` sim now also reports the last frame with an attack box (`act_end`, record byte 9), because a box record held in the air lasts longer than its frame count. No existing code-driven move changed from this.

| move | handler | ours (startup/active/recovery, total, block adv) | wiki |
|---|---|---|---|
| Sakura Shououken L | pl0b_sp10..13 | 5/6/35, 45, −26 | 4/6/36, 46, −26 |
| Sakura Shououken M | | 7/16/35, 57, −36 / −33 / **−30** / −28 | 6/16/35, (57), −30 (3rd box) |
| Sakura Shououken H | | 10/22/41, 72, −48 … −36 | 9/22/41, (72), −30 (matches no box) |
| Dan Koryuken L/M/H | pl21_sp00..03 | 6/15/31 51 −22, 6/19/38 62 −33, 6/23/45 73 −44 | 5/15/31 51 −22, 5/19/38 62 −33, 5/23/45 73 −44 (exact) |
| Sagat Tiger Uppercut L/M | pl09_sp00..05 | 4/15/35 53 −35, 4/19/39 61 −43 | 3/15/35 53 −35, 3/19/39 61 −43 (exact) |
| Sagat Tiger Uppercut H | | 4/24/42 69, −51 … −32 (5 boxes) | 3/24/42 69, −35 (matches no box) |
| Joe Tiger Kick L/M/H | pl22_sp00..03 | 10/16/25 50 −17, 13/21/30 63 −27/**−25**, 16/27/34 76 −37/−35/−32 | 9/16/25 50 −17, 12/21/30 63 −25, 15/27/34 76 −25 |

- **Sakura** `pl0b_sp10`: anim 2/(0xA + str), vel_x 6.0, acc_y −0x6000. `pl0b_sp11` (asm): char_move; frm_03 (PLW 0xB0) < 0 → `pl_rate_add_x` (slide), > 0 → jump (frm_03 cleared, 0x157 = 1, vel_x 1.5, vel_y 5.0/6.0/7.5 by 0x142). `pl0b_sp12`: acc_y −0x5000 once vel_y < 0; on `land_pos_ck` `pl_char_set(2, 0xD)` without a move; `pl0b_sp13` exits on frm_flags < 0. L recovery/total are 1 short of the wiki, but the wiki's −26 matches our 45-frame total (with 46 it would be −27), so the wiki row is off by one somewhere. Hit counts: ours M 4 / H 6 boxes with a new hit id vs wiki "900+300×2" / "500+300×4" (3 / 5): UNVERIFIED (could be a box that never connects in practice).
- **Dan** `pl21_sp00`: vel 3/5, 5/7, 7/9 (×0x10000), acc −0x8000/−0x6000, anim 2/(4 + str). `sp01` jumps on frm_03 == 0, `sp02` `pl_rate_add` until vel_x reaches 0, `sp03` char_moves only while frm_03 == 0 (the frm_03 = 1 record holds in the air), no landing anim, then `pl_suki_move`. `sp00` also has `(Rnd() & 7) == 3` → 0x140 = 1, 0x189[1] = 6, timer 3 (kept for 3 frames by sp01). That is the wiki's "full invul at random" (1 in 8; the 0x189 meaning is UNVERIFIED).
- **Sagat** `pl09_sp00`: vel 4/6, 6/7.5, 8/9, anim 2/str. `sp01` waits for frm_03 != 0 (pos_x ±10), `sp02` jumps on frm_03 == 0, `sp03` `pl_rate_dir` until vel_x < 0, `sp04` lands into 2/(3 + str) with no move that frame, and `sp05` exits on frm_flags < 0 (`pl_to_sit`).
- **Joe** `pl22_sp00`: vel 4/5, 6/7, 8/9, anim 2/(5 + str). `sp02` `pl_rate_dir`, char_move only while frm_03 == 0, clears frm_03 when vel_x <= 0. `sp03` char_moves only while frm_03 == 0 and falling; on landing frm_time = 1 + char_move (the next record starts the same frame), then `pl_suki_move`. Active spans match the wiki only with `act_end` (the hold keeps the box out).
- The wiki's single block value for multi-box DPs again picks one box: Sakura M 3rd box, Joe M 2nd box. Sakura H, Sagat H and Joe H (−30/−35/−25) match none of ours and look copied from the M row or a different measurement.
- Not handled: Terry `pl12_sp20..23` (Rising Tackle: sp21/sp22 still asm), Yuri `pl1c_sp8*`, Kyo `pl10_spb*`, other handlers with the same acc pair (pl1f_sp72, pl19_sp30, pl24_sp00, supers like pl00_sp70).

**Jump normals (kind 3 no 18..29), landing model.** `pl_jatck_set` → `plNN_jatck0x` (e.g. pl0a_jatck00/01): `pl_rate_add` + char_move each frame until `land_pos_ck`, then `pl_land_set` (0x270AF0, asm). That sets state 1/0/3 step 2, `land_pos_set`, clears 0x157/0x1AF, `pl_char_set(0, 0x11)` (land anim: 2 frames + hold for every character checked), wait_timer 0x1FC = **0**, or 7 when PLW 0x159 == −1 (setter not found; UNVERIFIED). `pl_mv032` decrements wait_timer and, once it is < 0, runs throw/attack/guard/turn checks, so after a jump attack the player can act on the first frame after landing. That gives landing recovery 0, which is the wiki's recovery for jump normals. (An empty jump lands through `pl_mv033` with wait_timer 1, one frame later.) Landing time depends on when the button was pressed in the arc, so framedata reports the **deepest jump-in**: the box connects on the last airborne frame L − 1, and the attacker's suki-exit equivalent is L, so rem = −1 and adv = hitstun + 1 / blockstun + 1. The hit uses `dm_set_h_back`'s airborne rule (0x157 is set for the whole jump; called from every dm_set_sit/head/body path): LP/LK → stun level 0x20 (10 frames), MP/MK/HP/HK with str < 3 → level 0 (**12 frames, shorter than their blockstun**, e.g. Ryu j.HP hit +13 / block +22). Counter hits get 0x22. Startup and active come from the frame list (Ryu j.LP 4/22 = wiki 3/22; j.HP 6/8 = wiki 5/8; diagonal j.MP 6/11 with 2 boxes vs wiki 5/3,8 = 11 ✓). The wiki gives jump-in advantage as "Varies", so the deepest-hit advantage is **model-only, UNVERIFIED**. Export: 2,360 → 2,795 moves (+435 jump normals that had no numbers before, 129 jump normals changed, plus the 12 handler moves above, nothing else). Air specials (character handlers) don't use this model yet.

### Rising Tackle, Genocide Cutter and Crack Shoot (2026-10-25, session 31; Codex)

Frame-step traces from C/asm and dispatch tables; SuperCombo [Terry](https://wiki.supercombo.gg/w/Capcom_vs_SNK_2/Terry) and [Rugal](https://wiki.supercombo.gg/w/Capcom_vs_SNK_2/Rugal) tables read in the built-in browser on 2026-10-25. Startup convention remains ours = wiki + 1. No source functions were edited or matched.

| move | ours startup/active/recovery, total | wiki startup/active/recovery, total | block advantage (ours; wiki) |
|---|---|---|---|
| Terry Rising Tackle L | 9/18/23, 49 | 8/18/23, 49 | −17; −17 |
| Terry Rising Tackle M | 9/22/29, 59 | 8/22/29, 59 | −27 first; −27 |
| Terry Rising Tackle H | 9/26/35, 69 | 8/26/35, 69 | −37 first, **−35 second**; −35 |
| Rugal Genocide Cutter L | 7/10/31, 47 | 6/10/31, 47 | −26 first, **−22 second**; −22 |
| Rugal Genocide Cutter M | 6/9/41, 55 | 5/9/41, 55 | −35 first, **−32 second**; −32 |
| Rugal Genocide Cutter H | 5/8/51, 63 | 4/8/51, 63 | **−44 first**, −42 second; −44 |
| Terry Crack Shoot L | 10/22/20, 51 | 9/22/20, 51 | −18 first; 0 |
| Terry Crack Shoot M | 10/26/20, 55 | 9/26/20, 55 | −22 first; 0 |
| Terry Crack Shoot H | 10/30/20, 59 | 9/30/20, 59 | −26 first; 0 |

- **Rising Tackle:** `pl12_sp20` 0x203420 sets anim 2/(0xB + strength), vel L 0/5, M 0.5/7, H 1/9, acc_x 0, acc_y −0x6000. `pl12_sp21` 0x2034E0 calls char_move first, applies/clears the horizontal record offset (+0xB1), and sets 0x157 when frm_03 becomes 0. `pl12_sp22` 0x203580 char_moves, applies/clears that offset, calls pl_rate_add, and switches to 2/0xE when vel_y <= 0. `pl12_sp23` 0x203620 char_moves + rate_y, then lands into 2/0xF without moving the new anim that frame. The table at 0x38E650 is sp20/21/22/23/pl_suki_move (0x29A010). The landing-check record offsets (byte 0xB) are zero. `_Anim` sim `terry_total` returns (total, act_end) through `_sim`.
- **Executed boxes:** `_box_timeline` converts the sim's per-frame attack indices into the existing summary format. This preserves loop repetitions and early animation switches. L switches away from its attack animation before the one-pass list's end (18 active, not 20); M/H repeat boxes before reaching the apex. Existing group/re-hit logic now gives 1/6/7 hits (wiki L single hit, M 800+200×5, H 800+200×6). This is a data/model hit count, not proof that every box connects on a particular opponent.
- **Genocide Cutter:** `pl19_sp30` 0x219F30 sets anim 2/(0xE + strength), vel L 0.5/5, M 0.75/7, H 1/9, acc_x 0, acc_y −0x6000. `pl19_sp31` 0x219FF0 checks frm_03 **before** char_move; once zero it sets 0x157 and calls pl_rate_dir each frame, switching at vel_y <= 0 into 2/(0x11 + strength), vel_x 0.5. `pl19_sp32` 0x21A070 rate_dirs, lands into 2/(0x14 + strength), clears 0x157, then char_moves (including the newly set apex/landing anim on their set frame). Table 0x38F3F0 ends in pl_suki_move. `rugal_total` models this ordering; all timing and 2-hit counts match the wiki.
- **Crack Shoot:** `pl12_sp30` 0x2036B0 sets 2/(0x10 + strength), vel_x 4, vel_y 6/7/8, acc_y −0x8000. `pl12_sp31` 0x203770 char_moves then sets 0x157 on frm_03 == 0 (frame 6, before the first box on frame 10). `pl12_sp32` 0x2037C0 char_moves + pl_jump_sub (0x273DD0 = pl_rate_add + land_pos_ck); on landing clears 0x157 and sets 2/0x13 without moving the new anim. Table 0x38E670 ends in pl_suki_move. Last attack record has 0x40, so char_move holds it with frm_flags = 0xFF while the handler keeps moving through the arc. The record still supplies its attack box: pl_type_set 0x272A10 loads the frame's box index independently of playback's end flag. The executed timeline must retain this box, giving 22/26/30 active instead of 9. Landing anim has 18 ordinary frames + 2 exit frames. Timing matches the wiki; **advantage 0 is UNVERIFIED**: no box's first-frame advantage matches it, and contact later during the held box changes the remaining attacker time. Do not tune stun to this wiki row.
- **Airborne hit rule audit:** Rising Tackle's first box appears on frame 9, before takeoff frames 13/12/11; Genocide Cutter's first box also precedes takeoff (frm_03 becomes zero at frames 11/9/7; sp31 sets 0x157 on the following frame). Neither gets a move-wide air_btn override. All executed attack boxes in these two moves are ATKBOX.kind 1, outside dm_set_h_back's kind-0 rule anyway. Crack Shoot sets 0x157 before all boxes and keeps it until landing, so it receives air_btn = strength from 0x142. Its boxes are also kind 1, so this evidence-backed annotation does **not** alter hitstun/counter numerically. This is not permission to apply air_btn to every DP or to boxes that occur before takeoff.

Other requested candidates surveyed, **no new overrides**:
- Yuri `pl1c_sp80..85` 0x225D60..0x226020 is a super path: combo_calc, pl_spcom_ef, super_time_set, table-driven velocities in sp82 (0x225E10), extra animation/frm_03 transitions. A complete super-freeze and per-level timing trace is still needed; no total guessed.
- Orochi Iori `pl1f_sp70..75` 0x230400..0x230720 likewise has super-freeze and table-driven velocities in sp72 (0x2304B0), plus effect/frm_03 transitions. Deferred with Yuri.
- Kyo `pl10_spb0..5` 0x1FE220..0x1FE560 starts at 2/0xF and reaches 2/0x56 then 2/0x57 only through follow-up input/scratch-state checks in spb1/spb2 (0x1FE2A0/0x1FE380). The arc in spb3..5 alone does not establish a standalone move's total. Input-dependent timeline remains UNVERIFIED.
- Maki `pl24_sp00/01` 0x23CC50/0x23CD00 is a ground slide: strength-dependent vel_x/acc_x only; sp01 char_moves, tests frm_flags, and calls pl_rate_dir_x on frm_03. It has no vertical arc or 0x157 setter. The shared-looking acceleration constants are insufficient grounds for applying a DP sim or airborne rule.

Verification: export 2,795 → 2,801. Exactly nine intended entries differ: Terry kind 2 no 11–13 and 16–18, Rugal kind 2 no 14–16; six added, three changed, every other exported field unchanged. `framedata.py all` + `coverage.py --check` pass; all 2,674 numeric-kind text summaries agree with JSON (projectiles skipped). Private viewer remains v9 and needs a Claude republish with the new `try/framedata.json`; this Codex session did not publish it. Optional Sakura M/H hit-count investigation remains open.

### Super-freeze dispatch and Kyo follow-up gates (2026-10-25, session 34; Codex)

Fresh pre-edit export: `try/framedata_session34_baseline.json`, 2,801 moves. This session adds **no numerical overrides**. The following are static handler/animation traces, not measurements of in-game contact. Frame coordinates below count the initial `pl_char_set` as frame 1 and the next handler invocation as frame 2; they exclude hitstop, cancels, interruption and simultaneous supers.

**Yuri/Orochi Iori freeze is asymmetric dispatch, not an attacker pause added by `super_time_set`.** Yuri `pl1c_sp81` 0x225DC0 and Orochi Iori `pl1f_sp71` 0x230460 test frm_03 before moving the animation; a nonzero value sets own byte 0x1A4 = 1 (the C alias `unk_1A3[1]`) and advances to sp82/sp72. `pl_move_2` 0x267BD0 reads both players' 0x1A4 at 0x267BE8–0x267BF8: with either set, only a player whose **own** byte is nonzero reaches `timer_dec_sub` and action dispatch (0x267C6C–0x267CD4). The opponent skips those calls. `pl_char_move` 0x1A3110 itself has no 0x1A4/0x141 test. Thus the initiating super continues stepping its long presentation records while the other player is held. `special_req_ck` 0x299BB0 returns whether either byte is nonzero; `timer_dec_sub` 0x268130 skips its ordinary timer section when that is true (0x26814C–0x268158).

Both sp82 (Yuri 0x225E10) and sp72 (Orochi Iori 0x2304B0) call char_move **before** testing frm_03. On the first subsequent zero frm_03 they clear own 0x1A4, call `super_time_set` 0x298CB0 once, and start horizontal movement. `super_time_set` writes **opponent** 0x14D = 2/4/6 and **own** 0x141 = 4/10/18 for strength 0/1/2. These are different fields: `pl_move0` 0x268620 gates action dispatch on 0x14D/0x14E, decrements 0x14D and calls hs_char_move on the held path (0x26862C–0x2686AC); 0x141 is not that gate. `timer_dec_sub` decrements 0x141 at 0x26831C–0x26832C, and throw checks reject nonzero 0x141 (reads in `catch_check` at 0x2962AC, `dm_catch_check` at 0x296420, `dm_catch_check1` at 0x2964F0). Do not add 4/10/18 frozen attacker frames to a sim.

Animation/handler trace (all three strengths): Yuri kind 2/0x32..34 sets 0x1A4 on invocation-frame **6**, clears on **55**; Orochi Iori 2/0x3E..40 sets on **5**, clears on **54**. Yuri's opening record lengths are 4,4,4,42 then frm_03=0; Iori's are 3,50 then frm_03=0. Both intervals have a 49-frame difference between set and clear. This is **not** a claim of 49 opponent updates skipped: player update order on the set/release ticks must be traced before reporting that number or a post-freeze startup convention. The extra 2/4/6 opponent hitstop also needs to be represented separately from own animation time. Existing frame-summary schema has no freeze interval/post-freeze startup fields; no super totals/advantages are promoted here.

**Subsequent arc evidence:** Yuri sp82 0x225E30–0x225E84 / Iori sp72 0x2304F0–0x230544 load `(vel_x, vel_y)` from 0x38FA20 / 0x3900A0, respectively: (8,8), (12,10), (12,10) in 16.16, with acc_x −0x8000, acc_y −0x6000, on frm_03 < 0. frm_03 == 2 resets horizontal speed to 8 and clears frm_03 (Yuri 0x225E8C, Iori 0x23054C). sp83 0x225F10 / sp73 0x230600 checks vel_x < 0 before moving; otherwise vertical motion starts only when frm_03 == 0 and horizontal motion continues. Yuri sp84 0x225FC0 switches to 2/(0x35+strength) when falling, **then** moves that new animation on the same tick. Iori sp74 0x2306D0 only advances step when falling, retaining the current animation. Their landing handlers sp85 0x226020 / sp75 0x230720 set 2/(0x38+strength) / 2/(0x41+strength) with no char_move on that tick; before landing they char_move only on frm_03 == 0. Both dispatch tables (0x38FA00 / 0x390080) end in pl_suki_move 0x29A010. These ordering differences preclude blindly sharing an existing DP sim.

**Kyo's two follow-ups have different input sources.** `pl10_spb0` 0x1FE220 clears scratch bytes 0x3C0 (pending input) and 0x3C1 (extension count), then starts 2/0xF. `cmd_dokutuika_ck` 0x1FB980 accepts input only in routine 1/0/7, special id 0x200 == 0xB, pending == 0 and count == 0. It sets command-work byte 4 at PLW+0x33C, calls `cmd_63214p_check`, and on return 1 sets pending = 1 and calls `pl_sp_punch` (0x1FB9F0–0x1FBA14). This checker returns 0 even on success; its side effect is the latch, not a fresh special-state transition. `pl10_special_ck` 0x1FB270 calls it; `pl_special_ck` 0x273E00 calls the character checker before the handler is dispatched by pl_move_2. No assumption that follow-up input arrives only during the animation's gate window is justified.

`spb1` 0x1FE2A0 first exits on negative frm_flags; otherwise char_move + pl_at_mv_x, then transitions only when **post-move frm_03 == −1 and pending != 0** (0x1FE2F8–0x1FE334). It clears pending, increments count and sets 2/0x56 without moving it that tick. In uninterrupted 2/0xF playback the gate is invocation-frames **27–44**, inclusive (the two −1 records last 12+6 frames). With no pending input it continues to its ordinary animation exit; the airborne handlers are not reached.

`spb2` 0x1FE380 likewise checks end before moving. After char_move + pl_at_mv_x it latches pending when `(PLW+0x4F8 & 0x770) != 0`, pending == 0, `(PLW+0x206 & 0xF) == 4` and `(PLW+0x4F8 & 0x700) != 0` (0x1FE3C0–0x1FE400): forward alone plus a punch trigger; diagonal forward fails the equality. This is distinct from the preceding 63214+P checker. It then transitions when frm_03 != 0, count == 1 and pending != 0 (0x1FE404–0x1FE450), clears pending, increments count and sets 2/0x57 without moving it. The only nonzero frm_03 in 2/0x56 is a three-frame −1 record: local invocation-frames **15–17** relative to setting that animation at 1. The latch can be set earlier, or on the transition tick itself. Without it, spb2 exits on the animation end; it does not jump automatically.

Only after this second gate do spb3..5 (0x1FE490/0x1FE510/0x1FE560) perform the jump and landing 2/0x58; the dispatch table 0x38E380 ends in pl_suki_move. Separate no-extension / one-extension / two-extension timelines, with explicitly chosen input times, are needed before exporting branch totals. Do not treat 2/0x56 or 2/0x57 as standalone moves or the arc as the whole 2/0xF move. Full executed branch sims and the super release-tick update-order audit remain **UNVERIFIED**.

### Release-tick order and explicit Kyo paths (2026-10-25, session 40; Codex)

Fresh baseline: `try/framedata_session40_baseline.json` (2,801 moves). No super timing override is added. Viewer: the viewer artifact shows this (checked 2026-11-23, D09).

**Both-player order is conditional, including on the release tick.** `player_move` 0x266FC0 calls `pl_lever_set` for both players at 0x267030/0x267040, then `player_move_main` at 0x267048 (unless Sys+0x124 skips this section). `player_move_main` 0x2672B0 tests signed player bytes +0x15E. If either is nonzero, positive P1 selects P1 then P2 (0x2672E4/0x2672F0), otherwise P2 then P1 (0x267304/0x267310). If both are zero, `Rnd() & 1` at 0x267320–0x26732C selects the order: zero P1/P2 (0x267338/0x267344), one P2/P1 (0x267374/0x267380). The random path can call the first player again if its +0x15E becomes negative after the two calls (0x267350–0x267360 / 0x26738C–0x26739C). Thus no unconditional “P1 updates first” rule is valid. Counts below assume both +0x15E stay zero, one invocation per player per tick, no simultaneous super, contact, hitstop or other interruption.

`pl_main` 0x2676A0 calls `pl_move_00267DC0` at 0x2676D8; that reaches `pl_move_2` at 0x267ED8. The freeze bytes are loaded afresh per invocation (0x267BE8/0x267BF0), not snapshotted for both players. Own +0x1A4 == 0 while either freeze byte is set skips checker/timer/action dispatch (0x267C6C→0x267CD8); it still reaches `pl_r_check` at 0x267CDC. “Skipped” here means skipped action dispatch, not every player function.

Let S/R be the set/release ticks already traced in session 34 (Yuri 6/55, Orochi Iori 5/54). The **48 interior ticks** S+1 through R−1 skip opponent dispatch. On S, attacker-first skips the opponent, opponent-first permits its earlier dispatch. On R, opponent-first skips its earlier dispatch; attacker-first clears the byte before the opponent reaches the gate. Therefore freeze alone skips **48 + [attacker first at S] + [opponent first at R] = 48–50 dispatches** in the ordinary path. Fixed attacker-first or fixed opponent-first at both endpoints each gives 49; independently selected orders need not.

On release the super handler also writes opponent +0x14D = N (2/4/6, `super_time_set` 0x298CB0). `pl_move_tbl` 0x392160 selects `pl_move0` 0x268620 for ordinary routine 0; its 0x26862C–0x268698 gate consumes one held update even when decrementing 1→0, and calls `hs_char_move` instead of action dispatch. `timer_dec_sub` skips its ordinary timers while +0x14D/+0x14E is nonzero (0x26815C–0x26816C), and does not consume N there. With attacker-first at R, the opponent consumes its first held update **on R**, so ordinary action dispatch resumes on **R+N**. With opponent-first at R, the freeze gate skips it on R, first held update is R+1, and dispatch resumes on **R+N+1**. These are conditional static results; no random seed/order or runtime measurement is asserted. Exporting one unconditional post-freeze startup/advantage would lose this distinction; super export remains deferred.

**Kyo paths are explicitly selected, not standalone follow-up animations.** `framedata.py kyo-paths FIRST|- SECOND|-` reports JSON for the complete 2/0xF move. FIRST is the invocation-frame on which the motion checker returns success (not the beginning of the raw 63214 motion), SECOND is a forward-only + punch trigger frame (lever +0x206 low nibble 4, +0x4F8 punch trigger; the sim selects 0x100). A dash omits that input. Frame 1 sets 2/0xF. The sim assumes flat ground, no contact/hitstop, cancels or other special inputs. It reports actual extension count and latch/transition events, so ignored or late inputs cannot silently select the wrong named branch.

The first checker is invoked before handler dispatch (`pl_special_ck` 0x273E18–0x273E34; `pl_move_2` 0x267C30–0x267C5C). Its accepted result latches before spb1 tests the **post-char_move** gate, allowing a first input on frame 27 to transition that same tick. The second input is checked **inside spb2**, after char_move (0x1FE3B0–0x1FE400); it cannot latch on the tick spb1 first sets 2/0x56. Earliest second gate is global frame 41 = local frame 15 when 2/0x56 was set on 27. Latching earlier during spb2 also selects that gate. First gate remains 27–44; second local gate remains 15–17.

The arc implements spb3 0x1FE490 char_move before takeoff; spb4 0x1FE510 calls `pl_jump_sub` (0x273DD0 = position/velocity update plus pure landing predicate), tests vel_x == 0 after acceleration, then char_moves; spb5 0x1FE560 updates y then char_moves **before** `land_pos_ck` 0x299D90 tests signed record byte 0xB + integer y against ground. On landing it sets 2/0x58 without moving it. `pl_suki_move` 0x29A010 exits on negative pre-move flags. Horizontal position, facing-dependent nudges at 0x1FE344/0x1FE460 and audiovisual calls do not affect these flat-ground timing paths. Executed boxes use record byte 9; all selected boxes have strength >= 3, so the kind-0 str<3 airborne override cannot change these path summaries.

| Selected input frames FIRST / SECOND | Extensions | Startup / active span / recovery; total | Transition events |
|---|---:|---|---|
| omitted / omitted | 0 | 21 / 3 / 32; **55** | ordinary spb1 exit |
| 27 / omitted | 1 | 21 / 17 / 20; **57** | set 2/0x56 at 27 |
| 27 / 41 | 2 | 21 / 42 / 41; **103** | 2/0x56 at 27, 2/0x57 at 41, takeoff 53, landing 2/0x58 at 92 |

Active span follows the existing summary convention (first through last active, including gaps); it is not a count of only box-bearing frames. Delaying a successful gate changes the remaining timeline, so these are selected input schedules, not universal extension totals. `export --json` attaches these three schedules as `input_paths` on Kyo kind 2/no 15, retaining its existing default row and every other move's fields. No follow-up animation is promoted to a standalone move; no contact guarantee is asserted for the model's hit groups.

Verification: scratch `try/session40_verify.py` interprets the original cmd_dokutuika_ck/spb0..5/pl_suki_move MIPS instructions, including branch delay slots, with shared animation/physics and audiovisual call stubs. A 4,200-schedule sweep (FIRST omitted or 2–56, SECOND omitted or 2–75), including fourteen focused schedules, agrees on totals, counts and every executed-box summary, including first gate endpoints 27/44 vs 45, second gate endpoints 41/43 vs 44, early latches and delayed first transitions. This verifies static handler timing; it is not console/emulator contact validation. Export stays 2,801 moves: only Kyo 2/15 gains `input_paths`, all prior fields remain identical to the fresh baseline. `framedata.py all`, `coverage.py --check`, `git diff --check` and `tools/check_commit.sh` pass. No source/asm edits or viewer publication in this session.

### Super-freeze export representation and Yuri/Orochi Iori sims (2026-10-25, session 45; Claude)

Fresh baseline: `try/framedata_session45_baseline.json` (2,801 moves, identical to the session-40 export path). Viewer: the viewer artifact shows this (checked 2026-11-23, D09).

**Representation (chosen before implementing).** Startup/active/recovery/total for these supers count the **attacker's own invocation-frames** (frame 1 = sp80/sp70 `pl_char_set`). This is a real elapsed tick count: own 0x1A4 lets the attacker dispatch through the whole freeze (`pl_move_2` 0x267BE8–0x267CD4, session 34). Opponent-side timing is not folded into those numbers; it goes in a separate `freeze` object per move: `set_frame` S, `release_frame` R, `opponent_hold` N = 2/4/6 (opponent 0x14D, `super_time_set` 0x298CB0), `own_throw_protect` 4/10/18 (own 0x141; not a pause), `opponent_dispatch_skipped` {48, 50} and `opponent_resume` {attacker_first_at_release: R+N, opponent_first_at_release: R+N+1} (session 40 order analysis). All adv fields (move and per-box) are **null** for these six rows: first own box frames 59 (Yuri) / 58 (Iori) can fall at or before the opponent's resume tick (Yuri M/H, Iori M/H), and hit handling against a frozen/held opponent is not traced. No single post-freeze startup is exported.

**Handler model** (sim `super_freeze_path`, replaced by harness runs in D66). sp81/sp71 test frm_03 before char_move (sets 0x1A4 → S). sp82/sp72 char_move first; frm_03 < 0 loads (vel_x, vel_y) from 0x38FA20 / 0x3900A0 = (8,8),(12,10),(12,10) with acc (−0x8000, −0x6000) and advances; frm_03 == 2 resets vel_x 8.0 and clears frm_03; frm_03 == 0 clears 0x1A4 once (→ R, 0x225EB4 / 0x230578), then `pl_rate_dir_x` 0x299FC0 (vel_x += acc_x), clamping negative vel_x and acc_x to 0. sp83/sp73: vel_x < 0 advances (0x225F1C / 0x23060C), otherwise rate_add_y only on frm_03 == 0, then x rate; char_move on both paths. sp84 switches to 2/(0x35+str) when vel_y < 0 then moves it (0x225FD0–0x225FF8); sp74 keeps its anim. sp85/sp75 land via `land_pos_ck` 0x299D90 into 2/(0x38|0x41 + str) without char_move, otherwise char_move only on frm_03 == 0. Then `pl_suki_move` 0x29A010. Iori sp72/sp73 also call `pls1f_set(wk, 4)` on frm_01 == 2 (free_set/efct_set objects, src/pls1f.c); whether those carry attack boxes is **UNVERIFIED** and not modelled — only Iori's own boxes are summarised.

| Move | S / R | Startup / active / recovery; total | Hits | Resume (atk-first / opp-first) |
|---|---|---|---:|---|
| Yuri 2/0x32 L | 6 / 55 | 59 / 30 / 51; **139** | 4 | 57 / 58 |
| Yuri 2/0x33 M | 6 / 55 | 59 / 46 / 62; **166** | 5 | 59 / 60 |
| Yuri 2/0x34 H | 6 / 55 | 59 / 62 / 62; **182** | 6 | 61 / 62 |
| Orochi Iori 2/0x3E L | 5 / 54 | 58 / 32 / 54; **143** | 4 | 56 / 57 |
| Orochi Iori 2/0x3F M | 5 / 54 | 58 / 32 / 65; **154** | 6 | 58 / 59 |
| Orochi Iori 2/0x40 H | 5 / 54 | 58 / 53 / 65; **175** | 7 | 60 / 61 |

Same assumptions as sessions 34/40: flat ground, no contact/hitstop/interruption/simultaneous super, both +0x15E zero. Yuri rows previously came from the frame list alone (total 98/114/130, wrong: no arc/landing); Orochi Iori rows had no summary before.

Verification: scratch `try/session45_verify.py` interprets the original sp80..85 / sp70..75 instructions plus `pl_rate_add_y`, `pl_rate_dir_x` and `pl_suki_move` (delay slots, `bnel` likely-branch, `%hi/%lo` table loads from the ELF), with shared `_Anim` char_set/char_move and stubbed land_pos_ck/AV/effect calls. All six strengths agree with `super_freeze_path` on total, release tick and every executed attack-box index. Export 2,801 → 2,804: exactly the three Iori rows added and three Yuri rows changed vs the baseline; meta gains one note. This is static handler timing, not emulator/console contact validation.

### Iori pls1f objects and collision during super freeze (2026-10-25, session 49; Claude)

Fresh baseline: `try/framedata_session49_baseline.json` (2,804 moves). No numerical change; advantages for the six Yuri/Orochi Iori freeze supers stay null.

**pls1f_set objects carry no attack boxes.** `pls1f_set(wk, 4)` (called from `pl1f_sp72`/`pl1f_sp73`) runs `free_set_00284270(wk, 1, 4)` + `efct_set_00284310(wk, 2, 1)`. Both allocate with `Pull_work(0,0,0)` 0x2D8160, the effect pool (Work_free_top/ctr/end), and set only move pointer +0x10 (free_mv_tbl__61 0x393470 / free_mv_tbl__68), owner +0x18 and display bytes. Every pls1f routine calls only ef_char_set/ef_char_move/pos_set/Push_work. Shell collision walks only `Hitck_chain_top`, filled by the separate allocator `Pull_hitck` 0x2D85E0 (used by pshl*_set): `pshl_pl_check` 0x14CFC0, `pshl_pshl_check`, `em_guard_ck`/`pl_guard_ck`. `player_check` 0x146350 tests only the two player works (pl_ck_sub P1↔P2, hit_checker). So these objects cannot hit or be hit. Only Iori's own boxes matter, as session 45 modelled.

**No collision while either freeze byte is set.** `check` 0x1460A0 returns early at 0x14611C–0x146134 when P1 +0x1A4 or P2 +0x1A4 (player_work+0x774) is nonzero, skipping pshl_pshl_check, player_check and pshl_pl_check. `game_move_sub` calls player_move 0x193DF8 → oshi_move → check 0x193E18, so check sees post-update bytes: no collision on ticks S..R−1, collision resumes on R (the attacker's handler clears the byte during R). First own boxes (Yuri 59, Iori 58) come after R, so this gate does not change the modelled timelines.

**The post-release hold is ordinary hitstop.** `super_time_set` writes opponent +0x14D, which is the hitstop byte (PLW.txt; `hs_timer_set`, src/dm.c). Collision code (pl_ck_sub, pshl_pl_check, dm) has no 0x14D test. A hit landing during the 2/4/6 hold therefore connects normally, and `hs_timer_set` **overwrites** both players' 0x14D with the table hitstop (no addition). The opponent's state at contact is whatever it had when frozen, so post-hit advantage of these multi-hit supers still needs a full hit/reaction sim. **Not exported.**

### Yuri/Orochi Iori super reactions and block advantage (2026-10-25, session 50; Claude)

Fresh baseline: `try/framedata_session50_baseline.json` (2,804 moves). Result: **block advantage verified for boxes after the later resume tick; hit advantage stays null** (it is a knockdown).

**Reaction per box (no_guard_set 0x147780).** The defender's reaction setter is `dm_set_nml_jmp__536` 0x3814E0[ATKBOX+0x0D] for a grounded defender, or `dm_set_jmp_jmp__537` 0x3815B0[0x0D] when def +0x19A or +0x157 is set (0x147AA8–0x147B10). Box bytes (ATKBOX+0x08..0x13): Yuri boxes use dm_kind 0x11 with the last hit of every strength 0x12, launch 0x0A = 5, hitstop_lv 4; Orochi Iori uses 0x10/0x11/0x16/0x17 with a last hit of 0x18 (str 2), launch 0x10, hitstop_lv 2. Grounded: 0x10 hbokki (0x187 = 5), 0x11 bbokki (8), 0x12 dm_set_dkihon (18 = dm_down), 0x16/0x17 kihon (22/23 dm_psy), 0x18 dm_set_pdown (24 = dm_dpsy). Airborne: 0x10/0x11 → dm_set_down (13), 0x12 dkihon, 0x16–0x18 pdown. dkihon/pdown/down all set 0x1D2 = 1. So the last hit of all six rows is a knockdown on any defender, and earlier hits knock an airborne defender down too. On-hit advantage is wake-up timing (not traced), not hitstun: `adv_hit`, `adv_hit_last` and `adv_counter` stay null.

**Guard restarts per hit.** `damage_set` (dm.c) sets def routine 1/1/0, step 0 on every hit before the guard test (src/dm.c `def->unk_004 = 1 ... step = 0`). `pl_dm_init0` then calls `pl_dm_to_clr` (clears hb_step +0x1B3 at 0x26F8C8) and, with 0x187 = −1, `dm_grd_init`. So each guarded hit restarts the blockstun list (hit_back_kind row by 0x188 = box str), and an earlier 0x14D hold (super_time_set) is overwritten by `hs_timer_set`. `hs_timer_tbl` 0x381450 rows are (lv, lv, lv, lv): run on the original MIPS (`try/session50_verify.py`, tools/ee_interp.py) for lv 2/4 with 0x187 = 8 and −1, both players get hitstop = lv. Hitstop is symmetric, as in the normal-move timing convention (docs/mechanics.md "Timing"), so the ordinary formula applies.

**What is exported.** Per-box `adv_block` = blockstun − remaining attacker frames for boxes with frame > R+N+1 (later resume order, session 40); boxes at or before it can land while the opponent is still held in its pre-freeze state, whose guardability is unknown: null. Move `adv_block` = first box (Yuri L −57, Iori L −62; null for M/H). `adv_block_last` (every hit connects and is guarded, the export's multi-hit convention): Yuri L/M/H **−29 / −40 / −40**, Orochi Iori L/M/H **−38 / −46 / −46**. Pushback separation between hits (whether all hits connect) is not simulated, the same as for other multi-hit rows. Export 2,804 → 2,804: only these six rows change (adv_block fields), meta unchanged. `framedata.py all`, `coverage.py --check`, `git diff --check`, `tools/check_commit.sh` pass. No src/asm edits.

### Wake-up timing after the Yuri/Orochi Iori super knockdowns (2026-10-25, session 51; Claude)

Fresh baseline: `try/framedata_session51_baseline.json` (2,804 moves). Result: **`adv_hit_last` is now verified per defender** (conditional on the assumptions below). Earlier boxes keep `adv_hit` null.

**Knockdown chain (0x186 = 4; dm_down 0x26D0D0 and dm_dpsy 0x26D5A0 both set it, then dm_down_init 0x26D050 sets kind-1 anim damage_tbl 0x3CFEF0[0x187]: 18 → 34, 24 → 19).** After hitstop, pl_dm_init1 0x26DB40 → pl_move1_move dispatches by step, the same entry as hit_back:
- pl_dm40 0x26E730 (dispatch 1) calls dm_rate_set(0), then pl_dm41 in the same call.
- pl_dm41 is the fall. It runs pl_jump_sub until land_pos_ck 0x299DA0 (pos_y + record byte 0x0B < ground 0x20E) with vel_y < 0. Then it sets anim 0x14 and a 6-tick timer.
- pl_dm42 counts the timer down (quick rise `down_esc_ck` 0x271820 is checked here), then sets dm_rate_set(1) and anim 0x15.
- pl_dm43 0x26E930 is the bounce until landing. It sets 0x1B0 += 8 (ATKBOX+0x1C = 0 for all six last boxes) and anim 0x16.
- pl_dm44 counts 0x1B0 down. On the tick it ends it sets anim 0x19 and does not move.
- pl_dm45 0x26EB50 calls move1_exit_set when frm_flags (+0xB3) < 0.

dm_rate_set uses dm_bound_tbl 0x3C7E80[ATKBOX+0x0A][fall/bounce] → dm_vector_tbl 0x3C7FB0. psyco_set (dm_dpsy) only sets +0x195 = 2 (colour), which pl_dm4x never reads.

**Convention (corrected D68).** On the hit path pl_dm01 reads the list's −1 on dispatch L+1 and pl_dm02 calls move1_exit_set on L+2, so a knockdown that exits on dispatch D stands in for hitstun D − 2: adv = D − 2 − remaining (remaining = total − box frame − END_FRAMES; `fd_timing.knockdown_numbers`). The earlier D − 1 used the guard path's exit (pl_dm11 exits on L+1) and read 1 high; the native harness measures Ryu shoryuken hit on Kyo at +64/+53/+42 = D 106 − 2 − remaining (D68 below). Hitstop is symmetric on hit (session 50).

**Verified on the original MIPS.** `try/session51_wakeup.py` runs pl_dm40..45, dm_rate_set, pl_jump_sub/pl_rate_add(_x/_y), land_pos_ck/set and move1_exit_set on tools/ee_interp.py. pl_char_set/move are hooked to framedata `_Anim`; down_esc_ck returns 0; sound and effect calls are no-ops. It agrees with `framedata.knockdown_exit` for all 48 defenders × both kinds (96/96). For Ryu, dm_down exits on dispatch 92: 33 falling, 6 bounce timer, 19 bounce, 8 on the ground, 25 get-up. dm_dpsy (launch 0x10) is one dispatch later for every defender. The spread across defenders (88–101) comes from get-up anim lengths.

**Exported.** `adv_hit_last` (and the last box's `adv_hit`) = the minimum over the 48 defenders. The full range and each defender's value are in a new per-move `knockdown` record:

| Row | min | max |
|---|---|---|
| Yuri L | +37 | +49 |
| Yuri M | +26 | +38 |
| Yuri H | +26 | +38 |
| Orochi Iori L | +29 | +41 |
| Orochi Iori M | +21 | +33 |
| Orochi Iori H | +21 | +33 |

Yuri L: Hibiki is the worst case (+37) and Chang the best (+49); Ryu is +41.

**Assumptions:**
- The defender is grounded on flat ground and every hit connects.
- No quick rise. `down_esc_ck` (gated on +0x1E6 == 1, the per-player case Sys+0x182, two punches for a human, Rnd for CPU) would cut the chain at pl_dm42. down_esc_set was not traced.
- No +15 ground-time extension. pl_dm43 adds it when +0x1E7 == 1, by Sys+0x182 case.

Export 2,804 → 2,804: only these six rows change (`adv_hit_last`, the last box's `adv_hit`, plus `knockdown`); meta is unchanged. `framedata.py all`, `coverage.py --check`, `git diff --check` and `tools/check_commit.sh` pass. No src/asm edits.

### Sys+0x182 and the knockdown options (2026-10-25, session 52; Claude)

- **Sys+0x182[slot] is the training-mode recovery setting.** `TrainingWorkSet` 0x343EF0 runs only when `Sys`+0x46 == 3. It copies `CS_Train_Work`+6 (0x517B16) into slot `Sys`+0x2D (sb at 0x344008) and 0 into the other slot (0x344108). `CS_GameConfigSet` 0x1A1CB8 and `net_rule_set` 0x1A2624 set it to 0. So in versus/arcade it is always case 0. The training menu calls item 6 STANDING, with values 0 NORMAL, 1 SAFE FALL, 2 RANDOM SAFE FALL, 3 TACTICAL RECOVERY, 4 RANDOM TACTICAL RECOVERY, 5 RANDOM (`p07_str` 0x39E2F0, `p07_top`[6] = 41; session 52c). So the quick rise is **Safe Fall** and the +15 is **Tactical Recovery**.
- **down_esc_ck 0x271820** (air recovery, 0x1E6 = 1: A N K; table anon_3743 0x3CFFA0). Gates: vital >= 0, pos_y < ground + 16, 0x19A == 0, 0x213 == 0. Cases: 0 → human `cmd_PP_check`, CPU on timer 0x1C == 1 with Rnd&0x3F < level 0x1DD and Rnd&1 == 0; 1 → always; 2 → Rnd&1; 3, 4 → never; 5 → always when 0x1E7 == 0 (true for every 0x1E6 groove), else Rnd&1.
- **down_esc_set 0x271980**: routine (1, 0, 0xC), pl_to_clr, 0x140 = 1, 0x181 = 1, clears 0x195/0x184/0x14D/0x14E/0x1FA/0x18F/0x192/0x19A/0x14B, pl_dm_stop, auto_grd_time_set. The knockdown chain ends here; the defender's next state is move routine 0xC, not yet traced for duration.
- **pl_dm43 +15** (0x1E7 = 1: C P S; table anon_2800 0x3CFF40). Cases: 0 → human holding two punches on the landing tick (0x4F4 & 0x300/0x500/0x600), CPU Rnd&0x3F < 0x1DD and Rnd&1 == 0; 3 → always; 4, 5 → Rnd&1; 1, 2 → never. It adds 0x1B0 += 15 and ef_zanzo_set(4).
- **What this means for frame data (versus, case 0):** both options are the defender's choice. The +15 only makes the defender get up later, so the exported no-option minimum stays a lower bound for C/P/S defenders. Air recovery for A/N/K defenders cuts the chain at pl_dm42 and can lower the advantage, depending on routine 0xC's length.
- **Quick rise path (verified):** pl_dm42 → down_esc_set → pl_move_tbl[+5 = 0] = pl_move0 → pl_move0_tbl[+6 = 0xC] = **pl_mv0C**. pl_mv0C0 0x26BB80 lands (land_pos_ck, vel_y < 0), sets anim (0, 0x3E), 0x90 = −0x40000 and rate_x_dir. pl_mv0C1 plays the anim until frm_flags < 0, then sets 0x1C = 6. pl_mv0C2 counts 0x1C down and calls move1_exit_set. The earliest input is on the first pl_dm42 tick (a human two-punch input on any of the 6 ticks; a CPU only on the last, 0x1C == 1).
- **MIPS check:** `try/session52_quickrise.py` runs the real down_esc_ck/down_esc_set/pl_mv0C0..2/pl_dm43 with Sys+0x182 forced (1 = always quick rise, 3 = always +15). It agrees with `framedata.knockdown_exit(..., quick_rise=True)` and `knockdown_exit(ground_time + 15)` for 96/96 defender × kind pairs. Ryu dm_down: plain exit at 92, quick rise fires on dispatch 35 and exits at 62; +15 exits at 107.
- **Exported:** `adv_hit_last_safe_fall` and `adv_hit_last_tactical_recovery` (renamed in session 52d from `_quick_rise` / `_extended`) are the minimum over the 48 defenders. `knockdown.safe_fall` / `knockdown.tactical_recovery` hold the min/max, the grooves and the input. The export goes from 2,804 to 2,804 rows; only the six rows change and meta is unchanged.

| Row | no option | Safe Fall (A N K) | Tactical Recovery +15 (C P S) |
|---|---|---|---|
| Yuri L | +37 | +9 | +52 |
| Yuri M | +26 | −2 | +41 |
| Yuri H | +26 | −2 | +41 |
| Orochi Iori L | +29 | +1 | +44 |
| Orochi Iori M | +21 | −7 | +36 |
| Orochi Iori H | +21 | −7 | +36 |

Viewer: the viewer artifact shows this (checked 2026-11-23, D09) (knockdown details with Safe Fall / Tactical Recovery).


## Frame data schema v1 (D51, 2026-12-06)
`python3 tools/framedata.py export --json OUT --harness try/framedata_measured.json` writes the published file
(user 2026-12-06: the full JSON may be published). Without `--harness` the same schema comes from the disc alone.
`meta.schema.version` is semver: major = a field removed or its meaning changed, minor = fields added, patch = values
fixed. Frames are 1/59.94 s game updates (turbo off). The file is derived from the user's own disc; it is never committed.

**Provenance.** Every value is read or computed from the game's own data and code (ELF tables, character files
on the disc, the matched C in src/). Three levels of checking, per field below:
- *live*: compared with the running game in PCSX2 (D12 Ryu sample timing; D59 stun, meter, damage column).
- *harness*: every move with a decoded input played on the native source port, which runs the matched C (D63/D64;
  P2 = Kyo, training dummy): 1,750 hit and 1,197 block sides; after D73-D78, 1,678 / 1,162 equal the export in
  timing and 1,048 / 1,155 in advantage (209 / 206 of them because the export takes the harness value there).
- *derived*: from the code and tables only; UNVERIFIED where a field says so.

**Top level.** `meta`: `schema` {name `cvs2-framedata`, version, doc}, `game` {title, platform, serial}, `source`,
`notes` (definitions, one string each), `harness` {file, moves, source, sha256} and `build` {git} when built with
`--harness`. `characters[]`: `id` (0..47, the game's character number), `code`, `name`, `stun_threshold`
(pl_piyo_tbl 0x3D0480; live), `moves[]`.

**Per move** (one entry per animation; `kind` 2 special/super, 3 normal, 0/1 shared and system, `proj` projectile
animations; effect animations are not exported):

| field | meaning | checked |
|---|---|---|
| `kind`, `no` | animation list and number in the character file | derived |
| `label` | code-derived handler label (`special N name [plNN_spN0] L`); null if no code starts it (D67) | derived |
| `alias_of` | `kind/no` of the labelled animation whose records this entry shares | derived |
| `name`, `name_source` | readable name; source `game` (command list), `community` (SuperCombo names, normals), `code` | derived |
| `input`, `input_checked` | numpad input from the checker's helper; `input_checked` = the steps its table really requires (D56) | harness (every measured move started from it) |
| `startup` | first active frame, 1-based from the frame the animation is set | live (Ryu), harness |
| `startup_community` | frames before it (`startup` − 1, SuperCombo convention, D58) | as `startup` |
| `active`, `recovery`, `total` | box frames first to last; frames after them to the end; whole move incl. the exit frames | live (Ryu), harness |
| `str`, `hitstun`, `blockstun` | hit_back list strength and its lengths | derived |
| `adv_hit`, `adv_block`, `adv_counter` | frame advantage if the first active frame connects, standing (counter: +0x15F counter hit); knockdowns: the minimum over the 48 defenders | harness (vs Kyo); knockdown chains also against the original MIPS (D76/D77) |
| `hits`, `adv_hit_last`, `adv_block_last` | number of separate hits; advantage after the last one when every hit connects | derived; juggles since D65 (`knockdown.last_hit`), UNVERIFIED where not measured |
| `boxes[]` | per attack-box change: `frame`, `atk` (ATKBOX index), `str`, `new_hit`, `adv_hit`, `adv_block`, `hitstop_played` | derived |
| `hitstop_played` | attacker frames that still step during hitstop {hit, block} (hs_char_move) | harness |
| `knockdown` | reaction (dm_down, dm_down0, dm_ashi, dm_dfire, dm_dpsy, dm_guru, dm_sleep, dm_tobi), `def_0x187`, `launch`, `ground_time`, `adv_hit_last` {min, max, by_defender}, `safe_fall`, `tactical_recovery`, `assumes`, `box_frame`; `last_hit` (1.1.0): the same for the last hit of a juggle, with the `height` it starts from | original MIPS per defender (D76/D77), harness vs Kyo |
| `adv_hit_last_safe_fall`, `adv_hit_last_tactical_recovery` | the same options on the last hit of the super-freeze moves | derived (session 52 interpreter) |
| `freeze` | Yuri / Orochi Iori super-freeze record (set/release ticks, opponent hold and resume) | derived (session 45) |
| `code` | why timing is not the records alone (DP arcs, hops, slides, super freezes: `fd_timing.MEASURED`, D66; jump normals and hop normals by rule) | harness; rules derived |
| `input_paths` | Kyo 2/0xF follow-up timings by accepted input frame | derived (`kyo_path`); the three paths equal the harness (D66) |
| `timing_source` | `harness` when the timing and advantages below came from the harness (D75/D78) | harness |
| `disc` | the disc numbers those replaced (startup, startup_community, active, recovery, total, adv_hit, adv_block) | as above |
| `harness` | `sides` taken, `why` per side (`chain` / `own animation`), `hit`/`block` as measured (with `chain` and `gap`), `handlers` (functions that set each chained animation, with addresses), `steps` (step-table functions run), `source` | harness; handler names from the original asm |
| `adv_hit_harness`, `adv_block_harness` | harness advantage where the timing equals but the definition-based values do not (later hits juggling, later frame at the harness gap) | harness; causes: D65 |
| `atk_kind` | ATKBOX+0x13 of the first box (0/1/2: scaling and K-groove class) | derived |
| `damage` | `level` (atck_level_tbl row), `col16` (human damage ×100), `min`/`max` (CPU difficulty columns) | live (column 16) |
| `stun`, `stun_counter` | stun points on hit, and on a counter hit (×120%) | live (D59) |
| `guard_damage` | guard-bar loss on a standing guard, no groove modifier; null = none | live (D59) |
| `meter`, `meter_start` | gauge units {hit_first [L, M, H], hit_combo, guard}; gain on starting the special | live (D59) |
| `projectiles[]` | (1.2.0) the projectiles this animation throws: `proj` (the `proj` animation the shell starts in), `frame` (this animation's frame, 1-based like `startup`, on which the shell first exists), `chain` [[proj no, frames after the spawn], …] (every proj animation the shell plays, e.g. its die animation); a move with no attack box of its own takes the first `frame` as `startup` (`recovery` = `total` − `startup`, `active` null; `chain` timings depend on the harness gap, 200); (1.3.0) `pos` [x, y] where the shell first exists, in this animation's box coordinates (x < 0 in front, y up; add it to the thrower's position the way a box is added), `turned` true when the shell faces the other way from the thrower (its boxes and sprite then mirror the other way) | harness (D85, D86; tools/framedata_shells.json) |
| `shell_table` | (1.3.0, `proj` only) where the projectile's boxes come from: `source` `measured` (the tables the shell ran with on the harness), `type 0` (no measured throw reaches this animation: `pshl_tbl_set(wk, 0)` with +0x144 = 0, the hit file's first entry) or `none` (the hit file has no shell table: no hurt or attack boxes); `variants` = distinct attack tables the harness saw (Shinkuu Hadouken: one per super level, same geometry, other damage level; the export uses the first) | harness (D86) / ELF |
| `spawned_by[]` | (1.2.0, `proj` only) the animations that throw this projectile: `kind`, `no`, `frame` (as in `projectiles[]`), `step` (its place in the shell's chain, 0 = spawned in it), `after` (frames from the spawn); empty where no measured move throws it | harness (D85) |
| `geometry` | the animation's records as stored: `records[]` (frame, t, flags, spr, hurt boxes, atk box), `end` (hold, loop, cut), `loop_to` | derived (D60) |

**Projectiles (1.2.0, D85).** Every `proj` animation is exported, with its records and attack boxes, and every
animation that throws one, also when its own records have no attack box (Hadouken, Sonic Boom). Their numbers come
from the records (`fd_timing.record_numbers`) wherever `frame_numbers` gives none (no attack box, or records that
loop, e.g. Psycho Crusher): `startup` = the first box's frame (for a `proj` animation counted from the spawn), `active`
and `recovery` null, `total` to the hold record (null for a loop), `boxes[]` with `str`/`new_hit` and null advantage,
`str`/`hitstun`/`blockstun` of the first box; advantages stay null (they depend on when the projectile, or which pass
of a loop, connects). A thrower with no box of its own takes the spawn frame as `startup` (`projectiles[]`). The links come from the native harness
(`python3 tools/framedata_shells.py --bin BIN`, committed as tools/framedata_shells.json: animation numbers and frame
counts only), so the export from the disc alone has them.
Results (2026-12-10, all 48 characters): 2,834 -> 4,131 moves: +684 `proj` animations, +226 throwing animations
with no box of their own, +385 labelled specials whose boxed records loop or never reach a hold (Psycho Crusher, Ryu's
Tatsumaki and Shin Shouryuken parts), +2 kind 0. 260 throwing animations link to a projectile. Psycho Crusher (Bison
2/7-9) spawns no shell: its hit is Bison's own boxes (frames 12, 24); his projectile is Psycho Vanish's (2/35-37).
On 13 of 14 pilot throwers the spawn frame is the first record with byte 3 (`frm_03`) set; Guile's Sonic Hurricane
(2/22) spawns from code on frame 59. Short list-tail `proj` entries (Bison proj 1, Ryu proj 13) are exported as stored.

**Projectile boxes (1.3.0, D86).** In 1.2.0 a `proj` animation's boxes were read through the character's own tables,
so Hadouken (Ryu proj 0) showed a standing character's head, body and foot and attack box `[-33, 86, 18, 8]` while
its sprite sits at y ±25. A shell uses the record's bytes 8 and 9 as a character does (`shell_char_set` /
`shell_char_move`: `hurt_idx = hurt_sets + frame[8] * 8`), but through its own tables: `pshl_tbl_set` 0x299240
(src/pl_2960A0.c) sets +0x174 hurt sets, +0x160 `hurt_tbl[0]` and +0x170 the attack table from the hit file's shell
table (u32[7]; type = a code constant in each `pshlNN` init, entry = +0x144, e.g. `pshl00_00_int`: Hadouken and
Shakunetsu type 0/1 entry 0, Shinkuu type 2 entry strength + 2). Only `hurt_tbl[0]` is set, so `hurt` has `head`
only: the box the shell-vs-shell clash check reads (`*hurt_idx`, `pshl_pshl_check` 0x14CAD0, src/dm.c). Both are measured from the shell's
position: a shell attacking a player goes through `pshl_pl_check` 0x14CFB0 → `pl_ck_sub` and `hit_range_ck` 0x14D510 (box centre + `pos_x`/`pos_y`,
x mirrored by `dir`), and the sprite is drawn at the same position (`draw_work_stack`: players `cptrans_player`
0x13DD50 at `pos_x + shake_x, pos_y`; shells, chain id ≠ 0xFF, `cptrans_bdogef` 0x13DE80 at `pos_x, pos_y`; both flip
with `dir` and scale by 2 × `scale`). So no offset is needed between a proj animation's boxes and its sprite: as for a
character, box units are sprite pixels with y flipped (sprite frame (0,0) = the position; Ryu standing LP sprite 311
spans y −99..2 against a head hurtbox to 96; Hadouken sprite 0 spans x −8..68, y ±25 against hurtbox `[14, 0, 24, 16]`
and attack box `[27, -5, 32, 5]`). The offset a consumer needs is between thrower and shell: `projectiles[].pos`
(Hadouken `[-87, 64]` = `pshl00_00_int`: 87 ahead, 64 up; Sonic Boom `[-64, 60]`). The harness logs each shell's
tables, `dir` and position (fd_harness.c "sh"; `framedata_shells.py --throwers` replays only the throwing inputs).
Results (2026-12-10, `--throwers` over all 48 characters): of 811 `proj` animations 290 use measured tables (every
one a measured move throws), 401 type 0 and 120 none (Blanka, Vega, Cammy, Vice); 500 have attack boxes; 55 saw more
than one attack table (super levels, hits left: same geometry, other damage level). The 260 throwing animations and
their spawn frames are unchanged from D85 apart from character 30 2/41 (67 -> 68, one frame, run to run); chain
`after` values moved in 20 (when the shell connects). Spawn positions: every link has one; 10 shells face away from
their thrower (`turned`, characters 28, 30, 38). Proj hurt indices past the end of the hit file give no box.

**Not covered (v1).** Moves the harness could not start keep the disc numbers (no decoded input, CPU-only; D72;
Shin Akuma and God Rugal are measured since D79). Moves that outlast the harness's 200-frame record have no measured total (D72).
Advantages from the harness are against Kyo only, at the harness gap. Jump normals give the deepest hit (definition).

## Command inputs (D56, 2026-12-02)
`framedata.py` exports `input` and `input_checked` per move and prints `input …` on the dump's header lines. Source: the asm split of the ELF (not src/), so source refactors do not change it.

- **Checkers.** A character's input checkers are the functions in its TU that store a special id (`sh $r, 0x200(wk)`) and call a `*_check` helper: `cmd_*_ck` for most, `com_*` for others (pl02 Chun-Li, pl04 Zangief, …). 359 of 363 `cmd_*_ck` decode. Not decoded: pl18 `cmd_sdrop_k_ck` (Raiden, `schg_*` held-button checks, `shotchg_check` not read) and three checkers that call no input helper (pl0c `cmd_cns2_ck`, pl0e `cmd_shell_ck`, `cmd_thoron_ck`).
- **Helpers** (TU cmd) are two-instruction stubs `j <checker>` with the table in `$a2` (`%gp_rel(tbl)` or `%hi/%lo`). Checkers: `command_check` (cmd_*), `charge_check` (chg_*: word 0 = 0x3C = 60 charge frames in every table, then steps), `command_st_check` (cmd_*s: button word 0, `cmd_st_ck_shot` tests the Start bit), `round_check` (round1/2 = 360/720; word 1 = button; rest of the layout UNVERIFIED), `rapid_check` (word 0 = button, pressed repeatedly), `button1_check` (`btn_aa6cd_tbl` 0x394010 = LP, LP, 6, LK, HP: Shun Goku Satsu). Step layout as in docs/mechanics.md "Input words"; neutral steps (22 tables `0000 1002 0000 3002`) are not written.
- **Two notations.** The ELF keeps Capcom's symbol names, so `input` follows the helper's name (`cmd_236236p_check` → `236236P`, `chg_46p_check` → `[4]6P`) and `input_checked` the steps its table requires. Of 53 named cmd/chg helpers, 38 agree exactly, 9 tables stop one step short (`236236` → `23623`, `214214` → `21421`, `2363214` → `236321`, `2141236` → `214123`, `41236p` → `4123` while `41236k` is full), 2 check a subsequence (`21416` → `2416`), and 4 disagree: `cmd_632163214p/k_tbl` read `632143214` (5th step back, not forward), and `cmd_6321463214p/k_check` jump to those helpers. When a table is not a subsequence of its helper's name, `input` falls back to the table (Akuma's Messatsu Gohadouken calls `cmd_632163214p_check` directly: `632143214P`; SuperCombo writes `6321463214P`, which the table fits). Steps with the 0x1000 any-of flag are written as their cardinal direction (`chg_1318k`: `3001` any up = 7/8/9, written `8`).
- **Button groups.** `cmd_PP_check` and `cmd_PPP_check` both accept any two punches (`0x300`/`0x500`/`0x600` on PLW+0x4FE); they differ only in their work buffer (+0x280 / +0x290). Same for `cmd_KK_check`/`cmd_KKK_check` with kicks. So inputs say `PP`/`KK`. A motion helper followed by a group check needs both (`cmd_ashura_f_ck`: `623` + `PP` = `623PP`). Several motion helpers in one checker are alternatives (` / `). Guard cancel (`cmd_gc_check`) is exported as `6PK`, Start taunts as `Start`.
- **Special ids to animations** follow the labels: one handler serving several ids gets every id's input (Balrog `pl20_sp00`: `[4]6P / [4]6K / [4]3P / [4]3K`). Handlers named with two-digit special ids (`pl0d_sp000` = special 0x00 step 0) now resolve to their ids, which also fixed 378 labels (checker names with an address suffix had kept `_ck_001EF` in them).
- **Normals:** `5X` close/far, `2X` crouch, `nj.X` neutral jump, `j.X` diagonal jump; command normals from their direction and strength (`6MK`, `3HP`, `j.2HP`).
- **Coverage** (export, 2,804 moves): all 1,427 normals, 50 of 124 command normals, 636 of 904 kind-2 moves. The kind-2 rest: 192 unlabelled, 58 special ids set without a decoded checker (follow-ups, ids set indirectly), 18 throws.
- **Community check (2026-12-02, SuperCombo read in Chrome).** Chun-Li, Guile, Zangief, Akuma, Iori and Geese: every decoded special and super input agrees with the wiki's list, apart from notation: wiki `3P`/`3K` (three buttons) for Zangief's lariats where the game accepts two (`PP`/`KK`, above); Guile's Somersault Justice wiki `[1]319K`, ours `[1]318K` (any-up step); Akuma's Messatsu Gohadouken wiki `6321463214P` vs table `632143214P`; Iori's supers wiki `23663214P`/`21441236P` vs `2363214P`/`2141236P` (Capcom's names). Wiki moves we do not have: Geese's counters (`63214P`, `atemi_set` has no special id), Akuma's roll and Hyakki follow-ups, Zangief's Flying Power Bomb not listed separately.

## Move names (D57, 2026-12-02)
`framedata.py` exports `name` and `name_source` per move and prints `name …` on the dump's header lines.

- **Specials and supers: the game's own command list** (training pause menu, COMMAND LIST). `cmdlist_tbl` → `cmdlist00..2f` (original symbols), 20-byte entries `{name *, input *, 0, 0, kind}`, kind 0xFF = special, any other value = super (meaning of the value not decoded); a NULL name ends a list. 438 entries over 48 characters. Strings mix ASCII runs between 0xFF bytes, glyph bytes (0x93 236, 0x96 41236, 0x98 623, 0x97 360, 0xB3 214, 0xB6 63214, 0xB8 421, 0xB4 64, arrows 0x90 2 / 0x91 6 / 0x92 3 / 0xB1 4 / 0xB2 1 / 0xD0 8 / 0xD2 9, 0x99 P, 0x9A K) and Shift-JIS letters (82 6B L, 82 6C M, 82 67 H; 81 A8 an arrow between follow-up names). The names are read from the ELF at export time and are never stored in the repo (disc-derived).
- **Matching** (`cmdlist_names`): an entry names the special ids whose decoded input equals the entry's, same kind (super = the checker calls `pl_super_set`), helper-name notation first (236236P is checked as 23623P, which is also a real 23623P super: Akuma); failing that, the one unnamed id whose motion is a subsequence of the entry's or the other way round (game text `23663214P` vs Capcom's `2363214`). 392 of 438 entries name an id; not used: 27 follow-ups ("After …", "During …"), Geese's three body-blow counters and the two rolls (no decoded special id), held-button moves (Raiden, Balrog), Shin Akuma's `22+PPP(KKK)`, a few specials whose checker does not decode (Joe Slash Kick, Haohmaru Fake Cyclone Slash, Yun Kobokushi, Eagle and Morrigan supers, Blanka Surprise Back, Maki Hassoukyaku).
- **One input, several entries** (ground and air versions, Zangief's two 360K throws, Geese's Wind Slice by strength): every matching id gets every name, joined with ` / `, as inputs are.
- **Command normals: community names**, `tools/framedata_names.json` (tracked; SuperCombo "Command Normals" sections, read 2026-12-02), keyed by character code and input. `name_source` says which.
- **Coverage** (export, 2,804 moves): kind 2 609 of 904 named (game), command normals 38 of 124 (community). Unlabelled moves unchanged at 437 (192 of them kind 2, recorded above as probably unused data). The rest is ticket D61.

## More move names (D61, 2026-12-02)
After D61 the export names **675 of 904** kind-2 moves (was 609; 649 from the game's command list, 26 from code) and still **38 of 124** command normals. New field `alias_of`. Timings and every other field unchanged (`framedata_diff` over the 2,804 moves).

- **Resolver fix** (`charset_calls._dead_before`): code after an unconditional branch's delay slot with no label of its own is dead and no longer counts as a path into the next label (Ken `pl01_spb0` 0x1C80A0: `b; delay; addiu $a2, 0x2F; .L: jal pl_char_set` left the kind unknown). Six kind-2 animations gain labels (Ken 2/47, 2/50, 2/53; M. Bison 2/19; Kyo 2/59, 2/60), coverage kind 2 2,620 → 2,623.
- **`alias_of`**: an unlabelled animation number whose list entry points at a labelled animation's frame data is the same move under a number no code sets (Ken 2/48, 2/49 = 2/47). 10 kind-2 and 3 kind-3 animations.
- **Strength splits.** A command-list entry's button part gives its strengths (`236+LP(MP)` → L, M; `214+HK` → H). An animation started at a known strength gets only the names whose entry allows it: Kyo 2/13..15 Wicked Chew (L, M) vs Poison Gnawfest (H), Yamazaki's three Serpent Slashes, Rock's Cyclone Sock / Double Gust Punch and three Rage Runs, Ken's three 41236K kicks. Strength comes from the label (`str+N`), or for a constant chosen by a compare chain on +0x142 with the number in the branch delay slot, from `strength_chain` (Ken `pl01_spb0`: L 0x2F, M 0x32, H 0x35).
- **Air splits.** A checker that loads +0x157 and `beqz`es to its fail path only fires airborne (Sakura `com_jsenpu_ck` 0x1E7330, Rugal `cmd_jdsmash_ck`). When several ids share an entry's input, an "In air"/"(Air)" entry names the air ids and the others the ground ones: Rugal 2/30..32 Dark Smash, Sakura 2/85..87 and Mai 2/4..6 their ground move only.
- **Traced entries** (`tools/framedata_names.json` `"cmdlist"`, 39 entries over 18 characters): which special ids (`ids`) or animations (`moves`) a command-list entry (its index in `cmdlistNN`) belongs to, each with the function and address that shows it. No names are stored; `test_framedata` checks that. Kinds: follow-ups set by the parent's handler (Ken 2/56 `pl01_spb1`; Akuma's five Hyakki branches, `pl0d_sp0e_p_check`/`k_check`/`sp0e3`; Kyo's four Wicked Chew extensions, `cmd_aratuika_ck` + `pl10_sp31..33`, and the two Poison Gnawfest extensions, session 34 above; Vega 2/32..34 `pl0a_sp085`; Cammy's two grabs and landing `sp5_catch_pos_ck`/`pl0c_sp33`; Raiden ids 8/9 `cmd_combi_ck1/2` → `pl18_sp73`; Vice ids 11/12; Yuri id 5; Sakura id 11; Nakoruru's hawk actions `pl1e_sp63` and hawk-state specials `com_eye`/`com_kamui`; Balrog's four dashes by id in `pl20_sp00`; Rock 2/41..43 `pl29_crack_set`), held-button moves (Raiden `cmd_sdrop_k_ck`, Balrog `cmd_trnp_*`), checkers whose table differs from the list's notation (Joe `cmd_slash_ck` 16K, Eagle and Morrigan 23623P for 236236+P, Yun 214PP for 214+P), Athena's super follow-up, and two ids the automatic match named wrongly (`replace`: Blanka id 9 is the back-held KKK of `cmd_spr_fb_ck`, Nakoruru id 8 the hawk-state 236P).
- **Code names** (`name_source` `code`): guard-cancel ids (checker calls `cmd_gc_check`, input `6PK`) "Counter Attack", the game's own term (groove-edit text `COUNTER ATTACK`); Start-button ids "Taunt" (the command list's word); kind-2 animations started by a throw handler (`plNN_nage*`, shared `nage_*`, `*catch*`) "Throw".
- **Not named, with the reason:**
  - 177 kind-2 animations with no label (151 after D62, next section): no resolved `pl_char_set`/table call sets them and they share no labelled animation's frames. Probably unused data; 37 kind-2 `pl_char_set` call sites still compute the number per instance (counters, strength copied from scratch bytes; some are the data tables `table_calls` covers) (counters, strength copied from scratch bytes, e.g. Sakura `pl0b_sp01`, King `pl1d_sp20`, Rolento `pl2f_*`), which may reach some of them.
  - 40 kind-2 animations of special ids that a handler starts but no input checker or constant store sets: Dhalsim 6, Vega (claw) 10, M. Bison 10, Sakura 9, Evil Ryu 5, Kim 0 (set only by `pl15_to_ura`), Yamazaki 8, Rugal 5 and 8, King 2, God Rugal 5, Shin Akuma 14 step 3. They may be CPU-only (`emNN_special_ck` sets some ids, e.g. Evil Ryu 15, Vega 7) or reached by a computed id. D67 (below): only Raiden 8 is CPU-set; 28 remain from ids nothing sets.
  - Geese 2/8 (`pl16_atemi_set`, one animation shared by the three counter entries) and Rolento 2/57 (`pl2f_jatck_set`, a jump attack).
  - Hibiki's three Going My Way routes stay joined on 2/39..56: the route is read from a data table (`pl2a_sp74`), not the input checker.
  - Seven command-list entries with no traced animation: Yamazaki's charge feint, Benimaru's kick after Iaido Kick, Nakoruru's HK release (2/24 is shared with the grab's time-out), Maki's wall move (no special id found), Rock's held-PPP throw follow-up, Hibiki's two 6K/4K follow-ups.
  - Command normals (86): 47 kind-3 >= 30 animations no code sets; 16 later steps of a normal's own handler (`plNN_nml_p02`-style; target-combo steps, left out as in D57); 7 air commands whose button the shared `plNN_jatck_set` does not decode; 12 with an input but no community name, most of them the claw/sword alternates of plain normals (Vega 2 × 5LP, Haohmaru 5LP/5HP, Blanka 5MP) or moves SuperCombo does not list (Ken 6MK/6HK, Sakura 6MK, Dhalsim 1LP/1MP/1HP).

## Computed call sites (D62, 2026-12-02)
The 37 kind-2 `pl_char_set` call sites in the plNN TUs that D61 left unresolved are all accounted for: 15 by the resolver (`tools/charset_calls.py`), 15 by table reads (`table_calls`), 7 traced by hand (`tools/framedata_names.json` `"char_set"`, each with addresses). Before → after over the exported moves: kind-2 labelled 717 → 743, named 675 → 715, unlabelled (no label, no `alias_of`) 177 → 151; animations labelled from a special id no checker sets (labels `special N [fn]` with no checker name) 49 → 36. Coverage (`tools/coverage.py`) kind 2 2,637 → 2,695 of 3,207, effects 794 → 810. Timings and every other field unchanged (`framedata_diff`: 50 moves differ, only in `label`, `name`, `name_source`, `input`, `input_checked`, `meter_start`).

- **Resolver** (`resolve_at`, all sites in all TUs; unresolved `no` over every pl_char_set/pl_atck_nml site 81 → 66):
  - copy of a register redefined earlier in the block (`movn $s0` in a `jal` delay slot, then `a2 = s0`): Terry `pl12_sp80` 2/2..3, King `pl1d_sp20` 2/15..16;
  - `$sN` set once in the entry block and used after labels: union of its definitions, only when none follows the use (Morrigan `pl0e_sp020` str+6);
  - `a2 = v0 + K` with v0 from the predecessor blocks: Geese `pl16_sp10` str+3, Vice `pl1a_sp51` str+0x1E, Hibiki `pl2a_sp00` str+0xA (Distance Slash 2/10..12);
  - paths that meet again were taken for a loop (shared `seen`): Rolento `pl2f_sp82`/`spc2` 2/3..4, `pl2f_spb1` 2/10..11;
  - per-character scratch (+0x3C0..0x3D7, R99): a load is the union of the TU's stores (`field_values`, which now also resolves a store in a branch delay slot): Morrigan +0x3CC {0x1D, 0x22} → `pl0e_sp062`/`sp063` 2/30..33, 2/35..38 (Darkness Illusion; the two sites that resolved before gave only 0x1D), Kim +0x3C0 {8, 9, 0x1D} (`pl15_sp01_em`, `pl15_to_ura`);
  - `andi r, r, 0xFF` and `dsll32/dsra32 24` (byte casts), and an argument register undefined at the function's entry = the callers' values (`arg_values`): Rolento `pl2f_sp3_exit(wk, n)` 2/0x16..0x18, King `pl1d_sp85` str+0x48;
  - side effect: effect numbers stored through callers now resolve (Yamazaki `pls17_int` effects 17, 18, 19, 28, 48, 50..52 = `pls17_set`'s 0x11/0x12/0x13/0x1C/0x30/str+0x32; Sakura and Joe projectiles name their special).
- **Table reads** (`table_calls`): the table is now the one the load's address is built from (`_load_table`: `%gp_rel(T)` or `%lo(T)` plus an index), not every `%lo` table of the function: Geese `pl16_sp75` `dead_chr_t` 0x3F0A00 → 2/32..39 (Deadly Rave; before, the bit-flag gate `dead_sw_t` was read and dropped), Rock `pl29_sp85` `rave_char_tbl` 0x3F0DF0 → 2/69..76 (Neo Deadly Rave), Hibiki `pl2a_sp74` one route table per site. Already covered before: Yamazaki `pl17_spa_L*` `dancing_tbl` (8 sites), King `pl1d_sp85` `dancing_tbl_003CF870` (2).
- **By hand** (`"char_set"`): Sakura `pl0b_sp01` 2/0x10..0x11 (+0x3C2 counter through a pointer, 1..2) and `pl0b_spe8` 2/0x2C..0x2D (0x2E − timer2, timer2 2 or 1 there); Rugal `pl19_sp12` and God Rugal `pl2e_sp12` 2/5..6 (+0x3C1 counter clamped to 2); Shin Akuma `pl2d_sp0b5` 2/0x32..0x33 (+0x1B6 opp_dir + 0x32); Rolento `pl2f_sp7_atck_set` 2/0x1C..0x1E and `pl2f_sp53_e1` 2/0x22..0x24 (+0x22 = the button's 0..2 from `pl2f_atck_sub_ck`; a CPU's value is +0x3D6, UNVERIFIED). An entry's `unreachable` drops a value the resolver over-approximates: King `pl1d_sp85` sets str+0x48 only when strength != 0, so not 2/0x48.
- **Labels when two handlers set one animation**: the first handler still wins, except that a special id an input checker sets wins over one no checker sets (`char_labels`). 14 animations move from a checker-less id to the playable move: King 2/15..20 Trap Shot (special 2 `pl1d_sp20..22` shares them), Rugal and God Rugal 2/45..47 and Rugal 2/53 Total Annihilation (specials 5/8), Yamazaki 2/48..49 Guillotine (special 8), Geese 2/8 Lower Body Blow (special 1 `pl16_sp13` str+6 H; was `pl16_atemi_set`).
- **Coverage tool**: `coverage.py` skipped `alias of` lines (D61), so totals fell (kind 0 3,983 → 3,481) and `--check` failed on a fresh dump; alias lines now count in the totals as unlabelled, and the baseline is updated.

## CPU special ids and the unlabelled rest (D67, 2026-12-02)
Before → after over the exported moves: animations labelled from a special id nothing sets (labels `special N [fn]` with no checker name and no `CPU`) 36 → 28; unlabelled kind-2 animations (no label, no `alias_of`) 151 → 151, each with a reason below. Timings and every other field unchanged (`framedata_diff`: 8 moves differ, only in `label`); coverage unchanged (kind 2 2,695 of 3,207).

- **CPU ids** (`fd_labels.cpu_specials`): the CPU sets +0x200 through `em_atck_read` 0x18B5E0 (attack word bits 0x1800 = special, id (w >> 4) & 0x3F, strength w >> 13; docs/mechanics.md), called by the special/super ops `em_read4`/`em_read50` and by `em_jatck_ck` for jump attacks. The words come from every CPU script `tools/em_dump.py` decodes (em file sections and lib scripts). `emNN_special_ck` then validates the id and six of them store another (`_sp_rewrites`: case read from the jump table or compare chain): Vega 13 → 7 (`em08_special_ck` 0x1DBA64), Sakura 0 → 10 (`em0b` 0x1E6C30, no projectile out), Morrigan 7 → 12 (`em0e` 0x1F36E0, after `em_super_ck`), Evil Ryu 3 → 15 (`em0f` 0x1F83A4, Rnd & 1), Kyo 7 → 3 (`em10` 0x1FB430), Benimaru 4 → 3 (`em1b` 0x221748). Over the 48 characters the CPU sets **415 ids**; **8 no input checker sets**: Vega 3, Sakura 0, Kim 0 and 9, Geese 5, Raiden 8 and 9, God Rugal 15. Per character (ids, CPU-only in brackets): Ryu 7, Ken 8, Chun-Li 6, Guile 5, Zangief 7, Dhalsim 7, E. Honda 5, Blanka 10, Vega 9 (3), Sagat 9, M. Bison 9, Sakura 9 (0), Cammy 7, Akuma 14, Morrigan 9, Evil Ryu 10, Kyo 9, Iori 8, Terry 6, Ryo 8, Mai 6, Kim 11 (0, 9), Geese 8 (5), Yamazaki 10, Raiden 11 (8, 9), Rugal 8, Vice 7, Benimaru 9, Yuri 9, King 9, Nakoruru 7, Orochi Iori 7, Balrog 7, Dan 12, Joe 8, Eagle 8, Maki 9, Kyosuke 10, Athena 9, Chang 9, Todoh 7, Rock 10, Hibiki 9, Haohmaru 7, Yun 10, Shin Akuma 14, God Rugal 14 (15), Rolento 8. CPU strengths are 0..2 for every character, so no new animation number comes from them.
- **CPU handlers**: `em_mv8_jmp` runs `emNN_special`, which jumps to `plNN_special` except for three characters with a table of their own: Kim `pl15_sp_tbl__381` (id 0 = `pl15_sp0_em`), Yamazaki `em17_sp_tbl` (ids 0..9, same handlers as the human table), Raiden `pl18_emsp_tbl` (ids 4, 8, 9, 11, 13, 15, 16 = `pl18_sp4_em`/`sp8_em`/`sp9_em`). For those ids a function counts as CPU-reached only if it is the handler or in its step table (`_fn_table`, which stops where the next symbol starts): Raiden `pl18_sp8_em` steps through `pl18_sp70..72`, `pl18_sp73_em` (0x2176D0 steps +0x7 on to index 4) and `pl18_sp80..82`; Kim's `pl15_sp0_em` runs `pl15_sp00_em..03_em` and `pl15_sp02`, not `pl15_sp01`.
- **Labels**: a CPU-set id without a checker shows as `special N CPU [fn]`. When two handlers set one animation, an input checker's id still wins, then a CPU id, then the first handler (`rank` in `char_labels`). Changed: Raiden 2/34..36 `special 8 CPU [pl18_sp80]` (L/M/H), Kim 2/2..6 `special 0 CPU [pl15_sp03_em]` (the CPU's step sets the same five; the human `pl15_sp01` path is still set only by `pl15_to_ura`). No names: the CPU has no input to match a command-list entry.
- **Still labelled from an id nothing sets (28)**: Dhalsim 2/26..28 (special 6), Vega 2/40..43 (10), M. Bison 2/41..46 (10), Sakura 2/66..68 (11) and 2/74..75 (9), Evil Ryu 2/25..27 (5), Yamazaki 2/40..42 (8), Vice 2/64..66 (11), Yuri 2/42 (5). Neither an input checker, a constant store nor a CPU script sets these ids, and `emNN_special_ck` rewrites none to them; a handler still exists in `plNN_sp_tbl`, so they are unused specials as far as the code shows.
- **Unlabelled (151): no code starts them.** Every kind-2 `pl_char_set` site in the game now resolves (the 22 with a computed number are the D62 table reads and hand traces; outside the plNN TUs only `nage_*` with constants), `catch_char_set` (net_1A1A30) writes +0x210 = 1 and starts kind-1 animations only, and no other routine writes PLW+0xB8. `python3 tools/framedata.py unlabelled` prints one reason per animation from the data: 80 after the character's last labelled number, 47 between two labelled numbers, 3 before the first, 17 the list's last entry with 2 records (a stub at the end of the list), 4 the same records as a labelled animation under another entry (E. Honda 2/55 = 2/10, Yamazaki 2/122..124 = 2/40). Per character: Chun-Li 37 (after 2/36), 38 (last entry, 2 records); Guile 33..36 (between 2/29 and 2/37); Zangief 48, 52, 56, 61..63 (after 2/12), 64 (last entry, 2 records); Dhalsim 23 (before 2/26); E. Honda 12..13, 31 (between 2/10 and 2/33), 48..54, 56 (after 2/47), 55 (same records as 2/10); Blanka 82, 89 (after 2/68), 91 (last entry, 2 records); Vega (claw) 8..10, 29..31 (between 2/3 and 2/38), 55..57 (after 2/43), 62 (last entry, 2 records); Sagat 43, 45..46 (between 2/34 and 2/47), 48, 50, 54..56 (after 2/47); M. Bison (dictator) 65..67 (after 2/64); Sakura 21..23, 26..27 (between 2/12 and 2/30), 57..59 (between 2/35 and 2/66), 88 (last entry, 2 records); Cammy 1 (before 2/20), 63, 67, 71, 95, 97 (between 2/22 and 2/109), 112 (last entry, 2 records); Akuma 68 (after 2/65); Evil Ryu 48, 50 (after 2/27); Kyo 90 (last entry, 2 records); Ryo 93 (between 2/89 and 2/94), 99 (last entry, 2 records); Mai 56 (after 2/36); Kim 84 (after 2/83), 85 (last entry, 2 records); Geese 40, 43 (after 2/39), 51 (last entry, 2 records); Yamazaki 16..18 (between 2/3 and 2/19), 54 (between 2/53 and 2/60), 107 (between 2/103 and 2/108), 120..121, 125..127 (after 2/111), 122..124 (same records as 2/40), 128 (last entry, 2 records); Raiden 17 (between 2/16 and 2/18), 21 (between 2/20 and 2/30), 54 (after 2/48), 72 (last entry, 2 records); Rugal 76 (last entry, 2 records); Benimaru 81..82 (after 2/65), 84 (last entry, 2 records); Yuri 92, 98, 101, 106..108 (after 2/77); King 55 (between 2/54 and 2/56), 86..89, 95 (after 2/80); Nakoruru 61 (after 2/57); Orochi Iori 68 (after 2/64), 69 (last entry, 2 records); Balrog (boxer) 4 (before 2/6), 26..33 (between 2/25 and 2/34), 61..75 (after 2/49), 76 (last entry, 2 records); Dan 50, 52 (after 2/23); Joe 51 (after 2/48); Maki 13 (between 2/7 and 2/45), 67 (after 2/51); Kyosuke 51 (after 2/40); Todoh 32 (after 2/30); Hibiki 62..63 (after 2/57); Haohmaru 31 (after 2/30); Rolento 67 (last entry, 2 records).
- **Rolento's CPU +0x22** (D62 left it UNVERIFIED): `sp5_shot_ck` 0x264CF0 stores the first byte of `pl2f_sp_atck_sub` 0x2664D0 in +0x22, and for the CPU that byte is +0x3D6 (0x266504). The CPU's mode is `em2f_sp_set` 0x2666A0 / `em2f_sp_move` 0x266540, indexed by the attack word's lever nibble (+0x206 & 0xF): mode 0 `em2f_sp_set00` → `em2f_rnd_atck` 0x2667D0 = `rnd_atck_tbl` 0x3F0F08 [Rnd % 3] = 0, 1 or 2; modes 2/3 `em2f_sp_set02` 0x266720 and mode 5 `em2f_sp_set05` 0x266740 = +0x142 (0..2); mode 4 `em2f_sp_move04` 0x2665C0 = 0/1/2 by distance +0x202 (< 0x58 does not fire); `em2f_sp_move05` 0x266620 counts +0x3D6 down and stops below 0; mode 1 (`pl2f_lose36` 0x261BA0 is an empty function, `em2f_sp_move01` returns 0) never fires. Rolento's scripts use special 5 with modes 0, 1, 2 and 4. So the CPU's +0x22 is 0..2, the same 2/0x22..0x24 as a human's (`framedata_names.json` entry updated).

## Stun, meter and guard damage (D59, 2026-12-02)
`framedata.py` exports `stun`, `stun_counter`, `guard_damage`, `meter`, `meter_start` per move (from the move's first attack box, like `damage`) and `stun_threshold` per character. Decoded from the matched C in src/dm.c (committed HEAD) and the asm split; checked live in PCSX2 (below).

- **Damage column (`col16`).** `calc_main` 0x14AE00 reads `atck_level_tbl[level][PLW+0x1DD]`. +0x1DD is 16 for every human player: `stage_vs_nando` (both players), `round_nando` (the human side), training (`training_nando_check`, modes 2/3/7); only CPU players get the difficulty value (`nando_em_set_sub`: +0x549 is_cpu → `Sys`+0x3B+0xC7). So `col16` is the human damage in every mode; `min`/`max` bound the CPU's. Live: P1 and P2 +0x1DD = 16 in training.
- **Stun** (`piyo_calc` 0x148380, called from the hit path only): ATKBOX s8 +0x0C; −1 = none, 0 = `level & 0x7F` for kind 0/1 (0 for kind 2/3 or when level has bit 0x80), else the byte. ×120% on a counter hit (`stun_counter`). Added to defender +0x19E (stun counter) unless the attacker is in a custom combo (+0x15A), +0x1F6, +0x1AE or the defender is already dizzy (+0x18C). Dizzy when +0x19E ≥ +0x19F; +0x19F starts at `pl_piyo_tbl[char]` (0x3D0480, u8[48], `pl_type_set` 0x272A10: 60 for 19 characters, 70 for 25, 80 for 4) and rises by 3 after each dizzy (cap 150). `damage_set` 0x148620 sets the 180-frame timer +0x20A on every hit or guard (the `pl_piyo_ctr_tbl` store just before it is dead: overwritten with 180); `timer_dec_sub` 0x268130 counts it down and clears +0x19E at 0, so the whole counter resets 3 s after the last contact.
- **Guard bar** (`damage_set` guard path): ATKBOX s8 +0x1A; 0 = `level & 0x7F`, < 0 = no guard-bar damage (`guard_damage` null, 30 moves). Then the attacker's groove multiplier (as damage, below), ×150% when the defender is airborne (+0x157), halved (`g − g/2`), /4 in the attacker's custom combo (+0x15A), /4 for kind 2, /2 with attacker +0x1AE, min 1; subtracted from +0x1A9 (max +0x1A8 = 48; P 38, K 43). The export gives the standing value with no groove multiplier.
- **Meter** (`sp_point_set` 0x14BD40 → `super_add` 0x14C590, attacker, both hit and guard): ATKBOX s8 +0x11; −1 = 0, nonzero = that value (24 moves), 0 = default: kind 0 guarded 1, first hit 2/4/6 by attacker strength +0x142, later combo hits 2; kind 1 guarded 1, first hit 4, combo 2; kind 2/3 0. Gauge units (+0x1E2) = value × 2, exported as `meter` {`hit_first` [L, M, H], `hit_combo`, `guard`}. `super_add` adds nothing for S and K (and A during a custom combo); they gain meter elsewhere (S charge, K by taking damage). **Start meter:** special handlers call `super_add(wk, 4)` when the special starts, hit or whiff (313 kind-2 moves get `meter_start` 4 from the handler of their special id; supers and moves whose handler has no call 0, unresolved null); normals 0. Throws: `pl_nage_set` 0x270F40 calls `super_add(wk, 5)` (not mapped per move). The defender gains `super_calc(wk, 2)` per hit taken outside MAX (`damage_point_set` 0x14BE80; K: `level + 2`, ×110%/125% at ½/¼ life).
- **Groove damage modifiers** (`calc_main`, same multipliers on the guard-bar value in `damage_set`), attacker groove +0x1E9: C at meter ≥56/≥112/168 ×101/102/105%; S MAX (+0x208) ×115%; N MAX ×120%; K rage ×135% (atk_kind 0) / ×130% (atk_kind 1), and K atk_kind 2 always ×110%; A, P none. Defender in K rage takes 1/8 less. They depend only on groove state and `atk_kind`, so they are in the export's meta notes, not per move. Other multipliers in `atck_calc`/`def_calc` (handicap +0x15C, `Sys`+0x3A damage setting, guts, Vega, CPU Shin Akuma/God Rugal) are in docs/mechanics.md.
- **Live check** (PCSX2 MCP, 2026-12-02; training, P1 Ryu vs Kyo, C groove at full meter; driver try/scratch/d59/probe.py, logs alongside, not committed): far MP (3/3) on hit: defender +0x19E 0 → 10 (export `stun` 10), +0x20A = 180, `super_add(atk, 8)` (`hit_first` M = 8), `super_calc(def, 2)`, vital −1050 = 1000 (`col16`) ×105% (C, 168). Guarded (dummy +0x12F auto-guard 8): +0x1A9 48 → 43 (`guard_damage` 5), `super_add(atk, 2)`, no stun. Hadoken: `super_add(wk, 4)` on its first frame (`meter_start`), fireball hit stun 8, `super_add` 8, vital −840 (800 ×105%). K rage (P1 +0x1E9 = 5, +0x208 = 600, restored afterwards): far MP vital −1350 = 1000 ×135%. Not probed live: counter-hit ×120%, airborne guard, the S/N/C-level-1/2 multipliers (same code path as the two checked).

## PLW 0x3C0-0x3D7 per-character scratch (R99, 2026-11-03)

Decision: **document only; no change to include/fields/PLW.txt or include/plw.h.** The 0x18-byte
window is reused by each character family for unrelated state, with different widths at the same
offsets. Adding typed header members would require every access to keep its current cast type,
and switching an M2C_FIELD cast to a struct member can change MWCC's address-CSE (see the
`field_alias` / `const_store_view` automatch variants), so the safe representation for matching
is the existing raw access. Keep `M2C_FIELD(wk, T *, OFF)` with the type listed below; named
header fields stay only where one meaning is established (unk_3C0[2], 3C4, 3C7, 3C9, 3D4, 3D6).

Header today: `u8 unk_3C0[2]` (opponent flag, atck_calc), `u8 unk_3C4`, `u8 unk_3C7`, `u8 unk_3C9`,
`s16 unk_3D4`, `s8 unk_3D6`; other bytes are `s8 unk_XXX[n]` filler. The named bytes are table
indexes read with `lbu` by pl08/pl0a/pl16/pl1e; the typed accesses below overlap them.

Access inventory from `src/*.c` (M2C_FIELD and pointer-offset forms; functions still INCLUDE_ASM
are not visible here, so counts are lower bounds; lists show up to five functions):

| Offset | Access type | Functions | Examples |
|---|---|---|---|
| 0x3C0 | s16 | 2 | pl13/pl13_sp00, pl22/pl22_sp61 |
| 0x3C0 | s32 | 5 | pl23/pl23_se_init, pl26/pl26_init, pl2f/pl2f_catch_rate, pl2f/pl2f_sp004, pl2f/pl2f_sp006 |
| 0x3C0 | s8 | 12 | pet1e/mv00_00, pet1e/pet1e_amube_ck, pet1e/pet1e_app_ck, pet1e/pet1e_ere_ck, pet1e/pet1e_etwo_ck … |
| 0x3C0 | u8 | 8 | pl04/pl04_sp57, pl0c_1E9D90/pl0c_csp3, pl10/pl10_sp32, pl1e/pl1e_spa2, pl26/pl26_sp6 … |
| 0x3C2 | s16 | 5 | pl06/pl06_sp31, pl13/pl13_sp00, pl1e/pl1e_sp20, pl1e/pl1e_sp24, pl1e/pl1e_sp25 |
| 0x3C2 | u8 | 1 | type01/type02_mov_002A72A0 |
| 0x3C3 | s8 | 1 | pshl0b/pshl0b_04_die1 |
| 0x3C3 | u8 | 3 | pl05/com_provoke_001D2B40, pl05/com_terepo0_f, pl05/com_terepo_f |
| 0x3C4 | s16 | 4 | pl05/pl05_sp30, pl05/pl05_sp70, pl06/pl06_sp31, pl0a/pl0a_sp030 |
| 0x3C4 | s32 | 7 | pl20/pl20_sp50, pl20/pl20_sp80, pl20/pl20_sp83, pl26/pl26_init, pl2f/pl2f_catch_rate … |
| 0x3C4 | u8 | 1 | pl0b/pl0b_sp22 |
| 0x3C5 | u8 | 2 | nage_1D1150/nage_pdrive01, pl0b/pl0b_sp22 |
| 0x3C6 | s16 | 1 | pl07/pl07_sp51 |
| 0x3C6 | s8 | 1 | pet1e/mv02_00 |
| 0x3C7 | s8 | 2 | pl0c_1E9D90/pl0c_csp3, pl0c_1E9D90/pl0c_flt3 |
| 0x3C8 | s16 | 1 | pl0c_1E9D90/pl0c_sp30 |
| 0x3C8 | s32 | 6 | pl05/pl05_sp30, pl05/pl05_sp70, pl20/pl20_sp80, pl2f/pl2f_catch_rate, pl2f/pl2f_sp004 … |
| 0x3C8 | s8 | 1 | pl1e/com_ererusi |
| 0x3C9 | s8 | 3 | pet1e/mv00_00, pet1e/pet1e_lose_ck, pl1e/com_ererusi |
| 0x3C9 | u8 | 1 | pl1e/com_iru |
| 0x3CA | s16 | 3 | pl07/cmd_grdshape_ck, pl0c_1E9D90/pl0c_appear11, pl0c_1E9D90/pl0c_appear12 |
| 0x3CC | s32 | 3 | pl2f/pl2f_catch_rate, pl2f/pl2f_sp004, pl2f/pl2f_sp006 |
| 0x3CE | s16 | 1 | pet1e/pet1e_mv0a |
| 0x3D0 | s32 | 2 | pl2f/pl2f_sp00, pl2f/pl2f_sp000 |
| 0x3D4 | s16 | 3 | pl2f/em2f_sp_move00, pl2f/em2f_sp_move04, pl2f/em2f_sp_move05 |
| 0x3D4 | s32 | 2 | pl1e/pl1e_init, pl1e/pl1e_spa0 |
| 0x3D6 | s8 | 2 | pl2f/em2f_sp_move04, pl2f/em2f_sp_move05 |

Conflicts to respect when matching a function that touches this window:
- 0x3C8 is **s32** in pl05 (sp30/sp70), pl20 (sp80), pl2f; **s16** in pl0c (sp30/appear, also 0x3CA); **s8** in pl1e (nage_*, also 0x3C9).
- 0x3CC/0x3D0 are **s32** (pl2f catch_rate/sp004); 0x3D4 is **s16** in pl2f but pl1e stores an **s32** 0 over 0x3D4..0x3D7.
- 0x3C4 is **s32** in pl05/pl20/pl26/pl2f (several of them added to 0x3C0 and 0x3C8/0x3CC pairs in pl2f), **s16** in pl06/pl0a/pl0b, and the named `u8` header byte for the pl16/pl1e table indexes (see the inventory for exact functions).
- Treat a type as valid only for the character family that uses it; the same offset in another family is a different field. Use the family's own width when drafting; do not widen the header member.

Evidence per member is the function list above plus the header comments; none of these
overlays is confirmed as the same variable across characters (UNVERIFIED), so no cross-family name
is assigned. Open follow-up if desired: a per-family overlay in gen_struct (typed members with
codegen rebuild checks) would be a separate ticket.

## Viewer check (D09, 2026-11-23)
The "CvS2 Frame Data" artifact (claude.ai, last published 2026-10-25) embeds 2,804 moves. Against a fresh `framedata.py export --json` (scratch try/scratch/d09/) every move matches except `label`. Kyo 2/0xF carries `input_paths` (no / one / two extensions: 55 / 57 / 103 total, events as the session-40 table), and its details panel renders them. The 6 Yuri / Orochi Iori rows carry `freeze` and `knockdown`.
**Label drift fixed (2026-11-23):** a fresh export had lost command names on 806 rows (`special 3 aragemi [pl10_sp31] M` → `pl10_sp31 M`, plus `shared: …` and `f+MK [plNN_nml_k00]` labels). `char_labels` and `charset_calls` scanned `asm/nonmatchings`, which loses a function's .s once it is matched into C. Both now read `charset_calls.full_asm()`: a complete splat split of the ELF (no C sources) in gitignored `try/cache/fdasm`. It is re-split, about 20 s, when config/cvs2.yaml, config/symbol_addrs.txt or the ELF changes, and runs splat from `.venv/lib/python3*/site-packages` under the current python3. The export now labels 2,367 of 2,804 moves (snapshot had 1,712; try/framedata_snapshot.json regenerated). Against the 2026-10-25 viewer: 216 labels are richer (it was already partly degraded), 1 is new, and 1 changes from `special 8 [pl2f_sp80]` to `pl2f_jatck_set` (both call pl_char_set(wk, 2, 0x39); the first in sorted order wins). Every other field is identical. The viewer was republished from this export (artifact version 14).

