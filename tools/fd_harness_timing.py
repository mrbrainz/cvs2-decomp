"""D75: harness timings for moves whose animation chains into others (docs/chardata.md, "Chained animations (D75)").

The disc export times a move's own animation; a move whose step handlers call pl_char_set into other animations
(rekkas, landings, hit/whiff branches) runs on past it. For those, framedata.py export --harness MEASURED takes the
hit and block numbers from a framedata_measure.py result (native harness, P2 = Kyo) instead, per side, where:
the side was measured with no `reason` flag, its log shows other P1 animations before the first neutral frame
(`chain`), it has a total, and its timing differs from the disc numbers. Every chained animation is tied to the
pl_char_set call sites in the character's own TU that set it (charset_calls over the original asm: function name
and address), so each changed move carries its handler evidence. Moves the harness did not measure keep the disc
numbers (first animation only)."""
import functools

import charset_calls
from symbol_addrs import iter_symbols

SOURCE = "native harness (framedata_measure.py), P2 = Kyo"
TIMING = ("startup", "active", "total")


@functools.lru_cache(None)
def _addrs():
    return {name: addr for name, addr, *_ in iter_symbols()}


@functools.lru_cache(None)
def _sites(cid):
    """[(fn, kinds, nos)] for every pl_char_set / pl_atck_nml site in character cid's TUs (pl0c has three)."""
    pats = [f"pl{cid:02x}"] + (["pl0c_*"] if cid == 12 else [])
    return [(fn, {v for v, _ in charset_calls.values(k)}, {v for v, _ in charset_calls.values(n)})
            for pat in pats for tu, fn, k, n in charset_calls.calls(pat)]


def handlers(cid, kind, no):
    """[{"fn", "addr"}] of the functions in character cid's TUs that call pl_char_set(wk, kind, no) (str resolved)."""
    a = _addrs()
    fns = sorted({fn for fn, ks, ns in _sites(cid) if kind in ks and no in ns})
    return [{"fn": fn, "addr": f"{a[fn]:#x}" if fn in a else None} for fn in fns]


def chained_side(m, s, jump):
    """The measured side (framedata_measure row[side]) replaces the disc numbers of export move m."""
    if not isinstance(s, dict) or "reason" in s or not s.get("chain") or s.get("total") is None:
        return False
    keys = TIMING[:2] if jump else TIMING
    return any(s.get(k) != m.get(k) for k in keys)


def apply(doc, measured):
    """Overlay chained sides of measured (a framedata_measure.py JSON) onto export doc in place; returns the number
    of moves changed. The disc values stay under m["disc"]; m["harness"] holds both sides as measured."""
    rows = {(c["id"], r["kind"], r["no"]): r for c in measured["characters"] for r in c["moves"]}
    changed = 0
    for c in doc["characters"]:
        for m in c["moves"]:
            r = rows.get((c["id"], m["kind"], m["no"]))
            if not r:
                continue
            jump = (r.get("input") or "").split(" / ")[0].startswith(("j.", "nj."))
            sides = [side for side in ("hit", "block") if chained_side(m, r.get(side), jump)]
            if not sides:
                continue
            changed += 1
            m["disc"] = {k: m.get(k) for k in ("startup", "startup_community", "active", "recovery", "total",
                                                "adv_hit", "adv_block")}
            h = {"source": SOURCE, "sides": sides}
            for side in ("hit", "block"):
                s = r.get(side)
                if isinstance(s, dict) and "reason" not in s and s.get("total") is not None:
                    h[side] = {k: s.get(k) for k in ("startup", "active", "recovery", "total", "advantage", "chain")}
            chain = []
            for side in sides:
                chain += [k for k in r[side]["chain"] if k not in chain]
            h["handlers"] = {f"{k}/{n}": handlers(c["id"], k, n) for k, n in chain}
            m["harness"] = h
            m["timing_source"] = "harness"
            top = r[sides[0]]
            for k in ("startup", "active", "recovery", "total"):
                m[k] = top[k]
            m["startup_community"] = top["startup"] - 1
            for side in sides:
                if r[side].get("advantage") is not None:
                    m["adv_" + side] = r[side]["advantage"]
    return changed

