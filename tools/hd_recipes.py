#!/usr/bin/env python3
"""HD art recipes (P132): load and validate tools/hd_recipes/recipes.toml, choose the next recipe for a key.

Standard library only (the coordinator runs on plain python3). Schema: docs/hd-pipeline.md "Recipes".

A recipe pack (P125, tools/hd_build_pack.py) is the same format plus a [pack] table: load_pack().

Usage: hd_recipes.py check [recipes.toml]      validate and list ladders"""
import hashlib, json, os, re, sys, tomllib

HERE = os.path.dirname(os.path.abspath(__file__))
RECIPES = os.path.join(HERE, "hd_recipes", "recipes.toml")

METHODS = ("nearest-index", "seedvr2", "lanczos", "command", "manual")
PRE_OPS = ("edge_bleed", "wrap_pad")
POST_OPS = ("exact_scale", "alpha_from_source", "dematte", "reindex", "wrap_crop", "png_rgba", "png_indexed")
CLASSES = ("char_sprite", "effect", "hud_font", "portrait", "menu", "stage", "other")
# Per-key marks (override.KEY.marks) that ladder rules can select on (P136).
MARKS = ("noise", "soft", "fine_text")
# Rejection taxonomy (docs/hd-pipeline.md "Review"). A recipe lists the reasons it is weak to; after such a
# rejection the ladder skips it for that key.
# Automatic approval policies (P137): [policy.ID] in recipes.toml. Thresholds on the soft metrics hd_post.py records;
# a candidate with any hard failure or soft flag is never approved automatically.
POLICY_FIELDS = {"version": int, "class": str, "recipe": str, "max_colour_drift": (int, float), "min_corr": (int, float),
                 "max_shift_src_px": (int, float), "max_halo_delta": (int, float), "max_text_changed": int,
                 "audit_rate": (int, float), "suspend_rate": (int, float), "min_audits": int, "note": str}
POLICY_DEFAULTS = {"max_text_changed": 0, "audit_rate": 0.02, "suspend_rate": 0.1, "min_audits": 10}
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
        if rc["method"] == "command":
            validate_command(name, rc.get("params", {}))
    for where, ladder in [("ladder." + c, l) for c, l in r.get("ladder", {}).items()] + \
            [(f"override {k}", o["ladder"]) for k, o in r.get("override", {}).items() if "ladder" in o]:
        for name in ladder:
            if name not in recipes:
                raise RecipeError(f"{where}: unknown recipe {name!r}")
    for c in r.get("ladder", {}):
        if c not in CLASSES:
            raise RecipeError(f"ladder for unknown class {c!r}")
    for i, rule in enumerate(r.get("rule", ())):
        unknown = set(rule) - {"class", "max_side", "mark", "ladder"}
        if unknown:
            raise RecipeError(f"rule {i}: unknown fields {sorted(unknown)}")
        if not rule.get("ladder") or any(n not in recipes for n in rule["ladder"]):
            raise RecipeError(f"rule {i}: ladder must name known recipes")
        if "class" in rule and rule["class"] not in CLASSES:
            raise RecipeError(f"rule {i}: class {rule['class']!r}")
        if "mark" in rule and rule["mark"] not in MARKS:
            raise RecipeError(f"rule {i}: mark {rule['mark']!r} not in {MARKS}")
        if "max_side" in rule and not isinstance(rule["max_side"], int):
            raise RecipeError(f"rule {i}: max_side must be an integer")
    for k, o in r.get("override", {}).items():
        for m in o.get("marks", ()):
            if m not in MARKS:
                raise RecipeError(f"override {k}: mark {m!r} not in {MARKS}")

    for pid, pol in r.get("policy", {}).items():
        validate_policy(r, pid, pol)


# ------------------------------------------------------------------ recipe packs (P125)
PACK_METHODS = ("command", "lanczos", "seedvr2")      # hand-made art ("manual") is an art pack, not a recipe
PACK_FIELDS = {"id": str, "name": str, "version": str, "author": str, "description": str, "classes": list, "keys": list}
PACK_TOP = {"schema", "scale", "pack", "recipe", "ladder", "rule", "override"}
PACK_RECIPE_FIELDS = {"version", "method", "classes", "params", "pre", "post", "weak_to"}
PACK_MAX_BYTES, PACK_MAX_STRING, PACK_MAX_LIST = 65536, 400, 64
AXES = ("none", "u", "v", "uv")


def _strings(v):
    return isinstance(v, list) and bool(v) and all(isinstance(x, str) and x for x in v)


