"""Pure automatch source variants and their ordered candidate registry.

This module never imports automatch. Runtime-dependent variants remain in the
caller; candidates receives its active function map, including when run as
__main__. This keeps OUT/WORK and lazy caches in a single module instance.
"""
import re


def _balanced(t):
    d = 0
    for c in t:
        d += (c == "(") - (c == ")")
        if d < 0:
            return False
    return d == 0


def default_last(code):
    """m2c puts a returning `default:` (often `default: block_N: return 0;`, reached by gotos)
    mid-switch; MWCC lays it out after the switch. When the switch ends the function, move the
    default body after it: its spot and every `goto block_N` become `break`. None if n/a."""
    m = re.search(r"^( +)default:\n(?:block_(\d+):\n)?((?:\1    .*\n)+?)(?=\1case |\1\}\n\}\n)", code, re.M)
    if not m or not m.group(3).rstrip().splitlines()[-1].strip().startswith("return"):
        return None
    ind = m.group(1)
    end = code.find(f"\n{ind}}}\n}}\n", m.end() - 1)
    if end < 0 or code[:m.start()].rstrip().endswith("{") or re.search(r"\b(for|while|do)\b", code):
        return None
    lbl = m.group(2)
    if lbl and len(re.findall(rf"\bblock_{lbl}\b", code)) - 1 != len(re.findall(rf"goto block_{lbl};", code)):
        return None
    body = "".join(l[4:] + "\n" for l in m.group(3).splitlines())
    out = code[:m.start()] + f"{ind}    break;\n" + code[m.end():end + len(ind) + 3] + body + code[end + len(ind) + 3:]
    if lbl:
        out = out.replace(f"goto block_{lbl};", "break;")
    return out


def compound(code):
    """`X = (T) (X op Y);` -> `X op= Y;` (T f32 or a narrow int). MWCC keeps X as the first
    add.s/sub.s operand only for the compound form, and loads a u8 X with lb for the cast form.
    None if nothing changed."""
    def rep(m):
        if m.group(2) != m.group(4) or not _balanced(m.group(6)):
            return m.group(0)
        return f"{m.group(1)}{m.group(2)} {m.group(5)}= {m.group(6)};"
    out = re.sub(r"^(\s+)(.+?) = \((f32|[su](?:8|16))\) \((.+?) ([-+*/&|^]|<<|>>) (.+)\);$", rep, code, flags=re.M)
    return out if out != code else None


def drop_self_casts(code):
    """`(T *)X` where X is declared `extern T X[]` in the draft -> `X`: the redundant cast stops
    MWCC folding `X + n` into %lo(X+n) (lui/addiu/addiu instead of lui/addiu). None if n/a."""
    out = code
    for t, x in re.findall(r"^extern ([\w ]+?) (\w+)\[\w*\];", code, re.M):
        out = re.sub(rf"\({re.escape(t)} \*\) ?{x}\b(?!\[)", x, out)
    return out if out != code else None


def scaled_loads(code, cast="s32"):
    """m2c types unknown tables `extern u8 T[]` and reads `*((u8 *)T + (i * 4))`: MWCC then emits
    lbu instead of lw (aaSin, pl04_sp64). Scale 4 -> `((s32 *)T)[i]`, scale 2 -> s16. None if n/a."""
    def rep(m):
        e = m.group(2)
        t = {"4": cast, "2": "s16"}[m.group(3)]
        return f"((({t} *){m.group(1)})[{e}])"
    out = re.sub(r"\*\(\(u8 \*\)(\w+) \+ \((.+?) \* ([24])\)\)(?! =[^=])", rep, code)
    return out if out != code else None


def chained_store(code, rev=False):
    """`a = G;` `b = G;` (same side-effect-free G on consecutive lines) -> `b = a = G;`
    (flMISCGetTimeOfDay: MWCC loads G once only for the chained form). rev: `a = b = G;`."""
    def rep(m):
        ind, a, g, b = m.group(1), m.group(2), m.group(3), m.group(4)
        if "(" in g and not re.fullmatch(r"[\w.>\[\]()* -]+", g) or re.search(r"\w\s*\(", g):
            return m.group(0)
        return f"{ind}{a} = {b} = {g};" if rev else f"{ind}{b} = {a} = {g};"
    out = re.sub(r"^(\s+)([^=;\n]+?) = ([^=;\n]+);\n\1([^=;\n]+?) = \3;$", rep, code, flags=re.M)
    return out if out != code else None


def add_wk_arg(code, only=None):
    """Re-pass the PLW *wk param to bare `f();` calls: helpers like pl_rate_add_x read $a0
    without it showing in the call_params scan, and the trimmed call loses the delay-slot
    `paddub a0` (beql/bnel vs beqz/bnez; pl00_nml_p03). only: restrict to that callee."""
    if not re.search(r"^\w[\w ]*\w+\(PLW \*wk\b", code, re.M):
        return None
    pat = rf"\b({only or r'(?!return\b|if\b|while\b)[a-z_]\w*'})\(\);"
    out = re.sub(pat, r"\1(wk);", code)
    return out if out != code else None


def tbl_wk_arg(code):
    """Jump-table calls `tbl[wk->step]();` -> `tbl[wk->step](wk);`: the handlers take wk, and
    without the arg MWCC copies wk to s0 in the jalr delay slot instead of before the index
    load (pl00_nage). None if n/a."""
    if not re.search(r"^\w[\w ]*\w+\(PLW \*wk\b", code, re.M):
        return None
    out = re.sub(r"(\w+\[[^\]\n]+\])\(\);", r"\1(wk);", code)
    return out if out != code else None


def sink_store(code):
    """m2c merges per-branch stores into `var_x = E;` in each branch + one `LHS = var_x;`;
    MWCC only duplicates the store into each branch (sw in the b delay slot) when the C does:
    every `var_x = E;` -> `LHS = E;`, drop the merged store and the local (vs2f_appear0,
    pl24_sp00). Only for var_* locals read exactly once. None if n/a."""
    out = code
    for v in dict.fromkeys(re.findall(r"\bvar_\w+\b", code)):
        m = re.findall(rf"^( +)([^=;\n]+?) = {v};\n", out, re.M)
        if len(m) != 1 or len(re.findall(rf"\b{v}\b(?! = )", out)) != 2:   # decl + the one read
            continue
        lhs = m[0][1]
        if v in lhs or not re.fullmatch(r"[\w.>\[\]()*, -]+", lhs):
            continue
        n = re.sub(rf"^( +){re.escape(lhs)} = {v};\n", "", out, count=1, flags=re.M)
        n = re.sub(rf"^( +){v} = ", lambda mm: mm.group(1) + lhs + " = ", n, flags=re.M)
        n = re.sub(rf"^ +[\w ]+\*? *{v};\n", "", n, count=1, flags=re.M)
        out = n
    return out if out != code else None


def plw_byte_off(code):
    """`p + 0x3C0` on a `PLW *p` scales by sizeof(PLW) (lui/ori/addu); m2c meant a byte
    offset -> `(u8 *)p + 0x3C0` (pl11_sp410). None if n/a."""
    out = code
    for v in set(re.findall(r"\bPLW \*(\w+)\b", code)):
        out = re.sub(rf"(?<![\w)*&>.]){v} ([+-]) (0x[0-9A-Fa-f]+|\d+)\b", rf"(u8 *){v} \1 \2", out)
    return out if out != code else None


