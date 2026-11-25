#!/usr/bin/env python3
"""R197: repair stored best drafts that do not compile in TU context (CPU only, no model calls).

tools/diff_causes.py re-scores every remaining game draft with tools/tucmp.py (the integration splice). Drafts whose
best_diff came from isolated scoring can fail there: the TU already declares a symbol with another type, a callee's
TU prototype takes a different argument count, or a pointer/int conversion the TU prototype does not allow.

For every target diff_causes classed `compile`, this tool compiles the draft in TU context, reads MWCC's errors and
applies the first rules that change the draft (never src/), then recompiles, up to --max-rounds:

  retype       the draft declares a variable the TU declares with another type (`identifier redeclared`, `illegal type`,
               `pointer/array required`, conversions naming it): drop the draft declaration and access the TU symbol
               through a cast to the draft's type (array `((T *)&X)`, pointer `(*(T **)&X)`, scalar `(*(T *)&X)`); the
               TU declaration is copied above the draft when the TU declares it only after the slot, or (type defined
               there too) the draft is marked `/* splice: hoist X */` so the splice moves the TU typedef + decl up
  drop-proto   the draft prototypes a TU function with another signature: drop the draft prototype
  arity        `function call 'f(..)' does not match 'f(..)'` for a callee: pad with 0 or drop trailing arguments
               (match_gate_fix.rewrite_calls); for the draft's own function (TU callers disagree with the draft
               signature) the needed src fix is recorded, not applied
  convert      `illegal implicit conversion from 'A' to 'B'` on a draft line: cast the assigned/returned value to B, or
               cast call arguments to the callee's TU pointer parameter types
  unproto      TU callers disagree with the draft signature (count or word/pointer types): mark the draft with
               automatch.SPLICE_UNPROTO so the integration splice declares `ret fn();` and callers compile as before
               (R201; not for narrow/float parameters)
  tu-signature TU callers still disagree and the TU has a full prototype: the draft takes its parameter types and
               count (return type too when the draft says void), R202
  scalar-index, empty-default   the existing match_gate_fix rules

A repaired draft is stored only when it compiles in TU context: match_db.offer_draft (lowest diff wins); when the
stored draft is the one verified here not to compile, match_db.replace_failing_draft swaps it for the repaired one
(the old text is kept under try/reports/tu_repair/replaced/). TU-context MATCHes are listed for
match_queue_integrate.py stage (full-ELF gate).

  redraft      (R203) for targets `run` leaves manual: fresh m2c drafts whose context starts with the TU's own
               declarations and type definitions (automatch.prototypes(tu) + tu_types), every candidate variant
               through the repair loop above; the lowest TU-context diff is stored the same way (status redrafted)

  match_tu_repair.py run [--jobs N] [--limit N] [--max-rounds N] [--target T ...] [--dry-run]
  match_tu_repair.py redraft [--jobs N] [--limit N] [--max-drafts N] [--target T ... | --no-draft] [--dry-run]
  match_tu_repair.py report
Output: try/reports/tu_repair/{results.json,report.md}
"""
import argparse
import collections
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import threading

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
OUT = ROOT / 'try/reports/tu_repair'
CAUSES = ROOT / 'try/reports/diff_causes/cache.json'

import match_gate_fix as gate  # noqa: E402
from automatch import SPLICE_UNPROTO, unproto_signature  # noqa: E402

# MWCC type spellings -> C spellings the drafts use (common.h typedefs).
MW_TYPES = {'unsigned char': 'u8', 'signed char': 's8', 'char': 's8', 'unsigned short': 'u16', 'short': 's16',
            'unsigned int': 'u32', 'int': 's32', 'unsigned long': 'u32', 'long': 's32', 'float': 'f32',
            'double': 'f64', 'void': 'void', 'unsigned long long': 'u64', 'long long': 's64'}
CTRL = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'else', 'do', 'case', 'goto'}


# ---------------------------------------------------------------- MWCC output

def parse_errors(output):
    """[{'line': N or None, 'code': source line, 'msg': message text}] from tucmp's MWCC tail."""
    out = []
    for blk in re.split(r'### mwccps2\.exe Compiler:', output)[1:]:
        lines = [l[1:] if l.startswith('#') else l for l in blk.splitlines()]
        code, num, msg, seen = '', None, [], False
        for l in lines:
            m = re.match(r'\s*(\d+):\s?(.*)$', l)
            if m and not seen:
                num, code = int(m.group(1)), m.group(2)
                continue
            if re.match(r'\s*Error:', l):
                seen = True
                continue
            if seen:
                if not l.strip() or l.startswith('##') or 'Errors caused' in l:
                    break
                msg.append(l.strip())
        if seen:
            out.append(dict(line=num, code=code, msg=' '.join(msg)))
    return out


def c_type(mw):
    """MWCC type spelling -> C cast spelling, or None (anonymous struct, function or array type)."""
    t = ' '.join(mw.split())
    if '(' in t or '[' in t or re.search(r'\bstruct\s*\*|\bstruct\s*$|\bunion\s*\*', t):
        return None
    stars = t.count('*')
    base = t.replace('*', '').replace('const ', '').replace('volatile ', '').strip()
    if base in MW_TYPES:
        base = MW_TYPES[base]
    elif re.fullmatch(r'struct PLW', base):
        base = 'PLW'
    elif not re.fullmatch(r'(struct|union|enum) \w+', base):
        return None
    return base + (' ' + '*' * stars if stars else '')


# ---------------------------------------------------------------- draft structure

def definition_start(text, fn):
    """Index of fn's definition line in a draft (as automatch._apply_one finds it), or None."""
    m = re.search(rf'^[^\n;]*\b{re.escape(fn)}\([^;]*?\)\s*\{{', text, re.M)
    return m.start() if m else None


def draft_decls(text, fn):
    """File-scope variable declarations in the draft head: {name: (type, form, line)}; form array/pointer/scalar."""
    at = definition_start(text, fn)
    head = text[:at] if at is not None else ''
    out = {}
    for line in head.splitlines():
        s = line.strip()
        if '(' in s or not s.endswith(';') or s.startswith(('#', '//', '/*', 'typedef', '}')) or '{' in s:
            continue
        m = re.fullmatch(r'(?:extern\s+|static\s+)?((?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*\w+)'
                         r'\s*(\*+)?\s*(\w+)\s*(\[[^\]]*\])?((?:\s*\[[^\]]*\])*)\s*(?:=[^;]*)?;', s)
        if not m or m.group(3) in ('void',):
            continue
        base, stars, name, arr = m.group(1), m.group(2) or '', m.group(3), m.group(4)
        typ = base + (' ' + stars if stars else '')
        if m.group(5):  # `f32 X[17][4]`: the array decays to a row pointer `f32 (*)[4]`
            typ = typ + ' (*)' + ''.join(m.group(5).split())
        form = 'array' if arr else 'pointer' if stars else 'scalar'
        out[name] = (typ, form, line)
    return out


