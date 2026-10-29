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


if __name__ == '__main__':
    unittest.main()