def global_view(code):
    """`M2C_FIELD(G, T *, N)` on an `extern X G[]` builds the address (lui/addiu) and loads
    via 0(reg); MWCC folds %lo(G+N) only for a plain element: retype the decl to `extern T G[]`
    and use `G[N / sizeof(T)]` when every use of G agrees on T (CpSnd_stream_play). None if n/a."""
    sz = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}
    out = code
    for g in set(re.findall(r"^extern \w+ (\w+)\[\];$", code, re.M)):
        uses = re.findall(rf"\b{g}\b", out)
        fs = re.findall(rf"M2C_FIELD\({g}, (\w+) \*, (0x[0-9A-Fa-f]+|\d+)\)", out)
        if not fs or len(uses) != len(fs) + 1 or len({t for t, _ in fs}) != 1 or fs[0][0] not in sz:
            continue
        t = fs[0][0]
        if any(int(n, 0) % sz[t] for _, n in fs):
            continue
        out = re.sub(rf"^extern \w+ {g}\[\];$", f"extern {t} {g}[];", out, flags=re.M)
        out = re.sub(rf"M2C_FIELD\({g}, \w+ \*, (0x[0-9A-Fa-f]+|\d+)\)", lambda m: f"{g}[{hex(int(m.group(1), 0) // sz[t])}]", out)
    return out if out != code else None


def typed_extern(code, declarations):
    """Adopt a unique primitive-array extern and rewrite byte-scaled accesses.

    `declarations` contains independently harvested source declarations. Conflicts,
    unsupported uses and declarations needing unavailable typedefs are left alone.
    """
    sizes = {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 's32': 4, 'u32': 4, 'f32': 4}
    out = code
    for oldtype, sym in re.findall(r'^extern (u8|s32) (\w+)\[\];$', code, re.M):
        options = set()
        for declaration in declarations:
            m = re.fullmatch(r'extern (s8|u8|s16|u16|s32|u32|f32) ' + re.escape(sym) + r'\[(?:\d+|0x[\da-fA-F]+)?\];', declaration.strip())
            if m and m[1] != oldtype:
                options.add((m[1], declaration.strip()))
        if len(options) != 1:
            continue
        typ, decl = next(iter(options))
        size = sizes[typ]
        trial = re.sub(r'^extern ' + oldtype + ' ' + re.escape(sym) + r'\[\];$', decl, out, count=1, flags=re.M)
        # Match exactly one complete byte-scaled read; complex expressions remain untouched.
        pat = (r'\*\(\(u8 \*\)' + re.escape(sym) + r' \+ \(([^()\n]+) \* '
               + str(size) + r'\)\)')
        trial, n = re.subn(pat, lambda m: sym + '[' + m[1] + ']', trial)
        if n and len(re.findall(r'\b' + re.escape(sym) + r'\b', trial)) == n + 1:
            out = trial
    # Mixed-width records: compute field offsets only for simple scalar/array
    # layouts, and rewrite only if every symbol use is a supported indexed access.
    for oldtype, sym in re.findall(r'^extern (u8|s32) (\w+)\[\];$', code, re.M):
        options = set()
        for declaration in declarations:
            m = re.fullmatch(r'extern struct \{ (.+) \} ' + re.escape(sym) + r'\[\];', declaration.strip())
            if m:
                options.add((declaration.strip(), m[1]))
        if len(options) != 1:
            continue
        decl, body = next(iter(options))
        parts = [p.strip() for p in body.split(';') if p.strip()]
        offset, alignment, fields = 0, 1, {}
        for part in parts:
            field = re.fullmatch(r'(s8|u8|s16|u16|s32|u32|f32) (\w+)(?:\[(\d+)\])?', part)
            if not field:
                break
            typ, name, count = field.groups()
            width = sizes[typ]
            offset = (offset + width - 1) // width * width
            if not count:
                fields[offset] = name
            offset += width * int(count or 1)
            alignment = max(alignment, width)
        else:
            record_size = (offset + alignment - 1) // alignment * alignment
            pat = (r'\*\(' + re.escape(sym) + r'(?: \+ (0x[\da-fA-F]+|\d+))?'
                   r' \+ \(([^()\n]+) \* (0x[\da-fA-F]+|\d+)\)\)')
            valid = True
            def field_access(m):
                nonlocal valid
                off = int(m[1], 0) if m[1] else 0
                if int(m[3], 0) != record_size or off not in fields:
                    valid = False
                    return m[0]
                return sym + '[' + m[2] + '].' + fields[off]
            trial, count = re.subn(pat, field_access, code)
            if valid and count and len(re.findall(r'\b' + re.escape(sym) + r'\b', trial)) == count + 1:
                trial = re.sub(r'^extern ' + oldtype + ' ' + re.escape(sym) + r'\[\];$', decl, trial, count=1, flags=re.M)
                return trial
    # Existing record transforms supply verified byte-to-index arithmetic. Replace
    # their synthetic all-word record only when a unique harvested layout agrees.
    for candidate in (pair_table(code), rec_table(code)):
        if not candidate:
            continue
        pattern = r'^extern struct \{ ((?:s32 \w+; ?)+)\} (\w+)\[\];$'
        for m in re.finditer(pattern, candidate, re.M):
            fields, sym = re.findall(r's32 (\w+);', m[1]), m[2]
            options = set()
            for decl in declarations:
                dm = re.fullmatch(r'extern struct \{ ((?:s32 \w+; ?)+)\} ' + re.escape(sym) + r'\[\];', decl.strip())
                if dm:
                    names = tuple(re.findall(r's32 (\w+);', dm[1]))
                    if len(names) == len(fields):
                        options.add((decl.strip(), names))
            if len(options) != 1:
                continue
            decl, names = next(iter(options))
            trial = candidate[:m.start()] + decl + candidate[m.end():]
            mapping = dict(zip(fields, names))
            pat = r'(\b' + re.escape(sym) + r'\[[^]\n]+\]\.)(\w+)'
            trial = re.sub(pat, lambda x: x[1] + mapping.get(x[2], x[2]), trial)
            return trial
    return out if out != code else None


def u8_tbl_word(code, cast="s32"):
    """Uncast `*(T + E)` on an `extern u8 T[]` assigned to a word field: lbu, target lw
    (pl*_sp* rate tables with 16-byte records, unscaled index). -> `*(s32 *)(T + E)`. None if n/a."""
    syms = re.findall(r"^extern u8 (\w+)\[\];", code, re.M)
    if not syms:
        return None
    out = re.sub(r"(?<![\w)])\*\((" + "|".join(syms) + r") \+ ", lambda m: f"*({cast} *)({m.group(1)} + ", code)
    return out if out != code else None


def cast_deref(code):
    """`(s32) *(T + E)` / `(s16) *(...)` on a u8 table: lbu then cast; the target loads the
    word: `*(s32 *)(T + E)` (rekka11_rate_set: byte offset premultiplied, so scaled_loads
    misses it). None if n/a."""
    out, i = code, 0
    while True:
        m = re.compile(r"\((s32|u32|s16|u16|f32|void \*)\) \*\(").search(out, i)
        if not m:
            break
        j, d = m.end(), 1
        while j < len(out) and d:
            d += {"(": 1, ")": -1}.get(out[j], 0); j += 1
        inner = out[m.end() - 1:j]
        rep = f"*({m.group(1)} *){inner}"
        out = out[:m.start()] + rep + out[j:]
        i = m.start() + len(rep)
    return out if out != code else None


def goto_return(code):
    """`goto block_N;` where `block_N:` is followed by `return X;` -> `return X;` (then
    dup_return can merge the copies; oricom_ck). None if n/a."""
    out = code
    for lab, ret in re.findall(r"^(block_\d+):\n +(return[^;\n]*;)\n", code, re.M):
        out = re.sub(rf"goto {lab};", ret, out)
        if not re.search(rf"goto {lab};", out):
            out = re.sub(rf"^{lab}:\n", "", out, flags=re.M)
    if out == code:
        return None
    for _ in range(4):
        n = dup_return(out)
        if not n:
            break
        out = n
    return out


