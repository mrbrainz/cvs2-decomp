#!/usr/bin/env python3
"""Diff PLW (PlayerWork) and Sys (SystemWork) RAM state between PCSX2 and Recomp (P08).

Supports:
- Live PCSX2 memory via PINE IPC (tools/pine.py) or PCSX2 savestate (.p2s)
- Recomp RAM dump (.ram / .bin) or live memory
- Structural diff using field descriptions from include/fields/PLW.txt
"""

import sys
import os
import argparse
import struct
import zipfile

# Well-known symbol addresses in SLUS-20246
ADDR_PLAYER_WORK = 0x00481780   # PLW[2], each 0x5D0 bytes
PLW_SIZE_PS2 = 0x5D0
ADDR_SYS_PTR = 0x003F2570       # pointer to SystemWork
ADDR_SYSTEM_WORK = 0x0049D370   # SystemWork default location (0x204 bytes)
SYS_SIZE = 0x204

SIZES = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "HITBOX": 8, "HITPOS": 8}

def load_plw_fields(path="include/fields/PLW.txt"):
    """Parse PLW fields from specification file."""
    fields = []
    if not os.path.exists(path):
        return fields
    with open(path) as f:
        for line in f:
            line, _, cmt = line.partition("#")
            line = line.strip()
            if not line:
                continue
            parts = line.split(None, 2)
            if len(parts) >= 3:
                off_str, typ, name = parts[0], parts[1], parts[2]
                inner = off_str.endswith("+")
                off = int(off_str.rstrip("+"), 16)
                fields.append({
                    "offset": off,
                    "type": typ,
                    "name": name,
                    "comment": cmt.strip(),
                    "inner": inner
                })
    fields.sort(key=lambda x: (x["offset"], x["inner"]))
    return fields

def load_ram_source(source_path):
    """Load 32MB EE RAM from either a raw binary dump or a .p2s savestate."""
    if source_path.lower().endswith(".p2s") or zipfile.is_zipfile(source_path):
        with zipfile.ZipFile(source_path) as z:
            return z.read("eeMemory.bin")
    else:
        with open(source_path, "rb") as f:
            return f.read()

def format_val(val_bytes, typ):
    if len(val_bytes) == 1:
        v = val_bytes[0]
        return f"0x{v:02X} ({v if typ != 's8' or v < 128 else v - 256})"
    elif len(val_bytes) == 2:
        v = struct.unpack("<H", val_bytes)[0]
        s = struct.unpack("<h", val_bytes)[0]
        return f"0x{v:04X} ({s})"
    elif len(val_bytes) == 4:
        if typ == "f32":
            f = struct.unpack("<f", val_bytes)[0]
            u = struct.unpack("<I", val_bytes)[0]
            return f"{f:.4f} (0x{u:08X})"
        u = struct.unpack("<I", val_bytes)[0]
        s = struct.unpack("<i", val_bytes)[0]
        return f"0x{u:08X} ({s})"
    return val_bytes.hex()

def diff_structure(name, base_addr, size, ram_a, ram_b, fields=None):
    """Diff a slice of memory with optional field-name annotations."""
    slice_a = ram_a[base_addr:base_addr + size]
    slice_b = ram_b[base_addr:base_addr + size]
    diff_count = sum(1 for i in range(size) if slice_a[i] != slice_b[i])

    print(f"\n=== {name} (0x{base_addr:08X}, size 0x{size:X}) ===")
    print(f"Differing bytes: {diff_count} / {size} ({diff_count / size * 100:.1f}%)")
    if diff_count == 0:
        print("  Identical!")
        return

    # Map offsets to field definitions if available
    field_map = {}
    if fields:
        for fld in fields:
            off = fld["offset"]
            if off < size:
                field_map.setdefault(off, []).append(fld)

    # Group consecutive differing byte offsets
    diff_offsets = [i for i in range(size) if slice_a[i] != slice_b[i]]
    reported_fields = set()

    for off in diff_offsets:
        annot = ""
        flds = field_map.get(off)
        if flds:
            fld_names = [f["name"] + (" (" + f["comment"] + ")" if f["comment"] else "") for f in flds]
            annot = " -> " + ", ".join(fld_names)
            reported_fields.add(off)
        elif any(fld_off <= off < fld_off + 4 for fld_off in field_map):
            continue # Covered by multi-byte field

        va = slice_a[off]
        vb = slice_b[off]
        print(f"  +0x{off:03X} (0x{base_addr + off:08X}): A=0x{va:02X} vs B=0x{vb:02X}{annot}")

def main():
    parser = argparse.ArgumentParser(description="Diff PLW and Sys RAM state between recomp and PCSX2")
    parser.add_argument("source_a", help="Path to first RAM source (recomp .ram or PCSX2 .p2s)")
    parser.add_argument("source_b", help="Path to second RAM source (recomp .ram or PCSX2 .p2s)")
    parser.add_argument("--plw-fields", default="include/fields/PLW.txt", help="Path to PLW.txt")
    args = parser.parse_args()

    print(f"Loading Source A: {args.source_a}")
    ram_a = load_ram_source(args.source_a)
    print(f"  Loaded {len(ram_a)} bytes")

    print(f"Loading Source B: {args.source_b}")
    ram_b = load_ram_source(args.source_b)
    print(f"  Loaded {len(ram_b)} bytes")

    if len(ram_a) < 0x02000000 or len(ram_b) < 0x02000000:
        print("Warning: One or both images are smaller than 32MB standard EE RAM.")

    plw_fields = load_plw_fields(args.plw_fields)
    print(f"Loaded {len(plw_fields)} PLW field definitions")

    # 1. Diff Player 1 PLW
    diff_structure("Player 1 PLW", ADDR_PLAYER_WORK, PLW_SIZE_PS2, ram_a, ram_b, plw_fields)

    # 2. Diff Player 2 PLW
    diff_structure("Player 2 PLW", ADDR_PLAYER_WORK + PLW_SIZE_PS2, PLW_SIZE_PS2, ram_a, ram_b, plw_fields)

    # 3. Diff SystemWork (Sys)
    diff_structure("SystemWork (Sys)", ADDR_SYSTEM_WORK, SYS_SIZE, ram_a, ram_b)

    return 0

if __name__ == "__main__":
    sys.exit(main())
