#!/usr/bin/env python3
"""Tests for tools/pcsx2_frames.py against a fake DebugServer (no PCSX2 needed)."""
import pathlib
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import pcsx2_frames as pf  # noqa: E402


class FakeDebugServer:
    """Models flFlip hits: each resume runs frames until the active breakpoint condition holds."""

    def __init__(self, sys_at):
        self.frame = 100            # flFrame
        self.sys_at = sys_at        # flFrame from which Sys reads 1,1,1,0
        self.cond = None
        self.paused = True
        self.calls = []

    def sys_word(self):
        return 0x00010101 if self.frame >= self.sys_at else 0x00060501

    def holds(self, cond):
        if cond.startswith('([[0x3f2570]] & 0xFFFFFF00) == 0x'):
            return (self.sys_word() & 0xFFFFFF00) == int(cond.rsplit('0x', 1)[1], 16)
        if cond.startswith('[0x3f1f5c] == 0x'):
            return self.frame == int(cond.rsplit('0x', 1)[1], 16)
        raise AssertionError(cond)

    def call(self, cmd, **a):
        self.calls.append(cmd)
        if cmd == 'set_breakpoint':
            self.cond = a.get('condition')
        elif cmd == 'remove_breakpoint':
            self.cond = None
        elif cmd == 'resume':
            for _ in range(10000):
                self.frame += 1
                if self.holds(self.cond):
                    break
        elif cmd == 'read_memory':
            addr, n = a['address'], a['length']
            if addr == pf.FLFRAME:
                data = self.frame.to_bytes(4, 'little')
            elif addr == pf.SYS_PTR:
                data = (0x49D370).to_bytes(4, 'little')
            else:
                data = self.sys_word().to_bytes(4, 'little')
            return {'hex': data[:n].hex()}
        return {'ok': True}

    def wait_paused(self, timeout=0):
        return {'paused': True}

    def status(self):
        return {'paused': self.paused}


class Pcsx2FramesTests(unittest.TestCase):
    def test_sync_then_count(self):
        d = FakeDebugServer(sys_at=600)
        k, frame = pf.run_to(d, (1, 1, 0), 46)
        self.assertEqual((k, frame), (46, 646))
        self.assertIsNone(d.cond)   # breakpoint removed afterwards
        self.assertEqual(pf.sys_bytes(d), (1, 1, 1, 0))

    def test_continue_from_previous_k(self):
        d = FakeDebugServer(sys_at=600)
        pf.run_to(d, (1, 1, 0), 46)
        k, frame = pf.run_to(d, (1, 1, 0), 150, start=46)
        self.assertEqual((k, frame), (150, 750))

    def test_k_zero_stops_at_sync(self):
        d = FakeDebugServer(sys_at=600)
        self.assertEqual(pf.run_to(d, (1, 1, 0), 0), (0, 600))


if __name__ == '__main__':
    unittest.main()
