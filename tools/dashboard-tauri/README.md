# CVS2 dashboard: Tauri v2 workspace and native Rust read-only backend (R148)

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
`/`. All POST routes answer `501 {"code":"read-only"}` (writes are R149).

Reads only `try/matching/matching.db` (SQLite `mode=ro`, WAL), `build/SLUS_202.46.elf`,
`config/cvs2.yaml`, `src/*.c`, `docs/hand-matches.json`, `config/symbol_addrs.txt`, `git log`.

## Parity tests

`core/tests/parity.rs` runs `golden.py` (Python reference with a frozen clock) and diffs field by field
(key order ignored, numbers within 5e-6): a synthetic fixture checkout (DB, ELF, YAML, sources, git
history), the live checkout (skipped when `try/matching/matching.db` or the ELF is missing), and the
contract validator (valid and mutated documents, strict JSON, R45 second-project export).

## Intentional differences from the Python server

- `/api/pipeline/status`: `enabled=false`, `reason` says run control is unavailable, nothing is
  active. `rows`, `tiers`, `report`, `settings`, `runs` match Python (tested); not ported
  (UNVERIFIED, ticket R152): `pending`, `pending_all`, `needs_fix`, rows' `source`, `ladder_error`,
  `stale_code`, qwen `result`/`summary`/`history`.
- Error bodies for 400/404 are empty (Python sends an HTML error page); strict-JSON error text after
  `invalid JSON:` differs from Python's `json` messages (class and duplicate-key / constant texts match).
- Timestamps format like Python `isoformat()`; floats print via serde_json (shortest round-trip).
