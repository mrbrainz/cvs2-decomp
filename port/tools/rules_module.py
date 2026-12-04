#!/usr/bin/env python3
"""P188: build a gameplay rule module (docs/plugins.md "Rule modules") from C, and help write its sources.

A rule module is a wasm side module the native port interprets (shims/host_wasm.c, shims/host_rules.c). Each
function it exports under the name of a rule hook (tools/rule_hooks.txt) replaces that game function while the
plugin is active. Everything else it uses comes from the port by name: game functions and data (env.<name>,
GOT.mem.<name>, GOT.func.<name>), including <hook>_vanilla, the unchanged body of a hooked function.

  build -o OUT.wasm [--plain] [--export NAME]... [--symbols BUILD/guest_symbols.txt] SRC.c... [-- CFLAGS]
        Compiles each source like matched guest C (wasm_boot.sh GF flags, EE float behaviour by ee_float_ir.py;
        --plain: plain emcc, no EE floats, for tests), position independent, symbols hidden, and links a side
        module that exports every hook the sources define plus each --export. --symbols checks every import
        against a port build's symbol list and the hooks' signatures against its rule_hooks.c.
  extract BUILD/src/TU.c NAME [NAME...]
        Prints a stand-alone source holding the declarations of the build copy of a TU (function bodies become
        prototypes) and the definitions of NAME...: the start of an override. Use the build copy
        (<WASM_BOOT>/src), which live_args.py and wasm_fix.py have already rewritten.
  imports MODULE.wasm   lists a module's imports and exports."""
import argparse
import os
import pathlib
import re
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
PORT = HERE.parent
sys.path.insert(0, str(HERE))


def guest_cflags():
    """The GF compile flags of tools/wasm_boot.sh (one source of truth), with paths made absolute."""
    text = (HERE / 'wasm_boot.sh').read_text()
    m = re.search(r'^GF=\((.*?)\)', text, re.M | re.S)
    out = []
    for tok in m.group(1).split():
        if tok.startswith('${'):
            continue
        if tok.startswith('-I'):
            tok = '-I' + str((PORT / tok[2:]).resolve())
        elif tok.endswith('.h'):
            tok = str((PORT / tok).resolve())
        out.append(tok)
    return out


def llvm():
    return subprocess.run(['em-config', 'LLVM_ROOT'], capture_output=True, text=True, check=True).stdout.strip()


# ---------------------------------------------------------------- wasm reading
def leb(data, at, signed=False):
    value = shift = 0
    while True:
        b = data[at]
        at += 1
        value |= (b & 127) << shift
        shift += 7
        if not b & 128:
            if signed and b & 64:
                value -= 1 << shift
            return value, at


TYPES = {0x7F: 'i', 0x7E: 'I', 0x7D: 'f', 0x7C: 'F'}


def module_info(data):
    """(imports [(module, name, kind, sig or None)], exports {name: sig or None}) of a wasm module."""
    assert data[:8] == b'\0asm\1\0\0\0', 'not a wasm module'
    at, types, funcs, imports, exports, nimp = 8, [], [], [], {}, 0
    raw_exports = []
    while at < len(data):
        sid = data[at]
        size, at = leb(data, at + 1)
        end = at + size
        p = at
        if sid == 1:
            n, p = leb(data, p)
            for _ in range(n):
                p += 1
                np, p = leb(data, p)
                params = ''.join(TYPES[data[p + i]] for i in range(np))
                p += np
                nr, p = leb(data, p)
                res = ''.join(TYPES[data[p + i]] for i in range(nr)) or 'v'
                p += nr
                types.append(params + ':' + res)
        elif sid == 2:
            n, p = leb(data, p)
            for _ in range(n):
                ml, p = leb(data, p); mod = data[p:p + ml].decode(); p += ml
                nl, p = leb(data, p); name = data[p:p + nl].decode(); p += nl
                kind = data[p]; p += 1
                sig = None
                if kind == 0:
                    t, p = leb(data, p); sig = types[t]; funcs.append(sig); nimp += 1
                elif kind == 1:
                    p += 1; fl = data[p]; p += 1; _, p = leb(data, p)
                    if fl & 1: _, p = leb(data, p)
                elif kind == 2:
                    fl = data[p]; p += 1; _, p = leb(data, p)
                    if fl & 1: _, p = leb(data, p)
                else:
                    p += 2
                imports.append((mod, name, kind, sig))
        elif sid == 3:
            n, p = leb(data, p)
            for _ in range(n):
                t, p = leb(data, p)
                funcs.append(types[t])
        elif sid == 7:
            n, p = leb(data, p)
            for _ in range(n):
                nl, p = leb(data, p); name = data[p:p + nl].decode(); p += nl
                kind = data[p]; p += 1
                idx, p = leb(data, p)
                raw_exports.append((name, kind, idx))
        at = end
    for name, kind, idx in raw_exports:
        exports[name] = funcs[idx] if kind == 0 else None
    return imports, exports


