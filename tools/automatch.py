#!/usr/bin/env python3
"""Batch matching: m2c draft -> compile with MWCC -> compare (tools/cmpfn.py).

Usage:
  automatch.py try   [--max N] [--tu GLOB] [--limit K] [--learn]   # drafts into try/am/, logs results
  automatch.py apply [--tu GLOB] [--only FILE]                       # put MATCHes into src/, rebuild, verify
  automatch.py retry-changed [--tu GLOB] [--max N] [--recompile|--compile-only] [--dry]
                                                                     # re-score drafts the pipeline now writes differently

`try` writes try/am/<fn>.c and appends "<fn> <tu> <status>" to try/am/results.txt
(status: MATCH, diff=N, compile, m2c). --learn adds PLW fields that m2c could not name
(`wk->unkXYZ`) to include/fields/PLW.txt, typed from the load/store width in the asm, then
regenerates include/plw.h (gen_struct asserts every offset) and retries once.
`apply` replaces each matched INCLUDE_ASM with its C, adds missing prototypes/externs to the
top of the TU, runs `ninja`, and reverts the TU if the build is not byte-identical.
Everything under try/ is scratch (gitignored)."""
import argparse, json, os, re, shlex, signal, subprocess, sys, time
import xplat
from match_results import record_result, read_lines as read_register
import scratch_runs
from match_gate_fix import capture_uninit_v0
from automatch_variants import candidates as variant_candidates
from automatch_variants import (
    _balanced,
    default_last,
    compound,
    drop_self_casts,
    scaled_loads,
    typed_extern,
    chained_store,
    add_wk_arg,
    tbl_wk_arg,
    sink_store,
    plw_byte_off,
    global_view,
    u8_tbl_word,
    cast_deref,
    goto_return,
    default_else,
    default_else_block,
    pair_variants,
    drop_tu_protos,
    _split_top,
    if_ternary,
    ternary_if,
    hoist_ptr,
    ge_gt,
    goto_tail,
    sink_after_else,
    drop_dup_ret,
    pair_table,
    rec_table,
    fp_protos,
    goto_store_sink,
    goto_dup_stmt,
    flip_cmp,
    assign_in_if,
    neg_const,
    gt_m1,
    plw_params,
    sdiv_pow2,
    _brace_end,
    ne_chain_case,
    u8_dec,
    u8_view,
    const_args,
    dup_return,
    guard_switch,
    switch_break,
    ne_chain_switch,
    const_store_view,
    narrow_shift,
    hoist_array_ptr,
    field_alias,
    _switch_label_groups,
    _switch_label_key,
    switch_sort_variants,
    ternary_flip_variants,
)
from pathlib import Path
from atomic_write import write_atomic

PY = ".venv/bin/python"
OUT = "try/am"
WORK = OUT  # per-process scratch (ctx/m2c inputs); try workers get their own
HDR = '#include "common.h"\n#include "plw.h"\n'
M2C_INC = '#include "m2c.h"\n'
# Byte size of each scalar type; each caller takes the subset it accepts (TD-010).
TYPE_SIZE = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "s64": 8, "u64": 8}


_TYPED_EXTERNS = None


def harvested_externs(code):
    """Generate a scored variant using unique typed declarations in source TUs."""
    global _TYPED_EXTERNS
    if _TYPED_EXTERNS is None:
        _TYPED_EXTERNS = []
        for path in sorted((Path(__file__).resolve().parent.parent / 'src').glob('*.c')):
            _TYPED_EXTERNS.extend(re.findall(r'(?m)^extern (?:(?:s8|u8|s16|u16|s32|u32|f32) \w+\[(?:\d+|0x[\da-fA-F]+)?\]|struct \{ [^{}\n]+ \} \w+\[\]);$', path.read_text(errors='replace')))
    return typed_extern(code, _TYPED_EXTERNS)


def type_sizes(*types):
    return {t: TYPE_SIZE[t] for t in types}


WIDTH = {"lb": "s8", "lbu": "u8", "sb": "s8", "lh": "s16", "lhu": "u16", "sh": "s16", "lw": "s32", "sw": "s32"}
PLW_TUS = re.compile(r"^(pl[0-9a-f]{2}|pl_|dm|nage|em_|pshl|pls|efct|pet|smoke|free14|move_|bat|win|check)")


def sh(cmd, timeout=600):
    """Run a shell command; on timeout kill its whole process group (wibo/MWCC children
    included) and return a failed result, so a hang reads as a compile/build failure."""
    p = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                         stdin=subprocess.DEVNULL, **xplat.group_kwargs())
    try:
        out, err = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        xplat.killpg(p.pid, xplat.SIGKILL)
        out, err = p.communicate()
        return subprocess.CompletedProcess(cmd, -xplat.SIGKILL, out, err + f"\ntimeout after {timeout}s")
    return subprocess.CompletedProcess(cmd, p.returncode, out, err)


def typedef_names(s):
    """Names declared by every `typedef` in C source s: brace-aware (indented or same-line
    `} Foo;`, nested structs), `typedef struct Tag Foo;`, and function pointers `(*Foo)(...)`."""
    s = re.sub(r"/\*.*?\*/|//[^\n]*", " ", s, flags=re.S)
    names = set()
    for m in re.finditer(r"\btypedef\b", s):
        i, depth = m.end(), 0
        while i < len(s) and (depth or s[i] != ";"):
            depth += {"{": 1, "}": -1}.get(s[i], 0)
            i += 1
        decl = re.sub(r"\{.*\}", " ", s[m.end():i], flags=re.S)  # drop the body
        for part in decl.split(","):  # typedef struct {...} A, *PA;
            n = re.search(r"\(\s*\*\s*(\w+)\s*\)", part) or re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", part)
            if n:
                names.add(n.group(1))
    return names


def strip_asm(declaration):
    """MWCC's asm function qualifier is not C: m2c's context parser rejects the whole context on it. It can follow
    the storage class (`static asm void f(void);`, src/cs_2DACE0.c since 60dbdda2)."""
    return re.sub(r'^((?:static|extern)\s+)?asm\s+', r'\1', declaration)


def prototypes(tu=None):
    """name -> declaration, from target src/<tu>.c, all src/*.c and include/*.h."""
    decl = {}
    files = [f"src/{f}" for f in sorted(os.listdir("src")) if f.endswith(".c")]
    # TU-local typedefs (camera_1459C0.c ScrollWorkCam) are not in the shared context:
    # a decl using one makes m2c reject the whole context, so every draft fails as `m2c`
    local = set()
    for f in files:
        if tu and f == f"src/{tu}.c":
            continue
        local |= typedef_names(open(f).read())
    hdrs = "".join(open(f"include/{h}").read() for h in os.listdir("include") if h.endswith(".h"))
    local -= typedef_names(hdrs)
    # struct/union/enum tags defined only in a TU (st00.c `struct stage_v3 {`): m2c rejects a decl using one
    tag = re.compile(r"\b(?:struct|union|enum)\s+(\w+)\s*\{")
    tags = {t for f in files if not (tu and f == f"src/{tu}.c") for t in tag.findall(open(f).read())}
    tags -= set(tag.findall(hdrs))
    alts = [rf"\b(?:{'|'.join(sorted(local))})\b"] if local else []
    alts += [rf"\b(?:struct|union|enum)\s+(?:{'|'.join(sorted(tags))})\b"] if tags else []
    loc = re.compile("|".join(alts)) if alts else None

    # Target TU declarations & static helpers first (if tu provided)
    if tu and os.path.isfile(f"src/{tu}.c"):
        s = open(f"src/{tu}.c").read()
        for m in re.finditer(r"^((?:static\s+|extern\s+)?(?:const\s+)?[\w*]+[\s*]+(\w+)\s*\([^;{}]*\))\s*\{", s, re.M):
            sig, name = m.group(1), m.group(2)
            if name not in ('if', 'while', 'for', 'switch'):
                decl[name] = sig.strip() + ';'
        for m in list(re.finditer(r"^(?:extern )?[A-Za-z_][\w ]*?[\s*]+(\w+)\(([^;{}]*)\);", s, re.M)) + \
                 list(re.finditer(r"^extern (?:struct \{[^{}]*\} )?[^;({]*?(\w+)(\[[^\]]*\])*;", s, re.M)):
            declaration = strip_asm(m.group(0))
            decl[m.group(1)] = declaration

    # Harvest from all source files: matched definitions and extern declarations
    for f in files:
        s = open(f).read()
        for m in re.finditer(r"^((?:extern\s+)?(?:const\s+)?[\w*]+[\s*]+(\w+)\s*\([^;{}]*\))\s*\{", s, re.M):
            sig, name = m.group(1), m.group(2)
            if name not in ('if', 'while', 'for', 'switch') and name not in decl:
                if not (loc and loc.search(sig)):
                    decl[name] = sig.strip() + ';'
        for m in list(re.finditer(r"^(?:extern )?[A-Za-z_][\w ]*?[\s*]+(\w+)\(([^;{}]*)\);", s, re.M)) + \
                 list(re.finditer(r"^extern (?:struct \{[^{}]*\} )?[^;({]*?(\w+)(\[[^\]]*\])*;", s, re.M)):
            if loc and loc.search(m.group(0)):
                continue
            # MWCC's asm function qualifier is not part of the C declaration m2c parses.
            declaration = strip_asm(m.group(0))
            decl.setdefault(m.group(1), declaration)
    return decl


def passthrough_protos(decl, fn, asm_text):
    """Prototypes for the 'pass-through' variant: each unknown callee gets as many void* params
    as the highest $aN written before its call; fn gets the lower $aN it never writes."""
    ins = [(m.group(1), m.group(2)) for m in re.finditer(r"/\*.*?\*/\s+(\S+)\s*(.*)", asm_text)]
    written, need, out = set(), 0, []
    for op, a in ins:
        args = [x.strip() for x in a.split(",")]
        if op in ("jal", "j") and not args[0].startswith(".L"):
            continue
        if args and re.fullmatch(r"\$a[0-3]", args[0]) and not op.startswith(("s", "b")):
            written.add(int(args[0][2]))
    for k, (op, a) in enumerate(ins):
        c = a.strip()
        # a draft-made prototype (M2C_UNK types) can be short of params when the caller passes
        # its own $a0 through untouched (m2c drops it): treat it as unknown when $aN says so
        weak = c in decl and "M2C_UNK" in decl[c] and "(" in decl[c]
        if op in ("jal", "j") and not c.startswith(".L") and (c not in decl or weak) and c != fn:
            seen = {int(x[2]) for op2, a2 in ins[:k + 2] for x in [a2.split(",")[0].strip()]
                    if re.fullmatch(r"\$a[0-3]", x) and not op2.startswith(("s", "b", "j"))}
            n = max(seen | {-1}) + 1
            n = max(n, max((i + 1 for i in range(4) if i not in written and i < n), default=0))
            if weak:
                inner = decl[c].split("(", 1)[1].rsplit(")", 1)[0].strip()
                if n <= (0 if inner in ("", "void") else inner.count(",") + 1):
                    continue
            out.append(f"void {c}({', '.join(['s32'] * n) or 'void'});")  # s32: no void* arithmetic
            need = max(need, n)
    params = [i for i in range(need) if i not in written]
    if params and params == list(range(len(params))) and fn not in decl:
        out.append(f"void {fn}({', '.join(f's32 a{i}' for i in params)});")
    return "\n".join(dict.fromkeys(out))


def returns_value(asm_text):
    """$v0/$f0 written in the `jr $ra` delay slot or just before it: the function returns a value."""
    ins = [l.split("*/", 1)[1].strip() for l in asm_text.splitlines() if "*/" in l and l.split("*/", 1)[1].strip()]
    for i, l in enumerate(ins):
        if re.match(r"jr\s+\$ra\b", l):
            if any(re.match(r"[a-z.0-9]+\s+\$(v0|f0),", ins[k]) for k in range(max(i - 1, 0), min(i + 2, len(ins))) if k != i):
                return True
    return False


def context(decl, fn, plw_arg, tu_fns=(), extra="", ret=False):
    # keep fn's own declaration when the source already has one (its real signature); an
    # extra variant line for fn would then conflict, so drop those
    if fn in decl and "(" not in decl[fn]:
        # R207: the TU declares fn as data (`extern u8 fn[];`, address taken while fn was asm): m2c then fails with
        # "fn_type is known to be a function"; decompile it as if undeclared
        decl = {k: v for k, v in decl.items() if k != fn}
    if fn in decl:
        extra = "\n".join(l for l in extra.splitlines() if not re.search(rf"\b{fn}\(", l))
    body = HDR + M2C_INC + "\n".join(decl.values()) + "\n" + extra
    if plw_arg:
        # this function and the TU's other undeclared functions: guess `void f(PLW *wk)` so m2c
        # passes wk explicitly (cmpfn rejects the guess if it changes codegen)
        body += "".join(f"\nvoid {f}(PLW *wk);" for f in dict.fromkeys([fn, *tu_fns])
                    if f not in decl and not (f == fn and ret))
    write_atomic(f"{WORK}/ctx_in.c", body + "\n")
    r = sh(f"clang -E -P -Iinclude {shlex.quote(WORK + '/ctx_in.c')} -o {shlex.quote(WORK + '/ctx.h')}")
    return r.returncode == 0


