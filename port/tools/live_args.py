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


def first_param_type(params):
    """Type text of the first parameter ('' if none)."""
    p = params.strip()
    if not p or p == "void":
        return ""
    return re.sub(r'\w+\s*(\[[^\]]*\])?$', "", p.split(",")[0].strip()).strip()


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


SHIMS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "shims")


def shim_texts():
    """The port shims: a host body that takes arguments stands for a PS2 function that read them, so a 0-arg call
    to it passes the live $a0 too (P158: CpSnd_stream_play -> sdStreamStartN, the stream number)."""
    return [open(os.path.join(SHIMS, fn)).read() for fn in sorted(os.listdir(SHIMS)) if fn.endswith(".c")]


# P157: game host bodies linked into the wasm slice (tools/wasm_boot.sh). A body that takes the work stands for an
# asm function that read the caller's $a0 (CS_PauseMove072 inside CS_PauseMove07(arg0)), as for the shims.
GAME_HOLES = ("ar_holes.c", "net_holes.c", "draw2d_holes.c", "cs_holes.c")


def game_hole_texts():
    game = os.path.join(SHIMS, "..", "game")
    return [open(os.path.join(game, fn)).read() for fn in GAME_HOLES]


def callees(src_dir):
    texts = [open(os.path.join(src_dir, fn)).read() for fn in source_files(src_dir) if fn.endswith(".c")]
    return forwarder_names(texts, names_in(texts + shim_texts() + game_hole_texts()), header_functions())


# P185: how many integer registers ($a0..$a3) each function defined with parameters reads, for forwarders
# (names_in fills it; forwarder_names adds the forwarders). A name missing here counts as 1.
ARITY = {}


def int_arity(params):
    """The leading parameters passed in $a0..$a3 (up to the first float one, which is in $f12+), at least 1."""
    n = 0
    for p in params.split(",")[:4]:
        if FLOAT_TYPE.match(first_param_type(p)) or "..." in p:
            break
        n += 1
    return max(n, 1)


def names_in(texts):
    """Functions defined with >= 1 parameter: prototype definitions (non-static) and K&R definitions (P65)."""
    out = set()
    for body in texts:
        for m in DEF.finditer(body):
            if first_param(m.group(2)):
                out.add(m.group(1))
                ARITY[m.group(1)] = max(ARITY.get(m.group(1), 1), int_arity(m.group(2)))
        out |= {m.group(1) for m in KR_DEF.finditer(body) if not m.group(0).startswith("static")}
    return out


def kr_first_param(m):
    """First parameter of a K&R definition `T f(a, b) T1 a; T2 b; {` (KR_DEF match), None if its declared type is a
    float (it arrives in $f12, not $a0). P211: pl15 sp8_rate_sub(arg0) PLW *arg0; called pl_jump_sub() unrewritten."""
    name = m.group(2).split(",")[0].strip()
    decls = m.group(0)[m.end(2) - m.start() + 1:]
    d = re.search(r'([^;{}]*)\b%s\b[^;]*;' % re.escape(name), decls)
    return None if d and FLOAT_TYPE.match(d.group(1).strip().rstrip("*").strip()) else name


def bodies(text):
    """Yield (body_start, body_end, first_param) for each top-level function definition (static ones too, P167),
    K&R definitions included (P211)."""
    defs = [(m, first_param(m.group(2))) for m in ALLDEF.finditer(text)]
    defs += [(m, kr_first_param(m)) for m in KR_DEF.finditer(text)]
    for m, p0 in sorted(defs, key=lambda d: d[0].start()):
        i, depth = m.end(), 1
        while depth and i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        yield m.end(), i, p0, m.group(1)


def tu_names(text, names):
    """P167: the TU's own static functions with parameters join the callee set (cmd.c btn_check_next ->
    check_until(): `static` is still the EE's $a0), and a name this TU defines without parameters leaves it."""
    own = {m.group(1): bool(first_param(m.group(2))) for m in ALLDEF.finditer(text)}
    own.update({m.group(1): True for m in KR_DEF.finditer(text)})
    return (set(names) | {n for n, has in own.items() if has}) - {n for n, has in own.items() if not has}


