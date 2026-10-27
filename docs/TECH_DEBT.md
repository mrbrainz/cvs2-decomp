# Tech debt register

One list of known tech debt for the whole codebase (tools/, src/, include/, port/, docs/).
Items come from code reviews, sessions and handoffs. We prioritise by **Value gain** against
**Effort**, then do the work in small committed milestones.

## How to work with this file

**Adding items**
- Add a row to the **Incomplete** table in priority order (unranked items go last). Never reuse or renumber IDs: take the next free `TD-NNN`.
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
- On finish, set Status to `done (<commit>)` and move the row to **Complete**, keeping
  its Priority and implementation reference for history.

**Prioritising** (after populating)
- Rank open rows by Value gain (High > Med > Low), then by Effort (smaller first).
  High/XS-S items are quick wins; High/L items get split into smaller rows.
- Record the agreed order in the **Priority** column (lower = higher priority). Keep each
  table sorted from lowest to highest Priority; leave unranked rows at the bottom.
- Agreed order (2026-10-27): (1) compute/token efficiency first (1-15), (2) then XS items (16-57),
  (3) then S/M items; within each band safety (Security, Data integrity, Reliability) before
  other categories, then Value gain / Effort.

**Value categories**
`Reliability` (hangs, crashes, interrupted runs) · `Data integrity` (shared files / results left
wrong) · `Correctness` (wrong output) · `Compute efficiency` (CPU / wall time per sweep) ·
`Token efficiency` (less agent context or re-reading) · `Test coverage` · `Security` (injection,
untrusted input) · `Maintainability` (structure, readability) · `Best practice` (idioms, hygiene) ·
`Redundancy` (duplicated code or data).

## Progress

Update this block whenever a row's Status changes. The Status column holds each row's commit.

| As of | Done | Partly done | Open | Total |
|---|---|---|---|---|
| 2026-10-27 (s87) | 63 | 5 | 20 | 88 |

- **Done:** 63 rows; s87 completed TD-066, TD-071, TD-073, TD-084, TD-037,
  TD-038, TD-039, TD-013, TD-003, TD-080, TD-014, TD-021, TD-024, TD-062 and TD-075
  in priority order. Each Status column records its implementation commit.
- **Partly done** (`open (...)` says what is left): TD-012 (deferred: variants module vs
  `__main__` globals), TD-033 (generated output needed), TD-049, TD-058, TD-083.
- **Next open by priority:** TD-011, TD-006, TD-019, TD-050, TD-087, TD-027, TD-055,
  TD-067, TD-034, TD-035, then remaining S/M rows. Check existing tests before adding
  duplicates: s87 added worker failure/recovery and result transaction coverage.

## Register

### Incomplete (25)

Open and partly done items, highest priority first. Deferred or blocked work keeps its
priority; read its Status note before choosing the next actionable item.

