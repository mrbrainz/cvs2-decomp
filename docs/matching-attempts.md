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

Callers pass metadata with `run --tier --model --tokens-in --tokens-out --cost-usd --limitations`.
