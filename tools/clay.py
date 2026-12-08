#!/usr/bin/env python3
"""AMO model files ("clay" source data) for CvS2 (PS2) -> info / Wavefront OBJ.

AR_set_model / AR_set_material (0x144020 / 0x143DD0) take a raw AFS02 entry (stage and
effect models; e.g. 173..297, 491..511). poladrs_change (0x140750) relocates its header:
  +0x00 u32 off_amo   +0x04 u32 off_?   +0x08 u32 0x20 (relocation origin + 0x20)
  +0x0C u32 n         +0x20 u32[n] per-model render flags (0x24 / 0x06 ...)
All offsets are from the start of the entry. AMO (accessors plAMO* / Get*AMOModelMesh,
0x138050..0x138AA0) is a tree of chunks {u32 type, u32 count, u32 size (incl. this
12-byte header)}:
  file   {u32 flags (1 model, 2 material, 4 texture, 0x10 version), u32 n_blocks, u32 size}
  block  type 0x10 version | 1 models | 2 materials | 4 textures; `count` items follow
  model  item: byte0 = kind (2 = mesh, the only kind ConvertModelMeshAMO converts),
         count = number of attribute chunks:
           0x100 primitives  count x {u32 n | cull << 31, u32 vertex index[n]} (strips)
           0x200 material list (u32 material id per local slot)
           0x400 material slot per primitive (u32)
           0x800 vertices  f32[3]      0x1000 normals f32[3]
           0x4000 st       f32[2]      0x8000 vertex colour f32[4]
           (weights / matrix indices: GetWeight*/GetMatrixIndex*, other bits)
  material item data: f32 ambient[4], f32 diffuse[4], f32 specular[4], f32 power,
         +0x34 s32 has texture, +0x100 u32 AMO texture item (plAMOSetMaterialData 0x138250;
         where each vector goes: docs/assets.md "AMO models")
  texture item data: u32 index (record of the texture archive), u32 width, u32 height, ...

flCreateClayHandle / flPS2ConvClayData then turn this into VU1 DMA packets (runtime only).

Usage: clay.py info <entry>          AFS02 entry (or a file path)
       clay.py obj <entry> <outdir>  write <outdir>/amo<entry>.obj + .mtl
                                     (tex<idx>.png = picture of texture archive record idx, tools/tex.py)
       clay.py pmd <entry> <out.pmd>  port model (port/shims/host_asset.c, port_load_pmd)
       clay.py pvc <entry> <out.pvc>  vertex RGBA bytes parallel to PMD mesh vertices

PMD (little-endian; pmd_pack / port_load_pmd): u32 'PMD1', n_tex, n_mat, n_mesh;
  tex  {u32 index, w, h}; mat {f32 diffuse[4], ambient[4], specular[4], power, s32 texture
  (a tex index, -1 = none)};
  mesh {u32 n_vtx, n_tri, flags (1 normals, 2 st)} + n_vtx x f32 {x,y,z, nx,ny,nz, s,t}
       + n_tri x u32 {i0, i1, i2, material} (strips unrolled as in `obj`, degenerates dropped;
       coordinates as stored, PS2 y-down).
PVC (little-endian): 'PVC1', u32 mesh count, then per mesh u32 vertex count and
vertex count x 4 RGBA bytes. AMO vertex colour floats must be integral 0..255."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(__file__))
import afs

ATTR = {0x100: "prim", 0x200: "matlist", 0x400: "primmat", 0x800: "vtx",
        0x1000: "nrm", 0x4000: "st", 0x8000: "col"}

def chunks(d, p, n):
    for _ in range(n):
        t, c, s = struct.unpack_from("<3I", d, p)
        yield t, c, p + 12, s
        if s < 12:
            raise ValueError(f"bad chunk size at {p:#x}")
        p += s

MAT_HAS_TEX, MAT_TEX = 0x34, 0x100

def material_texture(d, p, textures):
    """Texture index of the material item data at p: first word of AMO texture [+0x100] if +0x34 is set, else -1."""
    if not struct.unpack_from("<I", d, p + MAT_HAS_TEX)[0]:
        return -1
    k, = struct.unpack_from("<I", d, p + MAT_TEX)
    return textures[k][0] if k < len(textures) else -1

def parse(d):
    amo, = struct.unpack_from("<I", d)
    flags, nb, size = struct.unpack_from("<3I", d, amo)
    out = {"models": [], "materials": [], "textures": [], "flags": flags}
    mats = []
    for t, c, p, s in chunks(d, amo + 12, nb):
        if t == 1:
            for mt, mc, mp, ms in chunks(d, p, c):
                kind = mt & 0xFF
                m = {"kind": kind, "attrs": {}}
                if kind == 2:
                    for at, ac, ap, as_ in chunks(d, mp, mc):
                        m["attrs"][at] = (ac, ap)
                out["models"].append(m)
        elif t == 2:
            for _, _, ip, _ in chunks(d, p, c):
                f = struct.unpack_from("<13f", d, ip)
                mats.append(ip)
                out["materials"].append({"ambient": f[0:4], "diffuse": f[4:8],
                                         "specular": f[8:12], "power": f[12]})
        elif t == 4:
            for _, _, ip, _ in chunks(d, p, c):
                out["textures"].append(struct.unpack_from("<3I", d, ip))
    for m, ip in zip(out["materials"], mats):   # the texture block follows the materials
        m["texture"] = material_texture(d, ip, out["textures"])
    return out

def mesh(d, m):
    a = m["attrs"]
    def arr(k, fmt, size):
        if k not in a:
            return []
        c, p = a[k]
        return [struct.unpack_from(fmt, d, p + i * size) for i in range(c)]
    prims = []
    if 0x100 in a:
        c, p = a[0x100]
        for _ in range(c):
            w, = struct.unpack_from("<I", d, p)
            n = w & 0x7FFFFFFF
            prims.append((bool(w >> 31), struct.unpack_from(f"<{n}I", d, p + 4)))
            p += 4 + 4 * n
    matlist = [x[0] for x in arr(0x200, "<I", 4)]
    primmat = [x[0] for x in arr(0x400, "<I", 4)]
    return (arr(0x800, "<3f", 12), arr(0x1000, "<3f", 12), arr(0x4000, "<2f", 8),
            prims, matlist, primmat)

def strip_tris(idx):
    """Triangle strip -> triangles with alternating winding, degenerates dropped."""
    for k in range(len(idx) - 2):
        tri = (idx[k], idx[k + 1], idx[k + 2]) if k % 2 == 0 else (idx[k + 1], idx[k], idx[k + 2])
        if len(set(tri)) == 3:
            yield tri


def triangles(prims, ml, pm):
    for j, (cull, idx) in enumerate(prims):
        mat = ml[pm[j]] if j < len(pm) and pm[j] < len(ml) else 0xFFFFFFFF
        for tri in strip_tris(idx):
            yield tri + (mat,)

def pmd_pack(info, meshes):
    """meshes: [(verts, normals, st, prims, matlist, primmat)] as from mesh()."""
    out = bytearray(struct.pack("<4s3I", b"PMD1", len(info["textures"]), len(info["materials"]), len(meshes)))
    for t in info["textures"]:
        out += struct.pack("<3I", *t[:3])
    for m in info["materials"]:
        out += struct.pack("<13fi", *m["diffuse"], *m["ambient"], *m["specular"], m["power"], m["texture"])
    for v, n, st, prims, ml, pm in meshes:
        tris = list(triangles(prims, ml, pm))
        out += struct.pack("<3I", len(v), len(tris), (1 if n else 0) | (2 if st else 0))
        for k, p in enumerate(v):
            nn = n[k] if k < len(n) else (0.0, 0.0, 0.0)
            ss = st[k] if k < len(st) else (0.0, 0.0)
            out += struct.pack("<8f", *p, *nn, *ss)
        for t in tris:
            out += struct.pack("<4I", *t)
    return bytes(out)

def pvc_pack(d, info):
    models = [m for m in info["models"] if m["kind"] == 2]
    out = bytearray(struct.pack("<4sI", b"PVC1", len(models)))
    for m in models:
        attrs = m["attrs"]
        if 0x800 not in attrs or 0x8000 not in attrs:
            raise ValueError("mesh lacks positions or vertex colours")
        n, _ = attrs[0x800]
        nc, p = attrs[0x8000]
        if n != nc or p + n * 16 > len(d):
            raise ValueError("vertex colour count/extent differs from positions")
        out += struct.pack("<I", n)
        for i in range(n):
            rgba = struct.unpack_from("<4f", d, p + i * 16)
            if any(v < 0 or v > 255 or int(v) != v for v in rgba):
                raise ValueError("vertex colour outside integral RGBA8")
            out += bytes(int(v) for v in rgba)
    return bytes(out)

def load(arg):
    return open(arg, "rb").read() if os.path.exists(arg) else afs.entry(int(arg, 0))

def main(a):
    d = load(a[1])
    info = parse(d)
    if a[0] == "info":
        print(f"flags {info['flags']:#x}: {len(info['models'])} models, "
              f"{len(info['materials'])} materials, {len(info['textures'])} textures")
        for i, m in enumerate(info["models"]):
            v, n, st, prims, ml, pm = mesh(d, m) if m["kind"] == 2 else ([], [], [], [], [], [])
            print(f"  model {i}: kind {m['kind']} attrs {[ATTR.get(k, hex(k)) for k in m['attrs']]}"
                  f" {len(v)} verts {len(prims)} prims mats {ml}")
        for i, mt in enumerate(info["materials"]):
            print(f"  material {i}: tex {mt['texture']} diffuse {mt['diffuse']}")
        for t in info["textures"]:
            print(f"  texture {t[0]}: {t[1]}x{t[2]}")
    elif a[0] == "pmd":
        meshes = [mesh(d, m) for m in info["models"] if m["kind"] == 2]
        open(a[2], "wb").write(pmd_pack(info, meshes))
        print(a[2], len(meshes), "meshes")
    elif a[0] == "pvc":
        open(a[2], "wb").write(pvc_pack(d, info))
        print(a[2], sum(m["kind"] == 2 for m in info["models"]), "meshes")
    elif a[0] == "obj":
        out = a[2]; os.makedirs(out, exist_ok=True)
        name = "amo" + os.path.basename(a[1])
        with open(f"{out}/{name}.mtl", "w") as f:
            for i, mt in enumerate(info["materials"]):
                f.write(f"newmtl mat{i}\nKd {mt['diffuse'][0]:.4f} {mt['diffuse'][1]:.4f} {mt['diffuse'][2]:.4f}\n"
                        f"Ns {mt['power']:.1f}\n")
                if mt["texture"] >= 0:
                    f.write(f"map_Kd tex{mt['texture']}.png\n")
        base = tbase = nbase = 1
        with open(f"{out}/{name}.obj", "w") as f:
            f.write(f"mtllib {name}.mtl\n")
            for i, m in enumerate(info["models"]):
                if m["kind"] != 2:
                    continue
                v, n, st, prims, ml, pm = mesh(d, m)
                f.write(f"o model{i}\n")
                f.writelines(f"v {x:.5f} {-y:.5f} {-z:.5f}\n" for x, y, z in v)  # PS2 y-down
                f.writelines(f"vt {s:.5f} {1 - t:.5f}\n" for s, t in st)
                f.writelines(f"vn {x:.5f} {-y:.5f} {-z:.5f}\n" for x, y, z in n)
                def ref(k):
                    if st and n:
                        return f"{k + base}/{k + tbase}/{k + nbase}"
                    if st:
                        return f"{k + base}/{k + tbase}"
                    return f"{k + base}//{k + nbase}" if n else str(k + base)
                cur = None
                for j, (cull, idx) in enumerate(prims):
                    mat = ml[pm[j]] if j < len(pm) and pm[j] < len(ml) else None
                    if mat is not None and mat != cur:
                        f.write(f"usemtl mat{mat}\n"); cur = mat
                    for tri in strip_tris(idx):
                        f.write("f " + " ".join(ref(t) for t in tri) + "\n")
                base += len(v); tbase += len(st); nbase += len(n)
        print(f"{out}/{name}.obj")

if __name__ == "__main__":
    main(sys.argv[1:])
