// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["matching"] = {
 "name": "Matching roadmap",
 "data": {
  "title": "Matching roadmap",
  "updated": "2026-11-04",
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
    "id": "R139",
    "order": 125,
    "phase": "P2",
    "size": "M",
    "status": "In progress",
    "depends": [
     "R138"
    ],
    "row": "Matching / automatch",
    "read": [
     "try/hf/lui/summary.txt",
     "try/hf/r133/batch.py",
     "try/hf/r133/rec.sh"
    ],
    "title": "Struct-view transform for lui-at drafts, apply and gate",
    "description": "Write try/hf/lui/transform.py: for each R138 candidate, collect constant-offset accesses to each global G in the draft (G[k], M2C_FIELD(G,T*,off), ((T*)G)[k]), emit a function-scope `extern struct { pad; T fOFF; ... } G;` and rewrite accesses to member form (address-cast forms like *(T*)&G.b[k] do NOT work, only real members). Rescore; batch-apply matches with try/hf/r133/batch.py and the full ninja gate; record with hand_matches.py.",
    "done_when": "Transform run over all R138 candidates; matches applied, byte-identical and coverage passed; non-matches recorded with the remaining diff class.",
    "note": "2026-11-03: try/hf/lui/transform.py (TU SYM FN...) + apply.py work: file-scope `extern T SYM[]` becomes `extern SYM_W SYM` (union { T a[]; anonymous struct per accessed offset/type }), SYM[ -> SYM.a[, fa_SYM_off->v -> SYM.fOFF_T, `x = (u8)(x + 1)` -> `x += 1`. Block-scope extern only works when the TU has no earlier declaration (rs_sel_main). Matched 5 (rs_sel_main, Set_DirectModemError, network_data_load, dcon_init, LoadBinReq). 2987 game INCLUDE_ASM. Left: dcon rules_and_regulation (11) / continue_connect (1: addiu v0,a0,1 ordering); groups with compile failures (multiple fa_ declaration forms, see try/hf/lui/groups.log); header symbols (player_work via PLW 0x540/0x542 fields: SerifuInit, continue_move, cont_player_id_return) need a PLW field split by the coordinator."
   },
   {
    "id": "R141",
    "order": 126,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "try/haiku_volume2.log",
     "try/matching/queue.json",
     "tools/tucmp.py",
     "tools/match_repair.py",
     "docs/parallel-matching.md"
    ],
    "title": "Haiku volume run: fix the 21 compile-blocked drafts",
    "description": "2026-11-04 Haiku volume run (daemon-haiku-vol2, 460 targets, $1.84) left 21 queue tasks blocked with result `compile`. Step 1 (read only): run tools/tucmp.py on each draft, record the first compiler error, group by class and write counts into the note. Step 2: apply the known R136 fixes by class (stale arg0 to PLW *wk, extern u8 X[] to function decl, missing m2c.h or V3f typedef or prototype, wrong call argument count, second half of s64); scratch scripts try/hf/r133/fix1-4.py show the patterns. Step 3: for failures that remain, one Haiku retry per function with the compiler error text in the prompt (about $0.001 per call, cap $0.25 total; this spend is inside the approved Haiku run scope only if the user re-approves, so ask first). Step 4: park anything still failing with the error recorded. Claim the Matching row before touching src/. tucmp MATCH is provisional; only the full-ELF byte-identical build counts.",
    "note": "2026-11-04 step 1 (read only, tools/tucmp.py on try/am drafts; logs try/r141/*.txt): 21 blocked targets by first error: 13 no draft at all (m2c internal error comment, no function definition: efct08_move, mask_move, efct09_move, efct0b_move, efct0d_move, efct13_main, efct19_move, efct1a_move, efct2d_move, efct_move_0017AAB0, pls02_move, pls0f_fr4_move, pls2d_move); 2 undefined identifier sp (stack local from m2c: __sbprintf_0011C688, dm20_01_calc_point3); 2 'second half of s64' left in source (mc_card_move_0004_sub, vs00_appear3_002049E0); 1 undefined s128 (camera_set_on_cockpit_grid); 1 illegal type on arg1 + arg0 (load_req_player_face_once); 1 pointer type mismatch HITBOX* vs PLW* (pshl_vs_atck_ck); 1 expression syntax error from a cast call (type00_mov_0028ADC0, line pls28_char_set(s8) temp_v0). None match the R136 fix1-4 classes (stale arg0, extern u8 array, missing m2c.h/V3f/prototype, call arg count), so no scripted fix applied and src/ untouched. 13 need a different m2c route or hand drafts; 8 need per-function hand repair. No model calls made. 2026-11-04 step 3 (user-approved Haiku retry, one call per function via claude -p --model haiku, draft + compiler errors + target asm; script try/r141/retry.py, outputs try/r141/out/, total about $0.06): 7 of 8 now compile, none MATCH. Diff lines: type00_mov_0028ADC0 11, load_req_player_face_once 13, vs00_appear3_002049E0 14, dm20_01_calc_point3 51, mc_card_move_0004_sub 34, camera_set_on_cockpit_grid 79, __sbprintf_0011C688 85; pshl_vs_atck_ck still fails to compile (HITBOX* vs PLW*). match_daemon cannot retry these (queue refuses blocked tasks). Nothing integrated; src/ untouched. Remaining: 13 no-draft targets (m2c internal error), pshl_vs_atck_ck, and the 3 drafts at diff 11-14 for hand or model repair; others park.",
    "done_when": "Every one of the 21 either compiles and has a measured diff (or matched and was integrated through the gates), or is parked with its error recorded. Error-class counts written to the note. No game INCLUDE_ASM increase; ninja ends byte-identical and coverage --check passes."
   },
   {
    "id": "R142",
    "order": 127,
    "phase": "P2",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "try/ladder/haiku-vol/state.json",
     "docs/matching-dashboard.md",
     "tools/match_ladder.py",
     "tools/match_dashboard_cvs2.py"
    ],
    "title": "Codex/model pass on the imported Haiku near-misses (try/ladder/haiku-vol)",
    "description": "2026-11-04 the 378 submitted-not-MATCH Haiku drafts were imported as ladder state in try/ladder/haiku-vol/state.json (best draft path and CPU-repair score from each target's repair.json; t0 and t2 records only, no t4). Dashboard Runs > Auto-match > Targets: Retry with Codex now offers 6 targets at diff <= 4, 47 at <= 8, 73 at <= 12. Run the gated model stage on the closest first (start with diff <= 8, small call cap), then integrate any MATCH through the locked integrate command. Needs user approval for the model run and call cap before starting; plan-auth Codex reports no dollars so the call cap is the only limit. Free pass is not needed (t0-t3 already ran in the daemon). Imported scores are CPU-repair scores, not fresh compiles; the first model step recompiles. Undo import by deleting try/ladder/haiku-vol/.",
    "done_when": "Gated model stage run on the diff <= 8 set with the approved call cap; every MATCH integrated through the locked gates (ninja byte-identical, coverage --check) or recorded as rejected; before/after game INCLUDE_ASM in the commit message; results noted here."
   },
   {
    "id": "R143",
    "order": 128,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/matching.py",
     "tools/match_ladder.py",
     "tools/match_telemetry.py",
     "tools/scratch_runs.py",
     "docs/parallel-matching.md"
    ],
    "title": "Unified SQLite match store (try/matching/matching.db) and migration",
    "description": "Create tools/match_db.py using Python stdlib sqlite3 in WAL mode (PRAGMA journal_mode=WAL, zero external dependencies) at try/matching/matching.db as the single source of truth for all matching tools. Define three core tables: (1) targets(target PRIMARY KEY, tu, fn, status, owner, token, worker_pid, heartbeat_at, phase_json, best_diff, best_draft_text, best_draft_sha, tiers_json, sent_fps_json, parked_reason, parked_fp, integration_failed_json, commit_sha, history_json, updated_at), (2) attempts(attempt_id PRIMARY KEY, run_id, session_id, kind, target, owner, tier, model, tokens_in, tokens_out, cost_usd, wall_s, diff_before, diff_after, outcome, limitations, created_at), and (3) runs(run_id PRIMARY KEY, purpose, owner, pid, status, settings_json, summary_json, started_at, finished_at, stop_reason). Provide an idempotent `python3 tools/match_db.py migrate` command that imports try/matching/queue.json, try/matching/attempts.jsonl, try/ladder/**/state.json, try/am/results.txt + try/am/*.c, and try/dashboard-local/*/run.json (retaining the lowest compiling diff and draft text per target and reconciling integrated functions against src/*.c). Add match_db and test_match_db to the Matching / automatch row in CONTEXT.md.",
    "done_when": "tools/match_db.py and tools/test_match_db.py pass ACID claim/heartbeat/submit/integrate/park/reopen transitions, concurrent WAL reader/writer tests, and lossless migration of existing queue/ladder/automatch state."
   },
   {
    "id": "R144",
    "order": 129,
    "phase": "P2",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R143"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/match_db.py",
     "tools/matching.py",
     "tools/match_ladder.py",
     "tools/match_ladder_integrate.py",
     "tools/match_daemon.py",
     "tools/automatch.py",
     "tools/permute_batch.py",
     "tools/match_local.py"
    ],
    "title": "Cut over CLI matching tools to unified SQLite store",
    "description": "Route tools/matching.py, tools/match_ladder.py, tools/match_ladder_integrate.py, tools/match_daemon.py, tools/match_supervisor.py, tools/automatch.py, tools/permute_batch.py, tools/permute_splice.py, tools/match_local.py, and tools/match_mcp.py through tools/match_db.py. Every score improvement, draft update, tier completion (t0-t5), park decision, or integration result from any CLI tool updates the same target row in try/matching/matching.db—eliminating separate try/ladder/**/state.json files, try/am/results.txt ledgers, and manual cross-store imports. Add compact indexed query flags (`python3 tools/matching.py query --max-diff N --status S --unparked --tu TU --limit K --json`) so agents and coordinators can inspect candidate sets with minimal token overhead while preserving existing CLI subcommands.",
    "done_when": "All CLI matching tools read and write through try/matching/matching.db without creating separate state.json or results.txt files; all unit tests (`python3 -m unittest discover -s tools -p 'test_*match*.py'`) pass; docs/parallel-matching.md updated."
   },
   {
    "id": "R145",
    "order": 130,
    "phase": "P6",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R144"
    ],
    "row": "Matching / automatch",
    "read": [
     "tools/scratch_runs.py",
     "tools/scratch_gc.py",
     "tools/scratch_inventory.py",
     "docs/scratch-lifecycle.md"
    ],
    "title": "Ephemeral /private/tmp worker scratch and automatic /try/ garbage collection",
    "description": "Eliminate persistent scratch directory sprawl in try/. Update matching.py, match_daemon.py, match_ladder.py, automatch.py, and permute_batch.py so per-attempt compiler, m2c, repair, and permuter work directories are allocated under OS temp (/private/tmp/cvs2-work-...) inside a context manager and deleted immediately on exit, promoting only strictly improved C drafts and compact JSON diagnostics into try/matching/matching.db. Automatically purge intermediate draft data when a target transitions to integrated. Extend tools/scratch_gc.py to preview and clean migrated legacy artifacts: try/daemon-* (1,546 dirs), try/matching/attempt-* (1,921 dirs), finished try/runs/* (3,344 dirs), try/ladder/*, try/dashboard-local/*, and superseded try/am/* files (requiring explicit user approval before applying deletion).",
    "done_when": "Running daemon, ladder, automatch, or permuter passes creates zero persistent attempt/run directories under try/; scratch_gc.py plan/apply tests pass and docs/scratch-lifecycle.md documents the simplified layout (try/matching/matching.db, try/cache/contexts/, and bounded rotated logs)."
   },
   {
    "id": "R146",
    "order": 131,
    "phase": "P8",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R144"
    ],
    "row": "Live dashboard",
    "read": [
     "tools/match_dashboard_cvs2.py",
     "tools/match_runs.py",
     "tools/match_telemetry.py",
     "tools/match_dashboard_cvs2_contract.py",
     "tools/test_match_dashboard_adapter.py"
    ],
    "title": "Dashboard adapter: serve unified SQLite store and merge run/integrate endpoints",
    "description": "Update tools/match_dashboard_cvs2.py (Cvs2Adapter), tools/match_runs.py, and tools/match_telemetry.py to query try/matching/matching.db directly using read-only SQLite connections instead of parsing queue.json, attempts.jsonl, try/ladder/**/state.json, try/runs/*/run.json, and try/dashboard-local/*/run.json. Replace the split /api/ladder/* and /api/local-run/* execution handlers with one unified pipeline controller (/api/pipeline/status, /api/pipeline/plan, /api/pipeline/start, /api/pipeline/stop, /api/pipeline/integrate, /api/pipeline/seed) supporting CPU-only (t0-t3), local Ollama Qwen (t4), and CLI LLM (codex/claude/gemini) runs plus locked full-ELF integration. Keep legacy /api/status, /api/target, and R45 Contract 1.0 (/api/v1/snapshot, /api/v1/targets) routes intact.",
    "done_when": "Cvs2Adapter serves all dashboard panels and Contract 1.0 snapshots from matching.db; unified /api/pipeline/* endpoints replace duplicated local-run and ladder state management; all dashboard, adapter, portable, and resilience tests pass."
   },
   {
    "id": "R147",
    "order": 132,
    "phase": "P8",
    "size": "M",
    "status": "Ready",
    "depends": [
     "R146"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.html",
     "docs/matching-dashboard.md",
     "tools/match_dashboard_cvs2.py",
     "tools/test_match_dashboard.py"
    ],
    "title": "Dashboard UI: unified target pipeline grid and single Run/Integrate control",
    "description": "Update docs/matching-dashboard.html and docs/matching-dashboard.md to unify the Target Radar, Auto-match ladder grid, and Local Qwen panels into a single pipeline interface backed by /api/pipeline/* and matching.db: (1) one filterable Target Pipeline Grid displaying every queued function's t0 Draft -> t1 Twin -> t2 Auto-fix -> t3 Shuffle -> t4 Model -> t5 Re-fix -> Integration Gate progress regardless of which CLI tool or UI run produced it; (2) one unified Run Pipeline launcher supporting target selection (Near misses, Value ranked, One TU, Compile-blocked), stage selection (Free CPU pass t0-t3 vs CPU + Model t4-t5), and model backend selection (Local Qwen 14B, Antigravity/Gemini CLI, Claude CLI, Codex CLI) with spend confirmation; and (3) one Integrate Matches button for all candidate matches (best_diff == 0).",
    "done_when": "Offline and browser checks at 1280x768 and 375px verify the unified pipeline grid, single run launcher, spend confirmation modal, keyboard navigation, and polling focus/scroll stability; PlainLanguageTest and dashboard test suite pass; docs/matching-dashboard.md updated."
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
   "R14",
   "R140",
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
