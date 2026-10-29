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
from match_results import record_result
import scratch_runs
from pathlib import Path

PY = ".venv/bin/python"
OUT = "try/am"
WORK = OUT  # per-process scratch (ctx/m2c inputs); try workers get their own
HDR = '#include "common.h"\n#include "plw.h"\n'
M2C_INC = '#include "m2c.h"\n'
WIDTH = {"lb": "s8", "lbu": "u8", "sb": "s8", "lh": "s16", "lhu": "u16", "sh": "s16", "lw": "s32", "sw": "s32"}
PLW_TUS = re.compile(r"^(pl[0-9a-f]{2}|pl_|dm|nage|em_|pshl|pls|efct|pet|smoke|free14|move_|bat|win|check)")


def sh(cmd, timeout=600):
    """Run a shell command; on timeout kill its whole process group (wibo/MWCC children
    included) and return a failed result, so a hang reads as a compile/build failure."""
    p = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                         stdin=subprocess.DEVNULL, start_new_session=True)
    try:
        out, err = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        out, err = p.communicate()
        return subprocess.CompletedProcess(cmd, -signal.SIGKILL, out, err + f"\ntimeout after {timeout}s")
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


def prototypes():
    """name -> declaration, from every src/*.c (first one wins) and include/*.h."""
    decl = {}
    files = [f"src/{f}" for f in sorted(os.listdir("src")) if f.endswith(".c")]
    # TU-local typedefs (camera_1459C0.c ScrollWorkCam) are not in the shared context:
    # a decl using one makes m2c reject the whole context, so every draft fails as `m2c`
    local = set()
    for f in files:
        local |= typedef_names(open(f).read())
    hdrs = "".join(open(f"include/{h}").read() for h in os.listdir("include") if h.endswith(".h"))
    local -= typedef_names(hdrs)
    loc = re.compile(rf"\b(?:{'|'.join(sorted(local))})\b") if local else None
    for f in files:
        s = open(f).read()
        for m in list(re.finditer(r"^(?:extern )?[A-Za-z_][\w ]*?[\s*]+(\w+)\(([^;{}]*)\);", s, re.M)) + \
                 list(re.finditer(r"^extern (?:struct \{[^{}]*\} )?[^;({]*?(\w+)(\[[^\]]*\])*;", s, re.M)):
            if loc and loc.search(m.group(0)):
                continue
            decl.setdefault(m.group(1), m.group(0))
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
    if fn in decl:
        extra = "\n".join(l for l in extra.splitlines() if not re.search(rf"\b{fn}\(", l))
    body = HDR + M2C_INC + "\n".join(decl.values()) + "\n" + extra
    if plw_arg:
        # this function and the TU's other undeclared functions: guess `void f(PLW *wk)` so m2c
        # passes wk explicitly (cmpfn rejects the guess if it changes codegen)
        body += "".join(f"\nvoid {f}(PLW *wk);" for f in dict.fromkeys([fn, *tu_fns])
                    if f not in decl and not (f == fn and ret))
    open(f"{WORK}/ctx_in.c", "w").write(body + "\n")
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
    for sec, sym, words in tables:  # m2c only takes tables named jtbl_*/jpt_*/...
        out = [re.sub(rf"\b{sym}\b", f"jtbl_{sym}", l) for l in out]
        out += [f".section .{sec}", f"glabel jtbl_{sym}"] + [f".word {w}" for w in words]
    p = f"{WORK}/m2c_in.s"
    open(p, "w").write("\n".join(out) + "\n")
    return p


CLOB = f"{OUT}/call_clobbers.json"  # tools/call_clobbers.py; read by the local m2c patch


def m2c(asm, clob=False):
    env = f"M2C_CALL_CLOBBERS={shlex.quote(CLOB)} " if clob else ""
    flags = ['-t', 'mipsel-gcc-c', '--valid-syntax']
    cache_root = os.environ.get('MATCH_CONTEXT_CACHE_ROOT')
    if cache_root:
        import scratch_context_cache as cache
        with cache.context(cache_root, Path(WORK) / 'ctx.h', cache.tool_key(Path(__file__).resolve().parent.parent), flags,
                           Path(WORK) / 'context-ref.json') as context_path:
            r = sh(f"{env}{PY} tools/m2c/m2c.py -t mipsel-gcc-c --valid-syntax --context {shlex.quote(str(context_path))} {shlex.quote(m2c_asm(asm))}")
    else:
        r = sh(f"{env}{PY} tools/m2c/m2c.py -t mipsel-gcc-c --valid-syntax --context {shlex.quote(WORK + '/ctx.h')} {shlex.quote(m2c_asm(asm))}")
    return r.stdout