def tu_decl(src, name, slot):
    """(position, forward declaration text) of the TU's file-scope declaration of `name`, or None."""
    clean = re.sub(r'/\*[\s\S]*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group()), src)
    u = re.search(rf'^(?:extern\s+)?(union|struct)\s*\{{(?:[^{{}}]|\{{[^{{}}]*\}})*\}}\s*{re.escape(name)}\s*(\[[^\]\n]*\])?\s*;', clean, re.M)
    if u:  # anonymous union/struct (automatch's typed-union splice): the line itself is the declaration
        line = src[u.start():u.end()]
        return u.start(), (line if line.startswith('extern') else 'extern ' + line), 'anon ' + u.group(1), \
            'array' if u.group(2) else 'scalar'
    for m in re.finditer(rf'^(?!\s*(?:return|if|while|for)\b)([A-Za-z_][\w \t*]*?[\s*]){re.escape(name)}\s*(\[[^\]\n]*\])?'
                         r'\s*(=|;)', clean, re.M):
        before = clean[:m.start()]
        if before.count('{') != before.count('}'):
            continue  # inside a function or an initializer
        typ = m.group(1).strip()
        if typ.startswith('static') or 'typedef' in typ:
            return m.start(), None
        decl = ('' if typ.startswith('extern') else 'extern ') + typ + ('' if typ.endswith('*') else ' ') + name + \
            ('[]' if m.group(2) else '') + ';'
        base = ' '.join(re.sub(r'\b(extern|static|volatile|const)\b', '', typ).replace('*', ' * ').split())
        kind = 'array' if m.group(2) else 'pointer' if '*' in base else 'scalar'
        if not type_visible(src, base.replace('*', '').strip(), m.start() if m.start() < slot else slot):
            decl = None  # its type is only defined after the slot: a copy above the draft would not compile
        return m.start(), decl, base, kind
    return None


BUILTIN = set(MW_TYPES.values()) | {'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'f32', 'f64', 'PLW',
                                    'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed'}


def type_visible(src, base, at):
    """True when every type word of `base` is builtin, a common.h/plw.h name, or defined in src before `at`."""
    words = [w for w in base.split() if w not in ('struct', 'union', 'enum')]
    pre = src[:at]
    for w in words:
        if w in BUILTIN or re.match(r'(struct|union|enum) ', base):
            continue
        if not re.search(rf'\b{re.escape(w)}\s*;|}}\s*{re.escape(w)}\s*;|typedef[^;]*\b{re.escape(w)}\s*;', pre):
            return False
    return True


def same_type(draft_typ, draft_form, tu):
    """Draft and TU agree on a symbol's type (spacing and extern ignored)."""
    if tu is None:
        return True
    norm = lambda t: ' '.join(t.replace('*', ' * ').split())  # noqa: E731
    return norm(draft_typ) == tu[2] and draft_form == tu[3]


# ---------------------------------------------------------------- R240: typed views of struct globals
#
# A draft that declares `extern u8 X[]` while the TU types X as a struct (CS_PAUSE_WORK) or an array of structs or
# pointers (EselFad[], Cam *[]) reads X through byte offsets. A cast view `((u8 *)&X)[N]` is the same object but
# MWCC loads it through a base register (lui/addiu, then N(reg)) where the game uses %lo(X+N); a field access
# keeps the folded form. And when the splice drops the draft declaration because the TU declares X first, the
# draft's byte arithmetic (`X + i * 0xC`) silently scales by the element size. view_rewrite maps constant offsets
# to the field covering them (from the struct definition in the TU or include/), element indexing where a
# variable stride divides the element size, and a cast to the draft type everywhere else.

CANON = {'char': 's8', 'signed char': 's8', 'unsigned char': 'u8', 'short': 's16', 'signed short': 's16',
         'unsigned short': 'u16', 'int': 's32', 'signed int': 's32', 'signed': 's32', 'unsigned int': 'u32',
         'unsigned': 'u32', 'long': 's32', 'unsigned long': 'u32', 'float': 'f32', 'double': 'f64',
         'long long': 's64', 'unsigned long long': 'u64'}
SCALAR_SIZE = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'f32': 4, 'u64': 8, 's64': 8, 'f64': 8}
_HEADERS = None


def canon_type(t):
    """'unsigned char' -> 'u8', 'struct  Foo *' -> 'struct Foo *'; qualifiers dropped."""
    t = ' '.join(re.sub(r'\b(const|volatile|extern|static)\b', '', t).replace('*', ' * ').split())
    stars = t.count('*')
    base = t.replace('*', '').strip()
    base = CANON.get(base, base)
    return base + (' ' + '*' * stars if stars else '')


def _headers():
    global _HEADERS
    if _HEADERS is None:
        _HEADERS = '\n'.join(p.read_text(errors='replace') for p in sorted((ROOT / 'include').rglob('*.h')))
    return _HEADERS


def _strip_comments(s):
    return re.sub(r'/\*[\s\S]*?\*/|//[^\n]*', ' ', s)


BRACED = r'\{((?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*)\}'


def struct_body(src, name):
    """('struct'|'union', member text) of a named struct/union/typedef, from the TU first then include/; or None."""
    tag = name.split()[-1]
    for text in (src, _headers()):
        text = _strip_comments(text)
        m = re.search(r'\btypedef\s+(struct|union)\s*(?:\w+\s*)?' + BRACED + rf'\s*{re.escape(tag)}\s*;', text) or \
            re.search(rf'\b(struct|union)\s+{re.escape(tag)}\s*' + BRACED, text)
        if m:
            return m.group(1), m.group(2)
        a = re.search(rf'\btypedef\s+(struct|union)\s+(\w+)\s+{re.escape(tag)}\s*;', text)  # typedef struct T T;
        if a and a.group(2) != tag:
            return struct_body(src, a.group(2))
    return None


def _dim(expr):
    if not re.fullmatch(r'[\s0-9a-fA-FxX+*/()-]+', expr):
        return None
    try:
        return int(eval(expr, {'__builtins__': {}}))  # noqa: S307 (digits and operators only)
    except Exception:  # noqa: BLE001
        return None


def type_layout(src, typ, depth=0):
    """(size, align, layout or None) of a C type: builtin, pointer, or a struct/union with a known definition."""
    t = canon_type(typ)
    if t.endswith('*'):
        return 4, 4, None
    if t in SCALAR_SIZE:
        return SCALAR_SIZE[t], SCALAR_SIZE[t], None
    if depth > 6:
        return None
    b = struct_body(src, t)
    if b is None:
        td = re.search(rf'\btypedef\s+([\w ]+?)\s*(\*?)\s*{re.escape(t.split()[-1])}\s*;', _strip_comments(src + _headers()))
        if td and '{' not in td.group(0) and not td.group(1).startswith(('struct', 'union')):
            return type_layout(src, td.group(1) + td.group(2), depth + 1)
        return None
    lay = parse_members(src, b[0], b[1], depth + 1)
    return (lay['size'], lay['align'], lay) if lay else None


