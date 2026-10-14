#!/usr/bin/env python3
"""Infer translation-unit boundaries in .text from the ELF symbol table and
relocations. See NOTES.md "File boundaries" for the evidence.

1. Objects: the linker writes local symbols grouped per object, objects in link
   order, and link order == address order within every output section. A cut
   between symtab positions i and i+1 is valid when, for each section, every
   local before it lies below every local after it. This gives the finest
   partition consistent with the symtab (all sections, not just .text).
2. Text ownership: a local function belongs to its object; a global function
   belongs to the object of any local symbol it references (.relmain), since a
   static is only visible inside its own TU.
3. Functions with no evidence between two owned functions of objects A < B go
   to the side sharing their name prefix (ties go to B, i.e. the earliest cut).

Usage: find_files.py <ELF> [-v] [--yaml]
  prints "start name nfuncs", or with --yaml rewrites the .text subsegments of
  config/cvs2.yaml in place."""
import bisect, collections, re, struct, sys
sys.path.insert(0, __import__("os").path.dirname(__file__))
from elf_syms import read_syms

TEXT_START, TEXT_END = 0x100000, 0x36B080
# output sections (vram), from NOTES.md memory map
SECTIONS = [(0x100000, "text"), (0x36B080, "vutext"), (0x37C780, "data"),
            (0x3BF900, "rodata"), (0x3EFD00, "sdata"), (0x3F1F00, "sbss"),
            (0x3F29A4, "bss"), (0x56B300, None)]
SEC_ADDRS = [a for a, _ in SECTIONS]


def section_of(v):
    i = bisect.bisect_right(SEC_ADDRS, v) - 1
    return SECTIONS[i][1] if 0 <= i < len(SECTIONS) - 1 else None


def tok(name):
    return re.split(r"[_$@]", name.lstrip("_"))[0].lower() or name


