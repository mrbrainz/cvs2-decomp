#!/usr/bin/env python3
"""Unit tests for port/psp/tools/psp_parity.sh and psp_parity.c trace schema."""
import io
import pathlib
import re
import subprocess
import tempfile
import unittest
from contextlib import redirect_stdout
from types import SimpleNamespace
import sys

HERE = pathlib.Path(__file__).resolve().parent
PSP_DIR = HERE.parent
ROOT_DIR = PSP_DIR.parent.parent
PORT_TOOLS = ROOT_DIR / 'port' / 'tools'

sys.path.insert(0, str(PORT_TOOLS))
import parity  # noqa: E402


class TestPspParity(unittest.TestCase):
    def test_list_matches_mode_sweep(self):
        psp_list = subprocess.check_output(
            [str(HERE / 'psp_parity.sh'), '--list'], text=True
        ).split()
        sweep_list = subprocess.check_output(
            [str(PORT_TOOLS / 'mode_sweep.sh'), '--list'], text=True
        ).split()
        self.assertEqual(psp_list[:2], ['title', 'p68'])
        self.assertEqual(psp_list[2:], sweep_list)
        self.assertEqual(len(psp_list), 12)

    def test_psp_parity_sh_sets_no_frame_skip_and_allow_list(self):
        txt = (HERE / 'psp_parity.sh').read_text()
        self.assertIn('NO_FRAME_SKIP=1', txt)
        self.assertIn('PORT_BOOT_STATE_HASH=', txt)
        self.assertIn('port/tools/parity.py', txt)
        self.assertIn('--allow', txt)
        self.assertIn('parity_allow.txt', txt)
        self.assertIn('vs_replay_save', txt)

    def test_c_trace_header_and_row_schema_compatible_with_parity_py(self):
        c_src = (PSP_DIR / 'host' / 'psp_parity.c').read_text()
        m = re.search(r'fputs\("([^"]+\\n)",\s*state_trace\)', c_src)
        self.assertIsNotNone(m, 'header fputs not found in psp_parity.c')
        header = m.group(1).encode('utf-8').decode('unicode_escape')
        self.assertEqual(
            header,
            'flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash\n',
        )

        # Verify parity.py trace parses and compares rows emitted in psp_parity.c format.
        with tempfile.TemporaryDirectory() as d:
            tmp = pathlib.Path(d)
            nat = tmp / 'nat.csv'
            ref = tmp / 'ref.csv'
            row1 = '1,0049d370,00010000,0,0123456789abcdef,fedcba9876543210,0011223344556677,-\n'
            row2 = '2,0049d370,00020000,51,0123456789abcdef,fedcba9876543210,0011223344556677,-\n'
            nat.write_text(header + row1 + row2)
            ref.write_text(header + row1 + row2)
            buf = io.StringIO()
            args = SimpleNamespace(
                native=str(nat),
                ref=str(ref),
                window=0,
                runs=5,
                allow=str(PORT_TOOLS / 'parity_allow.txt'),
                entry='modes/vs',
                strict=True,
            )
            with redirect_stdout(buf):
                rc = parity.trace(args)
            self.assertEqual(rc, 0)
            self.assertIn('allowed 0, not allowed 0', buf.getvalue())

    def test_allow_list_invocation_accepts_known_mode_diff(self):
        header = 'flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash\n'
        with tempfile.TemporaryDirectory() as d:
            tmp = pathlib.Path(d)
            nat = tmp / 'nat.csv'
            ref = tmp / 'ref.csv'
            nat.write_text(
                header
                + '5639,0049d370,00010000,0,aaaaaaaaaaaaaaaa,1111111111111111,2222222222222222,-\n'
            )
            ref.write_text(
                header
                + '5639,0049d370,00010000,0,bbbbbbbbbbbbbbbb,1111111111111111,2222222222222222,-\n'
            )
            buf = io.StringIO()
            args = SimpleNamespace(
                native=str(nat),
                ref=str(ref),
                window=0,
                runs=5,
                allow=str(PORT_TOOLS / 'parity_allow.txt'),
                entry='modes/vs_replay_save',
                strict=True,
            )
            with redirect_stdout(buf):
                rc = parity.trace(args)
            self.assertEqual(rc, 0)
            self.assertIn('allowed 1, not allowed 0', buf.getvalue())


if __name__ == '__main__':
    unittest.main()
