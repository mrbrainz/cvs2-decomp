#!/usr/bin/env python3
"""Tests for port/tools/guest_image.py; synthetic words and symbols, no disc data."""
import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import guest_image

LO = 0x400000
FN, FN2 = 0x100000, 0x100040
# name -> (address, is_function, size)
SYMBOLS = {'f': (FN, True, None), 'g': (FN2, True, None), 'jumps': (LO, False, 8), 'record': (LO + 8, False, 12),
           'pairs': (LO + 20, False, 4), 'moved': (LO + 24, False, 8), 'local': (LO + 32, False, 8),
           'refs': (LO + 40, False, 16)}


def words(*values):
    return struct.pack('<%dI' % len(values), *values)


class PointerWords(unittest.TestCase):
    def run_words(self, values, relocated=(), moved=(), static=(), reviewed=()):
        return guest_image.pointer_words(words(*values), SYMBOLS, set(relocated), set(moved), set(static), LO,
                                         set(reviewed))

    def blob(self, **at):
        values = [0] * 14
        for key, value in at.items():
            values[int(key[1:])] = value
        return values

    def test_table_of_functions_needs_no_relocation(self):
        calls, _, _ = self.run_words(self.blob(w0=FN, w1=FN2))
        self.assertEqual(calls, {LO: 'f', LO + 4: 'g'})

    def test_function_among_numbers_needs_a_relocation(self):
        values = self.blob(w2=FN, w3=7, w4=FN2)
        calls, _, _ = self.run_words(values, relocated=[LO + 16])
        self.assertEqual(calls, {LO + 16: 'g'})

    def test_reviewed_number_equal_to_a_function_stays_a_number(self):
        # P157: load_adrs_tbl+0x20 is the offset 0x2A4000, also pshl11_00_die0's address, with a relocation
        values = self.blob(w2=FN, w4=FN2)
        calls, _, _ = self.run_words(values, relocated=[LO + 8, LO + 16], reviewed=[LO + 16])
        self.assertEqual(calls, {LO + 8: 'f'})

    def test_data_pointers_stay_as_they_are(self):
        values = self.blob(w10=LO + 8, w11=LO + 9)
        self.assertEqual(self.run_words(values, relocated=[LO + 40, LO + 44]), ({}, {}, []))

    def test_pointer_to_moved_symbol_is_rewritten(self):
        values = self.blob(w10=LO + 24, w11=LO + 24)
        _, redirect, unresolved = self.run_words(values, relocated=[LO + 40], moved=['moved'])
        self.assertEqual((redirect, unresolved), ({LO + 40: 'moved'}, []))

    def test_inside_moved_and_static_symbols_are_reported(self):
        values = self.blob(w10=LO + 28, w11=LO + 32, w12=LO + 28)
        _, redirect, unresolved = self.run_words(values, relocated=[LO + 40, LO + 44, LO + 48], moved=['moved'],
                                                 static=['local'], reviewed=[LO + 48])
        self.assertEqual(redirect, {})
        self.assertEqual(len(unresolved), 2)
        self.assertIn('inside moved+0x4', unresolved[0])
        self.assertIn('is local, static', unresolved[1])


class Output(unittest.TestCase):
    def test_aliases(self):
        text = guest_image.assembly('/x.bin', SYMBOLS, {'record'}, 64, LO)
        self.assertIn('\t.incbin\t"/x.bin"', text)
        self.assertIn('\t.set\trecord, port_guest_image+8\n\t.size\trecord, 12', text)

    def test_fixups_declare_and_write(self):
        text = guest_image.fixups({LO: 'f'}, {LO + 4: 'moved'}, ['a: b'], LO)
        for part in ('extern void f();', 'extern unsigned char moved[];', '{0x400000, f},', '{0x400004, moved},',
                     'port_data_unresolved[] = {"a: b", 0};'):
            self.assertIn(part, text)

    def test_relocation_words_only(self):
        rel = words(LO, (5 << 8) | 2, LO + 4, (5 << 8) | 4)
        header = bytearray(0x34)
        struct.pack_into('<I', header, 0x20, 0x34 + len(rel))
        struct.pack_into('<H', header, 0x30, 1)
        section = struct.pack('<10I', 0, 9, 0, 0, 0x34, len(rel), 0, 0, 4, 8)
        self.assertEqual(guest_image.relocation_addresses(bytes(header) + rel + section), {LO})


if __name__ == '__main__':
    unittest.main()
