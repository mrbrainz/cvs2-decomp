#!/usr/bin/env python3
"""R186: deterministic quality gate for a matching draft before it is staged or integrated.

A byte match can be reached with code we should not accept. Rules only, no model review:
  asm         inline asm (asm(), __asm__, __asm)
  pragma      #pragma lines other than ALLOWED_PRAGMAS
  extern      extern names unknown to config/symbol_addrs.txt, include/ headers, the TU, or local asm labels
  other-fn    a function definition other than the target (the draft may only replace one function)
  no-fn       the target function is not defined
  data        a top-level object definition (would add data the ELF does not have)
  reloc       a %hi/%lo/%gp_rel/jal symbol of asm/nonmatchings/TU/FN.s the draft never names (R229: tk_eff_mv5
              read ffcursor_pos where the target reads ffcursor_pos__173; tucmp normalizes relocations, so it
              scored MATCH). Jump tables/literals (anon_*), local labels and libgcc soft-float helpers are exempt.
  duplicate   a typedef/struct/union/enum the TU or headers already define (redeclaration; the 2026-11-20 V3f case);
              a typedef/extern/prototype/struct the TU has with identical text is stripped instead (R230 sort E32)

Usage: draft_gate.py TU/FN DRAFT.c [--json]     exit 0 = pass, 1 = rejected (reasons printed)
"""
import argparse
import functools
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parent.parent
ALLOWED_PRAGMAS = {'divbyzerocheck on', 'divbyzerocheck off'}
KEYWORDS = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'do', 'else'}


def strip_comments(text):
    """Blank comments and string/char literals (keeping newlines) so braces and keywords inside them vanish."""
    def blank(m):
        return re.sub(r'[^\n]', ' ', m.group(0))
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', blank, text, flags=re.S)


def top_level_spans(text):
    """Depth-0 items as (kind, head_or_text, start, end); text[start:end] is the whole item incl. its ';' or '}'."""
    items, depth, start, head = [], 0, 0, ''
    i = 0
    while i < len(text):
        ch = text[i]
        if ch == '{':
            if depth == 0:
                head = text[start:i]
            depth += 1
        elif ch == '}':
            depth -= 1
            if depth == 0:
                # a struct/union/enum body continues to its ';' (typedef struct {..} NAME;)
                j = i + 1
                rest = text[j:]
                m = re.match(r'\s*([^;{}]*);', rest)
                if re.search(r'\b(struct|union|enum)\b', head) and m:
                    items.append(('block', head + '{}' + m.group(1), start, j + m.end()))
                    i = j + m.end()
                    start = i
                    continue
                items.append(('block', head, start, i + 1))
                start = i + 1
        elif ch == ';' and depth == 0:
            items.append(('stmt', text[start:i], start, i + 1))
            start = i + 1
        i += 1
    return items


def top_level(text):
    """Split code into depth-0 items: ('block', head) for `head { ... }` and ('stmt', text) for `...;`."""
    return [(kind, item) for kind, item, _, _ in top_level_spans(text)]


def _norm(text):
    return re.sub(r'\s*([*(),;{}\[\]=])\s*', r'\1', ' '.join(text.split()))


def _decl_code(text):
    """Comments, strings and preprocessor lines blanked; offsets unchanged."""
    return re.sub(r'^[ \t]*#.*$', lambda m: ' ' * len(m.group(0)), strip_comments(text), flags=re.M)


def _is_decl(kind, item):
    """typedef, extern, prototype or struct/union/enum definition: items a sibling may already have landed."""
    flat = ' '.join(item.split())
    if kind == 'block':
        return bool(re.match(r'(?:typedef\s+)?(?:struct|union|enum)\b', flat))
    return (flat.startswith(('typedef', 'extern'))
            or ('(' in flat and '=' not in flat and not re.search(r'\(\s*\*', flat)))


