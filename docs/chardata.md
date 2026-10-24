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
- `framedata.py export --json [out]` (default `try/framedata.json`, disc-derived, gitignored): every animation that has a frame summary (2,079 over 48 characters) with label, startup/active/recovery/total, str, hitstun/blockstun, adv hit/block/counter, ATKBOX kind, and damage = `atck_level_tbl` (0x3C88C0, u8[128][32]) row for `ATKBOX+0x08 & 0x7F`, ×100: `col16` (== level) and min/max over the 32 columns (column = PLW+0x1DD, UNVERIFIED). Dizzy stun per move is not decoded (null). Checked: the JSON reproduces all 2,079 `  = ` lines of `framedata.py all`, and `all`'s text output is unchanged.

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
- **Active frames match.** Startup is always ours − 1: the wiki counts the frames *before* the first active frame, and we report the first active frame. This is a convention difference, not a bug.
- **Recovery** now counts the 2 frames from entering the 0x40 hold record to the first actionable frame. It matches the wiki in 34 of 37 normals (misses: Ryu far LK, Terry far MK, Sagat cl.HP, each off by 1 or 2).
- **Advantage** = hit_back list length + 1 − remaining attacker frames, from the asm trace. It matches the Terry and Sagat pages exactly for 14 of 20 single-hit normals. The other 6 read 2 higher on the wiki (Terry far MP/cl.MP/far MK, Sagat LK/MK/HK). **The Ryu page reads 2 higher on almost every move.** That is a wiki convention difference, not game data: Ryu cl.LP and Terry cl.LP have identical data (3/4/6, str 0, hitstop row 10, the same 12-frame list), yet the wiki lists +7 vs +5. Ryu far HP (−6 vs 0) remains unexplained.
- Multi-hit moves (Ryu close HP/far HK/cl.HK, Terry cl.HP) use the first hit's strength and the first active frame, so they don't compare directly.
- H Shoryuken has no summary. Kind 2 no 2 ends in a 0x80 jump into an airborne loop that ends on landing (code-driven, like L/M via kind 2 no 3), so the frame list alone gives no total. Not handled.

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

The self-loop hold rule gives correct numbers for these characters (no systematic offset vs Ryu/Terry/Sagat). Guile far MP and Cammy far HP (traced 2026-10-24): strength is not the cause. Both keep the same str through the active frames (raw[1] = 1 and 2). Both change hitbox partway through the active frames: Guile ATK 3 (far poke, lv 8) for 2f, then ATK 4 (high anti-air box, lv 6, the wiki's "800/600"); Cammy ATK 25 for 2f, then ATK 26 (longer reach) for 8f. framedata measures from the first active frame. Connecting on the second box shortens the remaining attacker frames by 2, giving Guile −1 (wiki +2) and Cammy +7 (wiki +9). Cammy then shows only the usual 2-frame residue. Guile is still 3 off; UNVERIFIED which box the wiki measured. Possible follow-up: report advantage per hitbox.
