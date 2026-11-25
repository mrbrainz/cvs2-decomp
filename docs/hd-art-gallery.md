# HD art gallery (P126, P127)

The HD art gallery is a page in the native dashboard app (`tools/dashboard-tauri`, docs/matching-dashboard.md). It lists every image in scope for upscaling and shows each original next to its upscaled version once that file exists. There is no separate web server: the app answers the page, its index and the images in-process (`core/src/gallery.rs`). Everything it reads is disc-derived and gitignored.

## Open it

Double-click `Matching Dashboard.command` and click **HD art gallery** in the header (next to Backlog board). The link appears when the checkout has `docs/hd-gallery.html`. The Python dashboard server has no gallery.

- **Sidebar:** progress per group, either one AFS02 texture entry or one sprite set.
- **Filter:** all, upscaled, missing, issues, candidates in review, any candidate; plus a card-size slider.
- **Cards:** original on the left (nearest-neighbour), upscale on the right. Click a card for a large side-by-side view.
- **Rescan:** press it after adding files. The first open of a session scans the exports (a few seconds for about 178,000 files).
- **Unmatched HD files:** files under the HD folder whose path matches no original.

- **Compare view:** clicking a card opens it large with four modes.
  - *Side by side*: the two images next to each other.
  - *Wipe*: the upscale laid over the original scaled up to the same size (nearest neighbour). Drag on the image or move the slider: original on the left of the yellow line, upscale on the right.
  - *Blend*: the slider sets the upscale's opacity.
  - *Difference*: matching pixels go dark; a shifted upscale shows bright doubled edges.
  - *Zoom* (fit, 1x, 2x, 4x) and *original pixel grid* draw one magenta cell per original pixel, so you can see whether edges still sit on the original pixel boundaries.
- **Alignment score:** measured when the view opens, in the page.
  - The original is scaled up nearest-neighbour to the upscale's size, both are reduced to at most 256 px, and the upscale is shifted up to two original pixels in each direction to find the shift that correlates best (brightness over grey, so transparency counts). Sub-pixel by parabola fit.
  - It reports that best shift in original and upscaled pixels, the silhouette IoU (overlap of opaque pixels at zero shift; n/a for fully opaque images) and the correlation at zero and at the best shift.
  - **Score** = 100 x (1 - shift distance in original pixels), floor 0: 100 means no measurable shift; a one-original-pixel shift scores 0. A card is flagged when the shift is 1/4 original pixel (1 upscaled pixel at 4x) or more, at the search limit, or IoU is below 0.9.
  - Checked on 2026-11-24 with planted shifts: exact 4x nearest-neighbour 100; shifted (1, 0) measured +1.00, +0.00; (0.5, -0.5) measured +0.50, -0.50; (2, 1) on a 256 px texture measured +2.03, +1.04; a smoothed resize 100.
  - The score measures position only, not quality: a blurry or recoloured upscale that sits in the right place still scores 100.
