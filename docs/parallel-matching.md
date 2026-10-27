# Parallel matching operating manual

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
- permute.py/batch/splice use try/perm/FUNCTION and try/am/results.txt:
  not worker-safe; excluded from this minimal workflow.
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
an immediate nonzero exit with zero candidates. It retains its fixture and runs
under /private/tmp for inspection. Verified 2026-10-27: 38,210 protected files
unchanged; ADNS_Initialize diff=6, ioctl provisional MATCH; TU ioctl MATCH.
