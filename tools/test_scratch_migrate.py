from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import scratch_inventory as inv
import scratch_migrate as mig


class MigrateTests(unittest.TestCase):
    def test_preview_move_path_map_and_compatibility(self):
        with tempfile.TemporaryDirectory() as d, patch.object(inv,'processes',return_value={'known':True,'matching_pids':[]}):
            root=Path(d).resolve(); (root/'try').mkdir(); path=root/'try/s1_done.log'; path.write_text('OK')
            p=mig.plan(['s1_done.log'],'old-s1',root,0)
            self.assertFalse(path.is_symlink())
            result=mig.apply(p)
            self.assertTrue(path.is_symlink()); self.assertEqual(path.read_text(),'OK')
            self.assertEqual(result['bytes_reclaimed'],0)
            self.assertTrue((Path(result['run'])/'path-map.json').exists())
            summary=(Path(result['run'])/'summary.md').read_text()
            self.assertIn('try/s1_done.log',summary)
            self.assertIn('zero bytes reclaimed',summary)
            self.assertIn('UNVERIFIED',summary)

    def test_changed_or_unknown_rejected(self):
        with tempfile.TemporaryDirectory() as d, patch.object(inv,'processes',return_value={'known':True,'matching_pids':[]}):
            root=Path(d).resolve(); (root/'try').mkdir(); path=root/'try/s1.log'; path.write_text('OK')
            p=mig.plan(['s1.log'],'old',root,0); path.write_text('changed')
            with self.assertRaises(ValueError): mig.apply(p)
            (root/'try/draft.c').write_text('valuable')
            with self.assertRaises(ValueError): mig.plan(['draft.c'],'old',root,0)
            with patch.object(inv,'processes',return_value={'known':False,'matching_pids':[]}):
                self.assertTrue(mig.plan(['s1.log'],'old',root,0)['blockers'])


if __name__=='__main__': unittest.main()
