> Archived 2026-11-04: the full pre-rewrite text of docs/scratch-lifecycle.md (layered history, R-numbered sections, validation narratives). The current guide is docs/scratch-lifecycle.md; read this only for historical detail.


# Scratch runs and collection

## Layout since R145

| Where | What |
|---|---|
| `try/matching/matching.db` | queue, attempts, ladder tiers, automatch register, `runs` (compact manifest mirror), `drafts` (hash -> C text of submitted drafts) |
| `try/cache/drafts/<sha>.c` | regenerable cache of drafts that the store points at (retry seeds, ladder best); rebuilt from `matching.db` on demand |
| `try/cache/contexts/` | content-addressed context cache (unchanged) |
| `try/am/<fn>.c` | automatch best drafts (unchanged) |
| `/private/tmp/cvs2-work-*` | per-attempt compiler/m2c/repair/permuter work. Created by `scratch_runs.scope()` / `matching.py run`, **deleted on exit** (daemon target, ladder, ladder permute, permuter batch, automatch commands, worker attempt). `MATCH_KEEP_WORK=1` keeps them for debugging. Scopes whose result path escapes to a caller (`model-attempts`, `cpu-tier`, `cpu-repair`) live inside their owner's tree and go with it; used standalone they remain under `/private/tmp` only |

What survives an attempt: a strictly improved draft (`match_db.promote_file` -> cache path), a 4 KB `log_tail` in the task history, and compact run JSON in `runs`. An integrated target's draft rows are purged. No process creates directories under `try/runs`, `try/daemon-*`, `try/matching/attempt-*`, `try/ladder` or `try/dashboard-local` any more (the dashboard local-run launcher is moved by R146).

### One-time legacy cleanup (needs explicit approval)

```
python3 tools/scratch_gc.py backfill-drafts           # copy still-referenced drafts into matching.db (safe, idempotent)
python3 tools/scratch_gc.py legacy-plan --output try/reports/legacy-gc-plan.json
python3 tools/scratch_gc.py legacy-apply try/reports/legacy-gc-plan.json --approved-plan <approval_id> --audit try/reports/legacy-gc-audit.json
```

The plan lists whole legacy directories (`try/daemon-*`, `try/matching/attempt-*`, finished `try/runs/*`, `try/ladder/*`, `try/dashboard-local/*` subdirectories, `try/am/w<pid>` and the superseded `try/am/results.txt`) older than `--min-age-days`. It refuses without a matching.db cutover, with live matching processes or active claims, and skips any directory that still holds a draft the store references. Apply re-verifies every identity and never touches `try/am/*.c`, `applied.txt`, caches or reports.

Runtime artifacts stay local and ignored. The canonical queue, locks, ledger and
legacy best drafts remain at `try/matching` and `try/am`. Never move or delete
those paths as part of general housekeeping.

## Inventory

`python3 tools/scratch_inventory.py --output try/reports/inventory.json` reads
scratch files and references from local logs, JSON records and project docs.
It reports logical bytes, allocated bytes counted once per inode, duplicate
contents, active claims and matching PIDs. Process arguments and raw queue records
are excluded from reports. An unavailable process list is unknown, never idle.
On restricted hosts the process check may need normal sandbox approval.

Supply `--temp-root /private/tmp/cvs2-EXACT-RUN` to inspect a particular managed
worker directory; unrelated system temp files are never enumerated. References
are conservative and heuristic, not proof that an unreferenced legacy file is
expendable. Unknown artifacts are retained. Allocated bytes are an upper bound on
physical savings on APFS (clones, compression and open files can differ).

The 2026-10-29 inventory found 819 `ctx.h*` files occupying about 1.11 GiB logical,
and no active matching claims/processes. One malformed legacy JSON summary was
reported and preserved. Local reports: `try/reports/scratch-inventory-20261029.json`
and `try/reports/scratch-gc-20261029.json`; no payloads belong in Git.

## Run lifecycle

`python3 tools/scratch_runs.py create TOPIC --owner OWNER --target TU/FUNCTION`
creates a collision-safe directory under `try/runs`. Use `--parent` for a topic's
experiment directory or an explicitly selected physical worker root.

