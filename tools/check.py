#!/usr/bin/env python3
"""Compare rebuilt image to original; report first differing offsets. Usage: check.py built original"""
import sys

a, b = open(sys.argv[1], "rb").read(), open(sys.argv[2], "rb").read()
if a == b:
    print("OK: byte-identical")
    sys.exit(0)
diffs = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
print(f"MISMATCH: sizes {len(a):#x} vs {len(b):#x}, {len(diffs)} differing bytes in the common {min(len(a), len(b)):#x}")
for i in diffs[:10]:
    print(f"  off {i:#x}: {a[i]:02x} != {b[i]:02x}")
if len(a) != len(b):  # TD-088: say where a size-only mismatch starts
    print(f"  {'built' if len(a) > len(b) else 'original'} has {abs(len(a) - len(b)):#x} extra bytes from off {min(len(a), len(b)):#x}")
sys.exit(1)