def strip_tu_duplicates(draft, tu_source):
    """R230 (sort E32): drop draft typedefs/externs/prototypes/struct definitions the TU has with identical text
    (a staged sibling landed them first). Returns (draft, stripped); different text stays for the duplicate rule."""
    tu_code = _decl_code(tu_source)
    have = {_norm(tu_code[a:b]) for kind, item, a, b in top_level_spans(tu_code) if _is_decl(kind, item)}
    code = _decl_code(draft)
    out, stripped, last = [], [], 0
    for kind, item, a, b in top_level_spans(code):
        if _is_decl(kind, item) and _norm(code[a:b]) in have:
            out.append(draft[last:a])
            stripped.append(' '.join(code[a:b].split()))
            last = b
            if draft[last:last + 1] == '\n':
                last += 1
    out.append(draft[last:])
    return ''.join(out), stripped


def directives(text):
    return re.findall(r'^\s*#\s*(\w+)\s*(.*)$', text, re.M)


def defined_types(code):
    """Names a source defines at top level: typedef names and struct/union/enum tags with a body."""
    names = set()
    for kind, item in top_level(code):
        item = ' '.join(item.split())
        if item.startswith('typedef'):
            m = re.search(r'(\w+)\s*(\[[^\]]*\])*\s*$', item) or re.search(r'\(\s*\*\s*(\w+)\s*\)', item)
            if m:
                names.add(m.group(1))
        if kind == 'block':
            m = re.match(r'(?:typedef\s+)?(struct|union|enum)\s+(\w+)\s*\{', item)
            if m:
                names.add(m.group(1) + ' ' + m.group(2))
    return names


@functools.lru_cache(maxsize=None)
def known_symbols(root):
    root = Path(root)
    names = set()
    sym = root / 'config/symbol_addrs.txt'
    if sym.is_file():
        names |= set(re.findall(r'^(\w+)\s*=', sym.read_text(errors='replace'), re.M))
    for p in [*root.glob('include/**/*.h'), *root.glob('src/*.c')]:
        names |= set(re.findall(r'\b[A-Za-z_]\w*\b', strip_comments(p.read_text(errors='replace'))))
    for p in root.glob('asm/data/*.s'):  # local only (gitignored); address-named data symbols
        names |= set(re.findall(r'^\s*(?:dlabel|glabel|jlabel)\s+(\w+)', p.read_text(errors='replace'), re.M))
    return frozenset(names)


@functools.lru_cache(maxsize=None)
def header_types(root):
    code = ' '.join(strip_comments(p.read_text(errors='replace')) for p in Path(root).glob('include/**/*.h'))
    code = re.sub(r'^\s*#.*$', '', code, flags=re.M)
    return frozenset(defined_types(code))


def extern_name(stmt):
    m = (re.search(r'\(\s*\*\s*(\w+)\s*\)', stmt) or re.search(r'(\w+)\s*\(', stmt)
         or re.search(r'(\w+)\s*(\[[^\]]*\]\s*)*$', stmt))
    return m.group(1) if m else None


RELOC = re.compile(r'%(?:hi|lo|gp_rel)\(\s*([A-Za-z_.$][\w.$]*)|\b(?:jal|j)\s+([A-Za-z_][\w.$]*)')
# libgcc soft-float calls MWCC emits for double arithmetic/conversions; the C never names them
SOFT_FLOAT = re.compile(r'(?:fpto(?:dp|si|ui)|dpto(?:fp|si|ui|li|ul)|dp(?:add|sub|mul|div|cmp|neg)|'
                        r'(?:li|ul|si|ui)todp|_dp\w+|_d_\w+)$')


def asm_reloc_symbols(asm_text):
    """Symbols the target's relocations name (anon_* tables/literals, local labels, helpers excluded)."""
    names = set()
    for line in asm_text.splitlines():
        code = re.sub(r'/\*.*?\*/', '', line)
        for hi, jump in RELOC.findall(code):
            name = hi or jump
            if name.startswith(('anon_', '.', 'jtbl_', '__')) or re.match(r'L[0-9A-F_]+$', name) \
                    or SOFT_FLOAT.match(name):
                continue
            names.add(name)
    return names


