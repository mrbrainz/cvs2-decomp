#!/usr/bin/env python3
"""List pl_char_set(wk, kind, no) / pl_atck_nml(wk, no) call sites with their kind/no.

Scans splat asm for every function, matched ones included: full_asm() keeps a separate splat
split of the whole ELF in try/cache/fdasm (asm/nonmatchings loses a function's .s once it is in C). Each argument register is resolved by walking
back through the basic block before the jal (delay slot first): constants, `paddub r,zero,zero`
(= 0), `lbu r, 0x142(wk)` (= "str", attack strength 0/1/2 = L/M/H), `addiu r, s, K` and
`addu r, s, t`. Anything else prints '?'.
Usage: charset_calls.py [tu-glob]   e.g. 'pl00'  (default: all)"""
import functools, glob, hashlib, os, re, shutil, subprocess, sys, tempfile
from symbol_addrs import iter_symbols

INS = re.compile(r"\s+/\*.*?\*/\s+(\S+)\s*(.*)")
STOP = ("jal", "jalr", "jr", "j")


FULL_ASM = "try/cache/fdasm"  # gitignored, disc-derived: splat output with no C sources


def _splat_env():
    site = sorted(glob.glob(".venv/lib/python3*/site-packages"))
    if not site:
        raise RuntimeError("full_asm: no .venv/lib/python3*/site-packages with splat64 (pip install -r requirements.txt)")
    return dict(os.environ, PYTHONPATH=os.pathsep.join([os.path.abspath(site[-1])] + [p for p in [os.environ.get("PYTHONPATH")] if p]))


@functools.lru_cache(None)
def full_asm():
    """Root of a complete asm/nonmatchings tree (one .s per function, matched or not).
    Re-split (~20 s) when config/cvs2.yaml, config/symbol_addrs.txt or the ELF changes."""
    root = os.path.abspath(".")
    h = hashlib.sha1()
    for p in ("config/cvs2.yaml", "config/symbol_addrs.txt"):
        h.update(open(p, "rb").read())
    st = os.stat("disc/SLUS_202.46")
    h.update(f"{st.st_size}:{st.st_mtime_ns}".encode())
    key, out = h.hexdigest(), os.path.join(FULL_ASM, "asm/nonmatchings")
    try:
        if open(os.path.join(FULL_ASM, "KEY")).read() == key:
            return out
    except OSError:
        pass
    os.makedirs("try/cache", exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="fdasm.", dir="try/cache")
    cfg = open("config/cvs2.yaml").read()
    for k, v in (("target_path", f"{root}/disc/SLUS_202.46"), ("base_path", "."),
                 ("symbol_addrs_path", f"[{root}/config/symbol_addrs.txt]")):
        cfg, n = re.subn(rf"^  {k}: .*$", lambda _: f"  {k}: {v}", cfg, count=1, flags=re.M)
        if n != 1:
            raise RuntimeError(f"full_asm: option {k} not found in config/cvs2.yaml")
    with open(os.path.join(tmp, "cvs2.yaml"), "w") as f:
        f.write(cfg)
    r = subprocess.run([sys.executable, "-m", "splat", "split", "cvs2.yaml"], cwd=tmp, env=_splat_env(),
                       stdin=subprocess.DEVNULL, capture_output=True, text=True)
    if r.returncode or not os.path.isdir(os.path.join(tmp, "asm/nonmatchings")):
        raise RuntimeError(f"full_asm: splat failed ({r.returncode}): {r.stderr.strip()[-400:]}")
    with open(os.path.join(tmp, "KEY"), "w") as f:
        f.write(key)
    shutil.rmtree(FULL_ASM, ignore_errors=True)
    os.replace(tmp, FULL_ASM)
    return out


def asm_glob(pat):
    """sorted .s paths under full_asm() for a <tu-glob>/<file-glob> pattern."""
    return sorted(glob.glob(os.path.join(full_asm(), pat)))


STORES = ("sb", "sh", "sw", "sd", "sq", "swc1", "sdc1")


# A value is a frozenset of (const, m) pairs = const + m * str: e.g. {(6, 1), (9, 1)} = str+6 | str+9.
UNK = None


def _combine(x, y):
    if x is UNK or y is UNK:
        return UNK
    if any(sa and sb for _, sa in x for _, sb in y):
        return UNK  # str + str: not representable
    # equal sums collapsing in the set are still exact (e.g. {1, 2} + {2, 1})
    return frozenset((a + b, sa + sb) for a, sa in x for b, sb in y)


