# Local Qwen paired experiment — 2026-10-30

Completed the user-approved four-target scratch comparison using the prepared
`try/r91-local-pair-ready/` inputs. Allowance: at most 16 local calls and a
900-second dispatch window. Actual: 12 calls, about 174 seconds across both arms,
$0 API cost. The remaining four calls were not reused.

| Measure | Baseline | Smart |
|---|---:|---:|
| Targets | 4 | 4 |
| Model calls | 8 | 4 |
| Elapsed seconds | 115.224 | 58.253 |
| Input tokens | 8,495 | 5,424 |
| Output tokens | 1,308 | 707 |
| Qwen strict target improvements | 0 | 0 |
| Exact matches | 0 | 0 |
| CPU strict target improvements | 1 | 1 |

Both arms used qwen2.5-coder:14b, temperature 0.2, context 16,384, output cap
2,048, identical frozen seeds and compiler/context bytes, and the same bounded
retained-best CPU repair. Baseline used ordinary context and up to two attempts;
smart used rich context and progress-based retries. The baseline ran first; model
warm-up/cache effects were not randomized. Source fingerprints and seed hashes
were verified before dispatch and compiler/context fingerprints remained identical
through both arms and final comparison. No active queue claims existed at start;
the experiment held the Match row and local-run lock.

| Target | Initial diff | Baseline final diff | Smart final diff |
|---|---:|---:|---:|
| cs_2DACE0/CS_PauseMove01 | 1 | 1 | 1 |
| pl_2BD270/pl_oricom_sd | 1 | 1 | 1 |
| pl00/pl00_sp53 | 2 | 1 | 1 |
| pl1f/pl1f_sp50 | 4 | 4 | 4 |

The pl00_sp53 improvement came solely from CPU variant
`abi-zero-args:pls00_set`, supported by the source signature at src/pls00.c:40
and target caller evidence retained in the CPU repair report. Neither model arm
improved its seed. A worse model proposal was retained as evidence but never
replaced the better seed. Smart stopped after one call per target (unchanged,
worse or duplicate-candidate); baseline spent its second calls without improving
the retained result. Four baseline calls repeated previously seen C bytes.

Smart used 50% fewer calls and about 49% less elapsed time here. This demonstrates
reduced wasted retries on this set, not improved matching yield or a benefit from
richer context in isolation. Four deliberately selected retained near misses are
not a representative hit-rate estimate; both zero-match outcomes are too small
to establish quality equivalence. Smart remains opt-in.

No integration was attempted. Worker/TU/full-build acceptance of these drafts is
unverified; the existing checkout still passes executable byte equality and
coverage, with 6,411 INCLUDE_ASM unchanged. No production queue, source, headers,
compiler flags or model installation changed. The pre-existing dashboard and
Ollama server were left running, with no matching jobs from this experiment.

## Evidence and report limits

Raw immutable inputs and arm manifests: `try/r91-local-pair-ready/frozen.json`,
`baseline/manifest.json`, `smart/manifest.json`; aggregate `comparison.json`,
retained replies/evidence under each arm, and `run.log`. `analysis.json` derives
final per-target scores including CPU-only nonzero progress from those manifests.

Two reporting limitations are recorded in R92: R86's targets_by_progress/best
fields exclude nonzero CPU repair gains, and inherited options.max_calls=10 /
until=23:59 are page defaults, not effective benchmark dispatch controls. The
runner actually enforced eight calls per arm (16 total) and the 900-second shared
dispatch window; actual counts were eight and four. Use comparison.limits and the
raw arm records for those controls, and analysis.json for final CPU-adjusted
scores. These limitations did not alter dispatch or compiler scoring.
