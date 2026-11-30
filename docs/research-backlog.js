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
    "id": "D35",
    "order": 193,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D34"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (D34 run d33-4 notes)",
     "NOTES.md (MWCC float-literal hascall, D30/D31)",
     "try/scratch/d33_run1/results.txt",
     "try/scratch/d34_parks/"
    ],
    "title": "D34 leftovers: hascall neighbour parks (camera x4, set_mess_adrs)",
    "description": "2026-11-27, after run d33-4. Parks blocked by the MWCC hascall heap bug (NOTES.md D30): camera_142AB0 cockpit_grid, net_grid, demo_grid and ad_demo_grid all tucmp MATCH (drafts in results.txt; cockpit needs the Vp6/prototype block moved to the top of the TU, try/scratch/d34_parks/cam/prep_src.c) but each changes camera_set_on_cockpit2_grid at 0x143808; win/set_mess_adrs MATCH changes win_message (0x14F534-0x14F5C9). Spelling searches failed; the next step is the D31 local-heap tracer (try/scratch/d30/pmw/mwccps2_trace.exe) to find which heap offsets the neighbour literals read. Harness: try/scratch/d34_parks/nbcmp.py (splice drafts, compare named neighbours against build/). Near misses moved to D36 (hand matching, 2026-11-27).",
    "done_when": "Each hascall park landed or closed Won't fix with tracer evidence; game INCLUDE_ASM before/after in the note.",
    "note": "",
    "origin": "2026-11-27 D34 run d33-4 closeout (Opus 5.5 session)"
   },
   {
    "id": "D36",
    "order": 194,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [
     "D34"
    ],
    "row": "Matching / automatch",
    "read": [
     "try/scratch/d33_run1/results.txt",
     "try/scratch/d33_run1/lessons.txt",
     "docs/matching-swarm.md (D34 run notes)",
     "NOTES.md (MWCC float-literal hascall, D30/D31/D34)"
    ],
    "title": "Hand matching the stubborn near misses (23 functions that beat 2+ Opus closer passes)",
    "description": "2026-11-27. The functions that survived two or more Opus closer passes (swarm runs d22-5/6, d29-7, d33-1..4), for a hand pass by a different model. Work one function at a time, no swarm: read its best draft (grep the target in try/scratch/d33_run1/results.txt, last line wins), score it in TU context with `python3 tools/tucmp.py TU FN DRAFT -v` (add `--sub \"OLD=>NEW\"` for a listed prep), and read try/scratch/d33_run1/lessons.txt before starting: most of these are register-colouring and operand-order residues that every recipe there has already been tried on, so a fresh approach (rewrite from the asm, different expression shape, different types) is the point. Targets (diff lines, what is left): esel/esel_work_mov11 2 (bne t3,t4 operand order); pet1e/pet1e_pos_set 2 (param copy order: target copies a3->s0 before a0->s2; s32 K&R params flip the order but swap registers; ANSI definition breaks int-passing callers); dm20_1701B0/dm20_mes_move 2 (one addu a0,v1,a0 operand order; ~30 forms land either here or with tbl/Sys swapped (14-16)); ar/AR_set_effect_model 2 (and s3,v1,v0 vs and s3,v0,v1 after the (k = ~3) align trick); tk_341E10/nwSetMenu_Invitation 4 (branch after Task_bar_ck keeps a nop delay slot; draft fills it with li v0,-1); check_19A440/ExpandFont 6 (np loaded into t3 before dsll32 of arg0; target loads into a0 after); pshl22/pshl22_00_int 6 (index register a0 vs a2 after the pshl22_char_set call); dm/oshi_check 6 (sign-extended xa + pos_x in a2 vs a3); staff/staff_roll01 6 (staff_name_set argument load order (a1, a2, f12 in delay slot); callee masks with &0xFF, original prototype maybe u8); pl_1B4C80/cursor_sub2 7 (compares use r (a1) where target uses the copy c (a3)); traininginit/cmdbuffsubput 8 (target keeps mask 0x8000 in a register (ori a1,zero,0x8000 then and/xor); local s16 xs[2] = {0x10, 0x250} replaces anon_298_003F1E28); tk_312150/nwSetMenu_BalloonMessage 8 (shared constant 3 in a0 vs t0); ce/mes_window 8 (lw 0(s3) into v1 before the 2.0f load; target v0 after; 400 decl orders tried); dm20_170F70/dm20_01_work_move_03 10 (target builds posno+n*4 in t0 and schedules the pos_tbl lui early); set_136DB0/plmemCompact 10 (prep: void plmemCompact(void *);=>s32 plmemCompact(void *); addu/and operand order in the two idx[0] align blocks); ar/AR_texture_work_start 12 (first loop: target counter in v1, -1 in a1); draw_13D3E0/cptrans_shd 14 (prologue argument-copy order, lh a1,62(a0) vs s3, disp_prio/frm_sprite load order before flMeltTrans); cs_13B5A0/plDrawPixel 14 (prep: extern void plDrawPixel(s32, void *);=>extern s32 plDrawPixel(s32, void *); >>16 channel shift scheduling and first OR order; draft uses an offset-named block-scope typedef, check against the evidence rule); dm23/dm23_cam_init 15 (target loads Sys once into t3 and keeps it; every keep-Sys-live form recolours the function (70-74)); pl_1B4C80/sel_exit 16 (case 1 outer counter and sp pointer a1/t1 swap; 150 decl orders tried); replay/Replay_play_sub 16 (prep: replay_key_timer s16 -> u16 (two extern lines; check Replay_record_sub stays identical); sll scheduled before the 0x1AB2 mult, one addu order); tk_305B30/tk_lever_ck4 20 (old and the arg1 copy swap a1/a2 in the inc block; ~220 decl orders tried); fog/fog_enable_set volatile-only (matches only with volatile stack floats (not accepted); needs a non-volatile spelling). Rules: no volatile, no empty blocks or dead code to force a match, no fake fields (struct fields need address + xref evidence), K&R tricks only where the TU's callers need them. tucmp ignores which symbol a relocation names and jump-table data: check relocs with objdump -dr and list switch tables before calling it a MATCH. Land each with `tools/hand_matches.py set` or matching.py integrate; ninja byte-identical and coverage --check; if the full ELF differs in a neighbour (MWCC hascall bug, NOTES.md D30/D34) compare neighbours with try/scratch/d34_parks/nbcmp.py and try re-spelling the neighbour.",
    "done_when": "Each listed function matched byte-identical and integrated, or its note records what was tried and why it is left; game INCLUDE_ASM before/after in the note.",
    "note": "2026-11-27 (gemini-4-carbon, in progress, paused at quota): 10 of 23 matched byte-identical and integrated (200 -> 190 game INCLUDE_ASM; ninja byte-identical + coverage --check after each): esel/esel_work_mov11 ed8d2c58 (function-scope s32 kp = k restores bne t3,t4 order), pet1e/pet1e_pos_set 43210cb0 (ANSI definition after K&R forward decl keeps M2C_UNK callers unchanged and copies a3->s0 before a0->s2), dm20_1701B0/dm20_mes_move 1edd90d0 (two-step pointer arithmetic p = (s8 *)dm20_mes_tbl[n]; p = (s8 *)((Sys_0E << 2) + (s32)p)), ar/AR_set_effect_model 1d9763d4 (hoisting hn = plClayGetPrimitiveSize(spC0) out of & clears LHS hascall), tk_341E10/nwSetMenu_Invitation a011c6a2 (block_1: break / goto block_1 keeps nop delay slot, anon_129_003E2060 to config/c_data.txt, scoped nwDispStr_Html prototype in neighbour tk_eff_mv_003423B0 for +0x40 local-heap hascall shift), pshl22/pshl22_00_int 2b167445 ((s32) C casts instead of explicit fptosi() trigger seeded helper_use_regs[0]=0x30), staff/staff_roll01 9c21e3ec (u8 col_no/fn_size + staff_name_set(s32,u8,u8,f32) + inline (x = set_x)), pl_1B4C80/cursor_sub2 d9aa10fb (u8 cursor_sub(PLW *); u32 r; s32 c = r blocks block-0 copy-prop while id_cursor[(u8)r] masks a1), ce/mes_window cfb28ac1 (nfDisp(f32,f32,f32,char*) arg order + scoped mes_yesno_put/nfDisp prototypes for local-heap hascall), traininginit/cmdbuffsubput aa18ab57 (b = ((m = 0x8000) & c) == m keeps 0x8000 in a1 across and/xor/sltiu inside loop; anon_298_003F1E28 to config/c_data.txt). Investigated & left (2): check_19A440/ExpandFont (6: -O3,p pre-RA scheduler schedules critical-path height-8 lw %gp_rel(np) ahead of height-5 dsll32 arg0, keeping a0 live and forcing np into t3; -O2 places np in a0), dm/oshi_check (6: split def-use web 4D3D8..4D400 for xa + a->pos_x touches only v1/a1/a0/t0 with no a2-coloured neighbour, so graph colouring always picks a2 over a3). Remaining 11 untried/open for next pass: tk_312150/nwSetMenu_BalloonMessage (8), dm20_170F70/dm20_01_work_move_03 (10), set_136DB0/plmemCompact (10), ar/AR_texture_work_start (12), draw_13D3E0/cptrans_shd (14), cs_13B5A0/plDrawPixel (14), dm23/dm23_cam_init (15), pl_1B4C80/sel_exit (16), replay/Replay_play_sub (16), tk_305B30/tk_lever_ck4 (20), fog/fog_enable_set (volatile-only).",
    "origin": "2026-11-27 user request after D34 (Opus 5.5 session): a ticket to throw a different model at the hardest functions"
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
   },
   {
    "id": "D38",
    "order": 196,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/native-port.md Native 2D text (P166), the menus-and-fight list"
    ],
    "title": "Match the asm game bodies the native port reaches on character select, the HUD and the fight (P166 set)",
    "description": "User decision 2026-11-28 (asked by P166): these wait for the match, no host bodies. The native slice stops in character select because esel is asm. Set (recomp P68 coverage, flips 702-2600, best-draft tucmp lines in brackets): esel_init_sub, esel_crsini_set, esel_work_mov13_01 [2], esel_work_mov0e, esel_stg [33], esel_sel_col, esel_ewait, copy_col_setbuffer [33], dm03_id05_init [18], oder_sel_sub; sign_control, sign_type00, sign_type01 [18], sign_type06 [no compile], push_q [41], pit01_mv03 [29]; camera_set_on_stage_grid, camera_set_on_gauge_grid [no compile], camera_set_on_player_grid, camera_set_on_cockpit_grid; plCalcAddress [43], plDrawPixel, net_patch_overlay_tbl [48]. Character select first (esel_*, it gates everything after). The 3D (P167) and fight-logic functions in that list are not part of this ticket.",
    "done_when": "Every function above is matched C in src/ (or filed as its own park with the reason), and the native slice with p68_fight.pad leaves character select.",
    "origin": "User decision on the P166 question, 2026-11-28",
    "note": "2026-11-28 (opus-5.5): matched 7 of the set: camera_set_on_cockpit_grid (queue MATCH a2e8b71e had never integrated: Vp6 clash with cockpit2_grid; cockpit2 rewritten in cockpit's l2,l3,l0,l1 form), camera_set_on_gauge_grid, esel_stg (fallthrough switch, return at every exit; table anon_531 to C), sign_type01, sign_type06, esel_ewait (pl assigned through an s32 temp, a permuter find), 190 -> 184 game INCLUDE_ASM; boottest-native passes, dump unchanged. p68 pad rerun (try/scratch/d38/fight): still in character select at 2600, holes esel_init_sub, esel_work_mov13_01, esel_work_mov0e; esel_init_sub is the blocker (sanka_ini never runs). Parked, tucmp lines and draft (try/scratch/d38/): esel_init_sub 12 (iz_1.c; bne delay slot recomputes sw->unk_1F-2, next_stage_set arg goes in the jal slot not the beq slot; no matched function in the repo shows the target pattern), esel_work_mov13_01 2 (reversed addu, ~80 variants + permuter), esel_work_mov0e 2 (m0e_15.c, reversed addu), esel_crsini_set 20 (cs7_1.c, Sys+0x164 index fold and a (s8) copy order), esel_sel_col 72 (sg2_b.c; switch value needs a second andi 0xFFFF), copy_col_setbuffer 5 (cd_44.c, one nop before jr ra), dm03_id05_init 16 (dmC3.c), push_q 35 (pur3.c), pit01_mv03 26 (pm6.c, p+0x1D7 address hoisted), plCalcAddress 28 (pe_a.c, register order), net_patch_overlay_tbl 20 (nqa_dp1x.c, n vs (s8)id registers), camera_set_on_stage_grid 17 (sg_0.c; needs the Vp6 block above stage_grid) and camera_set_on_player_grid 35 (pl_f.c): both keep `lhu 0x38; and 0xFFFF` that ours folds, plus the second flTan constant registers. Not started: oder_sel_sub (0x5C8), sign_control (0x604), sign_type00 (0x3E0), plDrawPixel (0x208). Permuter scores standalone compiles and runs far off tucmp in these TUs (esel_init_sub 680 vs 12), so it only helped once. Seen: camera_set_on_net_grid (not in this set) has a rejected queue MATCH, likely the same Vp6 clash. esel_init_sub, second pass 2026-11-28: the target computes unk_1F-2 before the ==5 branch (its delay slot holds it, the sltiu block starts after it); a goto form with `u = sw->unk_1F - 2;` ahead of `if (sw->unk_1F == 5)` reproduces that layout (try/scratch/d38/jf_0.c, 18 lines) but colours u a2 and Sys a3 (target v1/a2): 720 declaration orders, 36 type/compare forms, a separate mode local, ranges and switches tried, none moves u to v1. Forms that colour it right (u inside the else, iz_1.c 12 lines) leave a dead copy of the subtraction after the store. The other 4 lines are the next_stage_set call: target fills the beq delay slot with `a0 = wk` and leaves the jal slot empty, ours the reverse; 11 call-site shapes and 4 prototypes tried. Big-function pass 2026-11-28: matched sign_type00 (sign_type00_end made a K&R definition: the target passes pl to it in a1; switch exits as returns) and pit01_mv03 (p->unk_1D7[0] member instead of a cast, (k-6)*2 temp, (m << 1)), 184 -> 182. Parked: plDrawPixel 14 (dv_12.c; one colour component scheduled later; needs `s32 plDrawPixel();` instead of the TU's `extern void plDrawPixel(s32, void *)`), oder_sel_sub 239 (os6.c; struct overlay at wk+0x490 caches &step in s0 where the target re-derives wk+0x490), sign_control 363 (sc_6.c; the 0x2C8D20 `addi` is MWCC's switch bias, not handwritten; jump table anon_486; our build uses v0 as a scratch register where the target never does, cause not found; needs the TU's `extern u8 sign_control[]` turned into a prototype). Finding for the other parks: casts like ((u8 *)p)[0x1D7] or overlay structs make MWCC hoist or split addresses; PLW gap arrays (unk_17C[5], unk_1D4[1], unk_1D7[], unk_252[0], unk_534[7]) give real member accesses. Parks revisited 2026-11-28 with real members: matched camera_set_on_stage_grid (cam_w typed as dm15.c's camera struct with a u16 angle at 0x38, `& 0xFFFF` on both reads, fov through an f32 temp; the second flTan needs `(b = tbl[..][1])` with b never read, flagged in hand-matches like esel_ewait's temp), 182 -> 181. camera_set_on_player_grid now 13 (pg_d.c; tan-result and 2*pi registers in the sin block). oder_sel_sub stays 239 (byte pointer and member forms both worse). push_q stays 35. Outside the set: camera_set_on_demo_grid 6 (dk_c.c, pi*fov operand registers) and camera_set_on_ad_demo_grid is the same function with 120000 for 12000; both are title-path holes. esel_init_sub, third pass 2026-11-28: still 12 (iz_1.c). User decided the write-only temps in esel_ewait and camera_set_on_stage_grid stay. Range check: forms with (m = sw->unk_1F) == 5 in the condition and an s32 m drop the extra andi (y1 in try/scratch/d38b/, 16 lines) but leave a dead copy of addiu v1,a0,-2 at the else target; u8/u16 m keep andi 255/65535, so the andi is the extension to the local's type. Equality chains (==2||==3||==4), >=2&&<=4, switch forms and 64 compare/load-base combinations are no better. Call slot: insensitive to control flow (continue, nested if, do-while), prototype (none, K&R, varargs, other return types), arg expression and a same-TU stub definition. In the whole ELF the target shape (branch slot holds the arg move, jal slot nop) occurs at 28 sites against 1711 the other way. Probes in esel's TU (try/scratch/d38b/q_*.c): `if (ck(wk) == 0) { mv(wk); wk->x = 1; }` fills the jal slot, but the same with `if (wk->unk_004 != 1) ...` after the call (its first instruction writes a0) fills the branch slot, as pshl05's type03_mov does. So MWCC keeps the arg move out of the jal slot when the next instruction after the call writes the arg register; nothing after next_stage_set in the target does, which points at a source statement after the call that compiles to nothing (the target has an extra nop there). Next: try statements after next_stage_set(wk) that define a0 and get removed later. 2026-11-30 (opus-5.5): matched copy_col_setbuffer (two early returns instead of one && test drop a pad nop before jr ra), dm03_id05_init (step read into a local before the 0x38 store lets the lb move above the sw), esel_work_mov13_01 (`arg0->unk_088 = arg0->vel_x + SelectWork.unk_16[idx]`: the s32 member gives the target's addu operand order, the s16 view of 0x90 reversed it), 181 -> 178 game INCLUDE_ASM; boottest-native passes. esel_crsini_set 20 -> 2 (try/scratch/d38b/cz/n0.c): `dr = dc = (pl == 0) ? 1 : -1` with s8 dr/dc gives the movn and the a2-then-a1 copy, `*((s32 *)Sys + 0x59 + id / 32) & (1 << (id % 32))` folds 0x164 into the lw; left is addu idx,Sys operand order, the same 2 lines as esel_work_mov0e (index casts, sys local types, named index, declaration orders and a same-TU-twice batch compile change nothing). esel_init_sub stays 12: 60 loop/condition shapes, goto loops, ternary and cast forms, a next_stage_set definition compiled first in the same mwccps2 run (try/scratch/d38b/mwcc_batch.py) all leave the jal-slot fill; probes show MWCC fills the branch slot from the fall-through when the branch target is an exit block (`else return;`) and the jal slot when it is a join. Parked again: plCalcAddress 28 (target never fills its delay slots and chains b to a shared jr ra, as if built at a lower optimisation; result-variable, switch and M2C_FIELD forms no better), push_q 35 (target counts the loop down over a pointer; pointer loops 39), camera_set_on_player_grid 13, camera_set_on_demo_grid 6 (all 120 declaration orders 6), esel_sel_col 72 (u16/s32 parameter and switch casts no better). Later 2026-11-30: matched esel_crsini_set (`w = ((s32 *)((id / 32 << 2) + (s32)Sys))[0x59]; if (w & (1 << (id % 32)))`, cursor_sub2's form; chained `dr = dc = (pl == 0) ? 1 : -1`; esel.c gains a prototype ahead of esel_sanka_ini's implicit call), net_patch_overlay_tbl (`(s8)id` in a local declared between p and n, set inside an `n > 0` guard around a do-while), push_q (count-down loop `for (i = 2, pp = (PLW **)((s32)arg0 + 0xA0); i != 0; i--, pp++)`, range as `<= 2U`), 178 -> 175 game INCLUDE_ASM; boottest-native passes, node dump unchanged. esel_work_mov0e stays 2: the same cursor_sub2 form gives either the right addu order or the right t0/t1 colouring, never both (index/cast/order sweeps, 24 declaration orders). sign_control: only 40 changed lines; the 0x8E/0x8F update matches with `*(u8 *)&wk->unk_08F > *(u8 *)&wk->unk_08E` and a u8 store (try/scratch/d38b/sg/e.c); the rest is v0 used as scratch (the target never touches v0 in 388 instructions), unchanged by an s32/K&R return type, an unknown callee instead of push_q, -1 spellings and 120 declaration orders. camera_set_on_demo_grid stays 6 (120 statement orders of the projection arguments); camera_set_on_player_grid 13 (720 declaration orders); plCalcAddress 28 has our block layout already, the diff is a branch-likely fill and pitch/ptr colours (16 expression orders, field types no better). esel_init_sub: a probe shows MWCC always leaves the original of a fill-from-target copy in place, so the target's lone `addiu v1,a0,-2` in the bne slot was scheduled from the branch's own block; 120 declaration orders of iz_1.c stay 12. Last pass 2026-11-30: esel_sel_col's 72 lines all come from the switch value: the target re-zero-extends sw into v1 at the switch head (`andi v1,a1,0xFFFF`) so the case-arg delay slots can write a1, ours switches on a1 and needs branch-likely; an s32 parameter, a u16 local `s = sw & 0x8770` and `switch ((u16)s)` (try/scratch/d38b/sc/m12.c) produces that andi in the delay slot and at the head but keeps s in a2 instead of a1 (24 declaration orders, in-place parameter forms no better). plDrawPixel stays 14 (component locals in all 24 orders, extraction casts, raw M2C_FIELD offsets no better). esel_work_mov0e stays 2 (u32 w, operand swaps, a separate mask local). Pass 2026-11-30 (later, opus-5.5; drafts in try/scratch/d38c/): no new matches, 175 game INCLUDE_ASM. esel_sel_col 72 -> 2 (try/scratch/d38c/best_sel_col.c): `sw = (u16)(sw & 0x8770)` on the s32 parameter and `switch ((u16)sw)` put the value in a1 with the re-extension at the switch head; wk->unk_548 read as `SelectWork.unk_06[pl = wk->unk_548]` into an s32 local `pl` (kept live in a3 into case 0x8000, `USER_PL_ID == pl`); `extern s32 ColPlayer[2]` (the target reads it gp-relative; size 8 in symbol_addrs); an s32 local `sy` set in the case-0x8000 condition `(sy = (s32)Sys), ((SYS *)sy)->unk_03B[0xFD]` with `((s32 *)((a << 2) + sy))[0x5B]`; declarations `a, mask, b, sy, pl`. Left: `addu idx,CS_net_vsconf` operand order, the same class as esel_work_mov0e. Finding for that class: MWCC canonicalises pointer + int as pointer-first (struct members, i[p], p + i and u8 * forms all give it); an int-domain sum keeps the index first but moves the load after the index and swaps the colours; an s32 local holding the pointer keeps index-first only when it was assigned in an earlier block (sy above); a pre-scaled index local (`n4 = n * 4`, nfLoad/data_set_1line form) and `*(s32 *)&Sys` views do not help mov0e. Matched C with the target shape (load, then shift, then `addu idx,ptr`): only nfLoad (`extern s32 np`, an int global) and data_set_1line. esel_init_sub stays 12: compiling esel.c after all 443 link-order predecessors in one mwccps2 run (mwcc_batch.py, MWCC_PRE) changes nothing, so no cross-TU leak; switch forms 44-54; goto, do-while/break and fall-through range layouts 16-24; storing `m - 2` in the ==5 arm leaves copies; duplicated loop increments 27-29. A scan of the ELF finds only dm03_id02_move (a fall-through move into a beq slot) with a subtraction in a compare-constant register slot and no original copy; every other site keeps the original. sign_control: compiled first in its TU or after dummy functions, the v0 use is unchanged (not a heap leak); the clamps take `slti at` only with `M2C_FIELD(Sys, s8 *, OFF + x->unk_548) += 1; if (... > 99)` (probe), but v0 stays the first scratch register; the top half alone (to `r = ...`) already uses v0 at `wk->unk_022 = 1` and the opp->unk_006/unk_022 tests. plDrawPixel stays 14 (72 OR-term orders and groupings; a local for the c>>16 component is forward-substituted). camera_set_on_player_grid stays 13 (9 forms of the second flTan sum). 2026-11-30 (fable-5.2): esel_init_sub MATCHED (b4bbfcc8), 174 -> 173 game INCLUDE_ASM; the native slice with p68_fight.pad now leaves character select. Earlier this day (opus-5.5): esel_sel_col matched (3a4ad453; the CS_net_vsconf arm written with the switch value re-extended into v1); esel_work_mov0e stays 2 (reversed addu). esel_init_sub cause: both parked differences were one mechanism. MWCC's delay-slot filler normally copies a branch target's first instruction into the slot and keeps the original (the dead second subtract), and lets the jal take the a0 move. With an explicit `return;` closing the innermost tail arm (after `stage_type = Rnd() % 7U;`) it moves instructions out of successor blocks instead: the subtract leaves the else block and the a0 move goes into the beq slot ahead of jal next_stage_set. The subtract also needs the mode in a 32-bit local (`(m = sw->unk_1F) == 5`, then `d = m - 2; if (d < 3)`): a second read of the u8 field gets an andi. The two nops (after the bnel slot and after the jal slot) look like 8-byte alignment of the following block (the bnel one disappears whenever the code before the loop shifts by an odd instruction count, pad/o3/o5 probes; cause UNVERIFIED) and follow from the instruction count, not from source shape. Same trigger seen from a ternary or switch next to the subtract (diagnostic only, try/scratch/d38e/f9.c 4 lines, f4.c, g5.c); a return placed before the tail or at the very end of the function does not trigger it (r1, r3, r4). p68 pad rerun (try/scratch/d38e/fight, parity.py trace against try/scratch/p68/cov_run_a/trace.csv): Sys mode equal to flip 1768, both PLW hashes and fight nodes equal to 1554; native leaves character select at frame 1376-1378 (02 01 02 01) and then stays in order select (native 01020102, recomp 02020102 from 1769, no fight nodes). Holes now reached past the title: esel_work_mov0e (794) and oder_sel_sub (1554, src/body.c, 0x5C8, not started); oder_sel_sub is the next blocker. 2026-11-30 (opus-5.5): oder_sel_sub MATCHED (035b474b), 173 -> 172 game INCLUDE_ASM; ninja OK, coverage OK, boottest-native passes. From os6.c (239) in five steps (drafts try/scratch/d38f/): (1) order state read through `((OderWork *)&wk->unk_490)->field` casts (OderWork typedef in body.c: step, wait, sel[4], ord[4], n, max, s16 time), which keeps wk+0x490 a separate base for indexed accesses as the target does (the PlOder overlay cached &step in s0, a local pointer stayed live in a saved register); (2) every exit written as `break;`, no `return;` (with returns MWCC moves delay-slot fills from successors; the target copies them from branch targets: the opposite of esel_init_sub); (3) parameter typed `PLW *wk` (prototype and the two oder_select calls changed; a `PLW *wk = (PLW *)arg0` local takes s0 instead of s5); (4) the finish copy of the ord loop written with i and j swapped (`for (j = 0, i = 0; i < max; i++) ... ord[n + j] = sel[i]; j++`), the case-1 copy unchanged, for the t0/t1/t2 colours; (5) `r = oder_shot_ck(wk)`: the callee takes the work pointer and the target passes it in a0 untouched since entry, which keeps a0 live and shifts case 1's temporaries to a1-a3. p68 pad rerun (try/scratch/d38f/fight): order select now completes (both players' order step 3 at frame 1556: Sys+0x46 == 3, so case 0 takes the finish path; Sys+4 reaches 3 at about 1724); Sys mode equal to the recomp to 1768, PLW hashes to 1554, Sys hash differs from 1726; native reaches Sys mode 02020102 at frame 2213 (recomp flip 1769, 444 later; cause not traced, no recomp RAM dumps for these flips) and stops at 2217 on a write below 0x1000 (address 0x2) after the fight holes oshi_check, sign_control, camera_set_on_player_grid, cptrans_shd; dm03_id06_move is a hole at 1941. Delay traced (same day): body.c's select mode state 3 waits for Sys+0xE to reach 0x2DA unless Game_demo_cut() != 0; Game_demo_cut was matched as `void Game_demo_cut(void) { demo_cut_sub(0x8770); }`, so on the native slice it returned 0 and the skip press at 1725 never fired. Start_demo_cut, Game_demo_cut and Clear_demo_cut now return the demo_cut_sub result (a4d6f588, byte-identical). Rerun (try/scratch/d38f/fight2): Sys mode and fight nodes equal the recomp on every flip to 1771 (PLW hashes still differ from 1555, not traced); the fight starts on time and native stops at 1772 on a write to address 0x2 after the fight holes oshi_check, sign_control, camera_set_on_player_grid, cptrans_shd. The same void-wrapper class covers the fight's command checks (cmd_*_check etc.): D39 (filed as P174, moved). esel_work_mov0e, pass 2026-11-30 (opus-5.5; try/scratch/d38g/, about 1,000 in-TU variants): still 2 (m0e_15.c). The target adds `addu idx,Sys` with idx in t0, Sys in t1, unk_004 in t2. Pointer-typed forms (casts, [b + 0x59], (u8 *) sums, SYS * locals, labels) always put Sys first. Integer-domain sums keep source operand order but give the first operand t1 (index-first means index t1, Sys t0); a `w` temp for the load fixes the `and` operand order. A Sys copy in a separate statement is propagated (dead extra definitions, labels and declaration orders do not stop it). The one new shape: Sys assigned inside the expression, `((s32 *)((b << 2) + (w = (s32)Sys)))[0x59]` (esel_sel_col's CS_net_vsconf form), gives the target's schedule and index-first addu with the index in t0, but Sys lands in t2 and unk_004 in t1, and the `and` operands swap: 14 lines, unchanged by holder type, operand order, index form, unk_004 test/increment forms or 480 declaration orders. A block-scope `extern s32 Sys;` is rejected (redeclared), and `*(s32 *)&Sys` takes the address (extra addiu). An objdump scan of matched objects for this shape (try/scratch/d38g/shape2.py) finds only esel_sel_col and pl_sel_sub_pl, both using the inline-assignment or loop-carried-local form. Parked."
   },
   {
    "id": "D37",
    "order": 195,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/native-port.md section 5",
     "CONTEXT.md Open decisions"
    ],
    "title": "Reclassify the game code inside library-classed TUs as game code and match it",
    "description": "User decision 2026-11-27 (asked by P130): game code in TUs that candidates.LIB classes as library is reclassified and matched. Known: flcreatetexturefrommemory (main, CS_System_Init, Palette_Init, Texture_Init, begin_render, end_render), svm (SurvivalDemoMain, dc13_*; the SVM_* functions are CRI and stay library), here (HereDemoMain), sceusbkbsetreadmode (sd*N; the sceUsbKb* functions stay library), ad_3591B0..ad_3675B0 (attract demos). Audit tmsndportstop (Adx_init, adxf_open_ck) and any other mixed TU. Classification is per TU today, so mixed TUs need a TU split or a per-function rule in tools/candidates.py and tools/match_progress.py (Matching tools row). The game counts change with the definition: state old and new totals in the commit. Split before matching (tooling first, then targets in S/M tickets).",
    "done_when": "Every known game function in those TUs counts as game code, real library functions stay library, and the newly counted asm functions are matched or filed as matching tickets.",
    "origin": "User decision on the P130 question, 2026-11-27"
   },
   {
    "id": "D40",
    "order": 197,
    "phase": "T1",
    "size": "L",
    "status": "In progress",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (D40 run 1 notes)",
     "try/scratch/swarm_d40/targets.tsv",
     "try/scratch/swarm_d40/prior_rest.txt",
     "try/scratch/swarm_d40/pending_notes.txt"
    ],
    "title": "Swarm the remaining game functions to 100%",
    "description": "User request 2026-11-30. Plan over the 172 game functions left at the start (TU-context re-score, tools/diff_causes.py): near misses 1-20 (46), mid band 21-60 (54), structural >60 (43), no compiling draft (29). Order: near misses, then repairs, then mid band TU groups, then large rewrites one TU group per worker, then permuter/hand work for the residue; the hascall neighbour parks stay in D35. Method per docs/matching-swarm.md D40 notes: rolling TU-grouped batches of 6-8, each from the best earlier TU-context draft (match_swarm.py prior over try/scratch/swarm_*), multi-variant bare tucmp scoring. Model mix is the user's call (Fable about 1.1M cache reads a match, Opus about 2.9M, but Fable costs more of the plan window).",
    "done_when": "Every game function is matched and integrated (byte-identical ninja) or parked in a ticket with its blocker; game INCLUDE_ASM before/after in the note.",
    "origin": "User request 2026-11-30",
    "note": "2026-11-30 run d40-1 (fable-5.2): 52 integrated, 172 -> 120 game INCLUDE_ASM. Open, with drafts: (1) tucmp MATCH but ninja fails in the integrate gate, land by hand (likely data anon or a hascall neighbour): ce/ce_work_mov03_01 (try/scratch/swarm_d40_4/w7/ce_ce_work_mov03_01/a1.c), ce/omake_sub_mess02 (swarm_d40_9/w12/.../a3.c; changes omake_sub_mess04's codegen, re-score mess04 after), op_1A4C40/yes_no_disp_yu2 (swarm_d40_4/w7/.../a1.c). (2) Held for a user decision on source form: dm20_170F70/dm20_01_work_move_06 matches only with `if (wk->unk_002 != 0) { return; } break;` (swarm_d40_10/w13/.../a1.c); auto/auto_load0a only with `case -1: if (r) break; break;` (swarm_d40_5/w8/auto_auto_load0a/alt_redundant_branch.c), the idiom already in auto_load04; gr/vm_left_check landed with a redundant `case 0:` label beside `default:`. (3) vms/icon_title_set: draft swarm_d40_1/w1/vms_icon_title_set/a2.c differs only in which symbol splat names (rep_ttl-8 = mc_icon_size+0x18); needs a ninja check and a gate exception. (4) Chain: replay/Replay_play_main and Replay_play_pause match once Replay_play_sub is static C (swarm_d40_8/w11; sub at 2 lines, addu order, with the replay_key_timer u16 prep). (5) Earlier drafts that score tucmp 0 and never integrated: mc/data_load_sub, mc/data_save_sub2, sel_1BE5D0/sel_item10_08, tk_306FE0/tk_herecome_mv, tk_306FE0/tk_message_mv (paths in prior_rest.txt). (6) Near misses from this run (lines): hr_work_mov03 4, omake_sub_mess04 4, ask_jis2sjis 4, op_sound_006 4, type01_mov_002A6ED0 4, ExpandFont 6, bat_100_init 6, bat_900_init 6, type05_mv00 7, tk_eff_mv_03 8, serifu_window 8, Ave_TcpSend 10, dm09_02_0000 10, gp_fko_sub 11 (K&R prep), AR_texture_work_start 12, type02_target_set 12, auto_load0a 15, pl16_sp75 15, sel_exit 16, dm20_01_mes_move 16, CS_PauseDraw07/08 18 (preps), fmsAllocMemory 20, tk_eff_set 20, tk_lever_ck4 20, sel_color_set 22, recover_hp_calc 24, tk_string_mv_02 24, staff_model_sub3 24, kh_append_init 31, recover_hp_calc_s 39; best drafts under try/scratch/swarm_d40_*/w*/. A batch of 8 was briefed but not run (try/scratch/swarm_d40_12: oshi_check, ef_guard_move0, Move_SaveDataEdit, SearchResult, nwSetMenu_BalloonMessage, plmemCompact, em_supercom_ck, alloc_record); about 60 targets have had no D40 pass. 2026-11-30 batch 14 (one Fable worker on swarm_d40_12): ef_guard_move0, em_supercom_ck, alloc_record integrated (120 -> 117). search/SearchResult: tucmp MATCH (swarm_d40_12/w15/search_SearchResult/a1.c) but the isolated stage compile scores 12, land by hand. Left from the batch: oshi_check 6, Move_SaveDataEdit 8 (needs lui at/%lo(tmp_friend_data+0x620) byte stores; the s32[] extern blocks a typed view), nwSetMenu_BalloonMessage 8, plmemCompact 10. User chose to keep the Fable + Opus mix."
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
   "D32",
   "D33",
   "D34",
   "D39"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
