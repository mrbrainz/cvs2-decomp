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
    "id": "D14",
    "order": 13,
    "phase": "T1",
    "size": "L",
    "status": "In progress",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "src/cs_151DB0.c",
     "docs/port-backlog.js P66",
     "asm/data/cs_151DB0.data.s cs_menu_move_jp__432, menu_model_set00_tbl"
    ],
    "title": "Match the cs_151DB0 functions P66 needs to show the main menu and take one selection",
    "description": "Split from D13 (2026-11-23). P66 sets Sys mode 3 (MainMenu) natively; matched cs_main_menu00-02 then call or hand off to asm. Reached on the first menu (queue best diff 2026-11-23): setup called from matched cs_main_menu01: mode_enable_sub 128 insns/199, menu_model_set00 212/342, mode_cover_set 208/257; every frame in state 3: cs_main_menu03 212/29 (claimed swarm-r230e-w5, submitted) and dc00_mes_disp (not in D13, 261); menu tasks via cs_menu_move -> cs_menu_move_jp__432[work+0x23]: menu_model_set00 and mode_cover_set assign states 0, 1 and 2..4, so cs_menu_000 44/40, cs_menu_001 180/154, cs_menu_004 76/73 (002/003 already C). Taking a selection in modes 0-2 also reaches menu_model_set01 168/200 and its task states 5/6 (cs_menu_005 213, cs_menu_006 29); a mode that goes straight to state 6 (cs_main_menu03 default case) avoids those, so pick the selection P66 scripts first and match only its path. Confirm each callee's reach on the native slice before matching (unmatched bodies have no fallback).",
    "done_when": "Every cs_151DB0 function on P66's title -> first menu -> one selection path is matched (byte-identical ninja, game INCLUDE_ASM down), or the remaining blockers are listed with diffs on this ticket.",
    "note": "2026-11-23 (Claude): matched cs_main_menu03, cs_menu_000, cs_menu_001, mode_enable_sub, mode_cover_set, menu_model_set00, menu_model_set01, cs_main_menu31, cs_menu_005, cs_menu_006 (978 -> 968). The mode 0-2 selection path (state 4 = cs_main_menu31, tasks 5/6) is fully matched. Blockers left on P66's first-menu path: dc00_mes_disp tucmp 8 (f13/f14 float-constant load order in case 4/6 calls 2-3) and cs_menu_004 tucmp 34 (mode%3 / mode/3 float scheduling); hand variants and 10-minute permuter runs found nothing (drafts in try/scratch/d14/)."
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
    "id": "D17",
    "order": 151,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R203"
    ],
    "row": "Matching / automatch",
    "read": [
     "try/reports/tu_repair/results.json",
     "tools/match_tu_repair.py"
    ],
    "title": "Hand-fix the 29 game drafts no rule or TU-context redraft makes compile (18 in tu-compile band)",
    "description": "2026-11-21 after R203: status manual in try/reports/tu_repair/results.json. 8 get no m2c candidate even with TU context (cs_2DACE0/CS_PauseDraw03_sub, dm20_1701B0/dm20_cam_move, dm20_170F70/dm20_01_cam_move, dm21/dm21_cam_move, ef_2C2D60/ef_pguard_sp_set, search/search_move_70, st09/st09_03_move, tk_329BE0/net_time_str): find what in that TU's context m2c rejects (m2c on try/reports/tu_repair/redraft/w*/ctx.h). The other 21 have candidates but every one fails: TU callers whose argument types disagree with narrow/float parameters (memory_card00_sub, netInit_Cursor), function-pointer arguments (SysTransSet), TU variables the draft uses under another name or type (cam_w, msg_no, ReplayWork, SelectWork), s64/float conversions (cptrans_player, cptrans_sub, nwDispStr_Html).",
    "done_when": "Each target compiles in TU context (src callers changed only through a normal integration commit), stored via match_db; diff_causes compile count in the note; MATCHes integrated via match_queue_integrate.",
    "note": "2026-11-23: renumbered from R204 (older notes, HISTORY and STATUS use R204). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
   },
   {
    "id": "D18",
    "order": 157,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R209"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_tu_repair.py",
     "try/reports/diff_causes/report.md"
    ],
    "title": "Hand-draft the last 17 game targets with no draft (mechanical rules exhausted)",
    "description": "2026-11-21 after R209: AR_set_effect_model, oder_sel_sub, CS_PauseDraw00/07/08, Set_rank_name, dm20_01_work_move_00_01, dm22_cam_move, draw_work_model_sub, esel_stg, esel_work_mov0f_00, esel_work_mov17, disp_input, sel_item01, plmemCompact, entry_move_00340410, TrainingControll. m2c drafts most of them but no candidate compiles in TU context: double dereference of non-pointer PLW fields (esel_work_mov17, entry_move_00340410), (s64) shift temps (oder_sel_sub, Set_rank_name), CS_PauseDraw sprintf varargs and SysTransSet(fn) function-pointer arguments, dm22_cam_move splice errors in other TU functions, draw_work_model_sub a TU-local V4 type used as a statement. esel_stg and TrainingControll get no m2c candidate.",
    "done_when": "Each target has a draft that compiles in TU context (hand fix, or a new rule with a test), stored via match_db; no-draft count in the note; MATCHes integrated via match_queue_integrate.",
    "note": "2026-11-23: renumbered from R210 (older notes, HISTORY and STATUS use R210). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
   },
   {
    "id": "D19",
    "order": 174,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md",
     "try/scratch/swarm_r226_1/results.txt",
     "try/scratch/swarm_r226_6/results.txt"
    ],
    "title": "Register-shift cluster: target temps one or two registers higher (a2/a3/t0 where MWCC gives a0/a1/a2)",
    "description": "About 25 near misses from R220 and R226 end on the same difference: every argument/temp register in the target is one or two slots higher than in our build, with otherwise identical code. Examples: pls26/type0A_int, pls27/type04_int_0028A150, pls07/pls07_mov, bat/bat_200_init and bat_300_init (diff 16), bat_500/c00/d00_init, pshl13/pshl13_01_int (diff 6), pshl25/pshl25_07_int, pshl17/pshl17_00_int, pshl1c/pshl1c_01_int, pet1e/mv05_00, pet1e/mv02_01, move_2788C0/move_0001, plus the R220 pshl26/pshl0e/pshl0d set. Source rewrites, declaration order and extra unused parameters did not move it. One counter-example: op_1A4C40/op_model_002 matched only after adding a real trailing s32 parameter passed on to Push_work(arg0, arg1), and dm02/dm02_move_004 after passing the switch temp as a second argument to a K&R callee. Investigate whether the cluster is live incoming arguments (a0/a1 kept live because the function really takes more parameters or its callee does), check the callers' a1/a2 setup in asm for two of these targets, and try the trailing-parameter shape.",
    "done_when": "Cause recorded with addresses for at least two targets; any MATCH integrated with byte-identical ninja; if unsolved, the targets get a parked reason pointing here.",
    "note": "2026-11-23: renumbered from R227 (older notes, HISTORY and STATUS use R227). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
   },
   {
    "id": "D20",
    "order": 175,
    "phase": "T1",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "try/scratch/swarm_r226_5/results.txt",
     "try/scratch/swarm_r226_10/results.txt",
     "try/scratch/swarm_r226_5/probe/probe.py"
    ],
    "title": "Integration-blocked tucmp MATCHes from R226: tk_32FD80 cursor drafts and cs_13B5A0/plGetColor",
    "description": "tk_32FD80/tk_cursor_mv_00 and tk_cursor_mv_01 are tucmp MATCH but ninja rejects them: splicing either changes the float-immediate load order (lui/mtc1 f12 after f13/f14) in tk_string_mv_01, the R225 effect (probe: try/scratch/swarm_r226_5/probe/probe.py; drafts try/scratch/swarm_r226_5/w2/tk_32FD80_tk_cursor_mv_00/a2.c and _01/a1.c). tk_string_mv_00 (diff 4) shows the same f13-before-f12 order, so matching it may share the cause. cs_13B5A0/plGetColor (draft try/scratch/swarm_r226_10/w4/cs_13B5A0_plGetColor/a1.c) needs the caller cast `(void *)arg1` that does not compile with the current prototype until the draft lands; integrate both in one commit.",
    "done_when": "Each target integrated with byte-identical ninja, or parked with the cause recorded.",
    "note": "2026-11-23: renumbered from R228 (older notes, HISTORY and STATUS use R228). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
   },
   {
    "id": "D21",
    "order": 181,
    "phase": "T1",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R230"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md",
     "try/scratch/swarm_r230_5/results.txt"
    ],
    "title": "Near misses left by R230 at tucmp 1-16",
    "description": "R230 left these after two visits each (best drafts and preps in try/scratch/swarm_r230_N/results.txt): serifu/SerifuDraw 1 (one extra nop before the epilogue lq after the loop), pl_266FC0/pl_type_set 4 (target keeps an lh/sh self-copy of unk_148 in switch 4 case 1 else; only a volatile self-assignment matched, rejected as a fake match), efct_28CEF0/type03_int_0028D990 4 (lw a2 vs a0), pls2c/type01_int_0028E790 4, set04/set04_type04 4 (with the motion_float_liner s32 prep), st05/st05_0E_move 14, esel/esel_color_set 14, ratio/ratio_sub_sel 16 (SelectWork prep landed), cs_151DB0/cs_main_menu03 17 (needs a mode_enable_sub() prep), fog/fog_enable_set 16, auto/auto_load03 16, plus the R226 leftovers still at diff 2 (pet1e/basho_ck, st05/st05_0B_move, dm23/dm23_move, load_140750/load_tex_dm20, key/dakuten_ck). Try a closer (Opus swarm-matcher) or the permuter from those drafts; skip any whose only fix is dead code or volatile.",
    "done_when": "Each listed target is integrated byte-identical or has a recorded cause in its results line.",
    "note": "2026-11-23: renumbered from R234 (older notes, HISTORY and STATUS use R234). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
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
    "note": "2026-11-23: renumbered from R235 (older notes, HISTORY and STATUS use R235). 2026-11-23: moved from the matching roadmap to the research backlog (user: R backlog is matching tooling only; matching targets live here), ID and order kept."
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
    "description": "The P66 path (first menu and one selection) moved to D14 on 2026-11-23. Left here: whatever D14 does not reach, from cs_main_menu31 264 insns/206, menu_model_set01 168/200, cs_menu_005 213, cs_menu_006 29, cs_menu_007 67 (queue best diff 2026-11-23). Good swarm or closer targets once D14 has typed the TU's shared tables and work fields.",
    "done_when": "No cs_151DB0 game function is INCLUDE_ASM (byte-identical ninja), or the remaining blockers are listed with diffs."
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
   "D12"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
