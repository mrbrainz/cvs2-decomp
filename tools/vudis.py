#!/usr/bin/env python3
"""Minimal PS2 VU (VU0/VU1 micro mode) disassembler.

  vudis.py ELF VADDR SIZE      disassemble SIZE bytes of microcode at VADDR
  vudis.py ELF --chain VADDR   follow a DMA tag + VIF MPG upload at VADDR

Encodings from the VU User's Manual (upper/lower opcode tables). Output is one
line per 64-bit pair: `addr  upper  lower` with the I/E/M/D/T flags of the upper
word. A set I bit means the lower word is a float constant for the I register.
"""
import struct
import sys

BC = "xyzw"


def dest(w):
    d = (w >> 21) & 15
    return "".join(c for i, c in enumerate("xyzw") if d & (8 >> i))


def ft(w): return (w >> 16) & 31
def fs(w): return (w >> 11) & 31
def fd(w): return (w >> 6) & 31


def s11(w):
    v = w & 0x7FF
    return v - 0x800 if v & 0x400 else v


UP = {0x1C: "mulq", 0x1D: "maxi", 0x1E: "muli", 0x1F: "minii", 0x20: "addq",
      0x21: "maddq", 0x22: "addi", 0x23: "maddi", 0x24: "subq", 0x25: "msubq",
      0x26: "subi", 0x27: "msubi", 0x28: "add", 0x29: "madd", 0x2A: "mul",
      0x2B: "max", 0x2C: "sub", 0x2D: "msub", 0x2E: "opmsub", 0x2F: "mini"}
UPBC = ["add", "sub", "madd", "msub", "max", "mini", "mul"]
UPS = {0x1C: "mulaq", 0x1D: "abs", 0x1E: "mulai", 0x1F: "clip", 0x20: "addaq",
       0x21: "maddaq", 0x22: "addai", 0x23: "maddai", 0x24: "subaq",
       0x25: "msubaq", 0x26: "subai", 0x27: "msubai", 0x28: "adda",
       0x29: "madda", 0x2A: "mula", 0x2C: "suba", 0x2D: "msuba",
       0x2E: "opmula", 0x2F: "nop"}
UPSBC = ["adda", "suba", "madda", "msuba", None, None, "mula"]


def upper(w):
    op = w & 0x3F
    d = dest(w)
    if op < 0x3C:
        if op < 0x1C:
            g, b = UPBC[op >> 2], BC[op & 3]
            return f"{g}{b}.{d} vf{fd(w)}, vf{fs(w)}, vf{ft(w)}{b}"
        n = UP.get(op)
        if n is None:
            return f"?upper {w:08x}"
        if n in ("add", "madd", "mul", "max", "sub", "msub", "opmsub", "mini"):
            return f"{n}.{d} vf{fd(w)}, vf{fs(w)}, vf{ft(w)}"
        r = n[-1]
        return f"{n}.{d} vf{fd(w)}, vf{fs(w)}, {r}"
    op = ((w >> 6) & 0x1F) << 2 | (w & 3)
    if op < 0x1C and op < 0x10 or 0x18 <= op < 0x1C:
        g = UPSBC[op >> 2]
        b = BC[op & 3]
        acc = g.startswith("m") and g != "mula"
        return f"{g}{b}.{d} ACC, vf{fs(w)}, vf{ft(w)}{b}"
    if 0x10 <= op < 0x18:
        n = ("itof" if op < 0x14 else "ftoi") + ("0", "4", "12", "15")[op & 3]
        return f"{n}.{d} vf{ft(w)}, vf{fs(w)}"
    n = UPS.get(op)
    if n is None:
        return f"?upper {w:08x}"
    if n == "nop":
        return "nop"
    if n == "abs":
        return f"abs.{d} vf{ft(w)}, vf{fs(w)}"
    if n == "clip":
        return f"clipw.xyz vf{fs(w)}, vf{ft(w)}w"
    if n in ("adda", "madda", "mula", "suba", "msuba", "opmula"):
        return f"{n}.{d} ACC, vf{fs(w)}, vf{ft(w)}"
    return f"{n}.{d} ACC, vf{fs(w)}, {n[-1]}"


