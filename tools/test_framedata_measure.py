import pathlib
import unittest
from framedata_measure import last_advantage, measured, plan, real_rows, redo_keys, span_freeze, tokens


def move(**kw):
    m = dict(kind=2, no=0, label='special 0 syoryu [pl00_sp00] L', input='623P', alias_of=None)
    m.update(kw)
    return m


class Plan(unittest.TestCase):
    def test_tokens(self):
        self.assertEqual(tokens('623P', 0), '6*2,2*2,3+LP')
        self.assertEqual(tokens('623P', 2), '6*2,2*2,3+HP')
        self.assertEqual(tokens('5LP', 0), '5+LP')
        self.assertEqual(tokens('2HK', 0), '2+HK')
        self.assertEqual(tokens('[4]6P', 1), '4*60,6+MP')
        self.assertEqual(tokens('236236K', 0), '2*2,3*2,6*2,2*2,3*2,6+LK')
        self.assertEqual(tokens('214PP', 0), '2*2,1*2,4+LP+MP')
        self.assertEqual(tokens('PK', 0), '5+LP+LK')
        self.assertEqual(tokens('nj.HP', 0), '8,5*10,5+HP')
        self.assertEqual(tokens('j.4LK', 0), '9,5*10,4+LK')     # D72: Dhalsim's back-held jump normals
        self.assertEqual(tokens('[4]6P / [4]6K', 0), '4*60,6+LP')
        self.assertIsNone(tokens('LP LP 6 LK HP', 0))

    def test_plan(self):
        self.assertEqual(plan(move()), ('6*2,2*2,3+LP', 'close', False))
        self.assertEqual(plan(move(kind=3, no=5, label='far HP', input='5HP')), ('5+HP', 'far', False))
        self.assertEqual(plan(move(kind=3, no=33, label='f+HP', input='6HP'))[1], 'near')   # not a throw
        self.assertEqual(plan(move(kind=3, no=18, label='neutral jump LP', input='nj.LP'))[1:], (None, True))
        self.assertIn('alias', plan(move(alias_of=3)))
        self.assertIn('projectile', plan(move(kind='proj')))
        self.assertIn('no decoded input', plan(move(input=None)))
        # D80: a follow-up press after the parent's input (Bison devil reverse M); D81: 22 gets a neutral
        self.assertEqual(plan(move(kind=2, no=25, label='devil M', input='[2]8P'), 10), ('2*60,8+MP,5*12,5+LP', 'close', False))
        from framedata_measure import tokens
        self.assertEqual(tokens('22KK', 0), '2*2,5*2,2+LK+MK')
        self.assertEqual(tokens('j.236P', 0), '9,5*6,2*2,3*2,6+LP')
        self.assertIn('pause', plan(move(input='Start')))

    def test_measured_net_of_freeze(self):
        s = {'f0_flip': 10, 'startup': 8, 'active': 18, 'total': 45, 'freeze': 8,
             'contact': {'guarded': False, 'advantage': 0}}
        r = measured(s, 3, 5)
        self.assertEqual((r['startup'], r['active'], r['recovery'], r['total'], r['advantage']), (8, 10, 20, 37, 0))
        self.assertIsNone(measured({'error': 'x'}, 3, 5))

    def test_active_net_of_span_freeze(self):
        # Iori close MP on hit (try/fd_measure 17_hit_0, D73): box on frames 8-10, hitstop 12 from frame 8; the record
        # steps to a boxless one at 11 and holds there for 9 frames. Those frames are after the span: active stays 3.
        def row(f, atk, hs, off, tm):
            return {'flip': f, 'p1': {'atk': atk, 'hs': hs, 'off': off, 'tm': tm}, 'p2': {'r': [1, 0, 0, 1]}}
        rows = [row(f, 0, 0, 1, 8 - f) for f in range(1, 8)] + [row(8, 7, 12, 2, 3), row(9, 7, 11, 2, 2),
                row(10, 7, 10, 2, 1)] + [row(f, 0, 20 - f, 3, 5) for f in range(11, 21)] + \
               [row(f, 0, 0, 3, 41 - f) for f in range(21, 41)]
        s = {'f0_flip': 1, 'startup': 8, 'active': 3, 'total': 44, 'freeze': 9, 'contact': None}
        self.assertEqual(span_freeze(rows, s), 0)
        r = measured(s, 3, 2, rows)
        self.assertEqual((r['active'], r['total']), (3, 35))
        # a freeze inside the span (box held through hitstop) still comes off
        rows2 = [row(1, 7, 3, 1, 2), row(2, 7, 2, 1, 2), row(3, 7, 1, 1, 2), row(4, 7, 0, 1, 2), row(5, 7, 0, 1, 1),
                 row(6, 0, 0, 2, 1)]
        s2 = {'f0_flip': 1, 'startup': 1, 'active': 5, 'total': 7, 'freeze': 3, 'contact': None}
        self.assertEqual(span_freeze(rows2, s2), 3)

    def test_slow_motion_flips_dropped(self):  # D65: slow_time_set, one game frame per 3 flips for both players
        def row(f, tm):
            return {'flip': f, 'p1': {'tm': tm}, 'p2': {'tm': tm}}
        tms = [40, 39] + [t for t in range(38, 18, -1) for _ in range(3)] + [18, 17]
        got = real_rows([row(100 + i, t) for i, t in enumerate(tms)])
        self.assertEqual([(r['flip'], r['p1']['tm']) for r in got], [(100 + i, 40 - i) for i in range(24)])
        rows = [row(i, t) for i, t in enumerate([5, 5, 5, 4, 4, 4, 3, 2])]   # a short repeat is not slow motion
        self.assertIs(real_rows(rows), rows)

    def test_advantage_after_last_hit(self):  # D65: Guile 2HK guarded, P2 neutral between the two hits
        def rows(hit):
            return [{'flip': f, 'p2': {'r': [1, int(f in hit), 0, 0]}} for f in range(1, 60)]
        s = {'f0_flip': 1, 'total': 40}
        self.assertEqual(last_advantage(rows([*range(8, 16), *range(30, 50)]), s), 50 - 41)
        self.assertIsNone(last_advantage(rows(range(8, 30)), s))                          # one hit: summary's value
        self.assertIsNone(last_advantage(rows([*range(8, 16), *range(45, 50)]), s))       # hit by a later move


