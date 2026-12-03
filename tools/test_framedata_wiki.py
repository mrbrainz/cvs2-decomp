import unittest
from framedata_wiki import compare, load_wiki, wiki_sum


def export(*moves):
    return {'characters': [{'name': 'Ryu', 'moves': list(moves)}]}


def move(label, **kw):
    m = dict(kind=3, no=0, label=label, startup_community=2, active=4, recovery=6, total=12,
             adv_hit=7, adv_block=7, hits=1)
    m.update(kw)
    return m


def row(**kw):
    r = dict(char='Ryu', move='clLP', version='Close', damage='400', startup='2', active='4', recovery='6',
             total='12', adv_hit='+7', adv_block='+7')
    r.update(kw)
    return r


class WikiTests(unittest.TestCase):
    def test_stored_table(self):
        rows = load_wiki()
        self.assertEqual(len(rows), 100)
        self.assertEqual({r['char'] for r in rows}, {'Ryu', 'Terry', 'Sagat', 'Guile', 'Sakura', 'Cammy'})

    def test_match_and_miss(self):
        (_, m, res), = compare(export(move('close LP')), [row()])
        self.assertTrue(all(res.values()))
        (_, _, res), = compare(export(move('close LP', adv_hit=5, recovery=7)), [row()])
        self.assertEqual((res['adv_hit'], res['recovery'], res['adv_block']), (False, False, True))

    def test_multi_hit_last_and_knockdown(self):
        m = move('close HK', hits=2, adv_hit=-4, adv_hit_last=2, adv_block=-4, adv_block_last=2)
        (_, _, res), = compare(export(m), [row(move='clHK', adv_hit='+2', adv_block='+2', active='9,4', total='38')])
        self.assertEqual((res['adv_hit'], res['adv_block'], res['active']), (True, True, None))
        (_, _, res), = compare(export(move('crouch HK')), [row(move='2HK', adv_hit='-DWN')])
        self.assertIsNone(res['adv_hit'])

    def test_inconsistent_total_not_compared(self):
        self.assertEqual(wiki_sum(row(active='5(28)5')), 2 + 38 + 6)
        (_, _, res), = compare(export(move('far MK', total=30)), [row(move='5MK', total='20')])
        self.assertIsNone(res['total'])
        (_, m, _), = compare(export(), [row()])
        self.assertIsNone(m)


if __name__ == '__main__':
    unittest.main()
