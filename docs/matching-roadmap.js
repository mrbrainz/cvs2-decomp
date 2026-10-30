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
    "id": "R68",
    "order": 65,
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
    "id": "R104",
    "order": 91,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.html",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.md"
    ],
    "title": "Dashboard: plain-language labels for the ladder panel and page text",
    "description": "User review 2026-10-30: the ladder panel reads like a changelog. Rename 'Matching ladder (R102)' to 'Auto-match' with a one-line subtitle (tries free CPU fixes first, then optionally asks Codex to finish the closest ones); move the tier list into a 'How it works' disclosure. Column headers t0-t5/Gate become Draft, Twin copy, Auto-fix, Shuffle, Codex, Re-fix, Best, Next step. Next step values in plain words (Ready for Codex, Too far off for Codex, Parked, Matched). Remove ticket numbers from all user-facing text (e.g. '(R55 session id ...)' -> '(grouped by session)', 'from R29 onwards' -> 'Older runs have no run id') and rewrite the long help paragraph as 3-4 short bullets. Ticket references stay in docs/matching-dashboard.md and commits only.",
    "done_when": "No R-number in rendered page text (test); new labels shown; dashboard suites pass; checked in browser.",
    "note": "2026-10-30: from user review of dashboard usability after R102/R103."
   },
   {
    "id": "R105",
    "order": 92,
    "phase": "P2",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R104"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.html",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.md"
    ],
    "title": "Dashboard: readable ladder grid cells",
    "description": "Replace mixed cell states (-, 'no twin', triangle, blank) with pills: Match (green), 'before -> after' when improved (blue), plain number when unchanged (grey), em dash when the step did not apply, spinner while running, empty when not reached. Skip/fail reasons ('no twin', 'too far off', 'no compile') move to a hover/focus tooltip so the grid needs no legend; tooltips keyboard-reachable.",
    "done_when": "Grid renders pills and tooltips from ladder status rows; legend removed; adapter/page tests cover each cell state; checked in browser in light and dark.",
    "note": "2026-10-30: from user review of dashboard usability after R102/R103."
   },
   {
    "id": "R106",
    "order": 93,
    "phase": "P2",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R104"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.html",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.md"
    ],
    "title": "Dashboard: ladder summary tiles instead of the text report",
    "description": "Replace the monospace per-tier dump with three stat tiles above the grid (Matched N / M, Codex calls used / cap, Closest miss diff N) and a thin per-step bar showing where matches came from (hidden when all steps are zero).",
    "done_when": "Tiles and bar render from ladder_status report; text dump removed; tests cover empty and populated runs.",
    "note": "2026-10-30: from user review of dashboard usability after R102/R103."
   },
   {
    "id": "R107",
    "order": 94,
    "phase": "P2",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R104"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.html",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.md"
    ],
    "title": "Dashboard: simpler ladder controls with a Codex confirm dialog",
    "description": "One primary button 'Run free pass' (CPU only). Secondary 'Ask Codex to finish (N calls)' opens a confirm dialog ('Use up to N Codex calls on K targets? This uses your ChatGPT plan.') replacing the always-visible tick box and '(spends money)' disclosure; the server-side confirm=spend check stays. Permuter time and Codex cut-off move into an 'Advanced' disclosure; Targets and How many stay visible. Disabled-state messages in plain words (someone else is matching right now; a local Qwen run is in progress).",
    "done_when": "Controls and dialog work by keyboard; Codex start still refused server-side without confirmation (test); checked in browser.",
    "note": "2026-10-30: from user review of dashboard usability after R102/R103."
   },
   {
    "id": "R108",
    "order": 95,
    "phase": "P2",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R105",
     "R106",
     "R107"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.html",
     "tools/match_dashboard_cvs2.py",
     "docs/matching-dashboard.md"
    ],
    "title": "Dashboard: run panel layout and shared target picker",
    "description": "Place Auto-match above Run local Qwen and collapse the Qwen panel by default under 'Experimental' (Qwen gave ~0 matches, R86-R95). Share one Targets / How many / TU picker between the two run panels instead of two copies. Agree the layout with the user before building.",
    "done_when": "Layout agreed with user; one shared picker drives both panels; existing local-run tests pass; checked in browser at desktop and phone widths.",
    "note": "2026-10-30: from user review of dashboard usability after R102/R103."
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
   "R66",
   "R67",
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
