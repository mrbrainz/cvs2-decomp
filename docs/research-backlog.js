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
    "id": "D41",
    "order": 198,
    "phase": "T1",
    "size": "M",
    "status": "In progress",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (D40 permuter pass notes, D40 runs 2-5 notes)",
     "try/scratch/swarm_d40/recipes.txt",
     "NOTES.md (D30/D31 MWCC tracer, float-literal hascall)"
    ],
    "title": "Match the last four game functions (MWCC tracer, declaration check)",
    "description": "2026-12-01, split from D40 (which took 172 -> 5). The five game functions still INCLUDE_ASM, each a register pick or instruction-scheduling residue that survived the swarm grids, from-scratch rewrites and 25-65 minutes of decomp-permuter in TU context. Score with `python3 tools/tucmp.py TU FN DRAFT -v` (lines below are in TU context). (1) dm/oshi_check 6: the sign-extended `xa + a->pos_x` result is in a3 in the target, the draft reuses the temp a2; draft try/scratch/swarm_d40_49/dm_oshi_check/best.c; permuter base with the K&R definition removed in try/scratch/d40_perm/run_oshi2/. (2) body/recover_hp_calc 8: draft try/scratch/swarm_d40_48/body_recover_hp_calc/best.c; `s32 t` with the s16 cast inside the arm (try/scratch/d40_perm/rhc_b.c, 12 lines) has the target's shape with t in v1 where the target has v0. (3) tk_312150/nwSetMenu_BalloonMessage 8: a constant 3 shared by three sites sits in t0, the draft uses a0; draft try/scratch/swarm_d40_48/tk_312150_nwSetMenu_BalloonMessage/best.c, which also fails draft_gate on mess_in_ok_tbl__52 (the function-static table must be spelled as the TU symbol). (4) fog/fog_enable_set 10: instruction scheduling only (store of sp1C and the a0 load move); draft try/scratch/swarm_d40_48/fog_fog_enable_set/best.c with prep `s32 unk8; s32 unkC;=>s32 unk8; f32 unkC;`; the permuter's only improvements used dummy labels and empty if blocks (rejected). (5) pl_266FC0/hit_back_sub 24: draft try/scratch/swarm_d40_49/pl_266FC0_hit_back_sub/best.c; 19 lines with `(u8)(em->unk_15A != 0)` and `!(wk->hb_step & 3)` (try/scratch/d40_perm/hbs_011.c); the target gives a3 to the s8 copy of arg1 and a1/a2 to the table bases. Ruled out for all five: declaration-order and type grids, from-scratch rewrites, inlined helpers, state from earlier TUs and earlier functions, explicit fptosi-style helper calls, permuter randomization from the best draft. Not tried: the D31 MWCC local-heap tracer (try/scratch/d30/pmw/mwccps2_trace.exe) to see what decides the register pick; whether callers or callees are declared differently in the original (static, parameter types); longer permuter runs from several different bases (method in docs/matching-swarm.md). Rules: no volatile, no dead code, no empty blocks, no behaviour-neutral branches without the user's approval; MATCH counts only with tucmp MATCH, draft_gate PASS and a byte-identical ninja.",
    "done_when": "Each of the five is matched byte-identical and integrated, or its note records what the tracer and declaration check showed and why it is left; game INCLUDE_ASM before/after in the note.",
    "note": "2026-12-01 (fable-5.2, after a Gemini Carbon session that ended without a handoff): fog/fog_enable_set matched and integrated (704c8544; 5 -> 4 game INCLUDE_ASM, ninja byte-identical). The draft is Gemini's try/scratch/d41/_fog_real_col.c: the two render-state words in a local union of f32[2] and two s32, written as two separate 1e7f stores in the else arm, plus a third local in the frame (an s32 for the 0xF value; Gemini's variants with a different extra local (an f32 for the exponent, the 16.0f or the 1e7f) also match; without the extra local, or without the `f32 two` local, it stays at 6 lines). Gemini also built a register-allocation trace build of MWCC: try/scratch/d41/make_regtrace.py writes mwccps2_regtrace.exe, which dumps the GPR pcode, interference graph, select order and assigned colours per function; read it with inspect_regtrace.py (sample: oshi_trace.txt). Its variants for oshi_check (best 6) and recover_hp_calc (best 12) did not improve; nothing recorded for nwSetMenu_BalloonMessage or hit_back_sub beyond trace dumps (rt_balloon.bin, rt_hbs.bin). Left: oshi_check 6, recover_hp_calc 8, nwSetMenu_BalloonMessage 8, hit_back_sub 24; item (4) of the description is done.",
    "origin": "User request 2026-12-01: new tickets for the remaining scope, old ones closed"
   },
   {
    "id": "D42",
    "order": 199,
    "phase": "T1",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md (D40 notes)",
     "docs/hand-matches.json"
    ],
    "title": "Review the source forms accepted to reach the last matches",
    "description": "2026-12-01, split from D40. Matches landed with spellings a programmer would be unlikely to write; each is behaviour-correct and passes draft_gate, and the user asked to review them. Forms: redundant `case 0:` beside `default:` in gr/vm_left_check and dm/gp_fko_sub; behaviour-neutral branches approved by the user in dm20_170F70/dm20_01_work_move_06 (`if (wk->unk_002 != 0) { return; } break;`) and auto/auto_load0a and auto_load04 (`case -1: if (r) break; break;`); assignments inside expressions whose variable is not read again in mc/auto_mes_disp (`strlen(tbl[i = N])`) and set_136DB0/plmemCompact (`(base = (s32)p->ent)`); a variable of another role reused as a temporary in is_356080/ask_jis2sjis (`code = hi >> 1; h = code;`), tk_305B30/tk_lever_ck4 (`old = arg2; temp_s0 = old & 0xFF;`) and cs_13B5A0/plDrawPixel (`flags = (col >> 16) & 0xFF`); a local constant shared by two sites in cs_13B5A0/plDrawPixel (`k8 = 8` for `col >> k8` and `k8 - f->x24`). For each: look for a more natural spelling that still gives a byte-identical build (tools/tucmp.py, then ninja), otherwise put the form to the user to keep or revert to INCLUDE_ASM. Added 2026-12-01: fog/fog_enable_set (a local union of f32[2] and two s32 for the render-state words, and an `s32 col` local that exists to put a third variable in the frame).",
    "done_when": "Every listed form is either respelled with the build still byte-identical, or kept or reverted on the user's recorded decision; game INCLUDE_ASM before/after in the note.",
    "origin": "User, 2026-12-01 (forms to review listed in D40's note)"
   },
   {
    "id": "D43",
    "order": 200,
    "phase": "T1",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Library GCC trials (not built)",
    "read": [
     "tools/libmatch/libgcc/sprint/",
     "CONTEXT.md (Open decisions: libraries stay asm)"
    ],
    "title": "Try ee-gcc on the two sprint newlib functions",
    "description": "2026-12-01, split from D40. TU sprint (`__sprint_0011C640`, `__sbprintf_0011C688`) is GCC-compiled newlib (sd/ld saves, daddu) and was classed library by the user on 2026-12-01; the from-asm drafts are kept in tools/libmatch/libgcc/sprint/ and were never compiled with ee-gcc. Compile both with the ee-gcc 2.9 -O2 -G0 setup used for the other library trials and compare with the target asm. This is a trial only: libraries stay asm in the build and no GCC rule is planned (Open decisions).",
    "done_when": "Both drafts compiled with ee-gcc and compared with the target; the result (match or the remaining diff) recorded in tools/libmatch and in the note.",
    "origin": "Loose end from the sprint reclassification, 2026-12-01"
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
   "D13",
   "D14",
   "D15",
   "D16",
   "D17",
   "D18",
   "D19",
   "D20",
   "D21",
   "D22",
   "D23",
   "D24",
   "D25",
   "D26",
   "D27",
   "D28",
   "D29",
   "D30",
   "D31",
   "D32",
   "D33",
   "D34",
   "D35",
   "D36",
   "D38",
   "D39",
   "D40"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
