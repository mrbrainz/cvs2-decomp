# Tech debt register

One list of known tech debt for the whole codebase (tools/, src/, include/, port/, docs/).
Items come from code reviews, sessions and handoffs. The register itself is
**docs/tech-debt.js** (active entries in `data.activities`, compact Done IDs in `data.completed_ids`). Full closed entries live in **docs/archive/tech-debt-done.js** and are loaded only via Show completed; view it in
docs/backlogs.html#tech-debt (open the file directly; no server or build step). We prioritise by **Value gain** against
**Effort**, then do the work in small committed milestones.

## How to work with this file

**Adding items**
- Add an entry to `activities` in docs/tech-debt.js, field names below. Never reuse or renumber IDs: check active and archived IDs (including Won't fix) before taking the next free `TD-NNN`.
- `title` (**File / folder**): repo-relative path(s), with `:line` when it pins one spot (line numbers drift;
  the item text must still identify the code without them).
- `description` (**Item**): what is wrong and what "done" looks like, in one or two sentences.
- `origin`: where it came from, e.g. `Review 2026-10-27 automatch [Warning]`, `Session s85`.
- `severity`: the severity it was raised with: `Critical`, `Warning`, `Suggestion`,
  `Nitpick`, or `New` (not raised in a review).
- `category`: one main category from the list below (add a second only if it is equal).
- `value_gain`: `High` / `Med` / `Low` plus a short reason (what gets better, for whom).
- `size` (**Effort**): `XS` < 1 h, `S` ~ half a day, `M` ~ 1 day, `L` several days, `XL` split it first.
- `status`: `Open`, `Partly done`, `In progress`, `Won't fix`, `Done`; `note` holds the owner/date,
  commit, reason or what is left. `order` = Priority; `phase` = band B1 efficiency (1-15),
  B2 XS (16-57), B3 S/M (58+); `depends` = list of IDs.
- Check for a duplicate first; merge into the existing entry instead of adding a second one.
- Debt that is just "not matched yet" is not tech debt (that's INCLUDE_ASM / docs/hand-matches.json).

Run `node tools/backlog.mjs sync` after closing tickets, then `node tools/backlog.mjs check`. See docs/backlog-workflow.md for compact listing, single-ticket reads and archive maintenance.

**Doing items**
- Claim the matching **Ownership** row in CONTEXT.md before editing the files (same rules as
  any other work). Set `status` to `In progress` (`note`: owner, date) in the same claim commit.
- Follow **Verify** in CONTEXT.md: matching tools need an output-identical check on a sample TU
  (or `ninja` + `tools/coverage.py --check` when they touch src/); INCLUDE_ASM must not go up.
- On finish, set `status` to `Done` and `note` to the commit; keep `order` for history.
  Bump the top-level `updated` and `baseline` (`N done of M`).

**Prioritising** (after populating)
- Rank open rows by Value gain (High > Med > Low), then by Effort (smaller first).
  High/XS-S items are quick wins; High/L items get split into smaller rows.
- Record the agreed order in `order` (lower = higher priority); keep entries sorted by it.
- Agreed order (2026-10-27): (1) compute/token efficiency first (1-15), (2) then XS items (16-57),
  (3) then S/M items; within each band safety (Security, Data integrity, Reliability) before
  other categories, then Value gain / Effort.

**Value categories**
`Reliability` (hangs, crashes, interrupted runs) · `Data integrity` (shared files / results left
wrong) · `Correctness` (wrong output) · `Compute efficiency` (CPU / wall time per sweep) ·
`Token efficiency` (less agent context or re-reading) · `Test coverage` · `Security` (injection,
untrusted input) · `Maintainability` (structure, readability) · `Best practice` (idioms, hygiene) ·
`Redundancy` (duplicated code or data).
