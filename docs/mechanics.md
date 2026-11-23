# Game mechanics — verified findings

Moved from NOTES.md; same evidence rules apply (address + xref per claim).

**Runtime verification (2026-10-28).** In-game traces can be scripted instead of driving the PCSX2 GUI. Patched PCSX2 v2.8.2 from [mrbrainz/PCSX2-MCP-macOS](https://github.com/mrbrainz/PCSX2-MCP-macOS) (`~/Sites/PCSX2-MCP-macOS`, `./build-macos.sh`) exposes its debugger on 127.0.0.1:21512; Claude Code sessions get it as the `pcsx2` MCP server (`pcsx2_set_breakpoint` incl. conditions, `pcsx2_set_watchpoint`, `pcsx2_step`/`step_over`, `pcsx2_read_registers`, `pcsx2_read_memory`, `pcsx2_get_backtrace`, `pcsx2_save_state`). Without MCP: `tools/pcsx2dbg.py` (debugger), `tools/pine.py` (memory only). Per-frame move timelines with injected input: `tools/pcsx2_timeline.py --input 2,2,3,3,6,6+LP` (D05/D06 method). Launch: `open -n ~/Sites/PCSX2-MCP-macOS/pcsx2-build/src/build/pcsx2-qt/PCSX2.app --args -- "<repo>/Capcom vs SNK 2 PS2.iso"`. Smoke test: a breakpoint at 0x001359D4 (in `flFlip`) hits every frame. Rules: read memory while paused (PCSX2/pcsx2#14589); keep PCSX2's opt-in CvS2 game patches (full frame, widescreen) off, since they change RAM vs the ELF; label runtime results "traced (PCSX2, date)" and still cite addresses. Statically derived claims marked UNVERIFIED here are candidates for a runtime check.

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

- **Hitstun / blockstun / pushback** (pl_266FC0): damage_set copies ATKBOX+0x09 → def+0x188 (stun/pushback strength, 0/1/2 = L/M/H for normals, up to 62), +0x0A → def+0x18B (airborne launch: `dm_rate_set` = `dm_vector_tbl[dm_bound_tbl[arg + 2*0x18B]]` → velocities PLW+0x90..0x9C, x negated by +0x185). def+0x187 = reaction type (dm_set_kihon copies frame+0x0D; dm_set_head0 = 3 standing, sit for crouching via +0x1B7; dm_set_tobi 12 air). `hit_back_sub(wk, guard)` (0x26F6F0): row = `hit_back_kind[0x188*2 + guard]` (0x3C71B0, s8[63][2]) → `hit_back_tbl[row]` (0x3C7DB0, 52 ptrs) → s16 list of per-frame pushback px, −1 terminated, step index +0x1B3; returns 1 at the terminator. `pl_dm01` (standing hit, guard=0) / `pl_dm11` (guard=1) call it each frame after `pl_char_move` and leave the reaction when it returns 1 ⇒ stun = list length + exit frames (see Timing), independent of the reaction animation. L/M/H = 12/17/21 frames, same on hit and guard. Pushback halved when attacker +0x15A (unless attacker +0x157 or ATKBOX+0x13 set); doubled if defender vital < 0; dir via +0x185; +0x1FA = frames to skip. dm_set_h_back overrides 0x188: ≥3 kept; attacker +0x157 → 0x20 (str 0) or 0 ; defender +0x15F (counter hit) → 0x22/0x23/0x24.
- **Reaction dispatch**: `pl_dm_init0` table (0x3922E0, by def+0x187): 0..11 and 16/17/34 `dm_normal`, 12 dm_tobi, 13/38 dm_down0, 14 dm_ashi, 15/28/29 dm_nage, 18 dm_down, 19/20 dm_fire, 21 dm_dfire, 22/23 dm_psy, 24 dm_dpsy, 25 dm_goro, 26/31 dm_guru, 27 dm_delec, 30/32 dm_sleep, 33 dm_kuzure, 35/36 dm_elec, 37 dm_poison, 39 dm_ranbu, 40/41 dm_pois, 42 dm_dpois, 43..47 dm_vec0..4, 48 dm_land, 49 dm_seiou. `dm_normal` plays `pl_char_set(1, damage_tbl[0x187])` and runs `damage0` → `pl_dm00..03` (hit). Guard runs `pl_dm10..14` (`pl_dm11` = `hit_back_sub(wk, 1)`, re-guards with anims 12/15 while back is held, def+0x500 bits 3/1). So crouching hit stun = standing (reaction types 3..5 head, 6..8 body, 9..11 crouch, from `dm_set_nml`: hit_dist head < body ⇒ head; ATKBOX+0x0D (`dm_kind`) 0/1/2 picks the variant).
- **Counter hit** (def+0x15F, also ×120% damage): `dm_set_h_back` maps strength 0/1/2 → 0x22/0x23/0x24 (only for ATKBOX.kind 0) ⇒ stun 14/20/25 (+2/+3/+4 vs normal hit). Attacker +0x157 (airborne) forces 0x20 (10 frames) when the attacker's button strength 0x142 == 0, else 0 (12 frames), on hit only (str < 3, kind 0); checked on Guile's Bazooka Knee (wiki hit −12, block −5).
- Not yet checked against published frame data: mizuumi.wiki and srk.shib.live block automated fetches (2026-10-14); compare by hand / training mode.
- **Timing (2026-10-24, asm trace).** Hitstop (0x14D): the attacker's `pl_move0` freezes h frames (`hs_char_move` only advances the animation during hitstop when the current record's flag bit 0x01 is set; normals have 0). Defender, hit: `pl_dm_init0` (step 0, the frame after the hit; `dm_normal` defers init while hitstop != 0, without decrementing) then `pl_dm_init1` decrements h and enters `damage0` on the frame it reaches 0, the same frame the attacker resumes. `pl_dm00` → `pl_dm01` steps the list from that frame. On the terminator, `pl_dm01` does step++ only, `pl_dm02` calls `move1_exit_set` the next frame (routine 1/1/2), and `pl_move1_exit` checks escape/throw/attack/guard on the frame after that. Guard: `dm_grd_init` sets step 2 = `pl_dm_init2`, which waits until hitstop goes *below* 0 (one more frame). `pl_dm11` calls `pl_dm12` (exit) on the terminator frame itself, which cancels the hit path's extra frame, so **hit stun == block stun** (the wiki agrees for every normal checked). Attacker: the first actionable frame is 2 after entering the 0x40 hold record. Net: **adv = list length + 1 − (frames from the first active frame to the 0x40 record)**, and recovery includes the 2 exit frames (`framedata.py` END_FRAMES = 2, ADV_EXTRA = 1). Checked against SuperCombo (docs/chardata.md): Terry/Sagat exact for 14 of 20, the Ryu page reads 2 higher. Also `pl_dm01`: an airborne defender (pos_y 0x42 != ground_y 0x20E) at the terminator goes to `dm_down0` (reaction 13). 0x1A2 = an extra lock timer (dm10 → dm13/dm14 wait for it, set to 0x3C by dm_elec, also written by dm_grd_piyo; UNVERIFIED).
- Animation end: `char_move` sets frm_flags (0xB3) = 0xFF only on a 0x40 record, but move handlers test `(s8)frm_flags < 0`, which is also true on entering a 0x80 (jump) record. Guile, Sakura, Cammy and others end normals on a 0x80 record that jumps to itself (t=-1); framedata.py treats that self-loop as the hold record (2026-10-24; +266 exported moves).
- `framedata.py` prints `startup/active/recovery/total | hitstun blockstun adv` per attack animation, with advantage when the first active frame connects (timing above). Also `counter` advantage. UNVERIFIED ±2 vs in-game.
- Re-hit (2026-10-24): `pl_ck_sub` skips a box while def+0x19D == ATKBOX+0x0E; `damage_set` stores 0x0E & 0x7F there, `hit_type_clr` clears it on an attacker frame without a box. framedata `boxes`/`hits`/`adv_*_last`; code-driven timings (Guile far HK hop, Ryu Shoryuken arc) in `CODE_DRIVEN` (docs/chardata.md "Open items resolved").

## Input words: lever bits, lever vs lever2 (session 18, evidence: TU `cmd`)
Motion tables `cmd_*_tbl` (u16 steps, read from the ELF; names are the original symbols in numpad notation):
`cmd_236p_tbl` 0x3F10E0 = `0002 0006 2004 0700`, `cmd_214p_tbl` 0x3F1130 = `0002 000A 2008 0700`,
`cmd_623p_tbl` 0x3F1110 = `0004 0002 2006 0700`, `cmd_236k_tbl` 0x3F10F0 = `... 0070`, `cmd_28k_tbl` = `1002 3001 0070`.
Each step: low nibble = direction (compared `== step & 0xF` with the lever nibble), 0x2000 = last direction step (then `cmd_ck_shot`), 0x1000/0x3000 flags on charge-style steps, final word = button mask.
- 6 (fwd) = 4, 4 (back) = 8, 3 = 6 (2|4), 1 = 0xA (2|8), 8 (up) = 1, 2 (down) = 2. So **bit 4 = forward, bit 8 = back**.
- **0x070 = kicks, 0x700 = punches** (every `*p_tbl` ends in 0700, every `*k_tbl` in 0070; `cmd_hadou_ck` 0x1C3C00 calls `cmd_236p_check` then `pl_sp_punch`). This corrects the session 16 guess (0x70 punches / 0x700 kicks).
- `cmd_ck_init` 0x2942F0 / `cmd_ck_move` 0x2943E0: compare against `lh 0x500` (`lever2`) & 0xF; they use `lh 0x4F4` (`lever`) instead when the check work's byte 4 is set and (PLW 0x4 != 1 or PLW 0x6 is 7/8) — corrected in session 19, see below. 0x4/0x5/0x6/0x7 are the routine bytes: 0x4 = 1 in normal play (2 used by shells/throws), 0x5 = action group (0 free movement), 0x6 = action in the group: 1 crouch/stand (pl_sit_set/pl_stand_set), 2 walk, 3 jump/fall (pl_delta_set, pl_to_ochi), 4 turn, **7 special (pl_special_set, also pl_gc_set guard cancel), 8 super (pl_super_set)**; 0x7 = step. So the fallback reads own-facing `lever` for checks flagged by byte 4 except while a special/super is running, where opponent-relative `lever2` is kept (specials already copy opp_dir into dir). The check doesn't test 0x5. `dash_ck_init`, `chg_ck_*`, `schg_ck_init`, `button0/1_ck_*` also read 0x500/0x504/0x50A.
- So `lever` = relative to own facing `dir` (0x0A4), `lever2` = relative to the opponent side `opp_dir` (0x1B6): a motion is "forward" toward the opponent even mid-crossup. On a successful special, `cmd_hadou_ck`/`cmd_syoryu_ck` copy `opp_dir` into `dir` (`sb 0x1B6 -> 0xA4`) i.e. the special turns to face the opponent.
- Combined with grd_enable_ck reading lever2 bit 3 (0x8 = back = away from opponent) for guarding. Which raw pad bit is left vs right is not settled here (pl_lever_set swaps 0xC when dir/opp_dir != 0).

### Session 19 follow-ups (read-only asm)
- **Fallback condition (corrects session 18).** `cmd_ck_init` 0x2942F0 (0x294330-0x294354) and `cmd_ck_move` 0x2943E0 (0x294450-0x294474): `if (chk[4] && (wk[0x4] != 1 || wk[0x6] == 7 || wk[0x6] == 8)) lv = wk->lever & 0xF; else lv = wk->lever2 & 0xF;`. So own-facing `lever` is read *while* a special (7) or super (8) runs, or outside routine 0x4 == 1 (damage_set sets 0x4 = 1 on hit, so 0x4 == 1 is not just "normal play"; meaning of 0x4 UNVERIFIED). `lever2` is the default. Which checks set chk byte 4 is not traced (UNVERIFIED).
- **Bits 4/8 = fwd/back confirmed** by the charge tables (u16 0 = charge frames 0x3C = 60, then steps): `chg_46p_tbl` 0x3F1098 = `003C 1008 2004 0700` (hold back, then forward + P), `chg_43p_tbl` 0x3F10B0 = `003C 1008 2006 0700` (back, then 3 = 2|4), `chg_28p_tbl` 0x3F10C0 = `003C 1002 3001 0700` (down, then up), `chg_4646p_tbl` 0x394020, `chg_1318k_tbl` 0x394040 = `003C 000A 0006 000A 3001 0070`. Classic back-charge/forward specials only fit 8 = back, 4 = forward.
- **0x1000 = "any of" step, 0x3000 = 0x1000|0x2000.** `chg_ck_move` 0x294780, `chg_ck_wait`, `chg_ck_levr` 0x2948F0 test `step & 0x1000`: if set the match is `(lever2 & step) != 0` (bit mask: 0x1008 = any back direction 1/4/7, 0x1002 = any down, 0x3001 = any up and last direction step), else exact `(lever2 & 0xF) == (step & 0xF)`. 0x2000 = last direction step (then `chg_ck_shot`/`cmd_ck_shot` checks the button word). `cmd_ck_init/move` never test 0x1000 (exact match only); `button0_ck_init/move` also reference 0x1000 (not read). `cmd_22p_tbl` 0x394060 = `0000 1002 0000 3002 0700` (neutral steps 0) - its handler not traced.
- **Charge time.** `chg_ck_init` 0x294730: timer (chk[3]) = table byte 0 (0x3C), or 1 when PLW 0x15A != 0 (UNVERIFIED meaning).
- **Raw pad left/right (inferred, UNVERIFIED).** `pl_lever_set` 0x2673B0 copies `*lever_src` raw into `lever`/`lever2` and xors 0xC only when exactly one of bits 4/8 is set and dir (resp. opp_dir) != 0. `pl_type_set` 0x272A10 (`lb a2,0x548; xori a2,0x548,1; sb 0x1B6; sb 0xA4`) sets opp_dir = dir = PLW 0x548 ^ 1 at init. If 0x548 is the player slot (calc_main indexes vital_buff0 with it) and 1P starts on the left facing right, then dir 1 = facing right, the swap turns raw right into fwd (4): **raw bit 8 = right, raw bit 4 = left**, dir 0 = facing left. Not checked against flib pad bits (port/FLIB.md "Pad decode") or in-game.


## Groove system (sessions 21-23, read-only asm)
Groove id = PLW 0x1E9 (s8): 0 C, 1 A, 2 P, 3 S, 4 N, 5 K (game order; -1 = none). Evidence: `super_calc` 0x14C1B0 jump table `anon_2202` 0x3C6C70 indexed by `0x1E9 + 1`, and S/K-only paths in `sp_gauge_up_sub` (3, 5). Name mapping from in-game order is UNVERIFIED but every cap below fits it.
- **Meter** = PLW 0x1E2 (s16). `super_calc(wk, n)` 0x14C1B0: no-op if `Sys`+0x13B, `Sys`+0x32, wk+0x180, wk/opp+0x1F7, wk+0x15A. n > 0 adds (n == 0 treated as 1 in C/A/P/S/K), clamps to the cap and plays `pl_gauge_max_sd` at each level crossing; n < 0 subtracts, floors 0, and sets 0x556 = 120 when `Sys`+0x130[slot] != 0 (UNVERIFIED: refill delay in training?).
  | groove | cap | level crossings (sd) |
  |---|---|---|
  | C | 168 (0xA8) | 56, 112 (3 levels) |
  | A | 144 (0x90) | 72 |
  | P | 192 (0xC0) | full only |
  | S | 100 (0x64) | full -> `sp_gauge_up_sub` (MAX) |
  | N | 216 (0xD8) | 72, 144 -> `pl_n_stock_sd` (3 stocks); not filled while 0x208 != 0 |
  | K | 72 (0x48) | full -> `sp_gauge_up_sub` (rage) |
- **0x208 (s16) = MAX/rage timer.** `sp_gauge_up_sub` 0x271C60: S at 100 -> 0x1E2 = 100, 0x248 = 10, 0x208 = 1 (S MAX on; `pl_gauge_max_sd` unless `Sys`+0x30 == 0x40). K at >= 72 -> 0x1E2 = 0, `ef_ikari_set`, `pl_dm_stop`, 0x208 = **1080 (0x438) frames rage** (only if vital 0x144 >= 0).
- `sp_gauge_sub` 0x271D60 (per frame, skipped on `Sys`+0x107 / own or opponent 0x1A4): S MAX drains 1 point (`super_calc(-1)`) every 10 frames (0x248 countdown), ends (0x208 = 0x556 = 0) at 0; N/K: 0x208 -= 1 per frame unless `Sys`+0x130[slot] == 3 (UNVERIFIED: infinite-gauge training); K clears 0x1E2 when it ends.
- **S charge**: `sp_gauge_up_ck` (matched): groove 3, `cmd_HH_check() == 1` (held buttons, UNVERIFIED), 0x157 == 0, 0x208 == 0. `sp_gauge_up_set` 0x271A70: routine 1/0/0x0B, dir = opp_dir, 0x1E4 = 0, 0x248 = `sp_gauge_tbl`[0x1E4] (0x3D05D0) or `sp_gauge_tbl2` (0x3D05E0) when vital 0x144 <= 0x246 (low-life threshold), `ef_tame_set`. `sp_gauge_up` 0x271B40: every 0x248 frames `super_calc(+1)`, 0x1E4++ (cap 15), reload 0x248 from the table: charging speeds up with time. Table bytes not read yet.
- **Gain on hit/guard** (session 22): `sp_point_set(def)` 0x14BD40 (called from damage_set) gives meter to the **attacker** (`def`+0x3B0): `super_add(atk, idx*2)` 0x14C590, then `damage_point_set(def)`. Skipped when either vital 0x144 < 0. idx from ab = def+0x398: ab+0x11 != 0 -> idx = ab+0x11 (-1 -> 0); else by ab+0x13 (attack class, UNVERIFIED names): 2 or 3 -> 0; 1 -> 1 if guarded (def+0x187 == -1), 4 if def+0x184 == 1, else 2; 0 -> 1 if guarded, 2 if def+0x184 != 1, else by opp+0x142 (0 -> 2, 1 -> 4, 2 -> 6). So gain = 2/4/8/12 points; guarded = 2.
- `super_add` 0x14C590 has the same gates and caps as super_calc, but its table `anon_2283` (index 0x1E9+1) sends **S and K to the no-op**: hits give no meter in S/K. A gains nothing while 0x15A != 0 (custom combo), N nothing while 0x208 != 0. n == 0 counts as 1. Special-move routines call `super_add(wk, 4)` at startup (199 sites in src/pl*.c, e.g. pl00_sp10; `super_add(wk, 2)` once, pl29_sp50).
- **Taunt** `provoke_gauge_up` 0x14C070: own 0x244 = 1, taunt count 0x544++ (cap 99; not if `Sys`+0x110 or CPU 0x549), then the **opponent** gains (super_calc): C 21, A 18 (not during CC), P 24, S 12 / N 27 / K 9 (only while their 0x208 == 0) = 1/8 of each cap; then `sp_gauge_up_sub(opp)`.
- `pl_gauge_recover(slot)` (src/body.c, called only from `training_check`): counts 0x556 down first, then `super_calc(+1)` per call and `sp_gauge_up` when 0x208 == 0 = training meter refill. So 0x556 = 120 set by super_calc on spend = 2 s refill delay (training only).
- `sp_gauge_tbl` 0x3D05D0 (S charge frames per point, by 0x1E4 = 0..15): 4 4 4 3 3 3 2 2 2 1 1 1 1 1 1 1. `sp_gauge_tbl2` 0x3D05E0 (used at low life, 0x144 <= 0x246): 6 6 6 5 5 5 4 4 4 3 3 3 2 2 2 1. Both from asm/data/pl_266FC0.rodata.s. Low life charges slower (UNVERIFIED that 0x246 is the low-life threshold).

### Groove ability flags (`pl_ism_set` 0x2733B0)
0x1D7 = selected groove 0..5 (C A P S N K); 6 and 7 = custom: 0x1E9 = `Sys`+0x1D6[slot*2 + 0x1D7] (6 -> -1), every flag read from bits of the s16 `Sys`+0x1C8[slot*2 + 0x1D7] (UNVERIFIED: groove edit). Jump tables anon_4390..4405 are in case order. Uses from the `0xNNN(` readers in asm:
| flag | C A P S N K | custom bit | read by | meaning |
|---|---|---|---|---|
| 0x1E5 | 1 1 1 -1 -1 -1 | 0x40 -> 1, 0x80 -> -1 | pl_fdash_set/ck, pl_bdash_ck | -1 = run (routine 0x10, pl_mv10 uses rate_run*), else dash (routine 9) |
| 0x1E6 | 0 1 0 0 1 1 | 0x8000 | down_esc_ck | air recovery near the floor (two punches) |
| 0x1E7 | 1 0 1 1 0 0 | 0x4000 | down_esc_ck, pl_dm43 | +15 frames on the ground (two punches on landing) |
| 0x1E8 | 1 1 0 -1 1 0 | 0x100 -> 1, 0x200 -> -1 | pl_escape_set/ck | 1 = roll (LP+LK), -1 = dodge (S) |
| 0x1EA | 0 (1 when char 0x01 == 0xE) | 0x4 | pl_atck_ck, pl_touroku | ground chain combos |
| 0x1EB | 0 0 1 0 0 0 | 0x1 | blocking_ck/ok_ck, gc_init, gc_ctr_set | parry |
| 0x1EC | 0 0 0 0 0 1 | 0x2 | jd_ck/ok_ck, gc_init, gc_ctr_set | just defend |
| 0x1ED | 1 0 0 0 0 0 | 0x1000 | grd_enable_ck (dm.c) | air guard (UNVERIFIED) |
| 0x1EE | 0 0 1 1 1 1 | 0x2000 | pl_jump_set, pl_mv03* | small jump (UNVERIFIED) |
| 0x1EF / 0x1F0 | all 0 | 0x20 / 0x10 | pl_sp_ok_ck_2, pl_btn_ck | cancel overrides (UNVERIFIED) |
| 0x1F1 | 1 1 0 1 1 0 | 0x400 | cmd_gc*_ck | guard cancel attack |
| 0x1F2 | 0 0 0 0 1 0 | 0x800 | pl_gc_roll_ck | guard cancel roll |
| 0x1F3 | all 0 | 0x8 | pl_atck_ck, pl_touroku | air chain combos |

### P parry
- Input `blocking_ck` 0x2740F0 (per frame; all windows cleared if 0x1EB == 0 or a button changes, lever2_chg 0x50A & 0x770). Windows 0x1BD high, 0x1BE low, 0x1BF air; lockouts 0x1C0/0x1C1/0x1C2. With lockout 0 and window closed: lever2_trg (0x504 & 0x77F) == fwd (4; low: down 2) with nothing held before (0x502 & 0x77F == 0) -> window = 6, lockout = 24. While locked out and open: re-tap fwd or hold back closes it; releasing the direction (lever2_rel 0x508 == it) with nothing held adds 5 (air: 3); holding any direction other than neutral/that one closes it. timer_dec_sub counts all six down (UNVERIFIED per-frame).
- `blocking_ok_ck(def, ab)` 0x149B30: returns 1 high / 2 low / 3 air / 0. Needs routine 1/0 with state 0x6 not in {5,7..12,14,16,17,19}; 0 during CC (0x15A), `Sys`+0x13E/0x13B/0x32, 0x180, either 0x1F7. ab+0x16 bits block parries: 1 high, 2 low, 4 air. Ground: window 0x1BD and !(ab16&1) -> 1, 0x1BE and !(ab16&2) -> 2; air (0x157): 0x1BF, saved pre-hit state (0x1CF/0x1D0/0x1D1) in jump (0,3,{1,4,5,6}) with 0x159 != -1 or (0,0xD,*) i.e. already parrying, and !(ab16&4) -> 3. Not in (0,3,2) with 0x1FC != 0. CPU (0x549): if ab+0x13 != 2, Rnd&0x7F < 0x1DD (parry chance). Training dummy: `Sys`+0x12E[slot] table anon_1513 sets the forced flag 0x24A (always or Rnd&1).
- `blocking_set(def, atk, kind)` 0x14A100: atemi_ok_flag++, dir = opp_dir, routine 1/0/0xD, all parry/JD windows and lockouts cleared, 0x24A = 6, 0x1FC = 18, attacker 0x14E = 17 (hitstop, UNVERIFIED), 0x153 = -2; air parry: vel_y made >= 0 then *3/10; parrier gains **+5** (C, A unless CC, P; S/N/K only while 0x208 == 0; table anon_1545); anim 0x3F + kind; 0x1B7 = crouch (kind 2); effect at the box midpoint (0x214..0x21A -> 0x24C/0x24E), `ef_blocking_set`.

### K just defend
- Input `jd_ck` 0x2743A0 (0x1EC gate, same button-change clear): windows 0x1C6 stand / 0x1C7 crouch / 0x1C8 air = 8 frames on a tap of back (8) / down-back (0xA) / either (air) from neutral; holding the other direction moves an open window between 0x1C6 and 0x1C7. Releasing back (0x508 & 8) closes all and sets lockouts 0x1C9/0x1CA/0x1CB = 8.
- `jd_ok_ck` 0x14A3B0: same shape as blocking_ok_ck with flag 0x1EC, CPU flag 0x24B, ab+0x15 as the "no JD" bits, windows 0x1C6/0x1C7/0x1C8. Return 1/2/3.
- `jd_set` 0x14A940: routine 1/0/0x12, windows/lockouts cleared, dir = opp_dir; **life back**: vital 0x144 += ((ab+8 & 0x7F)/16 + 1) * 100 (damage byte, UNVERIFIED), skipped on the CC / system gates; clamp depends on `Sys`+0x46 (2 or 7; UNVERIFIED). shock_set, dm_rate_set, dm_set_h_back (pushback), **+6** meter (super_calc, groove-gated like the parry), `pl_jdef_sd`, `pl_block_vc`.

### Guard crush (guard bar)
- `gc_init` 0x267990: 0x1A8 (max) = 48; P (0x1EB) 48*80/100 = 38; K (0x1EC) 48*90/100 = 43; 0x1A9 = max, 0x1A7 = 0x1AA = 0.
- Guard damage in `damage_set` (src/dm.c, matched): grd = ab->grd_at (0 -> ab->level & 0x7F, < 0 -> none). Attacker groove: C by meter 56/112/168 -> *101/102/105%; S/N MAX *115/120%; K rage *135% (kind 0) / 130% (kind 1); K kind 2 always *110%. Then air guard *150%, halved (grd - grd/2), /4 during the attacker's CC, /4 for kind 2, /2 if atk 0x1AE, min 1; training `Sys`+0x158[slot] == 2 -> 0. 0x1A9 -= grd; < 0 -> 0x1A1 = 1 (crush), 0x141 = 2; else gc_ctr_set.
- Regen (timer_dec_sub 0x268130, skipped on `Sys`+0x158 or dead): 0x1A7 delay counts down first (damage_set sets 120), then every 0x1AA frames 0x1A9 += 1 up to the max. `gc_ctr_set` 0x267A50: 0x1AA = 31, or below half bar (not P/K) `pl_gc_sub_tbl`[char 0x01][0x1A9] (per-character table, not read).
- Crush: `dm_grd_init` -> `dm_grd_piyo` 0x26DAB0 when 0x1A9 < 0: gc_init (full bar), 0x1A2 = 60 (no guard; UNVERIFIED as stun length), anim 0x12 air / 0x0C stand / 0x0F crouch. `dm_set_kuzure` (dm.c): 0x187 = 0x21, 0x140 = 1.

### Guard cancel
- Cost check `gc_ck` 0x297840 / pay `gc_calc` 0x298BF0 (table index 0x1E9+1): C >= 56, pays 56; A >= 72, pays 72; P needs exactly 192 (full), pays 192; S needs MAX (0x208), ends it (0x208 = 0x1E2 = 0); N >= 72, pays 72 (one stock); K: during rage ends rage, else >= 36, pays 36. P and K have 0x1F1 = 0 (no counter attack) in the presets, so their rows apply only to custom grooves.
- Inputs: `cmd_gc_check` 0x293C00: lever2 & 0xF == fwd (4) + both 0x220 buttons (one punch + one kick bit; UNVERIFIED which strength) = counter attack. `cmd_gc_r_check` 0x293CE0: (lever_trg | 0x4FA) & 0x110 == 0x110 and lever & 3 == 0 = roll buttons. Both force success for the training dummy via `Sys`+0x12E[slot] (Rnd&1 case).
- `pl_gc_set` (counter attack): routine 1/0/7, 0x141 = 18, own 0x14E = 16, opp 0x14E = 8, `atemi_nando`, `gc_calc`, `ef_gcancel_set`; 0x1A9 adjusted (exact rule not read). `pl_gc_roll_set`: routine 1/0/0x13, 0x14F = 27, both 0x14E = 16, gc_calc, ef_gcancel_set.

### N/S MAX start, A custom combo
- N MAX: `max_start_ck` 0x274040: groove 4, human, 0x208 == 0, `cmd_HH_check() == 1`, meter >= 72, `max_start_ok_ck` (0x208 == 0, ground, `pl_max_start_ok_ck` state list / `pl_sp_ok_ck_1` when 0x1A6). `max_start_set`: routine 1/0/0x11, anim 0x45. `pl_mv111` (pl_266FC0.c, after 7 frames): `pl_n_max_sd`, **0x208 = 900**, `super_calc(-72)` (one stock), `ef_power_max_set`. CPU: em_184520 checks the same (>= 72).
- A custom combo: `oricom_ck` 0x273FA0: groove 1, human, `cmd_HH_check() == 1`, meter == 144 (full; CPU >= 72, em_184520), `oricom_ok_ck` 0x297A40 (0x15A < 2; ground or air unless in jump start 0,3,2; 0x159 != -1). `pl_oricom_set`: routine 1/0/0xF, 0x1AF = 1. `pl_mv0F0`: anim 0x43 (ground, dir = opp_dir) / 0x44 (air); `pl_mv0F1`: 28-frame freeze, `pl_oricom_ef`, `pl_sd_stop`; `pl_mv0F2` 0x26C7A0: `super_calc(+72)` (no-op at full; UNVERIFIED why), `ef_zanzo_set(5)` (shadows), **0x15A = meter**, 0x23A = 3. timer_dec_sub: every 3 frames 0x15A -= 1 and 0x1E2 = 0x15A, i.e. 144*3 = 432 frames (UNVERIFIED in-game); ends (0x204 = 0) at 0, and getting hit (state 0,8) zeroes the meter. Shells copy the owner's 0x15A (pshl*_set). pl_move60 clears CC/MAX state.
- Rolls: `cmd_roll_ck`/`cmd_vroll_ck`/`cmd_bsroll_ck` are **character specials** (charge 46P/28K/46K -> pl_special_set), not the system roll; system roll/dodge = pl_escape_ck/set (0x1E8), below.

### Button-pair inputs (`cmd_LL_check` 0x293AB0, `cmd_HH_check` 0x293B90, `cmd_PP_check`)
- Bits (session 18): punches 0x100/0x200/0x400 = L/M/H, kicks 0x010/0x020/0x040 = L/M/H (strength order from `pl_atck_sub` 0x2713D0, below). `cmd_LL_check`: (lever_trg 0x4F8 | lever_trg_old 0x4FA) & 0x110 == 0x110 = **LP+LK** pressed within 2 frames; `cmd_HH_check`: same with 0x440 = **HP+HK**. Each latches a 2-frame byte (PLW+0x2A5 / 0x2B5, = 0x2A0/0x2B0 work +5) and returns 1 only on the frame it is armed (the latch decrements 2 -> 1 -> returns 1, next frame 0); returns 0 while state 0x6 == 0xD (parry). So HH = S charge (sp_gauge_up_ck), N MAX (max_start_ck), A custom combo (oricom_ck); LL = roll/dodge (pl_escape_ck). `cmd_PP_check` (0x4FE lever_chg & 0x300 / 0x500 / 0x600: any two punches) = air recovery (down_esc_ck).

### Roll / dodge (`pl_escape_ck` 0x2716B0, `pl_escape_set` 0x271700)
- `pl_escape_ck`: 0x1E8 != 0, human (0x549 == 0), on the ground (0x157 == 0), `cmd_LL_check() == 1`. Called from neutral/walk/run states (e.g. pl_mv0E3, rate_run1/rate_run2 0x2996F0/0x2998E0). CPU rolls come from em code, not read.
- Common: 0x1A6 -> 0x1A5 = 1, clears 0x190/0x141/0x140/0x14F/0x1B7; routine 1/0/x, 0x19C = 1, 0x22 = 1.
- **Roll** (0x1E8 == 1; C A N): routine 1/0/**0xA**, **0x14F = 27**, 0x1AB = 3, 0x1DA = 3, `pl_escape_vc`, anim (kind 0) **0x1E**, `ef_zanzo_set(2)` (shadows). `pl_mv0A` (pl_266FC0.c) counts 0x1AB/0x1DA down and runs `rate_escape` 0x299A40: `rate_escape0` 0x299A60 sets vel_x from `escape_rate_tbl` (per character, PLW+0x390 = escape_rate_tbl[char], set in pl_type_set): word 0 when 0x22 == 1, else word 1; negated when dir != 0. `rate_escape1` 0x299AF0 moves until the anim end flag (0xB3 < 0) -> pl_to_normal, so roll length = anim 0x1E length (not read). Speeds (16.16, px/frame): word 0 = -4.5 for most characters (-4.0 pl04/pl06/pl18, -5.5 pl11, -6.0 pl10/pl15/pl1f, -3.5 pl2f), word 1 = +6.0 (4.5 for pl10/pl11/pl15). From asm/data/dm.rodata.s `escape_rate_tbl`. Which word is forward is UNVERIFIED (sign is relative to the facing convention).
- **0x14F = projectile-invulnerability timer** (UNVERIFIED that it covers strikes): `vs_no_hit_ck` 0x1467C0 (dm, used by `pshl_pl_check` = shell vs player) returns 0 (no hit) while 0x14F != 0; timer_dec_sub 0x268344 counts it down by 1 per frame. Roll = 27 frames; pl_gc_roll_set also sets 27; dodge holds 3 each frame (below).
- **Dodge** (0x1E8 == -1; S): routine 1/0/**0xE**, timer 0x1C = 3, `pl_sake_vc`, anim **0x3D**, `ef_zanzo_set(7)`. Every step writes 0x14F = 3, so the dodge is invulnerable (by the 0x14F rule) throughout and for up to 3 frames after. Steps (`pl_mv0E_tbl` 0x392270): `pl_mv0E0` 0x26C240 3 frames startup -> timer 28, 0x1E = 15; `pl_mv0E1` 0x26C2B0 28 frames, **dodge attack** (`pl_atck_ck` -> `sake_atck_set`) allowed once 0x1E has counted 15 frames (CPU: Rnd&0x3F < 0x1DD at that frame), at the end timer = 10; `pl_mv0E2` 0x26C3C0 holding LP or LK (lever 0x4F4 & 0x110) extends the dodge up to 10 more frames, else `pl_mv0E3_exit_set` (step 3, timer 5); `pl_mv0E3` 0x26C440 5 frames recovery, then 0x14F = 0 and normal checks (escape, S charge, throw, attack, jump, guard, walk, dashes; crouch if lever down). Total about 3 + 28 + 0..10 + 5 frames (UNVERIFIED in-game).

### Knockdown recovery (`down_esc_ck` 0x271820, `pl_dm43` 0x26E920)
- **Air recovery (0x1E6; A N K)**: `down_esc_ck` called from `pl_dm42` (knockdown fall); returns 1 -> `down_esc_set`. Needs 0x1E6 == 1, vital 0x144 >= 0, pos_y 0x42 < ground_y 0x20E + 16 (close to the floor), 0x19A == 0, 0x213 == 0. Then by training mode `Sys`+0x182[slot] (table anon_3743 0x3CFFA0): 0 = human `cmd_PP_check` (two punches) / CPU when timer 0x1C == 1: Rnd&0x3F < 0x1DD and Rnd&1 == 0; 1 = always; 2 = 50%; 3, 4 = never; 5 = always if 0x1E7 == 0, else 50% (case 1 and the 0x1E7 == 0 path return the v0 = 1 left by the 0x1E6 compare). **`Sys`+0x182[slot] = training recovery setting** (session 52): `TrainingWorkSet` 0x343EF0 (only when `Sys`+0x46 == 3) stores `CS_Train_Work`+6 into slot `Sys`+0x2D (0x344008) and 0 into the other slot (0x344108); `CS_GameConfigSet` 0x1A1CB8 and `net_rule_set` 0x1A2624 store 0, so outside training it is case 0 (input / CPU Rnd). Menu labels (session 52c): pause menu 07 (`CS_PauseMove071` edits `CS_Train_Work`[cursor] at 0x2DDCC8, max `p07_max`; `CS_PauseDraw07` prints `p07_str`[`p07_top`[i] + value] at 0x2DDF8C) item 6 **STANDING** (`p07_str` 0x39E2F0 + 4*6, `p07_top`[6] = 41, `p07_max`[6] = 6): 0 NORMAL, 1 SAFE FALL, 2 RANDOM SAFE FALL, 3 TACTICAL RECOVERY, 4 RANDOM TACTICAL RECOVERY, 5 RANDOM. So the air recovery (0x1E6, A N K) is the game's **Safe Fall** and the pl_dm43 +15 (0x1E7, C P S) is **Tactical Recovery**. `down_esc_set` 0x271980: routine 1/0/**0xC**, pl_to_clr, 0x140 = 1, 0x181 = 1, clears hitstop 0x14D/0x14E, 0x184/0x195/0x1FA/0x18F/0x192/0x19A/0x14B, `pl_dm_stop`, `auto_grd_time_set`.
- **Ground time (0x1E7; C P S)**: `pl_dm43` (landing from the knockdown): on land (vel_y < 0, land_pos_ck) step++, then if alive, 0x19A == 0 and 0x1E7 == 1, by `Sys`+0x182[slot] (anon_2800 0x3CFF40): 0 = human holding two punches (lever 0x4F4 & 0x300/0x500/0x600) / CPU Rnd -> **0x1B0 += 15** and `ef_zanzo_set(4)`; 3 = always; 4/5 = 50%; 1/2 = never. Always 0x1B0 += 8, `land_pos_set`, `pl_down2_sd`, anim (1, 0x16). `pl_dm44` 0x26EB18 counts 0x1B0 down, then getup anim (1, 0x19) (dead: `pl_sleep_set`). 0x1B0 is seeded per hit by damage_set from ATKBOX+0x1C (PLW.txt). So the C/P/S option **adds** 15 frames on the ground (a delayed getup, with shadows); the training menu calls it TACTICAL RECOVERY (session 52c).

### Dash / run (`pl_fdash_ck`/`pl_bdash_ck` 0x271610, `pl_fdash_set`, `pl_mv10` 0x26C860)
- `pl_fdash_ck` returns PLW 0x1AC, `pl_bdash_ck` 0x1AD (human only, 0x1E5 != 0). Both bytes are only cleared in asm (pl_to_clr, pl_to_ochi, pl_type_set); they are set every frame in `pl_special_ck` 0x273EF4: 0x1AC = (`fdash_check(wk)` == 1), 0x1AD = (`bdash_check(wk)` == 1) (see Dash input below).
- `pl_fdash_set` 0x271580: 0x1E5 == -1 (S N K) -> routine 1/0/**0x10** (run), else 1/0/**9** (dash, `rate_dash`); both 0x22 = 1, anim (0, 0x20), `pl_com_clr`, `ef_smoke_dash_set`.
- **Run** `pl_mv10`: char 0x0E (Morrigan) uses `rate0e_run` (her own), else `rate_run` 0x299650 (rate_run_tbl): `rate_run0` 0x299670: after the anim start flag (0xB0) vel_x = **run_rate_tbl[char][0]** (PLW+0x394, from pl_type_set; 0x3C6FD0), acc 0, `pl_fstep_sd`, anim 0x25. `rate_run1` 0x2996F0: runs while lever2 (0x500) & 4 (fwd) is held (CPU: for timer 0x1C frames); on release acc_x = -vel_x/6 (stops in 6 frames), `pl_rune_sd`, anim 0x26. While running and stopping: roll/dodge, S charge, attack, jump (running jump sets 0x159 = 1). `rate_run2` 0x2998E0: stops (pl_to_normal) when vel_x and acc_x have the same sign (crossed zero).
- Run speeds (px/frame, 16.16): 3.5 Zangief (4), Raiden (24), pl27; 4.0 pl05; 4.3125 pl06; 4.5 pl07/09/16/17/2a; 4.625 pl11/13/28/2b; 5.0 pl03/0b/0e/0f/1a/1d/21/22; 5.125 Ryu (0)/pl10/23; 5.3125 Ken (1)/0d/15/19/1c/25/26/29; 5.5 pl12/1b/20; 5.625 Chun-Li (2)/24/2c/2f; 5.75 pl0a/1e; 6.0 pl14; 6.125 pl0c; 6.3125 Vega (8)/2d/2e; 6.625 pl1f. (asm/data/dm.rodata.s `plNN_run_rate`.) Dash speeds: see Dash below.

### Dash input (`dash_check` 0x295210, cmd.c)
- `fdash_check` 0x2937F0 = `dash_check(wk, wk+0x258, 4)`, `bdash_check` 0x293800 = `dash_check(wk, wk+0x260, 8)`: 8-byte checker state per direction (+0 step, +3 window, +5 buffer, +6 dir); 4/8 = fwd/back lever bits of **lever2** (0x500 & 0xF, the exact nibble: a diagonal does not count).
- Steps (`dash_check_tbl__1012` 0x3942A0): 0 `dash_ck_init` waits for neutral; 1 `dash_ck_move` waits (no timeout) for the direction, any other direction resets; 2 `dash_ck_move2` window 10 (set by `dash_check_next` 0x295DF0) while held, needs release to neutral before it runs out; 3 `dash_ck_exit` window 10 for the second tap (exact direction -> `check_ok`, other direction -> reset).
- `check_ok` sets buffer +5 = 2: `dash_check` returns 1 on that frame and the next (+5 decremented while nonzero), except in routine state 6 == 0xD. So: tap, release, tap, each phase <= 10 frames (neutral-to-second-tap <= 10f, first tap held <= 10f).
### Dash movement (`rate_dash` 0x299370, routine 1/0/9)
- Rate table pointer **PLW 0x38C** = `dash_rate_tbl[char]` (0x3C6E50, 48 ptrs), stored in `pl_type_set` 0x272B60 (after 0x388). `plNN_dash_rate` = 8 s32 16.16: forward vx, vy, ax, ay; back vx, vy, ax, ay. 0x22 = +1 forward / -1 back (pl_fdash_set / em read1a).
- `rate_dash0` 0x299390: startup timer 0x1C = **2** forward / **3** back (0x157 = 0). `rate_dash1` 0x2993D0: when it runs out, copy the 4 rates to vel/acc (0x90..0x9C), 0x157 = 1 (UNVERIFIED: airborne flag), `pl_fstep_sd`/`pl_bstep_sd` sound, `rate_x_dir`.
- `rate_dash2` 0x2994B0: `pl_char_move` + `pl_rate_add` each frame; ends when pos_y (0x42) <= ground_y (0x20E) **and** the animation is holding (0xB3 < 0; dash anims 0/0x20, 0/0x21 end on a hold frame): `land_pos_set`, `ef_gr_set`, forward -> `pl_to_normal` + land anim (0, 0x22); back -> `rate_dash3` with 0x1C = **3** recovery frames, anim (0, 0x23), then `pl_to_clr` -> routine 1/0/0. So dashes with vy = 0 are ground dashes whose length is the animation (below); vy > 0 = hop dashes ending on landing.
- Speeds (px/frame; fwd vx/vy, back vx/vy; x decel 1/16 per frame unless noted, y gravity = -ay): Ryu (0) / Ken (1) 6.5/0, -4.5/0; Chun-Li (2) 6.5/0 (ax -1/8), -6.5/4.5; most hop dashes are 6.5/4.5 both ways (07 08 0e 1a 1b 1c 1e 20 24 26); slow 4.0-4.5: 04 Zangief 4.0/4.5, 05, 06, 16, 17, 18; fastest 2d (8.0/0 both, ax 1/8) and 2e (9.0/0.75, -9.0/2.5). Full table: asm/data/dm.rodata.s `plNN_dash_rate` (decode words / 65536).
- Animation length to the hold frame (frames, sum of PL_FRAME times, `assets/fd/N.txt` kind 0 no 32/33; disc-derived): forward 18 for most (Ryu, Ken), range 6 (char 6) .. 26 (16, 1b); back 19 for most, range 6 (0x20) .. 36 (0x10). Total ground dash = startup 2/3 + this (+3 back recovery). UNVERIFIED end-to-end (not traced in a running game).
### Roll / dodge length (kind 0 no 30 / no 61)
- Roll (no 30 = 0x1E, `pl_escape_set` A/C/P): 38 frames to the end-flag frame for Ryu/Ken/Chun-Li; range 29 (0x15) .. 44 (0x0C, 0x27) over 48 characters; 0x04/0x05/0x15/0x2F end on a hold frame instead of a loop flag. Projectile invuln 0x14F = 27 (above) covers the first ~27 of these.
- Dodge (no 61 = 0x3D, S): 22 frames then hold for 44 characters (25 for 0x02/0x1A/0x1B, 28 for 0x21); the dodge length itself is code-timed (3 + 28 + 0..10 + 5, above), the animation just holds.
### CPU roll / dash (em_184520 script opcodes)
- CPU actions are opcodes of `em_read1_tbl__493` (0x3895D0, dispatched by `em_read1` 0x185CE8; entries read10..read1c). Only one em_* routine reaches the groove moves:
  - `read18` 0x1861B0: if roll ability 0x1E8 != 0 -> 0x492 = 1, 0x493 = 8, `pl_escape_set` (roll); else skip (`next_read`).
  - `read19`: if 0x1E5 == 1 (dash grooves) -> forward dash set by hand (routine 1/0/9, 0x22 = 1, anim 0/0x20, 0x49C+5 = 1), 0x493 = 8.
  - `read1a`: 0x1E5 (dash/run ability) any nonzero value -> back dash (0x492 = 1, 0x493 = 8, 0x4/0x6 = 1/9); 0 -> `next_read` (0x22 = -1, anim 0/0x21, 0x4A1 = 0xFF).
  - `read1b`/`read1c`: 0x1E5 == -1 (run grooves) -> run (routine 1/0/0x10, anim 0/0x25, 0x4A1 = 1) for a script-argument time (`a0_read(2)`), 0x493 = 9/0xA.
  - 0x492/0x493 = CPU "current action" (group, index) (UNVERIFIED): written by ~45 em_184520 read*/em_* opcodes (read00-0D -> group 0, index mostly = opcode; read10-1x -> group 1/passed in; em_move06/readb/read2x/3x -> 2-5), zeroed by pl_type_set/pl_move1_exit/pl_mv120, set by body oder_sel_sub; no reader found in asm or src (no lb/lbu of 0x492/0x493): write-only in code, maybe debug/replay (session 25). No em_* function calls `down_esc_ck`/`pl_dm43` or the S dodge: CPU knockdown recovery uses the same player code path (UNVERIFIED), dodge only via the generic escape.
### Guard bar regen tables (`pl_gc_sub_tbl` 0x3924B0)
- `gc_ctr_set` 0x267A50: P or K -> 0x1AA = 31; else if bar 0x1A9 < max/2 -> 0x1AA = `pl_gc_sub_tbl`[char 0x01][0x1A9], else 31. 0x1AA = frames per +1 regen. 48 pointers to three 32-byte tables (asm/data/pl_266FC0.rodata.s):
  - `pl_gc_sub0_tbl` 0x3D0570 (default, everyone else), bar 0..23: 7 7 7 8 9 9 11 13 15 17 18 19 20 21 22 22 23 23 24 24 25 26 26 27
  - `pl_gc_sub1_tbl` 0x3D0590: 7 8 9 11 13 15 17 19 20 21 22 22 23 23 24 24 25 26 27 28 29 30 30 31 = Chun-Li, M. Bison, Sakura, Cammy, Terry, Ryo, Mai, Kim, Geese, Yamazaki, Rugal, Vice, God Rugal (ids 2, 10-12, 18-23, 25, 26, 46).
  - `pl_gc_sub2_tbl` 0x3D05B0: 7 12 15 17 19 20 21 22 23 24 25 26 27 28 29 30 then 31 = Zangief, Vega (claw), Raiden (ids 4, 8, 24).
  - So a nearly empty bar refills fastest (7 frames per point) for everyone; sub1/sub2 characters slow down sooner. With 48 max, only indices 0..23 are reachable.

### Super cost (`super_ck` 0x297740, `super3_ck` 0x297650, `combo_calc` 0x298AC0)
- Super commands (`cmd_*_ck` in plNN, e.g. pl00/pl02/pl05) require `super_ck() == 1`, 0x1D6 == 0 and `super_ok_ck`, then `pl_super_set` 0x2745F0 (routine 1/0/8, 0x1AF = 1, `super_nando`) - no meter is taken there.
- `super_ck` (table anon_516 0x3D0A80, index 0x1E9+1): none -> 0; **C** >= 56; **A** >= 72, or 0x15A >= 2 (during custom combo); **P** == 192 (full); **S** life 0x144 <= 0x246 (low life) or MAX (0x208 != 0); **N** >= 72 (one stock); **K** rage (0x208 != 0).
- `super3_ck` (anon_483 0x3D0A60; level-3-only supers, called by e.g. pl2d `cmd_kaireki_ck`/`cmd_syungoku_ck` and pl1e `com_heal`): **C** == 168 (full); **A** never; **P** == 192; **S** low life AND MAX; **N** >= 72 AND MAX; **K** rage.
- **Pay** `combo_calc` (called from the super move routines, e.g. pl12_sp50, pl23_sp50, pl24_sp60; sets 0x141 = 2; skipped when `Sys`+0x130[slot] == 3, infinite-meter training): **C** `super_calc(-(strength+1)*56)`: L/M/H button = level 1/2/3 = 56/112/168; **A** during CC: 0x15A = 1, meter 0 (ends the CC), else -72; **P** -192; **S** ends MAX (0x208 = 0x1E2 = 0) if active, else free (low-life supers cost nothing); **N** -72, and a MAX super also ends MAX (0x208 = 0); **K** ends rage (0x208 = 0x1E2 = 0).
- `pl_atck_sub` 0x2713D0 (normal attack start): strength 0x142 / kick 0x1F9 from the pressed button (priority HK, HP, MK, MP, LK, LP; 0x204 latch or lever_trg), then for C, A, P, N (table anon_3660) an M or H normal gives **+1 meter** (`super_calc(+1)`, also on whiff). S and K get nothing.

### Other groove flags (0x1EA, 0x1EF, 0x1F0, 0x1F3)
- **0x1EA = ground chain combos** (only Morrigan, char 0x0E, in the presets; custom bit 0x4). `pl_touroku` 0x298F80 (called while a normal is active): on the ground needs 0x1EA, in the air 0x1F3 or 0x17D; ORs lever_trg into 0x204; needs the cancel window 0x153 != 0, then allows only a stronger button by (0x142*2 + 0x1F9) = LP 0, LK 1, MP 2, MK 3, HP 4, HK 5 (table anon_1208): LP -> LK/MP/MK/HP/HK, LK -> MP/MK/HP/HK, MP -> MK/HP/HK, MK -> HP/HK, HP -> HK, HK -> none. `pl_atck_ck` 0x270FD0: besides a fresh attack button (lever_trg & 0x770 -> 0x204), 0x1EA lets a latched 0x204 button start an attack in routine 1/0/5, and **0x1F3** in 1/0/3 (jump).
- **0x1F3 = air chain combos** (all 0 in presets; custom bit 0x8).
- **0x1EF** (custom bit 0x20, all presets 0): in `pl_sp_ok_ck_2` 0x298380, with the cancel window 0x153 open and neither side 0x15E, allows a special in routine state 5, state 3 step 3, or state 0xE step 4 without the per-frame cancel flag (frame data +0x1E) = "special-cancel any normal" (UNVERIFIED name).
- **0x1F0** (custom bit 0x10, all presets 0): in `pl_sp_ok_ck_2` (arg2 != 0) and `pl_btn_ck` 0x297F30 (0x1F0 == 1), allows the move when 0x153 or 0x194 is set and neither side has 0x15E: a second cancel override = **super cancel**: `pl_sp_ok_ck_2` gets arg2 = 1 only from `super_ok_ck`/`super_ok_ck2` (pl_2960A0.c, the super entry checks) and 0 from `pl_sp_ok_ck` (specials). `pl_btn_ck` is only called after `super3_ck` by button-sequence supers (pl0d/pl2d/pl2e `cmd_syungoku_ck` Raging Demon, pl0e `cmd_dark_ck`, pl0f `com_pleasure`); those callers leave $a1 unset (`super3_ck` never writes $a1), but `pl_btn_ck` has no arg1: it zeroes $a1 at entry (`paddub $a1,zero,zero`) and reuses it as the constant 1, so the 'arg1 test' is `0x1F0 == 1` (session 25). Name (custom-groove 'super cancel') UNVERIFIED.

## CPU AI (em_184520, nando)
Read-only RE, session 26 (2026-10-24). Source: `src/em_184520.c` (~143 INCLUDE_ASM left), `src/nando.c`, data in `asm/data/em_184520.data.s` / `nando.*.s`. PLW offsets in hex; `unk_3D7[0xB9..0xBD]` in the C = 0x490..0x494. Everything here is from static reading; nothing was checked in-game.

### Entry and modes
- Only CPU players run this: player code tests 0x549 (CPU flag) and calls `enemy_read` 0x184520 from `pl_move0` (neutral) and `enemy_reset` from routine exits (`pl_move1_exit`, `pl_mv032`, `pl_mv060/062`, `pl_mv120`, `pl_mv0E3`). `pl_move_2` calls `em_eye_ck`. Skipped while `Sys`+0x13E != 0.
- `enemy_read`: clamps the reaction timer 0x4AA to 0..255, then `0x494 &= 3` and runs `enemy_read_tbl__38`[0x494]: **0 `em_taiki`** (wait/neutral), **1 `em_atack`** (attack), **2 `em_yoke`** (evade), **3 `em_eye`** (reaction). Each mode has its own script pointer: 0x4B4 / 0x4B8 / 0x4BC / 0x4C0; 0x4C4 = current read pointer.
- Each mode function: on first call (0x490 == 0) runs its `*_reset` (picks a script), on first read (0x491 == 0) copies the mode pointer into 0x4C4 and runs `em_read` (one opcode), then every frame `em_move` (the action in progress).
- `enemy_reset` 0x18B6A0: `em_read_tbl__2169`[0x496] (0x496 >= 3 -> 1): 0 `em_reset0` = `em_move_exit` (clear 0x491..0x493), 1 `em_reset1` = restart the wait script at the saved resume point 0x4A8 (taiki_reset if the first word is an end marker), 2 `em_reset2` = `kakuritu_sub(reset_ritu_tbl)` picks 0 or 1.
- Mode switches: `em_yoke_set` (mode 2) when `em_yoke_ck` passes; `em_eye_set` (mode 3) after `em_eye_ck`; opcode 0x70 (mode 1); `next_read0/1/2` at a script end (below).

### Script selection (`*_reset`, CHAR_DATA `cd` = PLW 0x0A0)
Scripts are per character in `pl_table_bin` (CHAR_DATA; offset tables of u32 relative offsets; not dumped yet).
- `taiki_reset` 0x184630: wait script = `cd+0x20`[**0x495**]. Stores 0x4B4 and the restart point 0x4C8; first word -> 0x496.
- `atck_reset` 0x184740: block = `cd+0x24`[0x495] (`cd+0x38` instead when char id 0x001 == 0x16); script index 0x4AD = block[0x4A3 + (Rnd & 31)] (a 32-entry weighted roll table, column offset 0x4A3); script = block+0x60 offsets[0x4AD] -> 0x4B8.
- `yoke_reset` 0x1848F0: block = `cd+0x28`[opp's current frame byte `opp->0x3A4[3]`] (per opponent move), same 32-roll + 0x60 offset layout -> 0x4BC.
- `eye_reset` 0x184F00: script = `cd+0x2C`[0x4AC] (reaction kind from `em_eye_ck`) -> 0x4C0.
- **0x495 = situation tier 0..3** (`em_level_sub` 0x19A160, every frame via `nando_move`): max of a round-timer tier (`Sys`+0x10C >= 80 -> 0, >= 60 -> 1, >= 40 -> 2, else 3) and an own-vital tier (0x144 >= 0x2BC0 -> 0, >= 0x1C20 -> 1, >= 0xC80 -> 2, else 3); forced to 3 when `Sys`+0x30 == 0x40. So the CPU picks more desperate wait/attack scripts late in the round or at low life (naming UNVERIFIED).
- **0x4A3** = roll-table column, set by `oni_tbl_set` 0x19A210 from `em_oni_tbl[Sys+0x54][Sys+0x101 & 3][min(stage Sys+0x100, 5)]` (pairs (a,b): a zeros then b 0x20 in a 32-byte array, one entry chosen by Rnd&31 -> 0 or 0x20). So most of the time column 0, with b/32 chance column 0x20 (a second, harder? script set). `oni_country` (Sys+0x2F or Sys+0x30 == 0x40) forces 0x40. UNVERIFIED meaning (oni = boss/"Evil" opponents?).
- End of a script (word with high byte 0xFF): `next_read_sub` -> `next_read_tbl__303`[0x498 low byte]: **FF00** `next_read0` = go to attack mode (atck_reset), **FF01** `next_read1` = back to wait mode (resume at 0x4A8 if leaving another mode, else taiki_reset), **FF02** `next_read2` = `kakuritu_sub(taiki_ritu_tbl)` ? FF01 : FF00.

### Interpreter
- Script = u16 words (`a0` = base pointer, `a0_cnt` byte offset; `a0_read(2)` reads a word, `a0_read(1)` a byte, high byte first; `a0_work_calc(n)` advances). `em_read` 0x185060 reads the opcode word into **0x498** and dispatches `em_read_sub` 0x185390 by its high byte (`em_read_tbl__334`, 13 groups; >= 0xD -> `error_to_taiki`, code in `em_err_w2[slot]`). Sub-op = low byte (low nibble for groups 6 and C). At the end the read pointer is saved back into the current mode's pointer.
- `next_read` 0x185150 = "this opcode did not start an action, read the next one now" (same frame). Opcodes that start an action return without it; `em_move` then runs that action until `em_move_exit`.
- Action state: **0x492 = action group, 0x493 = action index**; `em_move` 0x18A090 dispatches `em_read_tbl__1649`[0x492] then (groups 0, 1, 3) a sub-table by 0x493: group 0 `em_move00-0d` (waits/attacks/guards: count 0x4AA down, or until distance 0x202 vs 0x49A), group 1 `em_move10-1a` (walk/dash/run with `walk_stop_check`), 2 (`em_move2`: until routine 0x006 == 0), group 3 `em_move30-33` (super/MAX), 4-7 single handlers (end when the PLW action 0x004..0x006 ends). Most of them first check `em_yoke_ck` and switch to evade mode. **Correction to session 25:** 0x492/0x493 are read (by em_move, through the `unk_3D7[0xBB/0xBC]` index), they are not write-only.

### Opcode list (opcode word = group<<8 | sub; operands are the following words)
| op | handler | operands | effect |
|---|---|---|---|
| 00xx | `em_read0` -> read00..read012 (19) | 0-2 | group 0 basic actions: 01 stand / 02 crouch (by 0x1B7), 05 `auto_atck_set` normal attack (0x006 = 5, faces opp), 06 same + timer, 07 approach until `atck_dist_calc` < N, 08/0b wait a reaction delay (`hansya_set`), 0a/010 throw if `em_catch_ck`/`em_catch_ck2`, 0d/0e/0f wait (N / two words), 011 `pl0f_auto_atck` (char 0x0F) |
| 01xx | `em_read1` -> read10..read1c | 0-2 | movement: 10-17 walk fwd/back by distance or time (1-2 words; UNVERIFIED, em_move10-17 compare 0x202 with 0x49A), 18 roll, 19 fwd dash, 1a back dash, 1b/1c run (1c: while 0x202 > N) (see "CPU roll / dash") |
| 02xx | read20/read20/read22/read23 | 3 | 20/21: 0x492 = 2, action (1,0,3,7 or 10: Rnd&3), words -> 0x49A attack word (`em_atck_read`: lever 0x206, height gate 0x4B0, crouch 0x1F8, kick 0x1F9, strength 0x142), 0x49C (kind = low 7 bits: 0-3; hi byte -> 0x4A1), 0x49E (-> 0x4AA when kind 2). 22 skip. 23 three words, UNVERIFIED |
| 03xx | read30..33 | 0-1 | 30/31 attack with `em_atck_read(word)` + `cancel_time_set` (31 also 0x4AE); 32 S/K charge `sp_gauge_up_set` (if 0x1E9 and 0x208 == 0); 33 MAX start (`max_start_ok_ck`/`max_start_set`, meter 0x1E2) |
| 04xx | em_read4 | 1 | special move: `em_special_ck` -> `em_sp_ck_jmp`[char] (48 per-character `emNN_special_ck`), executed by `em_mv8_jmp` `emNN_special` |
| 050x | em_read50/51 | 1 | 50 special (as 04); 51 custom combo (`oricom_ok_ck`, A groove) |
| 0600 | em_read60 | 1 (cond) | **IF cond**: depth 0x4A5++, `em_read60_tbl`[cond] (44): true -> next_read, false -> skip |
| 0601 | em_read61 | - | **ELSE** / skip: `if_read_sub` scans forward (operand sizes from `em_if_read*_tbl`/`param1_read`/`param3_read`) to the matching 0601/0602 at depth 0x4A5 |
| 0602 | em_read62 | - | **ENDIF** (0x4A5--) |
| 070x | em_read70/71 | - | 70 go to attack mode (save resume 0x4A8 = 0x496, 0x4B4, `atck_reset`); 71 same with `kakuritu_sub(atck_ritu_tbl)`, else continue |
| 0800 | em_read8 | - | guard if `em_guard_ck` (action (1,0,6) step 4) |
| 090x | em_read90..93 | 2/2/0/0 | 90 (lvl, bits): if lvl < 0x1DD then 0x4A7 \|= bits (enables reactions, below); 91 = inverse (clear bits; session 29); 92/93 0x4B1 = 0/1 (disable/enable evade) |
| 0Axx | em_reada0..a4 | - | **SWITCH**: a0 = switch (0x4B2++), a1 = case test `em_reada1_tbl`[sub] (31 tests like the IF conds: dist, Rnd, super_ck, opp air/vel, catch, guard, vital, char...) -> `sw_case_seek` on false, a2 = break -> next, a3 = `sw_end_seek` (skip to end), a4 = end (0x4B2--) |
| 0Bxx | em_readb | 1 | throw: `pl_nage_on`/`pl_nage_set` with an `em_atck_read`-style word |
| 0C00 | em_readc | 1 | **CALL** library script N (N < `emlib_limit_tbl`[char], 48 bytes) from `cd+0x34`; return address -> `lib_ptr[slot]` |
| 0C01 | em_readc | - | **RETURN** from library script |
| FFxx | next_read_sub | - | end of script (FF00/FF01/FF02 above) |

### IF conditions (`em_read60_tbl` 0x3895xx, 44 entries; "N" = one operand word)
00 dist 0x202 <= N; 01 dist >= N; 02 Rnd&1; 03 meter: N = 0x30/0x60 `super_ck`, 0x90 `super3_ck` (session 29 below); 04 opp airborne (0x157); 05 opp crouching (0x1B7); 06 opp knocked down / getting up (0x1D2, 0x157 == -1, or getup action (1,1,1) 0x186 == 4 step < 3); 07 opp projectile active (opp 0x1D6 and its shell 0x3AC state == 1); 08/09 opp shell exists and `atck_dist_calc` to it < N / >= N; 0a `em_guard_ck` (an opp hitbox is live); 0b/0c/0d opp in the air jumping forward / neutral / back (0x022 = 1/0/-1); 0e `em_catch_ck` (opp in throw range/state); **0f level 0x1DD <= N&31, 10 level >= N&31**; 11 own projectile not on screen (0x1D6 == 0 and no shell); 12 opp vital < N; 13 opp vital < own; 14/15 opp airborne rising / falling (vel_y); 16/17 opp height above ground (pos_y 0x42 - ground_y 0x20E) <= N / >= N; 18/19/27 always false; 1a own vital < N; 1b Rnd&3 == 0 (25%); 1c opp char == N; 1d own char == N; 1e/25 own 0x153 != 0 (cancel window?); 1f-24 unused (`em_read6_dm` = false); 26 own CC active (0x15A); 28 own 0x1D7 == N; 29 (Rnd&31) <= N ((N+1)/32); 2a own MAX/rage 0x208 != 0; 2b `kakuritu_sub(atck_ritu_tbl)`.

### Reactions (eye mode, `em_eye_ck` 0x184B10) and evade (`em_yoke_ck` 0x18B2C0)
- Enabled per script by opcode 0x90 bits in **0x4A7** (only when the level is high enough). Not in eye mode already. In order:
  - bit 1: `eye_dist_ck` - opp in an attacking routine (`eye_routine_ck`: (1,0,x) for most attack actions x), distance 0x202 < 0x30, opp doing a super (0x1AF) whose frame has an attack box -> kind 0x4AC = 0.
  - bit 2: own 0x1A6 == 1 and dist < 0x40 and opp frame attack -> immediate guard-like setup (0x1A5 = 1, 0x190 = 6, face opp_dir), kind 1. UNVERIFIED (looks like a forced block/parry state).
  - bit 4: dist < 0x60 and `eye_mekuri_ck` (opp in jump action (1,1,1,1), 0x186 == 2, 0x1D2) -> kind 2 = **cross-up reaction**.
  - bit 8: opp attacking and opp action (1,1,x) with 0x186 == 6 -> kind 3 (UNVERIFIED: a jump-in, i.e. **anti-air**).
  - Then `em_eye_set` runs the reaction script `cd+0x2C`[kind]. Anti-airs in scripts are mostly built from IF conds 04/0b-0d/14-17 (opp airborne, direction, height) followed by an attack/special opcode.
- `em_yoke_ck`: if evade allowed (0x4B1 == 0), opp has a projectile out (0x1D6) or is in a super (0x1AF), the opp's current frame byte >= 0 and **the CPU's own** routine passes `eye_routine_ck` (a0 = wk at 0x18B314; correction from session 48, see below) -> `kakuritu_sub(wk, cd+0x30)` (per-character evade probability by level) -> `em_yoke_set` = mode 2 with a script chosen by the opponent's move (`yoke_reset`).
- Guard: `em_guard_ck` 0x190D70 (em_190AB0): no guard during 0x1A2 / CC 0x15A / training mode 13; on the ground, guards if any active hitbox object on `Hitck_chain_top` belongs to the opponent and has an attack frame, else `em_guard_sub`. Called by player exits (`pl_move1_exit`, `pl_mv120` -> `em_guard_set`) and opcodes 08/0A-a0a/cond 0a. Separate from the dm-side random checks (`Rnd()&63 < 0x1DD` guard, `Rnd&0x7F < 0x1DD` parry, JD, air recovery: see the sections above).

### Difficulty (nando.c) and level 0x1DD
- **0x1DD = CPU level 0..31** = `nando_point` / 8 (`point_change`: `Sys`+0x102), copied to every CPU player by `nando_em_set_sub` (needs 0x549 and 0x000 != 0). Humans keep 0x1DD (16 in vs/training: `stage_vs_nando`, `training_nando_check` modes 2/3/7).
- `nando_point` 0..255 (`nando_cut`). `nando_init`: `nando_min_tbl`[`Sys`+0x54] * 8 (difficulty setting 0..7: 5,7,7,9,14,19,23,31). `nando_limit` at each stage: `stage_nando_tbl`[diff][min(stage `Sys`+0x100, 5)] * 8 (arcade; in mode 1 by `stage % 10` < 6), e.g. diff 0: 5,6,10,11,13,16 ... diff 7: all 31. So the level ramps through the ladder.
- **Dynamic adjust** (only for the human's actions, `nando_check_ck` == 0): throw +1, special +2, super +3+level(0x142), parry/"atemi" +4, 2+ hit combo +2 (combo_nando), every human `pl_touroku` (input registered?) on CPU +1 (UNVERIFIED). Every 1920 frames (32 s, `timer_nando`) +8. Round end (`round_end_nando`): timer bonus (+16 if timer >= 80 ... +10 at < 20; non-monotonic: 16/6/4/6/10), winner human vital +16/+10/+8/0/-8 (>= 0x2BC0/0x1F40/0x12C0/0x640/else), `Sys`+0x13B (perfect? UNVERIFIED) +2, or -8 when a CPU won it; then `clr_nando`: -`clr_nando_tbl`[diff] (12..0) - `clr_adj_tbl`[Rnd&31] (+-8). Continue (`cont_nando`): -48 or -64 * continues 0x4D9, plus `cont_adj_tbl`[Rnd] (+8..-24).
- What the level scales:
  - `kakuritu_sub(wk, tbl)` 0x18B360: true if bit (Rnd & 31) of tbl[level] is set, i.e. popcount/32. `atck_ritu_tbl` (attack-mode chance, op 71/cond 2b): level 0 = 2/32 ... level 9 = 14/32, level 15 = 24/32, level >= 25 = 32/32. `taiki_ritu_tbl` / `reset_ritu_tbl` (FF02 / em_reset2 choose wait vs attack): 4/32 at 0-1, about +1/32 per level, 28/32 at 31 (0x772F entries in the dump are a spimdisasm symbol mix-up for 0x007FFFFF).
  - **Reaction delay** `hansya_set` 0x18B460: 0x4AA = `em_hansya`[level] (36,36,35,35,34,34,33,33,32,30,...,4,3,2,1,1,0,0,0,0 frames) + `em_nando_adj`[Rnd&31] (-4..+4), >= 0. Used by wait opcodes 08/0b: low levels wait ~36 frames before reacting, top levels 0.
  - Script conds 0f/10 and op 90 gate behaviour by level directly.
  - dm side: guard/parry/JD/dodge-attack/air-recovery rolls `Rnd&63 / &0x7F < 0x1DD` (see above).
  - **Damage**: `calc_main` uses the attacker's 0x1DD as the column of `atck_level_tbl` (src/dm.c:1142), so CPU damage also scales with level (humans fixed at 16 in vs).
- Per-character data not read yet: the scripts themselves in `pl_table_bin` (cd+0x20..0x38), `cd+0x30` evade tables, `em_sp_ck_jmp` per-character special logic, `emlib_limit_tbl` counts.

### Session 29 follow-ups (read-only asm, 2026-10-25)
- **Ops 04 / 50 (special / super).** `em_read4` 0x186A20 and `em_read50` 0x186B50 are identical except the action: read word -> 0x49A, `em_atck_read` (sets 0x200 special id, 0x1F9, 0x142), then `em_special_ck` 0x18B5C0 = `em_sp_ck_jmp`[char 0x001] (0x389240, 48 x `emNN_special_ck`). False -> `next_read` (skipped, script continues). True -> 0x492 = **4 / 5**, 0x493 = 0, routine (0x4..0x7) = **(1,0,7,0) special / (1,0,8,0) super** (routine 6 = 7/8 as `pl_special_set`/`pl_super_set`, "Input words" above), 0x1AF = 1, `dir` 0xA4 = `opp_dir` 0x1B6, 0x153 = 0, 0x1B7 = 0; 0x1A5 = the group when 0x1A6 == 1. The action itself is `em_mv8_jmp` (0x389300) `emNN_special` = the character's own `plNN_special` = `plNN_sp_tbl`[0x200] (e.g. `em00_special` src/pl00.c:459), i.e. the CPU runs exactly the human special routine; em_move groups 4/5 end when the routine ends. `em_special_set` 0x18B810 (air path, below) picks the same two by bit 0x1000 of the word (super: `super_ck` first).
- **`emNN_special_ck`** = per special id (0x200, jump table; ids >= table size -> 0) a state gate. Ryu `em00_special_ck` 0x1C3DF0 (table 0x3CEF70, 11 ids; names from `cmd_*_ck` stores + `pl00_sp_tbl`): 0 syoryu / 2 senpu: ground (0x157 == 0); 1 hadou / 9 fire_hadou: ground and no own projectile (0x1D6 == 0); 3 air senpu: airborne only; 4 sp_hadou (super): ground, no projectile, `em_super_ck`; 5 sp_senpu: ground, `em_super_ck`; 6 provoke: clears 0x1AF, ground; 7 gc00 (guard cancel) and 8: always false (never from a script); 10 sp_syoryu: ground, `em_super3_ck`. Over all 48: 72 `em_super_ck` calls, 23 `em_super3_ck`, 1 `catch_check` (counted from the 48 .s files).
- **Meter checks (cond 03 / SWITCH a03).** `em_read603` 0x186ED0 and `em_reada03` 0x1886F0: N == 0x30 **or** 0x60 -> `super_ck` 0x297740, 0x90 -> `super3_ck` 0x297650, anything else false. So there is **no separate level-2 test**: 0x30 and 0x60 behave the same ("can do a level-1+ super"), 0x90 = "can do a level-3 / MAX-only super". Both switch on groove 0x1E9 + 1 (tables 0x3D0A80 / 0x3D0A60), meter 0x1E2: `super_ck`: C >= 0x38, A >= 0x48 or 0x15A >= 2, P == 0xC0, S vital 0x144 <= 0x246 or 0x208, N >= 0x48, K 0x208; `super3_ck`: C == 0xA8, A never, P == 0xC0, S vital <= 0x246 and 0x208, N >= 0x48 and 0x208, K 0x208. (0x246 = S/K low-life threshold, UNVERIFIED name.) `em_super_ck` 0x297920 (used by emNN_special_ck) = `super_ck` thresholds plus a `combo_last_ck(wk, 0x142)` call; result still 1.
- **Attack word, normal path (`em_atck_read` 0x18B5E0).** Always: lever w & 0xF -> 0x206 (`lever_act`, picks command normals: chardata "Command normals"), 0x4A1 = (w & 8) != 0 (back held). Bits 11/12 (0x1800) -> special/super path above. Normal: w & 0xF0 -> 0x4B0, (w >> 8) & 3 -> 0x1F8 (`plNN_atck`: 0x1F8 != 0 = crouching normal, sets 0x1B7), bit 10 -> 0x1F9 kick, w >> 13 -> 0x142 strength (0 L, 1 M, 2 H; same fields `pl_atck_sub` 0x2713D0 fills from the pad). So e.g. 0x4500 = c.HK, 0x2404 = f+MK. 0x4B0 is read only by `em_jatck_ck` 0x190AB0: non-zero = don't start the air attack below height 0x20 (pos_y 0x42 + 0x20E); read23 forces it to 1.
- **Ops 0200/0201 = jump + air attack** (action (1,0,3,x) as before): `em_jatck_ck` (called from `pl_mv031`/`pl_mv0D0`/`pl_mv120`) fires the stored word when kind 0x49C & 3 is met: 0/1 dist 0x202 <= 0x49E, 2 after timer 0x4AA, 3 dist <= 0x49E and a height-difference check vs the opponent (abs of pos_y). Specials -> `em_special_set`, normals -> `pl_jatck_set`. Kind 0xFF00 words store 0xFF in jump direction 0x4A1 (read20 0x1865C4); "jump with no attack" remains UNVERIFIED (session 30 below).
- **Op 0223** `read23` 0x186690: same three words, but no `em_atck_read`: 0x1DC = word >> 8, 0x1F8 = low byte, 0x4A0 = kind & 0x7F, 0x4B0 = 1; kind & 0xF must be 0..3 (2: timer) else `error_to_taiki`. Script word **0x0203** (em_dump `act23`); used **39x** in 5 characters' em files (Session 55 re-count; the earlier "count 0" was wrong), 0x1DC is the punch/kick throw selector (session 30 below); interpreting this opcode as a jump-throw setup remains UNVERIFIED.
- **Op 0901** `em_read91` 0x188450: (lvl, bits): if lvl < level 0x1DD then 0x4A7 &= ~bits, i.e. the inverse of 0900. Used 68 times, always `lvl 0 bits 4` (turn off the cross-up reaction above level 0).
- **Walk ops 0100-0107** (read10-17 0x185D2C-0x1860DC; all routine (1,0,2,0) walk with 0x022 = direction, 0 forward / 1 back, = 0x4A1; em_move10-17 0x18A7B0..; each frame first `em_yoke_ck`, exit when routine 0x006 == 0, then `walk_stop_check` 0x18A710 can end it (em_move13 only calls it while walking back)):
  0100 N `walk_to<=`: if dist 0x202 > N walk forward until dist <= N (else skip); 0101 N `back_to>`: walk back until dist > N; 0102 N `walk_toward`: direction from sign(N - dist), skip when |N - dist| (+3 rounding) is under 6, stop on 0x1E0 != 0 (screen-bound contact; session 30 below) or crossing N; 0103 T / 0104 T: walk forward / back T frames (0x4AA); 0105-0107 = 0100-0102 with a second word T as a frame timeout. Usage over 48 files: walk_to<= 2,211, walk_toward(,t) 1,182, walk_to<=,t 321, back ops 105, timed walks 88; roll 982; fdash/bdash/run 0.
- **Evade block key** (`yoke_reset` 0x1848F0: `cd+0x28`[opp `0x3A4`[3]]). PLW 0x3A4 = the current frame's 4-byte hit-file entry (`char_set3`: 0x3A8 + frame+0x0A * 4). Every character's hit file has the same 6 entries: `00000000 00000001 00000002 000000ff 00010000 000100ff` (byte 1 bit 0 = `hs_char_move` move flag 0x1A309C). **Byte 3 = attack class: -1 none, 0, 1, 2**; all code except yoke_reset only tests its sign (`pl_guard_ck` 0x2720A4, `pl_guard_ck2`, `no_guard_set` 0x147880 counter-hit flag 0x15F, `em_guard_sub`, `em_yoke_ck`). Hence exactly 3 evade blocks per character. In Ryu's animation data (frame+0x0A per frame): class 1 = all hadou / fire_hadou / sp_hadou frames, class 2 = syoryu, sp_syoryu and gc00 (guard-cancel DP), class 0 = normals, senpu, everything else. These Ryu examples do not establish universal names: see the session 30 cross-character check below; use **class 0/1/2** in dumps. "Projectile" and "DP / invincible" as universal labels are UNVERIFIED.
- `tools/em_dump.py` now prints attack words (`c.HK`, `sp0:syoryu/pl00_sp0 lv0`, `super4:...`), op 50 as `super`, 0901 as `eye_disable`, walk ops by name, 0200/0201 as `jump_atk`.

### Session 30 follow-ups (read-only RE, 2026-10-25)

**Evade classes across characters.** Selection is still `yoke_reset` 0x1848F0, not a property inferred from the move name. `pl_type_set` 0x272B90..0x272B9C sets 0x3A8 to hit-file base + header[0]; `char_set3` 0x1A33EC..0x1A33FC selects the four-byte entry using frame+0x0A. The following checks used `pl_tbl_tbl` 0x3CC1B0 / `pl_hit_tbl` 0x3CC210 and the same animation labels as `framedata.py`. Offsets below are **within the character's animation file**, not ELF addresses; record ranges are zero-based, each record 20 bytes (not elapsed frames). Each selected record was tagged, including startup/recovery, until its terminal/loop flag. Hit entry 1 has class 1, entry 2 class 2, entry 3 class -1 in these four files (hit-header[0] = Ken 0x48, Terry 0x64, Guile 0x5C, Sagat 0x1E8).

| Character / label and handler address | kind/no; animation offset | Records -> hit entry / class |
|---|---|---|
| Ken hadou, `pl01_sp10` 0x1C69A0 | 2/6; +0x1898 | 0..13 -> 1 / 1 |
| Ken syoryu, `pl01_sp00` 0x1C6760 | 2/0; +0x2F14 | 0..3 -> 2 / 2; 4..9 -> 3 / -1 |
| Ken sippu, `pl01_sp90` 0x1C7AC0 | 2/37; +0x5AD4 | 0..45 -> 2 / 2 |
| Terry pwave, `pl12_sp00` 0x2031C0 | 2/2; +0x3B90 | 0..12 -> 1 / 1 |
| Terry powerg, `pl12_sp50` 0x2038C0 | 2/21; +0x4AF0 | 0..12 -> 1 / 1 |
| Terry bwolf follow-up, `pl12_sp66` 0x203D50 | 2/33; +0x5470 | 0..2 -> 1 / 1 |
| Terry rtackle, `pl12_sp20` 0x203420 | 2/11; +0x4504 | 0..8 -> 2 / 2 |
| Terry pdunk, `pl12_sp70` 0x203E60 | 2/36; +0x5518 | 0..3 -> 2 / 2 |
| Guile `pl03_sp10` 0x1CC630 | 2/8; +0x3C78 | 0..7 -> 1 / 1 |
| Guile `pl03_sp50` 0x1CCE00 | 2/20; +0x3D1C | 0..5 -> 1 / 1 |
| Guile `pl03_sp00` 0x1CC420 | 2/11; +0x3E60 | 0..7 -> 2 / 2; 8..11 -> 3 / -1 |
| Sagat `pl09_sp10` 0x1E0670 | 2/6; +0x2834 | 0..5 -> 1 / 1 |
| Sagat `pl09_sp00` 0x1E0350 | 2/0; +0x2FDC | 0..3 -> 2 / 2; 4..8 -> 3 / -1 |
| Sagat `pl09_sp30` 0x1E07F0 | 2/12; +0x2B04 | 0..6 -> 2 / 2 |

Class 1 agrees with several projectile moves but also includes the labelled Buster Wolf follow-up; class 2 includes rising attacks, Power Dunk, Tiger Knee (`pl09_sp30`), and Shippu. Therefore neither "1 = projectile" nor "2 = DP / invincible" is verified as a universal semantic label. No invincibility claim follows from these classes; preserve the numbered classes (`yoke_reset` 0x1848F0).

**0x1E0 = screen-bound contact side.** `pl_range_ck` 0x274A10 clears it at 0x274A38, clamps x (0x3E) against `scroll_work+6` minus/plus 0xA0, and stores **1 at the left bound** (0x274A8C) or **2 at the right bound** (0x274AC8). `catch_range` 0x274B80 clears both players' bytes (0x274BB8/BC) and sets the left/right player's byte at 0x274C04/0x274C4C while adjusting both positions. This is contact with the current screen limits, not proof of a fixed stage-wall flag. `em_move12` 0x18A948 exit on either nonzero side. `walk_stop_check` 0x18A710..0x18A7B8 instead tests direction: facing 0 + walk 0 -> side 1, facing nonzero + walk 0 -> side 2, facing 0 + walk nonzero -> side 2, facing nonzero + walk nonzero -> side 1; returns 1 only for contact in the walking direction. Proposed PLW name: `maybe_screen_bound_side` (name UNVERIFIED; no header edit).

**0x1DC = throw button selector.** `pl_nage_ck` 0x270BB0: input 0x4F8 bit 0x400 stores **0 (punch)** at 0x270C38 / 0x270CA8, bit 0x40 stores **1 (kick)** at 0x270C50 / 0x270CC4. `pl_nage_on` 0x270E40 uses zero/nonzero to select ground throw data 0x1B9 / 0x1BA (0x270E58..0x270E94), or air throw data 0x1BB / 0x1BC and animations 0x3A / 0x3B (0x270E9C..0x270F18). `read23` 0x18670C..0x186718 takes this selector from the attack operand's high byte and 0x1F8 from its low byte. A jump-throw interpretation of op 0223 (corrected: script word 0x0203 = em_dump `act23`, used 39x in 5 characters, Session 55) remains **UNVERIFIED**; this establishes the field, not an executed script example. Proposed name: `maybe_throw_kick` (name UNVERIFIED).

**Jump kind high byte.** `read20` 0x1865C4..0x1865C8 copies it to 0x4A1; `pl_mv037` 0x26A6F4..0x26A6F8 and `pl_mv03a` 0x26A928..0x26A92C copy that to movement direction 0x022. `em_jatck_ck` 0x190AFC / 0x190C24 tests kind low bits for attack timing. These xrefs do **not** establish 0xFF00 as an attack-suppression sentinel; that interpretation remains **UNVERIFIED**.

**Special-gate dump header.** `em_sp_ck_jmp` 0x389240 supplies 48 checker functions. `em_dump.py` follows their per-id ELF jump targets and local asm branches (including delay slots and branch-likely annulment), printing checker/table/case addresses, names, and successful-return conditions. Common predicates are ground/air (0x157), no-projectile (0x1D6), `super` = `em_super_ck` 0x297920, `super3` = `em_super3_ck` 0x297730; `never` means no successful return. Non-table Morrigan `em0e_special_ck` 0x1F3640 is traced from entry for each handler id. Extra gates stay literal: e.g. Cammy id 5 (case 0x1EACD4) checks air, movement sign, velocity sign, and height; Chang (case 0x2481C0) tests shell+0x22 < 2. `catch_check` is a result comparison, not a guessed state label (Morrigan 0x1F36B0). Unsupported patterns print **UNVERIFIED**. This is a return-gate summary, not a side-effect trace: e.g. Sakura remaps id 8 to 10 at 0x1E6C30, Morrigan remaps id 7 to 12 at 0x1F36E0, and Evil Ryu randomly remaps id 3 to 15 at 0x1F83A4. Raw expressions retain PLW offsets and MIPS shift names rather than inventing field meanings.

Validation: all 48 complete script dumps (including libraries) regenerated to gitignored `assets/em/00.txt`..`2f.txt` using `printf %02x`; zero unknown opcodes. The 48 main dump bodies are unchanged from the prior tool; 528 gate ids print without UNVERIFIED, and Ryu's 11 gates agree with the session 29 hand trace (checker 0x1C3DF0/table 0x3CEF70). These are static checks, not in-game verification.

### Session 35 follow-up: backward jump and 0223 (2026-10-25)
Correction (Session 55): 0223 is not unused; its script word is 0x0203 (em_dump `act23`), 39 uses across Honda, Mai, Bison, Chun-Li, Balrog. Reachability of those blocks UNVERIFIED.

**0xFF00 does not suppress the scripted attack in the traced jump path.** `read20` 0x1865C4..0x1865D4 splits kind into direction 0x4A1 = 0xFF and timing 0x4A0 = 0. It selects jump step 7 or 10 (0x186554..0x186570); `pl_mv03_tbl` 0x39221C/0x392228 routes those to `pl_mv037` / `pl_mv03a`. These copy direction into 0x22 and call `pl_jump_rate` (0x26A6F4..0x26A6F8, 0x26A768; 0x26A928..0x26A92C, 0x26A9A0). `pl_jump_rate` reads a **signed byte** and selects -1 at 0x270A00..0x270A08: loads four movement words from jump-data +0x20..0x2C (0x270A94..0x270AC0), then mirrors horizontal velocity/acceleration for facing (0x270AC8..0x270AE4). Thus 0xFF is the backward movement choice, not an invalid direction or skip-attack value.

`pl_mv037` resets step to 0 (0x26A6DC), whose takeoff `pl_mv030` advances to step 1 (0x269AB8..0x269ACC). `pl_mv03a` sets step 9 (0x26A910); `pl_mv039` advances to step 1 (0x26A7B8..0x26A7C8). Both takeoff paths select animation 0x14 for signed direction -1 (0x269B74..0x269B88 / 0x26A894..0x26A8A8). Table entry 0x392204 then selects `pl_mv031`: movement via `pl_jump_sub` 0x269BDC (rate integration + landing-position check, 0x273DDC..0x273DE8); while airborne the CPU branch calls `em_jatck_ck` at 0x269E70. That routine has no high-byte direction test: normal attack kind & 3 = 0 goes through distance <= operand 0x49E at 0x190C24..0x190C74 and calls `pl_jatck_set`; special attacks use the equivalent distance gate and `em_special_set` at 0x190AFC..0x190B50. `pl_jatck_set` 0x271310..0x2713C8 also has no direction veto. This supplies a static counterexample to unconditional suppression: kind 0xFF00, normal operand, passing height/distance gates reaches the attack setter. It does not prove an attack occurs in every shipped script: Ryu's dumped `atk=0x0000 kind=0xff00 t=0` requires distance <= 0 (gate 0x190C60..0x190C6C), so often never fires. Actual runtime reachability/frequency remains **UNVERIFIED**. Do not conflate a restrictive distance operand with a direction sentinel.

**0223 prepares throw fields, but an implemented jump-throw execution path is not established.** `read23` 0x18669C..0x1866C4 sets AI action group 2, action 0, movement (1,0,3,7), and height gate 0x4B0 = 1. It reads three operands, splits the first into throw selector 0x1DC / 0x1F8 (0x18670C..0x186718), splits direction/timing (0x18671C..0x186730), and loads timer for low nibble 2 (0x186734..0x186774). Unlike `read20`, it does not initialise normal-attack fields through `em_atck_read` (compare 0x1865B0..0x1865B8). However, the same table/step chain above reaches `em_jatck_ck`, which chooses special vs normal from operand bits 0x1800 (0x190AEC..0x190AF4), not opcode 0x0223, and calls attack setters rather than throw setters. `em_move2` 0x18AF30..0x18AF54 merely waits for movement state 0x6 to become zero, then exits; it adds no throw attempt. The CPU airborne branch at 0x269E70..0x269EB0 contains only attack, delta and animation checks; human throw checks are on the other branch (0x269DB0..0x269DD8).

Contrast the explicit throw implementation `em_readb`: the same selector unpack at 0x1891B4..0x1891CC is followed immediately by `pl_nage_on`, then on success `pl_nage_set` (0x1891C8..0x1891E8). No equivalent call was found on the traced 0223 chain. Conclusion: throw-flavoured setup is verified; intended jump-throw opcode, abandoned implementation, and successful jump throw are **UNVERIFIED**, not synonyms for a working feature. The prior 48-file zero-use finding remains the session-29/30 static dump result; no fabricated execution example was added.

Validation: read-only asm/source/table cross-check, including branch delay slots and signed direction loads; no src/, PLW, tool or disc-derived files changed. Documentation claims above cite executable/table addresses; no runtime test performed.

### Proposed PLW names (not applied; all UNVERIFIED)
0x490 `em_init` (mode reset done), 0x491 `em_read_done`, 0x492 `em_act_grp`, 0x493 `em_act_no`, 0x494 `em_mode` (0 wait, 1 attack, 2 evade, 3 reaction), 0x495 `em_tier` (time/vital tier 0..3), 0x496 `em_first_word`, 0x498 `em_op`, 0x49A/0x49C/0x49E `em_arg0..2`, 0x4A1 `em_walk_dir`?, 0x4A3 `em_roll_col`, 0x4A5 `em_if_depth`, 0x4A7 `em_eye_flags`, 0x4A8 `em_resume_word`, 0x4AA `em_timer` (reaction/wait frames), 0x4AC `em_eye_kind`, 0x4AD `em_script_no`, 0x4B1 `em_no_yoke`, 0x4B2 `em_sw_depth`, 0x4B4/0x4B8/0x4BC/0x4C0 `em_ptr_taiki/atck/yoke/eye`, 0x4C4 `em_ptr`, 0x4C8 `em_taiki_top`, 0x1DD `em_level`, 0x202 `target_dist` (from `target_dist` 0x268520).

### Script dump (`tools/em_dump.py CH`, session 26)
- em file = AFS entry `em_tbl_tbl`[ch] (0x3CC270, 48 u16 file numbers), loaded at slot base + 0x167000 (cd+0x1C, `load_tex_player`). Header 8 u32 offsets -> cd+0x20..0x3C: [0] wait (4 tier offsets), [1] attack (4 tier blocks), [2] evade blocks, [3] reaction (4 kinds), [4] evade chance table (u32 bitmask per level, `em_yoke_ck`), [5] library, [6] attack alt (char 0x16 only), [7] unused (0). Offsets inside each table are relative to that table. Attack/evade block = 96 roll bytes (columns 0x00/0x20/0x40 = 0x4A3) + u32 script offsets at +0x60.
- Every script starts with a header word (-> 0x496: the `enemy_reset` mode 0/1/2), then opcodes; library scripts have no header and end with 0C01. Operand counts come from the skip-scanner tables (`em_if_read*_tbl`, `es_read60_tbl`); all 48 characters parse with no unknown opcode or overrun (output is disc-derived: `assets/em/NN.txt`, gitignored).
- Usage over all characters: IF dist 6.2k, IF rnd 6.4k, opp air 2.2k, meter 1.1k (0x30 818 / 0x60 154 / 0x90 168; checks at 0x186ED0: first two super_ck, last super3_ck), level 744 (difficulty ladders in the library: `IF level<=4 / rnd<=2/32 ... level<=8 / rnd<=4/32 ...`), own state 699, opp jump fwd 539, opp down 491. The SELECT ops (0A00-0A04) are never used. `eye_enable` (op 0900) mostly `lvl<16/20 bits=4` (cross-up reaction above level 16/20) and `bits=0xFFFF` (all reactions).
- Attack words (`em_atck_read`): bit 11/12 set = special/super, id = (w >> 4) & 0x3F (-> PLW 0x200, the `plNN_sp_tbl` special id), bit 10 -> 0x1F9, strength = w >> 13 (-> 0x142); otherwise a normal: lever = w & 0xF (-> 0x206), buttons w & 0xF0 (-> 0x4B0), (w >> 8) & 3 -> 0x1F8, w >> 13 -> 0x142. Check: Ryu's reaction scripts answer a jumping opponent with `special 0x0800` = special 0 (Shoryuken), L.
- Ryu (0x00) as a sample: wait tiers walk (`move12 dist`) with `react_wait` (the level-scaled `hansya` delay) between steps and `MAYBE_ATTACK` (op 71, `atck_ritu` roll); attack block 0 rolls scripts 0-3 (col 0), 0-6 (col 0x20), 7-11 (col 0x40, a separate set); reaction kind 0 (close super/attack): vs air 50% normal / 50% Shoryuken, else pokes or a distance-gated fireball; evade chance by level 3/32 at 0 .. 32/32 from 26.

### Session 39 follow-up: outer dispatchers and stale attack fields (2026-10-25)

**No additional standard CPU throw entry found in the wider static caller audit.** An original-ELF scan of every defined, nonempty STT_FUNC, checking aligned MIPS `j`/`jal` targets, finds `pl_nage_on` 0x270E40 called only by `em_readb` (0x1891C8), `pl_nage_ck` (0x270C60/0x270CD4), and `block_nage_ck` (0x270DAC/0x270E1C). Both checkers reject nonzero CPU byte 0x549 before input decoding: 0x270BB8..0x270BF4 and 0x270D08..0x270D44 respectively; the zero return is set in the branch delay slot at 0x270BC0 / 0x270D10. Every direct caller of `pl_nage_set` 0x270F40 other than `em_readb` first checks one of these two checkers for return 1. This includes Morrigan's `rate0e_run1/2/3` (checker/setter pairs 0x1F5FA0/0x1F5FE0, 0x1F61EC/0x1F622C, 0x1F6380/0x1F63BC), landing/recovery checks such as `pl_mv031` 0x269C70/0x269C84 and `pl_move1_exit` 0x26F540/0x26F554, and the buffered `pl_mv0D0` pairs 0x26BF14/0x26BF28, 0x26C0F8/0x26C10C. Thus landing or a different ordinary movement dispatcher does not bypass the CPU rejection while 0x549 stays nonzero.

No aligned word in file-backed data 0x37C780..0x3F1EFF equals the entry address of any of those four throw functions. This rules out a literal pointer to those entries in that range, **not** computed targets, interior-entry calls, runtime-written pointers, or separate character command-grab implementations. Those broader possibilities and runtime reachability remain **UNVERIFIED**. The conclusion concerns the standard throw initiation functions, not every function whose name contains `nage`.

**Outer dispatch does not reinterpret action group 2 as a throw.** `pl_move_2` 0x267C00..0x267C60 selects CPU `em_eye_ck`/`em_eye_set` before the movement table; `em_eye_set` 0x184F40 resets AI state bytes and calls `enemy_read`. The four `enemy_read` modes ultimately call the same `em_read`/`em_move` pair (0x184608/0x184614, 0x184718/0x184724, 0x1848C0/0x1848CC, 0x184A60/0x184A6C). A reaction script can therefore select explicit `em_readb` independently; that is a new script action, not evidence that 0223 throws. `em_move` 0x18A090 indexes 0x3899D0 by group 0x492, whose entry 0x3899D8 is still `em_move2` 0x18AF30. The movement side `pl_move0` 0x268720 calls `enemy_read`, then 0x268758..0x268774 dispatches movement 0x6 through `pl_move0_tbl`; entry 0x39218C is `pl_mv03` 0x269A60. Its step table is indexed solely by 0x7 (0x269A64..0x269A80). No opcode/throw-selector test was found in these dispatchers; the established 7 -> 0 -> 1 jump chain from session 35 remains applicable unless another action changes the state.

**Field audit: `read23` is not an alternate normal-attack decoder.** Compare stores at 0x1866C4..0x186774 with `em_atck_read` 0x18B5E0..0x18B690:

| PLW offset | After `read23` | Decoder it skips / consequence |
|---|---|---|
| 0x49A / 0x49C / 0x49E | Fresh three operands (0x1866D8/0x1866EC/0x186700) | `em_jatck_ck` still selects normal/special from fresh 0x49A bits 0x1800 at 0x190AEC..0x190AF4. |
| 0x1DC / 0x1F8 | High / full low byte of operand 1 (0x186710/0x186718) | 0x1F8 is overwritten, **not stale**, and is not masked to the ordinary decoder's two crouch bits (0x18B650..0x18B660). |
| 0x4A1 / 0x4A0 / 0x4B0 | Direction / timing / forced height gate 1 (0x186724/0x186730/0x1866C4) | These are fresh; 0x4AA is loaded only for kind low nibble 2 (0x18676C..0x186774). |
| 0x1F9 / 0x142 | Not written by `read23` | Kick / strength stores normally at 0x18B674/0x18B688 are skipped. Inherited values can select the subsequent air normal. |
| 0x206 | Not written by `read23` | Lever store 0x18B5E8 skipped; relevant to character-specific normal selection. |
| 0x200 | Not written by `read23` | Special-id store 0x18B618 skipped. If fresh operand bits select special/super, `em_special_set` calls `em_special_ck` without decoding a new id (0x18B848/0x18B874); do not describe it as a freshly decoded special. |

`pl_jatck_set` calls `cancel_time_set`, then `pl_atck_sub`, then the 48-entry character setter table 0x392AB0..0x392B6C (0x271358, 0x271390, 0x27139C..0x2713B8). Crucially `pl_atck_sub` branches straight to its epilogue for nonzero 0x549 (0x2713D8..0x2713E0 -> 0x271540): **CPU kick/strength are not repaired from pad or buffered buttons here**. `cancel_time_set` 0x299180..0x299198 only conditionally sets 0x1CD = 2, not those attack fields. Ryu's setter consumes inherited 0x1F9 / 0x142 at 0x1C35EC/0x1C35F8 (and the other direction branch at 0x1C36C8/0x1C36D4). Morrigan additionally consumes 0x206 bit 1 at 0x1F2C30..0x1F2C34, alongside strength/kick at 0x1F2C14/0x1F2C24. Thus stale lever is not merely a hypothetical unused field. Do not generalise the exact move chosen to all characters.

A conditional static example: initialise via normal decoder word 0x4500 (kick 1, strength 2; stores 0x18B674/0x18B688), then run `read23` with first word 0x0100 and kind 0. It sets throw selector 1 and 0x1F8 = 0, but does not reset kick/strength. **If** the CPU remains on the traced path, those values survive intervening updates, and height/distance gates pass, `em_jatck_ck` takes the normal branch and Ryu's setter selects the inherited heavy kick, not a standard throw (0x190C60..0x190C80; Ryu 0x1C3660..0x1C36B8 / 0x1C373C..0x1C3794). This is a dataflow counterexample to fresh decoding; an actual synthetic execution, field lifetime across every intervening callback, and an in-game 0223 throw remain **UNVERIFIED**.

Validation: original ELF direct-target and aligned data-pointer scans; jump tables read from original ELF; instruction bytes in the principal traced asm files compared against the ELF; branch/delay-slot review; `coverage.py --check`, `git diff --check`, and `tools/check_commit.sh`. Scratch audit scripts/results remain ignored in `try/session39_*`. No src/, PLW, tool, or extracted-data edits committed; no runtime test.

### Session 44 (resumes s43): synthetic traces of attack words and reaction replacement (2026-10-25)
Tool: `tools/ee_interp.py` (bounded scalar interpreter over the original ELF; not an emulator). Synthetic PLW W: char 0x001 = 0 (Ryu) or 14, CPU flag 0x549 = 1, pos_y 0x42 = 80, dist 0x202 = 10, `cd` 0x0A0 = W+0x2000 with `cd+0x2C` -> one reaction offset 0x20. **Stubs** (results depend on them): `pl_char_set`, `pl_char_move`, `pl_jump_rate`, `pl_jump_sd`, `ef_jmp_set`, `pl_atck_nml` are no-ops; reaction run also stubs `em_move` 0x18A090 (no action executed), forces `pl_nage_on` 0x270E40 to return 0, and points `Sys` 0x3F2570 at zeroed memory. The opponent, hit chain, Rnd and frame loop are not modelled. Scenario scripts: try/session43_*.py (ignored); outputs reproduce byte-identically.

**Attack-word fields (em_atck_read 0x18B5E0, then op 0223).** Priors 0x0000/0x2000/0x4500/0x4502 give (0x1F9 kick, 0x142 strength, 0x206 lever, 0x1F8 crouch) = (0,0,0,0)/(0,1,0,0)/(1,2,0,1)/(1,2,2,1), matching the session-29 decode. Then `read23` 0x186690 with operands 0x0100,0,100: 0x4B0 = 1 (0x1866C4), 0x1DC = 1 (0x186710), 0x1F8 = 0 (0x186718), 0x49A/0x49C/0x49E, 0x492 = 2 / 0x493 = 0 (0x18669C/0x1866A4), routine (1,0,3,7). **0x1F9, 0x142 and 0x206 are not written** by read23, so they keep the previous attack word (confirms the session-39 static claim as a dataflow fact under these stubs).
- After `pl_mv037` + 2x `pl_mv030`, `em_jatck_ck` 0x190AB0 returned 1 in all 8 runs and reached `pl_atck_nml` 0x298D90 with animation a1 = 18 / 19 / 23 / 23 for priors 0/0x2000/0x4500/0x4502 (Ryu), i.e. **air normal = 18 + strength 0x142 + 3 * kick 0x1F9** from the stale fields, lever ignored (UNVERIFIED as a general formula; derived from 4 points). Char 14 prior 0x4502 instead used `pl0e_jatck_set` (a1 = 0x1E at 0x1F2C58) and wrote 0x1F8 = 2 (0x1F2C68).
- 0x4B0 = 1 makes em_jatck_ck require height > 0x20 (pos_y 0x42 + 0x20E); with pos_y 80 the gate passed. No throw call occurred (no pl_nage_* in the call list), consistent with session 35: 0223 (corrected: script word 0x0203 = em_dump `act23`, used 39x in 5 characters, Session 55) becomes an ordinary jump-attack carrying stale kick/strength.
- `pl_atck_ck` 0x270FD0 was not reached on this path (not in any call list); its relation to 0x142 is not tested here.

**Reaction replacement (`em_eye_set` 0x184F40).** Code: 0x494 = 3, clear 0x490..0x493 (0x184F44..0x184F58), tail `j enemy_read` 0x184F54 -> `em_eye` 0x1849B0 (same frame). em_eye: `em_dmm` = 1 iff routine (1,0,7) and 0x200 == 0 (0x1849BC..0x1849F8; meaning UNVERIFIED); 0x490 0->1 runs `eye_reset` 0x184A90; 0x491 0->1 copies 0x4C0 -> 0x4C4 and runs `em_read` (0x184A58..0x184A60); then `em_move` every frame. `eye_reset`: 0x4B1 = 0 (evade re-enabled, 0x184A9C), 0x4AD = kind 0x4AC, script = `cd+0x2C` + offsets[kind]; **first word = header -> 0x496** (enemy_reset kind: 0 em_reset0 / 1 resume wait / 2 random), pointer past it -> 0x4C0; IF depth 0x4A5 = 0 and SWITCH depth 0x4B2 = 0 (0x184AF8/0x184AFC). So a reaction script fully replaces the current attack/wait script: the old pointer (0x1001008 in the run) is dropped, the new one is RT+0x22, and its first opcode runs in the same frame.
- "0x203" / "0xB00" are simply the first opcode of the synthetic reaction script (after header 0), not reaction kinds. Run 1 (`0203 0000 0000 0064`): 0x498 = 0x0203 (0x18508C), read23 as above, pointer -> +0x2A (0x1850D8, written back to 0x4C0 at 0x185138).
- Run 2 (`0B00 0100`): `em_readb` 0x189160. Sub-op must be 0 (else `error_to_taiki` code 0x17, 0x189184). Word -> 0x49A; 0x1DC = word >> 8 (throw button: 1 = kick), 0x1F8 = low byte; `pl_nage_on`. **Success** (not run): 0x492 = 7, 0x493 = 0, `pl_nage_set` (0x1891D8..0x1891E4). **Failure** (forced): falls back to a normal attack: 0x492 = 3 / 0x493 = 0, routine (1,0,5,0), `cancel_time_set`, 0x1AF = 1, dir 0xA4 = opp_dir 0x1B6, 0x153 = 0, **lever 0x206 = 8, 0x4A1 = 1 (back held), strength 0x142 = 1 (M)**, 0x1F9 = word >> 8, 0x1F8 = low byte (0x1891F8..0x189254). Observed: 0x206 2 -> 8, 0x142 2 -> 1, 0x1F9 1, 0x1F8 0, pointer -> +0x26. So a CPU throw out of range becomes back + medium punch/kick (the same fallback a human gets is UNVERIFIED; not compared here).

Remaining (not done this session): cond 03 meter levels are already settled statically (session 29: 0x30 = 0x60 -> super_ck, 0x90 -> super3_ck); runtime check of super_ck thresholds, yoke_reset by real opp 0x3A4[3], ops 0x91/0x23 in-game, and read10-17 walk timing remain unrun in the interpreter.

### Session 48: interpreter runs of evade, throw success and walk ops (2026-10-25)
Tool: `tools/ee_interp.py` (now also xori, sllv/srlv/srav, bltzl/bgezl/blezl/bgtzl; the session-44 default output is byte-identical, md5 bb84936a...). Scenario scripts try/session48_yoke.py, session48_nage.py, session48_walk.py (ignored scratch; JSON reproduces byte-identically). Same synthetic PLW W as session 44. Common stubs: `pl_char_set`, `pl_char_move`, `pl_jump_rate`, `pl_jump_sd`, `ef_jmp_set`, `pl_atck_nml` no-ops; routine 0x006 therefore never ends by itself; no frame loop, collision or real opponent.

**Evade (`em_yoke_ck` 0x18B2C0, `yoke_reset` 0x1848F0).** Extra stubs: `Rnd` 0x19F780 returns scripted values; `em_move` 0x18A090 no-op in the em_yoke_set run. Opponent = synthetic PLW at wk->0x3B0 with 0x3A4 -> a hit entry whose byte 3 is set; synthetic em evade table at cd+0x28 (3 blocks, 96 roll bytes + offsets at +0x60).
- Gate order as coded: 0x4B1 != 0 -> 0 (0x18B2C8); opp 0x1D6 == 0 and opp 0x1AF == 0 -> 0 (0x18B2DC..0x18B2F4); opp class byte < 0 -> 0 (0x18B304); `eye_routine_ck` 0x184D50 on **the CPU's own PLW** (a0 unchanged) -> 0 unless own routine is (1,0,x) with x in {0,1,2,4,6} or x >= 0x14 (x = 3, 5, 7..0x13 rejected; run over x = 0..0x1F); then `kakuritu_sub` 0x18B370 = bit (Rnd & 0x1F) of u32 cd+0x30[level 0x1DD] (roll 32 -> bit 0; mask 1 passes rolls 0/32 only). Classes 0, 1 and 2 pass identically: the class only selects the block. Since walk routine (1,0,2) passes, every walk tick (em_move10-17) can switch to evade.
- `yoke_reset`: 0x4B1 = 0 (0x184908); block = cd+0x28 + offs[class] (0x184914..0x18492C); script no. 0x4AD = signed roll byte[0x4A3 column + (Rnd & 0x1F)] (0x184930..0x184948); header word -> 0x496 (0x184980); pointer past it -> 0x4BC (0x18498C); 0x4A5 = 0x4B2 = 0. Observed for class 0/1/2 x column 0/0x20/0x40 x roll 0/1/3/31: exactly the synthetic table entries (36/36). Class -1 would index offs[-1] (word before the table): unreachable via em_yoke_ck because of the sign gate at 0x18B304 (other callers not audited).
- `em_yoke_set` 0x18B350 -> mode 0x494 = 2 -> `em_yoke` 0x184810 the same frame: 0x490 0->1 runs yoke_reset, 0x491 0->1 copies 0x4BC -> 0x4C4 (0x1848C4) and runs `em_read` (first evade-script op executed, pointer written back to 0x4BC at 0x185130), then em_move. One Rnd call per yoke_ck and one per yoke_reset.

**Throw success (`em_readb` 0x189160).** Extra stubs: `pl_nage_on` 0x270E40 **forced to return 1** (its range/state checks not run), `super_add` 0x14C590, `pl_move2` 0x26F980, `nage_nando` 0x199FB0, `em_move` no-op; `pl_nage_set` 0x270F40 runs for real. Words 0x0100/0x0001/0x0000 x 0x157 = 0/1, prior attack word 0x4502.
- em_readb: 0x49A = word, 0x1DC = word >> 8, 0x1F8 = low byte, then 0x492 = 7, 0x493 = 0 (0x1891DC/0x1891E8), pl_nage_set; em_move is entered the same frame with group 7.
- pl_nage_set: `pl_action_flag`[0x548] = 1 (0x270F60); routine (1,2,0,0) (0x270F64..0x270F70); dir 0xA4 = opp_dir 0x1B6 (0x270F84); 0x28 = 0 (0x270F88); 0x60 = 1.0f (0x270F90); `super_add(wk, 5)`; **0x1F8 is overwritten**: 0x157 == 0 -> 0x1F8 = 0 (0x270FA4), else 0x1F8 = 1 and `pl_move2` (0x270FAC/0x270FB0); then `nage_nando`. So the script's low byte only survives in 0x49A; 0x1DC (throw button) survives.
- Unlike the failure path (session 44) 0x206, 0x142 and 0x1F9 are **not written** on success: they keep the stale attack word (observed 0x206 = 2, 0x142 = 2, 0x1F9 = 1). Whether the throw code reads them is UNVERIFIED.

**Walk ops 0100-0107 per tick.** Extra stubs: `em_move_exit` 0x18B2B0 and `next_read` 0x185150 hooked as event markers; opp 0x1D6 = 0x1AF = 0 (no evade). Each tick: 0x202 += step (scripted distance), then `em_move` (real dispatch through `em_move1` 0x18A6F0). Pointer advance: 4 bytes for 0100-0104, 6 for 0105-0107. All set routine (1,0,2,0) and 0x493 = op & 7.
- 0100 N: skipped (next_read) iff dist <= N; exits on the tick dist <= N (100 -> 40 by -10: tick 6). No timer, so with constant dist > N it never ends by itself.
- 0101 N: back (0x22 = 0x4A1 = 1); skipped iff dist > N; exits when dist > N (30 -> 70 by +10: tick 4; dist == N is not an exit). **No timer**: dist 20/60 constant ran 40 ticks without exit.
- 0102 N: direction 0 if dist > N else 1 (0x185EB0..0x185ED4); skipped iff |N - dist| < 3; exits on reaching N (100 -> 40: tick 6; 30 -> 60: tick 3).
- 0103 T / 0104 T: 0x4AA = T, 0x49A not written (stale); distance ignored; exit on the tick 0x4AA reaches 0, i.e. tick T (T = 40: tick 40). 0x4AA is cleared at exit.
- 0105-0107 N T: as 0100-0102 plus 0x4AA = T; exit on whichever comes first (T = 5: tick 5; T = 30: distance at tick 6/4/3).
- `walk_stop_check` 0x18A710 truth table (0xA4, 0x22, 0x1E0 -> result) matches session 30: returns 1 for (0,0,1), (0,1,2), (1,0,2), (1,1,1) only. End-to-end with 0x1E0 set in the walking direction: 0100, 0101, 0102, 0104 exit on tick 1; **0103 does not** (em_move13 calls walk_stop_check only if 0x22 != 0 at 0x18AA74, and read13 sets 0x22 = 0 at 0x185F34), so a timed forward walk keeps walking into the screen bound until T expires (under these stubs; real position clamping not modelled).

### Session 49: pl_nage_on gates, super thresholds, stale lever in throws (2026-10-25)
Tool: `tools/ee_interp.py` (now also `addi`, no overflow trap modelled; session-44 default output byte-identical, md5 bb84936a...). Scenario scripts try/session49_nage_on.py, session49_super.py, session49_stale.py (ignored scratch). Synthetic own PLW W, opponent PLW O at W+0x8000 (wk->0x3B0), own throw-range table (wk->0x170), opp box table (opp->0x16C) and box selector (opp->0x178 byte 4) synthetic; Sys (0x3F2570) -> zeroed block. Stubs: `pl_char_set`, `ok_catch` 0x2967C0 no-op (logged); session-48 stubs for the em_readb runs.

**`pl_nage_on` 0x270E40 run for real** (with `catch_check` 0x296290, `catch_ck_0` 0x296550, `nage_range_ck` 0x2965F0, `jp_catch_check` 0x2960A0, `jp_catch_ck0` 0x296170, `catch_ck_1` 0x2965A0, `jp_nage_range_ck` 0x2966A0). 35 scenarios + edges; every gate below flipped the result as predicted.
- Own airborne 0x157 selects ground/air (0x270E4C); button 0x1DC selects the throw-range id: ground 0x1B9 punch / 0x1BA kick (0x270E64/0x270E80), air 0x1BB / 0x1BC (0x270EA8/0x270EE8). Id 0 -> no throw (character has no such throw).
- Opponent rejects (ground `catch_check` 0x2962A0..0x2962F0; air `jp_catch_ck0` 0x296178..0x2961BC, same list): opp 0x190 != 0, 0x141 != 0, 0x140 != 0, 0x255 != 0, 0x15E != 0, Sys+0x13E != 0; ground also needs opp 0x157 == 0 (0x2962DC); air needs opp 0x157 != 0 (`jp_catch_check` 0x2960B0). Names of 0x140/0x141/0x190/0x255/0x15E as throw-protection timers UNVERIFIED (only their gate role is shown).
- Opponent state (0x296304..0x2963AC, mirrored at 0x2961D0..0x296278): routine (1,0,x) or (1,2,x) -> range check; else 0x1A2 != 0 -> range check; else routine (1,1,x): opp 0x186 == 6 -> range check, otherwise needs own 0x15A != 0 (custom combo) and opp 0x187 != -1; anything else (routine 0, 2, (1,3), (1,4)) -> 0. Observed (1,1)=0, (1,2)=1, (1,3)=0, (0,0)=0, (2,0)=0, (2,0)+1A2=1, (1,1)+186=6 =1, (1,1)+15A=1, (1,1)+15A+187=-1 =0.
- Range (`nage_range_ck`): own entry = wk->0x170 + 32*id {x_off +0, range +4}; opp box = opp->0x16C + 8*(byte 4 of *opp->0x178) {x_off +0, width +4}; box index 0 -> 0 (0x296568). Offsets are negated when the owner's 0xA4 is set. Success iff |(opp 0x3E + opp_off) - (own 0x3E + own_off)| <= range + width, **inclusive**: own x 100, off 10, range 20, opp off 5 mirrored, width 30 -> opp x 65..165 pass, 64/166 fail. Air (`jp_nage_range_ck`) additionally needs |(opp 0x42 + box +2) - (own 0x42 + entry +2)| <= entry +6 + box +6 (edge 20 passes, 21 fails at 10+10).
- The ground branch returns without side effects (no `pl_char_set`/`ok_catch`); the air branch calls `pl_char_set(wk, 0, 0x3A / 0x3B)` and `ok_catch` (0x270EC8..0x270EDC / 0x270F08..0x270F18) before returning 1.

**super_ck / super3_ck at runtime** (meter 0x1E2 swept 0..0xC0, life 0x144 vs 0x246, MAX 0x208, CC 0x15A; groove 0x1E9 -1..5). All match the session-29 static table: super_ck none never; C >= 56; A >= 72 or 0x15A >= 2 (1 fails); P == 192; S 0x144 <= 0x246 (equal passes, +1 fails) or MAX; N >= 72; K MAX. super3_ck: C == 168; A never; P == 192; S low life AND MAX; N >= 72 AND MAX (0x47+MAX fails, 0x48+MAX passes); K MAX. `em_read603` 0x186EC0 with N read through `a0_read` (global `a0` 0x3F2078): N = 0x30/0x60 -> super_ck, 0x90 -> super3_ck, 0x2F/0x31/0x48/0xC0 -> false (C groove, meter 0x38 and 0xA8). True -> `next_read`, false -> `em_read61` (hooked).

**Stale attack fields in the throw path.** Static: pl_nage_set callees (`super_add` 0x14C590 + `pl_gauge_max_sd`/`pl_n_stock_sd`, `pl_move2` 0x26F980 + `pl_range_ck`/`pl_screen_ck`, `nage_nando` 0x199FB0 + `nando_check_ck`/`training_nando_check`/`nando_calc`) read none of 0x206/0x142/0x1F9. Over all functions named *nage*/*catch* (asm + C): 0x206 is read only by `pl02_nage_int` 0x1CAFD4 (Chun-Li, bit 8) and `pl04_nage_int` 0x1D109C (Zangief, bit 4); 0x142 only by `ok_catch` 0x296808 (copied to `keep_pw` 0x3F24F0, air throws) and `super_nando`; 0x1F9 by none. `pl_lever_set` 0x2673B0 returns immediately for 0x549 != 0 (0x2673BC), so for the CPU nothing refreshes 0x206 from the pad.
- Run (em_eye_set -> em_readb success with real pl_nage_on/pl_nage_set, then the character's nage_int called directly; priors 0x0000/0x2404/0x4502/0x2408/0x000C, button 0/1, ground/air): **Zangief** punch throw: stale lever bit 4 (priors 0x2404, 0x000C) -> `pl_char_set(2, 0x2C)`, 0x20 = 1, dir kept; otherwise anim 0x2D with dir ^= 1 (0x20 = 0). Kick throw: 0x2E regardless. Same on the air path (0x1F8 = 1). **Chun-Li** air throw (0x1F8 = 1): stale bit 8 (priors 0x2408, 0x000C) flips 0xA4 0 -> 1; anim (2,1) either way. Ground Chun-Li (0x1F8 = 0) ignores the lever: anim 0 punch / 3 kick.
- So a CPU throw issued by a `0B00` script op chooses Zangief's throw variant / Chun-Li's air-throw direction from **the lever of the previous attack word** (or 8 if an earlier em_readb failed). Conditional on stubs (ok_catch, pl_char_set, nando/super/move2 no-ops) and on the nage_int being reached through `pl04_nage`/`pl02_nage` step 0 (`plNN_nage_tbl`[step], src/pl04.c:1445, src/pl02.c:808); the frame loop between pl_nage_set and nage_int is not run. Whether real scripts issue air `0B00` throws or such lever priors in practice is UNVERIFIED. 0x142 reaches `keep_pw` via ok_catch (stubbed; its consumer not audited).

### Session 50: keep_pw consumers, 0x142 is dead in throws (2026-10-25)
Static only (asm grep of `keep_pw` 0x3F24F0 incl. `%gp_rel(keep_pw + N)`; src/include have no hits). No ee_interp run: no consumer of byte 3 exists.
- **Writer**: `ok_catch` 0x2967C0 only. It snapshots the **opponent** (s0 = wk->0x3B0, 0x2967D0), not the thrower: keep_pw[0..2] = opp routine bytes 5/6/7 (0x2967F4..0x29680C), [3] = opp 0x142 (0x296808), [4] = opp->0xB8 byte 9 (0x296818), [5] = opp 0x18E, zeroed just before (0x2967D8), so 0. If opp byte 5 is 1 or 3, it copies `keep_p1` 0x3F1FC8 / `keep_p2` 0x3F1FC0 instead (choice by opp 0x548, 0x29682C..0x296854). Session 49's "stale 0x142" therefore lands here only as the defender's 0x142, not the CPU thrower's.
- **Readers** (4, all identical `addiu a2, gp, %gp_rel(keep_pw)` + `jal gp_at_checker`): `catch_out` 0x296AF4, `catch_out2` 0x296D18, `catch_dm_calc` 0x296EB4, `catch_dm_calc3` 0x2971E8. Same role as keep_p1/keep_p2 in `hit_checker` (src/dm.c:208).
- `gp_at_checker` 0x146980 does not touch a2 itself; it reaches `gp_at_sub` 0x146AA0 -> `gp_at_calc` 0x146D90 (reads keep bytes 0, 1, 4, 5; writes 0..5 when opp 0x1A2/0x1A1 set) and `gp_fko_sub` 0x146CC0 -> `gp_fko_calc` 0x146FB0 (reads bytes 1, 2, 4). `gp_dm_sub` 0x146BB0 gets the defender PLW in a2, not keep. Results go to `judge_mark_add` / `fko_mark_add` -> `pl_gp_calc` / `bonus_gp_calc` (score/judge marks; "gp" = grade/score points UNVERIFIED).
- **Byte 3 (0x142) is written but never read** by any keep consumer (keep_p1/p2/pw). So 0x142 does not change air-throw damage or behaviour through keep_pw; keep_pw only feeds the judge/score path. Air-throw damage stays with catch_dm_calc's own reads (not audited here). Remaining 0x142 reader in the throw family: `super_nando` (session 49), not followed.
- **0B00 ops in the Zangief (0x04) and Chun-Li (0x02) CPU scripts** (`python3 tools/em_dump.py 4` / `2`, scanned by try/s50_throws.py; "previous attack word" = the nearest earlier `attack`/`attack_c` line in the same dump section, i.e. listing order, not a traced execution path: UNVERIFIED). `throw?` lines (op 0x0A) are a different op and are excluded.
  - Zangief: 13 ops. Punch `0x0000` in attack scripts 0/1/2/3 script 0 and script 9, reaction kinds 0/1/3, lib 0; kick `0x0100` once (lib 0). Previous attack word: `0x2100` (attack 0..3 script 9), `0x2000` (reaction 0/1), none in the section for the other 7 (section start or only `special` ops before).
  - Chun-Li: 2 ops, both lib 4 (punch `0x0000`, kick `0x0100`), no attack word before them in the section.
  - **No air 0B00** (low byte 1) in either character. So Chun-Li's stale-lever air-throw direction (session 49) is not reachable from her scripts' 0B00 ops; her ground throw ignores the lever.
  - Every in-section previous word has lever (low byte) 0, so no bit 4: Zangief's punch throw takes the default variant (anim 0x2D, dir ^= 1, session 49) unless lever bit 4 is left from an earlier script, a special op, or something outside the section. Whether special ops write 0x206 is UNVERIFIED.
- **`super_nando` 0x19A010**: its only caller is `pl_super_set` (asm jal). It sets 0x197 = 1 and, when `nando_check_ck` == 0, calls `nando_calc((s16)(0x142 + 3))` (0x19A030..0x19A03C), which is the "super +3+level" difficulty step above. Super path, not throws.
- **Air-throw damage (`catch_dm_calc` 0x296DE0, `catch_dm_calc3` 0x297120)**: the inputs are the thrower's throw table entry `wk->0x170 + 32*a1` (0x296DF4..0x296DFC; same table and stride as the `nage_range_ck` entry), bytes +0x8 (low 7 bits gate dm_cnt_calc), +0xD (-> opp 0x187), +0xF (`pl_hit_tbl_sd`), +0x13, +0x1B (`cam_shake_set`). Then `dm_cnt_calc`, `damage_point_set` (catch_dm_calc only), `calc_main` (src/dm.c:1138), `score_set`, `pl_die1_sd`. None of these or their callees (`atck_calc`, `def_calc`, `kezuri_calc`, `total_calc`, `at_shl_ck`, `calc_die_set` -> `dm_calc_die`, `super_calc`, `sp_gauge_up_sub`, `combo_nando`, `na_check`) reads 0x142, 0x206 or 0x1F9 (asm offset grep + C field/offset grep, src/dm.c:1138..1600). So **stale 0x142/0x206/0x1F9 do not change throw damage**; the stale lever only affects the throw variant/direction in the `plNN_nage_int` handlers (session 49).

### Session 53: writers of lever 0x206 on the CPU path (2026-10-25)
Static only (asm grep of `sh/sb ..., 0x206(` over asm/nonmatchings, plus C `lever_act =` / `M2C_FIELD(..., 0x206)` stores in src/). No ee_interp run: the only extra writer found is not reachable from shipped scripts (below).
- **All 0x206 stores** (13 in asm + 2 in C): `em_atck_read` 0x18B5E0 (attack word low byte, session 44); `em_readb` 0x189160 failure path (8, session 44); `read1b` 0x186300 store at 0x1863BC and `read1c` 0x1863F0 store at 0x186478 (src/em_184520.c:347): **0x206 = 4**; `em_move19` 0x18ADB0 / `em_move1a` 0x18AE70: 0x206 = 0 on every exit (evade 0x18ADD8/0x18AE98, routine done 0x18ADF4/0x18AEB4, timer 0x18AE10/0x18AED8, walk_stop 0x18AE5C/0x18AF1C); `pl_lever_set` 0x2673B0: human copy of 0x4F4 at 0x2674F4 and pl_win_ck clear at 0x2675E0, both skipped for the CPU (0x549 != 0 -> 0x267618 memsets 0x4F4..0x517 only); `pl_type_set` 0x272CB8 (round init, 0); `auto_atck_ck` 0x299D80 (src/pl_2960A0.c:447) and `pl0f_auto_atck` 0x299CB0 copy another PLW's 0x206 (char 0x0F auto-attack helper, not the em path).
- **No store in `read04` (special, op 4), `read23` (op 0223), `em_eye_set` 0x184F40 or `em_yoke_set`.** So special and 0223 cannot set lever bit 4; they leave the previous value.
- `read1b`/`read1c` are em_dump's `run` / `run_until` (op 010B/010C, gated by 0x1E5 == -1). Their em_move19/1a exits clear 0x206, but a reaction replacement (`em_eye_set`, no 0x206 store) mid-run would keep 4 (static reading; UNVERIFIED at runtime). **No character uses run/run_until**: `em_dump.py N` for N = 0..47 has 0 `run`/`run_until` lines.
- Zangief (`em_dump.py 4`): 23 distinct attack/attack_c/jump_atk words, none with lever bit 4 (scratch check over the dump). Failure path writes 8, not 4.
- **Conclusion**: on the CPU path Zangief's 0B00 punch throw always sees lever bit 4 clear, so it always takes the default variant (anim 0x2D, dir ^= 1, session 49). Exception only if a PLW keeps 0x206 from a non-CPU frame without round init (no such path found; UNVERIFIED). Stubs: none (no run). Stretch (0223 runtime lifetime) not done.

### Session 54: static lifetime of 0223's fields 0x4B0 / 0x1DC (2026-10-25)
Static only: asm grep of `sb/sh/sw ..., 0x4B0(` / `0x1DC(` over asm/nonmatchings and C stores in src/. Hits on non-PLW bases (CS_GameConfigSet 0x1A1EA8/0x1A1EE0, net_rule_set 0x1A27CC, Replay_play_set 0x1A14B0, _vfprintf_r 0x11CCD4 stack, __sinit 0x117058) are other structs, not PLW, and are left out.
- **0x4B0 (height gate) has only 2 writers**: `read23` 0x1866C4 (= 1) and `em_atck_read` 0x18B64C (= attack word & 0xF0, so 0 for every word without bits 4..7). `em_atck_read` is called by `read20`, `read30`, `read31`, `em_read4`, `em_read50`. **Only reader**: `em_jatck_ck` 0x190AC0 (nonzero -> distance check 0x42 + 0x20E < 0x20, from 0x190AC8), called from `pl_mv031`, `pl_mv0D0`, `pl_mv120`.
- **0x1DC (throw selector) PLW writers**: `pl_nage_ck` 0x270C38/0x270CA8 (0) and 0x270C50/0x270CC4 (1); `block_nage_ck` 0x270D84/0x270DF0 (0) and 0x270D9C/0x270E0C (selector); `em_readb` 0x1891C0; `read23` 0x186710. Readers: `pl_nage_on` 0x270E58/0x270E9C, `pl_move20` 0x26FA04, `pl_move21` 0x26FAC4, `pl_move30` 0x26FD20.
- **No reset/round-init path clears either field**: `pl_type_set` (called by `pl_init`) and its callees `pl_to_clr` / `pl_com_all_clr` have no store to 0x4B0/0x1DC; the PLW memsets found (`pl_lever_set` 0x4F4..0x517, `Pull_work` 0x140 bytes on another struct) do not cover them. Whole-PLW clearing at allocation is not checked (UNVERIFIED).
- **Lifetime conclusion**: after 0223, 0x4B0 = 1 lasts until the next `em_atck_read` (next attack/jump-attack op), not until a timer or a round reset; `em_eye_set` does not clear it either (no store). 0x1DC = selector lasts until the next throw attempt (`pl_nage_ck`/`block_nage_ck` for humans and the CPU through pl_mv*, or `em_readb`). Session 30's "no script uses 0223" is wrong (Session 55: 39 uses as word 0x0203), so both values are live in shipped play. Runtime check (milestone 2: em_eye_set interrupting a run op under ee_interp) **not done**, usage limit.

### Session 55: 0223 runtime lifetime under ee_interp, PLW allocation clear (2026-10-25)
Tool: `tools/ee_interp.py` (unchanged), scenario try/session54_eye.py (ignored; `python3 -I try/session54_eye.py [op]`). Synthetic PLW W from `setup(0)` (Ryu, CPU 0x549 = 1, 0x1E5 = 0xFF so `read1b` takes its run branch). **Stubs**: setup's no-ops (`pl_char_set`, `pl_char_move`, `pl_jump_rate`, `pl_jump_sd`, `ef_jmp_set`, `pl_atck_nml`) plus `ef_smoke_dash_set` no-op. Real code run beyond setup(): read1b, read1c, next_read, em_read1, em_read0, read00, em_read0_sub, em_move0, em_move00, em_yoke_ck, em_move_exit, error_to_taiki, taiki_reset. Reaction script = setup's zeroed reaction at RT+0x20 (op 0000), so em_eye_set ends in read00/em_move0. No frame loop, no em_move19 tick, no opponent.
- **Encoding**: the script word that reaches `read23` is **0x0203** (group 02 via `em_read2` table, index 3); "0223" in earlier sections is the table-entry name. Word 0x0223 in this run went out of range: `error_to_taiki` (0x4C4 garbage, 0x4B0 not set).
- **Re-count (em_dump, all 48 files)**: em_dump prints word 0x0203 as `act23` (tools/em_dump.py:213, g = 2, s = 3). **39 uses**, not 0: Honda (0x06) 21, Mai (0x14) 8, Bison (0x20) 8, Chun-Li (0x02) 1, Balrog (0x08) 1. Operands: 38 x atk 0x0001 (0x1DC = 0 punch, 0x1F8 = 1), 1 x atk 0x0101 (0x1DC = 1 kick); kind 0x0101 (kind & 0xF = 1) in 35, 0x0102 (= 2, timer) in 4; t = 4..64. Session 30's count of 0 searched for the wrong spelling. Whether each use sits in a reachable block was not checked (UNVERIFIED).
- **Run then em_eye_set** (no 0203 first): after `read1b` 0x1863A8: 0x206 = 4, routine (1,0,16,0), 0x492 = 1. After `em_eye_set` 0x184F40: **0x206 = 4 kept**, routine (1,0,0,0), 0x492 = 0, 0x4C4 -> reaction script. em_eye_set path PLW writes: 0x492/0x493 (0x184F50/58), 0x498 (0x18508C), 0x492/0x493/0x4AA (0x1854E8/EC, 0x185504), routine 0x4..0x7 (0x1854BC..C8), 0x4C4 (0x1850D8), 0x4C0 (0x185138). No 0x206, 0x4B0 or 0x1DC store. Confirms session 53's static reading at runtime (under these stubs).
- **0203 [0x0100, kind 0] -> run -> em_eye_set**: after read23: 0x4B0 = 1, 0x1DC = 1, 0x206 = 0, routine (1,0,3,7). After run: 0x206 = 4, 0x4B0 = 1, 0x1DC = 1. After em_eye_set: **0x206 = 4, 0x4B0 = 1, 0x1DC = 1** (all three survive).
- **Initial value (milestone 2, static)**: `Player_work_init` 0x2D7EA0 memsets 0x4CC bytes of player_work[n] (0x481780 + n*0x5D0) then `pl_local_work_init` 0x2D7F00 (no 0x4B0/0x1DC store). Callers: `body_init` (src/body.c:69) and `Work_init_all` (src/work.c:17), both for players 0 and 1. `Player_work_init_sys` 0x2D7E30 memsets the full 0x5D0 and sets 0x548 (callers play_demo_work_set, GameEntrance). 0x1DC and 0x4B0 are both < 0x4CC, so they start at **0** after either init. `pl_init` itself (from `pl_main` when routine byte 0x4 == 0, src/pl_266FC0.c:100) does not clear them (session 54). Whether body_init runs per round or per match is not checked (UNVERIFIED).
- **Lifetime conclusion**: 0x4B0 / 0x1DC = 0 from Player_work_init; once 0203 sets them they survive run ops and reaction replacement, until the next em_atck_read (0x4B0) or throw check / em_readb (0x1DC), or the next Player_work_init. **Not dead**: shipped scripts for 5 characters run 0203 (re-count above), so a stale 0x4B0 = 1 can gate later jump attacks until the next em_atck_read.


### Session 56: act23 selector reachability and live low-air gate (2026-10-25)

**Scope / evidence.** Read-only ELF + em-file analysis; no src/ or PLW edits. Commands: `python3 -I tools/em_dump.py 6 20 0x20 2 8` (Bison is **0x20**, decimal 20 is Mai); scratch `python3 -I try/s56_map.py` records offsets/IF nesting/selector witnesses, `python3 -I try/s56_live_full.py` runs the Honda experiment. Logs/JSON stay ignored in try/. All opcode offsets below were checked for word 0x0203 (library call offsets for 0x0C00). **Static tables have no stubs.** “Yes” means there is a path through the shipped entry/selector graph under the listed conditions, allowing earlier actions to finish. It does not establish frequency or a complete unstubbed match trace; that remains **UNVERIFIED**.

**39 is a dump-appearance count, not 39 distinct opcode addresses.** Shared tier pointers repeat Honda 21, Mai 8, Bison 8; Chun-Li and Balrog contribute one each. There are **12 distinct sites: 6 + 2 + 2 + 1 + 1**. No wait/reaction block directly contains act23 in these five dumps. Chun-Li's one site is a library routine called by attack blocks.

**Common address evidence.** `load_player` 0x199218..0x199238 indexes `em_tbl_tbl` 0x3CC270 by character*2 and passes its AFS id to LoadBin. Em header words +0/+4/+8/+0xC/+0x14 select wait/attack/evade/reaction/library bases respectively. `taiki_reset` 0x184644..0x184688 follows wait[tier]; `atck_reset` 0x184754..0x1847EC follows attack[tier], then selector byte `block + PLW[0x4A3] + (Rnd() & 31)`, then `attack_base + u32(block+0x60+4*script)`. `yoke_reset` 0x184900..0x18498C uses evade[opponent animation header byte +3] and the same selector formula. The first u16 at each script is a reset word; execution begins two bytes later. `em_readc` 0x1892B4..0x189328 checks the library limit and follows library[id] without a reset word. `oni_country` 0x19A400..0x19A428 writes **0x40** to the CPU's 0x4A3 (called at 0x19A228/0x19A248), providing a real writer for column 0x40. `em_level_sub` 0x19A18C/0x19A200/0x19A204 supplies tier 0..3. Entry and em offsets below are addresses in their respective ELF/em-file spaces, not invented RAM load addresses.

| Character | em_tbl_tbl halfword | AFS id | Header bases: wait / attack / evade / reaction / library |
|---|---|---|---|
| 0x06 | 0x3cc27c | 305 | 0x20 / 0x180 / 0x4a8 / 0x8b8 / 0xa78 |
| 0x14 | 0x3cc298 | 319 | 0x20 / 0xb0 / 0x40c / 0x674 / 0x894 |
| 0x20 | 0x3cc2b0 | 331 | 0x20 / 0x194 / 0x558 / 0xa40 / 0xbc4 |
| 0x02 | 0x3cc274 | 301 | 0x20 / 0x194 / 0x1128 / 0x1c94 / 0x1ea4 |
| 0x08 | 0x3cc280 | 307 | 0x20 / 0x18c / 0x814 / 0xb8c / 0xd0c |

**Per-character sites.** A = attack, Y = evade; `tier` for Y means the opponent animation category indexed by yoke_reset, not difficulty. Grouped tiers explicitly account for every repeated dump appearance. Witness `column:roll` is one selector byte equal to the script id; it proves selector membership, independent of the subsequent IF chain. Conditions use em_dump's labels; dist is PLW halfword 0x202 (`em_read600` 0x186DB0, `em_read601` 0x186E10); air is opponent 0x157 != 0 (`em_read604` 0x186FB0). Falling is opponent 0x157 == 1 and signed velocity 0x94 < 0 (`em_read615` 0x1876F0). rnd 1/2 is condition 2 (`em_read602` 0x186E70); meter 0x30 below is the literal condition 3 operand (`em_read603` 0x186EC0), rather than a claimed resource interpretation.

**Honda (0x06).**

| Block / tiers; block header | Script start → opcode; appearances | Condition chain | Reachable + selector evidence |
|---|---|---|---|
| attack 0,1,2,3; 0x190 | s3 0x32c → 0x33a; 4 | opp air | Yes; 0x0:22 |
| attack 0,1,2,3; 0x190 | s3 0x32c → 0x36e; 4 | NOT (dist<=48) & opp air | Yes; 0x0:22 |
| attack 0,1,2,3; 0x190 | s6 0x42c → 0x432; 4 | opp air | Yes; 0x0:31 |
| evade 0,2; 0x4b4 | s5 0x778 → 0x780; 2 | opp air | Yes; 0x40:12 |
| evade 0,2; 0x4b4 | s6 0x800 → 0x86a; 2 | NOT (meter 0x30) & opp air | Yes; 0x40:18 |
| evade 0,2; 0x4b4 | s6 0x800 → 0x880; 2 | NOT (meter 0x30) & NOT (opp air) & opp proj active | Yes; 0x40:18 |
| evade 1; 0x534 | s5 0x778 → 0x780; 1 | opp air | Yes; 0x0:26 |
| evade 1; 0x534 | s6 0x800 → 0x86a; 1 | NOT (meter 0x30) & opp air | Yes; 0x0:28 |
| evade 1; 0x534 | s6 0x800 → 0x880; 1 | NOT (meter 0x30) & NOT (opp air) & opp proj active | Yes; 0x0:28 |

A s3 starts with walk_to<=,t [96,20] and react_wait. Site +0x36E follows completion of +0x33A if its earlier air test was true; its dist>48 / air predicates are re-evaluated later, not assumed simultaneous with the earlier tests. Y s5/s6 begin with react_wait; Y s6 +0x880 also waits for approach<88 after disabling evade. These action completions are not a full gameplay trace (**UNVERIFIED**).

**Mai (0x14).**

| Block / tiers; block header | Script start → opcode; appearances | Condition chain | Reachable + selector evidence |
|---|---|---|---|
| attack 0,1,2,3; 0xc0 | s3 0x2b4 → 0x2ca; 4 | opp air & NOT (dist>=80) | Yes; 0x0:22 |
| attack 0,1,2,3; 0xc0 | s4 0x300 → 0x306; 4 | opp air | Yes; 0x0:13 |

**Bison (0x20).**

| Block / tiers; block header | Script start → opcode; appearances | Condition chain | Reachable + selector evidence |
|---|---|---|---|
| attack 0,1,2,3; 0x1a4 | s6 0x428 → 0x43a; 4 | opp air & opp falling & dist<=48 | Yes; 0x40:4 |
| attack 0,1,2,3; 0x1a4 | s6 0x428 → 0x452; 4 | opp air & NOT (opp falling) & dist<=160 | Yes; 0x40:4 |

**Chun-Li (0x02).**

| Block / tiers; block header | Script start → opcode; appearances | Condition chain | Reachable + selector evidence |
|---|---|---|---|
| Library 15, base 0x1ea4 | 0x22c0 → 0x22c0; 1 | Always inside library; callers below | Yes, via CALL lib15 |

One concrete route: A0 block +0x1A4, selector 0:23 → s8 +0x634, dist<=128 and air → CALL +0x642 → lib15 +0x22C0 → act23. All discovered direct call edges (aliases grouped):

| Attack tier / block / script start | CALL offset(s) | Condition chain at call |
|---|---|---|
| 0 / 0x1a4 / s2 0x400 | 0x42a | NOT (dist<=80) & rnd 1/2 & dist<=128 & opp air |
| 0 / 0x1a4 / s8 0x634 | 0x642 | dist<=128 & opp air |
| 1 / 0x244 / s1 0x844 | 0x862 | opp air & NOT (dist<=48) & dist<=96 |
| 2,3 / 0x2e4 / s1 0xadc | 0xb20 | opp air & NOT (dist<=48) & rnd 1/2 |
| 2,3 / 0x2e4 / s3 0xb64 | 0xb88 | dist<=96 & opp air |
| 2,3 / 0x2e4 / s3 0xb64 | 0xb90 | dist<=96 & opp air & opp air |
| 2,3 / 0x2e4 / s13 0xe14 | 0xe28 | opp air & dist<=80 & rnd 1/2 |
| 2,3 / 0x2e4 / s13 0xe14 | 0xe5e | opp air & NOT (dist<=80) & dist<=160 & NOT (rnd 1/2) |
| 2,3 / 0x2e4 / s13 0xe14 | 0xebe | NOT (opp air) & NOT (dist<=80) & NOT (dist<=120) & dist<=160 & rnd 1/2 & rnd 1/2 |

**Balrog (0x08).**

| Block / tiers; block header | Script start → opcode; appearances | Condition chain | Reachable + selector evidence |
|---|---|---|---|
| attack 3; 0x618 | s2 0x77c → 0x788; 1 | opp air | Yes; 0x0:24 |

**Milestone 2: Honda's first selector-reachable site, real interpreter path.** Usage was 11% of the 5-hour limit before this test (<60%). Synthetic setup(6) loads the shipped Honda em file at W+0x4000, points CD+0x24 at its attack base, sets tier/column=0, and stubs Rnd to 22. Real atck_reset selects s3 header +0x32C and executable pointer **+0x32E**. Real em_read executes the walk setup. One explicit next_read call substitutes for completion of the walk (the movement/frame loop is not simulated); real read0b/react_wait, hansya_set, condition 4, and read23 execute through **file +0x33A** with opponent 0x157=1. The resulting 0x49A/0x49C/0x49E are 0x0001/0x0101/24, 0x4B0=1, 0x1DC=0, 0x1F8=1; routine=(1,0,3,7). The direct resume experiment in try/s56_live.py agrees, but try/s56_live_full.py additionally runs the prefix.

Then call real `pl_mv031` 0x269BD0 with CPU 0x549=1, pos_y=16, 0x20E=0, 0x202=10. Its airborne CPU arm calls real em_jatck_ck at **0x269E70**. Control runs repeat the scenario from scratch; only the indicated flag/height differs:

| 0x4B0 | pos_y + 0x20E | Observed result in pl_mv031 |
|---|---|---|
| 1 from actual act23 | 16 | em_jatck_ck returns 0; no pl_jatck_set; falls through em_delta_ck and pl_char_move; no PLW writes in this call |
| 0 (control clears only byte) | 16 | em_jatck_ck returns 1; real pl_jatck_set and pl06_jatck_set reach stubbed pl_atck_nml; routine step 0x7 becomes 3 (store 0x1D472C) |
| 1 from actual act23 | 32 | Same attack path as cleared-byte control |

**Gate correction:** em_jatck_ck **0x190AC0..0x190AE8** rejects iff 0x4B0 != 0 and signed `(pos_y + 0x20E) < 0x20`; equality **passes**, so earlier “requires >0x20” wording was off by one. At 0x190C60..0x190C80, normal kind 1 with distance 10 <= 24 calls pl_jatck_set and returns 1. This establishes a live height gate from a shipped act23. Persistence into a later action is Session 55's separate run/eye result; this test does not simulate an entire later jump or a round.

**All runtime stubs / limitations:**
- `Rnd` 0x19f780: return 22 (selector witness).
- `pl_jump_sub` 0x273dd0: return 0, suppress physics update.
- `em_delta_ck` 0x190fa0: return 0, suppress follow-up action.
- `pl_char_set` 0x1a31f0: no-op.
- `pl_char_move` 0x1a3110: no-op.
- `pl_jump_rate` 0x270a00: no-op.
- `pl_jump_sd` 0x2be0a0: no-op.
- `ef_jmp_set` 0x2c6b70: no-op.
- `pl_atck_nml` 0x298d90: no-op (attack dispatch endpoint).

The remaining setup allowlist is real ELF execution, not hooks; Honda additionally permits pl06_jatck_set 0x1D4720. No opponent simulation (only synthetic opponent 0x157), collision/hit, frame loop, renderer, or damage result is claimed. Only pl_mv031 was run; pl_mv0D0/pl_mv120 remain **UNVERIFIED** in this session.

**Stretch: body_init caller and repeated-round path (static; no stubs).** `game_body` **0x191D60..0x191D7C** dispatches Sys[4] through table 0x389ED0: index 0 body_load, **index 1 at 0x389ED4 = body_init 0x192070**, then body_sync/body_round/body_main/body_wait/body_score/body_exit. Thus body_init is an indirect dispatch target, not a direct jal caller. `body_exit` 0x193238..0x193240 tests Sys[0x106]; when zero it branches to **0x1936BC**, stores **Sys[4]=1 at 0x1936C0**, increments Sys[0x101] at 0x1936C8..D0, and calls round_end_nando at 0x19383C. The next game_body invocation therefore runs body_init again. In body_init, both Player_work_init calls are **0x192148 and 0x192150**, clearing 0x4B0/0x1DC through Player_work_init 0x2D7EA0's 0x4CC memset (Session 55). This disproves “only once per match”: there is a repeated round/body path. Whether **every** mode and round transition takes that path is **UNVERIFIED**; mode-specific exit branches were not exhaustively traced.

### Session 57: act23 through real AI walk completion; round redispatch follow-up (2026-10-25)

**Milestone 1 — no explicit next_read shortcut.** `python3 -I try/s57_walk.py > try/s57_walk.log` (ignored scratch) executes original ELF scalar code using unchanged tools/ee_interp.py. Each numbered update calls **enemy_read 0x184520**, which dispatches attack mode through **em_atack 0x1846B0**. On update 0, em_atack calls **atck_reset 0x184740**, selects Honda s3 header file **+0x32C**, and itself copies executable **+0x32E** to 0x4C4 at **0x18471C**; no harness pointer copy or direct em_read/next_read call is used. Session 56's 0x184754 is inside atck_reset, not its entry. em_atack runs em_read at 0x184718 and em_move at 0x184724. This is the AI update called from **pl_move0 0x268720**; the surrounding player/frame loop is not executed here.

| Constant synthetic distance 0x202 | Real walk completion | Real react_wait completion | act23 reached |
|---|---|---|---|
| 120 (>96), primary test | read15 0x185FB0 sets timer 20 and AI (0x492,0x493)=(1,5). em_move → em_move1 0x18A6F0 → em_move15 0x18AAB0 decrements it on updates 0..19. At update 19, timer hits zero (0x18AB00..18AB18); em_move_exit 0x18B2B0 clears 0x491/492/493. | Update 20 re-enters em_read through em_atack; read0b 0x185A00 / hansya_set 0x18B460 installs timer 36. em_move00 0x18A0D0 decrements it on updates 20..55; update 55 clears execution state. | Update **56**: em_read604 0x186FB0 takes opponent-air condition, real next_read → read23 **0x186690**, file **+0x33A**; 0x4C4 becomes +0x342, 0x4B0=1, routine=(1,0,3,7). |
| 96, boundary control | read15 comparison at 0x185FE4..185FFC immediately calls real next_read: distance <=96 already holds. No walk timer updates needed. | read0b on update 0; timer decremented on updates 0..35, cleared on 35. | Update **36**, same site/flag/routine. |

**Why movement can finish without simulated displacement:** em_move15 checks evade first (0x18AABC), then routine byte 6 (0x18AADC), then decrements/checks the timer **before** checking distance at 0x18AB24..18AB3C and walk_stop_check 0x18A710. In the primary test routine byte 6 stays 2 throughout the walk; distance stays 120; walk_stop_check returns zero; expiry really completes the action. The harness never decrements a timer, clears 0x491, changes routine, advances script state, or calls next_read. Both walk and reaction completion now come from actual AI handlers. The only next_read calls observed are made by original interpreter code (boundary read15 and/or true condition 4).

**Complete synthetic-state / stub inventory (both tests):**
- CPU memory starts with ELF PT_LOAD bytes and otherwise zero memory; synthetic PLW **W=0x1000000**, CD=W+0x2000, RT=W+0x3000, Honda shipped em blob E=W+0x4000, opponent O=W+0x8000. Registers begin zero except gp=0x3F7C70 and sp=0x1F00000; each CPU.call installs argument W and a sentinel return address. No boot/allocator/character-data loading is executed.
- setup(6) sets W[1]=6, CPU W[0x549]=1, W[0x42]=80 and distance W[0x202]=10, W[0xA0]=CD, CD[0x2C]=RT and RT[0]=0x20. Harness overwrites height to **0** and distance to **120 or 96**, sets CD[0x24]=E+0x180, tier W[0x495]=0, selector column W[0x4A3]=0, and **attack mode W[0x494]=1**. W[0x490/491] start zero; atck_reset is called naturally by em_atack. W[0x3B0]=O; opponent O[0x157]=1, all other synthetic opponent fields zero (including 0x1D6/0x1AF, causing real em_yoke_ck 0x18B2C0 to return zero at 0x18B2E0..18B2F8). No opponent animation/physics is run. Other fields are the ELF/zero baseline, not asserted to be valid game initialization.
- **Only invoked hook: Rnd 0x19F780 returns 22**, both for selector membership and hansya_set's reaction timer. Six setup no-op hooks remain installed but are **not called**: pl_char_set 0x1A31F0, pl_char_move 0x1A3110, pl_jump_rate 0x270A00, pl_jump_sd 0x2BE0A0, ef_jmp_set 0x2C6B70, pl_atck_nml 0x298D90. No pl_jump_sub/em_delta_ck hooks are installed. The allowlist expands only to original ELF functions, never additional replacement bodies.
- Harness manually supplies one enemy_read call per numbered update and stops when 0x4B0 first becomes 1; updates are **not verified video frames**. No post-setup field writes or manually advanced gameplay states occur. All PLW writes and function-entry update indices are logged; setup writes have pc=0. No full pl_move0, pl_main, collision, character animation, displacement, opponent, scheduling, hit or damage trace.

**Conclusion:** conditional interpreter reachability now includes the real timed AI walk/update and reaction-wait completion, not an assumed completion. A complete game/frame-driven trace remains **UNVERIFIED**. This does not establish how frequently the selector, opponent-air condition, or uninterrupted walk occurs in play; Session 56's low-air pl_mv031 gate experiment remains separate.

**Milestone 2 — Sys[0x106] and an ordinary next-round transition.** Started at 32% usage (<60%); finished the runtime experiment at 41%. Static evidence below has no stubs. **Sys[0x106] is a stage/match winner-side bit mask**, not a generic round-ended flag: zero means no side has yet completed this stage/match, 1/2 marks side 0/1, and 3 can represent both. Evidence: `esel_sanka_ini` **0x2E134C..2E1354** writes PLW[0x548]=side index and PLW[0x4D8]=1<<index. `stage_init` **0x191278** clears Sys[0x106]. `game_round_next` **0x194050** determines the round winner from HP ratios / negative HP at 0x194060..1941A8 and calls round_win_cnt_up / stage_clr_check at **0x1941C4/1941D0 and 0x1941EC/1941F8**. stage_clr_check receives loser as a0, winner as a1 and ORs the **winner's** PLW[0x4D8] into Sys[0x106], while removing the loser's bit from Sys[0x103].

- For Sys[0x46]==1, stage_clr_check **0x1949E0..194A14** sets the winner bit directly (special path; not runtime tested).
- For ordinary win-count rule **Sys[0x4E]==1**, round_win_cnt_up **0x194B28..194B5C** increments winner PLW[0x53C], capped at Sys[0x12A]+1. stage_clr_check **0x194A18..194A60** sets the winner mask only when that count equals the required Sys[0x12A]. Below the target it returns without changing the mask.
- Otherwise stage_clr_check **0x194A6C..194B04** checks loser PLW[0x52E] == PLW[0x52D]-1: at final team member it sets the winner bit; otherwise it advances the loser member index and updates character/variant bytes. Team-rule runtime behavior is **UNVERIFIED** here.

**Runtime evidence:** `python3 -I try/s57_round.py > try/s57_round.log` (ignored). Original ELF game_round_next, round_win_cnt_up, stage_clr_check, game_body **0x191D60**, body_exit **0x1931A0**, body_init **0x192070**, Player_work_init **0x2D7EA0**, pl_local_work_init **0x2D7F00** execute. Real load_req_player **0x199260**, LoadBinReq **0x13C700**, recover_hp_calc **0x194720** also execute on this path; final-win control executes complete_check **0x194B70**. A scratch-only interpreter extension implements signed div/mult, mflo/mfhi and nor (needed by this scalar path); tools/ee_interp.py is unchanged. These are instruction semantics, not replacement function hooks; the extension is not a hardware validation.

| Scenario | game_round_next result | game_body/body_exit and next dispatch |
|---|---|---|
| First win, required wins=2 | P0 count 0→1, Sys[0x111]=0 (winner index), Sys[0x106] remains **0** | game_body dispatches state 7 to body_exit; real branch **0x193238..193240 → 0x1936BC** stores Sys[4]=1 at **0x1936C0**, round index Sys[0x101] 0→1 at 0x1936D0. Its own loop calls Player_work_init for both players at **0x193794**, already clearing 0x4B0/0x1DC. Next game_body dispatch follows **table entry 0x389ED4** to body_init; state becomes 2, both Player_work_init calls at **0x192148/192150** execute. Stop at **0x192158**, immediately after the second returns. |
| Final-win control (fresh setup) | P0 count 1→2, Sys[0x106] becomes **1**, winner index 0 | No body_exit/body_init execution in this control; final-win mode-specific exits are **UNVERIFIED**. |

**All runtime substitutions and manual state:** CPU uses ELF+zero baseline, gp/sp/sentinel as in milestone 1, but no setup(6). Sys pointer storage **0x3F2570** is redirected to synthetic **S=W+0x9000**. Real player-work addresses **P=0x481780**, Q=P+0x5D0 are populated with side indices 0/1 at +0x548, side masks 1/2 at +0x4D8, HP 500/-1 at +0x144, maximum HP 1000 at +0x148, team size 1 at +0x52D, flags +0x4B0/+0x1DC=1. Sys fields set: +0x46=2 (numeric mode only; menu path not tested), +0x4E=1, +0x12A=2, +0x103=3, **+4=7 manually selects body_exit**, P+0x53C=0 or 1. Other fields remain ELF/zero baseline, including Sys[0x106]=0, round index 0, P/Q member index +0x52E=0 and character/variant bytes +0x54A/+0x564=0. No stage_init, KO gameplay, body_main, result display, body_wait or body_score updates are run. The harness calls game_round_next directly, then game_body twice: **the elapsed result-display/loading schedule between game_round_next and body_exit is manually omitted**, not a continuous match trace. Static bridges: body_main calls game_round_next at **0x19286C**; body_wait increments Sys[4] at **0x192AF4** and body_score increments it at **0x19316C**. After observing body_exit's real clear, the harness deliberately **re-seeds only the four P/Q flag bytes to 1** as an independent body_init clear control; the next dispatch clears them again. No other state advancement is manually inserted. Execution stops before the rest of body_init at 0x192158, so completion/loading of a playable next round is **UNVERIFIED**.

**Every installed round-test hook (all invoked on first-win path):** these return v0=0 with no effects: LoadBusyCheck **0x13C760** (forces loading complete), Replay_record_continue **0x1A10A0**, flCompact **0x124440**, load_cpy_player **0x199360**, load_tex_player **0x1407B0**, sdPlVoiceLoadN **0x304C60**, round_end_nando **0x199DF0**, screen_fade_set **0x2C0340**, edit_player_set **0x195FE0**, round_work_init **0x193BD0**, plt_init **0x29A180**, CS_PauseInit **0x2DB3D0**, round_timer_type_set **0x193D10**, round_timer_set **0x193CF0**, Work_chain_init **0x2D8060**, Hitck_init **0x2D84B0**. The additional **memset 0x119148** hook writes n bytes of the supplied value to the supplied address and returns that address; observed arguments are P or Q, value 0, length **0x4CC**, four calls across exit/init. Thus the allocation clear is conditional on this explicit libc substitute; Player_work_init and pl_local_work_init are real code. No other hooks. The terminal-win control invokes only round_end_nando.

**Lifetime conclusion / scope:** the zero-mask exit branch is before mode-specific dispatch (**0x193244 onward**) and is therefore reliable for a body_exit invocation with Sys[0x106]==0 once LoadBusyCheck returns zero, regardless of the later mode switch. Ordinary nonfinal win-count rounds satisfy the zero-mask condition in the tested state. This establishes a real repeated clear/redispatch path under the listed stubs, and corrects the weaker Session 56 account: flags clear in **body_exit itself**, then again in body_init. It does **not** establish that every round is nonfinal, that every mode uses this rule, or that every displayed transition reaches body_exit unchanged. Training, replay playback, survival, team rule, special mode 1, draws/double KOs, final wins and full unstubbed game traces remain **UNVERIFIED**.
### Session 58: act23 through Honda player dispatch and shipped animation (2026-10-25)

**Scope and correction.** Read-only ELF experiment, `python3 -I try/s58_player.py > try/s58_player.log`; scratch is ignored. No src/, PLW definitions or tools/ee_interp.py edits by this session. Session 57's **0x268720 is the enemy_read call site**, not the entry: **pl_move0 starts at 0x268620**. The completed experiment calls **pl_main 0x2676A0**, which takes its already-initialized arm at **0x2676D8** to **pl_move_00267DC0 0x267DC0**. This calls **target_dist 0x2684E0 at 0x267DD4**, then **pl_move_2 0x267BD0 at 0x267ED8**. pl_move_2 runs **em_eye_ck 0x184B10**, **timer_dec_sub 0x268130**, and dispatches PLW[5] through **0x392160**; index zero is pl_move0. No harness AI call is inserted inside this chain.

**Actual order now exercised.** With PLW[0x14D/0x14E]=0, CPU byte 0x549=1, normal routine and zero Sys pause/control fields, pl_move0 calls enemy_read **0x184520 at 0x268720**, then dispatches the *resulting* PLW[6] through **0x392180 at 0x268758..268774** (the PLW[4/5]=(1,2) redispatch arm is not taken). Thus the real AI handler and player movement/animation run in the same call, AI first. AI-selected walk routine 2 reaches **pl_mv02 0x269360 → pl_mv020 0x269390 → em_mv20 0x2693B0 → pl_mv021 0x269420**. em_mv20 selects animation 0/2 and calls **pl_walk_rate 0x2723B0**; pl_mv021 adds signed fixed-point velocity PLW[0x90] to position PLW[0x3C] at **0x2694EC..269500**, then calls real **pl_char_move 0x1A3110**. **pl_range_ck 0x274A10**, including real **pl_screen_ck 0x19FB70**, follows at 0x268778. pl_move_2's post-dispatch pl_r_check **0x268790**, hit_type_clr **0x2685F0**, pl_type_changer **0x274C70**, yoke_checker **0x274C60** also return normally; no suppression hooks.

| Synthetic starting separation; stationary synthetic opponent at x=-separation | Real walk and wait | act23 result after whole pl_main call |
|---|---|---|
| 120 | Updates 0..10 move x by -155648 each (-2.375 in 16.16). target_dist sees 120,117,115,112,110,108,105,103,101,98,96. em_move15 **0x18AAB0** exits at update 10 with timer still 9, via distance test **0x18AB24..18AB3C**, not expiry. Player walk still moves once that update; x=-1712128 (-26.125). Update 11 sees distance 93, installs react_wait 36 and decrements it to 35. em_move00 **0x18A0D0** finishes on 46. | Update **47** executes read23 **0x186690**, shipped file **+0x33A**, sets 0x4B0=1. |
| 96 control | read15 **0x185FB0** immediately advances; read0b **0x185A00** starts wait on update 0, completion on 35. x remains zero. | Update **36**, same opcode/flag. |

During reaction wait the real player dispatcher runs **pl_mv00 0x2687A0**, initialization **pl_mv000 0x2687D0**, then **pl_mv001 0x268860**, selecting standing animation 0/0 and advancing it. At act23, read23 first installs routine (1,0,3,7), then the *same* pl_move0 dispatch reaches **pl_mv03 0x269A60 → pl_mv037 0x26A6D0**: **0x26A6DC** resets subroutine byte 7 to zero, real pl_char_set selects jump-start animation 0/16, and real **pl_jump_rate 0x270A00** reads the supplied Honda jump-rate table. End-of-call routine is therefore **(1,0,3,0)**, unlike the AI-only stop in Session 57. No later jump update is claimed.

**Valid shipped animation inputs, with manually wired initialization.** `load_player` **0x1991D4..199238** supplies the source-table evidence: character 6 entries at **pl_tbl_tbl 0x3CC1BC = AFS 366**, **pl_hit_tbl 0x3CC21C = AFS 365**, **em_tbl_tbl 0x3CC27C = AFS 305**. Harness copies these complete local AFS entries into synthetic A=W+0x10000 (22192 bytes), H=W+0x20000 (14210), E=W+0x4000 (2900). No records are fabricated. It wires CD[0x14]=A, CD[0x18]=H, CD[0x24]=E+0x180. Following **pl_type_set 0x272AD0..272B08 / 0x272B90..272B9C**, it supplies W[0x174]=H+u32(H+4)=H+0x54, W[0x3A0]=A+u32(A)=A+0x3C, W[0x3A8]=H+u32(H)=H+0x3C. Following **0x272B2C..272B4C**, W[0x384]=u32(0x3C6CD0+6*4), W[0x388]=u32(0x3C6D90+6*4)=0x3C9BB0. These are derived-pointer setup writes; pl_type_set itself is **not executed**. Real **pl_char_set 0x1A31F0** resolves offsets using 0x3A0/CD[0x14] at **0x1A31F8..1A3224**; real **char_set3 0x1A33C0** loads frame duration/flags and hurt/attack selectors. Frame pointer begins A+0x408 (standing), walk begins A+0x4C4, jump-start A+0x7FC. Animation progression uses real 20-byte advancement / loop resolution at **0x1A3150..1A3188**. Sound call at **0x1A3460** is not reached for the observed frames.

**Complete replacement, synthetic-state and manual-call inventory (both final runs).**
- Original tools/ee_interp.py CPU, ELF PT_LOAD plus otherwise zero 32 MiB memory; no instruction extensions. Registers initially zero except gp=0x3F7C70, sp=0x1F00000; CPU.call supplies args and sentinel return. Explicit allowlist discovery only adds original ELF function ranges; failed exploratory runs restart from fresh state, not patched execution. Final runs complete without interpreter exceptions.
- **Only installed hook, and only replacement invoked: Rnd 0x19F780 returns 22**, exactly twice per final run (attack selector, hansya_set **0x18B460**). All six setup no-op hooks are removed, including pl_char_set/pl_char_move/pl_jump_rate. No physics, animation, range, AI, timer or sound replacement is installed. No implicit fallback exists for unallowed code.
- setup(6) supplies synthetic W=0x1000000, CD=W+0x2000, RT=W+0x3000; W[1]=6, W[0x549]=1, W[0xA0]=CD, CD[0x2C]=RT, RT[0]=0x20. Its initial height 80 / distance 10 are overwritten before execution with height 0 / separation 120 or 96. The CD/RT structures are partial, not a complete character-data allocation. Shipped blobs and the derived pointers are listed above.
- Additional setup writes: W[0]=1 (enables target_dist), W[4]=1 (bypasses pl_init), W[0x494]=1 (attack mode); W[0x3B0]=O=W+0x8000; O[0x3C]=(-separation)<<16, O[0x157]=1. Sys pointer storage **0x3F2570** points at S=W+0x30000, otherwise zero. CPU tier 0x495 and selector column 0x4A3 are zero by baseline; facing bytes, freeze flags, position/velocities, timers, HP/resource/control fields and all unlisted PLW/global fields are ELF/zero baseline, **not validated game initialization**. In particular O[0x178]=0: target_dist reads zero byte at address 3, taking its simple center-distance arm **0x2685B4..2685DC**; opponent hurtbox/animation state is invalid and unmodeled. Opponent 0x157=1 is a fixed air predicate, not produced by opponent physics. Range/scroll/global defaults likewise remain synthetic, despite real range code executing.
- Manual calls are exactly one initial `pl_char_set(W,0,0)`, then one `pl_main(W)` per numbered update (48 or 37 calls); stop after the first complete call with 0x4B0 nonzero. All gameplay writes after setup are from original ELF instructions. No manual routine advancement, timer decrement, script-pointer change, next_read, enemy_read, walk displacement or reaction completion. No opponent updates, initialization/loading, input capture, collision/hit pass, game body, renderer or video scheduling calls are supplied.

**Boundary / remaining dependencies.** This is stronger **conditional player-update reachability**, still **not a complete game trace or verified video-frame count**. To enter the true two-player scheduler, **player_move_main 0x2672B0** uses hard-coded player_work **0x481780 / 0x481D50**, chooses order from signed +0x15E bytes at **0x2672B8..267310**, otherwise Rnd&1 at **0x267320..26732C**, and can make an extra player call after a negative +0x15E at **0x26734C..267364 / 0x267388..2673A0**. Therefore one manual pl_main call cannot be assumed to equal one video frame. Next work needs valid initialized *both* PLWs and opponent animation/hurtbox pointers, real character-data/parameter initialization (rather than the partial CD and manually wired pointer subset), and the caller's input/collision/freeze/scroll/update cadence before claiming frame or game reachability. The supplied Honda data removes animation stubs but does not validate that whole state. Full player_move_main, live opponent, later jump physics and complete match trace remain **UNVERIFIED**. Other characters and round modes were not investigated. Usage checkpoints: 54% start, 62% after first player-dispatch milestone, 67% before handoff.
### Session 59: act23 under real player_move_main with two initialized Honda player_work slots (2026-10-25)

**Scope.** Read-only ELF experiment, ignored scratch `try/s59_two.py` (build/allow discovery) and `try/s59_final.py` (6,000-update runs), logs try/s59_final.log (P1 human/no input), try/s59_cpu2.log (both CPU), try/s59_rnd23.log (both CPU, Rnd=23); run with `python3 -I`, `QCPU`/`RND` env selects variant. tools/ee_interp.py unchanged. The manual unit is now **player_move_main 0x2672B0** itself, called once per numbered update; no direct pl_main/enemy_read calls.

**Static: player order and extra update (player_move_main 0x2672B0..2673AC, caller player_move 0x267048).** player_move first runs chr_dir_sub both ways (0x266FD4/266FE8), copies +0x157→+0x158 / +0x727→+0x728, clears +0x1A5/+0x775, and only when **Sys[0x124]==0** (0x267024) calls pl_lever_set for both, then player_move_main. In player_move_main, s8 P+0x15E / Q+0x15E (P=player_work 0x481780, Q=P+0x5D0): if P+0x15E>0 → P,Q (0x2672D8..2672F4); else if either is nonzero → Q,P (0x267300..267310); **both zero → Rnd&1** (0x267320..26732C): even → P,Q, then an **extra P call if P+0x15E became negative** (0x26734C..267364); odd → Q,P, then extra Q call if Q+0x15E<0 (0x267388..2673A0). Writers: **ok_catch 0x2968B8/2968BC** sets thrown opponent −1 and thrower +1; pl_to_ochi 0x272838/272870, pl_to_clr 0x272964/2729BC, catch_out 0x296B74/78, catch_out2 0x296D98/9C clear it. So the extra call is the throw-connect frame (thrown player updated twice), and an established throw fixes thrower-first order without Rnd. None of this was exercised at runtime (no throws occurred).

**Real initialization now executed (replaces Session 58's derived pointer writes).** Per slot the harness writes only +0x54A=6 (char), +0x548=side, +0x4D8=1<<side, +0x549 CPU flag (P=1; Q=0 or 1), then calls real **pl_local_work_init 0x2D7F00** (sets +1 char, +3=0xFF, **+0xA0=pl_table_bin 0x481700+side*0x40**, +0xA6, **+0x3B0 opponent link**). The first player_move_main call takes pl_main's PLW[4]==0 arm (0x2676B0) into real **pl_init** → **pl_type_set 0x272A10** (incl. **+0x178 = H+u32(H+4)** at 0x272AE4..272AF4, i.e. the opponent hurtbox pointer is now valid; **0x494 cleared at 0x272BCC**), oni_tbl_set, land_pos_set, pl06_init, positions from **pl_init_pos_tbl** (0x267744..267768: x=−100/+100). Then pl_move7/pl06_appear intro: P leaves routine 7 on update 1, Q on 73 (both via real code).
- **CHAR_DATA layout corrected from code.** load_player 0x199140 / load_req_player 0x199260: slot base = RAM_FREE_WORK_START + side*0x600000 + 0x200000; pl_tbl at +0x150000, pl_hit at +0x15A000, em at +0x167000. **load_tex_player 0x1407B0** writes cd+0x14/0x18/0x1C = those addresses (0x1408A8/1408B8/1408C4) and **cd+0x20..0x3C = em + u32(em+0..0x1C)** (0x1408E0..140944). Session 58's CD lacked cd+0x20 (taiki script base, read by **taiki_reset 0x184650**); a first run without it read script pointer 0x6 (garbage). The harness copies the three shipped AFS files (366/365/305) to those exact slot offsets and mirrors those 11 load_tex_player stores; load_tex_player itself is **not executed** (texture/overlay calls), nor LoadBin/load_player. RAM_FREE_WORK_START 0x3F2594 is set to 0x1000000 (boot value UNVERIFIED).

**Runtime result (Rnd=22, Q human with no input).** P's AI starts in real taiki mode 0 (taiki_reset/em_taiki 0x1845A0), walking per shipped script (x −100…+25). The script itself switches **0x494→1 at update 701** (and every ~786 updates: 1487, 2273, 3059, 3845, …). Each attack visit: header +0x32E read15 walk (timer 20 expires at d≈114 > 96), +0x334 read0b wait 36, then **+0x336 IF cond 4 (0x0600,0x0004)** = opponent-air. With the real grounded opponent it is false: execution skips act23 (+0x33A) and runs the **ELSE action +0x344..0x34B (0x0200,0x2600,0x0001,0x0028)**, leaving 0x4C4=+0x34C and routine (1,0,3,0..2): a jump (pl_mv03/pl_mv037/pl_jump_* real). **No act23 in 6,000 updates; 0x4B0 never set.** Sessions 56–58's act23 therefore depended on the synthetic O[0x157]=1 air predicate.
- **Both CPU (QCPU=1).** Same data + constant Rnd make the two AIs lockstep mirrors. With Rnd=22 (P first) Q enters jump routine (1,0,3,0) on update 617, P's cond 4 runs on 618 while Q is still in jump start (not air) → P also jumps. **Rnd=23** reverses the order branch (logged order Q,P for all 6,000 updates) and the roles (P jumps 617, Q 618). No act23 either way. This is a stub artifact: real Rnd would desynchronize them; act23 frequency in play stays **UNVERIFIED**.
- Every update made exactly two pl_main calls (no extra call: +0x15E stayed 0). Rnd hook calls per update 1–7 (order pick + AI).

**Complete replacement / synthetic / manual inventory.** Original CPU + ELF PT_LOAD, other memory zero. **Only hook: Rnd 0x19F780 → constant (22 or 23)**. Scratch-only instruction semantics added (not hooks): mult/multu/div/divu/mfhi/mflo/nor and COP1 lwc1/swc1/mfc1/mtc1, add/sub/mul/div/abs/mov/neg.s, cvt.w.s/cvt.s.w, c.f/eq/lt/le.s, bc1 (IEEE single; PS2 FPU rounding differences not modeled — used by pl_init/pl_type_set/jump code). Allowlist: 188 original ELF functions, added only by automatic discovery (including CpSnd_* voice request, ef_jmp_set/ef_gr_set effect spawns, water_sd_ck as real code). Setup writes: per slot the 4 bytes above, **PLW[0]=1** (active; real writer not executed, UNVERIFIED), P+0x54C slot base, the 11 CHAR_DATA stores, the copied files, Sys pointer 0x3F2570→zeroed block (Sys[0x124]/pause/round fields zero, not validated), RAM_FREE_WORK_START. Not executed: player_move's chr_dir_sub/pl_lever_set (Q has no input), effect/shell updates (spawned effects never run), collision/hit (Hitck), camera/scroll, game_move_sub/body loop, round init (Player_work_init etc.), loaders, renderer, video timing. Updates are player_move_main calls, **not verified video frames**.

**Conclusion / remaining dependencies.** Real two-slot initialization and the real two-player scheduler run under a single constant-Rnd stub; the valid opponent removes Session 58's invalid hurtbox/air state and shows Honda's act23 site needs a genuinely airborne opponent at the cond-4 check. Next: drive Q with real input (player_move + pl_lever_set with a recorded lever stream) or a non-constant Rnd so the opponent is in the air at P's cond 4; run hit/collision (Hitck) and effect updates; trace player_move's caller game_move_sub for frame cadence. Complete game trace remains **UNVERIFIED**.
### Session 60: act23 reached with a real airborne opponent driven by pl_lever_set (2026-10-25)

**Scope.** Same harness as Session 59 (`try/s59_two.py` build), new ignored driver `try/s60_lever.py`, logs try/s60_{hold,none,at750,at754}.log, `python3 -I`, env `LEV`. The manual unit is now **player_move 0x266FC0** (chr_dir_sub both ways, real **pl_lever_set 0x2673B0** for both, player_move_main, and player_move's post-scheduler tail), one call per numbered update. P = CPU Honda (0x549=1), Q = human Honda (0x549=0).

**Input path used.** For a human slot pl_lever_set reads the raw u16 pad word from **\*(PLW+0x4F0)** at **0x2673D8..2673E0** into +0x50C, derives press/release/change words (+0x510/+0x514/+0x516) and the facing-relative lever +0x4F4 / opponent-relative +0x500 (0xC swap on dir 0xA4 at 0x267444.. / opp_dir 0x1B6 at 0x267520..), and copies lever to +0x206 (0x2674F4). Up = bit 0x1 (Session 18 table). No `sw` writer of +0x4F0 exists in asm, so **Q+0x4F0 → synthetic pad word** (and P+0x4F0 → an unused zero word) is a harness setup write; the real pad-buffer owner is **UNVERIFIED**. The "recorded stream" is the harness writing that word before each update: `hold` = 0x0001 every update, `none` = 0, `atN` = 0x0001 for updates N..N+2 only. For CPU P, pl_lever_set takes 0x2673C0 → 0x267618 and memset-clears P+0x4F4 (36 bytes) each update.

| Q pad stream | Q airborne (+0x157≠0) | P cond 4 at +0x336 on update 757 | Result |
|---|---|---|---|
| none (control) | never | false | ELSE jump +0x344 as Session 59; **no act23 in 6,000 updates** |
| hold up | first 79; repeated jumps (e.g. jump start (1,0,3,0) at 734, air phase (1,0,3,1) from 739) | true (Q routine (1,0,3,1)) | **act23 at update 757**: read23 0x186690, 0x4C4=+0x342, 0x4B0=1, same-call pl_mv037 → routine (1,0,3,0), like Session 58 |
| up on 750..752 | 755..757 | true | **act23 at 757** |
| up on 754..756 | from 759 | false (Q still in jump start) | P jumps; no act23 in 6,000 (Q never jumps again) |

P's walk/wait timeline (attack switch 701, walk to d≈111 on 720, wait to 756) is identical in all four runs; only Q's jump timing changes the cond-4 outcome. Every update made exactly two pl_main calls in order P,Q (Rnd=22, +0x15E stayed 0; no extra call). Thus Honda act23 is now reached **without any synthetic opponent field**: the air predicate comes from Q's real jump (pl_jump_set/pl_delta_ck/pl_mv03x physics) caused by real pl_lever_set input processing, and the window is "Q past its ~5-update jump start and still airborne when P's cond 4 executes".

**Complete replacement / synthetic / manual inventory (delta from Session 59).** Hooks: **Rnd 0x19F780 → 22** (only order/AI randomness) and **memset 0x119148** libc substitute (writes n bytes of value, returns dst; only observed call (P+0x4F4, 0, 36) once per update from pl_lever_set's CPU arm). Scratch-only instruction semantics as Session 59 plus **daddiu/daddu** (64-bit adds in player_move/pl_lever_set). Allowlist 197 original functions by automatic discovery (adds player_move, chr_dir_sub, pl_lever_set, pl_yusen_set, rnd_check_next, rnd_ck_lev0, pl_jump_set, pl_delta_ck, read23, …). Setup writes: Session 59 list plus P/Q+0x4F0 pad pointers; per-update pad word is the only manual per-update write. Still not executed: player_move's caller game_move_sub/body loop, Hitck collision, effect/shell updates, camera/scroll, real pad driver, round init, loaders, video timing. Updates are player_move calls, **not verified video frames**.

**Conclusion.** Conditional reachability of Honda act23 now holds through the real two-player update with a real airborne opponent and real input processing, under a constant Rnd, a memset substitute, and a hand-fed pad word. Frequency in play, interaction with hit/collision (Q's jump could be interrupted), and true frame cadence remain **UNVERIFIED**. Next: game_move_sub cadence plus Hitck; replace the pad pointer with the real pad-buffer setup.

### Session 66: game_move_sub cadence + Hitck_move (2026-10-25)

**Milestone 1, static (asm, no stubs).** `game_body` 0x191D60 jumps through `game_body_jmp` 0x389ED0 on `Sys+0x4` (load, init, sync, round 0x192260, main 0x192660, wait 0x192950, score 0x192B90, ...). game_body is itself only referenced from data 0x389EA8; that it runs once per vsync is **UNVERIFIED**. Callers of **game_move_sub 0x193D90**: body_round 0x192638 (after training_check 0x192630), body_main 0x1928F0, body_wait 0x192B68, body_score 0x193170, PlDemoMove 0x195B90 (from demo_play00 0x2D615C / demo_play01 0x2D6198). Round/wait/score/demo follow it with game_sort_sub + GameTransSet.

**body_main gates.** Sys+0x32≠0 skips everything (0x192670). CS pause: CS_PauseCheck 0x192684 only when Sys+0x107==0; while CS_Pause_Work≠0, CS_PauseMove 0x19269C runs instead and no game_move_sub. Net mode (Sys+0x46) match_IO_read 0x192724 may exit before moving. Then once per frame: Sys+0x1C++ (0x1927CC), Sys+0x120++ saturating at 0xFFFFFFF0 (0x1927D4..EC), **turbo_check 0x1927F0**. Loop head 0x1927F8: training_check, game_round_end_ck 0x192800, (Sys+0x107≠0 → round-result path 0x192814..0x1928E4), nando_move 0x1928E8, **game_move_sub 0x1928F0**. Then if Sys+0x118≠0 and Sys+0x107==0 (0x192900/0x19290C): clear +0x118, set +0x116=1, **branch back to 0x1927F8** (0x192920) → a second game_move_sub in the same frame, without the frame counters. turbo_check 0x194DD0: clears +0x118, sets +0x116=1; if turbo on (+0x117) decrements +0x119; at 0 reloads from +0x11A, sets +0x118=1, +0x116=0. So **turbo = one extra full update every Sys+0x11A frames**.

**game_move_sub order** (all addresses are the jal):
1. Sys+0x124 = 0 (0x193D9C). If Sys+0x125≠0: Sys+0x126-- (0x193DB8); at 0 → +0x125--, +0x126=+0x127 (0x193DD8/0x193DE8), else Sys+0x124=1 (0x193DF4). +0x124 = "freeze this update" (slow-motion counter pair; name UNVERIFIED).
2. **player_move 0x193DF8** (always). Inside, pl_lever_set ×2 + player_move_main are skipped when Sys+0x124≠0 (0x267024/0x267028); it also clears PLW+0x1A4 for both players (0x267018/0x267020).
3. If Sys+0x124==0 (0x193E08): oshi_move 0x193E10, **check 0x193E18** (0x1460A0: player_check, pshl_pl_check, pshl_pshl_check, na_check: the player/projectile collision), **plt_move 0x193E20**, ScrollMainMove 0x193E28, **camera_move(1) 0x193E30**, fog_move 0x193E38; then if (P+0x1A4 | Q+0x1A4)==0 (0x193E44..54, lbu player_work+0x1A4/+0x774): **stage_set_move 0x193E5C**, **Hitck_move(0x80) 0x193E64**, Work_move 1,4,7 (0x193E6C/74/7C); then Work_move 0,3 (0x193E88/90).
4. Always: Work_move 2,5,6 (0x193E9C/A4/AC), **suv_disp_timer 0x193EB4**, SerifuMove 0x193EBC.
So during a freeze only players' lever/main are skipped inside player_move while Work lists 2/5/6, the timer and serifu still run; P/Q+0x1A4 set during the update suppresses stage, Hitck and Work 1/4/7 (meaning of +0x1A4 UNVERIFIED, probably hit-stop).

**Hitck_move 0x2D8580.** Walks `Hitck_chain_top[a0&0x7F]` (0x3F253C; 0x80→ list 0), calling node+0x10(node), next = node+0xC. Push_hitck 0x2D8860 unlinks (callers: pshl* move functions); Pull_hitck_end/top/prev have **no direct jal callers** (registration path UNVERIFIED). Hitck_move is not the player hit check; that is `check` above.

**Milestone 2 (ee_interp, try/session66_hitck.py, log try/session66_hitck.log, python3 -I).** Same build and Q-hold pad stream as Session 60 (stubs: Rnd 0x19F780→22, memset 0x119148 substitute, pad word fed at a scratch buffer pointed to by +0x4F0), plus Hitck_move(0x80) after each player_move, 800 updates. Result: Hitck_chain_top[0] stayed 0 on all 800 updates, Hitck_move called no node; act23 still at **update 757**. So with no pshl spawned, Hitck_move has no effect on the act23 path. Hooks: Rnd 822, memset 800. check/oshi/plt not run (not part of this unit).

**Real pad buffer for +0x4F0: not found.** No asm store with offset 0x4F0 and no matched src writes `lever_src`; readers are pl_lever_set 0x2673D8, cmd_buff_set 0x3448D0, TrainingControll 0x343868.. (writes the dummy's pad through the pointer), CS_PauseCheckSub 0x2DB0CC (bit 0x10). The pointer is likely set by a block copy/init (UNVERIFIED); the harness still uses a synthetic buffer.

### Session 67: lever_src (PLW+0x4F0) writer found (2026-10-26)

**Milestone 1, static (asm, no stubs).** Session 66 missed the writer because it is a store to the absolute symbol `player_work + 0x4F0`, not a base+0x4F0 store. Writers:
- **sw_set 0x19F7D0** (called from **MainGame 0x2D6C40**): P+0x4EC = &Psw (0x19F7E4), Q+0x4EC = &Psw+0x14 (0x19F7F4, player_work+0xABC); sw_data_conv_sub 0x19F8A0 for slots 0 and 1 (0x19F7F8/0x19F800) converts Psw → Csw (sh Csw+0/+2/+4/+6 at 0x19F984..0x19F9E8); then **P+0x4F0 = &Csw 0x49D580 (0x19F818)**, **Q+0x4F0 = &Csw+0x14 (0x19F828, player_work+0xAC0)**. Then TrainingControll if Sys+0x46==3, else replay record/play by Sys+0x4D.
- **match_IO_get 0x19C780..** (net): +0x4EC = &NetPsw / +0x14 (0x19C858/0x19C874), **+0x4F0 = &NetCsw 0x469EA0 / +0x14 (0x19C884/0x19C89C)**.
So lever_src = per-slot converted switch word in Csw (stride 0x14), +0x4EC = raw Psw (name `maybe_psw_src`, UNVERIFIED). That sw_set runs once per frame before game_body is UNVERIFIED (only MainGame caller seen; order inside MainGame not traced). Ruled out for this field: pl_init, pl_local_work_init, Work_init_all, body_init (no 0x4F0 store found).

**Harness switch (try/session67_csw.py, log try/session67_csw.log, python3 -I).** Session 66 setup with +0x4F0 pointed at the real targets (P → Csw, Q → Csw+0x14; Session 66 had P/Q at a scratch buffer, Q at offset 0). The Q hold-up word is written straight into Csw+0x14; sw_set/sw_data_conv_sub are not run (Psw→Csw conversion skipped). Stubs: Rnd 0x19F780 → 22 (822 calls), memset 0x119148 substitute (800 calls). Result identical to Session 66: **act23 at update 757**, Hitck_chain_top[0] = 0 on all 800 updates.

**Milestone 2 (check 0x1460A0 + oshi_move under ee_interp): not run** (plan usage was 61–65% at start, above the 60% gate). P/Q collision, its effect on act23 timing, and P/Q+0x1A4 remain UNVERIFIED.

### Session 67b: check() + oshi_move under ee_interp (2026-10-26)

**Harness.** `try/session67b_check.py` (log try/session67b_check.log, `python3 -I`, N=800): Session 67 Csw setup (P+0x4F0 → Csw 0x49D580, Q+0x4F0 → Csw+0x14, Q hold-up word written into Csw+0x14). Each update runs the game_move_sub 0x193D90 order: player_move (0x193DF8); if Sys(\*0x3F2570)+0x124==0: **oshi_move 0x14C8D0** (jal 0x193E10), **check 0x1460A0** (jal 0x193E18); then Hitck_move(0x80) only if (P+0x1A4|Q+0x1A4)==0 (gate 0x193E44..54). plt_move, ScrollMainMove, camera_move, fog_move, stage_set_move, Work_move, suv_disp_timer, SerifuMove still not run. Stubs: **Rnd 0x19F780 → 22 (823 calls), memset 0x119148 substitute (800)**. No new stubs and no new unimplemented instructions; the allowlist grew by automatic discovery (check's callees: hit_checker, hit_check_sub, pl_ck_sub, dist_init, damage_set, gp_judge, pl_gp_calc, dm_tobi, dm_down_init, …).

**Results.**
- **act23 still at update 757**: both collision passes happen after it, so they do not change the Session 60 timing.
- Sys+0x124 was 0 on all 800 updates (no freeze). **P/Q+0x1A4 was 0 at the gate on every update**, so Hitck_move ran every time (chain empty as in Session 66).
- check called player_check, pshl_pl_check and pshl_pshl_check once each per update (800 times each). **na_check 0x1462A0 was never called** (its gate inside check not traced, UNVERIFIED why).
- **Push (oshi_move): updates 794–798.** oshi_check → oshi_set fires; at 794 it writes P/Q+0x19B and P/Q+0x3E, at 795–798 only P/Q+0x3E (push displacement, name UNVERIFIED).
- **Hit (check): update 798.** hit_checker is only called from player_check (jal list of player_check 0x146350), so the hit is **player_check → hit_checker → hit_check_sub → damage_set** (also gp_judge, pl_gp_calc, combo_nando, piyo_calc, dm_set_tobi, Vib_req, CpSnd_pl_vo_Req, Pull_work, pl_all_stop). Most writes go to Q (+0x5, +0x144/145, +0x14D, +0x184..18B, +0x192, +0x19D/19E, +0x1A7, +0x1B8, +0x1D0/1D1, +0x1E2, +0x20A..222, +0x24C/24E, +0x398..39E, +0x530..532) and few to P (+0x143, +0x14D, +0x153, +0x191, +0x1E2), so **P (Honda, after act23) hits Q** (direction from the write pattern only, UNVERIFIED). Small P/Q +0x21C..+0x239 writes on 2 other updates (hitbox/dist work, UNVERIFIED). pl_all_stop ran yet +0x1A4 stayed 0 when read after check; hit-stop then lives in a different field or starts next update (UNVERIFIED; the run stops at 799).

**Milestone 2 (sw_set 0x19F7D0 with Psw fed): not run.** Plan usage was 69% at the start, above the 60% gate. TrainingControll/replay would be skipped anyway (Sys+0x46≠3, Sys+0x4D=0).


### Session 70: hit-stop after check() hit (2026-10-26)

**Scope and dependencies (apply to every runtime result below).** Scratch harnesses `try/session70_fast.py` and `try/session70_scheduler.py`, run with `python3 -I`, 860 zero-based updates, inherit Session 67b synthetic player/Sys/asset setup and Q hold-up. Real ELF instructions execute via ee_interp; all symbol ranges are allowed up front (no function substitution from allowlisting). The only stubs are **Rnd 0x19F780 → 22** and **memset 0x119148 → Python byte fill**. Boot initialization, full frame/game behavior and real hardware timing remain **UNVERIFIED**. No src/, PLW.txt or interpreter edits.

**Milestone 1.** `session70_fast.py` retains player_move → oshi_move 0x14C8D0 → check 0x1460A0 → gated Hitck_move, using game_move_sub's calls/gate at 0x193DF8..0x193E54. act23 remains tick 757. At hit tick **798**, **hs_timer_set writes P+0x14D=10 at 0x14774C and Q+0x14D=10 at 0x147754**. P counts 10→0 on ticks **799–808**, at **pl_move0 0x268698**, the delay-slot store before hs_char_move (jal 0x268694); ordinary movement is bypassed by the nonzero timer branch 0x26862C..0x2686B0. Q retains 10 at tick 799, then counts 10→0 on **800–809** at **pl_dm_init1 0x26DB58**. Its positive-timer branch is 0x26DB70..0x26DB84, and its zero path clears the timer at 0x26DB98. Thus the loaded hit-stop counter is **10**, with different countdown phases for attacker/defender; a universal ten completely frozen rendered frames is **UNVERIFIED**. Dependencies: the two stubs above and the inherited synthetic state.

**Collision-off +0x1A4.** Both flags are zero at every post-check gate through tick **859** (gate addresses 0x193E44..0x193E54), including the hit/countdown. Store interception includes unchanged writes: the only observed writer is **pl_to_clr 0x2728E8**, writing zero (P four stores, Q 31 across the run); after the hit it fires for P at 819 and Q twice at 847. No nonzero writer executes in this trace. This flag is not the hit-stop counter in this scenario. Dependencies: Rnd/memset stubs above; general behavior outside this trace **UNVERIFIED**. Sys+0x124 never freezes this loop (gate 0x193E00..0x193E08). Hook totals: Rnd 886, memset 860.


**Milestone 2.** Below the 60% usage gate (29% after milestone 1), `try/session70_scheduler.py` adds **plt_move 0x29A0D0**, then **camera_move(1) 0x145DB0**, after check and before Hitck_move, matching jal sites **0x193E20 / 0x193E30**. ScrollMainMove at 0x193E28 and the other omitted Session 67b scheduler calls remain omitted; scroll state is inherited synthetic/ELF data, so camera behavior in a full frame remains **UNVERIFIED**. Then `try/session70_psw.py` adds **sw_set 0x19F7D0 before player_move**, feeding Psw 0x49D5D0=0 and Psw+0x14=1 each tick instead of writing Csw directly. sw_data_conv_sub reads Psw at **0x19F8CC**, preserves directional bits via **0x19F97C**, writes Csw at **0x19F9A4**, and writes edge words at **0x19F9C4 / 0x19F9E8**. sw_set installs +0x4EC at **0x19F7E4 / 0x19F7F4**, and +0x4F0 at **0x19F818 / 0x19F828**; training/replay branches **0x19F82C..0x19F890** take neither callback in this Sys setup. Dependencies for both runs: **Rnd 0x19F780 → 22 and memset 0x119148 byte fill**, no added stubs; synthetic setup as above.

All three completed 860-tick runs give act23 at 757, zero Sys freeze, zero +0x1A4 at every gate, identical 714 changed stores in the watched +0x140..+0x1FF range after tick 789, and the same 35 +0x1A4 zero stores. This equivalence is scoped to those observations and the call/writer addresses above, not the whole memory image. Hook totals in each: Rnd 886, memset 860. `python3 -I` runs exit successfully; summary-only comparison of parsed logs confirms identical watched stores. Usage after milestone 2: 32%. The initial auto-discovery `session70_hitstop.py` run was superseded and stopped; completed evidence is in `session70_fast`, `session70_scheduler`, and `session70_psw` logs. Next: expand the omitted scheduler initialization/order before claiming full-frame behavior; investigate paths that actually set +0x1A4 nonzero (not observed here).

### Session 71: collision-off flag writers (2026-10-26)

**Milestone 1 — scope.** `python3 -I try/session71_scan.py` scans original ELF instructions inside configured function ranges, selecting sb/sh/sw/sq with immediate exactly 0x1A4. It finds **297 stores, 146 with a nonzero source-register number**; all 146 are **sb ...,0x1A4(s0)**. A nonzero register number alone does **not** prove a nonzero value or PLW provenance. This is a direct-offset inventory, not an exhaustive alias/overlapping-store analysis; completeness for all ELF writers is **UNVERIFIED**. No stubs or interpreter edits in this scan. Instruction offsets in data, function-size declarations such as pit02_mv05's 0x1A4, and loads at +0x1A4 are not writer evidence.

**Verified executable prefixes.** `python3 -I try/session71_prefix.py` starts each candidate function with a0=synthetic W=0x1000000, zeroed work bytes (ELF-loaded RAM), one selected byte +0xB0/B1/B2/B3=1, and +7=0. It allows only that function and stops immediately after the candidate store. **79/146 prefixes reach the store, all writing value 1 at W+0x1A4**. This proves base-register provenance and a feasible setting path for these 79; it does not establish that a real match reaches their callers. No hooks/stubs, assets, Rnd or memset substitutions are used. Table below records successful synthetic gate input and all conditional branch PCs traversed before the store; those PCs identify local gate evidence, not a complete symbolic predicate. Remaining 67 are listed separately as **UNVERIFIED runtime prefixes**, rather than treating coincidental offset/source-register matches as equivalent proof.

**Targeted caller/gate trace (no stubs).** `python3 -I try/session71_target.py` executes original ELF dispatch from **pl0b_special 0x1E74F0**, selecting halfword PLW+0x200=5 and byte PLW+7=1. ELF table **0x38D5B0[5] = 0x1E7DE0 (pl0b_sp5)**, then **0x38D630[1] = 0x1E7E40 (pl0b_sp51)**. The latter tests signed byte **+0xB0 at 0x1E7E4C**, branch **0x1E7E50**: nonzero increments +7 to 2 at **0x1E7E6C**, writes timer +0x1C=50 at **0x1E7E70**, then **0x1E7E7C writes +0x1A4=1**, in the delay slot of jal pl_spcom_ef **0x1E7E78**. The trace halts at that store before executing the effect callee. With +0xB0=0 it makes no flag store, leaves +7=1/timer=0, and reaches pl_char_move **0x1A3110**; the trace stops at that callee boundary. Both traces use synthetic work/state, no boot or pad-to-move setup. Full function completion, natural move selection and full-frame behavior remain **UNVERIFIED**. These results have **no Rnd/memset stub dependency**.

Other verified local examples: **pl00_sp41 0x1C4870** gates on **+0xB1** (load **0x1C487C**, branch **0x1C4880**), then writes **1 at 0x1C48A4**; **pl26_sp61 0x2459A0** gates on **+0xB0** (load **0x2459AC**, branch **0x2459B0**), writes **1 at 0x2459C8**, then selects effect arguments using +0x157 at **0x2459CC..0x2459F4**. That effect-selection byte does not gate the preceding flag store. Stub dependencies: none for the executable prefixes/static instruction inspection. **pl_mv0F1 0x26C730** statically loads +0xB0 after calling pl_char_move (jal **0x26C73C**), branches at **0x26C748**, and loads constant 1 at **0x26C754** before sb **0x26C768**; reaching this store from function entry is **UNVERIFIED** in the prefix probe (callee boundary reached first).

<details>
<summary>Verified setting prefixes: function, store PC, synthetic input, branch PCs (no stubs)</summary>

| Function | Store PC (value 1) | Input byte = 1 | Branch PCs before store |
|---|---|---|---|
| pl00_sp41 | 0x1c48a4 | +0xb1 | 0x1c4880 |
| pl00_sp51 | 0x1c4a44 | +0xb0 | 0x1c4a20 |
| pl01_sp51 | 0x1c74f4 | +0xb0 | 0x1c74d0 |
| pl03_sp21 | 0x1cc774 | +0xb1 | 0x1cc750 |
| pl03_sp31 | 0x1ccc44 | +0xb0 | 0x1ccc20 |
| pl03_sp51 | 0x1cce94 | +0xb0 | 0x1cce70 |
| pl04_sp51 | 0x1cf454 | +0xb1 | 0x1cf430 |
| pl05_sp61 | 0x1d35b0 | +0xb0 | 0x1d358c |
| pl05_sp81 | 0x1d3904 | +0xb0 | 0x1d38e0 |
| pl05_sp91 | 0x1d3ad4 | +0xb0 | 0x1d3ab0 |
| pl05_spa1 | 0x1d3c94 | +0xb0 | 0x1d3c70 |
| pl06_sp41 | 0x1d5cb4 | +0xb0 | 0x1d5c90 |
| pl08_spa1 | 0x1de374 | +0xb0 | 0x1de350 |
| pl09_sp51 | 0x1e0bd4 | +0xb1 | 0x1e0bb0 |
| pl09_sp61 | 0x1e10b4 | +0xb1 | 0x1e1090 |
| pl09_sp71 | 0x1e136c | +0xb1 | 0x1e1350 |
| pl0b_sp51 | 0x1e7e7c | +0xb0 | 0x1e7e50 |
| pl0b_sp61 | 0x1e8024 | +0xb0 | 0x1e8000 |
| pl0d_sp051 | 0x1f02dc | +0xb0 | 0x1f02b0 |
| pl0d_sp071 | 0x1f04e4 | +0xb0 | 0x1f04c0 |
| pl0d_sp0b1 | 0x1f0f34 | +0xb0 | 0x1f0f10 |
| pl0e_sp001 | 0x1f3844 | +0xb1 | 0x1f3820 |
| pl0e_sp091 | 0x1f3a14 | +0xb1 | 0x1f39f0 |
| pl0e_sp061 | 0x1f4a04 | +0xb0 | 0x1f49e0 |
| pl0f_sp041 | 0x1f8db4 | +0xb1 | 0x1f8d90 |
| pl0f_sp051 | 0x1f8f54 | +0xb0 | 0x1f8f30 |
| pl0f_sp071 | 0x1f9304 | +0xb0 | 0x1f92e0 |
| pl0f_sp0b1 | 0x1f9ba4 | +0xb0 | 0x1f9b80 |
| pl0f_sp0e1 | 0x1fa1c4 | +0xb1 | 0x1fa1a0 |
| pl10_sp51 | 0x1fccb0 | +0xb1 | 0x1fcc90 |
| pl10_sp61 | 0x1fcfc0 | +0xb1 | 0x1fcfa0 |
| pl11_sp71 | 0x201980 | +0xb1 | 0x201960 |
| pl18_spc1 | 0x218054 | +0xb0 | 0x218030 |
| pl1b_sp31 | 0x221dd4 | +0xb1 | 0x221db0 |
| pl1b_sp41 | 0x221fa4 | +0xb1 | 0x221f80 |
| pl1c_sp71 | 0x225c24 | +0xb1 | 0x225c00 |
| pl1c_sp81 | 0x225df4 | +0xb0 | 0x225dd0 |
| pl1c_sp91 | 0x226168 | +0xb0 | 0x226140 |
| pl1d_sp71 | 0x229248 | +0xb0 | 0x229220 |
| pl1d_sp81 | 0x229568 | +0xb1 | 0x229540 |
| pl1d_sp91 | 0x229b38 | +0xb0 | 0x229b10 |
| pl1e_sp21 | 0x22bb04 | +0xb0 | 0x22bae0 |
| pl1e_sp91 | 0x22cc4c | +0xb0 | 0x22cc38 |
| pl1f_sp71 | 0x230494 | +0xb0 | 0x230470 |
| pl21_sp41 | 0x234aa4 | +0xb1 | 0x234a80 |
| pl21_sp51 | 0x234c54 | +0xb0 | 0x234c30 |
| pl21_sp71 | 0x235084 | +0xb0 | 0x235060 |
| pl21_spb1 | 0x2356e0 | +0xb0 | 0x2356c0 |
| pl22_sp31 | 0x2378a4 | +0xb1 | 0x237880 |
| pl22_sp81 | 0x238594 | +0xb1 | 0x238570 |
| pl24_sp51 | 0x23e884 | +0xb0 | 0x23e860 |
| pl24_sp61 | 0x23eb28 | +0xb0 | 0x23eb10 |
| pl24_sp71 | 0x23f634 | +0xb1 | 0x23f610 |
| pl25_sp51 | 0x242094 | +0xb1 | 0x242070 |
| pl25_sp61 | 0x242318 | +0xb1 | 0x2422f0 |
| pl25_sp71 | 0x2426c4 | +0xb1 | 0x2426a0 |
| pl25_sp91 | 0x242e14 | +0xb1 | 0x242df0 |
| pl25_spb1 | 0x2431a8 | +0xb1 | 0x243180 |
| pl26_sp61 | 0x2459c8 | +0xb0 | 0x2459b0 |
| pl26_sp81 | 0x246264 | +0xb0 | 0x246240 |
| pl27_sp61 | 0x2489e4 | +0xb0 | 0x2489c0 |
| pl27_sp71 | 0x2491e4 | +0xb0 | 0x2491c0 |
| pl28_sp41 | 0x24ac54 | +0xb0 | 0x24ac30 |
| pl28_sp51 | 0x24adf4 | +0xb0 | 0x24add0 |
| pl29_sp71 | 0x24e704 | +0xb0 | 0x24e6e0 |
| pl2a_sp51 | 0x252064 | +0xb0 | 0x252040 |
| pl2a_sp61 | 0x252584 | +0xb0 | 0x252560 |
| pl2a_sp71 | 0x252974 | +0xb0 | 0x252950 |
| pl2b_sp41 | 0x254a84 | +0xb1 | 0x254a60 |
| pl2b_sp51 | 0x254e74 | +0xb0 | 0x254e50 |
| pl2c_sp51 | 0x257ff4 | +0xb0 | 0x257fd0 |
| pl2c_sp61 | 0x2582b4 | +0xb0 | 0x258290 |
| pl2c_sp81 | 0x2584d4 | +0xb0 | 0x2584b0 |
| pl2c_sp91 | 0x258624 | +0xb0 | 0x258600 |
| pl2d_sp051 | 0x25b38c | +0xb0 | 0x25b360 |
| pl2d_sp071 | 0x25b6f4 | +0xb0 | 0x25b6d0 |
| pl2d_sp0b1 | 0x25c0b4 | +0xb0 | 0x25c090 |
| pl2e_spc1 | 0x260634 | +0xb0 | 0x260610 |
| pl2e_spd1 | 0x260b64 | +0xb0 | 0x260b40 |

</details>

<details>
<summary>Remaining direct-offset candidates (runtime setting prefix UNVERIFIED)</summary>

- pl00_spa1 at **0x1c4f80**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl01_sp41 at **0x1c7138**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl01_sp91 at **0x1c7b4c**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl02_sp31 at **0x1ca640**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl02_sp51 at **0x1cacf0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl04_sp81 at **0x1d07b4**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl06_sp61 at **0x1d6820**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl07_sp41 at **0x1d8b64**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl07_sp601 at **0x1d96a0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl07_sp71 at **0x1d9a50**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl08_sp63 at **0x1dd0b8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl08_sp7d at **0x1ddc90**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl08_sp81 at **0x1dddc0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl08_sp91 at **0x1de0b0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0a_sp061 at **0x1e3cd0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0a_sp0b1 at **0x1e51c0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0a_sp0e1 at **0x1e5a90**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0b_sp71 at **0x1e8390**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0c_sp61 at **0x1ecb04**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0c_sp71 at **0x1ed0b4**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0d_sp091 at **0x1f0af8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0e_sp07005 at **0x1f4fb0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0e_sp0d1 at **0x1f5950**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl0f_sp0a1 at **0x1f9860**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl11_sp61 at **0x2011c0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl12_sp51 at **0x203948**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl12_sp61 at **0x203ba8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl13_sp01 at **0x205930**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl13_sp71 at **0x206840**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl13_sp81 at **0x207050**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl14_sp31 at **0x208e38**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl14_sp51 at **0x2092a4**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl14_sp91 at **0x209e28**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl15_sp71 at **0x20c910**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl15_sp81 at **0x20ceec**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl15_spa1 at **0x20d3c0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl16_sp31 at **0x20f91c**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl16_sp71 at **0x210030**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl17_sp91 at **0x212f8c**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl17_spa1 at **0x2139d8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl18_sp11 at **0x216328**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl18_spa1 at **0x217af8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl19_sp71 at **0x21aa58**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl19_sp91 at **0x21b648**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl1a_sp31 at **0x21d6d8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl1a_spa1 at **0x21f108**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl1b_sp71 at **0x2223c0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl1b_spa1 at **0x222cb8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl1e_spb1 at **0x22d108**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl1f_sp61 at **0x22fd10**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl20_sp71 at **0x2326b4**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl20_sp81 at **0x2328d4**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl22_sp41 at **0x237a80**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl23_sp51 at **0x23a8d0**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl23_sp61 at **0x23ac10**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl26_sp71 at **0x245e0c**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl26_sp74 at **0x24606c**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl29_sp61 at **0x24e34c**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl29_sp81 at **0x24ec40**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl2d_sp091 at **0x25bc88**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl2d_sp121 at **0x25c940**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl2e_sp71 at **0x25f468**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl2e_sp91 at **0x2600b8**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl2f_sp01 at **0x263194**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl2f_sp11 at **0x263a10**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl2f_sp21 at **0x263c04**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.
- pl_mv0F1 at **0x26c768**: sb from nonzero-numbered register; prefix did not reach store; no nonzero runtime claim.

</details>


**Milestone 2 — bounded lifetime (usage 48% before starting, 52% after).** `python3 -I try/session71_lifetime.py` repeatedly executes the real **pl0b_special → pl0b_sp5** dispatch, starting +0x200=5, +7=1, +0xB0=1. Each slice stops **before its first external callee**, restores caller register/stack state, retains work memory, and re-enters the dispatcher. There are **no hooks/stubs**. Setting slice 0 writes +0x1C=50/+7=2/+0x1A4=1 as above and stops at pl_spcom_ef **0x2C3540**. With step 2, slices 1–49 enter **pl0b_sp52 0x1E7EA0**, decrement signed halfword +0x1C at **0x1E7EAC..0x1E7EB8**, take bgtz **0x1E7EBC**, leave the flag 1, and stop at pl_char_move **0x1A3110**. Slice 49 has timer 1. Slice 50 decrements 1→0, falls through, increments +7 to 3 at **0x1E7ECC**, and clears +0x1A4 at **0x1E7ED4** (delay slot of jal shl_super_time_set **0x1E7ED0**), then stops at that callee **0x298D20**. Thus the local countdown path can clear the flag after 50 countdown **invocations**. A 50-frame lifetime is **UNVERIFIED**: omitted effect/animation callees, caller scheduling and interruptions could alter state. This is not a completed function/frame trace. Separately, **pl_to_clr 0x2728C0** unconditionally clears this byte at **0x2728E8** before its first conditional branch; this is another lifetime-ending store (Session 70 observed it, with that session's Rnd/memset dependencies).

**Collision/check gate effects.** In the same no-stub script, four independent controls set (P+0x1A4,Q+0x1A4) to (0,0), (1,0), (0,1), (1,1), at actual player_work **P=0x481780, Q=0x481D50**; Sys pointer **0x3F2570** points to synthetic zeroed storage **0x1001000**. Executing **check 0x1460A0** from entry with either byte nonzero takes **0x146124 or 0x146134 → 0x1461EC**, and returns normally in this Sys setup. It skips the block **0x14618C..0x1461E8**, including dist_init calls and **pshl_pshl_check (jal 0x1461A4), player_check (jal 0x1461C4), pshl_pl_check (jal 0x1461E4)**. Entry reset stores **0x1460AC..0x1460F8** and tail **0x1461EC onward** still execute; this flag does not make check an immediate no-op. The (0,0) control reaches the first real dist_init **0x146750** and stops at its boundary. No collision callee substitution is used.

Separately executing the unmodified **game_move_sub gate slice 0x193E40 onward** loads P/Q flags at **0x193E44/0x193E4C**, ORs them at **0x193E50**, and branches at **0x193E54**. Either nonzero byte reaches **0x193E88**, bypassing **stage_set_move (jal 0x193E5C)** and **Hitck_move(0x80) (jal 0x193E64, argument delay slot 0x193E68)**, plus the intervening Work_move calls. Both-zero reaches stage_set_move **0x2D53D0** and stops before that callee; the downstream Hitck_move call is verified statically, not executed by this slice. Neither this gate experiment nor the lifetime slices use Rnd/memset stubs. Full scheduler/frame behavior and natural entry into this move remain **UNVERIFIED**.

**Verification/handoff.** Summary-only runs: `python3 -I try/session71_scan.py`, `python3 -I try/session71_prefix.py`, `python3 -I try/session71_target.py`, `python3 -I try/session71_lifetime.py`; assertions check all 51 lifetime snapshots and all four gate controls. Scratch logs/JSON stay under ignored try/. Milestone 1 commit **4df6a9e**; tools/check_commit.sh passes. No src/, PLW.txt or tools/ee_interp.py edits; no matching changes by this session (6,665 INCLUDE_ASM baseline unchanged by this work). Next: finish the 67 unresolved function-entry prefixes by executing real prerequisites with valid state, trace the natural input→move caller chain for a selected writer, then integrate full effect/animation calls before assigning frame durations. Direct-offset inventory does not exclude alias/overlapping writes.


### Session 72: collision-off writer prerequisites (2026-10-26)

**Milestone 1 — real prerequisites, synthetic state, no stubs.** `python3 -I try/session72_prereq.py` tests only Session 71's 67 unresolved candidates, allowing the candidate, **pl_char_move 0x1A3110**, and **char_set3 0x1A33C0**. No hooks, Rnd/memset substitutions, interpreter edits, src/ or PLW.txt edits. **41 additional distinct candidates reach their store and write 1 to synthetic W+0x1A4: 79 → 120 of 146; 26 remain UNVERIFIED setting prefixes.** The 297-store / 146-nonzero-register inventory remains static direct-offset evidence, not an alias/overlapping-write exclusion. Session 71's unresolved list above is historical; the tables below supersede its runtime status.

State is explicit and structurally valid for these executed scalar paths, not a captured match: W=0x1000000, +0xB8 points to two mapped 20-byte synthetic records at W+0x1000; +0x174=W+0x2000 and +0x3A8=W+0x3000 provide mapped table bases. All other work bytes start zero except the selected +0xB0 or +0xB1=1 and +0xB2 countdown. Both records have duration 2, sound halfword +6=0xFFFF, otherwise zero apart from the next record's selected gate (+3 for B0, +2 for B1). This record construction is **not** evidence of natural character asset/move selection; gameplay validity beyond these accesses is UNVERIFIED.

Two modes per gate: **hold** starts +0xB2=2; pl_char_move decrements it at **0x1A3134..0x1A3148**, takes the nonzero branch and returns via **0x1A31D4..0x1A31E8**, preserving B0/B1. **advance** starts +0xB2=1 and current record flags=0; it advances +0xB8 by 0x14 at **0x1A3150..0x1A3158**, then calls real char_set3 at **0x1A31BC**. char_set3 writes table pointers at **0x1A33E4/0x1A33FC**, copies next-record gates into B1/B0 at **0x1A3408/0x1A3414**, duration/flags at **0x1A3420/0x1A342C**, and takes the sound=-1 branch **0x1A3458 → 0x1A3468**, returning without calling pl_chr_tbl_sd. This is a real conditional path, no sound-call stub.

**Execution scope.** 268 bounded runs (67 × two modes × two gates), limit 3000 scalar instructions each. **84 successful setting prefixes**, 42 per mode, cover 41 distinct candidates (one accepts both tested gates). In every successful run pl_char_move returns to its caller; in all 42 advance successes char_set3 also returns. Each successful writer trace stops immediately after its target store, so **setting function completion remains UNVERIFIED**. These are completed prerequisite callees inside bounded writer prefixes, not completed frames or natural dispatch. Every success asserts exact destination W+0x1A4 and value 1. Stub dependencies for every row: **none**.

| Newly verified function (entry) | Store PC | Successful input byte(s)=1 (both modes) |
|---|---|---|
| pl00_spa1 (0x1c4f40) | 0x1c4f80 | 0xb0 |
| pl01_sp41 (0x1c70f0) | 0x1c7138 | 0xb0 |
| pl01_sp91 (0x1c7b10) | 0x1c7b4c | 0xb0 |
| pl02_sp31 (0x1ca600) | 0x1ca640 | 0xb0 |
| pl02_sp51 (0x1cacb0) | 0x1cacf0 | 0xb0 |
| pl04_sp81 (0x1d0780) | 0x1d07b4 | 0xb1 |
| pl06_sp61 (0x1d67e0) | 0x1d6820 | 0xb0 |
| pl07_sp601 (0x1d9660) | 0x1d96a0 | 0xb1 |
| pl07_sp71 (0x1d9a10) | 0x1d9a50 | 0xb0 |
| pl08_sp63 (0x1dd050) | 0x1dd0b8 | 0xb0 |
| pl08_sp81 (0x1ddd80) | 0x1dddc0 | 0xb0 |
| pl08_sp91 (0x1de070) | 0x1de0b0 | 0xb0 |
| pl0a_sp061 (0x1e3c90) | 0x1e3cd0 | 0xb0 |
| pl0a_sp0b1 (0x1e5180) | 0x1e51c0 | 0xb0 |
| pl0a_sp0e1 (0x1e5a50) | 0x1e5a90 | 0xb0 |
| pl0b_sp71 (0x1e8350) | 0x1e8390 | 0xb0 |
| pl0d_sp091 (0x1f0aa0) | 0x1f0af8 | 0xb0 |
| pl0e_sp07005 (0x1f4f70) | 0x1f4fb0 | 0xb0 |
| pl0e_sp0d1 (0x1f5910) | 0x1f5950 | 0xb0 |
| pl0f_sp0a1 (0x1f9820) | 0x1f9860 | 0xb0 |
| pl11_sp61 (0x201190) | 0x2011c0 | 0xb1 |
| pl13_sp01 (0x2058f0) | 0x205930 | 0xb0 |
| pl13_sp71 (0x206800) | 0x206840 | 0xb0 |
| pl13_sp81 (0x207010) | 0x207050 | 0xb0 |
| pl15_sp71 (0x20c8d0) | 0x20c910 | 0xb0 |
| pl15_spa1 (0x20d380) | 0x20d3c0 | 0xb0 |
| pl16_sp31 (0x20f8e0) | 0x20f91c | 0xb0 |
| pl16_sp71 (0x20fff0) | 0x210030 | 0xb0 |
| pl1b_sp71 (0x222380) | 0x2223c0 | 0xb1 |
| pl1b_spa1 (0x222c80) | 0x222cb8 | 0xb0 |
| pl1f_sp61 (0x22fce0) | 0x22fd10 | 0xb1 |
| pl22_sp41 (0x237a40) | 0x237a80 | 0xb0 |
| pl23_sp51 (0x23a890) | 0x23a8d0 | 0xb1 |
| pl23_sp61 (0x23abd0) | 0x23ac10 | 0xb1 |
| pl29_sp81 (0x24ec00) | 0x24ec40 | 0xb0 |
| pl2d_sp091 (0x25bc30) | 0x25bc88 | 0xb0 |
| pl2d_sp121 (0x25c900) | 0x25c940 | 0xb0 |
| pl2f_sp01 (0x2630d0) | 0x263194 | 0xb0 |
| pl2f_sp11 (0x263960) | 0x263a10 | 0xb0 |
| pl2f_sp21 (0x263b90) | 0x263c04 | 0xb0, 0xb1 |
| pl_mv0F1 (0x26c730) | 0x26c768 | 0xb0 |

**Completed-function control.** `python3 -I try/session72_control.py` runs **pl_mv0F1 0x26C730** in hold/advance modes with gate 0/1 (four assertions pass). With B0=0 after the real prerequisite(s), branch **0x26C748 → 0x26C784** returns to the sentinel through **0x26C78C**: these two zero-gate executions complete the function and leave +0x1A4=0. With B0=1, store **0x26C768** writes 1, +7 increments at **0x26C764**, timer=0x1C is stored at **0x26C770**, then execution stops at actual **pl_oricom_ef 0x2C3770** (jal **0x26C774**); setting-path completion remains UNVERIFIED. Advance controls seed old B0=1 in both cases and next-record B0=0/1, proving the real char_set3 gate update can suppress/permit the setting path. No hooks/stubs in any control.

**Concrete remaining blockers.** The following candidate stores are still only static evidence. “Returns without store” means these four tested inputs completed the function, not that no other input can set it. Boundary names/addresses are actual first unallowed PCs; no callees were substituted. Other state gates and natural prerequisites remain UNVERIFIED. Stub dependencies: none.

| Candidate | Static store PC | Observed outcome across hold/advance B0/B1 controls |
|---|---|---|
| pl07_sp41 | 0x1d8b64 | returns without store |
| pl08_sp7d | 0x1ddc90 | stops at land_pos_ck2 0x299e00 |
| pl0c_sp61 | 0x1ecb04 | returns without store |
| pl0c_sp71 | 0x1ed0b4 | returns without store |
| pl12_sp51 | 0x203948 | returns without store |
| pl12_sp61 | 0x203ba8 | returns without store |
| pl14_sp31 | 0x208e38 | returns without store |
| pl14_sp51 | 0x2092a4 | returns without store |
| pl14_sp91 | 0x209e28 | returns without store |
| pl15_sp81 | 0x20ceec | stops at pl_jump_sub 0x273dd0 |
| pl17_sp91 | 0x212f8c | stops at combo_calc 0x298ac0; returns without store |
| pl17_spa1 | 0x2139d8 | stops at combo_calc 0x298ac0; returns without store |
| pl18_sp11 | 0x216328 | returns without store |
| pl18_spa1 | 0x217af8 | returns without store |
| pl19_sp71 | 0x21aa58 | returns without store |
| pl19_sp91 | 0x21b648 | returns without store |
| pl1a_sp31 | 0x21d6d8 | returns without store |
| pl1a_spa1 | 0x21f108 | returns without store |
| pl1e_spb1 | 0x22d108 | stops at pl_rate_add_y 0x299f60 |
| pl20_sp71 | 0x2326b4 | returns without store |
| pl20_sp81 | 0x2328d4 | returns without store |
| pl26_sp71 | 0x245e0c | stops at pshl26_set 0x2b2080; returns without store |
| pl26_sp74 | 0x24606c | stops at pshl26_set 0x2b2080; returns without store |
| pl29_sp61 | 0x24e34c | stops at pl29_sp6_key_ck 0x24e640 |
| pl2e_sp71 | 0x25f468 | returns without store |
| pl2e_sp91 | 0x2600b8 | returns without store |

**Verification / next.** Scratch scripts and JSON: try/session72_prereq.py/.json, try/session72_control.py/.json (run with python3 -I; summary output only). No unsupported-opcode or instruction-limit result is treated as success. No new full-frame/lifetime assertion; invocation counts remain distinct from frames. Usage 62% start, 66% after Milestone 1; Milestone 2 skipped because usage is not <60%. Next: inspect the returning-without-store candidates' additional gates, then execute a selected remaining prerequisite (e.g. land_pos_ck2 0x299E00 or pl_jump_sub 0x273DD0) with explicit mapped state; retain boundary stops until actual callees complete. Matching baseline was 6,665 INCLUDE_ASM at start; concurrent Match work reduced it to 6,663 by handoff; this RE work changes none. Mechanics milestone was included by concurrent Port commit **6f8405c** after explicit staging; the intended separate commit found nothing left to commit.


### Session 73: remaining collision-off writer gates (2026-10-26)

Usage at entry was **76%** of the five-hour limit; the requested >=70% starting cutoff prevented a new milestone. No new execution, branch inspection, scripts, interpreter edits or stub dependencies were introduced. Session 72 remains the evidence baseline: **120/146** direct-offset nonzero-register candidates have demonstrated W+0x1A4=1 setting prefixes; **26 remain UNVERIFIED**. No alias/overlapping-write exclusion, completed setting functions, natural input dispatch, animation/effect lifetime or frames are established by this session.

Next session, below the usage cutoff: inspect exact extra branches in Session 72's returns-without-store candidates before constructing controls, or execute real land_pos_ck2 **0x299E00** / pl_jump_sub **0x273DD0** with explicit valid mapped state. Existing real prerequisite evidence is pl_char_move **0x1A3110** and char_set3 **0x1A33C0**; see Session 72 for store addresses and controls. New scratch names should use the next session number (session73_* was not created). No stubs; retain concrete boundary stops and distinguish invocations from frames.

### Session 74: returns-without-store gates + land_pos_ck2 (2026-10-26)

**Milestone 1 — exact extra gates (static, from asm; `python3 -I try/session74_gates.py`).** Every Session 72 "returns without store" candidate gates its W+0x1A4 store on a **value of signed byte W+0xB0**, not merely B0≠0; Session 72 only tried B0/B1=1.

| Gate | Branch PC (load PC) | Candidates |
|---|---|---|
| B0 < 0 (`lb 0xB0` → `bgez` skips) | pl07_sp41 0x1D8B40 (0x1D8B3C); pl0c_sp61 0x1ECAE0 (0x1ECADC); pl0c_sp71 0x1ED088 (0x1ED084, after pl_char_move 0x1ED07C); pl20_sp71 0x232690 (0x23268C); pl20_sp81 0x2328B0 (0x2328AC) | 5 |
| B0 == 2 (`bne` vs 2 skips) | pl12_sp51 0x203924; pl12_sp61 0x203B84; pl14_sp31 0x208E14; pl14_sp51 0x20928C (after pl_char_move 0x20927C); pl14_sp91 0x209E04; pl18_sp11 0x216304; pl18_spa1 0x217AD4; pl19_sp71 0x21AA34; pl19_sp91 0x21B624; pl1a_sp31 0x21D6B4; pl1a_spa1 0x21F0E4; pl2e_sp71 0x25F444; pl2e_sp91 0x260094 | 13 |
| B0 ≠ 0, then real combo_calc must return | pl17_sp91 beqz 0x212F60, jal 0x212F78 (store 0x212F8C after); pl17_spa1 beqz 0x2139A8 (after pl_char_move 0x21399C), jal 0x2139C4 | 2 |
| B0 == 1, then real pshl26_set must return | pl26_sp71 bne 0x245DDC, jal 0x245DF0; pl26_sp74 bne 0x24603C, jal 0x246050 | 2 |

In the first two groups the store is the delay slot of `jal pl_spcom_ef` (or precedes any callee for pl14_sp51 0x2092A4), so no callee needs to complete before the store. pl17/pl26 "returns without store" in Session 72 came from the B0=0 runs; their B0=1 runs stop at the callee.

**Controls (`python3 -I try/session74_gatectl.py`, hold mode, Session 72 state, allow candidate + pl_char_move + char_set3, no stubs).** For the 18 B0<0 / B0==2 candidates: B0=0x80 (resp. 2) reaches the static store writing exactly 1 to W+0x1A4 in **18/18**; B0=1 and B0=0 complete without store (36/36). **Demonstrated setting prefixes: 120 → 138 of 146; 8 remain UNVERIFIED** (pl08_sp7d, pl15_sp81, pl17_sp91, pl17_spa1, pl1e_spb1, pl26_sp71, pl26_sp74, pl29_sp61). Which natural moves set B0 to 2 or a negative value is UNVERIFIED (record byte +3 via char_set3 0x1A3414 is the Session 72 path; actual asset values not checked). Setting-function completion remains UNVERIFIED (trace stops at store).

**Milestone 2 — real land_pos_ck2 0x299E00 (`python3 -I try/session74_land.py [extra allowed]`).** Leaf, no callees. Semantics from asm and execution: off = a1 if rec(+0xB8)+4==1 && +5==0 && +6==5 (0x299E00..0x299E1C), else rec+0xB + a1 (0x299E34..0x299E3C); returns **1 iff (s16)(W+0x42 + off) < W+0x20E** (slt 0x299E5C, movz 0x299E68), else 0. pl08_sp7d calls it with a1=-0x18 at 0x1DDC24. Executed: W+0x42=100, +0x20E=0 → 0 (skips land_pos_set); +0x20E=1000 → 1, real land_pos_set completes (+0x20=1, +0x90=0xFFFFF000 at 0x1DDC40..). Both paths then stop at **pl_char_set 0x1A31F0** (unallowed). Allowing pl_char_set/char_set3/catch_hosei0 too, all three cases stop at **pl_chr_tbl_sd 0x2BEBD0**: the unmapped table at W+0x174 (zero) gives a sound id ≠ -1, so the setting store 0x1DDC90 (after catch_hosei0) is still not reached. pl08_sp7d stays UNVERIFIED. Stub dependencies: none. pl_jump_sub 0x273DD0 not run.

Next: map a W+0x174 table record for pl_char_set(a1=2, a2=0x1B) with sound -1 to pass pl_chr_tbl_sd, then catch_hosei0; run real pl_jump_sub / combo_calc / pshl26_set for the remaining 8.

### Session 74b: last 8 collision-off writers (2026-10-26)

Same session, after usage stayed at 8%. All runs use real callees only (no stubs, no interpreter edits). Mapped state adds a pl_char_set record chain: rec = base + *(base + *(W+0x3A0)[a1] + a2*4) with base = *(*(W+0xA0)+0x14) (pl_char_set 0x1A31F0..0x1A3224, tail-jumps char_set3); synthetic tables W+0x5000 / W+0x5100 / base W+0x4000 point every (a1,a2) at one record with duration 2 and sound -1, so pl_chr_tbl_sd is skipped by the real char_set3 branch. This record is synthetic, not asset data.

| Candidate | Store PC | Setting input (Session 72 hold/advance state) | Real callees completed before store |
|---|---|---|---|
| pl08_sp7d | 0x1DDC90 | any B0; land_pos_ck2 returns 0 or 1 (both paths) | land_pos_ck2, land_pos_set (ret 1 path), pl_char_set, char_set3, catch_hosei0 |
| pl15_sp81 | 0x20CEEC | B0==2 after pl_char_move | pl_jump_sub, pl_rate_add, pl_rate_add_x, pl_rate_add_y, land_pos_ck, pl_char_move, char_set3 |
| pl17_sp91 / pl17_spa1 | 0x212F8C / 0x2139D8 | B0≠0 (all tested 1/2/0x80) | combo_calc, super_calc (+ pl_char_move for spa1) |
| pl1e_spb1 | 0x22D108 | entry B0==2 (0x22D0B0 beq), advance mode with next record B0=0 so B0≠2 after pl_char_move | pl_char_move, char_set3 |
| pl26_sp71 / pl26_sp74 | 0x245E0C / 0x24606C | B0==1 | pl_char_move, pshl26_set, Pull_hitck |
| pl29_sp61 | 0x24E34C | B0==1 | pl_char_move, pl29_sp6_key_ck |

Every success asserts exactly one write at the store PC: W+0x1A4 = 1 (`python3 -I try/session74_land2.py pl_char_set char_set3 catch_hosei0`; `python3 -I try/session74_rest.py pl_jump_sub combo_calc pshl26_set pl_rate_add_y pl29_sp6_key_ck pl_rate_add super_calc Pull_hitck pl_rate_add_x land_pos_ck`). pl08_sp7d then stops at the next callee, pl_spcom_ef 0x2C3540.

**Result: 146/146 direct-offset nonzero-register W+0x1A4 candidates have demonstrated setting prefixes.** Still UNVERIFIED: alias/overlapping writes, setting-function completion (traces stop at the store), whether shipped assets ever supply these B0 values/records, natural input dispatch, frames.

### Session 74c: shipped records vs B0 gates (survey, UNVERIFIED) (2026-10-26)

`python3 -I try/session74_assets.py` (reads the user's disc-derived anim files via tools/framedata.py; prints summaries only). For each B0<0 / B0==2 candidate plXX_spNM it collects `pl_char_set` calls with immediate a1/a2 in the sibling handlers plXX_spN0..N5 and reads PL_FRAME byte +3 (B0 source per docs/chardata.md, char_set3 0x1A3414) of every record in that animation. The record-list end test (byte +4 & 0xC0, max 40 records) is an assumption: **UNVERIFIED**.

- Shipped records carrying the gate value were found for **pl15_sp81** (anim 2/0x35, B0 values 0,1,2), **pl1e_spb1** (2/0x30, B0=2) and **pl19_sp71** (2/0x22, B0 values 0,2). For these the asset data can supply the tested gate; which handler runs on which record is still not traced.
- No B0<0 / B0==2 record was found in the immediately set anims for the other 15. pl07_sp4x, pl0c_sp7x, pl12_sp5x/6x, pl14_sp3x/5x, pl18_sp1x have no immediate pl_char_set (anim number computed, e.g. + strength), so they were not checked. Absence is **not** evidence that the store is unreachable.

Next: follow computed pl_char_set numbers (strength offsets) and confirm the record-end flag before treating any absence as meaningful.

### Session 75: B0 gate sources in shipped records (2026-10-26)

**Milestone 1 — PL_FRAME record-list end condition (asm).** Records are 0x14 bytes. char_set3 0x1A33C0 copies byte +3 → B0 (0x1A3410/0x1A3414), +2 → B1, +0 → B2 (duration), +1 → B3 (flags, 0x1A3428/0x1A342C). pl_char_move 0x1A3110: if current record byte +1 & 0x40 (0x1A3124..0x1A312C) the record is held and B3 = -1 (0x1A31CC); else B2 is decremented (0x1A3134..0x1A3148) and at 0 rec += 0x14 (0x1A3150..0x1A3158); if the **previous** B3 & 0x80 (0x1A315C..0x1A3164) the new slot is a jump: rec = base + u32(slot) with base = *(W+0xA0)+0x14 (0x1A316C..0x1A3180); otherwise if the new record's byte +1 & 0x40 B3 is forced to -1 (0x1A3198..0x1A31B8). So the end/jump flags are **byte +1** (0x40 terminal hold, 0x80 next slot is a jump), not byte +4 as the Session 74c script assumed (its walk stopped early). Same rule as tools/framedata.py _Anim. Fixed walk: `python3 -I try/session75_assets.py` (follows jumps, stops on revisit).

**Milestone 2 — computed animation numbers (`python3 -I try/session75_m2.py`, uses tools/charset_calls.py dataflow: a2 = K + W+0x142 strength, ×2 for pl07/pl0c; strength 0..2 = L/M/H per charset_calls convention).** Every one of the 20 B0<0 / B0==2 candidates has a record carrying the gate value in the animation set by its own step-0 handler (plXX_spN0, the step before the store handler):

| Candidate | Gate | Setter (jal PC) | Anim (kind,no) | B0 values in list |
|---|---|---|---|---|
| pl07_sp41 | <0 | pl07_sp40 0x1D8B14 | 2/0x33,0x35,0x37 (0x33+2·str) | -1,0,2,4,6 |
| pl0c_sp61 | <0 | pl0c_sp60 0x1ECAB0 | 2/0x21..0x23 | -1,0,1 |
| pl0c_sp71 | <0 | pl0c_sp70 0x1ED058 | 2/0x36,0x38,0x3A (0x36+2·str) | -1,0,1 |
| pl20_sp71 | <0 | pl20_sp70 0x232660 | 2/0x31 | -1,0,1 |
| pl20_sp81 | <0 | pl20_sp80 0x232880 | 2/0x25 | -1,0 |
| pl12_sp51 | ==2 | pl12_sp50 0x2038F0 | 2/0x15..0x17 | 0,1,2 |
| pl12_sp61 | ==2 | pl12_sp60 0x203B50 (also sp64 0x203CE4 → 2/0x1B..0x1D: 0,2) | 2/0x18..0x1A | 0,1,2 |
| pl14_sp31 | ==2 | pl14_sp30 0x208DDC | 2/0x07..0x09 | 0..4 |
| pl14_sp51 | ==2 | pl14_sp50 0x209258 (also sp54 0x209458 → 2/0x13..0x15: 0,2) | 2/0x10..0x12 | 0,1,2 |
| pl14_sp91 | ==2 | pl14_sp90 0x209DD0 | 2/0x30 | 0,2 |
| pl18_sp11 | ==2 | pl18_sp10 0x2162D4 | 2/0x03..0x05 | 0,1,2 |
| pl18_spa1 | ==2 | pl18_spa0 0x217A9C (also spa5 0x217CE0 2/0x1D, spa8 0x217E80 2/0x2D) | 2/0x27 | 0,2 |
| pl19_sp71 | ==2 | pl19_sp70 0x21A9FC | 2/0x22 | 0,2 |
| pl19_sp91 | ==2 | pl19_sp90 0x21B5EC | 2/0x2D..0x2F | 0,2,3 |
| pl1a_sp31 | ==2 | pl1a_sp30 0x21D680 | 2/0x10..0x12 | 0..5,7,8,10 |
| pl1a_spa1 | ==2 | pl1a_spa0 0x21F0AC (also spa4 2/0x36..0x38, spaa 0x21F608 2/0x3D..0x3F) | 2/0x34 | 0,1,2 |
| pl2e_sp71 | ==2 | pl2e_sp70 0x25F40C | 2/0x22 | 0,2 |
| pl2e_sp91 | ==2 | pl2e_sp90 0x26005C | 2/0x2D..0x2F | 0,2,3 |
| pl15_sp81 | ==2 | pl15_sp80 0x20CE88 | 2/0x35 | 0,1,2 |
| pl1e_spb1 | ==2 | pl1e_spb1 0x22D098 | 2/0x30 | 0,1,2 |

The Session 74c "no B0 found" list was an artefact of the wrong end flag (byte +4) and of skipping computed numbers; 20/20 now have a shipped source. **UNVERIFIED:** that the gate-value record is the current record on a frame where spN1 executes its gate (record order vs step transitions not traced); strength range 0..2 for every handler; natural input dispatch to spN0. pl19/pl2e and pl12/pl14 tables are near-identical per character pair (shared code, not checked further).

Next: trace record index vs handler step for one candidate (e.g. pl20_sp71 2/0x31) with the real anim data mapped into the Session 74 harness, to show the store firing from shipped data.

### Session 75b: stores fired from shipped records (2026-10-26)

`python3 -I try/session75_fire.py NAME CH KIND NO STOREPC [extra allowed]`: maps the character's real anim file (tools/framedata.py entry) at 0x1800000, sets base = *(*(W+0xA0)+0x14) = file start and *(W+0x3A0) = file + u32(file,0) (kind table, as pl_char_set 0x1A31F0..0x1A3224 and framedata _Anim read it), calls real pl_char_set(W, KIND, NO), then calls the store handler once per frame (allowed: handler, pl_char_set, char_set3, pl_char_move; no stubs, PLW otherwise zero). The run stops at the first write from STOREPC.

**Static (`try/session75_snd.py`):** in 19/20 setter anims the first gate-value record is **record index 1** (the record after the first, startup record); pl18_sp11 index 2, pl1e_spb1 index 0. In 15/20 a record before or at the gate carries a sound id (+6 ≠ -1), so char_set3 calls pl_chr_tbl_sd 0x2BEBD0 (0x1A3458), which reaches CpSnd_*_vo_Req / Rnd / pl_speech (pl20_sp71 stops at 0x2BD3F0 on frame 3).

**Executed from shipped data (5/20; each asserts the one write W+0x1A4 = 1):**

| Candidate | Anim | Store PC | Frame (handler calls) | Record (file offset) | B0 |
|---|---|---|---|---|---|
| pl07_sp41 | 2/0x33 (L) | 0x1D8B64 | 3 | 0x5884 (index 1) | -1 |
| pl14_sp31 | 2/0x07 (L) | 0x208E38 | 4 | 0x3630 (index 1) | 2 |
| pl18_sp11 | 2/0x03 (L) | 0x216328 | 4 | 0x4018 (index 2) | 2 |
| pl18_spa1 | 2/0x27 | 0x217AF8 | 4 | 0x4360 (index 1) | 2 |
| pl1e_spb1 | 2/0x30 | 0x22D108 | 3 | 0x44CC (index 0; store when pl_char_move leaves it) | 2 |

So for these five the shipped records do supply the gate, and the store fires on the first handler call after the record's duration has elapsed. **UNVERIFIED:** that the spN0 handler moves to spN1 right after pl_char_set (spN0's own state was not run; the handler was called directly); M/H strength anims (only L run); the other 15 (need the sound path or a run that maps W+0x174/sound tables); frames (handler calls ≠ verified game frames).

Next: map the W+0x174 voice table and allow pl_chr_tbl_sd + CpSnd_*_vo_Req / Rnd / pl_speech to run the other 15; run spN0 for real before spN1.

### Session 75c: remaining 15 stores fired through the real sound path (2026-10-26)

**pl_chr_tbl_sd 0x2BEBD0 needs no W+0x174 table.** char_set3 only adds W+0x174 + 8*rec[+8] into W+0x178 (0x1A33D0..0x1A33E4); pl_chr_tbl_sd dispatches on the sound id itself: (id & 0xF000) == 0x1000 → CpSnd_cm_vo_Req (+ Rnd branches on id & 0xF00, 0x2BEBF0..0x2BED30); == 0x3000 → CpSnd_pl_vo_Req(wk, id & 0xFF) (0x2BED3C..0x2BED4C). The shipped ids in these anims are 0x30xx (e.g. pl20 2/0x31: 12309 = 0x3015). CpSnd_pl_vo_Req calls get_2d_pan (→ fptosi) and sdRequestN (→ tmsndRequest).

`python3 -I try/session75_fire.py NAME CH 2 NO STOREPC pl_chr_tbl_sd CpSnd_pl_vo_Req CpSnd_cm_vo_Req Rnd pl_speech get_2d_pan fptosi sdRequestN tmsndRequest pl_jump_sub pl_rate_add pl_rate_add_x pl_rate_add_y land_pos_ck` (real code only, ELF data as loaded by tools/ee_interp.py, no stubs). Each run asserts exactly one write W+0x1A4 = 1 at the store PC:

| Candidate | Anim | Store PC | Call | Record (file offset) |
|---|---|---|---|---|
| pl0c_sp61 | 2/0x21 | 0x1ECB04 | 3 | 0x534C |
| pl0c_sp71 | 2/0x36 | 0x1ED0B4 | 3 | 0x5B44 (gate read after pl_char_move) |
| pl20_sp71 | 2/0x31 | 0x2326B4 | 4 | 0x4370 |
| pl20_sp81 | 2/0x25 | 0x2328D4 | 4 | 0x5284 |
| pl12_sp51 | 2/0x15 | 0x203948 | 4 | 0x4B04 |
| pl12_sp61 | 2/0x18 | 0x203BA8 | 4 | 0x4184 |
| pl14_sp51 | 2/0x10 | 0x2092A4 | 3 | 0x5164 (gate after pl_char_move) |
| pl14_sp91 | 2/0x30 | 0x209E28 | 4 | 0x3328 |
| pl19_sp71 | 2/0x22 | 0x21AA58 | 4 | 0x56C4 |
| pl19_sp91 | 2/0x2D | 0x21B648 | 4 | 0x5C5C |
| pl1a_sp31 | 2/0x10 | 0x21D6D8 | 4 | 0x5E1C |
| pl1a_spa1 | 2/0x34 | 0x21F108 | 4 | 0x48D4 |
| pl2e_sp71 | 2/0x22 | 0x25F468 | 4 | 0x5500 |
| pl2e_sp91 | 2/0x2D | 0x2600B8 | 4 | 0x5A98 |
| pl15_sp81 | 2/0x35 | 0x20CEEC | 3 | 0x5D78 (gate after pl_char_move) |

"Record" is the record current when the handler call starts. **Result: 20/20 B0-gated W+0x1A4 stores fire from shipped animation records** (light strength / the immediate anim, PLW otherwise zero). **UNVERIFIED:** the spN0 → spN1 hand-over (handlers called directly), M/H strength anims, which allowed sound callees actually executed (only the allow set is recorded), and that handler calls equal game frames.

Next: run spN0 for real and let it select spN1; repeat for M/H strengths.

### Session 75d: real spN0 → spN1 hand-over, all strengths (2026-10-26)

`python3 -I try/session75_chain.py NAME CH STOREPC STRENGTH` (log try/session75_chain.log, disc-derived, not committed). Real anim file mapped as in 75b; W+0x142 = strength; then once per call it runs `tbl[W+0x7]`, where tbl is the special's step table in data (found by its first word plXX_spN0, e.g. pl20_sp7_tbl__560 0x3901C0; pl15_sp8x live in pl15_sp6_tbl__774 0x38EBF0). The step handlers advance W+0x7 themselves (e.g. pl20_sp70 lb/addiu/sb 0x7). A function outside the allow set restarts the whole run with that function allowed (real code, no stubs; cap 60). Functions that got allowed this way include combo_calc, super_calc, Pull_work, pl20_eff_set, pl_char_set, char_set3, pl_char_move, pl_chr_tbl_sd, CpSnd_pl_vo_Req, pl_jump_sub, pl_rate_add, pl_rate_clr(_x/_y), rate_x_dir (list truncated in log lines; UNVERIFIED as complete).

**Result: 60/60 (20 candidates × strength 0/1/2) reach the store with exactly one write W+0x1A4 = 1**, after spN0 runs and hands over to spN1 by itself. Call index of the store (spN0 = call 0): 4 for pl07_sp41, pl0c_sp61, pl0c_sp71, pl14_sp51, pl15_sp81; 5 for the other 14; **18** for pl1e_spb1 (gate is B0==2 at entry and ≠2 after pl_char_move, i.e. when the long anim 2/0x30 leaves its B0=2 record). Anim chosen by strength matches Session 75 (e.g. pl07 0x33/0x35/0x37, pl0c_sp71 0x36/0x38/0x3A). pl20_sp70 forces W+0x142 = 2 (sb 0x142 in the combo_calc delay slot) and sets 2/0x31 with an immediate, so all strengths behave alike there; pl14_sp91, pl18_spa1, pl19/2e_sp71, pl1a_spa1, pl15_sp81 also use one anim for every strength.

**UNVERIFIED:** how input reaches spN0 (W+0x200 special id dispatch not run); other PLW state is zero (no opponent, no hitstop/freeze), so call index ≠ verified game frame; completeness of the auto-allowed list.

Next: drive one candidate from its cmd_*_ck input checker through plXX_sp_tbl dispatch, and from player_move_main so calls map to frames.

### Session 75e: pl20 special 7 via real pl20_special dispatch (2026-10-26)

**Dispatch chain (asm).** pl20 special id 7 is set only by **com_ex_turn_ck 0x231430**: chg_4646k_check(wk, W+0x2F8) == 1 (0x231440..0x23144C), super3_ck == 1 (0x231454), super_ok_ck == 1 (0x231468), pl_super_set (0x23147C), then W+0x200 = 7 (sh 0x231488), W+0xA4 = W+0x1B6, W+0x1AF = 1, **W+0x142 = 2** (0x2314A8, delay slot of pl_com_all_clr). It is the first checker called by pl20_special_ck 0x2312A0. So pl20_sp7x is a level-3 super (super3_ck), command 4646+K (name from the checker; UNVERIFIED as the in-game motion). Other pl20 ids: dshs_ck 0, dshu_ck 1, gdss_ck 2, gdsu_ck 3, head_ck 4, trnp_lmp 5, provoke_hk 6, crzyb_ck 8, trnp_lhp 9, trnp_mhp 0xA, trnp_lmk 0xB, gc20_ck 1/0xC, trnp_lhk/mhk 0xE (immediates before `sh 0x200`). Note pl20_sp_tbl__98 (sdata 0x3F0C70) is the crouching-punch table (pl20_sit_p00, pl_atck_move) used by pl20_atck, not the special table.

**Executed (`python3 -I try/session75_disp.py pl20_sp71 20 2326b4 0 pl20_special 7`).** Every call goes through real **pl20_special 0x231CE0** (table by W+0x200) → **pl20_sp7 0x2325E0** → pl20_sp7_tbl__560[W+7] (0x3901C0), real anim file, W+0x200 = 7, auto-allowed real callees as in 75d (pl20_sp7 added). Result: pl20_sp70 then pl20_sp71 × 5; on call 5 the store 0x2326B4 writes W+0x1A4 = 1 (record B0 = -1, anim 2/0x31), same as the direct run.

**Not done (UNVERIFIED):** running com_ex_turn_ck itself (needs a W+0x2F8 command-buffer state for chg_4646k_check and meter state for super3_ck/super_ok_ck); the caller of pl20_special inside player_move_main (routine W+0x6 / W+0x1F8 path) and so call → frame mapping.

Next: build a W+0x2F8 buffer that makes the real chg_4646k_check return 1 (read its asm), meter for super3_ck; then find the player_move_main → pl20_special call path and run one full frame loop.

### Session 76: pl20 super input + per-frame pl_main loop (2026-10-26)

**M1 (`python3 -I try/session76_input.py`, disc-derived log not committed).** Real com_ex_turn_ck 0x231430 returns 1 and writes **W+0x200 = 7** (sh 0x231488), **W+0x142 = 2** (0x2314A8), W+0x1AF = 1, W+0xA4 = W+0x1B6. Callees run for real (auto-allowed): super3_ck, super_ok_ck, pl_sp_ok_ck_2/1, pl_sp_ok, pl_super_set, super_nando/nando_*, pl_com_all_clr/pl_com_clr/pl_command_clr. State used:
- **W+0x2F8 buffer** (chg_4646k_check 0x2940F0 = charge_check(wk, W+0x2F8, chg_4646k_tbl 0x394030)): buf+5 = 2. charge_check 0x294698 lbu buf+5 ≠ 0, W+0x6 ≠ 0xD (0x2946A4), decrement (sb 0x2946B8) still ≠ 0 → return 1 (0x2946C8). This is the "command completed, still inside its buffer window" path; buf+5 = 0/1 fall through to the chg_check_tbl__715[buf+0] state machine (0x294704) and return 0 here. **UNVERIFIED:** an input sequence through that state machine that sets buf+5 (not built; buf+0/+3 roles unread).
- **Meter (super3_ck 0x297650):** W+0x1E9 = 0 (C groove) → jtbl 0x3D0A60[1] = 0x297680: W+0x1E2 == 0xA8 (168, C level 3). 0xA7 → 0.
- **super_ok_ck 0x297BE0:** W+0x1A6 = 0, W+0x157 = 0 → pl_sp_ok_ck_2(wk,1,1): W+0x4 = 1, W+0x5 = 0 (0x2983A8/0x2983C4), W+0x6 = 1 (stand), W+0x159 = 0 (≠ -1, 0x2983D8 and pl_sp_ok_ck_1 0x298310), W+0x15A < 2 (skips 0x2983F0 block), opponent W+0x3B0 → zeroed PLW (0x15E = 0), W+0xB8/W+0x170 synthetic pointers. W+0x6 = 0xD → 0. Record byte s1+0x1E (0x298620) is not needed for W+0x6 = 1 (same result with 0). Sys (gp_rel) is zero memory.

**M2 call path (asm).** player_move_main 0x2672E4.. calls pl_main(player_work / +0x5D0) → (W+0x4 ≠ 0, 0x2676AC) pl_move_00267DC0 → pl_move_2 (0x267ED8) → pl_special_ck 0x273E00 (W+0x549 == 0, 0x267C00/0x273E0C) → pl_sp_ck_jmp[W+0x1] (0x392BF0 = pl20_special_ck for id 0x20) → com_ex_turn_ck; then pl_move_tbl 0x392160[W+0x5] (0x267C44) → pl_move0 → pl_move0_tbl 0x392180[W+0x6] → **pl_mv08** 0x26B8E0 (W+0x6 = 8) → (W+0x549 == 0) pl_mv08_jmp 0x392630[W+0x1] → **pl20_special** 0x231CE0 → pl20_sp7 → pl20_sp7_tbl__560[W+0x7]. The W+0x1F8 gate named in the brief is not on this path (UNVERIFIED as relevant).

**M2 executed (`python3 -I try/session76_frame.py`).** Real pl_main(W) once per frame from the M1 state, char id W+0x1 = 0x20, real anim file mapped as in 75b, 93 real callees auto-allowed (list in script output). Invocation 0: input accepted, W+0x6 1 → 8, W+0x200 = 7, and pl20_sp70 runs in the same call (W+0x7 0 → 1). Invocations 1-5: pl20_sp71. **Invocation 5: store 0x2326B4 writes W+0x1A4 = 1** (anim 0x31, B0 = -1, W+0x142 = 2), same count as 75e's direct dispatch.

**UNVERIFIED:** invocation = game frame (one player only, opponent zeroed, Sys zero, no hitstop/freeze, no super-freeze screen pause, player_move_main's order/Rnd branch not run); natural input reaching buf+5 (done in 76b).

### Session 76b: natural 4646+K input through the charge state machine (2026-10-26)

`python3 -I try/session76b_motion.py CHARGE HOLD` (sweep log try/s76b_sweep.log, not committed). From the s76 idle/meter state with buf+5 = 0, every frame sets lever2 W+0x500 (lh, low nibble) and new-press W+0x50A (lhu, & 0x770 in chg_ck_shot 0x294A1C when W+0x15A == 0) and calls real pl_main(W) (126 real callees auto-allowed). Sequence: back (8) × CHARGE, forward (4) × HOLD, back × HOLD, forward + kick 0x010 on one frame.
- **chg_4646k_tbl** 0x394030 as u16: `003C 1008 1004 1008 2004 0070` = charge 60, any-back, any-forward, any-back, last forward (0x2000 → chg_ck_shot), kicks.
- **Buffer bytes (W+0x2F8):** +0 state index into chg_check_tbl__715 0x394250 (init/move/wait/levr/shot; chg_ck_init 0x294734 ++, chg_ck_move 0x2947F8 ++, chg_ck_wait 0x2948A8 ++); +1 table step (chg_ck_move 0x294804, chg_ck_levr 0x2949AC); +3 timer (charge count from tbl[0] at chg_ck_init 0x294754, −1 at chg_ck_move 0x2947DC; step timer 12, chg_ck_levr 0x2948F0 −1 → check_reset at 0; 0xC set at 0x2949B4); **+5 = 2, +6 = button: check_ok 0x295E80** (returns 1), the state M1 set by hand.
- **Observed** (CHARGE 61, HOLD 2): buf+3 counts 59 → 1, state 2 on frame 59, state 3 / step 3 timer 12 on frame 61, step 4 on frame 63, kick on frame 65 → W+0x200 = 7 on 65 (same call), **store W+0x1A4 = 1 on frame 70** (super start + 5).
- **Limits:** CHARGE 59 → no super, 60 → super (60 back frames). HOLD 1–11 per direction → super; 12, 13, 16 → none (step timer 12 runs out).

**UNVERIFIED:** same caveats as 76 (one player, zero opponent/Sys, call = frame); raw-pad → lever2 conversion (pl_lever_set) not run, lever2 written directly; punch/other button rejection not tested.

### Session 77: pl20 super in the two-player player_move_main loop (2026-10-26)

`python3 -I try/session77_two.py [INPUT=1] [OPP=1] [MIS=1] [BTN=..] [CH=..] [H=..] [SYSO=off SYSV=v]` (sweep log try/s77_sweep.log, not committed). The script emulates NOR (ee_interp lacks it; pl_lever_set 0x2673EC/0x267400 `not`).

**M1 setup.** Both PLWs at the real player_work 0x481780 / +0x5D0 (size 0xBA0), each W+0x3B0 = the other (0x29839C), W+0x548 = 0/1 (index into Sys+0x158, 0x267E28; meaning as side/player index UNVERIFIED), both char id 0x20, P0 C meter 0xA8, P1 meter 0. gp_rel `Sys` 0x3F2570 points at a real zeroed struct; every read is logged by function: +0x32 (pl_sp_ok_ck_1, pl_nage_ck, pl_here_ck, super_calc, pl_rensya), +0x46 (training_nando_check), +0x107 (sp_gauge_sub), +0x110 (nando_check_ck, training_nando_check), +0x12E/+0x12F (pl_guard_ck), +0x130 (combo_calc, super_calc), +0x132/+0x133 (vit_rcv_sub), +0x13B (pl_sp_ok_ck_1, pl_mv001/011/013/021, pl_nage_ck, pl_win_ck, super_calc), +0x13E (pl_sp_ok_ck_1, pl_mv001, pl_nage_ck), +0x158/+0x159 (pl_move_00267DC0, timer_dec_sub). Real player_move_main 0x2672B0 per frame (W+0x15E/W+0x72E both 0 → real Rnd order branch 0x267320), 123 real callees auto-allowed.
- **Result:** 4646+K written to lever2/new-press as 76b (CHARGE 61, HOLD 2): W+0x200 = 7 on frame 65, **store 0x2326B4 W+0x1A4 = 1 on frame 70 = kick + 5**, P0's own PLW (offset 0x1A4 from player_work). Same as 76b with the opponent PLW live.
- **Sys gates (byte = 1):** +0x13B, +0x13E or +0x32 each → no super (pl_sp_ok_ck_1 0x29832C/0x298338/0x298344). +0x158 = 1 or 3 → super unchanged.

**M2 raw pad (INPUT=1).** lever_src = W+0x4F0, set by sw_set to **Csw 0x49D580** (P0, 0x19F818) / Csw+0x14 (P1, 0x19F828); Csw is converted from Psw 0x49D5D0 by sw_data_conv_sub (not run: Csw written directly). Per frame: real pl_lever_set(P0), pl_lever_set(P1) (player_move order 0x267034/0x267040), then player_move_main. pl_lever_set 0x2673B0: W+0x50C = raw, +0x510 new press, +0x514 release, +0x516 change; W+0x500 lever2 = raw with 4↔8 swapped when W+0x1B6 (opp_dir) ≠ 0 and only one of them held (0x267520..0x2675B8); **W+0x50A = W+0x500 xor previous (0x2675C8)**, i.e. change bits (press and release), not pure new-press; W+0x4F4 (→ W+0x206) same swap on W+0xA4.
- opp_dir 0, raw back 8/forward 4 + kick 0x10: super frame 65, store frame 70. opp_dir 1 (W+0xA4 = W+0x1B6 = 1), raw back 4/forward 8: same frames. Raw directions not mirrored for the facing (MIS=1, either facing): no super.
- Limits through the pad: CHARGE 59 none, 60 → super 64 / store 69; HOLD 11 → store 88 (kick 83), HOLD 12 none; opp_dir 1 with CHARGE 60 HOLD 11 → super 82 / store 87.
- **Buttons:** kick 0x10/0x20/0x40 → super (store kick + 5). **Punch 0x100/0x200/0x400 (either facing) → no super**: buf+5 stays 0 and W+0x200 = 8, not 7; chg_ck_shot 0x294A40 ands the table's 0x0070 with W+0x50A & 0x770. The punch frame then enters combo_punch and the interpreter stops on an unsupported opcode (daddiu 0x298948/0x298950), so the rest of that punch frame is not executed (UNVERIFIED what it starts).

**UNVERIFIED:** call = game frame; hitstop, super-freeze screen pause, Sys+0x124 pause gate (player_move 0x267024 skips lever set and player_move_main) and chr_dir_sub facing update not run (facing set by hand); Psw → Csw button-config conversion; positions/collision of the two PLWs synthetic; opponent only idles.

### Session 78: pl20 super through the real player_move frame (2026-10-26)

`python3 -I try/session78_move.py [X0=..] [X1=..] [A4=0] [PAUSE=1] [BTN=..] [MIS=1]` (logs try/s78_sweep*.log, not committed). Same M1 setup as s77 (both PLWs at player_work 0x481780 / +0x5D0, Sys 0x3F2570 → zeroed struct, Csw 0x49D580 written as the raw pad). Per frame the script now calls only the **real player_move 0x266FC0**, which runs chr_dir_sub(P0,P1) 0x266FD4, chr_dir_sub(P1,P0) 0x266FE8, copies W+0x157 → W+0x158 (0x266FF4/0x267000), clears W+0x1A5 (0x267018), tests **Sys+0x124 (lb 0x267024)**, then pl_lever_set ×2 (0x267034/0x267040), player_move_main 0x267048, pl_yusen_set ×2 (0x267184/0x267190). The script emulates nor, daddiu, daddu and `paddub rd,zero,zero` (chr_dir_sub 0x267658/0x267664 uses paddub/daddiu).
- **Fields set by hand:** W+0x3E x position halfword (read lh by chr_dir_sub 0x267640 opponent / 0x267644 self; the word W+0x3C shows it as x<<16); W+0x1B6 = 0 and W+0xA4 = 0 at start (A4=0); the rest as s77 (W+1, +4, +6, +0x1E2, +0x3B0, +0x4F0, +0x548, anim pointers).
- **chr_dir_sub 0x267640:** d = self.x − opp.x (s16); W+0x1B6 = (d < 0) only when |d| + 8 ≥ 0x11, i.e. |d| > 8 (slti 0x267680, sb 0x26768C); otherwise opp_dir keeps its old value. X0=−100/X1=100 → P0 W+0x1B6 = 1, P1 0; mirrored → 0/1; X0=−9/X1=0 → 1; X0=−8/X1=0 and −4/4 → stays 0 (dead zone).
- **W+0xA4 (dir)** is then set by the game: first write **pl_turn_set 0x2707B0** (value 1, frame 1) with W+0xA4 = 0 at start. So with A4=0 neither facing word is set by hand.
- **Result (natural 4646+K, CHARGE 61 HOLD 2, raw back/forward chosen from the opp_dir chr_dir_sub gives):** W+0x200 = 7 on frame 65, **store 0x2326B4 W+0x1A4 = 1 on frame 70 = kick + 5**, both facings (P0 left and P0 right), unchanged from s77. Raw directions not mirrored for the facing (MIS=1) or positions in the dead zone (opp_dir left 0 while the input assumes 1): no super.
- **Sys+0x124 = 1 (PAUSE=1):** only player_move, chr_dir_sub ×2 and pl_yusen_set ×2 execute (the 0x267028 bnez skips to 0x267050); pl_lever_set and player_move_main never run, W+0x50C/W+0x500 stay 0, W+6 stays 1, W+0x200 stays 0, no store in 78 frames. x positions unchanged with or without the pause (W+0x3C constant even while pl_mv02/pl_walk_sub run 64 times; walk speed source UNVERIFIED, synthetic anim records).
- **Stretch, punch 0x100 (daddiu emulated):** on frame 65 W+0x200 = 8 and W+6 = 8 (pl_mv08), W+7 = 1; real path pl_mv08 → pl20_special → **pl20_sp8 → pl20_sp80**, then pl20_sp81 with combo_calc, super_calc, oricom_atck_ck, pl_chr_tbl_sd, CpSnd_pl_vo_Req, pl_spcom_ef/pl_spcom_ef2/ef_comn_set (effect), pl_spcom_sd. On frame 70 (W+7 = 2) the interpreter stops in get_2d_pan 0x2BEDEC (lwc1, FPU unsupported) under pl_spcom_sd. Kick takes the same W+6 = 8 / W+7 = 1 path through pl20_sp7 (W+0x200 = 7). So 4646+P starts pl20 special 8, not the super (buf+5 = 0, no 0x1A4 store); its name/move id and anim id are UNVERIFIED (W+0x3A0 stays at the synthetic anim offset 0x28).

**UNVERIFIED:** call = game frame; hitstop, super-freeze screen pause (who sets Sys+0x124 not traced), Psw → Csw conversion; walking does not move x in this setup; opponent only idles; W+0x157/W+0x158 meaning.

### Session 79: Psw → Csw via the real sw_data_conv_sub; Sys+0x124 writers (2026-10-26)

`python3 -I try/session79_conv.py [CFG=1] [BTN=..] [X0=.. X1=..]` (log try/s79_cfg.log, not committed). As s78 (real player_move per frame), but the raw pad is written to **Psw 0x49D5D0** (+0x14 per player, P1 0) and the real **sw_data_conv_sub 0x19F8A0** (a0 = player) runs for both players before player_move, so Csw 0x49D580 comes from the game. The script additionally emulates `paddub rd,rs,zero` (= rs, low 64 bits; 0x19F8DC) and dsll32/dsra32 (0x19F968/0x19F978).
- **sw_data_conv_sub 0x19F8A0** (index i, stride 0x14 for Psw/Csw, 0x10 for the buffers): raw = Psw[i] (lhu 0x19F8CC); key_data_buf 0x46A580+0x10·i [k] = raw & **init_key_tbl 0x38AEF0**[k], k = 0..7 (0x19F8E0 loop; table 0x100 0x200 0x400 0x10 0x20 0x40 0x800 0x80, read from the ELF). For each nonzero slot, OR in **key_data_tbl 0x38AF00**[cfg[k]] with cfg = **CS_Option_Work 0x517B50 + 0x20 + 0x10·i**, halfword per slot (lhu 0x19F930; key_data_tbl = 0x100 0x200 0x400 0x10 0x20 0x40 0x700 0x70 0x110 0x220 0x440 0x8010 0). Raw & 0x4000 adds 0x8010 (0x19F960..0x19F970); raw & 0x800F (directions + 0x8000) is kept (0x19F97C). Csw+2 = previous Csw (0x19F9A0), Csw = new (0x19F9A4), Csw+4 = new & ~old (press, 0x19F9C4), Csw+6 = old & ~new (release, 0x19F9E8). The cfg halfwords are written by restore_button_config 0x337C20 (from button_config_buff, sh 0x337C54..); their ELF image is zero, so the script sets cfg by hand (synthetic, identity k → k).
- **Result:** identity cfg, natural 4646+K (raw kick 0x10, CHARGE 61 HOLD 2): Csw equals Psw on every frame (directions and 0x10 pass through), W+0x200 = 7 on frame 65, **store 0x2326B4 W+0x1A4 = 1 on frame 70 = kick + 5**, both facings (X0/X1 swapped too). Unchanged from s78.
- Raw 0x80 (slot 7 → 0x70, all kicks) and raw 0x4000 (→ 0x8010) → same store frame 70. Raw 0x800 (slot 7 → 0x700, all punches) or CFG=1 (every slot → key_data_tbl[0] = 0x100, so raw kick becomes LP) → no super; punch path as s78, stops frame 70 in get_2d_pan 0x2BEDEC (lwc1).
- **Sys+0x124 writers (static, sb …,0x124 after lw %gp_rel(Sys)):** nonzero: **game_move_sub 0x193DF4** (sb 1), **cpu_here00 0x1985E4** and **here_demo00 0x198354** (sb 1, with Sys+0x33++, sdAllSoundOffN: the "here comes a challenger" interrupt, UNVERIFIED). Clear to 0: game_move_sub 0x193D9C (every call, before player_move 0x193DF8), round_work_init, continue_cont, demo_init, esel_sanka_ini, initialize, cpu_here05, here_demo05. game_move_sub: if Sys+0x125 ≠ 0, Sys+0x126−−; nonzero → Sys+0x124 = 1 (player_move skips input + move this call); zero → Sys+0x125−−, Sys+0x126 = Sys+0x127. **So Sys+0x124 is a slow-motion frame skip**, armed by **slow_time_set 0x1482D0** (Sys+0x125 = 0x1E, +0x126 = 0x3C, +0x127 = 5 when W+0x18E = 0, 0x148310..0x148324), called from no_guard_set 0x147A2C, pl_move_2 0x267D04 (W+0x1F7 2 → 3) and dm_calc_die 0x147C58/0x147C8C (KO slowdown, UNVERIFIED); pl0d_sp0e7 0x1F1BB0/0x1F1BD4 also writes +0x125/+0x127. **No writer is in a super/freeze path**: the super-freeze pause does not go through Sys+0x124 (where it lives is UNVERIFIED, not traced). None of these writers was executed.

**UNVERIFIED:** call = game frame; button config values (restore_button_config not run, cfg synthetic); slow-motion cadence (game_move_sub not executed); super-freeze mechanism; FPU (get_2d_pan) not emulated.

### Session 80: the super freeze is W+0x1A4, read by game_move_sub (2026-10-26)

`python3 -I try/session80_writes.py` (log try/s80_writes.log, not committed): the s79 script (real sw_data_conv_sub + real player_move per frame, natural 4646+K) with a write logger on frames 64..70 for every store outside both PLWs (player_work 0x481780 .. +0xBA0) and the stack. Same result as s79 (W+0x200 = 7 frame 65, store 0x2326B4 W+0x1A4 = 1 frame 70).
- **Writes outside the PLWs, frames 64..70 (besides the Psw/Csw/key_data_buf input path and Rnd 0x3F2480/0x3F2484):** pl_guard_ck 0x272014/0x2720C4 → 0x3F24B8/0x3F24B9; frame 65 **pl_super_set 0x274614 → pl_action_flag 0x3F24D8[W+0x548] = 1** and nando_calc 0x199D0C → 0x3F20AC = 3. No write to the (zeroed, synthetic) Sys struct on these frames.
- pl_action_flag is not the freeze: it is set to 1 by every action setter (pl_atck_set 0x2710F0, sake_atck_set, pl_nage_set, pl_guard_set 0x27223C, pl_special_set 0x274540, pl_super_set, pl_gc_set, pl_gc_roll_set, pl_jatck_set) and only reset in pl_init 0x26774C; its readers were not traced (UNVERIFIED meaning: "acted this round").
- **The freeze field is W+0x1A4 itself.** game_move_sub, after player_move (0x193DF8) and the Sys+0x124 skip test (0x193E08), loads **player_work+0x1A4 (P0, lbu 0x193E44) | player_work+0x774 (P1 W+0x1A4, lbu 0x193E4C)**; nonzero → bnez 0x193E54 to 0x193E88, which **skips stage_set_move 0x193E5C, Hitck_move 0x193E64 (hit detection) and Work_move(0x80/1/4/7)** (0x193E6C..0x193E80, a0 in the delay slots); Work_move 0, 3, 2, 5, 6, suv_disp_timer and SerifuMove still run. So during the super flash players still run player_move (the super's own animation advances), while stage, hit checks and the other work lists (effect/object groups, which ones UNVERIFIED) stand still. The Sys+0x124 slow-motion skip (s79) jumps further, to 0x193E9C (a0 = 2 from the 0x193E0C delay slot): only Work_move 2, 5, 6 run.
- Other W+0x1A4 readers: training_check 0x1961C4/0x1961CC and game_round_end_ck 0x193F5C (both players, same pattern).
- So the s71–s79 store 0x2326B4 W+0x1A4 = 1 (kick + 5, pl20 super) is the start of the super freeze.
- **Clear site (s80b, static):** pl20_sp71 0x232680 sets it (only when W+0xB0 < 0, then W+7++ → step 2); **pl20_sp72 0x2326D0** calls pl_char_move every call and, once **W+0xB0 ≥ 0** (lb 0x2326E4, bltz 0x2326E8), does W+7++, **super_time_set 0x298CA0** and **sb zero W+0x1A4 (0x232704)**. So the freeze lasts as long as the step-2 animation keeps the PL_FRAME B0 byte negative: its length comes from the anim records, not a counter. pl20_sp70 0x232628 / sp80 0x232854 / sp82 0x232924 also clear it. The same set-in-spN1 / clear-in-spN2 pair appears in pl12, pl15, pl1b, pl1e, pl23, pl24 (e.g. pl12_sp51 0x203948 / sp52 0x2039A4). super_time_set writes W+0x141 and (W+0x3B0)+0x14D (meaning UNVERIFIED, maybe the post-freeze super timer).

**UNVERIFIED:** game_move_sub and pl20_sp72 were not executed (static reading only); call = game frame; freeze duration in frames (shipped sp72 anim record lengths not read); which object groups Work_move 1/4/7/0x80 hold; hitstop (separate, not traced); pl_action_flag consumers.

### Session 81: super-freeze length from the shipped step-2 records (2026-10-26)

`python3 -I try/session81_freeze.py` (log try/s81_freeze.log, not committed): the s80 script (real sw_data_conv_sub + real player_move per call, natural 4646+K) that keeps running after the store 0x2326B4 until the clear **sb zero W+0x1A4 at 0x232704** (the jal super_time_set delay slot; the call's frame is finished so super_time_set runs). New stubs (sound only, v0 = 0): **get_2d_pan 0x2BEDEC** (FPU lwc1) and **pl_spcom_sd 0x2BE560** (EE three-operand mult 0x2BE580). The anim file is pl20's shipped PL_TBL_TBL entry (char 0x20); only the anim *table* offset W+0x3A0 is set by hand.
- **Result:** set on call 70 (pl20_sp71), **clear on call 119** (pl20_sp72), i.e. W+0x1A4 = 1 after calls 70..118 = **49 game_move_sub reads** would take the freeze branch (UNVERIFIED: game_move_sub not executed); **50 calls** from the set call to the clear call inclusive (matches the s71 50-invocation countdown).
- **Records (W+0xB8 = frame pointer, anim-relative):** step 2 plays anim no W+0x23C = 0x31 from 0x4370. Byte +0 = time, byte +3 → W+0xB0 (written by char_set3 0x1A3414): 0x4370, 0x4384, 0x4398, 0x43AC, 0x43C0, 0x43D4, 0x43E8 = 7 × time 3 with B0 = 0xFF; 0x43FC time 0x1D (29) B0 0xFF; **0x4410 time 1 B0 = 1** → sp72 sees B0 ≥ 0 (lb 0x2326E4) on call 119. 7 × 3 + 29 = **50**. Following records 0x4424.. have B0 0.
- **super_time_set 0x298CA0** (a0 = W, a3 = opp = W+0x3B0), by strength W+0x142 (lbu 0x298CA0): 0 → W+0x141 = 4, opp+0x14D = 2; 1 → 10 / 4; 2 → **0x12 (18) / 6**; other: no write. Executed here with W+0x142 = 2: P0 W+0x141 = 18 (0x298D0C), P1 +0x14D = 6 (0x298D04). W+0x141 is counted down by timer_dec_sub 0x26832C (seen 2 → 1 → 0 after combo_calc 0x298ACC set it on call 65), so it is a timer; meaning (post-super recovery/cancel window?) UNVERIFIED. opp+0x14D meaning UNVERIFIED.

**UNVERIFIED:** call = game frame; game_move_sub branch not executed (s80 static reading stands); Work_move group contents; hitstop; sound stubs could hide side effects (not expected: sound request only).

### Session 82: game_move_sub freeze branch executed; post-super timers (2026-10-26)

`python3 -I try/session82_gms.py` (log try/s82_gms.log) runs the **real game_move_sub 0x193D90** once with P0 W+0x1A4 = 1 and once with 0 (Sys pointer 0x3F2570 → zeroed 0x1A00000, as s77). Every callee is a logging stub (v0 = 0): player_move, oshi_move, check, plt_move, ScrollMainMove, camera_move, fog_move, stage_set_move, Hitck_move, Work_move, suv_disp_timer, SerifuMove (new stubs, all of them; only game_move_sub's own code runs).
- **W+0x1A4 = 0:** player_move, oshi_move, check, plt_move, ScrollMainMove, camera_move, fog_move, **stage_set_move**, **Hitck_move(a0 = 0x80)**, **Work_move 1, 4, 7**, then Work_move 0, 3, 2, 5, 6, suv_disp_timer, SerifuMove.
- **W+0x1A4 = 1:** same list without stage_set_move, Hitck_move and Work_move 1/4/7. Confirms the s80 static reading, with one correction: **0x80 is Hitck_move's a0, not a Work_move group** (Work_move groups skipped = 1, 4, 7).
- **Sys writes:** only sb Sys+0x124 = 0 at 0x193D9C (both cases, Sys zeroed so the value was 0 already); no write to Sys+0x125/0x126.

`python3 -I try/session82_timers.py` (log try/s82_timers.log): the s81 run continued after the clear (call 119) until P0 W+0x141 and P1 W+0x14D (opp+0x14D) are both 0; reads logged (instruction fetch excluded).
- **W+0x141 (18 from super_time_set 0x298D0C):** read only by **timer_dec_sub 0x26831C** (lbu) and decremented at **0x26832C**, once per call 120..137 (18 reads), reaching 0 on call 137. No other reader in these calls.
- **opp+0x14D (6 at 0x298D04):** decremented by **pl_move0 0x268698** (read 0x268688; which player's pl_move0 not logged) on calls 119..124 → 0 on call 124 (6 decrements, read at 0x268688/0x268698 6 times). Read every call (19 reads, calls 119..137, also after 0) by **pl_move0 0x26862C**, **timer_dec_sub 0x26815C / 0x26836C** and **pl_special_ck 0x273E50** (which player's call was not logged; maybe gates specials while nonzero, UNVERIFIED).
- Reads logged at pc 0x1FFFFFC (interpreter return sentinel, owner shown as usbKbConnectChk) are harness artefacts, not game reads.

**UNVERIFIED:** call = game frame; callee bodies of game_move_sub not run in that test (stubs); Work_move 1/4/7 group contents; hitstop; meaning of W+0x141 / opp+0x14D (nothing outside timers and pl_special_ck reads them in this run; P1 is idle, so P1 branches taken may differ in real play).

### Session 83: pl_special_ck +0x14D gate = post-super hitstop on the opponent (2026-10-26)

`python3 -I try/session83_gate.py [T1=n CHG1=n END=n]` (logs try/s83_k-1.log, s83_k122.log, s83_k130.log, try/s83b_*.log; not committed): the s82 timer run (try/session82_timers.py on s81/s77) up to call 140, logging each reader's a0/s0 (P0/P1 work pointer), the branch at pl_special_ck 0x273E54, special_req_ck's v0 (0x273E48), and P1 routine bytes W+4..7. T1 = call of a P1 press: raw Psw slot 1 (0x49D5D0+0x14) holds 8 (back for P1) for 70 calls, then 4|0x10 (forward+kick, the same button P0's 4646+K uses) on call T1. No new stubs (s81's get_2d_pan / pl_spcom_sd only).
- **Which player:** P1's own call does every opp+0x14D read: pl_special_ck 0x273E50 (s0 = P1), timer_dec_sub 0x26815C/0x26836C (a0 = s0 = P1), pl_move0 0x268688/0x268698 (P1, the decrement). pl_move0 0x26862C runs with a0 = P1, s0 = P0 at that instruction (`lb 0x14D($a0)`: P1's own +0x14D; s83d correction). W+0x141 reads/decrement (timer_dec_sub 0x26831C/0x26832C) are P0's own call. super_time_set 0x298D04/0x298D0C run in P0's call (a0 = P0).
- **pl_special_ck 0x273E50 reads its own W+0x14D** (`lb 0x14D(s0)`, s0 = a0), not the opponent's. Branch at 0x273E54 (reached only when special_req_ck = 0, see below): **P1 skip on calls 119..124** (v0 = 6, 5, 4, 3, 2, 1: read before pl_move0's decrement in the same call), **pass from call 125** (0). P0 passes on all calls 120..127. Skip target 0x273EC8 jumps over oricom_ck, max_start_ck, blocking_ck and jd_ck (0x273E68..0x273EC4) and continues at pl_gc_roll_ck / fdash_check / bdash_check / sjump_check. The per-char pl_sp_ck_jmp entry (0x273E30) runs **before** the gate.
- **special_req_ck 0x299BB0 is not a special detector:** it returns (player_work+0x1A4 | player_work+0x774) != 0 (lbu 0x299BB4 / 0x299BBC; 0x774 = second PLW +0x1A4, stride 0x5D0), i.e. **either player's super freeze** (v0 = 1 in P0's call on calls 71..119 here). When set, bnez 0x273E48 → 0x273ECC skips the +0x14D gate and oricom/max_start/blocking/jd. The per-char special check is the **pl_sp_ck_jmp[char] call at 0x273E30**, before both gates, so pl_special_ck itself blocks no specials during freeze or hitstop.
- **P1 input (same run):** no P1 special in any run, including a control with a clean 70-call back charge on calls 130..199 and 4+K on call 200 (try/s83b_T1=200_CHG1=70.log: P1 → routine (1,0,5,1), a normal). So slot-1 charge+K reaches only a normal; why the charge special does not fire for P1 is UNVERIFIED (charge/facing/button mapping for slot 1 not traced), and "special rejected while +0x14D != 0" is **not shown**. Kick on **call 122** (+0x14D = 3) after a 70-call charge: no attack, P1 W+4..7 stays (1,0,6,x). Kick on **call 130** (+0x14D = 0): **(1,0,5,1)** = normal (routine 1/0/5). With the charge held through the freeze (CHG1 = T1 = 122 or 135) P1 enters routine 1/0/7 on the press call (122 with +0x14D = 2, and 135); 1/0/7 is listed for pl_gc_set above, but which routine-7 entry this is was not traced (UNVERIFIED). What holds the call-122 kick off is not shown (pl_move0 hitstop, "Timing" above, is the likely path: UNVERIFIED).
- **Meaning:** super_time_set's opp+0x14D (2/4/6 by strength) is a **hitstop given to the opponent** when the super flash ends: P1 is frozen 6 calls (119..124) after P0 resumes. W+0x141 meaning still UNVERIFIED.

**UNVERIFIED:** call = game frame; why P1's charge input gives no special (charge input/facing/button mapping for slot 1 not checked); Work_move 1/4/7 contents; game_move_sub with real callees.

**s83c: P1 charge special during the hitstop.** `try/session83_gate.py T1=n CHG1=n BK1=4|8` (logs try/s83c_*.log), plus logging of P1's pl20_special_ck 0x2312A0, cmd_dshu_ck 0x231600, chg_46k_check 0x294090, pl_sp_ok_ck 0x297D10 return values and P1's checker bytes W+0x2C8 (cmd_dshu_ck a1 = W+0x2C8).
- **Why s83/s83b gave no special:** P1's raw "back" depends on W+0x1B6 (pl_lever_set 0x2673B0 swaps 4↔8 into lever2 W+0x500 when 0x1B6 ≠ 0). P0's super carries it past P1 (P0 x 0x78E000 against P1 0x640000 by call 140), so P1 0x1B6 is 0 up to at least call 128 and 1 by call 197. In the call-200 control raw 8 was forward: checker +3 stayed 0x3C (charge never started). With BK1 = 4 (back after the flip) the charge counts (+3 2 → 1 → 0, state 2 → 0x201 on call 199), **pl20_special_ck returns 1 on call 200**, W+0x200 = 1 (cmd_dshu_ck sh), P1 routine **1/0/7 = special**. Correction to s83b: its 1/0/7 runs (raw 8 held through the freeze, press 122/135) were this special, not pl_gc_set.
- **During the hitstop (raw 8 held from call 0 to T1, 4+K on T1, P1 0x1B6 = 0):** press on **119, 122, 124** (P1 +0x14D = 6, 3, 1 at pl_special_ck 0x273E50, branch skip at 0x273E54): pl20_special_ck returns 1 on the press call, W+0x200 = 1, W+4..7 = (1,0,7,0). **The special is accepted, not rejected.** Its step W+7 goes 0 → 1 only on **call 125** for every press in 119..124 (the first call with +0x14D = 0; read before the decrement in pl_move0 0x268698), and on the press call itself for presses on 125 / 126. So the post-super hitstop **delays** a special input during it until call 125 instead of dropping it. The kick-only press on 122 (s83) gave no attack: normals are not taken in the hitstop (where exactly is not traced, UNVERIFIED).
- No new stubs.

**UNVERIFIED:** call = game frame; move name for W+0x200 = 1 from cmd_dshu_ck (dash upper by function name only); which code advances W+7 on call 125 (pl_move0 hitstop path assumed, not traced); normals during the hitstop.

**s83d: what holds the special until call 125** (try/s83d_122.log, T1=122; P1 W+7 writes and P1-call entries logged): P1 W+7 = 0 by **pl_special_set 0x274564** on the press call 122, then = 1 by **pl20_sp00 0x231D4C** on call 125. Per P1 call: calls 119..124 run pl_main → pl_special_ck → **pl_move0 0x268620** → **hs_char_move 0x1A3090**; from call 125 pl_move0 → **pl_mv07 0x26B8D0 → pl20_special 0x231CE0 → pl20_sp00**. pl_move0 reads its own +0x14D (lb 0x26862C, bnez 0x268630); with it nonzero it decrements +0x14D (sb 0x268698, delay slot of jal hs_char_move 0x268694) and does not reach the routine dispatch (jalr 0x268770). So the hitstop holds the routine handler itself: the special is set on the press call (routine 1/0/7, W+0x200) and its first step runs on the first call with +0x14D = 0. The ignored kick at 122 (s83) fits the same skip (normal checks are in routine handlers not run while +0x14D ≠ 0; which handler checks the kick not traced, UNVERIFIED).

**s83e: normals during the hitstop** (try/s83e_T1=*.log; P1 kick-only press 4|0x10 = raw forward+kick, no charge, on call T1; P1 W+6 writes and P1-call entries logged): from the first call with +0x14D = 0 (125) each P1 pl_move0 call also enters **pl_nage_ck** then **pl_atck_ck** (not on 119..124). Kick on **call 125** or **130**: pl_atck_ck → **pl_atck_sub** → **pl_atck_set** writes W+6 = 5 (0x271118) and W+7 = 0 (0x27111C), and **pl20_nml_k00** writes W+7 = 1 (0x230D8C) in the same call (125 case). Kick on **call 122**: pl_atck_ck runs on 125..129 but never calls pl_atck_sub, so no attack: **a normal pressed during the hitstop is dropped**, while a charge special is held (s83c/d). Why the kick is dropped (new-press word only live on the press call, by analogy with the s77 pl_lever_set +0x510) is UNVERIFIED; which code calls pl_nage_ck/pl_atck_ck after pl_move0 was not resolved.

**s83f: W+0x141 readers (static, asm grep of every lb/lbu 0x141; not executed).** Besides timer_dec_sub (0x26831C read, 0x26832C decrement) there are 7 readers, all "skip if nonzero" on the *target* PLW, next to 0x140 / 0x14F / 0x15E / 0x255 tests:
- **vs_no_hit_ck 0x146780** (a0 = target; called from pshl_pl_check 0x14CFB0, shell vs player): lb 0x141 at 0x1467B4, bnez 0x1467B8 → return 0 (no hit); returns 1 only when 0x15E, 0x140, 0x255, 0x141, 0x14F, 0x19A are 0 and anim record byte +8 ≠ 0.
- **Throw checks (a1 = target):** catch_check 0x296290 (0x2962AC), dm_catch_check 0x2963C0 (0x296420), dm_catch_check1 0x296490 (0x2964F0), jp_catch_ck0 0x296170 (0x296184): bnez → return 0. rolent_catch_ck 0x266950 (0x266984, s0). em_catch_ck 0x18B520 (0x18B56C, CPU throw choice): nonzero → 0.
- Writers besides super_time_set (4/10/18 by strength): pl_gc_set (18, see its line in the groove section above), shl_super_time_set, pl22_sp82 (+4 at 0x2385F0), pl2f_sp001/sp01/sp02, pl28_sp52, pl_escape_set, pl_mv0C0/0C1, pl_to_clr/pl_to_ochi/pl_dm_to_clr; pl_move30 clears it (0x26FD14).
- **Reading:** W+0x141 = a timer that makes its owner **unthrowable and not hittable by shells** (vs_no_hit_ck) while nonzero; after a level-3 super P0 has it for 18 calls (120..137, s82). No melee hit check among the 9 lb/lbu readers (so melee hits are not blocked by it), UNVERIFIED by execution. Name suggestion maybe_throw_shell_inv_timer (not applied: PLW.txt is not this row's file).

**s83g: P1 ground throw against P0's W+0x141, executed** (`try/session83_gate.py T1=n CHG1=-1 THR=0x404|0x408 PTS=1`, logs try/s83g_p_*.log, s83g_pc131/140.log, summary try/s83g_sweep.log). New in the harness: **real pl_type_set 0x272A10** run once per player before the s77 setup (setup, facing and x re-applied after it); it fills throw ids W+0x1B9..0x1BC = 92, 98, 0, 0 for char 0x20 and the table pointers 0x170/0x178 (P1 0x170 = 0x1019100, 0x178 = 0x10121A8; **0x16C stays 0** for both). Without it (s83g first runs) 0x1B9/0x1BA = 0 and pl_nage_on 0x270E40 returns 0 before catch_check (beqz 0x270E68). The script emulates EE `mult` / `mfhi` / `mflo` for pl_type_set (ee_interp lacks them; 0x2731B4). No new stubs. Super chain unchanged (set call 70, clear 119); P0's end x becomes 0xA0C000 with the round init.
- Input: P1 raw 0x404 or 0x408 (lever + HP; pl_nage_ck → 0x1DC = 0, punch id 0x1B9) on one call T1. pl_nage_on → **catch_check 0x296290 (a1 = P0)** on every T1 in 128..149.
- **T1 = 128, 131, 134 (P0 W+0x141 = 9, 6, 3):** catch_check executes lb 0x141 at **0x2962AC**, bnez **0x2962B0 → 0x2962F8**, returns 0; catch_ck_0 not called. Same with both lever directions.
- **T1 = 137..149 (W+0x141 = 0):** catch_check passes 0x2962B8..0x2962F4 (0x140, 0x255, 0x15E, own 0x157, Sys+0x13E), the opponent-state check (0x296304..0x296338) and calls **catch_ck_0 0x296550**, which returns 0 (range/box: P0 0x16C = 0, dx 60 logged; exact cause UNVERIFIED), so no throw completes after the window either.
- **Shown:** while P0's W+0x141 is nonzero after the super, a P1 ground throw is rejected by catch_check's 0x141 gate; after it reaches 0 the same input gets past every opponent gate to the range check. A completed throw after call 137 is **not** shown (range/box data not set up).

**UNVERIFIED (s83g):** vs_no_hit_ck (shell) side not executed.

**s83h: throw completes after the window, rejected inside it** (logs try/s83h_*.log). **Writer of W+0x16C:** pl_type_set 0x272A10 at **0x272AB8**: 0x16C = *(*(W+0xA0)+0x18) + hit-header word +0xC (0x272AA8..0x272AB4; 0x168 the same with +0x8 at 0x272AA4). *(W+0xA0)+0x18 is the **hit file** pointer (CHAR_DATA +0x18, docs/chardata.md, load_tex_player). s83g's 0x16C = 0 came from the synthetic CHAR_DATA (only +0x14 anim) and from running pl_type_set before setup. Harness now: s77 setup, CHAR_DATA+0x18 = pl20's shipped **PL_HIT_TBL entry** (tools/framedata.py PL_HIT_TBL 0x3CC210, char 0x20) mapped at 0x1C00000, real pl_type_set, setup re-applied while keeping pl_type_set's 0x160..0x178 pointers (P1 0x16C = 0x1C00600, 0x170 = 0x1C006C4, 0x178 = 0x1C0004C). No stubs added; super chain unchanged (set 70, clear 119). P1 raw 0x404 (lever + HP) on one call T1:
- **T1 = 128, 131, 134 (P0 W+0x141 = 9, 6, 3):** catch_check returns 0 without reaching 0x2962B8 (exit at bnez 0x2962B0, as s83g); pl_nage_on 0.
- **T1 = 137, 138, 140 (W+0x141 = 0; it reaches 0 in P0's call 137 before P1's call):** catch_check → catch_ck_0 → **nage_range_ck 0x2965F0 pass**, catch_check = 1, pl_nage_on = 1, **pl_nage_set** called; P1 W+4..7 = (1,2,0,0) on the press call, (1,2,1,0) on the next, (1,2,3,1) by T1+3 (call 140 run); P0 W+4..7 = (1,3,0,1) (thrown).
- **Result:** after a level-3 super the super user cannot be thrown while its W+0x141 is nonzero (P0, calls 120..136 here); the same input throws from call 137 on. (UNVERIFIED: call = game frame;)

**s83i: vs_no_hit_ck on P0 per call** (`try/session83_gate.py PTS=1 VNC=1`, log try/s83i_vn.log). Char 0x20 has no shell, so the real **vs_no_hit_ck 0x146780** is called directly after each call 118..142 on a **copy of P0's PLW** (0x5D0 bytes at 0x1E00000) with byte W+0 = 1. The live P0 has W+0 = 0 in this harness, and vs_no_hit_ck returns 0 at once unless W+0 == 1 (bnel 0x146788). The live run is not changed. Result: **v0 = 0 on calls 119..136 (W+0x141 = 18..1)**, v0 = 1 on call 118 and on 137..142 (W+0x141 = 0). On every call 0x15E, 0x140, 0x255, 0x14F, 0x19A = 0 and anim record +8 ≠ 0, so W+0x141 is the only gate that changes. So shells cannot hit the super user while W+0x141 ≠ 0. **UNVERIFIED:** meaning of W+0 (forced to 1 on the copy; maybe an "active" flag); no real shell (pshl_pl_check 0x14CFB0) collision run.

**s83j: Work_move groups 1/4/7 (static; what the super freeze stops).** Work_move 0x2D8100 walks the list Work_chain_top[a0 & 0xFF] (node +0xC next, +0x10 handler, jalr). Nodes are added by **Pull_work 0x2D8160**, whose **a1 is the group** (paddub s2, a1 at 0x2D8180; andi 0xFF at 0x2D81B8 indexes Work_chain_ctr). Constant a1 at every jal Pull_work in asm/ (script scan; 19 call sites with a non-constant a1 not classified):
- **Group 1 (10 setters):** efct_set_k, efct_set_00280BF0, dm15_00_set, ad_demo_set03/11/31/41/51, ad_item40_01/04.
- **Group 4 (5):** **ef_piyo_set** (dizzy effect), st08_01_set, staff_model_sub4, ad_demo_set01/21.
- **Group 7 (22):** all stage-object setters **st\*_pull_sub** (st00_07, st00_09, st02_04 ×3, st04_01, st04_08, st05_01 ×7, st05_03, st05_05 ×2, st05_10, …).
- Others for reference: group 0 113 setters (most ef*/efct* effects), 3 56 (hit/guard/jump effects, ef_hit_comn, ef_blocking_set, …), 5 60 (demo/menu/continue), 6 23 (fight HUD: gauge_pull, fight_common_set, round/ko text), 8 here_come_*, 9 wipe_in00/out00, 2 free_set2*.
- **Reading:** with W+0x1A4 = 1 game_move_sub stops stage_set_move, the stage-object list (group 7), dizzy stars and the stage setter in group 4, and the group-1 effects. Fighter effects in groups 0/3 and the HUD (6) keep running. UNVERIFIED: which effect/demo each group-1 setter makes in a match.

**s83k: executed** (`python3 -I try/session83_work.py`): real game_move_sub 0x193D90 and **real Work_move 0x2D8100**, one synthetic node per group 0..9 (Work_chain_top 0x485370[g] → node, +0xC = 0, +0x10 = a hooked handler logging g). Other callees noop stubs as s82: player_move, oshi_move, check, plt_move, ScrollMainMove, camera_move, fog_move, suv_disp_timer, SerifuMove, plus stage_set_move / Hitck_move when reached. No new stubs beyond these. **W+0x1A4 = 1:** node handlers run for groups **0, 3, 2, 5, 6** only. **W+0x1A4 = 0:** groups **1, 4, 7**, then 0, 3, 2, 5, 6. Groups 8 (here_come_*) and 9 (wipe) are never run from game_move_sub. Confirms the static group lists above: the freeze stops whatever is in groups 1/4/7 (stage objects, dizzy stars, group-1 effects, per the setter scan).


### Session 84: a real fireball against the super user's W+0x141 (2026-10-27)

`python3 -I try/session84_shell.py PTS=1 HD=n X0=-160 X1=160 PB=0x400 [Z141=1]` (built on try/session83_gate.py; logs try/s84_*.log, s84b_*.log, s84c_hd55_z0/z1.log; summary try/s84_sum.py; not committed). P0 = pl20 as in s83 (natural 4646+K, W+0x1A4 set call 70, cleared call 119, W+0x141 = 18 from super_time_set). **P1 = char 0 (Ryu)**: its shipped PL_TBL_TBL anim entry at 0x1900000 as CHAR_DATA+0x14 and PL_HIT_TBL hit entry at 0x1D00000 as CHAR_DATA+0x18, real pl_type_set. Per call after real player_move: real **check 0x1460A0**, then real **Hitck_move(0x80)** 0x2D8580 unless either W+0x1A4 is set (the game_move_sub order and gate, 0x193E18 / 0x193E54 / 0x193E64; game_move_sub itself not run). Real **Hitck_init** 0x2D84B0 once.
- **W+0 writer:** pl_init 0x267710 (`sb v0=1, 0x0(s0)`, then W+4 += 1, W+5 = 7, then pl_type_set) for players; shells get W+0 = 1 from their set function (pshl00_set 0x29B420). Static; the harness sets player W+0 = 1 by hand (pl_init not executed). vs_no_hit_ck needs it (bnel 0x146788) and pshl_pl_check needs it on the shell (0x14CFE0). Meaning "active work" UNVERIFIED.
- **pshl_pl_check 0x14CFB0** walks Hitck_chain_top (node +0xC next). A node is tested if +2 ≠ 0, +0 = 1, +0x14C = 0, +4 = 1. Target = player_work (P0) when the node's +0xAF ≠ 0, else P1 (0x14D000..0x14D01C); skipped if target +0xAF equals the node's. +0xAF = side: pl_type_set 0x272C90 copies W+0x548, pshl00_set 0x29B40C copies the owner's. Then vs_no_hit_ck(target) 0x14D02C, anim record +9 ≠ 0 (0x14D044), pl_ck_sub (box test, sets +0x143), pshl_pl_hit 0x14D070. **check 0x1460A0 skips all three collision passes** (pshl_pshl_check, player_check, pshl_pl_check) while either W+0x1A4 ≠ 0 (0x146124 / 0x146134).
- **Spawn by real code:** P1 raw 2, 2|4, 4|0x400 on calls HD..HD+2 (4 = forward for P1 while its W+0x1B6 = 0, s83c) → W+0x200 = 1, routine 1/0/7 on HD+2; **pl00_sp11 0x1C4200 → pshl00_set 0x29B380** on HD+14 (Pull_hitck(0, 0x80, 0), handler pshl00_00_move 0x29B440); pshl00_00_int places the shell 87.0 × W+0x48 in front of P1 (0x29B680..0x29B6A8), it then moves 5 px per call. The shell freezes on calls 70..118 (Hitck_move skipped) and moves again from call 119.
- **Result (HD = 55, P0 at −160, P1 at +160; shell frozen at x 73, P0 at 11 when the freeze ends):** calls **119..136**: for the fireball node pshl_pl_check calls vs_no_hit_ck on P0 and the branch **bnez 0x1467B8 (W+0x141 ≠ 0) is taken** → 0x1467F0, v0 = 0, so pshl_pl_check leaves at bne 0x14D038 without pl_ck_sub. The shell passes through P0 (P0 x 40 / shell 48 on call 123, 54 / 43 on 124). From call **137** (W+0x141 = 0) 0x1467B8 is not taken, v0 = 1 and pl_ck_sub runs, but the shell is then behind P0 (no hit). **Control Z141=1** (same run, P0 W+0x141 forced to 0 from call 119: SYNTHETIC): vs_no_hit_ck returns 1 on 119..121, pl_ck_sub runs, **pshl_pl_hit 0x14D070 is called on call 121**, the shell goes to W+4 = 2 and P0's dash stops at x 11. So the super user's W+0x141 makes a real fireball pass through it; without it the same shell hits on call 121.
- Earlier launches (HD = 40/45, any X) hit P0 before the super (pshl_pl_hit on call 57/60) and the super never starts; HD = 50 lets the shell reach P0 on calls 66..69 with W+0x141 = 1 (combo_calc 0x298ACC writes 2 on call 65, then 0 on 67): rejected on 66, passed to pl_ck_sub with no overlap on 67..69. Not analysed further.
- P0's super has its own Hitck node, handler **pshl20_000_move 0x2AD4E0** (from call 121, W+4 = 0 until 122), targeting P1: vs_no_hit_ck(P1) returns 1 but it does not reach pl_ck_sub (anim record +9 = 0 at 0x14D044, UNVERIFIED which record).
- **Stubs (new in s84):** memset (host memset; the asm uses pcpyh/pcpyld/sq), fptosi (host float→int truncation of $f12), **player_check 0x146350** (melee P0/P1 check skipped, v0 = 0, so P0's dash cannot hit P1). Script emulates COP1 lwc1/swc1/mtc1/mfc1/add/sub/mul/div/mov/neg/abs.s and cvt.s.w/cvt.w.s for pshl00_00_int. Old stubs unchanged (get_2d_pan, pl_spcom_sd). **SYNTHETIC:** scroll_work+6 = 0, +0x34 = −0x200, +0x36 = 0x200 (screen_lr_ck 0x19FC40 reads them; with zeros the shell leaves at once via 0x29B818); positions X0/X1 (the game clamps them to ±160 here); player W+0 = 1.

**UNVERIFIED (s84):** call = game frame; meaning of W+0; screen edges; whether the box overlap on 119..136 would have hit (only shown via the Z141 control on call 121); pl_init not executed; game_move_sub with real player_move (stretch) not run.

**s84b: same run through real game_move_sub** (`try/session84_shell.py ... GMS=1`, log try/s84d_gms.log). Per call the harness calls real **game_move_sub 0x193D90**, which calls real player_move, check, Hitck_move (and the shell handlers through it). Noop stubs as s82/s83k: oshi_move, plt_move, ScrollMainMove, camera_move, fog_move, stage_set_move, Work_move, suv_disp_timer, SerifuMove (no new ones). W+0x1A4 is read at 0x193E44 **after** player_move in the same call:
- **Call 70** (0x1A4 = 0 on entry, set inside player_move): player_move, check (no pshl_pl_check: check's gate 0x146124), then the freeze branch: no stage_set_move / Hitck_move / Work_move 1,4,7; Work_move 0,3,2,5,6 run. **Calls 71..118** the same (call 100 logged).
- **Call 119** (0x1A4 = 1 on entry, cleared by pl20_sp72 inside player_move): the full branch runs: pshl_pl_check, stage_set_move, Hitck_move(0x80) → pshl00_00_move, Work_move 1,4,7,0,3,2,5,6. So the clear call already runs collisions and shells. **Calls 120, 125, 137** are the same, with pshl20_000_move in the Hitck list from call 121.
- Fireball against P0: vs_no_hit_ck branch 0x1467B8 **taken on all 18 calls 119..136** (v0 0), not taken on 137/138 (v0 1, pl_ck_sub, no hit as in s84). This is the same as the s84 hand-ordered run.

**s84c: real screen edges.** The only writer of scroll_work +0x34/+0x36 outside per-stage/camera code is **ScrollInit 0x2C0D00**: +0x34 = −0xC0 (0x2C0D20), +0x36 = +0xC0 (0x2C0D2C), +0x38 = 0x20, +4/+8/+0xC = 0 (static grep of sh/sw to %lo(scroll_work+0x34/0x36); camera_init, stage_set_init, st00_07/st07_0a/st09_02/st09_05_move, daimon_pos_set and pls2f type00_int also touch the area, not traced). With `SI=1` the harness runs real ScrollInit instead of the synthetic ±0x200 (logs try/s84e_si_z0/z1.log): the result is unchanged. Z141=0: 0x1467B8 taken on 18 calls 119..136, not taken on 137/138; Z141=1: pshl_pl_hit on call 121. Scroll x (+6) stays 0 because ScrollMainMove is still stubbed (UNVERIFIED for a moving camera).

**s84d: real pl_init for W+0** (`PI=1 W0=0`, logs try/s84f_pi_z0/z1.log). The harness runs real **pl_init 0x2676F0** per player in place of the separate pl_type_set (pl_init calls it at 0x267730). Writes to W+0 through call 140: only **pl_init 0x267710, value 1**, once per player (P0 0x481780, P1 0x481D50) at setup; nothing clears it. pl_init also sets **W+5 = 7** (0x267728) with W+4 += 1: without a reset P1 stays in routine (1,7,x,x) until call 62 and ignores the call-55 input. P0 then stays at x −160 (first run, not analysed). With W+5 cleared after pl_init (`W5Z=1`, SYNTHETIC) the result equals s84/s84c: Z141=0: 0x1467B8 taken on 18 calls 119..136, not taken on 137/138; Z141=1: pshl_pl_hit on call 121. So W+0 = 1 for players is pl_init's (executed), and the shell result does not rely on a hand-set W+0. Meaning of W+5 = 7 (round-start state?) UNVERIFIED.


## D07: natural round-start group exit (traced PCSX2, 2026-10-28)

Patched PCSX2 DebugServer/MCP, SLUS-20246. Natural controller/menu input only; no runtime memory/register writes or synthetic state resets. P0 Ryu W=0x481780, P1 Kyo W=0x481D50 in training; arcade P0 Ryu versus P1 Haohmaru (id 0x2B). These observations establish two different exits from W+5=7, not one universal writer.

- **Training restart bypass:** break at pl_init 0x267728, P1 s0=0x481D50, v0=7. Before store W+4..7=1/0/0/0; one step gives 1/7/0/0. A byte write watchpoint on [0x481D55,0x481D56) then stops BEFORE pl_to_normal's `sb zero,5(a0)` at **0x2726D4**, a0=0x481D50, ra=0x267974; W+5 still 7. One step changes it to 0. Backtrace: pl_to_normal <- pl_init <- pl_main <- player_move_main <- player_move <- game_move_sub. Caller condition: pl_init 0x26795C loads Sys; 0x267960 reads signed Sys+0x13D; 0x267964 skips the call when zero, otherwise 0x26796C calls pl_to_normal. Runtime Sys pointer 0x3F2570 -> 0x49D370; Sys+0x13D (0x49D4AD)=1. Read captured in the paused interval. Thus real pl_init itself can leave group 7 immediately in this training scenario.
- **Arcade natural intro completion:** after normal arcade mode/team selection (3-on-3, C groove, Ryu/Ken/Yun), stopped at pl_init return 0x267974: P0 W+4..7=1/7/0/0, Sys+0x13D=0. Removed that breakpoint, installed byte write watchpoint [0x481785,0x481786), resumed without input. It stopped BEFORE **pl00_appear2 0x1C2BCC**, `sb zero,5(a0)`, a0=0x481780, ra=0x1C2AC4. W+4..7=1/7/1/2 and W+0xB3=0x80. The guard is signed `lb v0,0xB3(a0)` at **0x1C2BB8**, `bgez` at **0x1C2BBC**: only a negative flag takes the reset block. One step proves W+5 7 -> 0. Following instructions clear W+6, W+7 and W+0x1B4 (0x1C2BD0..0x1C2BD8), then set animation (0,0) via pl_char_set at 0x1C2BE0. At the next flFlip boundary 0x1359D4 P0 routine is 1/0/0/0.
- Arcade backtrace: pl00_appear2 0x1C2BB0 <- pl00_appear 0x1C29D0 (return 0x1C2AC4) <- pl_move_2 0x267BD0 (return 0x267C64) <- pl_move_00267DC0 0x267DC0 <- pl_main 0x2676A0 <- player_move_main 0x2672B0 <- player_move 0x266FC0. pl00_appear's default table dispatch at 0x1C2AA4..0x1C2ABC indexes W+7=2. This is a character-intro completion, not a traced call through generic pl_move72. Other characters/skip/boss paths remain UNVERIFIED.

**Harness validation (2026-11-23, executed, ee_interp):** the legacy loader was repaired (try/session77_two.py now calls ee_interp `load_inputs()` and uses the live module dict; try/d07_training.py retries unallowed callees on RuntimeError). Run: `python3 -I try/d07_training.py PTS=1 PI=1 W0=0 W5Z=0 PCK=1 GMS=1 SI=1 HD=55 X0=-160 X1=160 PB=0x400` (log try/scratch/d07/d07_training_pck1.log, uncommitted). SYNTHETIC inputs: Sys+0x13D=1 before pl_init (the observed training value), plus the s84/s84b stubs and scroll/position setup; no W5Z reset, no player_check hook.
- **Init:** real pl_init sets W+5=7 (0x267728) and, with Sys+0x13D≠0, real pl_to_normal clears it at 0x2726D4 (W+6 write 0x2726D8) on call 0 for both players; P1 W+4..7 = 1/0/1/2 after setup. The PCSX2 training bypass is reproduced by the real code path.
- **Real player_check 0x146350:** called 92 times through real check (skipped on the W+0x1A4 freeze calls, as 0x146124/0x146134), with hit_checker 92, pl_ck_sub 188, hit_range_ck 66; na_check 0x1462A0 ran once (UNVERIFIED gate).
- **Melee hit:** P0's char 0x20 dash super (pl20_sp7x) hits P1 through player_check → hit_checker → dm_data_set/damage_set on every call 123..140 (damage_set 18, gp_at_checker 18, hit_mark_body 18). damage_set 0x148EE4 writes P1 W+7 from call 123; P1 W+4..7 goes 1/0/7/2 → 1/1/0/0 (damage group). P0 x stays 0x28A000 from call 123 while P1 x is 0xA00000; the hit range at that gap is UNVERIFIED (box data not read). The s84 statement "P0's dash cannot hit P1" held only because player_check was stubbed.
- **Shell result unchanged from s84d:** vs_no_hit_ck branch 0x1467B8 taken for the P1 fireball vs P0 on calls 119..136 (P0 W+0x141 18 → 1), not taken from 137 (pl_ck_sub runs; shell already behind P0, no pshl_pl_hit).

**Debugger cleanup:** single-step left temporary successor breakpoints visible in list_breakpoints; removed all D07 breakpoints/watchpoints explicitly. PCSX2 left paused at flFlip 0x1359D4. An early running-memory sample was excluded from evidence; values above were read while paused.

## D05: live pad source, Ryu 236P and standing LP (traced PCSX2, 2026-11-23)

Patched PCSX2 DebugServer/MCP, SLUS-20246, save-state slot 1: training (Sys 0x49D370 +0x46 = 3), P1 Ryu W=0x481780 (human, W+0x549 = 0), P2 char 0x10 W=0x481D50 (dummy). Values read while paused. Supersedes the harness inputs of s60/s67/s79 for the live path; the s83c/s83d charge-special trace is not repeated.

**Pad source (no injection, live watchpoints).**
- `Psw` 0x49D5D0 (stride 0x14 per player) is written in the **VBlank interrupt**, not the game loop: write watchpoint on Psw+0 stopped at `CS_IORead` 0x13BCD0 (store `sh v1,(s0)` 0x13BF84) <- `VBlankInIrq` 0x13C050 (return 0x13C0BC) <- interrupted thread. `CS_IORead` (matched, src/cs_13B5A0.c) calls `mlPADGetALL` 0x2D8DF0, then per port reads the 0x88-byte record at `flpad_adr` 0x3F2620 (+0 connected == 1, +8 button word, +0x2C/+0x2E analog when +1 & 0x30) and builds Psw+0 (cur), +2 (prev), +4 (press), +6 (release), +0xC/+0xE (analog), +0x10/+0x12 (`CS_key_repeat` 0x13BFF0). VBlankInIrq also does Sys+0x18++.
- `Csw` 0x49D580 is written once per game frame: write watchpoint on Csw+0 stopped at `sw_data_conv_sub` 0x19F8A0 (store 0x19F9A4) <- `sw_set` 0x19F7D0 (return 0x19F800) <- `MainGame` 0x2D6C20 (return 0x2D6C48; `sw_set` only when `*CS_Pause_Work == 0`, src/game.c) <- `main_loop_sub` 0x2D7A80 <- `Main_Loop` 0x2D7A30. `sw_set` then stores P1+0x4F0 = &Csw (0x19F818); live P1+0x4F0 = 0x49D580. Conversion details: Session 79.
- Per frame, breakpoints hit in order: `sw_set` (0x19F808) -> P1 `pl_lever_set` 0x2673B0 (ra 0x26703C) -> P2 `pl_lever_set` -> next frame's `sw_set`. One `pl_lever_set` per player per frame.

**Injection method.** Breakpoint at 0x19F808 (after both `sw_data_conv_sub` calls, before `lever_src` is stored); P1's Csw+0/+2/+4/+6 overwritten there each frame. This bypasses the Psw->Csw conversion (button config) for the injected frames only; everything from `pl_lever_set` on is the real game.
- With P1 W+0xA4 = 1 and W+0x1B6 = 1, raw 8 gave lever (W+0x4F4) = 4 and lever2 (W+0x500) = 4 (forward), raw_lever (W+0x50C) = 8: the 0xC swap is live. Which screen side raw 8 is was not checked.

**Ryu 236P (LP hadouken), one frame per step: raw 2, 2, A, A, 8, 0x108.** On the press frame P1 W+0x4F4 = 0x104, W+0x4F8 (lever_trg) = 0x100, W+0x500 = 0x104. Same frame, in order:
1. `pl_main` 0x2676A0 -> `pl_move_00267DC0` -> `pl_move_2` 0x267BD0 -> **`pl_special_ck` 0x273E00** (a0 = P1) -> `pl_sp_ck_jmp`[0] = **`pl00_special_ck` 0x1C37B0** (jalr, return 0x273E38).
2. **`cmd_hadou_ck` 0x1C3C00** (return 0x1C3814): `cmd_236p_check` 0x293E10 (a1 = W+0x2C8 command state, tail-jumps to `command_check` 0x294240 with a2 = gp-0x6B90 = `cmd_236p_tbl` 0x3F10E0) **returned 1**. W+0x2C8 bytes before/after: `02 03 00 0b 00 00 00 00` -> `02 03 00 0a 00 02 00 01`.
3. Then (asm 0x1C3C2C..0x1C3C70): W+0x1D6 == 0 -> `pl_sp_ok_ck` 0x297D10 == 1 -> **`pl_special_set` 0x274530** (W+4..7 becomes 1/0/7/0) -> W+0x200 = 1, W+0xA4 = W+0x1B6, W+0x1AF = 1 -> `pl_sp_punch` 0x2988A0: strength W+0x142 from command state +6 (0x400 -> 2, 0x200 -> 1, else 0; here 0), tail-jump to `pl_com_all_clr` 0x267AE0. `cmd_hadou_ck` returned 1.
4. Still the same frame: `pl_move_2` -> `pl_move0` 0x268620 -> `pl_mv08` 0x26B8E0 -> **`pl00_special` 0x1C3F00** (`pl00_sp_tbl` 0x38BF90[W+0x200 = 1] = `pl00_sp1` 0x1C4130) -> `pl00_sp1_tbl` 0x38BFD8[W+7 = 0] = **`pl00_sp10` 0x1C4150**: step++, `super_add`(+4), **`pl_char_set(P1, 2, 6)`** (ra 0x1C41A8; 6 + W+0x142).
5. **Fireball:** `pshl00_set(P1, 0)` 0x29B380 from `pl00_sp11` 0x1C41C0 (ra 0x1C4208) at W+4..7 = 1/0/7/2, when the animation sets `frm_03`; `pl00_sp11` then does W+0x1D6++. So **W+0x1D6 is the fireball-out gate** that `cmd_hadou_ck` tests at 0x1C3C2C. Sys+0x18 was 0xC6A at the press and 0xC73 at the spawn (9 VBlank interrupts; VBlank count = game frames is UNVERIFIED).

**Ryu standing LP: raw 0x100 for one frame, idle (W+4..7 = 1/0/0/1).** Same frame:
1. `pl_special_ck` -> `pl00_special_ck` finds no command (no `pl_special_set`).
2. `pl_move_2` -> `pl_move0` 0x268620 -> **`pl_mv001` 0x268860** (idle step; priority order in src/pl_266FC0.c: time over, win, here, turn, CPU, escape, S charge, throw, **`pl_atck_ck`**, swalk, sit, jump, guard, walk). **`pl_atck_ck` 0x270FD0** (0x2689B0): W+0x549 == 0 and lever_trg W+0x4F8 & 0x770 -> W+0x204 = lever_trg (0x100), returns 1.
3. **`pl_atck_set` 0x2710E0** (0x2689C4): W+4..7 = 1/0/5/0; calls `pl_atck_sub` 0x2713D0 (ra 0x271174; strength W+0x142 = 0, kick flag W+0x1F9 = 0), then `pl_mv05` 0x26AE60 (return 0x2711A4) -> `pl00_atck` 0x1C3020 -> **`pl00_nml_p00` 0x1C3100** -> `pl_atck_nml` 0x298D90 -> **`pl_char_set(P1, 3, 1)`** (ra 0x298DB4), then W+0x204 = 0.
- Animation 1 vs 0 for LP is picked in `pl00_nml_p00` (pl22_nml_p00 shows the pattern: W+0x142 strength and W+0x202 distance choose close/far); Ryu's threshold and whether 1 = far LP are UNVERIFIED (W+0x202 not read).

**Debugger cleanup:** all D05 breakpoints/watchpoints cleared; PCSX2 left running in training. Save-state slot 1 not overwritten.

## D06: Ryu LP hadouken lifetime, press to both players neutral (traced PCSX2, 2026-11-23)

Same scene and injection as D05 (training, P1 Ryu W=0x481780, P2 char 0x10 W=0x481D50, Csw overwritten at sw_set 0x19F808 for 2,2,3,3,6,6+LP). Driver `python3 -I try/scratch/d06/hadou_timeline.py 100` (scratch, not committed; log try/scratch/d06/hadou_timeline.log; generalised as `tools/pcsx2_timeline.py`, which reproduced spawn F9 and pl_to_normal F42 with `--input 2x2,3x2,6,6+LP`): stops at 0x19F808 every frame (row = state after the previous frame's logic) and at event breakpoints char_set3 0x1A33C0, ef_char_set 0x1A32E0, pshl00_set 0x29B380, pl_to_normal 0x2726C0, dm_data_set 0x1472B0, hs_timer_set 0x1476F0, hit_mark_set 0x147360, shl_slow_ck 0x1475A0. **F0 = the press frame** (one `sw_set` = one frame; Sys+0x18 and flFrame 0x3F1F5C both +1 per row).

**Turbo runs 5 updates per 4 frames here.** Sys+0x117 (turbo level) = 5, Sys+0x11A (period) = 4 = 9 - level (`turbo_init`/`turbo_check`, src/body.c), Sys+0x119 counter. Every 4th frame `turbo_check` sets Sys+0x118 = 1 and `body_main` (asm 0x1928F8..0x192920) clears it, sets Sys+0x116 = 1 and branches back to 0x1927F8 for a second `game_move_sub`. Seen in the log as animation timers dropping by 2 and the fireball moving 6 instead of 3 px on F5/6, F13/14, F21/22, F25/26, F29/30, F33/34, F37/38 ... So **animation durations below are logic updates; wall frames = updates x 4/5 at this setting**. This explains D05's 9-VBlank spawn (12 updates).

**Ryu animation kind 2 no 6 (LP hadouken), records at 0x93E234 (anim base + `pl00_sp10` pl_char_set(wk, 2, 6 + W+0x142)), PL_FRAME 0x14 bytes:**

| rec | time | notes | entered (live) |
|---|---|---|---|
| 0 | 2 | sprite 0x201, hurt set 1 | F0 (pl00_sp10, char_set3 ra 0x1C41A8) |
| 1-2 | 3, 3 | 0x202, 0x203 | F1, F4 |
| 3 | 2 | 0x204, sound 0x3018, hurt set 36 | F6 |
| 4 | 2 | 0x205, hurt set 37 | F8 |
| 5 | 1 | 0x205, sound 0x3028, **unk_03 = 1** (-> W+0xB0) | F9 |
| 6-7 | 4, 4 | 0x206, 0x207 | F10, F13 |
| 8 | 15 | 0x208 | F17 |
| 9-12 | 4 each | 0x209..0x20C (12: hurt set 1) | F29, F32, F35, F38 |
| 13 | -1 | **flags 0x80** (jump record; u32 0x2978 follows) | F41 |

No record has an attack box (atk_idx 0) or eff_no; **ef_char_set was not called** during the move. All record changes after F0 come from `pl_char_move` 0x1A3110 (char_set3 ra 0x1A31C4).

**P1 per-frame (W+4..7 = routine/sub/act/step):**
- F0: `pl_special_set` -> 1/0/7/0, `pl00_sp10` step 0 -> 1 (D05 chain).
- F1..F9 step 1 (`pl00_sp11`: pl_char_move, wait for W+0xB0). **F9:** record 5 sets W+0xB0 = 1 -> step 2, **`pshl00_set(P1, 0)`** (ra 0x1C4208), W+0x1D6 = 1, P1+0x3AC = shell work 0x482620.
- F10..F41 step 2 (`pl_suki_move` 0x29A010: recovery while W+0xB3 >= 0).
- **F42:** record 13 makes W+0xB3 = 0x80 (s8 < 0) -> **`pl_to_normal`** (ra 0x29A02C), which sets the neutral animation (char_set3 ra 0x272704, rec 0x93BD70). Row F43: W+4..7 = 1/0/0/0, then 1/0/0/1 (pl_mv000 -> pl_mv001). **Move length 42 frames = 52 animation updates.**
- W+0x1A4 (super freeze) read 0 at every frame boundary F0..F100: a special sets no freeze (freeze is the super path, Sessions 80-82).

**Fireball (shell work 0x482620, `pshl00_00_move`/`pshl00_00_int`, src/pshl00.c):** spawns at owner x +/- 87 x scale, y + 64 x scale, vel_x = `pshl00_00_spd_tbl` 0x3D0B58[strength] (0x30000/0x40000/0x50000 = 3/4/5 px per update for L/M/H), timer 0xB4 (180 updates), ends early off screen (`screen_lr_ck`). Live LP: x 0x170000 at F10, +3 per frame (+6 on turbo frames), animation loops via the jump record (flags 0x80 at shell rec 0x941234 -> back to 0x941180).
- **F53: hit.** `pshl_pl_hit` 0x14D0A0 -> `dm_data_set(shell, P2)` (ra 0x14D0C4) -> `shl_slow_ck` (ra 0x1476B8) -> `hs_timer_set` (ra 0x1472F4) -> `shl_slow_ck` (0x147300) -> `hit_mark_set(P2)` (ra 0x147314). Row F54: shell gone (P1+0x3AC no longer a shell), **P1 W+0x1D6 = 0** (fireball gate released), P2 W+4..7 = 1/1/0/0 (damage), `dm_normal` 0x26CF30 sets P2's hit animation (char_set3 ra 0x26CF68).
- **P2 hitstop W+0x14D = 12** at F54, decremented once per update (12, 12, 11, 10, 8, ... with turbo double steps) to 0 at F65; P1 was not frozen (its animation kept advancing on F53/F54). P2 act 0 -> 1 at F65, step 2 at F78.
- **F79: P2 `pl_to_normal`** from `pl_move1_exit` 0x26F3F0 (ra 0x26F5CC); P2 neutral (1/0/0/0, then pl_mv000) on F80.

**UNVERIFIED:** which hs_timer_tbl row gave 12; hit spark effect calls below hit_mark_set (ef_hit_set not breakpointed); turbo level 5 is this save state's setting (not checked against the options menu); timings at turbo 0 would equal the record sums (12 updates to spawn, 52 to neutral) but were not measured.

**Debugger cleanup:** driver cleared all breakpoints and resumed; PCSX2 left in training.
