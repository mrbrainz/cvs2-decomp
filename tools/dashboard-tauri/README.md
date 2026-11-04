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
`/`.

Routes (POST, JSON body 1..1,000,000 bytes, same-origin): `/api/backlog` (save), `/api/backlog/sync`, `/api/backlog/publish`, and
`/api/pipeline/plan|start|stop|integrate|seed`. The legacy `/api/local-run/*` and `/api/ladder/*` aliases answer 501 (the page uses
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

- `/api/pipeline/status`: `enabled`, `token`, `active`, `mode`, `reason`, `loop`, `integrating`, `integration_result` and
  `qwen.active|stopping|seed_reason` are live (R149). `rows`, `tiers`, `report`, `settings`, `runs` match Python (tested); not ported
  (UNVERIFIED, ticket R152): `pending`, `pending_all`, `needs_fix`, rows' `source`, `ladder_error`,
  `stale_code`, qwen `result`/`summary`/`history`.
- Error bodies for 400/404 are empty (Python sends an HTML error page); strict-JSON error text after
  `invalid JSON:` differs from Python's `json` messages (class and duplicate-key / constant texts match).
- Timestamps format like Python `isoformat()`; floats print via serde_json (shortest round-trip).