def _value(op, args, rest, fn_defs, depth):
    if op in ("addiu", "ori") and args[1] == "$zero":
        return frozenset({(int(args[2], 0), 0)})
    if op == "paddub" and args[1:] == ["$zero", "$zero"]:
        return frozenset({(0, 0)})
    if op == "lbu" and args[1].startswith("0x142("):
        return frozenset({(0, 1)})
    if depth > 4:
        return UNK
    if op == "paddub" and args[2] == "$zero":
        return resolve(rest, args[1][1:], fn_defs, depth + 1)
    if op == "addiu":
        return _combine(resolve(rest, args[1][1:], fn_defs, depth + 1), frozenset({(int(args[2], 0), 0)}))
    if op == "dsra32" and int(args[2], 0) == 24:  # `dsll32 r, x, 24; dsra32 r, r, 24`: (s8) x (D62)
        for k, (op2, a2) in enumerate(rest):
            a2s = [x.strip() for x in a2.split(",")]
            if a2s and a2s[0] == args[1] and op2 not in STORES:
                if op2 == "dsll32" and int(a2s[2], 0) == 24:
                    return resolve(rest[k + 1:], a2s[1][1:], fn_defs, depth + 1)
                break
        return UNK
    if op == "andi" and int(args[2], 0) == 0xFF:  # byte mask: animation numbers and str are bytes (D62)
        v = resolve(rest, args[1][1:], fn_defs, depth + 1)
        return UNK if v is UNK or any(not 0 <= c + 2 * m < 0x100 for c, m in v) else v
    if op == "sll":
        v = resolve(rest, args[1][1:], fn_defs, depth + 1)
        sh = int(args[2], 0)
        return UNK if v is UNK else frozenset({(c << sh, m << sh) for c, m in v})
    if op == "addu":
        return _combine(*(resolve(rest, r[1:], fn_defs, depth + 1) for r in args[1:3]))
    if op in ("movn", "movz"):  # rd = rs if cond else rd: either value
        a, b = resolve(rest, args[1][1:], fn_defs, depth + 1), resolve(rest, args[0][1:], fn_defs, depth + 1)
        return UNK if a is UNK or b is UNK else a | b
    if op in ("lb", "lbu", "lh", "lhu") and _FIELD_TU and (m := SCRATCH.match(args[1])):
        return _scratch_values(int(m.group(1), 16))  # every store in the TU, not only this function's
    if op in ("lb", "lbu", "lh", "lhu") and fn_defs and re.match(r"0x[0-9A-F]+\(\$s", args[1]):
        # PLW field written earlier in the same function: union of the stored values
        # (straight-line backwards from each store; ignores which store reaches the load)
        st = {"lb": "sb", "lbu": "sb", "lh": "sh", "lhu": "sh"}[op]
        vals = set()
        for k, (op2, a2) in enumerate(fn_defs):
            a2s = [x.strip() for x in a2.split(",")]
            if op2 == st and len(a2s) == 2 and a2s[1] == args[1]:
                v = frozenset({(0, 0)}) if a2s[0] == "$zero" else \
                    resolve(fn_defs[k - 1::-1] if k else [], a2s[0][1:], fn_defs, depth + 1)
                if v is UNK:
                    return UNK
                vals |= v
        return frozenset(vals) or UNK
    return UNK


# PLW 0x3C0-0x3D7 is per-character scratch (docs/chardata.md R99): only the character's own plNN
# TU writes it, so a load from it is the union of every value the TU stores there (field_values).
# Set while calls() resolves a TU's sites (D62); other PLW fields are written by shared code too.
SCRATCH = re.compile(r"(0x3[CD][0-9A-F])\(\$(?:s\d|a0)\)$")
_FIELD_TU = None
_FIELD_FN = None  # function calls() is resolving: its incoming arguments come from arg_values
_FIELD_BUSY = set()


def _incoming(reg):
    """Incoming argument reg of the function calls() is resolving, from its callers (which resolve in
    their own context, not the callee's)."""
    global _FIELD_FN
    fn, _FIELD_FN = _FIELD_FN, None
    try:
        return arg_values(fn, reg)
    finally:
        _FIELD_FN = fn


