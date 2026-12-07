#!/usr/bin/env python3
"""Tests for port/tools/guest_image.py; synthetic words and symbols, no disc data."""
import contextlib
import io
import os
import struct
import sys
import tempfile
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
        self.assertIn('inside moved,', unresolved[0])
        self.assertIn('points at local, static', unresolved[1])


class Output(unittest.TestCase):
    def test_aliases(self):
        text = guest_image.assembly(SYMBOLS, {'record'}, 64, LO)
        self.assertIn('port_guest_image:\n\t.skip\t64\n', text)   # P216: no bytes of the block
        self.assertIn('\t.set\trecord, port_guest_image+8\n\t.size\trecord, 12', text)

    def test_fixups_declare_and_write(self):
        text = guest_image.fixups({LO: 'f'}, {LO + 4: 'moved'}, ['a: b'], LO, size=48, sha256='ab12')
        for part in ('port_guest_image_load(port_guest_image, 0x400000u, 48u, "ab12");', 'extern void f();', 'extern unsigned char moved[];', '{0x400000, f},', '{0x400004, moved},',
                     'port_data_unresolved[] = {"a: b", 0};'):
            self.assertIn(part, text)

    def test_relocation_words_only(self):
        rel = words(LO, (5 << 8) | 2, LO + 4, (5 << 8) | 4)
        header = bytearray(0x34)
        struct.pack_into('<I', header, 0x20, 0x34 + len(rel))
        struct.pack_into('<H', header, 0x30, 1)
        section = struct.pack('<10I', 0, 9, 0, 0, 0x34, len(rel), 0, 0, 4, 8)
        self.assertEqual(guest_image.relocation_addresses(bytes(header) + rel + section), {LO})


class PointerList(unittest.TestCase):
    """P217: config/guest_pointers.txt, on a synthetic root (no disc data)."""
    DATA = bytes(range(0x81, 0x91))

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = tmp.name
        for d in ('config', 'disc', 'build', 'out'):
            os.mkdir(os.path.join(self.root, d))
        lo = guest_image.LO
        self.write('config/symbol_addrs.txt', 'f = 0x100000; // type:func\nraw = 0x%X; // type:data size:0x10\n'
                   'refs = 0x%X; // type:data size:0x10\ntarget = 0x%X; // type:data size:0x8\n' % (lo, lo + 16, lo + 32))
        self.symbols = guest_image.data_init.load_symbols(os.path.join(self.root, 'config/symbol_addrs.txt'))
        self.blob = self.DATA + words(FN, lo + 32, lo + 36, 7) + bytes(8)
        self.found = guest_image.find_pointers(self.blob, self.symbols, {lo + 16, lo + 20, lo + 24, lo + 28})
        self.text = guest_image.list_text(self.found, 40, 'ab12')

    def write(self, name, text):
        with open(os.path.join(self.root, name), 'w') as f:
            f.write(text)

    def read(self, name):
        with open(os.path.join(self.root, name)) as f:
            return f.read()

    def test_round_trip_holds_addresses_and_names_only(self):
        lo = guest_image.LO
        self.assertEqual(self.found, ({lo + 16: 'f'}, {lo + 20: 'target'}, {lo + 24: 'target'}))
        self.assertEqual(guest_image.read_list(self.text, self.symbols), (self.found, 40, 'ab12'))
        self.assertEqual([x for x in self.text.splitlines() if x[0] != '#'],
                         ['size 40', 'sha256 ab12', 'call f %X' % (lo + 16), 'data target %X' % (lo + 20),
                          'into target %X' % (lo + 24)])

    def test_moved_follows_what_c_defines(self):
        lo = guest_image.LO
        self.write(guest_image.LIST, self.text)
        out = os.path.join(self.root, 'out')
        _, calls, moved, unresolved = guest_image.generate(self.root, ['raw', 'target'], [], [], out)
        self.assertEqual((calls, moved, unresolved), ({lo + 16: 'f'}, {}, []))
        self.assertIn('\t.skip\t%d\n' % (guest_image.HI - lo), self.read('out/guest_image.s'))
        _, _, moved, unresolved = guest_image.generate(self.root, ['raw'], ['target'], [], out)
        self.assertEqual((moved, len(unresolved)), ({lo + 20: 'target'}, 1))
        self.assertIn('{0x%X, target},' % (lo + 20), self.read('out/guest_fixups.c'))
        _, _, moved, unresolved = guest_image.generate(self.root, ['raw'], [], ['target'], out)
        self.assertEqual((moved, len(unresolved)), ({}, 2))

    def test_renamed_symbol_stops_the_build(self):
        self.write(guest_image.LIST, self.text.replace('call f ', 'call old_name '))
        with self.assertRaisesRegex(SystemExit, 'out of date.*old_name'):
            guest_image.generate(self.root, [], [], [], os.path.join(self.root, 'out'))

    def run_main(self, command):
        with contextlib.redirect_stdout(io.StringIO()) as o, contextlib.redirect_stderr(o):
            code = guest_image.main([command], self.root, lambda root: self.text)
        return code, o.getvalue()

    def test_check_finds_a_stale_list_beside_a_matching_build(self):
        self.write(guest_image.LIST, self.text.replace('size 40', 'size 44'))
        self.assertIn('no matching build', self.run_main('check')[1])
        self.write(guest_image.ELF, '')
        self.write(guest_image.LINK_SCRIPT, '')
        code, said = self.run_main('check')
        self.assertEqual(code, 1)
        self.assertIn('guest_image.py update', said)
        self.assertEqual(self.run_main('update')[0], 0)
        self.assertEqual(self.read(guest_image.LIST), self.text)
        self.assertEqual(self.run_main('check')[0], 0)

    def test_tracked_list_names_known_symbols(self):
        with open(os.path.join(guest_image.ROOT, guest_image.LIST)) as f:
            (calls, _, _), size, sha256 = guest_image.read_list(
                f.read(), guest_image.data_init.load_symbols(os.path.join(guest_image.ROOT, guest_image.SYMBOLS)))
        self.assertEqual((len(sha256), guest_image.LO + size), (64, 0x3F1F00))
        self.assertGreater(len(calls), 10000)


if __name__ == '__main__':
    unittest.main()
