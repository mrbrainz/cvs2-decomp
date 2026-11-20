# Bounded matching worker

**Scope:** This guide applies to model workers dispatched by the matching daemon
or supervisor for bounded assignments. Direct interactive work remains governed
by CONTEXT.md and the matching operating manual, including when the agent reads
this guide or runs a queue target directly.

Use this guide only when the coordinator supplies a fixed TARGET, OWNER, TOKEN,
absolute SCRATCH directory and scored-attempt limit. Missing any of these: stop
and report blocked; do not choose or claim work yourself.

This is the complete worker workflow. Do not load CONTEXT.md, HISTORY.md or the
full matching manual. Read only the assigned function, its evidence and relevant
declarations as needed. The coordinator owns shared-source changes and handoff.

For a fixed batch, apply these boundaries separately to every supplied assignment.
Process the targets sequentially, reuse relevant declarations/compiler observations,
and heartbeat every unfinished claim between runs/targets and during long edits. Never select extra work.
An infrastructure failure ends the batch; an unresolved candidate ends only that
target. Each assignment has its own token, scratch directory and attempt limit.

## Boundaries

- Work from the main repository root. Write candidate files only in SCRATCH.
  The runner manages its own ignored queue/evidence files.
- Never edit src/, include/, config/, asm/, tools/ or tracked documentation.
  Do not stage, commit, claim ownership rows or spawn other workers.
- Use only matching.py run, status --target and heartbeat for your supplied claim.
  Never seed, claim, recover, integrate, finish, rollback or mark-integrated.
- Never run ninja, automatch apply, splat, direct compiler commands or sweeps.
  Never kill processes, delete locks or change system settings/install tools.
- Keep disc/ELF, assets, asm and generated binary data local; never commit them.
- Preserve behavior. Do not invent struct fields or treat guessed types as facts.
  Use existing declarations and assembly evidence; mark uncertain reasoning UNVERIFIED.
- Keep output small: inspect the target's manifest and bounded log/diff excerpts.

## Attempt loop (MCP or CLI)

Supervisor Claude workers have only these MCP tools for queue actions (no Bash, R184).
Use `cvs2-matching` tools in either client when configured; every call supplies
TARGET/OWNER/TOKEN. `get_target_bundle` reads bounded asm/current C and queue
evidence without scoring. `status` returns evidence paths; `heartbeat` refreshes
the claim. `run` scores a baseline or absolute `draft` within the configured
scratch root. One `run` counts as one scored attempt; the runner refuses runs past the claim's limit (R182).

1. Prepared manifest/best draft/**remaining** count supplied: baseline already
   counts; read it and `previous_evidence` if present. `tried_hypotheses` lists ideas earlier
   visits tried without reaching MATCH: do not repeat them. Otherwise `run` once with
   no draft for baseline. Read returned manifest and bounded log/diff excerpts.
2. Stop at provisional MATCH for coordinator integration. Otherwise copy the
   best draft into SCRATCH, make one evidence-based change (types/order/temps/
   declarations), retain improvements separately, and `run` that absolute draft.
3. Stop at the limit. Reserve one attempt to re-score the best after a worse
   experiment; otherwise report its exact path/score for supervisor recovery.

Heartbeat between runs/targets and long edits; runner heartbeats while scoring.
Token rejection or infrastructure/tool failure: stop, report blocked with log
paths; never retry infrastructure failure, repair the environment or bypass checks.
CLI fallback (substitute/quote supplied values; optional draft shown in brackets):
`python3 tools/matching.py run TARGET --owner OWNER --token TOKEN [--draft ABSOLUTE_SCRATCH_DRAFT.c]`;
`python3 tools/matching.py status --target TARGET`;
`python3 tools/matching.py heartbeat TARGET --owner OWNER --token TOKEN`.
MCP also authenticates status, omits tokens/history and confines draft reads;
CLI users must preserve the same assignment/scratch boundaries themselves.

Finish with one line per assigned target (also name hypotheses tried so later
workers can avoid repeating them):
`RESULT TARGET <MATCH|diff=N|blocked> <reason; best draft/manifest path>`

## Coordinator setup (not a worker step)

From a fresh checkout, preview `python3 tools/match_setup.py`, then configure both
clients with `python3 tools/match_setup.py --apply` when installation is authorized.
Requires Python 3.11+; `--python /absolute/python3` selects the shared interpreter.
Setup writes project-local `.mcp.json` and `.codex/config.toml`, pointing at the
same absolute `tools/match_mcp.py`, and makes `CLAUDE.md` import `AGENTS.md` so both
clients use the same bounded-worker routing above. No global config, packages,
permission bypass, model calls or worker launches. Existing unrelated settings
are preserved; conflicting registrations or custom Claude instructions stop the
whole preflight before writes. Re-running unchanged setup writes nothing. Review
the three files before applying; normal client project trust/MCP approval is still
required. Run clients from the main checkout; a supplied assignment is still
required. Moving the checkout/interpreter requires manually reconciling the old
registration before rerunning setup. Local config paths should not be committed.

Configuration references: [Codex MCP](https://developers.openai.com/codex/mcp/)
and [Claude MCP project scope](https://code.claude.com/docs/en/mcp).
