// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["tech-debt"] = {
 "name": "Tech debt",
 "data": {
  "title": "Tech debt register",
  "updated": "2026-10-29",
  "baseline": "73 done of 94",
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
    "id": "B1",
    "name": "Compute/token efficiency"
   },
   {
    "id": "B2",
    "name": "Matching tools"
   },
   {
    "id": "B3",
    "name": "Dashboard and backlog"
   },
   {
    "id": "B4",
    "name": "Port and recomp"
   },
   {
    "id": "B5",
    "name": "Data and asset tools"
   }
  ],
  "activities": [
   {
    "id": "TD-113",
    "order": 113,
    "phase": "B4",
    "size": "XS",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "tools/library.py",
     "port/tools/game_tus.py",
     "tools/candidates.py"
    ],
    "title": "port/tools/game_tus.py still calls the candidates.LIB alias instead of tools/library.py",
    "description": "config/library_tus.txt became the one game/library list on 2026-12-01 (tools/library.py, dashboard core/src/library.rs). tools/candidates.py keeps LIB only as an alias for port/tools/game_tus.py, whose row (Port / Game slice / build) was claimed by P175 at the time. Switch game_tus.py to library.is_library_tu and drop the alias from candidates.py.",
    "done_when": "git grep candidates.LIB finds only HISTORY/archive lines; tools/candidates.py has no LIB; make -C port slicetest and python3 tools/test_library.py pass.",
    "note": "2026-12-06 (P203): tools/recomp_boot_coverage.py part dropped (file removed in P202).",
    "origin": "Library single source 2026-12-01."
   },
   {
    "id": "TD-114",
    "order": 114,
    "phase": "B4",
    "size": "XS",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/Makefile paritytest",
     "port/tools/parity_check.sh"
    ],
    "title": "paritytest passes frame 701 on a stale screenshot and fails in a clean folder",
    "description": "PARITY_FLIPS asks for a shot of flip 701, but the slice stops at the title entry in frame 701 before the flip, so none is written. try/scratch/p130/wasm/shot_0701.ppm is from 2026-11-28, and parity_check.sh compares that (allow-listed). With a new WASM_BOOT folder paritytest fails with 'frame 701: no native shot'; everything else is equal.",
    "done_when": "paritytest removes old shots, RAM dumps and traces before its run, and passes in an empty WASM_BOOT folder and in the default one.",
    "origin": "P205 fix 2026-12-06: paritytest run with its own WASM_BOOT."
   },
   {
    "id": "TD-101",
    "order": 101,
    "phase": "B3",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Match: Live dashboard",
    "read": [
     "tools/dashboard-tauri/README.md",
     "docs/matching-dashboard.md",
     "tools/dashboard-tauri/helpers/control_helper.py",
     "tools/dashboard-tauri/golden.py",
     "Matching Dashboard.command"
    ],
    "title": "Decommission the legacy Python dashboard server",
    "description": "The native Rust dashboard (tools/dashboard-tauri, R148-R152) serves every route the page uses, so tools/match_dashboard.py (HTTP server, launcher lifecycle) can go. It cannot simply be deleted: (1) helpers/control_helper.py and golden.py import match_dashboard_cvs2 (Cvs2Adapter target selection, local_plan, ladder_targets, funnel) and match_dashboard_contract/_json; move that selection and snapshot logic into neutral modules (e.g. tools/match_select.py) and keep a Python reference only as a test oracle if parity tests still need it; (2) tests importing match_dashboard (test_hand_matches, test_match_progress, test_match_runs, test_match_resilience, test_match_daemon, test_match_local, test_match_ladder_integrate, test_match_dashboard*) need porting or removal; (3) Matching Dashboard.command falls back to Python and --stop/--status/--snapshot/--contract need native equivalents (or documented removal) and a Windows/Linux launch story; (4) the legacy /api/ladder/* and /api/local-run/* aliases disappear with it; (5) docs/matching-dashboard.md, parallel-matching.md and CONTEXT.md ownership rows stop naming the Python server. Do not start until the .app has been used for real matching runs (Windows/Linux bundles and CI are still UNVERIFIED).",
    "done_when": "No tools/ module imports match_dashboard; the launcher, docs and CONTEXT.md rows name only the native app; --stop/--status/--snapshot/--contract have native equivalents or are documented as removed; cargo test and the Python suite pass; one real pipeline run (plan, start, stop, integrate) done through the .app.",
    "category": "Dashboard and backlog",
    "origin": "User request 2026-11-04 after R148-R152: native app now replaces the Python server"
   },
   {
    "id": "TD-102",
    "order": 102,
    "phase": "B3",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/test_match_daemon.py",
     "tools/match_daemon.py"
    ],
    "title": "Fix 7 failing test_match_daemon tests (pre-existing on main)",
    "description": "2026-11-20: python3 tools/test_match_daemon.py on main (78e25400, before R182) gives 2 failures + 5 errors: CheapTierTest early_match_stops_and_records_success and three_calls_retry_best_and_log_each_call, StopTest flush_batch_commits_verified_once, StrongTierTest four_no_progress_calls_shared_across_tiers and progress_resets_streak_and_rejections_count (errors); HandoffTest attempt_usage_survives_scoring_failure_and_transport_unknown and LessonsTest curated_lessons_fit_budget_and_are_in_stable_prefix (failures). Find whether the daemon or the tests drifted and fix whichever is wrong.",
    "done_when": "test_match_daemon.py passes on main with no skipped cases added; the cause of each failure is named in the note.",
    "category": "Matching",
    "origin": "Found while verifying R182 (2026-11-20)"
   },
   {
    "id": "TD-103",
    "order": 103,
    "phase": "B3",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/LIVE_ARGS_REVIEW.md (P65 section)",
     "port/tools/live_args.py",
     "port/tests/slice_dm.c"
    ],
    "title": "Native build: last 3 TUs (ge, mc, pl15) and slicetest expectations after recent dm matches",
    "description": "2026-11-23 (P65): `make -C port nativeall` is 567/570 after the live_args native-copy passes. Remaining are real type conflicts MWCC accepts: ge.c op_argb_tbl declared with two function-local `struct ge_vec4` types (676/838); mc.c msg_no `extern s32` at 966 vs `extern u8` at 1000; pl15.c 1355 assigns the result of pl_char_move, which plw.h declares void (shared header, coordinator row). `make -C port slicetest` builds again but aborts at the Vib_req hole: matched dm.c calls Vib_req on paths whose allowed-hole lists in port/tests/slice_dm.c predate those matches.",
    "done_when": "nativeall 570/570 without guessing a type (evidence for msg_no width and pl_char_move's return recorded), and slicetest passes with its hole lists updated to the current matched dm.c call order.",
    "origin": "2026-11-23 P65 native boot prerequisites"
   },
   {
    "id": "TD-104",
    "order": 104,
    "phase": "B2",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Match: Matching tools",
    "read": [
     "tools/draft_gate.py (strip_tu_duplicates)",
     "tools/match_queue_integrate.py (verify_target)",
     "tools/matching.py (recover)"
    ],
    "title": "Stage drops the splice marker with TU-duplicate declarations; recover cannot return ownerless blocked tasks",
    "description": "Found in D27 (2026-11-24). (1) draft_gate.strip_tu_duplicates, called by match_queue_integrate.verify_target when a draft repeats a TU typedef, also removed the draft's leading `/* splice: unprototyped */` marker (automatch.SPLICE_UNPROTO) and include lines, so pls29/type03_pos_set (tucmp MATCH) staged as `compile` (TU declaration `type03_pos_set()` vs the PLW * definition); worked around by dropping the duplicate V3f typedef from the draft by hand. (2) matching.py recover requires --expected-owner and compares it to the task owner, so a blocked task whose owner is None (6 D27 targets after unpark) can never be recovered; match_swarm.py claim reports `owner changed`; the D27 orchestrator applied recover's state change directly with a history entry.",
    "done_when": "strip_tu_duplicates keeps the splice marker (unit test with a marker + duplicate typedef draft that still compiles in tucmp); matching.py recover accepts an ownerless blocked task (e.g. --expected-owner none) with a unit test; match_swarm.py claim recovers such tasks.",
    "category": "Correctness",
    "origin": "2026-11-24 D27 closeout"
   },
   {
    "id": "TD-105",
    "order": 105,
    "phase": "B2",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Match: Matching tools",
    "read": [
     "tools/tucmp.py",
     "tools/draft_gate.py",
     "try/scratch/d26_seeded/cand/em_184520__eye_mekuri_ck/f677b276c2.c"
    ],
    "title": "tucmp and stage accept drafts whose declarations clash with the TU; ninja then fails",
    "description": "D26 run 6 (2026-11-24): em_184520/eye_mekuri_ck draft (extern s32 eye_routine_ck(); u8 eye_mekuri_ck(PLW *)) scored MATCH in tucmp and staged, but the TU has static s32 eye_routine_ck(void *) and s32 eye_mekuri_ck(void *), and the integration ninja failed. With the TU's signatures it matched and integrated (af718b12). The gate should reject a draft prototype or definition signature that differs from the TU's before integration.",
    "done_when": "draft_gate or stage rejects that draft with a named conflict; regression test added.",
    "origin": "2026-11-24 D26 run 6"
   },
   {
    "id": "TD-107",
    "order": 107,
    "phase": "B2",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Match: Matching tools",
    "read": [
     "tools/strip_c_data.py",
     "asm/data/body.rodata.s (anon_1534 cut)"
    ],
    "title": "strip_c_data on already-stripped asm/data leaves .space padding relative to the previous cut",
    "description": "2026-11-24 (body/edit_player_set, 36a1a235): adding anon_1534 to config/c_data.txt and running strip_c_data.py on asm/data that already had anon_1255 cut kept `.space (-((. - .Lafter_anon_1255) + 3981504)) & 15` inside the new .rodata.after_anon_1534 section, so the cross-section expression padded 4 bytes and the ELF grew by 0x10. Hand-fixed to `.Lafter_anon_1534 + 0x3CC104`. A fresh splat split is correct (the .align lines are converted in one pass); only incremental runs, which configure.py does not repeat, break. strip_c_data should rewrite earlier .space padding lines that fall after a new cut, or the workflow should re-split.",
    "done_when": "An incremental strip of a second table in one asm/data file gives the same file as a one-pass strip; regression test added.",
    "category": "Correctness",
    "origin": "2026-11-24 D29 leftovers"
   },
   {
    "id": "TD-109",
    "order": 109,
    "phase": "B2",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Match: Matching tools",
    "read": [
     "tools/match_daemon.py _tier0",
     "tools/match_ladder.py tier_t0",
     "try/am/"
    ],
    "title": "Ladder tier 0 reuses try/am drafts, so automatch fixes never reach targets that already have one",
    "description": "D16: _tier0 runs automatch only when try/am/<fn>.c is missing, then scores that file in isolation (match_bundle.diff, not tucmp). After the automatch context fixes (021205b3) the ladder still scored the Oct 31 esel drafts, and its 'improved' counts compare isolated scores with TU-context best_diff. D16 regenerated into try/scratch/d16/am_all and stored the TU-scored wins in matching.db by hand (try/scratch/d16/store_all.py); try/am still holds the old drafts.",
    "done_when": "A tier-0 rerun regenerates a draft when the automatch pipeline or TU context changed (or on a flag), scores it in TU context and keeps the better of old and new; test added.",
    "category": "Correctness",
    "origin": "2026-11-25 D16"
   },
   {
    "id": "TD-110",
    "order": 110,
    "phase": "B2",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Match: Matching tools",
    "read": [
     "tools/tucmp.py",
     "tools/diff_causes.py"
    ],
    "title": "tucmp reports a compile failure under parallel load for a draft that compiles",
    "description": "D16 sweep (6 jobs plus hand tucmp runs): dm09_16F640/dm09_02_0000 scored as not compiling, so the sweep overwrote its diff-10 draft with a diff-113 one; scored alone it was 10 again (restored). Scorers that replace a stored draft after a failed score (store, rescore --apply) should retry a compile failure once, alone, before trusting it.",
    "done_when": "A failed compile is retried before a stored draft is replaced; regression test with a flaky compile stub.",
    "category": "Correctness",
    "origin": "2026-11-25 D16"
   },
   {
    "id": "TD-115",
    "order": 115,
    "phase": "B4",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/mode_sweep.sh",
     "port/tools/parity_allow.txt",
     "docs/native-port.md \"Native picture acceptance\""
    ],
    "title": "mode_sweep passes a crashed run and the mode baselines hold no mode picture",
    "description": "With PARITY_STRICT=1 the sweep exits 0 when the native run traps: the load-latency allow rules (trace *@N-) also accept the rows the run lacks, and the native exit status is only printed (survival, P213). Also last.png of all ten modes/* baselines is one and the same boot frame (flip 150): the probe saved the first non-black frame, so no mode screen has a reference and the sweep compares none.",
    "done_when": "A sweep run that does not reach its stop flip with 0 holes fails. The modes have reference pictures recorded from the native build (parity_baseline.py record-native) and the sweep compares them, or last.png is dropped from the entries and the docs.",
    "origin": "P154 (2026-12-06)."
   }
  ],
  "completed_ids": [
   "TD-001",
   "TD-002",
   "TD-003",
   "TD-004",
   "TD-005",
   "TD-006",
   "TD-007",
   "TD-008",
   "TD-009",
   "TD-010",
   "TD-011",
   "TD-012",
   "TD-013",
   "TD-014",
   "TD-015",
   "TD-016",
   "TD-017",
   "TD-018",
   "TD-019",
   "TD-020",
   "TD-021",
   "TD-022",
   "TD-023",
   "TD-024",
   "TD-025",
   "TD-026",
   "TD-027",
   "TD-028",
   "TD-029",
   "TD-030",
   "TD-031",
   "TD-032",
   "TD-033",
   "TD-034",
   "TD-035",
   "TD-036",
   "TD-037",
   "TD-038",
   "TD-039",
   "TD-040",
   "TD-041",
   "TD-042",
   "TD-043",
   "TD-044",
   "TD-045",
   "TD-046",
   "TD-047",
   "TD-048",
   "TD-049",
   "TD-050",
   "TD-051",
   "TD-052",
   "TD-053",
   "TD-054",
   "TD-055",
   "TD-056",
   "TD-057",
   "TD-058",
   "TD-059",
   "TD-060",
   "TD-061",
   "TD-062",
   "TD-063",
   "TD-064",
   "TD-065",
   "TD-066",
   "TD-067",
   "TD-068",
   "TD-069",
   "TD-070",
   "TD-071",
   "TD-072",
   "TD-073",
   "TD-074",
   "TD-075",
   "TD-076",
   "TD-077",
   "TD-078",
   "TD-079",
   "TD-080",
   "TD-081",
   "TD-082",
   "TD-083",
   "TD-084",
   "TD-085",
   "TD-086",
   "TD-087",
   "TD-088",
   "TD-089",
   "TD-090",
   "TD-091",
   "TD-092",
   "TD-093",
   "TD-094",
   "TD-095",
   "TD-096",
   "TD-097",
   "TD-098",
   "TD-099",
   "TD-100",
   "TD-106",
   "TD-108",
   "TD-111",
   "TD-112"
  ]
 },
 "archive": "archive/tech-debt-done.js"
};
