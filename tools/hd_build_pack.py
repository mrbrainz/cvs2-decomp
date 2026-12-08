#!/usr/bin/env python3
"""P125: build an HD texture pack from a recipe pack and your own disc. The recipe is text (no pixels); the pack it
makes is disc-derived and stays on your machine. Needs numpy, Pillow and the upscaler the recipe names.

Usage: hd_build_pack.py RECIPE.toml [--iso IMAGE | --disc DIR] [--plugins DIR] [--jobs N] [--trust] [--any-version]
                        [--comfy URL] [--models-root DIR]

  --iso          your SLUS-20246 image (read with bsdtar, nothing else to prepare); default: the extracted disc/
  --plugins      where the pack folder goes; default the game's plugins folder (CVS2_PLUGIN_DIR, else <save dir>/plugins)
  --trust        run the upscaler commands of a recipe from outside tools/hd_recipes/ (they are programs: read them)
  --any-version  accept another upscaler version than the recipe names (the pack then differs from other people's)

Steps: check the disc, list its textures (hd_catalogue.py), take each selected original through the recipe its class
or key has (hd_recipes.py, hd_post.py), write <plugins>/<pack id>/ with the PNGs, manifest.json, plugin.json (content
recipe-built) and index.json (hd_pack_index.py). An image failing a hard check is left out (the game keeps the
original). An existing folder is replaced only if this tool made it. Prints the pack hash: the same recipe, upscaler,
Python, numpy, Pillow and zlib give the same one. Format: docs/hd-pipeline.md "Recipe packs"."""
import argparse, collections, hashlib, json, os, pathlib, platform, shutil, subprocess, sys, tempfile, zlib
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build_game, hd_catalogue, hd_pack_index, hd_recipes, tex
import afs
try:
    import numpy as np
    import PIL
    from PIL import Image
    import hd_post
except ImportError as e:
    sys.exit(f"hd_build_pack: {e}: run it with a Python that has numpy and Pillow (pip install numpy Pillow)")

TOOL = "hd_build_pack"
DISC_FILES = (build_game.ELF_NAME, "PS2/AFS02.AFS", "FONT8_8.TM2")


class PackError(Exception):
    pass


# ------------------------------------------------------------------ where things are
def user_dir(env=os.environ, system=sys.platform):
    """The game's per-user folder (port/tools/wasm_host_player.c, port/launcher/src/lib.rs user_dir)."""
    home = pathlib.Path(env.get("HOME") or os.path.expanduser("~"))
    if system == "darwin":
        return home / "Library/Application Support/cvs2"
    if system == "win32" and env.get("APPDATA"):
        return pathlib.Path(env["APPDATA"]) / "cvs2"
    return (pathlib.Path(env["XDG_DATA_HOME"]) if env.get("XDG_DATA_HOME") else home / ".local/share") / "cvs2"


def plugins_dir(env=os.environ, system=sys.platform):
    if env.get("CVS2_PLUGIN_DIR"):
        return pathlib.Path(env["CVS2_PLUGIN_DIR"])
    save = pathlib.Path(env["PORT_SAVE_DIR"]) if env.get("PORT_SAVE_DIR") else user_dir(env, system)
    try:
        for line in (save / "game.ini").read_text(errors="replace").splitlines():
            k, eq, v = line.partition("=")
            if eq and k.strip() == "save" and v.strip():
                save = pathlib.Path(v.strip())
                break
    except OSError:
        pass
    return save / "plugins"


def stage_disc(work, iso, disc):
    """The files the tools read, as <work>/disc/..., after checking that they are SLUS-20246's."""
    hashes = build_game.expected_hashes()
    if iso:
        members = build_game.check_iso(iso)
        read = lambda n: build_game.iso_read(iso, n)
    else:
        members = {n for n in DISC_FILES if (disc / n).is_file()}
        read = lambda n: (disc / n).read_bytes()
    lost = [n for n in DISC_FILES if n not in members]
    if lost:
        raise PackError(f"{iso or disc} has no {', '.join(lost)}: pass --iso with your SLUS-20246 image")
    for n in DISC_FILES:
        data = read(n)
        if n == build_game.ELF_NAME:
            build_game.check_elf_bytes(data, f"{n} in {iso or disc}", hashes)
        out = work / "disc" / n
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)


