import unittest
from framedata_diff import compare


def export(*moves):
    return {'characters': [{'id': 'ryu', 'moves': list(moves)}]}


class DiffTests(unittest.TestCase):
    def test_add_remove_timing_and_label_changes(self):
        a = dict(kind='normal', no=1, startup=3, label='old')
        b = dict(a, startup=4, label='new')
        gone = dict(kind='normal', no=2, startup=5)
        added = dict(kind='special', no=1, startup=6)
        n, m, changes = compare(export(a, gone), export(b, added))
        self.assertEqual((n, m), (2, 2))
        self.assertEqual(changes[0], (('ryu', 'normal', 1), a, b, ['label', 'startup']))
        self.assertEqual(changes[1][1:3], (gone, None))
        self.assertEqual(changes[2][1:3], (None, added))

    def test_identical_and_reordered_exports(self):
        a = dict(kind='normal', no=1, startup=3)
        b = dict(kind='special', no=2, startup=4)
        self.assertEqual(compare(export(a, b), export(b, a)), (2, 2, []))


if __name__ == '__main__':
    unittest.main()
