"""R61 profile pinning, feedback reuse, quotas and subscription-only auth, offline."""
from copy import deepcopy
import json
from pathlib import Path
import re
from types import SimpleNamespace
import tempfile
import unittest
from unittest.mock import Mock, patch

import match_codex_bench as c
import match_request_bench as b
import match_daemon as d


class FeedbackTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.path=Path(self.temp.name)/'experiment';self.path.mkdir()
        self.manifest=dict(model='pinned',attempts=2,system='same JSON instruction',max_cli_launches=6,
            targets=[dict(target='tu/'+fn,seed='int '+fn+'(void) { return 0; }',score=5,
                          feedback='initial compiler feedback',assembly='glabel '+fn) for fn in ('a','b')])
        for module,name,value in ((b,'prepare',Mock()),(b,'load',lambda p:self.manifest),
                                  (c,'require_plan_login',Mock()),(c,'user_config',lambda:{'mcp_servers':{'local':{}}})):
            item=patch.object(module,name,value);item.start();self.addCleanup(item.stop)
        c.prepare_feedback(self.path,['tu/a','tu/b'],'pinned',2)

    def test_profiles_pin_model_effort_and_sandbox_with_correct_protocol(self):
        for profile in self.manifest['profiles'].values():
            self.assertEqual(profile['model'],'pinned')
            self.assertEqual(profile['model_reasoning_effort'],'low')
            self.assertEqual(profile['sandbox_mode'],'read-only')
        minimal=self.manifest['profiles']['minimal']
        self.assertNotIn('tools.view_image',minimal)
        self.assertFalse(minimal['features.view_image'])
        self.assertFalse(minimal['mcp_servers.local.enabled'])
        self.assertEqual(self.manifest['max_dispatches'],8)
        solver=(self.path/'feedback-solver.txt').read_text()
        self.assertIn('JSON object',solver);self.assertNotIn('fenced c block',solver)
        self.assertNotIn('Stop after the C block',solver)
        self.assertEqual(self.manifest['required_auth'],'chatgpt')
        with self.assertRaisesRegex(ValueError,'two attempts'):
            c.prepare_feedback(self.path,['tu/a','tu/b'],'pinned',3)

    def test_solver_drift_and_insufficient_allowance_prevent_dispatch(self):
        with patch.object(b,'codex_backend') as launch:
            with self.assertRaisesRegex(ValueError,'allowance'):
                c.run_feedback(self.path,7)
            (self.path/'feedback-solver.txt').write_text('changed')
            with self.assertRaisesRegex(ValueError,'instructions changed'):
                c.run_feedback(self.path,8)
        launch.assert_not_called();self.assertFalse((self.path/'live').exists())

    def test_profile_configs_reach_transport_and_targets_stop_after_matches(self):
        seen=[]
        def transport(model,effort,capture=None,timeout=None,config=None):
            seen.append(deepcopy(config))
            def call(prompt,system):
                self.assertIn('initial compiler feedback',prompt)
                target=re.search(r'## TARGET (tu/[ab])',prompt)[1]
                reply=json.dumps({target:'int '+target.split('/')[1]+'(void) { return 1; }'})
                capture(SimpleNamespace(stdout=json.dumps(dict(type='turn.completed')),stderr='',returncode=0),['codex','exec'])
                return reply,dict(tokens_in=100,cache_read=80,tokens_out=10)
            return call
        with patch.object(b,'codex_backend',side_effect=transport),patch.object(b,'diff',return_value=('f: MATCH',[],False)):
            report=c.run_feedback(self.path,8)
        self.assertEqual(report['launches'],4)
        self.assertEqual(report['modes']['baseline']['candidate_matches'],2)
        self.assertEqual(report['modes']['minimal']['candidate_matches'],2)
        self.assertNotIn('features.apps',seen[0]);self.assertFalse(seen[2]['features.apps'])
        self.assertIsNone(report['modes']['minimal']['integrated_matches'])
        with self.assertRaises(FileExistsError):c.run_feedback(self.path,8)

    def test_transport_overrides_preserve_read_only_and_original_user_config(self):
        fake=SimpleNamespace(stdout='',stderr='',returncode=0)
        profile=self.manifest['profiles']['minimal']
        before=deepcopy(profile)
        with patch.object(d.subprocess,'run',return_value=fake) as cli:
            d.codex_backend('pinned',config=profile)('prompt','system')
        args=cli.call_args.args[0]
        self.assertEqual(args[args.index('-s')+1],'read-only')
        self.assertIn('features.view_image=false',args)
        self.assertEqual(args[-1],'-');self.assertEqual(profile,before)
        self.assertNotIn('--ignore-rules',args)

class PlanAuthTest(unittest.TestCase):
    def test_api_key_or_api_login_refused_without_echoing_credentials(self):
        for variable in ('OPENAI_API_KEY','CODEX_API_KEY'):
            with patch.dict(c.os.environ,{variable:'TEST-SECRET'}),patch.object(c.subprocess,'run') as cli:
                with self.assertRaisesRegex(ValueError,'API key environment') as caught:c.require_plan_login()
                self.assertNotIn('TEST-SECRET',str(caught.exception));cli.assert_not_called()
        with patch.dict(c.os.environ,{},clear=True),patch.object(c.subprocess,'run',return_value=SimpleNamespace(returncode=0,stdout='Logged in using an API key',stderr='')):
            with self.assertRaisesRegex(ValueError,'confirmed ChatGPT'):c.require_plan_login()

    def test_chatgpt_login_accepted_without_inference(self):
        with patch.dict(c.os.environ,{},clear=True),patch.object(c.subprocess,'run',return_value=SimpleNamespace(returncode=0,stdout='',stderr='Logged in using ChatGPT')) as cli:
            c.require_plan_login()
        self.assertEqual(cli.call_args.args[0],['codex','login','status'])
