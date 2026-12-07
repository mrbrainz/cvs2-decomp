#!/usr/bin/env python3
"""P198: texture pack loader tests (port/tools/wasm_host_texpack.c) on generated packs. Usage: test_texpack.py DRIVER
(port/tests/test_texpack.c, built by make -C port test)."""
import hashlib, json, os, random, struct, subprocess, sys, tempfile, unittest, zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "tools"))
from hd_pack_index import tile  # the index writer's own hash

DRIVER = None
CH = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}


def paeth(a, b, c):
    p = a + b - c
    return min((a, b, c), key=lambda v: abs(p - v))   # min keeps the first of equals: a, b, c order


def png(w, h, ct, px, depth=8, filters=(0,), level=6, strategy=0, interlace=0):
    """px: raw rows, bytes (packed when depth < 8)."""
    stride, bpp = (w * CH[ct] * depth + 7) // 8, max(1, CH[ct] * depth // 8)
    raw, prev = b"", bytes(stride)
    for y in range(h):
        row, f = px[y * stride:(y + 1) * stride], filters[y % len(filters)]
        out = bytearray()
        for x in range(stride):
            a, b, c = row[x - bpp] if x >= bpp else 0, prev[x], prev[x - bpp] if x >= bpp else 0
            out.append((row[x] - (0, a, b, (a + b) // 2, paeth(a, b, c))[f]) & 255)
        raw, prev = raw + bytes([f]) + out, row
    z = zlib.compressobj(level, zlib.DEFLATED, 15, 9, strategy)
    data = z.compress(raw) + z.flush()
    chunk = lambda t, d: struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    half = len(data) // 2
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, depth, ct, 0, 0, interlace))
            + chunk(b"IDAT", data[:half]) + chunk(b"IDAT", data[half:]) + chunk(b"IEND", b""))


def run(*a, env=None):
    r = subprocess.run([DRIVER, *map(str, a)], capture_output=True, text=True, env={**os.environ, **(env or {})}, timeout=60)
    return r.returncode, r.stdout + r.stderr


def swap(i):
    return i & 0xE7 | (i & 8) << 1 | (i & 16) >> 1


