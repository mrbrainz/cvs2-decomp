# Backlog and history reading

Start with CONTEXT.md, then only the relevant active backlog. Do not load completed-ticket or history archives by default.

## Select and inspect work

- `node tools/backlog.mjs list` lists all active tickets concisely; add `matching`, `tech-debt`, `port` or `research` to narrow it.
- `node tools/backlog.mjs show R15` prints one full ticket, including archived tickets.
- README progress (TD-111): `node tools/readme_progress.mjs` rebuilds the README block (game-code badge, match table from tools/match_progress.py, CI badges, port and research milestones from the phases: Done archive tickets vs open ones, Won't fix ignored) and `docs/progress/stats.json` (last match numbers, used when there is no build). `.githooks/pre-commit` runs it with `--hook` on any commit that touches src/, the port/research backlogs or their archives, and stages README.md and stats.json (so a board **Commit & push** of a phase change carries them too); `.githooks/post-commit` tidies the index after `git commit -- paths`. It never blocks a commit, and skips if README.md has unstaged edits. `--check` reports drift. Tests: `node --test tools/test_readme_progress.mjs`.
- `node tools/backlog.mjs save < edit.json` applies one board edit: `{"backlog","base","op":"upsert","item":{"id",...}}` merges fields into a ticket or creates it (needs a title; defaults to the first column and the next order), and `{"backlog","base","op":"reorder","ids":[...]}` gives the listed tickets their own order values in list order. `base` is the sha256 of the active file as loaded. It prints `{"ok":true,"hash"}`; a stale base exits 3 and an invalid edit (unknown status/phase, duplicate ID, missing dependency) exits 2, both without writing. Archiving still needs `sync`. Tests: `node --test tools/test_backlog.mjs`.
- Editing on the board: open it from the matching dashboard ("Backlog board", `/backlog/`). Drag a card to another column to change its status, or up/down to reprioritise; open a card and press Edit to change its fields; "+ Add ticket" creates one with the next free ID. Each save goes through `save` with the file hash loaded by the page; if an agent changed the file meanwhile, the board says to reload instead of overwriting. Opened as a plain file the board is read-only. The user's own board saves need no Backlog row claim; they are ordinary working-tree changes, committed by the user or by an agent on request (run `sync` first if a card was moved to Done or Won't fix). The board's **Sync** button runs `sync`; **Commit & push** runs `sync`, commits only the changed backlog files (active files and archives, by name; nothing else in the working tree) and pushes the current branch to its upstream. It first shows the files and how many commits the push sends, including any local commits already ahead of the upstream. It refuses while an agent holds the Backlog row, when there is nothing to commit or push, or with no upstream; if the push fails the commit stays local.
- Select the lowest-order Ready item whose dependencies are Done, then check its ownership row in CONTEXT.md. The list command reports dependencies, not ownership availability.
- Active backlog `completed_ids` arrays resolve Done dependencies without reading archives. Closed Won't fix tickets are archived but do not count as Done.
- Read only the selected ticket's references. Historical context is optional, retrieved by ID or date.

Claim the Backlog row only immediately before editing tickets, board files or running `sync`; release after verification and commit. Research and implementation do not reserve it. An idle claim with no staged or unstaged WIP in that row does not block another agent; re-read files and follow CONTEXT.md before taking it over. Defer conflicting documentation edits while continuing independent work. The same short-claim rule applies to the Docs row for handoffs and Status updates.

## Ticket schema (all four backlogs)

Every backlog shares one schema, enforced by `check`, `sync` and `save`:
- Columns: Backlog, Ready, In progress, Blocked, Done, Won't fix. Ready means it can be picked up; Blocked needs something outside the backlog; Won't fix is archived but does not satisfy dependencies.
- Sizes: XS under 1 hour, S half a day, M 1-2 days, L several days, XL split it first.
- Required fields, in this order: `id`, `order`, `phase`, `size`, `status`, `depends` (list), `row`, `read` (list), `title`, `description`, `done_when`. Optional: `note` (status/completion notes), `category`, `origin` (who raised it and why). No other fields. `category` "Testing" (user, 2026-12-04) marks tickets that only check, compare, sweep or accept work (parity, determinism, sweeps, playtests, acceptance checklists), as opposed to tickets that write code the game or player needs; the board's Category filter shows either side.
- Phases are each backlog's areas or milestones (matching P*, tech debt B* by area, port Q*, research T*); `phase` must name one of its own backlog's phases.
- Which backlog: matching targets (functions to match, near-miss clusters, swarm runs) go in the research backlog; the matching roadmap holds matching tooling and the dashboard. A ticket moved between backlogs gets the next free ID of its new backlog and keeps its order; record the old ID in its note (IDs are unique across all backlogs, archives included).
- Some older tickets have an empty `done_when` or `row`; fill them in when picking the ticket up.

Before starting a ticket that spans several independently verifiable milestones, split it into S or M tickets. Give each new ticket one ownership row, a concrete completion check, and only the dependencies it actually needs. If work has already begun, keep the verified part on the original ID, move the remaining acceptance criteria to new IDs, and update dependent tickets before marking the original Done. Do not mark a partly implemented ticket Done by dropping unfinished work from the backlog.

## Complete work

Set the active ticket's status to Done and add a dated completion note, including validation, commit references and limitations. Run `node tools/backlog.mjs sync` to move closed tickets into `docs/archive/*-done.js` and regenerate completed IDs. Run `node tools/backlog.mjs check` before committing; it checks duplicate IDs and missing dependencies across active and archived tickets. IDs and order values remain unchanged. To reopen a ticket, move its full record back into its active file, change its status, and sync.

The board opens with active work. Show completed loads the selected backlog's archive on demand, including when opened directly from Finder. Hide completed restores the active view. The same control includes Won't fix tickets.

## History

`docs/HISTORY.md` is an index plus current handoffs. Its old contents are preserved verbatim across the linked dated `docs/archive/history-*.md` files. Some legacy snapshots contain old Next lists; these are historical evidence, not the current work queue. Numeric filename suffixes preserve original ordering for recurring dates.

Continue appending new handoffs to HISTORY.md; existing daemon handoff output needs no change. Periodically move older entries into dated archives and link them from the index. Keep original text and chronological order; do not convert sessions into tickets or duplicate their full text into ticket records. Search narrowly with `rg -n 'session or ticket' docs/archive/history-*.md` and read only the relevant section.
