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
    r = re.sub(r"^not (\w+),(\w+)$", r"nor \1,\2,zero", r)
    r = re.sub(r"^beq zero,zero$", "b ", r)
    r = re.sub(r"^dli (\w+),(\d+)$", r"ori \1,zero,\2", r)  # objdump's alias for ori rX,zero,imm
    r = re.sub(r"^(bne|beq) (\w+),zero$", lambda x: x.group(1)+"z "+x.group(2), r)
    return r
REGS = {"zero","at","v0","v1","a0","a1","a2","a3","t0","t1","t2","t3","t4","t5","t6","t7","s0","s1","s2","s3","s4","s5","s6","s7","t8","t9","gp","sp","fp","ra","s8"}


def reconcile_large_relocations(target_lines, objdump_lines, target, candidate):
    """Reconcile a proven HI16/LO16 addend pair; leave ambiguous cases unchanged.

    Splat prints the full addend in %lo, while an unlinked MIPS object holds
    its upper and signed lower halves in the two relocated instructions.
    This is only a provisional comparison: the linked ELF remains the gate.
    """
    asm = []
    for line in target_lines:
        m = re.match(r'\s*/\*.*?\*/\s+(\S+)\s*(.*)', line)
        if m:
            asm.append((m.group(1), m.group(2)))
    obj = []
    for line in objdump_lines:
        m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*(.*)', line)
        if m and not m.group(2).startswith('R_MIPS_'):
            obj.append([m.group(2), m.group(3).split('<')[0].strip(), None])
        else:
            m = re.match(r'\s*[0-9a-f]+:\s+R_MIPS_(HI16|LO16)\s+(\S+)', line)
            if m and obj:
                obj[-1][2] = (m.group(1), m.group(2))
    if len(asm) != len(target) or len(obj) != len(candidate):
        return target
    common = min(len(asm), len(obj))
    if any(x.strip() != 'nop' for x in target[common:]) or any(x.strip() != 'nop' for x in candidate[common:]):
        return target
    result = list(target)
    for i, (op, operands) in enumerate(asm[:common]):
        lo = re.fullmatch(r'\s*\$?(\w+)\s*,\s*\$?(\w+)\s*,\s*%lo\((\w+)\s*\+\s*(0x[\da-fA-F]+|\d+)\)\s*', operands)
        if op != 'addiu' or not lo or obj[i][2] != ('LO16', lo.group(3)):
            continue
        addend = int(lo.group(4), 0)
        if addend <= 0xffff:
            continue
        for j in range(i - 1, -1, -1):
            hi = re.fullmatch(r'\s*\$?(\w+)\s*,\s*%hi\((\w+)\s*\+\s*(0x[\da-fA-F]+|\d+)\)\s*', asm[j][1])
            if hi and asm[j][0] == 'lui' and hi.group(1) == lo.group(2):
                if (j == i - 1 and hi.group(2) == lo.group(3) and int(hi.group(3), 0) == addend
                        and obj[j][2] == ('HI16', lo.group(3))):
                    h = re.fullmatch(r'\w+\s*,\s*(0x[\da-fA-F]+|\d+)', obj[j][1])
                    l = re.fullmatch(r'\w+\s*,\s*\w+\s*,\s*(-?0x[\da-fA-F]+|-?\d+)', obj[i][1])
                    if (h and l and target[i].rsplit(',', 1)[0] == candidate[i].rsplit(',', 1)[0]
                            and int(h.group(1), 0) == ((addend + 0x8000) >> 16) & 0xffff
                            and int(l.group(1), 0) & 0xffff == addend & 0xffff):
                        result[i] = candidate[i]
                break
    return result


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