_DATA = {}


def _data_blocks(path):
    """asm/data file -> {symbol: [entry comments]} (fix_jtbl.py keeps each entry's `/* .Lxxx */`)."""
    if path not in _DATA:
        t = open(path).read() if os.path.exists(path) else ""
        _DATA[path] = {m.group(1): re.findall(r"\.word 0x[0-9A-Fa-f]+ /\* (\.L\w+) \*/", m.group(2))
                       for m in re.finditer(r"^dlabel (\w+)\n(.*?)^enddlabel \1$", t, re.M | re.S)}
    return _DATA[path]


def jtables(asm, text):
    """Switch jump tables this function reads (`jr $reg` to its own jlabels):
    [(section, symbol, [labels])] from the TU's asm/data. Empty for fn-pointer tables."""
    if not re.search(r"^\s*jlabel\s", text, re.M):
        return []
    labels = set(re.findall(r"jlabel\s+(\.L\w+)", text)) | set(re.findall(r"^\s*(\.L\w+):", text, re.M))
    d = os.path.basename(os.path.dirname(asm))
    out = []
    for sym in dict.fromkeys(re.findall(r"%hi\((\w+)\)", text)):
        for sec in ("rodata", "data"):
            w = _data_blocks(f"asm/data/{d}.{sec}.s").get(sym)
            if w and set(w) <= labels:
                out.append((sec, sym, w))
                break
    return out


F32_MEM = re.compile(r"(\s+/\*.*?\*/\s+)(lwc1|swc1)\s+\$f(\d+),\s*[^(]*\((\$\w+)\)\s*$")


def split_f64_pairs(lines):
    """R206: m2c's Mips1DoubleLoadStorePattern folds two adjacent lwc1/swc1 of an even/odd FPR pair off one base
    register into one ldc1/sdc1 (it skips this only for its mipsee target; we run mipsel-gcc). The EE FPU is
    single precision, so the pair is two f32 fields, and the second register then reads as m2c's
    `(second half of f64)` placeholder (adj_model_002: lwc1 $f1, 0x8 / lwc1 $f0, 0xC). A nop between the two
    keeps them apart; m2c emits nothing for it."""
    out = []
    for l in lines:
        a, b = (F32_MEM.match(out[-1]) if out else None), F32_MEM.match(l)
        if a and b and a.group(2) == b.group(2) and a.group(4) == b.group(4) and int(a.group(3)) ^ 1 == int(b.group(3)):
            out.append(f"{b.group(1)}nop")
        out.append(l)
    return out


def m2c_asm(asm):
    """Copy of the splat .s for m2c: tail calls `j func` (+ delay slot) become
    `<delay>; jal func; nop; jr $ra; nop`, which m2c decompiles as a call + return.
    Switch jump tables are appended as rodata with their `.L` targets, so m2c emits a `switch`."""
    text = open(asm).read()
    tables = jtables(asm, text)
    out, lines = [], text.splitlines()
    k = 0
    while k < len(lines):
        l = lines[k]
        mr = re.match(r"(\s+/\*.*?\*/\s+)jr\s+(\$(?!ra\b)\w+)\s*$", l)
        if mr and not tables and k + 1 < len(lines):  # tail call through a pointer (e.g. plNN_sp_tbl[id](wk))
            pre = mr.group(1)
            out += [lines[k + 1], f"{pre}jalr       {mr.group(2)}", f"{pre}nop", f"{pre}jr         $ra", f"{pre}nop"]
            k += 2
            continue
        m = re.match(r"(\s+/\*.*?\*/\s+)j\s+([A-Za-z_]\w*)\s*$", l)
        if m and not m.group(2).startswith(".L") and k + 1 < len(lines):
            pre = m.group(1)
            out += [lines[k + 1], f"{pre}jal        {m.group(2)}", f"{pre}nop", f"{pre}jr         $ra", f"{pre}nop"]
            k += 2
            continue
        out.append(l)
        k += 1
    out = split_f64_pairs(out)
    for sec, sym, words in tables:  # m2c only takes tables named jtbl_*/jpt_*/...
        out = [re.sub(rf"\b{sym}\b", f"jtbl_{sym}", l) for l in out]
        out += [f".section .{sec}", f"glabel jtbl_{sym}"] + [f".word {w}" for w in words]
    p = f"{WORK}/m2c_in.s"
    write_atomic(p, "\n".join(out) + "\n")
    return p


CLOB = f"{OUT}/call_clobbers.json"  # tools/call_clobbers.py; read by the local m2c patch


# R208: o32 names of the EE argument registers 5-8 ($8-$11) and the temps after them ($12-$15), as m2c's mipsee
# target names them (EE MWCC passes 8 integer arguments in registers; o32 puts the 5th+ on the stack)
EE_REGS = {f"t{i}": f"a{i + 4}" for i in range(4)} | {f"t{i}": f"t{i - 4}" for i in range(4, 8)}


def ee_register_names(text):
    """The m2c input with o32 register names rewritten to mipsee ones ($t0 -> $a4, $t4 -> $t0)."""
    return re.sub(r"\$(t[0-7])\b", lambda m: "$" + EE_REGS[m.group(1)], text)


CONTEXT_ERROR = re.compile(r"Syntax error when parsing C context\.\s*\nbefore: .*? at line (\d+), column \d+")


def drop_context_statement(text, line):
    """D16: remove the top-level statement (declaration, typedef or struct block) that covers 1-based `line`.
    m2c rejects a whole context on one statement it cannot parse (an extern of a TU-local typedef such as
    esel.c `extern EselFad esel_fad_tbl[];`, a declarator pycparser does not take); dropping just that statement
    keeps every other type. Returns None when the line is outside the text."""
    lines = text.split("\n")
    if not 1 <= line <= len(lines):
        return None
    spans, start, depth = [], 0, 0
    for i, l in enumerate(lines):
        code = re.sub(r'"(?:\\.|[^"\\])*"', '""', l)
        depth += code.count("{") - code.count("}")
        if depth <= 0 and (code.rstrip().endswith(";") or code.rstrip().endswith("}") or not code.strip()):
            spans.append((start, i))
            start, depth = i + 1, 0
    spans.append((start, len(lines) - 1))
    for a, b in spans:
        if a <= line - 1 <= b:
            return "\n".join(lines[:a] + lines[b + 1:])
    return None


def _m2c_run(asm_path, target, env=""):
    for _ in range(25):  # D16: drop context statements m2c cannot parse, one per pass
        out = _m2c_run_once(asm_path, target, env)
        m = CONTEXT_ERROR.search(out)
        if not m:
            return out
        ctx = Path(WORK) / "ctx.h"
        fixed = drop_context_statement(ctx.read_text(), int(m.group(1))) if ctx.is_file() else None
        if fixed is None:
            return out
        write_atomic(str(ctx), fixed)
    return out


def _m2c_run_once(asm_path, target, env=""):
    flags = ['-t', target, '--valid-syntax']
    cache_root = os.environ.get('MATCH_CONTEXT_CACHE_ROOT')
    if cache_root:
        import scratch_context_cache as cache
        with cache.context(cache_root, Path(WORK) / 'ctx.h', cache.tool_key(Path(__file__).resolve().parent.parent), flags,
                           Path(WORK) / 'context-ref.json') as context_path:
            r = sh(f"{env}{PY} tools/m2c/m2c.py -t {target} --valid-syntax --context {shlex.quote(str(context_path))} {shlex.quote(asm_path)}")
    else:
        r = sh(f"{env}{PY} tools/m2c/m2c.py -t {target} --valid-syntax --context {shlex.quote(WORK + '/ctx.h')} {shlex.quote(asm_path)}")
    return r.stdout


def m2c(asm, clob=False):
    env = f"M2C_CALL_CLOBBERS={shlex.quote(CLOB)} " if clob else ""
    path = m2c_asm(asm)
    out = _m2c_run(path, 'mipsel-gcc-c', env)
    if "Unable to find stack arg" in out:
        # R208: a call with more than 4 arguments: the EE passes the 5th-8th in $t0-$t3 (o32 names). Decompile with
        # m2c's mipsee target on renamed registers (no clobber map: its register names are o32)
        ee = f"{WORK}/m2c_in_ee.s"
        write_atomic(ee, ee_register_names(open(path).read()))
        alt = _m2c_run(ee, 'mipsee-gcc-c')
        if "Unable to find stack arg" not in alt and "Decompilation failure" not in alt:
            out = alt
    return out


def div_zero_check(code, asm_text):
    """R207: the game's divides carry MWCC's divide-by-zero trap (`bnez rX; div; break 0, 7`), which m2c prints as
    `if (x == 0) { M2C_BREAK(0); }`. MWCC emits the trap itself under `#pragma divbyzerocheck on` as the first line
    inside the body (src/body.c, ef_2C12A0.c): drop the m2c traps and wrap the function in the pragma."""
    if "M2C_BREAK" not in code or not re.search(r"\bbreak\s+0,\s*7\b", asm_text):
        return code
    code = re.sub(r"^[ \t]*if \([^\n]*\) \{\n[ \t]*M2C_BREAK\(\d+\);\n[ \t]*\}\n", "", code, flags=re.M)
    code = re.sub(r"^[ \t]*(?:if \([^\n]*\) )?M2C_BREAK\(\d+\);\n", "", code, flags=re.M)
    if "M2C_BREAK" in code:
        return code
    code = re.sub(r"^(\S[^\n;]*\)\s*\{\n)", lambda m: m.group(1) + "#pragma divbyzerocheck on\n", code, count=1, flags=re.M)
    ends = list(re.finditer(r"^\}[ \t]*$", code, re.M))
    if ends:
        code = code[:ends[-1].end()] + "\n#pragma divbyzerocheck off" + code[ends[-1].end():]
    return code