def parse_members(src, kind, body, depth=0):
    """{'kind', 'size', 'align', 'members': [(offset, name, type, elem size, count or None, sub layout)]} or None
    when a member is not understood (bitfield, nested anonymous block, unknown type)."""
    if '{' in body:
        return None
    members, off, align = [], 0, 1
    for decl in body.split(';'):
        decl = decl.strip()
        if not decl:
            continue
        if ':' in decl:
            return None
        fp = re.fullmatch(r'([\w ]+?)\s*\(\s*\*\s*(\w+)\s*\)\s*\(.*\)', decl, re.S)
        if fp:
            parts = [('void *', fp.group(2), None)]
        else:
            m = re.fullmatch(r'((?:(?:unsigned|signed|struct|union|enum|const|volatile)\s+)*\w+)\s*(.+)', decl, re.S)
            if not m:
                return None
            parts = []
            for d in m.group(2).split(','):
                dm = re.fullmatch(r'\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\])*)\s*', d)
                if not dm:
                    return None
                dims = re.findall(r'\[([^\]]*)\]', dm.group(3))
                if len(dims) > 1:
                    return None  # multi-dimensional: no flat element path
                cnt = _dim(dims[0]) if dims else None
                if dims and not cnt:
                    return None
                parts.append((m.group(1) + (' ' + dm.group(1) if dm.group(1) else ''), dm.group(2), cnt))
        for typ, name, cnt in parts:
            lt = type_layout(src, typ, depth)
            if lt is None:
                return None
            size, al, sub = lt
            if kind == 'struct':
                off = (off + al - 1) // al * al
            members.append((off if kind == 'struct' else 0, name, canon_type(typ), size, cnt, sub))
            if kind == 'struct':
                off += size * (cnt or 1)
            else:
                off = max(off, size * (cnt or 1))
            align = max(align, al)
    if not members:
        return None
    return dict(kind=kind, size=(off + align - 1) // align * align, align=align, members=members)


def field_at(lay, off, utype, usize):
    """Path ('.unk_08', '.unk_20[3]', '.pos.x') of the scalar member of width usize at byte offset `off`, and
    whether its type is utype: (path, exact) or None. An exactly typed member wins over a same-width one."""
    best = None
    for mo, name, et, es, cnt, sub in lay['members']:
        if not (mo <= off < mo + es * (cnt or 1)):
            continue
        k, r = divmod(off - mo, es)
        p = (f'.{name}' if name else '') + (f'[{k}]' if cnt is not None else '')
        cand = None
        if sub:
            got = field_at(sub, r, utype, usize)
            if got:
                cand = (p + got[0], got[1])
            elif r == 0 and es == usize:
                cand = (p, canon_type(utype) == et)  # a whole-struct copy
        elif r == 0 and es == usize:
            cand = (p, canon_type(utype) == et)
        if cand and cand[1]:
            return cand
        best = best or cand
    return best


def tu_view(src, name, base, kind, decl_line=None):
    """Layout of the TU's view of `name`: a struct/union scalar, or an array whose element is a pseudo member
    (count None marks the unbounded index). None for builtin scalars/arrays (the splice's union handles those)."""
    base = canon_type(base)
    if base.startswith('anon '):
        if not decl_line:
            return None
        b = re.search(BRACED, _strip_comments(decl_line))
        lay = parse_members(src, base.split()[1], b.group(1)) if b else None
        if lay is None:
            return None
        if kind == 'array':
            return dict(kind='array', size=lay['size'], members=[(0, '', 'anon', lay['size'], 0, lay)])
        return lay
    if kind == 'array':
        lt = type_layout(src, base)
        if lt is None or (lt[2] is None and not base.endswith('*')):
            return None  # builtin element: the splice's typed-union view handles it
        return dict(kind='array', size=lt[0], members=[(0, '', base, lt[0], 0, lt[2])])
    if kind == 'scalar' and not base.endswith('*'):
        lt = type_layout(src, base)
        return lt[2] if lt and lt[2] else None
    return None


def _balanced(s, i):
    """Index just past the parenthesis group opening at s[i] == '(' (or -1)."""
    d = 0
    for j in range(i, len(s)):
        d += {'(': 1, ')': -1}.get(s[j], 0)
        if d == 0:
            return j + 1
    return -1


NUM = r'(?:0[xX][0-9a-fA-F]+|\d+)'


def _affine(terms):
    """[(const offset in draft units, (var expr, scale) or None)] from `A + B + ...`; None if not affine."""
    parts, d, cur = [], 0, ''
    for ch in terms:
        d += {'(': 1, ')': -1, '[': 1, ']': -1}.get(ch, 0)
        if ch == '+' and d == 0:
            parts.append(cur)
            cur = ''
        else:
            cur += ch
    parts.append(cur)
    const, var = 0, None
    for p in parts:
        p = p.strip()
        while p.startswith('(') and _balanced(p, 0) == len(p):
            p = p[1:-1].strip()
        if re.fullmatch(NUM, p):
            const += int(p, 0)
            continue
        if not p or re.search(r'(?<![-=!<>])-(?!>)', p) or var is not None:
            return None
        m = re.fullmatch(r'(.+?)\s*\*\s*(' + NUM + r')', p, re.S) or re.fullmatch(r'(' + NUM + r')\s*\*\s*(.+)', p, re.S)
        if m:
            e, s = (m.group(1), m.group(2)) if re.fullmatch(NUM, m.group(2)) else (m.group(2), m.group(1))
            var = (e.strip(), int(s, 0))
        else:
            var = (p, 1)
    return const, var


def _access(name, view, off, var, utype, usize, lvalue_ok=True):
    """Typed access expression for byte offset `off` (+ var = (expr, byte stride)) into the TU view, or None."""
    if view['kind'] == 'array':
        es = view['members'][0][3]
        sub = view['members'][0][5]
        k, r = divmod(off, es)
        if var:
            e, stride = var
            if stride % es:
                return None
            m = stride // es
            idx = e if m == 1 else f'{e} * {m}'
            idx = idx if not k else f'{idx} + {k}'
        else:
            idx = str(k)
        elem = f'{name}[{idx}]'
        et = view['members'][0][2]
        if sub:
            got = field_at(sub, r, utype, usize)
            if not got:
                return None
            path, exact = got
        elif r == 0 and es == usize:
            path, exact = '', canon_type(utype) == et
        else:
            return None
        e = elem + path
    else:
        if var:
            return None
        got = field_at(view, off, utype, usize)
        if not got:
            return None
        e = name + got[0]
        exact = got[1]
    return e if exact else f'(*({utype} *)&{e})'


def _element_ptr(name, view, off, var, dtyp):
    """Draft-typed pointer to byte offset off (+ var) where it starts an element: `((u8 *)&X[i])`, or None."""
    if view['kind'] != 'array':
        return None
    es = view['members'][0][3]
    if off % es or (var and var[1] % es):
        return None
    k = off // es
    if var:
        m = var[1] // es
        idx = var[0] if m == 1 else f'{var[0]} * {m}'
        idx = idx if not k else f'{idx} + {k}'
    else:
        idx = str(k)
    return f'(({dtyp} *)&{name}[{idx}])'


def view_rewrite(body, name, dtyp, dform, view, minimal=False):
    """Rewrite a draft body's uses of `name` (declared by the draft as `dtyp name[]` or `dtyp name`) for the TU's
    typed view: constant offsets -> fields/elements, divisible strides -> element indexing, the rest a cast.
    minimal (the splice): leave uses that already address bytes whatever X's type is (`(T *)X`, `M2C_FIELD(X, ..)`):
    only uncasted arithmetic and indexing change meaning when the draft declaration is dropped."""
    if minimal:
        keep = []

        def hold(m):
            keep.append(m.group(0))
            return f'__R240_KEEP_{len(keep) - 1}__'
        nm = re.escape(name)
        body = re.sub(rf'\(\s*[\w ]+?\s*\*+\s*\)\s*(?<![\w.>]){nm}\b|(?<=M2C_FIELD\()\s*{nm}\s*(?=,)', hold, body)
        out = view_rewrite(body, name, dtyp, dform, view)
        return re.sub(r'__R240_KEEP_(\d+)__', lambda m: keep[int(m.group(1))], out)
    dtyp = dtyp.rstrip()
    dw = SCALAR_SIZE.get(canon_type(dtyp), 1 if dform == 'array' else 4)
    nm = re.escape(name)
    ref = rf'(?:\(\s*(?:void|u8|s8|char|unsigned char|signed char)\s*\*\s*\)\s*)?(?<![\w.>]){nm}\b(?!\s*\()'
    unit = dw if dform == 'array' else 1  # `X + N` steps in draft elements (arrays); M2C_FIELD offsets in bytes

    def ptr_offset(inner, scale_units):
        """(byte offset, var) for `X`, `X + ...`, `(T *)X + ...` text; None when it is not that shape."""
        m = re.fullmatch(rf'\s*\(?\s*{ref}\s*\)?\s*(?:\+(.*))?', inner, re.S)
        if not m:
            return None
        cast = re.match(r'\s*\(?\s*\(\s*(void|u8|s8|char|unsigned char|signed char)\s*\*\s*\)', inner)
        step = 1 if cast else scale_units
        if m.group(1) is None:
            return 0, None
        a = _affine(m.group(1))
        if a is None:
            return None
        c, v = a
        return c * step, (v[0], v[1] * step) if v else None

    out, i = [], 0
    pat = re.compile(r'M2C_FIELD\s*\(|\*\s*\(\s*([\w ]+?)\s*\*\s*\)\s*\(|\(\s*\(\s*([\w ]+?)\s*\*\s*\)\s*\(' +
                     rf'|\(\s*\(\s*([\w ]+?)\s*\*\s*\)\s*(?<![\w.>]){nm}\s*\)\s*\[|' + ref)
    while True:
        m = pat.search(body, i)
        if not m:
            out.append(body[i:])
            break
        out.append(body[i:m.start()])
        s = m.group(0)
        done = None
        if s.startswith('M2C_FIELD'):
            end = _balanced(body, m.end() - 1)
            args = body[m.end():end - 1]
            fm = re.fullmatch(r'(.*),\s*([\w ]+?)\s*\*\s*,\s*(.+)', args, re.S)
            if fm and re.search(rf'(?<![\w.>]){nm}\b', fm.group(1)):
                po = ptr_offset(fm.group(1), unit)
                a = _affine(fm.group(3))
                ut = canon_type(fm.group(2))
                if po and a and ut in SCALAR_SIZE and not (po[1] and a[1]):
                    var = po[1] or a[1]
                    done = _access(name, view, po[0] + a[0], var, ut, SCALAR_SIZE[ut]), end
        elif m.group(3):  # ((U *)X)[idx]
            ut = canon_type(m.group(3))
            jend = body.find(']', m.end())
            idx = _affine(body[m.end():jend]) if jend > 0 else None
            if idx and ut in SCALAR_SIZE:
                us = SCALAR_SIZE[ut]
                done = _access(name, view, idx[0] * us, (idx[1][0], idx[1][1] * us) if idx[1] else None, ut, us), \
                    jend + 1
            if not (done and done[0]):  # keep the cast, view the symbol through the draft type inside it
                c = m.group(0)
                k = c.index(name)
                done = c[:k] + f'(({dtyp} *)&{name})' + c[k + len(name):], m.end()
        elif m.group(1) or m.group(2):  # *(U *)(X + ...)  or  ((U *)(X + ...))[idx]
            open_at = m.end() - 1
            end = _balanced(body, open_at)
            ut = canon_type(m.group(1) or m.group(2))
            po = ptr_offset(body[open_at + 1:end - 1], unit) if end > 0 else None
            if po and ut in SCALAR_SIZE:
                if m.group(1):
                    done = _access(name, view, po[0], po[1], ut, SCALAR_SIZE[ut]), end
                else:
                    close = re.match(r'\s*\)\s*\[', body[end:])
                    if close:
                        j = end + close.end() - 1
                        jend = body.index(']', j) if ']' in body[j:] else -1
                        idx = _affine(body[j + 1:jend]) if jend > 0 else None
                        if idx and not (po[1] and idx[1]):
                            us = SCALAR_SIZE[ut]
                            var = po[1] or ((idx[1][0], idx[1][1] * us) if idx[1] else None)
                            done = _access(name, view, po[0] + idx[0] * us, var, ut, us), jend + 1
        else:  # a bare reference: X[N], X + N, X
            after = body[m.end():]
            casted = s.startswith('(')
            ix = re.match(r'\s*\[', after) if not casted and dform == 'array' else None
            if ix:
                j = m.end() + ix.end() - 1
                jend = body.index(']', j)
                a = _affine(body[j + 1:jend])
                if a and canon_type(dtyp) in SCALAR_SIZE:
                    var = (a[1][0], a[1][1] * dw) if a[1] else None
                    acc = _access(name, view, a[0] * dw, var, canon_type(dtyp), dw)
                    if acc:
                        done = acc, jend + 1
            if done is None:
                pl = re.match(r'\s*\+\s*(' + NUM + r')\b(?!\s*[*\[(])', after)
                if pl:
                    step = 1 if casted else unit
                    p = _element_ptr(name, view, int(pl.group(1), 0) * step, None, 'u8' if casted else dtyp)
                    if p:
                        done = p, m.end() + pl.end()
        if done and done[0]:
            out.append(done[0])
            i = done[1]
            continue
        if s.startswith(('M2C_FIELD', '*', '((')):  # not a view of X: keep the opener, rescan its inside
            out.append(s)
            i = m.end()
            continue
        # fallback: the draft's own typed view of the symbol (array decays to it, scalar/pointer is an lvalue)
        base = f'(({dtyp} *)&{name})'
        prev = ''.join(out)
        unary = re.search(r'(^|[(,=!?:;{}~|^+\-*/%<>]|\breturn)\s*&\s*$', prev)
        if s.startswith('('):
            out.append(s[:s.rindex(')') + 1] + base)
        elif dform == 'array':
            if unary and not re.match(r'\s*\[', body[m.end():]):
                out[-1] = out[-1][:out[-1].rindex('&')]  # `&X` is the array's address: the cast view itself
            out.append(base)
        elif unary:
            out[-1] = out[-1][:out[-1].rindex('&')]
            out.append(base)
        else:
            out.append(f'(*{base})')
        i = m.end()
    return ''.join(out)


def view_of(src, name, d):
    """tu_view for a tu_decl result (None when the TU declaration is missing, static or builtin-typed)."""
    if not d or len(d) < 4:
        return None
    return tu_view(src, name, d[2], d[3], d[1])


def retype(text, fn, name, typ, form, view=None):
    """Rewrite uses of `name` in fn's body through a cast to the draft's own type; drop the draft declaration.
    With a TU view (tu_view: struct global, struct/pointer array) constant offsets become field accesses (R240)."""
    at = definition_start(text, fn)
    if at is None or re.search(rf'\*\)&{re.escape(name)}\)', text[at:]):
        return None  # missing definition, or already retyped
    head, body = text[:at], text[at:]
    head = re.sub(rf'^[^\n(]*?[\s*]{re.escape(name)}\s*(\[[^\]\n]*\])?\s*(=[^;\n]*)?;[ \t]*\n', '', head, flags=re.M)
    brace = body.index('{')
    sig, inner = body[:brace], body[brace:]
    if view is not None:
        out = head + sig + view_rewrite(inner, name, typ, form, view)
        return out if out != text else None
    t = typ.rstrip()
    base = f'(({t} *)&{name})'  # address of the symbol, typed as the draft declares it
    if '(*)' in t:  # a multi-dimensional draft array: its row-pointer type already is the decayed form
        base = f'(({t})&{name})'

    def rep(m):
        amp = m.group(1)
        if amp and not re.search(r'(^|[(,=!?:;{}~|^+\-*/%<>]|\breturn)\s*$', inner[:m.start()]):
            return amp + rep_bare(m)  # binary `a & X`, not address-of
        if form == 'array':  # the array decays to base; `&X[i]` keeps its &
            return (amp or '') + base if amp and re.match(r'\s*\[', inner[m.end():]) else base
        return base if amp else f'(*{base})'  # pointer/scalar: an lvalue of the draft's type
    def rep_bare(m):
        return base if form == 'array' else f'(*{base})'
    inner2 = re.sub(rf'(&\s*)?(?<![\w.>]){re.escape(name)}\b(?!\s*\()', rep, inner)
    out = head + sig + inner2
    return out if out != text else None


def add_before_definition(text, fn, line):
    at = definition_start(text, fn)
    if at is None or line in text:
        return text
    return text[:at] + line + '\n' + text[at:]


def hoist_or_copy(text, src, fn, name, d):
    """The TU declares `name` only after fn's slot: copy its declaration above the draft, or when its type is
    defined there too, mark the draft so the integration splice moves the TU typedef + declaration up (R201)."""
    if d[1]:
        return add_before_definition(text, fn, d[1])
    marker = f'/* splice: hoist {name} */'
    return text if marker in text else marker + '\n' + text


def tu_signature(text, fn, src, need_ret=True):
    """R202: give the draft the TU prototype's parameter types and count (and its return type when the draft says
    void): the TU's matched callers were compiled against that prototype, so it is consistent with the binary's
    call sites. Draft parameter names are kept; extra TU positions get unused names; surplus draft parameters
    are dropped only when the body never uses them. None when the TU has no prototype with parameters or
    nothing changes."""
    from automatch import split_args, param_type
    tu = re.search(rf'^(?:extern\s+|static\s+)*([A-Za-z_][\w \t*]*?)\s*\b{re.escape(fn)}\s*\(([^;{{}}()]*)\)\s*;', src, re.M)
    at = definition_start(text, fn)
    if not tu or at is None:
        return None
    tu_params = [param_type(p) for p in split_args(tu.group(2)) if p.strip() not in ('', 'void')]
    m = re.match(rf'([^\n;]*?)\b{re.escape(fn)}\(([^;]*?)\)(\s*\{{)', text[at:])
    if not m:
        return None
    ret, dparams = m.group(1), [p.strip() for p in split_args(m.group(2)) if p.strip() not in ('', 'void')]
    body = text[at + m.end():]
    names = [re.search(r'(\w+)\s*$', p).group(1) if param_type(p) != p else None for p in dparams]
    for n in names[len(tu_params):]:
        if n is None or re.search(rf'(?<![\w.>]){re.escape(n)}\b', body):
            return None  # the draft uses a parameter the TU callers do not pass
    out = []
    for i, t in enumerate(tu_params):
        dt = param_type(dparams[i]) if i < len(dparams) else None
        t = dt if t == 'M2C_UNK' and dt else ('s32' if t == 'M2C_UNK' else t)
        n = names[i] if i < len(names) and names[i] else f'unused_a{i}'
        out.append(t + ('' if t.endswith('*') else ' ') + n)
    tu_ret = ' '.join(re.sub(r'\b(extern|static)\b', '', tu.group(1)).split())
    new_ret = ret
    if need_ret and ret.split()[-1:] == ['void'] and '*' not in ret and tu_ret not in ('void', ''):
        new_ret = ret.replace('void', 's32' if tu_ret == 'M2C_UNK' else tu_ret, 1)
    sig = f'{new_ret}{fn}({", ".join(out) or "void"}){m.group(3)}'
    if sig == m.group(0):
        return None
    head = text[:at].replace(SPLICE_UNPROTO + '\n', '')
    return head + sig + text[at + m.end():]


def drop_draft_proto(text, fn, name):
    """Remove the draft's file-scope prototype of `name` (not fn's definition)."""
    at = definition_start(text, fn)
    if at is None or name == fn:
        return None
    head = re.sub(rf'^[^\n;{{}}=]*\b{re.escape(name)}\s*\([^;{{}}]*\)\s*;[ \t]*\n', '', text[:at], flags=re.M)
    return head + text[at:] if head != text[:at] else None


def _tu_params(src, callee):
    m = re.search(rf'^[^\n;{{}}=]*?\b{re.escape(callee)}\s*\(([^;{{}}()]*)\)\s*[;{{]', src, re.M)
    if not m:
        return None
    from automatch import split_args, param_type
    ps = [param_type(p) for p in split_args(m.group(1))]
    return [] if ps in ([], ['void']) else ps


INT_TYPES = {'s32', 'u32', 'int', 's16', 'u16', 's8', 'u8', 'short', 'char', 'unsigned int', 'unsigned short',
             'unsigned char', 'long', 'unsigned long'}


def _cast(t, a):
    a = a.strip()
    if re.match(r'\(\s*' + re.escape(t) + r'\s*\)', a):
        return None
    return f'({t}) {a}' if re.fullmatch(r'[\w.>\-\[\]&*]+', a) else f'({t})({a})'


def cast_line(text, fn, code, frm, to, src):
    """Cast the value an `illegal implicit conversion` complains about on draft line `code`. None if n/a."""
    at = definition_start(text, fn)
    key = code.strip()
    if at is None or len(key) < 4:
        return None
    pos = text.find(key, at)
    if pos < 0:
        return None
    ls = text.rfind('\n', 0, pos) + 1
    le = text.find('\n', pos)
    le = len(text) if le < 0 else le
    line = text[ls:le]
    new = None
    # Call arguments against the callee's TU prototype (pointer params, or a pointer passed as a word).
    for call in re.finditer(r'(?<![\w.>])(\w+)\s*\(', line):
        callee = call.group(1)
        if callee in CTRL or callee == fn:
            continue
        params = _tu_params(src, callee)
        end = gate._args_end(line, call.end() - 1)
        if not params or end is None:
            continue
        args = gate._split_args(line[call.end():end])
        changed = len(args) != len(params)  # MWCC reports the conversion before the count: fix both
        args = args[:len(params)] + [' 0'] * (len(params) - len(args))
        for i, (a, p) in enumerate(zip(args, params)):
            want = p if '*' in p else (p if '*' in frm and p in INT_TYPES else None)
            c = _cast(want, a) if want else None
            if c and (want == c_type(to) or '*' in want):
                args[i] = (' ' if i else '') + c
                changed = True
        if changed:
            new = line[:call.end()] + ','.join(args) + line[end:]
            break
    target = c_type(to)
    if new is None and target:
        m = re.match(r'^(\s*)return\s+(.+);\s*$', line)
        if m:
            new = f'{m.group(1)}return {_cast(target, m.group(2)) or m.group(2)};'
        else:
            m = re.match(r'^(\s*[^=;!<>]*?[^=!<>+\-*/%&|^])=(?!=)\s*(.+);\s*$', line)
            if m and _cast(target, m.group(2)):
                new = f'{m.group(1)}= {_cast(target, m.group(2))};'
    if not new or new == line:
        return None
    return text[:ls] + new + text[le:]


# ---------------------------------------------------------------- repair rules

# m2c names for values read before any write in the function: stack slots (`sp118`, incoming stack arguments), callee-saved
# registers (`saved_reg_s0`), and temps whose declaration m2c left out
UNDECLARED = re.compile(r'sp[0-9A-F]+|saved_reg_\w+|unaff_\w+|uninit_\w+|temp_\w+|var_\w+|subroutine_arg\d+')


def local_decls(text, fn):
    """Locals declared at the top of fn's body: {name: (type, is_array)}."""
    at = definition_start(text, fn)
    if at is None:
        return {}
    body = text[text.index('{', at) + 1:]
    out = {}
    for m in re.finditer(r'^[ \t]+((?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*\w+)\s*(\*+)?\s*(\w+)'
                         r'\s*(\[[^\]]*\])?\s*;[ \t]*$', body, re.M):
        if m.group(1) in CTRL or m.group(1) in ('break', 'continue'):
            continue
        out[m.group(3)] = (m.group(1) + (' ' + m.group(2) if m.group(2) else ''), bool(m.group(4)))
    return out


def declare_undefined(text, fn, names):
    """R207: m2c references it never declares. `sp` (the stack pointer as an array base, `(i * 4) + sp`) becomes the
    address of the lowest declared stack local minus its offset, so `sp + 0x80` is still that frame slot; the other m2c
    names become uninitialised locals typed like the variable they are assigned to (else s32). None if nothing applies."""
    at = definition_start(text, fn)
    if at is None:
        return None
    brace = text.index('{', at) + 1
    head, body = text[:brace], text[brace:]
    locs = local_decls(text, fn)
    adds = []
    for name in dict.fromkeys(names):
        if name in locs:
            continue
        if name == 'sp':
            slots = sorted((int(n[2:], 16), n) for n in locs if re.fullmatch(r'sp[0-9A-F]+', n))
            if slots:
                off, n = slots[0]
                body = re.sub(r'(?<![\w.>])sp\b(?!\s*[\[(])', f'((u8 *)&{n} - 0x{off:X})', body)
            continue
        if not UNDECLARED.fullmatch(name):
            continue
        lhs = re.search(rf'(\w+)\s*=\s*{re.escape(name)}\s*;', body)
        typ = locs[lhs.group(1)][0] if lhs and lhs.group(1) in locs and not locs[lhs.group(1)][1] else 's32'
        adds.append(f'    {typ} {name};')
    new = head + ('\n' + '\n'.join(adds) if adds else '') + body
    return new if new != text else None


def foreign_cases(text):
    """R207: m2c's irregular switches can put an outer switch's case inside the inner one (`case 0x3: /* switch 1 */`
    within switch 2, adj_model_002), which MWCC reads as an inner case (`case constant defined more than once`). The
    label becomes `swN_case_K:` and switch N gets `case K: goto swN_case_K;` before its first case (no fall-through
    reaches it). None if there is no such label."""
    lines = text.split('\n')
    SW = r'\bswitch\s*\(.*\{.*/\*\s*switch (\d+)'
    opens = {}  # R209: tag -> line of `switch (...) { /* switch N`, also for switches that open later
    for i, l in enumerate(lines):
        sw = re.search(SW, l)
        if sw:
            opens.setdefault(sw.group(1), i)
    stack, depth, moves = [], 0, []  # stack: (tag, depth inside its braces, line index of the switch)
    for i, l in enumerate(lines):
        code = re.sub(r'/\*.*?\*/|//.*$', '', l)
        sw = re.search(SW, l)
        c = re.match(r'(\s*)(case\s+([^:]+)|default)\s*:\s*/\*\s*switch (\d+)\s*\*/', l)
        if c and c.group(4) in opens and (not stack or stack[-1][0] != c.group(4)):
            tag = c.group(4)
            key = re.sub(r'\W', '_', c.group(3).strip()) if c.group(3) else 'default'
            label = f'sw{tag}_case_{key}'
            lines[i] = f'{label}: ;'  # a label may end a block
            at = opens[tag]
            indent = re.match(r'\s*', lines[at]).group(0)
            moves.append((at, f'{indent}{c.group(2)}: goto {label};'))
        depth += code.count('{') - code.count('}')
        if sw:
            stack.append((sw.group(1), depth, i))
        while stack and depth < stack[-1][1]:
            stack.pop()
    if not moves:
        return None
    for at, line in sorted(moves, reverse=True):
        lines.insert(at + 1, line)
    return '\n'.join(lines)


INT_TYPES = {'s8', 'u8', 's16', 'u16', 's32', 'u32', 'M2C_UNK', 'M2C_UNK8', 'M2C_UNK16', 'M2C_UNK32', 'int'}


def unary_derefs(code):
    """Names dereferenced with unary `*` on a source line (`*uninit_t3 = *uninit_t2`), not multiplications."""
    out = []
    for m in re.finditer(r'\*\s*(\w+)\b(?!\s*\()', code):
        before = code[:m.start()].rstrip()
        if not before or before[-1] not in ')]' and not re.search(r'\w$', before):
            out.append(m.group(1))
    return out


def deref_scalar(text, fn, codes, src, slot_at):
    """R209: a local, or a file-scope extern the draft itself declares (the TU has none), with a scalar integer type is
    dereferenced (`pointer/array required`): m2c lost its pointer type, often for registers it never saw written
    (`s32 uninit_t3;`). Redeclare it as a pointer to that type. None if nothing applies."""
    locs, heads = local_decls(text, fn), draft_decls(text, fn)
    new = text
    for name in dict.fromkeys(n for c in codes for n in unary_derefs(c)):
        if name in locs and locs[name][0] in INT_TYPES and not locs[name][1]:
            new = re.sub(rf'^([ \t]+){re.escape(locs[name][0])}\s+{re.escape(name)}\s*;', rf'\g<1>{locs[name][0]} *{name};',
                         new, count=1, flags=re.M)
        elif name in heads and heads[name][1] == 'scalar' and heads[name][0] in INT_TYPES and tu_decl(src, name, slot_at) is None:
            line = heads[name][2]
            new = new.replace(line, re.sub(rf'\b{re.escape(name)}\s*;', f'*{name};', line), 1)
    return new if new != text else None


def repair_round(text, tu, fn, out, src, seen):
    """Apply every rule that changes the draft for this MWCC output. Returns (new text, rules, notes)."""
    errs = parse_errors(out)
    flat = re.sub(r'\n#\s*', ' ', out)
    rules, notes, new = [], [], text
    decls = draft_decls(text, fn)
    slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', src)
    slot_at = slot.start() if slot else len(src)
    # redeclared symbols: variables are retyped, prototypes dropped
    for name in dict.fromkeys(re.findall(r"identifier '(\w+)' redeclared", flat)):
        if name == fn:
            notes.append(f'{fn} declared by the TU with another signature; src prototype/callers need the draft one (src caller)')
            continue
        if name in decls:
            typ, form, _ = decls[name]
            d = tu_decl(src, name, slot_at)
            got = retype(new, fn, name, typ, form, view_of(src, name, d))
            if got:
                if d and d[0] > slot_at:
                    got = hoist_or_copy(got, src, fn, name, d)
                new = got
                rules.append('retype')
        else:
            got = drop_draft_proto(new, fn, name)
            if got:
                new = got
                rules.append('drop-proto')
    # variables named on failing lines (illegal type, pointer/array, conversions) whose TU type differs
    if new == text:
        bad = [e for e in errs if re.search(r'illegal type|pointer/array required|illegal (?:im|ex)plicit conversion|'
                                            r'not a struct|type mismatch|illegal operand', e['msg'])]
        for name, (typ, form, _) in decls.items():
            if not any(re.search(rf'(?<![\w.>]){re.escape(name)}\b', e['code']) for e in bad):
                continue
            d = tu_decl(src, name, slot_at)
            if d is None or same_type(typ, form, d):
                continue
            got = retype(new, fn, name, typ, form, view_of(src, name, d))
            if got:
                if d[0] > slot_at:
                    got = hoist_or_copy(got, src, fn, name, d)
                new = got
                rules.append('retype')
    # m2c references that were never declared (R207)
    undefined = re.findall(r"undefined identifier '(\w+)'", flat)
    if undefined:
        got = declare_undefined(new, fn, undefined)
        if got:
            new = got
            rules.append('declare-local')
        for name in dict.fromkeys(undefined):  # R208: a TU function defined only below the slot
            d = re.search(rf'^((?:static\s+)?[A-Za-z_][\w \t*]*?\b{re.escape(name)}\s*\([^;{{}}]*\))\s*\{{', src, re.M)
            if d and d.start() > slot_at and name != fn:
                got = add_before_definition(new, fn, ' '.join(d.group(1).split()) + ';')
                if got != new:
                    new = got
                    rules.append('forward-decl')
    if re.search(r'(?:case constant|default label) defined more than once|illegal use of keyword', out):
        got = foreign_cases(new)
        if got:
            new = got
            rules.append('foreign-case')
    # callee argument counts
    for callee, supplied, wanted in gate.parse_arity_errors(out):
        if callee == fn:
            notes.append(f'TU callers pass {supplied} argument(s) to {fn}; draft signature takes {wanted}: '
                         f'src callers or the draft signature need changing (src caller arity)')
            continue
        if (callee, supplied, wanted) in seen:
            continue
        seen.add((callee, supplied, wanted))
        got = gate.rewrite_calls(new, callee, supplied, wanted)
        if got:
            new = got
            rules.append('arity')
    # implicit conversions on draft lines
    if new == text:
        for e in errs:
            m = re.search(r"illegal implicit conversion from '([^']+)' to '([^']+)'", e['msg'])
            if not m or not e['code']:
                continue
            got = cast_line(new, fn, e['code'], m.group(1), m.group(2), src)
            if got:
                new = got
                rules.append('convert')
            elif e['code'].strip() and e['code'].strip() not in new:
                notes.append('conversion outside the draft (src caller vs draft signature): ' + e['code'].strip()[:80])
    if new == text:  # any error on a line that is not in the draft comes from TU code calling it
        for e in errs:
            code = e['code'].strip()
            if len(code) > 3 and code not in text and not code.startswith(('INCLUDE_ASM', '}')):
                notes.append('error outside the draft (src caller vs draft signature): ' + code[:80])
                break
    if new == text and SPLICE_UNPROTO not in text and any('src caller' in n for n in notes):
        # R201: TU callers disagree with the draft signature: keep fn's TU declaration unprototyped
        at = definition_start(text, fn)
        sig = re.search(r'^[^\n;]*\)', text[at:], re.M) if at is not None else None
        if sig and unproto_signature(sig.group(0), fn) is not None:
            new = SPLICE_UNPROTO + '\n' + text
            rules.append('unproto')
        elif sig:
            notes.append(f'{fn} has narrow/float parameters: TU callers must change in src (no unprototyped splice)')
    if new == text and any('src caller' in n for n in notes):
        # the return type follows the TU only when callers use a value the draft calls void
        got = tu_signature(text, fn, src, need_ret=bool(re.search(r"from 'void'|'void' !=|pass 'void'", flat)))
        if got:
            new = got
            rules.append('tu-signature')
    for tag in dict.fromkeys(re.findall(r"incomplete struct/union/class '(struct|union) (\w+)'", flat)):
        # R209: the TU defines the type only inside a function (ge.c `struct ge_vec4 { f32 x,y,z,w; };`)
        # (copied under a draft-local tag: MWCC rejects the TU's later block-scope definition as a redefinition)
        d = re.search(rf'\b{tag[0]}\s+{tag[1]}\s*\{{[^{{}}]*\}}\s*;', src)
        if d:
            local = f'{tag[1]}_{fn}'
            got = re.sub(rf'\b{tag[0]}\s+{tag[1]}\b', f'{tag[0]} {local}', new)
            got = add_before_definition(got, fn, ' '.join(d.group(0).split()).replace(tag[1], local, 1))
            if got != new:
                new = got
                rules.append('tu-struct')
    if new == text and 'pointer/array required' in out:
        got = deref_scalar(new, fn, [e['code'] for e in errs if 'pointer/array required' in e['msg']], src, slot_at)
        if got:
            new = got
            rules.append('deref-scalar')
    if new == text and 'pointer/array required' in out:
        got = gate.rewrite_scalar_index(new)
        if got:
            new = got
            rules.append('scalar-index')
    if new == text and 'illegal use of keyword' in out:
        got = gate.drop_empty_else_default(new)
        if got:
            new = got
            rules.append('empty-default')
    return new, list(dict.fromkeys(rules)), list(dict.fromkeys(notes))


def tucmp(tu, fn, text, scratch):
    """(diff or None, output) for a draft text in TU context (tools/tucmp.py, the integration splice)."""
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile('w', suffix='.c', prefix=fn + '-', dir=scratch, delete=False) as f:
        f.write(text)
    env = dict(os.environ, MATCH_SCRATCH=str(scratch))
    try:
        r = subprocess.run([sys.executable, 'tools/tucmp.py', tu, fn, f.name], cwd=ROOT, env=env, capture_output=True,
                           text=True, stdin=subprocess.DEVNULL, timeout=420)
        out = r.stdout + r.stderr
    except subprocess.TimeoutExpired:
        out = 'compile timeout'
    finally:
        os.unlink(f.name)
    m = re.search(re.escape(f'{tu}/{fn}') + r': (MATCH|(\d+) diff lines)', out)
    return (None if not m else 0 if m.group(1) == 'MATCH' else int(m.group(2))), out


def repair(target, text, max_rounds=6, scratch=None, compile_fn=None, src=None):
    """Compile/repair loop for one draft. Returns dict(status, diff, text, rules, notes, error)."""
    tu, fn = target.split('/')
    scratch = scratch or OUT / 'tmp'
    compile_fn = compile_fn or (lambda t: tucmp(tu, fn, t, scratch))
    src = src if src is not None else subprocess.run(['git', 'show', f'HEAD:src/{tu}.c'], cwd=ROOT,
                                                     capture_output=True, text=True, check=True).stdout
    rules, notes, seen, err = [], [], set(), ''
    for rnd in range(max_rounds + 1):
        diff, out = compile_fn(text)
        if diff is not None:
            return dict(status='compiles' if rnd else 'already-compiles', diff=diff, text=text, rules=rules,
                        notes=notes, rounds=rnd)
        err = gate.first_errors(out) or out.strip()[-200:]
        if rnd == max_rounds:
            break
        new, r, n = repair_round(text, tu, fn, out, src, seen)
        notes += [x for x in n if x not in notes]
        if new == text:
            break
        rules += [x for x in r if x not in rules]
        text = new
    return dict(status='manual', diff=None, text=text, rules=rules, notes=notes, error=err, rounds=rnd)


# ---------------------------------------------------------------- store

def store(target, res, failing_text, db=None):
    """Offer a compiling repaired draft. Returns 'offered', 'replaced' or 'kept'."""
    import match_db
    con = match_db.connect(db)
    try:
        with match_db.tx(con):
            if match_db.offer_draft(con, target, res['diff'], res['text']):
                match_db._event(con, target, 'tu_repair', diff=res['diff'], rules=res['rules'], replaced=False)
                return 'offered'
            if match_db.replace_failing_draft(con, target, res['diff'], res['text'], failing_text):
                match_db._event(con, target, 'tu_repair', diff=res['diff'], rules=res['rules'], replaced=True)
                return 'replaced'
        return 'kept'
    finally:
        con.close()


def compile_targets():
    cache = json.loads(CAUSES.read_text())
    return sorted(t for t, r in cache.items() if r.get('primary') == 'compile'), cache


def run(a):
    import match_db
    OUT.mkdir(parents=True, exist_ok=True)
    targets, cache = compile_targets()
    if a.target:
        targets = [t for t in a.target]
    from diff_causes import game_targets, drafts
    live = set(game_targets())
    have = drafts(match_db.DEFAULT_DB)
    targets = [t for t in targets if t in live and t in have]
    if a.limit:
        targets = targets[:a.limit]
    res_path = OUT / 'results.json'
    results = json.loads(res_path.read_text()) if res_path.is_file() else {}
    if not a.target:  # a rerun retries only what is still manual (repaired drafts are already stored)
        targets = [t for t in targets if results.get(t, {}).get('status') not in ('compiles', 'already-compiles', 'redrafted')]
    lock, done = threading.Lock(), [0]

    def one(t):
        text = have[t][1]
        r = repair(t, text, a.max_rounds, scratch=OUT / 'tmp')
        r['kind'] = (cache.get(t, {}).get('tags') or ['?'])[0]
        r['stored_diff'] = have[t][0]
        if r['status'] == 'compiles' and not a.dry_run:
            r['store'] = store(t, r, text)
            if r['store'] == 'replaced':
                p = OUT / 'replaced' / (t.replace('/', '.') + '.c')
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_text(text)
        rec = {k: v for k, v in r.items() if k != 'text'}
        if r['status'] != 'already-compiles':
            rec['draft'] = r['text']
        with lock:
            results[t] = rec
            done[0] += 1
            if done[0] % 20 == 0 or done[0] == len(targets):
                res_path.write_text(json.dumps(results, indent=1, sort_keys=True))
                print(f'{done[0]}/{len(targets)}', flush=True)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(one, targets))
    res_path.write_text(json.dumps(results, indent=1, sort_keys=True))
    return write_report(results)