def rewrite(text, names):
    names = tu_names(text, names)
    sites, out, last = [], [], 0
    call0 = re.compile(r'\b(%s)\(\s*\)' % "|".join(sorted(names, key=len, reverse=True)))
    anycall = re.compile(r'\b(?!if\b|while\b|for\b|switch\b|return\b|sizeof\b)\w+\s*\(')
    for start, end, p0, fname in bodies(text):
        if not p0:
            continue
        body = text[start:end]
        for m in call0.finditer(body):
            if DECL_PREFIX.match(body[body.rfind("\n", 0, m.start()) + 1:m.start()]):
                continue   # P161: a block-scope declaration `extern s32 f();`, not a call
            clobbered = bool(anycall.search(body, 0, m.start()))
            line = text.count("\n", 0, start + m.start()) + 1
            sites.append((line, fname, m.group(1), p0, clobbered))
            out.append(text[last:start + m.start()])
            out.append("%s(%s)" % (m.group(1), p0))
            last = start + m.end()
    out.append(text[last:])
    text = "".join(out)
    for name in {s[2] for s in sites}:   # P167: a TU prototype `f(void);` (ad_35E570 Push_work) would reject the argument
        text = re.sub(r'\b(%s)\s*\(\s*void\s*\)(\s*;)' % re.escape(name), r'\1()\2', text)
    return text, sites


FLOAT_TYPE = re.compile(r'^(?:const\s+)?(?:f32|f64|float|double)$')


INDIRECT0 = re.compile(r'\w+\s*\[[^;]*\]\s*\(\s*\)')
FIRST_CALL = re.compile(r'\b(?!if\b|while\b|for\b|switch\b|return\b|sizeof\b)\w+\s*[\[(]')


def rewrite_indirect(text, header=frozenset()):
    """P167: 0-arg calls through a function-pointer table or pointer, `tbl[i]()` / `(*p)()`, inside a function whose
    first parameter is an integer or pointer: the EE callee finds the caller's $a0 (st05_wk_move ->
    st05_wk_jmp_tbl__38[...]() -> st05_00_move(wk) writes wk+2); natively fpcast-emu passed 0. Pass the first
    parameter, as rewrite() does for direct calls. A float first parameter arrives in $f12, not $a0: skipped.
    A function without parameters whose first call is such a table call passes its own live $a0 on
    (stage_wk_move(void) { stage_wk_jmp_tbl__170[stage_type](); }, called by Work_move with the work): it gets a
    K&R parameter `port_a0` (old-style, so argless callers still compile) unless the host plw.h declares it."""
    # tables declared `(*tbl[])(void)` (ad_item00_jmp__90): the EE callee still sees $a0; unprototype them
    text = re.sub(r'(\(\s*\*\s*\w+\s*\[[^\]]*\]\s*\))\s*\(\s*void\s*\)', r'\1()', text)
    sites, out, last, passthrough = [], [], 0, []
    for m in ALLDEF.finditer(text):   # static callers too: same EE register
        p0 = first_param(m.group(2))
        if p0 and FLOAT_TYPE.match(first_param_type(m.group(2))):
            continue
        start = m.end()
        i, depth = start, 1
        while depth and i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        end = i
        if not p0:
            first = FIRST_CALL.search(text, start, end)
            if (not first or not INDIRECT0.match(text, first.start()) or m.group(1) in header
                    or m.start() < last or text[m.start(2) - 1] != "("):
                continue
            p0 = "port_a0"
            passthrough.append(m.group(1))
            out.append(text[last:m.start(2) - 1])
            out.append("(port_a0) s32 port_a0;")
            last = m.end(2) + 1
        for c in re.finditer(r'([\])])\s*\(\s*\)', text[start:end]):
            close = start + c.start(1)
            pair = {"]": "[", ")": "("}[text[close]]
            j, d = close, 0
            while j >= start:
                ch = text[j]
                if ch in ")]":
                    d += 1
                elif ch in "([":
                    d -= 1
                    if d == 0:
                        break
                j -= 1
            if j < start or text[j] != pair:
                continue
            inner = text[j + 1:close].strip()
            if pair == "[":
                k = j
                while k > start and (text[k - 1].isalnum() or text[k - 1] == "_"):
                    k -= 1
                if k == j or not inner:
                    continue   # not ident[...], or a declaration `tbl[]`
                head = k
            else:
                if not inner.startswith("*") or not inner.replace("*", "").strip():
                    continue   # f(x)() or the `(*)` / `(**)` of a cast type
                head = j
            if DECL_PREFIX.match(text[text.rfind("\n", 0, head) + 1:head]):
                continue   # a block-scope declaration `void (*p)();`
            at = start + c.end() - 1   # the closing ')' of the empty argument list
            if at < last:
                continue
            sites.append((text.count("\n", 0, at) + 1, m.group(1), text[head:close + 1], p0))
            out.append(text[last:at])
            out.append(p0)
            last = at
    out.append(text[last:])
    text = "".join(out)
    for name in passthrough:   # same-TU prototypes `f(void);` would conflict with the K&R definition
        text = re.sub(r'\b(%s)\s*\(\s*void\s*\)(\s*;)' % re.escape(name), r'\1()\2', text)
    return text, sites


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


