#!/usr/bin/env python3
"""Tests for tools/recomp_report_replay.py (P102): which report lines a replay must repeat."""
import unittest

import recomp_report_replay as rr

REPORT = """format=cvs2-report-v1
kind=stall
message=no flFlip for 10 s
address=0x00000000
flip=676
vsync_tick=1500
running_thread=1
thread=1 pc=0x002f0f20 ra=0x002f1460 status=1 wait=0
sys_ptr=0x0051a000
sys_hash=2e1446464b36210a
plw0_hash=1
plw1_hash=2
build=abc 2026
force=stall@0x152070
"""


class ReportReplayTest(unittest.TestCase):
    def test_failure_lines_skip_host_timing_and_build(self):
        lines = rr.failure_lines(REPORT)
        self.assertIn('flip=676', lines)
        self.assertIn('thread=1 pc=0x002f0f20 ra=0x002f1460 status=1 wait=0', lines)
        self.assertFalse(any(l.startswith(('vsync_tick', 'message', 'build', 'force')) for l in lines))

    def test_probe_report_with_other_vsync_and_message_matches(self):
        probe = REPORT.replace('vsync_tick=1500', 'vsync_tick=708').replace('10 s', '3 s')
        self.assertEqual(rr.failure_lines(REPORT), rr.failure_lines(probe))

    def test_other_thread_pc_differs(self):
        self.assertNotEqual(rr.failure_lines(REPORT), rr.failure_lines(REPORT.replace('pc=0x002f0f20', 'pc=0x002f0f24')))

    def test_field(self):
        self.assertEqual(rr.field(REPORT, 'force'), 'stall@0x152070')
        self.assertEqual(rr.field(REPORT, 'missing'), '')


if __name__ == '__main__':
    unittest.main()