def check_no_data(raw):
    """The TOML text of a recipe pack as a str; refuses anything that could carry pixels or other disc bytes: a big
    file, binary, or a long run of hex or base64 (64 characters, a sha256, is the longest allowed)."""
    if len(raw) > PACK_MAX_BYTES:
        raise RecipeError(f"recipe pack of {len(raw)} bytes: the limit is {PACK_MAX_BYTES} (text only, no image data)")
    try:
        text = raw.decode("utf-8")
    except UnicodeDecodeError:
        raise RecipeError("recipe pack is not UTF-8 text") from None
    if re.search(r"[\x00-\x08\x0b\x0c\x0e-\x1f]", text):
        raise RecipeError("recipe pack holds control characters")
    if re.search(r"[A-Za-z0-9+/=]{65}", text):
        raise RecipeError("recipe pack holds encoded data (a run of over 64 hex or base64 characters)")
    return text


def _check_values(v, where):
    if isinstance(v, dict):
        for k, x in v.items():
            _check_values(x, f"{where}.{k}" if where else k)
    elif isinstance(v, list):
        if len(v) > PACK_MAX_LIST or sum(isinstance(x, (int, float, list)) for x in v) > 8:
            raise RecipeError(f"{where}: list too long for a setting")
        for x in v:
            _check_values(x, where)
    elif isinstance(v, str) and len(v) > PACK_MAX_STRING:
        raise RecipeError(f"{where}: string of {len(v)} characters (limit {PACK_MAX_STRING})")


def load_pack(path):
    """A validated recipe pack file."""
    with open(path, "rb") as f:
        text = check_no_data(f.read())
    try:
        r = tomllib.loads(text)
    except tomllib.TOMLDecodeError as e:
        raise RecipeError(f"not TOML: {e}") from None
    validate(r)
    validate_pack(r)
    return r


def validate_pack(r):
    _check_values(r, "")
    if set(r) - PACK_TOP:
        raise RecipeError(f"unknown tables {sorted(set(r) - PACK_TOP)}")
    p = r.get("pack")
    if not isinstance(p, dict):
        raise RecipeError("no [pack] table")
    for k, v in p.items():
        if k not in PACK_FIELDS or not isinstance(v, PACK_FIELDS[k]):
            raise RecipeError(f"pack.{k}: unknown field or wrong type")
    if not re.fullmatch(r"[a-z0-9][a-z0-9._-]{0,62}", p.get("id", "")):
        raise RecipeError("pack.id: lower-case letters, digits, - _ . (at most 63)")
    for k in ("name", "version"):
        if not p.get(k):
            raise RecipeError(f"pack.{k} required")
    scale = r.get("scale", 4)
    if type(scale) is not int or not 2 <= scale <= 8:
        raise RecipeError("scale: whole number 2 to 8")
    if not p.get("classes") and not p.get("keys"):
        raise RecipeError("pack.classes or pack.keys must select something")
    for c in p.get("classes", ()):
        if c not in CLASSES or c == "char_sprite":
            raise RecipeError(f"pack.classes: {c!r} (character sprites are not part of HD packs)")
        if not r.get("ladder", {}).get(c):
            raise RecipeError(f"no ladder for class {c}")
    for k in p.get("keys", ()):
        if not isinstance(k, str) or not k.startswith("tex/"):
            raise RecipeError(f"pack.keys: {k!r} is not a tex/ key or key prefix")
    for name, rc in r.get("recipe", {}).items():
        if set(rc) - PACK_RECIPE_FIELDS:
            raise RecipeError(f"{name}: unknown fields {sorted(set(rc) - PACK_RECIPE_FIELDS)}")
        if rc["method"] not in PACK_METHODS:
            raise RecipeError(f"{name}: method {rc['method']!r} cannot be in a recipe pack (one of {PACK_METHODS})")
        validate_chain(name, rc)
    for k, o in r.get("override", {}).items():
        if o.get("tiles") not in (None, True, False, *AXES):
            raise RecipeError(f"override {k}: tiles is true, false or one of {AXES}")


