"""Float/int constant check that cmpfn/tucmp normalisation hides: normalised compares drop `lui` immediates,
so a draft with wrong float literals can score MATCH yet fail the full-ELF check (R130).
Target asm writes constant halves as `lui $r, (0xVALUE >> 16)`; symbol halves use %hi() and are ignored.
Compiled objects show symbol relocations as `lui r,0x0`, so zero immediates are ignored too."""
import re

TARGET = re.compile(r"\blui\s+\$\w+,\s*\(0x([0-9A-Fa-f]+)\s*>>\s*16\)")
COMPILED = re.compile(r"\blui\s+\$?\w+,\s*(0x[0-9a-fA-F]+|\d+)\s*(?:$|<)")


def target_lui(lines):
    return sorted(int(m.group(1), 16) >> 16 for l in lines for m in [TARGET.search(l)] if m)


def compiled_lui(objdump_lines):
    """objdump -dr lines; a lui followed by a R_MIPS_HI16 reloc line is a symbol half (its immediate is an addend)."""
    out = []
    for i, l in enumerate(objdump_lines):
        m = COMPILED.search(l.split("\t", 1)[-1] if "\t" in l else l)
        if not m or int(m.group(1), 0) == 0:
            continue
        nxt = objdump_lines[i + 1] if i + 1 < len(objdump_lines) else ""
        if "R_MIPS_HI16" in nxt:
            continue
        out.append(int(m.group(1), 0))
    return sorted(out)


def mismatches(target_lines, objdump_lines):
    """Return (only_in_target, only_in_draft) lui immediates as multiset differences, [] if equal."""
    t, c = target_lui(target_lines), compiled_lui(objdump_lines)
    only_t, only_c = list(t), []
    for x in c:
        if x in only_t:
            only_t.remove(x)
        else:
            only_c.append(x)
    return only_t, only_c
