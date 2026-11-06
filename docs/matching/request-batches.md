# Related-target request batching (R59)

`tools/match_request_batch.py` is an opt-in C-only prototype: several related
functions share a model request, while each keeps its own draft, feedback, attempt
budget, owner/token and scoring directory. There is no production rollout or new
integration implementation. `tools/match_request_bench.py` prepares and evaluates
this layer against separate single-target requests.

## Reused paths and boundaries

- R20 (`matching.py integrate-batch`, daemon `flush_batch`) batches build gates,
  not inference requests. It remains the only integration route. Submission,
  current-TU rescore, cumulative same-TU apply, full byte-identical build, coverage,
  commit and finish checks are unchanged. The prototype never calls them itself.
- R21 (`match_family.context`) already factors an exactly identical C prefix
  within one TU. Both single and batch requests reuse it. An optional frozen
  assembly map enables repeatable comparisons without rereading mutable evidence.
  Declarations are never merged or reconciled; bodies remain independent files.
- R57 accounting applies at request level. One batch's input/cache/output usage is
  never copied to each function. Candidate-match and integrated-match denominators
  stay distinct; missing usage and unmeasured integration remain null.
- The existing `codex_backend` supplies transport. Optional capture/timeout
  parameters preserve raw evidence and enforce a 180-second pilot timeout;
  its default configuration, sandbox and production 600-second timeout are unchanged.

R56 remains open: s94's cmd_sippu_ck function MATCH failed the TU gate. The claimed
same-TU cause is UNVERIFIED. Current `integrate_batch` rescoring uses the current
revision, then applies sibling candidates cumulatively; this code inspection does
not establish why the historical gate failed. The request-batching prototype
cannot turn a function MATCH into integration success or skip that gate.

## Reply protocol and per-target limits

A request contains complete prepared asm and C, initial compiler diff feedback,
and on retries the retained best C plus the last candidate's bounded compiler
feedback. Return a JSON object mapping supplied `tu/function` names to complete C
strings. A single outer JSON fence is accepted. Duplicate/unrequested keys or
malformed JSON reject the whole reply. A missing or invalid member rejects only
that target; valid siblings can still be scored. Inline asm, nested fences,
missing/ambiguous target definitions and combined assigned definitions are rejected.

Each included target consumes one attempt before dispatch, including omitted,
malformed or invalid replies. Successful targets stop immediately; exhausted
ones leave the active set. A worse reply never replaces the retained best draft.
Infrastructure exceptions stop the entire batch without automatic retry. Scratch
roots must be separate, the best draft must be inside its assigned root, and each
assignment requires the coordinator's owner and a distinct nonempty token. The
benchmark's scorer additionally checks the target's exact authority and path.
These are local scratch assignments, not synthetic claims in the production queue.

Every candidate has its own directory and original function filename for cmpfn.
Same-TU siblings are never compiled together for individual scoring. Oversized
family evidence is rejected before dispatch; it is never silently truncated.
Any later production integration would first require real queue claims/submission
and the existing R20 gates. This pilot provides no integration authorization.

## Frozen comparison prepared 2026-10-29

Preparation runs local seed scoring, no inference. It freezes model instructions,
seed C, assembly, initial diff feedback, profile/config fingerprints and scoring
input hashes, and previews both initial single prompts and the batch prompt.
Targets are restricted to two through four distinct functions in one TU.

```sh
python3 tools/match_request_bench.py prepare try/r59_related_benchmark_new \
  --model gpt-6.1-sol --attempts 2 \
  --target pl01/cmd_abise_ck --target pl01/cmd_sippu_ck
```

The actual prepared experiment is `try/r59_related_benchmark_v2` (ignored):

| Target | Seed diff lines | Maximum attempts per arm |
|---|---:|---:|
| pl01/cmd_abise_ck | 19 | 2 |
| pl01/cmd_sippu_ck | 21 | 2 |

Both arms use the same original seeds, asm, initial diff feedback, requested
`gpt-6.1-sol`, low effort, normal baseline CLI config and read-only sandbox. R58's
experimental minimal profile is not used: this isolates request grouping. Both
arms use the same JSON response contract and R21 evidence formatter. Subsequent
feedback follows each arm's own independent candidates; success ends that target.
cmd_abise_ck is already integrated in game source; this is a historical scratch
benchmark, not a repeat integration. cmd_sippu_ck's existing queue state is untouched.

Initial context excluding the common model-instruction prefix:

| Prompt | Characters |
|---|---:|
| cmd_abise_ck alone | 2,193 |
| cmd_sippu_ck alone | 2,383 |
| Both in one request | 4,229 |

Exact C-prefix factoring saves 54 characters; the remaining size difference also
includes repeated framing. Character counts are not measured tokens. The main
hypothesis is amortizing the CLI's fixed model context over multiple functions.
The initial scratch preparation before previews were added is retained under
`try/r59_related_benchmark`; neither preparation made inference calls.