class Check(unittest.TestCase):
    def test_candidates(self):
        from framedata_measure import check
        m = dict(startup=8, active=12, total=37, adv_hit=-4, adv_hit_last=2, adv_block=-4, adv_block_last=2,
                 boxes=[{'adv_hit': -4, 'adv_block': -4}, {'adv_hit': 0, 'adv_block': 0}],
                 knockdown={'adv_hit_last': {'by_defender': {'KYO': 64, 'RYU': 60}}})
        r = dict(startup=8, active=12, total=37, advantage=2)
        self.assertEqual(check(m, r, 'hit', False)['advantage'], True)          # last hit
        self.assertEqual(check(m, dict(r, advantage=64), 'hit', False)['advantage'], True)   # knockdown vs Kyo
        self.assertEqual(check(m, dict(r, advantage=60), 'hit', False)['advantage'], False)
        self.assertEqual(check(m, dict(r, total=41), 'block', False)['timing'], False)
        self.assertEqual(check(m, dict(r, total=None), 'hit', True)['timing'], True)       # jump: no total

    def test_harness_side(self):  # D75: a harness side is checked against itself, the other against the disc numbers
        from framedata_measure import check
        m = dict(startup=5, active=1, total=92, adv_hit=46, adv_block=0,
                 disc=dict(startup=5, active=4, total=28, adv_hit=0, adv_block=0),
                 harness={'sides': ['hit'], 'hit': dict(startup=5, active=1, total=92, advantage=46)})
        self.assertEqual(check(m, dict(startup=5, active=1, total=92, advantage=46), 'hit', False),
                         {'timing': True, 'harness': True, 'advantage': True, 'export_advantage': [46]})
        c = check(m, dict(startup=5, active=4, total=28, advantage=0), 'block', False)
        self.assertEqual((c['timing'], c['harness'], c['advantage']), (True, False, True))