def _scratch_values(off):
    if not 0x3C0 <= off <= 0x3D7 or (_FIELD_TU, off) in _FIELD_BUSY:
        return UNK
    _FIELD_BUSY.add((_FIELD_TU, off))
    try:
        return field_values(_FIELD_TU, f"{off:#X}".replace("0X", "0x"))
    finally:
        _FIELD_BUSY.discard((_FIELD_TU, off))


def resolve(insns, reg, fn_defs=(), depth=0):
    """insns: the block before the use, nearest first. Falls back to every definition of a
    callee-saved $s register in the function (fn_defs: (op, args) list) when the block has none."""
    for k, (op, a) in enumerate(insns):
        args = [x.strip() for x in a.split(",")]
        if args and args[0] == "$" + reg and op not in STORES:
            return _value(op, args, insns[k + 1:], fn_defs, depth)
    if reg.startswith("s") and fn_defs:
        vals = set()
        for op, a in fn_defs:
            args = [x.strip() for x in a.split(",")]
            if args and args[0] == "$" + reg and op not in STORES + ("lq",):
                v = _value(op, args, (), (), depth + 1)
                if v is UNK:
                    return UNK
                vals |= v
        return frozenset(vals) or UNK
    return UNK


def fmt(v):
    if v is UNK:
        return "?"
    def one(c, m):
        t = "str" if m == 1 else f"{m}*str" if m else ""
        return f"{t}+{c}" if t and c else (t or str(c))
    parts = sorted(one(c, m) for c, m in v)
    return "|".join(parts)


def values(v):
    """Concrete animation numbers: str expands to +0/+1/+2 (L/M/H)."""
    if v is UNK:
        return []
    return sorted({(c + m * j, "LMH"[j] if m else "") for c, m in v for j in (range(3) if m else [0])})


def resolve_at(seq, i, reg, defs, depth=0, seen=None):
    v = _resolve_paths(seq, i, reg, defs, depth, seen)
    if v is UNK and depth <= 1 and re.fullmatch(r"s\d", reg):  # 1: a copy `a2 = sN` followed
        v = _sreg_union(seq, i, reg, defs)
    return v


def _sreg_union(seq, i, reg, defs):
    """Callee-saved $sN: the union of its definitions in the function, each resolved where it
    stands, when all of them come before the use (none later that a loop could bring back; the
    epilogue's lq restore aside). The function's value is one of them (D62: pl0e_sp020
    `addiu $s0, $v1, 6` in the entry block, used after several labels)."""
    hits = [k for k, (op, a) in enumerate(seq) if op != "LABEL" and op not in STORES + ("sq", "lq")
            and a.split(",")[0].strip() == "$" + reg]
    if not hits or any(k > i + 1 for k in hits):
        return UNK
    vals = set()
    for k in hits:
        if k >= i:
            return UNK  # defined in the call's own delay slot: the path walk had the only answer
        w = _resolve_paths(seq, k + 1, reg, defs, 1, None)
        if w is UNK:
            return UNK
        vals |= w
    return frozenset(vals)


