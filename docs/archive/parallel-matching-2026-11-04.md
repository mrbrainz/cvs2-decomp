> Archived 2026-11-04: the full pre-rewrite text of docs/parallel-matching.md (layered history, R-numbered sections, validation narratives). The current guide is docs/parallel-matching.md; read this only for historical detail.


# Parallel matching operating manual

Scratch paths, lifecycle manifests, shared context caching and preview-first GC:
[Scratch lifecycle](scratch-lifecycle.md). Canonical queue/draft paths remain stable.

For a read-only live view, double-click **Matching Dashboard.command** in the
checkout root (or run it from a shell). See the [dashboard guide](matching-dashboard.md).


## Unified store (R143/R144)

All matching state lives in **`try/matching/matching.db`** (SQLite, WAL, `tools/match_db.py`);
there is no `queue.json`, `attempts.jsonl`, ladder `state.json` or `try/am/results.txt` any more
(the old files are frozen history; `match_db.py migrate` refuses to re-import after cutover unless `--force`).

| Was | Now |
|---|---|
| queue.json tasks | `targets` rows (`queued=1`); `Queue.state()` yields the same dict, saved in one `BEGIN IMMEDIATE` transaction |
| attempts.jsonl | `attempts` table; `match_db.iter_attempts()` / `attempts_since()`; paths ending `attempts.jsonl` resolve to the sibling `matching.db` |
| ladder state.json (`--state` is now ignored) | `targets.tiers_json`, `sent_fps_json`, `extra_json._ladder`; best score feeds `best_diff` |
| try/am/results.txt | `extra_json._am` via `tools/match_results.py` (`read_lines`, `record_result`, `rewrite_results`) |