def read_relocs(path):
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, = struct.unpack_from("<H", d, 0x30)
    for i in range(shnum):
        s = struct.unpack_from("<10I", d, shoff + i * 40)
        if s[1] == 9:  # SHT_REL
            for k in range(s[5] // 8):
                off, info = struct.unpack_from("<II", d, s[4] + k * 8)
                yield off, info >> 8


def main():
    elf, verbose = sys.argv[1], "-v" in sys.argv
    syms = list(read_syms(elf))
    nlocal = next(i for i, s in enumerate(syms) if i and s[4] != 0)
    funcs = sorted({v: n for n, v, sz, t, b, shn in syms
                    if t == 2 and TEXT_START <= v < TEXT_END}.items())
    addrs = [a for a, _ in funcs]
    fidx = {a: i for i, a in enumerate(addrs)}

    # --- 1. objects from per-section monotonicity of local symbols ---
    seq = []  # (symtab index, section, addr)
    for i in range(1, nlocal):
        n, v, sz, t, b, shn = syms[i]
        sec = section_of(v)
        if sec and sec != "vutext" and t in (1, 2):  # STT_SECTION/NOTYPE markers of empty
            # GCC sections share addresses across objects; .text markers are used as hard cuts
            seq.append((i, sec, v))
    secs = [s for _, s in SECTIONS if s]
    INF = 1 << 40
    sufmin = [dict.fromkeys(secs, INF)]
    for _, sec, v in reversed(seq):
        m = dict(sufmin[-1])
        m[sec] = min(m[sec], v)
        sufmin.append(m)
    sufmin.reverse()
    obj_of_sym, objects = {}, [[]]
    pmax = dict.fromkeys(secs, -1)
    for k, (i, sec, v) in enumerate(seq):
        obj_of_sym[i] = len(objects) - 1
        objects[-1].append(i)
        pmax[sec] = max(pmax[sec], v)
        if all(pmax[s] < sufmin[k + 1][s] for s in secs):
            objects.append([])
            pmax = dict.fromkeys(secs, -1)
    if not objects[-1]:
        objects.pop()

    # --- 2. evidence: owning object per function ---
    owner = [collections.Counter() for _ in funcs]
    for i in range(1, nlocal):
        n, v, sz, t, b, shn = syms[i]
        if t == 2 and v in fidx and i in obj_of_sym:
            owner[fidx[v]][obj_of_sym[i]] += 1000  # defined here: decisive
    for off, si in read_relocs(elf):
        if TEXT_START <= off < TEXT_END and si in obj_of_sym:
            f = bisect.bisect_right(addrs, off) - 1
            if f >= 0:
                owner[f][obj_of_sym[si]] += 1
    if "--dump" in sys.argv:  # debug: raw (pre-merge) owners, --dump 1BA000-1C4000
        lo_, hi_ = (int(x,16) for x in sys.argv[sys.argv.index('--dump')+1].split('-'))
        for k,(a,n) in enumerate(funcs):
            if lo_<=a<hi_ and owner[k]: print(f'#D {a:08X} {n} {dict(owner[k])}', file=sys.stderr)
    # Merge step-1 objects that must be one TU (step 1 over-splits objects whose
    # locals happen to be listed in address order):
    #  a) a function touching statics of objects A and B => A..B are one TU;
    #  b) object text is contiguous, so if A's functions appear again after B's
    #     (A < B in link order) then A..B are one TU.
    # cut[o]: may a TU boundary lie between object o and o+1?
    cut = [True] * len(objects)
    def roots():
        r, cur = [], 0
        for o in range(len(objects)):
            r.append(cur)
            if cut[o]:
                cur = o + 1
        return r
    for c in owner:
        if len(c) > 1:
            for o in range(min(c), max(c)):
                cut[o] = False
    changed = True
    while changed:
        changed, parent, top = False, roots(), -1
        for c in owner:
            for o in sorted({parent[x] for x in c}):
                if o < top:
                    for x in range(o, top):
                        if cut[x]:
                            cut[x], changed = False, True
                top = max(top, o)
    parent = roots()
    nmerged = len(set(parent))
    owner = [collections.Counter({parent[o]: n for o, n in c.items()}) for c in owner]
    conflicts = [(funcs[k][1], dict(c)) for k, c in enumerate(owner) if len(c) > 1]
    own = [c.most_common(1)[0][0] if c else None for c in owner]
    bad = []

    # --- 3. cuts ---
    cuts = {0}
    for a in (v for n, v, sz, t, b, shn in syms[:nlocal] if t == 3 and n == ".text"):
        if a in fidx:
            cuts.add(fidx[a])  # GCC object start markers: exact
    known = [k for k, o in enumerate(own) if o is not None]
    for k0, k1 in zip(known, known[1:]):
        if own[k0] == own[k1]:
            continue
        if any(k0 < c <= k1 for c in cuts):
            continue
        t0 = {tok(funcs[k][1]) for k in known if own[k] == own[k0]}
        t1 = {tok(funcs[k][1]) for k in known if own[k] == own[k1]}
        gap = [tok(funcs[k][1]) for k in range(k0 + 1, k1)]
        best, bestk = -1, 0
        for j in range(len(gap), -1, -1):
            s = sum(g in t0 for g in gap[:j]) + sum(g in t1 for g in gap[j:])
            if s >= best:
                best, bestk = s, j
        cuts.add(k0 + 1 + bestk)
    cuts = sorted(cuts)

    files, used = [], collections.Counter()
    for c0, c1 in zip(cuts, cuts[1:] + [len(funcs)]):
        names = [funcs[k][1] for k in range(c0, c1)]
        top = collections.Counter(tok(n) for n in names).most_common(1)[0][0]
        top = re.sub(r"[^a-z0-9]", "", top) or "f"
        files.append([addrs[c0], top, len(names)])
        used[top] += 1
    for f in files:
        if used[f[1]] > 1:
            f[1] = f"{f[1]}_{f[0]:06X}"
    if "--yaml" in sys.argv:
        off = lambda v: v - 0x100000 + 0x80
        out = ["      # .text: one c file per inferred TU (generated: tools/find_files.py --yaml)",
               "      - [0x80, c, crt0]  # crt0 (entry 0x100008), before the first ELF function symbol"]
        out += [f"      - [0x{off(a):X}, c, {name}]  # {n} funcs" for a, name, n in files]
        path = "config/cvs2.yaml"
        y = open(path).read().split("\n")
        i = next(k for k, l in enumerate(y) if "# .text: one c file" in l)
        j = next(k for k, l in enumerate(y) if ", bin, vutext]" in l)
        open(path, "w").write("\n".join(y[:i] + out + y[j:]))
    else:
        for a, name, n in files:
            print(f"{a:08X} {name} {n}")
    if verbose:
        print(f"# objects={len(objects)} merged={nmerged} owned={len(known)}/{len(funcs)} "
              f"multi-owner={len(conflicts)} backwards={len(bad)}", file=sys.stderr)
        for n, c in conflicts[:20]:
            print(f"#  multi {n} {c}", file=sys.stderr)
        for n in bad[:20]:
            print(f"#  backwards {n}", file=sys.stderr)


if __name__ == "__main__":
    main()
