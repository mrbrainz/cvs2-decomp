# HD art pipeline: coordinator, LAN workers, review (P132)

Processes every P113 catalogue key across several local machines, keeps every candidate, and lets only approved candidates into the pack. Everything it reads or writes under `assets/hd/` is disc-derived and gitignored; the tools, recipes and this note are tracked and hold no pixels.

| Part | Where | What |
|---|---|---|
| `tools/hd_coord.py` | the Mac with `disc/`, the exports and `assets/hd/catalogue.json` | queue, leases, candidate history, review, pack; plain python3, SQLite |
| `tools/hd_worker.py` | every processing Mac | claims jobs, runs them, returns candidates; ComfyUI venv python (numpy, Pillow) |
| `tools/hd_post.py` | worker | pre/post-processing and the checks |
| `tools/hd_recipes.py`, `tools/hd_recipes/recipes.toml`, `tools/hd_recipes/seedvr2_4x.json` | both | recipes, ladders, per-key overrides, the SeedVR2 workflow |
| local ComfyUI + SeedVR2 | each worker Mac | loopback only; never shared, never bound to the LAN |

## Commands

On the coordinator Mac (assets/hd/catalogue.json from `python3 tools/hd_catalogue.py build`):

```bash
python3 tools/hd_coord.py add-worker mini
```

```bash
python3 tools/hd_coord.py enqueue --class portrait --limit 20 --dedup
```

```bash
python3 tools/hd_coord.py serve --host 192.168.4.40
```

On each worker (the token file copied from `assets/hd/pipeline/tokens/<name>.token`, mode 600):

```bash
~/ComfyUI-Installs/ComfyUI/ComfyUI/.venv/bin/python3 tools/hd_worker.py run --coordinator http://192.168.4.40:8765 --token-file ~/.cvs2-hd/mini.token --name mini
```

Review on the coordinator Mac: `hd_coord.py candidates`, then `hd_coord.py review ID approve` or `hd_coord.py review ID reject REASON --note "..."`; `hd_coord.py report` for throughput, failure rate and review load; `hd_coord.py status` for queue and leases; `hd_coord.py requeue KEY` after fixing a quarantined key; `hd_worker.py import KEY FILE` turns a redraw or a file from any other tool into a candidate (method `manual`).

## Protocol (HTTP + JSON, coordinator port 8765)

| Call | Who | Effect |
|---|---|---|
| `POST /api/claim {methods}` | worker | 200 job (lease) or 204 nothing to do |
| `POST /api/heartbeat {job, gen}` | worker | extends the lease; 409 when the lease is gone |
| `POST /api/result {job, gen, raw, post, meta}` | worker | stores a candidate; 409 stale lease (bytes kept in `pipeline/orphans/` as evidence) |
| `POST /api/fail {job, gen, error, transient}` | worker | retry with backoff, or quarantine |
| `POST /api/spec {key}`, `POST /api/manual {key, post, meta}` | worker | manual import |
| `GET /api/status` | worker or loopback | counts and live leases |
| `GET /api/report`, `POST /api/review` | loopback only | throughput; approve/reject |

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

- Item: `pending` -> `queued` -> `running` -> `in_review` -> `approved`; back to `queued` after a rejection or an invalid candidate; `needs_manual` when the ladder is exhausted; `quarantined` after repeated failures; `follows` for duplicate sources (`enqueue --dedup`: same class, catalogue sha256 and palette), which get the representative's approved file.
- Job: `queued`, `leased`, `done`, `quarantined`.
- Candidate: `in_review`, `invalid` (a hard check failed; never reviewable, the next recipe is queued at once), `approved`, `rejected` (with reason and note).

## Review and rejection reasons

Rejecting keeps the candidate and its files and queues the next recipe on the key's ladder that has not been tried and is not weak to any reason the key was rejected for. Reasons: `halo`, `matte_fringe`, `changed_detail`, `shift_crop`, `palette_error`, `colour_drift`, `sprite_seam`, `tile_seam`, `blur_lacking_detail`, `artifact`, `text_damage`, `other`. Approving copies `post.png` to `assets/hd/pack/<key>.png` for the key and its followers; a pack file the pipeline did not write is moved to `assets/hd/pack_replaced/` first.

## Recipes

