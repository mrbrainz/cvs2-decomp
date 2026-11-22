# Matching swarm (orchestrator + matcher subagents)

How to run a Claude orchestrator with a swarm of matcher subagents over the shared queue. Modelled on the
2026-11-16/17 Gemini/Antigravity swarm (7 matchers + 1 integrator, game INCLUDE_ASM 1,638 → 1,320). Queue mechanics:
[parallel-matching.md](parallel-matching.md). Bounded worker rules in general: [matching-worker.md](matching-worker.md);
the swarm worker profile is `.claude/agents/swarm-matcher.md`. Results and cost per run: **Runs**.

## Roles

| Role | Who | Does | Never |
|---|---|---|---|
| Orchestrator | the interactive session | claims targets, launches/resumes workers, relays lessons, stages, fixes TU-side declaration clashes, integrates, commits, keeps the token ledger | edits a worker's draft mid-run |
| Matcher | `swarm-matcher` subagent (Sonnet, Bash/Read only) | `bundle` → `best-draft` → one change per `run`, guided by the TU-context diff → `RESULT` lines | edits src/include/config/tools/docs, runs ninja, claims, integrates, commits |

## Preconditions (check before spending any tokens)

1. **The orchestrator holds the Matching / automatch row** (src/, ninja, integration; split from the Matching tools
   row on 2026-11-21). `matching.py run` refuses every scored attempt while another owner holds it (2026-11-21: six
   workers launched under an R212 claim scored nothing). Workers pass `MATCH_ROW_OWNER=<owner cell>` on each run.
2. **No other sweep is working the same targets.** Compare the claim list with any running permuter/ladder target
   file; let it finish first (its improved drafts become the starting point: R212 took `key/skb_on_ck` 17 → 2).
3. Usage (`get_usage`): stay under the CONTEXT.md stop marks; one 6-worker run of 31 targets took ≤23 points of a Pro
   5-hour window (other sessions were also running).
4. The user approved the scope: band, number of workers, model, attempts per target.
5. A new or changed agent profile loads only in a session started after the file changed (headless
   `claude -p --agent swarm-matcher --strict-mcp-config --disable-slash-commands` works at once).

## Orchestrator steps

1. Pick targets: `python3 tools/matching.py bands --max-diff N --limit K` (claim order). Skip targets already at diff 0:
   those are integration problems (for example R195), not matcher work.
2. Group by TU family so each worker reuses declarations (pls26 ×3, exbs ×3, pl_266FC0 ×2, …), 5–6 targets per worker,
   nearest diff first.
3. Claim: `matching.py claim --owner swarm-wN --target TU/FN --attempt-limit 8`; read tokens back from `matching.db`
   (`select owner,target,token,best_diff from targets where owner like 'swarm-w%'`).
4. Give each worker only OWNER, the `MATCH_ROW_OWNER=...` prefix and its TARGET/TOKEN/SCRATCH lines, plus any
   unscored hypothesis from an earlier visit. Launch all in one message, in the background.
5. Relay each `LESSON` line to the workers still running (SendMessage); resume a stopped worker instead of launching a
   new one (no second start cost).
6. Stage each MATCH as it arrives: `python3 tools/match_queue_integrate.py stage TU/FN=/abs/draft.c`. Typical
   rejections and fixes: a duplicate typedef or prototype the TU already has (drop it from the draft); a caller in the
   TU using a cast or an older declaration (cast in the draft). A clash that needs a TU-side caller change can't be
   staged in the same pass, because `tucmp` scores against the committed TU: give it its own ticket.
7. One gate per run: `MATCH_ROW_OWNER=... python3 tools/match_queue_integrate.py integrate --result FILE.json`
   (ninja byte-identical + coverage; it commits one per target). Then `recover` any claim that was not worked, update
   Status, HISTORY and the **Runs** table, and release the row.

## Token-efficiency rules (measured)

- **Use `swarm-matcher`, never general-purpose.** First-turn context: general-purpose 58.6k (inherits every MCP
  server, all system tools, skills, memory), `swarm-matcher` 14.5k in-app (12.9k headless).
- **Cache reads are the bill.** Every turn re-sends the whole context: the first run had 205 worker turns, 8.25M cache
  reads, 0.37M cache writes and 0.11M output. So cut turns, not words: one Bash call per attempt
  (write draft + run + diff + heartbeat), and no turn spent reading docs (the rules are in the profile).
- **Show the diff.** `run` prints only `diff=N`. The TU-context diff (`bundle --draft … | sed -n '/^## Diff vs target/,
  /^## Current C draft/p'`) turned blind guessing into targeted edits (`pl1b_jatck_set`: three blind tries at diff 2,
  then a store swap seen in the diff matched). Trust it over `run` when they disagree (`dm06_id10_move`: run 99,
  bundle MATCH, stage MATCH).
- Stop a target after 3 attempts without improvement; a 3-without-improvement stop is cheaper than spending all 8.
- Keep the orchestrator small: read only worker `RESULT` lines, never transcripts; measure workers from transcript
  usage afterwards.

## Evaluation (2026-11-21)

