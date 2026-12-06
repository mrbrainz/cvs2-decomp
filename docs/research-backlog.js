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
    "description": "Collect what this project learned about MWCC 2.4.1 for the PS2 (declaration order colours registers, divbyzerocheck pragma placement inside the body, an explicit return changing delay-slot filling, seeded compiles, K&R definitions for argless callers, mutation probes) into one public doc, and offer the tool-specific parts to m2c, decomp-permuter and objdiff as issues. Filing issues is posting publicly: the user approves each one.",
    "done_when": "docs/matching/mwcc-findings.md written and listed in docs/README.md; issues the user approved are filed and linked in the note.",
    "note": "2026-12-06 (P203): PS2Recomp upstream issues dropped (recomp removed).",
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
   },
   {
    "id": "D80",
    "order": 226.2,
    "phase": "T3",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Coverage gaps closed (D72))",
     "tools/framedata_measure.py (NEVER_SET)"
    ],
    "title": "Frame data: measure follow-ups and guard cancels the runner cannot start from neutral",
    "description": "D72 gives each never-set side a reason; 61 hit / 61 block sides (framedata_measure NEVER_SET) need a second input or a state: guard cancels 6PK need P1 in blockstun (P2 must attack: dummy record/playback), follow-up presses (Bison devil reverse dive, Akuma hyakki, Geese/Rock Deadly Rave parts, Nakoruru Mamahaha ride, Maki sp_kick, Rolento delta air), counters (Geese atemi needs an attack), and hit_flag parts with an UNVERIFIED cause (Vega pl08_sp93, Athena, Todoh, Yun). Add a follow-up token to the input syntax (press N flips after the start) and a P2-attacks mode where the harness allows it, then --redo those characters.",
    "done_when": "Each NEVER_SET entry is measured or its reason is confirmed (no UNVERIFIED left in the table); no measured side gets worse.",
    "note": "2026-12-06 (P211): also Kim tenbu 2363214K (2/53-57): the harness input plays hangetu 2/10, the super checker misses it (UNVERIFIED why).",
    "origin": "D72 (2026-12-06)."
   },
   {
    "id": "D81",
    "order": 226.3,
    "phase": "T3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "D79"
    ],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md (Shin Akuma and God Rugal unlocked on the harness (D79))",
     "tools/framedata_measure.py (NEVER_SET)",
     "src/pl2d.c (pl2d_sp0e*)",
     "src/pl2e.c (pl2e_sp31, pl2e_sp60)"
    ],
    "title": "Frame data: God Rugal animations the export misses and the 22 motion's neutral tap",
    "description": "D79 found two likely export errors. (1) God Rugal (46): the harness 236P plays 2/0-2/2 and 623K plays 2/14, 2/17, 2/20, none of them export moves, while the export gives 236P to special 6 pl2e_sp60 (2/30-32) and 623K to special 3 pl2e_sp31 (2/77), which those inputs never set; Rugal (25) has the same 236P / pl19_sp60 pattern. Find which checkers and special ids start 2/0-2/2 and 2/14-20, label and export them, and correct the inputs of special 6 / 3 (or record why they are unreachable). (2) Shin Akuma (45) special 14 (Tenma Shurettou D, cmd_utusemi_d_ck): the decoded 22KK plays crouch MK unless a neutral frame separates the downs (2,5,2+KK starts 2/53); the input decoder or framedata_measure plan() should insert the neutral for 22 motions (check every character's 22 inputs), and find why step 1 pl_suki_move ends the move before the drop pl2d_sp0e2 (2/54-55). Then re-measure the affected characters (framedata_measure --redo --chars 25,45,46) and rebuild the export with --harness.",
    "done_when": "God Rugal 2/0-2/2 and 2/14-20 are export moves with harness timing (or a recorded reason), special 6 / 3 carry the right input or a specific reason with evidence, 22 motions play with a neutral tap, and NEVER_SET loses the entries this resolves; no measured side gets worse.",
    "origin": "D79 (2026-12-06)."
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
   "D51",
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
   "D72",
   "D73",
   "D75",
   "D76",
   "D77",
   "D78",
   "D79"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
