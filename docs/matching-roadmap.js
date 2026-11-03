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
     "docs/matching-near-miss.md",
     "docs/parallel-matching.md"
    ],
    "title": "Three unresolved retained source and ABI near misses",
    "description": "Remaining R78 targets: cs_2DACE0/CS_PauseMove040, em_184520/read012, ge/restore_groove_work2. Use retained queue manifests and s107 hypothesis logs; reconstruct caller ABI before integration. read012 and restore_groove_work2 retain v0/v1 constant differences; CS_PauseMove040 retains mask register/order differences plus a no-argument TU caller. No new inference/API spending, library work or broad permutation authorized.",
    "done_when": "Focused compiler/source evidence resolves or explains remaining differences; any integrations pass full-TU rescoring, executable byte equality and coverage.",
    "note": "2026-10-29 s107: Recorded unresolved bounded-milestone outcomes; no follow-up run started. 2026-11-03 retry (Claude Sonnet 5.5, hand tucmp only, no permuter/model): restore_groove_work2 ~15 more spellings (param s8/s32, casts, temps, global u8/char/s8, order) all 4 diff lines (v0 vs v1); read012 4 spellings (wk copy, store order, chained stores) 4-6; CS_PauseMove040 with caller changed to pass arg0 (--sub) and a local byte struct: best 11 diff lines, void* + field form 14. read012 and restore_groove_work2 share one cause: target puts the stored constant in v1 in a tail-call (j) function, MWCC picks v0; nothing source-level found. Still open. 2026-11-03 bounded CPU-only permuter (permute_batch, 300 s each, par 3, user-approved): restore_groove_work2, read012, CS_PauseMove040 all none (0 MATCH, no improvement). Permuter exhausted; remaining differences need compiler-level insight or park."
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
    "order": 79,
    "phase": "P2",
    "size": "S",
    "status": "Backlog",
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
    "id": "R130",
    "order": 116,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/tucmp.py",
     "tools/cmpfn.py",
     "tools/match_normalize.py"
    ],
    "title": "Scan integrated and pending m2c drafts for wrong float constants",
    "description": "tucmp/cmpfn normalisation ignores lui immediates, so an m2c draft with wrong float constants (pshl05 type01/type05_pos_set had 82.0f/115.0f for 112.0f/124.0f/54.0f) scores MATCH but fails the full-ELF check. Compare each `lui $r, (0xXXXX0000 >> 16)` in the target asm with the float literals in the draft.",
    "done_when": "A tool (or tucmp flag) reports lui-immediate mismatches between target asm and draft; run over try/am drafts scored MATCH or diff<=10; mismatches fixed or listed; tests cover it.",
    "note": "2026-11-03: proposed after pshl05 full-ELF mismatch at 0x19e69c."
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
    "note": "2026-11-03: parked after repeated hand attempts."
   },
   {
    "id": "R125",
    "order": 119,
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
      "id": "R134",
      "order": 120,
      "phase": "P2",
      "size": "L",
      "status": "In progress",
      "depends": [
         "R133"
      ],
      "row": "Matching / automatch",
      "read": [
         "try/hf/r133/scan3.log",
         "try/hf/r133/scan.py"
      ],
      "title": "Hand-fix the ~68 leftover transformed drafts after R133",
      "description": "After R133 about 68 scanned drafts still fail: bat_*_init (20-133 diff), efct08/efct0b (~20), cs_menu_002/003 (5), efct_28A5B0/type00_int_0028ACC0 (4), plus prototype mismatches (pls29 *_int), undefined identifiers and implicit-conversion errors. Work nearest-first.",
      "done_when": "Each listed draft matched byte-identical or recorded with its remaining diff; classes of failure documented.",
      "note": "2026-11-03 (later): +23 more hand-fixed (whole tree 5240 -> 5217; 2995 game). Added classes: missing call args (char_set(wk,N), init_comn(wk,owner)), K&R no-arg calls, s32 tables index*2, s32 not s16 pos_x temps, x/64, Push_work(wk) keeps wk live. Still open: pshl1e type04_mov (lbu/lb), pshl25_07, pshl27_01_mov, pshl1e type02_mov, pls26 type07_int, st06_04/05_move, pshl2e_04_mov, pls0d/pls19/pls2b/pls1d small diffs, compile failures, bat_*/free14/pl2d/pls10-1f. Earlier: 32 of the ~68 matched (whole tree 5272 -> 5240). Fix classes: missing `s32 fptosi(f32);` prototype; s32 not s8 for temps passed on; pos_x/pos_y assigned directly per branch, `pos_y = pos_y + fptosi()` not +=; `wk->alpha += 0.1f`; void *arg0 -> PLW *wk; Push_work(wk). Left (~36): bat_*_init (20-133 diff), efct08 mask_int/nail_int (4), efct0b_int2 (5), pls1b_move2 (4), pls29 type0a_mov (4), dm08_id05, free14_*, pet1e_move, pl2d_sp122, pls10/11 fr_1/fr_5 pos_set, pls16 type03_mov, pls1a_int, plus compile failures (illegal function definition in efct*_move, undefined wk/second)."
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
   "R126",
   "R127",
   "R128",
   "R129",
   "R13",
   "R131",
   "R133",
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
   "R98",
   "R99"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