class Chain(unittest.TestCase):
    def test_chain(self):  # D75: other P1 animations before the first neutral frame, in order
        from framedata_measure import chain
        rows = [{'flip': f, 'p1': {'kind': k, 'no': n}} for f, k, n in
                ((9, 0, 0), (10, 2, 34), (11, 2, 34), (12, 2, 40), (13, 2, 37), (14, 2, 40), (15, 0, 0))]
        self.assertEqual(chain(rows, {'f0_flip': 10, 'total': 6}, 2, 34), [[2, 40], [2, 37]])
        self.assertEqual(chain(rows, {'f0_flip': 10, 'total': 4}, 2, 34), [[2, 40]])
        self.assertEqual(chain(rows, {'f0_flip': 10, 'total': None}, 2, 34), [[2, 40], [2, 37], [0, 0]])


class ChainReasons(unittest.TestCase):
    def test_chain_reasons(self):  # D72: Kyo 2/40 never set alone, played inside 2/34's chain on hit
        from framedata_measure import chain_reasons
        r = {'id': 16, 'moves': [{'kind': 2, 'no': 34, 'hit': {'startup': 5, 'chain': [[2, 40]]}, 'block': {'startup': 5, 'chain': []}},
                       {'kind': 2, 'no': 40, 'hit': {'reason': 'move never set'}, 'block': {'reason': 'move never set'}},
                       {'kind': 2, 'no': 41, 'hit': {'reason': 'move never set'}}]}
        m = chain_reasons(r)['moves']
        self.assertEqual(m[1]['hit']['reason'], 'played inside 2/34 (its chain on hit; measured there)')
        self.assertEqual(m[1]['block']['reason'], 'played inside 2/34 (its chain on hit; measured there)')
        self.assertEqual(m[2]['hit']['reason'], 'move never set')

    def test_p2_attacks(self):  # D82: guard cancel (forward + MP+MK in blockstun) and counters
        gc = plan({'kind': 2, 'no': 57, 'input': '6PK'}, 10)
        self.assertEqual(gc, ('4*w,4*13,6+MP+MK|5*4,5+LP', 'close', False))
        self.assertEqual(plan({'kind': 2, 'no': 55, 'input': '22KK'}, 45)[0], '2*2,5*2,2+LK+MK|5*6,2+LK')

    def test_never_set(self):  # D72: the table's reason, else the measured move the same input plays
        from framedata_measure import chain_reasons
        r = {'id': 44, 'moves': [{'kind': 2, 'no': 35, 'input': 'j.214214K', 'hit': {'reason': 'move never set'}},
                                 {'kind': 2, 'no': 90, 'input': '214P', 'hit': {'reason': 'move never set'}},
                                 {'kind': 2, 'no': 91, 'input': '214P', 'hit': {'startup': 9}}]}
        m = chain_reasons(r)['moves']
        self.assertTrue(m[0]['hit']['reason'].startswith('move never set: ranbu catch'))
        self.assertEqual(m[1]['hit']['reason'], 'move never set: 214P plays 2/91 here (another branch of its handler)')


class Boot(unittest.TestCase):
    def test_boot_problem(self):
        from framedata_measure import boot_problem
        self.assertIsNone(boot_problem('[fd] flip 1959: move 0 start, gap 200, chars 18 16', 18))
        self.assertIn('picks 13', boot_problem('[fd] flip 1959: move 0 start, gap 200, chars 13 16', 45))
        self.assertIn('write below 0x1000 at 0x5 at frame 1779',
                      boot_problem('[boot] frame 1779: write below 0x1000 at 0x5', 5))