# ---------------------------------------------------------------- redraft (R203)

def tu_types(src):
    """TU-local type definitions (top-level typedef/struct/union/enum blocks and plain typedef lines) in source
    order, for the m2c context: TU declarations that use them otherwise make m2c reject the whole context."""
    clean = re.sub(r'/\*[\s\S]*?\*/|//[^\n]*', lambda m: ' ' * len(m.group()), src)
    found = []
    for m in re.finditer(r'^(?:typedef\s+)?(?:struct|union|enum)\b[^;{}()=]*\{', clean, re.M):
        i, depth = m.end(), 1
        while depth and i < len(clean):
            depth += {'{': 1, '}': -1}.get(clean[i], 0)
            i += 1
        j = clean.find(';', i)
        tail = clean[i:j]
        if j < 0 or '(' in tail or '{' in tail:
            continue
        found.append((m.start(), src[m.start():j + 1]))
    found += [(m.start(), m.group(0)) for m in re.finditer(r'^typedef\s[^{};]*;', clean, re.M)]
    return '\n'.join(dict.fromkeys(t for _, t in sorted(found)))


def _redraft_job(target):
    """Worker process: every m2c candidate draft for target, with the TU's own declarations and types first in the
    context (automatch.prototypes(tu)). [] when m2c gives nothing."""
    import automatch as am
    tu, fn = target.split('/')
    am.WORK = str(OUT / 'redraft' / f'w{os.getpid()}')
    os.makedirs(am.WORK, exist_ok=True)
    os.environ.pop('MATCH_CONTEXT_CACHE_ROOT', None)  # context differs per TU here
    src = (ROOT / 'src' / f'{tu}.c').read_text()
    m = re.search(rf'INCLUDE_ASM\("asm/nonmatchings/([^"]+)", {fn}\)', src)
    if not m:
        return target, []
    asm = f'asm/nonmatchings/{m.group(1)}/{fn}.s'
    decl = am.prototypes(tu)
    types = tu_types(src)
    if types:
        decl = {'\0tu_types': types, **decl}
    tu_fns = re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', src)
    drafts = []
    try:
        am.try_one(decl, fn, tu, asm, False, tu_fns, drafts)
    except Exception as e:  # noqa: BLE001 (one bad m2c run must not stop the sweep)
        print(f'{target}: {e}', file=sys.stderr, flush=True)
    return target, list(dict.fromkeys(am._need_m2c_h(d) for d in drafts if d))


