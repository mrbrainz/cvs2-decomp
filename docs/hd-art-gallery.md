# HD art gallery (P126, P127, P134, P138)

The HD art gallery is a page inside the native dashboard app (`tools/dashboard-tauri`, docs/matching-dashboard.md). It shows every image in scope for upscaling next to its upscaled version, and it is where HD pipeline candidates are reviewed. It has no web server of its own: the app serves the page, its index and the images itself (`core/src/gallery.rs`). Everything it shows is disc-derived and gitignored.

Two kinds of upscale appear in it:

- **Pack files** (`assets/hd/pack/<key>.png`): the accepted upscales. They are what the game would load. They get there by approving a candidate, or by copying a file in by hand (section 4).
- **Candidates** (`assets/hd/candidates/<key>/<id>/`): what the HD pipeline produced (docs/hd-pipeline.md). Each waits for your approve or reject. The gallery shows them only while the coordinator is running.

## Everyday use

1. Open the dashboard app (`tools/dashboard-tauri/target/release/bundle/macos/CVS2 Matching Dashboard.app`) and click **HD art gallery** in the header (next to Backlog board). The link only appears when the checkout has `docs/hd-gallery.html`. The Python dashboard has no gallery.
2. The first open of a session scans the exports, which takes a few seconds for about 178,000 images. After you add or change files by hand, press **rescan**.
3. Pick a group in the sidebar: one AFS02 texture entry, or one character sprite set. The bar under each group shows how much of it has a pack file.
4. Narrow the cards with the toolbar:
   - The **class** list (portrait, char_sprite, menu, hud_font, effect, stage, ...) comes from the catalogue.
   - The **state** list: *all*, *upscaled* (has a pack file), *missing*, *issues* (the pack file breaks a file rule, section 3), *candidates in review*, *outliers, worst first*, *any candidate*, *calibration sample to review*, *audit sample to review*, *rejected candidates*.
   - The **size** slider sets the card size.
5. Each card shows the original on the left (pixels kept sharp) and the pack file on the right ("not yet" when there is none). Below that: name, size, source format and transparency, then any problems in orange. An orange border means the pack file breaks a rule.
6. Click a card to open the **compare view** (below). Press Esc or **close** to go back.

**Unmatched HD files** in the sidebar lists files under `assets/hd/pack/` whose path matches no original. That is usually a typo or a wrong folder.

## Reviewing pipeline candidates step by step

1. **Start the coordinator** on the coordinator Mac. It owns the candidate list and makes every change.
   ```bash
   tools/hd_pipeline.sh start coord --local
   ```
   That runs it on this Mac only, which is enough for review. With the workers running (`tools/hd_pipeline.sh start`), review works the same way. Check it with `tools/hd_pipeline.sh status`.
2. **Open the gallery** and set the state filter to **candidates in review**. The line next to the buttons says `coordinator 127.0.0.1:8765: N in review here`. If it says *coordinator offline*, go back to step 1.
3. **Read the strip** under each card. There is one tile per candidate for that image, oldest first:
   - **#id and state.** *In review* (blue border) is waiting for you. *Approved* (green) is the one in the pack. *Rejected* (grey) shows its reason. *Invalid* (red) failed a hard check and was never offered for review.
   - **recipe · method**: how it was made, for example `seedvr2-lab-bleed · seedvr2` or `nearest-index`.
   - **worker** (which Mac) and the processing time.
   - **✗ lines** are hard-check failures, such as a wrong size, a palette broken on a sprite char, or lost transparency. **⚑ lines** are soft flags worth a closer look: colour drift, halo, shift, sprite border match, tile seam. A tile without flags can still be wrong. For example, SeedVR2 changed Ken's expression on a portrait and nothing flagged it.
