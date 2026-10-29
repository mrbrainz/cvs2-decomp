"""TD-031/TD-035: find_files.read_relocs on a synthetic ELF, and a local golden-output check on the
disc ELF (skipped without it; the snapshot in try/ is gitignored and written on the first run)."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

import find_files

ROOT = Path(__file__).resolve().parents[1]
SNAPSHOT = ROOT / "try/find_files_snapshot.txt"


def elf(sections, header=b"\x7fELF\x01\x01"):
    """sections: (type, flags, info, payload). Section 0 is the null section."""
    body, shdrs = bytearray(0x34), [bytes(40)]
    for typ, flags, info, payload in sections:
        off = len(body)
        body += payload
        shdrs.append(struct.pack("<10I", 0, typ, flags, 0, off, len(payload), 0, info, 4, 0))
    shoff = len(body)
    body[:6] = header
    struct.pack_into("<I", body, 0x20, shoff)
    struct.pack_into("<H", body, 0x30, len(shdrs))
    return bytes(body) + b"".join(shdrs)


def rel(*entries, rela=False):
    return b"".join(struct.pack("<III" if rela else "<II", off, sym << 8 | 4, *([0] if rela else []))
                    for off, sym in entries)


class ReadRelocs(unittest.TestCase):
    def relocs(self, data):
        with tempfile.NamedTemporaryFile(suffix=".elf") as f:
            f.write(data); f.flush()
            return list(find_files.read_relocs(f.name))

    def test_only_allocated_targets_and_rela(self):
        data = elf([(1, 2, 0, bytes(16)),            # 1: .text (SHF_ALLOC)
                    (1, 0, 0, bytes(16)),            # 2: .debug (not allocated)
                    (9, 0, 1, rel((0x10, 5))),       # REL -> .text: kept
                    (9, 0, 2, rel((0x20, 6))),       # REL -> .debug: dropped (false vote)
                    (4, 0, 1, rel((0x30, 7), rela=True)),  # RELA -> .text: kept
                    (9, 0, 99, rel((0x40, 8)))])     # bad sh_info: ignored
        self.assertEqual(self.relocs(data), [(0x10, 5), (0x30, 7)])

    def test_rejects_non_elf_and_wrong_class(self):
        for header in (b"\x7fBAD\x01\x01", b"\x7fELF\x02\x01", b"\x7fELF\x01\x02"):
            with self.assertRaises(ValueError):
                self.relocs(elf([], header))


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class GoldenOutput(unittest.TestCase):
    def test_disc_elf_output_matches_snapshot(self):
        out = subprocess.run([sys.executable, "tools/find_files.py", "disc/SLUS_202.46"], cwd=ROOT, check=True,
                             capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout
        self.assertGreater(len(out.splitlines()), 500)
        if not SNAPSHOT.exists():
            SNAPSHOT.write_text(out)
            self.skipTest(f"wrote first snapshot {SNAPSHOT.relative_to(ROOT)}")
        self.assertEqual(out, SNAPSHOT.read_text())


if __name__ == "__main__":
    unittest.main()
