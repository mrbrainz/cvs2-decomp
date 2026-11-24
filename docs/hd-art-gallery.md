# HD art gallery (P126, P127)

The HD art gallery is a page in the native dashboard app (`tools/dashboard-tauri`, docs/matching-dashboard.md). It lists every image in scope for upscaling and shows each original next to its upscaled version once that file exists. There is no separate web server: the app answers the page, its index and the images in-process (`core/src/gallery.rs`). Everything it reads is disc-derived and gitignored.

## Open it

Double-click `Matching Dashboard.command` and click **HD art gallery** in the header (next to Backlog board). The link appears when the checkout has `docs/hd-gallery.html`. The Python dashboard server has no gallery.

- **Sidebar:** progress per group, either one AFS02 texture entry or one sprite set.
- **Filter:** all, upscaled, missing, issues; plus a card-size slider.
- **Cards:** original on the left (nearest-neighbour), upscale on the right. Click a card for a large side-by-side view.
- **Rescan:** press it after adding files. The first open of a session scans the exports (a few seconds for about 178,000 files).
- **Unmatched HD files:** files under the HD folder whose path matches no original.

The folders are fixed: originals under `assets/`, upscales under `assets/hd/pack/`, expected scale 4x.

## 1. Export the originals (once per machine, needs `disc/`)

```bash
python3 tools/tex.py afs 2 assets/tex
```

```bash
python3 tools/ss.py scan > try/scratch/hd_gallery/ss_scan.txt
```

```bash
cut -d: -f1 try/scratch/hd_gallery/ss_scan.txt | while read s; do python3 tools/ss.py dump "$s" "assets/ss/$s"; done
```

`tex.py` writes 1,171 TIM2 PNGs to `assets/tex/` (about 30 s); `ss.py` writes 73 sprite sets to `assets/ss/<set>/` (about 3 min). As measured on 2026-11-24 that is 178,537 images in scope: 1,171 textures and about 177,000 sprite chars. Each set also has:

- `chars/` is what gets replaced;
- `frames/` holds composited animation frames for reference only (several chars, offsets and flips);
- `palettes.png` holds 16 palettes of 16 colours, one per row.

Known export gaps (ss.py, TD-106, 2026-11-24): all 73 sets dump without exception. Chars or frames that do not resolve (key outside the char table, empty 0-height header, data past the set body) are skipped and listed with evidence in `<set>/skipped.txt`. About 23 sets (e.g. 338, whose frames use keys 41/1536/3072 against a 4-char table) have frames that do not decode as {dx,dy,attr,char} parts, so their reference frames are missing; their chars are exported. Their frame layout is unverified (UNVERIFIED).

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
- Textures keep their size class; their colour type is shown but not checked until the P113 catalogue records each source format.
- Chars are pieces of frames. Check edges against `frames/` so neighbouring pieces still meet without seams.

The full art spec (direction, distribution rule, machine- versus hand-made flag) is P115's `assets/hd/SPEC.md`; where it differs, it wins and this page should follow.

## 4. Workflow for an image model or artist

1. Pick a group in the gallery (for example one sprite set) and filter **missing**.
2. Read the originals from `assets/`, write the upscales to the mapped path under `assets/hd/pack/`.
3. Press **rescan** and filter **issues**. Fix anything flagged in orange (wrong scale, not indexed, unreadable PNG) and clear the unmatched list.
4. Compare side by side at a large card size and in the modal. Look for seams, lost outlines and colour drift.

Never commit anything under `assets/` (CONTEXT.md Hard rules). The finished art becomes a separately installed plugin pack (P114), never part of the repo.