A run contains `run.json`, `summary.md`, `logs/`, `targets/`, and `cache/`. The
manifest records purpose, owner/PID, source revision, tracked input fingerprint,
targets, structured settings, status, pin and retention classes. Credentials are
excluded from setting keys. Never supply secrets in owner/topic/target fields.
Creation and manifest updates are atomic; concurrent updates use a persistent
per-run flock file. No lock file is collected.

Use `list`, `show RUN`, `finish RUN --status completed|failed|interrupted`, and
`pin RUN` / `unpin RUN`. Mark interrupted processes explicitly after checking
that their work has stopped; age is not a completion signal. Python callers can
use `operation()` to record success/failure automatically, and `artifact()` to
identify evidence, drafts or disposable cache. Runs interrupted by SIGKILL remain
running conservatively until reviewed. `MATCH_RUN_ROOT` selects an existing
manifest-backed parent for child operations.

## Collection

`python3 tools/scratch_gc.py plan --output try/reports/gc-plan.json` only previews.
The conservative policy selects empty, unreferenced top-level daemon directories
older than one day; individually declared cache files under a finished, unpinned
run's `cache/`; unreferenced content-addressed cache payloads; and old
`am/w<digits>/ctx.h.m2c` parsed sidecars whose nonempty source `ctx.h` is retained.
The latter producer/format is verified in `tools/automatch.py` and m2c's
`README.md` / `m2c/c_types.py`: parsed sidecars regenerate from context headers.
No pickle is loaded by the inventory/collector. Other legacy contexts are not
classified by extension alone. Active/unknown matching liveness disables collection.
Generic namespace mentions in docs (such as `try/am`) do not pin the entire
namespace; references to actual files or specific evidence directories protect
those artifacts.

The exact plan includes identities, reasons, allocated-byte estimates and an
approval ID. After the user approves that concrete plan, `apply PLAN
--approved-plan ID --audit try/reports/gc-audit.json` rechecks references, liveness,
identities, pin/status and path boundaries before applying it. A changed plan or
candidate requires a new preview. Directories use atomic empty-only removal;
there is no recursive removal. Repeating a completed cleanup is harmless via a
new empty plan; replaying its old plan is rejected.

The expanded preview `try/reports/scratch-gc-20261029-v3.json` selects 351 old
parsed-cache files (1,063,170,048 allocated bytes, about 1,014 MiB) and 85 empty
daemon directories. The user approved that exact plan and it was applied on
2026-10-29. All 436 candidates were removed, with a durable audit in
`try/reports/scratch-gc-20261029-audit.json`. Total file allocation measured
1,440,100,352 before and 376,967,168 bytes afterward (about 360 MiB remaining),
including report overhead. All 23,504 retained files passed SHA-256 verification,
and all four existing symlinks remained unchanged; the preservation check is in
`try/reports/scratch-gc-preservation-check.json`. Source headers, drafts, logs,
matching state and unknown artifacts remain protected. The initial
empty-directory-only preview reclaimed no bytes. Filesystem free space increased
by 819,200,000 bytes over the measurement interval; APFS and other system activity
mean this is not an exact attribution of physical savings.
Apply journals each removal to the requested audit file, including partial work
if a later candidate changes. It records before/after allocation measurements.

## Producers and shared contexts

Daemon sessions/targets/model loops, automatch invocations and permuter operations
create lifecycle-backed runs. Per-call subprocess environments carry the parent
run and compiler scratch root; daemon thread workers inherit a copied context.
Automatch keeps canonical best drafts/results in `try/am` for compatibility while
moving generated worker contexts into its run. Explicit caller-supplied scratch
paths retain their existing behavior. Supervisor run paths remain under
`try/matching/supervisor` for dashboard compatibility, with added `run.json`
lifecycle metadata. Bounded workers retain physical `/private/tmp` isolation by
default; `--run-parent` selects another explicit parent. Their candidates are
organized by TU/function, and their existing `manifest.json` contract is retained.
Generated `.o` and parsed `.m2c` files under a run's cache are declared as cache
at completion; evidence/draft declarations take precedence.

Automatch CLI uses `try/cache/contexts` as an immutable content-addressed header
store. `MATCH_CONTEXT_CACHE_ROOT` overrides the store. Keys include preprocessed
header bytes (including declarations/includes), m2c/parser source contents,
interpreter version and parsing flags. m2c keeps its own validity checks and
writes its mutable parsed sidecar under a per-entry flock held across the entire
subprocess. No mutable file is hard-linked. Each worker retains per-context hash
references, so evidence does not lose earlier contexts when a later variant runs.
Bounded workers use a private store inside their run; they do not write to the
shared cache. Referenced shared contexts are excluded from GC.