def fixup(code, asm_text=""):
    """Make m2c output compilable: '?' externs -> s32, macros from m2c_macros.h."""
    # a register read before any write: the original returned/used an uninitialized local
    # (MWCC: `movz $v0, $zero, $a0` for `r = x ? r : 0`)
    regs = sorted(set(re.findall(r"M2C_ERROR\(/\* Read from unset register \$(\w+) \*/\)", code)))
    if regs:
        code = re.sub(r"M2C_ERROR\(/\* Read from unset register \$(\w+) \*/\)", r"uninit_\1", code)
        decl = "".join(f"    {'f32' if r.startswith('f') else 's32'} uninit_{r};\n" for r in regs)
        code = re.sub(r"^(\S[^\n;]*\)\s*\{\n)", lambda m: m.group(1) + decl, code, count=1, flags=re.M)
    if "M2C_ERROR" in code or "Decompilation failure" in code:
        return None
    code = div_zero_check(code, asm_text)
    # a callee "argument" that is just the switch table address left in $aN: no argument
    for f in set(re.findall(r"(\w+)\([^()]*&?jtbl_\w+", code)):
        code = re.sub(rf"^([^=\n]*\b{f})\([^)]*\);(.*)$", r"\1();\2", code, flags=re.M)  # prototype
        code = re.sub(rf"\b{f}\(&?jtbl_\w+\)", f"{f}()", code)
    if "jtbl_" in code:
        # R207: the table address left in $a0 by the switch dispatch, passed as one of several call arguments
        # (body_exit `ToSelect(&jtbl_anon_750, temp_a1, Sys)`): an uninitialised local, so no $a0 set-up is emitted
        code = re.sub(r"(?<=[(,])(\s*)(?:\(\w+\s*\*?\)\s*)?&?jtbl_\w+(?=\s*[,)])", r"\1uninit_jtbl", code)
        if "uninit_jtbl" in code and "s32 uninit_jtbl;" not in code:
            code = re.sub(r"^(\S[^\n;]*\)\s*\{\n)", lambda m: m.group(1) + "    s32 uninit_jtbl;\n", code, count=1,
                          flags=re.M)
    if "jtbl_" in code:
        return None
    out = []
    for l in code.splitlines():
        l = re.sub(r"/\* extern \*/|/\* compiler-managed \*/", "", l).rstrip()
        if l.startswith("? "):
            l = "s32 " + l[2:]
        l = re.sub(r"\(\?\)", "(s32)", l)
        l = re.sub(r"\bNULL\b", "0", l)
        l = re.sub(r"\bf64\b", "s64", l)  # m2c types 64-bit ld/sd copies as f64 (no such type here)
        # m2c's sign-extension idiom: MWCC emits the dsll32/dsra32 pair twice for it; a cast once
        l = re.sub(r"\(\(s64\) \(\(s64\) ([\w>.\-\[\]]+) << 0x(30|38|20)\) >> 0x\2\)",
                   lambda m: f"({ {'30': 's16', '38': 's8', '20': 's32'}[m.group(2)]}) {m.group(1)}", l)
        if "?" in l and l.strip().startswith(("extern", "static")):
            l = l.replace("?", "s32")
        out.append(l)
    code = "\n".join(out) + "\n"
    # a word field compared with the PLW *wk param: MWCC rejects int == pointer (same lw either way)
    fld = r"M2C_FIELD\(([^()]*(?:\([^()]*\))?[^()]*), s32 \*, (\w+)\)"
    code = re.sub(rf"{fld} == wk\b", r"M2C_FIELD(\1, PLW **, \2) == wk", code)
    code = re.sub(rf"\bwk == {fld}", r"wk == M2C_FIELD(\1, PLW **, \2)", code)
    # s64 parameter only read sign-extended (`(s64) (argN << 0x30) >> 0x30`): a narrow signed param
    W = {"30": "s16", "38": "s8", "20": "s32"}
    for a in set(re.findall(r"\bs64 (arg\d)\b", code)):
        ks = re.findall(rf"\(\(?s64\)? ?\(?{a} << 0x(30|38|20)\)\)? >> 0x\1\)?", code)
        uses = len(re.findall(rf"\b{a}\b", code)) - 1
        if ks and len(set(ks)) == 1 and len(ks) == uses:
            code = re.sub(rf"\(?\(s64\) \({a} << 0x{ks[0]}\) >> 0x{ks[0]}\)?", a, code)
            code = re.sub(rf"\bs64 {a}\b", f"{W[ks[0]]} {a}", code, count=1)
    # call through a table of function pointers: *(&X + (i * 4))(...) -> X[i](...)
    for x in set(re.findall(r"\*\(&(\w+) \+ \(.*?\* 4\)\)\(", code)):
        code = re.sub(rf"\*\(&{x} \+ \((.*?) \* 4\)\)\(", lambda mm: f"{x}[{mm.group(1)}](", code)
        # gp-relative table: <= 8 bytes (.sdata), an unsized array would be addressed with lui
        n = "2" if f"%gp_rel({x}" in asm_text else ""
        code = re.sub(rf"^extern M2C_UNK\w* {x};$", f"extern void (*{x}[{n}])();", code, flags=re.M)
    # unknown globals only used via M2C_FIELD(&X, ...) and not gp-relative in the asm: large
    # objects -> unsized array (a <= 8-byte scalar would be placed in .sdata/.sbss)
    for m in re.finditer(r"^extern M2C_UNK\w* (\w+);$", code, re.M):
        x = m.group(1)
        uses = re.findall(rf"[&\w]*\b{x}\b", code.replace(m.group(0), ""))
        if uses and all(u == "&" + x for u in uses) and f"%gp_rel({x}" not in asm_text:
            acc = re.findall(rf"M2C_FIELD\(&{x}, (\w+) \*, (0x[0-9A-Fa-f]+|\d+)\)", code)
            size = type_sizes("s8", "u8", "s16", "u16", "s32", "u32", "f32")
            types = {t for t, _ in acc}
            if len(types) == 1 and next(iter(types)) in size and len(acc) == len(uses) \
                    and all(int(o, 0) % size[t] == 0 for t, o in acc):
                # same element type everywhere: `X[i]` lets MWCC fold the offset into %lo(X+off)
                t = next(iter(types))
                code = code.replace(m.group(0), f"extern {t} {x}[];")
                code = re.sub(rf"M2C_FIELD\(&{x}, {t} \*, (0x[0-9A-Fa-f]+|\d+)\)",
                              lambda mm: f"{x}[{int(mm.group(1), 0) // size[t]}]", code)
            else:
                code = code.replace(m.group(0), f"extern u8 {x}[];")
                code = re.sub(rf"&{x}\b", f"(void *){x}", code)
    size = type_sizes("s8", "u8", "s16", "u16", "s32", "u32", "f32")
    # gp-relative unknown globals read via M2C_FIELD: M2C_UNK has no size, so MWCC builds the
    # address with addiu $gp first; a sized <= 8-byte array stays in .sdata -> X[i] off $gp
    for m in re.finditer(r"^extern M2C_UNK\w* (\w+);$", code, re.M):
        x = m.group(1)
        if f"%gp_rel({x}" not in asm_text:
            continue
        uses = re.findall(rf"[&\w]*\b{x}\b", code.replace(m.group(0), ""))
        acc = re.findall(rf"M2C_FIELD\(&{x}, (\w+) \*, (0x[0-9A-Fa-f]+|\d+)\)", code)
        types = {t for t, _ in acc}
        if uses and len(acc) == len(uses) and len(types) == 1 and next(iter(types)) in size:
            t = next(iter(types))
            if all(int(o, 0) % size[t] == 0 and int(o, 0) < 8 for _, o in acc):
                code = code.replace(m.group(0), f"extern {t} {x}[{8 // size[t]}];")
                code = re.sub(rf"M2C_FIELD\(&{x}, {t} \*, (0x[0-9A-Fa-f]+|\d+)\)",
                              lambda mm: f"{x}[{int(mm.group(1), 0) // size[t]}]", code)
    # small scalar externs the asm addresses with %hi/%lo (not in .sdata): an unsized array
    # keeps MWCC from using $gp
    for m in re.finditer(r"^extern (s8|u8|s16|u16|s32|u32|f32) (\w+);$", code, re.M):
        t, x = m.groups()
        if f"%hi({x}" in asm_text and f"%gp_rel({x}" not in asm_text:
            body = code.replace(m.group(0), "\0")
            body = re.sub(rf"(?<![\w.>])&{x}\b", f"\1{x}", body)
            body = re.sub(rf"(?<![\w.>\1]){x}\b(?!\s*\()", f"{x}[0]", body).replace("\1", "")
            code = body.replace("\0", f"extern {t} {x}[];")
    # MWCC rejects arithmetic on void *: byte pointers give the same code
    code = re.sub(r"\(void \*\)(\w+) ([+-]) ", r"(u8 *)\1 \2 ", code)
    code = re.sub(r"([+-] )\(void \*\)(\w+)\b", r"\1(u8 *)\2", code)
    for v in set(re.findall(r"^\s+void \*((?:temp|var)_\w+);$", code, re.M)):
        if re.search(rf"(?<![\w.>]){v} (?:[+-] |[+-]= )", code):
            code = re.sub(rf"^(\s+)void \*{v};$", rf"\1u8 *{v};", code, flags=re.M)
    # void * params in arithmetic: cast at the use (the param type is shared with TU callers)
    sig = re.search(r"^\w[^\n;]*\(([^)\n]*)\)\s*\{", code, re.M)
    for v in re.findall(r"\bvoid \*(arg\d+)\b", sig.group(1) if sig else ""):
        code = re.sub(rf"(?<![\w.>)*]){v} ([+-]) (?!=)", rf"(u8 *){v} \1 ", code)
    if re.search(r"M2C_(?!FIELD|BITWISE|UNK)", code):
        return None  # other m2c macros stand for unhandled instructions
    if "M2C_" in code:  # --valid-syntax types/macros: include/m2c.h
        code = M2C_INC + code
    return HDR + code


def ctx_decls(code, decl, fn):
    """m2c prints no extern for globals it knows from context (declared in another TU), so the
    draft fails alone and in its own TU: add those declarations; a `?` -> s32 guess is replaced."""
    m = re.search(rf"^[^\n;]*\b{fn}\([^;]*?\)\s*\{{", code, re.M)
    if not m:
        return code
    head, body = code[:m.start()], code[m.start():]
    add = []
    for n in dict.fromkeys(re.findall(r"(?<![.>\w])[A-Za-z_]\w*\b", body)):
        d = decl.get(n)
        if not d or n == fn or "(" in d:  # functions keep m2c's own handling
            continue
        g = re.search(rf"^extern s32 {n};$", head, re.M)
        if g and g.group(0) != d:
            head = head.replace(g.group(0), d)
        elif not re.search(rf"\b{n}\b", head):
            add.append(d)
    # undeclared callee whose result is dereferenced (Pull_work): implicit int would need a cast
    # at every use. Only when the result variable is used as a pointer; a blanket void *f()
    # for every pointer-typed result raised compile 515 -> 665 (session 10).
    ptrs = set(re.findall(r"^    [\w ]+\*+\s*(\w+);$", body, re.M))
    for v, f in re.findall(r"(?<![\w.>])(\w+) = (\w+)\(", body):
        if v not in ptrs or f == fn or f in decl or f.isupper() or f.startswith("M2C") \
                or re.search(rf"\b{f}\b", head) or any(re.search(rf"\b{f}\(", a) for a in add):
            continue
        if not re.search(rf"M2C_FIELD\({v}, |(?<![\w.>]){v}->|\*{v}\b|\b{v}\[", body):
            continue
        if re.search(rf"\b{f}\([^;]*\)\s*[-+*/&|<>=!]|[-+*/&|<>!]=?\s*{f}\(", body):
            continue  # also used as a number
        add.append(f"void *{f}();")
    if add:
        head = head.replace(HDR, HDR + "".join(a + "\n" for a in add), 1) if HDR in head else "\n".join(add) + "\n" + head
    return head + body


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
            size = type_sizes("s8", "u8", "s16", "u16", "s32", "u32").get(m.group(2), 4)
            known[int(m.group(1), 16)] = size * int(m.group(5) or 1)
    added = 0
    for o in offs:
        m = re.search(rf"\b(l[bhw]u?|s[bhw])\s+\$\w+, {o:#X}\(".replace("0X", "0x"), text)
        if not m or m.group(1) not in WIDTH:
            continue
        t = WIDTH[m.group(1)]
        sz = type_sizes("s8", "u8", "s16", "u16", "s32")[t]
        if o % sz or any(k < o + sz and o < k + n for k, n in known.items()):
            continue  # misaligned or overlaps a known field
        lines.append(f"0x{o:03X} {t} unk_{o:03X}            # automatch: {m.group(1)} in {os.path.basename(asm)[:-2]}")
        known[o] = sz
        added += 1
    if added:
        hdr = [l for l in lines if not re.match(r"0x", l)]
        flds = sorted((l for l in lines if re.match(r"0x", l)), key=lambda l: int(l.split()[0], 16))
        orig, orig_h = open(path).read(), open("include/plw.h").read()
        write_atomic(path, "\n".join(hdr + flds) + "\n")
        if sh(f"{PY} tools/gen_struct.py include/plw.h").returncode:
            # gen_struct rejected the new fields: put PLW.txt/plw.h back, learn nothing
            write_atomic(path, orig)
            write_atomic("include/plw.h", orig_h)
            return 0
    return added


def _need_m2c_h(code):
    """Variants without M2C_FIELD skip m2c.h, but may still use s64/u64."""
    if '"m2c.h"' not in code and re.search(r"\b(s64|u64|M2C_\w+)\b", code):
        code = code.replace('#include "plw.h"\n', '#include "plw.h"\n#include "m2c.h"\n', 1)
    elif code.find(M2C_INC) > code.find('#include "plw.h"\n') >= 0:
        # decls added above the include (ctx_decls, protos) may use M2C_UNK: include it first
        code = code.replace(M2C_INC, "", 1).replace('#include "plw.h"\n', '#include "plw.h"\n' + M2C_INC, 1)
    return code


def _score(fn, asm, code):
    """(status, rank) of a draft: MATCH 0 < diff=N < compile 2 < m2c 3."""
    if code is None:
        return "m2c", 3, None
    # Score in per-process scratch (TD-008); only try_one writes the best draft to OUT/<fn>.c,
    # so an interrupted run never leaves a worse variant there.
    # cmpfn.py takes the function name from the file name, so keep <fn>.c in a score/ subdirectory.
    os.makedirs(f"{WORK}/score", exist_ok=True)
    src = f"{WORK}/score/{fn}.c"
    code = _need_m2c_h(code)
    try:
        for _ in range(10):
            write_atomic(src, code)
            r = sh(f"{PY} tools/cmpfn.py {shlex.quote(asm)} {shlex.quote(src)} '-c -O3,p'")
            if not r.returncode:
                break
            code2 = cast_repair(code, r.stdout)
            if code2 is None:
                return "compile", 2, code
            code = code2
        else:
            return "compile", 2, code
    finally:
        if os.path.exists(src):
            os.remove(src)
    if "MATCH" in r.stdout:
        return "MATCH", 0, code
    d = re.search(r":\s*(-?\d+) diff lines", r.stdout)
    if not d:  # unexpected cmpfn output: keep the draft, rank it with compile errors
        return "compile", 2, code
    n = int(d.group(1))
    return f"diff={n}", 1 + n / 1e6, code