def default_else(code):
    """m2c's `x = A; if (c) { x = B; }` -> `if (c) { x = B; } else { x = A; }`: MWCC puts the
    default in the branch delay slot only for the else form (pl01_nml_p00). None if n/a."""
    pat = r"^( +)(\w+) = ([^;\n]+);\n\1if \(([^\n]+)\) \{\n\1    \2 = ([^;\n]+);\n\1\}\n(?!\1else)"
    out = re.sub(pat, lambda m: f"{m.group(1)}if ({m.group(4)}) {{\n{m.group(1)}    {m.group(2)} = {m.group(5)};\n{m.group(1)}}} else {{\n{m.group(1)}    {m.group(2)} = {m.group(3)};\n{m.group(1)}}}\n", code, flags=re.M)
    return out if out != code else None


def default_else_block(code):
    """default_else for a multi-statement if body: `x = A; if (c) { x = B; ... }` ->
    `if (c) { x = B; ... } else { x = A; }` (s84c pl0f_nml_p00, pl2d_nml_p00). None if n/a."""
    # One rewrite at a time on the current text, then rescan (TD-004): nested matches change
    # offsets, so slices of the original text must never be spliced into the edited one.
    out = code
    for _ in range(64):
        for m in reversed(list(re.finditer(r"^( +)(\w+) = ([^;\n]+);\n\1if \([^\n]+\) \{\n\1    \2 = [^;\n]+;\n", out, re.M))):
            end = _brace_end(out, out.rindex("{", m.start(), m.end()))
            if end is None or out[end:end + 5] == " else" or out[end:].startswith("\n" + m.group(1) + "else"):
                continue
            ind, x, a = m.group(1), m.group(2), m.group(3)
            out = out[:m.start()] + out[m.start() + len(f"{ind}{x} = {a};\n"):end] + f" else {{\n{ind}    {x} = {a};\n{ind}}}" + out[end:]
            break
        else:
            break
    return out if out != code else None


def pair_variants(code):
    """Each ordered pair g(f(code)) of the cheap variants that apply to code (s84d: pl12_nml_p00
    needed ternary_if then default_else_block). Only tried on diff<=4 drafts."""
    fns = [default_else, default_else_block, ternary_if, if_ternary, flip_cmp, assign_in_if, neg_const,
           gt_m1, plw_params, ge_gt, goto_tail, goto_return, sink_after_else, sink_store, compound,
           drop_self_casts, switch_break, hoist_ptr, goto_dup_stmt, drop_dup_ret]
    first = [(f, f(code)) for f in fns]
    seen = set()
    for f, a in first:
        if a is None:
            continue
        for g in fns:
            b = g(a) if g is not f else None
            if b and b not in seen:
                seen.add(b)
                yield b


def drop_tu_protos(code, tu_src, fn=None):
    """Drop draft prototype lines for functions the TU already declares or defines: m2c's
    guess clashes with the TU's (`identifier redeclared`, s84c pl0f_nml_p00)."""
    def keep(l):
        m = re.match(r"^[\w *]+?\b(\w+)\([^)]*\);$", l)
        return not (m and m.group(1) != fn and re.search(rf"^[^\n;]*\b{m.group(1)}\(", tu_src, re.M))
    return "\n".join(l for l in code.split("\n") if keep(l))


def _split_top(s, sep):
    """Index of the first top-level (paren depth 0) occurrence of sep in s, else -1."""
    d = 0
    for i, ch in enumerate(s):
        if ch in "([": d += 1
        elif ch in ")]": d -= 1
        elif d == 0 and s.startswith(sep, i): return i
    return -1


def if_ternary(code):
    """Value-select if/else -> ternary; retains local branch joins (pl2f_nml_k00).
    Score as a variant because the equivalent control flow can schedule differently.
    """
    pat = r"^( +)if \(([^\n]+)\) \{\n\1    ([\w.>\-\[\]]+) = ([^;\n]+);\n\1} else \{\n\1    \3 = ([^;\n]+);\n\1}"
    out = re.sub(pat, lambda m: f"{m[1]}{m[3]} = ({m[2]}) ? {m[4]} : {m[5]};", code, flags=re.M)
    return out if out != code else None


def ternary_if(code):
    """Statement `x = (c) ? A : B;` -> `if (c) { x = A; } else { x = B; }`, plus default_else:
    MWCC fills the delay slots differently for ?: (pl01_nml_p00 family). None if n/a."""
    def rep(m):
        ind, lhs, rest = m.group(1), m.group(2), m.group(3)
        if not rest.startswith("("): return m.group(0)
        d, i = 0, 0
        for i, ch in enumerate(rest):
            d += (ch == "(") - (ch == ")")
            if d == 0: break
        cond, tail = rest[1:i], rest[i + 1:]
        if not tail.startswith(" ? "): return m.group(0)
        tail = tail[3:]
        j = _split_top(tail, " : ")
        if j < 0 or "?" in tail: return m.group(0)
        a, b = tail[:j], tail[j + 3:]
        return f"{ind}if ({cond}) {{\n{ind}    {lhs} = {a};\n{ind}}} else {{\n{ind}    {lhs} = {b};\n{ind}}}"
    out = re.sub(r"^( +)([\w.>\-\[\]]+) = (.+);$", rep, code, flags=re.M)
    out = default_else(out) or out
    return out if out != code else None


def hoist_ptr(code):
    """`wk->opp->f` read through a PLW pointer field -> `PLW *hp_opp = wk->opp;` at the top of
    the function: MWCC schedules that load first (pl12_win2, pl2c_sp00). None if n/a."""
    m = re.search(r"^(\w[^\n;]*?\b\w+\((?:PLW \*)?(\w+)[^\n]*\)) \{\n", code, re.M)
    if not m:
        return None
    out = code
    for base, f in sorted(set(re.findall(r"\b(\w+)->(opp|owner|link|shell)->", code))):
        v = f"hp_{f}"
        if v in out:
            continue
        body = out[out.index("{", m.start()):]
        n = body.replace(f"{base}->{f}->", f"{v}->")
        if re.search(rf"\b{base}->{f}\b", n):
            continue  # also used bare / reassigned: leave it
        # after the local declarations block
        dm = re.match(r"\{\n((?: +[^\n=(]*;\n)*)", n)
        decl = dm.group(1) if dm else ""
        n = "{\n" + decl + f"    PLW *{v} = {base}->{f};\n" + n[len("{\n") + len(decl):]
        out = out[:out.index("{", m.start())] + n
    return out if out != code else None


_PLW_ARRAYS = None


def _plw_array_types():
    """{field: elem type} for the `T name[N]` rows of include/fields/PLW.txt (cached)."""
    global _PLW_ARRAYS
    if _PLW_ARRAYS is None:
        _PLW_ARRAYS = {}
        try:
            from pathlib import Path
            for line in (Path(__file__).resolve().parent.parent / "include/fields/PLW.txt").read_text().splitlines():
                m = re.match(r"0x[0-9A-Fa-f]+\+? +([su]\d+) +(\w+)\[\d+\]", line)
                if m:
                    _PLW_ARRAYS[m.group(2)] = m.group(1)
        except OSError:
            pass
    return _PLW_ARRAYS


