#!/usr/bin/env python3
"""Real-data check for port/shims/host_motion.c (FLIB.md "Hierarchy and motion sets").

For each AFS02 stage/effect model entry: parses the AHI (entry header +04) in Python, poses it independently
(row vectors; local = scaled-nothing RotX then RotY then RotZ on the rows as in plvecRotX/Y/Z, row 3 = translation;
world = local * parent world; trees from the type-0 block), runs build/motion_test on the raw entry and compares:
node count (= plAHIGetModelNum), id/mesh/child/sibling per node, world (rel 1e-4) and world * inv = identity.
Also checks the format invariants the builder relies on: each tree's models are contiguous from its root, the
trees cover every model once, and model +04 is the parent along the child/sibling chains.

Usage: motion_ref.py [ENTRY ...]   (default: every entry in 173..297 / 491..511 odd that parses as AHI)"""
import math, os, struct, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "tools"))
import afs

def parse(d):
    ahi, = struct.unpack_from("<I", d, 4)
    flags, nb, _ = struct.unpack_from("<3I", d, ahi)
    p, trees, models = ahi + 12, [], []
    for _ in range(nb):
        t, c, s = struct.unpack_from("<3I", d, p)
        if s < 12 or p + s > len(d):
            raise ValueError("not an AHI")
        if t & 0xFF == 0:
            n, = struct.unpack_from("<I", d, p + 4)
            trees = list(struct.unpack_from(f"<{n}I", d, p + 12))
        else:
            q = p + 12
            mid, = struct.unpack_from("<H", d, q)
            par, ch, sib = struct.unpack_from("<3i", d, q + 4)
            sc, rot, tr = (struct.unpack_from("<4f", d, q + o) for o in (0x10, 0x20, 0x30))
            mesh, = struct.unpack_from("<H", d, q + 0x40)
            models.append(dict(id=mid, parent=par, child=ch, sib=sib, rot=rot, trans=tr, mesh=mesh))
        p += s
    return flags, trees, models

def mul(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]

def local(m):
    x, y, z = m["rot"][:3]
    def rx(a):  # plvecRotX on a row: y' = c y - s z, z' = s y + c z
        c, s = math.cos(a), math.sin(a); return [[1, 0, 0, 0], [0, c, s, 0], [0, -s, c, 0], [0, 0, 0, 1]]
    def ry(a):  # x' = c x + s z, z' = -s x + c z
        c, s = math.cos(a), math.sin(a); return [[c, 0, -s, 0], [0, 1, 0, 0], [s, 0, c, 0], [0, 0, 0, 1]]
    def rz(a):  # x' = c x - s y, y' = s x + c y
        c, s = math.cos(a), math.sin(a); return [[c, s, 0, 0], [-s, c, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]
    r = mul(mul(rx(x), ry(y)), rz(z))
    r[3] = [m["trans"][0], m["trans"][1], m["trans"][2], 1.0]
    return r

def reference(trees, models):
    """Returns per-node tuples in AR_set_model order and the list of format problems."""
    out, errs, seen = [], [], set()
    for t, root in enumerate(trees):
        cnt = [0]
        def count(i):
            cnt[0] += 1
            if models[i]["child"] != -1: count(models[i]["child"])
            if models[i]["sib"] != -1: count(models[i]["sib"])
        count(root)
        n = cnt[0]
        world = {}
        def pose(i, parent):
            world[i] = mul(local(models[i]), parent)
            if models[i]["child"] != -1: pose(models[i]["child"], world[i])
            if models[i]["sib"] != -1: pose(models[i]["sib"], parent)
        pose(root, [[float(i == j) for j in range(4)] for i in range(4)])
        if set(world) != set(range(root, root + n)):
            errs.append(f"tree {t}: models not contiguous from root {root}")
        seen |= set(world)
        for i in range(root, root + n):
            m = models[i]
            rel = lambda v: -1 if v == -1 else v - root
            out.append((m["id"], m["mesh"] if m["mesh"] != 0xFFFF else -1, rel(m["child"]), rel(m["sib"]), world.get(i)))
    if seen != set(range(len(models))):
        errs.append(f"trees cover {len(seen)} of {len(models)} models")
    par = {}
    for i, m in enumerate(models):
        c = m["child"]
        while c != -1:
            par[c] = i; c = models[c]["sib"]
    for i, m in enumerate(models):
        if m["parent"] != par.get(i, -1):
            errs.append(f"model {i}: +04 parent {m['parent']} != chain parent {par.get(i, -1)}"); break
    return out, errs

def check(entry, exe):
    d = afs.entry(entry)
    try:
        flags, trees, models = parse(d)
    except (ValueError, struct.error):
        return None
    ref, errs = reference(trees, models)
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
        f.write(d); path = f.name
    try:
        lines = subprocess.run([exe, path], capture_output=True, text=True, check=True).stdout.split("\n")
    finally:
        os.unlink(path)
    head = lines[0].split()
    if int(head[5]) != len(models) or int(head[3]) != len(models):
        errs.append(f"nodes {head[5]} / models {head[3]} != {len(models)}")
    worst = 0.0
    for k, line in enumerate(l for l in lines[1:] if l):
        v = line.split()
        nid, mesh, ch, sib = (int(x) for x in v[1:5])
        w = [float(x) for x in v[5:21]]; inv = [float(x) for x in v[21:37]]
        rid, rmesh, rch, rsib, rw = ref[k]
        if (nid, mesh, ch, sib) != (rid, rmesh, rch, rsib):
            errs.append(f"node {k}: {(nid, mesh, ch, sib)} != {(rid, rmesh, rch, rsib)}"); continue
        for j in range(16):
            r = rw[j // 4][j % 4]
            worst = max(worst, abs(w[j] - r) / max(1.0, abs(r)))
        W = [w[i * 4:i * 4 + 4] for i in range(4)]; I = [inv[i * 4:i * 4 + 4] for i in range(4)]
        p = mul(W, I)
        e = max(abs(p[i][j] - (i == j)) for i in range(4) for j in range(4))
        if e > 1e-3:
            errs.append(f"node {k}: world * inv off identity by {e:.2g}")
    if worst > 1e-4:
        errs.append(f"world differs by {worst:.2g} (relative)")
    nrot = sum(any(abs(a) > 1e-6 for a in m["rot"][:3]) for m in models)
    deep = max((sum(1 for _ in iter(lambda c=[i]: (c.__setitem__(0, models[c[0]]["parent"]), c[0])[1] != -1, False)) for i in range(len(models))), default=0)
    return len(trees), len(models), nrot, deep, worst, errs

def main(args):
    exe = os.path.join(HERE, "..", "build", "motion_test")
    entries = [int(a, 0) for a in args] or list(range(173, 298, 2)) + list(range(491, 512, 2))
    bad = 0; done = 0
    for e in entries:
        r = check(e, exe)
        if r is None:
            if args: print(f"{e}: not an AHI entry")
            continue
        t, n, nrot, deep, worst, errs = r; done += 1
        print(f"{e}: trees {t} models {n} rotated {nrot} depth {deep} max rel {worst:.1e} {'OK' if not errs else 'FAIL'}")
        for x in errs[:5]: print("   ", x)
        bad += bool(errs)
    print(f"{done} entries, {bad} failed")
    return 1 if bad else 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
