# R139 — struct-view sweep (2026-11-04)

Seven functions integrated this session: `pl_sel_demo` (0x001B5E40), `st07_07_move` (0x002D1A00), `Replay_play_start` (0x001A1110), `gr_sel_wait` (0x001B5560), `pl_sel_init1` (0x001B5620), `rs_sel_init` (0x001B6090), and `rs_sel_end` (0x001B62C0). All pass the full byte-identical build. Game INCLUDE_ASM: **2,862 → 2,855**. Coverage and four hand-match registry tests pass.

The local transform is `try/hf/lui/transform.py TU SYMBOL FUNCTION...`; the inventory driver is `try/hf/lui/rescore_all.py`. It handles constant array, M2C_FIELD, cast-array and synthetic fa-pointer accesses, preserves existing union and block-scope views, and keeps draft element widths when converting offsets. Existing TU accesses retain an array view. Each candidate global is scored independently; simultaneous rewrites of several globals are not implied. These scratch files and compiler logs are local and gitignored.

Compound member increments avoid signed byte loads. Predecrement preserves the unsigned halfword load in the four nearby selection functions; rs_sel_init also drops an extra Work_init_all argument, and rs_sel_end uses an unsigned member for the 0xFF store. These changes were individually scored and then checked together by the full build.

The final inventory covers all **164** R138 candidates from `try/hf/lui/summary.txt` (194 result rows, including separate global views). Already integrated targets are skipped. “No constant global access” means the retained draft has no supported constant-global expression for this transform; it does not assert that the function has no global accesses. Classes below describe observed residual diffs; instruction classes use the verbose scorer excerpt and are not a complete semantic diagnosis.

