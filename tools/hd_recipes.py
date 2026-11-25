#!/usr/bin/env python3
"""HD art recipes (P132): load and validate tools/hd_recipes/recipes.toml, choose the next recipe for a key.

Standard library only (the coordinator runs on plain python3). Schema: docs/hd-pipeline.md "Recipes".

Usage: hd_recipes.py check [recipes.toml]      validate and list ladders"""
import hashlib, json, os, sys, tomllib

HERE = os.path.dirname(os.path.abspath(__file__))
RECIPES = os.path.join(HERE, "hd_recipes", "recipes.toml")

METHODS = ("nearest-index", "seedvr2", "lanczos", "manual")
PRE_OPS = ("edge_bleed", "wrap_pad")
POST_OPS = ("exact_scale", "alpha_from_source", "dematte", "reindex", "wrap_crop", "png_rgba", "png_indexed")
CLASSES = ("char_sprite", "effect", "hud_font", "portrait", "menu", "stage", "other")
# Rejection taxonomy (docs/hd-pipeline.md "Review"). A recipe lists the reasons it is weak to; after such a
# rejection the ladder skips it for that key.
REASONS = ("halo", "matte_fringe", "changed_detail", "shift_crop", "palette_error", "colour_drift", "sprite_seam",
           "tile_seam", "blur_lacking_detail", "artifact", "text_damage", "other")


class RecipeError(ValueError):
    pass


def load(path=RECIPES):
    with open(path, "rb") as f:
        r = tomllib.load(f)
    validate(r)
    return r


def validate(r):
    if r.get("schema") != 1:
        raise RecipeError("schema must be 1")
    recipes = r.get("recipe", {})
    for name, rc in recipes.items():
        if rc.get("method") not in METHODS:
            raise RecipeError(f"{name}: method {rc.get('method')!r} not in {METHODS}")
        if not isinstance(rc.get("version"), int):
            raise RecipeError(f"{name}: integer version required")
        for c in rc.get("classes", ()):
            if c not in CLASSES:
                raise RecipeError(f"{name}: class {c!r}")
        for op in rc.get("pre", ()):
            if op.get("op") not in PRE_OPS:
                raise RecipeError(f"{name}: pre op {op.get('op')!r}")
        for op in rc.get("post", ()):
            if op.get("op") not in POST_OPS:
                raise RecipeError(f"{name}: post op {op.get('op')!r}")
        for w in rc.get("weak_to", ()):
            if w not in REASONS:
                raise RecipeError(f"{name}: weak_to {w!r} not a rejection reason")
        if rc["method"] == "seedvr2":
            for k in ("workflow", "unet", "vae", "seed", "color"):
                if k not in rc.get("params", {}):
                    raise RecipeError(f"{name}: seedvr2 needs params.{k}")
    for where, ladder in [("ladder." + c, l) for c, l in r.get("ladder", {}).items()] + \
            [(f"override {k}", o["ladder"]) for k, o in r.get("override", {}).items() if "ladder" in o]:
        for name in ladder:
            if name not in recipes:
                raise RecipeError(f"{where}: unknown recipe {name!r}")
    for c in r.get("ladder", {}):
        if c not in CLASSES:
            raise RecipeError(f"ladder for unknown class {c!r}")


def override(r, key):
    return r.get("override", {}).get(key, {})


def ladder(r, key, cls):
    return list(override(r, key).get("ladder") or r.get("ladder", {}).get(cls, ()))


def next_recipe(r, key, cls, history):
    """First ladder recipe not tried for this key and not weak to any reason it was rejected for.
    history: [(recipe name, rejection reason or None)] of earlier candidates. None = nothing left (manual)."""
    tried = {name for name, _ in history}
    reasons = {why for _, why in history if why}
    for name in ladder(r, key, cls):
        if name in tried or reasons & set(r["recipe"][name].get("weak_to", ())):
            continue
        return name
    return None


def snapshot(r, name, key=None):
    """The recipe as a job carries it: everything a worker needs, plus the per-key override and a hash."""
    rc = dict(r["recipe"][name])
    snap = {"name": name, "version": rc["version"], "method": rc["method"], "params": rc.get("params", {}),
            "pre": rc.get("pre", []), "post": rc.get("post", []), "scale": r.get("scale", 4),
            "override": override(r, key) if key else {}}
    snap["sha256"] = hashlib.sha256(json.dumps(snap, sort_keys=True).encode()).hexdigest()
    return snap


def main(argv):
    if not argv or argv[0] != "check":
        sys.exit(__doc__)
    r = load(argv[1] if len(argv) > 1 else RECIPES)
    for c, l in r.get("ladder", {}).items():
        print(f"{c}: {' -> '.join(l)}")
    for k, o in r.get("override", {}).items():
        print(f"override {k}: {o}")
    print(f"{len(r['recipe'])} recipes ok")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