def _resolve_paths(seq, i, reg, defs, depth=0, seen=None):
    """Value of reg just before seq[i] executes (i = a jal: its delay slot counts), following
    every path into the block: fall-through and branches to its label (with their delay slot;
    for branch-likely the delay slot runs only on the taken path)."""
    seen = set() if seen is None else seen
    if i in seen or depth > 6:
        return UNK
    seen.add(i)
    pre = [seq[i + 1]] if seq[i][0] == "jal" else []
    j = i - 1
    while j >= 0:
        op, a = seq[j]
        if op == "LABEL":
            break
        if op == "jal" and reg.startswith("s"):  # callee-saved: survives the call
            j -= 1
            continue
        if op in STOP:
            j = -2
            break
        if op.startswith("b") and op not in ("break",):
            # branch-likely: its delay slot is annulled on this (fall-through) path
            if op.endswith("l") and op not in ("bal", "bgezal", "bltzal") and pre and j + 1 < i and pre[-1] == seq[j + 1]:
                pre.pop()
            break
        pre.append((op, a))
        j -= 1
    v = resolve(pre, reg, defs, 0)
    if v is not UNK:
        return v
    # in-block plain copy (reg = src) with src not redefined earlier in the block: follow src
    for k, (op, a) in enumerate(pre):
        args = [x.strip() for x in a.split(",")]
        if args and args[0] == "$" + reg and op not in STORES:
            if op in ("paddub", "addu", "or", "daddu") and len(args) == 3 and args[2] == "$zero" \
                    and args[1] not in ("$zero", "$" + reg) \
                    and not any(x[1].split(",")[0].strip() == args[1] and x[0] not in STORES for x in pre[:k]):
                # src redefined only before the copy (earlier in the block) is the value resolve_at finds
                # from i too, e.g. `movn $s0, $v0, $v1` in a jal delay slot, then `a2 = s0` (D62)
                return resolve_at(seq, i, args[1][1:], defs, depth + 1, set(seen) - {i})
            if op == "andi" and len(args) == 3 and int(args[2], 0) == 0xFF and args[1] != "$zero":
                at = _pre_pos(seq, i, k)  # byte mask, often in place (`andi $v0, $v0, 0xFF`; D62)
                if at is not None and seq[at] == pre[k]:
                    v = resolve_at(seq, at, args[1][1:], defs, depth + 1, set(seen))
                    return UNK if v is UNK or any(not 0 <= c + 2 * m < 0x100 for c, m in v) else v
            if op == "dsra32" and args[1] == "$" + reg and int(args[2], 0) == 24 and k + 1 < len(pre):
                op2, a2 = pre[k + 1]  # (s8) src: `dsll32 reg, src, 24; dsra32 reg, reg, 24` (D62)
                a2s = [x.strip() for x in a2.split(",")]
                if op2 == "dsll32" and a2s[0] == "$" + reg and int(a2s[2], 0) == 24 and a2s[1] != "$zero":
                    # src's value where the dsll32 stands (pre[m] is seq[i - m] after a jal's delay slot
                    # pre[0], else seq[i - 1 - m]): later code may reuse src, e.g. a1 = kind for pl_char_set
                    at = _pre_pos(seq, i, k + 1)
                    if at is not None and seq[at] == pre[k + 1]:
                        return resolve_at(seq, at, a2s[1][1:], defs, depth + 1, set(seen))
            if op == "addiu" and len(args) == 3 and args[1] not in ("$zero", "$" + reg) \
                    and not any(x[1].split(",")[0].strip() == args[1] and x[0] not in STORES for x in pre[:k]):
                # reg = src + K with src from the predecessor blocks (D62: pl16_sp10 `addiu $a2, $v0, 3`
                # after a label every path reaches with v0 = lbu 0x142)
                v = resolve_at(seq, i, args[1][1:], defs, depth + 1, set(seen) - {i})
                return UNK if v is UNK else _combine(v, frozenset({(int(args[2], 0), 0)}))
            break
    if any(x[1].split(",")[0].strip() == "$" + reg and x[0] not in STORES for x in pre):
        return UNK  # defined in-block but not resolvable
    if j >= 0 and seq[j][0] != "LABEL" and seq[j][0] not in ("b", "j", "bal") and not seq[j][1].startswith("$zero, $zero"):
        # block entered by falling through a conditional branch (its delay slot is in pre, or
        # dropped above for branch-likely)
        return resolve_at(seq, j, reg, defs, depth + 1, seen)
    if j == -1 and reg in ("a1", "a2", "a3") and _FIELD_FN:
        # walked back to the function's entry with an argument register still undefined: the value its
        # callers pass (D62: pl2f_sp3_exit(wk, n) sets 2/(n + 0x16))
        return _incoming(reg)
    if j < 0 or seq[j][0] != "LABEL":
        return resolve(pre, reg, defs) if reg.startswith("s") else UNK
    label = seq[j][1]
    vals = set()
    # fall-through into the label (unless the previous instruction pair is an unconditional jump)
    k = j - 1
    if k >= 1 and not _dead_before(seq, j):
        # a copy, as for the branches below: paths that meet again are not a loop (D62: pl2f_sp82)
        v = resolve_at(seq, j, reg, defs, depth + 1, set(seen))
        if v is UNK:
            return UNK
        vals |= v
    for b, (op, a) in enumerate(seq):
        if op.startswith("b") and a.split(",")[-1].strip() == label:
            dop, da = seq[b + 1]
            dv = resolve([(dop, da)], reg, (), 0)
            das = [x.strip() for x in da.split(",")]
            if dop in ("movn", "movz") and das[0] == "$" + reg:
                src = frozenset({(0, 0)}) if das[1] == "$zero" else resolve_at(seq, b, das[1][1:], defs, depth + 1, set(seen))
                old = resolve_at(seq, b, reg, defs, depth + 1, set(seen))
                dv = UNK if src is UNK or old is UNK else src | old
                if dv is UNK:
                    return UNK
                vals |= dv
                continue
            if dv is UNK:
                if da.split(",")[0].strip() == "$" + reg and dop not in STORES:
                    return UNK
                dv = resolve_at(seq, b, reg, defs, depth + 1, set(seen))
            if dv is UNK and reg.startswith("s") and not any(
                    x[1].split(",")[0].strip() == "$" + reg and x[0] not in STORES + ("sq",) for x in seq[:b] if x[0] != "LABEL"):
                continue  # reg never set before this branch: impossible path (e.g. switch default)
            if dv is UNK:
                return UNK
            vals |= dv
    return frozenset(vals) if vals else UNK


