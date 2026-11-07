# AGENTS.md

Only an agent explicitly assigned as a bounded matching worker by a coordinator
uses **docs/matching-worker.md**. The assignment must supply a target, owner,
token, scratch path and attempt limit (or those values per target in a fixed batch).
That worker does not load full project context; the coordinator handles ownership,
integration, commits and history.

For all other work: read **CONTEXT.md** first and follow it (start-here steps,
ownership table, hard rules, verify, handoff template). Per-session history is in
docs/HISTORY.md; verified findings are in NOTES.md and docs/.
The coordinator may read the worker guide, claim queue targets, and run matching
commands without becoming a bounded worker. Worker-only restrictions apply to
delegated workers, not to the coordinator's own authorized work.
