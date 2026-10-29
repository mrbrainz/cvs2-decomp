# Scratch runs and collection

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
The current conservative policy selects empty, unreferenced top-level daemon
directories older than one day, plus individually declared cache files under a
completed, unpinned run's `cache/`. It never infers cache eligibility from a file
extension alone. Active/unknown matching liveness disables collection.

The exact plan includes identities, reasons, allocated-byte estimates and an
approval ID. After the user approves that concrete plan, `apply PLAN
--approved-plan ID --audit try/reports/gc-audit.json` rechecks references, liveness,
identities, pin/status and path boundaries before applying it. A changed plan or
candidate requires a new preview. Directories use atomic empty-only removal;
there is no recursive removal. Repeating a completed cleanup is harmless via a
new empty plan; replaying its old plan is rejected.

The first preview selected 73 old empty daemon directories, reclaiming **zero
allocated file bytes**. Removing these reduces clutter only. No real cleanup has
been applied. Evidence, drafts, unknown legacy outputs and old context copies are
retained pending their explicit classification.