def _pre_pos(seq, i, m):
    """seq index of resolve_at's pre[m] for a use at seq[i] (pre[0] is a jal's delay slot, then the
    block backwards), or None for the delay slot itself (resolve there as at the jal)."""
    if seq[i][0] == "jal":
        return i if m == 0 else i - m
    return i - 1 - m


def _uncond(ins):
    op, a = ins
    return op in ("b", "j", "jr") or op == "beq" and a.startswith("$zero, $zero")


def _dead_before(seq, j):
    """True if the code just before the label at seq[j] cannot fall through into it: the block
    above starts right after an unconditional branch's delay slot (no label of its own), e.g.
    `b L2; delay; addiu $a2, 0x2F; L1:` (compilers leave such dead copies; Ken pl01_spb0)."""
    k = j - 1
    while k >= 1:
        if seq[k][0] == "LABEL":
            return False
        if _uncond(seq[k - 1]):
            return True  # seq[k] is that branch's delay slot
        if seq[k][0].startswith("b") or seq[k][0] in ("j", "jr", "jal", "jalr"):
            return False  # a conditional branch or call: its fall-through reaches the label
        k -= 1
    return False


def calls(pat):
    global _FIELD_TU, _FIELD_FN
    for path in asm_glob(f"{pat}/*.s"):
        seq = _seq(path)
        tu, fn = path.split("/")[-2], path.split("/")[-1][:-2]
        out = []
        _FIELD_TU, _FIELD_FN = tu, fn  # scratch-field loads and incoming arguments (D62)
        try:
            for i, (op, a) in enumerate(seq[:-1]):
                if op != "jal":
                    continue
                callee = a.strip()
                defs = [x for x in seq[:i + 2] if x[0] != "LABEL"]  # for $s regs set in other blocks
                if callee == "pl_char_set":
                    out.append((tu, fn, resolve_at(seq, i, "a1", defs), resolve_at(seq, i, "a2", defs)))
                elif callee == "pl_atck_nml":  # pl_char_set(wk, 3, no)
                    out.append((tu, fn, frozenset({(3, 0)}), resolve_at(seq, i, "a1", defs)))
        finally:
            _FIELD_TU = _FIELD_FN = None
        yield from out


LOADS = {"lb": "b", "lbu": "B", "lh": "h", "lhu": "H", "lw": "i"}


@functools.lru_cache(None)
def _bin(path):
    return open(path, "rb").read()


@functools.lru_cache(None)
def _lo_refs(path):
    return list(dict.fromkeys(re.findall(r"%lo\((\w+)\)", open(path).read())))


@functools.lru_cache(None)
def _syms():
    return {name: (address, size) for name, address, size in iter_symbols()
            if size is not None}


def elf_offset(d, addr):
    """File offset of vaddr addr in ELF bytes d (first program header: the one load segment)."""
    import struct
    phoff, = struct.unpack_from("<I", d, 0x1C)
    off, va = struct.unpack_from("<II", d, phoff + 4)
    return addr - va + off


def _load_table(seq, at, reach=10):
    """Table symbol a load's base register is computed from (`addiu r, $gp, %gp_rel(T)` or a
    %hi/%lo pair, then addu with an index) within `reach` instructions before seq[at], else None."""
    m = re.search(r"\((\$\w+)\)$", seq[at][1].strip())
    if not m:
        return None
    regs = {m.group(1)}
    for k in range(at - 1, max(-1, at - 1 - reach), -1):
        op, a = seq[k]
        args = [x.strip() for x in a.split(",")]
        if not args or args[0] not in regs or op in STORES or op.startswith("b") or op in STOP:
            continue
        t = re.search(r"%(?:gp_rel|lo)\((\w+)\)", a)
        if t:
            return t.group(1)
        regs.discard(args[0])
        regs |= {x for x in args[1:] if x.startswith("$") and x not in ("$zero", "$gp")}
        if not regs:
            return None
    return None