class Redo(unittest.TestCase):
    def test_redo_keys(self):
        prev = {'moves': [
            {'kind': 3, 'no': 0, 'hit': {'startup': 3}, 'block': {'reason': 'move never set'}},
            {'kind': 3, 'no': 1, 'hit': {'reason': 'no contact at gap 120', 'startup': 5}, 'block': {'startup': 5}},
            {'kind': 3, 'no': 18, 'hit': {'startup': 4}, 'block': {'reason': 'jump normal: whiff only (jump-in timing)'}},
            {'kind': 2, 'no': 4, 'hit': {'reason': 'native slice stops before the fight (0x5 at frame 9)'}},
            {'kind': 0, 'no': 71, 'reason': 'no decoded input (follow-up, CPU-only or shared animation)'}]}
        self.assertEqual(redo_keys(prev, 'hit'), {'3/1'})
        self.assertEqual(redo_keys(prev, 'block'), {'3/0'})
        # D72: a side measured without a total (past the record) is replayed; a jump normal's never has one
        prev = {'moves': [{'kind': 2, 'no': 26, 'input': '236236P', 'hit': {'startup': 1, 'total': None}},
                          {'kind': 3, 'no': 18, 'input': 'nj.LP', 'hit': {'startup': 4, 'total': None}}]}
        self.assertEqual(redo_keys(prev, 'hit'), {'2/26'})

    def test_hung(self):  # D72: Kim 214K never returns to neutral, so the harness skips the move after it
        from framedata_measure import hung
        text = '[fd] flip 2001: move 0 start\n[fd] skip move 1 at flip 3166: state 0, gap 94\n' \
               '[fd] skip move 2 at flip 4067: state 0, gap 94\n'
        self.assertEqual(hung(text, {0: [1]}, 3), {0})
        self.assertEqual(hung(text, {0: [1], 1: [], 2: []}, 3), {0})
        self.assertEqual(hung('[fd] skip move 1 at flip 3166: state 1, gap 94\n', {0: [1]}, 2), set())   # walk stall

    def test_timeline(self):  # D66: frozen hitstop frames out, runs of one box index joined
        from framedata_measure import check_timelines, timeline
        rows = [{'flip': 10 + i, 'p1': dict(zip(('atk', 'hs', 'off', 'tm'), x))} for i, x in enumerate(
            [(0, 0, 0, 2), (0, 0, 0, 1), (7, 0, 20, 2), (7, 3, 20, 1), (7, 2, 20, 1), (7, 0, 20, 1), (0, 0, 40, 1),
             (0, 0, 60, 1)])]
        self.assertEqual(timeline(rows, {'f0_flip': 10, 'total': 8}), '2:0 2:7 1:0')
        self.assertEqual(len(check_timelines({}, '/nonexistent', {(0, 2, 0): '1:0'})), 2)   # no log: both sides listed

    def test_d66_inputs(self):
        self.assertEqual(plan({'kind': 3, 'no': 33}, 3), ('6+LK', 'close', False))
        self.assertEqual(plan({'kind': 2, 'no': 0}, 13)[0], '5*60,' + tokens('623P', 0))

    def test_motion(self):
        from framedata_measure import motion
        self.assertEqual(motion('2*2,1*2,4+LK'), '2*2,1*2,4')
        self.assertEqual(motion(tokens('214K', 2)), motion(tokens('214K', 0)))
        self.assertEqual(motion('8,5*10,5+HP'), '8,5*10,5')

    def test_boot_dir(self):  # D72: redo boots never reuse a log dir
        import tempfile
        from framedata_measure import boot_dir
        with tempfile.TemporaryDirectory() as d:
            (pathlib.Path(d) / '01_hit_0').mkdir()
            (pathlib.Path(d) / '01_hit_1').mkdir()
            self.assertEqual(boot_dir(d, 1, 'hit', 0, True).name, '01_hit_2')
            self.assertEqual(boot_dir(d, 1, 'hit', 0, False).name, '01_hit_0')


if __name__ == '__main__':
    unittest.main()
