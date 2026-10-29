"""R59 frozen pilot dispatch boundaries; all CLI/compiler work is mocked."""
import json
from pathlib import Path
import re
from types import SimpleNamespace
import tempfile
import unittest
from unittest.mock import Mock, patch

import match_request_bench as b


class RequestBenchTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory(); self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name); self.path=self.root/'bench'
        self.path.mkdir()
        self.manifest=dict(model='pinned',effort='low',attempts=2,max_cli_launches=6,system='JSON protocol',
                           targets=[dict(target='tu/'+fn,seed='extern int shared;\nint '+fn+'(void) { return 0; }\n',
                                         score=5,feedback='initial diff=5',assembly='glabel '+fn) for fn in ('a','b')])
        p=patch.object(b,'load',return_value=self.manifest); p.start(); self.addCleanup(p.stop)

    def transport(self, model, effort, capture=None, timeout=600):
        self.assertEqual((model,effort,timeout),('pinned','low',180))
        def call(prompt,system):
            targets=re.findall(r'## TARGET (tu/[ab])',prompt)
            self.assertIn('initial diff=5',prompt)
            reply=json.dumps({t:'int '+t.split('/')[1]+'(void) { return 1; }' for t in targets})
            event=dict(type='item.completed',item=dict(type='agent_message',text=reply))
            capture(SimpleNamespace(stdout=json.dumps(event),stderr='',returncode=0),['codex','exec'])
            return reply,dict(tokens_in=100,cache_read=80,tokens_out=10)
        return call

    def test_single_vs_batch_dispatch_and_usage_counted_once(self):
        with patch.object(b,'codex_backend',side_effect=self.transport) as launch, \
                patch.object(b,'diff',return_value=('f: MATCH',[],False)) as score:
            result=b.run(self.path,6)
        self.assertEqual(launch.call_count,3)  # Two singles and one request containing two functions.
        self.assertEqual(score.call_count,4)
        self.assertEqual(result['modes']['single']['tokens_in'],200)
        self.assertEqual(result['modes']['batch']['tokens_in'],100)
        self.assertEqual(result['modes']['batch']['candidate_matches'],2)
        self.assertIsNone(result['modes']['batch']['integrated_matches'])
        self.assertEqual(json.loads((self.path/'live/dispatch-ledger.json').read_text())['launches'],3)
        self.assertEqual(len(list((self.path/'live').glob('dispatch-*.jsonl'))),3)
        self.assertFalse((self.root/'src').exists())

    def test_insufficient_allowance_and_rerun_do_not_launch(self):
        with patch.object(b,'codex_backend') as launch:
            with self.assertRaisesRegex(ValueError,'allowance'):
                b.run(self.path,5)
            (self.path/'live').mkdir()
            with self.assertRaises(FileExistsError):
                b.run(self.path,6)
        launch.assert_not_called()

    def test_unexpected_tool_stops_with_raw_evidence(self):
        def transport(model,effort,capture=None,timeout=None):
            def call(prompt,system):
                raw=json.dumps(dict(type='item.completed',item=dict(type='command_execution')))
                capture(SimpleNamespace(stdout=raw,stderr='',returncode=0),['codex','exec'])
            return call
        with patch.object(b,'codex_backend',side_effect=transport) as launch, patch.object(b,'diff') as score:
            with self.assertRaisesRegex(RuntimeError,'unexpected tools'):
                b.run(self.path,6)
        self.assertEqual(launch.call_count,1); score.assert_not_called()
        self.assertTrue((self.path/'live/dispatch-1.jsonl').exists())

    def test_timeout_stops_with_partial_evidence(self):
        import subprocess
        with patch.object(b,'codex_backend',return_value=Mock(side_effect=subprocess.TimeoutExpired('codex',180,output=b'partial'))):
            with self.assertRaisesRegex(RuntimeError,'no retry'):
                b.run(self.path,6)
        self.assertEqual((self.path/'live/dispatch-1.jsonl').read_bytes(),b'partial')

    def test_budget_exhaustion_stays_within_global_bound(self):
        def malformed(model,effort,capture=None,timeout=None):
            return lambda *a: ('not json',dict(tokens_in=1,cache_read=0,tokens_out=1))
        with patch.object(b,'codex_backend',side_effect=malformed) as launch:
            report=b.run(self.path,6)
        self.assertEqual(launch.call_count,6)
        self.assertEqual(report['launches'],6)
        self.assertEqual(report['modes']['single']['cli_launches'],4)
        self.assertEqual(report['modes']['batch']['cli_launches'],2)
        self.assertEqual(report['modes']['batch']['candidate_matches'],0)
        self.assertIsNone(report['modes']['batch']['per_candidate_match']['tokens_in'])

    def test_prepare_rejects_mixed_tu_before_scoring(self):
        with patch.object(b,'diff') as score:
            with self.assertRaisesRegex(ValueError,'one TU'):
                b.prepare(self.root/'new',['tu/a','other/b'],'pinned',2)
        score.assert_not_called()

    def test_production_adapter_capture_is_opt_in_and_keeps_read_only(self):
        import match_daemon as daemon
        raw='\n'.join(json.dumps(r) for r in [
            dict(type='item.completed',item=dict(type='agent_message',text='{}')),
            dict(type='turn.completed',usage=dict(input_tokens=250,cached_input_tokens=200,output_tokens=5))])
        fake=SimpleNamespace(stdout=raw,stderr='',returncode=0)
        observer=Mock()
        with patch.object(daemon.subprocess,'run',return_value=fake) as cli:
            reply,usage=daemon.codex_backend('pinned','low',capture=observer,timeout=180)('prompt','system')
        observer.assert_called_once_with(fake,cli.call_args.args[0])
        self.assertEqual(reply,'{}'); self.assertEqual(usage['cache_read'],200)
        args=cli.call_args.args[0]
        self.assertEqual(args[args.index('-s')+1],'read-only')
        self.assertEqual(cli.call_args.kwargs['timeout'],180)