def table_calls(pat, elf="disc/SLUS_202.46", target="pl_char_set", reg0="$a2", kind_reg="a1"):
    """Fallback for pl_char_set calls whose `no` is unresolved: follow a2 back through register
    moves to its load (lb/lbu/lh/lhu/lw), and read every %lo() table the function references
    at that width. Yields (tu, fn, kind, values, table). Over-approximates (whole table)."""
    import struct
    syms = _syms()
    d = _bin(elf)
    for path in asm_glob(f"{pat}/*.s"):
        tbls = [t for t in _lo_refs(path) if t in syms]
        if not tbls:
            continue
        seq = [x for x in _seq(path) if x[0] != "LABEL"]
        for i, (op, a) in enumerate(seq[:-1]):
            if op not in ("jal", "j") or a.strip() not in ((target,) if isinstance(target, str) else target):
                continue
            reg, width, tried_field, load_at = reg0, None, False, None
            for at, (op2, a2) in [(i + 1, seq[i + 1])] + [(k, seq[k]) for k in range(i - 1, -1, -1)]:
                args = [x.strip() for x in a2.split(",")]
                if not args or args[0] != reg or op2 in STORES or op2.startswith("b") or op2 in STOP:
                    continue
                if op2 in ("paddub", "addu", "or", "daddu") and len(args) == 3 and args[2] == "$zero":
                    reg = args[1]
                    continue
                if op2 in LOADS and re.match(r"0x[0-9A-F]+\(\$(a0|s\d)\)$", args[1]) and not tried_field:
                    # loaded back from an object field: continue from the matching store
                    st = [x for x in seq[:i] if x[0] in ("sb", "sh", "sw") and x[1].split(",")[-1].strip() == args[1]]
                    if st:
                        reg, tried_field = st[-1][1].split(",")[0].strip(), True
                        k = seq.index(st[-1])
                        walk = list(reversed(seq[:k]))
                        for op3, a3 in walk:
                            a3s = [x.strip() for x in a3.split(",")]
                            if a3s and a3s[0] == reg and op3 not in STORES and not op3.startswith("b") and op3 not in STOP:
                                width = LOADS.get(op3)
                                break
                        break
                width, load_at = LOADS.get(op2), at
                break
            if not width:
                continue
            site_tbls = tbls
            own = load_at is not None and _load_table(seq, load_at)
            if own and own in syms:
                site_tbls = [own]  # the table the load's address is built from (D62: %gp_rel(dead_chr_t))
            kind = resolve_at(seq, i, kind_reg, [x for x in seq[:i + 2]]) if kind_reg else None
            n = struct.calcsize(width)
            for t in site_tbls:
                addr, size = syms[t]
                vals = {struct.unpack_from("<" + width, d, elf_offset(d, addr) + k)[0] for k in range(0, size - n + 1, n)}
                yield path.split("/")[-2], path.split("/")[-1][:-2], kind, vals, t


# Projectile / effect animation lists: anim file header slot (byte offset) 0x8 = projectiles
# (shell_char_set(shell, anim + hdr[2], no)), 0xC = effects (ef_char_set(ef, anim + hdr[3], no)).
# Per-character wrappers plsNN_char_set / pshlNN_char_set(wk, no) do the header lookup.
LIST_FNS = {"shell_char_set": ("a2", None), "ef_char_set": ("a2", None)}


def _owner(tu):
    """pshlNN / plsNN TU -> character id NN (None for shared code)."""
    m = re.match(r"(?:pshl|pls|efct|pet|smoke|free)([0-9a-f]{2})$|(?:pshl|pls)([0-9a-f]{2})", tu)
    return int(m.group(1) or m.group(2), 16) if m else None


_SEQ = {}


def _seq(path):
    if path not in _SEQ:
        seq = []
        for l in open(path):
            if l.strip().startswith(".L"):
                seq.append(("LABEL", l.strip().rstrip(":")))
            elif m := INS.match(l):
                seq.append((m.group(1), m.group(2)))
        _SEQ[path] = seq
    return _SEQ[path]


