"""R60 comparison orchestration; no real credentials, network or compiler."""
from decimal import Decimal
import json
from pathlib import Path
from types import SimpleNamespace
import tempfile
import unittest
from unittest.mock import patch

import match_api_bench as a
import match_request_bench as b


class ApiBenchTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.path=Path(self.temp.name)/'bench';self.path.mkdir()
        self.manifest=dict(model='gpt-6.1-sol',effort='low',attempts=2,system='same JSON contract',
            max_cli_launches=4,max_dispatches=8,max_api_calls=4,max_input_tokens=10000,max_output_tokens=4096,
            api_prices=dict(a.SOL_PRICES),targets=[dict(target='tu/'+fn,seed='int '+fn+'(void) { return 0; }',
                score=5,feedback='initial diff=5',assembly='glabel '+fn) for fn in ('a','b')])
        p=patch.object(b,'load',return_value=self.manifest);p.start();self.addCleanup(p.stop)

    def test_missing_credential_stops_before_any_cli_or_api_call(self):
        with patch.dict(a.os.environ,{},clear=True),patch.object(b,'codex_backend') as cli:
            with self.assertRaisesRegex(ValueError,'OPENAI_API_KEY'):
                a.run(self.path,'.30',8)
        cli.assert_not_called();self.assertFalse((self.path/'live').exists())

    def test_insufficient_dispatch_or_dollar_allowance_stops_before_cli(self):
        with patch.object(b,'codex_backend') as cli:
            with self.assertRaisesRegex(ValueError,'insufficient'):
                a.run(self.path,'.30',7)
            with patch.dict(a.os.environ,{'OPENAI_API_KEY':'TEST-ONLY'}):
                with self.assertRaisesRegex(ValueError,'dollar allowance'):
                    a.run(self.path,'.01',8)
        cli.assert_not_called();self.assertFalse((self.path/'live').exists())

    def test_same_single_target_feedback_harness_with_api_override(self):
        import re
        class FakeApi:
            rates={k:Decimal(v) for k,v in dict(input='2',cached='.10',write_30m='2.50',output='10').items()}
            def __init__(self,*args,**kwargs):pass
            def state(self):return dict(calls=2,spent_usd='.002')
            def __call__(self,prompt,system):
                target=re.search(r'## TARGET (tu/[ab])',prompt)[1]
                reply=json.dumps({target:'int '+target.split('/')[1]+'(void) { return 1; }'})
                return reply,dict(tokens_in=100,cache_read=0,tokens_out=10,cost_usd=.001)
        def cli_transport(model,effort,capture=None,timeout=None):
            def call(prompt,system):
                target=re.search(r'## TARGET (tu/[ab])',prompt)[1]
                reply=json.dumps({target:'int '+target.split('/')[1]+'(void) { return 1; }'})
                capture(SimpleNamespace(stdout=json.dumps(dict(type='turn.completed')),stderr='',returncode=0),['codex','exec'])
                return reply,dict(tokens_in=1000,cache_read=800,tokens_out=10,cost_usd=None)
            return call
        with patch.object(a,'ApiBackend',FakeApi),patch.object(b,'codex_backend',side_effect=cli_transport) as cli, \
                patch.object(b,'diff',return_value=('f: MATCH',[],False)):
            report=a.run(self.path,'.30',8)
        self.assertEqual(cli.call_count,2)
        self.assertEqual(report['launches'],4)
        self.assertEqual(report['modes']['api']['generation_calls'],2)
        self.assertEqual(report['modes']['api']['usage_derived_cost_usd'],.002)
        self.assertIsNone(report['modes']['cli']['usage_derived_cost_usd'])
        self.assertEqual(report['modes']['cli']['scores'],report['modes']['api']['scores'])
        self.assertIsNone(report['modes']['api']['integrated_matches'])
