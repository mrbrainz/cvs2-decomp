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
| ELF code (14 game functions + cave) | nothing | PRO C variants in the port, selected at run time (table below) |
| Progressive display (`sceGsSetDefDispEnv`, `flInitialize`, cave 0x37D430 boot prompt, cave 0x37D600 via `load_tex_stage`) | nothing | not ported: the port has its own display (native stays 448 progressive) |

`data_patches.bin`: `"CVS2DP\x01\x00"`, u32 count, then per patch u32 address, u32 length, bytes, zero padding to
4; little-endian. The cave (0x37D300-0x37D637) and the `pl_ism_set` jump-table word 0x3D0068 are code changes and are
left out of it.

## Code changes (vanilla → PRO), by function

PLW offsets are `wk` fields (include/fields/PLW.txt). "Cave" addresses are in the PRO ELF.

| Function (address, TU) | Change | Readme item |
|---|---|---|
| `pl_escape_set` 0x271764 (pl_266FC0.c) | roll: `unk_1AA[1]` (0x1AB) and `unk_1DA[0]` (0x1DA) = 9, not 3 | Roll Cancel window (~3 more frames) |
| `pl_special_set` 0x274530, `pl_super_set` 0x2745F0 (pl_266FC0.c) | both call cave 0x37D300 first (frames grow 0x20 → 0x30). Cave: if `unk_14F[0]` (0x14F, set to 0x1B by the roll) is set: if `guard_bar` ≥ 15 then `guard_bar -= 18` (floor 0), `guard_delay` = 240, `gc_ctr_set(wk)`, `ef_pgcancel2_set(wk, wk->pos_x, 56)`; else `unk_14F[0] = 0`. The cave ends with `a0 = s2`, so the callers' `s2` must be `wk` (UNVERIFIED) | Roll Cancel costs guard meter; no invincibility while the meter flashes |
| `blocking_ck` 0x2741C0, 0x27428C | parry window `unk_1B9[4] = t + 7` (was `+ 5`), both sites | P: +2 tap-parry frames |
| `gc_init` 0x26799C, 0x2679E4 | multipliers swap flags: `unk_1EA[2]` (0x1EC) gets ×80/100, `unk_1EA[1]` (0x1EB) ×90/100 | P guard crush 90%, K 80% |
| `pl_ism_set` jump table `anon_4403` 0x3D0068 | case `GROOVE_P` of the `unk_1EE[2]` (0x1F0, GROOVE_BIT_CANCEL_1F0) switch targets 0x273C04: P sets 0x1F0 = 1 (was 0) | P: special → super cancel |
| `pl_oricom_ok_ck` 0x2987BC (pl_2960A0.c) | `routine_2 == 3`: refused when `unk_1CD` (0x1CD) == 0 (was: when `step` == 3) | A: Custom Combo after an air attack connects |
| `atck_calc` 0x14BA10 (dm.c; `calc_main`/`dm_die_ck` frames grow so the cave can save `ra`) | line `if (wk->char_id == CHAR_BAL) dm_buff *= 95/100` becomes cave 0x37D380: `CHAR_BAL`, `CHAR_SAG`, `CHAR_BLA`, `CHAR_CAM` take the ×95/100 path; `CHAR_KSK`, `CHAR_ZAN`, `CHAR_MAK`, `CHAR_EAG`, `CHAR_VIC` get `dm_buff = dm_buff * 105 / 100` first; `CHAR_VIC` then also takes ×95/100 (the cave returns `v1 = 26`), so Vice nets ×0.9975, not the readme's +5% (decoded, UNVERIFIED in emulator) | ±5% attack |
| `shock_set` 0x14ADCC (dm.c) | last case (`unk_0B[0] < 0`): at equal `pos_x` `hit_dir = atk->dir` (vanilla 1); otherwise unchanged | left corner juggle fix |
| `oshi_move` 0x14C970, 0x14C9B8 (dm.c) | P1 `wall_edge` 1: first branch (`oshi_check(&p[1], &p[0])`) also when `p[0].step` is 4 or 5 (cave 0x37D5B0); `wall_edge` 2: first branch when `p[0].dir == 0` or `(u8)p[0].step >= 4` (cave 0x37D5E0). P2 cases unchanged | P2 can no longer take the corner from a downed P1 |
| `dm_die_ck` 0x14DC64 (dm.c) | K defense cut (`dm_buff -= dm_buff / 8`, floor 100) also when `def->max_timer == 0` and `(u32)def->sp_gauge > 14` (cave 0x37D580) | Hibiki winpose / K rage buff after meter damage |
| `dm09_spko_set` 0x16F31C | announcer: `Sys+0x2F == 0` → voice 0x85, else 0x86 (swapped) | FINEST KO |
| `CpSnd_pl_vo_Req` 0x2BD488, 0x2BD4AC, 0x2BD4D0 (pl_2BD270.c) | the three voice substitutions (Sagat 0x1E, Rugal 0x1A, God Rugal 0x1A → 10) are skipped | Rugal and Sagat call out move names |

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
