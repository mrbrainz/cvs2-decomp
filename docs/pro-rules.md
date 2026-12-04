# CvS2 PRO pack: decoded changes and native plan (P147)

The PRO patch (`CvS2PRO/Capcom vs SNK 2 Pro.xdelta`, gitignored; readme `CvS2PRO/readme and changlog.txt`) turns
the retail image (SHA-256 `61d80f07...a7b8`) into an image of the same length (SHA-256 `e2b2118b...cfa`). Only two
files change, both at their retail extents: `SLUS_202.46` and `PS2/AFS02.AFS`. This page is the decoded diff
(`tools/plugin_pro_pack.py` checks both hashes, so the addresses below are exact for that patch). It corrects the
P28 survey (docs/cvs2-pro-survey.md): region 36 is move-name text, not damage tables, and `_sceCd_ncmdsdata`
0x37D300-0x37D637 is new code (a code cave), not disc tables.

**Decisions (user, 2026-12-03):** full PRO; it runs in the **native source port only** (no PS2Recomp, no recomp
player support); the plugin stays data (docs/plugins.md); PRO code changes are C variants of the matched functions,
built into the port and switched on by an enabled gameplay plugin with `"rules": "pro"`; nothing disc-derived is
committed (the pack is built locally by `tools/plugin_pro_pack.py`).

## How each part runs natively

| Part | Pack | Native runtime |
|---|---|---|
| AFS02: 41 entries change content (300 move, the TOC changes) | `afs02/<fid>.bin`, the PRO bytes of each changed entry | `ADXF_OpenAfs(2, fid)` opens the pack file instead of the disc entry (host_file + host_plugin). The game reads AFS entries only through `ADXF_OpenAfs`, so the PRO TOC is not needed |
| ELF data (78 runs, 22,910 bytes, 0x3813D3-0x3D6647) | `data_patches.bin` (address + bytes) | written over the guest image at its PS2 addresses after `port_guest_image_init` (P152 layout) |
| ELF code (14 game functions + cave) | nothing | PRO C variants in the port, selected at run time (table below; P184 section) |
| Progressive display (`sceGsSetDefDispEnv`, `flInitialize`, cave 0x37D430 boot prompt, cave 0x37D600 via `load_tex_stage`) | nothing | not ported: the port has its own display (native stays 448 progressive) |

`data_patches.bin`: `"CVS2DP\x01\x00"`, u32 count, then per patch u32 address, u32 length, bytes, zero padding to
4; little-endian. The cave (0x37D300-0x37D637) and the `pl_ism_set` jump-table word 0x3D0068 are code changes and are
left out of it.

## Code changes (vanilla → PRO), by function

PLW offsets are `wk` fields (include/fields/PLW.txt). "Cave" addresses are in the PRO ELF.

