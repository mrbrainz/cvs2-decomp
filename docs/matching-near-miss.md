# Near-miss drafts by cause (R64, s97, 2026-10-29)

Input: try/matching/queue.json, every non-integrated task with `result: diff=N`
(53 tasks). Each draft (manifest `draft_path`) was recompiled with tools/cmpfn.py
`-v` against the current asm. Scripts and raw diffs: try/s97_r64/{collect,classify}.py,
diffs.json (gitignored scratch). Tags are heuristic (one draft can carry several); the
groups below were checked by reading the diffs.

## Scope

- 15 of 53 are SDK/CRI library TUs (svm, srd, lf, request, adns, dtr, d, lobby): out
  of scope under the "libraries stay asm" decision (CONTEXT Open decisions). They should
  not be queued.
- 38 are game code. None match on recompile (drafts still have their recorded diffs).

## Groups (game code)

| Group | Members | Diff shape | Note |
|---|---|---|---|
| Twin families | efct03/04/07 `_mov`, `_int`, `_char_set` (8) | regalloc / load-order swaps (e.g. efct04_mov loads 0x44 before 0x3C) | fix one, port to its twins |
| Dead arg move | em_184520 es/if/sw `_read7` (3, diff=1) | target has an extra `paddub v0,a0,zero` (dead copy of arg0) at entry | `PLW *w = wk;`, `return arg0`, unused local: all fail (try/s97_r64/v) |
| Extra `return 0` path | pl00 cmd_fire_hadou_ck, cmd_syoryu_ck, pl0a cmd_warp_CL_ck (3) | draft adds `b / lq ra / paddub v0,zero,zero`; target has a `nop` | draft has an explicit `return 0` the target folds; same family |
| Unneeded saved reg | cs_2DACE0 CS_PauseMove072/082 (2) | draft keeps wk in s0 (32-byte frame); target uses t5 (16-byte) | draft has a call or a live range across a call that target lacks |
| Bool/compare idiom | ratio_sel_team_check, ratio_sel_pl_check, hr_scr_ok_check, pl01_sp30, sw_read0 | `sltiu/xori` vs `sltu`, `movz` vs `movn` | `!= 0` vs `== 0`-negation form |
| Single-reg swap | ge/restore_groove_work2, others | v1↔v0 only | permuter candidates (R68) |

Bucket counts from the heuristic classifier (overlapping): control-flow/epilogue 18,
extra/missing instrs 17, width/sign-extension 14, move idiom 13, stack frame/spill 12,
bool/compare 4.

## Result

No single R63-sized systemic fix stands out. The best returns are the three
same-shape families (efct twins 8, `_read7` 3, `cmd_*_ck` 3), where one fix carries over
to the others. Follow-ups: R70–R72; small swaps go to R68 (permuter).

## R70 resolution (s101, 2026-10-29)

All eight effect-family drafts integrated with full executable byte equality.
Five position-copy routines matched after replacing separate scalar copies with
an assignment between function-local structs containing three floats. This gives
MWCC the required `lwc1 f2/f1/f0` and `swc1 f2/f1/f0` ordering at offsets
0x3C/0x40/0x44; declaration and statement permutations alone did not suffice.
Verified entries: efct03_mov 0x17AEF0, efct04_int 0x17B130,
efct04_mov 0x17B1D0, efct07_int 0x17B440, efct07_mov 0x17B4E0.
This is a matching source form, not evidence that all PLW position fields have
float semantics; shared headers were unchanged.

The character-set routines match with
`wk->unk_022 == (temp_v1 = temp_a3->frame->eff_no)` instead of two
separate temporary assignments. The expression yields the required effect-number
lifetime in v1 and current-byte load in a2. Verified entries: efct03_char_set
0x17AF80, efct04_char_set 0x17B260, efct07_char_set 0x17B570.
Commits a329f21 (+5) and 5a0c34c (+3); evidence try/s101_r70/.

## R72 resolution (s102, 2026-10-29)

All three command-check drafts matched and integrated: cmd_syoryu_ck
0x1C3AD0, cmd_fire_hadou_ck 0x1C3B60, cmd_warp_CL_ck 0x1E2C30.
Removing the inner failure `return 0;` immediately before `} return 0;`
lets MWCC share the failure epilogue and removes the five-line normalized diff.
The early button-check failure in cmd_warp_CL_ck stays intact.
Existing automatch `drop_dup_ret` already supplies this rewrite; no new transform
was needed. Command-shape regression tests cover success returns, the separate
early guard, idempotence, and non-equivalent tails. All 17 automatch tests pass.
A survey of submitted non-MATCH `cmd_*` drafts found only these three with this
shape. Full-TU rescoring, executable byte equality and coverage passed; integrated
in 2326830 (+3). Scratch evidence: try/s102_r72/. No CLI model calls were used.

