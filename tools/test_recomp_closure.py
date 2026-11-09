"""Synthetic inventory regression fixtures; no disc-derived code."""
import pathlib
import tempfile
import unittest
from unittest.mock import patch

import recomp_closure as closure


class InventoryTests(unittest.TestCase):
    def test_boundaries_and_bad_stems(self):
        with tempfile.TemporaryDirectory() as tmp:
            directory = pathlib.Path(tmp)
            bodies = {
                'flower_0x100.cpp': 'next_0x200(rdram, ctx, runtime);',
                'flClear_0x200.cpp': 'hidden_0x300(rdram, ctx, runtime);',
                'fl2D_0x400.cpp': 'hidden_0x300(rdram, ctx, runtime);',
                'flGuest_0x500.cpp': 'dispatchGuestBranch(rdram, ctx, 0x600u);',
                'leaf_0x600.cpp': '',
                'broken_0xZZ.cpp': '',
            }
            for name, text in bodies.items():
                (directory / name).write_text(text)
            with patch.object(closure, 'ROOTS', [0x100, 0x400, 0x500]), \
                 patch.object(closure, 'FLINIT_CALLEES', []), \
                 patch.object(closure, 'INDIRECT', {}), \
                 patch.object(closure, 'GUEST_FLIB', {0x500}):
                files, seen, boundaries = closure.inventory(directory)
            self.assertEqual(set(files), {0x100, 0x200, 0x400, 0x500, 0x600})
            self.assertEqual(seen, set(files))
            self.assertEqual(boundaries, {0x200: 'flClear', 0x400: 'fl2D'})


    def test_address_taken_edge(self):
        # P52: lui v1,0x2A; addiu v1,v1,-0x4BC0 builds 0x29B440 -> that body joins the closure; data values do not.
        with tempfile.TemporaryDirectory() as tmp:
            directory = pathlib.Path(tmp)
            (directory / 'root_0x100.cpp').write_text(
                'leaf_0x200(rdram, ctx, runtime);\n'
                '    // 0x104: 0x3c03002a  lui $v1, 0x2A\n'
                '    // 0x108: 0x2463b440  addiu $v1, $v1, -0x4BC0\n'
                '    // 0x10c: 0x3c040040  lui $a0, 0x40\n'
                '    // 0x110: 0x34840010  ori $a0, $a0, 0x10\n')
            (directory / 'leaf_0x200.cpp').write_text('')
            (directory / 'shell_0x29b440.cpp').write_text('')
            with patch.object(closure, 'ROOTS', [0x100]), patch.object(closure, 'FLINIT_CALLEES', []), \
                 patch.object(closure, 'INDIRECT', {}), patch.object(closure, 'GUEST_FLIB', set()):
                files, seen, _ = closure.inventory(directory)
            self.assertIn(0x29B440, seen)
            self.assertNotIn(0x400010, seen)
            self.assertEqual(closure.address_taken('// 0x0: 0x3c040040\n// 0x4: 0x34840010'), {0x400010})

    def test_root_without_edges_fails(self):
        # TD-034: a call format the regexes miss must stop the inventory, not shrink the closure.
        with tempfile.TemporaryDirectory() as tmp:
            directory = pathlib.Path(tmp)
            (directory / 'root_0x100.cpp').write_text('call(next_0x200, rdram, ctx);')  # unrecognised format
            (directory / 'next_0x200.cpp').write_text('')
            with patch.object(closure, 'ROOTS', [0x100]), patch.object(closure, 'FLINIT_CALLEES', []), \
                 patch.object(closure, 'INDIRECT', {}), patch.object(closure, 'GUEST_FLIB', set()):
                with self.assertRaisesRegex(ValueError, 'root root 0x00000100 yields no edges'):
                    closure.inventory(directory)
                (directory / 'next_0x200.cpp').write_text('')
                (directory / 'root_0x100.cpp').write_text('next_0x200(rdram, ctx, runtime);')
                self.assertEqual(closure.inventory(directory)[1], {0x100, 0x200})


if __name__ == '__main__':
    unittest.main()
