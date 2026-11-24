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
    "id": "D16",
    "order": 146,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [],
    "row": "Shared headers",
    "read": [
     "try/reports/diff_causes/report.md",
     "include/fields/PLW.txt",
     "tools/plw_type.py",
     "tools/gen_struct.py"
    ],
    "title": "Per-TU type pass on type-width hotspots (esel 33, exbs 14, sel_1BE5D0 12, bat/dm/pl_2960A0 11)",
    "description": "2026-11-20 diff-cause report: type-width (load/store width or extension changes: s8/u8/s16/u16 fields, casts) is the primary cause for 212 targets and a tag on 481; memory-access tags 447. It is the main cause in the 21-60 band (111 of 265 classified) and on 60 of the 187 model-eligible targets. Typing a TU's struct fields once lifts every function in that TU without model tokens.",
    "done_when": "For each hotspot TU in order, field types with evidence (address + xref) land in headers/PLW.txt, drafts are re-scored with diff_causes.py, and the TU's type-width count and best diffs drop (numbers in the note); byte-identical ninja after each TU.",
    "note": "2026-11-23: renumbered from R199 (older notes, HISTORY and STATUS use R199). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
   },
   {
    "id": "D22",
    "order": 182,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [
     "R230"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md",
     ".claude/agents/swarm-matcher.md"
    ],
    "title": "Next swarm run: the >150 band",
    "description": "After R230 (978 game INCLUDE_ASM) the model band 21-150 holds only dm/jd_ok_ck (too large for the 12000-char bundle cap) and the skip-listed clusters (D19 register shift, vms/bat, R220, D20). matching.py bands lists about 268 targets above diff 150 that are not sent to models by default. Run the R230 procedure on them nearest diff first, with fewer targets per worker (3-4, larger functions), and raise the bundle cap for large targets. R230 orchestrator rules apply: lessons at the top of each brief, relay only to running workers, hold prep until all workers finish, drop duplicate typedefs a sibling landed.",
    "done_when": "Each run integrated with byte-identical ninja and a Runs row in docs/matching-swarm.md; note with totals, tokens per match and stop reason.",
    "note": "2026-11-23: renumbered from R235 (older notes, HISTORY and STATUS use R235). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept. 2026-11-23 (opus-5.5): runs d22-1..3: 12 integrated (949 -> 937 game INCLUDE_ASM; 2563f90b, 42a009c4, 1f7c51ae; prep 523141c3), 60 claims, 22.9M worker cache reads / 1.12M writes / 0.37M out (1.9M reads per match), 5-hour 0 -> 16%; stop: batches done, yield 7/24 -> 3/24 -> 2/12. Runs rows and notes in docs/matching-swarm.md. Left in the band: about 150 targets above diff 186 (matching.py bands), plus near misses dm_mes_name_set 6, esel_ewait 10, pshl28_00_int 12, ef_2C5250 type00/type01_move 19/22 (need a `void f(void *arg0)` prototype prep and the caller passing arg0), dm09_01_0003 19. Ticket stays Ready for the next run."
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
    "id": "D24",
    "order": 185,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "try/reports/diff_causes/report.md",
     "try/scratch/d17/cmp90.log",
     "tools/match_tu_repair.py"
    ],
    "title": "Repair the 81 stored best drafts diff_causes now classes compile in TU context",
    "description": "2026-11-23 (D17): a fresh diff_causes run classes 82 game targets compile (the cached count was 18, stale). 81 of their stored best drafts fail in TU context with the splice before and after 689e0f15 alike (try/scratch/d17/cmp90.log), so TU source and header changes since the drafts were scored broke them (examples: bt/button_conf_input_check `button_config_buff.h[..]` not a struct, bt/bt_model_003 union cast, ce/ce_pcng_01 pointer/array required). Run tools/match_tu_repair.py run on them first, then hand-fix what stays manual the D17 way.",
    "done_when": "Each of the 81 has a TU-compiling stored draft (match_db) or a recorded cause; diff_causes compile count in the note; MATCHes integrated via match_queue_integrate.",
    "note": "2026-11-23 (opus-5.5): match_tu_repair run on the 81: 56 compile again and are stored (lowest 6), 25 stay manual (try/reports/tu_repair/results.json: bt/button_conf_input_check, bt/button_config_move, cs_13B5A0/plCalcAddress, dm/gp_at_sub, draw_13D3E0 cptrans_shd/draw_work_efct_model_exec/draw_work_model_exec, exbs/ending_set_sub3, gr gr_decision_sub/gr_load_func/gr_save_func, his/history_op_set00, net_1A1A30/CS_GameConfigSet, op_1A4C40/op_menu_set00, op_1A97D0/op_sound_004_sub, pit01/pit01_mv03, pl_19DC50/pl_continue, pl_266FC0/player_move, pl_2BD270/CpSnd_pl_vo_Req, replay/sw_data_conv_sub, tk_306FE0 tk_dialog_mv00/tk_manager_mv, vms/vms_file_exist_ck; CS_PauseDraw04 and sel_item00 are D17s sub cases). Hand matches from the newly compiling ones: em_184520/em_eye_ck (`((u8)temp_a1 & 1)`, match_queue_integrate 3dd6bcf1) and exbs/ending_set_sub2 (compare against an f32 zero local; stage rejects it isolated, integrated by splice 758b816e); 953 -> 951 game INCLUDE_ASM. hr/hr_work_mov03 redrafted with PLW fields 18 -> 4 (constant 1 in v0, target v1). jp_nage_range_ck stays 6 (all 120 s16 declaration orders tried); ex_model_001 14 and pls29/type03_pos_set 16 are the D19/D23 register shift. 2026-11-23 second pass: pet1e/mv0c_01 c2be98c7 (`sp40[1] += (s16)(6.0f * x)` casts instead of `+= fptosi(...)` with fptosi declared s32: the call form sign-extends the result first; useful for other fptosi drafts) and em_184520/em_yoke_ck 5a68dec3 (plain early returns, PLW arg kept live across the static eye_routine_ck call, unprototyped splice); 951 -> 949 game INCLUDE_ASM. pl_oricom_ok_ck 23 -> 8 stored (one OR condition; the target's range tests use sltiu $at, ours $v0; switch forms 27-38). dm23_mes_move 22, exbs_set_move13 24, icon_title_set 31 (stack frame 144 vs 64) not tried further. 2026-11-23 fptosi-cast sweep (try/scratch/d24/fcast.py, log fcast.log): every live stored draft with fptosi() calls and diff <= 60 (84) rescored with the calls rewritten as (s16)(...) and (s32)(...) casts: no MATCH, 21 improved and stored, e.g. pls2d/pls2d_fr6_mov 10 -> 2 (left: beqz where the target has beql before ef_char_move; if/goto/local forms tried), ef_2C58E0/ef_blocking_move 24 -> 8, pshl29/type03_mov_002B8010 and pshl23/pshl23_int 10 -> 6, pls29/type03_pos_set 16 -> 12, pshl05/type00_int_0029D370 26 -> 14. With the casts the 6-8 line ones reduce to the D19/D23 register shift only (a2/a3 where ours a0/a1), so they are a cleaner test set for that cause."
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
    "id": "D26",
    "order": 187,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (Orchestrator steps, D25 run notes)",
     "try/scratch/swarm_d25_9/lessons.txt"
    ],
    "title": "Opus closer sweep over the 150 hidden diff 1-20 near misses",
    "description": "2026-11-24: matching.py bands shows only 16 targets at diff <= 20, but matching.db holds 150 game targets at stored diff 1-20: 84 available but parked by R182 supervisor visits, 62 submitted by earlier Sonnet swarms, 4 blocked. Opus closers matched 20 of the last 29 D25 near misses. Run the swarm procedure on them nearest diff first, TU-grouped, 5-6 targets per Opus worker, scoring earlier drafts with match_swarm.py prior; the D19/D23 register-shift ones (a2/a3 where ours a0/a1) included. Pool list: sqlite3 try/matching/matching.db \"select target,status,best_diff from targets where status in ('submitted','blocked','available') and best_diff between 1 and 20 order by best_diff\".",
    "done_when": "Every pool target has had one Opus closer pass (integrated or its RESULT line and best draft recorded in the note); Runs rows in docs/matching-swarm.md.",
    "note": "2026-11-24 runs 1-2 (d26-1, d26-2; 6 Opus closers each): diff 1-9, 65 targets, 19 integrated (902 -> 883; 42a23bd4, e300468f, df28b18e by hand with a c_data anon). Left in the pool: diff 10-20 (about 80) plus the 46 run 1-2 near misses (results in try/scratch/swarm_d26_1 and _2/raw_results.txt; about half are the D19 shift). 2026-11-24 runs 3-5 (d26-3..5): diff 10-24, 99 claims, 51 integrated (883 -> 832; 5 TU prep commits, copy_gr_sub by hand). Rejected as fakes: ex/ex_model_001 (invented Push_work arg1) and auto/auto_load0a (dead if (r) break;); src already has both idioms in op_model_002 and auto_load04/12. Blocked on callees still asm: replay Replay_play_main/pause (Replay_play_sub), pl_1B4C80/cursor_sub (point_lever_ck, point_hosei, point2id). sprint/__sprint_0011C640 is GCC newlib code: should be classed library. Left: about 66 untried at diff 14-30 (matching.db) and the run 1-5 near misses (raw_results.txt in try/scratch/swarm_d26_1..5; about half are the D19 shift). 2026-11-24 (D27): the 44 run 1-5 register-shift near misses (+17 from D19 = 61 unique) are traced to mwccps2.exe VA 0x5355C8 helper_use_regs[0] leaking $a0|$a1 across multi-file builds and parked on D27.",
    "origin": "2026-11-24 matching.db near-miss survey (D25 run 9 session)"
   },
   {
    "id": "D27",
    "order": 188,
    "phase": "T1",
    "size": "M",
    "status": "Blocked",
    "depends": [
     "D19",
     "D23"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/archive/research-backlog-done.js (D19, D23)",
     "NOTES.md (MWCC 0x5355C8 helper_use_regs leak)",
     "try/scratch/d19_h12/repro_0x5355c8.py",
     "try/scratch/d19_h12/targets_d27.txt"
    ],
    "title": "D19/D26 register-shift cluster (61 targets): mwccps2.exe 0x5355C8 helper_use_regs leak across multi-file builds",
    "description": "Follow-up to archived D19 and D23 covering all 61 register-shift game targets (17 from D19 + 44 new from D26 runs 1-5; full list in try/scratch/d19_h12/targets_d27.txt). Both source hypotheses tested in try/scratch/d19_h12/ are ruled out: (1) Same-TU callee knowledge (IPA): 43/59 surveyed targets have zero same-TU callees (pshl0d/pshl0d_01_int 0x2A03B0 calls pshl_tbl_set 0x299240 in pl_2960A0 and shell_char_set 0x1A3230 in net_1A1A30; pshl25/pshl25_03_01 0x2B0430 calls shell_char_move 0x1A2D70 in net_1A1A30; pls08/type01_int 0x277170 calls ef_char_set 0x1A32E0 in net_1A1A30 and later C type01_mov 0x277250; pshl26/pshl26_02_mov0 0x2B2DE0 calls aaSin 0x341B30 in pls0f); 3 targets already have their same-TU callee in C earlier (continue/cont_set_0002_sub 0x151810 -> cont_player_id_return 0x150F80, pls17/pls17_int4 0x27E730 -> pls17_int 0x27DF70, pshl26/pshl26_04_mov0 0x2B3690 -> pshl26_04_pos 0x2B3430) and still shift; and splicing honest C bodies for same-TU asm callees in tucmp copies (bat_200_move 0x17E5B0 for bat_300_init 0x17E820/bat_200_init 0x17E390, bat_500_move 0x17EDD0 for bat_500_init 0x17EC60, net_time_str 0x32A4D0 for tk_329BE0/net_time_move 0x32A670, mv05_01 0x1AFD20 + hoisted static prio_sub 0x1B1640 for pet1e/mv05_00 0x1AFC10) leaves every register shift unchanged (16, 16, 28, 10, 12/14). (2) Header inline helpers: inline functions taking (PLW *, value) or (PLW *, PLW *) on move_284F70/move_7001 (0x285B60), move_2001 (0x2854E0), move_3001 (0x2856D0), bat/bat_200_init (0x17E390), and bat_300_init (0x17E820) expand in front-end IR before $a0/$a1 ABI binding and leave register choices unchanged (18, 28, 31, 16, 16). Actual root cause (verified in tools/compilers/mwcps2-2.4-001213/mwccps2.exe): PS2 MIPS CodeGen stores synthesized runtime-helper argument register masks in static helper_use_regs[7] at VA 0x5355C8 ([0] GPR at 0x5355C8, [1] FPR at 0x5355CC). setup_helper_arg (VA 0x4A2500) ORs GPR bits at 0x4A259D and FPR bits at 0x4A25F7; emit_runtime_helper_jal (VA 0x4A24D0) passes 0x5355C8 to emit_jal (VA 0x4A1700), which marks every set bit as OPERAND_USE (0x4A1939), and 0x4A24EB..0x4A24F6 has an empty 0..6 loop that never clears 0x5355C8. In a multi-file CodeWarrior compile (mwccps2.exe -O3,p -c a.c b.c ...), once an earlier TU emits a 2-GPR-arg soft-float helper (set_136DB0 0x136DB0 dpadd, plmatinit 0x1399E0 dpmul, draw_13D3E0 0x13D3E0 _dpflt), 0x5355C8 sticks at 0x30 ($a0|$a1) for all subsequent TUs, making $a0/$a1 live backward from synthesized fptosi/fptoui/litodp/_dpfle calls up to the preceding jal or function entry (explaining pre-call shifts in move_7001/bat_200_init, post-call shifts before a later fptosi in pshl26_02_mov0 0x2B2E88, and normal $a0/$a1 allocation after the final fptosi in type05_int 0x288AC4 and pls07_mov 0x276C74). Same-TU siblings pls26 type08_int/type0D_int match because they have no float-to-int cast, and a CFG scan of all 159 matched fptosi/fptoui functions in build/src/*.c.o found 0 counterexamples writing a non-arg $a0/$a1 temp on a jal-free path to fptosi/fptoui. Blocked on user decision for how the build pipeline (configure.py / mwccgap) should supply the multi-file 0x5355C8=0x30 state without fake dead code in src/*.c.",
    "done_when": "Build-pipeline option chosen by the user and implemented (byte-identical on all existing TUs), then the 61 parked targets rewritten with C float casts instead of explicit fptosi() calls and integrated with byte-identical ninja + coverage --check.",
    "note": "2026-11-24 (carbon): Verified on 11/11 targets in try/scratch/d19_h12/repro_0x5355c8.py with C casts + 0x5355C8=0x30: pls26/type05_int_00288A00 (4->MATCH), pshl25/pshl25_03_01 (4->MATCH), pshl26/pshl26_02_mov0 (4->MATCH), move_284F70/move_7001 (18->MATCH), tk_329BE0/net_time_move (10->MATCH), pshl0d/pshl0d_01_int (6->MATCH), bat/bat_200_init (16->MATCH), bat/bat_300_init (16->MATCH), bat/bat_500_move (4->MATCH), pshl0e_2A17F0/pshl0e_esj_int (6->MATCH), efct_28CEF0/type03_int_0028D990 (4->MATCH); also confirmed with multi-file `mwccps2.exe -O3,p -c f1.c f2.c` and 0 byte changes across all 131 existing functions in pls26, move_284F70, bat, and pls1a. All 61 targets parked in matching.db pointing here.",
    "origin": "2026-11-24 D19/D26 register-shift investigation"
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
   "D17",
   "D18",
   "D19",
   "D20",
   "D21",
   "D23"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