_FUNCS = None
_SIZES = None
_PLW_BYTES = None


def _funcs():
    """Names typed as functions in config/symbol_addrs.txt."""
    global _FUNCS
    if _FUNCS is None:
        _FUNCS = set(re.findall(r"^(\w+) = \w+; // type:func", open("config/symbol_addrs.txt").read(), re.M))
    return _FUNCS


def cast_repair(code, out):
    """Fix the first MWCC `illegal implicit conversion` (mostly an undeclared callee's implicit
    int return stored to a pointer temp, or `ptr + n` into a differently typed pointer) with an
    explicit cast of the assigned/returned value; casts between int and pointer emit no code.
    None if the first error is anything else."""
    L = out.splitlines()
    e = next((i for i, l in enumerate(L) if "Error:" in l), None)
    hd = e and re.match(r"#\s+(\d+): ", L[e - 1])
    msg = e and " ".join(l.lstrip("#").strip() for l in L[e + 1:e + 4] if l.startswith("#   "))
    u = hd and re.match(r"undefined identifier '(\w+)'", msg)
    x = u and u.group(1)
    if u and not re.search(rf"\b{x}\b", code[:code.find("{")]) and not re.search(rf"\b{x}\s*\(", code) and (
            re.search(rf"void \(\*\*\)\(.*\) = (?:\(\w[^)]*\) )?&?{x};", L[e - 1])
            or x in _funcs()):
        # a game function used only as a value (callback, effect routine) before its definition
        i = code.find("\n", code.rfind('#include "')) + 1
        return code[:i] + f"void {u.group(1)}();\n" + code[i:]
    if u and re.match(r"saved_reg_\w+$", x) and not re.search(rf"^\s+s32 {x};", code, re.M):
        # m2c reads a callee-saved reg the function never set: an uninitialized local
        i = code.find("{\n", code.rfind('#include "')) + 2
        return code[:i] + f"    s32 {x};\n" + code[i:] if i > 1 else None
    if hd and msg.startswith("pointer/array required"):
        return deref_int(code, int(hd.group(1)) - 1)
    m = hd and re.match(r"illegal implicit conversion from '([^']+)'\s*to\s*'([^']+)'", msg)
    if not m or m.group(1) == "void":
        return None
    ln, to = int(hd.group(1)) - 1, m.group(2)
    t = "void *" if to.endswith("*") else "s32" if to in ("int", "signed int", "unsigned int") else None
    lines = code.split("\n")
    if t is None or ln >= len(lines):
        return None
    l = lines[ln]
    s = re.match(r"struct (\w+) \*$", to)
    if s and m.group(1) == "int":
        # int passed to a struct pointer param: cast the first uncast plain variable call arg
        for c in re.finditer(r"(\w+)\(((?:[^()]|\([^()]*\))*?)(?<![\w)] )\b(arg\d+|temp_\w+|var_\w+)(?=[,)])", l):
            if c.group(2).strip() and not c.group(2).rstrip().endswith(","):
                continue
            if re.search(rf"^\w[\w ]* \**{c.group(1)}\((?:s32|int|u32)\b", code, re.M):
                continue  # callee declared with an int first param: not this one
            lines[ln] = l[:c.start(3)] + f"({s.group(1)} *) " + l[c.start(3):]
            return "\n".join(lines)
    a = re.match(r"^(\s*(?:return |[^=;(]+?[^=!<>+\-*/&|^%]= ))(.+);(\s*(?://.*)?)$", l)
    if not a or a.group(2).startswith(f"({t})"):
        return None
    lines[ln] = f"{a.group(1)}({t}) ({a.group(2)});{a.group(3)}"
    return "\n".join(lines)


def deref_int(code, ln):
    """`*(A + B)` on an int expression (m2c: int param/temp used as a base address): cast the
    address, width from the index scale (`* 2` -> u16, `* 4`/none -> s32, `* 1` byte)."""
    lines = code.split("\n")
    if ln >= len(lines):
        return None
    l = lines[ln]
    for m in re.finditer(r"(?<![\w)\]])\*\(", l):
        i, d = m.end(), 1
        while i < len(l) and d:
            d += {"(": 1, ")": -1}.get(l[i], 0)
            i += 1
        inner = l[m.end():i - 1]
        if d or inner.lstrip().startswith(("(s", "(u", "(f", "(void")) or " + " not in inner:
            continue
        k = re.search(r"\* (\d+)\)*$", inner) or re.search(r"<< (\d)\)*$", inner)
        n = int(k.group(1)) if k else 4
        if k and k.group(0).startswith("<<"):
            n = 1 << n
        t = {1: "u8", 2: "u16"}.get(n, "s32")
        lines[ln] = l[:m.start()] + f"*({t} *)({inner})" + l[i:]
        return "\n".join(lines)
    return None


def scalar_table(code, element="u8"):
    """Unknown scalar addressed as a table -> typed array, scored per element type.
    Preserve known symbol size for gp-relative arrays; full-build validation is required.
    """
    if "*(&" not in code or "extern M2C_UNK " not in code:
        return None
    global _SIZES
    if _SIZES is None:
        _SIZES = {m[1]: int(m[2], 0) for m in re.finditer(
            r"^(\w+) = [^;\n]+;[^\n]*size:(0x[0-9A-Fa-f]+|\d+)",
            open("config/symbol_addrs.txt").read(), re.M)}
    sizes = _SIZES
    width = type_sizes("u8", "s8", "s16", "u16")[element]
    out = code
    for name in re.findall(r"^extern M2C_UNK (\w+);$", code, re.M):
        size = sizes.get(name)
        if not size or size % width:
            continue
        prefix = f"*(&{name} + "
        changed = False
        while prefix in out:
            start = out.index(prefix)
            begin = start + len(prefix)
            end, depth = begin, 1
            while end < len(out) and depth:
                depth += (out[end] == "(") - (out[end] == ")")
                end += 1
            if depth:
                break
            index = out[begin:end - 1]
            out = out[:start] + f"{name}[{index}]" + out[end:]
            changed = True
        if changed:
            out = out.replace(f"extern M2C_UNK {name};", f"extern {element} {name}[{size // width}];")
    return out if out != code else None


_CALL_PARAMS = None


def wk_sole_arg(code):
    """`f(temp_a1)` / `f(0x70000)` where f reads only $a0 (try/am/call_params.json == 1): m2c
    took a live $aN for the arg, the real arg is the PLW *wk param still in $a0 (pl00_sp50
    combo_calc, rate_x_dir). None if n/a."""
    global _CALL_PARAMS
    if not re.search(r"^\w[\w ]*\w+\(PLW \*wk\b", code, re.M):
        return None
    if _CALL_PARAMS is None:
        try:
            _CALL_PARAMS = json.load(open(f"{OUT}/call_params.json"))
        except OSError:
            _CALL_PARAMS = {}
    def rep(m):
        return f"{m.group(1)}(wk)" if _CALL_PARAMS.get(m.group(1)) == 1 else m.group(0)
    out = re.sub(r"\b([a-z_]\w*)\((temp_a[1-3]\w*|var_a[1-3]\w*|-?0x[0-9A-Fa-f]+|-?\d+)\)(?=;)", rep, code)
    return out if out != code else None


def u8_inc(code):
    """Try unsigned byte increments of PLW fields (pl22_sp11/sp33).
    Keep as a scored variant: unsigned loads are not appropriate for every caller.
    """
    global _PLW_BYTES
    if _PLW_BYTES is None:  # per process: --learn (serial) may add fields, but only unk_ ones
        _PLW_BYTES = set(re.findall(r"/\* 0x[0-9A-Fa-f]+ \*/ [su]8 (\w+)", open("include/plw.h").read()))
    fields = _PLW_BYTES
    bases = set(re.findall(r"PLW \*(\w+)", code))
    # Named groups avoid duplicating the complete lvalue in the replacement.
    pat = r"^( +)(?P<lhs>(?P<base>\w+)->(?P<field>\w+)(?:\[[^\]\n]+\])?) = (?P=lhs) \+ 1;$"
    def replace(m):
        if m['base'] not in bases or m['field'] not in fields:
            return m.group(0)
        return f"{m.group(1)}(*(u8 *)&{m['lhs']})++;"
    out = re.sub(pat, replace, code, flags=re.M)
    return out if out != code else None


_PROTOS = None


def trim_args(code, decl=None):
    """Variant: trim_call_args on every draft (not only clobber-map ones). m2c passes a still-live
    $aN to a no-arg callee (demo_wait00: `LoadReqKill(Sys)` -> `LoadReqKill()`; MWCC then reloads
    the global after intervening stores). None if nothing changed."""
    global _PROTOS
    if decl is None:
        if _PROTOS is None:
            _PROTOS = prototypes()
        decl = _PROTOS
    fns = re.findall(r"^[A-Za-z_][\w *]*?\b(\w+)\([^;]*\) \{$", code, re.M)
    if not fns:
        return None
    out = trim_call_args(code, fns[-1], decl)
    return out if out != code else None


_PARAMS = None


def _split_args(s):
    out, d, cur = [], 0, ""
    for c in s:
        if c == "," and d == 0:
            out.append(cur.strip()); cur = ""
            continue
        d += (c in "([") - (c in ")]")
        cur += c
    return out + ([cur.strip()] if cur.strip() else [])


def trim_call_args(code, fn, decl):
    """Clobber-map drafts keep live $aN across calls, so m2c passes them as extra args
    (super_nando -> nando_calc(8, arg0)): cut each call to the callee's real param count
    (C prototype, else call_params.json from the callee's asm) and its draft prototype too."""
    global _PARAMS
    if _PARAMS is None:
        p = os.path.join(os.path.dirname(CLOB), "call_params.json")
        _PARAMS = json.load(open(p)) if os.path.exists(p) else {}

    def count(f):
        d = decl.get(f)
        if d and "(" in d and "M2C_UNK" not in d:
            inner = d.split("(", 1)[1].rsplit(")", 1)[0].strip()
            return None if "..." in inner else (0 if inner in ("", "void") else inner.count(",") + 1)
        return _PARAMS.get(f)

    out, i = [], 0
    for m in re.finditer(r"(?<![\w.>])([A-Za-z_]\w*)\(", code):
        f = m.group(1)
        if f == fn or m.start() < i:
            continue
        n = count(f)
        if n is None:
            continue
        j, d = m.end(), 1
        while j < len(code) and d:
            d += (code[j] == "(") - (code[j] == ")")
            j += 1
        if d:
            continue
        args = _split_args(code[m.end():j - 1])
        if len(args) <= n:
            continue
        out.append(code[i:m.end()] + ", ".join(args[:n]) + ")")
        i = j
    return "".join(out) + code[i:]


def try_one(decl, fn, tu, asm, learn, tu_fns=(), drafts=None):
    """Draft with each context variant (TU functions guessed as `void f(PLW *)`, or not), compile
    and compare each; keep the best (MATCH, else fewest diff lines) in OUT/<fn>.c.
    With a `drafts` list: only collect every candidate draft into it (no compile, no write)."""
    asm_text = open(asm).read()
    if re.search(r"\bsyscall\b", asm_text):
        return "asm"  # SDK kernel stub: hand-written asm, not compiled C
    best = None  # (rank, status, scored code, draft)
    seen = set()  # drafts already scored: many variants return the input unchanged
    for attempt in range(2 if learn else 1):
        learned = False
        variants = [(True, ""), (False, "")] if PLW_TUS.match(tu) else [(False, "")]
        variants.append((False, passthrough_protos(decl, fn, asm_text)))
        for plw_arg, extra in variants:
            # callees re-declared by the pass-through variant replace their weak prototypes
            redecl = set(re.findall(r"^void (\w+)\(", extra, re.M)) - {fn}
            vdecl = {k: v for k, v in decl.items() if k not in redecl}
            if not context(vdecl, fn, plw_arg, tu_fns, extra, returns_value(asm_text)):
                continue
            # second m2c run with the IPA clobber map (only when it changes the output): live
            # regs across known calls fix "unset register" reads but can leak extra call args
            raws = [m2c(asm)]
            if os.path.exists(CLOB) and "Read from unset register" in raws[0]:
                r2 = m2c(asm, True)
                if r2 != raws[0]:
                    raws.append(r2)
            for raw in raws:
                if learn and attempt == 0 and learn_fields(raw, asm):
                    learned = True
                    break
                code = fixup(raw, asm_text)
                if code and raw is not raws[0]:
                    code = trim_call_args(code, fn, vdecl)
                if code and redecl:  # m2c prints no prototypes for context functions
                    protos = [l for l in extra.splitlines() if re.match(rf"void ({'|'.join(redecl)})\(", l)
                              and re.search(rf"\b{l.split()[1].split('(')[0]}\(", code)]
                    code = code.replace(HDR, HDR + "".join(p + "\n" for p in protos), 1)
                if code:
                    code = ctx_decls(code, vdecl, fn)
                for c in variant_candidates(code, asm_text, vdecl, globals()):
                    if c is None and code is not None:
                        continue
                    if drafts is not None:
                        drafts.append(c)
                        continue
                    if c in seen:
                        continue
                    seen.add(c)
                    st, rank, scored = _score(fn, asm, c)
                    if best is None or rank < best[0]:
                        best = (rank, st, scored, c)
                    if st == "MATCH":
                        break
                if code and drafts is not None:  # retry-changed: pair drafts are candidates too
                    drafts.extend(pair_variants(code))
                if code and drafts is None and best and re.fullmatch(r"diff=[1-4]", best[1]):
                    for c in pair_variants(code):  # s84d: two rewrites together (pl12_nml_p00)
                        if c in seen:
                            continue
                        seen.add(c)
                        st, rank, scored = _score(fn, asm, c)
                        if rank < best[0]:
                            best = (rank, st, scored, c)
                        if st == "MATCH":
                            break
                if best and best[1] == "MATCH":
                    break
            if learned or (best and best[1] == "MATCH"):
                break
        if not learned:
            break
    if drafts is not None:
        return None
    if best is None:
        return "ctx"
    if best[2]:
        write_atomic(f"{OUT}/{fn}.c", best[2])
        if best[3]:  # pre-score draft (before m2c.h/cast_repair): what retry-changed compares
            write_atomic(f"{OUT}/{fn}.draft", best[3])
    return best[1]