LOWOP = {0x00: "lq", 0x01: "sq", 0x04: "ilw", 0x05: "isw", 0x08: "iaddiu",
         0x09: "isubiu", 0x10: "fceq", 0x11: "fcset", 0x12: "fcand",
         0x13: "fcor", 0x14: "fseq", 0x15: "fsset", 0x16: "fsand",
         0x17: "fsor", 0x18: "fmeq", 0x1A: "fmand", 0x1B: "fmor",
         0x1C: "fcget", 0x20: "b", 0x21: "bal", 0x24: "jr", 0x25: "jalr",
         0x28: "ibeq", 0x29: "ibne", 0x2C: "ibltz", 0x2D: "ibgtz",
         0x2E: "iblez", 0x2F: "ibgez"}
LOW3 = {0x30: "move", 0x31: "mr32", 0x34: "lqi", 0x35: "sqi", 0x36: "lqd",
        0x37: "sqd", 0x38: "div", 0x39: "sqrt", 0x3A: "rsqrt", 0x3B: "waitq",
        0x3C: "mtir", 0x3D: "mfir", 0x3E: "ilwr", 0x3F: "iswr", 0x40: "rnext",
        0x41: "rget", 0x42: "rinit", 0x43: "rxor", 0x64: "mfp", 0x68: "xtop",
        0x69: "xitop", 0x6C: "xgkick", 0x70: "esadd", 0x71: "ersadd",
        0x72: "eleng", 0x73: "erleng", 0x74: "eatanxy", 0x75: "eatanxz",
        0x76: "esum", 0x78: "esqrt", 0x79: "ersqrt", 0x7A: "ercpr",
        0x7B: "waitp", 0x7C: "esin", 0x7D: "eatan", 0x7E: "eexp"}


def lower(w, pc):
    top = w >> 25
    if top == 0x40:
        op = w & 0x3F
        if op < 0x3C:
            n = {0x30: "iadd", 0x31: "isub", 0x32: "iaddi", 0x34: "iand",
                 0x35: "ior"}.get(op)
            if n == "iaddi":
                imm = fd(w) - 32 if fd(w) & 16 else fd(w)
                return f"iaddi vi{ft(w)}, vi{fs(w)}, {imm}"
            if n:
                return f"{n} vi{fd(w)}, vi{fs(w)}, vi{ft(w)}"
            return f"?lower {w:08x}"
        op = ((w >> 6) & 0x1F) << 2 | (w & 3)
        n = LOW3.get(op)
        if n is None:
            return f"?lower {w:08x}"
        d = dest(w)
        fsf, ftf = BC[(w >> 21) & 3], BC[(w >> 23) & 3]
        if n == "move" and not d:
            return "nop"
        if n in ("move", "mr32"):
            return f"{n}.{d} vf{ft(w)}, vf{fs(w)}"
        if n == "lqi":
            return f"lqi.{d} vf{ft(w)}, (vi{fs(w)}++)"
        if n == "lqd":
            return f"lqd.{d} vf{ft(w)}, (--vi{fs(w)})"
        if n == "sqi":
            return f"sqi.{d} vf{fs(w)}, (vi{ft(w)}++)"
        if n == "sqd":
            return f"sqd.{d} vf{fs(w)}, (--vi{ft(w)})"
        if n == "div":
            return f"div Q, vf{fs(w)}{fsf}, vf{ft(w)}{ftf}"
        if n in ("sqrt", "rsqrt"):
            src = f"vf{fs(w)}{fsf}, " if n == "rsqrt" else ""
            return f"{n} Q, {src}vf{ft(w)}{ftf}"
        if n in ("waitq", "waitp"):
            return n
        if n == "mtir":
            return f"mtir vi{ft(w)}, vf{fs(w)}{fsf}"
        if n == "mfir":
            return f"mfir.{d} vf{ft(w)}, vi{fs(w)}"
        if n in ("ilwr", "iswr"):
            return f"{n}.{d} vi{ft(w)}, (vi{fs(w)})"
        if n in ("xtop", "xitop"):
            return f"{n} vi{ft(w)}"
        if n == "xgkick":
            return f"xgkick vi{fs(w)}"
        if n == "mfp":
            return f"mfp.{d} vf{ft(w)}, P"
        if n in ("esqrt", "ersqrt", "ercpr", "esin", "eatan", "eexp"):
            return f"{n} P, vf{fs(w)}{fsf}"
        if n.startswith("r"):
            return f"{n}.{d} vf{ft(w)}, R" if n in ("rnext", "rget") else f"{n} R, vf{fs(w)}{fsf}"
        return f"{n} P, vf{fs(w)}"
    n = LOWOP.get(top)
    if n is None:
        return f"?lower {w:08x}"
    d = dest(w)
    if n in ("lq", "sq"):
        a, b = (ft(w), fs(w)) if n == "lq" else (fs(w), ft(w))
        return f"{n}.{d} vf{a}, {s11(w)}(vi{b})"
    if n in ("ilw", "isw"):
        return f"{n}.{d} vi{ft(w)}, {s11(w)}(vi{fs(w)})"
    if n in ("iaddiu", "isubiu"):
        imm = ((w >> 21) & 15) << 11 | (w & 0x7FF)
        return f"{n} vi{ft(w)}, vi{fs(w)}, 0x{imm:x}"
    if n.startswith("fc"):
        if n == "fcget":
            return f"fcget vi{ft(w)}"
        return f"{n} vi1, 0x{w & 0xFFFFFF:06x}"
    if n.startswith("fs"):
        imm = ((w >> 21) & 1) << 11 | (w & 0x7FF)
        return f"{n} vi{ft(w)}, 0x{imm:03x}" if n != "fsset" else f"fsset 0x{imm:03x}"
    if n.startswith("fm"):
        return f"{n} vi{ft(w)}, vi{fs(w)}"
    tgt = pc + 8 + s11(w) * 8
    if n in ("b", "bal"):
        return f"{n} vi{ft(w)}, L{tgt:04x}" if n == "bal" else f"b L{tgt:04x}"
    if n in ("jr", "jalr"):
        return f"jr vi{fs(w)}" if n == "jr" else f"jalr vi{ft(w)}, vi{fs(w)}"
    if n in ("ibeq", "ibne"):
        return f"{n} vi{ft(w)}, vi{fs(w)}, L{tgt:04x}"
    return f"{n} vi{fs(w)}, L{tgt:04x}"


