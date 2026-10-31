# CONTEXT.md — rules + current state (all tools/agents)

Keep this file short: rules and current state only. Recent handoffs and history index: docs/HISTORY.md; older detail: dated docs/archive/history-*.md (read only when relevant). Findings: NOTES.md / docs/.

## Start
Progress dashboard: double-click `Matching Dashboard.command` (guide docs/matching-dashboard.md).
1. Read the area doc you need: NOTES.md (build/compiler/splat/automatch), docs/mechanics.md, docs/chardata.md, docs/assets.md, port/README.md + FLIB.md + READINESS.md, docs/TECH_DEBT.md.
2. Claim an **Ownership** row before editing. 3. Pass **Verify**. 4. Append a **Handoff** to docs/HISTORY.md; update Status.

Local-only (gitignored): `disc/`, `asm/`, `build/`, `assets/`, `tools/compilers/`. Missing → you cannot build: say so, don't guess.

## Project
Study decomp of **Capcom vs. SNK 2 (PS2, SLUS-20246)** from the user's disc. Aims: game-logic RE; 1:1 matching decomp; native port (port/). Host macOS arm64; MWCC via wibo (`tools/mwcc.sh`); x86 extras via Docker amd64 (colima).

## Status (≤5 lines; update each session)
- Match: byte-identical build; game code **7,737 of 11,981 matched (64.58%, 4,244 INCLUDE_ASM)**, libraries 1,890 INCLUDE_ASM kept asm, whole tree 6,138 INCLUDE_ASM (`python3 tools/match_progress.py`; old "of 11,889" denominator UNVERIFIED, dropped). Hand matches docs/hand-matches.json (`tools/hand_matches.py set`; STATUS.md generated); bulk tools/automatch.py; bounded daemon start/stop/budgets docs/parallel-matching.md; interactive workers/setup docs/matching-worker.md.
- RE: D07 natural intro exit traced (Ryu 0x1C2BCC, training 0x2726D4; harness follow-up pending); super freeze = W+0x1A4 (50 calls), W+0x141 throw/shell invuln, opp+0x14D P1 hitstop; executed traces s74–s84 (docs/mechanics.md, HISTORY). Frame data: `tools/framedata.py export --json` (2,804 moves).
- Port: static recomp boots to groove/char/ratio select (s84r4, READINESS 7.6); render unchecked; slice tests 10,312/10,312; no full frame.
- Port 3D: dequeue 0x123CEC→0x123CF0 verified (s83c); insertion semantics UNVERIFIED (FLIB).
- Roadmap: docs/matching-roadmap.js (board: docs/backlogs.html); R01–R06 done (attempt log, classifier, value seed, bundle, C-only loop, Claude backend); R07 Codex, R08 daemon `run` (first auto match d5d5691), R25 twins, R16 stop conditions done; R20 batching done; R09 tier 0 done (hit 0/10 on dry run); R65/R77 twin sweep complete: 80/85 integrated, 5 library exclusions; R10 opt-in cheap tier + report done (s90; pilot declined); R11 strong/parking, R12 lessons, R13 backend pool done offline (s90b); R14 opt-in serial cross-vendor retry done offline (s90c); R15 router built offline (s92; tools/match_route.py, run --learned-routes), awaits approved multi-model attempt data; R18 OpenAI per-call dispatch cap done offline (s90e; unknown Codex costs block capped calls); R19 automatic run handoff done offline (s90f; HISTORY append requires claimed Docs owner); R22 MCP server done (s90g implementation; s90h isolated real Claude/Codex CLI acceptance passed with fake scorer; R23 setup done offline (s90i; preview/default, explicit --apply; no persistent registration installed)); R17 Claude 5-hour gate done offline (s91; run --usage-cmd, usage source UNVERIFIED). R21 opt-in family prompt context + comparison report done (s90j/s90k); approved seeded real-model/compiler benchmark compared tokens/match, no production integration.
- Last updated 2026-10-30 (R102 done: CPU-first ladder tools/match_ladder.py + dashboard grid; approved Codex 20-call run +3, 6138 -> 6135; R101: 178 exact-twin repairs integrated, CPU only, 6316 -> 6138, R101 done; svm reclassified library (CRI, stays asm); opt-in daemon --twin-repair; R100 done: 14 stuck command-check twins fixed by twin-shape transfer, 6330 -> 6316; approved twin batch 4: 40 calls +18, 6348 -> 6330; R100 added for 5/19-diff command-check twins; approved twin batch 3: Codex Terra/low 39 calls +18, 6366 -> 6348; approved twin batch 2: Codex Terra/low 40 calls +18, two in-TU fixes +2, 6386 -> 6366; R73/R76/R98 done; R66 done: approved twin-family campaign, Codex Terra/low 39 calls +20, Opus 5.5 low 16 calls $0.74 +1, 6407 -> 6386; R68 permuter on 226 near misses running; R67 done: +21 PLW fields with evidence over two batches; batch 2 re-score recovered pl1d_sp01/sp93/sp95 and first_makedisp, 6411 -> 6407; R93-R95 opt-in Qwen edit mode, retry diversification and trimmed PLW evidence gave 0 Qwen matches; R92 done: model/CPU/final progress and actual paired dispatch caps/deadlines, legacy unknowns explicit, offline historical report regenerated; 31 raw artifacts unchanged, 26 tests, no calls/game edits, 6411 unchanged; approved Qwen pair complete: baseline 8 calls/115 s vs smart 4/58 s, 0 exact/model improvements both, same CPU-only pl00_sp53 2 -> 1; 12/16 calls used, scratch-only, 6411 unchanged; report limitations R92, smart stays opt-in; R90/R91 done offline: opt-in one-click smart seed/context/retry/repair pipeline, durable session-scoped yield/history and frozen paired harness; 188 tests + fake-browser pipeline, no inference/production queue or game edits, live comparison unrun, 6411 unchanged; R89 done: deferred CPU repair uses retained best, preserves nonzero improvements, directed variants and evidence-gated ABI zeros; shared-run/target/variant caps and stop cleanup, 124 tests, scratch known-fix replay MATCH, no inference or game edits, 6411 unchanged; dashboard Qwen button now defaults to R88 progress retries, baseline selectable; R88 done: opt-in local --retry-policy progress, duplicate-C stop, fingerprint parking, 83 daemon tests, no calls, 6411 unchanged; R87 done: opt-in rich ABI/type/family prompt context, complete evidence budgets and per-call provenance; 141 tests and compiler-only acceptance pass, no model calls, 6411 unchanged; R86 done: frozen Qwen session baseline tools/match_baseline.py reproduces 100/199/1, 60 duplicate-C calls, no live calls, 6411 unchanged; pl1d_sp02/sp42 compiler-only Qwen finish +2, 6414 -> 6412; supplied-draft worker retention fixed, TU/full-byte/coverage gates pass; Now separates phase reports from queue claims, no implied parallelism; 52 dashboard tests pass; R85 done: dashboard fresh-game seed button; 89 tests and one-target page seed pass, no new calls/source changes, 6414 unchanged; Qwen launch error no longer appends prior run; 50 dashboard tests pass; seeded 10 fresh value-ranked pl1d game targets for user Qwen test; no calls/source changes, 6414 unchanged; Qwen result wording: explicit no-exact-match + diff count, actual errors retained; 49 dashboard tests pass; R84 fix: skip blocked/unseeded targets before count, retain run outcome; 48 dashboard tests and real page Qwen call pass, 6414 unchanged; R84 done: opt-in local Qwen dashboard start/stop; 47 dashboard + 73 daemon tests, real one-call page run, 6414 unchanged; TD-094 done: 68 legacy logs organized, durable frame-data diff promoted, all tech-debt tickets closed; actual checkout 6414 unchanged this session; tech-debt closeout: TD-065/100/020/067 done, only TD-094 open; tech-debt sweep: 13 TD tickets closed/advanced, branch-likely fix in charset_calls, 6415 unchanged, HISTORY; s109: TD-012 done (938553d), output-identical variants; 166 tests and real isolation passed, 6415 unchanged; s108: TD-006 done, 43 automatch/158 related tests pass; byte equality and coverage passed, 6415 unchanged; s107: R78 compiler-only retained six +3, 6418 -> 6415, unresolved three in R79; full byte equality and coverage passed, no running jobs; s106: TD-081/087 done, shared scorer normalization and helper/isolation tests, 6418 unchanged; clean milestone handoff (no running jobs); s105: R77 all 13 parked twins integrated, 6431 -> 6418, game 62.02%; s104: libraries stay asm reaffirmed, 5 queue exclusions, R65 closed; s103: R71 static helper +4, 6435 -> 6431; R65 85-target audit reconciled; s102: R72 complete +3, 6438 -> 6435, shared return rule regression coverage; s101: 7 fresh twins +4, retained MATCH +1, R70 +8, 6451 -> 6438; s100: second 20-target Terra/low batch, 28 calls, +12 integrated, 6463 -> 6451; s99: approved 20-target Codex Terra/low twin batch, 22 calls, +18 integrated, 6481 -> 6463; s98 scratch lifecycle: TD-089/091/092/093 done; TD-090 approved GC done (~1014 MiB allocation removed, try ~360 MiB); TD-094 migration pilot; s97: twin sweep +15, caller-arg fixes +6 twins, R74 benchmark drafts +16, 6518 -> 6481; R75 automates the caller fix; HISTORY).