`tools/hd_recipes/recipes.toml` (schema 1; P125 recipe packs reuse it):

- `[recipe.NAME]`: `version` (bump on any change), `method` (`nearest-index`, `seedvr2`, `lanczos`, `manual`), `classes`, `params` (SeedVR2: workflow file, unet, vae, seed, colour correction), `pre` ops, `post` ops, `weak_to` (rejection reasons).
- `[ladder]`: recipe order per catalogue class. `[override."KEY"]`: per-key `ladder` and facts such as `tiles = true`.
- Pre ops: `edge_bleed px` (transparent pixels take the colour of their opaque neighbours, so a model never sees a white or black matte), `wrap_pad px` (tiled textures are padded by wrapping so the model sees across the seam). Post ops: `wrap_crop`, `exact_scale` (crop/resize to exactly 4x, noted when needed), `alpha_from_source mode` (`nearest`: 4x4 blocks; `smooth`: Lanczos-upscaled alpha thresholded, still binary; partial alpha: bilinear inside the source silhouette), `dematte ring` (edge pixels much brighter than the colour just inside take that colour), `reindex` (sprite chars: nearest palette colour among the non-zero indices in the 3x3 source neighbourhood, index 0 exactly where the source is 0), `png_rgba`, `png_indexed`.
- Methods today: `nearest-index` (sprite chars, exact), `seedvr2` (local ComfyUI, `seedvr2_4x.json`), `lanczos` (Pillow), `manual` (import). A new processor is a new method name in hd_recipes.METHODS plus an upscaler callable in hd_worker.

## Validation

Hard gates (worker, re-checked for size by the coordinator):

- PNG decodes; exactly 4x the catalogue size; no `gAMA`, `cHRM`, `iCCP`, `sRGB`, `sBIT` or `pHYs` chunk.
- Sprite chars: colour type 3, bit depth 4, `PLTE` = palette 0 of the set in order, `tRNS` = index 0 transparent and only index 0, and the index-0 mask equals the source's index-0 mask at 4x4 block level.
- Textures with binary or partial source alpha: an alpha channel, and no opaque pixel outside the source silhouette grown by one source pixel.

Soft metrics (flags shown at review): alignment (best shift in source pixels at half-pixel steps, flagged at 0.5), correlation, colour drift (mean absolute difference after box-downscaling, flagged above 12 levels), halo (edge-ring brightness against the source's, flagged above 12), sprite border index match (flagged below 90%; the 4-pixel band where neighbouring chars of a frame meet), tile seam ratio for `tiles` keys (wrap-edge difference against the source's, flagged above 1.5). Which textures tile is UNVERIFIED until P133 records the GS wrap mode; the pilot sets it by override.

## Gallery (follow-up)

The dashboard gallery (`tools/dashboard-tauri/core/src/gallery.rs`) today shows `assets/hd/pack/` against the originals. For review it should read the coordinator's candidates (`GET /api/report`, a candidate list route, files under `assets/hd/candidates/<key>/<id>/`): a strip of candidates per card with state, recipe, method, worker, hard failures and soft flags; compare any candidate against the original in the existing modes; approve, or reject with a reason from the list above and a note, through `POST /api/review` (loopback). Until then review runs from the CLI with the files opened directly. Ticket: P134.

## LAN access and storage

- The coordinator binds the address given (`127.0.0.1` by default; the Mac's LAN address for workers), answers only loopback and private (RFC 1918 / ULA) clients, and needs a per-worker bearer token on worker calls (stored as sha256; tokens live in `assets/hd/pipeline/tokens/`, mode 600). Review and report are loopback only. No TLS: LAN only, never port-forwarded.
- Each worker refuses a ComfyUI address that is not loopback; ComfyUI's own database and outputs stay on its machine (inputs go to its `input/cvs2_hd/`, outputs to `output/cvs2_hd/`).
- Coordinator storage: `assets/hd/pipeline/coord.db`, `assets/hd/candidates/<key>/<id>/{raw.png, post.png, meta.json}`, `assets/hd/pack/`, `assets/hd/pack_replaced/`, `assets/hd/pipeline/orphans/`. Worker spool: `~/Library/Caches/cvs2-hd-worker/<name>/`.

## Pilot (2026-11-25)

See the HISTORY entry and P132's note for the two-machine run; numbers are filled in below once measured.
