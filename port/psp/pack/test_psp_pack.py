#!/usr/bin/env python3
"""Unit tests for port/psp/pack/psp_pack.py."""
import io
import os
import struct
import sys
import tempfile
import unittest
import zipfile
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import psp_pack


def _make_pbp(sections: list[bytes]) -> bytes:
    offs = []
    cur = 40
    for s in sections:
        offs.append(cur)
        cur += len(s)
    return b"\x00PBP" + struct.pack("<I", 0x00010000) + struct.pack("<8I", *offs) + b"".join(sections)


def _make_mini_iso(files: dict[str, bytes]) -> bytes:
    entries = [(p, len(b), io.BytesIO(b).read) for p, b in files.items()]
    return b"".join(psp_pack.mini_iso(entries))


class PspPackTest(unittest.TestCase):
    def _sample_files(self):
        return {
            "/SLUS_202.46": b"SLUS_DATA" * 10,
            "/PS2/AFS00.AFS": b"AFS\x00" + b"\x00" * 100,
            "/PS2/AFS01.AFS": b"AFS\x00" + b"\x01" * 100,
            "/PS2/AFS02.AFS": b"AFS\x00" + b"\x02" * 100,
            "/PS2/AFS03.AFS": b"AFS\x00" + b"\x03" * 100,
        }

    def test_open_iso_bin_cue_cso_zip(self):
        iso_bytes = _make_mini_iso(self._sample_files())
        with tempfile.TemporaryDirectory() as td:
            # 1. .iso
            iso_p = os.path.join(td, "disc.iso")
            with open(iso_p, "wb") as f:
                f.write(iso_bytes)
            with psp_pack.open_image(iso_p) as img:
                self.assertEqual(set(psp_pack.iso_files(img)), set(psp_pack.KEEP))

            # 2. 2352-byte .bin + .cue (MODE1/2352 -> 16-byte header)
            bin_p = os.path.join(td, "disc.bin")
            with open(bin_p, "wb") as f:
                for off in range(0, len(iso_bytes), 2048):
                    f.write(b"\x00" * 16 + iso_bytes[off : off + 2048] + b"\x00" * (2352 - 2048 - 16))
            cue_p = os.path.join(td, "disc.cue")
            with open(cue_p, "w", encoding="utf-8") as f:
                f.write('FILE "disc.bin" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n')
            with psp_pack.open_image(bin_p) as img:
                self.assertEqual(set(psp_pack.iso_files(img)), set(psp_pack.KEEP))
            with psp_pack.open_image(cue_p) as img:
                self.assertEqual(set(psp_pack.iso_files(img)), set(psp_pack.KEEP))

            # 3. CISO v1 (.cso)
            cso_p = os.path.join(td, "disc.cso")
            block = 2048
            nblocks = len(iso_bytes) // block
            comp_blocks = [zlib.compress(iso_bytes[i * block : (i + 1) * block])[2:-4] for i in range(nblocks)]
            pos = 24 + 4 * (nblocks + 1)
            idx = []
            for b in comp_blocks:
                idx.append(pos)
                pos += len(b)
            idx.append(pos)
            with open(cso_p, "wb") as f:
                f.write(struct.pack("<4sIQIBB2x", b"CISO", 0, len(iso_bytes), block, 1, 0))
                f.write(struct.pack(f"<{len(idx)}I", *idx))
                for b in comp_blocks:
                    f.write(b)
            with psp_pack.open_image(cso_p) as img:
                self.assertEqual(set(psp_pack.iso_files(img)), set(psp_pack.KEEP))

            # 4. .zip (deflated)
            zip_p = os.path.join(td, "disc.zip")
            with zipfile.ZipFile(zip_p, "w", compression=zipfile.ZIP_DEFLATED) as z:
                z.write(iso_p, "disc.iso")
            with psp_pack.open_image(zip_p) as img:
                self.assertEqual(set(psp_pack.iso_files(img)), set(psp_pack.KEEP))

    def test_validate_slus_rejects_bad_hash(self):
        iso_bytes = _make_mini_iso(self._sample_files())
        with tempfile.TemporaryDirectory() as td:
            iso_p = os.path.join(td, "disc.iso")
            pbp_in = os.path.join(td, "base.pbp")
            pbp_out = os.path.join(td, "out.pbp")
            with open(iso_p, "wb") as f:
                f.write(iso_bytes)
            with open(pbp_in, "wb") as f:
                f.write(_make_pbp([b"SFO", b"", b"", b"", b"", b"", b"ELF", b""]))
            with self.assertRaises(SystemExit):
                psp_pack.pack_eboot(iso_p, pbp_in, pbp_out, no_art=True, verify_hash=True)

    def test_pack_eboot_builds_psar_and_sections(self):
        iso_bytes = _make_mini_iso(self._sample_files())
        with tempfile.TemporaryDirectory() as td:
            iso_p = os.path.join(td, "disc.iso")
            pbp_in = os.path.join(td, "base.pbp")
            pbp_out = os.path.join(td, "out.pbp")
            icon_p = os.path.join(td, "icon0.png")
            pic_p = os.path.join(td, "pic1.png")
            with open(iso_p, "wb") as f:
                f.write(iso_bytes)
            with open(pbp_in, "wb") as f:
                f.write(_make_pbp([b"SFO", b"", b"", b"", b"", b"", b"ELF", b""]))
            with open(icon_p, "wb") as f:
                f.write(b"ICON0_BYTES")
            with open(pic_p, "wb") as f:
                f.write(b"PIC1_BYTES")

            psar_len = psp_pack.pack_eboot(
                iso_p,
                pbp_in,
                pbp_out,
                icon0_path=icon_p,
                pic1_path=pic_p,
                snd0_tool="",
                no_art=True,
                verify_hash=False,
            )
            self.assertGreater(psar_len, 20 * 2048)
            with open(pbp_out, "rb") as f:
                out = f.read()
            offs = list(struct.unpack_from("<8I", out, 8)) + [len(out)]
            self.assertEqual(out[offs[1] : offs[2]], b"ICON0_BYTES")
            self.assertEqual(out[offs[4] : offs[5]], b"PIC1_BYTES")
            self.assertEqual(offs[7] % psp_pack.SECTOR, 0)
            psar = io.BytesIO(out[offs[7] :])
            self.assertEqual(set(psp_pack.iso_files(psar)), set(psp_pack.KEEP))


if __name__ == "__main__":
    unittest.main()