def hoist_array_ptr(code, types=None):
    """A PLW array field read/written >= 2 times through literal indexes (`wk->unk_3C0[0] = 1E;`)
    -> `u8 *hp_unk_3C0 = &wk->unk_3C0[0];` among the locals, `*hp` / `hp[k]` at the uses
    (pl19_sp40, pl2e_sp40). None if n/a."""
    types = _plw_array_types() if types is None else types
    m = re.search(r"^(\w[^\n;]*?\b\w+\((?:PLW \*)?(\w+)[^\n]*\)) \{\n", code, re.M)
    if not m:
        return None
    start = code.index("{", m.start())
    body = code[start:]
    for base, f in sorted(set(re.findall(r"\b(\w+)->(\w+)\[\d+\]", body))):
        t = types.get(f)
        uses = re.findall(rf"\b{base}->{f}\[\d+\]", body)
        v = f"hp_{f}"
        if not t or len(uses) < 2 or v in body or re.search(rf"\b{base}->{f}\b(?!\[\d)", body):
            continue
        n = re.sub(rf"\b{base}->{f}\[0\]", f"*{v}", body)
        n = re.sub(rf"\b{base}->{f}\[(\d+)\]", rf"{v}[\1]", n)
        dm = re.match(r"\{\n((?: +[^\n=(]*;\n)*)", n)
        decl = dm.group(1) if dm else ""
        n = "{\n" + decl + f"    {t} *{v} = &{base}->{f}[0];\n" + n[len("{\n") + len(decl):]
        return code[:start] + n
    return None


def ge_gt(code, le=False):
    """`x >= N` -> `x > N-1` (le: `x <= N` -> `x < N+1`): m2c canonicalises to >=, but MWCC
    emits `slti at` + bnez for the > form and `slti v0` for >= (bat_100, dm06_mv). None if n/a."""
    def num(t):
        return int(t, 16) if t.lower().lstrip("-").startswith("0x") else int(t)
    def fmt(v, t):
        return (hex(v) if v >= 0 else "-" + hex(-v)).upper().replace("0X", "0x") if "x" in t.lower() else str(v)
    if le:
        out = re.sub(r" <= (-?(?:0x[0-9A-Fa-f]+|\d+))\b", lambda m: f" < {fmt(num(m.group(1)) + 1, m.group(1))}", code)
    else:
        out = re.sub(r" >= (-?(?:0x[0-9A-Fa-f]+|\d+))\b", lambda m: f" > {fmt(num(m.group(1)) - 1, m.group(1))}", code)
    return out if out != code else None


def goto_tail(code):
    """`goto block_N;` where `block_N:` starts the function's last 1-3 plain statements (void
    function) -> copy them + `return;` at the goto: MWCC puts the store in the `b` delay slot of
    each branch only when the C repeats it (pls10_mov). None if n/a."""
    out = code
    for m in re.finditer(r"^(block_\d+):\n((?:    [^\n{}:]*;\n){1,3})\}\n", code, re.M):
        lab, tail = m.group(1), m.group(2)
        if "return" in tail or "goto" in tail:
            continue
        def rep(g):
            ind = g.group(1)
            stm = "".join(ind + l.strip() + "\n" for l in tail.splitlines())
            return stm + ind + "return;"
        n = re.sub(rf"^( +)goto {lab};", rep, out, flags=re.M)
        if n != out:
            out = n
    return out if out != code else None


def sink_after_else(code):
    """`if (c) { A } else { B } S;` -> `if (c) { A S } else { B S }` for the first simple
    statement S after a brace-free if/else: MWCC fills each branch's `b` delay slot with S only
    when it is repeated (pl_time_over). Applies to the first such site. None if n/a."""
    pat = (r"^( +)if \(([^\n]*)\) \{\n((?:\1    [^\n{}]*\n)+)\1\} else \{\n((?:\1    [^\n{}]*\n)+)"
           r"\1\}\n\1([^\n{}]*;)\n")
    m = re.search(pat, code, re.M)
    if not m or re.match(r"(return|goto|if|while|for|switch)\b", m.group(5)):
        return None
    ind, st = m.group(1), m.group(5)
    rep = (f"{ind}if ({m.group(2)}) {{\n{m.group(3)}{ind}    {st}\n{ind}}} else {{\n"
           f"{m.group(4)}{ind}    {st}\n{ind}}}\n")
    return code[:m.start()] + rep + code[m.end():]


def drop_dup_ret(code):
    """`... return X;\n    }\n    return X;` where the inner return ends the block: drop the
    inner copy so the paths share one exit (cmd_HH_check: m2c's "Duplicate return node").
    None if n/a."""
    pat = r"^( +)    (?:/\* Duplicate return node[^\n]*\*/\n\1    )?(return [^;\n]+;)\n\1\}\n\1\2\n"
    out = re.sub(pat, lambda m: f"{m.group(1)}}}\n{m.group(1)}{m.group(2)}\n", code, flags=re.M)
    return out if out != code else None


def pair_table(code):
    """u8 table read as 8-byte records `*(T + (E * 8))` / `*(T + 4 + (E * 8))` (or via a
    `t = E * 8;` temp): MWCC builds %lo(T+4) as the base only for a struct element, so declare
    `extern struct { s32 a; s32 b; } T[]` and read `T[E].a` / `.b` (rekka11_rate_set). None if n/a."""
    out = code
    for t in set(re.findall(r"^extern u8 (\w+)\[\];$", code, re.M)):
        temps = dict((v, e) for v, e in re.findall(rf"^ +(\w+) = (.+?) \* 8;$", out, re.M))
        def rep(m):
            off, e = m.group(1), m.group(2)
            if e is None:
                e = temps.get(m.group(3))
                if e is None:
                    return m.group(0)
            return f"{t}[{e}].{'b' if off else 'a'}"
        n = re.sub(rf"(?:\(s32\) )?\*\((?:\(s32 \*\))?\({t} (?:\+ (4) )?\+ (?:\((.+?) \* 8\)|(\w+))\)\)", rep, out)
        n = re.sub(rf"(?:\(s32\) )?\*\({t} (?:\+ (4) )?\+ (?:\((.+?) \* 8\)|(\w+))\)", rep, n)
        if n != out and not re.search(rf"\b{t}\b(?!\[)", n.replace(f"extern u8 {t}[];", "")):
            out = n.replace(f"extern u8 {t}[];", f"extern struct {{ s32 a; s32 b; }} {t}[];")
    return out if out != code else None


