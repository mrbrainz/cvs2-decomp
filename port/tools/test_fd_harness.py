#!/usr/bin/env python3
"""D63: fd_harness.py input encoding and frame counting on synthetic rows (no disc needed)."""
import pathlib
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import fd_harness as fd  # noqa: E402

NEUTRAL, ATTACK, DAMAGE = [1, 0, 0, 1], [1, 0, 5, 0], [1, 1, 0, 0]


def p(r, kind=0, no=0, atk=0, x=0, hs=0, gf=0, dmk=0, vit=100, off=0, tm=0):
    return {'r': r, 'kind': kind, 'no': no, 'atk': atk, 'x': x, 'hs': hs, 'gf': gf, 'dmk': dmk, 'vit': vit, 'sf': 0,
            'off': off, 'tm': tm}


def rows(spec):
    """spec: list of (p1, p2) per flip from 100"""
    return [{'flip': 100 + i, 'p1': a, 'p2': b} for i, (a, b) in enumerate(spec)]


class Encode(unittest.TestCase):
    def test_tokens(self):
        self.assertEqual(fd.encode('6,2,3+LP'), '20,40,8060')
        self.assertEqual(fd.encode('5+HP'), '800')
        self.assertEqual(fd.encode('6*3,5+0x8000'), '20x3,8000')
        self.assertEqual(fd.encode('5*35,5+LP'), '00x35,8000')   # not '0x35' (strtoul base 16 reads it as 0x35)
        self.assertEqual(fd.encode('4*w,6+MP+MK|5*4,5+LP'), '80xw,3020|00x4,8000')   # D82: until hit, P2's pad


class Select(unittest.TestCase):
    def test_shift_and_pad0(self):
        self.assertEqual(fd.select_shift(''), 0)
        self.assertEqual(fd.select_shift('1025:20:8'), 0)                  # ends 1033, before 1048 - 8
        self.assertEqual(fd.select_shift('1020:20:44,1068:40:6'), 34)      # ends 1074 -> confirm at 1082
        toks = fd.prefix_pad('1020:20:44,1068:40:6').split(',')
        self.assertIn('%d:4000:2' % (fd.SELECT_CONFIRM + 34), toks)      # the select Cross moves back
        self.assertIn('993:4000:2', toks)                                  # earlier presses stay
        self.assertEqual(toks[-2:], ['1020:20:44:0', '1068:40:6:0'])        # pad 0 only

    def test_select_paths(self):
        self.assertEqual(fd.select_pad('ryu'), '')
        self.assertEqual(fd.select_pad('terry'), '1028:20:12,1040:20:12,1052:20:12,1064:40:6')   # (4,1) -> (7,4) -> (7,5)
        self.assertEqual(fd.select_pad('1028:20:8'), '1028:20:8')                              # raw presses pass through
        for cid in range(48):                                                                 # every character reachable
            c, r = 4, 1
            for k, n in fd.select_steps(cid):
                (dc, dr), mid = fd.SELECT_STEPS[k][1:]
                c, r = (c + mid[0], r + mid[1]) if n == 6 else (c + dc, r + dr)
            self.assertEqual((c, r), fd.SELECT_CELLS[cid])


class Summary(unittest.TestCase):
    def test_whiff(self):
        # F0 = flip 101 (anim set); atk on flips 102-103 -> frames 2-3; neutral at flip 105 -> total 5
        idle = p(NEUTRAL)
        sp = [(idle, idle), (p(ATTACK, 3, 5), idle), (p(ATTACK, 3, 5, atk=1), idle), (p(ATTACK, 3, 5, atk=2), idle),
              (p(ATTACK, 3, 5), idle), (p(NEUTRAL), idle)]
        s = fd.summary(rows(sp), 3, 5)
        self.assertEqual((s['f0_flip'], s['startup'], s['active'], s['total'], s['contact']), (101, 2, 2, 5, None))

    def test_hit_freeze_and_advantage(self):
        idle = p(NEUTRAL)
        # contact at flip 102 (hitstop 3): the record holds on 103 and 105, steps on 104 -> 2 frames frozen
        sp = [(idle, idle), (p(ATTACK, 3, 5, off=0, tm=2), idle),
              (p(ATTACK, 3, 5, atk=1, hs=3, off=20, tm=3), p(DAMAGE, vit=90)),
              (p(ATTACK, 3, 5, atk=1, hs=2, off=20, tm=3), p(DAMAGE, vit=90)),
              (p(ATTACK, 3, 5, atk=1, hs=1, off=20, tm=2), p(DAMAGE, vit=90)),
              (p(ATTACK, 3, 5, hs=1, off=20, tm=2), p(DAMAGE, vit=90)),
              (p(NEUTRAL), p(DAMAGE, vit=90)), (p(NEUTRAL), p(DAMAGE, vit=90)), (p(NEUTRAL), p(NEUTRAL, vit=90))]
        s = fd.summary(rows(sp), 3, 5)
        self.assertEqual((s['startup'], s['active'], s['total'], s['freeze']), (2, 3, 6, 2))
        c = s['contact']
        self.assertEqual((c['frame'], c['guarded'], c['damage'], c['def_actionable'], c['stun'], c['advantage']),
                         (2, False, 10, 8, 6, 1))   # attacker acts the frame after its neutral flip (D68)

    def test_move_never_set(self):
        self.assertIn('error', fd.summary(rows([(p(NEUTRAL), p(NEUTRAL))]), 3, 5))


if __name__ == '__main__':
    unittest.main()
