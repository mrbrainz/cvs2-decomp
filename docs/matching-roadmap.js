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
  },
  {
   "id": "P8",
   "name": "Live dashboard: usability and completeness"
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
   "status": "Done",
   "depends": [
    "R16",
    "R07"
   ],
   "description": "Sum per-call cost; stop OpenAI dispatch at --max-openai-usd.",
   "done_when": "Cap honoured in a test run.",
   "notes": "2026-10-28 s90e: offline --max-openai-usd dispatch threshold for run/try, shared per-call OpenAI accounting across serial, cross-vendor and pool paths. Lock serializes OpenAI calls; Claude/CPU work continues. Costs must be explicitly supported by backend; current plan-auth Codex blocks before dispatch because dollar cost is unknown. Unknown/invalid cost or transport error prevents subsequent OpenAI calls. Last response may overshoot; no hard billing ceiling or reservation claimed. Fake-backend tests cover threshold, concurrency, cross-vendor retention, zero/invalid caps and unknown costs; no external model calls."
  },
  {
   "id": "R19",
   "order": 20,
   "phase": "P5",
   "title": "Auto handoff",
   "size": "XS",
   "status": "Done",
   "depends": [
    "R16"
   ],
   "description": "Daemon writes HISTORY handoff line from its counters (before/after INCLUDE_ASM, tokens, cost).",
   "done_when": "Handoff line appended at end of run.",
   "notes": "2026-10-28 s90f: automatic CONTEXT-format handoff for serial/pool completion, stops and exceptions; actual per-call tokens/cost preserve unknowns and avoid submission double counting. Appends only for an exact claimed Docs owner checked at write time, otherwise emits for coordinator. Offline tests use fake backends and temporary HISTORY files; no live calls authorized."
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
   "status": "Done",
   "depends": [
    "R04"
   ],
   "description": "REA-style typed tools (get_target_bundle, run, status, heartbeat) with compact schemas, for interactive Claude/Codex sessions on hard targets.",
   "done_when": "Both CLIs call the same tools; worker guide shrinks.",
   "notes": "2026-10-28 s90g: offline stdlib stdio server tools/match_mcp.py provides typed get_target_bundle/run/status/heartbeat for supplied claims, with compact results and existing queue/runner gates. Read-only bundle avoids hidden scored attempts; scratch paths confined after symlink resolution. Worker guide shortened; CLI fallback retained. Protocol/adapter tests use temporary queues and fake runners; actual stdio-process handshake/discovery tested with both client identities. 2026-10-28 s90h: user-authorized isolated real CLI acceptance passed with Codex 0.165.0 and Claude Code 2.1.236. Each called status/heartbeat/get_target_bundle/run/status against its own synthetic queue with the production server/runner and a fake scorer; submitted diff=3 confirmed. Temporary invocation configs only, no persistent registration or production matching work. Claude reported $0.0368246; Codex dollar cost unknown. R23 setup stays separate."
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
  },
  {
   "id": "R26",
   "order": 27,
   "phase": "P8",
   "title": "Dashboard: double-click launcher",
   "size": "S",
   "status": "Backlog",
   "depends": [],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py"
   ],
   "description": "Provide a checked-in macOS Finder launcher for the local dashboard, plus an equivalent single terminal command. Resolve the checkout relative to the launcher so paths with spaces and any working directory work. Check the supported Python runtime and show actionable missing-runtime errors; open the browser automatically after readiness. No compiler, game build or model account should be needed to view existing telemetry. Keep the local server as an implementation detail for ordinary users.",
   "done_when": "From Finder in a checkout with spaces in its path, double-click starts the dashboard and opens the correct URL without typing commands; terminal launch also works from another directory; missing Python produces readable instructions without silently installing anything."
  },
  {
   "id": "R27",
   "order": 28,
   "phase": "P8",
   "title": "Dashboard: predictable start, reopen and stop",
   "size": "S",
   "status": "Backlog",
   "depends": [
    "R26"
   ],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py"
   ],
   "description": "Define ownership and lifecycle for the local server. Reopening the launcher should reuse a healthy dashboard for this checkout rather than create duplicates. Distinguish another checkout and unrelated services on the port; choose a free port and communicate the actual URL when needed. Provide an obvious safe stop action/status, document whether closing a tab stops the server, and clean up only processes this launcher owns. Do not make a persistent login service by default.",
   "done_when": "Repeated launches reuse one server; occupied-port and other-checkout scenarios open the right dashboard; a user can stop and relaunch without finding PIDs or killing unrelated Python processes; closing-tab and terminal behaviour are explicitly documented and tested."
  },
  {
   "id": "R28",
   "order": 29,
   "phase": "P8",
   "title": "Dashboard: stable refresh and accessible navigation",
   "size": "S",
   "status": "Backlog",
   "depends": [],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py"
   ],
   "description": "Replace full table/filter rebuilds on each poll with updates that preserve keyboard focus, selection, scroll position and inspection. Persist useful search, status and selected-target state across refresh/reload. Improve active versus idle wording, human-readable heartbeat ages and empty/error states; provide keyboard access to attempt inspection and accessible status indicators. Check narrow-window layout and long function/owner names.",
   "done_when": "While polling, a keyboard user can filter, move between rows and inspect targets without focus or scroll jumps; filters and selection survive refresh/reload; pause/resume and disconnection are unambiguous; desktop and narrow layouts pass documented browser and accessibility checks."
  },
  {
   "id": "R29",
   "order": 30,
   "phase": "P8",
   "title": "Dashboard: complete, consistent attempt telemetry",
   "size": "M",
   "status": "Backlog",
   "depends": [],
   "row": "Matching / automatch",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py",
    "docs/matching-attempts.md",
    "tools/matching.py",
    "tools/match_daemon.py",
    "tools/match_supervisor.py"
   ],
   "description": "Audit daemon, supervisor, manual queue runs and CPU tiers for telemetry gaps before adding headline statistics. Define stable run/attempt identifiers, timestamps and call-versus-summary semantics shared by reports and dashboard. Reuse a common read-only aggregation layer instead of duplicating match_daemon.report exclusions. Preserve existing logs and disclose missing historical coverage; distinguish unknown usage/cost from zero and candidate matches from verified/committed results. Any changes to shared producers require the Matching / automatch ownership row and coordination with active work.",
   "done_when": "Offline fixtures for every supported producer agree between CLI report and dashboard without double-counting summaries, retries or repeated target matches; incomplete legacy records stay visible as incomplete; no historical costs/tokens are fabricated; required producer changes are separately verified without paid calls."
  },
  {
   "id": "R30",
   "order": 31,
   "phase": "P8",
   "title": "Dashboard: worker and run activity view",
   "size": "M",
   "status": "Backlog",
   "depends": [
    "R29"
   ],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py",
    "docs/parallel-matching.md",
    "tools/match_supervisor.py",
    "tools/match_daemon.py"
   ],
   "description": "Show active runs/workers, owner/backend/model when recorded, current target, elapsed time, heartbeat freshness and last outcome. Surface supervisor/daemon stop reasons, parked targets and the candidate-to-integration gate stages using recorded events. Distinguish idle, stale/unknown and confirmed stopped; do not infer process death from heartbeat age. Keep the viewer read-only and avoid exposing claim tokens or raw logs.",
   "done_when": "Fixtures and an approved observation of existing activity demonstrate active, idle, stale, stopped and integrating states; a user can trace a target from attempt through gates to commit and see stop/parking reasons; absence of metadata is labelled unknown; dashboard never dispatches or recovers work."
  },
  {
   "id": "R31",
   "order": 32,
   "phase": "P8",
   "title": "Dashboard: trustworthy project and session progress",
   "size": "M",
   "status": "Backlog",
   "depends": [
    "R29"
   ],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py",
    "tools/matching.py",
    "docs/matching-attempts.md"
   ],
   "description": "Add clearly labelled whole-project progress alongside the existing queue-only counts, using an established function inventory/INCLUDE_ASM count rather than the stale CONTEXT headline or queue size as denominator. Add time-range/run filters and committed matches over time; show attempt count, distinct targets, durations and known/unknown usage coverage separately. Historical rates require recorded timestamps; do not invent past coverage. Cache project scans so polling does not repeatedly traverse source or invoke builds.",
   "done_when": "Project totals reconcile with the chosen inventory at a documented revision/time; queue-only and project-wide measures cannot be confused; duplicate attempts do not inflate committed-match counts; range/run filters reconcile with fixture events; missing history and cost coverage are visible; no build or model invocation is needed."
  },
  {
   "id": "R32",
   "order": 33,
   "phase": "P8",
   "title": "Dashboard: target investigation and evidence summary",
   "size": "S",
   "status": "Backlog",
   "depends": [
    "R29"
   ],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py"
   ],
   "description": "Expand target inspection with chronological attempt/diff history, best versus latest result, tier/model and usage when available, parking/block reasons and integration commit. Add near-miss sorting and useful target/TU/owner/tier filters. Show a sanitized evidence-availability summary; do not turn the server into an arbitrary file browser or serve source, assembly, claim tokens, raw manifests or nested recovery records.",
   "done_when": "A near-miss target can be found, sorted and inspected from first attempt to latest result and commit where present; best and latest scores are distinct; missing evidence is explicit; keyboard interaction works and HTTP boundary tests prove repository/scratch files and secrets remain inaccessible."
  },
  {
   "id": "R33",
   "order": 34,
   "phase": "P8",
   "title": "Dashboard: resilient polling and bounded data access",
   "size": "M",
   "status": "Backlog",
   "depends": [],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py"
   ],
   "description": "Make malformed/unexpected queue and attempt data fail gracefully without blanking the page or crashing a handler. Bound history payloads and support pagination/incremental or cached log reads with explicit retention/window semantics. Handle log growth, truncation/rotation and queue replacement; prevent overlapping requests, back off on failure and reduce work for hidden/paused tabs. Keep loopback binding and restrict accepted host/origin behaviour as appropriate for a local viewer.",
   "done_when": "Offline cases cover wrong field types, partial append, malformed queue, replacement, log rotation and histories beyond a representative large fixture; handlers remain responsive with bounded payload/read costs; the UI retains the last good data with a clear stale indicator; HTTP routes remain read-only and expose no secrets."
  },
  {
   "id": "R34",
   "order": 35,
   "phase": "P8",
   "title": "Dashboard: user handoff and release checklist",
   "size": "S",
   "status": "Backlog",
   "depends": [
    "R26",
    "R27",
    "R28",
    "R30",
    "R31",
    "R32",
    "R33"
   ],
   "row": "Live dashboard",
   "read": [
    "docs/matching-dashboard.md",
    "tools/match_dashboard.py",
    "docs/matching-dashboard.html",
    "tools/test_match_dashboard.py",
    "CONTEXT.md",
    "docs/backlogs.html",
    "docs/parallel-matching.md"
   ],
   "description": "Finish the dashboard as a discoverable project tool: link launch instructions from the project entry point/backlog board and consolidate a short user guide for opening, stopping, troubleshooting and understanding metrics. Record macOS prerequisites, local-only behaviour, telemetry coverage and validation results. Perform an end-to-end walkthrough from Finder launch through viewing updates and stopping; do not require paid matching runs or cloud publication for acceptance.",
   "done_when": "A user following the short guide can launch, reopen, interpret idle/live data, inspect a target, handle a missing-runtime/occupied-port error and stop the dashboard without developer assistance; launcher/server/UI checks pass; links are discoverable and ownership/HISTORY handoff is complete."
  }
 ]
}
};
