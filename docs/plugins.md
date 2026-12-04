# Plugins: format, install location, enabled list (P141)

Plugins are add-ons that change how the port looks or plays: the 4K upscale (P141), the 4K sprite and texture
pack (P114) and gameplay packs such as a PRO pack. The vanilla port (no plugins) is the P68 parity reference;
plugins do not have to keep the P68 hashes (user, 2026-11-27).

A plugin is **data, not code**: a folder with a `plugin.json` manifest and its files. The player (`cvs2`) never loads
a library from a plugin. Plugins are installed, removed, enabled and disabled by the launcher (cross-platform Tauri
app, port backlog); the player only reads what the launcher wrote. Nothing in a plugin is committed if it is derived
from the disc (texture packs live outside the repo, see docs/hd-pipeline.md).

`plugin.json` is the only plugin manifest format. The P26 `plugin.toml` loader and native plugin libraries were retired
(TD-112, 2026-12-03); port/shims/host_plugin.c keeps only the in-process hook dispatcher (frame, render scale,
texture upload, file open / VFS overlay, HLE override, input) for built-in plugins of the native slice runtime.

## Where they live

| Path | What |
|---|---|
| `<save dir>/plugins/<id>/plugin.json` | an installed plugin; `<save dir>` is the P90 save path (`port_save_dir()`: SDL preference dir, `PORT_SAVE_DIR`, or portable `save/`), on macOS `~/Library/Application Support/cvs2/` |
| `<save dir>/plugins.json` | which installed plugins are on: `{"format": 1, "enabled": ["cvs2-4k-upscale"]}` |
| `CVS2_PLUGIN_DIR=<dir>` | searched instead of `<save dir>/plugins` (dev folders) |

The folder name must equal the manifest `id`. An enabled id that is not installed, a refused manifest or a broken
`plugins.json` is logged to `game.log` and skipped; the game then runs as if that plugin were off.

## plugin.json (format 1)