# ------------------------------------------------------------------ originals
def select(cat, pack):
    """Catalogue textures of the pack's classes, or whose key starts with one of its keys. Unused textures and
    direct-colour ones (the game finds pack images by palette indices) are left out."""
    classes, keys = set(pack.get("classes", ())), tuple(pack.get("keys", ()))
    picked = [t for t in cat["textures"] if t["class"] in classes or (keys and t["key"].startswith(keys))]
    return ([t for t in picked if t["format"] in ("psmt4", "psmt8") and not t.get("unused")],
            [t["key"] for t in picked if t["format"] not in ("psmt4", "psmt8") or t.get("unused")])


def palette_of(rgba, idx, n):
    """The n-entry RGBA palette as far as the picture uses it (other entries 0: no output pixel can take them)."""
    pal = [(0, 0, 0, 0)] * n
    for i, p in {i: p for p, i in enumerate(idx)}.items():
        pal[i] = tuple(rgba[p * 4:p * 4 + 4])
    return pal


def originals(items):
    """{key: {"source_png", "indices", "palette"}} of catalogue textures, read from ./disc."""
    want = {t["key"]: t for t in items}
    blobs = [(afs.archive_entry(2, e), f"afs02_{e:03d}", 0) for e in sorted({t["entry"] for t in items if t["entry"] is not None})]
    if any(t["entry"] is None for t in items):
        with open(hd_catalogue.FONT, "rb") as f:
            blobs.append((f.read(), "FONT8_8", 1))
    out = {}
    for data, name, depth in blobs:
        for stem, img in tex.walk(data, name, depth):
            if bytes(img[:4]) != b"TIM2" or not any(f"tex/{stem}_{k}" in want for k in range(int.from_bytes(img[6:8], "little"))):
                continue
            for (w, h, rgba, _), (k, _, _, fmt, idx) in zip(tex.tim2_pictures(img), hd_pack_index.tim2_indices(img)):
                key = f"tex/{stem}_{k}"
                if key in want:
                    px = np.frombuffer(rgba, np.uint8).reshape(h, w, 4)
                    out[key] = {"source_png": hd_post.encode_rgba(px), "indices": idx,
                                "palette": palette_of(rgba, idx, 16 if fmt == "psmt4" else 256)}
    lost = sorted(set(want) - set(out))
    if lost:
        raise PackError(f"{len(lost)} catalogue keys not found on the disc: {lost[:3]}")
    return out


# ------------------------------------------------------------------ upscalers
def fill(argv, **values):
    """Recipe command with its {placeholders} filled; other braces stay as they are. No shell is involved."""
    out = []
    for a in argv:
        for k, v in values.items():
            a = a.replace("{" + k + "}", str(v))
        out.append(a)
    return out


def run_command(rgb, rc):
    p = rc["params"]
    with tempfile.TemporaryDirectory(prefix="hd_cmd") as d:
        src, dst = os.path.join(d, "in.png"), os.path.join(d, "out.png")
        with open(src, "wb") as f:
            f.write(hd_post.encode_rgba(rgb, alpha=False))
        # {in} and {out} last: a path is never searched for placeholders
        argv = fill(p["command"], python=sys.executable, scale=rc["scale"], model=p.get("model", ""), **{"in": src, "out": dst})
        try:
            r = subprocess.run(argv, cwd=d, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors="replace",
                               timeout=p.get("timeout", 600))
        except (OSError, subprocess.TimeoutExpired) as e:
            raise PackError(f"recipe {rc['name']}: {argv[0]}: {e}") from e
        if r.returncode or not os.path.exists(dst):
            raise PackError(f"recipe {rc['name']}: {argv[0]} exit {r.returncode}, "
                            f"{'output written' if os.path.exists(dst) else 'no output'}: {r.stderr.strip()[-300:]}")
        with Image.open(dst) as img:
            return np.asarray(img.convert("RGB"), dtype=np.uint8)


def command_version(name, p, any_version=False):
    """First line version_command prints; it must contain the version the recipe names."""
    argv = fill(p["version_command"], python=sys.executable, model=p.get("model", ""))
    try:
        r = subprocess.run(argv, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors="replace", timeout=60)
    except (OSError, subprocess.TimeoutExpired) as e:
        raise PackError(f"recipe {name}: upscaler not found or not answering ({argv[0]}: {e}). Install it first.") from e
    text = (r.stdout.strip() or r.stderr.strip())
    lines = text.splitlines() or [""]
    for line in lines:
        if p["version"] in line.split() or p["version"] == line.strip():
            return line.strip()
    if any_version and text:
        return lines[0].strip()
    raise PackError(f"recipe {name} needs upscaler version {p['version']!r}, this machine has {lines[0]!r}. "
                    "Install that version, or pass --any-version (the pack will differ from the recipe author's)")


