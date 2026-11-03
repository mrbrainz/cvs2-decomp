// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["matching"] = {
 "name": "Matching roadmap",
 "data": {
  "title": "Matching roadmap",
  "updated": "2026-10-31",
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
    "id": "R116",
    "order": 62,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/automatch.py _apply_batch/cmd_apply",
     "tools/match_ladder_integrate.py apply step"
    ],
    "title": "Integration: say why automatch apply rejected a draft",
    "description": "When automatch apply keeps 0 of N, apply.log only prints '0/1 ok' and the dashboard shows 'Apply did not pass'. Report the reason per function: draft could not be spliced (_apply_one None), compile error (with the first compiler message), or full build not byte-identical (differing byte count and first function). Seen with dm/na_check (see D11).",
    "done_when": "apply.log and the dashboard failure text name the reason for each rejected function; tests cover splice failure, compile failure and byte mismatch.",
    "note": "2026-10-31: user requested ticket."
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
    "id": "R61",
    "order": 100,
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
    "id": "R113",
    "order": 102,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R111",
     "R112"
    ],
    "row": "Live dashboard",
    "read": [
     "tools/match_dashboard_cvs2.py",
     "tools/match_ladder.py",
     "tools/match_ladder_integrate.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard_adapter.py"
    ],
    "title": "Auto-match: show historical committed functions without ladder integration markers",
    "description": "The grid shows Committed only when the scratch record has an integrated marker. Older/manual commits appear merely Matched although already implemented in C and correctly excluded from integration counts. Reproduction: select/first_makedisp in try/ladder/dashboard/a4e16a5068014309/state.json has best_score 0 and no integrated field, but its C definition was committed in 0fbaf61 on 2026-10-30. Reconcile the display using current tracked source and commit evidence. Distinguish committed C from uncommitted source replacements; never fabricate an integration commit or edit game source to fix the label.",
    "done_when": "Tests cover historical committed C without an integrated marker, normal ladder integration, a genuine unmatched candidate and an uncommitted C replacement. Historical commits display Committed or equally clear wording, remain excluded from reintegration, and counts stay correct. Verify in browser.",
    "note": "2026-10-31: user requested bug ticket; implementation not started."
   },
   {
    "id": "R120",
    "order": 106,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/automatch_variants.py hoist_ptr"
    ],
    "title": "Variant: hoist repeated field base to a local pointer",
    "description": "pl19/pl19_sp40 and pl2e/pl2e_sp40 matched via 'u8 *p = unk_3C0' with p[0] stores; hoist_ptr does not cover array-element bases.",
    "done_when": "A variant covers repeated array-element bases; both known targets match from their drafts without a model call.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R121",
    "order": 107,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_dashboard_cvs2.py ladder_loop_run",
     "tools/match_ladder.py tier_t4"
    ],
    "title": "Ladder loop: stop on provider limits, wait on a claimed row",
    "description": "A Claude session-limit error is recorded as a blocked target so every round burns another failed call; a claimed Matching row ends round 2 with an error. Treat provider limit errors as run-ending and make a claimed row wait and retry.",
    "done_when": "Limit errors end the loop at once with a clear reason; a claimed row waits up to a bounded time; tests cover both.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R122",
    "order": 108,
    "phase": "P2",
    "size": "XS",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_dashboard.py",
     "tools/match_dashboard_cvs2.py"
    ],
    "title": "Dashboard: show when server code is older than files on disk",
    "description": "A long-running dashboard server kept pre-fix retry-pool and loop code after commits, so fixes had no effect until a restart.",
    "done_when": "The page shows a restart-needed notice when loaded tool modules are older than their files; test covers the check.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R123",
    "order": 109,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/matching.py mark-integrated",
     "try/matching/queue.json"
    ],
    "title": "Queue: reconcile statuses against src/",
    "description": "Queue entries lag src: pl01/cmd_sippu_ck and pls2f/pls2f_move stayed 'submitted MATCH' after integration; 6 of 11 diff-2 targets were already in C.",
    "done_when": "A command marks queue entries whose function has left INCLUDE_ASM and the near-miss lists use it; tests cover stale submitted, available and blocked entries.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R124",
    "order": 110,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/tucmp.py",
     "tools/automatch.py _apply_one"
    ],
    "title": "tucmp: parity with the integration splice",
    "description": "tucmp failed on pl_266FC0/pl_dm_to_clr with errors the real build did not hit, and did not mirror callee prototype hoisting for hand-written drafts.",
    "done_when": "Every splice step used by integration runs in tucmp with a shared code path; test covers the pl_dm_to_clr and CS_PauseMove01 cases.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R125",
    "order": 111,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_bundle.py"
    ],
    "title": "Prompt compaction for oversized targets",
    "description": "timer_dec_sub (10,669 chars) and pl2c_jatck_set (8,100) exceed the 8,000-char budget and are skipped without a model attempt.",
    "done_when": "Hunk-only or windowed prompts make large near misses eligible within budget; tests cover the size gate and compaction.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R126",
    "order": 112,
    "phase": "P2",
    "size": "M",
    "status": "In progress",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_repair.py abi_candidates",
     "tools/test_match_repair.py"
    ],
    "title": "Repair: restore dropped call arguments from asm literals",
    "description": "m2c drops call arguments (pl10/pl10_jatck_set pl_atck_nml() -> (wk, 0x20); pshl27_char_set() -> (wk, 7)). match_repair.abi_candidates only fills literal-zero args. Derive constants from the li/addiu aN evidence before the jal and the callee's source arity, only when unambiguous.",
    "done_when": "Repair tier fills literal args for >=3 retained near misses; ambiguous shapes still park; offline tests cover constants, wk pass-through and ambiguity.",
    "note": "2026-11-03: literal_arg_candidates implemented in tools/match_repair.py (tail calls, in-order multi-site, a0 never rewritten, arity-consistent signatures); 23 repair tests + 235 offline tests pass; draft shapes match the Claude matches for pl10_jatck_set and pshl27_00_070 by inspection. NOT live-scored: macOS wibo-macos wedged in state U (unkillable) so no compile could run; rescore after a reboot, then run on retained near misses for done_when."
   },
   {
    "id": "R127",
    "order": 113,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/automatch_variants.py",
     "tools/test_automatch.py"
    ],
    "title": "Variant: narrow sign-extension shift chains",
    "description": "m2c emits s64 temps with << 0x30 >> 0x30 (pshl27/pshl27_00_070 matched after rewriting to s16). Add a variant that rewrites shift pairs to the matching narrow type and drops the casts.",
    "done_when": "Variant registered in automatch_variants with fixture tests; pshl27_00_070 draft rewrites to the matched form without a model call.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R128",
    "order": 114,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/automatch_variants.py"
    ],
    "title": "Variant: normalise m2c switch shapes",
    "description": "m2c switch bodies use 'case N: call(); return;' with 'irregular' comments; the matched form was break-style (pl10/pl10_jatck_set). Add a variant that normalises switch tails and strips m2c comments, then rescores.",
    "done_when": "Variant with tests; rescore of pl10_jatck_set draft improves or matches without a model call.",
    "note": "2026-11-03: proposed after the pl_dm_to_clr session and Claude-matched diff review."
   },
   {
    "id": "R129",
    "order": 115,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/cmpfn.py",
     "tools/tucmp.py",
     "tools/match_repair.py score_draft"
    ],
    "title": "Compiler wrappers: hard-bound MWCC so a hung compile cannot wedge the host",
    "description": "Standalone cmpfn/tucmp runs on drafts with errors hang MWCC (known). On 2026-11-03 about ten wibo-macos processes ended in uninterruptible state U (kill -9 ineffective) and every later compile hung until the Mac was restarted. Add a pre-check that rejects drafts missing required declarations/includes before invoking the compiler, a per-process timeout that escalates SIGTERM->SIGKILL on the whole process group, and a guard that refuses new compiles (with a clear message) while unkillable wibo processes exist.",
    "done_when": "cmpfn, tucmp and the repair scorer fail fast on a draft with unresolved identifiers without starting MWCC; a compile exceeding its timeout leaves no orphaned wibo; a stuck-process guard message names the PIDs; tests cover the pre-check and the guard with a fake compiler.",
    "note": "2026-11-03: proposed after wibo-macos wedged during R126 testing."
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
   "R114",
   "R115",
   "R117",
   "R118",
   "R119",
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
