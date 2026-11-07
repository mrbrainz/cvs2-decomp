# AGENTS.md

Model workers dispatched by the matching daemon or supervisor for a bounded
assignment use **docs/matching-worker.md**. The assignment must supply a target,
owner, token, scratch path and attempt limit (or those values per target in a
fixed batch). Such workers do not load full project context; the coordinator
handles ownership, integration, commits and history.

For all other work: read **CONTEXT.md** first and follow it (start-here steps,
ownership table, hard rules, verify, handoff template). Per-session history is in
docs/HISTORY.md; verified findings are in NOTES.md and docs/.
Direct interactive work follows CONTEXT.md, including when the agent reads the
worker guide, claims queue targets, or runs matching commands. The worker guide's
restrictions apply to dispatched model workers, not to direct interactive work.
