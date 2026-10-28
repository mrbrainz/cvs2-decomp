# HISTORY.md — index and current handoffs

Read only the relevant dated archive when historical detail is needed. Archives preserve the previous log verbatim, including legacy snapshots and caveats. Filenames with numeric suffixes preserve original ordering when dates recur.

## Archived sessions

- [preamble](archive/history-preamble.md)
- [2026-10-14](archive/history-2026-10-14.md)
- [2026-10-15](archive/history-2026-10-15.md)
- [2026-10-24](archive/history-2026-10-24.md)
- [2026-10-25](archive/history-2026-10-25.md)
- [2026-10-26](archive/history-2026-10-26.md)
- [2026-10-27](archive/history-2026-10-27.md)
- [2026-10-28](archive/history-2026-10-28.md)

## Current handoffs

Append new handoffs here using CONTEXT.md. Periodically move older entries into dated files under `docs/archive/` and add links above; do not load all archives as session context.

- 2026-10-28 (Docs: active backlogs and dated archives; Codex): claim 3aeddc1. Moved 83 closed tickets into four per-backlog archives; 61 active tickets remain. Preserved all original ticket fields and IDs, generated compact completed_ids for Done dependency resolution, and added dependency/duplicate validation plus compact list/show/sync/check commands in tools/backlog.mjs. Board loads completed tickets on demand and preserves chips/order. Migrated previous 357,362-byte HISTORY verbatim into eight dated archive files (including legacy snapshots), retaining this index/current handoff destination for daemon compatibility. User selected dated history archives rather than synthetic completed tickets. Updated operating/tech-debt instructions and ownership coverage. Verification: all original ticket records compare exactly after recombination; ordered history archive concatenation equals original byte-for-byte; all four board views pass initial lazy-load, show/hide, tab and cache render checks; CLI dependency checks, archived ticket lookup, sync idempotence, syntax and git diff --check pass. Visual browser appearance not checked. Game source untouched: INCLUDE_ASM unchanged (6,547); build not run for documentation/UI-only work. Uncommitted: none owned after completion commit. Running: none. Next: use compact list/show and archive completed tickets with sync. Released: Docs and Backlog rows.

- 2026-10-28 (Match: R23 setup command; Codex s90i): claim f3d6d32; implementation e01145c. Added tools/match_setup.py (Python 3.11+) with preview default and explicit --apply for project-local Claude .mcp.json/Codex .codex/config.toml using identical interpreter/server arguments. Claude imports AGENTS.md so both clients use the existing bounded-worker route to docs/matching-worker.md. Preserves unrelated config/comments, rejects conflicting registrations, custom CLAUDE.md, malformed config and escaping destination symlinks in preflight; unchanged reruns write nothing. Preview lists changed paths without exposing existing config secrets. Documented setup, trust/approval and relocation limits; R23 archived Done via backlog sync, R24 remains separate. No persistent registration installed in this checkout, model calls, live workers, pilot, twin sweep, installs or pushing. Earlier Claude acceptance cost remains $0.0368246; Codex dollar cost remains unknown, no combined dollar total inferred.
  - Before -> after 6547 -> 6547 INCLUDE_ASM (+0). Setup 4, MCP 11, matching 26, daemon 53, automatch 9 tests pass; setup writes confined to temporary fixture checkouts. ninja no-work; direct tools/check.py build/SLUS_202.46 disc/SLUS_202.46 OK byte-identical (initial argumentless invocation corrected). Coverage --check, backlog sync/check, roadmap syntax and git diff --check pass. Existing automatch ResourceWarnings remain. Actual client/model setup acceptance was not rerun; R22 prior CLI acceptance remains the evidence for the shared server. Usage 47%/8% start -> 49%/8% five-hour/weekly at verification; context-left unavailable. Uncommitted: none owned after release commit. Running: none. Next: R24 daemon workflow docs; apply client setup only with installation authorization. Released: Match, Docs and Backlog rows. Not pushed.
