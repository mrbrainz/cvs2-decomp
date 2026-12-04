#!/usr/bin/env python3
"""P188: rule hooks of the native source port (docs/plugins.md "Rule modules"). Edits build copies only, never src/.

For each game function in tools/rule_hooks.txt this script takes the matched C in the build copy of its TU (after
live_args.py and wasm_fix.py) and replaces it with:

  <name>_vanilla   the matched function, renamed (unchanged)
  <name>           a dispatcher under the real name: while a rule module overrides hook K it calls
                   port_rules_call(K, args) (shims/host_rules.c), else <name>_vanilla(...)

So every caller, and every guest function pointer the start-up fix-ups (P152) resolve to <name>, goes through the
dispatcher; with no rule module the vanilla body runs. It also writes the hook registry (OUT_C): names, wasm
signatures (i i32, I i64, f f32, F f64, v none: "params:result") and the on/off table host_rules.c fills in.
Arguments travel as raw wasm bits (port_wasm.h PwVal).

Usage: rule_hooks.py SNAPSHOT_DIR OUT_C   rewrite the TUs in place and write the registry
       rule_hooks.py --check SRC_DIR      apply to copies in memory and report (test_rule_hooks.py)"""
import pathlib
import re
import sys

LIST = pathlib.Path(__file__).resolve().parent / 'rule_hooks.txt'


class Stale(Exception):
    pass


def read_list(path=LIST):
    """[(tu, name)] in hook order."""
    out = []
    for line in open(path):
        line = line.split('#')[0].split()
        if line:
            out.append((line[0], line[1]))
    return out


def find_definition(text, name):
    """(start, brace, end) of the one definition of name: header start, its opening `{`, after the closing `}`."""
    hits = []
    for m in re.finditer(r'^[A-Za-z_][\w \t\*]*?\b%s\s*\(' % re.escape(name), text, re.M):
        brace = text.find('{', m.end())
        semi = text.find(';', m.end())
        close = text.find(')', m.end())
        header_end = text.find('\n', close)
        # prototype: `;` right after the parameter list; K&R definitions put their `;` declarations before `{`
        if semi != -1 and semi < brace and text[close + 1:semi].strip() == '':
            continue
        end = text.find('\n}', brace)
        if brace == -1 or end == -1 or header_end == -1:
            continue
        hits.append((m.start(), brace, end + 2))
    if len(hits) != 1:
        raise Stale('%s: %d definitions' % (name, len(hits)))
    return hits[0]


def split_params(plist):
    """Parameter texts split at top-level commas."""
    out, depth, cur = [], 0, ''
    for c in plist:
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
        if c == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    if cur.strip():
        out.append(cur)
    return [p.strip() for p in out]


def wasm_type(ctype, knr=False):
    """The wasm value type of a C parameter or return type text (without the name)."""
    t = ' '.join(ctype.split())
    if t in ('void', ''):
        return 'v'
    if '*' in t or '[' in t or '(' in t:
        return 'i'
    if re.search(r'\b(double|f64)\b', t):
        return 'F'
    if re.search(r'\b(float|f32)\b', t):
        return 'F' if knr else 'f'   # K&R: default promotion
    if re.search(r'\b(s64|u64|long\s+long)\b', t):
        return 'I'
    return 'i'


def params_of(header, name):
    """[(param name, C type text)] and whether the definition is K&R."""
    open_ = header.index(name + '(') + len(name) + 1
    depth, i = 1, open_
    while depth:
        depth += {'(': 1, ')': -1}.get(header[i], 0)
        i += 1
    plist, rest = header[open_:i - 1].strip(), header[i:]
    if not plist or plist == 'void':
        return [], False
    parts = split_params(plist)
    if all(re.fullmatch(r'\w+', p) for p in parts) and rest.strip():
        types = {}
        for decl in rest.split(';'):
            decl = decl.strip()
            if not decl:
                continue
            m = re.match(r'([\w\s]*?\w)\s*((?:\**\s*\w+\s*(?:\[[^\]]*\])?\s*,?\s*)+)$', decl)
            base = m.group(1)
            for var in m.group(2).split(','):
                v = var.strip()
                vm = re.search(r'(\w+)', v)
                types[vm.group(1)] = base + ' ' + v.replace(vm.group(1), '').strip()
        return [(p, types.get(p, 'int')) for p in parts], True
    out = []
    for p in parts:
        m = re.search(r'(\w+)\s*(\[[^\]]*\])?\s*$', p)
        if '(' in p:   # function pointer parameter: name inside (*name)
            m2 = re.search(r'\(\s*\*\s*(\w+)\s*\)', p)
            out.append((m2.group(1), p.replace(m2.group(1), '', 1)))
        else:
            out.append((m.group(1), p[:m.start(1)] + (m.group(2) or '')))
    return out, False


def signature(header, name):
    ret = header[:header.index(name + '(')].strip()
    ret = re.sub(r'^(static|extern|inline)\s+', '', ret)
    params, knr = params_of(header, name)
    return ''.join(wasm_type(t, knr) for _, t in params) + ':' + wasm_type(ret), params, ret, knr


