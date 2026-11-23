#!/usr/bin/env python3
"""Tests for port/tools/data_init.py with a synthetic one-segment ELF (no disc needed)."""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import data_init

BASE = 0x100000


def make_elf(payload):
    """Minimal little-endian ELF: header + one PT_LOAD program header mapping payload at BASE."""
    header = bytearray(0x34)
    header[:4] = b'\x7fELF'
    struct.pack_into('<I', header, 0x1C, 0x34)      # e_phoff
    struct.pack_into('<H', header, 0x2C, 1)         # e_phnum
    ph = struct.pack('<8I', 1, 0x54, BASE, BASE, len(payload), len(payload) + 0x100, 0, 0)
    return bytes(header) + ph + payload


class DataInitTest(unittest.TestCase):
    def setUp(self):
        words = [0] * 64
        words[0] = BASE + 0x40         # fn_tbl[0] -> func_a
        words[1] = 0
        words[2] = BASE + 0x80         # ptr_tbl[0] -> str_a + 0
        words[3] = BASE + 0x82         # ptr_tbl[1] -> str_a + 2
        words[4] = 0x12345678          # plain
        words[6] = BASE + 0x40         # mixed[0]: address
        words[7] = 7                   # mixed[1]: data
        payload = bytearray(struct.pack('<64I', *words))
        payload[0x80:0x84] = b'hi\x00\x00'
        self.dir = tempfile.mkdtemp()
        self.elf = os.path.join(self.dir, 'x.elf')
        open(self.elf, 'wb').write(make_elf(bytes(payload)))
        self.syms = os.path.join(self.dir, 'syms.txt')
        open(self.syms, 'w').write(
            'fn_tbl = 0x%X; // size:0x8\n' % BASE +
            'ptr_tbl = 0x%X; // size:0x8\n' % (BASE + 8) +
            'plain = 0x%X; // size:0x4\n' % (BASE + 16) +
            'zeros = 0x%X; // size:0x4\n' % (BASE + 20) +
            'mixed = 0x%X; // size:0x8\n' % (BASE + 24) +
            'func_a = 0x%X; // type:func\n' % (BASE + 0x40) +
            'str_a = 0x%X; // size:0x4\n' % (BASE + 0x80))

    def run_gen(self, *names):
        elf, segs = data_init.load_elf(self.elf)
        return data_init.generate(elf, segs, data_init.load_symbols(self.syms), list(names))

    def test_kinds(self):
        _, kinds, _ = self.run_gen('fn_tbl', 'ptr_tbl', 'plain', 'zeros', 'mixed')
        self.assertEqual(kinds, {'fn_tbl': 'functions', 'ptr_tbl': 'pointers', 'plain': 'plain',
                                 'zeros': 'zero', 'mixed': 'mixed', 'str_a': 'plain'})

    def test_function_table_and_pointer_targets(self):
        text, _, _ = self.run_gen('fn_tbl', 'ptr_tbl')
        self.assertIn('void (*fn_tbl[2])() = {func_a, 0};', text)
        self.assertIn('void *ptr_tbl[2] = {(void *)((char *)str_a + 0), (void *)((char *)str_a + 2)};', text)
        self.assertIn('unsigned char str_a[8] __attribute__((aligned(16))) = {104,105,0,0};', text)

    def test_mixed_and_missing_are_reported(self):
        text, _, unresolved = self.run_gen('mixed', 'nosuch')
        self.assertIn(('mixed', 'mixed: bytes copied, guest addresses inside not translated'), unresolved)
        self.assertIn(('nosuch', 'no sized data symbol'), unresolved)
        self.assertIn('"mixed: mixed: bytes copied, guest addresses inside not translated", ', text)


if __name__ == '__main__':
    unittest.main()
