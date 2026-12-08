#!/usr/bin/env python3
"""Name the code addresses in a PSP cvs2_crash.txt.

Usage: crash_report.py cvs2_crash.txt [ELF]   (default build/port-psp-release/cvs2_psp.elf)

The ELF must be the build that wrote the report; its .text size is checked.
"""
import bisect
import os
import pathlib
import re
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[3]
CODE = re.compile(r"^code ([0-9a-f]{8})-([0-9a-f]{8})")
LINE = re.compile(r"^\s*(epc |stack:|last call |registers:)")


def annotate(text: str, syms: list[tuple[int, str]], base: int, size: int) -> list[str]:
    """syms: sorted (address, name) as linked, with _ftext at base and size bytes of code."""
    starts = [a for a, _ in syms]
    sections, out = re.split(r"(?m)^(?===== (?!end))", text), []
    for sec in sections:
        m = next(filter(None, map(CODE.match, sec.splitlines())), None)
        lo, hi = (int(m[1], 16), int(m[2], 16)) if m else (0, 0)
        if m and hi - lo != size:
            out.append(f"!! other build: report has {hi - lo} bytes of code, the ELF {size}")
            lo = hi = 0

        def name(addr: int) -> str | None:
            i = bisect.bisect_right(starts, addr - lo + base) - 1
            return f"{syms[i][1]}+0x{addr - lo + base - starts[i]:x}" if lo <= addr < hi and i >= 0 else None

        for line in sec.splitlines():
            out.append(line)
            if LINE.match(line):
                for word in re.findall(r"\b[0-9a-f]{8}\b", line):
                    n = name(int(word, 16))
                    if n:
                        out.append(f"      {word}  {n}")
    return out


def elf_symbols(elf: str) -> tuple[list[tuple[int, str]], int, int]:
    dev = os.environ.get("PSPDEV", str(pathlib.Path.home() / "Sites/mvc2-psp/private/toolchains/pspdev"))
    nm = shutil.which("psp-nm") or f"{dev}/bin/psp-nm"
    syms, edge = [], {}
    for row in subprocess.run([nm, "-n", elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = row.split()
        if len(p) == 3:
            if p[2] in ("_ftext", "_etext"):
                edge[p[2]] = int(p[0], 16)
            elif p[1] in "tTwW" and not p[2].startswith(("$", ".")):
                syms.append((int(p[0], 16), p[2]))
    return syms, edge["_ftext"], edge["_etext"] - edge["_ftext"]


def main() -> int:
    if len(sys.argv) not in (2, 3):
        print(__doc__, file=sys.stderr)
        return 2
    elf = sys.argv[2] if len(sys.argv) == 3 else str(ROOT / "build/port-psp-release/cvs2_psp.elf")
    text = open(sys.argv[1], encoding="utf-8", errors="replace").read()
    print("\n".join(annotate(text, *elf_symbols(elf))))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
