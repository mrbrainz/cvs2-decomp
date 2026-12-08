#!/usr/bin/env python3
"""bin2h.py IN NAME OUT: a file as a C array."""
import sys

src, name, out = sys.argv[1:4]
data = open(src, "rb").read()
rows = [",".join(map(str, data[i:i + 24])) for i in range(0, len(data), 24)]
open(out, "w").write(f"static const unsigned char {name}[{len(data)}] = {{\n" + ",\n".join(rows) + "\n};\n")
