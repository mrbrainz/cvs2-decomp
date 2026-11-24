#!/usr/bin/env python3
"""Tests for tools/recomp_vu1_inventory.py (synthetic VIF streams and trace folders; no ELF needed)."""
import pathlib
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import recomp_vu1_inventory as inv


def mpg(address, instructions):
    """VIFcode MPG (num instructions of 8 bytes at VU byte address)."""
    return struct.pack('<I', (0x4A << 24) | ((len(instructions) & 0xFF) << 16) | (address // 8)) + b''.join(instructions)


def instr(ebit=False, tag=0):
    return struct.pack('<II', tag, (1 << 30) if ebit else 0)


class ParseTest(unittest.TestCase):
    def test_nop_then_aligned_mpg(self):
        code = [instr(tag=1), instr(ebit=True, tag=2)]
        stream = struct.pack('<I', 0) + mpg(0, code) + struct.pack('<I', 0x01000404)  # NOP, MPG, then STCYCL
        out = inv.parse_mpgs(stream)
        self.assertEqual([(a, n) for a, n, _ in out], [(0, 2)])
        self.assertEqual(out[0][2], b''.join(code))
        self.assertEqual(inv.ebit_addresses(0, out[0][2]), [8])

    def test_mpg_data_starts_on_the_next_8_byte_boundary(self):
        # MPG VIFcode at byte 0, so its data starts at byte 8 (one padding word at byte 4)
        stream = struct.pack('<I', (0x4A << 24) | (1 << 16) | 0x100) + struct.pack('<I', 0) + instr(ebit=True)
        out = inv.parse_mpgs(stream)
        self.assertEqual([(a, n) for a, n, _ in out], [(0x800, 1)])
        self.assertEqual(inv.ebit_addresses(0x800, out[0][2]), [0x800])


class TraceTest(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.path = pathlib.Path(self.dir.name)

    def tearDown(self):
        self.dir.cleanup()

    def write_trace(self, images):
        lines = ['# header']
        for h, (code, runs) in images.items():
            (self.path / f'code_{h}.bin').write_bytes(code)
            lines.append(f'{h} {runs} {runs * 2} 5 0 d,201 123bcc/123bcc')
        (self.path / 'inventory.txt').write_text('\n'.join(lines) + '\n')

    def test_prefix_match_ignores_leftover_tail_and_prefers_longest(self):
        short = [(0, 1, instr(tag=7))]
        long = [(0, 2, instr(tag=7) + instr(tag=8))]
        rows = [dict(name='param_0001_0002', mpgs=short), dict(name='param_0002_0002', mpgs=long)]
        self.write_trace({'aa': (instr(tag=7) + instr(tag=8) + b'\xff' * 16, 3),   # long program + old tail
                          'bb': (instr(tag=7) + instr(tag=9), 4),                  # only the short one fits
                          'cc': (instr(tag=1), 1)})                                # nothing fits
        unmatched = inv.match_images(rows, self.path, inv.read_trace(self.path))
        self.assertEqual(unmatched, ['cc'])
        self.assertEqual(rows[1]['trace']['executions'], 3)
        self.assertEqual(rows[0]['trace']['executions'], 4)
        self.assertEqual(rows[0]['trace']['tops'], {0xD, 0x201})
        self.assertEqual(rows[0]['trace']['callers'], {0x123BCC})

    def test_short_inventory_line_names_itself(self):
        (self.path / 'inventory.txt').write_text('abc 1 2\n')
        with self.assertRaisesRegex(ValueError, 'abc 1 2'):
            inv.read_trace(self.path)


if __name__ == '__main__':
    unittest.main()
