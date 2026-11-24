# Matching swarm (orchestrator + matcher subagents)

How to run a Claude orchestrator with a swarm of matcher subagents over the shared queue. Modelled on the
2026-11-16/17 Gemini/Antigravity swarm (7 matchers + 1 integrator, game INCLUDE_ASM 1,638 → 1,320). Queue mechanics:
[parallel-matching.md](parallel-matching.md). Bounded worker rules in general: [matching-worker.md](matching-worker.md);
the swarm worker profile is `.claude/agents/swarm-matcher.md`. Results and cost per run: **Runs**.

## Roles

| Role | Who | Does | Never |
|---|---|---|---|
| Orchestrator | the interactive session | claims targets, launches/resumes workers, relays lessons, commits TU prep, stages, integrates, keeps the token ledger | edits a worker's draft mid-run |
| Matcher | `swarm-matcher` subagent (Sonnet, Bash/Read only) | `bundle` → `best-draft` → one change per `run`, scored in TU context with `tucmp.py`, gated with `draft_gate.py` → `RESULT` lines, with any TU prep as `prep: "OLD=>NEW"` | edits src/include/config/tools/docs, runs ninja, claims, integrates, commits |
| Closer | `swarm-matcher` with `model: opus` (Agent tool override) | the same profile on the diff 1–2 near misses the matchers leave | as Matcher |

## Preconditions (check before spending any tokens)

1. **The orchestrator holds the Matching / automatch row** (src/, ninja, integration; split from the Matching tools
   row on 2026-11-21). `matching.py run` refuses every scored attempt while another owner holds it (2026-11-21: six
   workers launched under an R212 claim scored nothing). Workers pass `MATCH_ROW_OWNER=<owner cell>` on each run.
2. **No other sweep is working the same targets.** Compare the claim list with any running permuter/ladder target
   file; let it finish first (its improved drafts become the starting point: R212 took `key/skb_on_ck` 17 → 2).
3. Usage (`get_usage`): stay under the CONTEXT.md stop marks; one 6-worker run of 31 targets took ≤23 points of a Pro
   5-hour window (other sessions were also running).
4. The user approved the scope: band, number of workers, model, attempts per target.
5. A changed agent profile reaches workers spawned after the change, also in the same session (2026-11-22: a
   zero-tool spawn quoted the new rule); workers already running keep the old text, so send them the change.

## Orchestrator steps

1. Pick targets: `python3 tools/matching.py bands --max-diff N --limit K` (claim order). Go wide: R217 took diff 1–110
   and matched whole TUs (`em_184520` 7/7, `mc` 11). Targets already at diff 0 are integration problems: they need TU
   prep (step 6), not matcher work.
   Open the run record once the groups are written: `python3 tools/match_swarm.py start <id> --band TEXT --run-dir RUN
   --window PCT` (R231: a matching.db `runs` row, purpose `swarm`, that the dashboard reads).
2. Group by TU so each worker reuses declarations and the TU's struct types (pls26 ×3, exbs ×3, pl_266FC0 ×5, …),
   5–6 targets per worker, nearest diff first. Hand the diff 1–2 leftovers to the closer.
3. Claim: write `try/scratch/swarm_<id>/groups.txt` (`W TU/FN ...` per worker), then
   `python3 tools/match_swarm.py claim RUN TAG` (recovers blocked claims, `--retry-submitted` for submitted ones; owners
   `swarm-TAG-wW`). For a revisit, `match_swarm.py prior TARGETS --runs 'try/scratch/swarm_<old>_*' --out RUN/prior.txt`
   scores the earlier drafts in TU context and keeps the best; hints go in `RUN/notes.txt` (`TU/FN|text`).
4. `python3 tools/match_swarm.py brief RUN TAG` writes each worker's `w<W>/brief.txt` (TARGET TOKEN SCRATCH lines plus
   hint lines). Give each worker only OWNER, the `MATCH_ROW_OWNER=...` prefix and its brief. Launch all in one message, in the background.
5. Relay each `LESSON` line to the workers still running (SendMessage); resume a stopped worker instead of launching a
   new one (no second start cost).
6. TU prep, in the run: when a RESULT carries `prep: "OLD=>NEW"` (a caller cast, a prototype, a forward `static`
   declaration), `MATCH_ROW_OWNER=... python3 tools/match_prep.py apply TU/FN "OLD=>NEW" ...` applies it exactly once,
   runs the byte-identical gates and commits src/TU.c alone (`Match: TU prep for TU/FN, +0 matched (N game
   INCLUDE_ASM)`); it restores the TU on any failure. `stage` and `tucmp` score against the committed TU, so the prep must land
   first (R217: set04, vms, pl_266FC0 and hr prep cleared R195 and R214, which earlier runs had parked as tickets).
7. Stage each MATCH as it arrives: `python3 tools/match_queue_integrate.py stage TU/FN=/abs/draft.c`. A typedef,
   extern or prototype identical to the TU's (a sibling landed it first) is stripped by `draft_gate` and the stripped
   draft is staged; different text is still a `duplicate` rejection. `reloc: target relocates X` means the draft
   names the wrong symbol (R229).
8. One integrate gate for each set of staged matches (R217 ran eight): `MATCH_ROW_OWNER=... python3 tools/match_queue_integrate.py integrate --result FILE.json`
   (ninja byte-identical + coverage; it commits one per target). Then `recover` any claim that was not worked, and
   close the run record: `match_swarm.py result <id> --session S --agents A,B,...` (each worker's last RESULT report
   from its transcript) and `match_swarm.py finish <id> --integrated N --include-asm "X → Y" --prep-commits N
   --scored-runs TEXT --window PCT --stop-reason TEXT --session S --agents A,B,...` (tokens from the same transcripts),
   which prints the **Runs** table line. Update Status, HISTORY and the **Runs** table, and release the row.

