#!/usr/bin/env python3
"""Tests for tools/recomp_switch_labels.py on a synthetic ELF (no disc data)."""
import json
import pathlib
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import recomp_switch_labels as rsl  # noqa: E402


def make_elf(base, words):
    """Minimal 32-bit LE ELF: null section + one PROGBITS section at `base` holding `words`."""
    data = b''.join(struct.pack('<I', w) for w in words)
    data_off = 0x34
    shoff = data_off + len(data)
    hdr = bytearray(0x34)
    hdr[:6] = b'\x7fELF\x01\x01'
    struct.pack_into('<I', hdr, 0x20, shoff)
    struct.pack_into('<HH', hdr, 0x2E, 40, 2)
    null = bytes(40)
    sec = struct.pack('<IIIIIIIIII', 0, 1, 6, base, data_off, len(data), 0, 0, 4, 0)
    return bytes(hdr) + data + null + sec


class SwitchLabelTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.dir = pathlib.Path(self.tmp.name)
        gen = self.dir / 'gen'
        gen.mkdir()
        # f: code 0x1000-0x1040, g: code 0x1040-0x1080; data from 0x1080
        (gen / 'f_0x1000.cpp').write_text('// Address: 0x1000 - 0x1040\nvoid f_0x1000() {}\n')
        (gen / 'g_0x1040.cpp').write_text('// Address: 0x1040 - 0x1080\nvoid g_0x1040() {}\n')
        self.gen = gen

    def tearDown(self):
        self.tmp.cleanup()

    def run_tool(self, words):
        elf = self.dir / 'a.elf'
        elf.write_bytes(make_elf(0x1000, words))
        out = self.dir / 'labels.json'
        rsl.main(['--elf', str(elf), '--generated', str(self.gen), '--out', str(out)])
        return json.loads(out.read_text())

    def test_tables_and_exclusions(self):
        code_f = [0x00001010] * 16          # code words that look like f addresses: never a table
        code_g = [0] * 16
        data = [
            0x1008, 0x1010, 0x1018,         # table into f (3 labels)
            0x0,                            # breaks the run
            0x1050,                         # single in-g word: not a table
            0x7,                            # breaks
            0x1044, 0x104C,                 # table into g
            0x1020, 0x1060,                 # f then g: no run of 2 in one function
            0x1022, 0x1024,                 # unaligned entry breaks the run: no table
        ]
        got = self.run_tool(code_f + code_g + data)
        self.assertEqual(got, {'1000': ['1008', '1010', '1018'], '1040': ['1044', '104c']})

    def test_ranges_from_headers(self):
        r = rsl.function_ranges(self.gen)
        self.assertEqual(r, [(0x1000, 0x1040, 0x1000), (0x1040, 0x1080, 0x1040)])

    def test_rejects_non_elf(self):
        with self.assertRaises(ValueError):
            rsl.load_sections(b'not an elf')


if __name__ == '__main__':
    unittest.main()
