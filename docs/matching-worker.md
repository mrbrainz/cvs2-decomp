# Bounded matching worker

Use this guide only when the coordinator supplies a fixed TARGET, OWNER, TOKEN,
absolute SCRATCH directory and scored-attempt limit. Missing any of these: stop
and report blocked; do not choose or claim work yourself.

This is the complete worker workflow. Do not load CONTEXT.md, HISTORY.md or the
full matching manual. Read only the assigned function, its evidence and relevant
declarations as needed. The coordinator owns shared-source changes and handoff.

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

## Attempt loop

Substitute the supplied values below, quoting paths and values for the shell.

1. Run the baseline through the queue:
   `python3 tools/matching.py run TARGET --owner OWNER --token TOKEN`
2. Read the returned manifest/log. Candidate entries contain draft_path and
   comparison_result. MATCH is provisional until the coordinator integrates it.
3. If not MATCH, copy a promising draft into SCRATCH and edit that copy. Inspect
   only relevant source/assembly/declarations. Try one evidence-based change at a
   time: signedness/width, expression or statement order, temporaries, or existing
   argument/global declarations. MWCC target flags are -O3,p; the runner owns them.
4. Score the copy:
   `python3 tools/matching.py run TARGET --owner OWNER --token TOKEN --draft ABSOLUTE_SCRATCH_DRAFT.c`
   Save each improving draft separately; never overwrite the only best version.
5. Stop immediately at MATCH or at the scored-attempt limit (baseline counts).
   If budget remains, re-score the best saved draft as the final run; reserve an
   attempt for this when exploring a worse candidate. Otherwise report its exact
   path and score so the supervisor can recover it from retained history.

Between runs, heartbeat if editing takes time:
`python3 tools/matching.py heartbeat TARGET --owner OWNER --token TOKEN`
The runner refreshes its own heartbeat during a run. If the token/owner is
rejected, stop. On missing compiler/input, permissions/auth errors or a runner
failure, report blocked with the log path; do not repeatedly retry infrastructure
failures or repair the environment. Do not bypass a failed comparison.

Finish with one line:
`RESULT TARGET <MATCH|diff=N|blocked> <reason; best draft/manifest path>`
