#!/usr/bin/env python3
"""Pass the live $a0 explicitly for 0-arg calls to functions that take arguments (native build only).

m2c/automatch trimmed some calls to `f()` when the matched asm just leaves the caller's $a0 (= its
first parameter, usually `wk`) in place: MWCC emits the same code, so the PS2 build matches. On the
host the callee then reads a garbage register (pl_sleep_set -> sleep_param_set()), or the TU fails
to compile when a 1-arg prototype is in scope (pl27/pl2d pl_to_sit()).

Callees are found over all of SRC: every function *defined* with >= 1 parameter. Inside each
function body a call `callee()` becomes `callee(<first parameter of the enclosing function>)`.
A call that follows another call in the same body is flagged (`clobbered`): $a0 is caller-saved, so
there the PS2 value is whatever the previous callee left; we still pass the first parameter.

Usage:
  live_args.py SRC_DIR TU.c OUT.c     rewrite one TU (with #line so diagnostics/debug point at src/)
  live_args.py SRC_DIR --scan         list every rewritten call site over all TUs
  live_args.py SRC_DIR --all OUT_DIR  snapshot and rewrite all tracked TUs once"""
import os, re, sys, subprocess

DEF = re.compile(r'^(?!static\b|extern\b|typedef\b)[A-Za-z_][\w \t\*]*?\b(\w+)\(([^()]*)\)\s*\{', re.M)


def first_param(params):
    p = params.strip()
    if not p or p == "void":
        return None
    m = re.search(r'(\w+)\s*(\[[^\]]*\])?$', p.split(",")[0].strip())
    return m.group(1) if m else None


def source_files(src_dir):
    """Use tracked TUs in this repo; matching jobs create transient src/tmp*.c drafts."""
    try:
        files = subprocess.check_output(
            ["git", "ls-files", "--", "*.c"], cwd=src_dir, stderr=subprocess.DEVNULL,
            text=True).splitlines()
        if files:
            return sorted(files)
    except (OSError, subprocess.CalledProcessError):
        pass
    return sorted(fn for fn in os.listdir(src_dir) if fn.endswith(".c"))


def callees(src_dir):
    out = set()
    for fn in source_files(src_dir):
        if fn.endswith(".c"):
            for m in DEF.finditer(open(os.path.join(src_dir, fn)).read()):
                if first_param(m.group(2)):
                    out.add(m.group(1))
    return out


def bodies(text):
    """Yield (body_start, body_end, first_param) for each top-level function definition."""
    for m in DEF.finditer(text):
        p0 = first_param(m.group(2))
        i, depth = m.end(), 1
        while depth and i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        yield m.end(), i, p0, m.group(1)


def rewrite(text, names):
    sites, out, last = [], [], 0
    call0 = re.compile(r'\b(%s)\(\s*\)' % "|".join(sorted(names, key=len, reverse=True)))
    anycall = re.compile(r'\b(?!if\b|while\b|for\b|switch\b|return\b|sizeof\b)\w+\s*\(')
    for start, end, p0, fname in bodies(text):
        if not p0:
            continue
        body = text[start:end]
        for m in call0.finditer(body):
            clobbered = bool(anycall.search(body, 0, m.start()))
            line = text.count("\n", 0, start + m.start()) + 1
            sites.append((line, fname, m.group(1), p0, clobbered))
            out.append(text[last:start + m.start()])
            out.append("%s(%s)" % (m.group(1), p0))
            last = start + m.end()
    out.append(text[last:])
    return "".join(out), sites


# Calls with more arguments than a definition in the same TU (K&R `s32 f(a) PLW *a; {` or prototyped, e.g.
# pl_dm01's dm_kuzure(wk, 1) / dm_down0(wk, 1)): MWCC passes the extra ones in registers the callee ignores,
# clang rejects them once the definition is in scope. Trim such calls to the defined count.
KR_DEF = re.compile(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\(([\w\s,]+)\)\s*(?:[^;{}()]+;\s*)+\{', re.M)


def trim_kr(text):
    defs = {m.group(1): len(m.group(2).split(",")) for m in KR_DEF.finditer(text)}
    for m in DEF.finditer(text):
        if first_param(m.group(2)) and "..." not in m.group(2):
            defs.setdefault(m.group(1), len(m.group(2).split(",")))
    if not defs:
        return text
    out, last = [], 0
    for m in re.finditer(r'\b(%s)\(' % "|".join(defs), text):
        if text.rfind("\n", 0, m.start()) + 1 == m.start():
            continue  # the definition / declaration itself
        i, depth, commas = m.end(), 1, []
        while depth and i < len(text):
            c = text[i]
            depth += {"(": 1, ")": -1}.get(c, 0)
            if c == "," and depth == 1:
                commas.append(i)
            i += 1
        n = defs[m.group(1)]
        if len(commas) >= n:
            out.append(text[last:commas[n - 1]])
            last = i - 1
    out.append(text[last:])
    return "".join(out)


def main():
    src = sys.argv[1]
    if sys.argv[2] == "--all":
        # One snapshot also prevents a matching job's temporary drafts from changing
        # the callee set halfway through a nativeall build.
        sources = {fn: open(os.path.join(src, fn)).read() for fn in source_files(src)}
        names = {m.group(1) for body in sources.values() for m in DEF.finditer(body)
                 if first_param(m.group(2))}
        dst = sys.argv[3]
        os.makedirs(dst, exist_ok=True)
        for fn, body in sources.items():
            text, _ = rewrite(trim_kr(body), names)
            path = os.path.abspath(os.path.join(src, fn))
            open(os.path.join(dst, fn), "w").write('#line 1 "%s"\n' % path + text)
        return
    names = callees(src)
    if sys.argv[2] == "--scan":
        total = clob = 0
        for fn in source_files(src):
            if fn.endswith(".c"):
                _, sites = rewrite(open(os.path.join(src, fn)).read(), names)
                for line, f, c, p0, cl in sites:
                    print("%s:%d %s -> %s(%s)%s" % (fn, line, f, c, p0, "  clobbered" if cl else ""))
                total += len(sites)
                clob += sum(s[4] for s in sites)
        print("%d sites, %d after another call" % (total, clob))
        return
    tu, dst = sys.argv[2], sys.argv[3]
    text, _ = rewrite(trim_kr(open(tu).read()), names)
    os.makedirs(os.path.dirname(dst) or ".", exist_ok=True)
    open(dst, "w").write('#line 1 "%s"\n' % os.path.abspath(tu) + text)


if __name__ == "__main__":
    main()
