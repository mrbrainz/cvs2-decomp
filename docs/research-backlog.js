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
   },
   {
    "id": "T5",
    "name": "Open-source readiness"
   }
  ],
  "activities": [
   {
    "id": "D10",
    "order": 10,
    "phase": "T4",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "D46"
    ],
    "row": "Match / Shared headers (coordinator)",
    "read": [
     "docs/matching/plw-cleanup.md",
     "CONTEXT.md Conventions (PLW.txt)",
     "port/tools/wasm_fix.py"
    ],
    "title": "PLW cleanup",
    "description": "M2C_FIELD -> named PLW members, 0x3C0-0x3FF per-character scratch unions. Only when matching pauses (touches src/). Port check (2026-12-02): src/ is also compiled by the native source port, whose port/tools/wasm_fix.py patches TU copies by exact text and stops with 'stale fix' when a patched string changes, and port/game/*_holes.c, frame_state.c, shims/host_motion.c, tools/title_slice.c and boot_slice.c use unk_ field names. Update those in the same commit (needs the Port / Game slice / build row as well), and run the native build, `make -C port paritytest` and port/tools/mode_sweep.sh. Start only when P177 (port backlog) is Done and the Port / Game slice / build row is free: the sweep and the in-flight port work edit the same patch tables.",
    "done_when": "Byte-identical build, M2C_FIELD count reduced, numbers in the commit. The native build compiles, `make -C port paritytest` and port/tools/mode_sweep.sh pass, and any wasm_fix.py or holes-file updates are in the same commit.",
    "note": "2026-11-23: pass 1 done (b3be6640): same-type M2C_FIELD -> wk->name on PLW * bases in 127 TUs, occurrences 11,754 -> 10,992, byte-identical, game INCLUDE_ASM 972 -> 972; dm06/ge/pls1e/pls22 kept (codegen changes), cs_151DB0 skipped (D14). Left (docs/matching/plw-cleanup.md): class B signedness 164, C float/int typing 256 (PLW.txt 0x54/0x58/0x64-0x6C), D widths 60, F unnamed offsets 388, 3,688 void*/s32 bases in plNN (697 functions, arg0 retype). 0x3C0-0x3FF unions conflict with the R99 keep-raw decision: ask before doing them. 2026-11-23 pass 2 (13d8b1bc, 673efe64): unk_054/unk_058/scale_x/y/z retyped f32 with s32 *_bits overlays (440 integer uses renamed), then f32 swaps in 18 TUs: M2C_FIELD 10,992 -> 10,826, byte-identical; ge now passes, dm06/pls1e/pls22 still raw. 2026-11-23 pass 3 (760e0ea1): s32 *_bits overlays on 10 f32 fields, overlay-aware swaps in 39 TUs: M2C_FIELD 10,826 -> 10,719 (total 11,754 -> 10,719), byte-identical. 2026-11-23 pass 4 (6dcde023): 17 new PLW fields at unnamed offsets, swaps in 27 TUs: M2C_FIELD 10,719 -> 10,541 (total -1,213), byte-identical. 41 more candidate fields blocked by src/ indexing generated filler arrays (1,826 constant-index refs in 174 files to remap; 25 variable-index refs pin 0x518/0x558). 2026-11-23: parked by the user (back to Backlog) after passes 1-4; total M2C_FIELD 11,754 -> 10,541. Value is readability and header types, not INCLUDE_ASM; resume only when matching pauses. Pass 2 renames were also applied to drafts: 110 try/am files and 55 open targets' best drafts in matching.db now use *_bits (draft_renamed events), so drafts written before 13d8b1bc keep their meaning. Drafts written against the old header must use *_bits for raw float-bit stores. 2026-12-02: game code is 100% matched, so the resume-when-matching-pauses condition is met; D10 is now part of open-source readiness and follows the D46 pilot (the raw-grep M2C_FIELD count in src/ was 12,883 that day, including non-PLW bases)."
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
   },
   {
    "id": "D49",
    "order": 205,
    "phase": "T5",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Docs / Operating manual",
    "read": [
     "CONTEXT.md",
     "docs/parallel-matching.md",
     "docs/backlog-workflow.md",
     "README.md"
    ],
    "title": "CONTRIBUTING guide for human contributors",
    "description": "CONTEXT.md is written for agents. Write a short CONTRIBUTING guide for people: supply your own disc, configure.py then ninja to check.py OK, how to pick and claim a ticket, the never-commit-disc-derived-bytes rule and the pre-commit hook, the readability rules from D46, and how to send a change. Put it where GitHub shows it (.github/CONTRIBUTING.md avoids a new root file) and link it from README.md and docs/README.md.",
    "done_when": "Guide committed and linked; following it alone in a fresh worktree with the user's disc reaches a byte-identical build.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D50",
    "order": 206,
    "phase": "T5",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Docs / Operating manual",
    "read": [
     "docs/matching/",
     "NOTES.md",
     "docs/matching-swarm.md"
    ],
    "title": "Write up MWCC matching findings for the wider decomp community",
    "description": "Collect what this project learned about MWCC 2.4.1 for the PS2 (declaration order colours registers, divbyzerocheck pragma placement inside the body, an explicit return changing delay-slot filling, seeded compiles, K&R definitions for argless callers, mutation probes) into one public doc, and offer the tool-specific parts to m2c, decomp-permuter and objdiff as issues. PS2Recomp problems found along the way can be reported upstream as issues; its source is still never edited here. Filing issues is posting publicly: the user approves each one.",
    "done_when": "docs/matching/mwcc-findings.md written and listed in docs/README.md; issues the user approved are filed and linked in the note.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D51",
    "order": 207,
    "phase": "T5",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "D56",
     "D57",
     "D58",
     "D75",
     "D76",
     "D77",
     "D78"
    ],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md"
    ],
    "title": "Versioned frame-data release for the fighting-game community",
    "description": "tools/framedata.py export --json covers 2,804 moves. Define a stable, documented schema (field meanings, units, which values are verified against PCSX2 and which are UNVERIFIED), version it, and describe how it was derived. The data is derived from the disc: ask the user whether it may be published and in what form before any release. 2026-12-02: waits for the command, name and startup-convention fields (D56-D58) so the first published schema includes them; D55, D59 and D60 can add fields in later versions. 2026-12-06 (user): also waits for D75-D78 (the D73 follow-ups that change timing and advantage values), so version 1 carries them.",
    "done_when": "Schema documented in docs/chardata.md, export carries a version, the user's publishing decision recorded; a release made only if they approved.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D52",
    "order": 208,
    "phase": "T5",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "D45"
    ],
    "row": "Matching tools",
    "read": [
     "tools/match_progress.py",
     "README.md (generated progress block)"
    ],
    "title": "List the project on decomp.dev with an objdiff progress report",
    "description": "Produce an objdiff-compatible progress report (game code and library split per config/library_tus.txt) so the project can appear on decomp.dev, and link it from README. Registering the project is outward-facing: the user does it or approves it.",
    "done_when": "Report generated by a tool with a test; the user's decision on listing recorded.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D53",
    "order": 209,
    "phase": "T5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D46"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching/readability.md (from D46)",
     "docs/research-backlog.js D42",
     "port/tools/wasm_fix.py"
    ],
    "title": "Selective NON_MATCHING readable variants for the hardest-to-read functions",
    "description": "Where the matching shape is unreadable (goto chains, hand-spelled compiler steps; 1,102 gotos in src/ on 2026-12-02) and D42-style respelling cannot fix it, consider an #ifdef NON_MATCHING readable version beside the matching one. Ask the user first whether the project adopts this convention, since two copies can drift. Keep it to a short list chosen from D46's findings. Port check (2026-12-02): src/ is also compiled by the native source port, whose port/tools/wasm_fix.py patches TU copies by exact text and stops with 'stale fix' when a patched string changes, and port/game/*_holes.c, frame_state.c, shims/host_motion.c, tools/title_slice.c and boot_slice.c use unk_ field names. Update those in the same commit (needs the Port / Game slice / build row as well), and run the native build, `make -C port paritytest` and port/tools/mode_sweep.sh. Start only when P177 (port backlog) is Done and the Port / Game slice / build row is free: the sweep and the in-flight port work edit the same patch tables.",
    "done_when": "The user's decision on the convention recorded; if adopted, the chosen functions have variants that compile and pass the native port's parity checks. The native build compiles, `make -C port paritytest` and port/tools/mode_sweep.sh pass, and any wasm_fix.py or holes-file updates are in the same commit.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D54",
    "order": 210,
    "phase": "T5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D49"
    ],
    "row": "Matching tools",
    "read": [
     ".github/workflows/port-ci.yml",
     "tools/check.py",
     "CONTEXT.md (Hard rules: never commit disc-derived bytes)"
    ],
    "title": "Matching gate on pull requests: byte-identical build checked for every change",
    "description": "P05 (done) runs the port tests in CI; nothing checks the matching build on a pull request, so outside readability changes rely on the contributor running ninja. Hosted CI cannot hold the disc. Put the options to the user: a self-hosted runner on the user's Mac that builds with the local disc, asm and compilers and reports only pass/fail (never uploads disc-derived files or logs that contain them), or a documented maintainer-verifies step. Implement the chosen one.",
    "done_when": "The user's choice recorded; a pull request touching src/ gets a byte-identical pass/fail result (or the documented manual step) and no disc-derived bytes leave the machine.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D65",
    "order": 220,
    "phase": "T3",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D64",
     "D55"
    ],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "tools/framedata_diff.py",
     "docs/chardata.md"
    ],
    "title": "Compare harness timings with the framedata.py export and explain every disagreement",
    "description": "Report harness vs export per field. Each disagreement gets an address or traced cause in docs/chardata.md (anything unconfirmed UNVERIFIED); spot-check a sample live with the pcsx2 MCP (at most 3 probe runs at once). Fix the export only where a disagreement proves a field wrong, check with tools/framedata_diff.py, regenerate try/framedata_snapshot.json only for intended changes and update the snapshot test.",
    "done_when": "Disagreement list in docs/chardata.md with each explained; export changes proven and the snapshot test updated; tests pass.",
    "origin": "User, 2026-12-02: split from D55 (frame-data tooling review after the game code reached 100% matched)."
   },
   {
    "id": "D66",
    "order": 221,
    "phase": "T3",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "D65"
    ],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md"
    ],
    "title": "Retire the Python handler sims once the harness agrees",
    "description": "Once D65 shows the harness and the sims agree, take timing for code-driven moves from the harness results (syoryu_total, guile_hop_total, sakura_total, dan_total, sagat_total, joe_total, terry_total, rugal_total, terry_crack_total, kyo_path, super_freeze_path) and remove the sims, or keep a sim only where the harness cannot run the move, with the reason recorded.",
    "done_when": "No hand-written sim is the source of an exported timing where the harness measured the move; framedata_diff unchanged except proven fixes; tests pass.",
    "origin": "User, 2026-12-02: split from D55 (frame-data tooling review after the game code reached 100% matched)."
   },
   {
    "id": "D72",
    "order": 226,
    "phase": "T3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D64"
    ],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Every exported move on the harness (D64))",
     "tools/framedata_measure.py",
     "port/tools/fd_harness.c"
    ],
    "title": "Frame-data runner coverage gaps: Kim, Shin Akuma / God Rugal select, moves never set, long moves",
    "description": "D64 left these moves unmeasured (try/framedata_measured.json, reasons per side): Kim (21) - his first move never returns both players to neutral, so the harness waits and skips the other 46; Shin Akuma (45) and God Rugal (46) - select_pad reaches Akuma (13) and Orochi Iori (31), the hidden versions need the extra select input; 90 moves never set with no measured sibling of the same input (guard cancels 6PK need P1 in blockstun, Bison [2]8P, Akuma hyakki follow-ups, Geese 632146K and others); 67 specials ran past the 200-frame record so have no total (long supers, throws); the 135 never-set moves that share an input with a measured move need the input variant (or follow-up press) that starts their animation. Fix in the runner/harness and re-run with --redo.",
    "done_when": "Kim, Shin Akuma and God Rugal are measured; each of the 90 no-sibling never-set moves and the 67 long specials is measured or has a specific recorded reason; the 135 sibling animations are measured or explained per input in docs/chardata.md.",
    "origin": "D64 close-out, 2026-12-04.",
    "note": "2026-12-06 (D73 split): after D73 72 hit / 33 block sides still ran past the 200-flip record (no total; docs/chardata.md Harness vs export triage (D73)). Also measure the 12 Cammy/Dan jump normals D73 added to the export (kind 3 nos 19-27, not on the harness yet). `framedata_measure.py --rescore` re-checks without boots after export changes."
   },
   {
    "id": "D75",
    "order": 228,
    "phase": "T3",
    "size": "L",
    "status": "Ready",
    "depends": [
     "D73"
    ],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Harness vs export triage (D73))",
     "tools/fd_timing.py (CODE_DRIVEN, _code_driven)",
     "tools/fd_export.py"
    ],
    "title": "Time moves that continue into other animations",
    "description": "The export times only a move's first animation; 159 hit / 160 block harness sides run on into others and differ (D73 class 'chained animations'): Ryu Shinkuu Tatsumaki 2/25 -> 2/28, Ken Shippu (2/38-40), Ken/Akuma Tatsumaki and Morrigan specials into landing 0/17, Ryu/Evil Ryu 6MK -> 3/32, Yuri f+MK, Joe close/far MK. Group them by the handler that sets the next animation (pl_char_set from the step handlers) and model each group like the CODE_DRIVEN sims, or take the timing from the harness where a static model is not practical (agree that with D66). Every changed move needs the handler address as evidence; check with framedata_diff and `framedata_measure.py --rescore`.",
    "done_when": "Each chained-animation difference is fixed in the export (rescore equal) or recorded in docs/chardata.md with the reason it stays; framedata_diff shows only the intended moves; tests pass.",
    "origin": "D73 split, user 2026-12-06."
   },
   {
    "id": "D76",
    "order": 229,
    "phase": "T3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D73"
    ],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Harness vs export triage (D73))",
     "src/dm.c dm_set_ashi and the pl_dm1x routines",
     "tools/fd_timing.py knockdown_exit, knockdown_numbers"
    ],
    "title": "Trip knockdown advantage (ATKBOX+0x0D 14, dm_set_ashi)",
    "description": "Sweeps set ATKBOX+0x0D = 14: dm_set_ashi copies it to the defender's dm_kind and the defender runs routine 1/1/1/x (pl_dm1x; harness anims 23, 20, 21, 22, 25 on Kyo), not the pl_dm40..45 knockdown that knockdown_exit models, so the export gives a hitstun advantage (Ryu crouch HK -15, measured +42 against Kyo). 56 hit sides differ. Write a trip exit model per defender like knockdown_exit (check it against the original code as session 51 did), apply it in knockdown_boxes for 0x0D 14, and include the safe-fall / tactical-recovery variants if the trip routine reads them.",
    "done_when": "All 56 trip sides equal the export against Kyo after --rescore; the model covers all 48 defenders with its code evidence in docs/chardata.md; tests pass.",
    "origin": "D73 split, user 2026-12-06."
   },
   {
    "id": "D77",
    "order": 230,
    "phase": "T3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D76"
    ],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Harness vs export triage (D73))",
     "src/dm.c dm_set_tobi, dm_set_down, dm_set_hbokki, dm_set_fdown, dm_set_guru, dm_set_sleep"
    ],
    "title": "Advantage after the other launch and knockdown reactions (ATKBOX+0x0D 12/13/16/21/26/30)",
    "description": "37 hit sides differ because the export has no model for these reactions and gives a hitstun advantage: 0x0D 12 dm_set_tobi, 13 dm_set_down (Honda f+HK, Vega f+HK, Kyo f+HP and other command normals), 16 dm_set_hbokki, 21 dm_set_fdown (Mai Ryuuenbu, Kagerou), 26 dm_set_guru, 30 dm_set_sleep (Yamazaki). Trace each reaction's defender routine and add exit models, reusing D76's approach. Multi-hit Shoryuken-type moves whose later hit knocks down (Akuma, Evil Ryu, Ken, Sagat, Rugal) may resolve here too; re-check them after.",
    "done_when": "Each reaction kind has a model with code evidence or a recorded reason it stays unmodelled; the 37 sides equal the export after --rescore or are explained in docs/chardata.md; tests pass.",
    "origin": "D73 split, user 2026-12-06."
   },
   {
    "id": "D78",
    "order": 231,
    "phase": "T3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D73"
    ],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Harness vs export triage (D73))",
     "tools/framedata_measure.py",
     "port/tools/fd_harness.py"
    ],
    "title": "Decide the remaining per-move harness vs export differences",
    "description": "After D73 these differences have no class that says which side is wrong: code-driven specials in their own animation (39 hit / 37 block: Balrog dash punches startup 15/23/27 vs 8, Honda f_zutuki active 16 vs 5, Cammy asn and fgc, Yun zetu, Zangief rally, Benimaru sp_koma, King sp_trap), super-freeze moves in their own animation (11/11: Sakura and Dan supers +20 to +30 total; check how the runner's freeze count meets super freeze), multi-hit moves where not every hit connected as the export assumes (10/4) and single-hit leftovers (5/3: Chang far MK, Yun and Rolento f+MK, Raiden close/far HK, Ryo Tenchi). Trace each against its handler, fix the export or the runner, or record it as an artefact. Spot-check with the pcsx2 MCP where the native harness is in doubt (at most 3 probe runs at once).",
    "done_when": "Each listed move is fixed (export or runner) or recorded with its cause in docs/chardata.md; anything unconfirmed is UNVERIFIED; tests pass.",
    "origin": "D73 split, user 2026-12-06."
   },
   {
    "id": "D74",
    "order": 219.5,
    "phase": "T3",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Every exported move on the harness (D64))",
     "src/pl05.c pl05_sit_p00, pl05_sit_k00 and the standing normal handler"
    ],
    "title": "Dhalsim normals: the export decodes held-back inputs the wrong way round",
    "description": "Found while closing P185 (2026-12-04): with the native slice running Dhalsim, 22 of his moves never start on the harness. pl05_sit_p00 (0x1D1B70) gives the crouching normals 3/12-3/14 only while lever_act & 8 (back) is held and 3/30-3/32 otherwise; pl05_sit_k00 the same for 3/15-3/17 against the 3/33-3/35 slides; the standing kick handler above pl05_sit_p00 picks 3/6 or 3/7 (3/8-9, 3/10-11) by PLW+0x206 & 8, and close normals 3/0, 3/2, 3/4 never start either (UNVERIFIED: same rule). The export labels 3/12 \"crouch LP\" with input 2LP and 3/30 \"db+LP\" with 1LP, so the harness presses the wrong direction. Fix the input decoding in framedata.py (and the labels), then re-measure Dhalsim (framedata_measure.py --chars 5).",
    "done_when": "framedata.py export gives Dhalsim's back-held normals 1/4-direction inputs and the plain-direction ones their own labels; framedata_measure.py --chars 5 starts every move that has a decoded input (no move-never-set for normals); tests cover the pl05 case.",
    "origin": "P185 close (2026-12-04)"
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
   "D37",
   "D38",
   "D39",
   "D40",
   "D41",
   "D42",
   "D44",
   "D45",
   "D46",
   "D47",
   "D48",
   "D55",
   "D56",
   "D57",
   "D58",
   "D59",
   "D60",
   "D61",
   "D62",
   "D63",
   "D64",
   "D67",
   "D68",
   "D69",
   "D70",
   "D71",
   "D73"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