def validate_chain(name, rc):
    """The pre/post chain of a pack recipe ends in one PNG of exactly scale x the original."""
    pre, post = [o["op"] for o in rc.get("pre", ())], [o["op"] for o in rc.get("post", ())]
    if not post or post[-1] not in ("png_rgba", "png_indexed") or sum(o.startswith("png_") for o in post) != 1:
        raise RecipeError(f"{name}: post must end with one png_rgba or png_indexed")
    if "exact_scale" not in post:
        raise RecipeError(f"{name}: post needs exact_scale")
    if ("wrap_pad" in pre) != ("wrap_crop" in post):
        raise RecipeError(f"{name}: wrap_pad and wrap_crop go together")
    if "wrap_crop" in post and post[0] != "wrap_crop":
        raise RecipeError(f"{name}: wrap_crop comes first in post")
    if ("reindex" in post) != (post[-1] == "png_indexed"):
        raise RecipeError(f"{name}: reindex and png_indexed go together")
    for a, b in (("exact_scale", "alpha_from_source"), ("alpha_from_source", "dematte"), ("alpha_from_source", "reindex"),
                 ("dematte", "reindex")):
        if b in post and a in post and post.index(a) > post.index(b):
            raise RecipeError(f"{name}: {a} comes before {b}")
    if "alpha_from_source" not in post:
        raise RecipeError(f"{name}: post needs alpha_from_source")
    for o in (*rc.get("pre", ()), *rc.get("post", ())):
        if o["op"] in ("edge_bleed", "wrap_pad") and (type(o.get("px")) is not int or not 1 <= o["px"] <= 64):
            raise RecipeError(f"{name}: {o['op']} needs px 1 to 64")
        if o["op"] == "wrap_pad" and o.get("axes") not in ("source", "u", "v", "uv"):
            raise RecipeError(f"{name}: wrap_pad axes is source, u, v or uv")
        if o["op"] == "alpha_from_source" and o.get("mode", "nearest") not in ("nearest", "smooth"):
            raise RecipeError(f"{name}: alpha_from_source mode is nearest or smooth")
        if o["op"] == "dematte" and (type(o.get("ring")) is not int or not 1 <= o["ring"] <= 64):
            raise RecipeError(f"{name}: dematte needs ring 1 to 64")
        if o["op"] == "reindex" and o.get("index0", "clamp") not in ("clamp", "free"):
            raise RecipeError(f"{name}: reindex index0 is clamp or free")


def validate_command(name, p):
    for k in ("command", "version_command"):
        if not _strings(p.get(k)):
            raise RecipeError(f"{name}: params.{k} is a list of strings (program, arguments)")
    if not all(any(x in a for a in p["command"]) for x in ("{in}", "{out}")):
        raise RecipeError(f"{name}: params.command must use {{in}} and {{out}}")
    if not isinstance(p.get("version"), str) or not p["version"].strip():
        raise RecipeError(f"{name}: params.version (text version_command prints) required")
    if not isinstance(p.get("model", ""), str) or type(p.get("timeout", 600)) is not int:
        raise RecipeError(f"{name}: params.model is a string, params.timeout whole seconds")


def validate_policy(r, pid, pol):
    """A policy covers one class and one recipe. Generative portraits always go to a person (P136: no metric sees
    a changed face), so a policy for a seedvr2 recipe on portraits is refused."""
    for k, v in pol.items():
        if k not in POLICY_FIELDS:
            raise RecipeError(f"policy {pid}: unknown field {k!r}")
        if not isinstance(v, POLICY_FIELDS[k]) or isinstance(v, bool):
            raise RecipeError(f"policy {pid}: {k} has the wrong type")
    for k in ("version", "class", "recipe"):
        if k not in pol:
            raise RecipeError(f"policy {pid}: {k} required")
    if pol["class"] not in CLASSES:
        raise RecipeError(f"policy {pid}: class {pol['class']!r}")
    rc = r.get("recipe", {}).get(pol["recipe"])
    if rc is None:
        raise RecipeError(f"policy {pid}: unknown recipe {pol['recipe']!r}")
    if pol["class"] not in rc.get("classes", ()):
        raise RecipeError(f"policy {pid}: recipe {pol['recipe']} does not serve class {pol['class']}")
    if pol["class"] == "portrait" and rc["method"] == "seedvr2":
        raise RecipeError(f"policy {pid}: generative portraits are always reviewed by a person")
    p = policy(r, pid, pol)
    if not 0 <= p["audit_rate"] <= 1 or not 0 <= p["suspend_rate"] <= 1:
        raise RecipeError(f"policy {pid}: audit_rate and suspend_rate are shares from 0 to 1")


def policy(r, pid, pol=None):
    """The policy with defaults filled in, plus its id and a hash of its settings (acceptance is per hash)."""
    pol = dict(POLICY_DEFAULTS, **(pol if pol is not None else r["policy"][pid]))
    pol["id"] = pid
    pol["sha256"] = hashlib.sha256(json.dumps({k: v for k, v in pol.items() if k != "id"}, sort_keys=True).encode()).hexdigest()
    return pol


def policy_check(pol, cand):
    """Why candidate summary `cand` (hard, flags, soft metrics) does not pass policy `pol`; [] = it passes."""
    why = []
    if cand.get("hard"):
        why.append("hard check failed")
    if cand.get("flags"):
        why.append("flagged: " + "; ".join(f.split(":")[0] for f in cand["flags"]))
    soft = cand.get("soft") or {}
    for metric, key, op in (("colour_drift", "max_colour_drift", "max"), ("corr", "min_corr", "min"),
                            ("shift_src_px", "max_shift_src_px", "max"), ("halo_delta", "max_halo_delta", "max")):
        if key not in pol:
            continue
        v = soft.get(metric)
        if v is None:
            if metric in ("colour_drift", "corr", "shift_src_px"):   # always measured for textures; absent = unknown
                why.append(f"{metric} not measured")
            continue
        if (op == "max" and v > pol[key]) or (op == "min" and v < pol[key]):
            why.append(f"{metric} {v} {'>' if op == 'max' else '<'} {pol[key]}")
    t = soft.get("text")
    if isinstance(t, dict) and "skipped" in t:
        why.append("text check skipped")
    elif isinstance(t, dict) and "changed" in t and t["changed"] > pol["max_text_changed"]:
        why.append(f"text: {t['changed']} words changed")
    return why


