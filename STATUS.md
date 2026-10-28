# Function status
Legend: matched | close | functional | unknown. Only list functions that have been worked on.

**Scope:** hand-matched functions only. Most matches come from `tools/automatch.py` (NOTES "Batch matching") and are not listed here; overall progress is `tools/coverage.py --check`.

| Function | Addr | Status | Notes |
|---|---|---|---|
| pl22_win | 0x2360A0 | matched | src/pl22.c; static fn table pl22_win_tbl moved to C |
| pl22_win0 | 0x2360C0 | matched | src/pl22.c |
| pl22_win1 | 0x2360E0 | matched | src/pl22.c. Field names UNVERIFIED (PLW.step, SYS.unk_125) |
| pl22_win2 | 0x236110 | matched | src/pl22.c; static win_chr_tbl moved to C |
| pl22_win3 | 0x236140 | matched | src/pl22.c |
| cmd_sp_upper_ck | 0x236BA0 | matched | src/pl22.c |
| atck_dist_calc | 0x18B3D0 | matched (scratch) | tools/flagtests only (flag evidence), not in src yet |
| count_byte_kana_buf | 0x358390 | matched (scratch) | tools/flagtests only |
| get_tbl_num | 0x166720 | matched (scratch) | tools/flagtests only |
| hit_range_ck | 0x14D510 | matched | src/dm.c; box overlap test (NOTES "Hit detection model") |
| hit_mark_head | 0x147400 | matched | src/dm.c |
| hit_mark_body | 0x147430 | matched | src/dm.c |
| hit_mark_foot | 0x147460 | matched | src/dm.c |
| pl_ck_sub | 0x1463A0 | matched | src/dm.c; attack box vs hurtboxes |
| at_shl_ck | 0x14D730 | matched | src/dm.c |
| hit_check_sub | 0x146800 | matched | src/dm.c |
| hit_checker | 0x146890 | matched | src/dm.c |
| dm_data_set | 0x1472B0 | matched | src/dm.c; hit pipeline |
| hs_timer_set | 0x1476F0 | matched | src/dm.c; hitstop |
| calc_main | 0x14AE00 | matched | src/dm.c; damage formula; switch table anon_1870 in C |
| damage_set | 0x148620 | matched | src/dm.c; 925 instrs, switch tables anon_1134/anon_1135 in C |
| kezuri_calc | 0x14B420 | matched | src/dm.c; chip damage /8 |
| def_calc | 0x14B490 | matched | src/dm.c; defender guts |
| atck_calc | 0x14B5A0 | matched | src/dm.c; attacker modifiers; `dm_buff = dm_buff * 1` needed for the x100% cases |
| total_calc | 0x14BAB0 | matched | src/dm.c; vital/vital_total; first `if` guards only the subtraction |
| no_guard_sub | 0x147690 | matched | src/dm.c |
| hit_mark_set | 0x147360 | matched | src/dm.c |
| hit_mark_sub | 0x147490 | matched | src/dm.c; spark pos + effects |
| grd_enable_ck | 0x149570 | matched | src/dm.c; guard/auto-guard; tables anon_1337/1338 in C; `if (!(x == 0)) return 1; else return 0;` needed |
| dm_set_ashi | 0x147FE0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_bbokki | 0x148020 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_body0 | 0x147E40 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_body1 | 0x147E80 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_body2 | 0x147EC0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_die | 0x148150 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_dkihon | 0x1480B0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_down | 0x147FA0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_edown | 0x148110 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_fdown | 0x1480D0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_guru | 0x148070 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_h_back | 0x148220 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_hbokki | 0x148000 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_head0 | 0x147D80 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_head1 | 0x147DC0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_head2 | 0x147E00 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_kihon | 0x148030 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_kuzure | 0x1481B0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_land | 0x1481E0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_ne | 0x148190 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_nml | 0x147CD0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_pdown | 0x1480F0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_poidown | 0x148130 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_poison | 0x148040 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_ranbu | 0x1481D0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_seiou | 0x148010 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_sit0 | 0x147F00 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_sit1 | 0x147F10 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_sit2 | 0x147F20 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_sleep | 0x148170 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_tobi | 0x147F30 | matched | src/dm.c; sets reaction type +0x187 |
| dm_set_vec | 0x147FC0 | matched | src/dm.c; sets reaction type +0x187 |
| dm_rate_set | 0x26F610 | matched | src/pl_266FC0.c; launch velocity from dm_bound_tbl/dm_vector_tbl |
| hit_back_sub | 0x26F6F0 | close | try/hit_back_sub_close.c (gitignored): logic exact, only kind/keeper base regs a1<->a2 swapped |
| nml_col_set | 0x29A890 | matched | src/set_29A050.c; loop must be `goto check;` body/check form (unrotated `b` + bottom test) |
| plt_chg_check | 0x29A1D0 | matched | src/set_29A050.c; s32 col, field alias struct for the 0x1D8 store |
| plt_sub_reset | 0x29A540 | matched | src/set_29A050.c; `s32 pal` (s8 gives slti/xori/beqz), `> 7` branch order |
| plt_reset | 0x29A4F0 | matched | src/set_29A050.c; `if (a == b) return;` gives xor/sltiu/bnez |
| plt_chg | 0x29A390 | matched | src/set_29A050.c; status_col_tbl typed as 14 x {u16 col, s8 set_type, s8 calc_type} (calc_col_00 reads +0, plt_chg +2/+3); calc_col_tbl[4] u16 (*)(PLW *, s32); `s32 col` declared first |
| plt_move | 0x29A0D0 | matched | src/set_29A050.c; `for (i = 0; i < 2; i++) { wk = &player_work[i]; ...` (do/while or pointer-step loops swap s0/s1) |
| ScrollMainMove | 0x2C0CD0 | matched | src/scr.c; `scr_main_jmp__38[scroll_work[0]](scroll_work)` tail jump, scroll_work as u8[] (layout UNVERIFIED) |
| check | 0x1460A0 | matched | src/dm.c; old-style `void player_check();` (called with no arg); 0x182 = unk_17C[6], 0x1A4 read as `(u8)unk_1A3[1]` (lbu; raw cast-pointer adds addiu) |
| oshi_move | 0x14C8D0 | matched | src/dm.c; 0x19C = `(u8)unk_19B[1] != 0`, 0x1E0 via `s32 t = (u8)unk_1DE[2]` then `t == 1` (u8 local adds andi) |
| calc_col_02 | 0x29A7B0 | matched | src/set_29A050.c; local u16 pair {0xB184, 0x8000}, signed (palette_timer / 8) % 2; compiler-emitted constant moved via config/c_data.txt |
| fade_col_set | 0x29A900 | matched | src/set_29A050.c; s74: local src copy `s` declared before d, goto-rotated loop (permuter score-335 base) |
| cam_shake_set | 0x145E70 | matched | src/camera_1459C0.c; s74: TU-local ScrollWorkCam struct view (symbol+offset addressing needs struct fields, not array casts) |
| cam_shake_move | 0x145EB0 | matched | src/camera_1459C0.c; s74: switch {0,1,4,5} / {2,3}; table anon_109_003C6920 moved to config/c_data.txt |
| camera_move | 0x145DB0 | matched | src/camera_1459C0.c; s74: switch case order 1, 2, 0 (each own break) gives beqz-first lowering; temps x/y store +0xC before +0x0 |
| stage_set_move | 0x2D53D0 | matched | src/stg.c; s79: the a0/a1 swap was the jump-table call taking `sw` as its argument (`stage_mv_jmp_tbl__58[stage_type](sw)`); TU-local ScrollWorkStg view |
| tk_eff_mv_01 | 0x330100 | matched | src/tk_32FD80.c; s82: M2C_FIELD casts CSE a0+4 (addiu a2); a TU-local struct param (TKEFF_UNK, layout UNVERIFIED) removes it |
| tk_eff_mv_02 | 0x330190 | matched | src/tk_32FD80.c; s82: same struct as 01, Tr_matching_chat branch inverted |
| efct_set_k | 0x280CA0 | matched | src/pls1b.c; s83: `beqz v0` before `move s0,v0` needs `if ((t = Pull_work(..)) != 0)`; callee efct_set_00280BF0 declared `void *` with no return (implicit v0, callee unchanged) |
| free_set_0027FF30 | 0x27FF30 | matched | src/pls1a.c; s83: same assign-in-if as efct_set_k |
| dm24_work_set | 0x176750 | matched | src/dm24.c; s83b: automatch assign_in_if variant; TU forward decl `M2C_UNK dm24_work_set()` -> `void dm24_work_set(void)` |
| pl2f_sp91 | 0x265A40 | matched | src/pl2f.c; s84: automatch assign_in_if sweep |
| pshl0e_00_set | 0x2A0D80 | matched | src/pshl0e_2A0D80.c; s84: assign_in_if |
| pshl0e_es_set | 0x2A0E30 | matched | src/pshl0e_2A0D80.c; s84: assign_in_if |
| pshl0e_01_set | 0x2A17F0 | matched | src/pshl0e_2A17F0.c; s84: assign_in_if MATCH alone but failed in TU with void* params; sibling pshl0e_00_set body (PLW *) renamed |
| pshl0e_esj_set | 0x2A18A0 | matched | src/pshl0e_2A17F0.c; s84: same, from pshl0e_es_set |
| pshl27_00_062 | 0x2B4F70 | matched | src/pshl27.c; s84: slt not sltu = `scroll_work[1] - 0xA00000` (0xFF600000 literal is unsigned); pshl27_char_set(wk, 0x1D) arg missing in draft |
| pl0b_sp40 | 0x1E7C10 | matched | src/pl0b.c; s84: bltz needs `vel_y >= 0` (m2c wrote `> -1`, gives slti/bnez) |
| free_kouholists | 0x355450 | matched | src/kh.c; s84b: automatch plw_params variant (void * -> PLW *) |
| pl0f_nml_p00 | 0x1F7060 | matched | src/pl0f.c; s84c: dropped draft rate_x_dir proto (TU clash); `var_a1 = 3; if (..) {..}` -> if/else |
| pl2d_nml_p00 | 0x2592C0 | matched | src/pl2d.c; s84c: same as pl0f_nml_p00 |
| pl12_nml_p00 | 0x202620 | matched | src/pl12.c; s84d: drop_tu_protos + ternary_if + default_else_block |
| pl2a_nml_p00 | 0x24FEE0 | matched | src/pl2a.c; s84d: same as pl12_nml_p00 |
| tk_eff_mv_04 | 0x3304A0 | matched | src/tk_32FD80.c; s84e: automatch pair_variants |
| tk_eff3_mv | 0x3414C0 | matched | src/tk_340100.c; s84e: pair_variants (pair 4 matched alone but failed in TU; pair 5 kept) |
| set04_type01 | 0x2C3BD0 | matched | src/set04.c; s84f: set04_time_tbl is s8 (lb), draft had u8 |
| pl15_sp00_em | 0x20B970 | matched | src/pl15.c; s84g: single variant (if_ternary) from the diff 5-8 sweep |
| next_read2 | 0x185340 | matched | src/em_184520.c; s85: automatch retry-changed after the m2c-context fix |
| kakuritu_sub | 0x18B370 | matched | src/em_184520.c; s85: automatch retry-changed after the m2c-context fix |
| em_reset2 | 0x18B7C0 | matched | src/em_184520.c; s85: automatch retry-changed after the m2c-context fix |
| ty02_app01 | 0x1C8CF0 | matched | src/pl02.c; s85: automatch retry-changed after the m2c-context fix |
| pl05_app_mov | 0x1D18C0 | matched | src/pl05.c; s85: automatch retry-changed after the m2c-context fix |
| pl07_sp30 | 0x1D8800 | matched | src/pl07.c; s85: automatch retry-changed after the m2c-context fix |
| pl0c_appear0 | 0x1E9EC0 | matched | src/pl0c_1E9D90.c; s85: automatch retry-changed after the m2c-context fix |
| pl20_win3 | 0x230A70 | matched | src/pl20.c; s85: automatch retry-changed after the m2c-context fix |
| pl20_sp73 | 0x232720 | matched | src/pl20.c; s85: automatch retry-changed after the m2c-context fix |
| pl23_sp00 | 0x239E80 | matched | src/pl23.c; s85: automatch retry-changed after the m2c-context fix |
| pl2f_sp11 | 0x263960 | matched | src/pl2f.c; s85: automatch retry-changed after the m2c-context fix |
| com_load_set | 0x19DC50 | matched | src/pl_19DC50.c; s85: automatch retry-changed after the m2c-context fix |
| pl_dm11 | 0x26DFF0 | matched | src/pl_266FC0.c; s85: automatch retry-changed after the m2c-context fix |
| pl_dm21 | 0x26E3F0 | matched | src/pl_266FC0.c; s85: automatch retry-changed after the m2c-context fix |
| pl_dm90 | 0x26F1B0 | matched | src/pl_266FC0.c; s85: automatch retry-changed after the m2c-context fix |
| type01_int_00291E70 | 0x291E70 | matched | src/pls2f.c; s85: automatch retry-changed after the m2c-context fix |
| type03_int_00292330 | 0x292330 | matched | src/pls2f.c; s85: automatch retry-changed after the m2c-context fix |
| type04_int_002924A0 | 0x2924A0 | matched | src/pls2f.c; s85: automatch retry-changed after the m2c-context fix |
| pshl27_00_045 | 0x2B48D0 | matched | src/pshl27.c; s85: automatch retry-changed after the m2c-context fix |
| pshl27_00_053 | 0x2B4C90 | matched | src/pshl27.c; s85: automatch retry-changed after the m2c-context fix |
| pshl27_00_081 | 0x2B5380 | matched | src/pshl27.c; s85: automatch retry-changed after the m2c-context fix |
| st06_01_pull_sub | 0x2D0530 | matched | src/st06.c; s85: automatch retry-changed after the m2c-context fix |
| st07_0c_pull_sub | 0x2D2350 | matched | src/st07.c; s85: automatch retry-changed after the m2c-context fix |
| taiki_reset | 0x184630 | matched | src/em_184520.c; s85b: caller error_to_taiki passes arg0 explicitly |
| pl2f_sp32 | 0x263EF0 | matched | src/pl2f.c; s85b: pl2f_sp3_exit prototype hoisted above first use |
| pl2f_sp33 | 0x263FE0 | matched | src/pl2f.c; s85b: pl2f_sp3_exit prototype hoisted above first use |
| pl_mv08 | 0x26B8E0 | matched | src/pl_266FC0.c; s85b: proto void pl_mv08(void *), pl_mv07 passes wk |
| sake_atck_set | 0x2711C0 | matched | src/pl_266FC0.c; s85b: prototype hoisted above first use |
| pls10_set | 0x279660 | matched | src/pls10.c; s85b: free_set_002797D0 proto hoisted; pls10_set proto/caller void * |
| cmd_236236p_check | 0x293FC0 | matched | src/cmd.c; shared queue round: restore wk/cmd pass-through to command_check; full ELF verified |

| pls17_set | 0x27DD60 | matched | src/pls17.c; free_set3 unsigned byte argument; switch table anon_46_003D07A0 in C; full ELF byte equality |

| omake_exit_set | 0x161810 | matched | src/ce.c; size-checked color_edit_work union byte/struct views; whole ELF byte-identical |