## Token-efficiency rules (measured)

- **Use `swarm-matcher`, never general-purpose.** First-turn context: general-purpose 58.6k (inherits every MCP
  server, all system tools, skills, memory), `swarm-matcher` 14.5k in-app (12.9k headless).
- **Cache reads are the bill.** Every turn re-sends the whole context: the first run had 205 worker turns, 8.25M cache
  reads, 0.37M cache writes and 0.11M output. So cut turns, not words: one Bash call per attempt
  (write draft + run + diff + heartbeat), and no turn spent reading docs (the rules are in the profile).
- **Show the diff, in TU context.** `run` prints only `diff=N` and compiles the draft without the TU. `tucmp.py TU FN
  draft -v` splices it into the TU as integration does and prints the instruction diff in under a second; it replaced
  the `bundle --draft` view after R217. The diff turned blind guessing into targeted edits (`pl1b_jatck_set`: three
  blind tries at diff 2, then a store swap seen in the diff matched); trust it over `run` (`dm06_id10_move`: run 99,
  TU MATCH).
- Stop a target after 3 attempts without improvement; a 3-without-improvement stop is cheaper than spending all 8.
- Keep the orchestrator small: read only worker `RESULT` lines, never transcripts; measure workers from transcript
  usage afterwards.

## Evaluation (2026-11-22)

| Approach | Targets | Matches | Hit rate | Tokens (incl. cache reads) | Tokens per match | Notes |
|---|---|---|---|---|---|---|
| This swarm, first run (6 × Sonnet `swarm-matcher`, diff ≤20 band) | 31 | 10 integrated (+1 staged, blocked by a TU caller) | 32% | 8.73M workers + orchestrator (not separable) | ≈0.9M (workers) | 100 scored runs, ≈6 min of runs; R212's permuter drafts as the starting point |
| This swarm, R216 (4 workers, first-run near misses + 21–60) | 22 | 4 | 18% | 5.52M workers | ≈1.4M (workers) | Cost per match rises as the easy targets go, as expected; still well under the supervisor path |
| Gemini 4 Hydrogen swarm, R217 (5 matchers + xhigh closer + integrator, diff 1–110) | not recorded | 65 integrated | — | not recorded | — | Used a whole Hydrogen 5-hour window (separate quota); TU prep commits in the run; tucmp + draft_gate as the worker loop |
| This swarm, R218 (Opus closer + 6 Sonnet, R217 near misses + 21–60) | 33 | 3 | 9% | 8.68M workers | ≈2.9M (workers) | No near miss closed; the leftovers share register-choice and delay-slot causes (R220) |
| Supervisor visits (`match_supervisor.py`, Claude, since 2026-11-18) | 260 | 8 | 3% | 27.8M | ≈3.5M | Bash-less MCP workers, mixed bands, recorded in `attempts` (kind=visit) |
| Gemini/Antigravity swarm (2026-11-16/17, 7 matchers + integrator) | — | ≈318 | — | not recorded | — | Easier queue (1,638 left, many low-diff targets); yield over two days |

Reading it: per match, the lean Claude swarm used about a quarter of the supervisor path's tokens and hit ten times as
often on its band. R217 integrated 65 in one window against 14 in our two runs; its cost per match is unknown, so the
comparison is on yield only. What it did differently, now in the steps and the profile above: TU prep committed
inside the run instead of parked as tickets, the TU-context `tucmp` score and `draft_gate` in every worker's loop, a
stronger closer for diff 1–2 (7 of 10), a wider band grouped by whole TU, and more source patterns. What carried the
yield in every swarm is the same: many interactive workers with compiler feedback, TU-grouped targets and one
integrator gating sets of matches.

## Runs