## Next (to-dos live in backlogs, not here)
Open docs/backlogs.html (tabs) or read the data files directly. Pick the lowest-order `Ready` item whose depends are Done and whose `row` is free; read only its `read` refs; on finish set status Done + dated `note`, then run `node tools/backlog.mjs sync`.
- docs/port-backlog.js (P*): recomp to a fight, picture, sound/input, accuracy, native slice, Port 3D.
- docs/research-backlog.js (D*): hand-match targets, runtime RE (pcsx2 MCP), mechanics follow-ups, PLW cleanup.
- docs/matching-roadmap.js (R*): matching tooling. docs/tech-debt.js (TD-*): tech debt.
Active files contain only unfinished work plus compact `completed_ids` for dependency checks. Use `node tools/backlog.mjs list [matching|tech-debt|port|research]` for a compact list, or `node tools/backlog.mjs show ID` for one active/archived ticket. Listing does not check ownership: check the table before claiming work. Do not read completed archives by default. Full closed tickets: docs/archive/*-done.js; board loads them only via Show completed. `sync` moves Done/Won't fix tickets to archives, regenerates completed IDs and validates IDs/dependencies; `check` verifies without writing. Won't fix does not satisfy Done dependencies. See docs/backlog-workflow.md.
**Rule: every to-do lives in a backlog file (shown on docs/backlogs.html), nowhere else** — not in guides, area docs, NOTES, HISTORY "Next:" lines or code comments. Docs record what exists and what was tested; open work is a ticket. If it is unclear which backlog a to-do belongs in, ask the user. New to-dos go into the right file as an item using the shared schema in docs/backlog-workflow.md (id, order, phase, size, status, depends, row, read, title, description, done_when), not into Next or HISTORY "Next:" lines alone.

## Token budget (limits are shared by all sessions)
- Check usage at start and per milestone. Context or weekly ≥70%: commit + handoff, continue; ≥85%: finish step, hand off, stop. 5-hour ≥85%: commit + handoff; ≥95%: stop. No new sub-task past a stop mark.
- Never print bulk output (`| tail -20`, `grep -c`, `ninja 2>&1 | tail -5`); read with offset/limit; don't re-read edited files.
- Long sweeps: background, log to try/sNN_*.log, read summaries. Fan-out: read-only or tools/matching.py candidates, cheaper model, short brief.

## Open decisions (ask the user)
- Libraries stay asm, including lobby/Acc_PubGraphHeader and network libraries (user reaffirmed 2026-10-29); lobby, send, request, lf classed library in candidates.LIB (user 2026-10-31).; queue SDK files (matching.SDK_TUS: srd, dtr, dtx, supplement, init_11A580, pack, sprintf, kputchar) also library in LIB (user 2026-10-31). SDK/CRI ADX libs stay asm (ee-gcc 2.9 -O2 -G0 matches; no GCC rule planned). Parked: claude/amazing-fermat-4f2dc5, claude/pensive-bohr-a48fc4.
- Port route: recommended hybrid EE static recomp + HLE overrides (READINESS 7.4/7.5); FPU rounding needs a patch.

## Ownership (one writer per row)
| Category | Area | Files | Owner | Status |
|---|---|---|---|---|
| Docs | Operating manual | CONTEXT.md, docs/parallel-matching.md, docs/HISTORY.md, docs/archive/history-*.md, docs/TECH_DEBT.md, docs/scratch-lifecycle.md, NOTES.md | Opus 5.5 R110 2026-10-31 | claimed |
| Backlog | Board and ticket data | docs/backlogs.html, docs/port-backlog.js, docs/research-backlog.js, docs/matching-roadmap.js, docs/tech-debt.js, docs/archive/*-done.js, docs/backlog-workflow.md, tools/backlog.mjs, tools/test_backlog.mjs | Opus 5.5 R110 2026-10-31 | claimed |
| Match | Live dashboard | tools/match_dashboard.py, tools/match_dashboard_contract.py, tools/test_match_dashboard_contract.py, tools/match_dashboard_cvs2.py, tools/test_match_dashboard_adapter.py, tools/match_dashboard_cvs2_contract.py, tools/match_dashboard_json.py, tools/test_match_dashboard_portable.py, tools/test_match_dashboard.py, docs/matching-dashboard.*, tools/hand_matches.py, tools/test_hand_matches.py, docs/hand-matches.json, STATUS.md, tools/match_progress.py, tools/test_match_progress.py, tools/match_runs.py, tools/test_match_runs.py, tools/test_match_resilience.py | Opus 5.5 R110 2026-10-31 | claimed |
| Match | Matching / automatch | src/*.c, tools/{scratch_*,test_scratch_*,matching_survey,match_bundle,match_daemon,matching,test_matching,automatch,automatch_variants,match_worker,cmpfn,tucmp,match_normalize,test_cmpfn,test_match_isolation,test_match_isolation_contract,failfix,plw_fields,gen_struct,fix_call_args,fix_uninit_args,match_supervisor,test_match_supervisor,match_results,test_match_results,permute_splice,permute,permute_batch,call_clobbers,plw_type,test_call_clobbers_plw_type,atomic_write,test_atomic_write,match_baseline,test_match_baseline,test_match_bundle,match_repair,test_match_repair,match_local,match_local_bench,test_match_local}.py, try/am_bulk.py | Opus 5.5 R110 2026-10-31 | claimed |
| Match | Shared headers | include/fields/PLW.txt, include/plw.h | – | free (coordinator only) |
| RE | Mechanics docs | docs/mechanics.md | – | free |
| Data | Frame data | tools/framedata.py, tools/framedata_diff.py, tools/test_framedata_diff.py, tools/charset_calls.py, tools/test_framedata.py, tools/test_charset_calls.py, tools/symbol_addrs.py, tools/test_symbol_addrs.py, docs/chardata.md | – | free |
| Port | Render/draw | port/shims/host_{draw,render,tex,ss}.c | – | free |
| Port | 3D | port/shims/host_{clay,motion}.c, port/tests/test_host_clay.c | – | free |
| Port | Audio | port/shims/host_snd.c, port/tests/test_host_snd.c | – | free |
| Port | Game slice / build | port/game/, port/tools/, port/Makefile | – | free |
| Port | Static recomp | port/recomp/, tools/recomp_*.py, tools/find_files.py, tools/test_find_files.py | – | free |
| Data | Asset tools | tools/{melt,tex,snd,clay,ss,em_dump,vudis,ee_interp,afs,pine,pcsx2dbg}.py, tools/test_assets.py, tools/pcsx2-debugserver/, docs/assets.md | – | free |

Claim: set Owner `model/session + date`, Status `claimed`; commit alone: `git commit -m "CONTEXT: claim ..." -- CONTEXT.md`. Release on commit. Row taken → stop only work that needs that row; continue independent work. For Docs and Backlog, apply the short-claim rules below. index.lock → wait 15 s, retry, never delete. `src/` + `ninja` = Match row only. Read-only work needs no claim.

### Docs and Backlog: claim only while editing
- Claim these rows immediately before modifying their files, including Status, HISTORY and ticket updates. Do not reserve them during research, implementation, runtime experiments or while waiting.
- Hold the claim only through the edit, verification and commit; release in that commit. If pausing without WIP, release immediately.
- A claim without WIP does not block another agent. Before editing, re-read the ownership table and check the row's files for staged or unstaged changes. With no WIP, replace the idle claim and commit the new claim before editing. Never overwrite another agent's changes; if WIP exists, defer that row's edits and continue independent work.
- Keep Docs/Backlog updates small and re-read the affected files before applying them. Other rows retain their existing claim rules.

## Hard rules
- **Never commit** ISO/ELF, extracted assets, splat asm/bin, `.s`, Ghidra DBs, or anything byte-derived from the disc. Pre-commit hook: `tools/check_commit.sh` (`git config core.hooksPath .githooks`). Add files by name; never `git add -A`/`.`.
- **Verify, don't guess.** Unconfirmed → `maybe_`/`_UNK`/`UNVERIFIED`. Struct fields need evidence (address + xref).
- Ask first: large installs, Docker pulls, system settings, deleting, history rewrites, pushing.
- Blockers (compiler, VU microcode, overlays): present options, don't silently work around. Small commits per milestone.

## Verify
- `ninja` ends with tools/check.py OK (byte-identical, ~48 s); `python3 tools/coverage.py --check`.
- INCLUDE_ASM must not rise; before/after in the commit message.
- Port: `make -C port <test>` for touched shims (smoke, spritetest, sndtest, setest, claytest, motiontest, parsetest, slicetest).
- RE/docs: every claim has an address; guesses UNVERIFIED.

## Do not
- `pkill -f wibo` / broad wibo kills (kill a specific PID only).
- Re-split with splat from a worktree (shared asm/ symlink).
- Hand-compile a shared TU with errors via mwccgap/wibo (hangs): use tools/tucmp.py on a copy, or apply → `ninja` → restore.
- Run MWCC without `</dev/null`. Wait with `while pgrep -f` (matches itself).
- Write `*/` in PLW.txt comments. Put lasting tools in try/ (gitignored scratch; use tools/).

## Conventions
- Session/branch/HISTORY title: `Category: topic`; categories Match, Port, RE, Data, Docs.
- Names: snake_case game fns; SDK names kept (`sceGsSyncV`, `ADXT_*`, `fl*`); unknowns `func_XXXXXXXX`/`D_XXXXXXXX`, PLW `unk_XXX`. Names sync to config/symbol_addrs.txt (Ghidra is not the source of truth).
- PLW.txt: `OFF TYPE NAME  # comment`; name = last token; `(*)` fn ptr; `0x03E+` = union overlay. Regenerate with tools/gen_struct.py; rewrite with tools/plw_fields.py / plw_type.py.
- Commits: `area: what, +N matched (X INCLUDE_ASM)` + model co-author trailer.
- Compiler MWCC 2.4.1.01 `-O3,p`. Workflow: m2c → clean C → compile → tools/cmpfn.py / tucmp.py / objdiff → `tools/hand_matches.py set` (never hand-edit STATUS.md).
- Parallel matching: shared queue tools/matching.py (docs/parallel-matching.md). Integration needs the lock and a free Match row; don't change shared inputs while workers run; full-ELF byte equality is the gate.