| Function (address, TU) | Change | Readme item |
|---|---|---|
| `pl_escape_set` 0x271764 (pl_266FC0.c) | roll: `unk_1AA[1]` (0x1AB) and `unk_1DA[0]` (0x1DA) = 9, not 3 | Roll Cancel window (~3 more frames) |
| `pl_special_set` 0x274530, `pl_super_set` 0x2745F0 (pl_266FC0.c) | both call cave 0x37D300 first (frames grow 0x20 → 0x30). Cave: if `unk_14F[0]` (0x14F, set to 0x1B by the roll) is set: if `guard_bar` ≥ 15 then `guard_bar -= 18` (floor 0), `guard_delay` = 240, `gc_ctr_set(wk)`, `ef_pgcancel2_set(wk, wk->pos_x, 56)`; else `unk_14F[0] = 0`. The cave ends with `a0 = s2`, so the callers' `s2` must be `wk` (true at Ryu's call sites, P184 check below; other characters UNVERIFIED) | Roll Cancel costs guard meter; no invincibility while the meter flashes |
| `blocking_ck` 0x2741C0, 0x27428C | parry window `unk_1B9[4] = t + 7` (was `+ 5`), both sites | P: +2 tap-parry frames |
| `gc_init` 0x26799C, 0x2679E4 | multipliers swap flags: `unk_1EA[2]` (0x1EC) gets ×80/100, `unk_1EA[1]` (0x1EB) ×90/100 | P guard crush 90%, K 80% |
| `pl_ism_set` jump table `anon_4403` 0x3D0068 | case `GROOVE_P` of the `unk_1EE[2]` (0x1F0, GROOVE_BIT_CANCEL_1F0) switch targets 0x273C04: P sets 0x1F0 = 1 (was 0) | P: special → super cancel |
| `pl_oricom_ok_ck` 0x2987BC (pl_2960A0.c) | `routine_2 == 3`: refused when `unk_1CD` (0x1CD) == 0 (was: when `step` == 3) | A: Custom Combo after an air attack connects |
| `atck_calc` 0x14BA10 (dm.c; `calc_main`/`dm_die_ck` frames grow so the cave can save `ra`) | line `if (wk->char_id == CHAR_BAL) dm_buff *= 95/100` becomes cave 0x37D380: `CHAR_BAL`, `CHAR_SAG`, `CHAR_BLA`, `CHAR_CAM` take the ×95/100 path; `CHAR_KSK`, `CHAR_ZAN`, `CHAR_MAK`, `CHAR_EAG`, `CHAR_VIC` get `dm_buff = dm_buff * 105 / 100` only: that path returns with `a0` = the sign bit and `v1` = the result, so the caller's `bne a0, v1` skips ×95/100. Vice nets ×1.05, as the readme says (P147 had decoded ×0.9975; corrected by the P184 PCSX2 check) | ±5% attack |
| `shock_set` 0x14ADCC (dm.c) | last case (`unk_0B[0] < 0`): at equal `pos_x` `hit_dir = atk->dir` (vanilla 1); otherwise unchanged | left corner juggle fix |
| `oshi_move` 0x14C970, 0x14C9B8 (dm.c) | P1 `wall_edge` 1: first branch (`oshi_check(&p[1], &p[0])`) also when `p[0].step` is 4 or 5 (cave 0x37D5B0); `wall_edge` 2: first branch when `p[0].dir == 0` or `(u8)p[0].step >= 4` (cave 0x37D5E0). P2 cases unchanged | P2 can no longer take the corner from a downed P1 |
| `dm_die_ck` 0x14DC64 (dm.c) | K defense cut (`dm_buff -= dm_buff / 8`, floor 100) also when `def->max_timer == 0` and `(u32)def->sp_gauge > 14` (cave 0x37D580) | Hibiki winpose / K rage buff after meter damage |
| `dm09_spko_set` 0x16F31C | announcer: `Sys+0x2F == 0` → voice 0x85, else 0x86 (swapped) | FINEST KO |
| `CpSnd_pl_vo_Req` 0x2BD488, 0x2BD4AC, 0x2BD4D0 (pl_2BD270.c) | the three voice substitutions (Sagat 0x1E, Rugal 0x1A, God Rugal 0x1A → 10) are skipped | Rugal and Sagat call out move names |

## Native runtime (P184)

- **Start-up** (`port/tools/boot_slice.c`, wasm32 and its wasm2c native build): after `port_guest_image_init`,
  `port_gameplay_load(NULL, getenv("PORT_PLUGIN_DIR"))` (plugins.json in `PORT_SAVE_DIR`; the guest sees only
  `PORT_*` variables, so `PORT_PLUGIN_DIR` stands for `CVS2_PLUGIN_DIR`); with a gameplay plugin active, `port_gameplay_apply_patches` writes the data
  patches over the asm-side data block (0x37C780-0x56B300, at its PS2 addresses) and the boot log says
  `[boot] gameplay plugin cvs2-pro, rules pro, 78 data patches`. No patched word is a P152 start-up fix-up
  (`port/tools/pro_rules.py --patches <build>/guest_fixups.c <pack>/data_patches.bin`: 0 of 10,195 words).