- **Score alignment** (toolbar) scores every loaded upscaled card and adds a badge; the info line counts the misaligned ones.
- **Pipeline candidates (P134):** with the HD coordinator running (`python3 tools/hd_coord.py serve`, docs/hd-pipeline.md), each card shows a strip of its candidates: number and state (in review blue, approved green, rejected grey, invalid red), recipe, method, worker, seconds, hard-check failures (✗) and soft flags (⚑). The info line says whether the coordinator answered and how many candidates wait.
  - Click a candidate to open it in the compare view in place of the pack file (all four modes, grid and alignment score). Buttons above the details switch between the pack file and each candidate, and between `post.png` (what would go into the pack) and `raw.png` (the model's output).
  - **Approve** copies the candidate into `assets/hd/pack/` for the key and its duplicates; **reject** needs a reason from the coordinator's list and takes an optional note, keeps the candidate and queues the next recipe. Only candidates in review can be decided; the answer line says what the coordinator did.
  - The time the candidate was on screen goes with the decision, so `hd_coord.py report` shows time per review.
  - The gallery never writes the coordinator database: it asks the coordinator over loopback (`CVS2_HD_COORD`, default `127.0.0.1:8765`).

The folders are fixed: originals under `assets/`, upscales under `assets/hd/pack/`, expected scale 4x.

## 1. Export the originals (once per machine, needs `disc/`)

```bash
python3 tools/tex.py afs 2 assets/tex
```

```bash
python3 tools/tex.py png disc/FONT8_8.TM2 assets/tex
```

```bash
python3 tools/ss.py scan > try/scratch/hd_gallery/ss_scan.txt
```

```bash
cut -d: -f1 try/scratch/hd_gallery/ss_scan.txt | while read s; do python3 tools/ss.py dump "$s" "assets/ss/$s"; done
```

`tex.py afs` writes 1,170 TIM2 PNGs to `assets/tex/` (about 30 s) and `tex.py png` adds `FONT8_8_0.png` from the disc root; `ss.py` writes the 48 character sprite sets (AFS02 entries 349..490) to `assets/ss/<set>/` (about 3 min). That is 178,440 images in scope: 1,171 textures and 177,269 sprite chars (catalogue, 2026-11-25). Exports made with tex.py before 2026-10-27 can hold `afs02_508_b24e_0.png`, a false embedded-TIM2 hit; the gallery lists it under exports not in the catalogue, delete it. Each set also has:

- `chars/` is what gets replaced;
- `frames/` holds composited animation frames for reference only (several chars, offsets and flips);
- `palettes.png` holds 16 palettes of 16 colours, one per row.

Export notes (2026-11-24): all 48 sets dump without exception; chars or frames that do not resolve would be listed in `<set>/skipped.txt`. Exports made before the scan fix also contain 25 false sets (ss/303..ss/343, 4 chars each, blank in the gallery because their "palettes" have no opaque colours); delete or move those folders and rescan. See docs/assets.md Sprite sets.

Then build the catalogue (about 18 s; reads `disc/`, writes gitignored `assets/hd/catalogue.json`) and check the exports against it:

```bash
python3 tools/hd_catalogue.py build
```

```bash
python3 tools/hd_catalogue.py check
```

With the catalogue present the gallery takes its item list, sizes, groups, usage class, source format and source alpha from it: the sidebar labels each group with its class (and the character for portraits and sprite sets), the toolbar gets a class filter, and the totals show catalogue keys with no export and exports with no key. Without it the gallery falls back to scanning the export folders.

## Catalogue keys

A key is the export path under `assets/` without `.png`; the HD file for it is the same path under `assets/hd/pack/` with `.png`. Keys depend only on the disc bytes (entry index, container part, embedded offset, picture or char index), so every copy of SLUS-20246 gives the same keys; `sha256` (over the TIM2 picture block, or W/8, H/8 and the 4bpp indices of a char) lets a pack check it is applied to the same source. A different release (CvS2 Pro, P131) needs its own mapping.

| Export path | Key | Meaning |
|---|---|---|
| `assets/tex/afs02_017_0_0.png` | `tex/afs02_017_0_0` | AFS02 entry 17, offset-table part 0, TIM2 picture 0 |
| `assets/tex/afs02_517_m120_0.png` | `tex/afs02_517_m120_0` | entry 517 has no part table: TIM2 at offset 0x120 of the Meltw-unpacked entry (`m`; no `m` = raw entry), picture 0 |
| `assets/tex/afs02_229_39_0.png` | `tex/afs02_229_39_0` | entry 229, part 39, picture 0 (parts nest: `_i_j`) |
| `assets/tex/FONT8_8_0.png` | `tex/FONT8_8_0` | disc root FONT8_8.TM2, picture 0 |
| `assets/ss/433/chars/0002_64x32.png` | `ss/433/chars/0002_64x32` | sprite set in AFS02 433 (chr 28, Yuri), char 2, 64x32 |

`tools/hd_catalogue.py diff A B` compares two catalogues key by key and hash by hash; two fresh exports and builds on 2026-11-25 gave identical catalogues and byte-identical export trees. Usage classes and their evidence: docs/assets.md "HD art catalogue".

## 2. Where upscaled files go

An upscale has **the same relative path** under `assets/hd/pack/` as its original under `assets/`:

| Original | Upscale |
|---|---|
| `assets/tex/afs02_517_m120_0.png` | `assets/hd/pack/tex/afs02_517_m120_0.png` |
| `assets/ss/433/chars/0002_64x32.png` | `assets/hd/pack/ss/433/chars/0002_64x32.png` |

Keep the file name exactly, including the size suffix of the original. A file that matches no original shows under **unmatched HD files** (usually a typo or wrong folder). To review one model's batch on its own, keep the batches in separate folders and copy the one you want into `assets/hd/pack/`, then rescan.

## 3. File rules the gallery checks

- PNG only, exactly 4x the original in both directions. A 64x32 char becomes 256x128.
- Sprite chars must be **indexed** PNGs (colour type 3) with at most 16 colours (4-bit). Use the set's palette 0 (row 0 of `palettes.png`) in its original order, with index 0 transparent and no new colours. The game swaps the palette at run time (colour selects, flashes), so each pixel must keep the original palette *index*. RGB output breaks every palette swap.
- Textures keep their size class. With the catalogue, an upscale of an original with transparency (source alpha binary or partial) must keep an alpha channel: RGB or grey output is flagged. The source format (PSMT8, RGBA32, PSMT4 for chars) is shown on each card; texture colour type rules beyond that wait for P115's SPEC.md.
- Chars are pieces of frames. Check edges against `frames/` so neighbouring pieces still meet without seams.

The full art spec (direction, distribution rule, machine- versus hand-made flag) is P115's `assets/hd/SPEC.md`; where it differs, it wins and this page should follow.

## 4. Workflow for an image model or artist

1. Pick a group in the gallery (for example one sprite set) and filter **missing**.
2. Read the originals from `assets/`, write the upscales to the mapped path under `assets/hd/pack/`.
3. Press **rescan** and filter **issues**. Fix anything flagged in orange (wrong scale, not indexed, unreadable PNG) and clear the unmatched list.
4. Compare side by side at a large card size and in the modal. Look for seams, lost outlines and colour drift.

Never commit anything under `assets/` (CONTEXT.md Hard rules). The finished art becomes a separately installed plugin pack (P114), never part of the repo.