| Function | Global / result |
|---|---|
| `dialing_50` | `dcon_tk_w`: load signedness (2 lines) |
| `special_req_ck` | no constant global access |
| `st01_05_move` | `scroll_work`: compile: unresolved identifier |
| `TrainingTurboSet` | `CS_Train_Work`: instruction selection/control flow (6 lines) |
| `SerifuInit` | already integrated |
| `Set_DirectModemError` | already integrated |
| `mode_edit_0007` | `ge_warning_mes_tbl`: instruction selection/control flow (10 lines) |
| `PullSign` | no constant global access |
| `nwInit_UserProfile` | `user_prof`: instruction scheduling (8 lines) |
| `search_move_30` | `dcon_tk_w`: instruction selection/control flow (14 lines) |
| `st07_02_move` | `scroll_work`: address/constant materialization mismatch |
| `sw_set` | `ReplayWork`: instruction selection/control flow (14 lines); `player_work`: compile: draft/type error |
| `dm09_00_0000` | no constant global access |
| `network_data_load` | already integrated |
| `GameEntrance` | no constant global access |
| `LoadBinReq` | already integrated |
| `dm02_move_009` | `SelectWork`: instruction selection/control flow (7 lines) |
| `pshl27_00_042` | `scroll_work`: instruction selection/control flow (18 lines) |
| `st07_07_move` | already integrated |
| `menu_sw_get` | `Psw`: instruction selection/control flow (19 lines) |
| `op_swdata` | `Psw`: instruction selection/control flow (19 lines) |
| `net_vs_room_obj01_mv` | `floor_cursor_tbl`: instruction selection/control flow (21 lines) |
| `tk_rank_mark2` | `rrank_pos`: instruction selection/control flow (24 lines); `test_rank`: instruction selection/control flow (21 lines) |
| `pl0a_sp032` | `scroll_work`: instruction selection/control flow (3 lines) |
| `pshl27_00_041` | `scroll_work`: instruction selection/control flow (23 lines) |
| `tk_eff_mv_00333AF0` | no constant global access |
| `continue_move` | already integrated |
| `Replay_play_start` | already integrated |
| `TitleLogoCamMove` | `cam_w`: instruction selection/control flow (25 lines) |
| `message_move_30` | `dcon_tk_w`: instruction scheduling (20 lines) |
| `pl25_sp75` | `scroll_work`: instruction selection/control flow (26 lines) |
| `screen_lr_ck` | `scroll_work`: instruction selection/control flow (26 lines) |
| `continue_cont` | no constant global access |
| `yes_no_check` | `Psw`: instruction selection/control flow (17 lines) |
| `dcon_init` | already integrated |
| `draw_work_stack` | `sys_obj_prio`: instruction selection/control flow (29 lines) |
| `cont_player_id_return` | `player_work`: compile: draft/type error |
| `screen_in_ck` | `scroll_work`: register/operand mismatch (30 lines) |
| `ps2McGetInfo` | `Ps2_card_work`: instruction selection/control flow (31 lines) |
| `daimon_pos_init` | `pl_init_pos_tbl`: instruction selection/control flow (33 lines) |
| `CS_PauseMove010` | `CS_Train_Work`: instruction selection/control flow (35 lines) |
| `ScrollInit` | already integrated |
| `esel_cng` | `CS_Train_Work`: instruction selection/control flow (37 lines); `SelectWork`: instruction selection/control flow (35 lines) |
| `rules_and_regulation` | `dcon_tk_w`: instruction selection/control flow (11 lines) |
| `tk_bar_mv` | `bar_str_pos`: instruction selection/control flow (36 lines) |
| `continue_connect` | `dcon_tk_w`: instruction selection/control flow (1 lines) |
| `demo_play00` | no constant global access |
| `esel_work_mov01` | `SelectWork`: instruction selection/control flow (37 lines) |
| `ps2McOpen` | `Ps2_card_work`: instruction selection/control flow (37 lines) |
| `tk_eff_invitaion` | no constant global access |
| `body_main` | `ReplayWork`: instruction selection/control flow (40 lines) |
| `his_model_007` | `Psw`: instruction selection/control flow (40 lines) |
| `sel_stage` | `SelectWork`: address/constant materialization mismatch; `player_work`: compile: conflicting declaration |
| `change_connect` | `dcon_tk_w`: instruction selection/control flow (12 lines); `network_work`: compile: draft/type error |
| `cs_menu_in_check` | already integrated |
| `new_connect` | `dcon_tk_w`: instruction selection/control flow (10 lines); `network_work`: compile: draft/type error |
| `tk_eff_mv3_00331FA0` | `eff09_cursor_pos`: instruction selection/control flow (41 lines) |
| `pit01_03` | already integrated |
| `tk_tor_waku_mv` | `MyEntryInfo`: instruction selection/control flow (42 lines); `tr_pos`: instruction selection/control flow (48 lines) |
| `network_rules_and_regulation` | `dcon_tk_w`: instruction selection/control flow (34 lines) |
| `ps2McFormat` | `Ps2_card_work`: instruction selection/control flow (43 lines) |
| `AR_camera_init` | no constant global access |
| `esel_work_mov16` | `SelectWork`: instruction selection/control flow (44 lines) |
| `play_demo_work_set` | no constant global access |
| `result_char_set` | `re_cursor_pos_x_tbl`: instruction selection/control flow (44 lines) |
| `LoadBusyCheckOnce` | `load_w`: instruction selection/control flow (45 lines) |
| `cmd_buff_set` | `cmd_buff`: instruction selection/control flow (22 lines) |
| `ps2McGetDir` | `Ps2_card_work`: instruction selection/control flow (46 lines) |
| `body_load` | no constant global access |
| `pause_pr` | no constant global access |
| `CS_PauseDrawSaver` | `CS_Pause_Work`: address/constant materialization mismatch; `Psw`: address/constant materialization mismatch |
| `EasySelectMainMove` | `SelectWork`: instruction selection/control flow (9 lines) |
| `ps2McChdir` | `Ps2_card_work`: instruction selection/control flow (25 lines) |
| `tk_sw_set` | `Psw`: instruction selection/control flow (60 lines); `tk_dc_sw`: instruction selection/control flow (26 lines) |
| `catch_range` | `scroll_work`: compile: unresolved identifier |
| `no_guard_set` | no constant global access |
| `st03_06_move` | `scroll_work`: instruction selection/control flow (52 lines) |
| `mess_setting` | `dcon_tk_w`: instruction selection/control flow (43 lines) |
| `st07_08_move` | `scroll_work`: address/constant materialization mismatch |
| `esel_main` | `SelectWork`: instruction selection/control flow (15 lines) |
| `ef_zanzo_int08` | `level_col_tbl`: address/constant materialization mismatch |
| `key_cfg_st` | already integrated |
| `vms_file_exist_ck2` | `Ps2_card_work`: instruction selection/control flow (65 lines) |
| `body_round` | `ReplayWork`: instruction selection/control flow (61 lines) |
| `player_move` | `player_work`: compile: draft/type error |
| `pls0d_fr4_move` | already integrated |
| `subsystem_check` | `ge_money_tbl2`: instruction selection/control flow (67 lines) |
| `TrainingInit` | already integrated |
| `key_cfg_ld` | already integrated |
| `set_net_vsconf` | `CS_Option_Work`: instruction selection/control flow (60 lines); `ColPlayer`: instruction selection/control flow (72 lines); `UsePlayer`: instruction selection/control flow (74 lines) |
| `esel_work_mov08` | `SelectWork`: instruction selection/control flow (60 lines) |
| `fog_init` | `fog_w`: instruction selection/control flow (45 lines) |
| `pls2d_fr5_move` | `scroll_work`: register/operand mismatch (16 lines) |
| `dm02_move_015` | `SelectWork`: instruction selection/control flow (62 lines) |
| `Vms_exist_check` | `Ps2_card_work`: instruction selection/control flow (78 lines) |
| `dm02_move_002` | `SelectWork`: address/constant materialization mismatch |
| `st07_0f_move` | `scroll_work`: address/constant materialization mismatch |
| `tk_eff_mv3_00333B80` | no constant global access |
| `network_select_menu` | `dcon_tk_w`: instruction selection/control flow (16 lines) |
| `ClearBonusCalc` | `clr_bonus_wk`: address/constant materialization mismatch |
| `Disp_HerecomeString` | `hc_pos`: address/constant materialization mismatch |
| `ratio_sub_dec` | `SelectWork`: instruction selection/control flow (83 lines) |
| `st07_05_move` | `scroll_work`: instruction selection/control flow (87 lines) |
| `esel_work_mov0c` | `SelectWork`: instruction selection/control flow (88 lines) |
| `set04_mv` | no constant global access |
| `fog_enable_set` | `fog_w`: address/constant materialization mismatch |
| `op_item_flash_sub` | no constant global access |
| `esel_end` | `SelectWork`: instruction selection/control flow (82 lines) |
| `ratio_select` | `SelectWork`: address/constant materialization mismatch |
| `training_disp` | `CS_Train_Work`: address/constant materialization mismatch |
| `tk_eff_mv7_0032BDA0` | `eff7_pos`: instruction selection/control flow (109 lines) |
| `st07_0b_move` | `scroll_work`: instruction selection/control flow (88 lines) |
| `CS_PauseCheck` | `CS_PadInfo`: instruction selection/control flow (179 lines); `CS_Pause_Work`: compile: draft/type error |
| `vms_file_exist_ck` | `Ps2_card_work`: instruction selection/control flow (116 lines) |
| `tk_eff_mv3_00332FE0` | no constant global access |
| `CS_PauseInit` | `CS_Pause_Work`: address/constant materialization mismatch |
| `tk_eff_cursor1_mv_003412B0` | no constant global access |
| `ending_set` | `CS_Option_Work`: instruction selection/control flow (130 lines) |
| `tk_eff_mv_00340DD0` | no constant global access |
| `esel_color_set` | `SelectWork`: instruction selection/control flow (130 lines) |
| `restore_button_config` | `CS_Option_Work`: instruction selection/control flow (120 lines) |
| `dm02_move_001` | `SelectWork`: address/constant materialization mismatch |
| `start_demo` | no constant global access |
| `esel_init_sub` | `CS_Train_Work`: address/constant materialization mismatch; `SelectWork`: address/constant materialization mismatch; `player_work`: compile: conflicting declaration |
| `sel_exit` | no constant global access |
| `esel_work_mov05` | `SelectWork`: instruction selection/control flow (172 lines) |
| `netfile_load_move` | `dcon_tk_w`: instruction selection/control flow (173 lines); `mc_w`: instruction selection/control flow (193 lines) |
| `st07_0c_move` | `scroll_work`: instruction selection/control flow (154 lines) |
| `esel_ewait` | `SelectWork`: instruction selection/control flow (152 lines) |
| `st02_04_move` | no constant global access |
| `bupGetTimestamp2` | `Ps2_card_work`: compile: unresolved identifier |
| `stage_init` | `CS_Option_Work`: address/constant materialization mismatch; `CS_Train_Work`: address/constant materialization mismatch; `player_work`: compile: draft/type error |
| `Vms_load_data` | `Ps2_card_work`: instruction selection/control flow (194 lines) |
| `entry_disp_dataN` | `user_prof`: address/constant materialization mismatch |
| `CS_PauseMove031_sub` | `CS_Option_Work`: instruction selection/control flow (212 lines) |
| `nwSetMenu_BalloonMessage` | `dcon_tk_w`: instruction selection/control flow (199 lines) |
| `tk_eff_moji` | no constant global access |
| `sel_item10_08` | `SelectWork`: address/constant materialization mismatch |
| `pl_entry_mv` | no constant global access |
| `tk_dialog_mv03` | `test_size`: address/constant materialization mismatch |
| `sel_item10_11` | `SelectWork`: instruction selection/control flow (221 lines) |
| `esel_netstg` | `SelectWork`: instruction selection/control flow (110 lines) |
| `sel_item04` | `SelectWork`: instruction selection/control flow (254 lines) |
| `dc00_mes_disp` | no constant global access |
| `sel_item10_09` | `SelectWork`: instruction selection/control flow (178 lines) |
| `sel_item10_02` | `SelectWork`: address/constant materialization mismatch |
| `TrainingWorkSet` | `CS_Train_Work`: compile: draft/type error; `vital_buff0`: compile: draft/type error; `vital_total`: compile: draft/type error |
| `anal_vms_image` | `CS_Option_Work`: compile: draft/type error; `ColPlayer`: instruction selection/control flow (335 lines); `RAM_FREE_WORK_START`: compile: draft/type error; `UsePlayer`: instruction selection/control flow (361 lines) |
| `light_set` | no constant global access |
| `sel_item10_10` | `SelectWork`: instruction selection/control flow (333 lines) |
| `sel_item05` | `SelectWork`: address/constant materialization mismatch |
| `op_sound_enable_sub` | `CS_Option_Work`: instruction selection/control flow (377 lines) |
| `tk_manager_mv` | `dcon_free_w`: address/constant materialization mismatch; `hc_pos`: address/constant materialization mismatch |
| `sel_item10_04` | `SelectWork`: address/constant materialization mismatch |
| `ReplayResult` | `Psw`: instruction selection/control flow (483 lines); `ReplayWork`: compile: draft/type error |
| `sel_item10_06` | `SelectWork`: address/constant materialization mismatch |
| `sel_item10_07` | `SelectWork`: address/constant materialization mismatch |
| `Replay_play_set` | `ReplayWork`: compile: draft/type error; `replay_key_timer`: compile: draft/type error; `replay_ply_ptr`: compile: draft/type error; `replay_prev_key`: compile: draft/type error |
| `VersusResult` | `Psw`: instruction selection/control flow (567 lines) |
| `Vms_save_data` | `Ps2_card_work`: instruction selection/control flow (636 lines) |
| `dm15_00_00` | no constant global access |
| `op_change_ck` | `CS_Option_Work`: instruction selection/control flow (553 lines) |
| `sel_item10_12` | `SelectWork`: address/constant materialization mismatch |
| `Replay_record` | `CS_Option_Work`: compile: draft/type error; `ReplayWork`: compile: draft/type error; `replay_key_timer`: compile: draft/type error; `replay_rec_ptr`: compile: draft/type error |
