#!/usr/bin/env python3
"""Splice permuter MATCHes back into automatch drafts. Usage (repo root):
  tools/permute_splice.py try/perm/batch.txt
For each `fn MATCH <source.c>` line: the function definition (and any new `static inline`
helper the permuter added) is taken from source.c and replaces the function in try/am/<fn>.c;
the result is re-checked with cmpfn and, on MATCH, the try/am/results.txt row becomes MATCH."""
import glob, os, re, subprocess, sys
from pathlib import Path
import scratch_runs
from match_results import rewrite_results
py = Path(__file__).resolve().parent.parent / '.venv/bin/python'
PY = str(py) if (py.is_file() and os.access(py, os.X_OK)) else sys.executable


def defs(text):
    """name -> full text of every function definition at top level."""
    out, i = {}, 0
    for m in re.finditer(r"^[A-Za-z_][^;{}()\n]*?\b(\w+)\s*\([^;{}]*\)\s*\{", text, re.M):
        if m.start() < i:
            continue
        d, j = 0, m.end() - 1
        while j < len(text):
            d += {"{": 1, "}": -1}.get(text[j], 0)
            if d == 0:
                break
            j += 1
        out[m.group(1)] = text[m.start():j + 1]
        i = j + 1
    return out


with scratch_runs.scope('permuter-splice') as run:
    ok = []
    for l in open(sys.argv[1]):
        p = l.split(maxsplit=2)
        if len(p) < 3 or p[1] != "MATCH":
            continue
        fn, src = p[0], p[2]
        targets = glob.glob(f"asm/nonmatchings/*/{fn}.s")
        if not targets:
            print(fn, "skip (no assembly target)")
            continue
        asm = targets[0]
        draft = f"try/am/{fn}.c"
        new, old = defs(open(src).read()), open(draft).read()
        od = defs(old)
        if fn not in new or fn not in od:
            print(fn, "skip (no def)"); continue
        helpers = [v for k, v in new.items() if k not in od and k != fn and v.lstrip().startswith("static")]
        out = old.replace(od[fn], "".join(h + "\n" for h in helpers) + new[fn])
        folder = run / "targets" / fn / "splice"
        folder.mkdir(parents=True, exist_ok=True)
        tmp = str(folder / (fn + ".c"))
        open(tmp, "w").write(out)
        r = subprocess.run([PY, "tools/cmpfn.py", asm, tmp, "-c -O3,p"], capture_output=True, text=True,
                           stdin=subprocess.DEVNULL, timeout=120, env=scratch_runs.environment()).stdout.strip().splitlines()
        if r and "MATCH" in r[-1]:
            open(draft, "w").write(out); ok.append(fn)
        else:
            print(fn, "splice:", r[-1] if r else "?")
    okset = set(ok)
    def mark_matches(rows):
        return [re.sub(r"^(\S+ \S+) \S+", r"\1 MATCH", x)
                if x.split() and x.split()[0] in okset else x for x in rows]
    if okset:
        rewrite_results("try/am/results.txt", mark_matches)
    print("spliced MATCH", len(ok))
