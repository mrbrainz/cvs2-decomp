# cvs2-decomp
Personal study decompilation of Capcom vs. SNK 2 (PS2, NTSC-U SLUS-20246 v1.01). No game data is included; supply your own disc.

## Setup
1. Extract your disc to `disc/` (`7z x -odisc <your.iso>`); `disc/SLUS_202.46` must match the sha1 in `config/cvs2.yaml`.
2. Put the MW PS2 compiler (mwcps2-2.4-001213) in `tools/compilers/mwcps2-2.4-001213/` and wibo in `tools/bin/`.
3. `python3 -m venv .venv && .venv/bin/pip install -r requirements.txt`
4. `.venv/bin/splat split config/cvs2.yaml`

Progress dashboard: double-click **Matching Dashboard.command** (read-only, local; guide: docs/matching-dashboard.md).

See CONTEXT.md and NOTES.md.
