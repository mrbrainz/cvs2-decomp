# Plugins: format, install location, enabled list (P141)

Plugins are add-ons that change how the port looks or plays: the 4K upscale (P141), the 4K sprite and texture
pack (P114) and gameplay packs such as a PRO pack. The vanilla port (no plugins) is the P68 parity reference;
plugins do not have to keep the P68 hashes (user, 2026-11-27).

A plugin is **data, not code**: a folder with a `plugin.json` manifest and its files. The player (`cvs2`) never loads
a library from a plugin. Plugins are installed, removed, enabled and disabled by the launcher (cross-platform Tauri
app, port backlog); the player only reads what the launcher wrote. Nothing in a plugin is committed if it is derived
from the disc (texture packs live outside the repo, see docs/hd-pipeline.md).

The older P26 `plugin.toml` loader (port/shims/host_plugin.c, native slice runtime) is not used by `cvs2`.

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
| `kind` | string | `render` (P141), `texture-pack` (P114), `gameplay` (PRO pack, own ticket) |
| `min_engine` | number | plugin engine API it needs (this build: 1) |
| `description`, `author`, `conflicts` | optional | for the launcher (`conflicts`: list of ids) |
| `render` | object | `kind: render` only, see below |

At most one render plugin is active: when several are enabled the first by id applies and the others are logged as
not used. `texture-pack` and `gameplay` manifests are validated and listed; loading them is P114 and the gameplay
pack ticket.

### render

| Field | Values | Effect |
|---|---|---|
| `render_scale` | `1`-`5`, `fit` (default) | GS GPU backend render scale (P143); `fit` = smallest whole multiple of 448 lines covering the window's display, shrunk to fit (3x on 1080 lines, 5x on 2160) |
| `texture_filter` | object `{ "sprite": mode, "poly": mode }` | per draw class: `sprite` = 2D draws: GS sprites (PRIM 6), UV-addressed (FST) triangles and STQ triangles with one q on all three vertices (the fighters are STQ triangle strips at constant q; HUD, menus, flat backdrop layers); `poly` = perspective triangles (3D stage geometry) |

Modes: `native` (the game's own GS filter, default), `nearest`, `bilinear` (GS bilinear, four samples),
`scale2x` / `scale4x` (the decoded texture is upscaled with Scale2x once or twice when it is decoded, then sampled
nearest per sub-texel). Textures are decoded per CLUT (the cache key includes the palette contents), so palette
swaps stay live, and Scale2x only copies existing texel values, so palette colours and alpha tests are exact.
Upscaled textures are capped at 2048 x 2048 texels (16 MiB); larger ones get fewer passes.

## Precedence

The effective render scale is `--render-scale` for this run, else game.ini `render_scale` above 1, else the active
render plugin's, else 1. game.ini writes `auto` for 1. `--plugins off` runs once without plugins; `--plugins list`
prints installed plugins with their state and refusal reasons, then exits. `CVS2_GS_TEXFILTER` (for example
`sprite=scale4x,poly=bilinear`) set in the environment wins over the plugin's filters.

The shipped manifest is port/plugins/cvs2-4k-upscale/plugin.json. Tests: `python3 tools/test_recomp_plugins.py`
(generated fixtures).
