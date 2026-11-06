# Twin / look-alike report (roadmap R25)

`python3 tools/match_twins.py report` (≈4 s) hashes every function in asm/nonmatchings
(≥4 instructions) at two levels: **exact** (opcodes + registers; symbols, labels, immediates
masked) and **shape** (registers masked too). `match_twins.py of TU/FN` lists matched twins.

## 2026-10-28 result (6,561 INCLUDE_ASM; 6,427 counted, the rest are <4 insns)

| level | groups | unmatched with a matched twin (insns) | all-unmatched groups (members) |
|---|---|---|---|
| exact | 960 | 88 (2,944) | 396 (1,483) |
| shape | 981 | 94 (3,048) | 410 (1,530) |

Largest groups: disableintc/Copy ×140 (4 insns), ef_zanzo_move00 ×93, cmd_abise_ck ×89,
pl00_sit_k00 ×70, pl00_nage ×64 (per-character move families).

Reading: only 88 functions are verify-only candidates today (matched C + symbol swap), but
1,483 unmatched functions sit in 396 all-unmatched exact groups, so matching one member
could unlock the rest. R03 follow-up: rank group representatives by group size.
Exact hash equality does not guarantee identical C (types, signedness of masked
immediates): every twin still goes through cmpfn + full-ELF (UNVERIFIED until a twin is
applied). Shape-only matches are bundle seeds, not candidates.
