# AGENTS.md

For a bounded matching worker with a supplied target, owner, token, scratch path
and attempt limit (or a fixed batch supplying those values per target): read
**docs/matching-worker.md** and follow that workflow.
Do not load the full project context; the coordinator handles ownership,
integration, commits and history.

For all other work: read **CONTEXT.md** first and follow it (start-here steps,
ownership table, hard rules, verify, handoff template). Per-session history is in
docs/HISTORY.md; verified findings are in NOTES.md and docs/.
