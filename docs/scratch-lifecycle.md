# Scratch work, runs and cleanup

Where matching tools put files, what survives an attempt, and how to clean up. Full pre-rewrite text (validation
narratives, the 2026-10-29 cleanup numbers, TD-094 review tables): [archive](archive/scratch-lifecycle-2026-11-04.md).

## Layout (since R145)

| Where | What | Lifetime |
|---|---|---|
| `try/matching/matching.db` | queue, attempts, ladder tiers, automatch register, `runs`, `drafts` (hash → C text) | permanent, local, never committed |
| `try/matching/pipeline.lock` | OS file lock held by a local Qwen run (the daemon inherits it, so it survives a dashboard restart) | permanent file, lock released on exit |
| `try/cache/drafts/<sha>.c` | cache of drafts the store points at (retry seeds, ladder best) | regenerable from `matching.db` |
| `try/cache/contexts/` | content-addressed context-header cache | shared; GC never removes referenced entries |
| `try/am/<fn>.c` | automatch best drafts | permanent, never move or delete |
| `/private/tmp/cvs2-work-*` (`cvs2-work-pipeline-<id>` for dashboard runs) | per-attempt compiler / m2c / repair / permuter work, target lists, logs, run manifest | **deleted on exit**; `MATCH_KEEP_WORK=1` keeps them for debugging |
| `try/reports/` | inventories, GC plans and audits | local evidence |
| `try/scratch/<topic>/` | ad-hoc session scripts, logs, drafts, experiments | disposable; 1,494 unreferenced entries moved here 2026-11-06 (manifest `try/reports/scratch-sort-20261106.json`); entries still named by tools or docs stayed at `try/` top level |

What survives an attempt: a strictly improved draft (`match_db.promote_file` → cache), a 4 KB `log_tail` in the task history, and
the compact run record in `runs`. An integrated target's draft rows are purged. Nothing creates `try/runs`, `try/daemon-*`,
`try/matching/attempt-*`, `try/ladder` or `try/dashboard-local` any more. Never move or delete `try/matching` or `try/am` as
housekeeping. Everything here is local and gitignored.

## Runs

A run is a row in `runs` (purpose, owner, pid, status, settings, summary, start/finish) plus, while it works, a temp folder.
Purposes: `pipeline-ladder` (CPU tiers and LLM tiers from the dashboard), `pipeline-qwen` (local Qwen daemon), `ladder`,
`permuter-batch`, daemon and supervisor sessions. Status values: `running`, `completed`, `failed`, `interrupted`.

- A run whose process died stays `running` until someone checks and marks it; age is never a completion signal. The dashboard
  re-adopts a live Qwen daemon after a restart only if its PID's command line still names the run's manifest.
- `python3 tools/scratch_runs.py create|list|show|finish|pin|unpin` manages manifest-backed run folders (collision-safe,
  atomic updates, a per-run lock file that is never collected). Credentials never go in owner/topic/target fields.
- `MATCH_RUN_ROOT` selects a manifest-backed parent for child operations. Bounded workers keep their own `/private/tmp` isolation.
- Process control in every matching tool goes through `tools/xplat.py` (R150): `lock`, `group_kwargs`, `killpg`, `pid_alive`.
  Do not add direct `fcntl`, `os.killpg`, `os.kill(pid, 0)` or `start_new_session` (a test enforces it).

## Collection (always preview first)

```sh
python3 tools/scratch_inventory.py --output try/reports/inventory.json   # read-only: sizes, duplicates, claims, matching PIDs
python3 tools/scratch_gc.py plan --output try/reports/gc-plan.json       # preview only
python3 tools/scratch_gc.py apply try/reports/gc-plan.json --approved-plan ID --audit try/reports/gc-audit.json
```

- The plan lists identities, reasons, allocated-byte estimates and an approval id. **Apply only a plan the user approved**; a
  changed plan or candidate needs a new preview. Apply rechecks references, liveness, identities, pins and path boundaries,
  journals every removal, and never removes recursively. An unknown or unavailable process list means *unknown*, not idle, and
  disables collection.
- Conservative classes: empty unreferenced daemon directories, declared cache files under finished unpinned runs,
  unreferenced content-addressed cache payloads, and old parsed `ctx.h.m2c` sidecars whose `ctx.h` is retained.
- One-time legacy cleanup of the pre-R145 directories (needs explicit approval, refuses with live matching processes or active
  claims, skips any directory holding a draft the store still references):

```sh
python3 tools/scratch_gc.py backfill-drafts      # copy still-referenced drafts into matching.db (safe, idempotent)
python3 tools/scratch_gc.py legacy-plan --output try/reports/legacy-gc-plan.json
python3 tools/scratch_gc.py legacy-apply try/reports/legacy-gc-plan.json --approved-plan ID --audit try/reports/legacy-gc-audit.json
```

## Shared contexts

Automatch uses `try/cache/contexts` as an immutable content-addressed header store (`MATCH_CONTEXT_CACHE_ROOT` overrides it).
Keys include the preprocessed header bytes, m2c/parser sources, interpreter version and parse flags; m2c's mutable parsed sidecar
is written under a per-entry lock held for the whole subprocess; no mutable file is hard-linked. Bounded workers use a private
store inside their run and never write the shared cache.

## Legacy material

`tools/scratch_migrate.py plan|apply` moves explicitly reviewed old top-level logs into a legacy run under `try/legacy/`, leaving
a relative symlink at each original path and a hash-bearing `path-map.json`. It saves no bytes. Unknown historical files are
retained, never inferred expendable from age. Reusable helpers promoted to `tools/`: `matching_survey.py`, `framedata_diff.py`
(`python3 tools/framedata_diff.py BEFORE.json AFTER.json`).
