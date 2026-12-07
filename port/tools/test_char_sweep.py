#!/usr/bin/env python3
"""P88: char_sweep.py cases, game-state checks, pad scripts and trace comparison on synthetic data (no disc needed)."""
import pathlib
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import char_sweep as cs  # noqa: E402


def p(r=(1, 0, 0, 0), kind=0, no=0, x=0, y=0, sid=0, strength=0):
    return {'r': list(r), 'kind': kind, 'no': no, 'x': x, 'y': y, 'sid': sid, 'str': strength}


def rows(*a, dummy=100):
    return [{'flip': i, 'p1': q, 'p2': p(x=dummy)} for i, q in enumerate(a)]


class Cases(unittest.TestCase):
    SP = {'ids': {1: 'hadou', 4: 'sp_hadou', 6: 'provoke', 7: 'gc00', 9: 'flip', 3: 'jump_kick'},
          'inputs': {1: [('236P', '236P')], 4: [('236236P', '23623P')], 6: [('Start', 'Start')], 7: [('6PK', '6PK')],
                     9: [('22KK', '22KK')], 3: [('214K', '214K')]},
          'super': {4: True}, 'air': {3: True}, 'names': {1: ['Hadouken']}}

    def test_special_cases(self):
        out, skip = cs.special_cases(0, self.SP)
        by = {}
        for c in out:
            by.setdefault(c['sid'], []).append(c)
        self.assertEqual([c['str'] for c in by[1]], [0, 1, 2])
        self.assertEqual([c['cat'] for c in by[4]], ['super'] * 3)           # level 1, 2, 3
        self.assertEqual(len(by[9]), 1)                                      # KK: no strength to choose
        self.assertTrue(by[7][0]['p2'] and '|' in by[7][0]['tries'][0])
        self.assertTrue(by[3][0]['tries'][0].startswith('9'))                # air: the jump first
        self.assertEqual([s['sid'] for s in skip], [6])
        for c in out:
            for t in c['tries']:
                cs.fd.encode(t)

    def test_motions(self):
        for inp in ('360P', '720K', 'P (rapid)', 'LP LP 6 LK HP', '[2]8P', '632146LK', 'PP'):
            t = cs.special_tokens(inp, 2)
            self.assertTrue(t, inp)
            for x in t:
                cs.fd.encode(x)

    def test_sibling(self):
        c = lambda sid, st, got: {'cat': 'special', 'name': 'aragemi X', 'sid': sid, 'str': st, 'got': got}  # noqa: E731
        kyo = [c(3, 0, 'yes'), c(3, 2, None), c(11, 0, None), c(11, 2, 'yes')]
        self.assertEqual([cs.sibling(x, kyo) for x in (kyo[1], kyo[2])], [11, 3])
        self.assertIsNone(cs.sibling(kyo[1], kyo[:3]))                       # nothing came out at H: a real miss
        self.assertIsNone(cs.sibling(kyo[2], kyo[:3]))                       # id 11 never came out at all: a real miss

    def test_attempts_end(self):
        c = {'tries': ['a', 'b'], 'gap': 40}
        got = [cs.attempt(c, n) for n in range(7)]
        self.assertEqual(got[:3], [('a', 40), ('b', 40), ('a', 100)])
        self.assertIsNone(got[6])

    def test_next_plan(self):
        todo = [{'tries': ['a', 'b'], 'gap': 40}, {'tries': ['c'], 'gap': 40}, {'tries': ['d|e'], 'gap': 40, 'p2': True}]
        tries = {0: 0, 1: 0, 2: 0}
        self.assertEqual(cs.next_plan(todo, tries, {}, {0}, False, True), [(1, 'c', 40), (0, 'a', 40)])
        tries[0] = 4
        self.assertEqual(cs.next_plan(todo, tries, {1: {}}, set(), False, False), [(0, 'a', 160), (0, 'b', 160)])
        self.assertEqual(cs.next_plan(todo, tries, {}, set(), True, True), [(2, 'd|e', 40)])


class CameOut(unittest.TestCase):
    def test_special_needs_routine_id_and_strength(self):
        c = {'cat': 'special', 'sid': 1, 'str': 2}
        self.assertIsNone(cs.came_out(c, rows(p(), p(sid=1, strength=2))))                       # stale id in neutral
        self.assertIsNone(cs.came_out(c, rows(p(), p((1, 0, 5, 0), sid=1, strength=2))))          # a normal came out
        self.assertEqual(cs.came_out(c, rows(p(), p((1, 0, 7, 0), sid=1, strength=2))), 'yes')
        self.assertEqual(cs.came_out(c, rows(p(), p((1, 0, 7, 0), sid=1, strength=0))), 'strength 0')
        self.assertIsNone(cs.came_out(dict(c, cat='super'), rows(p(), p((1, 0, 7, 0), sid=1, strength=2))))

    def test_normal_and_movement(self):
        c = {'cat': 'normal', 'anim': [3, 5]}
        self.assertIsNone(cs.came_out(c, rows(p(kind=3, no=5))))                                 # left over in neutral
        self.assertEqual(cs.came_out(c, rows(p(), p((1, 0, 5, 0), 3, 5))), 'yes')
        fwd = {'cat': 'movement', 'check': 'x+'}
        self.assertEqual(cs.came_out(fwd, rows(p(x=0), p(x=30))), 'yes')
        self.assertIsNone(cs.came_out(fwd, rows(p(x=0), p(x=30), dummy=-100)))                   # away from the dummy
        self.assertEqual(cs.came_out({'cat': 'movement', 'check': 'y'}, rows(p(), p(y=60))), 'yes')
        self.assertIsNone(cs.came_out(c, []))


class Scripts(unittest.TestCase):
    def test_pad_script(self):
        s = cs.pad_script(['10 20 0', '14 0 8000', '15 0 0'], '5:4000:1', 100)
        self.assertEqual(s, '5:4000:1,10:20:4:0,14:8000:1:1')
        self.assertEqual(cs.pad_script(['10 20 0'], 'x', 30), 'x,10:20:20:0')      # held when the run stopped

    def test_p2_select(self):
        steps = cs.fd.SELECT_STEPS
        for cid in range(48):                                                      # every character from Kyo's cell
            c, r = cs.fd.SELECT_CELLS[16]
            for k, n in cs.fd.select_steps(cid, 16):
                d = steps[k][2 if n == 6 else 1]
                c, r = c + d[0], r + d[1]
            self.assertEqual((c, r), cs.fd.SELECT_CELLS[cid])
        pad, start = cs.menu_prefix(0, 1)
        self.assertTrue(all(t.endswith(':1') and t.count(':') == 3 for t in pad.split(',')))    # pad 2 alone
        self.assertGreater(start, 1950)

    def test_compare(self):
        a = 'h\n1,a\n2,b\n'
        self.assertEqual(cs.compare(a, a + '3,c\n'), 'equal')
        self.assertEqual(cs.compare(a, 'h\n1,a\n2,x\n'), 'differs at flip 2')
        self.assertIn('ends', cs.compare(a, 'h\n1,a\n'))
        self.assertEqual(cs.compare('h\n', 'h\n'), 'empty')

    def test_failure(self):
        ok = '[fd] flip 9: move 0 start, gap 40, chars 5 17\n[fd] done at flip 99\n'
        self.assertIsNone(cs.failure(0, ok, 5))
        self.assertIn('wrong character', cs.failure(0, ok, 6))
        self.assertIn('hole foo', cs.failure(-6, '[boot] frame 7 hole foo\n', 5))
        self.assertIn('exit -6', cs.failure(-6, '', 5))


if __name__ == '__main__':
    unittest.main()
