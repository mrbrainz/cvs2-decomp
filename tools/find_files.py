#!/usr/bin/env python3
"""Infer translation-unit boundaries in .text from the ELF symbol table.

Evidence (see NOTES.md "File boundaries"):
- The linker writes local symbols grouped per object, objects in link order.
  Link order == address order, so a cut between symtab positions i and i+1 is
  valid when every local function before it lies below every local after it
  (prefix-max < suffix-min). This yields the finest partition consistent with
  the symtab; objects with no local functions get absorbed into a neighbour.
- GCC-built lib objects carry a `.text` STT_SECTION symbol at their exact start.
- Global functions between two runs are assigned to the side whose name prefix
  they share (ties go to the later file).

Usage: find_files.py <ELF> [--yaml]   (prints one line per file: start name nfuncs)"""
import collections, re, sys
sys.path.insert(0, __import__("os").path.dirname(__file__))
from elf_syms import read_syms

TEXT_START, TEXT_END = 0x100000, 0x36B080


def tok(name):
    return re.split(r"[_$@]", name.lstrip("_"))[0].lower() or name


def main():
    syms = list(read_syms(sys.argv[1]))
    funcs = sorted({v: n for n, v, sz, t, b, shn in syms
                    if t == 2 and TEXT_START <= v < TEXT_END}.items())
    addrs = [a for a, _ in funcs]
    idx = {a: i for i, a in enumerate(addrs)}
    # local funcs + GCC .text markers in symtab order
    seq, hard = [], set()
    for n, v, sz, t, b, shn in syms:
        if b == 0 and TEXT_START <= v < TEXT_END:
            if t == 2:
                seq.append(v)
            elif t == 3 and n == ".text":
                hard.add(v)
    sufmin = [0] * (len(seq) + 1)
    sufmin[-1] = TEXT_END
    for i in range(len(seq) - 1, -1, -1):
        sufmin[i] = min(seq[i], sufmin[i + 1])
    runs, cur, pmax = [], [], -1
    for i, v in enumerate(seq):
        cur.append(v)
        pmax = max(pmax, v)
        if pmax < sufmin[i + 1]:
            runs.append(cur)
            cur, pmax = [], -1
    if cur:
        runs.append(cur)
    # cut positions (function indices where a new file starts)
    cuts = {0}
    for a in hard:
        if a in idx:
            cuts.add(idx[a])
    for r0, r1 in zip(runs, runs[1:]):
        lo, hi = idx[max(r0)], idx[min(r1)]  # gap funcs are lo+1 .. hi-1
        if any(lo < idx.get(h, -1) <= hi for h in hard):
            continue  # a GCC marker already fixes this boundary
        t0 = collections.Counter(tok(funcs[idx[a]][1]) for a in r0)
        t1 = collections.Counter(tok(funcs[idx[a]][1]) for a in r1)
        gap = [tok(funcs[k][1]) for k in range(lo + 1, hi)]
        best, bestk = -1, None
        for k in range(len(gap), -1, -1):  # prefer earliest k on ties
            s = sum(g in t0 for g in gap[:k]) + sum(g in t1 for g in gap[k:])
            if s >= best:
                best, bestk = s, k
        cuts.add(lo + 1 + bestk)
    cuts = sorted(cuts)
    files, used = [], collections.Counter()
    for c0, c1 in zip(cuts, cuts[1:] + [len(funcs)]):
        names = [funcs[k][1] for k in range(c0, c1)]
        top = collections.Counter(tok(n) for n in names).most_common(1)[0][0]
        top = re.sub(r"[^a-z0-9]", "", top) or "f"
        files.append([addrs[c0], top, len(names)])
        used[top] += 1
    for f in files:  # disambiguate: always add address when the prefix repeats
        if used[f[1]] > 1:
            f[1] = f"{f[1]}_{f[0]:06X}"
    for a, name, n in files:
        print(f"{a:08X} {name} {n}")


if __name__ == "__main__":
    main()
