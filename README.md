# cvs2-decomp
Personal study decompilation of Capcom vs. SNK 2 (PS2, NTSC-U SLUS-20246 v1.01). No game data is included; supply your own disc.

## Setup
1. Extract your disc to `disc/` (`7z x -odisc <your.iso>`); `disc/SLUS_202.46` must match the sha1 in `config/cvs2.yaml`.
2. Put the MW PS2 compiler (mwcps2-2.4-001213) in `tools/compilers/mwcps2-2.4-001213/` and wibo in `tools/bin/`.
3. `python3 -m venv .venv && .venv/bin/pip install -r requirements.txt`
4. `sh tools/setup_vendor.sh` (clones m2c and decomp-permuter at pinned commits; applies `tools/m2c-call-clobbers.patch`)
5. `.venv/bin/splat split config/cvs2.yaml`

## Matching dashboard

Double-click **Matching Dashboard.command**: opens the native app (`tools/dashboard-tauri`, build once with `cargo tauri build --bundles app`)
or falls back to the Python server. Shows progress, queue and runs; its Pipeline tab starts matching runs and integrates matches.
Guide: docs/matching-dashboard.md. Matching workflow: docs/parallel-matching.md. All matching state is the local SQLite store
`try/matching/matching.db`.

See CONTEXT.md and NOTES.md.
