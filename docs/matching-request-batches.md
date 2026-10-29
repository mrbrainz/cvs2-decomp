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

## Proposed live allowance: not yet approved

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

After explicit approval of that scope, the prepared command is:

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

R59 remains In progress pending the approved live comparison and an explicit
adoption decision. No production request batching or source integration is enabled.
