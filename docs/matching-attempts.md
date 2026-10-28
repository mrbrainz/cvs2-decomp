# Matching attempt log (roadmap R01)

`tools/matching.py run` appends one JSON line per scored attempt to
`try/matching/attempts.jsonl` (local, ignored). Writes are single `O_APPEND`
writes, safe for concurrent workers. Every record has all fields; unknown = `null`.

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
| kind | `call` (one model call), `cpu` (one tier-0 pass), `summary` (matching.py run submission), `park` (marker). R29+ |
| run_id | one id per target run (daemon `RUN_ID`/`MATCH_RUN_ID`); links calls/cpu to their summary. Manual runs get their own. R29+ |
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