def prepare_upscalers(used, a):
    """(callables for hd_post.process, {recipe: version record}) for the recipes in use."""
    ups, versions = {"command": run_command}, {}
    for name, rc in sorted(used.items()):
        if rc["method"] == "command":
            versions[name] = {"version": command_version(name, rc["params"], a.any_version), "model": rc["params"].get("model", "")}
        elif rc["method"] == "seedvr2":
            import hd_worker
            if "seedvr2" not in ups:
                comfy = hd_worker.Comfy(a.comfy, a.models_root)
                state = comfy.alive()
                if not state:
                    raise PackError(f"recipe {name}: ComfyUI does not answer at {a.comfy}")
                ups["seedvr2"] = lambda rgb, rc: comfy.upscale(rgb, rc, f"pack_{hashlib.sha256(rgb.tobytes()).hexdigest()[:16]}")
            versions[name] = {"version": f"ComfyUI {state.get('system', {}).get('comfyui_version')}",
                              "models": [comfy.model_info(rc["params"]["unet"], "diffusion_models"),
                                         comfy.model_info(rc["params"]["vae"], "vae")]}
        else:
            versions[name] = {"version": f"Pillow {PIL.__version__}"}
    return ups, versions


# ------------------------------------------------------------------ the pack
def assign(r, items):
    """{key: recipe snapshot}: the first recipe of each key's ladder."""
    out = {}
    for t in items:
        ladder = hd_recipes.ladder(r, t["key"], t["class"], (t["w"], t["h"]))
        if not ladder:
            raise PackError(f"{t['key']}: no ladder for class {t['class']}")
        out[t["key"]] = hd_recipes.snapshot(r, ladder[0], t["key"])
    return out


def render(items, snaps, src, ups, jobs):
    """(key, PNG or None, hard failures) per item, in order; equal originals under equal settings are made once."""
    def job_id(t):
        return t["sha256"], snaps[t["key"]]["sha256"], t["class"], t.get("tile")
    first = {}
    for t in items:
        first.setdefault(job_id(t), t)
    def one(t):
        try:
            _, png, meta = hd_post.process({**t, **src[t["key"]], "recipe": snaps[t["key"]]}, ups, full=False)
        except (ValueError, OSError) as e:
            raise PackError(f"{t['key']}: {e}") from e
        return (None if meta["checks"]["hard"] else png), meta["checks"]["hard"]
    with ThreadPoolExecutor(jobs) as pool:
        futures = {i: pool.submit(one, t) for i, t in first.items()}
        try:
            made = {i: f.result() for i, f in futures.items()}
        except BaseException:
            pool.shutdown(cancel_futures=True)
            raise
    return [(t["key"], *made[job_id(t)]) for t in items], len(first)


def tree_hash(root):
    """sha256 over "<path> <sha256>" lines of every file, sorted."""
    root = pathlib.Path(root)
    lines = sorted(f"{p.relative_to(root).as_posix()} {hashlib.sha256(p.read_bytes()).hexdigest()}\n" for p in root.rglob("*") if p.is_file())
    return hashlib.sha256("".join(lines).encode()).hexdigest()


def made_here(folder):
    """True when folder is a pack this tool wrote (its manifest says so)."""
    try:
        return json.loads((folder / "manifest.json").read_text()).get("build", {}).get("tool") == TOOL
    except (OSError, ValueError, AttributeError):
        return False


def write_json(path, doc):
    path.write_text(json.dumps(doc, indent=1, sort_keys=True) + "\n", encoding="utf-8", newline="\n")


def write_pack(out, r, recipe_sha, items, snaps, results, versions):
    """The pack files in folder `out`; nothing that differs between two equal builds (no time, host or path)."""
    cls, entries, failed = {t["key"]: t["class"] for t in items}, {}, {}
    for key, png, hard in results:
        if png is None:
            failed[key] = hard
            continue
        path = out / (key + ".png")
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(png)
        s = snaps[key]
        entries[key] = {"class": cls[key], "recipe": s["name"], "recipe_version": s["version"], "recipe_sha256": s["sha256"],
                        "method": s["method"], "post_sha256": hashlib.sha256(png).hexdigest()}
    if not entries:
        raise PackError(f"no image passed the checks: {next(iter(failed.items()), 'nothing selected')}")
    p = r["pack"]
    write_json(out / "manifest.json", {
        "schema": 1, "count": len(entries), "entries": entries, "untraced": [],
        "build": {"tool": TOOL, "recipe_file_sha256": recipe_sha, "upscalers": versions, "left_out": failed,
                  "python": platform.python_version(), "numpy": np.__version__, "pillow": PIL.__version__,
                  "zlib": zlib.ZLIB_RUNTIME_VERSION}})
    write_json(out / "plugin.json", {
        "format": 1, "game": "SLUS-20246", "id": p["id"], "name": p["name"], "version": p["version"], "kind": "texture-pack",
        "min_engine": 1, **{k: p[k] for k in ("author", "description") if k in p},
        "texture_pack": {"scale": r.get("scale", 4), "content": "recipe-built", "manifest": "manifest.json"}})
    if hd_pack_index.main(["--pack", str(out)]):
        raise PackError("hd_pack_index.py did not find every key")
    return entries, failed


