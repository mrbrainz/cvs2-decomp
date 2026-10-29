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
