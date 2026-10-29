"""Shared instruction normalization for provisional function comparisons.

Relocations and branch destinations are intentionally normalized; full ELF byte
equality remains the acceptance gate. Keep these rules identical for both scorers.
"""
import difflib
import re


def norm(m, ops):
    ops = ops.replace("$", "").replace(" ", "")
    # splat writes lui/ori immediates as (0xVALUE >> 16) / (0xVALUE & 0xFFFF)
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)>>16\)", lambda x: hex(int(x.group(1), 16) >> 16), ops)
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)&0xFFFF\)", lambda x: hex(int(x.group(1), 16) & 0xFFFF), ops)
    ops = re.sub(r"-?0x[0-9a-fA-F]+", lambda x: str(int(x.group(0), 16)), ops)
    if m in ("jal", "j") or m.startswith("b"):  # targets differ
        ops = ",".join(o for o in ops.split(",")[:-1] if o in REGS)  # last operand = target (may print as e.g. "a0")
    # relocated immediates: objdump shows the addend (0 for %hi), splat shows sym + 0xN
    ops = re.sub(r"%hi\([^)]*\)", "0", ops)
    ops = re.sub(r"%(lo|gp_rel)\(([^)+]*)(?:\+(0x[0-9A-Fa-f]+|\d+))?\)",
                 lambda x: str(int(x.group(3), 0)) if x.group(3) else "0", ops)
    if m in ("lui",): ops = ops.split(",")[0]
    r = f"{m} {ops}"
    r = {"sll zero,zero,0": "nop "}.get(r, r)
    r = re.sub(r"^(mult|multu|div|divu) zero,", r"\1 ", r)  # 3-operand form with rd=zero is the same encoding
    r = re.sub(r"^beq zero,zero$", "b ", r)
    r = re.sub(r"^dli (\w+),(\d+)$", r"ori \1,zero,\2", r)  # objdump's alias for ori rX,zero,imm
    r = re.sub(r"^(bne|beq) (\w+),zero$", lambda x: x.group(1)+"z "+x.group(2), r)
    return r
REGS = {"zero","at","v0","v1","a0","a1","a2","a3","t0","t1","t2","t3","t4","t5","t6","t7","s0","s1","s2","s3","s4","s5","s6","s7","t8","t9","gp","sp","fp","ra","s8"}


def compare_instructions(target, candidate, label):
    """Return the existing unified diff, rejecting missing disassembly before padding trim."""
    if not target or not candidate:
        raise ValueError("comparison failed: empty disassembly")
    target, candidate = list(target), list(candidate)
    while target and target[-1].strip() == "nop":
        target.pop()
    while candidate and candidate[-1].strip() == "nop":
        candidate.pop()
    return list(difflib.unified_diff(target, candidate, "target", label,
                                     lineterm="", n=1))
