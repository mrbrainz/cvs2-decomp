# Live-$a0 flagged-site review (2026-10-25)

Reviewed all 67 `clobbered` source sites from `python3 port/tools/live_args.py src --scan`.
Evidence: original local asm/nonmatchings caller bodies (including branch targets and delay
slots); for six matched callers whose asm files are absent, original ELF instructions at the
addresses below. Addresses are call instructions, including tail `j` calls. Multiple source
sites in the same caller map to successive machine calls, counting unflagged sites too.

**No exclusion or argument override is needed for these 67 sites.** The value at each call
is the enclosing function's first parameter. Most earlier calls are on separate branches;
others are macro false positives, explicit argument restores, or leaf callees that preserve
$a0. This is a review of this snapshot, not proof for future matched code or the other 829
unflagged sites. In particular, the scanner's `clobbered` marker is textual, not control-flow
analysis. Re-audit new sites after matching sweeps.

| Source site | Caller → callee | PS2 call PC | Evidence |
|---|---|---|---|
| bat.c:51 | bat_000 → pl0e_bat_die | 0x0017E070 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| bat.c:54 | bat_000 → pl0e_bat_erase | 0x0017E080 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| cmd.c:841 | btn_ck_ok_ck → btn_check_next | 0x00295924 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| cmd.c:919 | dash_check_next → check_until | 0x00295E00 | No preceding machine call; macro syntax triggered the flag. |
| cmd.c:969 | cmd_check_next → check_until | 0x00295E20 | No preceding machine call; macro syntax triggered the flag. |
| cmd.c:1018 | rnd_check_next → check_until | 0x00295E34 | No preceding machine call; macro syntax triggered the flag. |
| cmd.c:1025 | btn_check_next → check_until | 0x00295E50 | No preceding machine call; macro syntax triggered the flag. |
| cs_2DACE0.c:28 | CS_Music_Pause → CpSnd_pause_off | 0x002DAD14 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| cs_2DACE0.c:153 | CS_PauseMove00 → CS_PauseMove000 | 0x002DBA60 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| cs_2DACE0.c:368 | CS_PauseMove04 → CS_PauseMove042 | 0x002DCF60 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| cs_2DACE0.c:541 | CS_PauseMove09 → CS_PauseMove090 | 0x002DE6B0 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| cs_2DACE0.c:547 | CS_PauseMove09 → CS_PauseMove092 | 0x002DE6D0 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| dm03.c:142 | dm03_id09_init → dm03_id09_move | 0x001679F4 | No preceding machine call; macro syntax triggered the flag. |
| em_184520.c:1339 | em_move13 → em_move_exit | 0x0018AA38 | Other branches restore $s0; walk_stop_check (0x18A710–0x18A7B8) preserves $a0. |
| em_184520.c:1386 | em_move31 → em_move_exit | 0x0018AFC8 | Call delay slot restores $a0 from saved entry argument $s0. |
| em_184520.c:1415 | em_move32 → em_move_exit | 0x0018B084 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl00.c:317 | pl00_nml_k02 → pl_jump_sub | 0x001C341C | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl04.c:74 | pl04_app_int → pl04_app_mov | 0x001CD6D4 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl07.c:611 | pl07_sp31 → pl_rate_add | 0x001D894C | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl07.c:632 | pl07_sp32 → pl_rate_add | 0x001D89F8 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl08.c:893 | pl08_sp66 → pl_jump_sub | 0x001DD324 | balrog_lever (0x1DC510–0x1DC594) leaves $a0 untouched. |
| pl09.c:97 | pl09_appear0 → pl_to_normal | 0x001DF540 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl09.c:551 | pl09_sp12 → pl_to_sit | 0x001E07A4 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl0c_17D6B0.c:29 | pl0c_eff_init → pl0c_eff_move | 0x0017D81C | No preceding machine call; macro syntax triggered the flag. |
| pl0c_1E9D90.c:382 | pl0c_sp03 → pl_rate_dir | 0x001EB018 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl0d.c:866 | pl0d_sp093 → pl_jump_sub | 0x001F0C18 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl0d.c:989 | pl0d_sp0b3 → pl_rate_add_x | 0x001F1014 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl0f.c:182 | pl0f_nml_k02 → pl_jump_sub | 0x001F73AC | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl0f.c:812 | pl0f_sp073 → pl_rate_add_x | 0x001F93E4 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl10.c:739 | pl10_sp44 → pl_to_normal | 0x001FCA34 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl10.c:1234 | pl10_sp91 → pl_rate_dir | 0x001FDCC4 | sp90_tuika_ck (0x1FDBA0–0x1FDBFC) leaves $a0 untouched. |
| pl11.c:707 | pl11_sp410 → rekka11_rate_set | 0x00200864 | No preceding machine call; macro syntax triggered the flag. |
| pl11.c:740 | pl11_sp420 → rekka11_rate_set | 0x002009F4 | No preceding machine call; macro syntax triggered the flag. |
| pl11.c:867 | pl11_sp54 → pl_to_normal | 0x00200FB4 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl13.c:71 | pl13_appear0 → pl_to_normal | 0x00204800 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl1a.c:1442 | pl1a_nage2 → pl_to_normal | 0x002201F4 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl1b.c:120 | pl1b_appear0 → pl_to_normal | 0x0022050C | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl1d.c:112 | pl1d_appear0 → pl_to_normal | 0x00227304 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl1f.c:464 | pl1f_sp410 → rekka1f_rate_set | 0x0022F3A4 | No preceding machine call; macro syntax triggered the flag. |
| pl1f.c:497 | pl1f_sp420 → rekka1f_rate_set | 0x0022F534 | No preceding machine call; macro syntax triggered the flag. |
| pl1f.c:614 | pl1f_sp54 → pl_to_normal | 0x0022FB04 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl20.c:338 | pl20_sp03 → pl_to_normal | 0x00232074 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl24.c:1372 | pl24_sp61 → pl_rate_clr | 0x0023EB4C | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl26.c:75 | pl26_init → efct26_set | 0x00243654 | No preceding machine call; macro syntax triggered the flag. |
| pl27.c:733 | pl27_sp63 → pl_rate_add_x | 0x00248B90 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl2d.c:942 | pl2d_sp093 → pl_jump_sub | 0x0025BDA8 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl2d.c:1064 | pl2d_sp0b3 → pl_rate_add_x | 0x0025C194 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl2e.c:1067 | pl2e_spc3 → pl_rate_add_x | 0x00260714 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl2f.c:465 | pl2f_nml_k02 → pl_to_normal | 0x00262384 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl2f.c:950 | pl2f_sp34 → pl_to_normal | 0x00264080 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl2f.c:1140 | pl2f_sp53_e3 → pl_to_sit | 0x00264A94 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_19DC50.c:141 | to_continue_init → cont_nando | 0x0019F6C8 | No preceding machine call; macro syntax triggered the flag. |
| pl_266FC0.c:622 | pl_mv0E2 → pl_mv0E3_exit_set | 0x0026C418 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:625 | pl_mv0E2 → pl_mv0E3_exit_set | 0x0026C428 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:678 | pl_mv10 → rate_run | 0x0026C890 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:828 | dm_tobi → dm_chr_dir_set | 0x0026D030 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:1089 | pl_dm02 → move1_exit_set | 0x0026DED8 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:1136 | pl_dm12 → move1_exit_set | 0x0026E198 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:1359 | pl_dm52 → pl_sleep_set | 0x0026EE20 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:1368 | pl_dm52 → move1_exit_set | 0x0026EE60 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:1452 | pl_dm71 → pl_sleep_set | 0x0026F108 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pl_266FC0.c:2433 | oricom_ck → cmd_HH_check | 0x00273FC8 | No preceding machine call; macro syntax triggered the flag. |
| pls1b.c:380 | pls1b_die → pls1b_ers | 0x0028258C | No preceding machine call; macro syntax triggered the flag. |
| pls2f.c:192 | type03_mov_00292370 → type03_mv01 | 0x00292394 | Entry argument on this branch (earlier calls bypassed or argument restored). |
| pls2f.c:250 | type05_mv02 → pls2f_rate_sub | 0x00292898 | No preceding machine call; macro syntax triggered the flag. |
| type01.c:123 | type02_mov_002A72A0 → pshl_hit_stop_ck | 0x002A72B4 | No preceding machine call; macro syntax triggered the flag. |
| type01.c:173 | type04_mov_002A7800 → pshl_hit_stop_ck | 0x002A7814 | No preceding machine call; macro syntax triggered the flag. |
