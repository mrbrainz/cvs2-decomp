"""Offline R58 isolation, freeze and dispatch-boundary tests."""
import json
from pathlib import Path
from types import SimpleNamespace
import tempfile
import unittest
from unittest.mock import patch
import match_codex_bench as b


class BenchmarkTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        for name, text in [('try/am/f.c', 'void f(void) {}'), ('asm/nonmatchings/tu/f.s', 'asm')]:
            file = self.root / name
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_text(text)
        for name, value in [('ROOT', self.root), ('compiler_inputs', lambda targets: 'frozen-compiler'), ('user_config', lambda: {'mcp_servers': {'local': {}}}),
                            ('system_prompt', lambda: 'system'), ('bundle', lambda *a, **k: 'frozen bundle'),
                            ('with_includes', lambda *a: '#include "common.h"\n')]:
            p = patch.object(b, name, value)
            p.start(); self.addCleanup(p.stop)
        self.path = self.root / 'bench'
        with patch.object(b.subprocess, 'run', return_value=SimpleNamespace(stdout='codex fake')):
            self.manifest = b.prepare(self.path, ['tu/f'], 'pinned-model')

    def test_profiles_pin_same_model_and_retain_sandbox(self):
        for profile in self.manifest['profiles'].values():
            self.assertEqual(profile['sandbox_mode'], 'read-only')
            self.assertEqual(profile['model'], 'pinned-model')
            self.assertEqual(profile['model_reasoning_effort'], 'low')
        minimal = self.manifest['profiles']['minimal']
        self.assertFalse(minimal['mcp_servers.local.enabled'])
        self.assertFalse(minimal['features.apps'])
        self.assertNotIn('model_instructions_file', self.manifest['profiles']['baseline'])
        self.assertEqual(b.load(self.path)['calls'], 2)

    def test_changed_payload_and_target_refused(self):
        file = self.path / self.manifest['targets'][0]['prompt']
        file.write_text('changed')
        with self.assertRaisesRegex(ValueError, 'prompt changed'):
            b.load(self.path)
        file.write_text('system\n\nfrozen bundle')
        (self.root / 'asm/nonmatchings/tu/f.s').write_text('changed')
        with self.assertRaisesRegex(ValueError, 'assembly changed'):
            b.load(self.path)

    def test_changed_user_config_refused(self):
        with patch.object(b, 'user_config', return_value={}):
            with self.assertRaisesRegex(ValueError, 'config changed'):
                b.load(self.path)

    def test_allowance_and_repeated_dispatch_refused(self):
        with patch.object(b.subprocess, 'run') as dispatch:
            with self.assertRaisesRegex(ValueError, 'allowance'):
                b.run(self.path, 1)
            dispatch.assert_not_called()
            (self.path / 'live').mkdir()
            with self.assertRaises(FileExistsError):
                b.run(self.path, 2)
            dispatch.assert_not_called()

    def test_live_pair_uses_identical_payload_and_preserves_evidence(self):
        events = [dict(type='item.completed', item=dict(type='agent_message', text='```c\nvoid f(void) {}\n```')),
                  dict(type='turn.completed', usage=dict(input_tokens=100, cached_input_tokens=80, output_tokens=10))]
        fake = SimpleNamespace(stdout='\n'.join(json.dumps(e) for e in events), stderr='', returncode=0)
        with patch.object(b.subprocess, 'run', return_value=fake) as dispatch, \
                patch.object(b, 'diff', return_value=('f: MATCH', [], False)) as score:
            report = b.run(self.path, 2)
        self.assertEqual(dispatch.call_count, 2)
        self.assertEqual(score.call_args.args[1].name, 'f.c')
        self.assertEqual(dispatch.call_args_list[0].kwargs['input'], dispatch.call_args_list[1].kwargs['input'])
        for name in ('baseline', 'minimal'):
            stat = report['by_backend'][name]
            self.assertEqual(stat['input_excluding_cache_reads'], 20)
            self.assertEqual(stat['function_matches'], 1)
            self.assertIsNone(stat['integrated_matches'])
        self.assertTrue((self.path / 'live/tu__f.baseline.jsonl').exists())
        records = [json.loads(l) for l in (self.path / 'live/calls.jsonl').read_text().splitlines()]
        self.assertIsNone(records[0]['effective_model'])

    def test_unexpected_tools_stop_remaining_launches(self):
        fake = SimpleNamespace(stdout=json.dumps(dict(type='item.completed', item=dict(type='command_execution'))),
                               stderr='', returncode=0)
        with patch.object(b.subprocess, 'run', return_value=fake) as dispatch:
            with self.assertRaisesRegex(RuntimeError, 'unexpected tools'):
                b.run(self.path, 2)
        self.assertEqual(dispatch.call_count, 1)
        self.assertTrue((self.path / 'live/calls.jsonl').exists())

    def test_cli_dotted_override_serializes_values(self):
        self.assertEqual(b.config_args({'features.apps': False, 'model': 'x'}),
                         ['-c', 'features.apps=false', '-c', 'model="x"'])

    def test_timeout_preserves_partial_raw_evidence(self):
        import subprocess
        error = subprocess.TimeoutExpired(['codex'], 180, output=b'partial event', stderr=b'partial error')
        with patch.object(b.subprocess, 'run', side_effect=error):
            with self.assertRaisesRegex(RuntimeError, 'partial evidence saved'):
                b.run(self.path, 2)
        self.assertEqual((self.path / 'live/tu__f.baseline.jsonl').read_bytes(), b'partial event')

    def test_warning_items_are_not_tool_calls(self):
        events = [dict(type='item.completed', item=dict(type='error', message='configuration warning')),
                  dict(type='item.completed', item=dict(type='agent_message', text='```c\nvoid f(void) {}\n```')),
                  dict(type='turn.completed', usage=dict(input_tokens=10, cached_input_tokens=0, output_tokens=1))]
        fake = SimpleNamespace(stdout='\n'.join(json.dumps(e) for e in events), stderr='', returncode=0)
        with patch.object(b.subprocess, 'run', return_value=fake), \
                patch.object(b, 'diff', return_value=('f: MATCH', [], False)):
            report = b.run(self.path, 2)
        self.assertEqual(report['by_backend']['minimal']['function_matches'], 1)
        record = json.loads((self.path / 'live/calls.jsonl').read_text().splitlines()[0])
        self.assertEqual(record['tool_calls'], 0)
        self.assertEqual(record['warnings'], ['configuration warning'])

    def test_recovery_reuses_completed_launch_and_bounds_remaining_dispatch(self):
        events = [dict(type='item.completed', item=dict(type='agent_message', text='```c\nvoid f(void) {}\n```')),
                  dict(type='turn.completed', usage=dict(input_tokens=10, cached_input_tokens=0, output_tokens=1))]
        raw = '\n'.join(json.dumps(e) for e in events)
        output = self.path / 'live'; output.mkdir()
        (output / 'tu__f.baseline.jsonl').write_text(raw)
        (output / 'tu__f.baseline.stderr').write_text('')
        (output / 'calls.jsonl').write_text(json.dumps(dict(target='tu/f', model='baseline', returncode=0, wall_s=9))+'\n')
        fake = SimpleNamespace(stdout=raw, stderr='', returncode=0)
        with patch.object(b.subprocess, 'run', return_value=fake) as dispatch, \
                patch.object(b, 'diff', return_value=('f: MATCH', [], False)):
            report = b.run(self.path, 2, resume=True)
        self.assertEqual(dispatch.call_count, 1)
        self.assertEqual(report['by_backend']['baseline']['calls'], 1)
        self.assertEqual(report['latency_s']['baseline'], 9)
        self.assertEqual(len((output / 'calls-resumed.jsonl').read_text().splitlines()), 2)
        with self.assertRaises(ValueError):
            b.run(self.path, 2, resume=True)  # extra raw launch is not in original ledger