# P65: further MWCC-accepted constructs that clang rejects, fixed only in the native copy.
ALLDEF = re.compile(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\(([^()]*)\)\s*\{', re.M)
STATIC_DECL = re.compile(r'^static\s+(?!asm\b)[\w \t\*]*?\b(\w+)\(([^()]*)\)\s*[;{]', re.M)


def drop_asm_decls(text):
    """MWCC `asm` functions: an asm-bodied definition drops out like INCLUDE_ASM (its body is not C), and
    `static asm` declarations become plain extern prototypes, so the slice's hole stubs can supply the name."""
    out, last = [], 0
    for m in re.finditer(r'^(?:static\s+)?asm\s+(?!volatile\b)[A-Za-z_][^;{}()]*\([^(){};]*\)\s*\{', text, re.M):
        i, depth = m.end(), 1
        while depth and i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        out.append(text[last:m.start()])
        out.append("\n" * text.count("\n", m.start(), i))   # keep line numbers
        last = i
    out.append(text[last:])
    return re.sub(r'^(?:static\s+)?asm\s+(?!volatile\b)([A-Za-z_][^;{}()]*\([^(){};]*\)\s*;)', r'\1', "".join(out), flags=re.M)


def hoist_static(text):
    """A static function used before its static declaration was implicitly extern: clang rejects the later
    static. Repeat each such declaration (prototype form) just before the top-level definition holding the
    first use, so the types it names are already declared."""
    defs = [(m.start(), m.end()) for m in ALLDEF.finditer(text)]
    inserts, done = {}, set()
    for m in STATIC_DECL.finditer(text):
        name = m.group(1)
        if name in done:
            continue
        done.add(name)
        use = re.search(r'\b%s\s*\(' % re.escape(name), text[:m.start()])
        if not use:
            continue
        owner = [d for d in defs if d[0] <= use.start()]
        if not owner:
            continue
        at = text.rfind("\n", 0, owner[-1][0]) + 1
        inserts.setdefault(at, []).append(text[m.start():m.end() - 1].rstrip() + ";  /* P65 native: hoisted */\n")
    for at in sorted(inserts, reverse=True):
        text = text[:at] + "".join(inserts[at]) + text[at:]
    return text


PROTO = re.compile(r'^[ \t]*(?:extern\s+|static\s+)?[A-Za-z_][\w \t\*]*?\b(\w+)\(([^()]*)\)\s*;', re.M)
DECL_PREFIX = re.compile(r'^\s*(?!return\b|else\b|case\b|do\b)[A-Za-z_][\w\s\*]*[\s\*]$')


def local_counts(text):
    """(position, count) of each declaration clang checks calls against: prototyped declarations and
    definitions (prototype or K&R). Unprototyped `f()` declarations are not checked and are skipped."""
    seen = {}
    def add(name, at, params, kr=False):
        params = params.strip()
        if "..." in params or (not kr and not params):
            return
        n = len(params.split(",")) if kr else (0 if params == "void" else len(params.split(",")))
        seen.setdefault(name, []).append((at, n))
    for m in ALLDEF.finditer(text):
        add(m.group(1), m.start(), m.group(2))
    for m in KR_DEF.finditer(text):
        add(m.group(1), m.start(), m.group(2), kr=True)
    for m in PROTO.finditer(text):
        add(m.group(1), m.start(), m.group(2))
    return {k: sorted(v) for k, v in seen.items()}


def in_scope(decls, at):
    """Parameter count of the last checked declaration before `at` (None: clang does not check the call)."""
    n = None
    for pos, count in decls:
        if pos >= at:
            break
        n = count
    return n


def pad_args(text, tu):
    """Calls inside function bodies with fewer arguments than the in-scope declaration get the missing ones
    as port_live_arg("tu:line"): the PS2 passed whatever the register held, the host logs the site."""
    counts = local_counts(text)
    out, last = [], 0
    for m in ALLDEF.finditer(text):
        start = m.end()
        i, depth = start, 1
        while depth and i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        body_end = i
        for c in re.finditer(r'\b(\w+)\s*\(', text[start:body_end]):
            name, at = c.group(1), start + c.start()
            need = in_scope(counts.get(name, ()), at)
            if not need or at < last:
                continue
            if DECL_PREFIX.match(text[text.rfind("\n", 0, at) + 1:at]):
                continue   # a local declaration, not a call
            j, depth, commas, k = start + c.end(), 1, 0, start + c.end()
            while depth and j < body_end:
                ch = text[j]
                depth += {"(": 1, ")": -1}.get(ch, 0)
                if ch == "," and depth == 1:
                    commas += 1
                j += 1
            have = 0 if not text[k:j - 1].strip() else commas + 1
            if have >= need:
                continue
            line = text.count("\n", 0, k) + 1
            out.append(text[last:j - 1])
            out.append((", " if have else "") + ", ".join('port_live_arg("%s:%d")' % (tu, line) for _ in range(need - have)))
            last = j - 1
    out.append(text[last:])
    return "".join(out)


def drop_late_protos(text):
    """File-scope prototypes after the TU's own definition of that name (MWCC accepts a conflicting one;
    the definition already declares it) are blanked, keeping line numbers."""
    defined = {}
    for m in list(ALLDEF.finditer(text)) + list(KR_DEF.finditer(text)):
        defined.setdefault(m.group(1), m.start())
        defined[m.group(1)] = min(defined[m.group(1)], m.start())
    def keep(m):
        at = defined.get(m.group(1))
        return m.group(0) if at is None or m.start() < at or m.group(0).startswith((" ", "\t")) else ""
    return PROTO.sub(keep, text)


MWCC_VARARGS = re.compile(r'(\w+)\s*=\s*\(char \*\)__builtin_next_arg\((\w+)\)\s*-\s*[^;]*__builtin_args_info[^;]*;')


def host_varargs(text):
    """MWCC's va_start expansion -> the host builtin on the same `char *` (valid where va_list is char *)."""
    return MWCC_VARARGS.sub(
        r'_Static_assert(sizeof(__builtin_va_list) == sizeof(char *), "P65: MWCC varargs need a char * va_list"); '
        r'__builtin_va_start(*(__builtin_va_list *)&\1, \2);', text)


# P212: variadic functions defined outside src/ (libc). Under wasm32 a variadic call passes its fixed arguments and
# then one pointer to a buffer of the rest; an unprototyped call passes every argument directly, and wasm_link's
# adapter for it forwarded only three (replay.c Replay_record called sprintf with 6, undeclared).
HOST_VARIADIC = {
    "sprintf": "int sprintf(char *, const char *, ...);",
    "printf": "int printf(const char *, ...);",
}


def variadic_protos(text):
    """Prototypes for the HOST_VARIADIC names this TU calls but never declares (prepended before #line)."""
    out = []
    for name, proto in HOST_VARIADIC.items():
        if re.search(r'\b%s\s*\(' % name, text) and not any(m.group(1) == name for m in PROTO.finditer(text)):
            out.append(proto + "  /* P212: undeclared variadic call */\n")
    return "".join(out)


# P217: the tracked header, not its copy in port/build/hostinc, which a fresh checkout lacks (the module then differed)
PLW_H = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "include", "plw.h")


def forwarders(text, names, header=frozenset()):
    """P157: functions without parameters whose first call is a 0-argument call to a function that takes one: the
    EE callee reads the wrapper's own live $a0 (ef_179D00.c `ef_piyo_ers(void) { Push_work(); }`, reached through
    ef_piyo_jmp_tbl__54 with the effect work in $a0; natively Push_work got 0 and pushed a null node, P157).
    Yields (match, callee) for each; names the host plw.h declares are left alone (a K&R definition would
    conflict with the prototype), as in rewrite_indirect."""
    for m in ALLDEF.finditer(text):
        if first_param(m.group(2)) or m.group(1) in header or text[m.start(2) - 1] != "(":
            continue
        start = m.end()
        i, depth = start, 1
        while depth and i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        for c in FIRST_CALL.finditer(text, start, i):
            if DECL_PREFIX.match(text[text.rfind("\n", 0, c.start()) + 1:c.start()]):
                continue   # a block-scope declaration, not a call
            call = re.compile(r'(\w+)\(\s*\)').match(text, c.start())
            if call and call.group(1) in names and call.group(1) != m.group(1):
                yield m, call
            break


def forwarder_names(texts, names, header=frozenset()):
    """names plus every forwarder in texts, to a fixed point (a wrapper of a wrapper)."""
    names = set(names)
    while True:
        found = [(m.group(1), call.group(1)) for t in texts for m, call in forwarders(t, names, header)]
        new = {f for f, _ in found} - names
        for f, callee in found:    # P185: a forwarder reads as many registers as what it forwards to
            ARITY[f] = max(ARITY.get(f, 1), ARITY.get(callee, 1))
        if not new:
            return names
        names |= new


def pass_forwarded(text, names, header=frozenset()):
    """Give each forwarder K&R parameters `port_a0`.. (old-style, so argless callers still compile) and pass them to
    the forwarded call (rewrite() does not see K&R definitions). Same-TU prototypes `f(void);` become `f();`, the
    forwarded callee's too (TD-103: flmatmul33 `extern void mflRelease(void);` rejected the argument).
    P185: as many as the callee reads ($a0..$a3, ARITY): cmd.c `cmd_6321463214p_check(void)` forwards the caller's
    `wk` and command buffer to `cmd_632163214p_check(a0, a1)`; with $a0 only the buffer was 0 and command_check wrote
    address 5 (Dhalsim, Nakoruru, Kyosuke, Athena, Chang stopped before the fight)."""
    out, last, done = [], 0, []
    for m, call in forwarders(text, tu_names(text, names), header):
        regs = ["port_a%d" % k for k in range(ARITY.get(call.group(1), 1))]
        out.append(text[last:m.start(2) - 1])
        out.append("(%s) %s" % (", ".join(regs), " ".join("s32 %s;" % r for r in regs)))
        out.append(text[m.end(2) + 1:call.end() - 1])
        out.append(", ".join(regs))
        last = call.end() - 1
        done += [m.group(1), call.group(1)]
    out.append(text[last:])
    text = "".join(out)
    for name in sorted(set(done)):
        text = re.sub(r'\b(%s)\s*\(\s*void\s*\)(\s*;)' % re.escape(name), r'\1()\2', text)
    return text


def header_functions():
    """Function names plw.h declares (visible in every TU)."""
    with open(PLW_H) as f:
        return set(re.findall(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\([^()]*\)\s*;', f.read(), re.M))


def rename_conflicting_statics(text, header):
    """A static function whose name is also declared non-static (by plw.h, or earlier at file scope in this
    TU) is renamed throughout the TU: static linkage is TU-local, so the copy behaves the same."""
    for m in list(STATIC_DECL.finditer(text)):
        name = m.group(1)
        earlier = re.search(r'^(?!static\b)[A-Za-z_][\w \t\*]*?\b%s\s*\(' % re.escape(name), text[:m.start()], re.M)
        if name in header or earlier:
            text = re.sub(r'\b%s\b' % re.escape(name), name + "__tu_static", text)
    return text


BLOCK_PROTO = re.compile(r'^([ \t]+)(?:extern\s+)?[A-Za-z_][\w \t\*]*?\b(\w+)\(([^()]*)\)\s*;[ \t]*$', re.M)


STATEMENT_WORDS = ("return", "else", "do", "goto", "case", "default")


def drop_block_protos(text, header):
    """Block-scope function prototypes only steer type checking; MWCC accepts ones that conflict with the
    file-scope (or plw.h) declaration. Blank those whose name is declared at file scope or in plw.h."""
    filescope = set(m.group(1) for m in PROTO.finditer(text) if not m.group(0)[:1].isspace())
    filescope |= {m.group(1) for m in ALLDEF.finditer(text)} | {m.group(1) for m in KR_DEF.finditer(text)}
    def keep(m):
        if m.group(2) in ("if", "while", "for", "switch", "return", "sizeof"):
            return m.group(0)
        # P164: `return f(a, b);` (or `else f(a);`) is a statement, not a prototype whose type is `return`
        if m.group(0).split()[0] in STATEMENT_WORDS:
            return m.group(0)
        return "" if (m.group(2) in filescope or m.group(2) in header) else m.group(0)
    return BLOCK_PROTO.sub(keep, text)


LIVE_DECL = "long port_live_arg(const char *site);  /* P65: port/game/live_arg.c */\n"


def native_copy(text, names, tu, path):
    """Full native copy: declarations first, then #line so diagnostics keep src/ line numbers."""
    header = header_functions()
    text = drop_block_protos(rename_conflicting_statics(drop_asm_decls(text), header), header)
    text = host_varargs(drop_late_protos(hoist_static(text)))
    text = pass_forwarded(text, names, header)
    text, _ = rewrite(trim_kr(text), names)
    text, _ = rewrite_indirect(text, header)
    text = pad_args(text, tu)
    return ((LIVE_DECL if "port_live_arg(" in text else "") + variadic_protos(text)
            + '#line 1 "%s"\n' % path + text)


def main():
    src = sys.argv[1]
    if sys.argv[2] == "--all":
        # One snapshot also prevents a matching job's temporary drafts from changing
        # the callee set halfway through a nativeall build.
        sources = {fn: open(os.path.join(src, fn)).read() for fn in source_files(src)}
        names = forwarder_names(list(sources.values()),
                                names_in(list(sources.values()) + shim_texts() + game_hole_texts()), header_functions())
        dst = sys.argv[3]
        os.makedirs(dst, exist_ok=True)
        for fn, body in sources.items():
            path = os.path.abspath(os.path.join(src, fn))
            open(os.path.join(dst, fn), "w").write(native_copy(body, names, fn[:-2], path))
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
        ind = 0
        for fn in source_files(src):
            if fn.endswith(".c"):
                _, sites = rewrite_indirect(open(os.path.join(src, fn)).read())
                for line, f, callee, p0 in sites:
                    print("%s:%d %s -> %s(%s)  indirect" % (fn, line, f, callee, p0))
                ind += len(sites)
        print("%d indirect sites" % ind)
        return
    tu, dst = sys.argv[2], sys.argv[3]
    text = native_copy(open(tu).read(), names, os.path.basename(tu)[:-2], os.path.abspath(tu))
    os.makedirs(os.path.dirname(dst) or ".", exist_ok=True)
    open(dst, "w").write(text)


if __name__ == "__main__":
    main()