_CALLERS = None


def _callers(fn):
    """[(path, index of the jal)] for every call to fn in the whole asm tree (cached index)."""
    global _CALLERS
    if _CALLERS is None:
        _CALLERS = {}
        for path in asm_glob("*/*.s"):
            for l in open(path):
                if "jal " in l:
                    m = INS.match(l)
                    if m and m.group(1) == "jal":
                        _CALLERS.setdefault(m.group(2).strip(), set()).add(path)
    out = []
    for path in sorted(_CALLERS.get(fn, ())):
        seq = _seq(path)
        out += [(path, i) for i, (op, a) in enumerate(seq[:-1]) if op == "jal" and a.strip() == fn]
    return out


def _param(seq, reg, upto):
    """If reg holds an incoming argument ($a1..$a3) at seq[upto], return that arg name."""
    if reg in ("a1", "a2", "a3") and not any(
            [x.strip() for x in a.split(",")][0] == "$" + reg for op, a in seq[:upto] if op not in STORES and op != "LABEL" and not op.startswith("b")):
        return reg
    for op, a in seq[:upto]:
        args = [x.strip() for x in a.split(",")]
        if op == "paddub" and args[0] == "$" + reg and args[2] == "$zero" and args[1] in ("$a1", "$a2", "$a3"):
            return args[1][1:]
    return None


def arg_values(fn, arg, depth=0):
    """Union of the values every caller passes in arg ($a1..$a3) to fn; follows callers that
    just forward their own argument (depth 2)."""
    vals = set()
    calls = _callers(fn)
    if not calls or depth > 2:
        return UNK
    for path, i in calls:
        seq = _seq(path)
        defs = [x for x in seq[:i + 2] if x[0] != "LABEL"]
        v = resolve_at(seq, i, arg, defs)
        if v is UNK:
            p = _param(seq, arg, i)
            v = arg_values(path.split("/")[-1][:-2], p, depth + 1) if p else UNK
        if v is UNK:
            return UNK
        vals |= v
    return frozenset(vals)


def _is_branch(op):
    return op in ("j", "jr", "jal", "jalr") or op.startswith("b") and op != "break"


def field_values(tu, off):
    """Values stored to object field +off (sb/sh) anywhere in TU tu: constants, or arguments of
    the storing function resolved at its callers."""
    vals = set()
    for path in asm_glob(f"{tu}/*.s"):
        seq = _seq(path)
        for i, (op, a) in enumerate(seq):
            args = [x.strip() for x in a.split(",")]
            if op in ("sb", "sh") and len(args) == 2 and args[1].startswith(f"{off}(") and not args[1].endswith("($sp)"):
                r = args[0][1:]
                if r == "zero":
                    vals.add((0, 0))
                    continue
                # a store in a branch's delay slot: the value is the one just before the branch (D62)
                at = i - 1 if i and _is_branch(seq[i - 1][0]) else i
                v = resolve_at(seq, at, r, [x for x in seq[:at] if x[0] != "LABEL"])
                if v is UNK:
                    p = _param(seq, r, i)
                    v = arg_values(path.split("/")[-1][:-2], p) if p else UNK
                if v is UNK:
                    return UNK
                vals |= v
    return frozenset(vals) or UNK


