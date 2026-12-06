"""D75/D78: harness timings where the disc export's frame list is not what the game plays (docs/chardata.md,
"Harness vs export triage (D73)").

The disc export times a move's own animation records. Where the game plays something else, framedata.py export
--harness MEASURED takes the hit and block numbers from a framedata_measure.py result (native harness, P2 = Kyo)
instead, per side, where the side was measured with no `reason` flag, has a total and a log, and its timing differs
from the disc numbers. Two kinds (harness.why per side):
- "chain" (D75): the move's step handlers pl_char_set into other animations (rekkas, landings, hit/block branches).
  Evidence: for every chained animation, the functions in the character's own TU that set it (charset_calls over
  the original asm: name and address).
- "own animation" (D78): the move stays in its own animation but its step handlers hold or cut records (code-driven
  specials, super-freeze specials). Evidence: the step-table functions the move ran through.
Every taken move also lists its step handlers (harness.steps). Where timing is equal but the harness advantage is
none the export gives (multi-hit moves whose later hits juggle, a later frame connecting at the harness gap), the
export keeps its definition-based values and adds adv_<side>_harness. Moves the harness did not measure keep the disc
numbers."""
import functools
import glob
import re

import charset_calls
from fd_disc import elf_u32
from symbol_addrs import iter_symbols

SOURCE = "native harness (framedata_measure.py), P2 = Kyo"
TIMING = ("startup", "active", "total")


@functools.lru_cache(None)
def _symbols():
    return {name: (addr, size) for name, addr, size in iter_symbols()}


def _addrs():
    return {n: a for n, (a, _) in _symbols().items()}


@functools.lru_cache(None)
def _names():
    return {a: n for n, (a, _) in _symbols().items()}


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