## Glossary
PLW player/object work struct (wk = `PLW *`; shells/effects too). lever/lever2 = input relative to facing/opponent (0x700 P, 0x070 K). Grooves C/A/P/S/N/K. TU = one src/*.c (570). INCLUDE_ASM = function still asm. M2C_FIELD = raw m2c field access. automatch results: MATCH, diff N, compile, m2c, fail (variant = transform; draft = m2c + fixups). shim = host reimplementation in port/shims/. flib = game framework (`fl*`).

## Handoff (append to docs/HISTORY.md)
`- YYYY-MM-DD (Category: topic; model): done (commits). Before → after (INCLUDE_ASM, tests). Uncommitted: … Running: … Next: 1–3 steps. Released: rows.`

## Tool notes
- PCSX2 runtime RE: `pcsx2` MCP server (breakpoints, watchpoints, step, regs, memory) against patched PCSX2 from mrbrainz/PCSX2-MCP-macOS (`~/Sites/PCSX2-MCP-macOS`); how-to and rules at the top of docs/mechanics.md. CLI fallbacks: `tools/pcsx2dbg.py`, `tools/pine.py` (memory only, PINE on).
- PCSX2 AX workaround (s81c, not guaranteed): toggle EE→IOP→EE, re-snapshot; right-click cell, Down×2, Return opens Edit (port/FLIB.md).
- macOS: Control+Click = right-click; Fn+Control+F2 = menu bar.
- Claude: CLAUDE.md includes this file; worktrees under .claude/worktrees/. Others: AGENTS.md points here.
