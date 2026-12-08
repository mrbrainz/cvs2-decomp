# CVS2 dashboard: Tauri v2 workspace and native Rust backend (R148 reads, R149 run control and backlog writes)

No Node or bundler. `frontendDist` is `docs/`; the unmodified `docs/matching-dashboard.html` and
`docs/backlogs.html` run in two ways from one router (`core/src/server.rs`):

- **Tauri window** (`app/`): the window loads the custom `cvs2://localhost/` origin (Windows/Android:
  `http://cvs2.localhost/`); every request is answered in-process, no listener.
- **Loopback HTTP** (`core` binary `cvs2-dashboard`): `127.0.0.1` only, Host/Origin checks as in
  `tools/match_dashboard.py`.

```bash
cargo run --manifest-path tools/dashboard-tauri/Cargo.toml -p cvs2-dashboard-app      # window
cargo run --manifest-path tools/dashboard-tauri/Cargo.toml -p cvs2-dashboard-core --bin cvs2-dashboard -- --port 8766
cargo test --manifest-path tools/dashboard-tauri/Cargo.toml                            # parity vs Python
```

Both take `--root DIR` / `CVS2_ROOT` (default: the checkout containing `CONTEXT.md`) and
`--project-json FILE` (Portable Contract 1.0 export; contract routes only).

Routes (GET): `/api/status`, `/api/target`, `/api/v1/snapshot`, `/api/v1/targets`,
`/api/pipeline/status`, `/api/pipeline/targets`, `/api/backlog`, `/api/backlog/status`, `/backlog/*`,
`/api/gallery/groups`, `/api/gallery/items`, `/gallery/` (docs/hd-gallery.html), `/gallery/orig/*`, `/gallery/hd/*` and `/gallery/cand/*`
(PNGs below `assets/`, `assets/hd/pack/` and `assets/hd/candidates/` only; `core/src/gallery.rs`, P127/P134, app only: the Python server has no gallery),, `/`.
`/api/gallery/items` attaches HD pipeline candidates read from the coordinator's loopback `GET /api/candidates` (`CVS2_HD_COORD`,
default `127.0.0.1:8765`, loopback only, `off` disables).

Routes (POST, JSON body 1..1,000,000 bytes, same-origin): `/api/gallery/review` (validated, forwarded to the coordinator's
loopback `POST /api/review`; the app never writes coord.db), `/api/gallery/regenerate` (P139: `{key | group, reason, note?,
recipe?, dry_run?}`, validated, forwarded to the coordinator's loopback `POST /api/regenerate`), `/api/gallery/calibrate|policy|autoapprove` (P137
automatic-approval panel: only each action's fields, checked, forwarded to the coordinator's loopback `/api/calibrate|policy|autoapprove`;
the panel reads `GET /api/gallery/automation`, forwarded from `GET /api/automation`, 503 when the coordinator is off),
`/api/gallery/reopen` (`{candidate}`) and `/api/gallery/retry` (`{key, recipe?, note?}`), checked and forwarded to the coordinator's
loopback `POST /api/reopen|retry`, `/api/gallery/unapprove` (`{candidate, reason, note?, requeue?}`, checked, forwarded to the coordinator's loopback `POST /api/unapprove`;
the cached index re-checks the removed and restored pack files), `/api/gallery/processes` (`{action: start|stop, what: all|coord|main|mini, local?}`: runs tools/hd_pipeline.sh in the background, the
Mini through `hd_pipeline.sh terminal ...`; needs run control; `GET` gives the cached `status --json`, the coordinator's worker contacts
and the running or last action; src/hdpipe.rs), `/api/backlog` (save), `/api/backlog/sync`, `/api/backlog/publish`, and
`/api/pipeline/plan|start|stop|integrate|seed`. `/api/workbench` (R162, `tools/match_workbench.py`) and `/api/structs` (R165, `tools/match_structs.py`) return C, assembly or struct data, so they always need the token; so does `/api/runtime` (R164, src/runtime.rs: PCSX2 DebugServer and PINE, `CVS2_DEBUGSERVER_PORT` / `CVS2_PINE_SOCKET` for tests). The legacy `/api/local-run/*` and `/api/ladder/*` aliases answer 501 (the page uses
`/api/pipeline/*`). Run control is off unless started with `--allow-local-run` (or `CVS2_ALLOW_LOCAL_RUN=1`; the Tauri app reads the
environment variable); `--local-row-owner NAME` / `CVS2_LOCAL_ROW_OWNER` is the Matching row owner the launcher acts for.