def rec_table(code):
    """pair_table for any record size: u8 table read as `*(T [+ K] + (E * S))`, S in 12..64,
    K a multiple of 4 < S -> `extern struct { s32 f0; ... } T[]`, `T[E].fK/4` (%lo(T+K) base;
    pl*_sp* 16-byte rate tables). None if n/a."""
    out = code
    for t in set(re.findall(r"^extern u8 (\w+)\[\];$", code, re.M)):
        temps = {v: (e, z) for v, e, z in re.findall(r"^ +(\w+) = (.+?) \* (0x[0-9A-F]+|\d+);$", out, re.M)}
        out0 = out
        for v, (e, z) in temps.items():
            out = re.sub(rf"(\*\((?:\(s32 \*\))?\(?{t} (?:\+ (?:0x[0-9A-F]+|\d+) )?\+ ){v}\b", rf"\1({e} * {z})", out)
        pat = rf"(?:\(s32\) )?\*\((?:\(s32 \*\))?\(?{t} (?:\+ (0x[0-9A-F]+|\d+) )?\+ \((.+?) \* (0x[0-9A-F]+|\d+)\)\)?\)?"
        ms = list(re.finditer(pat, out))
        sizes = {int(m.group(3), 0) for m in ms}
        if len(sizes) != 1:
            out = out0
            continue
        sz = sizes.pop()
        if sz < 12 or sz > 64 or sz % 4:
            out = out0
            continue
        ok = True
        def rep(m):
            nonlocal ok
            k = int(m.group(1), 0) if m.group(1) else 0
            if k % 4 or k >= sz or m.group(0).count("(") != m.group(0).count(")"):
                ok = False
            return f"{t}[{m.group(2)}].f{k // 4}"
        n = re.sub(pat, rep, out)
        if ok and not re.search(rf"\b{t}\b(?!\[)", n.replace(f"extern u8 {t}[];", "")):
            fields = " ".join(f"s32 f{i};" for i in range(sz // 4))
            out = n.replace(f"extern u8 {t}[];", f"extern struct {{ {fields} }} {t}[];")
        else:
            out = out0
    return out if out != code else None


def fp_protos(code):
    """Undeclared `fptosi(x)` / `fptoui(x)` with a float arg: the implicit K&R call promotes
    to double (extra conversion jal); declare `s32 fptosi(f32);` (pls19_mov22). None if n/a."""
    add = [f"{'s32' if f == 'fptosi' else 'u32'} {f}(f32);" for f in ("fptosi", "fptoui")
           if re.search(rf"\b{f}\(", code) and not re.search(rf"^[^=\n]*\b{f}\([^)]*\);$", code, re.M)]
    if not add:
        return None
    m = list(re.finditer(r"^#include .*$", code, re.M))
    at = m[-1].end() if m else 0
    return code[:at] + "\n" + "\n".join(add) + code[at:]


def goto_store_sink(code):
    """`var = E; goto block_N;` ... `var = E2; block_N: LHS = var;` (m2c merged the stores at
    a goto label; narrow var adds dsll32/dsra32): store `LHS = E;` before each goto and in place
    of the last `var =`, label left empty (pls19_mov10: `b` + `sb` in the delay slot). None if n/a."""
    out = code
    for m in list(re.finditer(r"^(block_\d+):\n(\s+)(.+?) = (\w+);\n", code, re.M)):
        lab, ind, lhs, var = m.groups()
        if not re.search(rf"^\s+\w[\w ]*\*?\s*{var};$", out, re.M):
            continue
        if f"{var} = {var}" in out or lhs.startswith(var):
            continue
        n = out.replace(m.group(0), f"{lab}:;\n", 1)
        n = re.sub(rf"^(\s+){var} = (.+?);$", lambda k: f"{k.group(1)}{lhs} = {k.group(2)};", n, flags=re.M)
        if re.search(rf"\b{var}\b", re.sub(rf"^\s+\w[\w ]*\*?\s*{var};\n", "", n, flags=re.M)):
            continue
        out = re.sub(rf"^\s+\w[\w ]*\*?\s*{var};\n", "", n, flags=re.M)
    return out if out != code else None


def goto_dup_stmt(code):
    """`goto block_N;` ... `block_N: S;` with S one simple store: copy S before each goto and
    move the label after it (pshl22_01_mov: target stores in the `b` delay slot). None if n/a."""
    out = code
    for m in list(re.finditer(r"^(block_\d+):\n(\s+)([^;\n{}]+ = [^;\n{}]+;)\n", code, re.M)):
        lab, ind, st = m.groups()
        if "(" in st.split("=", 1)[1]:
            continue
        n = out.replace(m.group(0), f"{ind}{st}\n{lab}:;\n", 1)
        n = re.sub(rf"^(\s+)goto {lab};$", lambda k: f"{k.group(1)}{st}\n{k.group(1)}goto {lab};", n, flags=re.M)
        out = n
    return out if out != code else None


def flip_cmp(code):
    """`if (A < B)` with A, B both member reads -> `if (B > A)`: MWCC loads the left operand
    first (mask_mv0: lh order). None if n/a."""
    fl = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
    op = r"(\w+(?:->\w+|\.\w+|\[\w+\])+)"
    out = re.sub(rf"\b(if|while) \({op} (<=|>=|<|>|==|!=) {op}\)", lambda m: f"{m.group(1)} ({m.group(4)} {fl[m.group(3)]} {m.group(2)})", code)
    return out if out != code else None


def assign_in_if(code):
    """`t = f(..);` then `if (t != 0)` / `if (t == 0)` -> `if ((t = f(..)) != 0)`: MWCC then tests
    $v0 before the copy to $s (s83 efct_set_k, free_set_0027FF30). None if n/a."""
    out = re.sub(r"^(\s*)(\w+) = ([^;\n]*\w+\([^;\n]*\));\n\s*if \(\2 (==|!=) (0|NULL)\)",
                 lambda m: f"{m.group(1)}if (({m.group(2)} = {m.group(3)}) {m.group(4)} {m.group(5)})", code, flags=re.M)
    return out if out != code else None


def neg_const(code):
    """`+ 0xFFxxxxxx` -> `- c`: the unsigned literal makes the compare sltu, the target has slt
    (s84 pshl27_00_062). None if n/a."""
    out = re.sub(r" \+ (0x[89A-Fa-f][0-9A-Fa-f]{7})\b", lambda m: f" - {hex((1 << 32) - int(m.group(1), 16)).upper().replace('0X', '0x')}", code)
    return out if out != code else None


def gt_m1(code):
    """`x > -1` -> `x >= 0`: m2c's form gives slti/bnez, the target has bltz (s84 pl0b_sp40). None if n/a."""
    out = code.replace(" > -1)", " >= 0)")
    return out if out != code else None


def plw_params(code):
    """`void *argN` params and `void *temp_*` locals -> `PLW *`: drafts that match alone fail in a TU
    whose siblings are typed PLW * (s84 pshl0e_01_set). None if n/a."""
    out = re.sub(r"\bvoid \*(arg\d|temp_\w+)\b", r"PLW *\1", code)
    return out if out != code else None


def sdiv_pow2(code):
    """m2c's expanded signed division `t = E; X = t >> N; if (t < 0) { X = (s32) (t + M) >> N; }`
    -> `X = E / 2^N;` (pl0e_sp0d5: sra in the bgez delay slot). None if n/a."""
    pat = re.compile(r"^(\s+)(\w+) = (.+?);\n\1(.+?) = \2 >> (\d+);\n\1if \(\2 < 0\) \{\n\s+\4 = \(s32\) \(\2 \+ (0x[0-9A-F]+|\d+)\) >> \5;\n\1\}\n", re.M)
    def rep(m):
        ind, t, e, x, n, k = m.groups()
        if int(k, 0) != (1 << int(n)) - 1:
            return m.group(0)
        return f"{ind}{x} = {e} / {1 << int(n)};\n"
    # Branchy form (pl_dm_to_clr): `if (t < 0) { X = (s32) (t + M) >> N; } else { X = t >> N; }`.
    els = re.compile(r"^(\s+)if \((\w+) < 0\) \{\n\s+(.+?) = \(s32\) \(\2 \+ (0x[0-9A-F]+|\d+)\) >> (\d+);\n\1\} else \{\n\s+\3 = \2 >> \5;\n\1\}\n", re.M)
    def rep_else(m):
        ind, t, x, k, n = m.groups()
        if int(k, 0) != (1 << int(n)) - 1:
            return m.group(0)
        return f"{ind}{x} = {t} / {1 << int(n)};\n"
    out = els.sub(rep_else, pat.sub(rep, code))
    if out == code:
        return None
    for t in set(m.group(2) for m in pat.finditer(code)):
        if not re.search(rf"\b{t}\b", re.sub(rf"^\s+\w+ {t};\n", "", out, flags=re.M)):
            out = re.sub(rf"^\s+\w+ {t};\n", "", out, flags=re.M)
    return out


def _brace_end(code, i):
    """Index just past the `}` matching the `{` at code[i]."""
    d = 0
    for k in range(i, len(code)):
        d += {"{": 1, "}": -1}.get(code[k], 0)
        if d == 0:
            return k + 1
    return None


def ne_chain_case(code):
    """m2c's `t = E; v = K0; if (t != C0) { v = K1; if (t != C1) { ... } }` with each path
    doing `LHS = v;` -> `switch (E) { case C0: LHS = K0; break; ... }` (pl07_sp51, pl06_sp40:
    target `beqz` + li in the delay slot per case). None if n/a."""
    m = re.search(r"^(\s+)(\w+) = ([^;\n]+);\n\1(\w+) = ([^;\n]+);\n\1if \(\2 != (\w+)\) \{\n", code, re.M)
    if not m:
        return None
    ind, t, e, v = m.group(1), m.group(2), m.group(3), m.group(4)
    pairs = [(m.group(6), m.group(5))]
    pos = m.end()
    while True:
        mm = re.compile(r"(\s+)" + v + r" = ([^;\n]+);\n\1if \(" + t + r" != (\w+)\) \{\n").match(code, pos)
        if not mm:
            break
        pairs.append((mm.group(3), mm.group(2))); pos = mm.end()
    if len(pairs) < 2:
        return None
    st = re.search(r"^\s+(.+?) = " + v + r";$", code[m.end():], re.M)
    if not st:
        return None
    lhs = st.group(1)
    end = _brace_end(code, m.end() - 2)
    me = re.compile(r" else \{").match(code, end)
    if me:
        end = _brace_end(code, me.end() - 1)
    rest = code[end:]
    tail = re.match(r"\nblock_\d+:;?\n\s+" + re.escape(lhs) + " = " + v + r";\n\}", rest)
    if tail:
        rest = "\n}" + rest[tail.end():]
    cases = "".join(f"{ind}case {c}:\n{ind}    {lhs} = {k};\n{ind}    break;\n" for c, k in sorted(pairs, key=lambda p: int(p[0], 0)))
    out = code[:m.start()] + f"{ind}switch ({e}) {{\n{cases}{ind}}}" + rest
    for x in (t, v):
        if not re.search(rf"\b{x}\b", re.sub(rf"^\s+[\w ]+ {x};\n", "", out, flags=re.M)):
            out = re.sub(rf"^\s+[\w ]+ {x};\n", "", out, flags=re.M)
    return out


def u8_dec(code):
    """`t = X - 1; X = t; if (!(t & 0xFF))` with u8 t on an s8 field -> `if (--*(u8 *)&X == 0)`
    (pshl*_mov timers: target lbu, m2c's form loads lb). Also `!= 0` / `+ 1`. None if n/a."""
    pat = re.compile(r"^(\s+)(\w+) = (\w+(?:->\w+|\.\w+|\[\w+\])+) ([-+]) 1;\n\1\3 = \2;\n\1if \((!?)\(\2 & 0xFF\)( != 0)?\) \{", re.M)
    def rep(m):
        ind, t, x, op, neg, ne = m.groups()
        return f"{ind}if ({op}{op}*(u8 *)&{x} {'==' if neg else '!='} 0) {{"
    # Branchy form (pl_dm_to_clr): `if (t < 0) { X = (s32) (t + M) >> N; } else { X = t >> N; }`.
    els = re.compile(r"^(\s+)if \((\w+) < 0\) \{\n\s+(.+?) = \(s32\) \(\2 \+ (0x[0-9A-F]+|\d+)\) >> (\d+);\n\1\} else \{\n\s+\3 = \2 >> \5;\n\1\}\n", re.M)
    def rep_else(m):
        ind, t, x, k, n = m.groups()
        if int(k, 0) != (1 << int(n)) - 1:
            return m.group(0)
        return f"{ind}{x} = {t} / {1 << int(n)};\n"
    out = els.sub(rep_else, pat.sub(rep, code))
    if out == code:
        return None
    for t in set(m.group(2) for m in pat.finditer(code)):
        if not re.search(rf"\b{t}\b", re.sub(rf"^\s+\w+ {t};\n", "", out, flags=re.M)):
            out = re.sub(rf"^\s+\w+ {t};\n", "", out, flags=re.M)
    return out


def u8_view(code):
    """`(u8) p->f` on an s8 field (PLW 0x3C0 per-character scratch) still loads with lb;
    `(*(u8 *)&p->f)` makes MWCC use lbu (pl0b_appear12, pl11_sp430). None if n/a."""
    out = re.sub(r"^(\s+)(\w+->\w+(?:\[\w+\])?) = \(u8\) \2 ([-+]) (\w+);$", r"\1(*(u8 *)&\2) \3= \4;", code, flags=re.M)
    out = re.sub(r"\(u8\) (\w+->\w+(?:\[\w+\])?)", r"(*(u8 *)&\1)", out)
    return out if out != code else None


def const_args(code, asm_text):
    """Re-add constant first args that trim_call_args dropped: `f();` where the target sets
    `addiu $a0, $zero, N` right before or in the delay slot of every `jal f` -> `f(N);`
    (dm21_init, demo_adx00). None if n/a."""
    lines = [l.split("*/")[-1].strip() for l in asm_text.splitlines() if "*/" in l]
    seen = {}
    for i, l in enumerate(lines):
        m = re.match(r"jal\s+(\w+)$", l)
        if not m:
            continue
        n = None
        for k in (i + 1, i - 1):
            mm = 0 <= k < len(lines) and re.match(r"addiu\s+\$a0, \$zero, (-?0x[0-9A-Fa-f]+|-?\d+)$", lines[k])
            if mm:
                n = int(mm.group(1), 0); break
        seen.setdefault(m.group(1), set()).add(n)
    out = code
    for f, ns in seen.items():
        if len(ns) == 1 and None not in ns:
            out = re.sub(rf"\b{f}\(\);", f"{f}({ns.pop()});", out)
    return out if out != code else None


def dup_return(code):
    """m2c's `/* Duplicate return node */ return X; }` followed by the same `return X;` after
    the block: drop the inner copy so control falls through to the shared return (MWCC emits one
    epilogue; the copy gives an extra `b` + delay-slot `paddub v0` on pl_walk_ck). None if n/a."""
    pat = r"^ *(?:/\* Duplicate return node #\d+\. Try simplifying control flow for better match \*/\n)?( +)return ([^;\n]*);\n((?: *\}\n)+)(\s+)return \2;$"
    out = re.sub(pat, lambda m: m.group(3) + m.group(4) + "return " + m.group(2) + ";", code, flags=re.M)
    return out if out != code else None


def guard_switch(code):
    """A function-final zero-bitmask guard as a single-case switch.

    MWCC keeps a separate branch to the epilogue for this form (pls00/04/0f_set).
    Restrict the guard to an integer bitmask; retain the original tail unchanged.
    """
    pat = (r'(^void \w+\([^{}\n]*\)\s*\{\n)'
           r'    if \((\w+ & (?:0x[0-9A-Fa-f]+|[0-9]+))\) \{\n'
           r'        return;\n    \}\n((?:.*\n)*?)\}')
    def replace(m):
        tail = ''.join('    ' + line if line.strip() else line
                       for line in m[3].splitlines(keepends=True))
        return (m[1] + '    switch (' + m[2] + ') {\n    case 0:\n' + tail +
                '        break;\n    default:\n        break;\n    }\n}')
    out = re.sub(pat, replace, code, flags=re.M)
    return out if out != code else None


def switch_break(code):
    """m2c ends each case of a function-final switch with `return;`; MWCC keeps a dead copy of
    a hoisted delay-slot insn only for `break;` (pls01_set, exp10_set). In a void function whose
    last statement is a switch (no loops or nested switch in it), `return;` -> `break;`."""
    m = re.search(r"^void \w+\(.*\{\n(?:.*\n)*?(    switch \(.*\{.*\n)((?:.*\n)*?)    \}\n\}\n", code, re.M)
    if m and not re.search(r"\b(for|while|do|switch)\b", m.group(2)) and "return;" in m.group(2):
        return code[:m.start(2)] + re.sub(r"^(\s+)return;$", r"\1break;", m.group(2), flags=re.M) + code[m.end(2):]
    return _nested_switch_break(code)


def _tail_position(code, end):
    """True when nothing executes after code[:end] before the enclosing function returns:
    only closing braces and whole `else { }` blocks follow, up to the function's own `}`."""
    start = max((x.start() for x in re.finditer(r"^\w[^\n]*\{\n", code[:end], re.M)), default=None)
    if start is None:
        return False
    depth = code.count("{", start, end) - code.count("}", start, end)
    i = end
    while depth > 0:
        m = re.compile(r"\s*").match(code, i)
        i = m.end()
        if code.startswith("}", i):
            depth -= 1
            i += 1
        elif code.startswith("else", i):
            j = code.find("{", i)
            if j < 0:
                return False
            i = _brace_end(code, j)
            if i is None:
                return False
        else:
            return False
    return True


def _nested_switch_break(code):
    """Same rewrite for tail-position switches nested in if/else (pl10_jatck_set): `return;`
    -> `break;` in a void function when nothing runs after the switch. Skips switches that
    contain loops or other switches. None if n/a."""
    if not re.search(r"^void \w+\(", code, re.M):
        return None
    out, pos, changed = code, 0, False
    while True:
        m = re.compile(r"^( +)switch \(.*\) \{[^\n]*\n", re.M).search(out, pos)
        if not m:
            break
        open_at = out.rindex("{", m.start(), m.end())
        close = _brace_end(out, open_at)
        body = out[m.end():close - 1]
        pos = close
        if (close is None or re.search(r"\b(for|while|do|switch)\b", re.sub(r"/\*.*?\*/", "", body))
                or "return;" not in body
                or not _tail_position(out, close)):
            continue
        new_body = re.sub(r"^(\s+)return;$", r"\1break;", body, flags=re.M)
        out = out[:m.end()] + new_body + out[close - 1:]
        changed = True
    return out if changed else None


def ne_chain_switch(code, zero=True):
    """m2c prints a small switch as a nested `if (v != K1) { if (v != K2) { D } else { B2 } }
    else { B1 }` chain; MWCC's layout (delay slot filled with the next compare's li) only comes
    from `switch (v) { case 0: default: D; break; case K..: ...}` with cases ascending (CS_PauseMove*).
    Handles chains of depth >= 2 with simple-name or constant-free v. None if n/a."""
    lines = code.split("\n")
    for i, l in enumerate(lines):
        m = re.match(r"^( +)if \((\w+) != (-?(?:0x)?[0-9A-Fa-f]+)\) \{$", l)
        if not m:
            continue
        ind, v = m.group(1), m.group(2)
        cases, j, depth = [], i, 0
        # walk down the chain: each level opens `if (v != K) {` at indent ind + 4*depth
        while True:
            mm = re.match(rf"^{ind}{'    ' * depth}if \({v} != (-?(?:0x)?[0-9A-Fa-f]+)\) \{{$", lines[j])
            if not mm:
                break
            cases.append(mm.group(1)); depth += 1; j += 1
        if depth < 2:
            continue
        di = ind + "    " * depth
        dflt = []
        while j < len(lines) and lines[j].startswith(di):
            dflt.append(lines[j][len(di):]); j += 1
        bodies = []
        ok = True
        for d in range(depth - 1, -1, -1):
            ci = ind + "    " * d
            if lines[j] != ci + "} else {":
                ok = False; break
            j += 1; b = []
            while j < len(lines) and lines[j].startswith(ci + "    "):
                b.append(lines[j][len(ci) + 4:]); j += 1
            if lines[j] != ci + "}":
                ok = False; break
            j += 1
            bodies.append((cases[d], b))
        if not ok or any(re.search(r"\b(break|continue)\b", x) for _, b in bodies for x in b) \
                or any(re.search(r"\b(break|continue)\b", x) for x in dflt):
            continue
        ks = [int(k, 0) for k, _ in bodies]
        if len(set(ks)) != len(ks):
            continue
        out = [f"{ind}switch ({v}) {{"]
        def emit(lbls, b):
            out.extend(f"{ind}{x}:" for x in lbls)
            out.extend(f"{ind}    {x}" if x else x for x in b)
            if not (b and b[-1].strip().startswith(("return", "goto"))):
                out.append(f"{ind}    break;")
        items = sorted(bodies, key=lambda kb: int(kb[0], 0))
        dl = (["case 0", "default"] if zero and 0 not in ks else ["default"])
        placed = False
        for k, b in items:
            if not placed and (int(k, 0) > 0 or not zero):
                emit(dl, dflt); placed = True
            emit([f"case {k}"], b)
        if not placed:
            emit(dl, dflt)
        out.append(f"{ind}}}")
        return "\n".join(lines[:i] + out + lines[j:])
    return None


def const_store_view(code):
    """'Address CSE into delay slot', constant-store form: when a field is both read-modify-written
    and stored a constant through M2C_FIELD, MWCC CSEs `addiu tmp, base, off` into an early delay
    slot (-nop +addiu, *_nml_k00 `step`). Rewrites only the `M2C_FIELD(b, T *, off) = CONST;`
    statements to `((struct { s8 p[off]; T v; } *)b)->v = CONST;`. None if n/a."""
    pat = r"^(\s+)M2C_FIELD\((\w+), ([\w ]+?) \*, (0x[0-9A-Fa-f]+|\d+)\) = (-?(?:0x[0-9A-Fa-f]+|\d+));$"
    def rep(m):
        n = int(m.group(4), 0)
        return m.group(0) if n == 0 else f"{m.group(1)}((struct {{ s8 p[{n:#x}]; {m.group(3)} v; }} *){m.group(2)})->v = {m.group(5)};"
    out = re.sub(pat, rep, code, flags=re.M)
    return out if out != code else None


def field_alias(code):
    """'Address CSE into delay slot' class: for a field stored through a cast (M2C_FIELD), MWCC
    hoists `addiu tmp, base, off` and stores via 0(tmp); through a pointer variable of a struct
    type it addresses the field directly. Per stored (base, off): declare
    `struct { s8 p[off]; T v; } *fa_base_off`, assign it after every `base = ...;` (or at the
    top for a parameter) and use `fa->v` for every M2C_FIELD(base, *, off). None if n/a."""
    pat = r"M2C_FIELD\((\w+), ([\w *]+?) \*, (0x[0-9A-Fa-f]+|\d+)\)"
    stores = {(m.group(1), m.group(3)) for m in re.finditer(pat + r" (?:[-+*/&|^]|<<|>>)?= ", code)}
    head = re.search(r"^\w[^\n]*\b\w+\(([^)]*)\) \{\n", code, re.M)
    if not stores or not head:
        return None
    params = set(re.findall(r"(\w+)\s*(?:,|$)", head.group(1)))
    decls, out = [], code
    for base, off in sorted(stores):
        n = int(off, 0)
        uses = list(re.finditer(rf"M2C_FIELD\({base}, ([\w *]+?) \*, {off}\)", out))
        t = uses[0].group(1)
        size = 2 if re.search(r"16", t) else 1 if re.search(r"\b[su]8\b", t) else 4
        if n == 0 or n % size:
            continue
        a = f"fa_{base}_{n:X}"
        decls.append(f"    struct {{ s8 p[{n:#x}]; {t} v; }} *{a};\n")
        out = re.sub(rf"M2C_FIELD\({base}, [\w *]+? \*, {off}\)", f"{a}->v", out)
        out = re.sub(rf"^(\s+){base} = [^\n]*;\n", lambda m: m.group(0) + f"{m.group(1)}{a} = (void *){base};\n", out, flags=re.M)
        if base in params:
            body = out.index("{\n", out.index(head.group(0))) + 2
            # first statement = first line after the declaration block (m2c ends it with a blank line)
            blank = out.find("\n\n", body)
            pos = blank + 2 if blank >= 0 and not re.search(r";\n\s+(?!\w[\w *]* \**\w+;)", out[body:blank + 1]) else body
            out = out[:pos] + f"    {a} = (void *){base};\n" + out[pos:]
    if not decls:
        return None
    body = out.index("{\n", out.index(head.group(0))) + 2
    return out[:body] + "".join(decls) + out[body:]


def narrow_shift(code):
    """m2c spells sign extension as `(s64) (E << 0x30) >> 0x30` (0x38 for s8) in an s64 temp.
    Rewrites each to `(s16) (E)` / `(s8) (E)`; an `s64 v;` whose every assignment became narrow is
    retyped to that type and its `(T) v` casts dropped (pshl27_00_070). None if n/a."""
    kinds = {"0x30": "s16", "0x38": "s8"}
    out, pos, hit = [], 0, {}
    for m in re.finditer(r"\(s64\) \(", code):
        if m.start() < pos:
            continue
        i = m.end()
        d = 1
        while i < len(code) and d:
            d += (code[i] == "(") - (code[i] == ")")
            i += 1
        t = re.match(r" >> (0x30|0x38)", code[i:])
        inner = code[m.end():i - 1]
        sh = re.search(r" << (0x30|0x38)$", inner)
        if not t or not sh or sh.group(1) != t.group(1):
            continue
        ty = kinds[sh.group(1)]
        expr = inner[:sh.start()]
        out.append(code[pos:m.start()] + f"({ty}) ({expr})")
        pos = i + t.end()
        lhs = re.search(r"(\w+) = $", code[:m.start()])
        if lhs:
            hit.setdefault(lhs.group(1), set()).add(ty)
    if not out:
        return None
    res = "".join(out) + code[pos:]
    for v, tys in hit.items():
        ty = next(iter(tys))
        n_assign = len(re.findall(rf"\b{v} = ", res))
        if len(tys) == 1 and n_assign == len(re.findall(rf"\b{v} = \({ty}\) ", res)) and re.search(rf"\bs64 {v};", res):
            res = re.sub(rf"\bs64 {v};", f"{ty} {v};", res)
            res = re.sub(rf"\({ty}\) {v}\b", v, res)
    return res


def _switch_label_groups(lines):
    label = re.compile(r'\s*(?:case -?\w+:|/\* fallthrough \*/)\s*$')
    i = 0
    while i < len(lines):
        if label.fullmatch(lines[i]):
            j = i
            while j < len(lines) and label.fullmatch(lines[j]):
                j += 1
            yield i, j
            i = j
        else:
            i += 1


def _switch_label_key(s):
    v = s.strip()[5:-1]
    try:
        return int(v, 0)
    except ValueError:
        return 1 << 40


def switch_sort_variants(code):
    """Session 66: sorted fallthrough labels and optional final-break removal."""
    lines = code.split('\n')
    out = lines[:]
    for i, j in list(_switch_label_groups(lines))[::-1]:
        cs = [l for l in lines[i:j] if 'case' in l]
        out[i:j] = sorted(cs, key=_switch_label_key)
    a = '\n'.join(out)
    yield a
    # drop break right before a switch-closing brace
    b = re.sub(r'\n(\s*)break;\n(\s*)\}', lambda m: '\n' + m.group(2) + '}', a)
    yield b
    yield re.sub(r'\n(\s*)break;\n(\s*)\}', lambda m: '\n' + m.group(2) + '}', code)


def ternary_flip_variants(code):
    """Session 66: invert zero tests while swapping ternary arms (best-of only)."""
    yield re.sub(r'\(([^()?]+) == 0\) \? (-?\w+) : (-?\w+)', r'(\1 != 0) ? \3 : \2', code)
    yield re.sub(r'\(([^()?]+) != 0\) \? (-?\w+) : (-?\w+)', r'(\1 == 0) ? \3 : \2', code)
    yield re.sub(r'\(([^()?]+) ([=!])= 0\) \? (-?\w+) : (-?\w+)', lambda m: f'({m.group(1)} {"!" if m.group(2)=="=" else "="}= 0) ? {m.group(4)} : {m.group(3)}', code)


_ASM_TEXT = object()
_DECL = object()

# Eager evaluation and order are part of try_one's best-first tie behavior.
# Extra arguments are literals, or explicit per-draft context sentinels.
VARIANTS = (
    ('default_last', ()),
    ('compound', ()),
    ('field_alias', ()),
    ('const_store_view', ()),
    ('drop_self_casts', ()),
    ('switch_break', ()),
    ('guard_switch', ()),
    ('dup_return', ()),
    ('ne_chain_switch', ()),
    ('scaled_loads', ()),
    ('harvested_externs', ()),
    ('capture_uninit_v0', ()),
    ('scalar_table', ()),
    ('scalar_table', ('s8',)),
    ('scalar_table', ('s16',)),
    ('scalar_table', ('u16',)),
    ('chained_store', ()),
    ('chained_store', (True,)),
    ('add_wk_arg', ()),
    ('tbl_wk_arg', ()),
    ('sink_store', ()),
    ('plw_byte_off', ()),
    ('global_view', ()),
    ('cast_deref', ()),
    ('u8_tbl_word', ()),
    ('u8_tbl_word', ('s16',)),
    ('goto_return', ()),
    ('default_else', ()),
    ('default_else_block', ()),
    ('ternary_if', ()),
    ('if_ternary', ()),
    ('hoist_ptr', ()),
    ('hoist_array_ptr', ()),
    ('wk_sole_arg', ()),
    ('ge_gt', ()),
    ('ge_gt', (True,)),
    ('goto_tail', ()),
    ('sink_after_else', ()),
    ('drop_dup_ret', ()),
    ('pair_table', ()),
    ('rec_table', ()),
    ('fp_protos', ()),
    ('goto_store_sink', ()),
    ('goto_dup_stmt', ()),
    ('flip_cmp', ()),
    ('assign_in_if', ()),
    ('neg_const', ()),
    ('gt_m1', ()),
    ('plw_params', ()),
    ('sdiv_pow2', ()),
    ('u8_view', ()),
    ('u8_inc', ()),
    ('u8_dec', ()),
    ('ne_chain_case', ()),
    ('narrow_shift', ()),
    ('const_args', (_ASM_TEXT,)),
    ('trim_args', (_DECL,)),
)

EXPANDING_VARIANTS = ('switch_sort_variants', 'ternary_flip_variants')


def candidates(code, asm_text, decl, functions):
    """Return the original draft and all variants, in legacy evaluation order.

    functions is the active caller's globals: pure compatibility exports and
    runtime-dependent callbacks. Do not import the caller or cache this map.
    Keep this eager: legacy try_one evaluated even unscored variants before a
    compiler MATCH could stop scoring, including all lazy cache initialization.
    """
    out = [code]
    if code:
        for name, extras in VARIANTS:
            args = [asm_text if x is _ASM_TEXT else decl if x is _DECL else x for x in extras]
            out.append(functions[name](code, *args))
        for name in EXPANDING_VARIANTS:
            out.extend(functions[name](code))
    return out