# ---------------------------------------------------------------- port build files
def read_symbols(path):
    """{name: 'f' or 'd'} from a port build's guest_symbols.txt."""
    out = {}
    for line in open(path):
        kind, name = line.split()
        out[name] = kind
    return out


def read_hook_sigs(path):
    """{hook: wasm signature} from a port build's rule_hooks.c."""
    return dict(re.findall(r'\{"(\w+)", "([iIfFv]*:[iIfFv])"\}', pathlib.Path(path).read_text()))


def hook_names():
    import rule_hooks
    return [name for _, name in rule_hooks.read_list()]


RUNTIME_IMPORTS = {('env', 'memory'), ('env', '__indirect_function_table'), ('env', '__memory_base'),
                   ('env', '__table_base'), ('env', '__stack_pointer')}


def check_module(data, symbols, sigs):
    """Problems with a module against a port build: unknown imports, mistyped hooks."""
    imports, exports = module_info(data)
    bad = []
    for mod, name, kind, sig in imports:
        if (mod, name) in RUNTIME_IMPORTS or (mod == 'env' and name in BUILTINS):
            continue
        want = {'env': 'f', 'GOT.func': 'f', 'GOT.mem': 'd'}.get(mod)
        if want is None or symbols.get(name) != want:
            bad.append('import %s.%s: not in the port build' % (mod, name))
    for name, sig in exports.items():
        if sig is None or name.startswith('__'):
            continue
        if name in sigs and sigs[name] != sig:
            bad.append('export %s: signature %s, hook wants %s' % (name, sig, sigs[name]))
    return bad


BUILTINS = ('memcpy', 'memmove', 'memset', 'abort')   # supplied by host_rules.c whatever the build defines


# ---------------------------------------------------------------- build
def build(args):
    out = pathlib.Path(args.output).resolve()
    flags = list(args.cflags)
    with tempfile.TemporaryDirectory() as tmp:
        objs = []
        for i, src in enumerate(args.sources):
            obj = pathlib.Path(tmp) / ('%d_%s.o' % (i, pathlib.Path(src).stem))
            common = ['-fPIC', '-fvisibility=hidden']
            if args.plain:
                subprocess.run(['emcc', '-O1', '-fno-builtin', *common, *flags, '-c', src, '-o', str(obj)],
                               check=True, stdin=subprocess.DEVNULL)
            else:
                import ee_float_ir
                ee_float_ir.compile_ee([*guest_cflags(), *common, *flags], src, obj)
            objs.append(str(obj))
        root = llvm()
        nm = subprocess.run([root + '/llvm-nm', *objs], capture_output=True, text=True, check=True).stdout
        defined = {l.split()[-1] for l in nm.splitlines() if len(l.split()) == 3 and l.split()[1] in 'Tt'}
        exports = sorted((set(hook_names()) & defined) | set(args.export))
        missing = sorted(set(args.export) - defined)
        if missing:
            sys.exit('rules_module: --export of functions the sources do not define: ' + ' '.join(missing))
        if not exports:
            sys.exit('rules_module: the sources define no rule hook (tools/rule_hooks.txt) and nothing is exported')
        subprocess.run([root + '/wasm-ld', '--experimental-pic', '-shared', '--no-entry', '--strip-debug',
                        '--unresolved-symbols=import-dynamic', *('--export=' + e for e in exports),
                        *objs, '-o', str(out)], check=True)
    data = out.read_bytes()
    if args.symbols:
        sym = pathlib.Path(args.symbols)
        bad = check_module(data, read_symbols(sym), read_hook_sigs(sym.parent / 'rule_hooks.c'))
        if bad:
            out.unlink()
            sys.exit('rules_module: %s does not fit the port build:\n  ' % out.name + '\n  '.join(bad))
    imports, _ = module_info(data)
    print('rules_module: %s: %d bytes, exports %s, %d imports' % (out.name, len(data), ' '.join(exports), len(imports)))
    return 0


