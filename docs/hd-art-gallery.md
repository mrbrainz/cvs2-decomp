# HD art gallery (P126)

`tools/hd_gallery.py` is a local viewer for the 4K/HD art work (port backlog phase Q10). It lists every image in scope for upscaling and shows each original next to its upscaled version once that file exists. Everything it reads is disc-derived and gitignored; the server binds 127.0.0.1 only.

## Run it

```bash
python3 tools/hd_gallery.py serve
```

Open http://127.0.0.1:8765/. The sidebar shows progress per group (one AFS02 entry of textures, or one sprite set). The filter switches between all, upscaled, missing and issues. Click a card for a large side-by-side view and press **rescan** after adding files. For a terminal summary run `python3 tools/hd_gallery.py summary`. Options: `--hd DIR` (upscales folder, default `assets/hd/pack`), `--orig DIR` (exports, default `assets`), `--scale N` (expected factor, default 4; `0` accepts any integer factor), `--port`.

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

Known export gaps (ss.py, 2026-11-24): set 338 exports only 1 of 4 chars, and 23 sets stop part-way through `frames/` (char index out of range), so their reference frames are incomplete; their chars are complete.

## 2. Where upscaled files go

An upscale has **the same relative path** under `assets/hd/pack/` as its original under `assets/`:

| Original | Upscale |
|---|---|
| `assets/tex/afs02_517_m120_0.png` | `assets/hd/pack/tex/afs02_517_m120_0.png` |
| `assets/ss/433/chars/0002_64x32.png` | `assets/hd/pack/ss/433/chars/0002_64x32.png` |

Keep the file name exactly, including the size suffix of the original. A file that matches no original shows under **unmatched HD files** (usually a typo or wrong folder). Use `--hd` to point the gallery at another folder, for example one model's batch, without moving files.

## 3. File rules the gallery checks

- PNG only, exactly N x the original in both directions (N = `--scale`, default 4). A 64x32 char becomes 256x128.
- Sprite chars must be **indexed** PNGs (colour type 3) with at most 16 colours (4-bit). Use the set's palette 0 (row 0 of `palettes.png`) in its original order, with index 0 transparent and no new colours. The game swaps the palette at run time (colour selects, flashes), so each pixel must keep the original palette *index*. RGB output breaks every palette swap.
- Textures keep their size class; their colour type is shown but not checked until the P113 catalogue records each source format.
- Chars are pieces of frames. Check edges against `frames/` so neighbouring pieces still meet without seams.

The full art spec (direction, distribution rule, machine- versus hand-made flag) is P115's `assets/hd/SPEC.md`; where it differs, it wins and this page should follow.

## 4. Workflow for an image model or artist

1. Pick a group in the gallery (for example one sprite set) and filter **missing**.
2. Read the originals from `assets/`, write the upscales to the mapped path under `assets/hd/pack/` (or your own folder plus `--hd`).
3. Press **rescan** and filter **issues**. Fix anything flagged in orange (wrong scale, not indexed, unreadable PNG) and clear the unmatched list.
4. Compare side by side at a large card size and in the modal. Look for seams, lost outlines and colour drift.

Never commit anything under `assets/` (CONTEXT.md Hard rules). The finished art becomes a separately installed plugin pack (P114), never part of the repo.
