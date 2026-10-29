import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import scratch_inventory as inv


class InventoryTests(unittest.TestCase):
    def test_duplicates_links_references_and_liveness(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d); scratch = root / 'try'; scratch.mkdir(); (root/'docs').mkdir()
            (scratch/'am').mkdir(); a=scratch/'am/ctx.h'; a.write_text('context')
            (scratch/'am/ctx.h.m2c').write_text('context')
            (scratch/'am/hard.h').hardlink_to(a)
            (scratch/'outside').symlink_to(root/'docs', target_is_directory=True)
            (scratch/'daemon-empty').mkdir()
            (scratch/'matching').mkdir()
            (scratch/'matching/queue.json').write_text(json.dumps({'tasks': {'tu/f': {'status':'claimed','owner':'worker','token':'SECRET'}}}))
            (root/'docs/evidence.md').write_text('Evidence: `try/am/ctx.h`')
            with patch.object(inv, 'processes', return_value={'known': True, 'matching_pids': []}):
                r=inv.inventory(root)
            rows={e['path']:e for e in r['entries']}
            self.assertTrue(rows['am/ctx.h']['referenced'])
            self.assertEqual(rows['outside']['kind'], 'symlink')
            self.assertFalse(any(e['path'].startswith('outside/') for e in r['entries']))
            self.assertEqual(len(r['duplicates']),1)
            self.assertEqual(r['duplicates'][0]['allocated_upper_bound_bytes'],a.stat().st_blocks*512)
            self.assertNotIn('SECRET',json.dumps(r))
            self.assertEqual(inv.summary(r)['empty_daemon_directories'],1)

    def test_temp_scope_rejects_unmanaged(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d); (root/'try').mkdir()
            with self.assertRaises(ValueError):
                inv.inventory(root,temp_roots=['/private/tmp'])

    def test_ps_failure_is_unknown(self):
        with patch.object(inv.subprocess,'run',side_effect=OSError):
            self.assertFalse(inv.processes()['known'])


if __name__=='__main__': unittest.main()
