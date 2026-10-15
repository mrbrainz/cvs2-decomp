#!/usr/bin/env python3
"""Caller-saved registers each function may write (transitively through its calls), for the
local m2c patch (tools/m2c-call-clobbers.patch, env M2C_CALL_CLOBBERS).

MWCC's IPA keeps caller-saved registers live across a `jal` to a function it has compiled
and knows does not touch them. m2c assumes every call clobbers all temps and then reports
"Read from unset register $aN/$tN". Functions without asm (already matched in C), or that
call through a pointer, are left out of the map: m2c then clobbers everything (safe).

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
    """(written temps, callees, calls through a pointer?)"""
    w, calls, ptr = set(ALWAYS), set(), False
    for l in open(path):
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


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else "try/am/call_clobbers.json"
    info = {}
    for p in glob.glob("asm/nonmatchings/**/*.s", recursive=True):
        info.setdefault(os.path.basename(p)[:-2], scan(p))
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
    print(f"{len(known)}/{len(info)} functions with a known clobber set -> {out}")


if __name__ == "__main__":
    main()