4. **Open a candidate.** Click its tile. (Clicking the card itself opens the candidate waiting for review; when none waits, the pack file, or the newest candidate if there is no pack file.)
   - The candidate takes the place of the upscale in the compare view.
   - The buttons above the details switch between **pack file** and each candidate. The last button switches between `post.png` (the cleaned-up file that would go into the pack) and `raw.png` (the model's own output), so you can see what post-processing changed.
   - The details line shows state, recipe, method, worker, time, size and the candidate's folder. Below it are the hard checks, the soft flags and the post-processing notes.
5. **Compare it with the original.**
   - Use **wipe** for edges and shape, **difference** for shifts and colour changes, and **blend** for a general look.
   - Zoom to 2x or 4x with **original pixel grid** on, to see whether outlines still sit on the original pixels.
   - Read the alignment score under the image. Below 100 means a shift.
   - For a sprite char, also look at the set's `frames/` export, since chars are pieces of a frame and must still meet their neighbours.
6. **Decide.**
   - **Approve** copies `post.png` into `assets/hd/pack/` for this image and every duplicate that follows it. A pack file the pipeline did not write is moved to `assets/hd/pack_replaced/` first.
   - **Reject**: pick a reason (below), optionally add a note, and press **reject**. The candidate and its files are kept. The coordinator queues the next recipe on this image's list that has not been tried and is not known to cause that problem. When none is left, the image becomes `needs_manual`.
   - The yellow line under the buttons says what happened, for example `approved #42: pack file written for 1 key(s)` or `rejected #16 (changed_detail): next recipe lanczos-alpha queued`. The card updates in place; no rescan is needed.
   - Only candidates in review can be decided. The buttons are greyed out for the others, and also when the coordinator is offline.
7. **Repeat** for the next card. Close the view between cards, or click another tile.
8. **Check the totals** with `tools/hd_pipeline.sh report`. It shows reviews, approved and rejected, reasons, time per review, and an estimate for the work still waiting. **Stop** with `tools/hd_pipeline.sh stop`.

Time per review is the time the candidate was on screen in the compare view, added up over every time you opened it and paused while the window is hidden. It is sent with your decision.

### Review queues from the keyboard (P138)

Automatic approval (docs/hd-pipeline.md) leaves two queues for a person. With no card open:

| Key | Does |
|---|---|
| **O** | filter *outliers, worst first*: candidates in review that miss the thresholds of the policy for their class and recipe |
| **U** | filter *audit sample to review*: the automatic approvals picked at random for audit |
| **N** or **→** | open the first card to decide |

Then **A** approves (audit: passes), **1**..**=** picks a reason and **R** rejects (audit: fails). Each decision opens the next one (another queued candidate of the same card first, then the next card), loading more cards when needed. **Esc** closes.

- The order is the size of the worst miss as a share of its limit: colour drift 12 over a limit of 8 is 50%; a correlation of 0.90 under 0.95 is 100% (the room above the limit is 0.05); every changed word counts 100%. The card and the details line show the failing metrics after a **▲**, worst first. A candidate whose check did not run (no text check on that worker) has no number and comes last.
- A policy counts whether it is on or off. Candidates no policy covers (generative portraits, `lanczos-alpha`) have no thresholds, so they are only under *candidates in review*. Character sprites are outside the HD scope and never in the outlier queue.
- A coordinator started before P138 reports no outliers; the gallery then says to restart it.

| Reason | Use it when |
|---|---|
| `halo` | a bright or dark rim around the outline that the original does not have |
| `matte_fringe` | leftover background colour (white or black) along transparent edges |
| `changed_detail` | the drawing changed: face, expression, hands, logo shapes, anything that is not the original art |
| `shift_crop` | the image moved or lost a strip at an edge (the alignment score or **difference** shows it) |
| `palette_error` | sprite char colours or indices wrong: a palette swap in the game would look broken |
| `colour_drift` | overall colours or brightness moved away from the original |
| `sprite_seam` | the char no longer meets its neighbours in the frame |
| `tile_seam` | a repeating texture shows a seam where it wraps |
| `blur_lacking_detail` | soft or smeared, no better than a plain resize |
| `artifact` | noise, stray pixels, smudges or patterns the original does not have |
| `text_damage` | letters or numbers misshapen or unreadable |
| `other` | anything else; say what in the note |

The gallery never writes the coordinator's database. It reads candidates from the coordinator's loopback `GET /api/candidates`, reads candidate images from their folders, and sends decisions to `POST /api/review` (`CVS2_HD_COORD`, default `127.0.0.1:8765`). Approving and rejecting is a human call. Review from the CLI is still possible: docs/hd-pipeline.md.

## Compare view

- **Side by side**: the original and the upscale next to each other.
- **Wipe**: the upscale laid over the original, which is scaled up to the same size with sharp pixels. Drag on the image or move the slider: the original is left of the yellow line, the upscale right of it.
- **Blend**: the slider sets the upscale's opacity.
- **Difference**: matching pixels go dark. A shifted upscale shows bright doubled edges.
- **Zoom** (fit, 1x, 2x, 4x). **Original pixel grid** draws one magenta cell per original pixel, so you can see whether edges still sit on the original pixel boundaries.
- **Score alignment** in the toolbar scores every loaded card that has a pack file and adds a badge. The info line counts the misaligned ones.

### Alignment score

Measured in the page when the view opens, for the pack file or the candidate on screen.

- The original is scaled up with sharp pixels to the upscale's size, and both are reduced to at most 256 px. The upscale is then shifted up to two original pixels in each direction to find the shift that correlates best (brightness over grey, so transparency counts), refined below one pixel by a parabola fit.
- It reports that best shift in original and upscaled pixels, the silhouette IoU (overlap of opaque pixels at zero shift; n/a for fully opaque images) and the correlation at zero and at the best shift.
- **Score** = 100 x (1 - shift distance in original pixels), floor 0. 100 means no measurable shift; a shift of one original pixel scores 0. A card is flagged when the shift is 1/4 original pixel (1 upscaled pixel at 4x) or more, at the search limit, or the IoU is below 0.9.
- Checked on 2026-11-24 with planted shifts: exact 4x nearest-neighbour 100; shifted (1, 0) measured +1.00, +0.00; (0.5, -0.5) measured +0.50, -0.50; (2, 1) on a 256 px texture measured +2.03, +1.04; a smoothed resize 100.
- The score measures position only, not quality: a blurry or recoloured upscale that sits in the right place still scores 100.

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
