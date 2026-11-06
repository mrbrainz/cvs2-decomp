# Codex CLI configuration benchmark (R58)

`tools/match_codex_bench.py` compares the normal headless matching configuration
with an isolated minimal configuration. It never changes user config, queue state,
tracked game sources or production backend selection. No candidate is integrated.
Model calls require a separately approved bounded allowance; preparation and local
prompt rendering do not make inference calls.

## Configuration evidence, 2026-10-29

Inspected installed `codex-cli 0.165.0` help, feature listing, user config (only
selected non-secret fields), and local `debug prompt-input` renders. The user config
selects `gpt-6.1-sol` with low effort. `node_repl` and `pcsx2` MCP servers are
configured; `computer-use` is already disabled. Apps, plugins, multi-agent and shell
features default on. No user AGENTS.md or AGENTS.override.md was present. These are
configuration observations, not evidence that every configured server injected
its full schema into the s94 inference request.

Both configurations run outside the repository in Python's temporary directory,
matching the existing daemon. The baseline inherits normal CLI configuration.
Both pin the same model, low reasoning effort and read-only sandbox. The minimal
arm applies per-invocation overrides: disable configured MCP servers, apps,
plugins, multi-agent tools, shell tools, browser/computer/image-generation tools and web
search; request local image-tool disabling (ignored by this CLI, see live results);
limit the skill catalog to one token; replace general coding instructions
with the short bounded C solver brief stored in scratch. It does not disable
sandbox enforcement or execpolicy rules, replace auth, or alter user settings.
This is an experimental instruction replacement; preserving match quality must be
measured before considering production use. Core permission and role context
still appears in the local render.

Official configuration reference (read 2026-10-29):
https://learn.chatgpt.com/docs/config-file/config-reference
(`model_instructions_file`, `features.apps`, MCP enablement, skills context budget).
Installed CLI help remains the authority for commands accepted by this binary.
CLI dotted overrides do not accept TOML-quoted server-name segments in this version;
the harness refuses ambiguous server names containing dots/spaces.

## Reproduce preparation and local rendering

Choose a new ignored scratch path; prepare refuses to overwrite existing evidence:

```sh
python3 tools/match_codex_bench.py prepare try/r58_cli_benchmark_new \
  --model gpt-6.1-sol \
  --target pl01/cmd_abise_ck --target pl04/com_screw --target efct04/efct04_mov
python3 tools/match_codex_bench.py render try/r58_cli_benchmark_new
```

Preparation freezes the system/lesson prefix, read-only bundles and original seed
C files, records hashes, CLI version and profile overrides. Both arms receive the
same payload per target. Bundles intentionally omit initial compiler diff feedback
so preparation itself never runs the compiler. This differs from s94's production
workflow: comparison to s94 match rates would not be a controlled comparison.
The two command targets already integrated in s94 are historical benchmark cases;
they are not queue work and will not be integrated again. Seed drafts are from
`try/am`, not the successful s94 candidates. Target assembly, scoring source,
headers/config and compiler inputs are checked for drift, as are user config and
frozen payloads. Future environment/CLI changes require renewed preparation.

Actual local evidence is in `try/r58_cli_benchmark_v2` (ignored). The first scratch
attempt retained a failed quoted-MCP-key render; no inference was dispatched.
The successful v2 local render with a fixed short probe produced:

| Local rendered context | Baseline | Minimal |
|---|---:|---:|
| Serialized UTF-8 JSON bytes | 78,971 | 43,016 |
| Text characters | 40,454 | 14,152 |
| Input items | 7 | 7 |

Serialized bytes fell 45.5%; text characters fell 65.0%. Neither is an actual token
count. Debug rendering may omit parts of the full inference request and does not
establish cache behavior, latency or matching quality. No production default was
changed on this evidence.

## Live comparison scope (approved and consumed)