# ---------------------------------------------------------------- extract
def top_level_functions(text):
    """[(start, brace, end)] of every function definition at file scope (prototyped or K&R)."""
    out, depth, i, n = [], 0, 0, len(text)
    stmt_start, starts = 0, []
    while i < n:
        c = text[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            i = j + 1
            continue
        if text.startswith('/*', i):
            i = text.index('*/', i) + 2
            continue
        if text.startswith('//', i):
            i = text.find('\n', i)
            i = n if i < 0 else i
            continue
        if c == '#' and depth == 0 and (i == 0 or text[i - 1] == '\n'):
            while True:
                j = text.find('\n', i)
                if j < 0:
                    i = n
                    break
                if text[j - 1] != '\\':
                    i = j + 1
                    break
                i = j + 1
            stmt_start = i
            continue
        if c == '{':
            if depth == 0:
                # K&R parameter declarations end in ';': try the last few statement starts too
                for start in [stmt_start, *reversed(starts[-12:])]:
                    head = text[start:i]
                    if is_function_head(head) and (start == stmt_start or not head.strip().endswith(')')):
                        close = matching_brace(text, i)
                        out.append((start, i, close + 1))
                        i = close + 1
                        stmt_start = i
                        starts.clear()
                        break
                else:
                    depth += 1
                    i += 1
                    continue
                continue
            depth += 1
        elif c == '}':
            depth -= 1
        elif c == ';' and depth == 0:
            starts.append(stmt_start)
            stmt_start = i + 1
        i += 1
    return out


def is_function_head(head):
    h = re.sub(r'/\*.*?\*/', ' ', head, flags=re.S).strip()
    if not h or '=' in h.split('(')[0] or re.match(r'(typedef|struct|union|enum)\b', h) and '(' not in h:
        return False
    if re.match(r'(static\s+)?(const\s+)?(struct|union|enum)\s+\w*\s*$', h):
        return False
    if h.endswith(')'):
        return True
    # K&R: name(a, b) followed by parameter declarations ending in ';'
    return bool(re.search(r'\w\s*\([\w\s,]*\)\s*(?:[^;{}()]+;\s*)+$', h))


def matching_brace(text, i):
    depth = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            i = j + 1
            continue
        if text.startswith('/*', i):
            i = text.index('*/', i) + 2
            continue
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return i
        i += 1
    raise ValueError('unbalanced braces')


def prototype(head):
    """The declaration for a definition head (K&R heads become `T f();`)."""
    h = head.strip()
    if h.endswith(')'):
        return h + ';'
    m = re.search(r'^(.*?\b\w+)\s*\([\w\s,]*\)', h, re.S)
    return m.group(1) + '();'


def func_name(head):
    h = re.sub(r'/\*.*?\*/', ' ', head, flags=re.S)
    m = re.search(r'(\w+)\s*\((?:[^()]|\([^()]*\))*\)\s*(?:[^;{}()]+;\s*)*$', h.strip(), re.S)
    return m.group(1) if m else None


def extract(path, names):
    text = pathlib.Path(path).read_text(errors='surrogateescape')
    funcs = top_level_functions(text)
    found = {func_name(text[s:b]): (s, b, e) for s, b, e in funcs}
    missing = [n for n in names if n not in found]
    if missing:
        sys.exit('rules_module: %s defines no %s' % (path, ' '.join(missing)))
    out, pos, bodies = [], 0, []
    for s, b, e in funcs:
        out.append(text[pos:s])
        head = text[s:b]
        out.append(prototype(re.sub(r'^\s*static\b', '', head.lstrip(), count=1)) + '\n')
        pos = e
        if func_name(head) in names:
            bodies.append(text[s:e])
    out.append(text[pos:])
    decl = ''.join(out)
    # static data cannot be shared with the port: refuse rather than copy it
    return ('/* Extracted by port/tools/rules_module.py from %s: declarations, then %s. */\n'
            % (pathlib.Path(path).name, ', '.join(names)) + decl + '\n' + '\n\n'.join(bodies) + '\n')


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if not argv or argv[0] not in ('build', 'extract', 'imports'):
        sys.exit(__doc__)
    if argv[0] == 'extract':
        sys.stdout.write(extract(argv[1], argv[2:]))
        return 0
    if argv[0] == 'imports':
        imports, exports = module_info(pathlib.Path(argv[1]).read_bytes())
        for mod, name, kind, sig in imports:
            print('import %s.%s %s' % (mod, name, sig or ''))
        for name, sig in sorted(exports.items()):
            print('export %s %s' % (name, sig or ''))
        return 0
    rest = argv[1:]
    cflags = []
    if '--' in rest:
        cflags = rest[rest.index('--') + 1:]
        rest = rest[:rest.index('--')]
    ap = argparse.ArgumentParser(prog='rules_module.py build')
    ap.add_argument('-o', dest='output', required=True)
    ap.add_argument('--plain', action='store_true')
    ap.add_argument('--export', action='append', default=[])
    ap.add_argument('--symbols')
    ap.add_argument('sources', nargs='+')
    a = ap.parse_args(rest)
    a.cflags = cflags
    return build(a)


if __name__ == '__main__':
    sys.exit(main())
