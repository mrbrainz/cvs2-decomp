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
import argparse, bisect, collections, os, re, struct, sys
sys.path.insert(0, __import__("os").path.dirname(__file__))
from elf_syms import read_syms

TEXT_START, TEXT_END = 0x100000, 0x36B080
# File offset where ELF-backed data ends and zero-initialized sbss/bss begin.
BSS_FILE_OFFSET = 0x2F1F80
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
    """(offset, symbol index) of every REL/RELA entry that patches an allocated section (TD-031):
    relocations for non-alloc (debug) sections would add false ownership votes."""
    d = open(path, "rb").read()
    if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 1:
        raise ValueError(f"{path}: not a 32-bit little-endian ELF")
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, = struct.unpack_from("<H", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
    for s in sh:
        size = {9: 8, 4: 12}.get(s[1])  # SHT_REL, SHT_RELA (addend unused)
        if not size or s[7] >= shnum or not sh[s[7]][2] & 2:  # sh_info target must be SHF_ALLOC
            continue
        for k in range(s[5] // size):
            off, info = struct.unpack_from("<II", d, s[4] + k * size)
            yield off, info >> 8


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("elf")
    ap.add_argument("-v", action="store_true", dest="verbose")
    ap.add_argument("--yaml", action="store_true")
    def address_range(value):
        try:
            lo, hi = (int(x, 16) for x in value.split("-"))
        except ValueError:
            raise argparse.ArgumentTypeError("expected HEX_START-HEX_END")
        if lo >= hi:
            raise argparse.ArgumentTypeError("range start must precede end")
        return lo, hi
    ap.add_argument("--dump", type=address_range, metavar="START-END")
    args = ap.parse_args()
    elf, verbose = args.elf, args.verbose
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
    relocs = list(read_relocs(elf))
    for off, si in relocs:
        if TEXT_START <= off < TEXT_END and si in obj_of_sym:
            f = bisect.bisect_right(addrs, off) - 1
            if f >= 0:
                owner[f][obj_of_sym[si]] += 1
    if args.dump:  # debug: raw (pre-merge) owners
        lo_, hi_ = args.dump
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
    data_segs = assign_data(syms, nlocal, obj_of_sym, parent, funcs, own, cuts, files,
                            relocs, verbose)

    if args.yaml:
        off = lambda v: v - 0x100000 + 0x80
        out = ["      # .text: one c file per inferred TU (generated: tools/find_files.py --yaml)",
               "      - [0x80, c, crt0]  # crt0 (entry 0x100008), before the first ELF function symbol"]
        out += [f"      - [0x{off(a):X}, c, {name}]  # {n} funcs" for a, name, n in files]
        path = "config/cvs2.yaml"
        y = open(path).read().split("\n")
        def marker(text):
            k = next((k for k, l in enumerate(y) if text in l), None)
            if k is None:
                sys.exit(f"find_files: marker {text!r} not found in {path}; nothing written")
            return k
        i = marker("# .text: one c file")
        j = marker(", bin, vutext]")
        out.append(y[j])  # vutext
        out.append("      # data sections: one asm file per TU and section (generated)")
        for sec, start, name, n in data_segs:
            if sec in ("sbss", "bss"):
                out.append(f"      - {{ start: 0x{BSS_FILE_OFFSET:X}, type: {sec}, vram: 0x{start:X}, name: {name} }}  # {n} syms")
            else:
                out.append(f"      - [0x{off(start):X}, {sec}, {name}]  # {n} syms")
        k = marker("elf_tail]")
        tmp = path + ".tmp"  # atomic: a crash never leaves a truncated shared config
        with open(tmp, "w") as f:
            f.write("\n".join(y[:i] + out + y[k:]))
        os.replace(tmp, path)
    else:
        for a, name, n in files:
            print(f"{a:08X} {name} {n}")
    if verbose:
        print(f"# objects={len(objects)} merged={nmerged} owned={len(known)}/{len(funcs)} "
              f"multi-owner={len(conflicts)}", file=sys.stderr)
        for n, c in conflicts[:20]:
            print(f"#  multi {n} {c}", file=sys.stderr)


# Section starts used for the data subsegments (vram). .bss starts at 0x3F29B0, not
# __bss_start 0x3F29A4: a 16-aligned start keeps ld from padding (first sym 0x3F2A00).
DATA_SECTIONS = [("data", 0x37C780, 0x3BF900), ("rodata", 0x3BF900, 0x3EFD00),
                 ("sdata", 0x3EFD00, 0x3F1F00), ("sbss", 0x3F1F00, 0x3F29B0),
                 ("bss", 0x3F29B0, 0x56B300)]


def assign_data(syms, nlocal, obj_of_sym, parent, funcs, own, cuts, files, relocs, verbose):
    """Assign every data symbol to a TU, keeping link order in each section.
    Evidence: a local (static) is pinned to its object; a data symbol whose
    initializer points at a static (data->text/data reloc to a local) is pinned
    to that object too; references from a TU's code to a global data symbol are
    votes. Solved as a maximum-weight chain with non-decreasing labels.
    Objects with data but no code become data-only TUs ("<prev>_d<addr>")."""
    addrs = [a for a, _ in funcs]
    tu_of_func = []
    for t, (c0, c1) in enumerate(zip(cuts, cuts[1:] + [len(funcs)])):
        tu_of_func += [t] * (c1 - c0)
    root_tu = {}
    for k, o in enumerate(own):
        if o is not None:
            root_tu.setdefault(o, tu_of_func[k])
    # GCC objects: symtab lists __gnu_compiled_c, .data/.text markers, then statics.
    # A code-less root whose statics follow a .text marker belongs to that object.
    fidx = {a: i for i, a in enumerate(addrs)}
    gcc_tu, cur, cur_obj = {}, None, None
    for i, (n, v, sz, t, b, shn) in enumerate(syms[:nlocal]):
        if n == "__gnu_compiled_c":
            cur = None
        elif t == 3 and n == ".text" and v in fidx:
            cur = tu_of_func[fidx[v]]
        elif cur is not None and i in obj_of_sym:
            # only the step-1 object directly following the markers
            o = obj_of_sym[i]
            if cur_obj is None:
                cur_obj = o
            if o != cur_obj:
                cur = None
                continue
            gcc_tu.setdefault(parent[o], cur)
        if t == 3 and n == ".text":
            cur_obj = None
    for r, t in gcc_tu.items():
        root_tu.setdefault(r, t)
    # label for every root object: (tu, 0) for code TUs, (prev tu, root) for data-only
    label_of_root, prev = {}, 0
    for r in sorted(set(parent)):
        if r in root_tu:
            prev = root_tu[r]
            label_of_root[r] = (prev, -1)
        else:
            label_of_root[r] = (prev, r)
    sym_label = {i: label_of_root[parent[o]] for i, o in obj_of_sym.items()}

    allsyms = sorted({v: (i, sz) for i, (n, v, sz, t, b, shn) in enumerate(syms)
                      if t == 1 and DATA_SECTIONS[0][1] <= v < DATA_SECTIONS[-1][2]}.items())
    # several symbols may share an address; keep any local one for pinning
    local_at = {}
    for i, (n, v, sz, t, b, shn) in enumerate(syms[:nlocal]):
        if t == 1 and i in sym_label:
            local_at.setdefault(v, sym_label[i])
    sa = [v for v, _ in allsyms]
    votes = [collections.Counter() for _ in sa]
    PIN = 10 ** 6
    for k, v in enumerate(sa):
        if v in local_at:
            votes[k][local_at[v]] += PIN
    for off, si in relocs:
        tgt = syms[si][1] if si < len(syms) else None
        if TEXT_START <= off < TEXT_END:  # code -> data: vote for the code's TU
            if tgt is None or not (sa and sa[0] <= tgt < DATA_SECTIONS[-1][2]):
                continue
            k = bisect.bisect_right(sa, tgt) - 1
            f = bisect.bisect_right(addrs, off) - 1
            if k >= 0 and f >= 0 and si >= nlocal:
                votes[k][(tu_of_func[f], -1)] += 1
        elif sa and sa[0] <= off < DATA_SECTIONS[-1][2] and si in sym_label:
            k = bisect.bisect_right(sa, off) - 1  # initializer points at a static
            if k >= 0:
                votes[k][sym_label[si]] += PIN

    # A symbol pinned to several labels (e.g. a static table pointing at another
    # object's static) proves those objects are one TU: unify, preferring code TUs.
    uf = {}
    def find(l):
        while uf.get(l, l) != l:
            l = uf[l]
        return l
    for c in votes:
        pins = [find(l) for l, w in c.items() if w >= PIN]
        for l in pins[1:]:
            a, b = sorted((find(pins[0]), l), key=lambda x: (x[1] != -1, x))
            if a != b:
                uf[b] = a
    votes = [collections.Counter({find(l): w for l, w in c.items()}) for c in votes]

    out = []
    for sec, lo, hi in DATA_SECTIONS:
        ks = [k for k, v in enumerate(sa) if lo <= v < hi]
        labels = sorted({l for k in ks for l in votes[k]})
        rank = {l: r for r, l in enumerate(labels)}
        # Fenwick tree for prefix max over label rank: (score, node)
        nlab = len(labels)
        tree = [(0, None)] * (nlab + 1)
        def query(r):
            best, r = (0, None), r + 1
            while r > 0:
                best = max(best, tree[r], key=lambda x: x[0])
                r -= r & -r
            return best
        def update(r, val):
            r += 1
            while r <= nlab:
                if val[0] > tree[r][0]:
                    tree[r] = val
                r += r & -r
        nodes = []  # (k, label, back)
        for k in ks:
            cand = []
            for l, w in votes[k].items():
                sc, back = query(rank[l])
                cand.append((sc + w, l, back))
            for sc, l, back in cand:
                nodes.append((k, l, back))
                update(rank[l], (sc, len(nodes) - 1))
        best = query(nlab - 1)[1] if nlab else None
        chosen = {}
        while best is not None:
            k, l, back = nodes[best]
            chosen[k] = l
            best = back
        lost = sum(1 for k in ks if votes[k] and any(w >= PIN for w in votes[k].values())
                   and (k not in chosen or votes[k][chosen[k]] < PIN))
        if verbose:
            for k in ks:
                pins = [l for l, w in votes[k].items() if w >= PIN]
                if pins and (k not in chosen or votes[k][chosen[k]] < PIN):
                    i = allsyms[k][1][0]
                    print(f"#  unsatisfied {sec} {sa[k]:08X} {syms[i][0]} pins={pins} "
                          f"chosen={chosen.get(k)}", file=sys.stderr)
        cur = chosen[min(chosen)] if chosen else (0, -1)
        runs = []
        for k in ks:
            cur = chosen.get(k, cur)
            if not runs or runs[-1][1] != cur:
                runs.append([sa[k], cur, 0])
            runs[-1][2] += 1
        if runs:
            runs[0][0] = lo
        else:
            runs = [[lo, (0, -1), 0]]
        for start, (t, r), n in runs:
            name = files[t][1] if r == -1 else f"{files[t][1]}_d{start:06X}"
            out.append((sec, start, name, n))
        if verbose:
            print(f"# {sec}: {len(ks)} syms, {len(runs)} files, pinned-but-unsatisfied={lost}",
                  file=sys.stderr)
    return out


if __name__ == "__main__":
    main()