The v2 manifest fixes three targets and two configurations: **six CLI launches**,
one candidate per target/configuration, sequentially, each with a 180-second CLI
timeout. Scoring is a standalone scratch compile through `cmpfn.py`, not a full-TU
or full-ELF gate. It has the existing compiler timeout as well. No retry or automatic
fallback is performed; an existing `live/` directory refuses reruns. Tool use or a
CLI error stops remaining launches. A CLI launch is not guaranteed to equal one
inference request: unexpected internal tool loops are only detected from CLI output.
ChatGPT-plan authentication has unknown dollar cost. This is not a dollar cap.

The user approved this scope on 2026-10-29. The command used was:

```sh
python3 tools/match_codex_bench.py run try/r58_cli_benchmark_v2 --allow-calls 6
```

The allowance flag enforces the launch count, not human authorization. The harness
alternates baseline/minimal order by target to reduce systematic order bias; it
cannot reset server caches and makes no cold-cache claim. Raw CLI JSONL, stderr,
candidate C, compiler feedback, per-call usage, wall time and aggregate report stay
in scratch. Timeouts preserve available partial CLI output and stop. Requested
model identity is pinned and recorded; effective identity is recorded only if the
CLI emits it, otherwise null. A six-launch sample is a pilot, not a statistically
strong match-quality comparison.

The report uses R57 accounting: total input, cache reads, input excluding cache
reads, output, function matches, per-profile latency and unknown integrated-match
metrics. Integration is not run, so integrated match rates and tokens per integrated
match remain unknown, not zero. The bounded pilot results and adoption decision follow. Production adoption and
a feedback-enabled quality comparison are tracked separately by R61.


## Approved live results, 2026-10-29

Exactly six CLI launches completed, with no tool use or integration. The requested
model was pinned to `gpt-6.1-sol` in both arms at low effort. Effective model identity
was not emitted in the JSONL and remains unknown; no stronger claim is made.

| Three calls per configuration | Baseline | Minimal |
|---|---:|---:|
| Total input tokens | 52,006 | 19,915 |
| Cache reads | 39,552 | 11,776 |
| Input excluding cache reads | 12,454 | 8,139 |
| Output tokens | 1,057 | 1,164 |
| Function matches | 0/3 | 0/3 |
| Recorded elapsed seconds | 45.244 | 43.349 |
| Integrated-match rate | unmeasured | unmeasured |

Total input fell **61.71%**; input excluding cache reads fell **34.65%**.
Output grew 10.12%. Neither token count is a dollar or plan-allowance estimate.
Recorded elapsed includes scoring for normal attempts; the recovered first minimal
record retained its original pre-scoring duration, so the timing totals are not
strictly comparable. There is no reliable speedup conclusion from this pilot.

| Target | Baseline diff lines | Minimal diff lines |
|---|---:|---:|
| pl01/cmd_abise_ck | 5 | 5 |
| pl04/com_screw | 5 | 5 |
| efct04/efct04_mov | 40 | 40 |

The initial process stopped after two launches: it incorrectly classified CLI
`item.completed` records of type `error` (configuration/skill-budget warnings) as
tool calls. Raw output showed no tools were used. Fixed warning classification and
added a one-time `--resume-existing` path which reparses/scores saved replies and
launches only missing pairs. No completed launch was repeated; two saved replies
plus four new launches consumed the six-launch allowance. The original
`live/calls.jsonl` retains the initial misclassification for audit. The canonical
corrected six-record ledger is `live/calls-resumed.jsonl`; `live/report.json` and
`resumed-summary.json` aggregate that ledger. Raw per-pair JSONL/stderr remain in
`try/r58_cli_benchmark_v2/live/`. Resume refuses unaccounted raw launches or another
recovery ledger, preventing accidental extra spend.

Live CLI warnings establish that `tools.view_image` was ignored; the profile cannot
claim that specific switch disabled the image tool. The one-token skill budget
intentionally excluded all skill descriptions and emitted a budget warning. The
same frozen profile was retained throughout the pilot. R61 includes cleaning up
unsupported settings before a further comparison; no additional calls are approved.

