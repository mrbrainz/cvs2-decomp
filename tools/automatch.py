#!/usr/bin/env python3
"""Batch matching: m2c draft -> compile with MWCC -> compare (tools/cmpfn.py).

Usage:
  automatch.py try   [--max N] [--tu GLOB] [--limit K] [--learn]   # drafts into try/am/, logs results
  automatch.py apply [--tu GLOB]                                     # put MATCHes into src/, rebuild, verify

`try` writes try/am/<fn>.c and appends "<fn> <tu> <status>" to try/am/results.txt
(status: MATCH, diff=N, compile, m2c). --learn adds PLW fields that m2c could not name
(`wk->unkXYZ`) to include/fields/PLW.txt, typed from the load/store width in the asm, then
regenerates include/plw.h (gen_struct asserts every offset) and retries once.
`apply` replaces each matched INCLUDE_ASM with its C, adds missing prototypes/externs to the
top of the TU, runs `ninja`, and reverts the TU if the build is not byte-identical.
Everything under try/ is scratch (gitignored)."""
import argparse, os, re, subprocess, sys

PY = ".venv/bin/python"
OUT = "try/am"
HDR = '#include "common.h"\n#include "plw.h"\n'
WIDTH = {"lb": "s8", "lbu": "u8", "sb": "s8", "lh": "s16", "lhu": "u16", "sh": "s16", "lw": "s32", "sw": "s32"}
PLW_TUS = re.compile(r"^(pl[0-9a-f]{2}|pl_|dm|nage|em_|pshl|pls|efct|pet|smoke|free14|move_|bat|win|check)")


def sh(cmd, **kw):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True, stdin=subprocess.DEVNULL, **kw)


def prototypes():
    """name -> declaration, from every src/*.c (first one wins) and include/*.h."""
    decl = {}
    files = [f"src/{f}" for f in sorted(os.listdir("src")) if f.endswith(".c")]
    for f in files:
        for m in re.finditer(r"^(?:extern )?[A-Za-z_][\w ]*?[\s*]+(\w+)\(([^;{}]*)\);", open(f).read(), re.M):
            decl.setdefault(m.group(1), m.group(0))
        for m in re.finditer(r"^extern [^;(]*?(\w+)(\[[^\]]*\])*;", open(f).read(), re.M):
            decl.setdefault(m.group(1), m.group(0))
    return decl


def context(decl, fn, plw_arg, tu_fns=()):
    body = HDR + "\n".join(v for k, v in decl.items() if k != fn)
    if plw_arg:
        # this function and the TU's other undeclared functions: guess `void f(PLW *wk)` so m2c
        # passes wk explicitly (cmpfn rejects the guess if it changes codegen)
        body += "".join(f"\nvoid {f}(PLW *wk);" for f in dict.fromkeys([fn, *tu_fns]) if f not in decl)
    open(f"{OUT}/ctx_in.c", "w").write(body + "\n")
    r = sh(f"clang -E -P -Iinclude {OUT}/ctx_in.c -o {OUT}/ctx.h")
    return r.returncode == 0


def m2c_asm(asm):
    """Copy of the splat .s for m2c: tail calls `j func` (+ delay slot) become
    `<delay>; jal func; nop; jr $ra; nop`, which m2c decompiles as a call + return."""
    out, lines = [], open(asm).read().splitlines()
    k = 0
    while k < len(lines):
        l = lines[k]
        m = re.match(r"(\s+/\*.*?\*/\s+)j\s+([A-Za-z_]\w*)\s*$", l)
        if m and not m.group(2).startswith(".L") and k + 1 < len(lines):
            pre = m.group(1)
            out += [lines[k + 1], f"{pre}jal        {m.group(2)}", f"{pre}nop", f"{pre}jr         $ra", f"{pre}nop"]
            k += 2
            continue
        out.append(l)
        k += 1
    p = f"{OUT}/m2c_in.s"
    open(p, "w").write("\n".join(out) + "\n")
    return p


