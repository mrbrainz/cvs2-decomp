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
    "id": "R180",
    "order": 65,
    "phase": "P6",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/parallel-matching.md",
     "docs/HISTORY.md"
    ],
    "title": "Finish retained Terra near misses in ge, esel, and ce",
    "description": "Use the scored drafts and manifests under try/scratch/terra_swarm_20261117 and matching.db. ge/groove_edit00 improved 32→14 but needs a 16-byte lq/sq copy plus the remaining five-iteration halfword loop; esel/esel_work_mov13_01 is diff 17 with remainder/sign-extension and arg0+4 address differences; ce/omake_sub_mess00 is diff 4 on nfDisp constant-load order and ce/omake_sub_mess02 is diff 12 on mes_window_sub scheduling. esel/esel_work_mov14_01 baseline failed m2c and is blocked with a manifest. Investigate these with bounded, evidence-led attempts and TU-compatible signatures; stage only exact candidates.",
    "done_when": "Each retained target is either integrated through TU rescoring, byte-identical ninja and coverage --check, or has a precise compiler/tool blocker and preserved best draft; any m2c repair is verified on the blocked target."
   },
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
    "id": "R189",
    "order": 140,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_ladder.py",
     "tools/matching.py",
     "try/scratch/phase0/ladder.log"
    ],
    "title": "Give the 97 no-draft targets a route out: CPU tiers t0-t3 leave them no-draft",
    "description": "2026-11-20 Phase 0 CPU ladder (tiers 0-3, 438 targets: 97 no-draft + 341 at diff <=60): 0 MATCHes; the no-draft band stayed at 97 and the ladder gate reported no-compile 96. Band routing (R181) keeps no-draft targets away from models until CPU tiers score them, so as things stand they never enter the model band. Find out why their drafts do not compile (m2c failure, missing types, inline-asm-only bodies) and add a deterministic fix-up, or route them to a model with a draft-from-asm prompt behind an explicit flag.",
    "done_when": "matching.py bands shows fewer no-draft targets after one CPU ladder pass, or the remaining ones carry a recorded reason (parked_reason) that says which route they need."
   },
   {
    "id": "R190",
    "order": 141,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_ladder.py"
    ],
    "title": "Ladder run summary: report only this run's tiers and LLM spend",
    "description": "2026-11-20: `match_ladder.py run --tiers 0-3` (no --llm) printed t4 ran 165 / t5 ran 53 and llm_calls 329, llm_usd 3.97 in its summary. These come from earlier runs kept in the shared DEFAULT_STATE (--state is ignored since R144); t4 only runs when it is in --tiers. The summary reads as if this run spent model money.",
    "done_when": "A CPU-only ladder run's summary shows 0 LLM calls/USD and only tiers it ran (prior totals, if kept, are labelled as cumulative); test covers it."
   },
   {
    "id": "R196",
    "order": 143,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_autopilot.py",
     "tools/match_supervisor.py",
     "docs/parallel-matching.md"
    ],
    "title": "Autopilot: wait out a five-hour rate-limit warning and resume instead of ending the run",
    "description": "2026-11-20 trial run 20261120-113610-544794 (4 Sonnet workers, --yield-window 40) stopped after 34 min on `rate limit status allowed_warning (five_hour)`: 216 visits, 7 MATCHes, $11.19. The five-hour limit, not cost or yield, is now the binding bound, so an `--until 07:00` run would end after about half an hour. The supervisor's conservative stop on allowed_warning is right (the plan limit is shared); the wrapper only restarts crashes.",
    "done_when": "match_autopilot.py, on a supervisor exit with stop_code rate-limit and the deadline not reached, sleeps until the reported reset (or a fixed back-off) and starts a new supervisor run; bounded by --until/--duration and a max-resume count; test with a fake supervisor; digest per run unchanged."
   },
   {
    "id": "R199",
    "order": 146,
    "phase": "P2",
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
    "done_when": "For each hotspot TU in order, field types with evidence (address + xref) land in headers/PLW.txt, drafts are re-scored with diff_causes.py, and the TU's type-width count and best diffs drop (numbers in the note); byte-identical ninja after each TU."
   },
   {
    "id": "R204",
    "order": 151,
    "phase": "P2",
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
    "done_when": "Each target compiles in TU context (src callers changed only through a normal integration commit), stored via match_db; diff_causes compile count in the note; MATCHes integrated via match_queue_integrate."
   },
   {
    "id": "R210",
    "order": 157,
    "phase": "P2",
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
    "done_when": "Each target has a draft that compiles in TU context (hand fix, or a new rule with a test), stored via match_db; no-draft count in the note; MATCHes integrated via match_queue_integrate."
   },
   {
    "id": "R213",
    "order": 160,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R212"
    ],
    "row": "Matching / automatch",
    "read": [
     "try/reports/permute_db/results.jsonl",
     "tools/match_permute_db.py"
    ],
    "title": "Finish R212: the 28 unrun targets, a second pass on the 2-diff drafts, and load_set's failed build",
    "description": "2026-11-21 R212 was stopped after 67 of 95 targets. Left: 28 targets never run (`match_permute_db.py select --max-diff 20` minus results.jsonl) and a second permuter pass on the 33 it improved (8 are now at 2 diff lines, and R212's MATCHes came from R200's improved drafts). (2026-11-22 R217 update: load_140750/load_set was diagnosed — best-draft misgrouped cases 0x24..0x26 and omitted 0x22, shifting anon_301 .rodata by -8 bytes — fixed and integrated in R217 Batch 1.)",
    "done_when": "One bounded match_permute_db run over those targets; MATCHes integrated via match_queue_integrate; counts and INCLUDE_ASM in the note."
   },
   {
    "id": "R219",
    "order": 166,
    "phase": "P2",
    "size": "XS",
    "status": "Ready",
    "depends": [],
    "row": "Matching tools",
    "read": [
     "tools/match_normalize.py",
     "try/scratch/hswarm_20261121/closer/is_356080__init_univmem.c"
    ],
    "title": "Fix match_normalize R_MIPS_LO16 signed/unsigned addend check blocking is_356080/init_univmem",
    "description": "R217 closer found is_356080/init_univmem emits exact `lui v1, 0x1` (R_MIPS_HI16 mem) + `addiu a0, v1, -17560` (R_MIPS_LO16 mem = 0xBB68), but tucmp reports 2 diff lines (`47976` vs `-17560`) because tools/match_normalize.py line 66 skips addend <= 0xffff.",
    "done_when": "tools/match_normalize.py handles signed/unsigned LO16 addends cleanly with a unit test, and is_356080/init_univmem is verified and integrated (or exact remaining diff documented)."
   },
   {
    "id": "R227",
    "order": 174,
    "phase": "P2",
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
    "done_when": "Cause recorded with addresses for at least two targets; any MATCH integrated with byte-identical ninja; if unsolved, the targets get a parked reason pointing here."
   },
   {
    "id": "R228",
    "order": 175,
    "phase": "P2",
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
    "done_when": "Each target integrated with byte-identical ninja, or parked with the cause recorded."
   },
   {
    "id": "R229",
    "order": 176,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching tools",
    "read": [
     "tools/tucmp.py",
     "tools/match_normalize.py"
    ],
    "title": "tucmp: flag relocation-symbol mismatches instead of scoring them MATCH",
    "description": "R226 run 9: tk_327CD0/tk_eff_mv5 scored tucmp MATCH while reading ffcursor_pos where the target reads ffcursor_pos__173 (0x50 apart); ninja failed with 4 differing bytes at 0x228790/0x2287D4. tucmp normalizes relocation operands, so a draft using the wrong (but same-shaped) symbol passes. Compare the relocation target symbol (and addend) per instruction, or report a separate symbol-mismatch line, so workers see it before staging.",
    "done_when": "tucmp reports the tk_eff_mv5 ffcursor_pos draft as not MATCH; test added; no change to scores of correct drafts."
   },
   {
    "id": "R230",
    "order": 177,
    "phase": "P2",
    "size": "L",
    "status": "Ready",
    "depends": [
     "R226"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-swarm.md",
     ".claude/agents/swarm-matcher.md",
     "try/scratch/swarm_r226_10/results.txt"
    ],
    "title": "Next swarm run: rest of the 21-150 band after R226",
    "description": "After R226 (2026-11-23, 1,032 game INCLUDE_ASM) about 158 targets remain at 21-150 that R226 did not claim, plus the R226 near misses at diff 2-8 listed in try/scratch/swarm_r226_*/results.txt (pet1e/basho_ck 2, st05/st05_0B_move 2, dm23/dm23_move 2, dm20_01_work_move 2, load_tex_dm20 2, ...). Same procedure as R226. Orchestrator rules learned in R226 (docs/matching-swarm.md R226 notes): group sibling families and give a family to the worker that found the recipe; defer TU prep commits until all workers of the run have finished; skip the R227 register-shift cluster and the vms/bat families unless R227 found the cause.",
    "done_when": "Each run integrated with byte-identical ninja and a Runs row in docs/matching-swarm.md; note with totals, tokens per match and stop reason."
   },
   {
    "id": "R222",
    "order": 169,
    "phase": "P2",
    "size": "XS",
    "status": "Ready",
    "depends": [],
    "row": "Matching tools",
    "read": [
     "tools/tucmp.py",
     "tools/automatch.py"
    ],
    "title": "tucmp splice garbles a draft that defines a helper before FN",
    "description": "R218 closer: a draft that defines a static or inline helper ahead of the target function is mangled by automatch.splice_draft as used by tools/tucmp.py, so helper/inline hypotheses can only be tested with --srcfile on an edited TU copy. Make the splice keep extra helper definitions (or reject them with a clear message), with a test.",
    "done_when": "tucmp either scores a draft with a helper correctly or refuses it with a clear message; unit test added; test suite passes."
   },
   {
    "id": "R231",
    "order": 178,
    "phase": "P9",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching tools",
    "read": [
     "docs/matching-swarm.md",
     "tools/match_db.py",
     "tools/match_runs.py"
    ],
    "title": "Swarm run record: runs row with settings, per-worker results and token ledger",
    "description": "Swarm runs leave no row in matching.db runs (0 rows on 2026-11-23), so the dashboard cannot show a swarm run's band, workers, progress, matches or tokens; the ledger lives only in the docs/matching-swarm.md Runs table. Add tools/match_swarm.py (+ test, ownership-row entry) with start|result|finish: start writes a runs row (purpose='swarm', owner = Matching / automatch row owner, settings: run id such as r230b, band, workers, model, targets); result appends one worker RESULT line (target, MATCH/diff/blocked, attempts, prep) to the summary; finish records staged, TU prep commits, integrated count, worker tokens (cache r/w, out), 5-hour window and stop reason. Add the three calls to the orchestrator steps in docs/matching-swarm.md. Land between swarm runs (orchestrator steps change).",
    "done_when": "A swarm run started and finished with the tool has a runs row whose summary matches its docs/matching-swarm.md Runs entry; tests pass."
   },
   {
    "id": "R232",
    "order": 179,
    "phase": "P9",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching tools",
    "read": [
     ".claude/agents/swarm-matcher.md",
     "tools/tucmp.py",
     "tools/matching.py"
    ],
    "title": "Record the TU-context tucmp score as a queue attempt",
    "description": "Swarm workers are told to trust tucmp.py (draft spliced into the TU) over matching.py run (draft compiled alone), but only run's diff reaches matching.db, so dashboard scores and sparklines can show diff 99 for a tucmp MATCH (dm06_id10_move). Record each tucmp result as an attempt (kind='tucmp', target, owner, diff_after, draft sha) inside the worker's existing per-attempt Bash call, e.g. a tucmp --record OWNER TOKEN flag or a matching.py subcommand, so it adds no worker turns. Update the swarm-matcher profile's attempt line. Do not change the profile or matching.py while a swarm run is active (docs/matching-swarm.md precondition 5).",
    "done_when": "A swarm attempt writes a kind='tucmp' attempt row with the tucmp diff; worker turns per attempt unchanged; tests pass."
   },
   {
    "id": "R233",
    "order": 180,
    "phase": "P9",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R231",
     "R232"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_runs.py",
     "tools/match_dashboard_cvs2.py",
     "tools/dashboard-tauri/README.md"
    ],
    "title": "Swarm panel: live worker lanes, run progress and tucmp scores",
    "description": "During a swarm the Overview Now panel shows one card per claimed target (about 20 for 6 workers), and the 5 queued claims per worker look idle or stale (match_runs.workers treats every claimed target as a worker). Add a Swarm panel (Overview while active, history on Runs): group claims by owner prefix swarm-<run>-w<N> into worker lanes (current target = running/latest heartbeat, queued = claimed, done = submitted/blocked with best tucmp diff and attempts), a run progress bar and staged/integrated counts from the R231 runs row, and tucmp sparklines from R232 attempts (fall back to run diffs, labelled). Queued swarm claims must not count as stale workers. Implement in the Python adapter and the native app with parity tests.",
    "done_when": "During a live swarm run both the Python server and the native app show one lane per worker with current/queued/done targets and run progress; cargo and Python dashboard tests pass."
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
   "R174",
   "R175",
   "R176",
   "R177",
   "R178",
   "R179",
   "R18",
   "R181",
   "R182",
   "R183",
   "R184",
   "R185",
   "R186",
   "R187",
   "R188",
   "R19",
   "R191",
   "R192",
   "R193",
   "R194",
   "R195",
   "R197",
   "R198",
   "R20",
   "R200",
   "R201",
   "R202",
   "R203",
   "R205",
   "R206",
   "R207",
   "R208",
   "R209",
   "R21",
   "R211",
   "R212",
   "R214",
   "R215",
   "R216",
   "R217",
   "R218",
   "R22",
   "R220",
   "R221",
   "R223",
   "R224",
   "R225",
   "R226",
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