def verified_failing(rec):
    """True when the repair record says the stored draft fails in TU context (status manual after `run`, with its
    error). A no-draft target has no stored draft to replace."""
    return bool(rec and rec.get('status') == 'manual' and rec.get('error') and rec.get('kind') != 'no-draft')


def redraft_targets(a, results, live, have):
    """--target as given, --no-draft (R205: live targets with no stored draft; tier 0 found none that compiled), else
    the targets `run` left manual. Only live game targets; without --target/--no-draft only ones with a draft."""
    if a.target:
        targets = a.target
    elif a.no_draft:
        targets = sorted(t for t in live if t not in have)
    else:
        targets = sorted(t for t, r in results.items() if r['status'] == 'manual')
    return [t for t in targets if t in live and (t in have or a.target or a.no_draft)]


def redraft(a):
    """R203: fresh m2c drafts with TU context for the targets `run` left manual; each candidate goes through the
    repair loop, the lowest TU-context diff is stored (offer_draft / replace_failing_draft)."""
    import multiprocessing
    import match_db
    res_path = OUT / 'results.json'
    results = json.loads(res_path.read_text())
    from diff_causes import game_targets, drafts
    live = set(game_targets())
    have = drafts(match_db.DEFAULT_DB)
    targets = redraft_targets(a, results, live, have)
    if a.limit:
        targets = targets[:a.limit]
    with multiprocessing.Pool(a.jobs) as pool:
        cands = dict(pool.imap_unordered(_redraft_job, targets))
    print(f'drafted {sum(map(len, cands.values()))} candidates for {len(targets)} targets', flush=True)
    lock, done = threading.Lock(), [0]

    def one(t):
        best = None
        for text in cands.get(t, [])[:a.max_drafts]:
            r = repair(t, text, a.max_rounds, scratch=OUT / 'tmp')
            if r['diff'] is not None and (best is None or r['diff'] < best['diff']):
                best = r
            if best and best['diff'] == 0:
                break
        if best is None and t not in results and t in have:
            with lock:  # R206: a re-draft of a target that has a draft and no repair record: nothing to record
                done[0] += 1
            return
        rec = dict(results.get(t) or dict(status='manual', kind='no-draft', stored_diff=None))
        rec['redraft'] = dict(candidates=len(cands.get(t, [])), diff=best and best['diff'])
        if best:
            best['status'] = 'compiles'
            rec.update(status='redrafted', diff=best['diff'], rules=best['rules'], draft=best['text'], notes=[])
            rec.pop('error', None)
            if not a.dry_run:
                old = have.get(t, (None, None))[1]
                # replace only a stored draft `run` verified not to compile in TU context; any other
                # stored draft is only offered against (lower diff wins), R206
                rec['store'] = store(t, best, old if verified_failing(results.get(t)) else None)
                if rec['store'] == 'replaced':
                    p = OUT / 'replaced' / (t.replace('/', '.') + '.c')
                    p.parent.mkdir(parents=True, exist_ok=True)
                    p.write_text(old)
        with lock:
            results[t] = rec
            done[0] += 1
            if not a.dry_run and (done[0] % 10 == 0 or done[0] == len(targets)):
                res_path.write_text(json.dumps(results, indent=1, sort_keys=True))
            if done[0] % 10 == 0 or done[0] == len(targets):
                print(f'{done[0]}/{len(targets)}', flush=True)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(one, targets))
    if a.dry_run:
        return '\n'.join(f"{t}: {results[t]['redraft']}" for t in targets)
    res_path.write_text(json.dumps(results, indent=1, sort_keys=True))
    return write_report(results)