HELPERS = '''static unsigned long long port_rule_f2v(float x) { union { float f; unsigned int u; } c; c.f = x; return c.u; }
static unsigned long long port_rule_d2v(double x) { union { double d; unsigned long long u; } c; c.d = x; return c.u; }
static float port_rule_v2f(unsigned long long v) { union { float f; unsigned int u; } c; c.u = (unsigned int)v; return c.f; }
static double port_rule_v2d(unsigned long long v) { union { double d; unsigned long long u; } c; c.u = v; return c.d; }
'''


def pack(arg, wt):
    if wt == 'f':
        return 'port_rule_f2v(%s)' % arg
    if wt == 'F':
        return 'port_rule_d2v(%s)' % arg
    if wt == 'I':
        return '(unsigned long long)(%s)' % arg
    return '(unsigned long long)(unsigned int)(%s)' % arg


def unpack(expr, ret, wt):
    if wt == 'f':
        return 'port_rule_v2f(%s)' % expr
    if wt == 'F':
        return 'port_rule_v2d(%s)' % expr
    if wt == 'I':
        return '(%s)(%s)' % (ret, expr)
    return '(%s)(unsigned int)(%s)' % (ret, expr)


def rewrite_tu(tu, text, hooks):
    """The TU with every hooked function split into vanilla and dispatcher, and {name: signature}.
    hooks = [(index, tu, name)]."""
    tail, sigs = [], {}
    for index, t, name in hooks:
        if t != tu:
            continue
        start, brace, end = find_definition(text, name)
        header, body = text[start:brace], text[brace:end]
        sig, params, ret, knr = signature(header, name)
        sigs[name] = sig
        args = [p for p, _ in params]
        wts = sig.split(':')[0]
        proto = (ret + ' ' + name + '();') if knr else header[:header.rindex(')') + 1].strip() + ';'
        call_vanilla = '%s_vanilla(%s)' % (name, ', '.join(args))
        lines = ['{', '    if (port_rule_hook_on[%d]) {' % index]
        if args:
            lines.append('        unsigned long long a_[%d];' % len(args))
            lines += ['        a_[%d] = %s;' % (i, pack(a, w)) for i, (a, w) in enumerate(zip(args, wts))]
        call = 'port_rules_call(%d, %s)' % (index, 'a_' if args else '0')
        if ret == 'void':
            lines += ['        %s;' % call, '        return;', '    }', '    %s;' % call_vanilla, '}']
        else:
            lines += ['        return %s;' % unpack(call, ret, sig[-1]), '    }', '    return %s;' % call_vanilla, '}']
        rename = header.replace(name + '(', name + '_vanilla(', 1)
        text = text[:start] + proto + '\n' + rename + body + text[end:]
        tail.append('/* rule hook %d */\n%s%s\n' % (index, header.rstrip() + ' ' if not knr else header, '\n'.join(lines)))
    if not tail:
        return text, sigs
    floats = any(c in 'fF' for sig in sigs.values() for c in sig)
    return (text + '\n/* P188: rule hooks (port/tools/rule_hooks.py, docs/plugins.md) */\nextern int port_rule_hook_on[];\n'
            'unsigned long long port_rules_call(int hook, const unsigned long long *args);\n'
            + (HELPERS if floats else '') + '\n'.join(tail)), sigs


def registry(hooks, sigs):
    """C source of the hook registry host_rules.c reads."""
    out = ['/* GENERATED by port/tools/rule_hooks.py from tools/rule_hooks.txt. */',
           'int port_rule_hook_on[%d];' % max(len(hooks), 1),
           'const int port_rule_hook_count = %d;' % len(hooks),
           'const struct port_rule_hook_info { const char *name, *sig; } port_rule_hook_info[] = {']
    out += ['    {"%s", "%s"},' % (name, sigs[name]) for _, _, name in hooks]
    out.append('    {0, 0}};')
    return '\n'.join(out) + '\n'


def main(argv):
    check = argv and argv[0] == '--check'
    if check:
        directory, out_c = pathlib.Path(argv[1]), None
    elif len(argv) == 2:
        directory, out_c = pathlib.Path(argv[0]), pathlib.Path(argv[1])
    else:
        sys.exit(__doc__)
    hooks = [(i, tu, name) for i, (tu, name) in enumerate(read_list())]
    sigs = {}
    for tu in sorted({tu for _, tu, _ in hooks}):
        path = directory / (tu + '.c')
        old = path.read_text(errors='surrogateescape')
        try:
            new, s = rewrite_tu(tu, old, hooks)
        except Stale as e:
            raise SystemExit('rule_hooks: %s' % e)
        sigs.update(s)
        if not check:
            path.write_text(new, errors='surrogateescape')
    if out_c:
        out_c.write_text(registry(hooks, sigs))
    print('rule_hooks: %d hooks in %d TUs' % (len(hooks), len({tu for _, tu, _ in hooks})))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