def _balanced(t):
    d = 0
    for c in t:
        d += (c == "(") - (c == ")")
        if d < 0:
            return False
    return d == 0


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
    # a callee "argument" that is just the switch table address left in $aN: no argument
    for f in set(re.findall(r"(\w+)\([^()]*&?jtbl_\w+", code)):
        code = re.sub(rf"^([^=\n]*\b{f})\([^)]*\);(.*)$", r"\1();\2", code, flags=re.M)  # prototype
        code = re.sub(rf"\b{f}\(&?jtbl_\w+\)", f"{f}()", code)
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
            size = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}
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
    size = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}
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
            size = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4}.get(m.group(2), 4)
            known[int(m.group(1), 16)] = size * int(m.group(5) or 1)
    added = 0
    for o in offs:
        m = re.search(rf"\b(l[bhw]u?|s[bhw])\s+\$\w+, {o:#X}\(".replace("0X", "0x"), text)
        if not m or m.group(1) not in WIDTH:
            continue
        t = WIDTH[m.group(1)]
        sz = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4}[t]
        if o % sz or any(k < o + sz and o < k + n for k, n in known.items()):
            continue  # misaligned or overlaps a known field
        lines.append(f"0x{o:03X} {t} unk_{o:03X}            # automatch: {m.group(1)} in {os.path.basename(asm)[:-2]}")
        known[o] = sz
        added += 1
    if added:
        hdr = [l for l in lines if not re.match(r"0x", l)]
        flds = sorted((l for l in lines if re.match(r"0x", l)), key=lambda l: int(l.split()[0], 16))
        orig, orig_h = open(path).read(), open("include/plw.h").read()
        open(path, "w").write("\n".join(hdr + flds) + "\n")
        if sh(f"{PY} tools/gen_struct.py include/plw.h").returncode:
            # gen_struct rejected the new fields: put PLW.txt/plw.h back, learn nothing
            open(path, "w").write(orig)
            open("include/plw.h", "w").write(orig_h)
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
    src = f"{OUT}/{fn}.c"
    code = _need_m2c_h(code)
    for _ in range(10):
        open(src, "w").write(code)
        r = sh(f"{PY} tools/cmpfn.py {shlex.quote(asm)} {shlex.quote(src)} '-c -O3,p'")
        if not r.returncode:
            break
        code2 = cast_repair(code, r.stdout)
        if code2 is None:
            return "compile", 2, code
        code = code2
    else:
        return "compile", 2, code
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
    width = {"u8": 1, "s8": 1, "s16": 2, "u16": 2}[element]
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
    out = code
    for m in reversed(list(re.finditer(r"^( +)(\w+) = ([^;\n]+);\n\1if \([^\n]+\) \{\n\1    \2 = [^;\n]+;\n", code, re.M))):
        end = _brace_end(code, code.rindex("{", m.start(), m.end()))
        if end is None or code[end:end + 5] == " else" or code[end:].startswith("\n" + m.group(1) + "else"):
            continue
        ind, x, a = m.group(1), m.group(2), m.group(3)
        out = out[:m.start()] + code[m.start() + len(f"{ind}{x} = {a};\n"):end] + f" else {{\n{ind}    {x} = {a};\n{ind}}}" + out[end:]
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
    out = pat.sub(rep, code)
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
    out = pat.sub(rep, code)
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
    if not m or re.search(r"\b(for|while|do|switch)\b", m.group(2)) or "return;" not in m.group(2):
        return None
    return code[:m.start(2)] + re.sub(r"^(\s+)return;$", r"\1break;", m.group(2), flags=re.M) + code[m.end(2):]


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
                for c in [code] + ([default_last(code), compound(code), field_alias(code), const_store_view(code), drop_self_casts(code), switch_break(code), guard_switch(code), dup_return(code), ne_chain_switch(code), scaled_loads(code), scalar_table(code), scalar_table(code, "s8"), scalar_table(code, "s16"), scalar_table(code, "u16"), chained_store(code), chained_store(code, True), add_wk_arg(code), tbl_wk_arg(code), sink_store(code), plw_byte_off(code), global_view(code), cast_deref(code), u8_tbl_word(code), u8_tbl_word(code, "s16"), goto_return(code), default_else(code), default_else_block(code), ternary_if(code), if_ternary(code), hoist_ptr(code), wk_sole_arg(code), ge_gt(code), ge_gt(code, True), goto_tail(code), sink_after_else(code), drop_dup_ret(code), pair_table(code), rec_table(code), fp_protos(code), goto_store_sink(code), goto_dup_stmt(code), flip_cmp(code), assign_in_if(code), neg_const(code), gt_m1(code), plw_params(code), sdiv_pow2(code), u8_view(code), u8_inc(code), u8_dec(code), ne_chain_case(code), const_args(code, asm_text), trim_args(code, vdecl), *switch_sort_variants(code), *ternary_flip_variants(code)] if code else []):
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
        open(f"{OUT}/{fn}.c", "w").write(best[2])
        if best[3]:  # pre-score draft (before m2c.h/cast_repair): what retry-changed compares
            open(f"{OUT}/{fn}.draft", "w").write(best[3])
    return best[1]