def install(tmp, dest):
    """Put the finished folder in place; a pack this tool made before is replaced, anything else is refused."""
    old = None
    if dest.exists():
        if not made_here(dest):
            raise PackError(f"{dest} exists and was not made by this tool: move it away first")
        old = tmp.with_name(tmp.name + ".old")
        os.rename(dest, old)
    os.rename(tmp, dest)
    if old:
        shutil.rmtree(old)


def build(a):
    recipe = pathlib.Path(a.recipe).resolve()
    r = hd_recipes.load_pack(recipe)
    recipe_sha = hashlib.sha256(recipe.read_bytes()).hexdigest()
    commands = {n: rc["params"] for n, rc in r["recipe"].items() if rc["method"] == "command"}
    if commands and not a.trust and pathlib.Path(hd_recipes.HERE, "hd_recipes").resolve() not in recipe.parents:
        raise PackError("this recipe runs programs on your computer:\n" +
                        "\n".join(f"  {n}: {p[k]}" for n, p in commands.items() for k in ("version_command", "command")) +
                        "\nRead them, then pass --trust to run them.")
    plugins = pathlib.Path(a.plugins).resolve() if a.plugins else plugins_dir().resolve()
    dest = plugins / r["pack"]["id"]
    if dest.exists() and not made_here(dest):
        raise PackError(f"{dest} exists and was not made by this tool: move it away first")
    iso = pathlib.Path(a.iso).expanduser().resolve() if a.iso else None
    disc = pathlib.Path(a.disc).resolve() if a.disc else build_game.ROOT / "disc"
    back = os.getcwd()
    with tempfile.TemporaryDirectory(prefix="hd_build") as work:
        stage_disc(pathlib.Path(work), iso, disc)
        os.chdir(work)   # the disc tools read ./disc
        try:
            cat = hd_catalogue.build(a.jobs)
            items, passed_over = select(cat, r["pack"])
            if not items:
                raise PackError("the recipe selects no texture")
            snaps = assign(r, items)
            ups, versions = prepare_upscalers({s["name"]: s for s in snaps.values()}, a)
            print(f"{len(items)} textures ({len(passed_over)} unused or direct-colour ones passed over); " +
                  ", ".join(f"{n}: {c} ({versions[n]['version']})" for n, c in sorted(collections.Counter(s["name"] for s in snaps.values()).items())),
                  flush=True)
            results, unique = render(items, snaps, originals(items), ups, a.jobs)
            plugins.mkdir(parents=True, exist_ok=True)
            tmp = pathlib.Path(tempfile.mkdtemp(prefix=".hd_build_", dir=plugins))
            try:
                os.chmod(tmp, 0o755)
                entries, failed = write_pack(tmp, r, recipe_sha, items, snaps, results, versions)
                digest = tree_hash(tmp)
                install(tmp, dest)
            finally:
                if tmp.exists():
                    shutil.rmtree(tmp)
        finally:
            os.chdir(back)
    for key, hard in list(failed.items())[:10]:
        print(f"left out {key}: {'; '.join(hard)}")
    print(f"{dest}: {len(entries)} images ({unique} different), {len(failed)} left out\npack sha256 {digest}")
    print("Turn it on in the launcher (Mods); it shows above 1X (Options, VIDEO, RENDER SCALE).")
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("recipe")
    g = ap.add_mutually_exclusive_group()
    g.add_argument("--iso"); g.add_argument("--disc")
    ap.add_argument("--plugins")
    ap.add_argument("--jobs", type=int, default=min(4, os.cpu_count() or 1))
    ap.add_argument("--trust", action="store_true")
    ap.add_argument("--any-version", action="store_true")
    ap.add_argument("--comfy", default="http://127.0.0.1:8188")
    ap.add_argument("--models-root", default=os.path.expanduser("~/ComfyUI-Shared/models"))
    a = ap.parse_args(argv)
    try:
        return build(a)
    except (PackError, hd_recipes.RecipeError, build_game.BuildError, OSError) as e:
        print(f"hd_build_pack: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
