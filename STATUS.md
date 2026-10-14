# Function status
Legend: matched | close | functional | unknown. Only list functions that have been worked on.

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
