# Tech debt register

One list of known tech debt for the whole codebase (tools/, src/, include/, port/, docs/).
Items come from code reviews, sessions and handoffs. We prioritise by **Value gain** against
**Effort**, then do the work in small committed milestones.

## How to work with this file

**Adding items**
- Append a row to the table. Never reuse or renumber IDs: take the next free `TD-NNN`.
- **File / folder**: repo-relative path(s), with `:line` when it pins one spot (line numbers drift;
  the item text must still identify the code without them).
- **Item**: what is wrong and what "done" looks like, in one or two sentences. Long detail goes in
  a `### TD-NNN` note under **Details**, not in the table.
- **Origin**: where it came from, e.g. `Review 2026-10-27 automatch [Warning]`, `Session s85`.
- **Orig. category**: the severity it was raised with: `Critical`, `Warning`, `Suggestion`,
  `Nitpick`, or `New` (not raised in a review).
- **Value category**: one main category from the list below (add a second only if it is equal).
- **Value gain**: `High` / `Med` / `Low` plus a short reason (what gets better, for whom).
- **Effort**: `XS` < 1 h, `S` ~ half a day, `M` ~ 1 day, `L` several days, `XL` split it first.
- **Status**: `open`, `in progress (owner, date)`, `done (commit)`, `wontfix (reason)`.
- Check for a duplicate first; merge into the existing row instead of adding a second one.
- Debt that is just "not matched yet" is not tech debt (that's INCLUDE_ASM / STATUS.md).

**Doing items**
- Claim the matching **Ownership** row in CONTEXT.md before editing the files (same rules as
  any other work). Set Status to `in progress (...)` in the same claim commit.
- Follow **Verify** in CONTEXT.md: matching tools need an output-identical check on a sample TU
  (or `ninja` + `tools/coverage.py --check` when they touch src/); INCLUDE_ASM must not go up.
- On finish, set Status to `done (<commit>)`. Leave the row in place (history); prune done rows
  only during a prioritisation pass.

**Prioritising** (after populating)
- Rank open rows by Value gain (High > Med > Low), then by Effort (smaller first).
  High/XS-S items are quick wins; High/L items get split into smaller rows.
- Record the agreed order in the **Priority** column (1 = next). Leave it empty until then.

**Value categories**
`Reliability` (hangs, crashes, interrupted runs) · `Data integrity` (shared files / results left
wrong) · `Correctness` (wrong output) · `Compute efficiency` (CPU / wall time per sweep) ·
`Token efficiency` (less agent context or re-reading) · `Test coverage` · `Security` (injection,
untrusted input) · `Maintainability` (structure, readability) · `Best practice` (idioms, hygiene) ·
`Redundancy` (duplicated code or data).

## Register

| ID | Priority | File / folder | Item | Origin | Orig. category | Value category | Value gain | Effort | Status |
|---|---|---|---|---|---|---|---|---|---|
| TD-001 | | tools/automatch.py (`sh`, `_build_ok`) | No timeouts on shell calls: a hung wibo/MWCC blocks `apply` or a `try` worker forever. Add `timeout=` per call site, treat `TimeoutExpired` as compile/build failure. | Review 2026-10-27 automatch | Warning | Reliability | High: unattended sweeps/applies can't stall while holding the Match row | S | open |
| TD-002 | | tools/automatch.py (`_changed_job`, `_score`) | `retry-changed` flags drafts as changed when `_score` saved them after `_need_m2c_h`/`cast_repair`, or they came from pair variants. Normalise both sides; collect pair variants in drafts mode. Done: a second `--dry` reports ~0 changed. | Review 2026-10-27 automatch | Warning | Compute efficiency | High: stops re-scoring the same functions every retry run | S | open |
| TD-003 | | tools/automatch.py (`cmd_retry_changed`), try/am/results.txt | Changed rows are removed from `results.txt` before re-scoring; a crash loses their old diff=N results. Keep old rows until replaced. | Review 2026-10-27 automatch | Warning | Data integrity | Med: no lost near-matches after a crash | S | open |
| TD-004 | | tools/automatch.py (`default_else_block`) | Nested matches mix offsets of the original and edited text, producing garbled drafts. Splice into the edited text; add a nested-if test. | Review 2026-10-27 automatch | Warning | Correctness | Med: variant works on nested code (more matches possible) | S | open |
| TD-005 | | tools/automatch.py (`prototypes`) | TU-local typedef scan misses indented `} Foo;`, same-line close brace, `typedef struct Tag Foo;`; header filter `\bT\s*;` matches same-named vars. Brace-aware scan + warn when most of a TU fails as m2c. | Review 2026-10-27 automatch | Warning (+Suggestion) | Reliability | High: prevents a repeat of s74-s85, where every draft silently failed | M | open |
| TD-006 | | tools/test_automatch.py (new) | No tests for automatch: add pure-function tests (`prototypes` fixtures, `fixup`, `cast_repair`, `default_else_block`, `ne_chain_switch`, `trim_call_args`, `_score` parsing). | Review 2026-10-27 automatch | Suggestion | Test coverage | High: catches silent pipeline regressions early | S | open |
| TD-007 | | tools/automatch.py (`try_one`, `pair_variants`) | Identical variant strings are compiled repeatedly. One `seen` set across single and pair variants. | Review 2026-10-27 automatch | Suggestion | Compute efficiency | Med: fewer MWCC runs per function | S | open |
| TD-008 | | tools/automatch.py (`_score`) | Every variant overwrites `try/am/<fn>.c`; an interrupted run leaves the last variant, not the best. Score in `WORK/`, copy only the best. | Review 2026-10-27 automatch | Suggestion | Data integrity | Low: only matters for interrupted or concurrent runs | S | open |
| TD-009 | | tools/automatch.py (`sh` call sites) | Only `--tu` is shell-quoted; other calls interpolate paths. Use list args or `shlex.quote` everywhere. | Review 2026-10-27 automatch | Suggestion | Security | Low: paths are repo-generated today | XS | open |
| TD-010 | | tools/automatch.py | Type→size map repeated in ~5 places with slight differences. One constant, keeping each site's accepted types. | Review 2026-10-27 automatch | Nitpick | Redundancy | Low: one place to change | S | open |
| TD-011 | | tools/automatch.py | `open()` without `with`; shared files (PLW.txt, src/*.c, c_data.txt) written non-atomically. Add a temp + `os.replace` write helper. | Review 2026-10-27 automatch | Nitpick | Best practice | Low-Med: no truncated shared files on a crash | S | open |
| TD-012 | | tools/automatch.py | 1,850-line module: move ~50 variants to `tools/automatch_variants.py` with a registry list, replacing the long line in `try_one`. Output-identical check. | Review 2026-10-27 automatch (backlog) | New | Maintainability / Token efficiency | Med: smaller reads for agents, easier to add variants | M | open |

## Details

(Optional `### TD-NNN` notes for items that need more than the table row.)
