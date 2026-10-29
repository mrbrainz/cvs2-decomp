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
plugins, multi-agent tools, shell tools, browser/computer/image tools and web
search; limit the skill catalog to one token; replace general coding instructions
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

## Prepared live comparison: approval required

The v2 manifest fixes three targets and two configurations: **six CLI launches**,
one candidate per target/configuration, sequentially, each with a 180-second CLI
timeout. Scoring is a standalone scratch compile through `cmpfn.py`, not a full-TU
or full-ELF gate. It has the existing compiler timeout as well. No retry or automatic
fallback is performed; an existing `live/` directory refuses reruns. Tool use or a
CLI error stops remaining launches. A CLI launch is not guaranteed to equal one
inference request: unexpected internal tool loops are only detected from CLI output.
ChatGPT-plan authentication has unknown dollar cost. This is not a dollar cap.

After explicit approval of this scope, the prepared command is:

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
match remain unknown, not zero. Do not adopt the minimal configuration until the
bounded live evidence supports a quality/usage tradeoff. R58 remains open pending
that comparison and its documented adoption decision.
