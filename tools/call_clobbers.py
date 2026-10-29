#!/usr/bin/env python3
"""Caller-saved registers each function may write (transitively through its calls), for the
local m2c patch (tools/m2c-call-clobbers.patch, env M2C_CALL_CLOBBERS).

MWCC's IPA keeps caller-saved registers live across a `jal` to a function it has compiled
and knows does not touch them. m2c assumes every call clobbers all temps and then reports
"Read from unset register $aN/$tN". Functions already matched in C are read from the linked ELF; ones that
call through a pointer, are left out of the map: m2c then clobbers everything (safe).
The map is keyed by bare name, so a name defined more than once (same-named statics in
different TUs) is ambiguous and left out too, with every function that calls it (TD-063).

Usage: call_clobbers.py [out.json]   (default try/am/call_clobbers.json)
"""
import glob, json, os, re, sys

TEMPS = ([f"a{i}" for i in range(4)] + [f"t{i}" for i in range(10)] + ["v0", "v1", "at", "hi", "lo", "hi1", "lo1"]
         + [f"f{i}" for i in list(range(0, 20))])
ALWAYS = {"at", "hi", "lo", "hi1", "lo1"}  # mult/div etc. not parsed: assume written
NO_DEST = re.compile(r"^(s[bhwdq]|s[wd][lr]|swc1|sdc1|sqc2|b\w*|j|jr|jal|jalr|mtlo|mthi|cache|sync|syscall|break|nop|c\.\w+|teq|tne)$")
MOVE_TO = re.compile(r"^(mtc1|dmtc1|ctc1|qmtc2|ctc2)$")  # second operand is the destination
INSN = re.compile(r"^\s*/\*.*?\*/\s+(\S+)\s*(.*)$")


def scan(path):
    return scan_lines(open(path))


def elf_funcs(elf="build/SLUS_202.46.elf", dups=None):
    """name -> asm-like lines for every function symbol of the linked ELF (covers functions
    already matched in C, which have no .s file); jal targets resolved to symbol names.
    Names with more than one function symbol are added to `dups` (a set) when given."""
    import struct, rabbitizer as rz
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from elf_syms import read_syms
    d = open(elf, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, = struct.unpack_from("<H", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
    fns = [(n, v, sz, shn) for n, v, sz, typ, _, shn in read_syms(elf) if typ == 2 and sz]
    at = {v: n for n, v, _, _ in fns}
    out = {}
    for n, v, sz, shn in fns:
        s = sh[shn]
        off = s[4] + v - s[3]
        lines = []
        for i in range(sz // 4):
            w, = struct.unpack_from("<I", d, off + i * 4)
            ins = rz.Instruction(w, vram=v + i * 4, category=rz.InstrCategory.R5900)
            txt = ins.disassemble()
            if ins.isJumpWithAddress():
                tgt = ins.getInstrIndexAsVram()
                txt = txt.split()[0] + " " + at.get(tgt, f".L{tgt:08X}" if v <= tgt < v + sz else f"func_{tgt:08X}")
            lines.append(f"/* {v + i * 4:X} */ {txt}")
        if n in out and dups is not None:
            dups.add(n)
        out.setdefault(n, lines)
    return out


def scan_lines(lines):
    """(written temps, callees, calls through a pointer?)"""
    w, calls, ptr = set(ALWAYS), set(), False
    for l in lines:
        m = INSN.match(l)
        if not m:
            continue
        op, args = m.group(1), [a.strip() for a in m.group(2).split(",")]
        if op in ("jal", "j") and args and re.match(r"[A-Za-z_]\w*$", args[0]) and not args[0].startswith(".L"):
            calls.add(args[0])
            continue
        if op == "jalr" or (op == "jr" and args[0] != "$ra"):
            ptr = True
            continue
        if NO_DEST.match(op) or not args or not args[0]:
            continue
        d = args[1] if MOVE_TO.match(op) and len(args) > 1 else args[0]
        d = d.lstrip("$")
        if d in TEMPS:
            w.add(d)
    return w, calls, ptr


def nparams(lines):
    """Integer params from the asm: highest $aN read before written, up to the first call
    (None when an FP arg reg $f12-$f15 is read first: mixed params, not counted)."""
    written, n, call = set(), 0, False
    for l in lines:
        m = INSN.match(l)
        if not m:
            continue
        op, args = m.group(1), [a.strip() for a in m.group(2).split(",")]
        regs = [re.findall(r"\$(\w+)", a) for a in args]
        if NO_DEST.match(op) or op.startswith("c."):
            dst, src = [], [r for rr in regs for r in rr]
        elif MOVE_TO.match(op) and len(regs) > 1:
            dst, src = regs[1], regs[0]
        else:
            dst, src = (regs[0] if regs else []), [r for rr in regs[1:] for r in rr]
        for r in src:
            if r in written:
                continue
            if re.fullmatch(r"a[0-3]", r):
                n = max(n, int(r[1]) + 1)
            elif r in ("f12", "f13", "f14", "f15"):
                return None
        if call:
            break  # delay slot of the first call done
        written.update(dst)
        if op in ("jal", "jalr", "j", "jr"):
            call = True
    return n


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else "try/am/call_clobbers.json"
    info, params, dups = {}, {}, set()
    for p in glob.glob("asm/nonmatchings/**/*.s", recursive=True):
        fn = os.path.basename(p)[:-2]
        if fn in info:
            dups.add(fn)
            continue
        lines = open(p).readlines()
        info[fn], params[fn] = scan_lines(lines), nparams(lines)
    n_asm = len(info)
    if os.path.exists("build/SLUS_202.46.elf"):  # functions already in C: linked binary
        for fn, lines in elf_funcs(dups=dups).items():
            if fn not in info:
                info[fn], params[fn] = scan_lines(lines), nparams(lines)
    print(f"{n_asm} asm + {len(info) - n_asm} from the ELF")
    for fn in dups:  # ambiguous by name: unknown, so callers stay unknown as well
        info.pop(fn, None), params.pop(fn, None)
    if dups:
        print(f"{len(dups)} ambiguous names left out: {', '.join(sorted(dups)[:10])}")
    # fixpoint: a function is known when all its callees are known
    known = {}
    changed = True
    while changed:
        changed = False
        for fn, (w, calls, ptr) in info.items():
            if fn in known or ptr or not all(c in known or c == fn for c in calls):
                continue
            known[fn] = set(w).union(*(known[c] for c in calls if c != fn))
            changed = True
    json.dump({f: sorted(r) for f, r in sorted(known.items())}, open(out, "w"))
    pout = os.path.join(os.path.dirname(out), "call_params.json")
    json.dump({f: n for f, n in sorted(params.items()) if n is not None}, open(pout, "w"))
    print(f"{len(known)}/{len(info)} functions with a known clobber set -> {out}")


if __name__ == "__main__":
    main()