Draft files try/am/*.c and the per-run scratch folders are unchanged until R145.
Candidate query, no JSON parsing: `python3 tools/matching.py query --max-diff 4 --status submitted --unparked --tu TU --limit 20 --json`.
Dashboard: queue/attempts panels read the store; the ladder grid and local-run progress still read per-run files until R146.

The shared queue replaces the fixed two-worker assignment procedure.
Use the **main checkout** in both applications. `tools/matching.py` automatically
locates `try/matching` in the main repository; worktree execution is refused.
Queue state, attempts, manifests, drafts and logs are local/ignored. Do not commit
them or delete lock files. This is a cooperative protocol, not a security sandbox.
All matching sessions must follow it; a legacy session must finish/release its
Match ownership claim before queue integration. Never run legacy apply/sweeps
alongside queue workers. Shared compiler/decompiler/header changes also require
workers to finish first. The runner refuses dirty matching source/context inputs.

## Start a bounded daemon run

`tools/match_daemon.py run` is the primary automated path: the coordinator claims
queue work, runs CPU tier 0, asks a backend for C only, scores it locally, submits
results, and integrates provisional MATCHes through the runner's full-build and
coverage gates. Model backends have no tools. Run from the main checkout with
clean matching inputs, a free Match row (or your exact claimed owner passed as
`--row-owner`), and no legacy sweep or foreign integration in progress. Claim
ownership under CONTEXT.md before making tracked edits; do not edit shared inputs
while a run is active. Queue claims and CONTEXT ownership rows serve different
purposes; the daemon does not claim/release CONTEXT rows.

The commands below document capabilities; execute paid work only within an
approved target/payload, backend and spend scope. Prior R10 pilot and twin-sweep
restrictions remain. The completed R21 three-call experiment authorizes no further
model calls. No background service or client registration is installed by running
help/status commands.

### Check and prepare

```sh
python3 tools/match_daemon.py run --help
python3 tools/matching.py status
python3 tools/match_daemon.py parked
python3 tools/match_daemon.py report
```

Review previous evidence before selecting targets. If an approved target is not
queued, add it explicitly with `python3 tools/matching.py seed TU/FUNCTION`.
The daemon does not seed automatically. An omitted `--target` selects available
queue work; use an exact target or a reviewed target file to bound scope.

R23 setup is optional for interactive workers; headless daemon backends do not
need MCP registration. Preview `python3 tools/match_setup.py`; only when client
configuration is authorized, `python3 tools/match_setup.py --apply` writes
project-local Claude/Codex registrations and common worker routing. It starts no
worker. See [worker/setup guide](matching-worker.md#coordinator-setup-not-a-worker-step).
Neither client has been persistently configured by the recorded R22/R23 checks.

### Launch (examples, not run authorization)

A one-target CPU-only pass runs tier 0 without any model calls. It can still
submit and integrate a CPU MATCH, so this is **not a dry run**:

```sh
python3 tools/match_daemon.py run --target TU/FUNCTION --owner daemon-cpu-SESSION \
  --attempts 0 --perm-time 0 --max-targets 1 > try/daemon-cpu-SESSION.log 2>&1
```

For an approved cheap-tier target, use an explicit owner and bounded target/call
allowance. Cheap routing uses Haiku regardless of `--backend`, requires tier 0,
and never escalates unless `--strong-tier` is also explicitly enabled:

```sh
python3 tools/match_daemon.py run --target TU/FUNCTION --owner daemon-cheap-SESSION \
  --cheap-tier --attempts 1 --max-targets 1 --max-usd 0.10 \
  > try/daemon-cheap-SESSION.log 2>&1
```

For a reviewed list (`TU/FUNCTION` per line, `#` comments allowed), use
`--targets FILE --max-targets N`; `--count` is ignored when a file is supplied.
`--until HH:MM` uses the host's local clock and stops starting new targets at the
deadline. Choose a future local time and confirm the host timezone. `--batch N`
collects MATCHes for one serial integration build. `--workers N --backends LIST`
is the separate bounded backend-pool mode described below; it cannot be combined
with cheap/strong tier routing. Finish all readers before integration.

While a target is in tier 0 or waiting on model calls, the daemon refreshes its
queue heartbeat every 15 s, so a healthy run does not show as stale in the
dashboard; beats stop before submission, recovery or on error.

R36 adds a small queue `phase`: `tier0`, `model` (tier, model, one-based
attempt/total), `build-gates`, or `committing`. Phase writes use `matching.py
phase TARGET --owner OWNER --token TOKEN --value JSON` and require the claim's
owner/token. JSON `null` clears it. Unknown fields are discarded and malformed
model metadata is rejected; paths, prompts and logs are not phase fields. The
daemon sets phases around work and clears them on submit, recovery and errors.
Phase reporting failure never bypasses matching gates or fails a run. Older or
manual workers have no phase and the dashboard labels it unknown. Batch gating
and committing update only candidates still owned by that coordinator.


Without `--commit`, a successfully integrated replacement remains `verified`
for review; this can leave a changed source TU and block later integration until
finished or rolled back. With `--commit`, the daemon makes
a source-path-limited commit and finishes the queue record. Review all results;
a function-level MATCH alone is provisional. The manual integration and rollback
commands below remain the recovery path.

### Budgets and stopping

| Control | What it bounds |
|---|---|
| `--attempts N` | Model proposals per target in ordinary mode; cheap mode caps at min(N, 3). Tier-0/preflight/scoring work is separate. Strong/retry modes have additional explicit policy limits. |
| `--retry-policy progress` | R88, opt-in, serial local backends only (`local-qwen14b/32b`). One initial proposal per target; further calls only after a strict retained-best improvement or one repair attempt after a compile failure/rejected reply. Unchanged, worse or repeated candidate C (comment/whitespace-normalised hash) stops. Each decision is a `kind=policy` row in attempts.jsonl. A non-matching stop parks the target with `fp=` (source inputs, seed drafts, prompt context, policy version); later runs skip tier 0 and model calls while `fp` is unchanged. `baseline` (default) keeps the old loop for paired comparison. |
| `--target-seconds S` / `--retry-reason TEXT` | Progress policy only: per-target model wall-clock cap; explicit logged reason (`kind=policy`, `explicit-retry`) to re-ask a parked target with unchanged inputs, still under all caps. |
| `--max-calls N` | Global model-call cap for the run; checked before every call and takes precedence over per-target caps (`global-call-cap`, not parked). |
| `--max-targets N` / `--count N` | Number of targets; default count is one. A target file replaces count. |
| `--until HH:MM` | Start no new target after the local deadline; does not interrupt in-flight work. |
| `--max-usd X` | Start no new target after summed reported cost reaches X; in-flight targets may overshoot. Unknown costs do not become zero-cost evidence. |
| Cheap/strong CLI budgets | Cheap $0.10/call; strong $0.50/call. CLI response overshoot is possible; these are not strict billing ceilings. Ordinary backend mode has no equivalent per-call CLI cap. |
| `--max-openai-usd X` | OpenAI per-call dispatch threshold, shared across workers/stages. Plan-auth Codex lacks dollar cost and is blocked when this cap is set. Claude is outside this budget. |
| `--usage-cmd CMD` | Trusted Claude five-hour percentage command; soft 85%, hard 95% by default. Checked before each target; missing/bad readings stop. No command means no usage gate. |

The Claude percentage source is user-selected and still UNVERIFIED; do not use
an `echo` fixture as a live account reading. At the soft limit a pool drops Claude
backends; serial Claude and Claude tier/retry routing stop. At the hard limit the
run stops. No token-to-dollar conversion or combined bill is inferred. See R17
and R18 details below for unknown-cost and in-flight limitations.

Prefer the target/time/usage limits for a normal stop: in-flight work drains and
pending MATCHes flush through integration gates. The daemon runs in the foreground;
it has **no STOP-file command**, service manager or daemon PID file. The separate
supervisor described below has its own STOP behavior. Ctrl-C is an interruption,
not a transactional graceful-stop API: do not assume child processes or queue
claims are settled merely because the terminal returned. Confirm the specific
run's processes have stopped, inspect queue state and retained evidence, then use
manual recovery/rollback as appropriate. Never broadly kill wibo, delete locks,
steal claims, or restart over an `integrating`/`verified` record.

### Inspect results and hand off

The redirected log contains per-target JSON, stop reasons and a final R19
`handoff` JSON record. Attempts/evidence live in ignored `try/matching/` and
per-run scratch directories; retain them. Inspect bounded excerpts plus:

```sh
python3 tools/matching.py status --target TU/FUNCTION
python3 tools/match_daemon.py report
python3 tools/match_daemon.py parked
```

`report` measures candidate success, not integrated full-build acceptance.
Automatic HISTORY append requires a separately claimed Docs row and
`--docs-owner 'EXACT CLAIMED OWNER'`; otherwise the final handoff is emitted only
(`history_written: false`). `--history PATH` selects a destination. Neither
`--row-owner` nor `--docs-owner` claims ownership for you. The coordinator reviews
source/commits, records actual tests and INCLUDE_ASM before/after, commits the
handoff and releases rows. No pushing is implied.

### Interactive work and process workers

The daemon replaces the old pasted coordinator prompt. Manual queue commands
remain useful for hard targets and recovery. `tools/match_supervisor.py` is a
separate option that launches bounded tool-using Claude/Codex worker processes;
its batch/family flags and STOP behavior are not daemon flags. Both approaches
share `matching.py` queue claims and integration gates; do not run competing
coordinators against pending shared-source integration.

### Worker instructions

For each fixed-claim worker, pass TARGET, OWNER, TOKEN, an absolute SCRATCH path
and a scored-attempt limit, then direct it to `docs/matching-worker.md`. AGENTS.md
routes these workers to that compact guide; coordinators still read CONTEXT.md
and this manual. The supervisor prompt uses the same guide for both models.
Claude's supervisor launch uses `--setting-sources ''`; an ordinary Claude session
may still import CONTEXT.md through CLAUDE.md. This change does not remove model
system instructions or guarantee a particular token count; live savings are UNVERIFIED.

### Commands (from repository root)

Use `python3 tools/matching.py --help` for the complete CLI. All commands use the
same automatically located queue; there is deliberately no alternate queue flag.

```sh
# Add 30 shortest unmatched game targets not previously queued.
python3 tools/matching.py seed --limit 30
# Or add an exact target selected after reviewing prior attempts.
python3 tools/matching.py seed adns/ADNS_Initialize
python3 tools/matching.py status
# Full history/evidence for one target:
python3 tools/matching.py status --target adns/ADNS_Initialize
python3 tools/matching.py claim --owner codex-20261027-round1-worker1
```

`claim` returns target and a random token. Pass those exact values to the worker:

```sh
python3 tools/matching.py run TU/FUNCTION --owner OWNER --token TOKEN
# Re-score an edited scratch draft under the same claim:
python3 tools/matching.py run TU/FUNCTION --owner OWNER --token TOKEN --draft /absolute/scratch/FUNCTION.c
python3 tools/matching.py heartbeat TU/FUNCTION --owner OWNER --token TOKEN
```

Each run repeats the compiler/decompiler smoke and retains all evidence. A
successful run with a draft becomes `submitted`; even `diff=N` is provisional,
not an accepted match. Failed smoke/errors become `blocked`. Inspect the queue's
history and the linked manifest/log before retrying. Submitted drafts have a
content hash; changing one requires another `run`. Claims never expire or get
silently reassigned. To release an abandoned or exhausted attempt, first confirm
its process/session has stopped, then explicitly record why:

```sh
python3 tools/matching.py recover TU/FUNCTION --expected-owner OWNER --reason 'Worker stopped; retry with revised type hypothesis'
# claimed/running tasks need a heartbeat at least 120 s old (--stale-after changes this).
# Use --force only after confirming the worker stopped; active runner locks still exclude recovery.
# run records its worker_pid and refreshes heartbeat every 15 s.
```

Recovery preserves the previous attempt and invalidates its token. No broad kill,
lock deletion or age-based takeover is permitted.

`seed` (automatic and exact) refuses handwritten asm (`/* Handwritten function */`)
targets whose `src/TU.c` no longer has `INCLUDE_ASM` for them, and SDK/library
code (`SDK_TUS`/`SDK_FN` in tools/matching.py: CRI SVM/SRD/DTR/DTX, Sony SIF,
newlib/libgcc), which stays asm. `seed` and
`claim` mark such queued `available` tasks `excluded` with the reason.

A target matched outside the runner (legacy Match row, e.g. after a TU re-score
failure) is recorded with the commit that replaced its `INCLUDE_ASM`:

```sh
python3 tools/matching.py mark-integrated TU/FUNCTION --commit COMMIT --reason 'why'
```

It checks the commit is an ancestor of HEAD and removes the `INCLUDE_ASM` in that
commit; claimed/integrating/verified tasks must be finished or recovered first.

### Integration by either model

Do not claim the legacy Match row for queue integration: the live exclusive
integration lock replaces it **only for this runner**. Legacy matching still
requires the row and must not start while queue workers/integration are active.
The free row is checked before integration. Header/config/asm migrations remain
outside this workflow and need the existing ownership protocol and a quiet queue.

```sh
python3 tools/matching.py integrate TU/FUNCTION --owner codex-20261027-round1
python3 tools/matching.py integrate-batch T1 T2 ... --owner OWNER   # or --all-submitted
python3 tools/matching.py reopen TU/FUNCTION --reason "why it may pass now"
```

`integrate-batch` (R20) rescores every candidate, gates all MATCHes in one
build, and bisects only when that build fails (a set already known to fail is
not rebuilt). Accepted targets end `verified` together: commit their TUs in one
commit, then `finish` each with it. `match_daemon.py run --batch N` does this
every N MATCHes. `integrate` is a batch of one. Before any model call, `run` does a CPU-only tier 0
(R09): automatch variants (reusing `try/am/<fn>.c`), then `permute_batch` on
near misses (similarity >= 0.95, `--perm-time`, `--no-tier0` to skip).
R62 defers expensive CPU work until model attempts fail; a model MATCH skips it.
R89 replaces that deferred rerun of the original CPU draft with directed repair
of the actual retained best model/queue draft. `--permute-first` and CPU-only
runs retain the legacy R09 permuter path. A CPU MATCH uses `tier0` attribution;
model tokens already spent remain charged. Preflight rows remain `tier0`.
`reopen` returns a `rejected` task to `available` with a history note.

### Retained-best CPU repair (R89)

The deferred pass takes an explicit draft and score, never rewrites `try/am`, and
keeps every strict improvement, including nonzero scores. The repair-policy version
is part of the R88 parking fingerprint, so changing the repair engine makes old
parked inputs eligible for the next user-controlled run. It requires similarity
>= 0.95 plus usable instruction diff evidence; supported classes select small,
applicable existing signedness, branch-shape and allocation transforms. It does
not run the broad random permuter. R68 remains the separate manual campaign.

ABI repair currently supports only missing literal-zero arguments (at most four
register arguments, one direct call site). It requires one concrete source
signature, at least one unconditional declaration/definition, and target assembly
that explicitly zeros each missing argument register without an intervening
clobber/control boundary. Conditional/conflicting/missing signatures and other
unsupported ABI shapes record `abi-unverified` reasons and park for review; no
argument values, shared prototypes or struct fields are guessed. A parked strict
improvement still passes through the normal worker submission before parking.

`run --repair-seconds 30 --repair-cpu-seconds 600 --repair-variants 12` sets the
default per-target subprocess wall limit, cumulative per-run repair wall limit,
and maximum variants. Repairs serialize across pool workers and share the run
budget. These limits cover deferred repair, including its baseline scoring and
startup; they do not change legacy preflight or `--permute-first` budgets.
`--perm-time 0`, `--repair-seconds 0` or `--repair-variants 0` disables the deferred
pass. SIGINT and `--until` stop an in-flight repair by killing only its child
process group; each completed score is atomically retained before the next try.

Each repair logs a `cpu`/`cpu-repair` row with before/after scores, timing,
attribution and a `repair.json` evidence path; the report lists selected classes,
variant attempts, best draft and stop/review reasons. A timeout retains completed
improvements. Nonzero improvements follow ordinary worker validation/submission;
MATCHes still require worker, TU, full executable byte equality and coverage gates.
The standalone `tools/match_repair.py` is the coordinator's child entry point;
its in-progress compiler process is hard-bounded by the daemon, not its own soft
between-variant deadline. No model dispatch or integration occurs in that child.

A submitted non-MATCH (`diff=N`) is not re-claimed by default. R52:
`matching.py claim --retry-submitted` (daemon: `run --retry-submitted`) re-claims
it in one step, appends a `retry submitted` history event and keeps the best
earlier draft as `seed` (the daemon starts from it when it beats the fresh
tier-0 score). Submitted MATCHes, active and integrating tasks are never retried.
So a CPU-only run followed by a model-tier run on the same target list needs
no `recover`.

R53: a skipped target names its reason in the run output (`reason`), the
handoff (`skip reasons=`) and the attempt `result` record (`limitations`):
claim skips give the queue status (e.g. `already submitted (diff=3); use
--retry-submitted`, `claimed by OWNER`); cheap skips give `no draft`,
`diff N > limit 8` or `target-only paddub`.

R56: integration rescores with `tools/tucmp.py` against the run base; a draft
whose signature disagrees with an existing prototype or call in the TU (s94
`cmd_sippu_ck` vs `s32 cmd_sippu_ck();` called with no args) is skipped as
`draft signature clashes ...` and stays `submitted`. Fix the TU caller, then
integrate. Two same-TU MATCHes in one batch integrate together.

R63: when the splice (`automatch._apply_one`, shared by tucmp and integration)
changes a prototype, word<->pointer arguments are cast so MWCC accepts them:
existing TU callers of the target get casts to the draft's parameter types
(s96 `s32 com_spin_k(s32)` vs draft `PLW *`), and the draft's own calls get casts
to an existing TU callee prototype (s96 `pl_sp_punch(PLW *, s32 *)`). Only 32-bit
word and pointer pairs are cast (no codegen change); other clashes stay
build-checked failures. Batch bisection can still reject a same-TU sibling whose
callee declaration clashes with another candidate; rescore it alone afterwards.

R10 is opt-in: `match_daemon.py run --cheap-tier` selects Haiku after tier 0,
with no automatic stronger-model fallback (the `--backend` option is ignored
in this mode). `TIER_POLICY` in `tools/match_daemon.py` configures a maximum
of 8 diff lines, 3 calls per target (or fewer via `--attempts`), and a Claude
CLI `--max-budget-usd` of $0.10 per call. Tier 0 is required. Targets without
a compiling draft, with larger diffs, or classified as target-only paddub
skip the model; retained CPU drafts may still be submitted as non-MATCH.
A missing draft releases the claim. The tier-0 draft seeds the cheap loop,
which keeps its best result. Integration and batching use the same gates above.

Threshold evidence: the R09 ten-target sample (`try/s89_tier0.log`) scored
1, 1, 2, 2, 3, 6, 8, 13, 17, and no draft. Eight lines includes seven small
misses while excluding the two larger misses and missing draft. Parking the
two paddub cases leaves this proposed pilot, all available at s90:

| Target | Recorded diff lines |
|---|---:|
| em_190AB0/fog_set_stage | 6 |
| exbs/exbs_set00 | 3 |
| hr/hr_scr_ok_check | 8 |
| lobby/Acc_PubGraphHeader | 2 |
| pl_2960A0/pl_suki_move | 2 |

The user declined this pilot; no R10 model calls have run. Maximum 15 calls,
$0.30 configured budget per target, $1.50 across the pilot. The call count
is enforced locally. The dollar limit is delegated to Claude CLI and can
overshoot within a response; it is not a strict billing ceiling. `--max-usd`
still stops only between targets. Re-score eligibility after tier 0 at run time.
Do not start paid calls without approval, and do not resume the twin sweep.

`python3 tools/match_daemon.py report [--log PATH]` reads attempts.jsonl and
prints candidate match rates per attempt and per distinct target, known cost,
and count of records with unknown cost. Cheap calls are logged individually
as `tier=cheap`, `outcome=model-match|model-fail`; subsequent submission
summaries are excluded, as are duplicate tier-0 submission summaries. Older
backend-named tiers contain submission-level records, so their attempt rates
are not directly comparable to the new per-call cheap rate. These are compile
candidate rates, not full-build integration rates. Malformed JSON fails with
a line number. An empty/missing log yields `{}`; absent tiers have no data.

R11 adds **separately opt-in** `--cheap-tier --strong-tier` routing. It runs
cheap first, and escalates only if its retained best diff is at most 4 lines.
The strong policy in `TIER_POLICY` is Sonnet, at most 4 calls, with a CLI budget
of $0.50 per call. The 4-line threshold is a provisional conservative choice
(half the cheap cutoff); no paid trial has calibrated it. `--attempts` limits
the cheap stage; strong has its separate policy cap. Zero cheap attempts
also disables escalation. Cheap-only mode never escalates.

Four consecutive calls without a strict best-score improvement, across both
stages together, stop the loop and park the target. Rejected/noncompiling
replies count; improvement resets the streak. Any remaining miss is parked
with `no-progress`, `strong-diff-threshold`, `attempt-limit`, `no-draft`, or
`cheap-ineligible` (includes parked target-only paddub). Parking appends a
`parking` record with reason and best draft path to attempts.jsonl, then
releases the owned queue claim. It does not change game source or bypass gates.
`python3 tools/match_daemon.py parked [--log PATH]` lists current parked targets.
Strong routing skips their model stages until `--retry-parked`; tier 0 still
runs, and a later logged MATCH clears parking. CPU-only and legacy modes
remain available. Per-call strong records use `tier=strong`; report excludes
parking records and duplicate strong submission summaries.

These flags expose capabilities, not permission to spend. R10 pilot was declined;
all R11 validation is offline. A future strong-enabled target has at most
3 cheap + 4 strong calls and $2.30 configured CLI budgets in total (CLI response
overshoot caveat still applies); four-call stagnation often stops sooner.

R12: `docs/matching-lessons.md` is a curated prompt prefix sourced from
accepted commits, covering byte casts, operand order, existing dispatch tables,
union views, external static data and declaration compatibility. `system_prompt`
adds it to the stable system text; missing/empty files add nothing. A conservative
1000-UTF-8-byte limit keeps it below the roadmap's 1k-token budget. Oversized
lessons fail before dispatch; curate rather than automatically appending logs.
Keep commit references and re-score every hypothesis; a lesson does not authorize
TU/header migrations or bypass integration gates.

R13 backend-pool mode uses `--workers N --backends claude-haiku,codex`.
`BACKEND_POLICY` in match_daemon.py configures per-backend concurrency and
relative cost weights (scheduling hints, not dollar estimates). The slot list
gives every backend one slot per pass in ascending cost-weight order, then
repeats until the global worker count or backend limits are reached.
One-worker defaults keep the original serial behavior; pool mode is separate
from `--cheap-tier`/`--strong-tier` routing and the CLI rejects mixing them.

Each worker gets independent target/backend arguments and atomically claims
through matching.py. Workers submit only, regardless of --batch 1; they never
integrate or commit. R62: the pool is rolling, so a free backend slot takes the
next target as soon as its previous one finishes (the R13 whole-wave barrier idled
~630 of 1,044 s in s95). When --batch N MATCHes are pending (or at stop/exhaustion)
the coordinator stops dispatching, drains every in-flight worker, then integrates
serially in target-list order; scoring never overlaps integration. On a worker
exception it stops dispatching, drains in-flight siblings, flushes their MATCHes
and stops. Queue RuntimeErrors retain the existing skip behavior.
The coordinator's commit names the backend pool. Existing queue locks and full
build gates remain mandatory. Duplicate target claims are rejected by the queue.

`--max-targets` bounds total targets; `--until` and `--max-usd` are checked
before each dispatch against finished workers. In-flight workers drain, so spend
can exceed --max-usd by the in-flight targets, and unknown Codex cost remains unknown. No hard per-wave dollar
reservation is implemented; R18 adds the separate per-call dispatch threshold
described below, not a reservation or hard ceiling. No paid pool trial is
authorized; R13 was verified with barrier-synchronized fake workers only.

R17 Claude five-hour gate: `run --usage-cmd CMD` runs CMD (shell, repo root)
before each target (serial) or dispatch (pool) and reads the first number it
prints as the Claude five-hour usage percent. At or over `--claude-soft-stop`
(default 85) no new Claude work is dispatched: a pool drops its claude-*
backends and continues with the rest; serial Claude, `--cheap-tier`,
`--strong-tier` or a Claude `--cross-vendor-retry` stop. At or over
`--claude-hard-stop` (default 95) the run stops. A failing command or no number
stops the run (fail closed). In-flight work drains. No `--usage-cmd` = no gate.
The reading method is UNVERIFIED: Claude CLI `rate_limit_event` carries only a
status (allowed/...) with `rateLimitType: five_hour`, no percentage, so CMD must
come from a trusted source the user picks. Tested offline with `echo` commands
and low thresholds only (tools/test_match_daemon.py).

R15 learned routing: `python3 tools/match_route.py report --out FILE` buckets
model attempts in attempts.jsonl by starting diff (R02 classes) and, per class,
routes to the backend with the lowest known USD per solved target among those
tried on at least `--min-targets` (default 20) distinct targets with a MATCH.
Unknown-cost models (Codex) are reported, never routed; tier0 rows are skipped.
`match_daemon.py run --learned-routes FILE` (serial default mode only) picks
that backend per target from the tier-0 score, else `--backend`. The R17 soft
stop treats any Claude route as Claude use. On 2026-10-28 the log held 14
claude-haiku rows (max 11 targets per class), so the report has no routes;
tested on synthetic logs only (tools/test_match_route.py).

R14 adds separately opt-in `--backend codex --cross-vendor-retry claude-sonnet`
(or an explicit Claude primary and Codex retry). `BACKEND_VENDORS` defines
vendor identities. This option requires serial backend mode: pool and cheap/strong
routing combinations, same-vendor choices and stub are rejected before claiming.
Existing tier thresholds, parking and backend pool limits retain their behavior.
After the primary attempt budget misses, exactly one alternate call receives the
retained best draft and its diff. Independent scratch directories preserve the
primary best if the alternate reply is worse, rejected or fails to compile.
CPU/primary MATCH and zero primary attempts make no alternate call. Backend
transport exceptions retain the existing error path; they do not trigger spend.

Per-call `cross-primary` and `cross-retry` attempt records include backend,
usage, before/after diff and candidate success. `report` excludes submission
summaries for both stages; compare cross-retry targets with cross-primary targets
for retry usage rate, and cross-retry match_rate for candidate success rate.
Unknown costs remain unknown in combined usage and are counted by report.
Integration remains serial through the existing integrate/integrate-batch full
build gates. This capability does not authorize spend; all R14 tests use mocks.
R15 remains pending an approved larger attempt dataset.

The runner acquires the exclusive context/integration lock (workers hold shared
locks), checks clean matching inputs, rebuilds/verifies the baseline, re-scores
against the current TU, applies exactly one replacement, then requires ninja,
full executable byte equality and coverage checks. It retains the original source
and logs. Failure restores source and re-verifies the baseline. Switch-table
migrations are explicitly refused for dedicated legacy integration; no shared
asm/config rewrites are attempted. Revision drift triggers current-context
re-scoring; it never bypasses full-build verification.

Success leaves a `verified` replacement for review and a path-limited commit.
Other integrations are blocked until it is finished. Review the diff, run
`tools/check_commit.sh`, commit only the affected source with the normal match
count and co-author trailer, then record the actual commit:

```sh
python3 tools/matching.py finish TU/FUNCTION --commit COMMIT
```

`finish` checks that the commit is an ancestor of HEAD and contains exactly the
verified source. The queue is the integration-status authority; original worker
manifests retain their original observations. Ordinary source/context changes
between verification and commit must be reviewed; never include unrelated edits.

If interrupted during integration, the OS releases the process lock, but the
persistent `integrating`/`verified` record blocks further integration. After
confirming the integrator stopped, inspect its backup/logs and explicitly restore:

```sh
python3 tools/matching.py rollback TU/FUNCTION --expected-owner INTEGRATOR --reason 'Interrupted integration; restore baseline'
```

Rollback refuses additional source edits, restores the retained original, and
requires all build gates before marking the attempt rejected. A failed recovery
stays pending for manual investigation. If a verified change was already
committed, use `finish`, not rollback. Never rewrite history to recover a task.

### Queue verification

Verified 2026-10-27: 11 queue safety tests passed; two real queue jobs submitted
with distinct manifests and passing smoke; isolation test left 38,210 protected
files unchanged and rejected a broken context. A real ioctl integration passed
the full build/byte/coverage gates, then explicit rollback passed those gates and
restored the original source. No matching source changes were retained. The local
queue contains 12 available targets plus retained verification evidence.

`python3 tools/test_matching.py` tests cross-process atomic claims, reader/writer
exclusion, owner/token checks, transaction rollback, integration rollback and
verification gates. `python3 tools/test_match_isolation.py` remains the real
compiler/decompiler smoke and protected-file isolation test. Both are required
when changing queue/isolation behavior; queue unit tests need no compiler inputs.

### Supervisor (unattended bounded rounds)

`tools/match_supervisor.py` is a local coordinator over the same queue. It runs
bounded waves, with **two worker processes**, **three fixed assignments per
process** and **up to four batches per round** by default. Batch claims prefer
the same TU so one worker can reuse declarations and compiler observations.
The bounded wave is prepared before model processes start, so slow compiler
preflights cannot block worker polling or STOP handling. When a process finishes,
an idle slot takes another prepared batch up to that wave's limit. All workers must exit before integration starts; shared matching inputs
remain fixed throughout the wave. Integration is serial and retains the runner's
current-TU re-score, byte-identical full-build, coverage and path-limited commit
gates. No launchd/cron is installed.

### Opt-in family prompt context (R21)

`--family-prompts` adds complete prepared asm and draft C to each supervisor
worker prompt. Use the existing `--batch-size N` to group assignments; claims
already prefer one TU. Within a same-TU batch, an exactly identical C prefix
before the target definitions appears once, followed by separate per-target
suffixes. Each independent draft is reconstructed by concatenating that prefix
and its suffix. This is literal factoring, not a declaration/type merge; differing
declarations stay with their target. The worker still reads its guide, manifest
and bounded score evidence, writes only its own scratch, and scores each target
separately under its own remaining allowance. No extra baseline or compilation
is performed to construct the prompt.

The feature is off by default. Context is limited to 24,000 characters; missing
or ambiguous drafts, mixed-TU batches, or oversized context retain the original
assignment-only prompt with a recorded reason. Evidence is never truncated to
make a family fit. `--family-prompts --batch-size 1` supplies the equivalent
single-target evidence for a later comparison. These are launch options, not
permission to spend model tokens; obtain run authorization separately.

Each process records `prompt_metrics` in `summary.json` and a local
`prompt-metrics.json`: prompt mode, character counts, exact shared-prefix savings
and any fallback reason. Character counts are not token estimates. Compare
previously authorized run summaries offline with:

```sh
python3 tools/match_family.py PATH_TO_SINGLE/summary.json PATH_TO_FAMILY/summary.json
```

The report groups by provider, worker model and prompt mode. Codex aggregate
reported tokens remain separate from Claude input/cache-creation/cache-read/output
counters. Usage belongs to the whole worker process; the denominator is accepted
matches assigned to that process, excluding preflight-only matches. Missing
usage or zero accepted matches yields a null ratio; unknown dollar cost remains
null. Duplicate summary paths are counted once. Historical/unlabelled and
assignment-only fallback processes are skipped, not guessed into either group.
Use comparable target families, model settings and attempt limits for an actual
experiment; these observed ratios alone do not prove a causal efficiency gain.
Offline synthetic tests verify prompt factoring/accounting. R21 live acceptance
on 2026-10-28 (s90k) compared two single-target sessions against one family session
using the same two seeded tasks, production `match_family.context`, and
`claude-haiku-4-5-20251001` at low effort. Both references were pre-verified with
real MWCC; each baseline deliberately changed `wk->step += 1` to `+= 2` and
scored two differing instructions. The targets were `pl1d/pl1d_sp94` and
`pl1d/pl1d_sp52`. Order: single-A, family-A+B, single-B; one proposal per target,
no tools, settings, MCP, saved sessions or retries. Private C/asm transmission to
Claude was explicitly approved; each call was capped at $0.10.

| Observed counter | Two single sessions | One family session |
|---|---:|---:|
| Function-level normalized MATCHes | 2 | 2 |
| Input tokens total / per match | 1,686 / 843 | 1,235 / 617.5 |
| Output tokens total / per match (includes thinking) | 17,284 / 8,642 | 6,165 / 3,082.5 |
| Cache creation / read tokens | 0 / 0 | 0 / 0 |
| Input + output tokens per match | 9,485 | 3,700 |
| Reported dollars total | $0.091190 | $0.033979 |

All four proposed function corrections scored real `cmpfn.py` MATCH. The observed
family input reduction was 26.75%; input+output per match was 60.99% lower. Much
of that larger difference is variable thinking output, not declaration factoring
alone. Total reported spend was $0.125169, below the approved $0.30 maximum.
These are normalized function-level benchmark matches on pre-verified perturbed
drafts, **not integrated game matches or full-ELF candidate acceptance**. No
production queue, game sources or registrations changed. R21's comparison
criterion is met, but savings on previously unsolved targets, general matching
productivity and other models remain **UNVERIFIED**. The feature remains opt-in.
Raw prompts, responses, scores, per-call summaries and the comparison report are
retained locally under `try/s90k_acceptance/`; no source/asm payload is committed.

### Cost controls and evidence

- Claude workers explicitly use **Sonnet** (`--claude-model sonnet`); Codex workers
  explicitly use **GPT-6 Luna / high** (`--codex-model gpt-6-luna --codex-effort high`).
  They do not inherit the coordinator's model. Overrides are local to the worker
  command. Unsupported models stop the run; there is no automatic expensive fallback.
  Codex CLI model selection: https://learn.chatgpt.com/docs/models.
- Every supervisor claim is recorded atomically **before** launching a worker.
  A target is assigned at most once per supervisor run. Failed/partial targets
  remain available to manual workers, but later supervisors skip them while the
  target TU/asm and shared include/config/tool inputs are unchanged. Unrelated
  commits/source TUs do not reset this rule. Changes to any tracked tool Python
  file currently count as changed tooling. Existing historical assignments get
  one new attempt when first used with this version (old logs lack fingerprints).
- `--retry-reason 'specific new hypothesis'` permits one assignment with that
  hypothesis per input version. Reusing the same reason does not unlock repeated
  attempts. Use repeatable `--target TU/FUNCTION` to focus a retry/escalation on
  reviewed hard cases, rather than retrying every parked target.
- Before spending model tokens, the coordinator runs the queue's deterministic
  baseline, or re-scores the best retained draft. MATCH goes directly to serial
  integration without a model call. A non-match goes to the worker with its
  manifest, best draft and remaining attempt allowance (default six scored runs
  total per target, including preflight). An m2c/compile failure with a valid
  smoke test can still go to a model; infrastructure/smoke failures stop.
  `--attempts 1` is a deterministic-only pass. `--no-preflight --batch-size 1`
  retains the old worker-owned baseline for diagnostics.
- Each assignment has a separate owner/token/scratch directory. The coordinator
  refreshes unfinished batch claims every 30 seconds while waiting. Workers also
  heartbeat all unfinished claims between runs/targets and during long edits.
- Logs live in `try/matching/supervisor/RUN/`. Each target's `evidence.json` retains
  the best score/draft, concise worker conclusion/hypotheses and log path. Its path
  is stored in the queue and supplied on future assignments. Full scored history
  remains in the queue; it is not pasted wholesale into prompts.
- `summary.json` records accepted targets, elapsed time, per-process model and
  usage, and matches/hour. Codex CLI aggregate tokens remain separate from Claude
  input/cache/output counters and `total_cost_usd`. Batch usage belongs to the
  process; it is not guessed per function. Missing usage is flagged, and mixed
  provider runs do not publish a misleading combined tokens-per-match figure.
  CLI cost figures are not subscription invoices.
- A failed executable launch, nonzero worker exit, startup/auth/model failure or
  deterministic infrastructure failure stops further launches. This prevents
  the previous startup-failure loop. STOP, dirty inputs, pending foreign work,
  integration errors and usage/time bounds also stop the run. Only this
  supervisor's confirmed stopped workers are recovered; other claims are never
  stolen. Timed-out candidates are parked rather than automatically retried.

Suggested starting commands (no perpetual background service):

```sh
# One bounded mixed-provider wave; explicit cheap worker defaults.
python3 tools/match_supervisor.py --models claude,codex --rounds 1
# Smaller first comparison: up to four distinct targets, two per model process.
python3 tools/match_supervisor.py --models claude,codex --batch-size 2 --batches-per-round 1
# Explicitly revisit one hard case with a new hypothesis and a stronger worker.
python3 tools/match_supervisor.py --models codex --codex-model gpt-6.1-sol \
  --target em_184520/es_read7 --retry-reason 'test a concrete new register-allocation hypothesis' \
  --workers 1 --batch-size 1 --batches-per-round 1