## Live allowance: approved and consumed

At most **six CLI launches**: four single-target requests (two targets × up to two
attempts), then up to two batched requests. The global bound is `(targets + 1) ×
attempts`. A target participates in at most two requests per arm, so up to eight
per-target candidate attempts can share those six launches. Successful targets
reduce actual calls; no budget is transferred from one target to another.
Each launch has a 180-second timeout, with existing standalone compiler timeouts
for scoring. The CLI uses ChatGPT-plan auth; dollar cost is unknown, not capped.
Unexpected tool use, failed CLI turns or transport errors stop the comparison.
A CLI launch is not a guaranteed single inference request; internal tools are
observed from its event output and stop later launches. No tool use is requested.

The user approved this scope on 2026-10-29. The command executed was:

```sh
python3 tools/match_request_bench.py run try/r59_related_benchmark_v2 --allow-calls 6
```

The allowance flag does not itself grant human authorization. Run refuses an
existing live output directory; there is no automatic restart or duplicate spend.
Raw prompts, CLI JSONL/stderr/commands, dispatch ledger, independent candidate C,
compiler feedback and per-request usage remain in ignored scratch. Requested
model is pinned; effective model is recorded only if CLI events supply it.

The report separates process-level token usage from per-target outcomes and gives
candidate match rates, tokens per candidate match and CLI/transport wall time
(excluding compilation). Tokens per integrated match remain unmeasured because
integration is excluded. Zero candidate matches yield null ratios. Cache-excluded
input is not dollar cost or a ChatGPT plan-allowance estimate. The fixed single-arm
then batch-arm order can influence cache/timing; a tiny pilot cannot establish
statistical quality equivalence or cold-cache savings.

R59's approved pilot is complete; the results and adoption decision follow.
No production request batching or source integration is enabled.


## Live comparison results, 2026-10-29

Exactly six distinct CLI launches completed, with no tool use, infrastructure
retry, source edits, queue mutation or integration. Requested model was pinned
to `gpt-6.1-sol` at low effort in both arms; effective model identity was absent
from all six CLI event streams and remains unknown. Raw evidence, independent
candidates, score excerpts and dispatch ledger are retained under
`try/r59_related_benchmark_v2/live/`. `calls.jsonl`, `single.json`, `batch.json`
and `report.json` are the canonical accounting artifacts.

| Observed metric | Separate requests | Batched requests |
|---|---:|---:|
| CLI launches | 4 | 2 |
| Per-target attempts | 4 | 4 |
| Total input tokens | 70,900 | 37,039 |
| Cache reads | 52,736 | 26,368 |
| Input excluding cache reads | 18,164 | 10,671 |
| Output tokens | 2,182 | 1,849 |
| Function candidates matched | 1/2 | 0/2 |
| CLI/transport wall time, seconds | 57.300 | 42.972 |
| Total input per candidate match | 70,900 | undefined (zero matches) |
| Input excluding cache reads per candidate match | 18,164 | undefined (zero matches) |
| Tokens per integrated match | unmeasured | unmeasured |

Batching reduced total input **47.76%**, input excluding cache reads **41.25%**,
and CLI/transport wall time **25.01%** in this small fixed-order run. Timing excludes
compiler scoring. Cache conditions/order were not randomized, so these are pilot
observations rather than general throughput or dollar-cost claims.

Per-target candidate scores (compile means the generated C did not compile):

| Target | Seed | Single attempt 1 → 2 | Batch attempt 1 → 2 | Retained single / batch |
|---|---:|---|---|---|
| pl01/cmd_abise_ck | 19 | 5 → MATCH | compile → compile | MATCH / 19 |
| pl01/cmd_sippu_ck | 21 | compile → 4 | compile → 4 | 4 / 4 |

Both arms occasionally cast function names without adding declarations required
by those expression uses. The compiler reported undefined `cmd_421k_check` or
`cmd_214214k_check`; the second batch abise attempt instead reported undefined
`pl_sp_ok_ck`. These were model-generated candidate failures, not malformed JSON,
reply-target isolation failures or infrastructure errors. The original seed and
best scores remained intact. No extra attempt or automatic declaration repair was
performed after the per-target budgets were consumed.

**Decision:** retain separate requests as the production default. Batching reduced
request overhead but produced zero matches versus one with separate requests under
the same per-target allowance. This pilot does not demonstrate improved tokens per
match, and cannot establish general match-yield equivalence. The opt-in prototype
and reproducer remain available; no rollout is enabled. The successful single-arm
abise candidate is a historical repeat of an already integrated function and was
not integrated again. R56's existing sippu gate investigation is untouched.
The six-launch allowance is consumed; no further inference or integration is
approved by this experiment.