| Approach | Targets | Matches | Hit rate | Tokens (incl. cache reads) | Tokens per match | Notes |
|---|---|---|---|---|---|---|
| This swarm, first run (6 × Sonnet `swarm-matcher`, diff ≤20 band) | 31 | 10 integrated (+1 staged, blocked by a TU caller) | 32% | 8.73M workers + orchestrator (not separable) | ≈0.9M (workers) | 100 scored runs, ≈6 min of runs; R212's permuter drafts as the starting point |
| This swarm, R216 (4 workers, first-run near misses + 21–60) | 22 | 4 | 18% | 5.52M workers | ≈1.4M (workers) | Cost per match rises as the easy targets go, as expected; still well under the supervisor path |
| Supervisor visits (`match_supervisor.py`, Claude, since 2026-11-18) | 260 | 8 | 3% | 27.8M | ≈3.5M | Bash-less MCP workers, mixed bands, recorded in `attempts` (kind=visit) |
| Gemini/Antigravity swarm (2026-11-16/17, 7 matchers + integrator) | — | ≈318 | — | not recorded | — | Easier queue (1,638 left, many low-diff targets); yield over two days |

Reading it: per match, the lean swarm used about a quarter of the supervisor path's tokens and hit ten times as often
on its band. The Gemini swarm's volume came from a richer queue and two days of running, and its cost is unknown, so
it isn't comparable per token. What carried the yield in both swarms is the same: many interactive workers with
compiler feedback, family-grouped targets and one integrator gating batches. The remaining band (21–60, 172
targets; parked 207) will hit less often, so expect the per-match cost to rise.

## Runs

| Date | Band | Workers | Targets | Scored runs | Matches | Worker tokens (cache r/w, out) | 5-hour window | Game INCLUDE_ASM |
|---|---|---|---|---|---|---|---|---|
| 2026-11-21 (blocked attempt) | ≤20 | 6 × general-purpose | 32 | 0 | 0 | ≈0.44M context, 0 work | 6 → 17% | 1,302 |
| 2026-11-21 first run (no ticket) | ≤20 | 6 × swarm-matcher | 31 | 100 | 10 | 8.25M / 0.37M, 0.11M | 29 → 52% (shared) | 1,299 → 1,289 |
| 2026-11-21 R216 | 11 first-run near misses + 11 from 21–60 | 4 × swarm-matcher | 22 | ≈80 | 4 (2 near miss, 2 band) | 5.18M / 0.25M, 0.09M | 57 → 72% (shared) | 1,289 → 1,285 |
| 2026-11-21/22 R217 (Hydrogen swarm) | diff 1–110 (TU-grouped Waves 1–3 + R195/R213/R214) | 6 × Hydrogen matchers (1 xhigh, 5 high) + 1 × Hydrogen high integrator | Waves 1–3 + 3 startup | — (tucmp + draft_gate) | 65 integrated (Batches 1–8) | — (Antigravity swarm) | 100 → 1% (Hydrogen) | 1,285 → 1,220 |

R216 notes: a second pass on the near misses the first run left at a0-vs-a2/a3 register choices moved none of them
(pshl2d ×2, pls26 type04/type07, skb_on_ck, esel_work_mov13_01). The band worker that matched nothing still cut
pet1e/mv05_01 24 → 4, sp_gauge_up 21 → 6 and block_nage_ck 24 → 6. Follow-up work is in the matching backlog, not
here. Patterns that closed diffs: case-label order (`tk_eff_mv7`), an
early-exit `if (a || b || c) return 0;` for branch layout (`auto_atck_set`), u8 temp masking (`pl1d_sp85`), comparison
direction for c.le/c.lt and operand order.

R217 notes: switching workers to direct `tucmp.py` + `draft_gate.py` in TU context with an `xhigh` closer (`7/10`
diff 1–2 matches) and dedicated `integrator` yielded 65 integrated matches across 8 batches (`2d239c1d`..`8e17fa8a`,
including R195 `vms/dir_name_set`, R214 `set04/pl_spcom_ef2`, and R213 `load_140750/load_set` `.rodata` case fix).
Patterns that closed diffs: typed local struct pointers (`PLW *`, `SignWork *`) eliminating `M2C_FIELD` address CSE;
`*(char **)((u8 *)&sym)` for `%gp_rel` `addiu`+`lw` (`his_model_006`); pre-assigning a branch default before `if` to flip
`$s0`/`$s1` (`pl00_nml_p00`); `u < 1U` on `u8` avoiding `movn`/`bgtz` (`pl1d_sp22`); explicit `return;` before `else` /
after `Push_work(wk);` filling `beq` delay slots (`dm03_id02_move`, `pl0a_sp0b4`); writing `>` / `<=` instead of `<` /
`>=` to emit `slti $at` instead of `$v1` (`sign_type00_end`, `st00_07_move`); falling out of an inner `if` to a shared
`return 0;` avoiding `sltu` (`sp_gauge_up`); `typedef u8 T[N]` fixing early global hoist (`Ave_SifCallRpc`); `s32`
temps/casts for `lbu`+`andi 255` (`pl_range_ck`) and constant-prop suppression (`mc_card_move_0013`); `va_start`
builtin expansion (`MMSG`); `*(struct vec3 *)` 3-float copy (`pl_init`); and forward-declaring `static` TU callees
for IPA (`read07`). Follow-up near-misses and `match_normalize.py` `R_MIPS_LO16` fix (`is_356080/init_univmem`) are
tracked in `R218` and `R219`.
