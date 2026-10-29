#!/usr/bin/env python3
"""Retype untyped m2c vars/params (void *X / s32 X) to PLW *X when there is call evidence:
  (a) X is passed at position i to a function whose definition takes PLW * at i,
  (b) X = Pull_work(...) / Pull_hitck(...) (game-object allocators; shells are PLW),
  (c) param X at position i of f, and somewhere f(..) is called with a PLW * var at i.
s32 vars only when every use is M2C_FIELD(X, ...), a bare call arg, `X = ...` or `X != 0`/`X == 0`.
A callee name resolves to the caller's own file when defined there (statics), else to its one
definition elsewhere; names defined in several other files give no evidence (TD-063).
Usage: plw_type.py [--dry] src/*.c   (prints file: n). Verify with ninja."""
import re, sys, glob
from atomic_write import write_atomic

FUNC = re.compile(r"^[A-Za-z_][\w \*]*?\b(\w+)\(([^;]*)\)\s*\{\s*$")
ALLOC = ("Pull_work", "Pull_hitck")


def params(s):
    s = s.strip()
    if not s or s == "void":
        return []
    return [p.strip() for p in s.split(",")]


def funcs(text):
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        m = FUNC.match(lines[i])
        if m:
            j = next((k for k in range(i, len(lines)) if lines[k].startswith("}")), len(lines))
            yield i, j, m.group(1), params(m.group(2))
            i = j
        i += 1


def calls(body):
    """yield (callee, [arg strings]) for simple calls"""
    for m in re.finditer(r"\b(\w+)\(", body):
        start = m.end()
        depth, k, args, cur = 1, start, [], ""
        while k < len(body) and depth:
            c = body[k]
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if not depth:
                    break
            if c == "," and depth == 1:
                args.append(cur.strip()); cur = ""
            else:
                cur += c
            k += 1
        args.append(cur.strip())
        yield m.group(1), args


def resolver(texts):
    """resolve(path, name) -> (path, name) of the definition a call in `path` reaches, or None."""
    where = {}
    for p, t in texts.items():
        for _, _, name, _ in funcs(t):
            where.setdefault(name, set()).add(p)

    def resolve(path, name):
        files = where.get(name, ())
        if path in files:
            return path, name
        return (next(iter(files)), name) if len(files) == 1 else None
    return resolve


def main():
    a = sys.argv[1:]
    dry = "--dry" in a
    files = [f for f in a if f != "--dry"]
    texts = {p: open(p).read() for p in glob.glob("src/**/*.c", recursive=True)}
    resolve = resolver(texts)
    plwpos = {}  # (file, func) -> set(pos) taking PLW *
    for path, t in texts.items():
        for i, j, name, ps in funcs(t):
            for k, p in enumerate(ps):
                if re.match(r"(struct )?PLW \*\w+$", p):
                    plwpos.setdefault((path, name), set()).add(k)
    # (c) callers passing PLW* vars
    called = {}
    for path, t in texts.items():
        lines = t.split("\n")
        for i, j, name, ps in funcs(t):
            body = "\n".join(lines[i:j])
            pv = set(re.findall(r"\bPLW \*(\w+)", body))
            for f, args in calls(body):
                key = resolve(path, f)
                for k, x in enumerate(args):
                    if x in pv and key:
                        called.setdefault(key, set()).add(k)
    total = 0
    for p in files:
        t = texts[p]
        lines = t.split("\n")
        n = 0
        for i, j, name, ps in funcs(t):
            body = "\n".join(lines[i + 1:j])
            if "fa_" in body:
                continue
            cands = {}
            for k, q in enumerate(ps):
                m = re.match(r"(void \*|s32 )(\w+)$", q)
                if m:
                    cands[m.group(2)] = ("param", k, m.group(1))
            for m in re.finditer(r"^    (void \*|s32 )(\w+);$", body, re.M):
                cands[m.group(2)] = ("local", None, m.group(1))
            good = set()
            for x, (kind, k, ty) in cands.items():
                if f"M2C_FIELD({x}," not in body:
                    continue
                ev = kind == "param" and k in called.get((p, name), ())
                for f, args in calls(body):
                    if any(arg == x and pos in plwpos.get(resolve(p, f), ()) for pos, arg in enumerate(args)):
                        ev = True
                if re.search(rf"\b{x} = (\(void \*\) )?\(?({'|'.join(ALLOC)})\(", body):
                    ev = True
                if not ev:
                    continue
                if ty == "s32 ":
                    rest = re.sub(rf"M2C_FIELD\({x},", "", body)
                    rest = re.sub(rf"\b{x} = ", "", rest)
                    rest = re.sub(rf"\b{x} [!=]= 0\b", "", rest)
                    rest = re.sub(rf"[(,] ?{x}(?=[,)])", "", rest)
                    if re.search(rf"\b{x}\b", rest.replace(f"    s32 {x};", "")):
                        continue
                good.add(x)
            if not good:
                continue
            for x in good:
                kind, k, ty = cands[x]
                if kind == "param":
                    lines[i] = re.sub(rf"\b{re.escape(ty)}{x}\b", f"PLW *{x}", lines[i])
                else:
                    for L in range(i + 1, j):
                        if lines[L] == f"    {ty}{x};":
                            lines[L] = f"    PLW *{x};"
                n += 1
        if n:
            total += n
            print(f"{p}: {n}")
            if not dry:
                write_atomic(p, "\n".join(lines))
    print("total", total)


if __name__ == "__main__":
    main()
