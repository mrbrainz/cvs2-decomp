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
    "note": "2026-12-01 permuter pass (fable-5.2): 10 -> 5 game INCLUDE_ASM. decomp-permuter with the whole TU as base (docs/matching-swarm.md, D40 permuter pass notes; helpers and run folders in try/scratch/d40_perm/) matched ask_jis2sjis, ExpandFont, tk_lever_ck4, plDrawPixel, st05_05_pull_sub2. Forms to review from this pass: is_356080/ask_jis2sjis (`code = hi >> 1; h = code;`, the u16 parameter copy reused as a temporary), cs_13B5A0/plDrawPixel (`flags` reused for the red byte; `k8 = 8` shared by the green `col >> k8` and `k8 - f->x24`; plDrawPixel now returns s32), tk_305B30/tk_lever_ck4 (`old = arg2; temp_s0 = old & 0xFF;`). Still open, no acceptable permuter candidate after 25-65 min each (lines in TU context): oshi_check 6 (xa + pos_x result wants a3, draft reuses the temp a2), recover_hp_calc 8 (s32 t with the s16 cast inside the arm gives the right shape at 12 lines, t in v1 where the target has v0), nwSetMenu_BalloonMessage 8 (shared constant 3 in t0, draft a0; also the mess_in_ok_tbl__52 gate issue), fog_enable_set 10 (instruction scheduling only; permuter candidates used dummy labels and empty if blocks, rejected), hit_back_sub 24 (best 19 with `(u8)(em->unk_15A != 0)` and `!(wk->hb_step & 3)`, try/scratch/d40_perm/hbs_011.c). Not tried yet: the D31 MWCC tracer on these five. matching.db: stale claims recovered, reconciled, sprint targets excluded; `make -C port boottest-native` passes. 2026-12-01 last: sprint classed library (user), drafts kept in tools/libmatch/libgcc/sprint/; item (2) below is closed; 10 game INCLUDE_ASM of 11,262, all in item (3). 2026-12-01 later: the two held drafts (dm20_01_work_move_06, auto_load0a) landed with user approval, 12 game INCLUDE_ASM; item (1) below is closed. 2026-12-01 (fable-5.2), state after the D40 closeout: 172 -> 14 game INCLUDE_ASM (tk_eff_mv_03 and dm_mes_put landed after this note was written; from-scratch rewrites of the ten open ones, try/scratch/swarm_d40_48 and _49, reproduced the same residues; nwSetMenu_BalloonMessage best draft also fails draft_gate on mess_in_ok_tbl__52). Method and recipes: try/scratch/swarm_d40/recipes.txt and docs/matching-swarm.md (D40 notes); helpers try/scratch/swarm_d40/{mk.py,gate.py,handtry.py,landpair.py,handcommit.sh}; neighbour compare try/scratch/d34_parks/nbcmp.py. Left: (1) Held for a user decision on source form (behaviour-neutral branch): dm20_170F70/dm20_01_work_move_06 (`if (wk->unk_002 != 0) {{ return; }} break;`, try/scratch/swarm_d40_10/w13/) and auto/auto_load0a (`case -1: if (r) break; break;`, try/scratch/swarm_d40_5/w8/auto_auto_load0a/alt_redundant_branch.c; same idiom as auto_load04). Landed with forms to review: redundant `case 0:` beside `default:` in gr/vm_left_check and dm/gp_fko_sub; assignments inside expressions whose variable is not read again in mc/auto_mes_disp (`strlen(tbl[i = N])`) and set_136DB0/plmemCompact (`(base = (s32)p->ent)`). (2) sprint/__sprint_0011C640 and __sbprintf_0011C688 are GCC-compiled newlib (sd/ld saves, daddu), not MWCC: reclassify as library in tools/candidates.py LIB (user decision). (3) Open after 5+ passes, best drafts under try/scratch/swarm_d40_42/w42/<TU>_<FN>/best.c unless noted (lines): ask_jis2sjis 4, ExpandFont 6, oshi_check 6, recover_hp_calc 8, nwSetMenu_BalloonMessage 8, tk_eff_mv_03 8 (swarm_d40_40/w40; float order depends on the functions above it in tk_32FD80.c, worker w47 in try/scratch/swarm_d40_47), fog_enable_set 10 (swarm_d40_41/w41, prep s32 unkC -> f32), plDrawPixel 14 (swarm_d40_35/w35, prep s32 return), tk_lever_ck4 20, hit_back_sub 24, dm_mes_put 32, st05_05_pull_sub2 88. Common residue of the integer ones: the target keeps a redefined variable in its own register where the draft reuses the dying temp register. Ruled out: inline helpers (w35), predecessor-TU state (swarm_d40_45), predecessor-function state for all but tk_eff_mv_03 (swarm_d40_46), explicit fptosi-style helper calls (none in these drafts)."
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
   "D38",
   "D39"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