class Png(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.mkdtemp()
        self.rnd = random.Random(198)

    def decode(self, data):
        p, o = self.d + "/a.png", self.d + "/o"
        open(p, "wb").write(data)
        code, out = run("png", p, o)
        return open(o, "rb").read() if code == 0 else (code, out.strip())

    def test_colour_types(self):
        w, h = 61, 40
        for ct in (0, 2, 4, 6):
            noisy = self.rnd.randbytes(w * h * CH[ct])
            flat = bytes((i // 50) & 255 for i in range(w * h * CH[ct]))
            for px in (noisy, flat):
                want = bytearray()
                for i in range(w * h):
                    p = px[i * CH[ct]:(i + 1) * CH[ct]]
                    rgb = p[:3] if ct in (2, 6) else p[:1] * 3
                    want += rgb + bytes([((p[-1] if ct in (4, 6) else 255) + 1) // 2])
                for level, strategy in ((0, 0), (6, 0), (9, 0), (6, zlib.Z_FIXED), (6, zlib.Z_HUFFMAN_ONLY), (6, zlib.Z_RLE)):
                    with self.subTest(ct=ct, level=level, strategy=strategy):
                        self.assertEqual(self.decode(png(w, h, ct, px, filters=(0, 1, 2, 3, 4), level=level, strategy=strategy)), bytes(want))

    def test_indexed_depths(self):
        w, h = 13, 9
        for depth in (1, 2, 4, 8):
            idx = [self.rnd.randrange(1 << depth) for _ in range(w * h)]
            rows = b""
            for y in range(h):
                v = "".join(f"{i:0{depth}b}" for i in idx[y * w:(y + 1) * w])
                v += "0" * (-len(v) % 8)
                rows += int(v, 2).to_bytes(len(v) // 8, "big")
            self.assertEqual(self.decode(png(w, h, 3, rows, depth=depth)), bytes(idx))

    def test_refused_and_damaged(self):
        good = png(32, 32, 6, self.rnd.randbytes(32 * 32 * 4), filters=(4,))
        self.assertEqual(self.decode(b"x" * 60), (3, "not a PNG"))
        self.assertEqual(self.decode(png(8, 8, 2, bytes(192), interlace=1)), (3, "interlaced PNG not supported"))
        for n in range(0, len(good) - 20, 97):
            self.assertEqual(self.decode(good[:n])[0], 3)
        for _ in range(150):   # any answer but a crash
            b = bytearray(good)
            b[self.rnd.randrange(41, len(b))] ^= 1 << self.rnd.randrange(8)
            r = self.decode(bytes(b))
            self.assertTrue(isinstance(r, bytes) or r[0] == 3, r)


class Pack(unittest.TestCase):
    """8-bit pictures of 32 x 32 at 2x, and sprite cells of 8 x 8."""
    def setUp(self):
        self.d = tempfile.mkdtemp()
        self.rnd = random.Random(1)
        self.idx = bytes(self.rnd.randrange(256) for _ in range(1024))
        self.red = [(200, i // 8, 10, 128) for i in range(256)]      # live colour of each index
        self.blue = [(10, i // 8, 200, 128) for i in range(256)]
        self.enabled = []

    def pack(self, id, images, scale=2, **over):
        """images: key -> (w, h, tiles, png bytes[, manifest fields])"""
        d = f"{self.d}/plugins/{id}"
        man, ix = {}, {}
        for k, (w, h, tiles, data, *more) in images.items():
            os.makedirs(os.path.dirname(f"{d}/{k}"), exist_ok=True)
            open(f"{d}/{k}.png", "wb").write(data)
            man[k] = {"post_sha256": hashlib.sha256(data).hexdigest(), **(more[0] if more else {})}
            ix[k] = {"w": w, "h": h, "format": "psmt8", "tiles": tiles}
        os.makedirs(d, exist_ok=True)
        plugin = {"format": 1, "game": "SLUS-20246", "id": id, "name": id, "version": "1", "kind": "texture-pack", "texture_pack": {"scale": scale}}
        for name, v in (("plugin", {**plugin, **over}), ("manifest", {"schema": 1, "entries": man}), ("index", {"schema": 1, "hash": "fnv1a64", "entries": ix})):
            json.dump(v, open(f"{d}/{name}.json", "w"))
        self.enabled.append(id)
        json.dump({"format": 1, "enabled": self.enabled}, open(self.d + "/plugins.json", "w"))
        return d

    def make(self, pal, pix=None, psm=0x13, stride=32, rect=(0, 0, 32, 32), passes=0, env=None):
        clut = bytearray(1024)
        for i, c in enumerate(pal):
            at = swap(i) if psm == 0x13 else i
            clut[at * 4:at * 4 + 4] = bytes(c)
        for n, v in (("pix", self.idx if pix is None else pix), ("clut", bytes(clut))):
            open(f"{self.d}/{n}", "wb").write(v)
        code, log = run("make", self.d, stride, psm, *rect, 0, passes, self.d + "/pix", self.d + "/clut", self.d + "/out", env=env)
        return code, log, open(self.d + "/out", "rb").read() if code == 0 else b""

    def picture(self, pal, idx=None):
        """RGB PNG of the 32 x 32 picture in pal at 2x, a touch brighter than the original; the texels it must give"""
        idx = self.idx if idx is None else idx
        rgb = b"".join(bytes(min(255, v + 3) for v in pal[idx[y // 2 * 32 + x // 2]][:3]) for y in range(64) for x in range(64))
        return png(64, 64, 2, rgb), b"".join(rgb[i:i + 3] + b"\x80" for i in range(0, len(rgb), 3))

    def test_colours_choose_between_same_indices(self):
        t = [tile(0, 0, 32, 32, self.idx)]
        (a, wa), (b, wb) = self.picture(self.red), self.picture(self.blue)
        self.pack("p", {"tex/a": (32, 32, t, a), "tex/b": (32, 32, t, b)})
        for env in ({}, {"CVS2_TEXPACK_SYNC": "1"}):
            self.assertEqual(self.make(self.red, env=env)[2], wa)
            self.assertEqual(self.make(self.blue, env=env)[2], wb)
        self.assertEqual(self.make([(0, 255, 0, 128)] * 256)[0], 4)   # neither has these colours
        self.assertEqual(self.make(self.red, pix=self.idx[::-1])[0], 3)

    def test_alpha_is_the_live_one(self):
        # the disc's alpha d is exported as min(255, 2d) and halved by the game: 255, 160, 128, 60 and 0 in 8-texel blocks
        disc = (255, 160, 128, 60, 0)
        idx = bytes((x // 8 + y // 8 * 4) % 5 for y in range(32) for x in range(32))
        pal = [(90, 80, 70, 128 if d == 255 else d // 2) for d in disc]
        rgba = b"".join(bytes((90, 80, 70, min(255, 2 * disc[idx[y // 2 * 32 + x // 2]]))) for y in range(64) for x in range(64))
        self.pack("p", {"tex/a": (32, 32, [tile(0, 0, 32, 32, idx)], png(64, 64, 6, rgba))})
        px = self.make(pal, pix=idx)[2]
        for y in range(64):
            for x in range(64):
                if 2 < x % 16 < 13 and 2 < y % 16 < 13:   # inside a block
                    self.assertEqual(px[(y * 64 + x) * 4 + 3], pal[idx[y // 2 * 32 + x // 2]][3])

    def test_indexed_takes_live_palette(self):
        up = bytes(self.idx[y // 2 * 32 + x // 2] ^ (x & 1) for y in range(64) for x in range(64))
        self.pack("p", {"tex/a": (32, 32, [tile(0, 0, 32, 32, self.idx)], png(64, 64, 3, up))})
        for pal in (self.red, self.blue):
            self.assertEqual(self.make(pal)[2], b"".join(bytes(pal[i]) for i in up))

    def test_sprite_cells(self):
        cell = bytes(self.rnd.randrange(16) for _ in range(64))
        up = bytes(15 - cell[y // 2 * 8 + x // 2] for y in range(16) for x in range(16))
        img = (8, 8, [tile(0, 0, 8, 8, cell)], png(16, 16, 3, up))
        self.pack("p", {"ss/1/chars/0": img})
        page = bytearray(32 * 32)                      # the cell at 16, 8 of a 32 x 32 page
        for y in range(8):
            page[(8 + y) * 32 + 16:(8 + y) * 32 + 24] = cell[y * 8:y * 8 + 8]
        t4 = bytes(page[i] | page[i + 1] << 4 for i in range(0, 1024, 2))
        want = [[page[y // 2 * 32 + x // 2] for x in range(64)] for y in range(64)]
        for y in range(16):
            want[16 + y][32:48] = up[y * 16:y * 16 + 16]
        tex = lambda rows: b"".join(bytes(self.red[i]) for r in rows for i in r)
        self.assertEqual(self.make(self.red[:16], t4, 0x14)[2], tex(want))
        # only a region of the page uploaded: cells keep their places in the page
        self.assertEqual(self.make(self.red[:16], t4[4 * 16:], 0x14, rect=(12, 4, 20, 16))[2], tex(r[24:64] for r in want[8:40]))
        self.pack("p", {"ss/1/chars/0": (*img, {"class": "char_sprite"})})   # fighters stay the game's own
        self.assertEqual(self.make(self.red[:16], t4, 0x14)[0], 3)

    def test_fallbacks(self):
        good, _ = self.picture(self.red)
        t = [tile(0, 0, 32, 32, self.idx)]
        for data, why in ((b"no", "not a PNG"), (png(32, 32, 2, bytes(3072)), "wrong size"), (None, "file missing"), (good + b"x", "sha256 differs")):
            d = self.pack("p", {"tex/a": (32, 32, t, data or good)})
            if data is None:
                os.remove(d + "/tex/a.png")
            elif why.startswith("sha"):
                open(d + "/tex/a.png", "ab").write(b"y")
            code, log, _ = self.make(self.red)
            self.assertEqual(code, 4)
            self.assertIn(f"[texpack] tex/a: {why}", log)

    def test_one_pack_first_by_id_and_refusals(self):
        t = [tile(0, 0, 32, 32, self.idx)]
        (a, wa) = self.picture(self.red)
        self.pack("c", {"tex/a": (32, 32, t, a)})
        self.pack("b", {"tex/a": (32, 32, t, a)})
        self.pack("a", {"tex/a": (32, 32, t, a)}, scale=9)
        code, log, px = self.make(self.red)
        self.assertEqual(px, wa)
        self.assertIn("plugins: a refused: texture_pack.scale must be a whole number 2-8", log)
        self.assertIn("plugins: b 1 (texture pack): 1 images at 2x, 1 tiles", log)
        self.assertIn("plugins: c not used: texture pack b is already active", log)
        self.enabled = []
        for over, why in (({"game": "X"}, "not a plugin for SLUS-20246"), ({"min_engine": 3}, "needs a newer engine"), ({"format": 2}, "format is newer")):
            self.pack("p", {"tex/a": (32, 32, t, a)}, **over)
            code, log, _ = self.make(self.red)
            self.assertEqual(code, 3)
            self.assertIn("plugins: p refused: " + why, log)
        self.pack("p", {"tex/../../a": (32, 32, t, a)})
        self.assertIn("refused: bad key", self.make(self.red)[1])
        os.remove(self.pack("p", {"tex/a": (32, 32, t, a)}) + "/index.json")
        self.assertIn("refused: its index is missing", self.make(self.red)[1])


if __name__ == "__main__":
    DRIVER = os.path.abspath(sys.argv.pop(1))
    unittest.main(warnings="ignore")