_W = {}


def _worker_init(learn):
    global WORK
    WORK = os.path.join(os.environ.get("MATCH_SCRATCH", OUT), f"w{os.getpid()}")
    os.makedirs(WORK, exist_ok=True)
    _W["decl"], _W["learn"] = prototypes(), learn


def _tu_decl(tu):
    """D16: declarations with the target TU's own first (prototypes(tu)), cached per TU in the worker. The
    TU-less harvest let another TU's view win (dm02.c `extern u16 SelectWork[]` over esel.c's SELECT_WORK)."""
    cache = _W.setdefault("decl_tu", {})
    if tu not in cache:
        cache[tu] = prototypes(tu)
    return cache[tu]


def _try_job(job):
    fn, tu, asm, cnt, tu_fns = job
    try:
        st = try_one(_tu_decl(tu), fn, tu, asm, _W["learn"], tu_fns)
    except Exception as e:  # one bad draft must not kill the sweep
        st = "error"
        print(f"{fn}: {e}", file=sys.stderr, flush=True)
    return fn, tu, st, cnt


def cmd_try(a, retry=False):
    """Parallel over functions (--jobs); only the parent appends to results.txt."""
    import multiprocessing
    os.makedirs(OUT, exist_ok=True)
    cands = sh(f"{PY} tools/candidates.py --game --max {a.max} --tu {shlex.quote(a.tu)}").stdout.split("\n")
    done = set()
    res = f"{OUT}/results.txt"
    done = {l.split()[0] for l in read_register(res) if l.strip()}
    jobs, tu_fns = [], {}
    for row in cands:
        if not row.strip():
            continue
        cnt, tu, fn = row.split()
        if (fn in done and not retry) or (getattr(a, "only", None) is not None and fn not in a.only):
            continue
        asm = next((f"asm/nonmatchings/{d}/{fn}.s" for d in [tu] if os.path.exists(f"asm/nonmatchings/{d}/{fn}.s")), None)
        if not asm:
            m = re.search(rf'INCLUDE_ASM\("asm/nonmatchings/([^"]+)", {fn}\)', open(f"src/{tu}.c").read())
            asm = m and f"asm/nonmatchings/{m.group(1)}/{fn}.s"
        if tu not in tu_fns:
            tu_fns[tu] = re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', open(f"src/{tu}.c").read())
        jobs.append((fn, tu, asm, cnt, tu_fns[tu]))
    if a.limit:
        jobs = jobs[:a.limit]
    n_jobs = 1 if a.learn else a.jobs  # --learn rewrites PLW.txt: serial only
    t0, n, hit, per_tu = time.time(), 0, 0, {}
    with multiprocessing.Pool(n_jobs, _worker_init, (a.learn,)) as pool:
        for fn, tu, st, cnt in pool.imap_unordered(_try_job, jobs):
            record_result(res, f"{fn} {tu} {st} {cnt}", replace=retry)
            n += 1
            hit += st == "MATCH"
            t = per_tu.setdefault(tu, [0, 0])
            t[0], t[1] = t[0] + 1, t[1] + (st == "m2c")
            print(f"[{n}/{len(jobs)} {hit} MATCH {time.time() - t0:.0f}s] {fn:40s} {tu:16s} {cnt:>4s} {st}", flush=True)
    # s74-s85: a broken shared context made every draft fail as m2c without any error
    for tu, (total, bad) in sorted(per_tu.items()):
        if total >= 5 and bad * 2 >= total:
            print(f"WARNING: {tu}: {bad}/{total} m2c failures; check its context (TU-local types?)", flush=True)


def _changed_job(job):
    """True when the current pipeline would no longer produce the saved best draft."""
    fn, tu, asm, cnt, tu_fns = job
    drafts = []
    try:
        if try_one(_tu_decl(tu), fn, tu, asm, False, tu_fns, drafts) == "asm":
            return fn, False
    except Exception as e:  # re-score: a transient error must not drop fn for good
        print(f"{fn}: {e}", file=sys.stderr, flush=True)
        return fn, True
    p = f"{OUT}/{fn}.draft"  # pre-score draft; older runs only saved the scored {fn}.c
    if not os.path.exists(p):
        p = f"{OUT}/{fn}.c"
    saved = open(p).read() if os.path.exists(p) else None
    return fn, saved not in drafts and saved not in {_need_m2c_h(d) for d in drafts if d}


def _progress(what, it, total, every=200):
    """{fn for fn, flag in it if flag}, printing a count every `every` results."""
    out, t0 = set(), time.time()
    for n, (fn, flag) in enumerate(it, 1):
        if flag:
            out.add(fn)
        if n % every == 0 or n == total:
            print(f"[{what} {n}/{total}, {len(out)} yes, {time.time() - t0:.0f}s]", flush=True)
    return out


def _repairable_job(job):
    """True when the saved `compile` draft's first MWCC error is one cast_repair handles."""
    fn, asm = job[0], job[2]
    p = f"{OUT}/{fn}.c"
    if not os.path.exists(p):
        return fn, False
    code = open(p).read()
    if _need_m2c_h(code) != code:
        return fn, True
    r = sh(f"{PY} tools/cmpfn.py {shlex.quote(asm)} {shlex.quote(p)} '-c -O3,p'")
    return fn, bool(r.returncode) and cast_repair(code, r.stdout) is not None


def cmd_retry_changed(a):
    """Re-score only non-MATCH results whose saved draft the current m2c+fixups would not
    regenerate (m2c/fixup change). Drafts only (no MWCC) to find them, then a normal `try`."""
    import multiprocessing, fnmatch
    res = f"{OUT}/results.txt"
    rows = [l.split() for l in read_register(res) if l.strip()]
    keep = {r[0] for r in rows if r[2] == "MATCH"}
    jobs, tu_fns = [], {}
    for fn, tu, st, cnt in rows:
        if fn in keep or st in ("asm",) or not fnmatch.fnmatch(tu, a.tu) or int(cnt) > a.max:
            continue
        if a.compile_only and st != "compile":
            continue
        m = re.search(rf'INCLUDE_ASM\("asm/nonmatchings/([^"]+)", {fn}\)', open(f"src/{tu}.c").read())
        if not m:
            continue  # applied/matched since
        if tu not in tu_fns:
            tu_fns[tu] = re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', open(f"src/{tu}.c").read())
        jobs.append((fn, tu, f"asm/nonmatchings/{m.group(1)}/{fn}.s", cnt, tu_fns[tu]))
    jobs = list({j[0]: j for j in jobs}.values())
    with multiprocessing.Pool(a.jobs, _worker_init, (False,)) as pool:
        changed = _progress("checking drafts", pool.imap_unordered(_changed_job, jobs, 8), len(jobs))
    if a.recompile:  # scoring-side repairs (cast_repair) change results without changing drafts
        cj = [j for j in jobs if j[0] in {r[0] for r in rows if r[2] == "compile"} and j[0] not in changed]
        with multiprocessing.Pool(a.jobs) as pool:
            rep = _progress("checking compile errors", pool.imap_unordered(_repairable_job, cj, 8), len(cj))
        print(f"compile: {len(cj)}, repairable {len(rep)}", flush=True)
        changed |= rep
    print(f"checked {len(jobs)}, changed {len(changed)}", flush=True)
    if not changed or a.dry:
        print("\n".join(sorted(changed)) if a.dry else "", end="")
        return
    a.only = changed
    cmd_try(a, retry=True)


SPLICE_UNPROTO = "/* splice: unprototyped */"  # R201: draft marker, keep fn's TU declaration as `ret fn();`
NARROW = re.compile(r"\b(s8|u8|s16|u16|char|short|f32|float|f64|double)\b|\.\.\.")


def unproto_signature(signature, fn, old_params=None):
    """R201: `ret fn();` for a draft whose TU callers disagree with its parameters (count or word/pointer
    types). Callers then compile exactly as before. Only when no parameter (draft, or an old TU prototype
    the callers were compiled against) is narrow or float: default promotions would change them. Else None."""
    m = re.search(rf"^(.*?)\b{re.escape(fn)}\s*\((.*)\)", signature, re.S)
    if not m:
        return None
    params = [p for p in [m.group(2)] + ([old_params] if old_params else []) if p.strip() not in ("", "void")]
    if any(NARROW.search(re.sub(r"\w+\s*\*+", "*", p)) for p in params):
        return None
    return " ".join(m.group(1).split()) + " " + fn + "();"


def keep_forward_decls(orig_head, head, source, fn):
    """R208: drop_tu_protos removes draft prototypes of every function the TU defines. A draft prototype that is an
    exact copy of a TU definition below the slot, with no declaration above it, is the forward declaration the
    draft needs (check_310540 entry_move passes the later `static void tk_eff_cursor5_mv(PLW *wk)`): keep it."""
    slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)
    if not slot:
        return head
    kept = set(head.split("\n"))
    norm = lambda t: re.sub(r"\s*([*(),])\s*", r"\1", " ".join(t.split()))  # noqa: E731
    add = []
    for line in orig_head.split("\n"):
        m = re.match(r"^((?:static\s+)?[\w *]+?\b(\w+)\([^)]*\));$", line)
        if not m or line in kept or m.group(2) == fn:
            continue
        name = m.group(2)
        d = re.search(rf"^((?:static\s+)?[A-Za-z_][\w \t*]*?\b{name}\s*\([^;{{}}]*\))\s*\{{", source, re.M)
        above = re.search(rf"^[^\n;]*\b{name}\s*\(", source[:slot.start()], re.M)
        if d and d.start() > slot.start() and not above and norm(d.group(1)) == norm(m.group(1)):
            add.append(line)
    return head + ("\n" + "\n".join(add) if add else "")


def data_to_prototype(source, fn, proto):
    """R203: the TU declares fn as data (`extern u8 fn[];`, kept from when fn was asm and only its address was
    taken, bat.c pl0e_bat_set). A C definition clashes with it: declare fn as a function there instead. Address
    uses (`(void *)fn`) load the same symbol either way; the full-ELF gate checks it."""
    pat = re.compile(rf"^extern [^\n;(){{}}=]*?\b{re.escape(fn)}\s*\[[^\]\n]*\]\s*;[ \t]*$", re.M)
    return pat.sub(lambda _: proto, source, count=1)


TYPEDEF_BLOCK = re.compile(r"^typedef\s+(?:struct|union|enum)\b[^;{}]*\{[^{}]*\}\s*(\w+)\s*;[ \t]*$", re.M)


def _norm_c(text):
    return re.sub(r"\s*([{};,*()\[\]])\s*", r"\1", " ".join(text.split()))


