#!/usr/bin/env python3
"""Tests for tools/pcsx2_timeline.py against a fake DebugServer (no PCSX2 needed)."""
import pathlib
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import pcsx2_timeline as pt  # noqa: E402

REPO = pathlib.Path(__file__).resolve().parent.parent


class FakeDebugServer:
    """Each resume stops at the next scripted pc: the frame marker, or an event between two markers."""

    def __init__(self, stops, paused=True):
        self.stops = list(stops)     # [(pc, a0)], consumed by resume
        self.pc, self.a0 = pt.MARK, 0
        self.paused = paused
        self.mem = {}
        self.writes = []
        self.bps = set()
        self.calls = []

    def call(self, cmd, **a):
        self.calls.append(cmd)
        if cmd == 'pause':
            self.paused = True
        elif cmd == 'set_breakpoint':
            self.bps.add(a['address'])
        elif cmd == 'clear_breakpoints':
            self.bps.clear()
        elif cmd == 'resume':
            if self.stops:
                self.pc, self.a0 = self.stops.pop(0)
            else:
                self.paused = False
        elif cmd == 'write_memory':
            self.writes.append((a['address'], a['data']))
        elif cmd == 'read_memory':
            addr, n = a['address'], a['length']
            if addr == pt.SYS_PTR:
                data = (0x49D370).to_bytes(4, 'little')
            elif addr == 0x49D370 + 0x117:
                data = bytes([5, 0, 0, 4])
            else:
                data = self.mem.get(addr, bytes(n))
            return {'hex': data[:n].hex()}
        return {'ok': True}

    def wait_paused(self, timeout=0):
        return {'paused': True} if self.paused else None

    def status(self):
        return {'paused': self.paused}

    def gprs(self):
        return {'pc': self.pc, 'a0': self.a0, 'ra': 0x1C4208, 'a1': 0, 'a2': 6}


class ParseInputTests(unittest.TestCase):
    def test_motion_forward_raw_8(self):
        self.assertEqual(pt.parse_input('2x2,3x2,6,6+LP', 8), [2, 2, 0xA, 0xA, 8, 0x108])

    def test_forward_raw_4_mirrors_back(self):
        self.assertEqual(pt.parse_input('6,4,1,5+LP+LK', 4), [4, 8, 0xA, 0x110])

    def test_raw_words_and_bad_tokens(self):
        self.assertEqual(pt.parse_input('0x108x2', 8), [0x108, 0x108])
        with self.assertRaises(ValueError):
            pt.parse_input('6+XP', 8)
        with self.assertRaises(ValueError):
            pt.parse_input('0', 8)

    def test_csw_frames_press_release(self):
        rows = pt.csw_frames([2, 0xA, 8, 0x108])
        self.assertEqual(rows[1], (0xA, 2, 8, 0))
        self.assertEqual(rows[2], (8, 0xA, 0, 2))
        self.assertEqual(rows[3], (0x108, 8, 0x100, 0))


class ResolveTests(unittest.TestCase):
    def test_symbols_and_addresses(self):
        t = pt.resolve(['char_set3', 'pl_to_normal', '0x2713D0'], REPO / 'config/symbol_addrs.txt')
        self.assertEqual(t[0x1A33C0], 'char_set3')
        self.assertEqual(t[0x2726C0], 'pl_to_normal')
        self.assertEqual(t[0x2713D0], '0x2713d0')

    def test_unknown_symbol(self):
        with self.assertRaises(ValueError):
            pt.resolve(['no_such_fn_xyz'], REPO / 'config/symbol_addrs.txt')


class RunTests(unittest.TestCase):
    def run_fake(self, stops, words, frames, **kw):
        d = FakeDebugServer(stops)
        rows = []
        pt.run(d, words, frames, {0x1A33C0: 'char_set3', 0x29B380: 'pshl00_set'}, [(0x14D, 1)], emit=rows.append, **kw)
        return d, rows

    def test_injects_then_logs_frames_and_events(self):
        M = (pt.MARK, 0)
        stops = [M, M, M, (0x29B380, pt.PLW0), (0x1A33C0, 0x482620), M, M]
        d, rows = self.run_fake(stops, [2, 0x108], 2)
        # two input frames written to P1 Csw, in order, with press/release words
        # cur 0x108, prev 2, press 0x108 (8 and LP new), release 2
        self.assertEqual(d.writes, [(pt.CSW, '0200000002000000'), (pt.CSW, '0801020008010200')])
        self.assertTrue(rows[0]['header'])
        self.assertEqual((rows[0]['turbo_level'], rows[0]['turbo_period']), (5, 4))
        frames = [r['f'] for r in rows if 'w' in r]
        self.assertEqual(frames, [0, 1, 2])
        events = [(r['f'], r['event']) for r in rows if 'event' in r]
        self.assertEqual(events, [(1, 'pshl00_set')])        # shell char_set3 filtered out
        self.assertIn('0x14d', rows[1]['fields'])
        self.assertEqual(d.bps, set())                       # cleaned up
        self.assertEqual(d.calls[-1], 'resume')

    def test_player_two_and_all_objects(self):
        M = (pt.MARK, 0)
        stops = [M, (0x1A33C0, 0x482620), M]
        d, rows = self.run_fake(stops, [0x100], 1, player=1, all_objects=True)
        self.assertEqual(d.writes[0][0], pt.CSW + pt.CSW_STRIDE)
        self.assertEqual([r['event'] for r in rows if 'event' in r], ['char_set3'])

    def test_timeout_still_cleans_up(self):
        d, rows = self.run_fake([(pt.MARK, 0)], [0x100], 5)
        self.assertEqual(rows[-1]['error'], 'timeout')
        self.assertEqual(d.bps, set())


if __name__ == '__main__':
    unittest.main()