def reloc_reasons(target, code, root=ROOT):
    """R229: a draft that never names a relocation symbol of the target reads or calls something else."""
    path = Path(root) / 'asm/nonmatchings' / (target + '.s')
    if not path.is_file():
        return []  # no local asm (tests, fresh checkout): nothing to compare
    ids = set(re.findall(r'\b[A-Za-z_]\w*\b', code))
    missing = sorted(asm_reloc_symbols(path.read_text(errors='replace')) - ids)
    return [f'reloc: target relocates {name}, the draft never names it' for name in missing]


def check(target, draft, tu_source=None, root=ROOT):
    """Reasons the draft is rejected (empty list = pass). tu_source enables the duplicate rule."""
    tu, fn = target.split('/')
    reasons = []
    if tu_source is not None:
        draft, _ = strip_tu_duplicates(draft, tu_source)  # identical copies are dropped, not rejected
    code = strip_comments(draft)
    if re.search(r'\b(?:__asm__|__asm|asm)\b\s*(?:volatile\s*)?\(|\b__asm\b', code):
        reasons.append('asm: inline assembly')
    for name, rest in directives(code):
        if name == 'pragma' and ' '.join(rest.split()) not in ALLOWED_PRAGMAS:
            reasons.append(f'pragma: #pragma {rest.strip()} is not allowlisted')
    body = re.sub(r'^\s*#.*$', '', code, flags=re.M)
    defined_fns = []
    for kind, item in top_level(body):
        flat = ' '.join(item.split())
        if not flat:
            continue
        if kind == 'block':
            if re.match(r'(?:typedef\s+)?(?:struct|union|enum)\b', flat):
                continue
            m = re.search(r'(\w+)\s*\([^()]*(?:\([^()]*\)[^()]*)*\)\s*$', flat)
            if m and m.group(1) not in KEYWORDS:
                defined_fns.append(m.group(1))
            continue
        if flat.startswith('extern'):
            name = extern_name(flat)
            if name and name not in known_symbols(str(root)):
                reasons.append(f'extern: {name} is not in symbol_addrs, headers, sources or asm labels')
            continue
        if flat.startswith('typedef') or re.match(r'(?:struct|union|enum)\s+\w+$', flat):
            continue
        if '(' in flat and '=' not in flat and not re.search(r'\(\s*\*', flat):
            continue  # prototype
        if re.match(r'static\s+const\b|const\b', flat) and '=' in flat:
            reasons.append('data: top-level constant definition ' + flat[:60])
            continue
        reasons.append('data: top-level object definition ' + flat[:60])
    others = [f for f in defined_fns if f != fn]
    if others:
        reasons.append('other-fn: defines ' + ', '.join(sorted(set(others))))
    if fn not in defined_fns:
        reasons.append(f'no-fn: {fn} is not defined')
    reasons += reloc_reasons(target, code, root)
    if tu_source is not None:
        context = strip_comments(tu_source)
        context = re.sub(r'^\s*#.*$', '', context, flags=re.M)
        clash = defined_types(re.sub(r'^\s*#.*$', '', code, flags=re.M)) & (
            defined_types(context) | header_types(str(root)))
        for name in sorted(clash):
            reasons.append(f'duplicate: {name} is already defined in the TU or headers')
    return reasons


def check_target(target, draft_path, root=ROOT):
    tu = target.split('/')[0]
    src = Path(root) / 'src' / (tu + '.c')
    return check(target, Path(draft_path).read_text(errors='replace'),
                 src.read_text(errors='replace') if src.is_file() else None, root)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('target'); ap.add_argument('draft'); ap.add_argument('--json', action='store_true')
    a = ap.parse_args(argv)
    reasons = check_target(a.target, a.draft, ROOT)
    print(json.dumps({'target': a.target, 'pass': not reasons, 'reasons': reasons}) if a.json
          else ('PASS' if not reasons else '\n'.join(reasons)))
    return 0 if not reasons else 1


if __name__ == '__main__':
    sys.exit(main())