def reconcile_typedefs(source, fn, head, body):
    """R203: the draft defines a typedef the TU already has (pls26 `typedef struct { f32 x, y, z; } V3f;`).
    Same definition: drop the draft copy (moving the TU's above the slot when the TU defines it later, so the
    draft sees it). Different: rename the draft's type to NAME_fn in the draft only. Returns (source, head, body)."""
    slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)
    if not slot:
        return source, head, body
    for blk in TYPEDEF_BLOCK.finditer(head):
        name = blk.group(1)
        tu = next((m for m in TYPEDEF_BLOCK.finditer(source) if m.group(1) == name), None)
        if not tu:
            continue
        if _norm_c(tu.group(0)) == _norm_c(blk.group(0)):
            head = head.replace(blk.group(0), "", 1)
            if tu.start() > slot.start():
                source = source[:tu.start()] + source[tu.end():].lstrip("\n")
                slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)
                source = source[:slot.start()] + tu.group(0) + "\n" + source[slot.start():]
                slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)
            continue
        new = f"{name}_{fn}"
        head = re.sub(rf"\b{name}\b", new, head)
        body = re.sub(rf"\b{name}\b", new, body)
    return source, head, body


SPLICE_HOIST = re.compile(r"/\* splice: hoist (\w+) \*/")  # R201: draft marker, move a later TU declaration up


class _Span:
    def __init__(self, a, b):
        self.a, self.b = a, b

    def start(self):
        return self.a

    def end(self):
        return self.b


def _inline_struct_decl(clean, after, name):
    """D17: span of a file-scope `[extern] struct|union [tag] { ... } name[...];` declaration after `after`
    (comment-blanked source), or None. Its anonymous type cannot be repeated in a draft, so it must move."""
    for d in re.finditer(rf'\}}\s*{re.escape(name)}\s*(\[[^\]\n]*\])?\s*;[ \t]*\n', clean[after:]):
        close = after + d.start()
        depth, i = 0, close
        while i >= 0:
            depth += {'}': 1, '{': -1}.get(clean[i], 0)
            if depth == 0:
                break
            i -= 1
        start = clean.rfind('\n', 0, i) + 1
        if (i > 0 and re.fullmatch(r'\s*(?:extern\s+|static\s+)?(?:struct|union)\b[\w \t]*', clean[start:i])
                and clean[:start].count('{') == clean[:start].count('}')):
            return _Span(start, after + d.end())
    return None


def _later_typedef_blocks(clean, slot, upto, words):
    """Spans of the `typedef ... } W;` blocks between fn's slot and `upto` for each W in words that is not
    already defined above the slot; None when such a W closes a block that is not a typedef."""
    words = set(words) - {'extern', 'static', 'const', 'volatile', 'struct', 'union', 'unsigned', 'signed'}
    blocks = []
    for w in sorted(words):
        if re.search(rf'\}}\s*{re.escape(w)}\s*;|typedef[^;{{}}]*\b{re.escape(w)}\s*;', clean[:slot.start()]):
            continue  # already defined above the slot (or a builtin/common.h type: no typedef in the TU)
        end = re.search(rf'\}}\s*{re.escape(w)}\s*;[ \t]*\n', clean[slot.end():upto])
        if not end:
            continue
        close = slot.end() + end.start()
        depth, i = 0, close
        while i >= 0:
            depth += {'}': 1, '{': -1}.get(clean[i], 0)
            if depth == 0:
                break
            i -= 1
        start = clean.rfind('\n', 0, i) + 1
        if not re.match(r'\s*typedef\b', clean[start:i]):
            return None
        blocks.append((start, slot.end() + end.end()))
    return sorted(blocks)


def hoist_tu_decl(source, fn, name):
    """R201: move the TU's file-scope declaration of `name` (and the typedef blocks its type needs, when they
    are defined only after fn's slot) to just above the slot, so the draft can use the TU symbol. Declarations
    and typedefs carry no code, so moving them up leaves every other function's output unchanged. Unchanged
    source when the declaration is not after the slot or a type cannot be found."""
    slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)
    if not slot:
        return source
    clean = re.sub(r'/\*[\s\S]*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group()), source)
    decl = None
    for d in re.finditer(rf'^(?:extern\s+)?[A-Za-z_][\w \t*]*?[\s*]{re.escape(name)}\s*(\[[^\]\n]*\])?\s*;[ \t]*\n', clean, re.M):
        if d.start() > slot.end() and clean[:d.start()].count('{') == clean[:d.start()].count('}'):
            decl = d
            break
    if decl is None:
        decl = _inline_struct_decl(clean, slot.end(), name)  # D17: `extern struct { ... } name;`
    if decl is None:
        return source
    words = set(re.findall(r'\b[A-Za-z_]\w*\b', clean[decl.start():decl.end()])) - {name}
    blocks = _later_typedef_blocks(clean, slot, decl.start(), words)
    if blocks is None:
        return source
    moved = [(a, b) for a, b in sorted(blocks)] + [(decl.start(), decl.end())]
    text = ''.join(source[a:b] for a, b in moved)
    for a, b in reversed(moved):
        source = source[:a] + source[b:]
    return source[:slot.start()] + text + source[slot.start():]


def knr_definition(signature, fn):
    """R202: `ret fn(T a, U *b) {` -> `ret fn(a, b)\nT a;\nU *b;\n{`. A prototyped definition is also a
    prototype for every later call; a K&R one is not, so TU callers below the slot keep compiling as before.
    Only for word/pointer parameters (no promotions, same code). None when a parameter is unnamed or a
    function pointer."""
    m = re.search(rf"^(.*?\b{re.escape(fn)})\s*\((.*)\)\s*\{{\s*$", signature, re.S)
    if not m:
        return None
    params = [p.strip() for p in split_args(m.group(2)) if p.strip() not in ("", "void")]
    if not params:
        return None
    names = []
    for p in params:
        n = re.search(r"([A-Za-z_]\w*)\s*$", p)
        if "(" in p or "[" in p or not n or param_type(p) == p:
            return None
        names.append(n.group(1))
    return m.group(1) + "(" + ", ".join(names) + ")\n" + "".join(p + ";\n" for p in params) + "{"


def add_self_prototype(source, fn, definition):
    """Declare fn above its first earlier call when the TU has no prototype.

    Without one MWCC records an implicit `int fn()` and then rejects the definition as a
    redeclaration (pl_266FC0/pl_dm_to_clr). The prototype is the draft's own signature,
    inserted after the include block; unchanged if fn is not called before its slot.
    """
    slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)
    if not slot:
        return source
    clean = re.sub(r'/\*[\s\S]*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"', lambda m: ' ' * len(m.group()), source[:slot.start()])
    if re.search(r'^[A-Za-z_][\w \t*]*[ \t*]' + re.escape(fn) + r'\s*\([^;{}]*\)\s*;', clean, re.M):
        return source
    use = re.search(r'(?<![\w.>])' + re.escape(fn) + r'\s*\(', clean)
    if not use:
        return source
    proto = re.sub(r'\s*\{\s*$', '', definition).strip() + ';\n'
    inc = [i for i in re.finditer(r'^#include .*\n', source[:use.start()], re.M)]
    at = inc[-1].end() if inc else 0
    return source[:at] + proto + source[at:]