- **Code** (`port/tools/pro_rules.py`, run by `tools/wasm_boot.sh` on the build copies after `wasm_fix.py`): each of
  the 13 functions in the table above (`calc_main` only grows its frame) is split in its TU into `<name>_vanilla`
  (the matched C), `<name>_pro` (the same C with the decoded change; each change must match exactly once or the
  build stops) and a dispatcher under the real name that calls one of them by `port_rules_pro()`. Callers and the
  guest's function-pointer tables keep the real name. The roll-cancel cave is `pro_roll_cancel()`, called first by
  `pl_special_set_pro`/`pl_super_set_pro`; the `pl_ism_set` jump-table word is the `case GROOVE_P` arm. `src/` is
  unchanged. `port/tools/test_pro_rules.py` checks that every change still applies to `src/`.
- With no gameplay plugin the dispatchers run the vanilla bodies: `make -C port paritytest` is unchanged (3,505 of
  3,505 trace fields, title-entry `Sys` hash `a54133cfa98e6e4d`).
- Frame-data harness: `port/tools/fd_harness.py run ... --plugin cvs2-pro` enables the plugin for that boot
  (`PORT_PLUGIN_DIR` = `$CVS2_PLUGIN_DIR`, else the installed `~/Library/Application Support/cvs2/plugins`).
- Native check (wasm2c build, 2026-12-04, `fd_harness` stand HP at near distance, P2 Kyo): Sagat 1,680 → 1,596 damage
  with cvs2-pro (×0.95, base unchanged); Vice 1,260 → 1,433 (= 1,365 × 1.05: the PRO move data also changes that hit's
  base, UNVERIFIED which table). Sagat's start-up 7 → 9 frames with cvs2-pro comes from the plugin's move data, not
  from this C (UNVERIFIED).

## PCSX2 check (P184, 2026-12-04)

PCSX2 (patched DebugServer) running `pro.iso` (built by `tools/plugin_pro_pack.py`, in `try/scratch/p147/`), Training
mode, Ryu P groove vs Kyo K groove; menus and fight inputs driven through the debugger (pad words written after
`mlPADGetALL` in `CS_IORead` 0x13BCE8, or `tools/pcsx2_timeline.py`). Where the situation cannot be reached in
Training, the PRO code was run on a real hit with registers set at a breakpoint ("forced" below). Traced (PCSX2,
2026-12-04); one-off scripts in `try/scratch/p184/`.