| Date | Band | Workers | Targets | Scored runs | Matches | Worker tokens (cache r/w, out) | 5-hour window | Game INCLUDE_ASM |
|---|---|---|---|---|---|---|---|---|
| 2026-11-21 (blocked attempt) | ≤20 | 6 × general-purpose | 32 | 0 | 0 | ≈0.44M context, 0 work | 6 → 17% | 1,302 |
| 2026-11-21 first run (no ticket) | ≤20 | 6 × swarm-matcher | 31 | 100 | 10 | 8.25M / 0.37M, 0.11M | 29 → 52% (shared) | 1,299 → 1,289 |
| 2026-11-21 R216 | 11 first-run near misses + 11 from 21–60 | 4 × swarm-matcher | 22 | ≈80 | 4 (2 near miss, 2 band) | 5.18M / 0.25M, 0.09M | 57 → 72% (shared) | 1,289 → 1,285 |
| 2026-11-21/22 R217 (Hydrogen swarm) | diff 1–110 (TU-grouped, plus R195/R213/R214) | 6 × Hydrogen matchers (1 xhigh, 5 high) + 1 × Hydrogen high integrator | not recorded | — (tucmp + draft_gate) | 65 integrated (8 integrate gates) | — (Antigravity swarm) | 100 → 1% (Hydrogen) | 1,285 → 1,220 |
| 2026-11-22 R218 | 15 R217 near misses (tucmp 1–8) + 18 from 21–60, TU-grouped | 1 × Opus closer + 6 × swarm-matcher | 33 | ≈120 tucmp attempts | 3 (all band, pls2c ×2 + pls22) | 8.18M / 0.37M, 0.13M (closer 2.67M of the reads) | 6 → 26% | 1,220 → 1,217 |
| 2026-11-22 R221 | 31 from diff 32–60 (TU-grouped) + 5 R204/R210 no-draft targets | 6 × swarm-matcher | 36 | ≈130 | 11 integrated (+1 tucmp MATCH that ninja rejected) | 14.1M / 0.55M, 0.19M | 29 → 71% | 1,215 → 1,204 |
| 2026-11-22 R226 run 1 | 16 near misses 1–20 + 20 from 21–44 (TU-grouped, R220 register cluster skipped) | 6 × swarm-matcher | 36 | ≈170 | 9 integrated | 14.2M / 0.53M, 0.19M | 2 → 9% | 1,203 → 1,194 |
| 2026-11-22/23 R226 run 2 | 36 from diff 32–61 (TU-grouped) | 6 × swarm-matcher | 36 | ≈190 | 22 integrated (+3 TU prep commits) | 14.5M / 0.51M, 0.19M | 9 → 16% | 1,194 → 1,172 |
| 2026-11-23 R226 run 3 | 36 from diff 42–68 + 4 jatck_set siblings (17–105) | 6 × swarm-matcher | 40 | ≈200 | 30 integrated (+6 TU prep commits) | 13.1M / 0.49M, 0.18M | 16 → 23% | 1,172 → 1,142 |
| 2026-11-23 R226 run 4 | 36 from diff 43–72 (TU-grouped) | 6 × swarm-matcher | 36 | ≈200 | 12 integrated (+2 TU prep commits) | 16.4M / 0.53M, 0.20M | 23 → 29% | 1,142 → 1,130 |
| 2026-11-23 R226 run 5 | 36 from diff 54–81 + 5 special_ck siblings (21–86) | 6 × swarm-matcher | 41 | ≈190 | 19 integrated (+2 tucmp MATCHes ninja rejected, R225 effect) | 13.8M / 0.50M, 0.18M | 29 → 36% | 1,130 → 1,111 |
| 2026-11-23 R226 run 6 | 36 family-grouped (st*_move, pl*_sp*, bat_*_init, ce, pshl, staff; diff 56–143) | 6 × swarm-matcher | 36 | ≈210 | 9 integrated | 16.4M / 0.54M, 0.20M | 36 → 43% | 1,111 → 1,102 |
| 2026-11-23 R226 run 7 | 36 from diff 54–89 (TU-grouped) | 6 × swarm-matcher | 36 | ≈210 | 19 integrated (+1 TU prep commit) | 17.6M / 0.55M, 0.20M | 43 → 50% | 1,102 → 1,083 |
| 2026-11-23 R226 run 8 | 36 from diff 58–99 (TU-grouped) | 6 × swarm-matcher | 36 | ≈190 | 23 integrated (+3 TU prep commits) | 11.8M / 0.48M, 0.16M | 50 → 56% | 1,083 → 1,060 |
| 2026-11-23 R226 run 9 | 36 from diff 67–114 (TU-grouped) | 6 × swarm-matcher | 36 | ≈200 | 18 integrated (+1 TU prep commit) | 14.6M / 0.54M, 0.19M | 56 → 62% | 1,060 → 1,042 |
| 2026-11-23 R226 run 10 | 36 from diff 87–129 (TU-grouped) | 6 × swarm-matcher | 36 | ≈200 | 10 integrated | 15.7M / 0.59M, 0.22M | 62 → 70% | 1,042 → 1,032 |
| 2026-11-23 R230 run 1 | 31 R226 near misses (tucmp 2–8) + 6 from 56–64 | 6 × swarm-matcher | 37 | ≈130 | 7 integrated (+2 TU prep commits) | 9.63M / 0.39M, 0.14M | 3 → 11% | 1,032 → 1,025 |
| 2026-11-23 R230 run 2 | 36 from diff 68–98 (TU/family-grouped) | 6 × swarm-matcher | 36 | ≈200 | 12 integrated (+1 tucmp MATCH rejected as a volatile hack) | 15.5M / 0.56M, 0.20M | 11 → 20% | 1,025 → 1,013 |
| 2026-11-23 R230 run 3 | 36 from diff 102–131 (TU/family-grouped) | 6 × swarm-matcher | 36 | ≈190 | 11 integrated (+2 TU prep commits) | 19.7M / 0.63M, 0.24M | 20 → 31% | 1,013 → 1,002 |
| 2026-11-23 R230 run 4 | 36 from diff 131–145 + sort_win (run 3 near miss) | 6 × swarm-matcher | 37 | ≈190 | 16 integrated (+2 TU prep commits; 2 needed a duplicate typedef dropped) | 13.4M / 0.54M, 0.17M | 31 → 38% | 1,002 → 986 |
| 2026-11-23 R230 run 5 | last 9 of 131–150 + 18 R230 near misses (tucmp 1–16) | 6 × swarm-matcher | 27 | ≈150 | 8 integrated (+2 TU prep commits) | 9.35M / 0.38M, 0.14M | 38 → 45% | 986 → 978 |
| 2026-11-23 d22-1 | 24 from diff 66-178 (TU-grouped, register-shift cluster skipped) | 6 × swarm-matcher | 24 | ≈140 | 7 integrated | 10.28M / 0.50M, 0.16M | 0 → 8% | 949 → 942 |
| 2026-11-23 d22-2 | 24 from diff 156-186 (TU-grouped) | 6 × swarm-matcher | 24 | ≈170 | 3 integrated (+1 TU prep commit) | 11.39M / 0.51M, 0.18M | 8 → 14% | 942 → 939 |
| 2026-11-23 d22-3 | 12 D22 run 1-2 near misses (tucmp 6-31) | 4 × swarm-matcher | 12 | ≈35 | 2 integrated | 1.18M / 0.11M, 0.03M | 14 → 16% | 939 → 937 |
| 2026-11-23 d25-1 | D25 boot path: 24 nearest (diff 4-74, TU-grouped) | 6 × swarm-matcher | 24 | ≈120 | 3 integrated | 6.69M / 0.38M, 0.13M | 17 → 22% | 937 → 934 |
| 2026-11-23 d25-2 | D25 run 1 near misses (2-30) + 8 unsent (56-116) | 6 × swarm-matcher | 24 | ≈30 | 0 integrated | 1.36M / 0.19M, 0.04M | 24 → 25% | 934 → 934 |
| 2026-11-23 d25-2b | D25 run 2 restart (same 24) | 6 × swarm-matcher | 24 | ≈75 | 2 integrated (+1 TU prep commit) | 4.06M / 0.30M, 0.09M | 25 → 29% | 934 → 932 |
| 2026-11-23 d25-3 | D25 near misses (2–14) + 21 unsent large boot-path targets | 6 × swarm-matcher | 32 | ≈110 | 3 integrated (+3 TU prep commits) | 12.27M / 0.57M, 0.19M | 41 → 50% | 932 → 929 |
| 2026-11-23 d25-4 | Opus closer on 4 near misses (2–5) + 23 D25 targets (13–459) | 1 × Opus closer + 5 × swarm-matcher | 27 | ≈120 | 9 integrated (1 by hand) | 6.76M / 0.37M, 0.12M | 52 → 57% | 929 → 920 |
| 2026-11-23 d25-5 | 2 Opus closers on diff 6–20 + 21 D25 targets (21–468) | 2 × Opus closer + 4 × swarm-matcher | 31 | ≈130 | 6 integrated | 10.30M / 0.44M, 0.16M | 57 → 64% | 920 → 914 |
| 2026-11-23 d25-6 | 3 Opus closers (TU groups, diff 4–30) + 2 workers on 10 large (122–438) | 3 × Opus closer + 2 × swarm-matcher | 25 | ≈120 | 4 integrated (2 by hand, +3 TU prep commits) | 10.36M / 0.40M, 0.15M | 64 → 73% | 914 → 910 |
| 2026-11-23 d25-7 | 3 Opus closers on the 12 D25 targets at diff 4–30 | 3 × Opus closer | 12 | ≈40 | 4 integrated (+1 TU prep commit) | 7.55M / 0.27M, 0.13M | 73 → 82% | 910 → 906 |
| 2026-11-23 d25-8 | 5 Opus closers on all 17 D25 targets left (8–438), attempt limit 12 | 5 × Opus closer | 17 | ≈110 | 3 integrated (+1 TU prep commit; 1 tucmp MATCH rejected) | 18.02M / 0.62M, 0.26M | 82 → 95% | 906 → 903 |
| 2026-11-24 d25-9 | 5 Opus closers on all 14 D25 targets left (2–142), attempt limit 12 | 5 × Opus closer | 14 | ≈70 | 1 integrated | 11.78M / 0.44M, 0.18M | 3 → 11% | 903 → 902 |
| 2026-11-24 d26-1 | D26 hidden near misses diff 1–5 (parked by R182 visits or left submitted), TU-grouped | 6 × Opus closer | 33 | ≈130 | 11 integrated | 13.96M / 0.51M, 0.19M | 14 → 26% | 902 → 891 |
| 2026-11-24 d26-2 | D26 hidden near misses diff 6–9, TU-grouped | 6 × Opus closer | 32 | ≈140 | 8 integrated (1 by hand: c_data anon) | 14.00M / 0.49M, 0.18M | 26 → 35% | 891 → 883 |
| 2026-11-24 d26-3 | D26 hidden near misses diff 10–13, TU-grouped | 6 × Opus closer | 27 | ≈120 | 14 integrated (+2 TU prep commits) | 14.17M / 0.51M, 0.20M | 36 → 46% | 883 → 869 |
| 2026-11-24 d26-4 | D26 hidden near misses diff 14–20 (36 nearest), TU-grouped | 6 × Opus closer | 36 | ≈170 | 17 integrated (+1 TU prep commit; 1 by hand) | 17.03M / 0.53M, 0.20M | 47 → 56% | 869 → 852 |
| 2026-11-24 d26-5 | 36 untried at diff 14–24 just above the pool, TU-grouped | 6 × Opus closer | 36 | ≈180 | 20 integrated (+2 TU prep commits) | 21.72M / 0.59M, 0.24M | 56 → 67% | 852 → 832 |