def hoist_callee_prototypes(source, fn, body):
    """Move existing file-scope callee prototypes before an incoming draft.

    Preserve the TU's exact types, including narrow arguments and static linkage.
    Do not move declarations across conditional preprocessing boundaries or invent
    signatures from call sites. Declarations stay near the slot so local typedefs
    above it remain visible.
    """
    slot = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)
    if not slot:
        return source
    # R192: also names used as values (function pointers such as `tk_eff_set(1, 7, tk_eff_mv_window)`);
    # only file-scope prototypes after the slot are moved, so extra identifiers are harmless.
    calls = set(re.findall(r"(?<![\w.>])([A-Za-z_]\w*)\b", body[body.index("{"):])) - {fn}
    # Blank comments and literals without changing offsets or line boundaries.
    clean = re.sub(r'/\*[\s\S]*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                   lambda m: re.sub(r'[^\n]', ' ', m.group()), source)
    declarations = []
    pattern = r'^([A-Za-z_][\w \t*]*?[ \t*])(\w+)\s*\(([^;{}\n]*)\)[ \t]*;[ \t]*(?:\n|$)'
    for decl in re.finditer(pattern, clean, re.M):
        if decl.start() < slot.end() or decl[2] not in calls:
            continue
        before = clean[:decl.start()]
        if before.count('{') != before.count('}'):
            continue
        if re.search(r'^\s*#\s*(?:if|ifdef|ifndef|elif|else|endif)\b',
                     clean[slot.end():decl.start()], re.M):
            continue
        declarations.append(decl)
    to_hoist = []
    to_remove = []
    typedefs = []
    for decl in declarations:
        ret = decl.group(1)
        name = decl.group(2)
        params = decl.group(3).strip()
        between = clean[slot.end():decl.start()]
        if params and params != "void" and re.search(rf"\b{name}\s*\(\s*\)", between):
            ret_clean = " ".join(ret.replace("static", "").replace("extern", "").split())
            is_narrow_or_float = bool(re.search(r"\b(float|f32|double|s8|u8|s16|u16|char|short)\b", ret_clean)) and "*" not in ret_clean
            if not is_narrow_or_float:
                to_hoist.append(ret.rstrip() + " " + name + "();\n")
        else:
            # D17: a parameter type the TU defines only after the slot (typedef ... } sp_v3;) moves up too
            types = _later_typedef_blocks(clean, slot, decl.start(),
                                          re.findall(r'\b[A-Za-z_]\w*\b', decl.group(1) + decl.group(3)))
            if types is None:
                continue
            for a, b in types:
                if (a, b) not in typedefs:
                    typedefs.append((a, b))
            to_hoist.append(source[decl.start():decl.end()].rstrip() + "\n")
            to_remove.append((decl.start(), decl.end()))
    head = "".join(source[a:b] for a, b in sorted(typedefs))
    for a, b in sorted(to_remove + typedefs, reverse=True):
        source = source[:a] + source[b:]
    return source[:slot.start()] + head + "".join(to_hoist) + source[slot.start():]


WORD_TYPES = {"s32", "u32", "int", "unsigned int", "long", "unsigned long"}


def split_args(text):
    """Top-level comma split of a call/parameter list."""
    out, depth, cur = [], 0, ""
    for ch in text:
        depth += ch in "([{"
        depth -= ch in ")]}"
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    return out + [cur] if cur.strip() else out


def param_type(p):
    """Parameter type without its name: "PLW *arg0" -> "PLW *", "s32" -> "s32"."""
    p = " ".join(p.split())
    if p in WORD_TYPES or not re.search(r"[\w*]\s+\w+$|\*\s*\w+$", p):
        return p
    t = re.sub(r"\s*\b\w+$", "", p).strip()
    return t if t not in ("unsigned", "signed") else p  # "unsigned x": the name was the type


def cast_call_args(src, fn, old_params, signature, body):
    """R63 (s96): the TU prototype now takes the draft's parameter types. Existing
    callers outside the draft passed the old ones; cast word<->pointer arguments
    so MWCC accepts them. Both are one 32-bit register, so caller codegen is
    unchanged; narrower types are left alone (the build still checks)."""
    new_params = re.search(r"\((.*)\)", signature, re.S).group(1)
    olds, news = [param_type(p) for p in split_args(old_params)], [param_type(p) for p in split_args(new_params)]
    if len(olds) != len(news):
        return src
    casts = {}
    for i, (o, n) in enumerate(zip(olds, news)):
        if o != n and ("*" in n) != ("*" in o) and ("*" in o or o in WORD_TYPES) and ("*" in n or n in WORD_TYPES):
            casts[i] = n
    if not casts:
        return src
    at = src.index(body)
    out, pos = [], 0
    for call in re.finditer(rf"(?<![\w.>]){fn}\s*\(", src):
        start = call.end()
        line = src[src.rfind("\n", 0, call.start()) + 1:call.start()]
        if at <= call.start() < at + len(body) or re.match(r"^[A-Za-z_][\w \t*]*$", line) and not re.search(r"\b(return|if|while|else)\b", line):
            continue  # the draft itself, or a declaration/definition
        depth, end = 1, start
        while depth and end < len(src):
            depth += {"(": 1, ")": -1}.get(src[end], 0)
            end += 1
        args = split_args(src[start:end - 1])
        if len(args) != len(news):
            continue
        for i, t in casts.items():
            a = args[i].strip()
            cast = f"({t}) {a}" if re.fullmatch(r"[\w.>\-\[\]]+", a) else f"({t})({a})"
            args[i] = (" " if i else "") + cast
        out.append(src[pos:start] + ",".join(args) + ")")
        pos = end
    return "".join(out) + src[pos:]


def restore_chain_arg(src, fn, signature, body):
    """R75 (s97, seven pl* com/cmd chains): m2c dropped arg0 from the first call of
    `if ((f() == 0) && (g(arg0) == 0) ...)`. Once the draft gives f one parameter,
    pass arg0 where a sibling call on the same line already does, cast word<->pointer
    to the draft's type via cast_call_args. Same register a0; the build checks codegen."""
    params = split_args(re.search(r"\((.*)\)", signature, re.S).group(1))
    if len(params) != 1 or param_type(params[0]) == "void":
        return src
    at = src.index(body)
    out, pos = [], 0
    for call in re.finditer(rf"(?<![\w.>]){fn}\(\s*\)", src):
        if at <= call.start() < at + len(body):
            continue
        ls, le = src.rfind("\n", 0, call.start()) + 1, src.find("\n", call.end())
        line = src[ls:le if le >= 0 else len(src)]
        if not re.search(r"\b(if|while|return)\b", line) or not re.search(
                r"(?<![\w.>])(?!" + fn + r"\b)\w+\(\s*(?:\(\s*[\w ]+\*?\s*\)\s*)?arg0\s*\)", line):
            continue
        defs = list(re.finditer(r"^[A-Za-z_][^\n;=]*?\b\w+\(([^;{}()]*)\)\s*\{", src[:call.start()], re.M))
        arg0 = [p for p in split_args(defs[-1].group(1)) if re.search(r"\barg0$", p.strip())] if defs else []
        if not arg0:
            continue
        fixed = cast_call_args(f"{fn}(arg0)", fn, arg0[0], signature, "")
        out.append(src[pos:call.start()] + fixed)
        pos = call.end()
    return "".join(out) + src[pos:]


def splice_draft(src, tu, fn, draft_path):
    """_apply_one for a draft file wherever it lives (tucmp, queue re-score and integration share
    this): copies it to <tmp>/<fn>.c, points OUT there for the call, restores OUT. None if the
    draft has no definition of fn or the TU has no INCLUDE_ASM for it."""
    import tempfile
    global OUT
    old = OUT
    with tempfile.TemporaryDirectory(prefix="splice-") as folder:
        with open(f"{folder}/{fn}.c", "w") as f:
            f.write(open(draft_path).read())
        OUT = folder
        try:
            return _apply_one(src, tu, fn)
        finally:
            OUT = old


def split_helper_defs(head):
    """R222: whole file-scope function definitions a draft puts ahead of the target (static/inline helpers).
    Returns ([(name, text)], head without them); brace matching skips comments and string/char literals."""
    out, rest, pos = [], [], 0
    pat = re.compile(r"^(?![ \t#])[A-Za-z_][^\n;{}=#]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)
    while True:
        m = pat.search(head, pos)
        if not m or m.group(1) in ("if", "while", "for", "switch", "return", "sizeof"):
            break
        i, depth = m.end(), 1
        while i < len(head) and depth:
            if head.startswith("/*", i):
                i = head.find("*/", i + 2); i = len(head) if i < 0 else i + 2; continue
            if head.startswith("//", i):
                i = head.find("\n", i); i = len(head) if i < 0 else i; continue
            ch = head[i]
            if ch in "\"'":
                j = i + 1
                while j < len(head) and head[j] != ch:
                    j += 2 if head[j] == "\\" else 1
                i = j + 1; continue
            depth += {"{": 1, "}": -1}.get(ch, 0)
            i += 1
        if depth:
            break  # unbalanced: leave it to the build
        end = head.find("\n", i); end = len(head) if end < 0 else end + 1
        rest.append(head[pos:m.start()])
        out.append((m.group(1), head[m.start():end].rstrip() + "\n"))
        pos = end
    rest.append(head[pos:])
    return out, "".join(rest)


def _apply_one(s, tu, fn):
    """Return new TU source with fn's draft in place of its INCLUDE_ASM (or None)."""
    c = open(f"{OUT}/{fn}.c").read().replace(HDR, "")
    m = re.search(rf"^[^\n;]*\b{fn}\([^;]*?\)\s*\{{", c, re.M)
    knr = False
    if not m:
        m = re.search(rf"^[^\n;]*\b{fn}\([\w\s,]*\)\s*\n(?:[ \t]*[\w \t*]+?\b\w+\s*;\s*\n)+[ \t]*\{{", c, re.M)
        knr = m is not None
    if not m:
        return None
    body, head = c[m.start():], c[:m.start()]
    helpers, head = split_helper_defs(head)
    tu_defs = {n: " ".join(t.split()) for n, t in split_helper_defs(s)[0]}
    kept = []
    for name, text in helpers:  # R222: one definition per TU
        if tu_defs.get(name) == " ".join(text.split()):
            continue  # R209: the draft repeats the TU's own copy; the TU's stays
        if name == fn or name in tu_defs or re.search(rf'INCLUDE_ASM\("[^"\n]+",\s*{re.escape(name)}\);', s):
            raise ValueError(f"draft defines helper {name}(), which src/{tu}.c already has differently or as "
                             f"INCLUDE_ASM; edit that copy with tucmp --srcfile instead")
        kept.append((name, text))
    helpers = kept
    for name in SPLICE_HOIST.findall(head):
        s = hoist_tu_decl(s, fn, name)
    s = hoist_callee_prototypes(s, fn, body)
    signature = re.sub(rf"\b{fn}\([^)]*\)[\s\S]*$", fn + "() {", m.group(0)) if knr else m.group(0)
    unproto = None
    if SPLICE_UNPROTO in head and not knr:
        tu_old = re.search(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\(([^\n;{{}}()]*)\)\s*;$", s, re.M)
        unproto = unproto_signature(signature, fn, tu_old.group(1) if tu_old else None)
    s = data_to_prototype(s, fn, unproto or re.sub(r"\s*\{\s*$", "", signature).strip() + ";")
    s = add_self_prototype(s, fn, unproto[:-1] + " {" if unproto else signature)
    if unproto:
        slot_at = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', s)
        later = s[slot_at.end():] if slot_at else ""
        knr_sig = knr_definition(signature, fn)
        if knr_sig and re.search(rf"(?<![\w.>]){re.escape(fn)}\s*\(", later):
            body = knr_sig + body[len(signature):]  # callers below the slot: no prototype from the definition
    # R63 (s96 pl01/cmd_zenten_ck): the TU prototype of a callee wins over the
    # draft's; cast the draft's word/pointer arguments to the TU's parameter types.
    for callee, params in re.findall(r"^(?:extern\s+)?[\w *]+?\b(\w+)\(([^;{}()]*)\);$", head, re.M):
        tu_decl = re.search(rf"^[^\n;{{}}=]*?\b{callee}\(([^;{{}}()]*)\)\s*;", s, re.M)
        if callee != fn and tu_decl and tu_decl.group(1).strip():
            body = cast_call_args(body, callee, params, tu_decl.group(0), "")
    head = keep_forward_decls(head, drop_tu_protos(head, s, fn), s, fn)
    # Anonymous structs have distinct types even when their fields are identical.
    # Move the shared declaration above every user instead of introducing another.
    # D24: anonymous unions and scalars too (bt `extern union { u16 h[0x14]; s8 b[0x28]; } button_config_buff;`).
    for d in re.findall(r"^extern (?:struct|union) \{[^{}]*\} \w+(?:\[[^\]]*\])?;$", head, re.M):
        if d in s:
            s = s.replace(d + "\n", "")
            inc = list(re.finditer(r"^#include .*\n", s, re.M))
            at = inc[-1].end() if inc else 0
            s = s[:at] + d + "\n" + s[at:]
            head = head.replace(d, "")
    # Restore a live player argument omitted by m2c, only with a concrete TU
    # prototype and a PLW *wk parameter in this draft. The build checks codegen.
    if re.search(r"\bPLW\s*\*\s*wk\b", m.group(0)):
        for callee in set(re.findall(r"(?<![\w.>])(\w+)\(\s*\);", body)):
            if re.search(rf"^[^\n;{{}}]*\b{callee}\(\s*PLW\s*\*\s*(?:\w+)?\s*\);", s, re.M):
                body = re.sub(rf"\b{callee}\(\s*\);", callee + "(wk);", body)
    # Typed union members preserve MWCC's %lo(symbol + constant) folding;
    # pointer casts introduce a separate address calculation. Use symbol sizes,
    # never inferred array bounds, and rewrite both existing and incoming users.
    widths = dict(TYPE_SIZE)
    symbols = open("config/symbol_addrs.txt").read()
    for t, n in re.findall(r"^extern ([\w ]+?) (\w+)\[\];$", head, re.M):
        union = re.search(rf"^extern union \{{([^{{}}]*)\}} {n};$", s, re.M)
        if union:
            member = re.search(rf"\b{t} (\w+)\[", union.group(1))
            if member:
                head = head.replace(f"extern {t} {n}[];", "")
                body = re.sub(rf"(?<![\w.>]){n}\b(?!\s*\()",
                              n + "." + member.group(1), body)
                continue
        o = re.search(rf"^extern ([\w ]+?) {n}\[\];$", s, re.M)
        if not o or o.group(1) == t:
            continue
        old = o.group(1)
        size = re.search(rf"^{n}\s*=.*?//.*?size:(0x[0-9a-fA-F]+|[0-9]+)\b", symbols, re.M)
        if old not in widths or t not in widths or not size:
            continue  # unsupported clashes remain build-checked failures
        size = int(size.group(1), 0)
        if any(size % widths[x] for x in (old, t)):
            continue
        names = {"s32": "w", "s16": "h"}
        fields = {x: names.get(x, "v_" + x) for x in (old, t)}
        decl = "extern union { " + " ".join(
            f"{x} {fields[x]}[0x{size:X} / {widths[x]}];" for x in (old, t)) + f" }} {n};"
        head = head.replace(f"extern {t} {n}[];", "")
        # Exclude the declaration itself while rewriting all original uses. D16: every copy of it (esel.c
        # repeated `extern s8 CS_Train_Work[];`), or the rewrite below turns a repeat into `X.v_s8[]`.
        s = re.sub(rf"^extern {re.escape(old)} {n}\[\];$\n?", "", s, flags=re.M)
        pat = rf"(?<![\w.>]){n}\b(?!\s*\()"
        s = re.sub(pat, n + "." + fields[old], s)
        body = re.sub(pat, n + "." + fields[t], body)
        inc = list(re.finditer(r"^#include .*\n", s, re.M))
        at = inc[-1].end() if inc else 0
        s = s[:at] + decl + "\n" + s[at:]
    # R240: the TU types the symbol as a struct, or an array of structs/pointers, before the slot; the head filter
    # below would drop the draft's `extern u8 X[]` and its byte arithmetic would scale by the element size. Map
    # constant offsets to fields (keeps %lo(X+N)), divisible strides to elements, the rest a draft-typed cast.
    import match_tu_repair as tr
    slot_m = re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', s)
    for n, (t, form, line) in tr.draft_decls(head + signature + " {}", fn).items():
        d = tr.tu_decl(s, n, slot_m.start() if slot_m else len(s))
        if not d or len(d) < 4 or not slot_m or d[0] > slot_m.start() or tr.same_type(t, form, d):
            continue
        view = tr.view_of(s, n, d)
        if view is None or re.search(rf"\*\)&{re.escape(n)}\)", body):
            continue
        brace = body.index("{")
        body = body[:brace] + tr.view_rewrite(body[brace:], n, t, form, view, minimal=True)
        head = head.replace(line + "\n", "", 1) if line + "\n" in head else head.replace(line, "", 1)
    s, head, body = reconcile_typedefs(s, fn, head, body)
    new = re.sub(rf'INCLUDE_ASM\("asm/nonmatchings/[^"]+", {fn}\);\n', lambda _: body.rstrip() + "\n", s)
    if new == s:
        return None
    if '#include "plw.h"' not in new:
        new = new.replace('#include "common.h"\n', HDR, 1)
    if M2C_INC in c and M2C_INC not in new:
        new = new.replace(HDR, HDR + M2C_INC, 1)
    pre = new[:new.index(body.rstrip())]
    keep, top = [], []
    # Whole struct/union/enum blocks: the line filter below would keep only the member lines.
    for blk in re.findall(r"^(?:typedef\s+)?(?:struct|union|enum)\b[^;{}]*\{[^{}]*\}[^;{}]*;[ \t]*$", head, re.M):
        head = head.replace(blk, "", 1)
        tag = re.match(r"(?:typedef\s+)?(?:struct|union|enum)\s+(\w+)", blk)
        # R209: only a file-scope definition counts (ge.c defines struct ge_vec4 inside a function)
        if not (tag and re.search(rf"^(?:typedef\s+)?(?:struct|union|enum)\s+{tag.group(1)}\s*\{{", pre, re.M)):
            keep.append(blk)
    for l in head.splitlines():
        d = re.match(r"#define\s+(\w+)", l)
        if d and M2C_INC not in pre and not re.search(rf"#define\s+{d.group(1)}\b", pre):
            keep.append(l)  # draft inlined m2c.h; carry its macros over
            continue
        if not l.strip() or l.startswith(("#", "//", "/*", " *")):
            continue
        if l[:1] in " \t":  # R209: an indented line is no file-scope declaration (a helper body left in the head)
            continue
        # function-pointer decls: the name is inside "(*name"; else first "name(" / "name[" / "name;"
        name = re.search(r"\(\s*\*\s*(\w+)", l) or re.search(r"(\w+)\s*(\(|\[|;)", l.rsplit("}", 1)[-1])
        if not name:
            continue
        n = name.group(1)
        # only declarations visible before the draft count; later uses/definitions don't
        # R209: file-scope declarations only (ge.c declares op_argb_tbl inside a function)
        if re.search(rf"^(?![ \t])[^\n]*\b{n}\b\s*(\(|\[|;)", pre, re.M):
            continue
        later = re.search(rf"^static\b[^\n;=]*\b{n}\s*\(", new, re.M)
        l = ("static " + l.replace("extern ", "")) if later and not l.startswith("static") else l
        if re.search(rf"(?<![\w.>])\b{n}\s*\(", pre) and "(*" not in l:
            top.append(l)  # called above the draft without a declaration (implicit int): declare at file top
        else:
            keep.append(l)
    # draft callees declared/defined only further down the TU (e.g. "void f();" from an earlier apply)
    later_part = new[new.index(body.rstrip()) + len(body.rstrip()):]
    for n in sorted(set(re.findall(r"(?<![\w.>])(\w+)\s*\(", body[body.index("{"):]))):
        if n == fn or re.search(rf"\b{n}\b\s*(\(|\[|;)", pre) or any(re.search(rf"\b{n}\s*\(", k) for k in keep):
            continue
        d = re.search(rf"^((?:static\s+)?[A-Za-z_][\w \t*]*?[\s*]){n}\s*\(([^;{{}}]*)\)\s*[;{{]", later_part, re.M)
        if d and not re.match(r"\s*(if|while|for|switch|return|sizeof)\b", d.group(1)) and not re.match(r"(static\s+)?(int|s32)\s*$", d.group(1).strip() + " "):
            ret_type = d.group(1).strip()
            params = d.group(2).strip()
            # If intermediate source before this declaration has a 0-arg call, avoid parameterized prototype
            between = later_part[:d.start()]
            if params and params != "void" and re.search(rf"\b{n}\s*\(\s*\)", between):
                ret_clean = " ".join(ret_type.replace("static", "").replace("extern", "").split())
                is_narrow_or_float = bool(re.search(r"\b(float|f32|double|s8|u8|s16|u16|char|short)\b", ret_clean)) and "*" not in ret_clean
                if not is_narrow_or_float:
                    keep.append(ret_type + " " + n + "();")
            else:
                keep.append(ret_type + " " + n + "(" + params + ");")
    proto = unproto or signature.rstrip("{ \n") + ";"
    # an earlier draft's placeholder "s32 fn();" with the wrong return type: replace it
    new = re.sub(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\(\s*\)\s*;$", lambda _: proto, new, flags=re.M)
    if unproto:  # R201: TU callers keep their arguments; only the return type follows the draft
        new = re.sub(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\([^\n;{{}}()]+\)\s*;$", lambda _: proto, new, flags=re.M)
    # Use the definition signature: an unprototyped declaration conflicts with
    # narrow parameters under MWCC default argument promotions.
    if not knr and not unproto:
        old = re.search(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\(([^\n;{{}}()]+)\)\s*;$", new, re.M)
        new = re.sub(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\([^\n;{{}}()]+\)\s*;$", lambda _: proto, new, flags=re.M)
        if old:
            new = cast_call_args(new, fn, old.group(1), signature, body.rstrip())
        new = restore_chain_arg(new, fn, signature, body.rstrip())
    decl = re.search(rf"^[A-Za-z_][^\n;{{}}=]*\b{fn}\s*\([^\n;{{}}]*\)\s*;", new, re.M)
    if decl and decl.start() > new.index(body.rstrip()):
        decl = None
    pre = new[:new.index(body.rstrip())]
    if not decl and re.search(rf"\b{fn}\s*\(", pre):
        # called above the draft with no declaration (implicit int): prototype at file top
        inc = list(re.finditer(r"^#include .*\n", pre, re.M))
        at = inc[-1].end() if inc else 0
        new = new[:at] + proto + "\n" + new[at:]
    elif not decl:
        keep.append(proto)  # only when no file-scope declaration exists yet
    if top:
        inc = list(re.finditer(r"^#include .*\n", new[:new.index(body.rstrip())], re.M))
        at = inc[-1].end() if inc else 0
        new = new[:at] + "\n".join(top) + "\n" + new[at:]
    if keep or helpers:
        # right above the draft: everything earlier in the TU (m2c typedefs etc.) is visible
        b = body.rstrip()
        new = new.replace(b, "".join(x + "\n" for x in keep) + "".join(t + "\n" for _, t in helpers) + b, 1)
    return new


def function_at(offset, nm_text, base=0xFFF80):
    """Name of the text symbol containing raw-image offset (vaddr = base + offset; .main is at file offset 0x80), from `nm -n` text."""
    addr, name = base + offset, None
    for line in nm_text.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "Tt" and not parts[2].endswith(".NON_MATCHING"):
            if int(parts[0], 16) > addr:
                break
            name = parts[2]
    return name


def mismatch_reason(check_out, nm_text=""):
    """'not byte-identical: N differing bytes, first in fn at 0xOFF' from tools/check.py output."""
    m = re.search(r"MISMATCH: .*?, (\d+) differing bytes", check_out)
    off = re.search(r"off (0x[0-9a-f]+):", check_out)
    if not m:
        return "build not byte-identical: " + (check_out.strip().splitlines() or ["no check output"])[0][:150]
    where = ""
    if off:
        fn = function_at(int(off.group(1), 16), nm_text) if nm_text else None
        where = f", first at {off.group(1)}" + (f" in {fn}" if fn else "")
    return f"build not byte-identical: {m.group(1)} differing bytes{where}"


def compile_reason(out):
    """First compiler/linker error line of a failed ninja run."""
    lines = [l.strip() for l in out.splitlines() if l.strip()]
    for l in lines:
        if re.search(r"\berror\b", l, re.I) and not l.startswith("FAILED"):
            return "compile error: " + l[:200]
    return "compile error: " + (lines[-1][:200] if lines else "ninja failed")


def _build_status():
    """(ok, reason): reason is None when ok, else why the full build was rejected."""
    r = sh("ninja")
    if r.returncode:
        return False, compile_reason(r.stdout + "\n" + r.stderr)
    # "no work to do" prints no check line: run the check itself
    c = sh(f"{PY} -I tools/check.py build/SLUS_202.46 disc/SLUS_202.46")
    if "OK: byte-identical" in c.stdout:
        return True, None
    nm = sh("mipsel-linux-gnu-nm -n build/SLUS_202.46.elf").stdout
    return False, mismatch_reason(c.stdout, nm)


def _build_ok():
    return _build_status()[0]


def _fn_tables(src, fn):
    """Switch tables of an INCLUDE_ASM function in src: [(section, symbol, labels)]."""
    m = re.search(rf'INCLUDE_ASM\("(asm/nonmatchings/[^"]+)", {fn}\);', src)
    asm = m and f"{m.group(1)}/{fn}.s"
    return jtables(asm, open(asm).read()) if asm and os.path.exists(asm) else []


def _move_tables(tu_dir, tables):
    """The C draft now emits these switch tables: list them in config/c_data.txt, cut them out
    of asm/data (strip_c_data.py) and regenerate the linker script/build.ninja. Returns an undo
    function, or None if nothing to do."""
    if not tables:
        return None
    files = ["config/c_data.txt"] + [f"asm/data/{tu_dir}.{sec}.s" for sec in sorted({t[1][0] for t in tables})]
    saved = {f: open(f).read() for f in files}
    with open("config/c_data.txt", "a") as f:
        for fn, (sec, sym, _) in tables:
            f.write(f"{sym}  # {fn} switch table ({tu_dir}.{sec}, automatch)\n")
    sh(f"{PY} -I tools/strip_c_data.py config/c_data.txt asm/data")
    sh(f"{PY} configure.py")
    _DATA.clear()

    def undo():
        for f, t in saved.items():
            write_atomic(f, t)
        sh(f"{PY} configure.py")
        _DATA.clear()
    return undo


def _apply_batch(path, orig, tu, fns):
    """Apply fns to orig and build once; bisect on failure. Returns (source, kept fns)."""
    new, used, tables = orig, [], []
    for fn in fns:
        if not os.path.exists(f"{OUT}/{fn}.c"):
            print(f"{fn}: no draft in {OUT}, skipped", flush=True)
            continue  # draft missing (e.g. tried in another checkout): not logged as tried
        t = _fn_tables(orig, fn)
        n = _apply_one(new, tu, fn)
        if n:
            new, used, tables = n, used + [fn], tables + [(fn, x) for x in t]
        else:
            print(f"{fn}: REJECTED draft could not be spliced into the TU", flush=True)
    if not used:
        return orig, []
    m = re.search(r'INCLUDE_ASM\("asm/nonmatchings/([^"]+)"', orig)
    undo = _move_tables(m.group(1) if m else tu, tables)
    ok, why = False, None
    try:
        write_atomic(path, new)
        ok, why = _build_status()
    finally:  # also on Ctrl-C / errors: never leave a half-applied TU or c_data.txt behind
        if not ok:
            write_atomic(path, orig)
            if undo:
                undo()
    if ok:
        return new, used
    if len(used) == 1:
        print(f"{used[0]}: REJECTED {why}", flush=True)
        return orig, []
    h = len(used) // 2
    src, ok1 = _apply_batch(path, orig, tu, used[:h])
    src, ok2 = _apply_batch(path, src, tu, used[h:])
    return src, ok1 + ok2


def cmd_apply(a):
    """Per TU: apply all its MATCH drafts and build once; bisect when not byte-identical."""
    import fnmatch
    res = [l.split() for l in read_register(f"{OUT}/results.txt")]
    applied = set(l.split()[0] for l in open(f"{OUT}/applied.txt")) if os.path.exists(f"{OUT}/applied.txt") else set()
    only = a.only
    by_tu = {}
    for fn, tu, st, *_ in res:
        if st == "MATCH" and fnmatch.fnmatch(tu, a.tu) and (fn in only if only is not None else fn not in applied):
            by_tu.setdefault(tu, []).append(fn)
    if not _build_ok():
        sys.exit("build not byte-identical before apply; fix that first")
    ok = 0
    for i, (tu, fns) in enumerate(sorted(by_tu.items())):
        fns = list(dict.fromkeys(fns))
        path = f"src/{tu}.c"
        src, kept = _apply_batch(path, open(path).read(), tu, fns)
        write_atomic(path, src)
        with open(f"{OUT}/applied.txt", "a") as f:
            for fn in fns:
                if os.path.exists(f"{OUT}/{fn}.c"):
                    f.write(f"{fn} {tu} {'ok' if fn in kept else 'fail'}\n")
        ok += len(kept)
        print(f"[{i + 1}/{len(by_tu)}] {tu:16s} {len(kept)}/{len(fns)} ok", flush=True)
    final = _build_ok()
    print("final:", "OK: byte-identical" if final else "NOT byte-identical")
    print(f"applied {ok}")
    if not final:
        sys.exit(1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["try", "apply", "retry-changed"])
    ap.add_argument("--max", type=int, default=20,
                    help="largest function (insn count) to try; retry-changed also skips rows above it")
    ap.add_argument("--tu", default="*")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--learn", action="store_true")
    ap.add_argument("--only", help="file listing the only functions to try/apply (apply retries failures)")
    ap.add_argument("--recompile", action="store_true", help="retry-changed: also re-score every `compile` result")
    ap.add_argument("--compile-only", action="store_true",
                    help="retry-changed: only check `compile` rows (for fixes that only touch non-compiling drafts)")
    ap.add_argument("--dry", action="store_true", help="retry-changed: only list changed functions")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 2))
    a = ap.parse_args()
    a.only = set(open(a.only).read().split()) if a.only else None
    os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))  # paths are repo-relative
    with scratch_runs.scope('automatch-' + a.cmd) as run:
        previous = {k:os.environ.get(k) for k in ('MATCH_RUN_ROOT','MATCH_SCRATCH','TMPDIR','MATCH_CONTEXT_CACHE_ROOT')}
        os.environ.update(MATCH_RUN_ROOT=str(run), MATCH_SCRATCH=str(run/'cache'), TMPDIR=str(run/'cache'))
        os.environ.setdefault('MATCH_CONTEXT_CACHE_ROOT', str(Path(__file__).resolve().parent.parent/'try/cache/contexts'))
        try:
            {"try": cmd_try, "apply": cmd_apply, "retry-changed": cmd_retry_changed}[a.cmd](a)
        finally:
            for key,value in previous.items():
                if value is None: os.environ.pop(key,None)
                else: os.environ[key]=value


if __name__ == "__main__":
    main()
