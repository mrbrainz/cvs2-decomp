#!/usr/bin/env python3
"""Synthetic fixtures for tests/test_host_asset.c: builds a TIM2 (8-bit CSM1, 4-bit, 32-bit pictures) and an
AMO model in memory, runs them through tools/tex.py (ptx) and tools/clay.py (pmd), writes <dir>/syn.ptx and
<dir>/syn.pmd. No disc data. Usage: gen_asset_fixtures.py <dir>"""
import os, struct, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "..", "tools"))
import tex, clay

def tim2_pic(w, h, img_t, pixels, clut=b"", clut_t=0, clut_n=0):
    hdr = struct.pack("<IIIHHBBBBHH", 0, len(clut), len(pixels), 0x30, clut_n, 0, 1, clut_t, img_t, w, h)
    hdr += bytes(0x30 - len(hdr))
    body = hdr + pixels + clut
    return struct.pack("<I", len(body)) + body[4:]

def tim2():
    # 32x32 8-bit, CSM1 32-bit CLUT: entry k (file order) = (k, 0, 0, 0x80); pixel x = row index
    pix8 = bytes((x + y) & 0xFF for y in range(32) for x in range(32))
    clut8 = b"".join(struct.pack("<4B", k, 0, 0, 0x80) for k in range(256))
    # 64x32 4-bit, 16-bit CLUT: entry k = R=k (5 bits), opaque
    pix4 = bytes(((2 * i) & 15) | (((2 * i + 1) & 15) << 4) for i in range(64 * 32 // 2))
    clut4 = b"".join(struct.pack("<H", k | 0x8000) for k in range(16))
    # 32x32 32-bit direct, alpha 0x80 / 0x40 / 0
    pix32 = b"".join(struct.pack("<4B", x, y, 7, (0x80, 0x40, 0)[x % 3]) for y in range(32) for x in range(32))
    pics = [tim2_pic(32, 32, 5, pix8, clut8, 3, 256), tim2_pic(64, 32, 4, pix4, clut4, 1, 16),
            tim2_pic(32, 32, 3, pix32), tim2_pic(16, 16, 3, bytes(16 * 16 * 4))]
    return b"TIM2" + struct.pack("<BBH", 4, 0, len(pics)) + bytes(8) + b"".join(pics)

def chunk(t, c, payload):
    return struct.pack("<3I", t, c, 12 + len(payload)) + payload

def amo():
    verts = [(0, 0, 0), (1, 0, 0), (0, 1, 0), (1, 1, 0)]
    attrs = (chunk(0x100, 1, struct.pack("<5I", 4, 0, 1, 2, 3))
             + chunk(0x200, 2, struct.pack("<2I", 1, 0)) + chunk(0x400, 1, struct.pack("<I", 0))
             + chunk(0x800, 4, b"".join(struct.pack("<3f", *v) for v in verts))
             + chunk(0x4000, 4, b"".join(struct.pack("<2f", v[0], v[1]) for v in verts)))
    model = chunk(2, 5, attrs)
    mat = lambda has, tx, r: chunk(0, 1, struct.pack("<13fi200xI", *([0.0] * 4), r, 0.5, 0.25, 1, *([0.0] * 4), 10.0, has, tx))
    blocks = (chunk(1, 1, model) + chunk(2, 2, mat(1, 1, 1.0) + mat(0, 0, 0.5))
              + chunk(4, 2, chunk(0, 1, struct.pack("<3I", 3, 32, 32)) + chunk(0, 1, struct.pack("<3I", 7, 64, 32))))
    body = struct.pack("<3I", 7, 3, 12 + len(blocks)) + blocks
    return struct.pack("<4I", 0x30, 0, 0x20, 1) + bytes(0x30 - 16) + body

def main(out):
    os.makedirs(out, exist_ok=True)
    t = tim2()
    pics = tex.thd_pictures(t)
    assert len(pics) == 4 and pics[0][2] == 0x24 and pics[1][2] == 0x12 and pics[2][2] == 4
    open(os.path.join(out, "syn.ptx"), "wb").write(tex.ptx_pack(pics))
    d = amo()
    info = clay.parse(d)
    meshes = [clay.mesh(d, m) for m in info["models"] if m["kind"] == 2]
    assert len(meshes) == 1 and len(list(clay.triangles(*meshes[0][3:]))) == 2
    open(os.path.join(out, "syn.pmd"), "wb").write(clay.pmd_pack(info, meshes))
    print("fixtures ->", out)

if __name__ == "__main__":
    main(sys.argv[1])