| ID | Priority | File / folder | Item | Origin | Orig. category | Value category | Value gain | Effort | Status |
|---|---|---|---|---|---|---|---|---|---|
| TD-012 | 15 | tools/automatch.py | 1,850-line module: move ~50 variants to `tools/automatch_variants.py` with a registry list, replacing the long line in `try_one`. Output-identical check. | Review 2026-10-27 automatch (backlog) | New | Maintainability / Token efficiency | Med: smaller reads for agents, easier to add variants | M | open (deferred s86: run as __main__, a variants module importing automatch gets a second module with separate OUT/WORK; needs a design choice) |
| TD-033 | 41 | tools/recomp_closure.py (`inventory`) | `int(..., 16)` crashes on a non-hex stem; `startswith('fl')` boundary check by name catches game names. Skip bad stems; match `^fl[A-Z0-9]` or an explicit list. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Suggestion | Correctness | Low: fewer silent misclassifications | XS | open (non-hex stems done 2d68ae7; fl* boundary rule needs generated output to verify) |
| TD-058 | 46 | tools/framedata.py:62,86,472 | Function-local imports, `__import__`, third copy of the symbol_addrs parser. Done: module imports, reuse `charset_calls._syms`. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Nitpick | Redundancy | Low: tidier | XS | open (imports/__import__ done 63c1086; symbol parser kept: _syms keeps sized entries only) |
| TD-083 | 54 | tools/tucmp.py:28, fix_uninit_args.py:28, permute_splice.py:44 | `[0]` on missing asm → bare IndexError. Clear message + skip. | Review 2026-10-27 tools/* helpers | Suggestion | Reliability | Low: clearer failures | XS | open (tucmp done 2fe27bd; fix_uninit_args/permute_splice open) |
| TD-011 | 68 | tools/automatch.py (also gen_struct.py, plw_fields.py, plw_type.py) | `open()` without `with`; shared files (PLW.txt, src/*.c, c_data.txt) written non-atomically. Add a temp + `os.replace` write helper. | Review 2026-10-27 automatch | Nitpick | Best practice | Low-Med: no truncated shared files on a crash | S | open |
| TD-006 | 69 | tools/test_automatch.py (new) | No tests for automatch: add pure-function tests (`prototypes` fixtures, `fixup`, `cast_repair`, `default_else_block`, `ne_chain_switch`, `trim_call_args`, `_score` parsing). | Review 2026-10-27 automatch | Suggestion | Test coverage | High: catches silent pipeline regressions early | S | open |
| TD-019 | 70 | tools/test_matching.py | Add tests: stuck-running paths, recover on a live task, missing legacy row. | Review 2026-10-27 tools/matching.py | Suggestion | Test coverage | Med: protects the shared queue | S | open |
| TD-050 | 71 | tools/test_match_supervisor.py | Add tests: cmd template with spaces, `--rounds 0` with unknown usage, leftover submitted MATCH, limit_reason false positives, STOP mid-round. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Test coverage | Med: guards the stop logic | S | open |
| TD-087 | 72 | tools/test_cmpfn.py (new), tools/test_match_isolation.py | No tests for cmpfn.norm / strip_c_data / fix_align; isolation test hides stderr and leaks /private/tmp dirs. | Review 2026-10-27 tools/* helpers | Suggestion | Test coverage | Med: protects the MATCH decision | S | open |
| TD-027 | 73 | port/Makefile, port/shims/ | Add a parser test target with truncated or malformed AFS/PTX/pack buffers and `mc_path` `..` cases. | Review 2026-10-27 port/shims/ | Suggestion | Test coverage | Med: locks in the fixes above | S | open |
| TD-055 | 74 | tools/charset_calls.py, tools/framedata.py | No tests for `resolve_at` or the frame sims. Done: synthetic-asm resolver tests + gitignored export snapshot check (move count, key totals). | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Test coverage | Med: guards the 2,804-move export | S | open |
| TD-067 | 75 | tools/test_assets.py (new) | No tests for melt, lz_ext3, VAG/ADX, TIM2/PIC, offset_table, vudis, gen_struct.gen; add synthetic fixtures (no disc bytes); give swizzle-test known GS vectors. | Review 2026-10-27 asset/RE tools | Suggestion | Test coverage | Med: port reference assets depend on these | S | open |
| TD-034 | 76 | tools/recomp_closure.py (edge regexes) | Edge regexes are coupled to PS2Recomp formatting; a format change silently shrinks the closure. Fail when a root yields zero edges, or add a fixture test. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Suggestion | Test coverage | Med: catches silent breakage after PS2Recomp updates | S | open |
| TD-035 | 77 | tools/find_files.py, tools/recomp_closure.py | No tests: local golden-output check of find_files on the disc ELF; small fixture dir for recomp_closure. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Suggestion | Test coverage | Med: guards the TU split | S | open |
| TD-063 | 78 | tools/call_clobbers.py, tools/plw_type.py | Functions keyed by bare name; same-named statics in different TUs share clobber sets / PLW evidence. Key by TU+name or drop collisions. | Review 2026-10-27 asset/RE tools | Warning | Correctness | Med: fewer wrong m2c liveness assumptions | S | open |
| TD-081 | 79 | tools/tucmp.py:26, tools/cmpfn.py | tucmp exec's a text slice of cmpfn.py for `norm`. Move norm/REGS to an importable module. | Review 2026-10-27 tools/* helpers | Suggestion | Maintainability | Med: one scoring rule, no fragile coupling | S | open |
| TD-031 | 80 | tools/find_files.py (`read_relocs`) | Uses every SHT_REL regardless of `sh_info`; non-alloc (debug) relocs can add false votes; no ELF header check; RELA ignored. Filter to SHF_ALLOC targets; verify output unchanged. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Correctness | Med: removes a latent TU-vote error source | S | open |
| TD-004 | 81 | tools/automatch.py (`default_else_block`) | Nested matches mix offsets of the original and edited text, producing garbled drafts. Splice into the edited text; add a nested-if test. | Review 2026-10-27 automatch | Warning | Correctness | Med: variant works on nested code (more matches possible) | S | open |
| TD-008 | 82 | tools/automatch.py (`_score`) | Every variant overwrites `try/am/<fn>.c`; an interrupted run leaves the last variant, not the best. Score in `WORK/`, copy only the best. | Review 2026-10-27 automatch | Suggestion | Data integrity | Low: only matters for interrupted or concurrent runs | S | open |
| TD-065 | 83 | tools/s66_swsort.py, tools/s66_tflip.py | Uncaught TimeoutExpired/regex-None kill sweeps; no makedirs for try/s66; exec of sliced source. Fold into automatch variants (TD-012) or add main + error handling. | Review 2026-10-27 asset/RE tools | Warning | Reliability / Maintainability | Low: one-off session scripts | S | open |
| TD-010 | 84 | tools/automatch.py | Type→size map repeated in ~5 places with slight differences. One constant, keeping each site's accepted types. | Review 2026-10-27 automatch | Nitpick | Redundancy | Low: one place to change | S | open |
| TD-020 | 85 | tools/matching.py (`main`, `state`) | Dense one-line command branches → `cmd_*` functions; unlink the temp file on failed write. | Review 2026-10-27 tools/matching.py | Nitpick | Maintainability | Low: readability, testability | S | open |
| TD-072 | 86 | tools/snd.py, clay.py, gen_struct.py, plw_fields.py | Duplicates: raw_entry vs afs.entry, strip triangulation twice, SIZES twice, AFS count reads. | Review 2026-10-27 asset/RE tools | Nitpick | Redundancy | Low | S | open |
| TD-049 | 87 | tools/match_supervisor.py (misc) | Bare StopIteration in `legacy_claimed`; unvalidated `--until`; log handle leak on Popen failure; `seed` errors ignored; codex `primary`/`resets_at` assumptions UNVERIFIED. | Review 2026-10-27 tools/match_supervisor.py | Nitpick | Best practice | Low: clearer failures | S | open (legacy_claimed StopIteration done 7d79225; rest open) |
| TD-088 | 88 | tools/failfix.py, m2c_byteidx.py, check.py, candidates.py, fix_align.py, match_worker.py | Nitpicks: dead `/dev/null` read, no docstrings, hard-coded rewrites, size-only mismatch message, prefix-based --game list, exact type:func spelling, macOS-only /private/tmp, mid-function imports. | Review 2026-10-27 tools/* helpers | Nitpick | Maintainability | Low | S | open |

### Complete (63)

Completed items in original priority order, retained with their implementation references.

| ID | Priority | File / folder | Item | Origin | Orig. category | Value category | Value gain | Effort | Status |
|---|---|---|---|---|---|---|---|---|---|
| TD-015 | 1 | tools/matching.py (`integrate` re-score) | tucmp re-score output is ignored (exits non-zero only on compile errors). Reject non-MATCH before writing src/. | Review 2026-10-27 tools/matching.py | Warning | Compute efficiency | Med: skips doomed ~48 s builds | XS | done (fbe202c) |
| TD-040 | 2 | tools/match_supervisor.py:415 (`main`, `model_percent`) | `--rounds 0` accepted with codex or `--claude-pct-per-usd` but an unknown percent (no logs / no start pct) leaves the model active, so the run has no limit. Unknown = stop; require start pct. | Review 2026-10-27 tools/match_supervisor.py | Warning | Reliability | High: protects the shared plan limit | XS | done (32e20e9) |
| TD-077 | 3 | tools/cmpfn.py:39 | mwccgap/wibo call has no timeout; callers' timeouts orphan wibo. timeout + own process group kill (see TD-001). | Review 2026-10-27 tools/* helpers | Warning | Reliability | High: sweeps can't hang | XS | done (62f0f83) |
| TD-046 | 4 | tools/match_supervisor.py:261 (`wait`) | STOP file/deadline not checked during a round (up to 30 min). Check STOP in the wait loop. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Med: prompt manual stop | XS | done (998fd39) |
| TD-036 | 5 | tools/recomp_closure.py:382 | `read_text()` called twice per file; read once. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Nitpick | Compute efficiency | Low: minor I/O | XS | done (2d68ae7) |
| TD-056 | 6 | tools/framedata.py:228 | `_cache_key` stats every asm file each run. Done: cheaper key or a comment on the trade-off. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Compute efficiency | Low: faster warm runs | XS | done (c8305f8) |
| TD-070 | 7 | tools/em_dump.py (`special_gates.trace`) | Per-branch budget copies allow exponential path growth; add a global path/step cap. | Review 2026-10-27 asset/RE tools | Suggestion | Compute efficiency | Low | XS | done (ba1e35c) |
| TD-002 | 8 | tools/automatch.py (`_changed_job`, `_score`) | `retry-changed` flags drafts as changed when `_score` saved them after `_need_m2c_h`/`cast_repair`, or they came from pair variants. Normalise both sides; collect pair variants in drafts mode. Done: a second `--dry` reports ~0 changed. | Review 2026-10-27 automatch | Warning | Compute efficiency | High: stops re-scoring the same functions every retry run | S | done (bc2b7e3) |
| TD-007 | 9 | tools/automatch.py (`try_one`, `pair_variants`) | Identical variant strings are compiled repeatedly. One `seen` set across single and pair variants. | Review 2026-10-27 automatch | Suggestion | Compute efficiency | Med: fewer MWCC runs per function | S | done (3d1cbfa) |
| TD-001 | 10 | tools/automatch.py (`sh`, `_build_ok`) | No timeouts on shell calls: a hung wibo/MWCC blocks `apply` or a `try` worker forever. Add `timeout=` per call site, treat `TimeoutExpired` as compile/build failure. | Review 2026-10-27 automatch | Warning | Reliability | High: unattended sweeps/applies can't stall while holding the Match row | S | done (6009553) |
| TD-044 | 11 | tools/match_supervisor.py:28 (`USAGE`), `limit_reason` | Plain-text tail check matches worker text (decimal 429, "quota"), falsely stopping the run. Match only CLI error lines. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Med: fewer false stops | S | done (a39fbb6) |
| TD-047 | 12 | tools/match_supervisor.py:184 (`gate_models`) | Claude cost added only at worker exit; a round can overshoot `--usage-stop` by workers×cost. Reserve an estimate per worker. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Low: tighter usage stop | S | done (3942925) |
| TD-064 | 13 | tools/recomp_build.py (`compile_one`, register.cpp) | register.cpp rewritten every run (always rebuild); staleness ignores generated/runtime headers (stale .o). Write-if-changed + header hash in stamp. | Review 2026-10-27 asset/RE tools | Warning | Reliability | Med: trustworthy incremental probe builds | S | done (f6478e4) |
| TD-005 | 14 | tools/automatch.py (`prototypes`) | TU-local typedef scan misses indented `} Foo;`, same-line close brace, `typedef struct Tag Foo;`; header filter `\bT\s*;` matches same-named vars. Brace-aware scan + warn when most of a TU fails as m2c. | Review 2026-10-27 automatch | Warning (+Suggestion) | Reliability | High: prevents a repeat of s74-s85, where every draft silently failed | M | done (5435330) |
| TD-074 | 16 | tools/failfix.py (`run`) | src/<tu>.c restored only on normal exit; exception/interrupt (and KEEP) leaves a half-applied draft. try/finally restore. | Review 2026-10-27 tools/* helpers | Warning | Data integrity | High: shared TU never left broken | XS | done (5e19cfd) |
| TD-042 | 17 | tools/match_supervisor.py:403 (`round`) | Early stop during integration leaves `submitted` MATCH rows neither integrated nor recovered. Recover with a reason. | Review 2026-10-27 tools/match_supervisor.py | Warning | Data integrity | Med: no orphaned matches in the queue | XS | done (9e039d8) |
| TD-022 | 18 | port/shims/host_snd.c (`tmsndPackLoad`) | Copy length comes from the header only, so it can read past the caller's buffer. Done: take a `buflen` and reject `len > buflen` or `len < 32`. | Review 2026-10-27 port/shims/ | Warning | Security | Med: untrusted disc data | XS | done (62e7f56) |
| TD-086 | 19 | tools/check_commit.sh | Extension/path list only; disc data under other extensions passes. Add staged-blob size limit with allow-list. | Review 2026-10-27 tools/* helpers | Suggestion | Security | Med: stronger Hard rule #1 guard | XS | done (e75c94c) |
| TD-076 | 20 | tools/cmpfn.py:43 | objdump disassembles whole .o; extra functions (splice helpers, statics) count as diffs. Add `--disassemble={fn}`. | Review 2026-10-27 tools/* helpers | Warning | Correctness | Med: no lost matches | XS | done (57054d5) |
| TD-041 | 21 | tools/match_supervisor.py:250 (`spawn`) | `cmd:` template formatted before `shlex.split`; scratch path with spaces (repo root) breaks into several args. Split, then format each arg. | Review 2026-10-27 tools/match_supervisor.py | Warning | Correctness | Med: custom/test workers work in this checkout | XS | done (c442d9d) |
| TD-032 | 22 | tools/find_files.py (`--yaml`) | config/cvs2.yaml rewritten non-atomically; missing markers raise bare StopIteration. Temp + os.replace, clear errors. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Data integrity | Med: protects shared config | XS | done (f7b1d65) |
| TD-079 | 23 | tools/elf_syms.py:35 | Opens output in append mode per line: reruns duplicate symbol_addrs.txt, fd leak; locals may win plain names. Open once "w", globals first. | Review 2026-10-27 tools/* helpers | Warning | Data integrity | Med: rerun-safe symbol file | XS | done (96c9baf (refuses an existing file; globals-first order not changed)) |
| TD-078 | 24 | tools/strip_c_data.py | `split` never resets (drops all later .align); missing `enddlabel` silently deletes rest of file. Reset per symbol, fail on unterminated skip. | Review 2026-10-27 tools/* helpers | Warning | Correctness | Med: no silent asm loss | XS | done (d2b6015 (.align drop kept: intentional, documented)) |
| TD-048 | 25 | tools/match_supervisor.py:271 (`wait`) | SIGKILL `killpg` inside the TimeoutExpired handler can raise an uncaught ProcessLookupError. Guard it. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Low: no crash holding claims | XS | done (cba342c) |
| TD-017 | 26 | tools/matching.py:151 | Manifest path read from line 1 of a log that also gets stderr; a warning printed first marks the candidate blocked. Use a separate manifest-out path. | Review 2026-10-27 tools/matching.py | Suggestion | Reliability | Low-Med: no false `blocked` results | XS | done (76bbf84) |
| TD-029 | 27 | tools/recomp_closure.py (`inventory`) | Targets with no generated .cpp are silently dropped yet counted in `seen`. Report a `missing` set (text + --json) and count only resolved addresses. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Correctness | Med: missing bodies show before runtime | XS | done (2d68ae7) |
| TD-030 | 28 | tools/recomp_closure.py:27 (`INDIRECT`) | Comment says "source -> target" but entries are target -> calling site (only keys are followed). Fix the comment. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Warning | Correctness | Med: prevents wrong-address entries | XS | done (2d68ae7) |
| TD-051 | 29 | tools/framedata.py:457 | `dmg_level`/`atk_kind` come from the raw frame list, not the code-driven timeline; `next()` without default can raise StopIteration. Done: both from the summary `frame_numbers` used. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Warning | Correctness | Med: sim-driven moves export wrong level or crash | XS | done (4a065dc) |
| TD-052 | 30 | tools/framedata.py:180 | `elf_u32` bounds check off by one, `elf_u16` unchecked; OOB reads use negative offsets and `stun_tables` can count garbage (also negative s8 `k`). Done: checked read helper that raises + loop cap. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Warning | Correctness | Med: silent wrong stun numbers instead of an error | XS | done (4a065dc) |
| TD-060 | 31 | tools/tex.py (`main` afs) | `tex.py afs 0` reads AFS02 (afs.entry maps archive 0 → 2). Use `snd.raw_entry`/explicit archive param. | Review 2026-10-27 asset/RE tools | Warning | Correctness | Med: right archive, right names | XS | done (8aef438) |
| TD-061 | 32 | tools/ss.py (`lz_ext3`) | Negative back-reference wraps via Python negative index; raise instead so `plausible()`/scan reject bad data. | Review 2026-10-27 asset/RE tools | Warning | Correctness | Med: no false-positive sprite sets / garbage chars | XS | done (e49408f) |
| TD-023 | 33 | port/shims/host_mem.c (`port_mem_init`), host_asset.c (`port_load_ptx`) | Unchecked `malloc`: a NULL heap base is used as the heap, and a NULL `tmp` is passed to `memcpy`. Done: abort with a message, or skip. | Review 2026-10-27 port/shims/ | Warning | Reliability | Low: rare on a host | XS | done (8e3ae41) |
| TD-043 | 34 | tools/match_supervisor.py:30 (`TRAILER`) | Claude trailer hardcoded to Sonnet 5.5 regardless of `--claude-model`. Derive from the flag. | Review 2026-10-27 tools/match_supervisor.py | Warning | Correctness | Low: correct attribution | XS | done (3a98f3a) |
| TD-016 | 35 | tools/matching.py (`legacy_claim`, `seed`, `state`) | StopIteration / unpack error / JSONDecodeError escape the STOP: handler as raw tracebacks. Give each a clear error message. | Review 2026-10-27 tools/matching.py | Suggestion | Reliability | Low: clearer failures | XS | done (7d79225) |
| TD-018 | 36 | tools/matching.py (`gates`, rollback) | Build-check command list duplicated; one constant and one helper. | Review 2026-10-27 tools/matching.py | Suggestion | Redundancy | Low: one place to change | XS | done (804e159) |
| TD-009 | 37 | tools/automatch.py (`sh` call sites) | Only `--tu` is shell-quoted; other calls interpolate paths. Use list args or `shlex.quote` everywhere. | Review 2026-10-27 automatch | Suggestion | Security | Low: paths are repo-generated today | XS | done (16efe86) |
| TD-026 | 38 | port/shims/host_tex.c (`flCreateTextureFromMemory`) | Copy length `pitch*height` is not checked against `t->size`, and the buffer address is not NULL-checked. | Review 2026-10-27 port/shims/ | Suggestion | Reliability | Low | XS | done (9eec02f) |
| TD-025 | 39 | port/shims/host_file.c (`ADXF_ReadNw`) | `pos` moves forward past EOF, `fseek` is unchecked, and a read past EOF reports READEND (CRI behaviour UNVERIFIED). | Review 2026-10-27 port/shims/ | Suggestion | Correctness | Low | XS | done (12c5624) |
| TD-028 | 40 | port/shims/host_mem.c, host_snd.c (`ADXT_StartAfs`) | Negative size and align-0 edge cases, a stale comment on `flReleaseFrame`, and a misleading ADXT error message. | Review 2026-10-27 port/shims/ | Nitpick | Best practice | Low | XS | done (8cef91e) |
| TD-053 | 42 | tools/charset_calls.py:32 | `_combine` returns UNK when equal sums collapse in the set, losing resolvable values. Done: accept collapsed sums, reject only str+str pairs. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Correctness | Low: missing move labels | XS | done (e6f2d7f) |
| TD-054 | 43 | tools/framedata.py:180, tools/charset_calls.py:236 | ELF program-header parsing duplicated three times and re-parsed per read. Done: one shared helper. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Suggestion | Redundancy | Low: one place to fix ELF reads | XS | done (63c1086) |
| TD-045 | 44 | tools/match_supervisor.py:112 (`limit_reason`) | Any non-`allowed` rate_limit status, incl. warnings, stops the run. Document or list the blocking statuses. | Review 2026-10-27 tools/match_supervisor.py | Suggestion | Reliability | Low: intent explicit | XS | done (e61e6c6) |
| TD-057 | 45 | tools/charset_calls.py:15 | `block()` is dead code (superseded by `resolve_at`). Done: removed. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Nitpick | Maintainability | Low: less code to read | XS | done (dbb13a6) |
| TD-059 | 47 | tools/framedata.py:267 | No CLI validation (IndexError/ValueError on bad input); `CODE_DRIVEN` built even for kyo-paths. Done: argparse or usage message. | Review 2026-10-27 tools/framedata.py tools/charset_calls.py | Nitpick | Best practice | Low: clearer errors | XS | done (dbb13a6) |
| TD-066 | 48 | tools/vudis.py (`elf_read`), tools/recomp_cfg.py | No segment-end check in elf_read; recomp_cfg crashes on missing stubs array and skips uppercase-hex mmio keys. | Review 2026-10-27 asset/RE tools | Suggestion | Correctness | Low: clearer failures | XS | done (8c0cf79) |
| TD-068 | 49 | tools/tex.py (`tim2_pictures`) | IndexError on short CLUT (clut_n < 16/256); pad like `tim2_thd`. | Review 2026-10-27 asset/RE tools | Suggestion | Correctness | Low: rare textures | XS | done (ef23f85) |
| TD-069 | 50 | tools/ee_interp.py (`step`) | beq/bne compare raw values mixing 128-bit and 64-bit masks; compare low 64 bits. | Review 2026-10-27 asset/RE tools | Suggestion | Correctness | Low: only after dsll32/dsra32 | XS | done (70c8585) |
| TD-071 | 51 | tools/plw_fields.py, tools/gen_struct.py | COMPAT u16/s16 claim wrong for reads; fn-ptr cast splits on first `->`; gen_struct doesn't reject `*/` in comments. | Review 2026-10-27 asset/RE tools | Suggestion | Reliability | Low: fewer wasted ninja runs / broken headers | XS | done (4ae402c) |
| TD-073 | 52 | tools/gen_struct.py, ee_interp.py, ss.py, recomp_build.py, vudis.py, tex.py | Import-time side effects (main(), ELF load); magic numbers (518, 0x1450e0); stale PIC docstring (0x60 vs 0x68); unused vars/imports. | Review 2026-10-27 asset/RE tools | Nitpick | Best practice | Low | XS | done (b4637f6) |
| TD-082 | 53 | tools/cmpfn.py, tools/tucmp.py | Hard-coded wibo-macos; mwcc.sh selects by OS. Share the selection. | Review 2026-10-27 tools/* helpers | Suggestion | Best practice | Low: Linux runs | XS | done (2fe27bd) |
| TD-084 | 55 | tools/fix_call_args.py, tools/fix_uninit_args.py | Output file holds last variant, not best/original, when no improvement; uninit loop breaks before scoring. | Review 2026-10-27 tools/* helpers | Suggestion | Data integrity | Low: session-era scripts | XS | done (5dc491d; uninit already scores before MATCH break) |
| TD-085 | 56 | tools/ghidra.sh | Pipeline hides analyzeHeadless exit status (sh has no pipefail). Capture output, check status. | Review 2026-10-27 tools/* helpers | Suggestion | Reliability | Low: Ghidra errors visible | XS | done (2fe27bd; ghidra run not exercised here, UNVERIFIED) |
| TD-037 | 57 | tools/find_files.py | Dead `bad`/"backwards" output and unused `e` loop; relocs read twice; magic 0x2F1F80; hand-rolled argv (flag-first, `--dump` IndexError). Clean up / argparse. | Review 2026-10-27 tools/recomp_closure.py tools/find_files.py | Nitpick | Maintainability | Low: readability | XS | done (0f608e6) |
| TD-038 | 58 | tools/match_supervisor.py:232 (`command` claude) | `Bash(MATCH_SCRATCH=*)` allows any env-prefixed command; `Bash(cp:*)` can overwrite src/tools/CONTEXT; Edit denies don't cover Bash. Allow exact tucmp form only, limit cp to scratch. | Review 2026-10-27 tools/match_supervisor.py | Critical | Security | High: unattended workers can't damage shared tooling | S | done (67e3678; CLI permission rules tested, no live worker run) |
| TD-039 | 59 | tools/match_supervisor.py:237 (`command` codex), `inputs_dirty` | Codex runs workspace-write on ROOT; the post-round check misses tools/matching.py, check_commit.sh, .githooks, CONTEXT.md. Restrict cwd or check the whole tree. | Review 2026-10-27 tools/match_supervisor.py | Warning | Security | High: catches worker writes before they are run | S | done (2879e49) |
| TD-013 | 60 | tools/matching.py (`run_task`) | Worker failures outside IndexError/OSError/JSONDecodeError (KeyError on manifest, Ctrl-C, token mismatch) leave the task `running`, which blocks all `integrate`. Catch BaseException, mark `blocked` if the token still matches, re-raise. | Review 2026-10-27 tools/matching.py | Warning | Reliability | High: one bad run can't block the queue | S | done (3c5d009) |
| TD-003 | 61 | tools/automatch.py (`cmd_retry_changed`), try/am/results.txt | Changed rows are removed from `results.txt` before re-scoring; a crash loses their old diff=N results. Keep old rows until replaced. | Review 2026-10-27 automatch | Warning | Data integrity | Med: no lost near-matches after a crash | S | done (4cbaa09) |
| TD-080 | 62 | tools/permute_splice.py | Non-atomic unlocked rewrite of try/am/results.txt; blank row IndexError; `defs()` misses fn-pointer params. | Review 2026-10-27 tools/* helpers | Warning | Data integrity | Med: results not lost/garbled | S | done (8d18b72; fn-pointer params already parse, verified) |
| TD-014 | 63 | tools/matching.py (`recover`, `heartbeat`) | `recover` resets a live `running` task; heartbeat is never read or refreshed. Require a stale heartbeat (or `--force`); store the worker PID. | Review 2026-10-27 tools/matching.py | Warning | Reliability | Med: no duplicate workers on one target | S | done (2329b68) |
| TD-021 | 64 | port/shims/host_snd.c (`port_pack_vag`) | Vagi table/entry offsets and `start` are not checked against `hs`/`bs`. A negative `max` or overread is possible, and the meaning of `idx == n` is unclear. Done: every offset is checked, and `start < stop <= bs`. | Review 2026-10-27 port/shims/ | Warning | Reliability | Med: a bad pack crashes the port | S | done (bc34b5e) |
| TD-024 | 65 | port/shims/host_clay.c (prim walk) | Prim walk is not limited to `pbytes`, and materials `>= 32` are dropped silently. Done: stop at the end of the block, and log large materials. | Review 2026-10-27 port/shims/ | Warning | Correctness | Med: wrong or missing textures, overread | S | done (542c1cb) |
| TD-062 | 66 | tools/ee_interp.py, afs.py, snd.py, tex.py | `assert` used for allow-list, bounds, step limit and format checks; `python -O` disables them. Raise explicit exceptions. | Review 2026-10-27 asset/RE tools | Warning | Reliability | Med: RE runs stay stub-gated | S | done (c268ee4) |
| TD-075 | 67 | tools/permute.py, tools/permute_batch.py | permute chdirs to MAIN (relative --draft, outputs, rmtree there); batch globs cwd → "none" from worktrees, concurrent clobber. Absolute paths, one root. Then run the permuter with cwd in try/ so its debug-mode `./debug_source.c` lands there (root copy is gitignored meanwhile). | Review 2026-10-27 tools/* helpers | Warning | Correctness | Med: no silent empty permute results | S | done (08d1224) |

## Details

(Optional `### TD-NNN` notes for items that need more than the table row.)
