#!/usr/bin/env python3
"""P211/P212: calls whose arguments an adapter drops (wasm build).

wasm_link.py routes a caller whose signature differs from the definition through `<name>__as_<sig>`
(adapters.txt), which passes the definition's parameters only. This reads every `call ... @X__as_SIG(args)` in
the guest IR (game/*.ee.ll) and reports each call passing more arguments than the adapter forwards to X.
A drop is harmless when the callee really takes fewer; it is a bug when the callee is variadic (it reads the
rest). Variadic callees: names declared with `...` in the scanned sources plus live_args.HOST_VARIADIC.

Usage: adapter_scan.py WASM_OUT [SRC_DIR]   (exit 1 if a variadic callee loses an argument)"""
import pathlib, re, sys

import live_args

ADAPTER = re.compile(r'^\w[\w ]*? (\w+)__as_(\w+)\(([^)]*)\) \{.*?\b\1\(([^)]*)\)', re.M)
CALL = re.compile(r'call ([^@]*)@(\w+)__as_(\w+)\(')
VARARG_TYPE = re.compile(r'\(([^()]*)\.\.\.\)\s*$')
VARIADIC_DECL = re.compile(r'\b(\w+)\s*\([^()]*\.\.\.\s*\)')


def forwarded(adapters_txt):
    """{adapter name: (callee, number of arguments the adapter passes on)}."""
    out = {}
    for m in ADAPTER.finditer(adapters_txt):
        args = [a for a in m.group(4).split(',') if a.strip()]
        out['%s__as_%s' % (m.group(1), m.group(2))] = (m.group(1), len(args))
    return out


def call_args(line, start):
    """Top-level arguments of the call whose '(' is at line[start - 1]."""
    depth, n, i, any_ = 1, 0, start, False
    while i < len(line) and depth:
        c = line[i]
        if c in '([{<':
            depth += 1
        elif c in ')]}>':
            depth -= 1
        elif c == ',' and depth == 1:
            n += 1
        if depth and not c.isspace():
            any_ = True
        i += 1
    return n + 1 if any_ else 0


def scan(ll_texts, fwd):
    """[(file, line, adapter, passed, forwarded)] for calls passing more than the adapter forwards."""
    out = []
    for fn, text in ll_texts:
        for no, line in enumerate(text.splitlines(), 1):
            for m in CALL.finditer(line):
                name = '%s__as_%s' % (m.group(2), m.group(3))
                if name not in fwd:
                    continue
                va = VARARG_TYPE.search(m.group(1))
                # a variadic call passes its fixed arguments and one pointer to the rest
                n = len([t for t in va.group(1).split(',') if t.strip()]) + 1 if va else call_args(line, m.end())
                if n > fwd[name][1]:
                    out.append((fn, no, name, n, fwd[name][1]))
    return out


def variadic_names(src_dir):
    names = set(live_args.HOST_VARIADIC)
    for p in sorted(pathlib.Path(src_dir).glob('*.c')):
        names |= set(VARIADIC_DECL.findall(p.read_text(errors='replace')))
    return names


def main():
    out = pathlib.Path(sys.argv[1])
    src = sys.argv[2] if len(sys.argv) > 2 else pathlib.Path(__file__).resolve().parents[2] / 'src'
    fwd = forwarded((out / 'adapters.c').read_text())
    hits = scan([(p.name, p.read_text()) for p in sorted((out / 'game').glob('*.ee.ll'))], fwd)
    variadic = variadic_names(src)
    bad = 0
    for fn, no, name, n, f in hits:
        var = fwd[name][0] in variadic
        bad += var
        print('%s:%d %s passes %d, forwards %d%s' % (fn, no, name, n, f, '  VARIADIC: arguments lost' if var else ''))
    print('adapter_scan: %d calls drop arguments, %d to a variadic callee' % (len(hits), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