def disasm(code, base=0):
    out = []
    targets = set()
    for pc in range(0, len(code) - 7, 8):
        lo, up = struct.unpack_from("<II", code, pc)
        flags = "".join(f for f, b in zip("IEMDT", (31, 30, 29, 28, 27)) if up >> b & 1)
        u = upper(up)
        if up >> 31 & 1:
            lw = f"loi {struct.unpack('<f', struct.pack('<I', lo))[0]!r}"
        else:
            lw = lower(lo, base + pc)
        out.append((base + pc, flags, u, lw))
        if " L" in lw:
            targets.add(int(lw.rsplit("L", 1)[1], 16))
    lines = []
    for pc, flags, u, lw in out:
        if pc in targets:
            lines.append(f"L{pc:04x}:")
        lines.append(f"  {pc:04x} {flags:<2} {u:<36} {lw}")
    return "\n".join(lines)


def elf_read(path, vaddr, size):
    d = open(path, "rb").read()
    phoff = struct.unpack_from("<I", d, 28)[0]
    for i in range(struct.unpack_from("<H", d, 44)[0]):
        p = struct.unpack_from("<8I", d, phoff + 32 * i)
        if p[0] == 1 and p[2] <= vaddr < p[2] + p[4]:
            o = p[1] + vaddr - p[2]
            return d[o:o + size]
    raise SystemExit(f"0x{vaddr:x} not in a LOAD segment")


def main():
    a = sys.argv[1:]
    if len(a) == 3 and a[1] == "--chain":
        va = int(a[2], 0)
        hdr = elf_read(a[0], va, 16)
        qwc = struct.unpack_from("<I", hdr, 0)[0] & 0xFFFF
        pkt = elf_read(a[0], va + 8, 8 + qwc * 16)   # VIF codes start in the tag's upper 64 bits
        code, base, pos = b"", None, 0
        while pos + 4 <= len(pkt):
            vif = struct.unpack_from("<I", pkt, pos)[0]
            cmd = vif >> 24 & 0x7F
            pos += 4
            if cmd == 0:
                continue
            if cmd != 0x4A:
                break
            num = (vif >> 16 & 0xFF) or 256
            addr = (vif & 0xFFFF) * 8
            if base is None:
                base = addr
            assert addr == base + len(code), f"MPG at 0x{addr:x} not contiguous"
            pos = (pos + 7) & ~7
            code += pkt[pos:pos + num * 8]
            pos += num * 8
        assert base is not None, "no MPG in the packet"
        print(f"; DMA qwc {qwc}, MPG {len(code) // 8} instructions at VU addr 0x{base:x}")
        print(disasm(code, base))
    elif len(a) == 3:
        print(disasm(elf_read(a[0], int(a[1], 0), int(a[2], 0))))
    else:
        raise SystemExit(__doc__)


if __name__ == "__main__":
    main()
