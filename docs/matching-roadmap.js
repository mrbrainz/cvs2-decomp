// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["matching"] = {
 "name": "Matching roadmap",
 "data": {
  "title": "Matching roadmap",
  "updated": "2026-10-30",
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
    "id": "R15",
    "order": 16,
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
    "id": "R60",
    "order": 61,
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
     "docs/matching-openai-api.md",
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
    "order": 62,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R58"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-codex-benchmark.md",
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
    "id": "R66",
    "order": 65,
    "phase": "P2",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R64"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/parallel-matching.md",
     "tools/matching.py"
    ],
    "title": "Family-ordered daemon campaign (cheap tier -> strong tier)",
    "description": "After systemic fixes from R64, run bounded daemon campaigns ordered by function family and size with R21 family context, R16 stop conditions and R17 gate. Needs explicit user spend/call budget.",
    "done_when": "Approved bounded run completes; matches/$ and matches/token reported per tier; INCLUDE_ASM drops.",
    "note": "2026-10-29 s97: added from decomp next-steps options review."
   },
   {
    "id": "R67",
    "order": 66,
    "phase": "P2",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R64"
    ],
    "row": "Matching / automatch",
    "read": [
     "include/fields/PLW.txt",
     "tools/plw_fields.py",
     "tools/gen_struct.py"
    ],
    "title": "PLW/struct field completion to cut M2C_FIELD diffs",
    "description": "Name/type fields that R64 shows cause most field-related diffs; each field needs address+xref evidence. Re-run affected drafts.",
    "done_when": "Field count with evidence increases; re-run of affected drafts reports recovered matches; ninja OK.",
    "note": "2026-10-29 s97: added from decomp next-steps options review."
   },
   {
    "id": "R68",
    "order": 67,
    "phase": "P2",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R64"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/permute_batch.py",
     "tools/permute.py"
    ],
    "title": "Overnight permuter on 1-10 instruction near-misses",
    "description": "Feed the smallest-diff drafts from R64 to permute_batch in background with time caps; splice hits.",
    "done_when": "Run log summarised; hits integrated with byte-identical build.",
    "note": "2026-10-29 s97: added from decomp next-steps options review. 2026-10-29 s97: pilot on 24 game near-misses at 600 s each: 0 hits."
   },
   {
    "id": "R69",
    "order": 68,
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
    "id": "R73",
    "order": 72,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/permute_batch.py",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.md",
     "try/matching/attempts.jsonl"
    ],
    "title": "Dashboard: show permuter (permute_batch) runs",
    "description": "permute_batch.py writes only try/perm/*.txt, so CPU permuter runs are invisible on the dashboard. Append one attempts.jsonl row per function (tier=permuter, model=none, cost 0, diff before/after, wall_s, run_id) under the existing log lock, and show active/finished permuter runs in Workers and runs. Touches Live dashboard files too: claim both rows.",
    "done_when": "A permute_batch run appears live on the dashboard with per-function results; adapter/contract tests cover permuter rows; spend totals unchanged.",
    "note": "2026-10-29 s97: requested by user while the s97 permuter ran alongside the twin sweep."
   },
   {
    "id": "R76",
    "order": 75,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/test_match_daemon.py"
    ],
    "title": "Daemon: surface CLI API errors instead of 'no c block'",
    "description": "s97: Claude CLI 2.1.236 rejected claude-opus-5-5 (is_error true, terminal_reason api_error); daemon logged 24 attempts as rejected 'no ```c block' with zero tokens. Treat is_error / empty modelUsage as a backend error that stops the run (or skips the backend) and logs the message.",
    "done_when": "Test with a fake CLI returning is_error: run stops with the API error text; attempts.jsonl marks it as an error, not a rejected draft.",
    "note": "2026-10-29 s97: found while integrating s97 twin and R74 MATCHes."
   },
   {
    "id": "R79",
    "order": 79,
    "phase": "P6",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R78"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-near-miss.md",
     "docs/parallel-matching.md"
    ],
    "title": "Three unresolved retained source and ABI near misses",
    "description": "Remaining R78 targets: cs_2DACE0/CS_PauseMove040, em_184520/read012, ge/restore_groove_work2. Use retained queue manifests and s107 hypothesis logs; reconstruct caller ABI before integration. read012 and restore_groove_work2 retain v0/v1 constant differences; CS_PauseMove040 retains mask register/order differences plus a no-argument TU caller. No new inference/API spending, library work or broad permutation authorized.",
    "done_when": "Focused compiler/source evidence resolves or explains remaining differences; any integrations pass full-TU rescoring, executable byte equality and coverage.",
    "note": "2026-10-29 s107: Recorded unresolved bounded-milestone outcomes; no follow-up run started."
   },
   {
    "id": "R86",
    "order": 86,
    "phase": "P1",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/match_results.py",
     "tools/match_runs.py",
     "try/matching/attempts.jsonl"
    ],
    "title": "Local Qwen: freeze a baseline and measure useful progress",
    "description": "Create a reproducible comparison harness from the 2026-10-30 session 246aa9f1ab324701a5db719ecb0e4568 (100 targets, 199 calls, one integrated match). Freeze source revision, input hashes and exact seed drafts before any replay; report missing evidence instead of substituting current drafts. Include successes, near misses and difficult targets, with selection disclosed. Distinguish per-proposal score from retained best score; unchanged scores do not prove duplicate C. Attribute CPU-only and model-assisted matches separately. Prepare offline; a live comparison needs an explicit bounded local target/call/time allowance.",
    "done_when": "Offline fixtures reproduce session target/call/integrated totals; report separates exact function matches, integrated matches, strict improvements, unchanged/worse scores, compile failures, rejected replies, errors and skipped targets. Paired arms use identical frozen inputs and disclose model/options/context changes, calls, tokens, compiler time and wall time; no live calls merely to complete preparation.",
    "origin": "2026-10-30 user: improve the local Qwen hit rate through the one-click matching workflow.",
    "note": "Proposal only; no implementation, model calls, model downloads or matching campaign started."
   },
   {
    "id": "R87",
    "order": 87,
    "phase": "P3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R04",
     "R25"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_bundle.py",
     "tools/automatch.py",
     "tools/match_twins.py",
     "tools/test_automatch.py",
     "docs/matching-lessons.md"
    ],
    "title": "Local Qwen: supply verified ABI and complete family context",
    "description": "Extend the existing bundle, which already includes self-contained externs and matched exact twins/look-alikes, with relevant authoritative callee declarations, narrow argument types, relevant struct definitions and a bounded matched family example when available. Reuse existing declaration/twin discovery. Cite source paths/symbols; expose conflicts or unknown signatures rather than inventing prototypes. Prioritize complete target asm, draft and compiler diff; optional evidence must fit an explicit context budget. Replace silent partial asm/example slicing with an explicit eligibility/fallback reason. Keep the richer bundle opt-in until measured.",
    "done_when": "Fixtures cover ef_gr_set three-argument evidence, narrow signed/unsigned types, conflicting declarations, absent examples and oversized functions. No partial function example or silent required-evidence truncation; bundle records evidence provenance and omission reasons. Existing bundle consumers remain compatible; paired harness can select baseline/richer context without editing source or headers.",
    "origin": "2026-10-30 user: improve the local Qwen hit rate through the one-click matching workflow.",
    "note": "Proposal only; no implementation, model calls, model downloads or matching campaign started."
   },
   {
    "id": "R88",
    "order": 88,
    "phase": "P3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R16"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/test_match_daemon.py",
     "tools/match_bundle.py",
     "docs/parallel-matching.md"
    ],
    "title": "Local Qwen: retry on progress and avoid repeated proposals",
    "description": "Add an opt-in per-target policy: one initial proposal, additional calls only after strict retained-best improvement or one concrete new evidence-backed repair hypothesis, within hard attempts/call/time caps. Preserve current best-draft feedback; detect repeated normalized candidate C separately from unchanged scores. Log retry/stop reasons and park without re-asking unchanged inputs on a later click unless source, seed, context/policy version or explicit retry reason changes. Reuse existing stop/parking facilities; apply this policy only to the local preset initially.",
    "done_when": "Fake-backend tests cover improved/unchanged/worse/compile-failed/duplicate replies, retry hypothesis allowance, global and per-target cap precedence, and interruption. No non-improving loop or silent re-dispatch of a parked fingerprint; best candidate retained; explicit retry is bounded and auditable. Baseline policy stays available for paired comparison.",
    "origin": "2026-10-30 user: improve the local Qwen hit rate through the one-click matching workflow.",
    "note": "Proposal only; no implementation, model calls, model downloads or matching campaign started."
   },
   {
    "id": "R89",
    "order": 89,
    "phase": "P3",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R09",
     "R62"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/automatch_variants.py",
     "tools/permute_batch.py",
     "tools/match_worker.py",
     "tools/tucmp.py",
     "docs/matching-near-miss.md"
    ],
    "title": "Local Qwen: repair the retained best near miss with bounded CPU variants",
    "description": "Fix the gap where the deferred CPU pass restarts from the CPU draft instead of the best model/queue draft. Accept an explicit retained-best input and preserve every strict improvement, including nonzero results. Classify near misses using instruction-count-normalized similarity plus diff evidence, not raw diff alone; run only applicable existing ABI, signedness, branch-shape or allocation variants. Reuse existing variant/permuter tools with per-target and whole-run CPU limits; no blind broad sweep (R68 pilot yielded zero hits). ABI repairs need authoritative declarations/caller evidence; shared-header changes remain coordinator work. R68 remains the separate manual campaign.",
    "done_when": "Tests prove the deferred stage receives the actual best draft and cannot regress it; nonzero improvements survive submission; zero-score candidates still pass normal worker/TU/integration gates. Missing or ambiguous ABI evidence parks with a reason. Caps/stop work during CPU work; report variant attempts, before/after scores, timing and attribution. Scratch fixtures cover retained Qwen near misses without new inference.",
    "origin": "2026-10-30 user: improve the local Qwen hit rate through the one-click matching workflow.",
    "note": "Proposal only; no implementation, model calls, model downloads or matching campaign started."
   },
   {
    "id": "R90",
    "order": 90,
    "phase": "P8",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R85",
     "R87",
     "R88",
     "R89"
    ],
    "row": "Live dashboard + Matching / automatch",
    "read": [
     "tools/match_dashboard_cvs2.py",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "docs/matching-dashboard.md",
     "tools/match_daemon.py",
     "tools/matching.py"
    ],
    "title": "Dashboard: one-click local match pipeline",
    "description": "Add an opt-in Local smart pass preset: select eligible game targets, prepare missing fresh seeds, run existing cheap preflight, dispatch local Qwen with richer context/progress retries, repair retained near misses, and submit/integrate through current gates. One Run starts all stages within displayed target/model-call/elapsed/CPU limits. Prefer fresh or changed inputs and exclude unchanged parked fingerprints; preserve Near/Value/TU choices. Show the resolved plan and limits beside Run; advanced controls retain the baseline mode. Model remains installed local 14B, concurrency one, no cloud fallback. Reuse owner/token/lock/eligibility/stop behavior and explicit commit checkbox; seeding or launch failures must not reset to misleading Ready.",
    "done_when": "Page acceptance with fake backend covers unseeded-to-finished in one click, CPU-only hit, progress retry, retained-best repair, no-match parking, budget stop, launch error and restart/stop cleanup. No foreign/blocked/library claims or unrequested commits; normal TU/full executable byte equality/coverage gates remain mandatory for integration. Document preset defaults and full plan/skip reasons; no live campaign needed for implementation acceptance.",
    "origin": "2026-10-30 user: improve the local Qwen hit rate through the one-click matching workflow.",
    "note": "Proposal only; no implementation, model calls, model downloads or matching campaign started."
   },
   {
    "id": "R91",
    "order": 91,
    "phase": "P8",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R86",
     "R90"
    ],
    "row": "Live dashboard + Matching / automatch",
    "read": [
     "tools/match_dashboard_cvs2.py",
     "tools/match_runs.py",
     "tools/match_results.py",
     "docs/matching-dashboard.html",
     "docs/matching-dashboard.md"
    ],
    "title": "Dashboard: explain local yield and validate the smart preset",
    "description": "Show a durable per-run funnel: selected/seeded/skipped, CPU matches, model calls and strict improvements, repair matches, exact candidates, integrations, parked targets and failures. Persist the run summary across dashboard restarts and do not infer totals from the last 64 KiB of daemon output. Show closest retained candidates with provenance and specific stop reasons. Use R86 for a frozen baseline-versus-smart paired comparison under an explicitly approved local target/call/time cap; compare integrated matches/hour and calls/match as well as hit rate, without counting easier selection as solver improvement.",
    "done_when": "Fixtures reconcile dashboard totals with authoritative run-scoped records for >64 KiB logs, interrupted and resumed runs, CPU-only results and integration failures. Report identifies each arm's model/policy/options, identical inputs, actual budgets and limitations. Smart remains opt-in if comparison is unrun or inconclusive; a recommendation to promote defaults requires measured evidence. No cloud spending or model installation implied.",
    "origin": "2026-10-30 user: improve the local Qwen hit rate through the one-click matching workflow.",
    "note": "Proposal only; no implementation, model calls, model downloads or matching campaign started."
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
   "R70",
   "R71",
   "R72",
   "R74",
   "R75",
   "R77",
   "R78",
   "R80",
   "R81",
   "R82",
   "R83",
   "R84",
   "R85"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
