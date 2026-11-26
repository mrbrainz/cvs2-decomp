// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["research"] = {
 "name": "RE, data + targets",
 "data": {
  "title": "RE, data and decomp targets",
  "updated": "2026-10-28",
  "baseline": "6,547 INCLUDE_ASM of 11,889; 2,804 frame-data moves",
  "sizes": {
   "XS": "under 1 hour",
   "S": "half a day",
   "M": "1-2 days",
   "L": "several days",
   "XL": "split it first"
  },
  "columns": [
   "Backlog",
   "Ready",
   "In progress",
   "Blocked",
   "Done",
   "Won't fix"
  ],
  "phases": [
   {
    "id": "T1",
    "name": "Matching targets"
   },
   {
    "id": "T2",
    "name": "Runtime RE (pcsx2 MCP)"
   },
   {
    "id": "T3",
    "name": "Mechanics follow-ups"
   },
   {
    "id": "T4",
    "name": "Cleanup"
   }
  ],
  "activities": [
   {
    "id": "D10",
    "order": 10,
    "phase": "T4",
    "size": "L",
    "status": "Backlog",
    "depends": [],
    "row": "Match / Shared headers (coordinator)",
    "read": [
     "docs/matching/plw-cleanup.md",
     "CONTEXT.md Conventions (PLW.txt)"
    ],
    "title": "PLW cleanup",
    "description": "M2C_FIELD -> named PLW members, 0x3C0-0x3FF per-character scratch unions. Only when matching pauses (touches src/).",
    "done_when": "Byte-identical build, M2C_FIELD count reduced, numbers in the commit.",
    "note": "2026-11-23: pass 1 done (b3be6640): same-type M2C_FIELD -> wk->name on PLW * bases in 127 TUs, occurrences 11,754 -> 10,992, byte-identical, game INCLUDE_ASM 972 -> 972; dm06/ge/pls1e/pls22 kept (codegen changes), cs_151DB0 skipped (D14). Left (docs/matching/plw-cleanup.md): class B signedness 164, C float/int typing 256 (PLW.txt 0x54/0x58/0x64-0x6C), D widths 60, F unnamed offsets 388, 3,688 void*/s32 bases in plNN (697 functions, arg0 retype). 0x3C0-0x3FF unions conflict with the R99 keep-raw decision: ask before doing them. 2026-11-23 pass 2 (13d8b1bc, 673efe64): unk_054/unk_058/scale_x/y/z retyped f32 with s32 *_bits overlays (440 integer uses renamed), then f32 swaps in 18 TUs: M2C_FIELD 10,992 -> 10,826, byte-identical; ge now passes, dm06/pls1e/pls22 still raw. 2026-11-23 pass 3 (760e0ea1): s32 *_bits overlays on 10 f32 fields, overlay-aware swaps in 39 TUs: M2C_FIELD 10,826 -> 10,719 (total 11,754 -> 10,719), byte-identical. 2026-11-23 pass 4 (6dcde023): 17 new PLW fields at unnamed offsets, swaps in 27 TUs: M2C_FIELD 10,719 -> 10,541 (total -1,213), byte-identical. 41 more candidate fields blocked by src/ indexing generated filler arrays (1,826 constant-index refs in 174 files to remap; 25 variable-index refs pin 0x518/0x558). 2026-11-23: parked by the user (back to Backlog) after passes 1-4; total M2C_FIELD 11,754 -> 10,541. Value is readability and header types, not INCLUDE_ASM; resume only when matching pauses. Pass 2 renames were also applied to drafts: 110 try/am files and 55 open targets' best drafts in matching.db now use *_bits (draft_renamed events), so drafts written before 13d8b1bc keep their meaning. Drafts written against the old header must use *_bits for raw float-bit stores."
   },
   {
    "id": "D15",
    "order": 118,
    "phase": "T1",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "try/hf/type05_pos_set.c",
     "try/hf/v/e1.c"
    ],
    "title": "Parked hand-fix near misses: pls2f/type05_pos_set and pl_1B4C80/rs_sel_main",
    "description": "type05_pos_set: 6 diff lines; the target computes hit+idx, stores dir, then adds frame*8. rs_sel_main: all but the final u16 SelectWork+0xA increment matches; the target recomputes lui at per access while MWCC keeps the base in a1 (struct cast gets lhu right). Revisit only when a new pattern turns up (e.g. from R131) or a permuter run covers them.",
    "done_when": "Both matched byte-identical, or closed Won't fix with the blocking MWCC behaviour documented.",
    "note": "2026-11-23: renumbered from R132 (older notes, HISTORY and STATUS use R132). 2026-11-03: parked after repeated hand attempts. 2026-11-03 later: rs_sel_main MATCHED (block-scope `extern SelW SelectWork;` struct view inside the function makes MWCC emit lui at per access; the file-scope u8[] decl stays). Only pls2f/type05_pos_set remains. Try the same trick (block-scope struct extern) on other near-misses with lui-at-per-access diffs. 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
   },
   {
    "id": "D32",
    "order": 190,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D29"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (D29 run 7 notes)",
     "try/scratch/swarm_d29_7/all_results.txt",
     ".claude/agents/swarm-matcher.md"
    ],
    "title": "D29 run 7 near misses and the 57 band targets with an older D29 pass",
    "description": "2026-11-25, after D29 run 7: 26 targets ended diff 6-67 in TU context (best drafts in try/scratch/swarm_d29_7*/raw_results.txt), e.g. staff_roll01 6, pl2f_sp02 6, dm06_id05_init 8, pet1e/mv03_02 8, entry_mv03 9, SerifuDraw 11, pshl25_00_mov0 11, esel_tr_ratio 12, dm23_cam_shake_mov 12, cptrans_shd 14, CS_PauseCheckSub 18, bat_800_init 22 (D19-like register shift), cursor_sub2 25, esel_init_sub 25, EndingNameSet 28, plCalcAddress 28, tk_block_mv 32, ge_model_009_sub 32, option_set_common_sub 36 (float colouring), hit_back_sub 38, mes_yesno_put 41 (D30 float-literal folding), CS_PauseMove041 48, esel_crsini_sub 54, recover_hp_calc_s 60, possibility_buy_goods 67. continue/cont_set_0000 matches only through (&player_work[i].unk_4D0)[1]: add a real s16 PLW field at 0x4D2 (pl_entry_mv00 reads the same offset as *(s16 *)wk->unk_4D2) and land it by hand. 57 more 51-150 targets had one D29 pass before the R240 draft refresh; run 7 found most 'blocked' targets stale, so give them one closer pass. pl_1B4C80/pl_sel_sub_end_ck carries a stale submitted MATCH flag (claim and reopen refuse) and tk_32FD80/tk_string_mv_00 a NULL owner (TD-104).",
    "done_when": "Every listed near miss and every one of the 57 has had one more Opus closer pass (integrated or RESULT recorded); cont_set_0000 landed or its PLW field rejected with evidence; game INCLUDE_ASM before/after in the note.",
    "note": "2026-11-26 run d33-1: ge_model_009_sub matched (3fb2cc09); possibility_buy_goods 67 -> 53 (case 2 s8 temp and t/price/sum colouring); cursor_sub2 claimed but not started (stop mark). The remaining D32 targets are in try/scratch/d33_run1/batches.txt (lines 5-13, after the D33 near misses); cont_set_0000 not attempted. 2026-11-26 run d33-2: the 26 run 7 near misses all had a pass (matched pl2f_sp02, mv03_02, pshl25_00_mov0, SerifuDraw, esel_tr_ratio, dm23_cam_shake_mov, CS_PauseCheckSub, bat_800_init, esel_crsini_sub, tk_block_mv, option_set_common_sub, mes_yesno_put; cursor_sub2 25 -> 7). Round 3 took 34 of the 61 band targets with only a pre-refresh D29 pass (try/scratch/d33_run1/batches3.txt lines 1-7, 28 tucmp MATCH, 26 integrated incl. preps d9734cf2, 25741ba0, 6c0bd3b3, 65aa6aea); lines 8-13 (27 targets) are untried, dm02_move_003 is in state rejected. cont_set_0000 still not attempted. Stays Ready.",
    "origin": "2026-11-25 D29 run 7 closeout (Opus 5.5 session)"
   },
   {
    "id": "D34",
    "order": 192,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D33"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (D33 run 1 and run 2 notes)",
     "try/scratch/d33_run1/results.txt",
     "try/scratch/d33_run1/lessons.txt",
     ".claude/agents/swarm-matcher.md"
    ],
    "title": "D33 run leftovers: near misses diff 2-20 and four parked matches",
    "description": "2026-11-26, after D33 runs d33-1/d33-2. Best drafts in try/scratch/d33_run1/results.txt. Near misses: pl_sel_sub_pl 2 (addu idx+Sys order), esel_work_mov11 2 (bne operand order), pet1e_pos_set 2 (entry copy order), nwSetMenu_Invitation 4, gr_data_sel 4 (shot_ok_ck delay slot), AR_set_effect_model 6, oshi_check 6, staff_roll01 6, ExpandFont 6, pshl22_00_int 6, cursor_sub2 7, nwSetMenu_BalloonMessage 8, dm06_id05_init 8, entry_mv03 9, dm20_01_work_move_03 10, cmdbuffsubput 12, AR_texture_work_start 12, cptrans_shd 14, dm23_cam_init 15, sel_init 16, Replay_play_sub 16, EndingNameSet 18, plmemCompact 20. Parked: camera_142AB0/camera_set_on_cockpit_grid (tucmp MATCH but 30 ELF bytes differ near 0x143808, likely a wrong symbol in a relocation; tucmp ignores symbol names); win/set_mess_adrs (MATCH with the u16 prep d9734cf2, but the C definition changes static caller win_message, 26 bytes at 0x14F534-0x14F5C9); dm02/dm02_move_012 (MATCH only with dm02_move_008 static, which needs the dm02_id_jmp__38 function table in asm/data/dm02.data.s moved to C data; diff 24 otherwise); fog/fog_enable_set (matches only with volatile stack floats, not accepted).",
    "done_when": "Every listed near miss has had one more Opus closer pass (integrated or RESULT recorded); each park landed or its blocker filed with evidence; game INCLUDE_ASM before/after in the note.",
    "note": "",
    "origin": "2026-11-26 D33 run d33-2 closeout (Opus 5.5 session)"
   },
   {
    "id": "D13",
    "order": 183,
    "phase": "T1",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "D14"
    ],
    "row": "Matching / automatch",
    "read": [
     "src/cs_151DB0.c",
     "docs/port-backlog.js P66",
     "docs/matching-swarm.md"
    ],
    "title": "Match the rest of the cs_151DB0 main menu TU",
    "description": "The P66 selection logic moved to D14 (Done 2026-11-23). Left in cs_151DB0: cs_menu_007 only (queue best diff 67). The third menu_model_set00_tbl row at 0x381A18 has state 7, so native Work_move(3) reaches it during menu model animation (P84).",
    "done_when": "cs_menu_007 is matched (byte-identical ninja), so cs_151DB0 has no game INCLUDE_ASM, or its blocker is listed with diffs."
   },
   {
    "id": "D25",
    "order": 186,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "port/recomp/README.md (Boot-path coverage (P65))",
     "tools/recomp_boot_coverage.py"
    ],
    "title": "Match the 48 asm game bodies on the cold-boot path to the title (P65 fallback set)",
    "description": "A deterministic recomp boot-coverage run (2026-11-23) found 708 generated bodies before demo_wait00 at flip 701: 174 matched game, 48 game still INCLUDE_ASM in 21 TUs, 486 library/SDK. Each asm game body on that path needs a native fallback for P65; a match removes it. The 48, in first-hit order: plmemRegisterAlign, plmemCompact, flpad_ram_clear, mlPADConfigSet, mlPADGetALL, flPADACRConf, AR_texture_work_start, AR_camera_init, AR_light_init, camera_init, light_set, fog_enable_set, CS_ConfDefault, net_rule_set, cpsprsyc, LoadBin, LoadTask, flCreateTextureFromTIM2_2, camera_set_on_cockpit_grid, load_sub, nfInit, nfInit_Texture, AR_load_texture_once_memory, Vms_check_unit, Vms_check_block, vms_file_exist_ck, auto_load_disp, auto_load_window, yes_no_check, nfDisp_Sprite, nfCheck, nfSearch, Sjis2Jis, ExpandFont, GTrPrint, FontPut, camera_set_on_cockpit2_grid, draw_work_model, draw_work_sprite_sub, load_req, AR_set_model, sel_item00, dm08_id03_move, draw_work_model_exec, rank_demo01, Set_rank_name, rank_set_sub, dm08_id04. Regenerate the list with `python3 tools/recomp_boot_coverage.py LOG` (command in port/recomp/README.md).",
    "done_when": "Each of the 48 is matched (byte-identical ninja, integrated) or parked with its blocker recorded; the remaining boot-path asm list is in the note.",
    "note": "2026-11-23 (P65 closeout rerun): 43 game asm bodies now on the boot path (5 matched since the first count); regenerate the list with tools/recomp_boot_coverage.py. 2026-11-23 runs 3-8 (d25-3..8): 29 integrated (932 -> 903): flCreateTextureFromTIM2_2, rank_demo01, plmemRegisterAlign, dm08_id04, Vms_check_unit, vms_file_exist_ck, GTrPrint, CS_ConfDefault, cpsprsyc, draw_work_model, Sjis2Jis, dm08_id03_move (K&R, by hand), auto_load_disp, nfCheck, flpad_ram_clear, mlPADConfigSet, mlPADGetALL, Vms_check_block, LoadTask, rank_set_sub, draw_work_model_exec, AR_set_model, nfSearch, nfInit, light_set, draw_work_sprite_sub, AR_load_texture_once_memory, load_req, Set_rank_name. 14 boot-path asm left; TU-context diff and best draft per target in try/scratch/swarm_d25_8/raw_results.txt (earlier runs: swarm_d25_3..7): net_rule_set 2 (one or operand order), load_sub 6, ExpandFont 8, LoadBin 8 (one alignment nop), fog_enable_set 10 with the prep \"s32 unk8; s32 unkC;=>s32 unk8; f32 unkC;\" (a 2-line form writing sp1C out of bounds was rejected), yes_no_check 11, AR_texture_work_start 12, camera_set_on_cockpit_grid 14, camera_set_on_cockpit2_grid 16, camera_init 30, flPADACRConf 80, nfDisp_Sprite 86, plmemCompact 112, FontPut 142. Opus closers matched 20 of the 29. 2026-11-24 run 9 (d25-9, 5 Opus closers): load_sub integrated (903 -> 902, 76fa6125). 13 boot-path asm left, best draft per target in try/scratch/swarm_d25_9/raw_results.txt: net_rule_set 2 (or operand order, canonicalised by MWCC), ExpandFont 6, LoadBin 8 (alignment nop), fog_enable_set 10 (needs the prep \"s32 unk8; s32 unkC;=>s32 unk8; f32 unkC;\"), yes_no_check 11, AR_texture_work_start 12, camera_set_on_cockpit_grid 14, camera_set_on_cockpit2_grid 16, camera_init 30, nfDisp_Sprite 64, flPADACRConf 80, FontPut 90, plmemCompact 112 (prep \"void plmemCompact(void *);=>s32 plmemCompact(void *);\").",
    "origin": "2026-11-23 P65 boot coverage"
   }
  ],
  "completed_ids": [
   "D01",
   "D02",
   "D03",
   "D04",
   "D05",
   "D06",
   "D07",
   "D08",
   "D09",
   "D11",
   "D12",
   "D14",
   "D16",
   "D17",
   "D18",
   "D19",
   "D20",
   "D21",
   "D22",
   "D23",
   "D24",
   "D26",
   "D27",
   "D28",
   "D29",
   "D30",
   "D31",
   "D33"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