def write_report(results):
    by = collections.defaultdict(collections.Counter)
    rules = collections.Counter()
    for r in results.values():
        by[r.get('kind', '?')][r['status']] += 1
        if r['status'] in ('compiles', 'redrafted'):
            rules.update(r['rules'])
    try:
        from diff_causes import game_targets
        live = set(game_targets())
    except Exception:  # noqa: BLE001 (report still renders without the tree)
        live = set(results)
    matches = sorted(t for t, r in results.items() if r.get('diff') == 0 and t in live)
    notes = {t: r['notes'] for t, r in results.items() if r.get('notes') and r['status'] == 'manual'}
    lines = ['# TU-context draft repair (R197, CPU only)', '',
             '| Kind | compiles | redrafted | manual | already compiles |', '|---|---|---|---|---|']
    for k, c in sorted(by.items(), key=lambda kv: -sum(kv[1].values())):
        lines.append(f"| {k} | {c['compiles']} | {c['redrafted']} | {c['manual']} | {c['already-compiles']} |")
    lines += ['', 'Rules used by repaired drafts: ' + ', '.join(f'{k} {v}' for k, v in rules.most_common()), '',
              f'TU-context MATCH: {len(matches)} ' + ' '.join(matches), '',
              '## Needs a src change (not applied)', '']
    lines += [f'- {t}: ' + '; '.join(n) for t, n in sorted(notes.items()) if any('src' in x for x in n)]
    (OUT / 'report.md').write_text('\n'.join(lines) + '\n')
    return '\n'.join(lines)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--jobs', type=int, default=6)
    r.add_argument('--limit', type=int)
    r.add_argument('--max-rounds', type=int, default=6)
    r.add_argument('--target', nargs='*')
    r.add_argument('--dry-run', action='store_true', help='repair and score, store nothing')
    d = sub.add_parser('redraft', help='R203: fresh m2c drafts with TU context for targets run left manual')
    d.add_argument('--jobs', type=int, default=6)
    d.add_argument('--limit', type=int)
    d.add_argument('--max-rounds', type=int, default=6)
    d.add_argument('--max-drafts', type=int, default=12, help='candidate drafts repaired per target')
    d.add_argument('--target', nargs='*')
    d.add_argument('--no-draft', action='store_true', help='R205: game targets with no stored draft instead')
    d.add_argument('--dry-run', action='store_true', help='redraft and score, store nothing')
    sub.add_parser('report')
    a = ap.parse_args(argv)
    os.chdir(ROOT)
    if a.cmd == 'run':
        print(run(a))
    elif a.cmd == 'redraft':
        print(redraft(a))
    else:
        print(write_report(json.loads((OUT / 'results.json').read_text())))


if __name__ == '__main__':
    main()
