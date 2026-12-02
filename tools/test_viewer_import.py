"""D60 viewer_import: ISO9660 reader/extractor on a synthetic image (no disc data), sha1 and venv checks."""
import os, struct, sys, tempfile, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import viewer_import as vi

S = vi.SECTOR


def rec(name, lba, size, is_dir):
    n = len(name)
    r = bytearray(33 + n + (1 - n % 2))
    r[0] = len(r)
    struct.pack_into("<I", r, 2, lba); struct.pack_into(">I", r, 6, lba)
    struct.pack_into("<I", r, 10, size); struct.pack_into(">I", r, 14, size)
    r[25] = 2 if is_dir else 0
    r[32] = n
    r[33:33 + n] = name
    return bytes(r)


def image(files):
    """files: {"A.BIN": bytes, "SUB/B.BIN": bytes} -> ISO9660 bytes (root at 18, SUB at 19, data from 20)."""
    data, lba, ents = bytearray(), 20, {"": [], "SUB": []}
    for path, body in files.items():
        d, _, n = path.rpartition("/")
        ents[d].append((n.encode() + b";1", lba, len(body)))
        data += body + b"\0" * (-len(body) % S)
        lba += (len(body) + S - 1) // S
    sub = rec(b"\0", 19, S, True) + rec(b"\1", 18, S, True) + b"".join(rec(n, l, z, False) for n, l, z in ents["SUB"])
    root = rec(b"\0", 18, S, True) + rec(b"\1", 18, S, True) + rec(b"SUB", 19, S, True) + b"".join(rec(n, l, z, False) for n, l, z in ents[""])
    pvd = bytearray(S); pvd[0] = 1; pvd[1:6] = b"CD001"; pvd[156:156 + 34] = rec(b"\0", 18, S, True)
    img = bytearray(16 * S) + pvd + bytearray(S) + root.ljust(S, b"\0") + sub.ljust(S, b"\0") + data
    return bytes(img)


class Iso(unittest.TestCase):
    FILES = {"SLUS_202.46": b"elf" * 1000, "SUB/AFS02.AFS": bytes(range(256)) * 20, "SUB/E.BIN": b""}

    def test_extract(self):
        with tempfile.TemporaryDirectory() as d:
            iso = os.path.join(d, "x.iso")
            open(iso, "wb").write(image(self.FILES))
            with open(iso, "rb") as f:
                self.assertEqual(sorted(p for p, _, _ in vi.iso_files(f)), sorted(self.FILES))
            out = os.path.join(d, "disc")
            self.assertEqual(vi.extract_iso(iso, out, log=lambda *_: None), 3)
            for p, body in self.FILES.items():
                self.assertEqual(open(os.path.join(out, p), "rb").read(), body)
            self.assertEqual(vi.extract_iso(iso, out, log=lambda *_: None), 0)  # same sizes: kept
            self.assertEqual(vi.extract_iso(iso, out, force=True, log=lambda *_: None), 3)

    def test_not_iso(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "raw.bin")
            open(p, "wb").write(bytes(20 * S))
            with self.assertRaises(vi.IsoError):
                vi.extract_iso(p, os.path.join(d, "out"), log=lambda *_: None)

    def test_sha1_and_sets(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, "config")); os.makedirs(os.path.join(d, "disc"))
            open(os.path.join(d, "config/cvs2.yaml"), "w").write("sha1: a9993e364706816aba3e25717850c26c9cd0d89d\n")
            open(os.path.join(d, "disc/SLUS_202.46"), "wb").write(b"abc")
            self.assertTrue(vi.elf_sha1_ok(d)[0])
            open(os.path.join(d, "disc/SLUS_202.46"), "wb").write(b"abd")
            self.assertFalse(vi.elf_sha1_ok(d)[0])
            self.assertFalse(vi.venv_ok(d))
        self.assertEqual((len(vi.SETS), vi.SETS[0], vi.SETS[-1]), (48, 349, 490))


if __name__ == "__main__":
    unittest.main()