```

Time and usage bounds: `--duration MIN` and/or `--until HH:MM` set a deadline; no
round starts with less than `--min-round` seconds (600) left and worker timeouts
are cut to fit. `--rounds 0` runs rounds until the deadline or usage stop (refused
with neither). Claude workers log `stream-json`; any `rate_limit_event` whose
status is not `allowed` stops the run after that round (fires near the limit, not at
a chosen percent). For a stated 5-hour percentage, `--usage-cmd 'CMD'` must print
the current percent; it is checked before each round and worker launch, `--usage-stop` (85) stops,
and a failing command stops too.

Per-model five-hour stops (`--usage-stop PCT`, checked before each round and worker launch): a model
at or over PCT gets no workers that round; the run stops when every model is over.
Codex: real `rate_limits.primary.used_percent` (window_minutes 300) from the newest
`~/.codex/sessions/YYYY/MM/DD/rollout-*.jsonl` (`--codex-sessions`), 0 once its
`resets_at` has passed; the file updates only on Codex calls. Claude: estimate =
`--claude-start-pct` (app usage card) + worker `total_cost_usd` x
`--claude-pct-per-usd`; calibrate the rate from the app's percent before and after
one quiet round divided by that round's summed worker cost. Without both flags
Claude is not gated (only stream-json status). Example, both models to 70%:

```sh
python3 tools/match_supervisor.py --workers 2 --models claude,codex --rounds 0 \
  --duration 240 --usage-stop 70 --claude-start-pct 12 --claude-pct-per-usd 2.5
