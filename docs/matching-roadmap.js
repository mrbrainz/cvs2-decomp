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
     "docs/parallel-matching.md",
     "docs/matching-openai-api.md",
     "tools/match_openai_api.py",
     "tools/match_api_bench.py"
    ],
    "description": "Prototype an opt-in direct API backend with only matching instructions and necessary task context, avoiding general CLI agent overhead. Preserve compiler feedback, low reasoning where supported, stop conditions and usage accounting; support explicit model, credential handling and enforceable dispatch/spend controls consistent with R18. API billing is separate from ChatGPT-plan CLI usage. Prepare offline with mocked responses; live calls require configured credentials and an explicit bounded dollar allowance. Compare the same frozen targets and drafts with the CLI before proposing adoption.",
    "done_when": "Offline adapter, usage/error/budget tests pass; secrets never logged; approved comparison reports actual API cost, caching, latency and integrated-match yield, with exact model identity and any model mismatch disclosed. Document measured recommendation without automatic backend migration.",
    "note": "2026-10-29: Requested after s94 Codex/Sonnet token-usage review. Creating this ticket does not start model calls or matching runs. 2026-10-29: Offline API adapter and paired harness ready. Explicit gpt-6.1-sol/low; no tools/history/CLI instructions; token-count-before-generation, Decimal reservations, output/call caps, cache-write-aware usage pricing, no retries, fail closed on unknown billing/model/tier. R18-compatible factory; production registry unchanged. Frozen try/r60_api_benchmark uses abise/sippu seeds at diff 19/21, up to 2 attempts/target/arm: <=4 API generations +4 count requests +4 CLI launches. Proposed $0.30 API allowance (worst-case generation reservation $0.26384), input<=10000/output<=4096. 110 relevant offline tests pass. No OPENAI_API_KEY configured; no network/model calls performed. Awaiting credentials and explicit bounded dollar/call approval; API invoice, integrated efficiency and live adoption remain unverified. 2026-10-29: PARKED by user: no separate API spend wanted. No API requests or charges occurred. Retain unused offline prototype; do not request credentials, launch the API comparison or resume API work unless user explicitly revisits this decision."
   },
   {
    "id": "R61",
    "order": 62,
    "phase": "P2",
    "title": "Minimal Codex profile: validate match yield with compiler feedback",
    "size": "S",
    "status": "In progress",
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
    "description": "R58 reduced total input 61.71% and input excluding cache reads 34.65%, but both arms missed all three single-attempt targets without initial diff feedback. Prepare a frozen paired comparison with initial compiler diff and up to two feedback attempts per target, using the same explicitly pinned model/effort and seed inputs. Remove the ignored tools.view_image setting or replace it with a locally verified supported control; preserve read-only sandbox and rules. Record CLI-only latency separately from scoring. Propose a concrete target/call allowance before live calls; the six-launch R58 allowance is consumed. Keep production baseline until match-yield evidence supports adoption.",
    "done_when": "Offline isolation/budget/retry tests pass; a separately approved bounded comparison reports actual cache/input/output, compiler scores, function match rates and timing, with effective model and integration limitations explicit. Document adopt/retain decision and keep any rollout opt-in unless separately authorized.",
    "note": "2026-10-29: Follow-up from approved R58 pilot; no additional inference or integration authorized. 2026-10-29: Offline preparation ready, reusing R59 single-target feedback/scoring and R58 profile tooling. Corrected image-tool switch to locally verified features.view_image=false; JSON-consistent short solver. Production defaults unchanged; no API backend. ChatGPT CLI login verified; run rejects API-key environment variables and non-ChatGPT login. Frozen try/r61_profile_feedback: abise/sippu seeds 19/21, same gpt-6.1-sol/low and initial diff, up to 2 attempts/target/profile; proposed <=8 CLI launches with 180s timeout, scratch scoring only. Local renders baseline/minimal 78971/42380 JSON bytes, not tokens. 95 relevant tests pass; no inference calls. Awaiting separate bounded launch approval, live quality evidence and adoption decision."
   },
   {
    "id": "R65",
    "order": 64,
    "phase": "P2",
    "title": "Finish twin sweep (resume s87 list with --batch)",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R25"
    ],
    "row": "Matching / automatch",
    "read": [
     "try/s87_twins_resume.txt",
     "docs/parallel-matching.md"
    ],
    "description": "Continue the twin sweep from line 6 of try/s87_twins_resume.txt using --batch; integrate matches under the lock with full-ELF byte equality.",
    "done_when": "All 85 twin pairs attempted; matches committed with INCLUDE_ASM before/after; remaining failures logged.",
    "note": "2026-10-29 s97: added from decomp next-steps options review. 2026-10-29 s97: 30 targets run ($2.86), 15 integrated, 6 MATCHes rejected at batch gate (HISTORY s97), 41 remain in try/s97_twins2.txt."
   },
   {
    "id": "R66",
    "order": 65,
    "phase": "P2",
    "title": "Family-ordered daemon campaign (cheap tier -> strong tier)",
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
    "description": "After systemic fixes from R64, run bounded daemon campaigns ordered by function family and size with R21 family context, R16 stop conditions and R17 gate. Needs explicit user spend/call budget.",
    "done_when": "Approved bounded run completes; matches/$ and matches/token reported per tier; INCLUDE_ASM drops.",
    "note": "2026-10-29 s97: added from decomp next-steps options review."
   },
   {
    "id": "R67",
    "order": 66,
    "phase": "P2",
    "title": "PLW/struct field completion to cut M2C_FIELD diffs",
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
    "description": "Name/type fields that R64 shows cause most field-related diffs; each field needs address+xref evidence. Re-run affected drafts.",
    "done_when": "Field count with evidence increases; re-run of affected drafts reports recovered matches; ninja OK.",
    "note": "2026-10-29 s97: added from decomp next-steps options review."
   },
   {
    "id": "R68",
    "order": 67,
    "phase": "P2",
    "title": "Overnight permuter on 1-10 instruction near-misses",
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
    "description": "Feed the smallest-diff drafts from R64 to permute_batch in background with time caps; splice hits.",
    "done_when": "Run log summarised; hits integrated with byte-identical build.",
    "note": "2026-10-29 s97: added from decomp next-steps options review. 2026-10-29 s97: pilot on 24 game near-misses at 600 s each: 0 hits."
   },
   {
    "id": "R69",
    "order": 68,
    "phase": "P2",
    "title": "Approved data run for R15 learned routing",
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
    "description": "Small approved multi-model attempt run to train --learned-routes; only worthwhile if R66 runs at scale.",
    "done_when": "Route table produced from real data; recommendation documented.",
    "note": "2026-10-29 s97: added from decomp next-steps options review."
   },
   {
    "id": "R70",
    "order": 69,
    "phase": "P2",
    "title": "Near-miss family: efct03/04/07 _mov/_int/_char_set twins",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R64"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-near-miss.md",
     "try/s97_r64/diffs.json"
    ],
    "description": "Eight queued drafts across three efct TUs share diffs (load order/regalloc). Hand-fix one per shape and carry the change to the twins.",
    "done_when": "efct twin drafts matched and integrated, or each remaining diff documented; INCLUDE_ASM before/after recorded.",
    "note": "2026-10-29 s97: follow-up from R64 (docs/matching-near-miss.md)."
   },
   {
    "id": "R71",
    "order": 70,
    "phase": "P2",
    "title": "Near-miss family: em_184520 *_read7 dead arg move",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R64"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-near-miss.md"
    ],
    "description": "es/if/sw_read7 differ by one dead `paddub v0,a0,zero` at entry. Tried `PLW *w = wk;`, `return arg0` and an unused local (no). Find the source form (e.g. prototype of es_read_sub/a0_work_calc, inline helper) that keeps the dead copy.",
    "done_when": "Three functions matched, or the form is documented as unknown and the twins parked.",
    "note": "2026-10-29 s97: follow-up from R64 (docs/matching-near-miss.md)."
   },
   {
    "id": "R72",
    "order": 71,
    "phase": "P2",
    "title": "Near-miss family: cmd_*_ck extra return-0 path",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R64"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-near-miss.md"
    ],
    "description": "pl00 cmd_fire_hadou_ck, cmd_syoryu_ck and pl0a cmd_warp_CL_ck drafts emit an extra `return 0` branch the target folds; fix the shared shape, then check other cmd_*_ck in INCLUDE_ASM.",
    "done_when": "Three drafts matched; any reusable rule added to automatch transforms with a test.",
    "note": "2026-10-29 s97: follow-up from R64 (docs/matching-near-miss.md)."
   },
   {
    "id": "R73",
    "order": 72,
    "phase": "P2",
    "title": "Dashboard: show permuter (permute_batch) runs",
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
    "description": "permute_batch.py writes only try/perm/*.txt, so CPU permuter runs are invisible on the dashboard. Append one attempts.jsonl row per function (tier=permuter, model=none, cost 0, diff before/after, wall_s, run_id) under the existing log lock, and show active/finished permuter runs in Workers and runs. Touches Live dashboard files too: claim both rows.",
    "done_when": "A permute_batch run appears live on the dashboard with per-function results; adapter/contract tests cover permuter rows; spend totals unchanged.",
    "note": "2026-10-29 s97: requested by user while the s97 permuter ran alongside the twin sweep."
   },
   {
    "id": "R75",
    "order": 74,
    "phase": "P2",
    "title": "Integration: auto-fix m2c-dropped first-call argument in && chains",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/automatch.py",
     "tools/matching.py",
     "docs/matching-near-miss.md"
    ],
    "description": "Seven s97 MATCHes (pl00 cmd_sp_senpu_ck, pl02 com_houyoku, pl04 com_f_atmic, pl06 com_o_musou, pl0c_1E9D90 cmd_rsb_ck, pl13 com_sp_ryuko_ck, pl0a cmd_psyco) were rejected with 'draft signature clashes'. Matched callers declare `s32 X();` and call `X() == 0` first in a chain where siblings pass arg0. Fix applied by hand: pass arg0, cast to the draft's parameter type ((PLW *) or plain). Build stayed byte-identical each time. Teach _apply_one to rewrite such zero-arg calls to the draft's parameter type, gated by the build.",
    "done_when": "Integration applies the rewrite automatically for zero-arg caller clashes; test covers PLW* and int parameters; INCLUDE_ASM unchanged by the rule alone.",
    "note": "2026-10-29 s97: found while integrating s97 twin and R74 MATCHes."
   },
   {
    "id": "R76",
    "order": 75,
    "phase": "P2",
    "title": "Daemon: surface CLI API errors instead of 'no c block'",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/test_match_daemon.py"
    ],
    "description": "s97: Claude CLI 2.1.236 rejected claude-opus-5-5 (is_error true, terminal_reason api_error); daemon logged 24 attempts as rejected 'no ```c block' with zero tokens. Treat is_error / empty modelUsage as a backend error that stops the run (or skips the backend) and logs the message.",
    "done_when": "Test with a fake CLI returning is_error: run stops with the API error text; attempts.jsonl marks it as an error, not a rejected draft.",
    "note": "2026-10-29 s97: found while integrating s97 twin and R74 MATCHes."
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
   "R52",
   "R53",
   "R56",
   "R57",
   "R58",
   "R59",
   "R62",
   "R63",
   "R64",
   "R74"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