def _table_entries(tbl):
    addr, size = _symbols()[tbl]
    return [_names().get(elf_u32(addr + 4 * i)) for i in range((size or 0) // 4)]


@functools.lru_cache(None)
def _atck_tables(cid):
    """The plNN_atck step tables in dispatch order (stand P, stand K, crouch P, crouch K), from the matched C."""
    for p in glob.glob("src/*.c"):
        t = open(p).read()
        m = re.search(r"^void pl%02x_atck\(PLW \*wk\) \{(.*?)\n\}\n" % cid, t, re.M | re.S)
        if m:
            return re.findall(r"(pl%02x_\w+_tbl__\d+)\[wk->step\]" % cid, m.group(1))
    return []


def step_table(cid, move):
    """The step table a move's handler dispatches (routine 5 normals: plNN_atck; 7/8 specials: plNN_spN), or None."""
    m = re.match(r"special (\d+) ", move.get("label") or "")
    if move["kind"] == 2 and m:
        pat = re.compile(r"pl%02x_sp%x_(?:tbl|jp)__\d+$" % (cid, int(m.group(1))))
        hit = [n for n in _symbols() if pat.match(n)]
        if len(hit) == 1:
            return hit[0]
        b = re.search(r"\[(pl[0-9a-f]{2}_\w+)\]", move["label"])  # a step handler named in the label: its table
        if b:
            pat = re.compile(r"pl%02x_\w+_(?:tbl|jp)__\d+$" % cid)
            hit = [n for n in _symbols() if pat.match(n) and b.group(1) in _table_entries(n)]
            return hit[0] if len(hit) == 1 else None
        return None
    if move["kind"] == 3:
        inp = (move.get("input") or "").split(" / ")[0]
        if not inp or inp.startswith(("j.", "nj.")):
            return None
        tb = _atck_tables(cid)
        i = (2 if inp[:1] in "123" else 0) + (1 if inp.endswith("K") else 0)
        return tb[i] if i < len(tb) else None
    return None


def step_handlers(cid, move, steps):
    """[{"routine", "step", "fn", "addr"}] for the (routine_2, step) pairs a side ran through, from its step table."""
    tbl = step_table(cid, move)
    if not tbl or not steps:
        return None
    ent, a = _table_entries(tbl), _addrs()
    out = []
    for r2, st in steps:
        if r2 in (5, 7, 8) and 0 <= st < len(ent) and ent[st]:
            out.append({"routine": r2, "step": st, "fn": ent[st], "addr": f"{a[ent[st]]:#x}"})
    return {"table": tbl, "handlers": out}


def taken(m, s, jump):
    """Why the measured side s (framedata_measure row[side]) replaces the disc numbers of export move m, or None."""
    if not isinstance(s, dict) or "reason" in s or s.get("total") is None or s.get("chain") is None:
        return None
    keys = TIMING[:2] if jump else TIMING
    if all(s.get(k) == m.get(k) for k in keys):
        return None
    return "chain" if s["chain"] else "own animation"


def apply(doc, measured, candidates=None):
    """Overlay measured (a framedata_measure.py JSON) onto export doc in place; returns the number of moves whose
    timing changed. The disc values stay under m["disc"]; m["harness"] holds both sides as measured.
    candidates(m, side) -> the advantages the export offers for a side (framedata_measure.check's set); when given,
    sides with equal timing whose harness advantage is not among them get adv_<side>_harness."""
    rows = {(c["id"], r["kind"], r["no"]): r for c in measured["characters"] for r in c["moves"]}
    changed = 0
    for c in doc["characters"]:
        for m in c["moves"]:
            r = rows.get((c["id"], m["kind"], m["no"]))
            if not r:
                continue
            # D65: jump normals only (no total by definition); a j. special's total counts (Kim 2/53 on block)
            jump = r["kind"] == 3 and (r.get("input") or "").split(" / ")[0].startswith(("j.", "nj."))
            why = {side: taken(m, r.get(side), jump) for side in ("hit", "block")}
            sides = [side for side in ("hit", "block") if why[side]]
            if sides:
                changed += 1
                _take(c["id"], m, r, sides, why)
            if candidates:
                _advantage_only(m, r, sides, jump, candidates)
    return changed


def _take(cid, m, r, sides, why):
    m["disc"] = {k: m.get(k) for k in ("startup", "startup_community", "active", "recovery", "total",
                                        "adv_hit", "adv_block")}
    h = {"source": SOURCE, "sides": sides, "why": {side: why[side] for side in sides}}
    for side in ("hit", "block"):
        s = r.get(side)
        if isinstance(s, dict) and "reason" not in s and s.get("total") is not None:
            h[side] = {k: s.get(k) for k in ("startup", "active", "recovery", "total", "advantage", "chain", "gap")}
    chain, steps = [], []
    for side in sides:
        chain += [k for k in r[side]["chain"] if k not in chain]
        steps += [k for k in r[side].get("steps") or [] if k not in steps]
    h["handlers"] = {f"{k}/{n}": handlers(cid, k, n) for k, n in chain}
    h["steps"] = step_handlers(cid, m, steps)
    m["harness"] = h
    m["timing_source"] = "harness"
    top = r[sides[0]]
    for k in ("startup", "active", "recovery", "total"):
        m[k] = top[k]
    m["startup_community"] = top["startup"] - 1
    for side in sides:
        if r[side].get("advantage") is not None:
            m["adv_" + side] = r[side]["advantage"]


def _advantage_only(m, r, sides, jump, candidates):
    """Sides not taken whose timing equals the disc numbers but whose harness advantage the export does not give."""
    ref = m.get("disc") or m
    for side in ("hit", "block"):
        s = r.get(side)
        if (side not in sides and isinstance(s, dict) and "reason" not in s and s.get("advantage") is not None
                and s.get("chain") is not None and not (jump and side == "hit")
                and all(s.get(k) == ref.get(k) for k in (TIMING[:2] if jump else TIMING))
                and s["advantage"] not in candidates(m, side)):
            m[f"adv_{side}_harness"] = s["advantage"]
