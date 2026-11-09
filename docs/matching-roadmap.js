// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["matching"] = {
 "name": "Matching roadmap",
 "data": {
  "title": "Matching roadmap",
  "updated": "2026-11-09",
  "baseline": "6,561 INCLUDE_ASM of 11,889",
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
    "id": "P1",
    "name": "Measure"
   },
   {
    "id": "P2",
    "name": "Headless dispatcher"
   },
   {
    "id": "P3",
    "name": "Cheap tiers first"
   },
   {
    "id": "P4",
    "name": "Multi-model routing"
   },
   {
    "id": "P5",
    "name": "Budget-bounded runs"
   },
   {
    "id": "P6",
    "name": "Throughput"
   },
   {
    "id": "P7",
    "name": "Agent interface"
   },
   {
    "id": "P8",
    "name": "Live dashboard: usability and completeness"
   },
   {
    "id": "P9",
    "name": "Live dashboard: live view"
   },
   {
    "id": "P10",
    "name": "Portable decompilation dashboard"
   }
  ],
  "activities": [
   {
    "id": "R79",
    "order": 67,
    "phase": "P6",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R78"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching/near-miss.md",
     "docs/parallel-matching.md"
    ],
    "title": "Three unresolved retained source and ABI near misses",
    "description": "Remaining R78 targets: cs_2DACE0/CS_PauseMove040, em_184520/read012, ge/restore_groove_work2. Use retained queue manifests and s107 hypothesis logs; reconstruct caller ABI before integration. read012 and restore_groove_work2 retain v0/v1 constant differences; CS_PauseMove040 retains mask register/order differences plus a no-argument TU caller. No new inference/API spending, library work or broad permutation authorized.",
    "done_when": "Focused compiler/source evidence resolves or explains remaining differences; any integrations pass full-TU rescoring, executable byte equality and coverage.",
    "note": "2026-10-29 s107: Recorded unresolved bounded-milestone outcomes; no follow-up run started. 2026-11-03 retry (Claude Sonnet 5.5, hand tucmp only, no permuter/model): restore_groove_work2 ~15 more spellings (param s8/s32, casts, temps, global u8/char/s8, order) all 4 diff lines (v0 vs v1); read012 4 spellings (wk copy, store order, chained stores) 4-6; CS_PauseMove040 with caller changed to pass arg0 (--sub) and a local byte struct: best 11 diff lines, void* + field form 14. read012 and restore_groove_work2 share one cause: target puts the stored constant in v1 in a tail-call (j) function, MWCC picks v0; nothing source-level found. Still open. 2026-11-03 bounded CPU-only permuter (permute_batch, 300 s each, par 3, user-approved): restore_groove_work2, read012, CS_PauseMove040 all none (0 MATCH, no improvement). Permuter exhausted; remaining differences needed compiler-level insight. 2026-11-06: restore_groove_work2 matched in 3fb36287; read012 matched in 2200fbee by making em_read0_sub static, full ELF and coverage passed. CS_PauseMove040 remains unresolved."
   },
   {
    "id": "R60",
    "order": 68,
    "phase": "P2",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R57",
     "R58"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/match_telemetry.py",
     "docs/parallel-matching.md",
     "docs/matching/openai-api.md",
     "tools/match_openai_api.py",
     "tools/match_api_bench.py"
    ],
    "title": "Matching: evaluate a minimal direct OpenAI API backend",
    "description": "Prototype an opt-in direct API backend with only matching instructions and necessary task context, avoiding general CLI agent overhead. Preserve compiler feedback, low reasoning where supported, stop conditions and usage accounting; support explicit model, credential handling and enforceable dispatch/spend controls consistent with R18. API billing is separate from ChatGPT-plan CLI usage. Prepare offline with mocked responses; live calls require configured credentials and an explicit bounded dollar allowance. Compare the same frozen targets and drafts with the CLI before proposing adoption.",
    "done_when": "Offline adapter, usage/error/budget tests pass; secrets never logged; approved comparison reports actual API cost, caching, latency and integrated-match yield, with exact model identity and any model mismatch disclosed. Document measured recommendation without automatic backend migration.",
    "note": "2026-10-29: Requested after s94 Codex/Sonnet token-usage review. Creating this ticket does not start model calls or matching runs. 2026-10-29: Offline API adapter and paired harness ready. Explicit gpt-6.1-sol/low; no tools/history/CLI instructions; token-count-before-generation, Decimal reservations, output/call caps, cache-write-aware usage pricing, no retries, fail closed on unknown billing/model/tier. R18-compatible factory; production registry unchanged. Frozen try/r60_api_benchmark uses abise/sippu seeds at diff 19/21, up to 2 attempts/target/arm: <=4 API generations +4 count requests +4 CLI launches. Proposed $0.30 API allowance (worst-case generation reservation $0.26384), input<=10000/output<=4096. 110 relevant offline tests pass. No OPENAI_API_KEY configured; no network/model calls performed. Awaiting credentials and explicit bounded dollar/call approval; API invoice, integrated efficiency and live adoption remain unverified. 2026-10-29: PARKED by user: no separate API spend wanted. No API requests or charges occurred. Retain unused offline prototype; do not request credentials, launch the API comparison or resume API work unless user explicitly revisits this decision."
   },
   {
    "id": "R61",
    "order": 79,
    "phase": "P2",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R58"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching/codex-benchmark.md",
     "tools/match_codex_bench.py",
     "tools/match_daemon.py",
     "tools/match_request_bench.py",
     "tools/test_match_codex_feedback.py"
    ],
    "title": "Minimal Codex profile: validate match yield with compiler feedback",
    "description": "R58 reduced total input 61.71% and input excluding cache reads 34.65%, but both arms missed all three single-attempt targets without initial diff feedback. Prepare a frozen paired comparison with initial compiler diff and up to two feedback attempts per target, using the same explicitly pinned model/effort and seed inputs. Remove the ignored tools.view_image setting or replace it with a locally verified supported control; preserve read-only sandbox and rules. Record CLI-only latency separately from scoring. Propose a concrete target/call allowance before live calls; the six-launch R58 allowance is consumed. Keep production baseline until match-yield evidence supports adoption.",
    "done_when": "Offline isolation/budget/retry tests pass; a separately approved bounded comparison reports actual cache/input/output, compiler scores, function match rates and timing, with effective model and integration limitations explicit. Document adopt/retain decision and keep any rollout opt-in unless separately authorized.",
    "note": "2026-10-29: Follow-up from approved R58 pilot; no additional inference or integration authorized. 2026-10-29: Offline preparation ready, reusing R59 single-target feedback/scoring and R58 profile tooling. Corrected image-tool switch to locally verified features.view_image=false; JSON-consistent short solver. Production defaults unchanged; no API backend. ChatGPT CLI login verified; run rejects API-key environment variables and non-ChatGPT login. Frozen try/r61_profile_feedback: abise/sippu seeds 19/21, same gpt-6.1-sol/low and initial diff, up to 2 attempts/target/profile; proposed <=8 CLI launches with 180s timeout, scratch scoring only. Local renders baseline/minimal 78971/42380 JSON bytes, not tokens. 95 relevant tests pass; no inference calls. Awaiting separate bounded launch approval, live quality evidence and adoption decision."
   },
   {
    "id": "R15",
    "order": 86,
    "phase": "P4",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R14",
     "R02"
    ],
    "row": "",
    "read": [],
    "title": "Learned routing",
    "description": "After a few hundred attempts, route each failure class to the cheapest model that matches it.",
    "done_when": "Routing report from attempts.jsonl; router uses it.",
    "note": "2026-10-28 s92: tools/match_route.py report + match_daemon run --learned-routes built and tested offline on synthetic logs. Real log has 14 claude-haiku rows: no class reaches 20 targets, so no routes yet. Stays open until approved multi-model attempt data exists. 2026-10-28: user parked the capped data run (est. ~$50 haiku+sonnet, 150 targets) to save weekly usage; revisit when attempts accumulate from normal runs."
   },
   {
    "id": "R69",
    "order": 115,
    "phase": "P2",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R15",
     "R66"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_route.py"
    ],
    "title": "Approved data run for R15 learned routing",
    "description": "Small approved multi-model attempt run to train --learned-routes; only worthwhile if R66 runs at scale.",
    "done_when": "Route table produced from real data; recommendation documented.",
    "note": "2026-10-29 s97: added from decomp next-steps options review."
   },
   {
    "id": "R132",
    "order": 118,
    "phase": "P2",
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
    "note": "2026-11-03: parked after repeated hand attempts. 2026-11-03 later: rs_sel_main MATCHED (block-scope `extern SelW SelectWork;` struct view inside the function makes MWCC emit lui at per access; the file-scope u8[] decl stays). Only pls2f/type05_pos_set remains. Try the same trick (block-scope struct extern) on other near-misses with lui-at-per-access diffs."
   },
   {
    "id": "R158",
    "order": 130,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "tools/dashboard-tauri/core/src/pipeline.rs",
     "tools/dashboard-tauri/app/build.rs",
     "docs/matching-dashboard.html"
    ],
    "title": "App warns Rebuild needed when its source changed after it was built",
    "description": "R157 only helps at launch. Record a source fingerprint at build time (build.rs) and have the status payload compare it with the tools/dashboard-tauri sources, tools/dashboard-tauri/helpers and docs/matching-dashboard.html on disk; the Pipeline tab shows Rebuild needed, like the Python dashboard stale_code message, and disables Run pipeline until the app is rebuilt.",
    "done_when": "Editing a watched file while the app is open shows the message within one poll; a fresh build clears it; cargo tests cover the comparison."
   },
   {
    "id": "R162",
    "order": 133,
    "phase": "P1",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R160"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/workbench-ux-design.md",
     "docs/workbench-wireframes.html",
     "docs/matching-dashboard.html",
     "tools/dashboard-tauri/core/src/lib.rs",
     "tools/cmpfn.py",
     "tools/tucmp.py",
     "tools/permute.py",
     "tools/find_twins.py",
     "tools/match_queue_integrate.py"
    ],
    "title": "Lift R28-R33 restriction and add the interactive Function Workbench IDE view (C editor + live ASM diff)",
    "description": "Core IDE unblocker for the current Tauri app (View 3 in docs/workbench-wireframes.html). Lift the legacy R28-R33 restriction that blocked serving C source, target .s assembly and instruction diffs in the local desktop app. Add the interactive Function Workbench view with: (1) editable C draft pane loaded from matching.db attempts or src/<tu>.c, (2) side-by-side Target ASM vs Compiled ASM instruction diff powered by cmpfn.py / tucmp.py, (3) Cmd+Enter single-function compile-and-diff in under 1 second, (4) 1-click permute.py trigger for near-miss register swaps, (5) structural twin and callee signature reference tabs, and (6) 1-click Promote Match to src/ via match_queue_integrate.py.",
    "done_when": "Clicking Open IDE on any function opens the split-pane Function Workbench in the Tauri app; editing C and pressing Cmd+Enter compiles via tucmp.py and renders the side-by-side ASM diff; promoting a 0-diff match integrates it into src/ and verifies the build; tests updated."
   },
   {
    "id": "R163",
    "order": 134,
    "phase": "P1",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R160",
     "R161"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/workbench-ux-design.md",
     "docs/workbench-wireframes.html",
     "docs/matching-dashboard.html",
     "tools/dashboard-tauri/core/src/control.rs",
     "tools/match_ladder.py"
    ],
    "title": "Unified Function Catalog multi-select and single-flow Pipeline Runner drawer (t0 -> t_fix -> t1..t4)",
    "description": "Workflow cleanup quick win for the current app (View 2 in docs/workbench-wireframes.html). Merge the separate Local Pipeline Control and m2c runner forms into one slide-over Unified Pipeline Runner drawer. Add checkbox multi-select to the Function Catalog table so the user can filter by TU, state, diff score or gate blocker, check specific functions (or entire TUs), choose stages (t0, t_fix, t1-t2, t3, t4), launch a run and tail live per-worker stdout.",
    "done_when": "Separate pipeline/m2c forms are replaced by the unified runner drawer; multi-selecting functions in the catalog and launching selected stages executes them in order and streams live progress; cargo and adapter tests pass."
   },
   {
    "id": "R164",
    "order": 135,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R162"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/workbench-ux-design.md",
     "docs/workbench-wireframes.html",
     "docs/mechanics.md",
     "tools/pcsx2dbg.py",
     "tools/pine.py",
     "tools/dashboard-tauri/core/src/lib.rs"
    ],
    "title": "PCSX2 Runtime & MCP Studio in the Tauri Workbench (port 21512 DebugServer + pause guard + live PLW watch)",
    "description": "Integrate runtime reverse engineering into the Tauri Workbench (View 3 live snapshot bar & View 5 PCSX2 Runtime & MCP Studio in docs/workbench-wireframes.html). Connect the Rust backend to the patched PCSX2 v2.8.2 JSON DebugServer (127.0.0.1:21512) and PINE (28011): (1) show live connection status in the top bar with Pause, Resume, Step Insn, Step Frame (heartbeat BP 0x001359D4) and Savestate controls, (2) enforce the Pause-Before-Read safety guard (PCSX2#14589) and warn if RAM-shifting patches are active, (3) add a 1-click Break on Entry in PCSX2 button in the Function Workbench to capture live R5900 $a0-$a3 argument values and dereferenced PLW struct fields, and (4) provide a live P1 vs P2 PLW struct watch table and MCP trace citation helper.",
    "done_when": "The Tauri app connects to 127.0.0.1:21512 when PCSX2 is running, enforces pause-before-read, sets breakpoints/watchpoints from the Function Workbench and View 5, displays live R5900 registers and PLW fields while paused, and passes unit tests with a mock DebugServer socket."
   },
   {
    "id": "R165",
    "order": 136,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R162"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/workbench-ux-design.md",
     "docs/workbench-wireframes.html",
     "include/fields/PLW.txt",
     "tools/gen_struct.py",
     "tools/plw_fields.py",
     "tools/plw_type.py",
     "tools/symbol_addrs.py"
    ],
    "title": "Structs, Symbols & Data Workspace (PLW.txt offset editor, ASM width validator, symbol_addrs.txt renamer)",
    "description": "Add View 4 (Structs, Symbols & Data in docs/workbench-wireframes.html) to the Tauri Workbench so struct and symbol work no longer requires manual CLI scripts. Include: (1) interactive PLW.txt offset map table showing ASM access instructions (lb/lh/lw/lwc1) and highlighting width conflicts across all TUs, (2) 1-click header regeneration (gen_struct.py -> include/plw.h) and field rewrites (plw_fields.py / plw_type.py), and (3) global symbol browser and renamer synced to config/symbol_addrs.txt.",
    "done_when": "View 4 displays the PLW offset map with ASM width-conflict diagnostics, edits PLW.txt and regenerates include/plw.h cleanly, and renames symbols across config/symbol_addrs.txt with full ninja byte-identical verification."
   },
   {
    "id": "R166",
    "order": 137,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R160",
     "R162",
     "R163",
     "R164",
     "R165"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/workbench-ux-design.md",
     "docs/workbench-wireframes.html",
     "configure.py",
     "tools/elf_syms.py",
     "tools/find_files.py",
     "tools/dashboard-tauri/core/src/lib.rs"
    ],
    "title": "Multi-game decomp-project.json manifest, 6-workspace IDE shell and New PS2 Game Onboarding Wizard",
    "description": "Generalize the Workbench for Capcom vs. SNK 2 and any future PS2 game (View 1 & View 6 in docs/workbench-wireframes.html). Extract all hardcoded SLUS_202.46 constants (.text bounds, SDK boundary 0x002B8480, $gp, compiler command, PCSX2 paths, domain structs) into a root decomp-project.json manifest read by both Rust and Python tools. Complete the 6-workspace left-rail IDE shell (Overview & Interactive ROM Map, Functions & Pipeline, Function Workbench, Structs & Symbols, PCSX2 & MCP Studio, Project/GC/Backlog) and add a New PS2 Game Project Wizard that points at any PS2 ELF to run elf_syms.py + find_files.py + configure.py --split and auto-index its function catalog.",
    "done_when": "CvS2 loads all project constants from decomp-project.json with zero hardcoded SLUS_202.46 addresses in the UI/Rust core; all 6 workspaces in docs/workbench-wireframes.html are navigable in the Tauri app; onboarding a second PS2 ELF initializes a working project manifest and catalog."
   },
   {
    "id": "R168",
    "order": 139,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.html",
     "tools/dashboard-tauri/core/src/pipeline.rs",
     "tools/match_dashboard_cvs2.py",
     "tools/match_db.py"
    ],
    "title": "Target grid: stop showing a stale queue owner as the current worker",
    "description": "2026-11-04: during a dashboard Terra (Codex) retry run, grid rows showed `daemon-haiku-vol2` under the function name. That is targets.owner, the last queue owner left by the earlier Haiku volume run (432 rows still carry it, 372 of them submitted); the live ladder run is recorded in runs (purpose ladder, owner manual) and in the ladder cells, never in targets.owner. Rows built in tools/dashboard-tauri/core/src/pipeline.rs (grid rows, `owner`) and tools/match_dashboard_cvs2.py (pipeline grid, `owner=r['owner']`) pass it through; docs/matching-dashboard.html prints it as a caption. Show the owner caption only while the row's status is claimed, running or integrating (a live claim); otherwise label it as history (`last queued by X`), and when a ladder run is active and the row is its current target show the run (`ladder run`) instead. Keep Rust and Python adapters identical (parity test).",
    "done_when": "A submitted or integrated row no longer shows its old queue owner as if it were working; the current ladder target shows the live run; Rust and Python rows match (cargo parity test); adapter and cargo tests cover both cases."
   },
   {
    "id": "R174",
    "order": 145,
    "phase": "P3",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_gate_fix.py",
     "tools/test_match_gate_fix.py",
     "tools/match_ladder.py",
     "tools/test_match_ladder.py",
     "tools/match_repair.py",
     "tools/test_match_repair.py"
    ],
    "title": "Draft-fingerprint tier invalidation, t2 TU-context scoring and resweep of 196 orphaned targets",
    "description": "99% of the 1,939 remaining game targets (1,920) have `t0..t3` permanently marked done in `matching.db` (`tiers_json`), and `match_gate_fix.py:_save_record()` updates `best`/`best_score` without clearing stale `t1..t4` entries (`{'skipped': 'no draft'}`), leaving 196 repaired game targets with a valid `best_diff` where `t2` was never run and 68 R170-improved drafts skipped by `match_ladder.py`. Furthermore, `match_repair.py:classify()` aborts whenever `similarity < 0.95` (blocking any 40-insn function with diff >= 5) and scores candidates with standalone `cmpfn.py` rather than `tucmp.py`. Fix: (1) update `match_gate_fix.py:_save_record()` to clear `t1..t5` from `rec['tiers']` whenever a draft is repaired or improved; (2) record `input_sha` on each tier in `match_ladder.py` so `step()` automatically re-runs downstream tiers when `best` draft SHA changes; (3) relax `match_repair.py:classify()` to allow repair up to `score <= 20` (or `similarity >= 0.85`) and support TU-context scoring via `tucmp.py`; (4) reset stale `t1..t3` entries on the 196 orphaned targets + 68 R170 drafts in `matching.db`, run a parallel CPU sweep, and batch-integrate any verified 0-diff matches.",
    "done_when": "Unit tests in test_match_gate_fix.py, test_match_ladder.py and test_match_repair.py pass; changing a draft or running match_gate_fix invalidates downstream tiers; all 196 orphaned targets and 68 R170 drafts are re-evaluated through t1/t2 with any 0-diff matches integrated byte-identically."
   },
   {
    "id": "R175",
    "order": 146,
    "phase": "P6",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_twins.py",
     "tools/match_twin_repair.py",
     "tools/tucmp.py",
     "tools/match_queue_integrate.py",
     "docs/parallel-matching.md"
    ],
    "title": "Anchor-and-transplant campaign across the 30 unmatched exact-twin clusters (64 game functions) + near-twin relaxation",
    "description": "Currently 0 remaining game functions have an already-matched exact twin, so `t1` (`match_twin_repair.py`) skips 100% of targets. However, 64 remaining game functions across 30 clusters share an 100% identical opcode sequence with other unmatched game functions (starting with `st00/st00_0b_move`+`st00_0c_move` d=2, `pshl19/pshl19_03_mov00` d=4 + `pshl2e/pshl2e_03_mov00` d=76, `pl_2BD270/CpSnd_cm_vo_Req`+`CpSnd_cw_vo_Req` d=5, `pshl05/type03_mov_0029DB10`+`type04_mov_0029DDB0` d=6/11, `pl_2960A0/combo_kick`+`combo_punch` d=7, `ce/cs_c_edit_def_name`+`cs_c_edit_loadinit_name` d=8, `ef_2C2D60/set03_char_move`+`set09/set09_char_move` d=9, `pl1f/pl1f_nml_p00`+`pl11/pl11_nml_p00` d=9/20, `bat/bat_800_die`+`bat_d00_die` d=12/32, `em_184520/em_reada17`+`a16`+`617`+`616` 4-fn cluster). (1) Match the lowest-diff anchor function in each accessible cluster using `tucmp.py` and immediately run `match_twin_repair.py` to transplant and stage all cluster siblings via `match_queue_integrate.py stage`. (2) Extend `match_twins.py` / `match_twin_repair.py` with a `--near` mode (edit distance <= 2 opcodes, e.g. branch polarity `beqz`/`bnez` or signed/unsigned load width) to transplant from already-matched near-twins.",
    "done_when": "Anchor functions and their transplanted exact-twin siblings are staged and batch-integrated with byte-identical `ninja` and `coverage.py --check`; near-twin mode in `match_twins.py` / `match_twin_repair.py` is tested and swept over remaining game functions."
   },
   {
    "id": "R176",
    "order": 147,
    "phase": "P4",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R174"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_bundle.py",
     "tools/test_match_bundle.py",
     "tools/match_daemon.py",
     "tools/match_ladder.py",
     "tools/tucmp.py"
    ],
    "title": "TU-context sibling injection and multi-turn tucmp compiler feedback in match_bundle / t4 refinement",
    "description": "185 of 195 remaining functions at `diff <= 8` and 443 of 513 at `diff 9-30` already ran through `t4` without matching because `match_bundle.py` builds a standalone prompt (`cmpfn.py` context) lacking the target TU's matched sibling functions, `static` helper signatures and TU-local struct/table definitions, and only gives 1-2 shots. Upgrade `match_bundle.py` and `match_daemon.py`: (1) score `t4` proposals in real TU context via `tucmp.py` rather than standalone `cmpfn.py` when TU compilation succeeds; (2) automatically include up to 2 already-matched sibling functions from `src/<tu>.c` (selected by highest shared callee/global/opcode overlap) and TU-top struct/extern declarations in the prompt bundle; (3) support a `--reopen-t4` / bundle-version tag so targets whose previous `t4` attempt used the old standalone bundle can be retried across the `diff 1-25` pool (417 functions) up to 4 compiler-feedback turns.",
    "done_when": "match_bundle.py includes matched TU siblings and TU decls with unit tests in test_match_bundle.py; t4 scores with tucmp.py and feeds back exact TU instruction diffs; reopening t4 on the diff<=25 pool is supported without manual DB edits."
   },
   {
    "id": "R177",
    "order": 148,
    "phase": "P3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R174"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/automatch.py",
     "tools/automatch_variants.py",
     "tools/call_clobbers.py",
     "include/fields/PLW.txt",
     "NOTES.md"
    ],
    "title": "Live TU-header context harvesting and t0 re-decompilation sweep for the diff 31+ and no-compile buckets (1,231 functions)",
    "description": "1,118 remaining game functions (57.7%) have `best_diff >= 31` and 113 have `best_diff = None` (`81 compile`, `23 m2c`, `9 none`) because their `try/am/<fn>.c` drafts were generated before thousands of functions, `static` helpers, K&R/prototype signatures and typed data tables were matched in `src/*.c`. (1) Update `automatch.py` context generation and `call_clobbers.py` to harvest all current function definitions, `static` callees, and typed `struct`/table `extern` declarations from `src/<tu>.c` and across `src/*.c`. (2) Survey the top unmapped `M2C_FIELD(wk, ..., 0x...)` offsets across the 1,118 `diff 31+` drafts and promote verified offsets/types into `include/fields/PLW.txt` (`tools/gen_struct.py`). (3) Re-run `t0` (`automatch.py` + `tucmp.py` scoring) in parallel across the 113 `no-compile` and 1,118 `diff 31+` game functions, updating `try/am/<fn>.c` and `matching.db` whenever `best_diff` improves (which automatically triggers `R174` tier invalidation for downstream `t1..t4`).",
    "done_when": "automatch.py harvests live per-TU declarations and refreshed call_clobbers; all 1,231 diff>=31 and no-compile game targets are re-tried on CPU; improved drafts and new 0-diff matches are promoted into matching.db and batch-integrated."
   }
  ],
  "completed_ids": [
   "R01",
   "R02",
   "R03",
   "R04",
   "R05",
   "R06",
   "R07",
   "R08",
   "R09",
   "R10",
   "R100",
   "R101",
   "R102",
   "R103",
   "R104",
   "R105",
   "R106",
   "R107",
   "R108",
   "R109",
   "R11",
   "R110",
   "R111",
   "R112",
   "R113",
   "R114",
   "R115",
   "R116",
   "R117",
   "R118",
   "R119",
   "R12",
   "R120",
   "R121",
   "R122",
   "R123",
   "R124",
   "R125",
   "R126",
   "R127",
   "R128",
   "R129",
   "R13",
   "R130",
   "R131",
   "R133",
   "R134",
   "R135",
   "R136",
   "R137",
   "R138",
   "R139",
   "R14",
   "R140",
   "R141",
   "R142",
   "R143",
   "R144",
   "R145",
   "R146",
   "R147",
   "R148",
   "R149",
   "R150",
   "R151",
   "R152",
   "R153",
   "R154",
   "R155",
   "R156",
   "R157",
   "R159",
   "R16",
   "R160",
   "R161",
   "R167",
   "R169",
   "R17",
   "R170",
   "R171",
   "R172",
   "R173",
   "R18",
   "R19",
   "R20",
   "R21",
   "R22",
   "R23",
   "R24",
   "R25",
   "R26",
   "R27",
   "R28",
   "R29",
   "R30",
   "R31",
   "R32",
   "R33",
   "R34",
   "R35",
   "R36",
   "R37",
   "R38",
   "R39",
   "R40",
   "R41",
   "R42",
   "R43",
   "R44",
   "R45",
   "R46",
   "R47",
   "R48",
   "R51",
   "R52",
   "R53",
   "R54",
   "R55",
   "R56",
   "R57",
   "R58",
   "R59",
   "R62",
   "R63",
   "R64",
   "R65",
   "R66",
   "R67",
   "R68",
   "R70",
   "R71",
   "R72",
   "R73",
   "R74",
   "R75",
   "R76",
   "R77",
   "R78",
   "R80",
   "R81",
   "R82",
   "R83",
   "R84",
   "R85",
   "R86",
   "R87",
   "R88",
   "R89",
   "R90",
   "R91",
   "R92",
   "R93",
   "R94",
   "R95",
   "R97",
   "R98",
   "R99"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
