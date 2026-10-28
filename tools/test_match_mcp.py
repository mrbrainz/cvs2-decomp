#!/usr/bin/env python3
"""Offline MCP protocol and queue adapter tests. No compiler/model/live queue."""
import io
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import match_mcp as server
import matching as m
import match_bundle as b


def request(method, params=None, ident=1):
    return dict(jsonrpc='2.0', id=ident, method=method, params=params or {})


def initialize(name='codex'):
    return request('initialize', dict(protocolVersion='2025-11-25', capabilities={},
                                     clientInfo=dict(name=name, version='test')))


class ProtocolTests(unittest.TestCase):
    def test_both_client_identities_get_same_four_typed_tools(self):
        results = []
        for client in ('codex', 'claude-code'):
            protocol = server.Protocol(None)
            result = protocol.handle(initialize(client))['result']
            self.assertEqual(result['capabilities'], {'tools': {'listChanged': False}})
            self.assertEqual(protocol.handle(request('tools/list'))['error']['code'], -32600)
            self.assertIsNone(protocol.handle(dict(jsonrpc='2.0', method='notifications/initialized')))
            tools = protocol.handle(request('tools/list'))['result']['tools']
            self.assertEqual([t['name'] for t in tools], ['get_target_bundle', 'run', 'status', 'heartbeat'])
            for tool in tools:
                self.assertFalse(tool['inputSchema']['additionalProperties'])
                self.assertEqual(tool['inputSchema']['required'], ['target', 'owner', 'token'])
            results.append(tools)
        self.assertEqual(*results)

    def test_protocol_errors_notifications_and_negotiation(self):
        protocol = server.Protocol(None)
        self.assertEqual(protocol.handle([])['error']['code'], -32600)
        self.assertEqual(protocol.handle(dict(jsonrpc='2.0', method='ping', id=True))['error']['code'], -32600)
        self.assertEqual(protocol.handle(request('ping'))['result'], {})
        message = initialize()
        message['params']['protocolVersion'] = 'future'
        self.assertEqual(protocol.handle(message)['result']['protocolVersion'], server.VERSIONS[0])
        protocol.handle(dict(jsonrpc='2.0', method='notifications/initialized'))
        self.assertIsNone(protocol.handle(dict(jsonrpc='2.0', method='notifications/unknown')))
        self.assertEqual(protocol.handle(request('unknown'))['error']['code'], -32601)
        self.assertEqual(protocol.handle(request('initialize'))['error']['code'], -32600)
        self.assertEqual(protocol.handle(request('tools/call', dict(name='integrate')))['error']['code'], -32602)
        for args in ({}, dict(target='../x', owner='x', token='x'),
                     dict(target='tu/f', owner='x', token='x', extra=1),
                     dict(target='tu/f', owner='x', token='x', max_chars=True)):
            with self.subTest(args=args):
                self.assertEqual(protocol.handle(request('tools/call', dict(name='get_target_bundle', arguments=args)))['error']['code'], -32602)

    def test_stdio_parse_error_then_recovers_and_never_answers_notifications(self):
        messages = [initialize(), dict(jsonrpc='2.0', method='notifications/initialized'), request('tools/list')]
        source = io.StringIO('invalid json\n' + '\n'.join(json.dumps(x) for x in messages) + '\n')
        output = io.StringIO()
        server.serve(None, source, output)
        replies = [json.loads(line) for line in output.getvalue().splitlines()]
        self.assertEqual(len(replies), 3)
        self.assertEqual(replies[0]['error']['code'], -32700)
        self.assertEqual(len(replies[-1]['result']['tools']), 4)

    def test_real_stdio_process_both_client_handshakes(self):
        for client in ('codex', 'claude-code'):
            messages = [initialize(client), dict(jsonrpc='2.0', method='notifications/initialized'), request('tools/list', ident=2)]
            process = subprocess.run([sys.executable, str(Path(server.__file__))],
                input='\n'.join(json.dumps(x) for x in messages) + '\n', capture_output=True, text=True, timeout=10)
            self.assertEqual(process.returncode, 0, process.stderr)
            replies = [json.loads(line) for line in process.stdout.splitlines()]
            self.assertEqual([r['id'] for r in replies], [1, 2])
            self.assertEqual(len(replies[-1]['result']['tools']), 4)


class AdapterTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.queue = m.Queue(self.root / 'queue')
        self.queue.add(['mcp_fixture/f'])
        self.claim = self.queue.claim('worker')
        self.args = dict(target=self.claim['target'], owner='worker', token=self.claim['token'])
        self.service = server.MatchingTools(self.queue, self.root / 'scratch')
        (self.root / 'scratch').mkdir()
        self.draft = self.root / 'scratch/f.c'
        self.draft.write_text('void f(void) {}\n')

    def test_status_heartbeat_and_credentials_all_tools(self):
        status = self.service.call('status', self.args)
        self.assertEqual(status['status'], 'claimed')
        self.assertNotIn('token', status)
        with patch.object(m, 'now', return_value='new-time'):
            self.assertEqual(self.service.call('heartbeat', self.args)['heartbeat'], 'new-time')
        for tool in server.SCHEMAS:
            for args in (dict(self.args, token='foreign'), dict(self.args, owner='foreign')):
                with self.subTest(tool=tool, args=args), patch.object(server.subprocess, 'run') as run:
                    with self.assertRaises(ValueError):
                        self.service.call(tool, args)
                    run.assert_not_called()
        with self.queue.state() as state:
            state['tasks'][self.args['target']]['status'] = 'integrated'
        with self.assertRaises(ValueError):
            self.service.call('heartbeat', self.args)

    def test_bundle_is_read_only_bounded_and_never_scores(self):
        with patch.object(server, 'bundle', return_value='a' * 9000) as bundle:
            result = self.service.call('get_target_bundle', dict(self.args, draft=str(self.draft)))
        self.assertEqual(len(result['bundle']), 8000)
        self.assertTrue(result['truncated'])
        self.assertFalse(bundle.call_args.kwargs['score_draft'])
        with patch.object(b, 'compact_asm', return_value='asm'), patch.object(b, 'twin_c', return_value=None), \
                patch.object(b, 'diff', side_effect=AssertionError('must not score')):
            text = b.bundle('mcp_fixture/f', self.draft, score_draft=False)
        self.assertIn('void f(void)', text)
        self.assertIn('asm', text)

    def test_absolute_scratch_and_symlink_escape_rejected(self):
        outside = self.root / 'outside.c'
        outside.write_text('outside')
        link = self.root / 'scratch/link.c'
        link.symlink_to(outside)
        for path in (str(outside), str(link), 'relative.c', str(self.root / 'absent.c')):
            with self.subTest(path=path), patch.object(server.subprocess, 'run') as run:
                with self.assertRaises(ValueError):
                    self.service.call('run', dict(self.args, draft=path))
                run.assert_not_called()

    def test_run_delegates_and_returns_compact_evidence_without_credentials(self):
        def fake_run(command, **kwargs):
            self.assertIn('--token', command)
            self.assertEqual(command[-2:], ['--draft', str(self.draft)])
            self.assertEqual(kwargs['stdin'], subprocess.DEVNULL)
            with self.queue.state() as state:
                state['tasks'][self.args['target']].update(status='submitted', result='MATCH',
                    manifest='/retained/manifest.json', history=[{'large': 'x' * 20000}])
            return subprocess.CompletedProcess(command, 0)
        with patch.object(server.subprocess, 'run', side_effect=fake_run):
            result = self.service.call('run', dict(self.args, draft=str(self.draft)))
        self.assertEqual(result['result'], 'MATCH')
        self.assertEqual(result['manifest'], '/retained/manifest.json')
        self.assertNotIn('history', result)
        self.assertNotIn(self.args['token'], json.dumps(result))

    def test_baseline_delegates_without_draft_and_preserves_reader_gate_errors(self):
        def fake_run(command, **kwargs):
            self.assertNotIn('--draft', command)
            with self.queue.state() as state:
                state['tasks'][self.args['target']].update(status='blocked', result='input gate', log='/retained/log')
            return subprocess.CompletedProcess(command, 1)
        with patch.object(server.subprocess, 'run', side_effect=fake_run):
            with self.assertRaises(server.ToolError) as error:
                self.service.call('run', self.args)
        self.assertEqual(error.exception.result['status'], 'blocked')
        self.assertEqual(error.exception.result['log'], '/retained/log')

    def test_runner_error_is_tool_error_retains_log_and_hides_token(self):
        with self.queue.state() as state:
            state['tasks'][self.args['target']].update(log='/retained/worker.log')
        protocol = server.Protocol(self.service)
        protocol.handle(initialize())
        protocol.handle(dict(jsonrpc='2.0', method='notifications/initialized'))
        with patch.object(server.subprocess, 'run', return_value=subprocess.CompletedProcess([], 1)):
            result = protocol.handle(request('tools/call', dict(name='run', arguments=self.args)))['result']
        self.assertTrue(result['isError'])
        self.assertEqual(result['structuredContent']['log'], '/retained/worker.log')
        self.assertNotIn(self.args['token'], json.dumps(result))
        self.assertEqual(json.loads(result['content'][0]['text']), result['structuredContent'])

    def test_integration_lock_blocks_bundle(self):
        with self.queue.integration(), patch.object(server, 'bundle') as bundle:
            with self.assertRaises(ValueError):
                self.service.call('get_target_bundle', self.args)
            bundle.assert_not_called()


if __name__ == '__main__':
    unittest.main()