R216 notes: a second pass on the near misses the first run left at a0-vs-a2/a3 register choices moved none of them
(pshl2d ×2, pls26 type04/type07, skb_on_ck, esel_work_mov13_01). The band worker that matched nothing still cut
pet1e/mv05_01 24 → 4, sp_gauge_up 21 → 6 and block_nage_ck 24 → 6. Follow-up work is in the research backlog, not
here. Patterns that closed diffs: case-label order (`tk_eff_mv7`), an
early-exit `if (a || b || c) return 0;` for branch layout (`auto_atck_set`), u8 temp masking (`pl1d_sp85`), comparison
direction for c.le/c.lt and operand order.

R217 notes: switching workers to direct `tucmp.py` + `draft_gate.py` in TU context with an `xhigh` closer (`7/10`
diff 1–2 matches) and dedicated `integrator` yielded 65 integrated matches across 8 integrate gates (`2d239c1d`..`8e17fa8a`,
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

R218 notes: the first run with the tucmp profile. All three matches came from one worker on effect shells (typed
`PLW *` locals, V3f/V4f copies, plain `s16 [][2]` tables, no s16 temps where the target has no dsll32/dsra32). None of
the 15 R217 near misses closed, including the four diff 1–2 targets given to the Opus closer (2.67M cache reads, a third
of the run): 13 targets end on the same register choice (the target puts a temp in a2 where MWCC gives us a0/a1) and the
rest on delay-slot or branch-likely choices; source rewrites did not move either. Worker behaviour fixed in the
profile during the run: `run` compiles without the TU, so its compile failures are ignored when tucmp compiles, and a
worker finishes every target before reporting (three workers stopped early before this). Per-target results:
`try/scratch/swarm_r218/results.txt`.


R221 notes: 11 of 36 matched, about 1.3M cache reads per match (R218: 2.9M), with no closer. Whole-TU wins again (`ce` 3/3), and two no-draft targets from R204/R210 matched (`ef_pguard_sp_set` with its s16 parameters reused as results; `draw_work_model_sub` after a TU prep commit moving the `M16` typedef above it). The orchestrator closed one diff 2 itself (`arg0[2] += 1;` gives `lbu` where `arg0[2] = arg0[2] + 1;` gives `lb`), but `nwSetMenu_LobbyTop` then failed ninja: making it C changes the float-constant order in the next function, `tk_dcon_junle_sel` (R225). Three workers stopped early on a `STOP` that ends only one target (a `run` compile result marks it blocked; the per-claim attempt limit); the profile now says so. Patterns: a sized extern (`u8 x[4]`, `[1]`) keeps gp-relative addressing; `u8 *base = (u8 *)wk + off` because `wk + off` scales by sizeof(PLW); drafts cannot use `#define` helpers (tucmp splices only the function). The no-draft worker left three large functions unattempted (entry_move_00340410, oder_sel_sub, Set_rank_name). Per-target results: `try/scratch/swarm_r221/results.txt`.

R226 notes (10 runs, 2026-11-22/23): 171 integrated (1,203 → 1,032 game INCLUDE_ASM) from 369 claimed targets, 16 byte-identical TU prep commits, 148.2M cache reads / 5.26M writes / 1.91M output over 60 worker launches (0.87M reads per match; R221 1.3M). 5-hour window 2 → 70% (stop mark). Yield by run: 9, 22, 30, 12, 19, 9, 19, 23, 18, 10. Whole sibling families matched once one recipe was found: `*_jatck_set` 9/10 (`pl_atck_nml(wk, N)` per case), `em*_special_ck` 8/8 (s32 `(u16)` switch from the .rodata jump table, `goto ret0`), `tk_eff_*_mv` 6/6, `load_tex_dmNN` 5/6, `dcon`/`net_*` 6/6. Orchestrator lessons: claim sibling families for the worker that found the recipe (resume it with a second brief); defer TU prep commits until every worker of the run has finished (an uncommitted `src/` edit makes `run` refuse with "matching inputs have uncommitted changes"); check `len(staged)` and `gate_rejected` in the stage JSON, not the key; workers stopped after their first target nine times and were resumed. Integration failures: tk_32FD80 cursor drafts change float-immediate load order in tk_string_mv_01 (R225 effect); tk_eff_mv5 read `ffcursor_pos` where the target reads `ffcursor_pos__173` (tucmp normalizes relocation symbols, so it scored MATCH); duplicate draft typedefs (V3, V3x) after a sibling landed (fixed by moving the TU typedef above both). Unsolved clusters, tracked as backlog tickets: target temps one or two registers higher (a2/a3/t0 vs a0/a1/a2) across pls*, bat_*_init, pshl*_int, pet1e and move_* (about 25 targets); `c.eq.s` operand order (exbs `ending_set_sub*`); `return -1` in a branch delay slot (vms). Per-run results: `try/scratch/swarm_r226_N/results.txt`.

R230 notes (5 runs, 2026-11-23): 54 integrated (1,032 → 978 game INCLUDE_ASM) from 173 claims, 8 byte-identical TU prep commits, 67.6M cache reads / 2.50M writes / 0.89M output over 30 worker launches plus 5 resumes (1.25M reads per match; R226 0.87M). 5-hour window 3 → 45%; stopped because the 21–150 band is used up (only `dm/jd_ok_ck`, too large for the bundle cap, and the skip-listed clusters remain), not on usage. Yield by run: 7 (31 R226 near misses, 6 of 37), 12, 11, 16, 8. A second pass on near misses pays off mainly when the hint names the best TU-context draft and its prep: run 1 matched 6 of 31 R226 leftovers, run 5 matched 8 of 27. Recipes: pass the caller's arg to an unprototyped callee whose delay slot holds `move sN,a0` (pgcancel, training_check); `> 1` for `slti at`; `switch (t) { case 0: ...; break; }` for beqz+b; `&Tbl[idx << 5]` for addu operand order (sort ×3); a typed `PLW *` param or array element instead of raw offsets; forward statics or typed prototypes as TU prep when a callee follows its INCLUDE_ASM caller. Orchestrator lessons: SendMessage to a finished worker resumes it, so relay lessons only to running workers; writing lessons at the top of each brief replaced most relays; four workers stopped after their first target and were resumed once each; a staged sibling can land a typedef first (sort `E32`), so drop it from the other drafts and rerun the gate. One tucmp MATCH was rejected: `pl_266FC0/pl_type_set` needed a `volatile` self-assignment (no fake matches). Per-run results: `try/scratch/swarm_r230_N/results.txt`; run 5 is also recorded as matching.db run `swarm-r230-5` (R231). Worker tokens: `python3 tools/match_swarm.py tokens --session ORCHESTRATOR_SESSION_ID` (unique message ids).

D22 notes (3 runs, 2026-11-23): 12 integrated (949 → 937 game INCLUDE_ASM) from 60 claims, 1 TU prep commit (tk_306FE0 `tk_kettei_sub` returns s32), 22.9M cache reads over 16 worker launches (1.9M reads per match), 5-hour window 0 → 16%. Yield by run: 7 (diff 66–178), 3 (156–186), 2 (12 near misses from runs 1–2, 1.2M reads). Bundle cap raised to 20,000 chars in the brief for these large functions. Recipes: call return values instead of m2c `uninit_*` temps (set_tournament 509 → 0 in one attempt); an `f32` local before a divide or the other float load (float register and fusion order); switch source order is the reverse of the emitted compare chain; a hidden last jump-table case (`case 5: return 0`, u32 selector); a constant stored in each branch for tail duplication; a named 3-f32 struct copy instead of m2c's s64 copy; `(v < 100) ? 3 : 0` instead of `(v >= 100) ? 0 : 3` for `slti $at`; `if (x != 0) {...} else { return 0; }` for return-0 layout. Integration: stage's isolated compile rejects drafts that compile only in the TU (exbs_set_move01, ef_gr_hit_public), but the integrate gate scores in the TU and took them. One tucmp MATCH was rejected: `pl_1B4C80/pl_sel_sub_end_ck` matched only by passing `Sys` as an invented 4th argument to `sel_color_set` (the callee never reads a3; its 13 other calls set none), parked. Per-run results: `try/scratch/swarm_d22_N/results.txt`; run records `swarm-d22-1..3`.

D25 run 1 notes (2026-11-23): the cold-boot path targets (D25), 24 nearest of 48 (diff 4–74): 3 integrated (937 → 934, 9e38f3e2), 6.69M cache reads (2.2M per match). Recipes: exact float constants from the target's lui/ori (1.2870018f for 0x3FA4BC7A; an approximation gives a LUI MISMATCH); a named 32-byte struct copy or `typedef unsigned __int128` for lq/sq copies (a struct of 4 s32 copies as lwc1/swc1); a union of `f32 f[12]; s32 i[12]` for a mixed float/int parameter block; `__builtin_next_arg(fmt)` compiles and returns the va_start base. Open shapes: bottom-tested loops entered by `b` (check_19A440 nfCheck/nfSearch), a viewport struct whose address MWCC hoists into s0 (camera cockpit grid pair). Results: `try/scratch/swarm_d25_1/results.txt`.

D25 run 2 notes (2026-11-23): stopped about a minute in when a wibo process (mwccps2 under mwccgap) entered state U and could not be killed; `tools/mwcc_guard.py` then refuses every MWCC start (run and tucmp) until it is gone, which needs a machine restart. 0 integrated; draw_work_model 12 → 2, dm08_id03_move 8 → 4, Sjis2Jis 9 → 5 before the stop. Results: `try/scratch/swarm_d25_2/results.txt`.

D25 run 2b notes (2026-11-23): the restart of run 2 after the stuck wibo cleared. 2 integrated (934 → 932, b77474ef) plus TU prep e02489c0: `AR_light_init` with a typed struct extern for `acr_light` (float-struct members, struct assignment restores per-field lui/addiu), and `sel_item00` (typed `PLW *wk` fields; `u8 n = ((u8 *)wk)[0x8F]` for an lbu counter) once its TU declares it as a function. `match_prep.py` needs each OLD to occur once, so a declaration repeated in the TU takes `\n` context. Results: `try/scratch/swarm_d25_2b/results.txt`.

D25 run 3 notes (2026-11-23): 11 near misses plus the 21 large boot-path targets no run had sent. 3 integrated (932 → 929, f202b5de) with three TU prep commits (c25574b1 `void dm08_id03_move();`, 5b5dd9c9 the `Sjis2Jis((s32)arg0)` caller cast, a0ddcf70 the `plmemRegisterAlign` caller casts); 12.27M cache reads (4.1M per match). Recipes: `((u32)(-1) + (h & 0xFFFF)) << 6` for `li -1; addu` (flCreateTextureFromTIM2_2); an s16 Sys field loaded into a local before the `(r/5)*5` compare (rank_demo01); a typed pool/entry struct with `for` loops in place of m2c gotos, and a `t = x + y;` temp for addu operand order (plmemRegisterAlign 126 → MATCH, plmemCompact 492 → 182). Gains without a match: an `s32` temp stored through `*(s32 *)((u8 *)&vp + 4)` removes the s0 hoist of a stack struct's address (cockpit grid pair 69 → 23, 61 → 33); a typed local base `u8 *b = (u8 *)np` stops repeated field-load hoists (nfSearch 79 → 33); index typed externs through members (`(&sym.y)[i]`) when the target rebuilds `sym+4` (light_set 28). None of the nine near misses moved; their remaining diffs are register choice and delay-slot order. Large targets left far: FontPut, nfDisp_Sprite and AR_set_model save one or two callee-saved registers more than the target; draw_work_sprite_sub needs u16→f32 conversions with `lhu`+`bltz` unsigned fixups no source form produced. Tool bug: `match_swarm.py prior` defaulted its tucmp scratch to `RUN/tmp` without creating it, so every score was None (fixed in 67381593). Results: `try/scratch/swarm_d25_3/results.txt`.

D25 run 4 notes (2026-11-23): 9 integrated (929 → 920; d2efdfa9 for eight, 301e9bd7 by hand), 6.76M cache reads (0.75M per match). The Opus closer matched all four near misses that three Sonnet runs had left at diff 2–5, each by changing one expression's type or index form: `*(u32 *)(src + 4)` passed to an s32 parameter makes MWCC load that argument first (cpsprsyc); `list[i - 1]` / `list[i]` indexing instead of a pointer lets strength reduction build `t1 = sp+84` (draw_work_model); a `(base + (n - 1) * 32)[idx]` row form (dm08_id03_move); `(u16)` casts instead of `& 0xFFFF`, which loads 0xFFFF with ori and uses `and` (Sjis2Jis). The Sonnet workers matched five: `break;` instead of `return;` in the switch cases removes the delay-slot nops of the compare chain (dm08_id04); `switch (call()) { case 0: ... case 1: ... default: goto end; }` with case 0 first gives `beq r,1; beqz r; b end`, and a `tail:` label the default jumps into gives the shared fail tail (Vms_check_unit, vms_file_exist_ck, whose `ps2McGetDir` really takes 5 arguments); `__builtin_args_info(2)` inline keeps the unfolded varargs skip (GTrPrint); declaring loop temps in reverse of the wanted register order (CS_ConfDefault). dm08_id03_move is a K&R definition because its caller passes no arguments after `pl_face_uv` clobbers a0; draft_gate cannot parse K&R, so it was spliced by hand and marked integrated in the queue. Tool fix during the run (b97811de): stage stripped a draft's extern that the TU declares identically only after FN's INCLUDE_ASM, so the staged draft no longer compiled; it now strips only declarations made before FN. Results: `try/scratch/swarm_d25_4/raw_results.txt`.

D25 run 5 notes (2026-11-23): 6 integrated (920 → 914, 98928221). The two Opus closers matched four of ten (mlPADConfigSet, mlPADGetALL, flpad_ram_clear, nfCheck) and took nfSearch 20 → 4; the Sonnet workers matched auto_load_disp and Vms_check_block. Recipes: unrolled or byte-pair copy loops come from simple source (a `struct { s16 a; s16 b; }` copy for lh/sh pairs, a `struct { s8 b[16]; }` copy for an 8×2 lb/sb count-down loop, `for (i = 0; i < n / 4; i++)` with the bound inline for the b-entry remainder loop); a loop bound read from the global field rather than a cached base pointer (nfCheck 14 → 2); a compare chain that tests two values and then falls into the first block is `default:` placed first (Vms_check_block, following its matched siblings); the callee's real prototype stops argument sign-extension CSE (auto_load_disp with GTrPrint's s16 parameter); a pointer local declared in an inner block just before its only loop stops a function-wide hoist (rank_set_sub 51 → 7). Left at register colouring or alignment: nfInit 6 (constant/base in v1/v0 swapped), LoadBin 8 (one alignment nop), AR_texture_work_start 12, draw_work_model_exec 14 (6 of its lines are fp/s8 naming). Results: `try/scratch/swarm_d25_5/raw_results.txt`.