# Where hd_post.check raises each soft flag (keep equal to it): flag name -> (metric, limit, worse direction). Only used
# to rank candidates whose flag has no threshold in their policy.
FLAG_LIMITS = {"shift_crop": ("shift_src_px", 0.5, "max"), "colour_drift": ("colour_drift", 12, "max"),
               "halo": ("halo_delta", 12, "max"), "tile_seam": ("tile_seam_ratio", 1.5, "max"),
               "sprite_seam": ("border_index_match", 0.9, "min")}


def policy_miss(pol, cand):
    """How far `cand` misses policy `pol` (P138), or None when it passes policy_check:
    {"policy", "miss", "why": [text, worst first]}. A miss is the overshoot as a share of the limit (colour_drift 12
    over 8 = 0.5; for minimums as a share of the room above them: corr 0.90 under 0.95 = 1.0; each changed word over
    the allowed number = 1). `miss` is the worst of them, None when nothing that failed has a number."""
    if not policy_check(pol, cand):
        return None
    soft, rows, seen = cand.get("soft") or {}, [], set()

    def add(metric, limit, op):
        v = soft.get(metric)
        if v is None or not (v > limit if op == "max" else v < limit):
            return False
        m = (v - limit) / (limit or 1) if op == "max" else (limit - v) / max(1 - limit, 0.001)
        rows.append((m, f"{metric} {v} {'>' if op == 'max' else '<'} {limit}"))
        seen.add(metric)
        return True

    for metric, key in (("colour_drift", "max_colour_drift"), ("corr", "min_corr"), ("shift_src_px", "max_shift_src_px"),
                        ("halo_delta", "max_halo_delta")):
        if key in pol and not add(metric, pol[key], key[:3]) and soft.get(metric) is None and metric != "halo_delta":
            rows.append((None, f"{metric} not measured"))
    t = soft.get("text") if isinstance(soft.get("text"), dict) else {}
    if "skipped" in t:
        rows.append((None, "text check skipped"))
    elif t.get("changed", 0) > pol["max_text_changed"]:
        rows.append((float(t["changed"] - pol["max_text_changed"]), f"text: {t['changed']} words changed"))
        seen.add("text")
    for f in cand.get("flags") or []:
        name = f.split(":")[0]
        metric, limit, op = FLAG_LIMITS.get(name, ("text" if name == "text_damage" else None, None, None))
        if metric in seen or (limit is not None and add(metric, limit, op)):
            continue
        rows.append((0.0 if limit is not None and soft.get(metric) == limit else None, f"flagged: {f}"))
    if cand.get("hard"):
        rows.append((None, "hard check failed"))
    rows.sort(key=lambda r: (r[0] is None, -(r[0] or 0)))
    return {"policy": pol["id"], "miss": None if rows[0][0] is None else round(rows[0][0], 4), "why": [w for _, w in rows]}


def override(r, key):
    return r.get("override", {}).get(key, {})


def ladder(r, key, cls, size=None):
    """The key's ladder: its override ladder, else the first matching rule (class, max_side against the source's
    larger side, mark among the key's override marks), else the class ladder. size: (w, h) or None."""
    o = override(r, key)
    if o.get("ladder"):
        return list(o["ladder"])
    marks = set(o.get("marks", ()))
    for rule in r.get("rule", ()):
        if "class" in rule and rule["class"] != cls:
            continue
        if "max_side" in rule and (size is None or max(size) > rule["max_side"]):
            continue
        if "mark" in rule and rule["mark"] not in marks:
            continue
        return list(rule["ladder"])
    return list(r.get("ladder", {}).get(cls, ()))


def next_recipe(r, key, cls, history, size=None):
    """First ladder recipe not tried for this key and not weak to any reason it was rejected for.
    history: [(recipe name, rejection reason or None)] of earlier candidates. None = nothing left (manual)."""
    tried = {name for name, _ in history}
    reasons = {why for _, why in history if why}
    for name in ladder(r, key, cls, size):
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
    for rule in r.get("rule", ()):
        cond = ", ".join(f"{k}={v}" for k, v in rule.items() if k != "ladder")
        print(f"rule {cond}: {' -> '.join(rule['ladder'])}")
    for k, o in r.get("override", {}).items():
        print(f"override {k}: {o}")
    print(f"{len(r['recipe'])} recipes ok")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
