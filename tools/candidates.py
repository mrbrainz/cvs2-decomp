#!/usr/bin/env python3
"""List unmatched functions (INCLUDE_ASM in src/*.c) ranked by instruction count.

Usage: candidates.py [--max N] [--tu GLOB] [--game]
  --game  only game-code TUs (skips CRI/ADX, sce*, libc/libm, kernel, network/modem libs)
Output: <instrs> <tu> <function>"""
import argparse, fnmatch, glob, re, os

from library import is_library, is_library_tu  # noqa: E402


class _Lib:
    """Alias kept for port/tools/game_tus.py (Port row): same answer as library.is_library_tu."""
    @staticmethod
    def match(tu):
        return is_library_tu(tu)


LIB = _Lib()


def instrs(path):
    return sum(1 for l in open(path) if re.match(r"\s+/\*.*\*/\s+\S", l))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--max", type=int, default=1 << 30)
    ap.add_argument("--tu", default="*")
    ap.add_argument("--game", action="store_true")
    a = ap.parse_args()
    rows = []
    for src in glob.glob("src/*.c"):
        tu = os.path.basename(src)[:-2]
        if not fnmatch.fnmatch(tu, a.tu):
            continue
        for m in re.finditer(r'INCLUDE_ASM\("asm/nonmatchings/([^"]+)", (\w+)\);', open(src).read()):
            if a.game and is_library(tu, m.group(2)):
                continue
            s = f"asm/nonmatchings/{m.group(1)}/{m.group(2)}.s"
            if os.path.exists(s):
                n = instrs(s)
                if n <= a.max:
                    rows.append((n, tu, m.group(2)))
    for n, tu, fn in sorted(rows):
        print(n, tu, fn)


if __name__ == "__main__":
    main()
