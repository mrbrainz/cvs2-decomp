"""Result-register interruption and concurrent writer regression tests."""
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import automatch as am
from match_results import record_result, rewrite_results


class Tests(unittest.TestCase):
    def test_concurrent_replacements_and_appends(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / 'results.txt'
            p.write_text('old tu diff=2 4\n\n')
            def writer(i):
                record_result(p, f'f{i} tu diff=1 3', replace=i % 2 == 0)
            with ThreadPoolExecutor(8) as pool:
                list(pool.map(writer, range(30)))
            self.assertEqual(len([r for r in p.read_text().splitlines() if r]), 31)
            before = p.read_bytes()
            with patch('match_results.os.replace', side_effect=OSError('interrupted')):
                with self.assertRaises(OSError): rewrite_results(p, lambda rows: [])
            self.assertEqual(p.read_bytes(), before)
            self.assertEqual(sorted(x.name for x in Path(d).iterdir()), ['results.txt', 'results.txt.lock'])

    def test_interrupted_retry_keeps_unscored_rows(self):
        class Pool:
            def __init__(self, *a, **kw): pass
            def __enter__(self): return self
            def __exit__(self, *a): pass
            def imap_unordered(self, *a):
                yield 'f', 'tu', 'diff=1', '3'
                raise KeyboardInterrupt()
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / 'src').mkdir()
            (root / 'src/tu.c').write_text('INCLUDE_ASM("asm/nonmatchings/tu", f);\nINCLUDE_ASM("asm/nonmatchings/tu", g);\n')
            (root / 'asm/nonmatchings/tu').mkdir(parents=True)
            for fn in ('f', 'g'): (root / f'asm/nonmatchings/tu/{fn}.s').touch()
            p = root / 'results.txt'
            p.write_text('f tu diff=2 3\ng tu diff=4 3\n')
            a = SimpleNamespace(max=10, tu='*', only={'f', 'g'}, limit=0, learn=False, jobs=1)
            prev = Path.cwd()
            try:
                os.chdir(root)
                with patch.object(am, 'OUT', d), patch.object(am, 'sh', return_value=SimpleNamespace(stdout='3 tu f\n3 tu g')), patch('multiprocessing.Pool', Pool):
                    with self.assertRaises(KeyboardInterrupt): am.cmd_try(a, retry=True)
            finally:
                os.chdir(prev)
            self.assertEqual(p.read_text(), 'g tu diff=4 3\nf tu diff=1 3\n')


if __name__ == '__main__':
    unittest.main()
