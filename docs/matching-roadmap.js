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
    "id": "R60",
    "order": 16,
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
    "id": "R69",
    "order": 67,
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
    "id": "R79",
    "order": 68,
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
    "id": "R15",
    "order": 79,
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
    "id": "R99",
    "order": 86,
    "phase": "P2",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "include/fields/PLW.txt",
     "tools/gen_struct.py"
    ],
    "title": "PLW 0x3C0-0x3D7 per-character scratch as a documented union",
    "description": "0x3C8-0x3CD is used differently per character: pl05_sp30/sp70 and pl20_sp80 s32 at 0x3C8, pl0b appear/spe bytes at 0x3C8/0x3CA, pl0c_sp30/appear s16 at 0x3C8/0x3CA, pl2f_catch_rate/sp004 s32 at 0x3CC, pl1e nage_* bytes at 0x3CD, overlapping existing u8 unk_3C4/3C7/3C9 table indexes. Decide a representation (gen_struct support for a per-character union, or named overlay members per character family) that keeps every existing access type so codegen is unchanged, then add evidence per member.",
    "done_when": "Representation chosen and documented; ninja byte-identical and coverage OK; retry-changed reported; any game MATCHes integrated.",
    "note": "2026-10-30: split from R98."
   },
   {
    "id": "R111",
    "order": 98,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R110"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_ladder.py",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.html",
     "tools/automatch.py",
     "docs/parallel-matching.md"
    ],
    "title": "Auto-match: Integrate matches button for the latest run",
    "description": "Ladder matches are candidates in scratch; integrating them is manual today (copy best draft to try/am/<fn>.c with a backup, append '<fn> <tu> MATCH' to try/am/results.txt, automatch.py apply --only, ninja byte check, coverage --check, commit with before/after INCLUDE_ASM, HISTORY entry). Add a match_ladder.py integrate command and an 'Integrate matches' button on the Auto-match panel, enabled when the latest run has matches not yet in src/. It stages and applies only those functions, commits only when the full ELF is byte-identical and coverage passes (message 'match: Auto-match, +N matched (A -> B INCLUDE_ASM)' plus co-author trailer), records each function as integrated in the run state, and lists functions that failed to apply (e.g. a callee prototype mismatch) for manual follow-up without guessing a fix. Refuses while the Matching / automatch row is claimed by someone else or a run is active; claims and releases the row itself; never pushes.",
    "done_when": "Command + button with tests (fake apply/build: success, partial failure, build failure leaves src unchanged, row claimed refusal, nothing to integrate); one real integration of a ladder MATCH verified byte-identical; guide updated.",
    "note": "2026-10-31: user request."
   },
   {
    "id": "R112",
    "order": 99,
    "phase": "P2",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R111"
    ],
    "row": "Live dashboard",
    "read": [
     "tools/match_ladder.py",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.html",
     "tools/automatch.py",
     "docs/parallel-matching.md"
    ],
    "title": "Auto-match: Commit outstanding matches button across all runs",
    "description": "Second button 'Commit outstanding matches' that gathers every ladder MATCH from all try/ladder/**/state.json runs (CLI and dashboard) whose function is still INCLUDE_ASM in src/, shows the count first, and integrates them in one batch through the R111 path. Skips functions already integrated, library code and functions whose source TU changed since the match without re-scoring them first.",
    "done_when": "Button shows outstanding count and integrates through R111; tests for dedupe across runs, already-integrated skip and re-score of stale drafts; checked in browser.",
    "note": "2026-10-31: user request."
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
   "R98"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