D25 run 6 notes (2026-11-23): 4 integrated (914 → 910): LoadTask and rank_set_sub through the integrate gate (06078e7f) after TU prep a7bb8af4 (an `s16 f0_s16` member in the `load_w` union, from the `lh %lo(load_w)` at offset 0) and 619dd707 (`gp_buff` extern typed s8); draw_work_model_exec (0eb5ad07) and AR_set_model (14381e02, after the `set_shader_status` forward declaration 2014959f) by hand. Those two scored 8 and 24 in tucmp, but every differing line was `fp` in the target against `s8` in the build, the same register $30; ninja showed both byte-identical. Fix 487a11de normalizes fp to s8 in the shared scorer; a rescore of every earlier draft for the 21 targets left found no other hidden match. All four came from the Opus closers; the two Sonnet workers on the large targets matched nothing. Recipes: read an s16 at offset 0 of a union global as a direct member for `lui at; lh %lo(sym)(at)`; if/else instead of early returns removes a trailing nop; a struct sized to the work entry stops field-address hoists out of loops (AR_set_model 249 → match); a struct-member address for a call argument fixes a0/a1 delay-slot order (`&((struct { u8 pad[0x60]; M16 mtx; } *)node)->mtx`); `int_field -= 16.0f` lets MWCC call fptosi itself with a direct sp-relative store (cockpit grid pair 23 → 14, 19 → 16); when m2c drops a call's parameters as dead locals, rebuild them as the struct the callee reads (draw_work_sprite_sub 383 → 26). A switch join gets MWCC's alignment nop where an if/else join does not (LoadBin, still 8). Results: `try/scratch/swarm_d25_6/raw_results.txt`.