## R71 resolution (s103, 2026-10-29)

All three wrappers matched after reconstructing their static callee, rather than
trying to emit a dead argument copy in isolation. a0_work_calc at 0x185000
never writes v0. A static definition visible in the TU lets MWCC preserve the
wrapper's incoming PLW pointer in v0 across this call. es_read7 (0x189E30),
if_read7 (0x187FD0), and sw_read7 (0x189790) therefore pass their original pointer
to the read-sub helper; the earlier drafts incorrectly modeled a0_work_calc as
returning that pointer.

The helper also matches: a0_cnt has an unsigned-16-bit view (target lhu loads),
adds n, then derives a0_cnt2 and a0_rem with division/remainder by two. Its only
other C use in this TU clears it to zero. Correcting the static prototype to
`void a0_work_calc(s32)` removes prior pointer casts on integer constants.
All four replacements together passed full executable byte equality, including
previously matched callers. External helper definition in scratch spills the
pointer to s0; static definition yields the exact v0 copy. Commit 52d8178 (+4);
evidence try/s103_r71/. This compiler linkage form is verified by matching, not
proof of the original source spelling.

## R65 target accounting (s103, 2026-10-29)

The original try/s86_twins_run.txt contains 85 unique targets. The 79-entry
try/s87_twins_resume.txt omits the six already-integrated ad_item00/10/20/30/40/50
functions. Queue state and current INCLUDE_ASM presence agree for every target.
Disposition: 67 integrated; 15 submitted non-matches; one submitted provisional
MATCH (lobby/Acc_PubGraphHeader); two unattempted network-library targets
(tcpinitialize/TcpInitialize and TcpTerminate), outside current library scope.
The 15 non-matches include DnsDispose/DnsInitialize and the 13 retained game
misses listed in try/s101_twins_remaining.txt. Audit evidence:
try/s103_r71/r65_audit.json. No missing or duplicate original-list entries.

R65 closeout (s104, 2026-10-29): the user reaffirmed that libraries stay asm.
The retained Acc_PubGraphHeader candidate and four tcpinitialize targets were
explicitly excluded in the queue, with earlier results and evidence preserved.
Final disposition of the 85 original targets: 67 integrated, 13 parked game
non-matches, five library exclusions. No source changes or matching calls.

## R77 resolution (s105, 2026-10-29)

All 13 retained game-code twin drafts recompiled with their recorded scores,
then matched and integrated in 8a91bca. No CLI model calls were used.

Twelve command-check drafts called their input helper with only the command
buffer, discarded its result, and compared an uninitialized local. Restoring
`input_result = helper((PLW *)arg0, buffer)` with a returning two-argument
prototype removed the artificial saved register and extra stack frame. Two
PLW-pointer drafts also needed byte-offset arithmetic instead of scaled pointer
addition. These were source/prototype reconstruction errors, not hard register
allocation misses. Local declarations establish the matching caller ABI; shared
headers and the already-compiled helper definitions were not changed.

Verified command entries: pl1f cmd_reppa_ck 0x22E890 and cmd_yaotome_ck 0x22E7F0;
pl21 cmd_sp_syoryu_ck 0x233CA0; pl23 cmd_sp_ranbu_ck 0x2398C0;
pl2b cmd_sp_hadou_ck 0x253F60; pl2d cmd_reppa_ck 0x259DE0 and
cmd_sp_hadou_ck 0x259D30; pl2e cmd_gigpress_ck 0x25DE60 and
cmd_jheaven_ck 0x25DDC0; pl0d cmd_sp_hadou_ck 0x1EECB0;
pl1c com_sp_haou_ck 0x224890; pl25 cmd_sp_upper_ck 0x240E80.

pshl16_die 0x2A78D0 needed unsigned compound byte decrements at 0x1D6
(to retain lbu) and a function-local typed pointer view for constant zero stores
at 0x3AC (to avoid an extra address calculation). The comparison keeps the raw
field view. This local view does not establish wider struct semantics.

All 13 passed full-TU rescoring together, full executable byte equality and
coverage checks, with no rejected/skipped candidates. INCLUDE_ASM 6431 -> 6418.
Evidence: try/s105_r77/{baseline.json,fixed_scores.json,integrate.log} and drafts.
The original 85-target twin list now has 80 integrated targets and five library
exclusions; no parked game targets remain from that list.
