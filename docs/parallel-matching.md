# Matching operating manual

Shared-queue matching: how to run, budget, integrate, recover. Old long text (R-numbered experiments, dated validation, legacy
two-worker procedure, R21 prompt context, R89 repair detail, cost-control history): [archive](archive/parallel-matching-2026-11-04.md).
Scratch paths and cleanup: [scratch-lifecycle.md](scratch-lifecycle.md). Dashboard: [matching-dashboard.md](matching-dashboard.md).

## Rules

- Main checkout only (`tools/matching.py` refuses worktrees). Queue, attempts, drafts, logs are local and ignored: never commit
  them or delete lock files. Cooperative protocol, not a sandbox.
- Queue claims ≠ CONTEXT ownership rows. Tracked edits need a claimed row; queue integration uses its own exclusive lock instead of
  the **Matching / automatch** row, but legacy sweeps/applies must not run alongside queue workers or integration.
- Shared compiler/decompiler/header/config changes: let workers finish first. The runner refuses dirty matching inputs.
- Paid or model work only within an approved target set, backend and spend scope. Nothing here authorizes spend.
- Never `pkill -f wibo`, delete locks, steal claims, or restart over an `integrating`/`verified` task. Ctrl-C is not a
  transactional stop: confirm the run's processes ended, inspect the queue, then recover.

## Store

All state is `try/matching/matching.db` (SQLite WAL, `tools/match_db.py`; one `BEGIN IMMEDIATE` transaction per transition).

| Table | Holds |
|---|---|
| `targets` | queue (`queued=1`), status, owner/token, heartbeat, phase, best diff/draft, ladder tiers, parking, integration failure, commit |
| `attempts` | every scored attempt / policy / result row (`match_db.iter_attempts`) |
| `runs` | run records (purpose, pid, status, settings, summary) |
| `drafts`, `meta` | draft text by hash, key/value |

Target status: available, claimed, running, submitted, blocked, integrated, excluded, rejected (+ transient integrating, verified).
`try/am/<fn>.c` keeps automatch best drafts. `queue.json`, `attempts.jsonl`, ladder `state.json`, `try/am/results.txt` are frozen
history (`match_db.py migrate` refuses re-import after cutover without `--force`). Inspect without JSON parsing:

```sh
python3 tools/matching.py status [--target TU/FN]
python3 tools/matching.py query --max-diff 4 --status submitted --unparked --tu TU --limit 20 --json
python3 tools/match_db.py stats
```

## Ways to run work