| Field | Type | Meaning |
|---|---|---|
| `format` | number | manifest format; the player refuses a newer one ("update the game") |
| `game` | string | must be `SLUS-20246` |
| `id` | string | lower-case letters, digits, `- _ .`; equals the folder name |
| `name`, `version` | string | shown by the launcher and in game.log |
| `kind` | string | `render` (P141), `texture-pack` (P114), `gameplay` (P147, native port only) |
| `min_engine` | number | plugin engine API it needs (this build: 1) |
| `description`, `author`, `url`, `conflicts` | optional | for the launcher (`url`: the author's page; `conflicts`: list of ids) |
| `render` | object | `kind: render` only, see below |

At most one render plugin is active: when several are enabled the first by id applies and the others are logged as
not used. `texture-pack` manifests load as in P114 below. `gameplay` plugins run in the native source port only
(user, 2026-12-03); the recomp player validates and lists them but does not apply them.

### render

| Field | Values | Effect |
|---|---|---|
| `render_scale` | `1`-`5`, `fit` (default) | GS GPU backend render scale (P143); `fit` = smallest whole multiple of 448 lines covering the window's display, shrunk to fit (3x on 1080 lines, 5x on 2160) |
| `texture_filter` | object `{ "sprite": mode, "poly": mode }` | per draw class: `sprite` = 2D draws: GS sprites (PRIM 6), UV-addressed (FST) triangles and STQ triangles with one q on all three vertices (the fighters are STQ triangle strips at constant q; HUD, menus, flat backdrop layers); `poly` = perspective triangles (3D stage geometry) |

Modes: `native` (the game's own GS filter, default), `nearest`, `bilinear` (GS bilinear, four samples),
`scale2x` / `scale4x` (the decoded texture is upscaled with Scale2x once or twice when it is decoded, then sampled
nearest per sub-texel). Textures are decoded per CLUT (the cache key includes the palette contents), so palette
swaps stay live, and Scale2x only copies existing texel values, so palette colours and alpha tests are exact.
Upscaled textures are capped at 2048 x 2048 texels (16 MiB); larger ones get fewer passes. The shipped 4K plugin uses 2D `nearest` (user choice: `bilinear` smears sprites and leaves gaps at the edges of
the 16 x 16 sprite cells), 3D `bilinear`.

## Gameplay plugins (P147)

A gameplay plugin changes the game's rules. It is still data: the code of each rule set is built into the native port
and switched on by the plugin. Read by `port/shims/host_gameplay.c` (`port_gameplay.h`): at most one gameplay plugin
is active (the first enabled by id; others are logged as not used); a refused one is logged and the game runs vanilla.

| Field (`gameplay` object) | Meaning |
|---|---|
| `rules` | built-in rule set: `pro` (docs/pro-rules.md); omitted = data changes only; any other value refuses the plugin |
| `afs` | list of `{ "archive": 0-3, "dir": "<folder in the pack>", "entries": [fid, ...] }`: entry `fid` of `AFS<archive>.AFS` is read from `<dir>/<fid>.bin` instead of the disc (`ADXF_OpenAfs`) |
| `data_patches` | file in the pack: ELF data written at PS2 addresses over the guest image at start-up: `"CVS2DP\x01\x00"`, u32 count, then per patch u32 address, u32 length, bytes, zero padding to 4 (little-endian) |

**CvS2 PRO** (`cvs2-pro`, rules `pro`): Capcom vs. SNK 2 PRO by Justin Gibbins
(https://romhackplaza.org/romhacks/capcom-vs-snk-2-pro-playstation-2/). It is downloadable from the separate
distribution repo (cvs2-mods/cvs2-mods releases, https://cvs2-mods.github.io/cvs2-mods/), redistributed with the
author's permission (user, 2026-12-04; P187); like every disc-derived pack it is never committed here. The release is
built by `python3 tools/plugin_pro_pack.py --iso <retail.iso> [--out DIR]` (synced to that repo as
`plugins/cvs2-pro/build_pro_pack.py`), which applies the PRO xdelta and writes `<save dir>/plugins/cvs2-pro` by default
(41 AFS02 entries, 78 data patches; needs `xdelta3`). Enable it in `plugins.json`.

## Texture packs (P114)

A texture pack is a plugin folder with `kind: "texture-pack"`, the HD pipeline's `manifest.json` and one
`<key>.png` per P113 key (catalogue keys: `tex/afs02_000_0`, `ss/349/chars/0000_64x64`). The pipeline writes the
pack's `plugin.json` with every manifest rewrite (`hd_coord.py manifest`, docs/hd-pipeline.md), keeping fields
edited by hand. Pack pixels are disc-derived: a pack is never committed.

`texture_pack` object:

| Field | Values | Meaning |
|---|---|---|
| `scale` | whole number 2-8 | every PNG is scale x its original's size |
| `content` | `recipe-built` (default from the pipeline), `art` | `art` when any file is a manual import |
| `manifest` | file name, default `manifest.json` | the per-key manifest in the pack folder |

`manifest.json` (schema 1, docs/hd-pipeline.md "Pack manifest"): `entries` maps each key to its record; the player
reads `post_sha256` (sha256 of the PNG file) and ignores the other fields. Keys are relative paths of
`[A-Za-z0-9_.-/]` with no `..`.

The loader (port/recomp/texpack.cpp) refuses the whole pack, with a message in game.log, when `plugin.json` is
missing or invalid, the game is not SLUS-20246, the kind is not texture-pack, the manifest is missing, not JSON, of
a newer schema, without `entries`, or has a bad key or `post_sha256`. Otherwise it answers per key, reading and
hashing each PNG on its first lookup: `hd` (path and size), or a fallback to the original: `not in pack`, `file
missing`, `sha256 differs from the manifest`, `not a PNG`, `wrong size` (not scale x the original). The first five
fallbacks of each kind are logged. Drawing the HD images is P144.

### Finding pack images in GS memory (P144)

The game uploads raw palette indices, so the pack carries `index.json` (written by `tools/hd_pack_index.py` from the
disc; run it after approvals change the pack). Per key it lists tiles `[x, y, w, h, hash]`: hash = FNV-1a 64 over the
tile's indices, one byte a texel, after `w & 255, w >> 8, h & 255, h >> 8`; one-index (blank) tiles are left out.
- `tex/...` TIM2 pictures: one tile, the whole picture, found at the texture's origin (TEX0 points at the picture).
- `ss/...` sprite chars: one tile per 16 x 16 cell (8 x 8 when the char is not a multiple of 16). The sprite cache
  stores chars as cells in its T4 128 x 128 pages, each aligned to its size (st00 fight: 8 x 8 cells of the Ryu and
  Kyo chars covered every non-blank block of 60 dumped pages; whole 32/64 chars only about half).

In present mode (`CVS2_GS_GPU=on`) the GS GPU backend decodes each T4/T8 texture's indices (identity CLUT), hashes
the origin regions (sizes w, h with w <= TW < 2w, likewise h) and, for T4, every aligned 16 and then 8 block, and on
a hit draws the pack image's tile at scale x over a scale x copy of the texture (the class filter's Scale2x, then
nearest). Indexed pack PNGs take the draw's CLUT, so palette swaps stay live; RGBA PNGs get alpha `(a + 1) / 2` back
in the GS range (exports wrote `min(255, 2a)`). Tiles whose key falls back keep the original texels. Decoded images
are cached (`CVS2_TEXPACK_CACHE_MB`, default 768). `CVS2_TEXPACK_DEBUG=<dir>` dumps the first 400 decoded index pages
and logs hits per texture. Compare mode and the CPU raster never use the pack.

`tools/hd_test_pack.py --out DIR --sets 349,397 --classes stage,hud_font,effect [--drop-every N]` builds a test
pack from the disc (Scale2x twice on the indices, indexed PNGs) for checking substitution without AI art.

At most one texture pack is active (first enabled by id). The player passes its folder as `CVS2_TEXPACK`; setting
`CVS2_TEXPACK=assets/hd/pack` directly (player or probe) loads a dev folder, which needs the same `plugin.json`.



The effective render scale is `--render-scale` for this run, else game.ini `render_scale` above 1, else the active
render plugin's, else 1. game.ini writes `auto` for 1. `--plugins off` runs once without plugins; `--plugins list`
prints installed plugins with their state and refusal reasons, then exits. `CVS2_GS_TEXFILTER` (for example
`sprite=scale4x,poly=bilinear`) set in the environment wins over the plugin's filters.

The shipped manifest is port/plugins/cvs2-4k-upscale/plugin.json. Tests: `python3 tools/test_recomp_plugins.py`
(generated fixtures).