D25 run 7 notes (2026-11-23): only Opus closers, on the 12 targets at diff 4–30; 4 integrated (910 → 906, 879b07b9) plus TU prep f688718d (`RAM_NEC_FONT_START` declared s32, with a `(PLW *)` cast at its nfLoad call). Recipes: an s32 temp holding the scaled index (`t = sel * 4; *(s32 *)(t + np + off) += 1`) puts the index first in the address adds, which source operand order does not (nfSearch); a global's type (s32 vs pointer) decides whether a large constant add gets its own register or $at (nfInit); a pointer local shared by two switch cases is declared in an inner block per case so each gets its own live range (light_set 28 → MATCH); a constant default assigned after a table-address lookup puts the lui/addiu first in the prologue (draw_work_sprite_sub). Left near: LoadBin 8 (a switch join gives the alignment nop but the dispatch becomes beqz+nop+b), yes_no_check 11 (a switch on the init flag fixed the duplicated andi; a constant 1 is reused where the target loads it again), AR_texture_work_start 12 and AR_load_texture_once_memory 23 (register colouring; every declaration order tried), the cockpit grid pair 14/16 (copy registers), fog_enable_set 10 with an f32 field prep. Results: `try/scratch/swarm_d25_7/raw_results.txt`.

D25 run 8 notes (2026-11-23): Opus closers on all 17 left, attempt limit 12. 3 integrated (906 → 903, 2c724a2f): AR_load_texture_once_memory (no index local; re-reading `TexWorkPtr` at each use lets MWCC CSE and colour it as the target), load_req (the jump table has entries pointing at the epilogue, so m2c had dropped `case 0x7: case 0x9: case 0x15: return;`; `(s32)((u8 *)RAM_FREE_WORK_START + K)` for the lui-at constant add), Set_rank_name (0x20-byte records in 0x160-byte groups, `&first->unk_0BC[4]` to stop a hoist, declaration order for s0–s4, and TU prep 953113e0 making `rank_pull_sub` return its `Pull_work` result, which stays in v0, with an explicit `return temp_v0;`). Rejected: a fog_enable_set tucmp MATCH that wrote `sp1C` through `(&sp18)[1]`, an out-of-bounds pointer relying on stack layout; honest struct and array forms score 53–82. The large targets moved a long way with rewrites: load_sub 180 → 6 (same empty cases), ExpandFont 110 → 8 (declaration order in the target's register order, a post-decrement `if (v-- == 0)` chain), nfDisp_Sprite 338 → 86, FontPut 438 → 142, flPADACRConf 262 → 80 (`x %= 360` instead of `x = x % 360`), plmemCompact 182 → 112, net_rule_set 122 → 2 (left: one `or` operand order that no source operand order, temp or cast moved). Results: `try/scratch/swarm_d25_8/raw_results.txt`.

D25 run 9 notes (2026-11-24): Opus closers on all 14 left, attempt limit 12. 1 integrated (903 → 902, 76fa6125): load_sub, whose run 8 draft (diff 6) no longer compiled once load_req landed; rewritten to load_req's TU declarations (the `load_adrs_tbl` union `.w`, `s16 load_file_eng[]` with `[i * 2]`, an s32 arg0) it matched at once. Moved: ExpandFont 8 → 6 (a block-local `u8 *q = (u8 *)i4 + np` and `stride * arg0` fixed the mult order; left the np load before the arg0 sign-extension), nfDisp_Sprite 86 → 64 (a chained `v.z0 = v.z1 = rt[2];` changes float colouring), FontPut 142 → 90 (f32 declaration order and expression grouping). No change: net_rule_set 2 (MWCC canonicalises `or`/`and` operand order; a named accumulator gets the right order on swapped registers), LoadBin 8, fog_enable_set 10 (honest struct/array/pointer forms 10–61), yes_no_check 11, AR_texture_work_start 12 (one loop compiled alone gets the target registers; with both loops the allocator swaps them), cockpit grids 14/16 (all four grid functions copy through a3/a2/t0), camera_init 30, flPADACRConf 80, plmemCompact 112. Results: `try/scratch/swarm_d25_9/raw_results.txt`.

D26 runs 1–2 notes (2026-11-24): `matching.py bands` hides 150 game targets at stored diff 1–20 (parked after R182 supervisor visits, or left submitted by Sonnet swarms); Opus closers on the 65 at diff 1–9 integrated 19 (902 → 883; 42a23bd4, e300468f, df28b18e). What closed them: the callee's real prototype (nfDisp `(char *, f32, f32, f32)`, motion_float_liner `(s32, s32, s32)`, `void BossBattleCheck(void)`, varargs GTrPrint with COM_RET as the real `%d` argument); a matched sibling's shape, often an explicit `return;` at the end of an inner block or else arm (pshl05 type03/type04, pl2c_nml_p05, shl_slow_ck); rewriting stored drafts that were permuter fakes (self-assignments, empty ifs, `1 ^ 0`, volatile reads) or wrong (int bit patterns stored into f32 fields, inverted tests, invented call arguments); a chained assignment's inner target is stored first (ef_work_comn); per-statement float add forms (dm08_id0b); a local `s8 col[2] = {6, 8}` initializer (dm_mes_name_set, by hand: the anon goes to config/c_data.txt so strip_c_data cuts it from asm/data, then configure.py and ninja). About half the remainder is the D19 shift (a value loaded after a call in a2 where ours is a0), unmoved. Results: `try/scratch/swarm_d26_{1,2}/raw_results.txt`.

D26 runs 3–5 notes (2026-11-24): 51 more integrated (883 → 832) from 99 claims, 5 TU prep commits (net_vs_room_obj04_mv static prototype, staff_model_sub u8 parameter, tk_disp_dialog2 declaration move, ef_2C5250 type00/type01 `(void *arg0)` callers, dm22_mes_move void), copy_gr_sub by hand (it uses the TU-local GrooveWork type, which the isolated stage compile cannot see). Yield rose with each run (14/27, 17/36, 20/36) as the lessons grew: most stored drafts had invented or missing call arguments, wrong prototypes, PLW-stride pointer adds on byte loops, u8 reads of s32 tables or int bit patterns stored into f32 fields, and matched once fixed plus one expression form. New patterns: `x > 5` / `<= N-1` instead of `>= N` / `< N` to put slti/sltiu in $at; `if ((wk = Pull_work(...)) == 0) return;` for the bnez v0 test with the a0 copy in the delay slot; `(struct T *)(off + (s32)row)` for addu idx,row; a switch with `default: return;` before case 0; case labels inside m2c ifs are a plain switch with fallthrough; sized gp externs from the data layout (st05_0f_num[4] up to the next symbol, not [1] indexed past its end). A caller-saved t-register kept across a jal means the callee was C earlier in the TU: Replay_play_main/pause (Replay_play_sub) and pl_1B4C80/cursor_sub (point_lever_ck, point_hosei, point2id) wait for those callees. Rejected: ex/ex_model_001 (MATCH only with Push_work(arg0, arg1); Push_work never reads a1, so the argument is invented, though op_model_002 in src uses the same form) and auto/auto_load0a (MATCH only with a dead `case -1: if (r) break; break;`, the idiom auto_load04/auto_load12 already carry in src). sprint/__sprint_0011C640 is GCC-compiled newlib code (sd/ld saves) and cannot be matched with MWCC. The 61 D19/D26 register-shift targets are traced to an uncleared static helper GPR mask in `mwccps2.exe` (`VA 0x5355C8`) leaked across multi-file builds and parked on `D27` (skip in isolated-TU runs). Results: `try/scratch/swarm_d26_{3,4,5}/raw_results.txt`.
