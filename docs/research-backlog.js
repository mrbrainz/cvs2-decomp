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
    "id": "D28",
    "order": 188,
    "phase": "T1",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "try/scratch/swarm_d26_6/raw_results.txt (type0C_int, CS_PauseCheck)",
     "config/symbol_addrs.txt (pls26_ty0C_tbl__308)",
     "docs/matching-swarm.md (D26 run 6 notes)"
    ],
    "title": "Fix two global typings that block pls26/type0C_int and cs_2DACE0/CS_PauseCheck",
    "description": "Found in D26 run 6 (2026-11-24). pls26/type0C_int (seeded diff 12) reads s16 pairs at pls26_ty0C_tbl__308+0xC/+0xE, but that symbol (size 0x10) is the function table type0C_move calls, so the pair data at 0x3937CC looks folded into it by the split; check the data layout and xrefs and give the pair table its own symbol (UNVERIFIED until checked). cs_2DACE0/CS_PauseCheck (diff 5) needs lui at; lh %lo(CS_Pause_Work+8)(at), which wants a struct/union-typed CS_Pause_Work; the TU declares it s8[] four times and other functions use it as s8 *.",
    "done_when": "Both globals have evidence-backed declarations (symbol split or typed extern) with the build byte-identical, and both targets are matched or have a recorded best draft and reason in the note.",
    "origin": "2026-11-24 D26 run 6 (swarm d26-6)"
   },
   {
    "id": "D29",
    "order": 189,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (Orchestrator steps, Runs d26-7b..d26-7f, D26 lessons)",
     "try/scratch/swarm_d26_7f/lessons.txt",
     ".claude/agents/swarm-matcher.md"
    ],
    "title": "Opus closer swarm over the seeded diff 51-150 band (282 game targets)",
    "description": "2026-11-24, after D26: matching.db holds 282 live game targets (library TUs per candidates.LIB excluded) at seeded best_diff 51-150 in 110 TUs: 203 workable (26 available, 177 submitted by earlier swarms; 94 at 51-75, 46 at 76-100, 37 at 101-125, 26 at 126-150) and 79 blocked. D26 run 7 waves 2-5 (6 Opus swarm-matcher closers per wave, 33-36 TU-grouped targets) matched 50-75% of diff 24-50 targets at 11-13 points of a Pro 5-hour window per wave; larger functions need a rewrite from the asm with typed structs before tuning (lessons). Run the swarm procedure nearest diff first, TU-grouped, 6 targets per Opus worker, with match_swarm.py prior over try/scratch/swarm_d2* for hints and the D26 lessons file; give blocked targets one pass to check whether their blocker (asm callee, late declaration, stale m2c draft) is gone, as D26 wave 5 found for three. Pool: sqlite3 try/matching/matching.db \"select target,status,best_diff from targets where status in ('available','submitted','blocked') and best_diff between 51 and 150 order by best_diff\" (drop library TUs with candidates.LIB). Local array initializers need their anon moved to config/c_data.txt by hand (strip_c_data, then configure.py, then ninja; see R239 for odd-address cuts); reads through a neighbouring field need a real PLW field (gen_struct) instead.",
    "done_when": "Every workable pool target has had one Opus closer pass (integrated, or its RESULT line and best draft recorded in try/scratch/swarm_<id>/raw_results.txt); blocked targets checked once; Runs rows and lessons in docs/matching-swarm.md; game INCLUDE_ASM before/after in the note.",
    "note": "",
    "origin": "2026-11-24 D26 closeout (Opus 5.5 session)"
   },
   {
    "id": "D31",
    "order": 191,
    "phase": "T1",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "D30"
    ],
    "row": "Matching / automatch",
    "read": [
     "NOTES.md (MWCC float-literal hascall garbage reorders call arguments)",
     "try/scratch/d30/vsearch.py, cc.sh, objfn.sh",
     "try/scratch/d29_leftovers/both.sh, nbr.py",
     "try/scratch/swarm_d29_{3,5}/raw_results.txt (LEFTOVER lines)"
    ],
    "title": "Land the four D30 targets despite MWCC's float-literal hascall garbage (needs a stronger model)",
    "description": "Targets: cs_151DB0/cs_menu_007 (neighbour dc00_mes_disp, its nfDisp(..., 208.0f, 9.7f) call), tk_32E530/tk_dialog_mv04_0032E5A0 (neighbour tk_disp_user03; also needs its TU line extern s32 tk_dialog_mv04_0032E5A0[] turned into a prototype), ce/omake_window (neighbour omake_sub_mess00; prep: static void omake_sub_mess(s8, f32) and a void omake_window(void) prototype before its caller, both compile byte-identical), tk_329BE0/tk_eff_mv_00329FF0 (its own first nfDisp call, diff 4). Each draft is MATCH (or diff 4) on its own; best drafts in try/scratch/swarm_d29_{3,5}/ and try/scratch/d29_leftovers/. Findings (D30, NOTES.md): float-literal ENodes are built by FUN_00467e40 (0x467F90) from the uncleared local-heap allocator FUN_00432aa0 and never get byte +5 (hascall) written, because the hascall pass FUN_004b4990 returns early for EFLOATCONST when DAT_00572c09 == 0 (FUN_004b4270). FunctionCalls.c FUN_004a1ad0 (0x4A1BA3) evaluates hascall arguments first in list order, then the rest, so a stale non-zero byte on a float literal moves its lui/mtc1 ahead (order = flagged args then unflagged, both in argument order; the original order holds only when the flagged set is empty, all, or a prefix). The local heap (0x545712) is rewound, not cleared, by FUN_00432b90 after each top-level declaration, so the stale bytes come from the previous function's compile; Capcom's build had the same bug, so there is no source rule, only an equivalent spelling of the preceding function (or of the neighbour before its literals) whose compile leaves suitable bytes. Already tried for tk_dialog_mv04: 120 local declaration orders, 30 local renames, 150 equivalent micro-rewrites (x++/+=1, |=, != 0, literal spellings), 16 placements of the declarations between the two functions, same-type casts in the neighbour: none worked; MWCC_SEED=0 behaves the same. Ideas: work out which allocation of the previous function covers the neighbour literals' heap offsets (e.g. instrument a scratch compiler copy to log FUN_00432aa0 returns and the byte at +5, or trace under the x86 Docker/wine setup) and pick a rewrite that changes that allocation; structural rewrites (temporaries, statement splitting, if/switch forms) checked with vsearch.py-style target+neighbour scoring (about 2 s per variant). Never use a patched compiler for the build, and no dead code or unused declarations to steer the heap.",
    "done_when": "Each of the four targets integrated with ninja byte-identical and its neighbour unchanged, or parked with the reason recorded.",
    "note": "",
    "origin": "2026-11-24 D30 split (user asked for a separate ticket for a stronger model)"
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
   "D23",
   "D26",
   "D27",
   "D30"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