_W = {}


def _worker_init(learn):
    global WORK
    WORK = os.path.join(os.environ.get("MATCH_SCRATCH", OUT), f"w{os.getpid()}")
    os.makedirs(WORK, exist_ok=True)
    _W["decl"], _W["learn"] = prototypes(), learn


def _try_job(job):
    fn, tu, asm, cnt, tu_fns = job
    try:
        st = try_one(_W["decl"], fn, tu, asm, _W["learn"], tu_fns)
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
    if os.path.exists(res):
        done = {l.split()[0] for l in open(res) if l.strip()}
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
        if try_one(_W["decl"], fn, tu, asm, False, tu_fns, drafts) == "asm":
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
    rows = [l.split() for l in open(res) if l.strip()]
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
    calls = set(re.findall(r"(?<![\w.>])(\w+)\s*\(", body[body.index("{"):])) - {fn}
    # Blank comments and literals without changing offsets or line boundaries.
    clean = re.sub(r'/\*[\s\S]*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                   lambda m: re.sub(r'[^\n]', ' ', m.group()), source)
    declarations = []
    pattern = r'^([A-Za-z_][\w \t*]*?[ \t*])(\w+)\s*\([^;{}\n]*\)[ \t]*;[ \t]*(?:\n|$)'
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
    moved = ''.join(source[d.start():d.end()].rstrip() + '\n' for d in declarations)
    for decl in reversed(declarations):
        source = source[:decl.start()] + source[decl.end():]
    return source[:slot.start()] + moved + source[slot.start():]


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


def _apply_one(s, tu, fn):
    """Return new TU source with fn's draft in place of its INCLUDE_ASM (or None)."""
    c = open(f"{OUT}/{fn}.c").read().replace(HDR, "")
    m = re.search(rf"^[^\n;]*\b{fn}\([^;]*?\)\s*\{{", c, re.M)
    if not m:
        return None
    body, head = c[m.start():], c[:m.start()]
    s = hoist_callee_prototypes(s, fn, body)
    # R63 (s96 pl01/cmd_zenten_ck): the TU prototype of a callee wins over the
    # draft's; cast the draft's word/pointer arguments to the TU's parameter types.
    for callee, params in re.findall(r"^(?:extern\s+)?[\w *]+?\b(\w+)\(([^;{}()]*)\);$", head, re.M):
        tu_decl = re.search(rf"^[^\n;{{}}=]*?\b{callee}\(([^;{{}}()]*)\)\s*;", s, re.M)
        if callee != fn and tu_decl and tu_decl.group(1).strip():
            body = cast_call_args(body, callee, params, tu_decl.group(0), "")
    head = drop_tu_protos(head, s, fn)
    # Anonymous structs have distinct types even when their fields are identical.
    # Move the shared declaration above every user instead of introducing another.
    for d in re.findall(r"^extern struct \{[^{}]*\} \w+\[[^\]]*\];$", head, re.M):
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
    widths = {"s8": 1, "u8": 1, "s16": 2, "u16": 2,
              "s32": 4, "u32": 4, "f32": 4, "s64": 8, "u64": 8}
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
        # Exclude the declaration itself while rewriting all original uses.
        s = s[:o.start()] + s[o.end():]
        pat = rf"(?<![\w.>]){n}\b(?!\s*\()"
        s = re.sub(pat, n + "." + fields[old], s)
        body = re.sub(pat, n + "." + fields[t], body)
        inc = list(re.finditer(r"^#include .*\n", s, re.M))
        at = inc[-1].end() if inc else 0
        s = s[:at] + decl + "\n" + s[at:]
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
        if not (tag and re.search(rf"\b(?:struct|union|enum)\s+{tag.group(1)}\s*\{{", pre)):
            keep.append(blk)
    for l in head.splitlines():
        d = re.match(r"#define\s+(\w+)", l)
        if d and M2C_INC not in pre and not re.search(rf"#define\s+{d.group(1)}\b", pre):
            keep.append(l)  # draft inlined m2c.h; carry its macros over
            continue
        if not l.strip() or l.startswith(("#", "//", "/*", " *")):
            continue
        # function-pointer decls: the name is inside "(*name"; else first "name(" / "name[" / "name;"
        name = re.search(r"\(\s*\*\s*(\w+)", l) or re.search(r"(\w+)\s*(\(|\[|;)", l.rsplit("}", 1)[-1])
        if not name:
            continue
        n = name.group(1)
        # only declarations visible before the draft count; later uses/definitions don't
        if re.search(rf"\b{n}\b\s*(\(|\[|;)", pre):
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
        d = re.search(rf"^((?:static\s+)?[A-Za-z_][\w \t*]*?[\s*]){n}\s*\([^;{{}}]*\)\s*[;{{]", later_part, re.M)
        if d and not re.match(r"\s*(if|while|for|switch|return|sizeof)\b", d.group(1)) and not re.match(r"(static\s+)?(int|s32)\s*$", d.group(1).strip() + " "):
            keep.append(d.group(1).strip() + " " + n + "();")
    proto = m.group(0).rstrip("{ \n") + ";"
    # an earlier draft's placeholder "s32 fn();" with the wrong return type: replace it
    new = re.sub(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\(\s*\)\s*;$", lambda _: proto, new, flags=re.M)
    # Use the definition signature: an unprototyped declaration conflicts with
    # narrow parameters under MWCC default argument promotions.
    old = re.search(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\(([^\n;{{}}()]+)\)\s*;$", new, re.M)
    new = re.sub(rf"^[A-Za-z_][^\n;{{}}=(]*\b{fn}\s*\([^\n;{{}}()]+\)\s*;$", lambda _: proto, new, flags=re.M)
    if old:
        new = cast_call_args(new, fn, old.group(1), m.group(0), body.rstrip())
    new = restore_chain_arg(new, fn, m.group(0), body.rstrip())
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
    if keep:
        # right above the draft: everything earlier in the TU (m2c typedefs etc.) is visible
        b = body.rstrip()
        new = new.replace(b, "\n".join(keep) + "\n" + b, 1)
    return new


def _build_ok():
    r = sh("ninja")
    if r.returncode:
        return False
    # "no work to do" prints no check line: run the check itself
    return "OK: byte-identical" in sh(f"{PY} -I tools/check.py build/SLUS_202.46 disc/SLUS_202.46").stdout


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
            open(f, "w").write(t)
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
    if not used:
        return orig, []
    m = re.search(r'INCLUDE_ASM\("asm/nonmatchings/([^"]+)"', orig)
    undo = _move_tables(m.group(1) if m else tu, tables)
    ok = False
    try:
        open(path, "w").write(new)
        ok = _build_ok()
    finally:  # also on Ctrl-C / errors: never leave a half-applied TU or c_data.txt behind
        if not ok:
            open(path, "w").write(orig)
            if undo:
                undo()
    if ok:
        return new, used
    if len(used) == 1:
        return orig, []
    h = len(used) // 2
    src, ok1 = _apply_batch(path, orig, tu, used[:h])
    src, ok2 = _apply_batch(path, src, tu, used[h:])
    return src, ok1 + ok2


def cmd_apply(a):
    """Per TU: apply all its MATCH drafts and build once; bisect when not byte-identical."""
    import fnmatch
    res = [l.split() for l in open(f"{OUT}/results.txt")]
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
        open(path, "w").write(src)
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
