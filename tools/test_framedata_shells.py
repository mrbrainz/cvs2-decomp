"""D85: tools/framedata_shells.py (spawn detection on harness rows; no boots)."""
import unittest
from framedata_shells import plays, proj_tables, spawns, table


def row(flip, kind, no, sh=(), x=0, y=0):
    return {'flip': flip, 'p1': {'kind': kind, 'no': no, 'x': x, 'y': y}, 'sh': [list(s) for s in sh]}


STARTS = {0x100: 0, 0x200: 7}       # frame offset of a proj list entry's first record -> proj no


class Spawns(unittest.TestCase):
    def test_spawn_frame_and_chain(self):
        rows = [row(10, 0, 0), row(11, 2, 6), row(12, 2, 6)] + [row(f, 2, 6, [(5, 0x100, 1, 0, 0)]) for f in (13, 14)] + [
            row(15, 2, 6, [(5, 0x114, 1, 0, 0)]), row(16, 2, 6, [(5, 0x200, 0, 0, 0)])]
        got = spawns(rows, STARTS)
        self.assertEqual([(s['anim'], s['frame'], s['chain']) for s in got], [('2/6', 3, [[0, 0], [7, 3]])])

    def test_shell_out_before_the_move_is_not_its_own(self):
        rows = [row(1, 0, 0, [(9, 0x100, 1, 0, 0)]), row(2, 2, 6, [(9, 0x114, 1, 0, 0)])]
        self.assertEqual(spawns(rows, STARTS), [])

    def test_reused_object_is_a_new_shell(self):
        rows = [row(1, 2, 6), row(2, 2, 6, [(5, 0x100, 1, 0, 0)]), row(3, 2, 6), row(4, 2, 7, [(5, 0x100, 1, 0, 0)])]
        self.assertEqual([(s['anim'], s['frame']) for s in spawns(rows, STARTS)], [('2/6', 2), ('2/7', 1)])

    def test_unknown_offset_keeps_no_chain(self):
        got = spawns([row(1, 2, 6), row(2, 2, 6, [(5, 0x999, 0, 0, 0)])], STARTS)
        self.assertEqual(got[0]['chain'], [])
        self.assertEqual(table(got), {})


class Positions(unittest.TestCase):
    """D86: spawn position in the thrower's box coordinates, and the shell tables per proj animation."""
    def test_pos_mirrored_by_the_throwers_dir(self):
        # facing right (dir 1): a shell 87 to the right is in front, x < 0 in box coordinates
        right = spawns([row(1, 2, 6, x=-100), row(2, 2, 6, [(5, 0x100, 1, -13, 64, 1, 1, 10, 20, 30, 0)], x=-100)], STARTS)
        left = spawns([row(1, 2, 6, x=100), row(2, 2, 6, [(5, 0x100, 1, 13, 64, 0, 0, 10, 20, 30, 0)], x=100)], STARTS)
        turned = spawns([row(1, 2, 6), row(2, 2, 6, [(5, 0x100, 1, -5, 0, 0, 1, 10, 20, 30, 0)])], STARTS)
        self.assertEqual((right[0]['pos'], left[0]['pos'], turned[0]['pos']), ([-87, 64, 0], [-87, 64, 0], [5, 0, 1]))
        self.assertEqual(table(right), {'2/6': [[2, [[0, 0]], [-87, 64, 0]]]})

    def test_tables_first_flip_per_proj(self):
        rows = [row(1, 2, 6), row(2, 2, 6, [(5, 0x100, 1, 0, 0, 0, 0, 10, 20, 30, 2)]),
                row(3, 2, 6, [(5, 0x100, 1, 0, 0, 0, 0, 11, 20, 30, 1)]),        # +0x144 changed: still proj 0's first
                row(4, 2, 6, [(5, 0x200, 1, 0, 0, 0, 0, 12, 20, 30, 1)])]
        got = spawns(rows, STARTS)
        self.assertEqual(got[0]['tables'], {0: [10, 20, 30, 2], 7: [12, 20, 30, 1]})
        again = spawns([row(1, 2, 7), row(2, 2, 7, [(6, 0x100, 1, 0, 0, 0, 0, 13, 20, 30, 3)])], STARTS)
        self.assertEqual(proj_tables(got + again), {'0': [[10, 20, 30, 2], [13, 20, 30, 3]], '7': [[12, 20, 30, 1]]})

    def test_old_rows_have_no_pos(self):
        got = spawns([row(1, 2, 6), row(2, 2, 6, [(5, 0x100, 1, 0, 0)])], STARTS)
        self.assertEqual((got[0]['pos'], got[0]['tables']), (None, {}))
        self.assertEqual(table(got), {'2/6': [[2, [[0, 0]]]]})


class Table(unittest.TestCase):
    def test_first_play_per_frame_and_proj(self):
        found = [{'anim': '2/29', 'frame': 59, 'chain': [[6, 0], [9, 24]]},
                 {'anim': '2/29', 'frame': 59, 'chain': [[6, 0], [9, 28]]},    # M level: hits later, same spawn
                 {'anim': '2/29', 'frame': 70, 'chain': [[6, 0]]},              # a second shell
                 {'anim': '2/10', 'frame': 13, 'chain': [[2, 0]]}]
        self.assertEqual(table(found), {'2/10': [[13, [[2, 0]]]], '2/29': [[59, [[6, 0], [9, 24]]], [70, [[6, 0]]]]})


class Plays(unittest.TestCase):
    def test_alternatives_and_levels(self):
        ch = {'id': 0, 'moves': [
            {'kind': 2, 'no': 6, 'label': 'special 1 hadou [pl00_sp10] L', 'input': '236P / 41236P', 'alias_of': None},
            {'kind': 2, 'no': 29, 'label': 'special 4 sp_hadou [pl00_sp40]', 'input': '236236P', 'alias_of': None},
            {'kind': 3, 'no': 0, 'label': 'stand LP', 'input': '5LP', 'alias_of': None},
            {'kind': 2, 'no': 31, 'label': None, 'input': None, 'alias_of': None}]}
        got = plays(ch)
        self.assertEqual([k for _, k in got], ['2/6', '2/6', '2/29', '2/29', '2/29'])
        self.assertEqual(got[1][0], '4*2,1*2,2*2,3*2,6+LP')
        self.assertEqual([t.rsplit('+', 1)[1] for t, k in got if k == '2/29'], ['LP', 'MP', 'HP'])


if __name__ == '__main__':
    unittest.main()
