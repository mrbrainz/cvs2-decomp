#!/usr/bin/env python3
"""Unit tests for port/psp/tools/pack_psar.py."""
import pathlib
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import pack_psar  # noqa: E402


def _make_dummy_pbp(sfo=b'SFO', prx=b'~PSP_ELF_DATA', psar=b''):
    # 40-byte PBP header + SFO + DATA.PSP (+ optional DATA.PSAR)
    sfo_off = 40
    psp_off = sfo_off + len(sfo)
    psar_off = psp_off + len(prx)
    offsets = [sfo_off, psp_off, psp_off, psp_off, psp_off, psp_off, psp_off, psar_off]
    hdr = struct.pack('<4sI8I', b'\x00PBP', 0x00010000, *offsets)
    return hdr + sfo + prx + psar


def _iso_lookup(iso, path, base=0):
    pvd = iso[base + 16 * 2048:base + 17 * 2048]
    assert pvd[0] == 1 and pvd[1:6] == b'CD001'
    lba = struct.unpack_from('<I', pvd, 156 + 2)[0]
    size = struct.unpack_from('<I', pvd, 156 + 10)[0]
    parts = [p for p in path.strip('/').split('/') if p]
    for idx, comp in enumerate(parts):
        found = None
        nsec = (size + 2047) // 2048
        for s in range(nsec):
            sec = iso[base + (lba + s) * 2048:base + (lba + s + 1) * 2048]
            at = 0
            while at < 2048:
                rlen = sec[at]
                if rlen == 0:
                    break
                nlen = sec[at + 32]
                name = sec[at + 33:at + 33 + nlen].decode('ascii', 'ignore').split(';')[0]
                if name.upper() == comp.upper():
                    elba = struct.unpack_from('<I', sec, at + 2)[0]
                    esz = struct.unpack_from('<I', sec, at + 10)[0]
                    edir = (sec[at + 25] & 2) != 0
                    found = (elba, esz, edir)
                    break
                at += rlen
            if found:
                break
        assert found is not None, f'missing {comp} in {path}'
        lba, size, is_dir = found
        if idx < len(parts) - 1:
            assert is_dir
        else:
            assert not is_dir
    off = base + lba * 2048
    return iso[off:off + size]


class PackPsarTest(unittest.TestCase):
    def test_build_iso_and_lookup(self):
        elf = b'\x7fELF' + b'\x01\x01\x01' + b'\x00' * 45 + b'CVS2_TEST_ELF'
        files = [
            ('SLUS_202.46', elf),
            ('PS2/AFS00.AFS', b'AFS\x00' + b'A' * 3000),
            ('PS2/AFS01.AFS', b'AFS01_DATA'),
            ('PS2/AFS02.AFS', b'AFS02_DATA'),
            ('PS2/AFS03.AFS', b'AFS03_DATA'),
        ]
        iso = pack_psar.build_iso_bytes(files)
        self.assertEqual(len(iso) % 2048, 0)
        self.assertEqual(_iso_lookup(iso, '/SLUS_202.46'), elf)
        self.assertEqual(_iso_lookup(iso, '/PS2/AFS00.AFS'), files[1][1])
        self.assertEqual(_iso_lookup(iso, '/PS2/AFS03.AFS'), files[4][1])

    def test_dir_sector_overflow(self):
        # > 50 files in PS2/ forces directory records across multiple 2048-byte sectors
        files = [('SLUS_202.46', b'\x7fELF' + b'\x00' * 60)]
        for i in range(60):
            files.append((f'PS2/FILE_{i:03d}.BIN', f'payload_{i}'.encode()))
        iso = pack_psar.build_iso_bytes(files)
        self.assertEqual(_iso_lookup(iso, '/PS2/FILE_000.BIN'), b'payload_0')
        self.assertEqual(_iso_lookup(iso, '/PS2/FILE_059.BIN'), b'payload_59')

    def test_attach_and_replace_psar(self):
        with tempfile.TemporaryDirectory() as td:
            td = pathlib.Path(td)
            src = td / 'disc'
            (src / 'PS2').mkdir(parents=True)
            (src / 'SLUS_202.46').write_bytes(b'\x7fELF' + b'\x00' * 60)
            (src / 'PS2' / 'AFS00.AFS').write_bytes(b'AFS_ZERO')

            iso_path = td / 'test.iso'
            pack_psar.build_iso_from_dir(src, iso_path)

            eboot_in = td / 'EBOOT_in.PBP'
            eboot_in.write_bytes(_make_dummy_pbp(psar=b'OLD_STALE_PSAR'))

            eboot_out = td / 'EBOOT_out.PBP'
            off, sz = pack_psar.attach_psar(eboot_in, iso_path, eboot_out)
            info = pack_psar.inspect_pbp(eboot_out)
            self.assertEqual(info['psar_offset'], off)
            self.assertEqual(info['psar_size'], sz)
            packed = eboot_out.read_bytes()
            self.assertEqual(_iso_lookup(packed, '/SLUS_202.46', base=off), b'\x7fELF' + b'\x00' * 60)
            self.assertEqual(_iso_lookup(packed, '/PS2/AFS00.AFS', base=off), b'AFS_ZERO')


if __name__ == '__main__':
    unittest.main()
