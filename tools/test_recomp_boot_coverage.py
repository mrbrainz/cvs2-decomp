#!/usr/bin/env python3
"""Tests for tools/recomp_boot_coverage.py (synthetic logs and function maps; no ELF needed)."""
import pathlib
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import recomp_boot_coverage as rbc

FUNCTIONS = [
    dict(address=0x1450E0, name='main', tu='main', library=False, state='matched'),
    dict(address=0x2D64B0, name='demo_wait00', tu='demo', library=False, state='matched'),
    dict(address=0x200000, name='func_00200000', tu='pl_200000', library=False, state='asm'),
    dict(address=0x300000, name='sceGsSyncV', tu='libgraph', library=True, state='asm'),
    dict(address=0x310000, name='weird', tu=None, library=False, state='unknown'),
]


class ParseTest(unittest.TestCase):
    def test_parses_flip_name_and_address(self):
        rows = rbc.parse(['0 main_0x1450e0', '', '12 func_00200000_0x200000'])
        self.assertEqual(rows, [(0, 'main', 0x1450E0), (12, 'func_00200000', 0x200000)])

    def test_malformed_line_names_its_number(self):
        with self.assertRaisesRegex(ValueError, 'line 2'):
            rbc.parse(['0 main_0x1450e0', 'garbage'])


class CutTest(unittest.TestCase):
    def test_stops_before_first_hit(self):
        rows = [(0, 'main', 1), (5, 'demo_wait00', 2), (6, 'late', 3)]
        before, stop = rbc.cut(rows, 'demo_wait00')
        self.assertEqual(before, [(0, 'main', 1)])
        self.assertEqual(stop, (5, 'demo_wait00', 2))

    def test_missing_cut_returns_none(self):
        before, stop = rbc.cut([(0, 'main', 1)], 'demo_wait00')
        self.assertIsNone(stop)
        self.assertEqual(len(before), 1)


class WindowTest(unittest.TestCase):
    def test_flip_range(self):
        rows = [(0, 'main', 1), (1773, 'fight', 2), (1800, 'late', 3), (2600, 'after', 4)]
        self.assertEqual([r[1] for r in rbc.window(rows, 1773)], ['fight', 'late', 'after'])
        self.assertEqual([r[1] for r in rbc.window(rows, 1773, 2600)], ['fight', 'late'])
        self.assertEqual(rbc.window(rows, 3000), [])


class ClassifyTest(unittest.TestCase):
    def test_categories(self):
        rows = [(0, 'main', 0x1450E0), (1, 'func_00200000', 0x200000), (2, 'sceGsSyncV', 0x300000),
                (3, 'weird', 0x310000), (4, 'sub_400000', 0x400000)]
        out = rbc.classify(rows, FUNCTIONS)
        self.assertEqual([i['name'] for i in out['game-matched']], ['main'])
        self.assertEqual([i['name'] for i in out['game-asm']], ['func_00200000'])
        self.assertEqual(out['game-asm'][0]['address'], '0x200000')
        self.assertEqual([i['name'] for i in out['library']], ['sceGsSyncV'])
        self.assertEqual([i['name'] for i in out['unmapped']], ['weird', 'sub_400000'])

    def test_override_lines(self):
        rows = rbc.parse(['3 override:flip_0x300000'])
        self.assertEqual(rows, [(3, 'override:flip', 0x300000)])
        out = rbc.classify(rows, FUNCTIONS)
        self.assertEqual(out['hle-override'], [dict(flip=3, name='flip', address='0x300000', tu='libgraph',
                                                    replaces='sceGsSyncV')])
        self.assertEqual(out['library'], [])


if __name__ == '__main__':
    unittest.main()