def m2c(asm):
    r = sh(f"{PY} tools/m2c/m2c.py -t mipsel-gcc-c --context {OUT}/ctx.h {m2c_asm(asm)}")
    return r.stdout


def fixup(code):
    """Make m2c output compilable: '?' externs -> s32, macros from m2c_macros.h."""
    if "M2C_ERROR" in code or "Decompilation failure" in code:
        return None
    out = []
    for l in code.splitlines():
        l = re.sub(r"/\* extern \*/|/\* compiler-managed \*/", "", l).rstrip()
        if l.startswith("? "):
            l = "s32 " + l[2:]
        l = re.sub(r"\(\?\)", "(s32)", l)
        if "?" in l and l.strip().startswith(("extern", "static")):
            l = l.replace("?", "s32")
        out.append(l)
    code = "\n".join(out) + "\n"
    if "M2C_" in code:
        code = open("tools/m2c/m2c_macros.h").read() + "\n" + code
    return HDR + code


def learn_fields(code, asm):
    """Add PLW fields m2c printed as `->unkXYZ` (unknown offset) to PLW.txt. Returns count."""
    offs = sorted({int(x, 16) for x in re.findall(r"->unk([0-9A-F]+)\b", code)})
    if not offs:
        return 0
    text = open(asm).read()
    path = "include/fields/PLW.txt"
    lines = open(path).read().splitlines()
    known = {}
    for l in lines:
        m = re.match(r"(0x[0-9A-Fa-f]+)\s+(\w+\*?)\s+(\w+)(\[(\d+)\])?", l)
        if m:
            size = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4}.get(m.group(2), 4)
            known[int(m.group(1), 16)] = size * int(m.group(5) or 1)
    added = 0
    for o in offs:
        m = re.search(rf"\b(l[bhw]u?|s[bhw])\s+\$\w+, {o:#X}\(".replace("0X", "0x"), text)
        if not m or m.group(1) not in WIDTH:
            continue
        t = WIDTH[m.group(1)]
        sz = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4}[t]
        if o % sz or any(k < o + sz and o < k + n for k, n in known.items()):
            continue  # misaligned or overlaps a known field
        lines.append(f"0x{o:03X} {t} unk_{o:03X}            # automatch: {m.group(1)} in {os.path.basename(asm)[:-2]}")
        known[o] = sz
        added += 1
    if added:
        hdr = [l for l in lines if not re.match(r"0x", l)]
        flds = sorted((l for l in lines if re.match(r"0x", l)), key=lambda l: int(l.split()[0], 16))
        open(path, "w").write("\n".join(hdr + flds) + "\n")
        if sh(f"{PY} tools/gen_struct.py include/plw.h").returncode:
            return 0
    return added


def try_one(decl, fn, tu, asm, learn, tu_fns=()):
    for attempt in range(2):
        code = None
        for plw_arg in ((True, False) if PLW_TUS.match(tu) else (False,)):
            if not context(decl, fn, plw_arg, tu_fns):
                return "ctx"
            raw = m2c(asm)
            if learn and attempt == 0 and learn_fields(raw, asm):
                break  # struct changed: redo with the new fields
            code = fixup(raw)
            if code and not re.search(r"->unk[0-9A-F]+\b|arg\d->", code):
                break
        else:
            pass
        if code is None or re.search(r"->unk[0-9A-F]+\b", code):
            if learn and attempt == 0:
                continue
            return "m2c"
        src = f"{OUT}/{fn}.c"
        open(src, "w").write(code)
        r = sh(f"{PY} tools/cmpfn.py {asm} {src} '-c -O3,p'")
        if r.returncode:
            return "compile"
        return "MATCH" if "MATCH" in r.stdout else "diff=" + r.stdout.split(":")[-1].split()[0]
    return "m2c"


