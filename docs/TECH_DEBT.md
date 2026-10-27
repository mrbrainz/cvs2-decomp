# Tech debt register

One list of known tech debt for the whole codebase (tools/, src/, include/, port/, docs/).
Items come from code reviews, sessions and handoffs. We prioritise by **Value gain** against
**Effort**, then do the work in small committed milestones.

## How to work with this file

**Adding items**
- Append a row to the table. Never reuse or renumber IDs: take the next free `TD-NNN`.
- **File / folder**: repo-relative path(s), with `:line` when it pins one spot (line numbers drift;
  the item text must still identify the code without them).
- **Item**: what is wrong and what "done" looks like, in one or two sentences. Long detail goes in
  a `### TD-NNN` note under **Details**, not in the table.
- **Origin**: where it came from, e.g. `Review 2026-10-27 automatch [Warning]`, `Session s85`.
- **Orig. category**: the severity it was raised with: `Critical`, `Warning`, `Suggestion`,
  `Nitpick`, or `New` (not raised in a review).
- **Value category**: one main category from the list below (add a second only if it is equal).
- **Value gain**: `High` / `Med` / `Low` plus a short reason (what gets better, for whom).
- **Effort**: `XS` < 1 h, `S` ~ half a day, `M` ~ 1 day, `L` several days, `XL` split it first.
- **Status**: `open`, `in progress (owner, date)`, `done (commit)`, `wontfix (reason)`.
- Check for a duplicate first; merge into the existing row instead of adding a second one.
- Debt that is just "not matched yet" is not tech debt (that's INCLUDE_ASM / STATUS.md).

**Doing items**
- Claim the matching **Ownership** row in CONTEXT.md before editing the files (same rules as
  any other work). Set Status to `in progress (...)` in the same claim commit.
- Follow **Verify** in CONTEXT.md: matching tools need an output-identical check on a sample TU
  (or `ninja` + `tools/coverage.py --check` when they touch src/); INCLUDE_ASM must not go up.
- On finish, set Status to `done (<commit>)`. Leave the row in place (history); prune done rows
  only during a prioritisation pass.

**Prioritising** (after populating)
- Rank open rows by Value gain (High > Med > Low), then by Effort (smaller first).
  High/XS-S items are quick wins; High/L items get split into smaller rows.
- Record the agreed order in the **Priority** column (1 = next). Leave it empty until then.

**Value categories**
`Reliability` (hangs, crashes, interrupted runs) · `Data integrity` (shared files / results left
wrong) · `Correctness` (wrong output) · `Compute efficiency` (CPU / wall time per sweep) ·
`Token efficiency` (less agent context or re-reading) · `Test coverage` · `Security` (injection,
untrusted input) · `Maintainability` (structure, readability) · `Best practice` (idioms, hygiene) ·
`Redundancy` (duplicated code or data).

## Register

| ID | Priority | File / folder | Item | Origin | Orig. category | Value category | Value gain | Effort | Status |
|---|---|---|---|---|---|---|---|---|---|
| TD-001 | | tools/automatch.py (`sh`, `_build_ok`) | No timeouts on shell calls: a hung wibo/MWCC blocks `apply` or a `try` worker forever. Add `timeout=` per call site, treat `TimeoutExpired` as compile/build failure. | Review 2026-10-27 automatch | Warning | Reliability | High: unattended sweeps/applies can't stall while holding the Match row | S | open |
| TD-002 | | tools/automatch.py (`_changed_job`, `_score`) | `retry-changed` flags drafts as changed when `_score` saved them after `_need_m2c_h`/`cast_repair`, or they came from pair variants. Normalise both sides; collect pair variants in drafts mode. Done: a second `--dry` reports ~0 changed. | Review 2026-10-27 automatch | Warning | Compute efficiency | High: stops re-scoring the same functions every retry run | S | open |
| TD-003 | | tools/automatch.py (`cmd_retry_changed`), try/am/results.txt | Changed rows are removed from `results.txt` before re-scoring; a crash loses their old diff=N results. Keep old rows until replaced. | Review 2026-10-27 automatch | Warning | Data integrity | Med: no lost near-matches after a crash | S | open |
| TD-004 | | tools/automatch.py (`default_else_block`) | Nested matches mix offsets of the original and edited text, producing garbled drafts. Splice into the edited text; add a nested-if test. | Review 2026-10-27 automatch | Warning | Correctness | Med: variant works on nested code (more matches possible) | S | open |
| TD-005 | | tools/automatch.py (`prototypes`) | TU-local typedef scan misses indented `} Foo;`, same-line close brace, `typedef struct Tag Foo;`; header filter `\bT\s*;` matches same-named vars. Brace-aware scan + warn when most of a TU fails as m2c. | Review 2026-10-27 automatch | Warning (+Suggestion) | Reliability | High: prevents a repeat of s74-s85, where every draft silently failed | M | open |
| TD-006 | | tools/test_automatch.py (new) | No tests for automatch: add pure-function tests (`prototypes` fixtures, `fixup`, `cast_repair`, `default_else_block`, `ne_chain_switch`, `trim_call_args`, `_score` parsing). | Review 2026-10-27 automatch | Suggestion | Test coverage | High: catches silent pipeline regressions early | S | open |
| TD-007 | | tools/automatch.py (`try_one`, `pair_variants`) | Identical variant strings are compiled repeatedly. One `seen` set across single and pair variants. | Review 2026-10-27 automatch | Suggestion | Compute efficiency | Med: fewer MWCC runs per function | S | open |
| TD-008 | | tools/automatch.py (`_score`) | Every variant overwrites `try/am/<fn>.c`; an interrupted run leaves the last variant, not the best. Score in `WORK/`, copy only the best. | Review 2026-10-27 automatch | Suggestion | Data integrity | Low: only matters for interrupted or concurrent runs | S | open |
| TD-009 | | tools/automatch.py (`sh` call sites) | Only `--tu` is shell-quoted; other calls interpolate paths. Use list args or `shlex.quote` everywhere. | Review 2026-10-27 automatch | Suggestion | Security | Low: paths are repo-generated today | XS | open |
| TD-010 | | tools/automatch.py | Type→size map repeated in ~5 places with slight differences. One constant, keeping each site's accepted types. | Review 2026-10-27 automatch | Nitpick | Redundancy | Low: one place to change | S | open |
| TD-011 | | tools/automatch.py | `open()` without `with`; shared files (PLW.txt, src/*.c, c_data.txt) written non-atomically. Add a temp + `os.replace` write helper. | Review 2026-10-27 automatch | Nitpick | Best practice | Low-Med: no truncated shared files on a crash | S | open |
| TD-012 | | tools/automatch.py | 1,850-line module: move ~50 variants to `tools/automatch_variants.py` with a registry list, replacing the long line in `try_one`. Output-identical check. | Review 2026-10-27 automatch (backlog) | New | Maintainability / Token efficiency | Med: smaller reads for agents, easier to add variants | M | open |
| TD-013 | | tools/matching.py (`run_task`) | Worker failures outside IndexError/OSError/JSONDecodeError (KeyError on manifest, Ctrl-C, token mismatch) leave the task `running`, which blocks all `integrate`. Catch BaseException, mark `blocked` if the token still matches, re-raise. | Review 2026-10-27 tools/matching.py | Warning | Reliability | High: one bad run can't block the queue | S | open |
| TD-014 | | tools/matching.py (`recover`, `heartbeat`) | `recover` resets a live `running` task; heartbeat is never read or refreshed. Require a stale heartbeat (or `--force`); store the worker PID. | Review 2026-10-27 tools/matching.py | Warning | Reliability | Med: no duplicate workers on one target | S | open |
| TD-015 | | tools/matching.py (`integrate` re-score) | tucmp re-score output is ignored (exits non-zero only on compile errors). Reject non-MATCH before writing src/. | Review 2026-10-27 tools/matching.py | Warning | Compute efficiency | Med: skips doomed ~48 s builds | XS | open |
| TD-016 | | tools/matching.py (`legacy_claim`, `seed`, `state`) | StopIteration / unpack error / JSONDecodeError escape the STOP: handler as raw tracebacks. Give each a clear error message. | Review 2026-10-27 tools/matching.py | Suggestion | Reliability | Low: clearer failures | XS | open |
| TD-017 | | tools/matching.py:151 | Manifest path read from line 1 of a log that also gets stderr; a warning printed first marks the candidate blocked. Use a separate manifest-out path. | Review 2026-10-27 tools/matching.py | Suggestion | Reliability | Low-Med: no false `blocked` results | XS | open |
| TD-018 | | tools/matching.py (`gates`, rollback) | Build-check command list duplicated; one constant and one helper. | Review 2026-10-27 tools/matching.py | Suggestion | Redundancy | Low: one place to change | XS | open |
| TD-019 | | tools/test_matching.py | Add tests: stuck-running paths, recover on a live task, missing legacy row. | Review 2026-10-27 tools/matching.py | Suggestion | Test coverage | Med: protects the shared queue | S | open |
| TD-020 | | tools/matching.py (`main`, `state`) | Dense one-line command branches → `cmd_*` functions; unlink the temp file on failed write. | Review 2026-10-27 tools/matching.py | Nitpick | Maintainability | Low: readability, testability | S | open |
| TD-021 | | port/shims/host_snd.c (`port_pack_vag`) | Vagi table/entry offsets and `start` are not checked against `hs`/`bs`. A negative `max` or overread is possible, and the meaning of `idx == n` is unclear. Done: every offset is checked, and `start < stop <= bs`. | Review 2026-10-27 port/shims/ | Warning | Reliability | Med: a bad pack crashes the port | S | open |
| TD-022 | | port/shims/host_snd.c (`tmsndPackLoad`) | Copy length comes from the header only, so it can read past the caller's buffer. Done: take a `buflen` and reject `len > buflen` or `len < 32`. | Review 2026-10-27 port/shims/ | Warning | Security | Med: untrusted disc data | XS | open |
| TD-023 | | port/shims/host_mem.c (`port_mem_init`), host_asset.c (`port_load_ptx`) | Unchecked `malloc`: a NULL heap base is used as the heap, and a NULL `tmp` is passed to `memcpy`. Done: abort with a message, or skip. | Review 2026-10-27 port/shims/ | Warning | Reliability | Low: rare on a host | XS | open |
| TD-024 | | port/shims/host_clay.c (prim walk) | Prim walk is not limited to `pbytes`, and materials `>= 32` are dropped silently. Done: stop at the end of the block, and log large materials. | Review 2026-10-27 port/shims/ | Warning | Correctness | Med: wrong or missing textures, overread | S | open |
| TD-025 | | port/shims/host_file.c (`ADXF_ReadNw`) | `pos` moves forward past EOF, `fseek` is unchecked, and a read past EOF reports READEND (CRI behaviour UNVERIFIED). | Review 2026-10-27 port/shims/ | Suggestion | Correctness | Low | XS | open |
| TD-026 | | port/shims/host_tex.c (`flCreateTextureFromMemory`) | Copy length `pitch*height` is not checked against `t->size`, and the buffer address is not NULL-checked. | Review 2026-10-27 port/shims/ | Suggestion | Reliability | Low | XS | open |
| TD-027 | | port/Makefile, port/shims/ | Add a parser test target with truncated or malformed AFS/PTX/pack buffers and `mc_path` `..` cases. | Review 2026-10-27 port/shims/ | Suggestion | Test coverage | Med: locks in the fixes above | S | open |
| TD-028 | | port/shims/host_mem.c, host_snd.c (`ADXT_StartAfs`) | Negative size and align-0 edge cases, a stale comment on `flReleaseFrame`, and a misleading ADXT error message. | Review 2026-10-27 port/shims/ | Nitpick | Best practice | Low | XS | open |
| TD-029 | | tools/recomp_closure.py (`inventory`) | Targets with no generated .cpp are silently dropped yet counted in `seen`. Report a `missing` set (text + --json) and count only resolved addresses. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Correctness | Med: missing bodies show before runtime | XS | open |
| TD-030 | | tools/recomp_closure.py:27 (`INDIRECT`) | Comment says "source -> target" but entries are target -> calling site (only keys are followed). Fix the comment. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Correctness | Med: prevents wrong-address entries | XS | open |
| TD-031 | | tools/find_files.py (`read_relocs`) | Uses every SHT_REL regardless of `sh_info`; non-alloc (debug) relocs can add false votes; no ELF header check; RELA ignored. Filter to SHF_ALLOC targets; verify output unchanged. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Correctness | Med: removes a latent TU-vote error source | S | open |
| TD-032 | | tools/find_files.py (`--yaml`) | config/cvs2.yaml rewritten non-atomically; missing markers raise bare StopIteration. Temp + os.replace, clear errors. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Data integrity | Med: protects shared config | XS | open |
| TD-033 | | tools/recomp_closure.py (`inventory`) | `int(..., 16)` crashes on a non-hex stem; `startswith('fl')` boundary check by name catches game names. Skip bad stems; match `^fl[A-Z0-9]` or an explicit list. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Suggestion | Correctness | Low: fewer silent misclassifications | XS | open |
| TD-034 | | tools/recomp_closure.py (edge regexes) | Edge regexes are coupled to PS2Recomp formatting; a format change silently shrinks the closure. Fail when a root yields zero edges, or add a fixture test. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Suggestion | Test coverage | Med: catches silent breakage after PS2Recomp updates | S | open |
| TD-035 | | tools/find_files.py, tools/recomp_closure.py | No tests: local golden-output check of find_files on the disc ELF; small fixture dir for recomp_closure. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Suggestion | Test coverage | Med: guards the TU split | S | open |
| TD-036 | | tools/recomp_closure.py:382 | `read_text()` called twice per file; read once. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Nitpick | Compute efficiency | Low: minor I/O | XS | open |
| TD-037 | | tools/find_files.py | Dead `bad`/"backwards" output and unused `e` loop; relocs read twice; magic 0x2F1F80; hand-rolled argv (flag-first, `--dump` IndexError). Clean up / argparse. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Nitpick | Maintainability | Low: readability | XS | open |
| TD-038 | | tools/match_supervisor.py:232 (`command` claude) | `Bash(MATCH_SCRATCH=*)` allows any env-prefixed command; `Bash(cp:*)` can overwrite src/tools/CONTEXT; Edit denies don't cover Bash. Allow exact tucmp form only, limit cp to scratch. | Review 2026-10-27 tools/match_supervisor.py | Critical | Security | High: unattended workers can't damage shared tooling | S | open |
| TD-039 | | tools/match_supervisor.py:237 (`command` codex), `inputs_dirty` | Codex runs workspace-write on ROOT; the post-round check misses tools/matching.py, check_commit.sh, .githooks, CONTEXT.md. Restrict cwd or check the whole tree. | Review 2026-10-27 tools/match_supervisor.py | Warning | Security | High: catches worker writes before they are run | S | open |
| TD-040 | | tools/match_supervisor.py:415 (`main`, `model_percent`) | `--rounds 0` accepted with codex or `--claude-pct-per-usd` but an unknown percent (no logs / no start pct) leaves the model active, so the run has no limit. Unknown = stop; require start pct. | Review 2026-10-27 tools/match_supervisor.py | Warning | Reliability | High: protects the shared plan limit | XS | open |
| TD-041 | | tools/match_supervisor.py:250 (`spawn`) | `cmd:` template formatted before `shlex.split`; scratch path with spaces (repo root) breaks into several args. Split, then format each arg. | Review 2026-10-27 tools/match_supervisor.py | Warning | Correctness | Med: custom/test workers work in this checkout | XS | open |
| TD-042 | | tools/match_supervisor.py:403 (`round`) | Early stop during integration leaves `submitted` MATCH rows neither integrated nor recovered. Recover with a reason. | Review 2026-10-27 tools/match_supervisor.py | Warning | Data integrity | Med: no orphaned matches in the queue | XS | open |
| TD-043 | | tools/match_supervisor.py:30 (`TRAILER`) | Claude trailer hardcoded to Sonnet 5.5 regardless of `--claude-model`. Derive from the flag. | Review 2026-10-27 tools/match_supervisor.py | Warning | Correctness | Low: correct attribution | XS | open |
| TD-044 | | tools/match_supervisor.py:28 (`USAGE`), `limit_reason` | Plain-text tail check matches worker text (decimal 429, "quota"), falsely stopping the run. Match only CLI error lines. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Med: fewer false stops | S | open |
| TD-045 | | tools/match_supervisor.py:112 (`limit_reason`) | Any non-`allowed` rate_limit status, incl. warnings, stops the run. Document or list the blocking statuses. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Low: intent explicit | XS | open |
| TD-046 | | tools/match_supervisor.py:261 (`wait`) | STOP file/deadline not checked during a round (up to 30 min). Check STOP in the wait loop. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Med: prompt manual stop | XS | open |
| TD-047 | | tools/match_supervisor.py:184 (`gate_models`) | Claude cost added only at worker exit; a round can overshoot `--usage-stop` by workers×cost. Reserve an estimate per worker. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Low: tighter usage stop | S | open |
| TD-048 | | tools/match_supervisor.py:271 (`wait`) | SIGKILL `killpg` inside the TimeoutExpired handler can raise an uncaught ProcessLookupError. Guard it. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Low: no crash holding claims | XS | open |
| TD-049 | | tools/match_supervisor.py (misc) | Bare StopIteration in `legacy_claimed`; unvalidated `--until`; log handle leak on Popen failure; `seed` errors ignored; codex `primary`/`resets_at` assumptions UNVERIFIED. | Review 2026-10-27 tools/match_supervisor.py | Nitpick | Best practice | Low: clearer failures | S | open |
| TD-050 | | tools/test_match_supervisor.py | Add tests: cmd template with spaces, `--rounds 0` with unknown usage, leftover submitted MATCH, limit_reason false positives, STOP mid-round. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Test coverage | Med: guards the stop logic | S | open |
| TD-051 | | tools/framedata.py:457 | `dmg_level`/`atk_kind` come from the raw frame list, not the code-driven timeline; `next()` without default can raise StopIteration. Done: both from the summary `frame_numbers` used. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Warning | Correctness | Med: sim-driven moves export wrong level or crash | XS | open |
| TD-052 | | tools/framedata.py:180 | `elf_u32` bounds check off by one, `elf_u16` unchecked; OOB reads use negative offsets and `stun_tables` can count garbage (also negative s8 `k`). Done: checked read helper that raises + loop cap. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Warning | Correctness | Med: silent wrong stun numbers instead of an error | XS | open |
| TD-053 | | tools/charset_calls.py:32 | `_combine` returns UNK when equal sums collapse in the set, losing resolvable values. Done: accept collapsed sums, reject only str+str pairs. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Correctness | Low: missing move labels | XS | open |
| TD-054 | | tools/framedata.py:180, tools/charset_calls.py:236 | ELF program-header parsing duplicated three times and re-parsed per read. Done: one shared helper. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Redundancy | Low: one place to fix ELF reads | XS | open |
| TD-055 | | tools/charset_calls.py, tools/framedata.py | No tests for `resolve_at` or the frame sims. Done: synthetic-asm resolver tests + gitignored export snapshot check (move count, key totals). | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Test coverage | Med: guards the 2,804-move export | S | open |
| TD-056 | | tools/framedata.py:228 | `_cache_key` stats every asm file each run. Done: cheaper key or a comment on the trade-off. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Compute efficiency | Low: faster warm runs | XS | open |
| TD-057 | | tools/charset_calls.py:15 | `block()` is dead code (superseded by `resolve_at`). Done: removed. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Nitpick | Maintainability | Low: less code to read | XS | open |
| TD-058 | | tools/framedata.py:62,86,472 | Function-local imports, `__import__`, third copy of the symbol_addrs parser. Done: module imports, reuse `charset_calls._syms`. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Nitpick | Redundancy | Low: tidier | XS | open |
| TD-059 | | tools/framedata.py:267 | No CLI validation (IndexError/ValueError on bad input); `CODE_DRIVEN` built even for kyo-paths. Done: argparse or usage message. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Nitpick | Best practice | Low: clearer errors | XS | open |

## Details

(Optional `### TD-NNN` notes for items that need more than the table row.)
