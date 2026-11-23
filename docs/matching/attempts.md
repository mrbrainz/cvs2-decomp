# Matching attempt log (roadmap R01)

Every scored attempt is a row in the `attempts` table of `try/matching/matching.db` (local, ignored; R143/R144; the old
`attempts.jsonl` is frozen history and paths ending `attempts.jsonl` resolve to the sibling `matching.db`). Writes are atomic
transactions, safe for concurrent workers. Read with `match_db.iter_attempts()` / `attempts_since()`. Every record has all fields;
unknown = `null`.

| Field | Meaning |
|---|---|
| time | UTC ISO timestamp |
| target | `tu/function` |
| owner | queue owner name |
| tier | pipeline tier (`0` automatch/permuter, `1` cheap model, `2` strong model); caller-supplied |
| model | model/backend id; caller-supplied |
| tokens_in, tokens_out, cost_usd | usage for this attempt; caller-supplied |
| wall_s | runner wall time, seconds |
| diff_before | task result before this attempt (e.g. `diff=7`, `m2c`, null) |
| diff_after | result after (`MATCH`, `diff=N`, smoke result) |
| outcome | `submitted`, `blocked`, `error` |
| evidence | manifest path (or worker log on error) |
| limitations | what is unproven / why it failed (UNVERIFIED notes) |
| kind | `call` (one model call), `cpu` (one tier-0 pass), `summary` (matching.py run submission), `park` (marker), `tucmp` (R232: one TU-context score from `tools/tucmp.py --record OWNER TOKEN` on the caller's claim; diff_after MATCH / diff=N / compile, outcome match / diff / compile, evidence `sha256:` of the draft; no cost, not counted as a run), `visit` (R182: one supervised visit; tokens = the target's share of its worker process, Codex aggregate only, diff_before/after = best diff at visit start/end, outcome improved/parked/match). R29+ |
| run_id | one id per target run (daemon `RUN_ID`/`MATCH_RUN_ID`); links calls/cpu to their summary. Manual runs get their own. R29+ |
| session | one id per `match_daemon.py run` invocation (`MATCH_SESSION_ID`); groups a run's targets for totals. Absent before R55 |
| attempt_id | unique per record. R29+ |

Callers pass metadata with `run --tier --model --tokens-in --tokens-out --cost-usd --limitations`.

## Counting (R29; tools/match_telemetry.py)

`match_daemon.py report` and the dashboard both use `match_telemetry.aggregate`.
Only `call` and `cpu` records are attempts; `summary` rows repeat a run's score and
cost and are counted separately (`summaries`, `summary_matches`), never added to
cost. `park` rows are markers. `matched_targets` counts distinct targets, so repeated
matches of one target are not double-counted. Unknown cost/tokens stay unknown
(`unknown_cost`, `unknown_tokens`), never zero.

Pre-R29 rows have no `kind`; it is inferred (`model-match/fail` → call, tier0
`match/fail` → cpu, `parking` → park, `submitted/blocked/error` → summary) and the
row counts as `legacy`. A row that matches none is `incomplete`: visible, not an attempt.
`unlinked_summaries` = summaries with no call/cpu record in the same run (legacy:
same tier+target). Before R29, serial `run --backend` (incl. pool and learned routes)
logged only the summary, so those historical model calls are missing, not fabricated;
manual and supervisor worker runs remain summary-only by design (no usage reported).

## Token efficiency (R57)

Call records preserve `cache_read` (input tokens served by cache). `tokens_in`
is total input including those cache reads. Missing cache usage stays null.
A `result` record links the terminal daemon outcome and optional commit (`evidence`)
to the same target `run_id`; it is neither a scored attempt nor billable usage.
Batch MATCHes receive a result only after integration resolves. A provisional
function MATCH or a verified but uncommitted source is not an integrated match.

`python3 tools/match_daemon.py report`
adds `_efficiency.by_backend` and `_efficiency.by_target_run` to the JSON report.
A target run is the existing per-target `run_id`, not an entire daemon invocation.
Each group reports calls, function matches, integrated matches, total input,
cache reads, input excluding cache reads, output, and `per_integrated_match`
ratios (including calls). Submission summaries and result records never add usage.
Mixed-backend target runs contribute a successful denominator to each participating
backend; those denominators can overlap and must not be added across backends.
Missing terminal evidence yields null integrated totals and ratios, with an
`unknown_integration_runs` count; zero integrated matches also yields null ratios.
Missing token fields yield null totals and ratios for that field. Invalid cache
counts cannot produce a cache-excluded input estimate.

These are token counters, not dollar charges or ChatGPT plan allowance estimates.
Input excluding cache reads still includes cache writes. Historical shared logs
without cache/result records cannot reconstruct these fields. The s94 raw call
log recorded Codex 318434 input / 237312 cache reads / 81122 excluding cache reads,
and Sonnet 41855 / 3721 / 38134; the offline regression uses equivalent totals.
Dashboard presentation remains coordinated separately with R55; its existing
candidate statistics retain their shape and ignore terminal result records.
