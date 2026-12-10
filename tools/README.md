# tools/ index

Flat by design: scripts import each other by bare module name (`import xplat`), and tests and docs cite `tools/<name>.py`. Domains below match the CONTEXT.md ownership rows. Tests sit next to their module as `test_<name>.py`.

| Domain | Files |
|---|---|
| Build / gate | `setup_vendor.sh`, `check.py`, `check_commit.sh`, `coverage.py`, `coverage_baseline.json`, `mwcc.sh`, `mwcc_guard.py`, `mwcc_seeded.py` (D27 seeded multi-file compile for TUs after set_136DB0), `ghidra.sh`, `candidates.py`, `library.py` (game vs library: the one reader of `config/library_tus.txt`) |
| Matching core | `matching.py`, `match_db.py`, `match_runs.py`, `match_results.py`, `match_baseline.py`, `match_phase.py`, `match_classify.py`, `match_family.py`, `match_route.py`, `match_setup.py`, `match_normalize.py`, `match_progress.py`, `objdiff_report.py` (D52: the same counts as an objdiff report, `build/report.json`), `match_callee_order.py` (callee-first leaves, R178), `hand_matches.py` |
| Matching runners | `match_daemon.py`, `match_supervisor.py`, `match_worker.py`, `match_bundle.py`, `match_ladder*.py`, `match_queue_integrate.py`, `match_local*.py`, `match_repair.py`, `match_gate_fix.py`, `match_twin*.py`, `match_telemetry.py`, `match_mcp.py`, `match_autopilot.py` (R187), `match_digest.py` (R188), `draft_gate.py` (R186), `diff_causes.py` (CPU-only diff-cause report), `match_tu_repair.py` (R197 TU-context draft repair; `redraft` R203 m2c with TU context), `match_permute_db.py` (R212 permuter from the matching.db best draft, TU-context scoring) |
| Matching LLM benches | `match_api_bench.py`, `match_codex_bench.py`, `match_openai_api.py`, `match_request_*.py` |
| Automatch / compare | `automatch*.py`, `cmpfn.py`, `tucmp.py`, `permute*.py`, `permute/`, `failfix.py`, `fix_*.py`, `call_clobbers.py`, `strip_c_data.py`, `name_c_data.py`, `m2c_byteidx.py`, `m2c-call-clobbers.patch`, `lui_check.py`, `dis_o.py`, `elf_syms.py`, `ctx2_snapshot.py` |
| Struct / symbols | `plw_fields.py`, `plw_type.py`, `gen_struct.py`, `symbol_addrs.py` |
| Scratch / cleanup | `scratch_*.py`, `matching_survey.py`, `atomic_write.py`, `xplat.py` (shared locks and process control) |
| Dashboard | `match_dashboard*.py`, `match_workbench.py`, `match_structs.py`, `dashboard-tauri/` (PCSX2 runtime view: `core/src/runtime.rs`, page test `test_match_runtime.py`) |
| Backlog | `backlog.mjs`, `test_backlog.mjs`, `readme_progress.mjs` (README progress block, pre/post-commit hooks), `test_readme_progress.mjs` |
| Frame data | `framedata.py` (CLI; layers `fd_disc.py`, `fd_labels.py`, `fd_timing.py`, `fd_export.py`, D55), `framedata_diff.py`, `framedata_measure.py` (D64: every exported move on the native harness, `make -C port fdmeasure`), `fd_harness_timing.py` (D75: `export --harness`, chained moves take the measured timing), `framedata_shells.py` (D85: which projectile each move throws and when, on the native harness; writes `framedata_shells.json`, read by the export), `charset_calls.py` |
| Asset tools | `afs.py`, `melt.py`, `tex.py`, `snd.py`, `clay.py`, `ss.py`, `em_dump.py`, `vudis.py`, `ee_interp.py`, `hd_catalogue.py` (P113 HD art catalogue, keys and usage classes), `hd_scroll.py` (its table of disp_flags 0x4000 texture scrollers, P221), `hd_build_pack.py` (P125: an HD pack from a recipe pack and your disc), `hd_coord.py`, `hd_worker.py`, `hd_post.py`, `hd_recipes.py` + `hd_recipes/`, `hd_pipeline.sh` (start/stop/status of the coordinator and both Macs' workers) (P132 HD pipeline, docs/hd-pipeline.md; worker runs under the ComfyUI venv python; HD art gallery: dashboard app `/gallery/`, docs/hd-art-gallery.md) |
| Runtime RE | `pcsx2dbg.py`, `pine.py`, `pcsx2_frames.py`, `pcsx2_timeline.py` (inject inputs, per-frame move timeline), `pcsx2-debugserver/` |
| Library GCC trials (not built) | `libmatch/` (ee-gcc compare tools + ADX/SCE/libgcc matched C, see its README), `test_libmatch.py` |
| Fixtures | `flagtests/` |
| Vendored (gitignored clones; pins and patch in `setup_vendor.sh`) | `m2c/`, `decomp-permuter/`; submodule `mwccgap/`; local installs `compilers/`, `bin/` |

Rules for new tools:
- Reusable and used twice → here, with a `test_<name>.py` and an ownership-row entry. Otherwise `try/scratch/<topic>/`.
- Use `xplat.py` for locks and process control, `atomic_write.py` for state files.
- Files go under `tools/<domain-dir>/` only with `sys.path` set up for the shared modules; do not move existing flat files without fixing every importer and `git grep` hit.

Pilot (2026-11-06, frame data, not moved; D55 2026-12-02 split it into flat `fd_*.py` layers instead, with `framedata.py` re-exporting them): `framedata.py` is loaded by 25 scratch scripts via `runpy.run_path('tools/framedata.py')` or `import framedata`, cites its own path in its cache key, and does `sys.path.insert(0, "tools")` for `charset_calls`/`symbol_addrs`. A move needs wrapper stubs at the old paths plus edits in docs/mechanics.md and docs/chardata.md; the gain is three files in a folder.