def list_calls(pat="*"):
    """Yields (char, tu, fn, slot, no) for projectile/effect animation calls: char from the TU
    name, slot = header byte offset (8 or 0xC), no = resolved value set (UNK if not)."""
    for path in asm_glob(f"{pat}/*.s"):
        tu = path.split("/")[-2]
        ch = _owner(tu)
        if ch is None:
            continue
        seq = _seq(path)
        fn = path.split("/")[-1][:-2]
        for i, (op, a) in enumerate(seq[:-1]):
            if op not in ("jal", "j"):
                continue
            callee = a.strip()
            defs = [x for x in seq[:i + 2] if x[0] != "LABEL"]
            if re.fullmatch(r"(pls|pshl)[0-9a-f]{2}_char_set", callee):
                slot, reg = (0xC if callee.startswith("pls") else 0x8), "a1"
            elif callee in LIST_FNS:
                reg = "a2"
                # header slot: last `lw r, 0x8/0xC(base)` before the call
                slot = 0x8 if callee == "shell_char_set" else 0xC
                found = False
                for k, (op2, a2) in reversed(list(enumerate(defs[:-1]))):
                    mm = re.match(r"\$\w+, (0x8|0xC)\((\$\w+)\)$", a2.strip())
                    if op2 == "lw" and mm:
                        # base must be the animation file: `lw base, 0x14(cd)` shortly before
                        if any(o == "lw" and x.strip() == f"{mm.group(2)}, 0x14(" + x.split("(")[-1].strip()
                               for o, x in defs[max(0, k - 6):k]):
                            slot, found = int(mm.group(1), 16), True
                        break
                if not found and not re.match(r"(pshl|pls)", tu):
                    continue  # shared effect TUs often pass their own data, not a header list
                if fn.endswith("_char_set") and re.match(r"(pls|pshl)[0-9a-f]{2}_char_set$", fn):
                    continue  # the wrapper itself
            else:
                continue
            v = resolve_at(seq, i, reg, defs) if op == "jal" else UNK
            if v is UNK:
                # number read from the object's own field: lb $reg, OFF($obj) -> stores to OFF in the TU
                for op2, a2 in [seq[i + 1]] + list(reversed(defs[:i])):
                    a2s = [x.strip() for x in a2.split(",")]
                    if a2s and a2s[0] == "$" + reg and op2 not in STORES and not op2.startswith("b"):
                        mm = re.match(r"(0x[0-9A-F]+)\(\$(a0|s\d)\)$", a2s[1]) if len(a2s) == 2 else None
                        if op2 in ("lb", "lbu", "lh", "lhu") and mm:
                            v = field_values(tu, mm.group(1))
                        break
            if v is UNK:
                from_tbl = set()
                for t, f2, _, vals, tbl in table_calls(tu, target=callee, reg0="$" + reg, kind_reg=None):
                    if f2 == fn:
                        from_tbl |= {(x, 0) for x in vals if x >= 0}
                v = frozenset(from_tbl) or UNK
            yield ch, tu, fn, slot, v


# PLW+0x206 = held pad bits relative to facing (pl_lever_set copies +0x4F4, swapping bits 2/3
# when +0xA4 is set): 1 up (UNVERIFIED), 2 down, 4 forward, 8 back.
DIRS = {1: "u", 2: "d", 4: "f", 8: "b"}


def command_conditions(path):
    """For a normal-attack handler: {animation number >= 30: (strengths, direction)} from the
    textual structure: the 0x142 (strength) compare chain gives each region's strength, and the
    nearest preceding `lhu x, 0x206(wk)` + `andi x, x, M` in that region gives the direction."""
    seq = _seq(path)
    # strength regions: label -> strength, from branches on the lbu 0x142 value
    regions = {}
    sreg, consts = None, {}
    for k, (op, a) in enumerate(seq):
        args = [x.strip() for x in a.split(",")]
        if op == "lbu" and args[1].startswith("0x142("):
            sreg = args[0]
        elif op in ("addiu",) and args[1] == "$zero":
            consts[args[0]] = int(args[2], 0)
        if sreg and op in ("beq", "beql") and args[0] == sreg and args[1] in consts:
            regions[args[2]] = consts[args[1]]
        elif sreg and op in ("beqz", "beqzl") and args[0] == sreg:
            regions[args[1]] = 0
    out = {}
    cur, mask = None, None
    for k, (op, a) in enumerate(seq):
        args = [x.strip() for x in a.split(",")]
        if op == "LABEL":
            if a in regions:
                cur, mask = regions[a], None
            continue
        if op == "andi" and k >= 1 and len(args) == 3:
            for op0, a0 in seq[max(0, k - 3):k]:
                if op0 in ("lhu", "lh") and a0.split(",")[0].strip() == args[1] and "0x206(" in a0:
                    mask = int(args[2], 0)
        if op == "addiu" and args[1] == "$zero" and int(args[2], 0) >= 30:
            v = int(args[2], 0)
            out.setdefault(v, (set(), set()))
            if cur is not None:
                out[v][0].add(cur)
            if mask:
                out[v][1].add("".join(d for b, d in DIRS.items() if mask & b))
    return out


if __name__ == "__main__":
    for row in calls(sys.argv[1] if len(sys.argv) > 1 else "*"):
        print("\t".join(list(row[:2]) + [fmt(row[2]), fmt(row[3])]))