| Item | Result |
|---|---|
| PRO code loaded | live 0x3D0068 = 0x273C04, 0x27453C = `jal 0x37D300` |
| Parry window | 0x2741C0: `a3` = 5 → `v1` = 12 (t + 7) after a forward tap and release. **Confirmed** |
| Roll window | 0x1AB reads 4 five frames after the roll set it (started at 9). **Confirmed** (P1 escape type forced to roll, PLW 0x1E8 = 1: P groove has none) |
| Roll-cancel guard cost | Hadouken in the roll: guard 43 → 25, `guard_delay` 240 (`sb 240`, then 239, 238...); at 15 → 0 (floor). **Confirmed** |
| Refused under 15 | guard 2: cave takes 0x37D354, `unk_14F` → 0, guard and delay unchanged. **Confirmed** |
| `s2 == wk` at the cave | `pl_special_set` (return addresses 0x1C3C54, 0x1C3B18) and `pl_super_set` (0x1C3A88): `s2` = `a0` = wk on every hit (Ryu only; other characters' call sites not sampled) |
| P / K guard crush | `gc_init`: P (0x1EB) max 43 (48 × 90/100), K (0x1EC) max 38 (× 80/100). **Confirmed** |
| P super cancel | P1 0x1F0 = 1 after `pl_ism_set` (K: 0); Hadouken on hit then the super motion: `pl_super_set` entered with routine_2 7 (special), step 2. **Confirmed** |
| ±5% damage | LP hit, `dm_buff` 350, char_id forced at 0x37D384: 8/9/7/12 → 332 (×0.95); 37/4/36/35/26 → 367 (×1.05, `a0` 0, `v1` 367); Ryu (0) → 350. **Vice is +5%** (decode corrected) |
| Corner fix (`oshi_move`) | forced: edge 1 (cave 0x37D5B0) first branch for dir 1 or step 4/5, else second; edge 2 (cave 0x37D5E0, wall_edge forced 2) first for dir 0 or `(u32)step >= 4` (step −1 too). **Confirmed** (cave logic; a real downed-P1 corner case not played) |
| `shock_set` equal x | forced last case and equal x, attacker dir set to 0 for that hit: `hit_dir` 0 (vanilla 1). **Confirmed** |
| Rugal / Sagat voices | forced in `CpSnd_pl_vo_Req` on a voice call: Sagat 0x1E, Rugal 0x1A, God Rugal 0x1A reach `sdRequestN` unchanged (vanilla: 10). **Confirmed** (code path; the sound itself not checked) |
| FINEST KO voice | P186: Hibiki's level-3 641236P KOs Kyo in Training (Sys+0x132/0x133 and Sys+0x136, the Training no-KO bytes, cleared at `total_calc`; Kyo's vital set to 30). The KO reaches `fko_mark_add` with 20,000, under the 50,000 that sets Sys+0x11B = 1; forced to 50,001 there, `akebono_pull` calls `dm09_spko_set`: Sys+0x2F 1 → voice 0x86, forced 0 → 0x85 (vanilla: 0x85 / 0x86). **Confirmed** (swap; what Sys+0x2F selects UNVERIFIED) |
| K defence cut (`dm_die_ck`) | P186: Hibiki C groove level-3 641236P on Kyo K groove (Training no-KO byte Sys+0x132 cleared at `dm_die_ck` entry, else it returns before the cut); cave `s0` = defender 0x481D50. Natural (rage on, `max_timer` 1080, meter 72): `dm_buff` 5,775 → 5,054 (−⅛). Forced `max_timer` 0: meter 72 → 5,054, 15 → 5,054, 14 → 5,775 (vanilla cuts only with rage on). **Confirmed** |
| A Custom Combo (`pl_oricom_ok_ck`) | P186: Ryu with groove byte 0x1E9 forced to A and a full meter (0x90); HP+HK in neutral → 1. Forced `routine_2` 3 (attack) at entry, restored at return: step 1 / 0x1CD 0 → 0 (vanilla 1); step 3 / 0x1CD 0 → 0; step 1 / 0x1CD 1 → 1; step 3 / 0x1CD 1 → 1 (vanilla 0). **Confirmed** (what sets 0x1CD on a real air attack not traced) |

## ELF data changes (applied as data patches)

| Address | Symbol | What |
|---|---|---|
| 0x3813D3 | `bg_color_tbl` | entry 0 clear colour 0x00000000 → 0x02000000 (render state 0x14; UNVERIFIED whether progressive-only) |
| 0x39ADC0 | `player_name_init_tbl` | one name byte |
| 0x39BA14-0x39E115 | `cmdlist00`-`cmdlist2f` | command lists |
| 0x3CCD29, 0x3CCD49 | `anon_64/65` | name text (God Rugal) |
| 0x3D05D0-0x3D05EF | `sp_gauge_tbl` | S-groove charge rate (readme: +1 per tick) |
| 0x3D2AA8-0x3D6647 | `anon_247_003D2AA0` | move-name and quote text |

## AFS02 entries

41 changed (fids 6, 7, 8, 11, 140, 193, 198, 201, 228, 232, 256, 260, 264, 283, 298, 356, 357, 360, 363, 371, 375, 384,
390, 410, 411, 422, 425, 446, 447, 452, 453, 456, 458, 459, 474, 485, 488, 492, 498, 513, 517); character mapping in
docs/cvs2-pro-survey.md section 2.
