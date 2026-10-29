// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["matching"] = {
 "name": "Matching roadmap",
 "data": {
  "title": "Matching roadmap",
  "updated": "2026-10-29",
  "baseline": "6,561 INCLUDE_ASM of 11,889",
  "sizes": {
   "XS": "under 1 hour",
   "S": "half a day",
   "M": "1-2 days"
  },
  "columns": [
   "Backlog",
   "Ready",
   "In progress",
   "Blocked",
   "Done"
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
    "id": "R15",
    "order": 16,
    "phase": "P4",
    "title": "Learned routing",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R14",
     "R02"
    ],
    "description": "After a few hundred attempts, route each failure class to the cheapest model that matches it.",
    "done_when": "Routing report from attempts.jsonl; router uses it.",
    "note": "2026-10-28 s92: tools/match_route.py report + match_daemon run --learned-routes built and tested offline on synthetic logs. Real log has 14 claude-haiku rows: no class reaches 20 targets, so no routes yet. Stays open until approved multi-model attempt data exists. 2026-10-28: user parked the capped data run (est. ~$50 haiku+sonnet, 150 targets) to save weekly usage; revisit when attempts accumulate from normal runs."
   },
   {
    "id": "R49",
    "order": 50,
    "phase": "P10",
    "title": "Dashboard: Firefox manual compatibility pass",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R48"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "Run the current read-only dashboard in Firefox with the user. Check polling and disconnected/reconnect behavior, themes, keyboard tab navigation, target inspection/close focus, source-unit text alternative, and desktop/narrow layout. Obtain installation approval if Firefox is not already available.",
    "done_when": "Dated Firefox/version and tested viewport evidence in the guide; failures become specific tickets; offline dashboard tests, backlog and diff checks pass.",
    "note": "2026-10-28: Split from R48. Native app lookup org.mozilla.firefox returned Invalid app. No install performed and no Firefox compatibility claim made."
   },
   {
    "id": "R50",
    "order": 51,
    "phase": "P10",
    "title": "Dashboard: investigate VoiceOver silence and complete spoken pass",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R48"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "Investigate the user-assisted R48 result: VoiceOver switch was on, the user heard setup audio but no subsequent dashboard speech. Establish whether onboarding, focus, audio or dashboard behavior caused it before assigning a cause. With the user, verify spoken tab/control labels, TU selector and function name/address/state, inspection/close focus, and polling without repetitive interruptions. Restore original accessibility settings; get permission before changes.",
    "done_when": "User confirms actual spoken navigation with dated evidence, or a reproducible cause/failure is documented and separately ticketed. Do not substitute AX trees for speech verification; offline dashboard tests, backlog and diff checks pass.",
    "note": "2026-10-28: Split from R48 after actual attempt. Enabled VoiceOver, expanded TU list, used VO Right navigation, opened crt0/func_00100000 and closed to Search; AX labels/focus present. User reported setup audio only. VoiceOver restored off, appearance restored Light. Cause UNVERIFIED; no dashboard screen-reader pass claimed."
   },
   {
    "id": "R51",
    "order": 52,
    "phase": "P10",
    "title": "Dashboard: capture a sustained real active CPU worker",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R48"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "Observe the read-only page while a real CPU-only matching worker is running long enough to cross multiple polls: fresh heartbeat, phase/owner, source/work overlay and text alternative, then idle with final result. Choose an eligible target from existing evidence before requesting a bounded run allowance. Never add artificial sleep or fake queue events and call them a real worker. No model calls or integration without explicit approval.",
    "done_when": "Dated live active and idle browser observations linked to a bounded CPU run, with final queue/process cleanup and source unchanged; tests/backlog/diff checks pass.",
    "note": "2026-10-28: Split from R48. User authorized one CPU-only pass <=60s, now consumed: hr/hr_scr_ok_check scored diff=8 in 1.57s; similarity .667 skipped permuting, shorter than 3s polling so active UI not captured. Existing tier0/heartbeat/phase/run helpers used; integration never invoked, zero models/tokens/$0; submitted phase null, zero active claims. Local log try/r48_cpu_check.log. Further matching work needs fresh authorization."
   },
   {
    "id": "R52",
    "order": 53,
    "phase": "P2",
    "title": "Queue: one-step retry of submitted non-MATCH targets",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/parallel-matching.md",
     "tools/matching.py"
    ],
    "description": "A submitted non-MATCH draft can only return to the queue via `matching.py recover` (rollback handles integrating/verified only; reopen handles rejected only), and the daemon never re-claims submitted targets. Add a documented retry path (e.g. `run --retry-submitted` or a `retry` subcommand) that records history, keeps the best draft as seed, and refuses active/integrating tasks.",
    "done_when": "A CPU-only run followed by a model-tier run on the same target list works without manual recover; history shows the retry; queue tests and manual updated; backlog and diff checks pass.",
    "note": "2026-10-29 s93: found during the daemon efficiency experiment (HISTORY s93; logs try/s93_{cpu,cheap,sonnet}.log)."
   },
   {
    "id": "R53",
    "order": 54,
    "phase": "P2",
    "title": "Daemon: explicit per-target skip reasons",
    "size": "XS",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "docs/parallel-matching.md"
    ],
    "description": "Targets that exist but are already submitted are logged as \"STOP: no available tasks; seed more work\", which reads as an empty queue. Cheap tier skipping a target because the tier-0 diff exceeds the 8-line limit (or no draft) appears only as cheap-skipped with zero tokens. Log a specific reason per target (already submitted/owned, diff N > limit, no draft) in the run log, handoff and attempt record.",
    "done_when": "Each skipped target in a run log and handoff names its reason; daemon tests cover submitted and over-limit cases; backlog and diff checks pass.",
    "note": "2026-10-29 s93: found during the daemon efficiency experiment (HISTORY s93; logs try/s93_{cpu,cheap,sonnet}.log)."
   },
   {
    "id": "R54",
    "order": 55,
    "phase": "P9",
    "title": "Dashboard: stale data while header says Live",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "After a 127 s Sonnet daemon run the page showed \"Live\" with \"Data from 10:47:10 (3 min 51 s ago)\", missing the run, its spend and the new match, until a manual reload. The browser pane may have been hidden and its timers throttled (UNVERIFIED). Reproduce, find the cause, and make the header state honest (e.g. switch to stale/paused when the data age exceeds a threshold, refresh on visibility change).",
    "done_when": "Cause documented with evidence; header never claims Live for data older than the stated threshold; refresh on tab return verified; dashboard tests, backlog and diff checks pass.",
    "note": "2026-10-29 s93: found during the daemon efficiency experiment (HISTORY s93; logs try/s93_{cpu,cheap,sonnet}.log). 2026-10-29 s94: a fresh navigation (not a hidden pane) first painted a snapshot 21 min old marked Live, then refreshed within ~8 s; points at an initial cached snapshot, cause still UNVERIFIED."
   },
   {
    "id": "R55",
    "order": 56,
    "phase": "P8",
    "title": "Dashboard: run and match totals, not last target/attempt",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "\"Last recorded daemon run\" showed 1 target, 0 candidate matches, $0.0359 for a 6-target run that made 1 match for $0.235 (last target only). Recent matches showed the match cost as $0.0234 (final attempt) while the target cost $0.058 over two attempts. Aggregate by run and by target so spend is not understated.",
    "done_when": "For the s93 run the page shows 6 targets, 1 match, $0.235, and $0.058 for pl00/cmd_sp_syoryu_ck; adapter/contract tests cover multi-target runs; backlog and diff checks pass.",
    "note": "2026-10-29 s93: found during the daemon efficiency experiment (HISTORY s93; logs try/s93_{cpu,cheap,sonnet}.log)."
   },
   {
    "id": "R56",
    "order": 57,
    "phase": "P6",
    "title": "Batch: same-TU MATCH rejected by tucmp gate after sibling integration",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/tucmp.py",
     "docs/parallel-matching.md"
    ],
    "description": "s94 pool: pl01/cmd_sippu_ck scored function MATCH (codex) but tools/tucmp.py pl01 cmd_sippu_ck --base 9f5277e exited 1 during batch integration, while pl01/cmd_abise_ck from the same batch integrated (4f55316). Queue left it `submitted MATCH`. Establish whether checking against the run base instead of the updated TU (or a declaration clash between the two drafts) causes this, and fix so same-TU MATCHes in one batch integrate.",
    "done_when": "cmd_sippu_ck either integrates or has a documented non-tool reason; regression test with two same-TU MATCHes in one batch; full build byte-identical; backlog and diff checks pass.",
    "note": "2026-10-29 s94: log try/s94_pool.log; draft retained under try/daemon-0xdcmdog/0/."
   },
   {
    "id": "R57",
    "order": 58,
    "phase": "P1",
    "title": "Token reporting: separate cached input and measure integrated-match efficiency",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/match_telemetry.py",
     "docs/parallel-matching.md"
    ],
    "description": "s94 Codex used 318434 total input tokens including 237312 cache reads (81122 excluding cache reads), versus Sonnet 41855 including 3721 cache reads (38134 excluding cache reads). Surface total input, cache reads, input excluding cache reads, output, calls and per-integrated-match metrics by backend/run. Keep function MATCH and integrated MATCH distinct; unknown cache fields must remain unknown. Coordinate dashboard presentation with R55. Do not equate cache-excluded tokens with billed cost or ChatGPT plan allowance.",
    "done_when": "Offline regression using s94 or equivalent fixtures reproduces these totals without double-counting submission summaries; zero integrated matches and missing usage handled; report labels explain accounting limits; relevant tests and backlog checks pass.",
    "note": "2026-10-29: Requested after s94 Codex/Sonnet token-usage review. Creating this ticket does not start model calls or matching runs."
   },
   {
    "id": "R58",
    "order": 59,
    "phase": "P2",
    "title": "Codex: benchmark minimal CLI configuration on frozen targets",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R57"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/match_telemetry.py",
     "docs/parallel-matching.md"
    ],
    "description": "Inspect effective matching CLI configuration and remove unnecessary MCP servers, optional features and injected instructions in an isolated matching profile while preserving sandbox protections. Both current backends already run outside the repo; do not attribute overhead to project-history reads without evidence. Compare baseline and minimal profiles on the same frozen targets, drafts, model, low reasoning effort and attempt limits; preserve raw usage and effective model identity. Prepare offline first; obtain an explicit bounded run allowance before live calls.",
    "done_when": "Documented reproducible baseline/minimal commands and effective configuration; bounded comparison reports cache metrics, latency and function/integrated match rates with limitations. Adopt only demonstrated improvements, or record a measured no-benefit result; configuration and tests pass.",
    "note": "2026-10-29: Requested after s94 Codex/Sonnet token-usage review. Creating this ticket does not start model calls or matching runs."
   },
   {
    "id": "R59",
    "order": 60,
    "phase": "P6",
    "title": "Matching: prototype small related-target batches to amortize prompt overhead",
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
     "docs/parallel-matching.md"
    ],
    "description": "Assess and extend existing R20 batching rather than creating a duplicate batching path. Prototype several related functions per model request, with per-target output parsing, attempt budgets, compiler scoring, ownership and independent integration gates. Include same-TU handling and R56 findings. Compare with single-target requests on a frozen set under an explicitly approved bounded live allowance; no production rollout until measured.",
    "done_when": "Offline tests cover malformed/partial batch replies, target isolation and per-target budgets; bounded comparison reports total/cache-excluded tokens per integrated match, latency and match yield. Full byte-equality gate remains required for integration; document adoption decision.",
    "note": "2026-10-29: Requested after s94 Codex/Sonnet token-usage review. Creating this ticket does not start model calls or matching runs."
   },
   {
    "id": "R60",
    "order": 61,
    "phase": "P2",
    "title": "Matching: evaluate a minimal direct OpenAI API backend",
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
     "docs/parallel-matching.md"
    ],
    "description": "Prototype an opt-in direct API backend with only matching instructions and necessary task context, avoiding general CLI agent overhead. Preserve compiler feedback, low reasoning where supported, stop conditions and usage accounting; support explicit model, credential handling and enforceable dispatch/spend controls consistent with R18. API billing is separate from ChatGPT-plan CLI usage. Prepare offline with mocked responses; live calls require configured credentials and an explicit bounded dollar allowance. Compare the same frozen targets and drafts with the CLI before proposing adoption.",
    "done_when": "Offline adapter, usage/error/budget tests pass; secrets never logged; approved comparison reports actual API cost, caching, latency and integrated-match yield, with exact model identity and any model mismatch disclosed. Document measured recommendation without automatic backend migration.",
    "note": "2026-10-29: Requested after s94 Codex/Sonnet token-usage review. Creating this ticket does not start model calls or matching runs."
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
   "R11",
   "R12",
   "R13",
   "R14",
   "R16",
   "R17",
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
   "R48"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
