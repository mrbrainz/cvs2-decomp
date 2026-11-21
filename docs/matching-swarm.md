# Matching swarm (orchestrator + matcher subagents)

How to run a Claude orchestrator with a swarm of matcher subagents over the shared queue. It is modelled on the
2026-11-16/17 Gemini/Antigravity swarm (7 matchers + 1 integrator, game INCLUDE_ASM 1,638 → 1,320). Queue mechanics:
[parallel-matching.md](parallel-matching.md). Worker rules: [matching-worker.md](matching-worker.md). Results and
cost of each run: section **Runs** below.

## Roles

| Role | Who | Does | Never |
|---|---|---|---|
| Orchestrator | the interactive session | claims targets, writes the brief, launches/resumes workers, stages, integrates, commits, keeps the token ledger | edits a worker's draft mid-run |
| Matcher | `swarm-matcher` subagent (`.claude/agents/swarm-matcher.md`: Sonnet, Bash/Read/Write only) | `bundle` → `best-draft` → one change per `run` → `RESULT` lines | edits src/include/config/tools/docs, runs ninja, claims, integrates, commits |

## Preconditions (check before spending any tokens)

1. **The orchestrator holds the Matching / automatch row** (src/, ninja, integration; split from the Matching
   tools row on 2026-11-21). `matching.py run` refuses every scored attempt while another owner holds it
   (2026-11-21: six workers launched under an R212 claim scored nothing). Workers inherit the orchestrator's row via
   `MATCH_ROW_OWNER=<owner cell>` in each run command. Tool edits claim **Matching tools** instead and don't block.
2. **No other sweep is working the same band.** Compare the claim list with any running permuter/ladder target file;
   wait for it to finish (its improved drafts become your starting point).
3. Usage: `get_usage`. Each worker launch costs about 73k tokens before any work (system prompt + tools). Do not
   launch a wave that would take the 5-hour window past 70%.
4. The user approved the scope: band, number of workers, model and attempts per target.

## Orchestrator steps

1. Pick targets: `python3 tools/matching.py bands --max-diff N --limit K` (claim order). Skip targets already at diff 0
   (those are integration problems, not matcher work).
2. Group by TU family so each worker reuses declarations (pls26 ×3, exbs ×3, pl_266FC0 ×2, …). 5–6 targets per worker.
3. Claim each target: `matching.py claim --owner swarm-wN --target TU/FN --attempt-limit 8`; read tokens back from
   `matching.db` (`select owner,target,token,best_diff from targets where owner like 'swarm-w%'`).
4. Write one shared brief file (scratch) and give each worker only: brief path, OWNER, and its TARGET/TOKEN/SCRATCH
   lines. Launch all workers in one message, in the background.
5. When a worker reports: record its tokens and `RESULT` lines in the ledger. For later waves **resume the same
   worker** (SendMessage) with new claims instead of launching a new one: it keeps its context and skips the
   ~73k start cost.
6. Stage MATCHes: `python3 tools/match_queue_integrate.py stage TU/FN=/abs/draft.c …`; then one
   `match_queue_integrate.py integrate` gate per wave (ninja + coverage), commit with before → after game INCLUDE_ASM.
7. Retry policy: targets that ended at the 3-without-improvement stop go back to available with their hypotheses
   recorded (the runner keeps them); don't re-send the same worker the same target without a new hypothesis.

## Worker brief (essentials)

- Read only docs/matching-worker.md; not CONTEXT/HISTORY/NOTES.
- `bundle` first (`--max-chars 12000` when it refuses at 8000), `best-draft --out`, no baseline run when a score exists.
- One evidence-based change per scored attempt; read only short diff excerpts.
- Stop at MATCH, at the limit, or after 3 attempts without improvement.
- An infrastructure refusal ends the batch (don't retry).
- Final output is only `RESULT …` lines + one `LESSON` line (keeps hand-back tokens small).

## Token-efficiency rules

- Use the `swarm-matcher` agent, never general-purpose. Measured first-turn context 2026-11-21: general-purpose
  58.6k (inherits every MCP server, all system tools, skills, memory); `swarm-matcher` 12.9k
  (`claude -p --agent swarm-matcher --strict-mcp-config --disable-slash-commands`). Every turn re-sends that context:
  the blocked general-purpose workers read 0.6–1.2M cached input tokens each for 3–5k output.
- The profile embeds the worker rules, so no turn is spent reading matching-worker.md. Each Bash call combines
  steps (bundle + best-draft; run + heartbeat, output `| tail -40`).
- Prefer fewer, longer-lived workers (resume them via SendMessage) over many short ones.
- A new agent profile only appears in a session started after the file exists; headless `claude -p --agent` works at
  once and prints exact usage (`--output-format json`).
- Agentic visits are the expensive path (supervisor visits since 2026-11-18: 288 visits, 8 diff-0 results, 27.8M
  tokens ≈ 3.5M per match). Use the swarm only on targets where the cheap paths (CPU ladder t0–t3, permuter, one-shot
  t4 call) have already run.
- Keep the orchestrator's own context small: never read worker transcripts, only their final lines.

## Runs

(filled in per run: date, band, workers × model, attempts, tokens / plan %, MATCHes integrated, tokens per MATCH)
