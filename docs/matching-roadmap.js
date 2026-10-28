// Backlog: Matching roadmap. Loaded by docs/backlogs.html; edit this file directly.
(window.BACKLOGS ||= {})["matching"] = { name: "Matching roadmap", data:
{
 "title": "Matching roadmap",
 "updated": "2026-10-28",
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
  }
 ],
 "activities": [
  {
   "id": "R01",
   "order": 1,
   "phase": "P1",
   "title": "Attempt log schema",
   "size": "S",
   "status": "Done",
   "depends": [],
   "description": "Define try/matching/attempts.jsonl: target, tier, model, tokens in/out, wall time, diff before/after, outcome, evidence, limitations (UNVERIFIED notes).",
   "done_when": "Schema documented; matching.py run appends one record per scored attempt."
  },
  {
   "id": "R02",
   "order": 2,
   "phase": "P1",
   "title": "Failure classifier",
   "size": "M",
   "status": "Done",
   "depends": [
    "R01"
   ],
   "description": "Classify every remaining INCLUDE_ASM from existing automatch/queue evidence: regalloc, ordering, struct/type, m2c fail, compile error, SDK/asm-only, parked-hard. Result 2026-10-28: untried 2509, diff≤5 305, diff 6-30 1912, diff>30 972, compile 254, m2c 29, excluded 568, queue 12. Finer causes not derivable from register (UNVERIFIED).",
   "done_when": "Each unmatched function has a class + reason code; summary counts per class."
  },
  {
   "id": "R03",
   "order": 3,
   "phase": "P1",
   "title": "Value-per-token ordering (+follow-up)",
   "size": "S",
   "status": "Done",
   "depends": [
    "R02"
   ],
   "description": "Score targets by size, best diff, TU completion and similarity to recent matches; group function families into batches. Weights are judgement (UNVERIFIED) until R15. Follow-up (decomp.wtf): boost targets whose match covers several duplicates (needs R25) and TUs with few INCLUDE_ASM left so whole files finish. Follow-up done: rank multiplies by (1 + unmatched exact twins), x3 with a matched twin, one target per twin group.",
   "done_when": "seed --order value produces a ranked, family-grouped queue."
  },
  {
   "id": "R04",
   "order": 4,
   "phase": "P2",
   "title": "Target bundle builder (+follow-up)",
   "size": "M",
   "status": "Done",
   "depends": [
    "R01"
   ],
   "description": "One call returns asm, m2c draft, relevant declarations, compiler-quirk notes and last best diff, capped at ~2k tokens. Measured 50-700 tokens on 20 ranked targets. Also excludes CRI ADX TUs (427 fns) per CONTEXT. Follow-up (decomp.wtf): put diff first, led by a one-line cause summary (e.g. regalloc swap s0/s1, missing sll, branch order); include closest matched look-alike C (needs R25). Follow-up done: diff first with heuristic 'Likely cause' line; matched exact twin / look-alike C appended.",
   "done_when": "matching.py bundle TU/FN prints a bounded prompt bundle; size tested on 20 targets."
  },
  {
   "id": "R05",
   "order": 5,
   "phase": "P2",
   "title": "C-only score loop (+follow-up)",
   "size": "M",
   "status": "Done",
   "depends": [
    "R04"
   ],
   "description": "Daemon sends bundle to a model, receives C only, compiles in scratch, scores, returns first ~20 differing instructions; repeats to an attempt cap. tools/match_daemon.py try; stub verified on 5 targets, real backend verified under R06. Follow-up (decomp.wtf): enforce C-only - reject inline asm in replies. Follow-up: a non-improving retry currently resends the identical best-draft prompt; include the failed attempt and its score so retries differ. Follow-ups done: replies without a ```c block or with inline asm/INCLUDE_ASM are rejected; non-improving retries append the failed attempt's score + diff head.",
   "done_when": "Loop runs with a stub model and with one real backend on 5 targets."
  },
  {
   "id": "R06",
   "order": 6,
   "phase": "P2",
   "title": "Claude headless backend",
   "size": "S",
   "status": "Done",
   "depends": [
    "R05"
   ],
   "description": "claude -p --setting-sources '' --output-format json; capture usage per call; stable system prefix for prompt caching. Verified: haiku --effort low ~0.7k in / 1-5k out, $0.006-0.025 per attempt (default effort used 13k out). Cache reads 0: system prefix below cache minimum, revisit with lessons (R12).",
   "done_when": "Backend returns C + token usage; cache hits visible in usage."
  },
  {
   "id": "R07",
   "order": 7,
   "phase": "P2",
   "title": "Codex headless backend",
   "size": "S",
   "status": "Done",
   "depends": [
    "R05"
   ],
   "description": "codex exec (or OpenAI API) backend with the same interface and usage/cost capture. Done 2026-10-28: codex-cli 0.165.0, ChatGPT auth (no $ cost; cost_usd null). ~16.7k in (13k cached base prompt), 0.1-0.8k out, 9-25 s/attempt at effort low.",
   "done_when": "Same 5 targets run through Codex backend with cost recorded."
  },
  {
   "id": "R08",
   "order": 8,
   "phase": "P2",
   "title": "Unattended integration",
   "size": "M",
   "status": "Done",
   "depends": [
    "R05"
   ],
   "description": "Daemon takes the lock, applies the candidate, runs ninja + check.py + coverage --check, commits on success, rolls back on failure. No model involved. (decomp.wtf) Reject any write outside src/*.c and allowed headers; auto-revert a header/struct change that breaks an already-matched function. Full-ELF byte check stays the gate. Done 2026-10-28: match_daemon.py run (claim -> attempt_loop -> matching.py run --draft -> integrate -> git commit src/TU.c -> finish); --row-owner lets the Match row holder run it (MATCH_ROW_OWNER). integrate writes only the target TU, so no header writes. Accepted: d5d5691 tex_select_sub (haiku, $0.058). Non-MATCH es_read7 left submitted, tree clean.",
   "done_when": "One end-to-end accepted match committed by the daemon; failed candidate leaves tree clean."
  },
  {
   "id": "R09",
   "order": 10,
   "phase": "P3",
   "title": "Automatch/permuter pre-tier",
   "size": "M",
   "status": "Done",
   "depends": [
    "R03",
    "R08",
    "R25"
   ],
   "description": "Run automatch variants and permute_batch before any model call; CPU-only, in background. (decomp.wtf) Permuter only on near-misses (~95%+ similarity), in background; keep best attempt per function; accept full match as-is.",
   "done_when": "Targets only reach a model after tier 0 fails; tier 0 matches counted in the log.",
   "notes": "s89 (938314d): tier0() in match_daemon run_one; --perm-time/--no-tier0; logs tier=tier0 cost 0. Dry run on 10 available targets (no queue writes, no model): tier-0 hit rate 0/10. 9 already had try/am drafts (diff 1-17); tcpinitialize/DnsDispose gets no draft (not a --game candidate). 2 near misses >=0.95 (em_184520 if_read7/sw_read7, diff 1): permuter 120 s each -> no improvement over base; diagnosed: the only diff is a target-only paddub v0,a0,zero, so tier0 now skips the permuter on that cause. Logs try/s89_tier0*.log."
  },
  {
   "id": "R10",
   "order": 11,
   "phase": "P3",
   "title": "Cheap-model tier",
   "size": "S",
   "status": "Done",
   "depends": [
    "R06",
    "R07",
    "R09"
   ],
   "description": "Haiku / mini GPT with 3-attempt cap for small diffs.",
   "done_when": "Tier policy in config; per-tier match rate reported.",
   "notes": "s90 (84f760e): opt-in --cheap-tier, TIER_POLICY dict: Haiku, 1-8 diff lines, max 3 calls, CLI budget $0.10/call, parked target-only paddub excluded, no escalation. R09 scores 1,1,2,2,3,6,8,13,17,None justify 8-line cutoff; excluding paddub leaves five proposed pilot targets. report reads attempts.jsonl: per-call and distinct-target candidate match rates, known cost/unknown-cost count; duplicate summaries excluded. Offline tests matching 26, daemon 18, automatch 9 pass; ninja byte-identical, coverage OK; 6547 -> 6547 INCLUDE_ASM. No R10 model spend, pilot declined by user (15 calls, $1.50 configured CLI budget; response-level overshoot possible). See docs/parallel-matching.md for targets and limitations."
  },
  {
   "id": "R11",
   "order": 12,
   "phase": "P3",
   "title": "Strong-model tier + parking",
   "size": "S",
   "status": "Done",
   "depends": [
    "R10"
   ],
   "description": "Escalate only when diff ≤ N after tier 1; park failures with reason code. (decomp.wtf) Park after 4 no-progress attempts; tune from R01 logs.",
   "done_when": "Escalation threshold configurable; parked list with reasons.",
   "notes": "s90b: offline implementation only; --strong-tier requires --cheap-tier. TIER_POLICY strong config: Sonnet, <=4 diff lines after cheap, at most 4 calls, CLI budget $0.50/call. Four consecutive non-improvements across both tiers park the target (improvement resets counter). Threshold is conservative half the cheap cutoff, provisional pending approved measurements. attempts.jsonl stores parking reason/draft; parked subcommand lists latest state. Repeated strong routing skips parked models unless --retry-parked; MATCH clears parking. No model calls or twin sweep. Mock tests cover escalation, stop/reset, parking and claim release; all existing gates retained."
  },
  {
   "id": "R12",
   "order": 13,
   "phase": "P3",
   "title": "Lessons file",
   "size": "S",
   "status": "Done",
   "depends": [
    "R08"
   ],
   "description": "Short curated list of transforms that worked (byte cast, union views…), injected into the cached prompt prefix.",
   "done_when": "Lessons file ≤ 1k tokens; added to prefix; updated from accepted matches.",
   "notes": "s90b: docs/matching-lessons.md curated from six accepted commits: byte-index signedness, compound addition operand order, existing indirect-call tables, size-checked union views, extern renamed static data, compatible includes/declarations. 877 UTF-8 bytes; system_prompt injects into stable prefix and rejects lessons beyond a conservative 1000-byte budget before any model call. Offline tests cover injection, missing/empty file, UTF-8 size and oversize rejection; no backend calls."
  },
  {
   "id": "R13",
   "order": 14,
   "phase": "P4",
   "title": "Backend table + concurrency",
   "size": "S",
   "status": "Done",
   "depends": [
    "R06",
    "R07"
   ],
   "description": "Config of backends with concurrency limit and cost weight.",
   "done_when": "Daemon runs N workers across both vendors concurrently.",
   "notes": "s90b: --workers N / --backends comma-list; BACKEND_POLICY has concurrency limits and relative cost weights. Cheap-first round-robin waves respect global/per-backend slots. Workers get independent arguments and submit only; coordinator drains each wave before serial batch integration. Time/cost stops between waves; pending matches flush on stop or worker error. Pool mode is separate from cheap/strong tier routing. Offline barrier test proves both vendors overlap while integration waits; fake errors/caps/empty work/CLI validation covered. No model/backend calls, no paid throughput measurement."
  },
  {
   "id": "R14",
   "order": 15,
   "phase": "P4",
   "title": "Cross-vendor retry",
   "size": "S",
   "status": "Done",
   "depends": [
    "R13",
    "R11"
   ],
   "description": "On failure, retry once on the other vendor with the previous best diff.",
   "done_when": "Cross-retry rate and success logged.",
   "notes": "2026-10-28 s90c: offline only. Explicit --cross-vendor-retry BACKEND in serial backend mode; requires a different vendor and rejects stub, tier routing and pool combinations. One alternate call after a miss (none on MATCH or zero attempts), seeded with retained best draft/diff in separate scratch. Per-call cross-primary/cross-retry logs and candidate reports exclude duplicate submissions; unknown cost remains unknown. Mock tests and full build gates pass; no model calls or learned-routing claims."
  },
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
   "done_when": "Routing report from attempts.jsonl; router uses it."
  },
  {
   "id": "R16",
   "order": 17,
   "phase": "P5",
   "title": "Stop conditions",
   "size": "S",
   "status": "Done",
   "depends": [
    "R08"
   ],
   "description": "--until TIME, --max-attempts, graceful drain of in-flight work. Stop rule shares the 4-no-progress park threshold (R11).",
   "done_when": "Daemon stops cleanly on each condition.",
   "notes": "s87: --targets/--max-targets/--until/--max-usd, checked between targets (6ec7292). --max-attempts per target is the existing --attempts; R11 no-progress park not wired."
  },
  {
   "id": "R17",
   "order": 18,
   "phase": "P5",
   "title": "Claude 5-hour % gate",
   "size": "M",
   "status": "Backlog",
   "depends": [
    "R16",
    "R06"
   ],
   "description": "Read 5-hour usage between dispatches; 85% stop dispatching to Claude, 95% hard stop. Method of reading usage UNVERIFIED.",
   "done_when": "Gate tested with a low threshold."
  },
  {
   "id": "R18",
   "order": 19,
   "phase": "P5",
   "title": "OpenAI dollar cap",
   "size": "XS",
   "status": "Backlog",
   "depends": [
    "R16",
    "R07"
   ],
   "description": "Sum per-call cost; stop OpenAI dispatch at --max-openai-usd.",
   "done_when": "Cap honoured in a test run."
  },
  {
   "id": "R19",
   "order": 20,
   "phase": "P5",
   "title": "Auto handoff",
   "size": "XS",
   "status": "Backlog",
   "depends": [
    "R16"
   ],
   "description": "Daemon writes HISTORY handoff line from its counters (before/after INCLUDE_ASM, tokens, cost).",
   "done_when": "Handoff line appended at end of run."
  },
  {
   "id": "R20",
   "order": 21,
   "phase": "P6",
   "title": "Batched integration",
   "size": "M",
   "status": "Done",
   "depends": [
    "R08"
   ],
   "description": "Verify several accepted candidates per ninja build; bisect only on failure. Bisection also auto-reverts header/struct changes that break existing matches.",
   "done_when": "Matches per build hour measured before/after.",
   "notes": "s87: quick win done: integrate skips baseline gates when build_key() equals try/matching/green.json from the last passing gate set; verified live (ratio_sel_sub baseline skipped, 1 ninja gate instead of 2). s88: done. matching.py integrate-batch (and match_daemon run --batch N) rescores each candidate, gates all MATCHes in one build, bisects only on failure and never rebuilds a set already known to fail; integrate = batch of one. Measured: before (s87, per target) 2 gate builds/target, ~100 s, ~36 matches per build-hour at best; skip-baseline 1 build/target. After: N clean MATCHes cost 1 build (+1 baseline if tree changed), failures cost ~log2 N extra. Live s88 batch over 34 submitted tasks: 2 rescored MATCH, 3 builds, 27 s wall incl. 34 rescores, 1 integrated (DTR_Finish), 1 rejected (dtx_def_rcvcbf). Sample is small; re-measure on the next daemon sweep with --batch."
  },
  {
   "id": "R21",
   "order": 22,
   "phase": "P6",
   "title": "Family batching in prompts",
   "size": "S",
   "status": "Backlog",
   "depends": [
    "R03",
    "R05"
   ],
   "description": "Send similar functions together sharing declarations in one prompt.",
   "done_when": "Tokens per match compared vs single-target prompts."
  },
  {
   "id": "R22",
   "order": 23,
   "phase": "P7",
   "title": "Matching MCP server",
   "size": "M",
   "status": "Backlog",
   "depends": [
    "R04"
   ],
   "description": "REA-style typed tools (get_target_bundle, run, status, heartbeat) with compact schemas, for interactive Claude/Codex sessions on hard targets.",
   "done_when": "Both CLIs call the same tools; worker guide shrinks."
  },
  {
   "id": "R23",
   "order": 24,
   "phase": "P7",
   "title": "Setup command",
   "size": "S",
   "status": "Backlog",
   "depends": [
    "R22"
   ],
   "description": "tools/match_setup.py registers the MCP server and worker instructions for Claude and Codex identically.",
   "done_when": "Fresh checkout configured with one command."
  },
  {
   "id": "R24",
   "order": 25,
   "phase": "P7",
   "title": "Docs + CONTEXT update",
   "size": "XS",
   "status": "Backlog",
   "depends": [
    "R19",
    "R23"
   ],
   "description": "Replace paste-prompt workflow in parallel-matching.md with daemon usage.",
   "done_when": "Docs describe daemon start/stop and budgets."
  },
  {
   "id": "R25",
   "order": 9,
   "phase": "P3",
   "title": "Twin and look-alike reuse",
   "size": "M",
   "status": "Done",
   "depends": [
    "R04"
   ],
   "description": "(decomp.wtf idea) Hash each function's normalized asm (registers, addresses, immediates masked). Exact twins of matched functions get the matched C with symbols swapped and go straight to verify (cmpfn + full ELF), no model call. Near twins seed the R04 bundle with the closest matched C. First deliverable: report twin/near-twin group counts among remaining INCLUDE_ASM before building further. Done 2026-10-28: tools/match_twins.py (report/of), docs/matching-twins.md: exact 960 groups, 88 unmatched with matched twin, 396 all-unmatched groups (1,483 fns). Twin C goes into bundles; first twin (tex_select_sub) matched via daemon with haiku in 1 attempt. Automatic symbol-swap without a model not built (UNVERIFIED value).",
   "done_when": "Group-count report produced; exact twins verified without model calls; near-twin seed available to bundles."
  }
 ]
}
};
