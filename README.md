# cvs2-decomp
Personal study decompilation of Capcom vs. SNK 2 (PS2, NTSC-U SLUS-20246 v1.01). No game data is included; supply your own disc.

[![Port CI](https://github.com/mrbrainz/cvs2-decomp/actions/workflows/port-ci.yml/badge.svg)](https://github.com/mrbrainz/cvs2-decomp/actions/workflows/port-ci.yml) [![Dashboard](https://github.com/mrbrainz/cvs2-decomp/actions/workflows/dashboard-tauri.yml/badge.svg)](https://github.com/mrbrainz/cvs2-decomp/actions/workflows/dashboard-tauri.yml)

All of the game's own code is matched: it compiles from C to a byte-identical executable. Library and SDK code mostly
stays assembly. Open work is on the board, docs/backlogs.html.

## Setup

Follow [CONTRIBUTING](.github/CONTRIBUTING.md): your own disc and compiler, then `configure.py` and `ninja`, ending in
`OK: byte-identical`. It also covers picking a ticket and sending a change.

For new matching work, `sh tools/setup_vendor.sh` also fetches m2c and decomp-permuter at pinned commits and applies
`tools/m2c-call-clobbers.patch`.

## Matching dashboard

Double-click **Matching Dashboard.command**: opens the native app (`tools/dashboard-tauri`, build once with `cargo tauri build --bundles app`)
or falls back to the Python server. Shows progress, queue and runs; its Pipeline tab starts matching runs and integrates matches.
Guide: docs/matching-dashboard.md. Matching workflow: docs/parallel-matching.md. All matching state is the local SQLite store
`try/matching/matching.db`.

`python3 tools/objdiff_report.py` writes the match progress, split into game and library code, as an
[objdiff](https://github.com/encounter/objdiff) report (`build/report.json`, after `ninja`).

See CONTEXT.md and NOTES.md.

## Scope and licence

This is a fan research project for study, preservation and interoperability. It is not affiliated with or endorsed by
Capcom or SNK; Capcom vs. SNK 2 and its characters, names and assets belong to their owners.

- **Not distributed here:** the disc image, the game executable, extracted assets, disassembly, or anything else
  byte-derived from the disc. The pre-commit hook (`tools/check_commit.sh`) refuses such files. You build only from
  your own copy of the game.
- **Licensed MIT:** this project's own work: tools, tests, build scripts, docs, headers and the port host code. See
  [LICENSE](LICENSE).
- **Not licensed by us:** the reconstructed game C in `src/`. It is a reconstruction of the original program, which we
  do not own, so we grant no rights to it. Third-party files and submodules keep their own licences (listed in LICENSE).
