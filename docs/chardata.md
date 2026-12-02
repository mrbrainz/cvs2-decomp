# Character data files — verified findings

Moved from NOTES.md.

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
- `framedata.py export --json [out]` (default `try/framedata.json`, disc-derived, gitignored): every animation that has a frame summary (2,804 over 48 characters; 2,079 when first written) with label, startup (first active frame) and startup_community (frames before it, = startup − 1, the SuperCombo convention; D58, 2026-12-02), active/recovery/total, str, hitstun/blockstun, adv hit/block/counter, ATKBOX kind, and damage = `atck_level_tbl` (0x3C88C0, u8[128][32]) row for `ATKBOX+0x08 & 0x7F`, ×100: `col16` (== level) and min/max over the 32 columns (column = PLW+0x1DD, UNVERIFIED). Dizzy stun per move is not decoded (null). Checked: the JSON reproduces all 2,079 `  = ` lines of `framedata.py all`, and `all`'s text output is unchanged.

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
- **Advantage** = hit_back list length + 1 − remaining attacker frames, from the asm trace. It matches the Terry and Sagat pages exactly for 14 of 20 single-hit normals. The other 6 read 2 higher on the wiki (Terry far MP/cl.MP/far MK, Sagat LK/MK/HK). **The Ryu page reads 2 higher on almost every move.** That is a wiki convention difference, not game data: Ryu cl.LP and Terry cl.LP have identical data (3/4/6, str 0, hitstop row 10, the same 12-frame list), yet the wiki lists +7 vs +5. Ryu far HP (−6 vs 0) remains unexplained.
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
- **2-frame residue: not in the data.** Residue and clean moves differ only in damage level, with identical ATKBOX bytes (str, hitstop, 0x0E group, kind) and frame timing: Sakura st.LP vs Terry cl.LP (`02 00 05 … 0a` vs `04 00 05 … 0a`, both 2/4/x jabs with a 0x80/0x40 end), and the same holds for Sagat LK vs Sagat LP. The `pl_rensya` rapid-fire window (record byte 3 < 0, read by `pl_atck_move`) doesn't line up: Terry's jabs have it and match, Terry far MP has none and shows the residue. The game data can't produce a 2-frame difference between these pairs, so the residue is on the measurement side (wiki pages/editors). Model unchanged.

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

**Handler model** (`framedata.py super_freeze_path`). sp81/sp71 test frm_03 before char_move (sets 0x1A4 → S). sp82/sp72 char_move first; frm_03 < 0 loads (vel_x, vel_y) from 0x38FA20 / 0x3900A0 = (8,8),(12,10),(12,10) with acc (−0x8000, −0x6000) and advances; frm_03 == 2 resets vel_x 8.0 and clears frm_03; frm_03 == 0 clears 0x1A4 once (→ R, 0x225EB4 / 0x230578), then `pl_rate_dir_x` 0x299FC0 (vel_x += acc_x), clamping negative vel_x and acc_x to 0. sp83/sp73: vel_x < 0 advances (0x225F1C / 0x23060C), otherwise rate_add_y only on frm_03 == 0, then x rate; char_move on both paths. sp84 switches to 2/(0x35+str) when vel_y < 0 then moves it (0x225FD0–0x225FF8); sp74 keeps its anim. sp85/sp75 land via `land_pos_ck` 0x299D90 into 2/(0x38|0x41 + str) without char_move, otherwise char_move only on frm_03 == 0. Then `pl_suki_move` 0x29A010. Iori sp72/sp73 also call `pls1f_set(wk, 4)` on frm_01 == 2 (free_set/efct_set objects, src/pls1f.c); whether those carry attack boxes is **UNVERIFIED** and not modelled — only Iori's own boxes are summarised.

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

**Convention.** pl_dm11 exits on the dispatch that reads the list's −1, so a hit_back list of length L exits on dispatch L+1. A knockdown that exits on dispatch D therefore stands in for hitstun D − 1: adv = D − 1 − remaining (remaining = total − box frame − END_FRAMES, as for every move). Hitstop is symmetric on hit (session 50).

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