## Run control and backlog writes (R149)

- `core/src/control.rs`: per-process token (OS randomness, constant-time compare), spend confirmation, Matching-row ownership,
  `try/matching/pipeline.lock` (OS file lock; the qwen daemon inherits the descriptor so it survives a dashboard restart), child
  process groups (POSIX `process_group(0)` + SIGINT to the group; Windows `CREATE_NEW_PROCESS_GROUP` + `taskkill /T`, UNVERIFIED),
  run records in matching.db, the timed LLM loop, and re-adoption of a live daemon on start.
- `helpers/control_helper.py`: *which* targets a run takes (same functions as the Python dashboard); Rust never guesses them.
- `core/src/backlog.rs`: byte-identical port of `tools/backlog.mjs` save/sync plus path-limited commit and push (tests diff it against Node).
- Not ported: legacy try/runs manifest scan for running ladders (only `runs` rows), Windows Job Objects, status detail owned by R152.

Reads `try/matching/matching.db` (SQLite `mode=ro`, WAL), `build/SLUS_202.46.elf`,
`config/cvs2.yaml`, `src/*.c`, `docs/hand-matches.json`, `config/symbol_addrs.txt`, `git log`.

## Packaging (R151)

`cd app && cargo tauri icon icon-source.svg && cargo tauri build --bundles app` (needs `cargo install tauri-cli`). One window per session
(single-instance plugin), window size remembered (window-state). Flags: `--root`, `--project-json`, `--allow-local-run`, `--local-row-owner`.
CI: `.github/workflows/dashboard-tauri.yml`. Details: docs/matching-dashboard.md, "Native app".

## Parity tests

`core/tests/parity.rs` runs `golden.py` (Python reference with a frozen clock) and diffs field by field
(key order ignored, numbers within 5e-6): a synthetic fixture checkout (DB, ELF, YAML, sources, git
history), the live checkout (skipped when `try/matching/matching.db` or the ELF is missing), and the
contract validator (valid and mutated documents, strict JSON, R45 second-project export).

## Intentional differences from the Python server

- `/api/pipeline/status` (R149, R152): the whole payload is compared with Python in the parity tests (fixture and live checkout, run control
  off on both sides). Computed natively: `rows` (incl. `source` from git show/log), `tiers`, `report`, `settings`, `runs`, `pending`,
  `pending_all`, `needs_fix` (match_ladder_integrate.candidates: INCLUDE_ASM check, LIB/SDK skip, sha1 draft fingerprint), `ladder_error`,
  qwen `history`. Live-process fields (`enabled`, `token`, `active`, `mode`, `reason`, `loop`, `integrating`, `integration_result`,
  `qwen.active|stopping`) come from the controller. `qwen.summary` / `qwen.result` of a known run come from
  `helpers/control_helper.py qwen-summary` (match_local.funnel; cached 5 s; UNVERIFIED in the parity tests: no fixture has a run manifest).
  `stale_code` is always `[]`: the native server loads no tools/ modules, the helper reloads them on every call.
- Error bodies for 400/404 are empty (Python sends an HTML error page); strict-JSON error text after
  `invalid JSON:` differs from Python's `json` messages (class and duplicate-key / constant texts match).
- Timestamps format like Python `isoformat()`; floats print via serde_json (shortest round-trip).