| Path | Use | Entry |
|---|---|---|
| Dashboard Pipeline tab | default: CPU ladder, local Qwen, or CLI model; then **Integrate**, which also integrates queue MATCHes left `submitted` by the daemon/supervisor (`tools/match_queue_integrate.py`) | [dashboard](matching-dashboard.md#pipeline-tab) |
| Ladder CLI | same engine from a shell | `tools/match_ladder.py run TARGETS.txt [--tiers 0-5] [--llm --llm-calls N --llm-provider codex\|claude\|gemini] [--max-diff 8] [--perm-time S]`; `report`; `integrate [--all]` |
| Daemon | queue-claiming session with tier 0, backend model calls, integration | `tools/match_daemon.py run …` |
| Supervisor | unattended bounded rounds of tool-using Claude/Codex workers | `tools/match_supervisor.py` |
| Manual queue | hard targets, recovery, interactive workers | `tools/matching.py …` (below) |

**Ladder tiers** (stop at first MATCH): t0 m2c + automatch variants · t1 twin-shape repair · t2 deterministic CPU repair of best draft
· t3 time-capped permuter (near misses) · gate (0 < diff ≤ `--max-diff`, not parked, best C not already sent) · t4 model refinement
(opt-in, call-capped) · t5 t2+t3 on the improved draft. State is in `matching.db`; reruns resume after the last finished tier and
never resend unchanged C. A MATCH is a candidate until `integrate` passes the gates.

## Manual queue commands

```sh
python3 tools/matching.py seed --limit 30            # shortest unqueued game targets; or: seed TU/FN
python3 tools/matching.py index-catalog          # R160: queue every game-code INCLUDE_ASM function (the dashboard does this itself)
python3 tools/matching.py claim --owner OWNER        # → target + token; --max-diff N = model band only (R181)
python3 tools/matching.py bands [--max-diff 60] [--limit 20] [--json]   # R181: band counts + claim order, read-only
python3 tools/matching.py rescore [TU/FN ...|--seeded] [--jobs 6] [--apply]   # R199: TU-context rescore of stored drafts with the current compiler; --apply stores it even when higher
python3 tools/matching.py run TU/FN --owner OWNER --token TOKEN [--draft /abs/scratch/FN.c]
python3 tools/matching.py heartbeat TU/FN --owner OWNER --token TOKEN
python3 tools/matching.py recover TU/FN --expected-owner OWNER --reason 'why'   # heartbeat ≥120 s old; --force only after confirming the worker stopped
python3 tools/matching.py integrate TU/FN --owner OWNER      # or integrate-batch T1 T2 … / --all-submitted
python3 tools/matching.py finish|rollback|reopen TU/FN …     # verified→commit, undo, rejected→available
python3 tools/matching.py mark-integrated TU/FN --commit SHA --reason 'why'   # matched outside the runner
python3 tools/matching.py reconcile [--apply]                # tasks whose function already left INCLUDE_ASM
```

- `run` re-checks compiler/decompiler smoke, keeps all evidence, and leaves a scored draft `submitted` (even `diff=N` is
  provisional); smoke failures become `blocked`. A changed draft needs another `run`. Claims never expire or move silently.
- `seed`/`claim` mark handwritten asm, SDK/library code (`config/library_tus.txt`: TU names and `fn` name patterns) `excluded`: libraries stay asm. `index-catalog` (run by both dashboards at start) also syncs the queue to source: rows whose function left INCLUDE_ASM in HEAD become integrated (`reconcile`, K&R definitions included), open library rows excluded.
- `integrate-batch` re-scores each candidate, gates all MATCHes in one build, bisects only on failure; accepted targets end
  `verified` together: commit their TUs in one commit, then `finish` each. `integrate` is a batch of one.
- Workers get TARGET, OWNER, TOKEN, an absolute scratch path and an attempt limit, and follow [matching-worker.md](matching-worker.md).

## Batch staging and integration workflow

To avoid waiting ~48 s for a full `ninja` build and commit after every single matched function, interactive
and multi-target sessions stage and accumulate candidates in parallel before gating:

```sh
# Verify candidates in parallel across CPU cores (~0.3 s/fn) via tucmp without touching src/ or running ninja:
python3 tools/match_queue_integrate.py stage TU/FN1 TU/FN2=path/to/draft.c [--jobs N]

# Stage and automatically flush/integrate all waiting MATCHes once a threshold is met (single build & commit):
python3 tools/match_queue_integrate.py stage TU/FN1 TU/FN2 --flush [--min-batch 4]

# Or integrate all waiting submitted MATCHes manually in one locked gate:
python3 tools/match_queue_integrate.py integrate --result try/scratch/integrate.json
```
`stage` unparks a target it verifies as a MATCH (R211; JSON `unparked`): integration only takes unparked submitted MATCHes,
and an R182 park left by an earlier model visit would otherwise keep it out of the flush.

- `stage` checks each candidate in isolated TU context (`tools/tucmp.py`). Passing `diff=0` candidates are recorded
  in `matching.db` as `queued=1, status='submitted', result='MATCH'`.
- Drafts are resolved from explicit specification (`TU/FN=/path/to/draft.c`), `--draft`, `try/am/<fn>.c`, or the best
  recorded draft in `matching.db`.
- Near-misses (`diff > 0`) and compile errors are reported in the JSON output without affecting the queue.
- When `--flush` is passed, `integrate_queue` triggers if the total count of waiting candidates is >= `--min-batch` (default 1).

## Integration gates

Current-TU re-score → full `ninja` byte-identical ELF → `tools/coverage.py --check` → path-limited commit. `ninja` takes about
48 s. Never pushes. Without `--commit` a replacement stays `verified` and can block later integration until finished or rolled back.

## Daemon

```sh
python3 tools/match_daemon.py run --help | parked | report
python3 tools/match_daemon.py run --target TU/FN --owner OWNER --attempts 0 --perm-time 0 --max-targets 1   # CPU-only: not a dry run, can integrate
python3 tools/match_daemon.py run --targets FILE --max-targets N --until HH:MM [--batch N] [--commit] [--cheap-tier --max-usd X]
```

Seed first (`seed TU/FN`; the daemon never seeds). Run foreground, redirect the log, from clean inputs with a free Match row or
`--row-owner EXACT_OWNER`. It heartbeats every 15 s and writes phases (`tier0`, `model`, `build-gates`, `committing`) for the dashboard.
The final log record is a `handoff` JSON; HISTORY is appended only with `--docs-owner` for a claimed Docs row. It claims no rows.

| Control | Bounds |
|---|---|
| `--attempts N` | model proposals per target (cheap mode ≤ 3) |
| `--max-calls N` | global model-call cap, checked before every call (`global-call-cap`, not parked) |
| `--max-targets N` / `--count N` / `--targets FILE` | scope (a file replaces count) |
| `--until HH:MM` | no new target after the local deadline; in-flight work drains |
| `--max-usd X` | no new target once reported cost ≥ X (in-flight may overshoot; unknown cost is not zero) |
| `--max-openai-usd X` | OpenAI per-call dispatch threshold (plan-auth Codex has no dollars: blocked when set) |
| `--usage-cmd CMD` | Claude 5-hour percentage; soft 85 % drops Claude backends, hard 95 % stops; bad reading stops |
| `--retry-policy progress` | local Qwen only: one proposal, more only after a strict improvement or one repair; unchanged/worse stops and parks with a fingerprint; `--retry-reason` re-asks a parked target |
| cheap / strong | Haiku $0.10/call, strong $0.50/call soft caps; strong needs `--strong-tier` |
| `--workers N --backends LIST` | bounded backend pool (not with tier routing) |

Local backends: `local-qwen14b/32b` via Ollama ([matching/qwen-local-pair.md](matching/qwen-local-pair.md)); OpenAI direct:
[matching/openai-api.md](matching/openai-api.md). Evidence: `report` measures candidate success, not integrated acceptance;
attempt rows are described in [matching/attempts.md](matching/attempts.md).

## Supervisor

```sh
python3 tools/match_supervisor.py --models claude,codex --rounds 1                      # bounded wave, cheap worker defaults
python3 tools/match_supervisor.py --models codex --target TU/FN --retry-reason 'new concrete hypothesis' --workers 1 --batch-size 1 --batches-per-round 1
```

**Band routing (R181, default on):** model workers only get unparked targets with 0 < best diff ≤ `--max-diff` (default 60),
nearest bucket first (1–5, 6–20, 21–N; same TU preferred inside a bucket). No-draft targets wait for CPU tiers (ladder t0–t2)
and enter the band once scored; diff > 60 is never sent to a model (2026-11-20: 0 matches in 290 model attempts there). An
empty band stops the run as `no claimable work` without seeding. Exact `--target` or `--any-diff` turns routing off.
`--dry-run` logs the band plan (`matching.py bands`). Supervised band claims also take near misses other runners left `submitted`.
R198: the band uses the TU-context diff (tools/diff_causes.py, the integration splice) where its cache scored the stored draft
against the current TU source; a draft that does not compile in its TU is `tu-compile (repair first)` and is not claimed
(tools/match_tu_repair.py, R201). Re-run `diff_causes.py run` after drafts change; stale entries fall back to the stored diff.

**Visit budget (R182):** each claim is one visit. `--attempts` (default 4 = preflight + 3 model runs) is enforced by
`matching.py run` (claim `attempt_limit` = attempts + 1, the extra run kept for the supervisor's best-draft re-score). A revisit
needs fewer than `--max-visits` (default 3) earlier visits and either a lower best diff than at the last visit's start or changed
inputs; a new `--retry-reason` earns one more visit even past the cap and unparks the target. After every visit
`matching.py visit TARGET --run RUN` records the best diff after, the RESULT-line hypotheses (last 8 kept on the target and sent
to the next worker as `tried_hypotheses`) and the target's share of worker tokens/cost as a `kind=visit` attempts row; a visit
that did not improve, or one that reaches the cap, parks the target with its input fingerprint.

Defaults: 2 worker processes, 3 assignments each, ≤4 batches per round; claims recorded before launch; each target assigned once
per run and skipped later while its inputs are unchanged (`--retry-reason` allows one new attempt per input version). Deterministic
baseline/best-draft re-score first (best draft from this target's run manifests, else matching.db's retained
`best_draft_text` via `matching.py best-draft`, R191); a MATCH skips the model. All workers exit before serial integration. Bounds: `--duration`,
`--until`, `--rounds` (0 = until deadline/usage), `--usage-cmd`/`--usage-stop`. The dirty-tree stop (`inputs-dirty`) counts only matching inputs (`src/`,
`include/`, `config/`, `tools/`, `.githooks/`, `configure.py`, `docs/matching-worker.md`; R194), so Port/Docs sessions can edit
the same checkout during a run. Launch/auth failures and `rate_limit_event` stop
the run; only its own stopped workers are recovered. Logs in `try/matching/supervisor/RUN/` (`summary.json`, per-target
`evidence.json`). Claude workers: Sonnet; Codex: GPT-6 Luna/high; no automatic expensive fallback.

**Worker lockdown and prompt caching (R184):** Claude workers have no Bash. They score, read status and heartbeat only
through the `cvs2-matching` MCP server (`--mcp-config` + `--strict-mcp-config`; drafts must resolve inside the run folder),
read with Read/Grep/Glob and write only inside their own scratch (`Edit(scratch/**)`; src/include/config/tools denied).
`--worker-max-turns` (60) and `--worker-budget-usd` (3.0, 0 = off) become `claude -p --max-turns/--max-budget-usd`, beside
`--worker-timeout`. Prompt order: `STATIC_PROMPT` (byte-identical for every worker in a run), then `--family-prompts`
context, then the assignments JSON. `--add-dir` is the shared run folder and `--exclude-dynamic-system-prompt-sections` is
set, so the system prompt matches across workers too. Each worker folder keeps `prompt.txt` and `prompt-metrics.json`
(`static_prefix_sha256`); visit rows record `cache_read` (attempts extra_json). Codex workers keep the CLI path.

**Stop conditions (R183):** besides `--rounds`, deadlines, the STOP file and `--usage-cmd`/`--usage-stop` (five-hour):
`--yield-window N` (default 15, 0 = off) stops after N model visits in a row without a MATCH (≈3 scored runs per visit);
an empty model band ends as `no claimable work (pool exhausted: …)`; `--weekly-cmd CMD` (prints a weekly percent) with
`--weekly-stop` (default 85) gates rounds, batches and launches like the five-hour check and also bounds `--rounds 0`; a
failed weekly reading stops the run. Every stop drains in-flight workers and integrates their MATCHes first. `summary.json`
carries `stop_code` (`yield`, `pool-exhausted`, `weekly-usage`, `five-hour-usage`, `usage-check-failed`, `rate-limit`,
`deadline`, `stop-file`, `inputs-dirty`, …) and `matching.py record-run` writes a matching.db `runs` row (purpose
`supervisor`, stop_reason `CODE: reason`). Yield, usage, deadline and pool stops exit 0.

**Batched integration (R185):** MATCHes wait in a pending list across rounds; once `--min-batch` (default 4) are waiting,
and always at run end, one `matching.py integrate-batch` re-scores, gates (byte-identical `ninja` + coverage) and bisects only
on failure; verified TUs commit together (`Match: N via supervisor batch, +N matched (X game INCLUDE_ASM)`) and each target
is finished with that commit. Switch-table candidates go singly. Safe stops (rounds, yield, pool, usage, deadline, STOP file,
rate limit) still integrate; any other stop releases pending MATCHes with their drafts. A crash between rounds leaves them
`submitted`: the dashboard **Integrate** (`tools/match_queue_integrate.py`) picks them up.

**Draft quality gate (R186):** `tools/draft_gate.py TU/FN DRAFT.c` rejects inline asm, non-allowlisted `#pragma`
(only `divbyzerocheck on/off`), externs unknown to symbol_addrs/headers/sources/local asm labels, other function
definitions, a missing target function, top-level data definitions, and typedef/struct/union/enum names the TU or
headers already define. `match_queue_integrate.py stage` gates before tucmp (`gate_rejected` in its JSON) and
`integrate-batch` before the re-score (`quality gate: …` skip); both keep `gate_rejected` on the task (`matching.py status`).

**Digest (R188):** every supervisor exit writes `digest.md`/`digest.json` in the run folder (stop code and reason,
integrated targets and commits, game INCLUDE_ASM before → after, visits/matches/tokens/cost, cache hit rate, tokens per
match by diff band, parked targets with reasons; a crash shows `crashed` with counts from matching.db). Read one with
`python3 tools/match_digest.py [RUN_DIR|latest]`.

## Unattended runs (R187)

```sh
python3 tools/match_autopilot.py --until 07:00 [--workers N] [--max-restarts 3] [-- SUPERVISOR ARGS]
```

Needs clean matching inputs and CONTEXT.md (R194: Port/Docs WIP elsewhere is fine), a free **Matching / automatch** row and a bound (`--until`, `--duration`, `--usage-cmd` or
`--weekly-cmd`). It claims the row for the run (one commit) and releases it on exit, runs `match_supervisor.py --rounds 0`
under `caffeinate -i` in its own process group with `MATCH_ROW_OWNER` set (the supervisor and `matching.py` accept the
holder), and defaults to CPU cores / 2 workers clamped to 4–6. Only a crash (no digest, or `crashed`) restarts it, up to
`--max-restarts`, after recovering the crashed run's own claims through `matching.py recover` without `--force` (fresh
heartbeats are waited for up to `--stale-wait`, then left). Ctrl-C/SIGTERM write the STOP file, so the supervisor drains and
integrates; the wrapper removes only a STOP file it created. It never pushes. Read the run with `match_digest.py latest`.

## Handoff

Record actual tests and INCLUDE_ASM before/after, commit by file name, release rows (CONTEXT.md **Handoff**). Review daemon and
supervisor results before trusting them; a function-level MATCH alone is provisional.

## Tests

`python3 tools/test_matching.py` (claims, locks, owner/token, rollback, gates; no compiler needed) and
`python3 tools/test_match_isolation.py` (real compiler smoke + protected-file isolation) are both required when changing queue or
isolation behavior. Full suite: `python3 -m unittest discover -s tools -p 'test_*.py'`.