```

```sh
python3 tools/match_supervisor.py --dry-run
python3 tools/match_supervisor.py --workers 3 --models claude,codex --rounds 2
python3 tools/match_supervisor.py --workers 2 --models claude --rounds 0 --duration 120
python3 tools/test_match_supervisor.py   # fake-process tests, no compiler/model
```

Verified 2026-10-27: 9 fake-process tests (distinct claims, diff recovery, timeout
group kill, usage stop, busy backoff, pending-work and STOP gates, dry run).
Real round 2026-10-27 (try/matching/supervisor/20261027-102855): codex worker
ran the runner, compiler and scratch drafts inside its sandbox (CS_PauseMove040
diff=12, recovered); claude worker failed CLI auth (expired OAuth, now a stop
condition). Real Claude-only round 20261027-103632: CS_PauseMove012 MATCH, verified by the
runner (committed by hand in 97a6807: the old commit check stopped on unrelated
tools/ edits; it now checks only src/include/config); CS_PauseMove040 diff=10.
Automatic supervisor commit and the best-run re-score on a real worker: UNVERIFIED.

---

## Local model backends (R81-R83)

Opt-in, free, no cloud fallback. Start Ollama (`ollama serve`) and pull the model
first (`ollama pull qwen2.5-coder:14b`), then use `--backend local-qwen14b` with
`try` or `run`. The backend talks only to a loopback server; if Ollama is down or
errors, the run stops with `LocalModelError`. Defaults are unchanged.

Measured on M1 Max 32 GB, same 24 R74 targets and seed drafts, 2 attempts:

| Backend | MATCH | Time per call | Resident memory |
|---|---|---|---|
| local-qwen14b | 4/24 (one, efct0b_char_set, no cloud model found) | ~24 s | 12 GB |
| local-qwen32b | 1/24 | ~30-100 s | 23 GB (swap grew to 12.7 GB) |
| cloud pairs (R74) | Sol/Terra 15/24; Opus/Sonnet 12/24 | | |

Use 14B as an optional free first pass (overnight, before cloud models). Do not use
32B on this machine: slower, worse, and memory pressure slows builds. Stop the
model afterwards (`ollama stop qwen2.5-coder:14b`) to free memory.


### Opt-in source context (R87)

`match_daemon.py try` and `run` accept `--prompt-context rich`; the default is
`baseline`. This is an offline-tested option, not a measured hit-rate improvement.
The dashboard Local smart pass enables it explicitly (R90); baseline stays available. No model selection or installation
changes are implied.

Rich bundles add relevant source callee declarations/definitions, preserving narrow
signed/unsigned types and file/line provenance. Discovery reuses the automatch
file-scope declaration approach and typedef-name parser, plus the existing twin
scan. Foreign static functions are excluded. Multiple concrete signatures are
reported as conflicts, never resolved by first occurrence; empty `()` is explicitly
unspecified. Unsupported complex declarations are unknown. These are source
records, possibly conditional, not proof of the target ABI; ordinary TU/full-byte
gates still apply. Relevant complete struct typedefs and matched twin/look-alike
functions are optional evidence. Headers and source files are never rewritten.

The 8,000-character bundle budget prioritizes complete target asm, current draft
and the existing bounded compiler diff. Required evidence that exceeds the budget
raises `BundleTooLarge` before dispatch; assembly and example functions are no
longer sliced in either mode. Optional records fit whole or are omitted with a
reason. Rich retries reserve room for the complete retry note. Per-attempt
`prompt-evidence.json` records mode, budget, included source locations, conflicts
and omissions, referenced by the call's `evidence` field; `bundle-evidence.json`
also preserves preparation failures. The standalone builder supports
`--context baseline|rich --evidence-json PATH`; Python callers can pass
`context=` and an `evidence={}` sink, allowing frozen paired inputs without edits
to game source or headers. CLI budget is `match_bundle.py --max-chars N`.

Example (compiler evidence only, zero model calls):

```sh
python3 tools/match_daemon.py try pl1d/pl1d_sp02 --backend stub --attempts 0 --draft try/pl1d-near-fix/pl1d_sp02.c --prompt-context rich --scratch try/r87-cli
```


# Legacy manual assignment reference

Use one integration coordinator and two candidate workers. Read CONTEXT.md and
NOTES.md first. Existing claims and running jobs take precedence: never take over
an occupied row, stop another job, re-split asm, or assume a worktree isolates
symlinked directories.

## Coordinator

The Match ownership row is exclusively the coordinator's claim. Only that session
edits shared src/, runs the main ninja build, applies drafts, or uses failfix.
Shared headers require the existing separate header claim. Config, asm and expected
are read-only during a matching sweep. Workers do not claim the Match row; the
coordinator assigns distinct functions in one immutable JSON file before dispatch.
Do not change assignments or shared compiler/decompiler context during a sweep.
Check process names (`ps -axo pid,etime,comm`) and ownership before starting.

Example assignment file (scratch only; substitute the actual assigned functions):

```sh
cat > /private/tmp/cvs2-assignments.json <<'JSON'
{"worker-a": ["adns/ADNS_Initialize"], "worker-b": ["sceresetttyinit/ioctl"]}
JSON
```

## Workers

Run from the repository root, in two sessions, or concurrently with tracked PIDs:

```sh
.venv/bin/python tools/match_worker.py /private/tmp/cvs2-assignments.json worker-a > /private/tmp/cvs2-a.log 2>&1 &
a_pid=$!
.venv/bin/python tools/match_worker.py /private/tmp/cvs2-assignments.json worker-b > /private/tmp/cvs2-b.log 2>&1 &
b_pid=$!
wait "$a_pid"
a_status=$?
wait "$b_pid"
b_status=$?
printf 'worker exit codes: %s %s\n' "$a_status" "$b_status"
```

Each invocation prints its unique manifest path first. All generated context,
drafts, objects and subprocess temporaries live under that run's physical
/private/tmp directory. Keep logs and manifests until handoff; no automatic cleanup.
This is operating isolation, not an OS security sandbox. Workers must use only
this runner and read-only inspection; do not run legacy sweep/apply tools.

The mandatory smoke decompiles and compiles `sceresetttyinit/ioctl` (0x1043E8,
known equivalent returns -1). Context preprocessing, m2c, fixups, MWCC, assembly
and nonempty objdump comparison must produce MATCH before any assigned candidate.
A failed smoke exits immediately; fix context before attempting a larger sweep.
Each subprocess has a 120-second timeout and only its own process group is stopped.

Edit only your run's draft to iterate. To compare a supplied draft, make an
assignment file with exactly one target for your worker (retain the other worker's
distinct assignment), then run:

```sh
.venv/bin/python tools/match_worker.py /private/tmp/cvs2-assignments.json worker-a --draft /private/tmp/cvs2-worker-a-RUN/FUNCTION.c
```

This creates another isolated run and repeats the smoke. No learning or header
generation is enabled. The optional IPA clobber map is deliberately disabled rather
than reading a mutable shared try/am map. TU-context inspection can use:

```sh
MATCH_SCRATCH=/private/tmp/cvs2-worker-a-RUN .venv/bin/python tools/tucmp.py TU FUNCTION /private/tmp/cvs2-worker-a-RUN/FUNCTION.c --base SOURCE_REVISION -v
```

`cmpfn.py` and `tucmp.py` now always allocate unique output subdirectories;
MATCH_SCRATCH chooses their parent. Default is the system temporary directory.
Both reject empty disassembly. `tucmp --base` freezes the source TU only; headers
and asm remain live read-only inputs, so the coordinator must keep them stable.

## Manifest and handoff

Each run's manifest records assignments, worker, HEAD source revision, hash of the
tracked src/include/config diff, draft path, exact compiler flags, smoke result,
comparison result and integration status. Runtime artifacts are local and must
never be committed. Status starts `not submitted`; worker hands the coordinator:

- Target, manifest path, draft path and source revision.
- Comparison result, changes made, context assumptions, remaining differences.
- Any failed smoke/errors, and whether any owned scratch jobs remain running.

Coordinator reviews the draft and current inputs (HEAD alone does not describe
uncommitted context). Mark `submitted`, then `rejected` with reason or
`integrated` with commit and full ELF verification evidence in the manifest.
Only the coordinator updates integration status. Never integrate a stale result
without recompiling against current context.

Function MATCH is provisional: normalization drops relocation and branch operands.
After integration, coordinator runs the main acceptance gates:

```sh
ninja > /private/tmp/cvs2-integration.log 2>&1
python3 tools/check.py build/SLUS_202.46 disc/SLUS_202.46
python3 tools/coverage.py --check
```

Require successful ninja, full executable byte equality and coverage baseline;
INCLUDE_ASM count must not increase. A function comparison never replaces this gate.

## Audit of existing tools

- cmpfn/tucmp formerly wrote build/try/FUNCTION.o and tu_FUNCTION.c/.o:
  replaced with unique directories, including for callers using the old CLI.
- automatch defaults OUT/WORK to try/am (ctx, m2c input, drafts/results/maps);
  the worker runner overrides OUT/WORK/CLOB before any work. `--learn`, `apply`
  and legacy retry sweeps are coordinator-only; they can mutate headers/src or
  shared drafts. Internal multiprocessing work directories alone are insufficient.
- failfix and try/am_diag3 splice shared src and build: coordinator-only.
- permute.py/batch/splice create unique lifecycle runs (or honor explicit work paths);
  splice still updates try/am/results.txt and shared drafts: coordinator-only.
- mwccgap compiler uses unique TemporaryDirectory objects; preprocessing temporaries
  are beside the scratch C source, assembler temporaries use TMPDIR. No worktree
  or shared build path is used by the runner.

## Reproduce isolation verification

With no other writer or main build running:

```sh
python3 tools/test_match_isolation.py
```

The test runs two real concurrent jobs, checks separate run directories and both
smoke results, and hashes every file under src/include/config/asm/expected/build
before and after. It also forces clang context preprocessing to fail and requires
an immediate nonzero exit with zero candidates. Worker stdout and stderr are
included in failure diagnostics. The fixture and all workers live under one owned
/private/tmp directory, cleaned on success or failure by default. Pass
`--keep-scratch` to retain evidence for inspection; the retained path is printed.
Verified 2026-10-29: 32,869 protected files unchanged, separate worker runs,
mandatory smoke MATCH and broken-context stop; owned fixture cleanup confirmed.

`cmpfn.py` and `tucmp.py` import normalization and diff handling from
`tools/match_normalize.py`; no source-text execution is used. The rules still
normalize relocations, branch destinations and instruction aliases, and reject
empty input disassembly. These remain provisional comparisons; full-ELF byte
equality is the integration gate. Offline fixtures run with
`python3 tools/test_cmpfn.py` (normalization, data-section stripping and ELF
alignment) and `python3 tools/test_match_isolation_contract.py` (diagnostics,
ownership boundary and fixture cleanup). Fixtures contain synthetic data only.


R18: `run` and queue-free `try` accept `--max-openai-usd N` (finite,
nonnegative dollars). A fresh run-local budget sums OpenAI costs after every
call and blocks subsequent OpenAI dispatch once the sum reaches N. Serial
attempts, cross-vendor primary/retry stages and pool workers share the same
budget; OpenAI calls serialize under its lock so concurrent workers cannot
all pass a stale balance. Claude costs do not consume this budget. CPU work,
Claude work, retained drafts and normal submission/integration gates continue.
Blocked dispatches produce stop reasons, not paid-attempt records. `run` target
summaries include `openai_cost_usd` and `openai_stop` when the option is set.

This is a dispatch threshold, not a hard billing ceiling: the last call can
overshoot by its response cost. There is no cost reservation or provider-side
billing cap. Backends must explicitly advertise `reports_cost_usd=True` to
permit capped OpenAI dispatch. Current plan-auth Codex has no dollar cost and
therefore blocks before its first model call with `openai-cost-unknown`.
Unknown/invalid reported costs or transport exceptions block later OpenAI
calls as well. Zero blocks cost-reporting OpenAI backends immediately. Omitting
the option preserves existing behavior; no token-to-dollar estimate is invented.
R18 was verified using fake backends only; it authorizes no model spend.


R19: every `run` emits a final JSON record containing a CONTEXT-format `handoff`,
including run-start/end INCLUDE_ASM counts, target statuses, integration commits,
model-call counts, tokens in/out and dollar cost. This includes serial/pool
completion, deadline/dollar stops, empty runs, skips and exceptions. Pool workers
still drain before the handoff; no integration or build gate is bypassed.
Usage is collected once per backend call, immediately on return, across retries,
cross-vendor stages and tier routing. Submission summaries are not added again.
Missing/invalid usage stays unknown; a transport exception makes all usage for
that call unknown. Blocked OpenAI dispatch is not a call. No dollar estimates are
inferred from tokens. Error paths retain usage already returned before scoring.

To append automatically, first claim the Docs row under the ownership rules,
then pass `--docs-owner 'EXACT CLAIMED OWNER'`; `--history PATH` overrides the
default `docs/HISTORY.md` destination (tests use temporary files). The daemon
rechecks the Docs claim immediately before appending. Missing, free or foreign
claims produce `history_written: false` and leave HISTORY untouched; the emitted
handoff remains available for the coordinator. Append failures emit the handoff
with `history_error` and fail the run without replacing an existing exception.
The daemon does not claim/release rows, commit HISTORY, inspect unrelated dirty
files, or claim tests passed: its handoff states those limits. The coordinator
still owns final review, session handoff, ownership release and commits.
R19 was tested offline with fake backends and temporary HISTORY files only.


## R22 interactive matching tools

`python3 /absolute/main/checkout/tools/match_mcp.py --scratch-root /absolute/scratch`
is a local stdio MCP server, with the same command/tools for either client. The
scratch directory must exist; default is the repository's `try/`. No packages,
network listener or model calls are needed. Registering client configuration is
R23; no configuration was installed as part of R22. Follow matching-worker.md
with the coordinator's target/owner/token/scratch and attempt limit.

Only `get_target_bundle`, `run`, `status`, and `heartbeat` are exposed. Their
compact schemas require target, owner and token. Optional draft paths must be
absolute existing files resolving inside the configured scratch root (symlink
escapes rejected). Bundle reads share the integration lock, never compile and
return a bounded text plus truncation flag and queue evidence; missing token or
foreign/inactive claim fails before tool work. `run` uses the existing matching.py
CLI, retaining its claim recheck, main-checkout/input/ownership checks, reader
lock, isolated worker directories, heartbeat, manifests and logs. It neither
integrates nor accepts provisional MATCH as final. The caller still enforces its
assigned attempt limit and edits only its supplied scratch directory.

Results include text JSON and structuredContent, without claim tokens or bulk
history. Runner failures return isError with compact retained evidence; protocol
errors use JSON-RPC errors. stdout is protocol-only. Baseline/scored runs remain
synchronous; the underlying runner maintains its heartbeat while scoring. EOF
closes the server after the current request; cancellation/async tasks are not
advertised. Coordinator-only seed/claim/recover/integrate/finish operations are
not exposed. No source/build settings or client settings are written by the server.

Offline tests: `python3 tools/test_match_mcp.py`. These cover real stdio-process
handshakes and discovery for Claude/Codex client identities plus fake runner
calls against temporary queues, shared-lock refusal, credentials, scratch escapes,
compact evidence and error mapping. The offline suite does not establish real CLI tool-call acceptance.
A separate user-authorized s90h check passed with Codex CLI 0.165.0 and Claude
Code 2.1.236: each called status, heartbeat, get_target_bundle, run, then status
through the same production MCP implementation against an independent synthetic
queue. The production matching runner used a fake scorer, returning submitted
`diff=3`; no game data, compiler or production matching queue was used. A scratch
launcher selected the fixture roots and recorded tool names/results; only the
scorer was fake. Temporary invocation configuration avoided persistent MCP
registration; fixture tracked inputs stayed unchanged. Claude reported
$0.0368246; Codex plan-auth dollar cost remained unknown (reported tokens only).
Evidence is retained locally in `try/s90h_acceptance/summary.json` and the client
transcripts. This closes R22's client acceptance; real compiler/integration gates
remain covered by their existing tests, and reusable registration stays R23.
Protocol reference: [MCP stdio](https://modelcontextprotocol.io/specification/2025-11-25/basic/transports),
[tools](https://modelcontextprotocol.io/specification/2025-11-25/server/tools).