**Decision:** retain the production baseline. The minimal profile demonstrably
reduces input overhead and attained the same three diff scores, but zero matches
in each arm cannot establish equal match yield or tokens per integrated match.
R58's bounded configuration pilot is complete. A more realistic initial-diff and
retry-feedback comparison is R61; it requires its own explicit bounded allowance.

## R61: feedback-enabled CLI-only comparison (prepared 2026-10-29)

R58 measured overhead but had zero matches in either arm without initial diff
feedback. R61 reuses the R59 independent-target feedback/scoring harness instead
of introducing another runner. Both profiles receive identical original seeds,
assembly and initial compiler diff excerpts, the same JSON reply contract and up
to two per-target attempts with compiler feedback. Each arm retains its own best
candidate and stops a target on MATCH. It does not batch requests or integrate.

The corrected minimal profile uses `features.view_image=false` rather than the
ignored `tools.view_image` key. Installed CLI `features list` reported view_image
false, and final local context renders completed with empty diagnostic streams.
The short solver instruction file consistently requests JSON, matching the shared
protocol. R58's original instructions/config and saved evidence remain unchanged.
The existing adapter accepts optional per-invocation config overrides; its normal
production defaults, user config, read-only sandbox and execpolicy rules remain
unchanged. CLI/transport timing is measured before scoring, unlike R58's mixed
elapsed-time records.

The prepared experiment is `try/r61_profile_feedback` (ignored):

| Target | Original seed diff | Attempts per profile |
|---|---:|---:|
| pl01/cmd_abise_ck | 19 | up to 2 |
| pl01/cmd_sippu_ck | 21 | up to 2 |

abise matched under the baseline with feedback in R59, providing a positive
control; sippu reached diff 4. These are historical scratch benchmarks, with no
change to existing game source/queue state or R56's pending integration issue.
Requested model is pinned to `gpt-6.1-sol`, effort low, for both profiles. Actual
returned model identity is preserved if the CLI emits it; prior events did not.
The initial local probe rendered 78,971 baseline / 42,380 minimal JSON bytes
(40,454 / 14,197 text characters). These are not live token measurements.

Reproduce offline preparation and local rendering with a new scratch directory:

```sh
python3 tools/match_codex_bench.py prepare-feedback try/r61_profile_feedback_new \
  --model gpt-6.1-sol --attempts 2 \
  --target pl01/cmd_abise_ck --target pl01/cmd_sippu_ck
python3 tools/match_codex_bench.py render-feedback try/r61_profile_feedback_new
```

Preparation locally compiles seeds; rendering does not request inference. The
manifest freezes starting evidence, profile overrides and solver-file hash; drift
checks run before live dispatch. Six new offline tests cover profile/protocol
consistency, solver drift, insufficient budget, dispatch wiring/early stopping,
sandbox/immutability and subscription-only auth. Existing feedback isolation and
per-target budget tests are reused; 95 relevant tests pass in total.

**Proposed live scope, not yet approved:** at most eight Codex CLI launches,
sequentially, each with a 180-second CLI timeout, standalone compiler scoring,
no integration and no automatic infrastructure retry. This uses the current
ChatGPT-plan CLI login; no separate API spend or API backend is involved. The
runner checks `codex login status` for ChatGPT and refuses OPENAI_API_KEY or
CODEX_API_KEY environment variables before inference. R60 remains parked.
The allowance flag counts CLI invocations, not guaranteed internal inference
requests; unexpected tool use stops subsequent launches. Existing live output
refuses reruns. No earlier ticket's launch approval applies to R61.

After approval of this scope, the prepared command is:

```sh
python3 tools/match_codex_bench.py run-feedback try/r61_profile_feedback --allow-calls 8
```

The report gives per-profile input/cache/output, function scores/matches, null
ratios for zero matches, and CLI/transport wall time excluding compilation. Raw
commands, prompts, JSONL/stderr, candidate C and compiler feedback stay in scratch.
Integrated-match efficiency remains unmeasured under the no-integration scope.
Baseline runs first; fixed order and a two-target sample limit cache/timing and
quality conclusions. R61 remains In progress pending separately approved live
evidence and an adopt/retain decision. No production profile rollout is enabled.
