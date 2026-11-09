#!/usr/bin/env python3
"""Offline unit tests for tools/match_twins.py."""
import unittest
from unittest.mock import patch
import match_twins as mt


class TestMatchTwins(unittest.TestCase):
    def test_edit_distance_identical(self):
        self.assertEqual(mt.edit_distance(['addiu', 'sq', 'lw'], ['addiu', 'sq', 'lw']), 0)

    def test_edit_distance_substitution(self):
        self.assertEqual(mt.edit_distance(['addiu', 'beqz', 'nop'], ['addiu', 'bnez', 'nop']), 1)
        self.assertEqual(mt.edit_distance(['addiu', 'lh', 'nop'], ['addiu', 'lhu', 'nop']), 1)

    def test_edit_distance_insertion_deletion(self):
        self.assertEqual(mt.edit_distance(['addiu', 'nop'], ['addiu', 'andi', 'nop']), 1)
        self.assertEqual(mt.edit_distance(['addiu', 'andi', 'nop'], ['addiu', 'nop']), 1)

    def test_edit_distance_bounded(self):
        # difference > max_dist returns max_dist + 1
        self.assertGreater(mt.edit_distance(['a'], ['b', 'c', 'd', 'e'], max_dist=2), 2)

    def test_report_near(self):
        fake_rows = (
            ('tu1/fn1', 10, 'h1', 's1'),
            ('tu2/fn2', 10, 'h2', 's2'),
        )
        fake_todo = {'tu2/fn2'}
        with patch.object(mt, 'target_opcodes') as mock_ops:
            mock_ops.side_effect = lambda t: ('lw', 'beqz', 'nop') if t == 'tu1/fn1' else ('lw', 'bnez', 'nop')
            rep = mt.report(fake_rows, fake_todo, near=True, max_dist=2)
            self.assertIn('near', rep)
            self.assertEqual(rep['near']['unmatched_with_matched_near_twin'], 1)
            self.assertEqual(rep['near']['insns_with_matched_near_twin'], 10)


if __name__ == '__main__':
    unittest.main()
