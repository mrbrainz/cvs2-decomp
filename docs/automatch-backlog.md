# automatch.py tech-debt backlog

Source: review of tools/automatch.py (2026-10-27). XS items from that review are done
(commit "automatch: review XS fixes"); this file lists what is left. Sizes: XS < 1 h,
S ~ half a day, M ~ 1 day, L multi-day. Line numbers are approximate (post-fix file).

| # | Pri | Size | Item | Why / done when |
|---|---|---|---|---|
| 1 | High | S | `sh()` timeouts | wibo/MWCC can hang; `ninja`/`cmpfn` have no timeout, so `apply` or a `try` worker blocks forever. Add `timeout=` per call site (cmpfn ~60 s, ninja ~10 min), treat `TimeoutExpired` as compile/build failure. Done when a forced hang is recovered and the TU restored. |
| 2 | High | S | `retry-changed` false positives | `_changed_job` compares the saved draft with raw drafts, but `_score` saves after `_need_m2c_h` + `cast_repair`, and pair-variant drafts are never collected. Those functions re-score every run. Normalize both sides (or store a pre-repair hash next to the draft) and collect pair variants in drafts mode. Done when a second `--dry` right after a full retry reports ~0 changed. |
| 3 | Med | S | `results.txt` rewrite is not crash-safe | `cmd_retry_changed` drops changed rows before `cmd_try`; a crash loses their old diff=N results. Keep the old rows until the new result for that fn is written (or write via temp + `os.replace` after the retry). |
| 4 | Med | S | Nested `default_else_block` corrupts drafts | Splices mix offsets of `code` and the edited `out`; nested matches drop the inner edit and copy shifted text. Splice into `out` with recomputed offsets or one match per pass. Add a nested-if test. |
| 5 | Med | M | TU-local typedef detection gaps | `prototypes()` misses indented `} Foo;`, same-line close brace, `typedef struct Tag Foo;`; header filter `\bT\s*;` matches any same-named variable/field. Both bring back the s74-s85 "every draft is m2c" failure. Brace-aware scan + warn loudly when `context()`/m2c fails for most of a TU. |
| 6 | Med | S | Unit tests (`tools/test_automatch.py`) | None exist. Pure-function tests: `prototypes()` fixtures, `fixup`, `cast_repair`/`deref_int` with recorded MWCC errors, `default_else_block` nested, `ne_chain_switch`, `trim_call_args`, `_split_args`, `_score` output parsing. |
| 7 | Low | S | Variant de-duplication | ~55 variants built eagerly, identical strings compiled repeatedly; `pair_variants` `seen` ignores first-pass strings. One `seen` set across both loops saves MWCC runs. Verify: same results on a sample TU, fewer cmpfn calls. |
| 8 | Low | S | Score in `WORK/`, copy only the best | `_score` overwrites `try/am/<fn>.c` per variant; an interrupted run leaves the last variant, not the best, and a concurrent `apply` can read a half-scored draft. |
| 9 | Low | XS | Shell quoting everywhere | Only `--tu` is quoted now; other `sh(f"...")` calls interpolate repo-relative paths (safe today). Switch `sh` to list args / `shlex.quote` at each site. |
| 10 | Low | S | One size-map constant | `{"s8": 1, ...}` repeated (fixup x2, learn_fields, global_view, scalar_table); variants differ (f32 present or not). Unify without changing which types each site accepts. Output-identical check on a sample TU. |
| 11 | Low | S | File I/O hygiene | `open().read()/write()` without `with`, non-atomic writes of shared files (PLW.txt, src/*.c, c_data.txt). Helper `_write(path, text)` via temp + `os.replace`. |
| 12 | Low | M | Split the module | 1,850 lines: context/m2c, fixups, ~50 variants, scoring, apply. Move variants to `tools/automatch_variants.py` with a registry list (one place instead of the long line in `try_one`). Output-identical check required. |