def cmd_try(a):
    os.makedirs(OUT, exist_ok=True)
    cands = sh(f"{PY} tools/candidates.py --game --max {a.max} --tu '{a.tu}'").stdout.split("\n")
    done = set()
    res = f"{OUT}/results.txt"
    if os.path.exists(res):
        done = {l.split()[0] for l in open(res)}
    decl = prototypes()
    tu_fns = {}
    n = 0
    for row in cands:
        if not row.strip():
            continue
        cnt, tu, fn = row.split()
        if fn in done:
            continue
        asm = next((f"asm/nonmatchings/{d}/{fn}.s" for d in [tu] if os.path.exists(f"asm/nonmatchings/{d}/{fn}.s")), None)
        if not asm:
            m = re.search(rf'INCLUDE_ASM\("asm/nonmatchings/([^"]+)", {fn}\)', open(f"src/{tu}.c").read())
            asm = m and f"asm/nonmatchings/{m.group(1)}/{fn}.s"
        if tu not in tu_fns:
            tu_fns[tu] = re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', open(f"src/{tu}.c").read())
        st = try_one(decl, fn, tu, asm, a.learn, tu_fns[tu])
        with open(res, "a") as f:
            f.write(f"{fn} {tu} {st} {cnt}\n")
        print(f"{fn:40s} {tu:16s} {cnt:>4s} {st}", flush=True)
        n += 1
        if a.limit and n >= a.limit:
            break


def _apply_one(s, tu, fn):
    """Return new TU source with fn's draft in place of its INCLUDE_ASM (or None)."""
    c = open(f"{OUT}/{fn}.c").read().replace(HDR, "")
    m = re.search(rf"^[^\n;]*\b{fn}\([^;]*?\)\s*\{{", c, re.M)
    if not m:
        return None
    body, head = c[m.start():], c[:m.start()]
    new = re.sub(rf'INCLUDE_ASM\("asm/nonmatchings/[^"]+", {fn}\);\n', lambda _: body.rstrip() + "\n", s)
    if new == s:
        return None
    if '#include "plw.h"' not in new:
        new = new.replace('#include "common.h"\n', HDR, 1)
    keep = []
    for l in head.splitlines():
        if not l.strip() or l.startswith(("#", "//", "/*", " *")):
            continue
        name = re.search(r"(\w+)\s*(\(|\[|;)", l)
        if name and not re.search(rf"\b{name.group(1)}\b\s*(\(|\[|;)", new.replace(body, "")):
            keep.append(l)
    proto = re.sub(r"\(.*\)", "()", m.group(0).rstrip("{ \n"), flags=re.S) + ";"
    if not re.search(rf"\b{fn}\s*\([^)]*\)\s*;", new):
        keep.append(proto)
    if keep:
        new = new.replace(HDR, HDR + "\n".join(keep) + "\n", 1)
    return new


def cmd_apply(a):
    """One function at a time: keep it if the build stays byte-identical, else revert it."""
    import fnmatch
    res = [l.split() for l in open(f"{OUT}/results.txt")]
    applied = set(l.split()[0] for l in open(f"{OUT}/applied.txt")) if os.path.exists(f"{OUT}/applied.txt") else set()
    ok = 0
    for fn, tu, st, *_ in res:
        if st != "MATCH" or not fnmatch.fnmatch(tu, a.tu) or fn in applied:
            continue
        path = f"src/{tu}.c"
        orig = open(path).read()
        new = _apply_one(orig, tu, fn)
        if not new:
            continue
        open(path, "w").write(new)
        r = sh("ninja")
        good = "OK: byte-identical" in r.stdout
        if not good:
            open(path, "w").write(orig)
        with open(f"{OUT}/applied.txt", "a") as f:
            f.write(f"{fn} {tu} {'ok' if good else 'fail'}\n")
        ok += good
        print(f"{fn:40s} {tu:16s} {'ok' if good else 'FAIL (reverted)'}", flush=True)
    sh("ninja")
    print(f"applied {ok}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["try", "apply"])
    ap.add_argument("--max", type=int, default=20)
    ap.add_argument("--tu", default="*")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--learn", action="store_true")
    a = ap.parse_args()
    {"try": cmd_try, "apply": cmd_apply}[a.cmd](a)


if __name__ == "__main__":
    main()
