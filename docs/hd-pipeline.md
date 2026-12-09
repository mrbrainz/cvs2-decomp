# HD art pipeline: coordinator, LAN workers, review, automatic approval (P132, P137)

Processes every P113 catalogue key across several local machines, keeps every candidate, and lets only approved candidates into the pack. Everything it reads or writes under `assets/hd/` is disc-derived and gitignored; the tools, recipes and this note are tracked and hold no pixels.

**Scope (user, 2026-12-04): no character sprites.** Do not enqueue class `char_sprite` (the fighters' sprite sets, including the shells and sprite effects drawn from them): the game's 4K CRISP setting (Options, VIDEO; nearest) draws them well enough. The pack covers `menu`, `portrait`, `stage`, `hud_font`, `effect` and `other`. P116-P119 are Won't fix and P115, P120, P124, P133 and P138 are rescoped to match. The sprite-char recipes, checks and the 30 set-433 pilot keys stay for reference; a pack built for release leaves the class out.

| Part | Where | What |
|---|---|---|
| `tools/hd_coord.py` | the Mac with `disc/`, the exports and `assets/hd/catalogue.json` | queue, leases, candidate history, review, pack; plain python3, SQLite |
| `tools/hd_worker.py` | every processing Mac | claims jobs, runs them, returns candidates; ComfyUI venv python (numpy, Pillow) |
| `tools/hd_post.py` | worker | pre/post-processing and the checks |
| `tools/hd_recipes.py`, `tools/hd_recipes/recipes.toml`, `tools/hd_recipes/seedvr2_4x.json` | both | recipes, ladders, per-key overrides, the SeedVR2 workflow |
| local ComfyUI + SeedVR2 | each worker Mac | loopback only; never shared, never bound to the LAN |

## Commands

### Start and stop (`tools/hd_pipeline.sh`)

Run from the coordinator Mac; the Mini is driven over SSH. Settings live outside the repo in `~/.cvs2-hd/pipeline.env` (shell syntax): `HD_LAN_HOST` (this Mac's LAN address; default its en0 address), `HD_MINI_SSH` (`user@address` of the Mini), `HD_MINI_KEY` (default `~/.ssh/cvs2_mini`); the rest is listed by `tools/hd_pipeline.sh help`.

```bash
tools/hd_pipeline.sh start
```

Opens a Terminal window each for the coordinator (LAN address, also 127.0.0.1), the worker on this Mac and the Mini's worker (an SSH session); with `--background` each runs instead as a background process logging to `~/Library/Caches/cvs2-hd/run/<name>.log` (the dashboard gallery starts them this way). The worker on this Mac talks to the coordinator over 127.0.0.1. Before a worker starts, ComfyUI must answer on that Mac's `127.0.0.1:8188`; if it does not, Comfy Desktop is opened and waited for (up to 3 minutes). Before the Mini starts, `tools/hd_worker.py`, `hd_post.py` and `hd_recipes/` are copied to `~/cvs2-hd-worker/tools/` there. Anything already running is left alone. `start coord`, `start main` or `start mini` starts one; `start --local` starts the coordinator on 127.0.0.1 only and the worker on this Mac (no Mini), e.g. for reviewing. The first `start` asks macOS for permission to control Terminal; allow it once.

```bash
tools/hd_pipeline.sh stop
```

Workers first, then the coordinator: Ctrl-C to each, SIGTERM after 10 s if one ignores it (all state is in coord.db and the worker spool). `stop mini`, `stop main`, `stop coord` stop one. Closing a window or pressing Ctrl-C in it does the same.

```bash
tools/hd_pipeline.sh status
```

What runs on both Macs, ComfyUI on both, and queue counts and live leases. `tools/hd_pipeline.sh report` prints `hd_coord.py report`. `tools/hd_pipeline.sh run coord|main|mini` runs one process in the current terminal instead of a new window. `HD_DRY=1` prints what would happen. `HD_HD` and `HD_PORT` point the coordinator at a scratch copy (checked 2026-11-25 against a scratch copy of the pilot database on port 8785: status on both Macs, worker code copied to the Mini, the Mini's worker finished one queued `lanczos-alpha` job over the LAN, `stop` ended the coordinator and both workers).

### By hand

On the coordinator Mac (assets/hd/catalogue.json from `python3 tools/hd_catalogue.py build`):

```bash
python3 tools/hd_coord.py add-worker mini
```

```bash
python3 tools/hd_coord.py enqueue --class portrait --limit 20 --dedup
```

```bash
python3 tools/hd_coord.py serve --host <coordinator LAN address>
```

On each worker (the token file copied from `assets/hd/pipeline/tokens/<name>.token`, mode 600):

```bash
~/ComfyUI-Installs/ComfyUI/ComfyUI/.venv/bin/python3 tools/hd_worker.py run --coordinator http://<coordinator LAN address>:8765 --token-file ~/.cvs2-hd/mini.token --name mini
```

Review on the coordinator Mac: in the dashboard HD gallery (section Gallery below), or from the CLI: `hd_coord.py candidates [--key K | --prefix P]`, then `hd_coord.py review ID approve` or `hd_coord.py review ID reject REASON --note "..."`; `hd_coord.py report` for throughput, failure rate and review load (counts, reasons, time per review); `hd_coord.py status` for queue and leases; `hd_coord.py requeue KEY` after fixing a quarantined key; `hd_coord.py regenerate ...` sends pack files back (section Pack manifest and regeneration); `hd_coord.py calibrate`, `policy`, `autoapprove` and `audit` decide whole classes automatically (section Automatic approval); `hd_worker.py import KEY FILE` turns a redraw or a file from any other tool into a candidate (method `manual`).

## Protocol (HTTP + JSON, coordinator port 8765)

| Call | Who | Effect |
|---|---|---|
| `POST /api/claim {methods}` | worker | 200 job (lease) or 204 nothing to do |
| `POST /api/heartbeat {job, gen}` | worker | extends the lease; 409 when the lease is gone |
| `POST /api/result {job, gen, raw, post, meta}` | worker | stores a candidate; 409 stale lease (bytes kept in `pipeline/orphans/` as evidence) |
| `POST /api/fail {job, gen, error, transient}` | worker | retry with backoff, or quarantine |
| `POST /api/spec {key}`, `POST /api/manual {key, post, meta}` | worker | manual import |
| `GET /api/status` | worker or loopback | counts and live leases |
| `GET /api/report`, `GET /api/candidates?key=K\|prefix=P&state=S&limit=N`, `POST /api/review {candidate, decision, reason, note, seconds}` | loopback only | throughput and review load; candidate summaries (no pixels, each with `in_pack`, `approved_by`, `audit`, `calib`, and `outlier`: P138, `{policy, miss, why}` for a candidate in review that misses its policy), the reason list and the recipe names; approve/reject, answering `{state, pack: [keys written], next: recipe queued}`; on an automatic approval waiting for audit, approve/reject is the audit verdict and the answer adds `{audit, policy, suspended}` |
| `POST /api/regenerate {keys, prefix, cls, made_by, version, stale, approved_by, reason, note, recipe, dry_run}` | loopback only | P139: as `hd_coord.py regenerate`; answers `{queued: [{key, recipe, job}], skipped: [{key, why}], selected, dry_run}` |
| `POST /api/reopen {candidate}`, `POST /api/retry {key, recipe, note}` | loopback only | undo a rejection (`{cancelled, running}`); queue a key with nothing open again (`{key, recipe, job}`); 409 with the reason when refused |
| `POST /api/unapprove {candidate, reason, note, requeue}` | loopback only | takes the candidate's file out of the pack (section Pack manifest and regeneration); answers `{removed, restored, next, item, suspended}`, 409 when the candidate is not the pack file |
| `GET /api/automation`, `POST /api/calibrate {per, cls, recipe, all}`, `POST /api/policy {id, action: accept\|off, force}`, `POST /api/autoapprove {dry_run}` | loopback only | P137 gallery panel: queue counts, workers, what waits (review, sample, audits), each policy with state, thresholds, calibration (`reviewed`/`need`, would approve, held back, missed, problems) and audits, the background activity and recent automation events. Calibrate and autoapprove start the coordinator's one background activity (409 while another runs) and answer at once; policy answers at once (409 with the reason when acceptance is refused) |

A job carries: id, lease generation and TTL, key, class, size, source format and alpha, catalogue `sha256`, the full recipe snapshot (with its own sha256 and the per-key override), the export PNG, and for sprite chars the 4bpp indices and palette 0 read from the disc (so re-indexing never has to guess an index from a colour). A candidate's `meta` carries the worker, timings per stage, notes from post-processing, the check results, and versions: python, numpy, Pillow, worker code hash, ComfyUI version, and name, size and sha256 of each model file.

## Leases and recovery

- **Claim** (one `BEGIN IMMEDIATE` transaction): lowest queued job whose method the worker offers and whose backoff has passed; sets owner, `lease_gen + 1`, expiry now + 120 s. A unique partial index allows one open (queued or leased) job per key, so no key is ever processed twice at once.
- **Heartbeat** every 30 s (TTL / 4). A long SeedVR2 run keeps its lease that way.
- **Expiry**: the coordinator sweeps every 15 s (and before each claim); an expired lease counts as a transient failure and the job goes back to the queue with backoff. A late heartbeat or result for that generation gets 409.
- **Result** must match owner and generation of a job still `leased`; it is idempotent per `(job, gen)` (unique index) and its bytes must match the sha256 in `meta`. The coordinator re-checks the PNG size.
- **Transient failure** (ComfyUI down, timeout, network, lease expiry): backoff 30 s x 2^(n-1); the third quarantines the job and its key. **Permanent** failure (bad recipe, source export changed since enqueue, processing error) quarantines at once. `requeue KEY` resets.
- **Worker restart**: each job lives in `<spool>/job<id>_gen<g>/`; a finished `result.json` is re-sent on start (accepted only if the lease is still current), unfinished work is dropped and the coordinator reclaims its lease.
- **Coordinator restart**: SQLite WAL with `synchronous=FULL`; all state is in the database, nothing in memory, so finished candidates survive and leases simply expire or continue.

## States

- Item: `pending` -> `queued` -> `running` -> `in_review` -> `approved`; an approved key that is regenerated goes back to `queued` while its pack file stays (the pack table, not the item state, says what is in the pack); back to `queued` after a rejection or an invalid candidate; `needs_manual` when the ladder is exhausted; `quarantined` after repeated failures; `follows` for duplicate sources (`enqueue --dedup`: same class, catalogue sha256 and palette), which get the representative's approved file.
- Job: `queued`, `leased`, `done`, `quarantined`, `cancelled` (a queued job whose rejection was reopened).
- Candidate: `in_review`, `invalid` (a hard check failed; never reviewable, the next recipe is queued at once), `approved`, `rejected` (with reason and note), `superseded` (another candidate of the key was approved while it waited; not a rejection, so the ladder ignores it; `reopen` brings it back). P137 adds columns, not states: `approved_by` (`user`, or `policy:ID@VERSION` for an automatic approval), `audit` (`pending`, `passed`, `failed`; automatic approvals picked for audit), `calib` (1 = in the calibration sample).

## Review and rejection reasons

Rejecting keeps the candidate and its files and queues the next recipe on the key's ladder that has not been tried and is not weak to any reason the key was rejected for. Reasons: `halo`, `matte_fringe`, `changed_detail`, `shift_crop`, `palette_error`, `colour_drift`, `sprite_seam`, `tile_seam`, `blur_lacking_detail`, `artifact`, `text_damage`, `other`. Approving closes the key: its other candidates still in review become `superseded` and jobs still queued for it are cancelled (a running one finishes and its candidate arrives in review). Rejecting a candidate of a key that already has a pack file queues nothing, unless the key was sent back with regenerate since that approval. `hd_coord.py supersede [--apply]` closes, for databases from before this, every approved key's candidates still in review (2026-11-26: 19 keys, 20 candidates, mostly left over from the run-3 A/B). Approving copies `post.png` to `assets/hd/pack/<key>.png` for the key and its followers; a pack file the pipeline did not write is moved to `assets/hd/pack_replaced/` first. Each approval also records the pack row and rewrites the manifest (next section).

## Pack manifest and regeneration (P139)

Approved files are not final: test builds show problems, and recipes improve. So every pack file is traceable, and any set of them can go back to the pipeline without leaving holes.

- **Manifest**: the `pack` table in coord.db, one row per pack key, is rewritten to `assets/hd/pack/manifest.json` after every approval. Per key: `candidate`, `rep_key` (followers carry their representative's candidate), `class`, `recipe`, `recipe_version`, `recipe_sha256`, `method`, `approved_by` (`user`, or `policy:ID` for P137 auto-approval; `review(..., by=...)`), `approved` (UTC) and `approved_t`, `post_sha256`, `metrics` (soft checks, flags, worker, seconds), `previous` (the candidate it replaced) and `stale`. `untraced` lists pack PNGs the pipeline has no record of (hand-placed, or from before the pipeline).
- **index.json** (P144): `python3 tools/hd_pack_index.py` (reads disc/) writes the tiles the player uses to find each pack key in GS memory; run it after approvals add keys (the player logs pack keys missing from it). `--check` lists them. Format: docs/plugins.md.
- **plugin.json** (P114): every manifest rewrite also writes `assets/hd/pack/plugin.json`, the pack-level fields the player checks (format, game SLUS-20246, kind texture-pack, `texture_pack.scale` from recipes.toml, content recipe-built or art); fields edited by hand are kept. Format: docs/plugins.md "Texture packs".
- `hd_coord.py manifest` rewrites it; `manifest --check` compares it with the pack (entries without a file, files whose sha256 differs, rows not in coord.db: exit 1; untraced files are listed only).
- **Older databases**: on open, while the pack table is empty, every approved candidate whose `post.png` is still the pack file becomes a row (approved by `user`), and the manifest is written. On a scratch copy of the real coord.db (2026-11-26): 13 rows, `--check` clean, 3 untraced pack files from before the pipeline (`ss/433/chars/0000_64x64`, `tex/afs02_229_39_0`, `tex/afs02_517_m120_0`).
- **Regenerate**:

```bash
python3 tools/hd_coord.py regenerate --class portrait --reason changed_detail --note "faces in build 12" --dry-run
```

  - Selectors, all combined with AND (at least one is required): keys, `--group PREFIX`, `--set N` (sprite set, prefix `ss/N/`), `--class C`, `--made-by RECIPE` with optional `--version V`, `--stale`, `--approved-by user|policy|policy:ID`, `--from-file F` (a test build's key list: one per line, `#` comments, first token, `assets/hd/pack/` or `assets/` prefix and `.png` dropped). They select pack rows; a follower selects its representative, once.
  - `--reason` is one of the rejection reasons, `--note` free text. Each representative gets `--recipe NAME`, or the next ladder recipe not weak to that reason, with the pack file's own recipe counting as tried. Later rejections of the replacement never bring that recipe back: regenerations are part of the key's ladder history (table `regens`).
  - Skipped, with the reason given: keys not in the pack, keys with an open job or a candidate already in review, a `--recipe` not for the key's class, or no ladder recipe left (then `--recipe`, or `hd_worker.py import`).
  - The pack file and its manifest entry stay until a replacement is approved; that approval overwrites them and records `previous`. A rejected replacement queues the next recipe as usual, or leaves the key `needs_manual` with its old pack file still in place.
- **Reopen** (undo a rejection): `hd_coord.py reopen CANDIDATE`, or "reopen for review" in the compare view of a rejected candidate. The candidate goes back to review with its reason cleared, so the ladder no longer skips recipes for it. Jobs the rejection queued that have not started are cancelled; a running job finishes and its candidate arrives beside it. Invalid candidates cannot be reopened.
- **Retry** (queue a key again when nothing is open): `hd_coord.py retry KEY [--recipe R] [--note T]`, or "queue again" with the recipe list in the compare view of a rejected or invalid candidate. It works on keys outside the pack, such as `needs_manual` keys whose ladder is used up. Without a recipe it takes the next ladder recipe the rejections allow, and refuses when none is left. It is refused while a job or a candidate in review is open for the key; a follower is retried through its representative.
- Rejecting a candidate while a job for the key is already open (a `try` or `retry`) no longer queues a second job (it used to fail on the one-open-job index).
- **Unapprove**: `hd_coord.py unapprove CANDIDATE REASON [--note T] [--no-requeue]`, or "unapprove" in the gallery's compare view on the pack candidate (pick a reason; the first click arms it, "confirm unapprove" sends it through the app's `POST /api/gallery/unapprove` to the loopback `POST /api/unapprove`). Unlike regenerate, the file leaves the pack at once:
  - the pack file of the key and of every follower that got it moves to `assets/hd/pack_removed/`, and a hand-placed file the approval had moved to `pack_replaced/` comes back (it is then untraced again);
  - the pack rows go and the manifest is rewritten; an earlier approved candidate the file had replaced is not restored;
  - the candidate becomes `rejected` with the reason, so the ladder skips recipes weak to it, and the next recipe is queued (`needs_manual` when none is left, or with `--no-requeue`); a job or candidate already open for the key is left as it is;
  - an automatic approval waiting for audit counts as a failed audit (and can suspend its policy);
  - only the candidate that is the key's pack file now can be unapproved.
- **Stale**: a pack row is stale when its recipe's `version` in recipes.toml is now higher, or the recipe is gone (manual imports never are). `report` lists stale keys, `regenerate --stale` selects them, and the manifest marks them. The ladder treats a recipe tried at an older version as not tried (its rejection reasons still apply), so a bumped recipe can be offered again.
- The gallery's regenerate action goes through the app to `POST /api/regenerate` (section Gallery review).

## Automatic approval (P137)

Reviewing every candidate does not scale (178,440 keys). A **policy** per class and recipe approves candidates automatically when its checks pass; everything else stays in review as an outlier. A policy can only cover what its checks see: P136 found no metric for repainted faces, so a `seedvr2` recipe on portraits cannot have a policy (recipes.toml refuses it) and those candidates are always reviewed.

- **Policies**: `[policy.ID]` in recipes.toml: `version`, `class`, `recipe`, and thresholds on the soft metrics `max_colour_drift`, `min_corr`, `max_shift_src_px`, `max_halo_delta`, `max_text_changed` (default 0). A candidate passes only with no hard failure, no soft flag, a text check that ran (or found no words), and every threshold given. Audit settings: `audit_rate` (default 0.02), `suspend_rate` (0.1), `min_audits` (10). Starting policies (2026-11-26, off): `sprite-nearest` (char_sprite / nearest-index, drift ≤ 0.5, corr ≥ 0.999), and `menu-`, `other-`, `stage-`, `effect-seedvr2` (seedvr2-lab-bleed, drift ≤ 8, corr ≥ 0.95, shift ≤ 0.25) and `hud-font-seedvr2` (drift ≤ 6). On the run of 2026-11-25/26 the unflagged seedvr2-lab-bleed candidates had median drift 6 to 7 and median corr 0.975 to 0.98, so these hold back roughly the worst quarter.
- **Calibrate**: `hd_coord.py calibrate [--per 40] [--seed N]` marks a stratified random sample of waiting candidates per class and recipe that a policy covers (`--all`: every group; seedvr2 portraits never). The gallery's state filter "calibration sample to review" shows them; review them as usual.
- **Calibration report**: `hd_coord.py calibrate --report` gives, per group, the sample's decisions and reasons. For each policy, plus `flags-only` (no hard failure, no flag), it shows how many approvals it would make, how many approvals it would hold back, and which **rejections it would have approved** (missed).
- **Accept**: `hd_coord.py policy accept ID` turns a policy on, recorded with the hash of its settings. It is refused unless its sample has at least 20 reviewed candidates (or all of a smaller group) and it missed no rejection. `--force` is the user overriding that, and is recorded. `policy list` shows each policy's state. Editing a policy in recipes.toml shows as `changed`, which is off until it is accepted again. `policy off ID` turns it off.
- **Apply**: a new result that an accepted policy passes is approved at once, so the worker's answer says `approved`. `hd_coord.py autoapprove [--dry-run]` applies policies to candidates already waiting, and lists how many each check held back. Calibration-sample candidates are never approved automatically. An automatic approval writes the pack file and manifest like a review, with `approved_by` `policy:ID@VERSION`. `regenerate --approved-by policy` or `policy:ID` selects those keys. Automatic approvals are not counted as reviews in `report`.
- **Audit**: a deterministic share (`audit_rate`, by a hash of policy and candidate) of automatic approvals is marked `audit = pending`. The gallery's "audit sample to review" filter shows them, with "audit: pass" / "audit: fail" in place of approve/reject (`POST /api/review` handles it). The CLI equivalent is `hd_coord.py audit ID pass|fail REASON`.
  - A failed audit queues the key again with that reason (the pack file stays until a replacement is approved, as with `regenerate`).
  - The policy is **suspended** when failed audits exceed `suspend_rate` × max(audited, `min_audits`): with the defaults, a second failure within the first 10 audits. Its new candidates then go to review, and accepting it again turns it back on.
- **Gallery panel**: the gallery's "automatic approval" panel does all of the above with buttons. Every action goes through the app to the routes in the protocol table.
  - The status strip is always shown: coordinator up or offline; jobs queued, running and done; each worker's last contact; candidates in review; sample candidates waiting; audits waiting; automatic approvals and policies on; and the background activity (running with elapsed seconds, then its result).
  - The chips for review, sample and audits switch the gallery filter.
  - Expanded, the panel has "draw calibration sample" (sample size per group) and "preview auto-approve".
  - "auto-approve now" runs a preview first. Only a second click on "approve N now" approves.
  - A table lists each policy: thresholds, state, sample progress (reviewed of needed), what it would do on the sample, automatic approvals and audits. It has "accept" (on refusal the reason is shown with an "accept anyway" button) or "turn off". Recent automation events are listed below the table.
  - While an activity runs the panel polls every 1.5 s, otherwise every 15 s; the grid reloads when a calibration or approval finishes.
  - Checked 2026-11-26 in the Tauri app against a scratch copy of the real coord.db (port 8785): the sample of 162 showed "calibrate running" then "done: 162 added"; accept was refused with its reason and "accept anyway"; after 40 simulated menu reviews, accept turned the policy on; the preview armed "approve 146 now". The final approve click was not made in the app (covered by test_hd_pipeline `test_gallery_controls_over_http`). The real coord.db was not touched.
- **Processes row** (top of the panel): coordinator, worker main and worker mini, each with its state, ComfyUI on its Mac, and the coordinator's last contact with it. Each has start or stop, plus "start all", "stop all" and "local only" (coordinator on 127.0.0.1).
  - The app runs `tools/hd_pipeline.sh status --json` in the background (cached about 8 s, the Mini asked over SSH), and `start` or `stop` through the app's `GET`/`POST /api/gallery/processes`. Start and stop need the dashboard started with `--allow-local-run` (the app opened from its build folder has it on).
  - Start runs `hd_pipeline.sh start ... --background`: no Terminal window. Each process logs to `<run dir>/<name>.log`, and the row's **log** button shows the end of it, refreshed every 3 s. macOS Local Network privacy lets a process reach the LAN only through an app allowed to; processes the dashboard app starts count as the app's (its SSH to the Mini works). They keep running after the app quits. Stop is Ctrl-C, which reaches background processes because they start with job control on. `hd_pipeline.sh terminal start|stop ...` still opens a Terminal window, if ever needed.
  - Switched over 2026-11-26 on the real pipeline from the app: stop all ended the Terminal-run processes; start all started the coordinator (LAN address and 127.0.0.1), worker main and worker mini in the background, and both workers checked in within seconds (the Mini reaches the coordinator's LAN address). With the app quit for 40 s, all three kept running and checking in.
  - When SSH from the app fails, the Mini's state comes from the coordinator's last contact (active within 2 minutes).
  - One start or stop at a time; its state, exit code and last output lines show in the row.
  - A coordinator from before P137 (no `/api/automation`) is reported as "restart it" instead of offline.
  - Checked 2026-11-26 in the app against the running pipeline: all three processes shown running with last contact and ComfyUI up. Start and stop were exercised only against a fake script (`core/tests/hd_processes.rs`), not on the real processes.
- **Report**: `report` lists each policy (state, why, automatic approvals, audits pending/passed/failed) and approvals by `user` or `policy` per class/method.
- **Rehearsal** (2026-11-26, scratch copy of the real coord.db, reviews simulated as "approve unflagged, reject flagged"):
  - The sample was 162 candidates: 28 sprite, 8 effect, 6 hud_font, 40 each for menu, other and stage.
  - Every starting policy missed no rejection. Five were accepted; hud-font first needed the sample-size fix. They held back 14 of 29 menu approvals, 11 of 25 other and 9 of 33 stage.
  - `autoapprove` approved 231 candidates and picked 4 for audit. `manifest --check` was clean, and the real coord.db was not touched.
  - Real calibration with your own decisions will move these numbers.

## Recipes

`tools/hd_recipes/recipes.toml` (schema 1; P125 recipe packs reuse it):

- `[recipe.NAME]`: `version` (bump on any change), `method` (`nearest-index`, `seedvr2`, `lanczos`, `manual`), `classes`, `params` (SeedVR2: workflow file, unet, vae, seed, colour correction), `pre` ops, `post` ops, `weak_to` (rejection reasons).
- `[ladder]`: recipe order per catalogue class. `[override."KEY"]`: per-key `ladder`, facts such as `tiles = true`, and `marks` (P136: `noise`, `soft`, `fine_text`).
- `[[rule]]` (P136): conditions `class`, `max_side` (the source's larger side in pixels), `mark` (one of the key's marks), and a `ladder`. The first rule whose conditions all hold replaces the class ladder; an override ladder still wins. The rules today:
  - `noise`, `soft` and `fine_text` marks go to `lanczos-alpha`;
  - portraits of 64 px or less go to `seedvr2-smooth`, then `lanczos-alpha`.
  - The four marked keys were set by hand from run 2 (fire, noise, glow, a building with an unreadable sign). Marking is UNVERIFIED as a classification until P133.
- `seedvr2-smooth` (P136): `seedvr2-lab-bleed` with `seedvr2_4x_smooth.json`, where the 4x input is Lanczos-scaled instead of nearest-neighbour.
- `hd_coord.py try RECIPE KEY..` queues one job with a named recipe for keys that already exist and have no open job, whatever the ladder says. The new candidate arrives in review beside the earlier ones, so the gallery strip compares them directly. Approved pack files stay until another candidate is approved.
- Pre ops: `edge_bleed px` (transparent pixels take the colour of their opaque neighbours, so a model never sees a white or black matte), `wrap_pad px` (tiled textures are padded by wrapping so the model sees across the seam). Post ops: `wrap_crop`, `exact_scale` (crop/resize to exactly 4x, noted when needed), `alpha_from_source mode` (`nearest`: 4x4 blocks; `smooth`: Lanczos-upscaled alpha thresholded, still binary; partial alpha: bilinear inside the source silhouette), `dematte ring` (edge pixels much brighter than the colour just inside take that colour), `reindex` (sprite chars: nearest palette colour among the non-zero indices in the 3x3 source neighbourhood, index 0 exactly where the source is 0), `png_rgba`, `png_indexed`.
- Methods today: `nearest-index` (sprite chars, exact), `seedvr2` (local ComfyUI, `seedvr2_4x.json`), `lanczos` (Pillow), `command` (any installed upscaler, recipe packs only), `manual` (import). A new processor is a new method name in hd_recipes.METHODS plus an upscaler callable in hd_worker.

## Recipe packs (P125)

A recipe pack is one text file that builds an HD texture pack on the player's own computer from the player's own disc, so no derived art is shared. Hand-made art cannot be a recipe: it stays a separate art pack (`content: art`). The upscaler is the user's own install. Nothing here needs the coordinator or a review: the recipe decides, and an image that fails a hard check is left out (the game then draws the original).

```bash
.venv/bin/python3 tools/hd_build_pack.py tools/hd_recipes/sample-pack.toml --iso "PATH/TO/your disc.iso"
```

Needs a Python with numpy and Pillow, and bsdtar for `--iso` (without it the extracted `disc/` is read). The pack goes to `<save dir>/plugins/<pack id>/` (`--plugins DIR` for elsewhere) and is turned on in the launcher. A folder of that name which the tool did not make is never overwritten.

The file is recipes.toml (schema 1, above) with a `[pack]` table and stricter checks (`hd_recipes.load_pack`):

| Part | Meaning |
|---|---|
| `scale` | 2 to 8; every image is exactly scale x its original |
| `[pack]` | `id` (folder name), `name`, `version`, optional `author`, `description`; `classes` and/or `keys` (catalogue keys or key prefixes, `tex/` only) select the textures. `char_sprite` is refused; unused and direct-colour textures are passed over |
| `[recipe.NAME]` | `method` `command`, `lanczos` or `seedvr2`. A pack uses the first recipe of each ladder |
| `params` of `command` | `command`: program and arguments, run without a shell, one image at a time, RGB PNG in and out; `{in}`, `{out}`, `{scale}`, `{model}` and `{python}` are filled in. `version_command` must print a line that equals `version` or has it as a word. Optional `model`, `timeout` (seconds, 600) |
| `[ladder]`, `[[rule]]`, `[override."KEY"]` | per-class and per-key settings as above; `tiles` (`true`, `"u"`, `"v"`, `"uv"`, `"none"`) overrides the catalogue's `tile` for a key |

Rules the chain enforces for textures (the art direction, P115, is left to the recipe's parameters):

- **Exact size**: `exact_scale` is required; an upscaler with another fixed factor is resized to scale x.
- **Original palette**: `reindex` + `png_indexed` give each pixel one of the palette indices in the 3x3 source texels around it (nearest premultiplied RGBA; the texel's own index on a tie), so the game's palette changes still apply. The PNG's own palette holds the entries the picture uses; the game takes colours from the live palette.
- **Index 0**: `index0 = "clamp"` (default) keeps index 0 exactly where the original has it; `"free"` treats it as any other index.
- **Wrap seam**: `wrap_pad` with `axes = "source"` (or `u`, `v`, `uv`) lets the upscaler see round the edge along the axes that tile, and alpha and indices wrap too; `wrap_crop` cuts it off again. A texture that does not tile is not padded.

**No disc bytes.** A pack file over 64 KB, not plain text, with a run of over 64 hex or base64 characters, a string over 400 characters, a long list of numbers or an unknown table or field is refused.

**Recipes run programs.** `command` is whatever its author wrote. Recipes outside `tools/hd_recipes/` only run with `--trust`, after the tool has printed their commands.

**Same build, same pack.** The tool prints one sha256 over all files; no time, host name or path goes in. It changes with the recipe file, the upscaler or model, this repo's catalogue or post-processing, and the Python, numpy, Pillow and zlib versions (all but the repo recorded in `manifest.json` under `build`). `--any-version` accepts another upscaler version. Generative models on a GPU need not repeat exactly between machines. The `seedvr2` method goes through hd_worker.py's ComfyUI client; building a pack with it is UNVERIFIED.

Test: `tools/test_hd_build_pack.py` (parsing, the rules above, two equal builds; synthetic data).

## Validation

Hard gates (worker, re-checked for size by the coordinator):

- PNG decodes; exactly 4x the catalogue size; no `gAMA`, `cHRM`, `iCCP`, `sRGB`, `sBIT` or `pHYs` chunk.
- Sprite chars: colour type 3, bit depth 4, `PLTE` = palette 0 of the set in order, `tRNS` = index 0 transparent and only index 0, and the index-0 mask equals the source's index-0 mask at 4x4 block level.
- Textures with binary or partial source alpha: an alpha channel, and no opaque pixel outside the source silhouette grown by one source pixel.

Text check (P136, soft): `tools/hd_ocr.swift` reads text with the macOS Vision framework, compiled once per worker into `~/Library/Caches/cvs2-hd/bin/` (needs `swiftc`; `HD_OCR=0` turns it off, and without `swiftc` the check is recorded as skipped).
- The source (Lanczos 4x) and the candidate, both over grey, are read. Latin words of 3+ letters or digits are compared; Japanese is not.
- A source word the candidate lost counts as damage when it is a dictionary word (`/usr/share/dict/words`), or when the candidate's closest reading is a misspelling of one (a non-word within about two letters of a word).
- A candidate reading that is a real word is an improvement: low-resolution sources often read wrong ("MILLENNIOM"). Codes and glyph rows that are neither are ignored as OCR noise.
- The flag `text_damage` lists the pairs, e.g. `SPECIAL>SPEGIAL`, `HERE>-`.
- On the 75 non-sprite candidates of the pilot and run 2 it flagged 4: the HUD atlas (13 of 73 words), the CvS2 logo (NOLLIONAIRE), and two more logos (MILLENNIOM, MILLIONATRE). It flagged none of the glyph atlases or the Japanese menu text.
- Run time: about 0.5 s per candidate on the main Mac, plus a one-off compile on each worker.

Pixel metrics tried and rejected for changed detail (P136, 2026-11-26, the run-2 candidates labelled by eye): SSIM at source resolution (mean and worst 2%), gradient correlation and energy ratio, box-downscaled difference (99th percentile and 3x3 clusters), and windowed structure loss or invention (5x5, correlation and contrast). None separated repainted 64x64 faces, damaged letters or the glow that lost its rays (drift 0.49, SSIM 0.995) from good painted upscales. Vision face landmarks found no face in most portraits. Changed faces remain a human call.

Soft metrics (flags shown at review): alignment (best shift in source pixels at half-pixel steps, flagged at 0.5), correlation, colour drift (mean absolute difference after box-downscaling, flagged above 12 levels), halo (edge-ring brightness against the source's, flagged above 12), sprite border index match (flagged below 90%; the 4-pixel band where neighbouring chars of a frame meet), tile seam ratio for `tiles` keys (wrap-edge difference against the source's, flagged above 1.5). Which textures tile is UNVERIFIED until P133 records the GS wrap mode; the pilot sets it by override.

## Gallery review (P134)

The dashboard HD gallery (`tools/dashboard-tauri/core/src/gallery.rs`, docs/hd-art-gallery.md) is the review page. It reads candidates from the coordinator's loopback `GET /api/candidates` (one call per page of cards, the sidebar group as `prefix`) and candidate files directly from `assets/hd/candidates/<key>/<id>/`; decisions go through the app to `POST /api/review`. The app never opens coord.db. Address: `CVS2_HD_COORD` (default `127.0.0.1:8765`, loopback only). `serve --host <LAN address>` also listens on `127.0.0.1` at the same port, so review works while workers use the LAN address.

- **Review timing**: the page sends `seconds`, the time the candidate was on screen in the compare view (summed over visits, paused while the window is hidden). Stored as `candidates.review_s` (added to older databases on open). CLI reviews take `--seconds` or record none. `report` gives reviews, approved/rejected, reasons, median/mean/total seconds over the timed reviews, the median gap between decisions, the waiting work at the mean, and the same per class/method.
- **Regenerate** (P139): a card whose pack file came from a candidate shows "regenerate…", which opens that candidate in the compare view. There, a reason, a note and an optional recipe (default: next ladder recipe) queue the key again through the app's `POST /api/gallery/regenerate`, which validates and forwards to the coordinator's loopback `/api/regenerate`. With a sidebar group selected, "regenerate group" first does a dry run and lists the keys and recipes. Only a second click on "queue N key(s)" sends it; the page has its own confirm step because the app's webview has no `confirm()` dialog. The app never writes coord.db or the pack. Checked 2026-11-26 in the Tauri app against a scratch copy of the real coord.db (port 8785): a card regeneration (`halo`) queued `lanczos-alpha` for `tex/afs02_012_m60_0`; a key with a candidate in review was skipped with that reason; a group dry run on `afs02_500` listed 1 key to queue and 1 to skip, and the second click queued it. The real coord.db was not touched.
- **Review keys** in the compare view (not while typing in the note): **A** approve (or audit pass), **1**–**9**, **0**, **-**, **=** pick the reject reason (numbered in the list), **R** reject (or audit fail), **N** or **→** next card with a candidate to decide, **P** or **←** previous, **S** / **W** / **B** / **D** side by side, wipe, blend, difference, **G** pixel grid, **Z** zoom, **E** note, **Esc** close (or leave the note).
  - "next for review →" and "← previous" do the same with the mouse; at the end of the loaded cards, next loads more.
  - "next after deciding" (on by default, remembered) opens the next card to decide after approve, reject or an audit verdict.
  - A reason or note never carries over to another card.
  - Checked 2026-11-26 in the app on the real gallery, with no decision made: next went to card 3 then card 6, previous back to 3, S switched view, 1 picked halo, and the reason was cleared on the next card.
- **Rejected filter**: the state filter "rejected candidates" shows keys with a rejected candidate and none approved, including keys whose newer candidate waits for review (to reopen, queue again, or review the replacement).
- **Calibration and audit** (P137): the state filter adds "calibration sample to review" (`calib` candidates in review) and "audit sample to review" (automatic approvals with `audit = pending`). Card strips tag `sample`, `auto ID@V` and `audit pending/passed/failed`. On an audit candidate the compare view's buttons read "audit: pass" / "audit: fail" (fail needs a reason). The filters are covered by the app test (`core/tests/gallery_review.rs`). In the app on 2026-11-26, the `sample` tag showed on a scratch-copy candidate; picking the new filters in the app was not checked (the background control could not drive the dropdown).
- Checked 2026-11-25 on a scratch copy of the pilot database (`--hd` copy, never the real coord.db): 66 in-review candidates shown on their cards; a reject (`changed_detail` with a note) queued `lanczos-alpha`; an approve wrote the scratch pack file and the card showed it without a rescan; `report` showed 2 reviews with their seconds.

## LAN access and storage

- The coordinator binds the address given (`127.0.0.1` by default; the Mac's LAN address for workers), answers only loopback and private (RFC 1918 / ULA) clients, and needs a per-worker bearer token on worker calls (stored as sha256; tokens live in `assets/hd/pipeline/tokens/`, mode 600). Review and report are loopback only. No TLS: LAN only, never port-forwarded.
- Each worker refuses a ComfyUI address that is not loopback; ComfyUI's own database and outputs stay on its machine (inputs go to its `input/cvs2_hd/`, outputs to `output/cvs2_hd/`).
- Coordinator storage: `assets/hd/pipeline/coord.db`, `assets/hd/candidates/<key>/<id>/{raw.png, post.png, meta.json}`, `assets/hd/pack/`, `assets/hd/pack_replaced/`, `assets/hd/pipeline/orphans/`. Worker spool: `~/Library/Caches/cvs2-hd-worker/<name>/`.

## Pilot (2026-11-25)

Coordinator on the main Mac at its LAN address, port 8765; workers `main` (same Mac) and `mini` (a second Mac on the LAN), each with its own ComfyUI 0.46.3 on loopback and SeedVR2 3B FP16 (same model sha256 on both). Keys: 30 chars of sprite set 433 (frames 0 and 1; 2 duplicates followed their representative), 28 portraits (AFS02 17 to 44), `tex/afs02_229_39_0` (class other), the stage texture `tex/afs02_517_m120_0` (tiles override), the CvS logo, FONT8_8, 2 HUD, 2 effect and 2 menu textures; 68 items, 66 jobs.

- **Disjoint claims**: both workers drained one queue at once (27 + 17 jobs in the main run, 43 and 23 candidates overall); every job was leased once and every key has one candidate.
- **Paused worker** (`SIGSTOP` on the Mini while it held job 45): the lease expired at +121 s, the job was re-leased to `main` as generation 2 after the 30 s backoff and finished; after `SIGCONT` the Mini's generation-1 result got 409 and went to `orphans/job45_gen1_mini/`.
- **Killed worker** (`kill -9` on the Mini holding job 53): on restart it dropped `job53_gen1/` from its spool; the lease expired at +122 s and `main` finished the job as generation 2. ComfyUI on the Mini still finished the abandoned prompt (wasted work, no effect on the queue).
- **Coordinator restart** with jobs 61 (main) and 62 (mini) in flight: both workers kept their finished results in the spool, retried, and delivered them after the restart; each was accepted once.
- **Every candidate passed the hard gates**: 4x size, clean PNG chunks, sprite chars 4-bit indexed with palette 0 and exact index-0 blocks, alpha kept for transparent textures. Non-SeedVR2 route: `nearest-index` for all 28 sprite candidates (the Lanczos route is covered by the tests).
- **SeedVR2 on sprite chars** (separate scratch coordinator with `seedvr2-reindex` first, frame 0 of set 433, 14 chars): all pass the hard gates; 1.6 s median per char; flags on 3 (two border-index matches 83 to 87%, one 8x8 char with a 2-pixel best shift). The composited frame shows no seams, but the silhouette keeps the 4-pixel steps because index 0 must match the source block by block (P115 rule); smoother sprite edges need that rule changed. Frame 0 of set 433 is an effect, not the character: shells and effects live inside the character sets (P133).

| class / method | candidates | median s | per hour (one worker) | flagged for review |
|---|---:|---:|---:|---:|
| char_sprite / nearest-index | 28 | 0.00 | effectively unlimited | 0 |
| char_sprite / seedvr2-reindex (scratch run) | 14 | 1.56 | 1,824 | 3 |
| portrait / seedvr2 (128x128) | 28 | 14.3 | 227 | 12 (colour drift 12 to 16 levels, halo) |
| menu / seedvr2 | 3 | 17.0 | 114 | 2 |
| hud_font / seedvr2 | 3 | 14.3 | 93 | 2 |
| effect / seedvr2 (256x256) | 2 | 91.4 | 41 | 0 |
| stage / seedvr2-lab-wrap (256x256 + pad) | 1 | 77.8 | 46 | 0 |
| other / seedvr2 | 1 | 17.9 | 201 | 1 |

- Failure rate: 2 transient failures in 68 jobs, both the deliberate lease expiries; no quarantines.
- Per machine: SeedVR2 median 14.2 s on the main Mac, 16.3 s on the Mini (the Mini's first job also loads the model, about 50 s).
- Review load: 17 of 66 candidates (26%) carry a soft flag; every candidate still needs a human look, and SeedVR2 changed Ken's expression (afs02_018_0_0) with no metric flagging it, so `changed_detail` stays a human call. No reviews were made in the pilot (review decisions are the user's).
- Projection for the whole catalogue with both Macs: about 1,050 unique non-sprite textures at 15 to 90 s, roughly 5 to 8 hours; 156,278 unique sprite chars at 1.6 s with SeedVR2, about 35 to 40 hours, or minutes with `nearest-index`. Candidate storage was 31 MB for 66 candidates.
- **macOS Local Network privacy**: a worker started with `nohup` that outlives its SSH session gets `No route to host` for the coordinator, while `curl` inside the session works. Run the worker inside a session (Terminal, or attached to SSH as the pilot did); an unattended login service needs Local Network permission granted to its python first.

## Run 2: two Macs from tools/hd_pipeline.sh (2026-11-25)

37 new texture keys were enqueued with `--dedup` into the real coord.db: portrait 10 (five 256x256, one 128x128, four 64x64), menu 8, stage 6, other 6, effect 4 (all remaining), hud_font 3. All took their class's first recipe, `seedvr2-lab-bleed`. `tools/hd_pipeline.sh start` opened the coordinator and both workers in Terminal windows; `stop` ended the workers afterwards.

- **Operation**: 37 jobs, 37 candidates, 12.5 minutes from first to last result (main 22, mini 15). No retries, no quarantines, no stale results. Every candidate passed the hard gates.
- **Timing** (median per job): 256x256 main 55.7 s, mini 86 s (82 to 92); 128x128 main 14 s, mini 19 s (16 to 23); 64x64 main 4.6 s, mini 6.4 s. Together about 106 jobs/hour at 256x256 and 446 at 128x128.
- **Projection**: the catalogue holds 875 textures unique by sha256: 529 at 256x256, 218 at 128x128 or 128x64, 125 at 64x64, 3 smaller. With both Macs that is about 5.6 hours, 5 of them for the 256x256 textures.
- **Soft flags**: 7 of 37: colour drift 12 to 16 levels on 5 (three portraits, the hud_font atlas, the CvS2 logo), halo on 3 (two text or glyph atlases, one portrait).
- **Looked at, original vs candidate side by side and 1:1 crops** (no review decisions made; those are the user's):
  - Faithful and cleaner: all four effects, the large portraits (Ryu, Morrigan, Haohmaru, Ryo), Rugal's full-body art, the menu art (Iori, TCP and KDDI logos, kana text), the rock, building and city stage textures, lightning, the glyph atlas `afs02_000_0`. That atlas's halo flag (93 levels) is a false alarm at 1:1.
  - **64x64 portraits** (`afs02_017_2_0`, `afs02_049_2_0`, `afs02_068_2_0`, `afs02_105_2_0`): SeedVR2 repaints the faces: new eyes, mouths and skin. Every one of them is changed detail, and none was flagged. The 128x128 portrait `afs02_087_0_0` changes eyes and nose less, but still visibly.
  - **Text**: "MILLIONAIRE" became "NOLLIONAIRE" on the CvS2 logo (`afs02_010_m20_0`). "HERE COMES A" loses letter shapes on the hud_font atlas (`afs02_240_m105a0_0`). An unreadable sign on a building texture (`afs02_500_m1d520_0`) gets invented pseudo-letters.
  - **Invented texture**: the fire texture `afs02_252_m4540_0` gains stringy structure the original does not have. The noise texture `afs02_258_m100_0` is smoothed into different shapes. The glow `afs02_515_m14b20_0` loses its rays: colour drift 0.49 and correlation 0.999, so no metric notices.
  - **Mixed**: the embossed logo `afs02_193_m10540_0` becomes outline-like. The tree texture `afs02_498_m105e0_0` shows banding. The `afs02_275_m438e0_0` "FINAL STAGE" panel gains streaks. `afs02_045_3_0`, classed portrait, is a small pixel-art fighter on a 256 canvas, and comes out smoothed.
- **What this says**: the soft metrics measure colour and position, not content. Changed faces, damaged text and lost or invented detail pass unflagged, so every candidate still needs a human look. SeedVR2 at 4x does well on 128 px and larger painted art, effects and photographic textures. It is unsafe on 64x64 portraits, on small or degraded text, and on noise-like textures.

## Run 3: smooth input against the current recipe (P136, 2026-11-26)

`hd_coord.py try seedvr2-smooth` on the 37 run-2 keys and the pilot's Ken (`afs02_018_0_0`); `try lanczos-alpha` on the four marked keys. 38 + 4 candidates from both Macs (main 26, mini 16). No failures; every candidate has the text check.

- **Text**: smooth input damages fewer words. The HUD atlas has 3 of 73 against 13 of 73; `afs02_496_m61ec0_0` 1 of 9 against 2 of 9. The CvS2 logo reads MILLIONAIRE again (one word still flagged); Lanczos has none.
- **Faces**: the 64x64 portraits and Ken keep their own expression and features with smooth input, where `seedvr2-lab-bleed` repaints them. Smooth input adds gritty line detail (stubble, wrinkles, weathering).
- **Large painted art, stages, menus**: `seedvr2-lab-bleed` stays cleaner and still faithful. Smooth input adds grain: hatching on Morrigan's skin, sand, stone and rain textures. The four effects are practically identical either way.
- **Marked keys on Lanczos**: the glow keeps its rays, the fire and noise textures keep their look, and the sign stays soft instead of getting invented letters.
- **Conclusion**: the class ladders stay on `seedvr2-lab-bleed`. Small portraits get `seedvr2-smooth` and marked keys `lanczos-alpha`, per the rules above. Whether the smooth input's grain is acceptable on small portraits is the user's call in the gallery, where both candidates of each key sit in one strip.
- The user's own decisions so far: the two NOLLIONAIRE/MILLENNIOM logos rejected for `text_damage`, and the 64x64 Ryu (`seedvr2-lab-bleed`) and Ken approved. So a clean repaint can be acceptable to the user; changed detail stays a human decision, not a threshold.

