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
    "description": "2026-12-01, split from D40. Matches landed with spellings a programmer would be unlikely to write; each is behaviour-correct and passes draft_gate, and the user asked to review them. Forms: redundant `case 0:` beside `default:` in gr/vm_left_check and dm/gp_fko_sub; behaviour-neutral branches approved by the user in dm20_170F70/dm20_01_work_move_06 (`if (wk->unk_002 != 0) { return; } break;`) and auto/auto_load0a and auto_load04 (`case -1: if (r) break; break;`); assignments inside expressions whose variable is not read again in mc/auto_mes_disp (`strlen(tbl[i = N])`) and set_136DB0/plmemCompact (`(base = (s32)p->ent)`); a variable of another role reused as a temporary in is_356080/ask_jis2sjis (`code = hi >> 1; h = code;`), tk_305B30/tk_lever_ck4 (`old = arg2; temp_s0 = old & 0xFF;`) and cs_13B5A0/plDrawPixel (`flags = (col >> 16) & 0xFF`); a local constant shared by two sites in cs_13B5A0/plDrawPixel (`k8 = 8` for `col >> k8` and `k8 - f->x24`). For each: look for a more natural spelling that still gives a byte-identical build (tools/tucmp.py, then ninja), otherwise put the form to the user to keep or revert to INCLUDE_ASM. Added 2026-12-01: fog/fog_enable_set (a local union of f32[2] and two s32 for the render-state words, and an `s32 col` local that exists to put a third variable in the frame). Added 2026-12-01 (D41): body/recover_hp_calc (t * 100 written as `r = t * 4; r += t; return (s16)((r + r * 4) * 4);`, the compiler's own shift-add steps spelled by hand so the first two share a declared variable; the natural `t * 100` is 12 lines off with t in v1 instead of v0); dm/oshi_check (`side` assigned in both arms of an if/else instead of initialised before the if) and pl_266FC0/hit_back_sub (no `step` local, `wk->hb_step` read twice) are ordinary spellings, listed only for completeness.",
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
   },
   {
    "id": "D47",
    "order": 203,
    "phase": "T5",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "D46"
    ],
    "row": "Match / Shared headers (coordinator)",
    "read": [
     "include/fields/PLW.txt",
     "docs/mechanics.md",
     "docs/chardata.md",
     "CONTEXT.md (Hard rules: verify, don't guess)",
     "port/tools/wasm_fix.py"
    ],
    "title": "Name the unk_ PLW fields from evidence, most-used first",
    "description": "179 of 257 PLW fields are still unk_ (2026-12-02). Rank them by use count across src/, then name each from evidence: an address plus xref, or a runtime observation with the pcsx2 MCP. Unconfirmed meanings get maybe_ names or stay unk_. Rename with tools/plw_fields.py so src/ and drafts follow. The 0x3C0-0x3FF per-character scratch area stays raw (R99) unless the user decides otherwise. Split into S/M batches before starting. Port check (2026-12-02): src/ is also compiled by the native source port, whose port/tools/wasm_fix.py patches TU copies by exact text and stops with 'stale fix' when a patched string changes, and port/game/*_holes.c, frame_state.c, shims/host_motion.c, tools/title_slice.c and boot_slice.c use unk_ field names. Update those in the same commit (needs the Port / Game slice / build row as well), and run the native build, `make -C port paritytest` and port/tools/mode_sweep.sh. Start only when P177 (port backlog) is Done and the Port / Game slice / build row is free: the sweep and the in-flight port work edit the same patch tables.",
    "done_when": "unk_ count reduced, each new name backed by an address or runtime note (PLW.txt comment or docs/mechanics.md), build byte-identical, counts before/after in the note. The native build compiles, `make -C port paritytest` and port/tools/mode_sweep.sh pass, and any wasm_fix.py or holes-file updates are in the same commit.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D48",
    "order": 204,
    "phase": "T5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D46"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/mechanics.md",
     "docs/chardata.md",
     "tools/framedata.py",
     "port/tools/wasm_fix.py"
    ],
    "title": "Enums and named constants for move IDs, grooves and states",
    "description": "Replace magic numbers in src/ with named constants where the meaning is verified: grooves C/A/P/S/N/K, lever bits (0x700 P, 0x070 K), action and state values, move IDs per character (frame-data export as the source). Use enums or #defines in include/ so codegen stays identical; unverified values stay as literals. Port check (2026-12-02): src/ is also compiled by the native source port, whose port/tools/wasm_fix.py patches TU copies by exact text and stops with 'stale fix' when a patched string changes, and port/game/*_holes.c, frame_state.c, shims/host_motion.c, tools/title_slice.c and boot_slice.c use unk_ field names. Update those in the same commit (needs the Port / Game slice / build row as well), and run the native build, `make -C port paritytest` and port/tools/mode_sweep.sh. Start only when P177 (port backlog) is Done and the Port / Game slice / build row is free: the sweep and the in-flight port work edit the same patch tables.",
    "done_when": "Shared constant headers in include/, the main magic-number families replaced, build byte-identical, families and counts listed in the note. The native build compiles, `make -C port paritytest` and port/tools/mode_sweep.sh pass, and any wasm_fix.py or holes-file updates are in the same commit.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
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
     "D58"
    ],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md"
    ],
    "title": "Versioned frame-data release for the fighting-game community",
    "description": "tools/framedata.py export --json covers 2,804 moves. Define a stable, documented schema (field meanings, units, which values are verified against PCSX2 and which are UNVERIFIED), version it, and describe how it was derived. The data is derived from the disc: ask the user whether it may be published and in what form before any release. 2026-12-02: waits for the command, name and startup-convention fields (D56-D58) so the first published schema includes them; D55, D59 and D60 can add fields in later versions.",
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
    "id": "D55",
    "order": 211,
    "phase": "T3",
    "size": "L",
    "status": "Backlog",
    "depends": [],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md",
     "port/README.md (parity harness, P68 script)",
     "docs/native-port.md"
    ],
    "title": "Measure move timings by running the matched C, not Python re-models",
    "description": "608 of 2,804 exported moves (22%, 2026-12-02) take their timing from hand-written Python sims of individual handlers (syoryu_total, guile_hop_total, sakura_total, dan_total, sagat_total, joe_total, terry_total, rugal_total, terry_crack_total, kyo_path, super_freeze_path); a move without a sim silently falls back to the frame list. Build a harness on the native build (the P68 scripted-fight parity harness) that puts a character in training against a dummy, performs each move and records per-frame state (animation record, attack box, freeze flags, actionable frame, defender hitstun/blockstun) to measure startup, active, recovery and hit/block advantage for every move the same way. Keep the Python sims as cross-checks until both agree, then retire them. Split framedata.py into layers (disc read, labels, timing, export) and move it to argparse as part of this. Harness code under port/ needs the Port / Game slice / build row. Split into S/M tickets before starting.",
    "done_when": "Harness measures every exported move; disagreements with the current export listed and each explained (evidence in docs/chardata.md); export snapshot test updated; framedata.py split with tests passing.",
    "origin": "User, 2026-12-02: frame-data tooling review (tools/framedata.py) after the game code reached 100% matched."
   },
   {
    "id": "D56",
    "order": 212,
    "phase": "T3",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md",
     "tools/charset_calls.py (command_conditions)",
     "docs/mechanics.md"
    ],
    "title": "Export each move's command input",
    "description": "No exported move says how it is performed. tools/charset_calls.py already parses command conditions (command_conditions) to label moves but the export does not carry them. Decode the command tables into a notation players use (numpad, e.g. 236P, 623K, 41236 hold, charge times, button strength), with the table address as evidence. Inputs not decoded stay null and are listed.",
    "done_when": "Export has an `input` field for specials and supers with table addresses in docs/chardata.md; spot-check against SuperCombo command lists for at least 5 characters recorded; undecoded inputs counted in the note.",
    "origin": "User, 2026-12-02: frame-data tooling review (tools/framedata.py) after the game code reached 100% matched."
   },
   {
    "id": "D57",
    "order": 213,
    "phase": "T5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D56"
    ],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md"
    ],
    "title": "Readable move names beside the code-derived labels",
    "description": "Labels are developer strings (`special 0 syoryu [pl00_sp00] L`) and 437 of 2,804 moves (16%) have none. Add a hand-maintained name table (English move name, strength) keyed by (character, kind, no), kept in tools/ as tracked data, and export it as `name` next to the existing `label`, which stays as the evidence. Names come from the game's own strings where it shows them, otherwise from common community naming marked as such. Shrink the unlabelled count with charset_calls where the code allows.",
    "done_when": "`name` exported for every special, super and command normal of all 48 characters; unlabelled count before/after in the note; snapshot test updated.",
    "origin": "User, 2026-12-02: frame-data tooling review (tools/framedata.py) after the game code reached 100% matched."
   },
   {
    "id": "D58",
    "order": 214,
    "phase": "T5",
    "size": "XS",
    "status": "Backlog",
    "depends": [],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md"
    ],
    "title": "Export startup in the community convention as well",
    "description": "Our startup counts the first active frame; SuperCombo counts the frames before it, so ours = theirs + 1 (docs/chardata.md spot-checks). The difference lives only in the export's meta notes. Export both (`startup` and `startup_community`, or a documented convention field) so numbers compare directly.",
    "done_when": "Both values exported and documented in docs/chardata.md; snapshot test updated.",
    "origin": "User, 2026-12-02: frame-data tooling review (tools/framedata.py) after the game code reached 100% matched."
   },
   {
    "id": "D59",
    "order": 215,
    "phase": "T3",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md",
     "docs/mechanics.md",
     "CONTEXT.md Tool notes (pcsx2 MCP)"
    ],
    "title": "Decode stun, meter gain, guard-crush damage and groove damage modifiers per move",
    "description": "Not in the export yet: dizzy (stun) per move (pl_piyo_ctr_tbl not decoded), super meter gained on whiff/hit/block, guard gauge damage, and how each groove changes damage; which atck_level_tbl column applies in normal play (col16) is UNVERIFIED. Decode each from the matched C, confirm live with the pcsx2 MCP, and export what is confirmed. Split per field if any grows.",
    "done_when": "Each field either exported with an address and a live check in docs/chardata.md, or recorded as not decodable with the reason; col16 verified or corrected.",
    "origin": "User, 2026-12-02: frame-data tooling review (tools/framedata.py) after the game code reached 100% matched."
   },
   {
    "id": "D60",
    "order": 216,
    "phase": "T5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D58"
    ],
    "row": "Data / Frame data",
    "read": [
     "tools/framedata.py",
     "docs/chardata.md",
     "docs/hd-gallery.html",
     "tools/dashboard-tauri/"
    ],
    "title": "Per-frame box geometry in the export and a hitbox viewer",
    "description": "The text dump has per-frame hurtboxes (head/body/foot), attack boxes and sprite ids; the JSON has only attack indices. Export the per-frame geometry, then build a viewer that steps a move frame by frame with the boxes over the sprite. Sprites are drawn locally from the user's own disc (tools/ss.py), never shipped. Viewer as a Tauri dashboard tab beside the HD gallery (no separate web server); the dashboard rows need claiming for that part.",
    "done_when": "Export carries per-frame boxes; viewer shows any move of any character with boxes over sprites, using only local disc data.",
    "origin": "User, 2026-12-02: frame-data tooling review (tools/framedata.py) after the game code reached 100% matched."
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
   "D44",
   "D45",
   "D46"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
