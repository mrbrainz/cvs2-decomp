#!/usr/bin/env python3
"""Meltw (0x19FCB0): the game's 16-bit-word LZ decompressor used on packed AFS02 entries.

Stream of u16 LE words. A flag word supplies 16 bits, MSB first.
  bit 0 -> copy one literal word.
  bit 1 -> token t: off = t & 0x7FF, n = t >> 11 (n == 0: n = next word).
           off != 0: copy n words from (out - off words) (overlap allowed).
           off == 0, n != 0: write n zero words.  off == 0, n == 0: end.
Usage: melt.py <in> <out> [offset]"""
import struct, sys

def melt(src, pos=0, limit=16 << 20):
    """Raises ValueError if the output would exceed `limit` (not Meltw data)."""
    out = bytearray()
    flags = bit = 0
    while True:
        if not bit:
            flags, = struct.unpack_from("<H", src, pos); pos += 2; bit = 0x8000
        if flags & bit:
            t, = struct.unpack_from("<H", src, pos); pos += 2
            off, n = t & 0x7FF, t >> 11
            if not n:
                n, = struct.unpack_from("<H", src, pos); pos += 2
            if not off:
                if not n:
                    return bytes(out)
                out += bytes(2 * n)
            else:
                s = len(out) - 2 * off
                if s < 0:
                    raise ValueError("not Meltw data")
                if off >= n:
                    out += out[s:s + 2 * n]
                else:
                    for i in range(n):
                        out += out[s + 2 * i:s + 2 * i + 2]
            if len(out) > limit:
                raise ValueError("not Meltw data")
        else:
            out += src[pos:pos + 2]; pos += 2
        bit >>= 1

if __name__ == "__main__":
    data = open(sys.argv[1], "rb").read()
    open(sys.argv[2], "wb").write(melt(data, int(sys.argv[3], 0) if len(sys.argv) > 3 else 0))
