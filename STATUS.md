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
| damage_set | 0x148620 | decoded | NOTES "Hit detection model"; not matched (925 instrs, 2 switch tables) |