Validation on 2026-10-29: two identical isolated ioctl runs both scored MATCH and
shared one 466,944-byte allocated parsed cache, avoiding another copy of that
allocation. The two-worker isolation check preserved all 32,869 protected file
hashes and stopped before candidate work with a deliberately broken context.
Permuter setup compiled the known ioctl draft successfully; no paid calls or
permuter sweep were needed. Full `ninja` check remained byte-identical and
coverage checks passed.

## Legacy migration

`tools/scratch_migrate.py plan --topic TOPIC --output PLAN PATH...` accepts only
explicitly reviewed old top-level logs. `apply PLAN` checks identity, content
hashes and matching liveness, then moves them into a legacy run. Every original
path remains a relative compatibility symlink, and `path-map.json` records the
mapping/hashes. Original revisions are marked UNVERIFIED rather than attributed
to the import-time checkout. Migration saves no bytes.

The first migration grouped `s90c_ninja.log` and `s90f_matching.log`, both reviewed
as completed validation output, under
`try/legacy/20261029-172111_legacy-s90-validation_u_9u0bwm/`. Both original paths
resolve to identical contents. Other unknown historical material is retained.
The reusable heuristic survey was promoted to `tools/matching_survey.py`; its
original scratch copy remains intact. NOTES now refers to the tracked tool.

### TD-094 legacy review (2026-10-29)

The broader review inventoried every existing scratch entry (36,814) and
classified top-level material before moving anything. Local evidence lives in
`try/reports/td094/`: `before.json`, `classification.json`, `script-review.json`,
three `*-plan.json` previews, three `*-applied.json` results and `preservation.json`.
The structural inventory covers all 157 top-level Python scripts; selected
reusable helpers and experiment harnesses received source review. Unknown files
and experiment trees were retained, not inferred complete from their age.

68 reviewed logs ending in completed build/apply or unittest output were grouped
into these legacy runs (in addition to the earlier two-log pilot):

| Group | Logs | Directory under `try/legacy/` |
|---|---:|---|
| General validation | 12 | `20261029-232541_legacy-other-validation_8wpkw7k8` |
| s58–s60 validation | 13 | `20261029-232641_legacy-s58-s60-validation_obeb15uq` |
| s90 validation | 43 | `20261029-232741_legacy-s90-validation_ea2zzw3a` |

Each run has a human-readable summary, manifest, hash-bearing path map and
relative symlinks at every original path. Preview and apply both checked matching
liveness; an active local Qwen attempt initially delayed this work. The final
preservation comparison passed for all 36,814 original entries: 26,458 unmoved
regular-file hashes, 68 migrated hashes and original-path resolutions, four
pre-existing symlinks and 10,284 retained directories. Canonical queue/draft
paths and uncertain artifacts remain unchanged. This is organization only:
zero bytes reclaimed, no garbage collection or deletion performed.

| Reviewed helper/material | Disposition |
|---|---|
| `try/survey.py` | Original retained; already promoted to `tools/matching_survey.py`. Heuristic assembly counts, not semantic evidence. |
| `try/fd_diff.py` | Original retained; promoted to `tools/framedata_diff.py` with importable comparison and CLI, tests for added/removed/changed moves and export-order independence. |
| `try/am_bulk.py` | Already Git-tracked; retained as the existing legacy bulk-transform utility. No new supported entry point created. |
| `try/port_agg.py`, `try/scan_clay_nested.py`, `try/ctx2_audit.py` | Environment-specific pickle/asset/ELF experiments retained; their output is not promoted as verified findings. |
| `try/s90h_prepare.py`, `try/s90k_prepare.py` | Fixed acceptance/benchmark harnesses retained with historical evidence; existing documented results remain the durable record. |

Compare frame-data exports with
`python3 tools/framedata_diff.py BEFORE.json AFTER.json`. It reports move counts,
changed move keys, timing summaries and changed field names, including non-timing
fields. It needs JSON exports only, writes nothing, and matched the old CLI on
a timing-change fixture. No disc-derived payload was added to Git.
