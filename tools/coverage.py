#!/usr/bin/env python3
"""Label coverage of tools/framedata.py output: labelled/total animations per list.

Reads <dir>/*.txt (default assets/fd, from `framedata.py all`). An animation line is
`kind K no N @0xOFF[  = label]`; entries at @0x0 (empty slots) are excluded.

Usage: coverage.py [dir]            print the table
       coverage.py [dir] --check    compare with tools/coverage_baseline.json; exit 1 if a
                                    labelled count drops or a total changes
       coverage.py [dir] --update   rewrite the baseline (counts only, no disc data)"""
import glob, json, re, sys

BASELINE = "tools/coverage_baseline.json"
LINE = re.compile(r"kind (\w+) no (\d+) @(0x[0-9a-f]+)(  = .*|  alias of .*)?$")  # alias (D61): counted, unlabelled
ROWS = ("kind0", "kind1", "kind2", "kind3", "kind3>=30", "proj", "eff")


def count(d):
    out = {r: [0, 0] for r in ROWS}
    files = sorted(glob.glob(f"{d}/*.txt"))
    if not files:
        sys.exit(f"no {d}/*.txt: run tools/framedata.py all {d}")
    for path in files:
        for l in open(path):
            m = LINE.match(l)
            if not m or int(m.group(3), 16) == 0:
                continue
            k, no, lab = m.group(1), int(m.group(2)), bool(m.group(4) and m.group(4).startswith("  ="))
            rows = [k if k in ("proj", "eff") else f"kind{k}"]
            if k == "3" and no >= 30:
                rows.append("kind3>=30")
            for r in rows:
                if r in out:
                    out[r][0] += lab
                    out[r][1] += 1
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    cur = count(args[0] if args else "assets/fd")
    for r in ROWS:
        n, t = cur[r]
        print(f"{r:10s} {n:5d}/{t:5d}  {100 * n / t if t else 0:5.1f}%")
    if "--update" in sys.argv:
        with open(BASELINE, "w") as f:
            json.dump({r: {"labelled": n, "total": t} for r, (n, t) in cur.items()}, f, indent=1)
            f.write("\n")
        print(f"wrote {BASELINE}")
    elif "--check" in sys.argv:
        base = json.load(open(BASELINE))
        bad = []
        for r in ROWS:
            b, (n, t) = base.get(r), cur[r]
            if b is None:
                bad.append(f"{r}: not in baseline")
            elif t != b["total"]:
                bad.append(f"{r}: total {b['total']} -> {t}")
            elif n < b["labelled"]:
                bad.append(f"{r}: labelled {b['labelled']} -> {n}")
            elif n > b["labelled"]:
                print(f"{r}: labelled {b['labelled']} -> {n} (improved; run --update)")
        for x in bad:
            print("REGRESSION " + x)
        sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
