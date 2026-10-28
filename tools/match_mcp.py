#!/usr/bin/env python3
"""Local stdio MCP tools for already-assigned matching targets (R22).

No models, network, integration or claim selection. Register this same command in
either client; preview registration with tools/match_setup.py. stdout contains JSON-RPC messages only.
"""
import argparse
import json
from pathlib import Path
import subprocess
import sys

import matching as m
from match_bundle import bundle

VERSIONS = ('2025-11-25', '2025-06-18', '2025-03-26', '2024-11-05')
IDENTITY = {key: {'type': 'string', 'minLength': 1} for key in ('target', 'owner', 'token')}
IDENTITY['target'] = dict(type='string', pattern=r'^\w+/\w+$')


def tool(name, description, extra=None, readonly=False):
    return dict(name=name, description=description, inputSchema=dict(
        type='object', properties={**IDENTITY, **(extra or {})},
        required=list(IDENTITY), additionalProperties=False), annotations=dict(
            readOnlyHint=readonly, destructiveHint=False, openWorldHint=False))


TOOLS = [
    tool('get_target_bundle', 'Read bounded target asm/current C and latest queue evidence; does not score.',
         dict(draft=dict(type='string', minLength=1),
              max_chars=dict(type='integer', minimum=1000, maximum=16000, default=8000)), True),
    tool('run', 'Score one baseline or supplied absolute draft through matching.py; MATCH is provisional.',
         dict(draft=dict(type='string', minLength=1))),
    tool('status', 'Read compact state/evidence for the supplied claim only.', readonly=True),
    tool('heartbeat', 'Refresh the supplied claim; cannot claim or recover work.'),
]
SCHEMAS = {t['name']: t['inputSchema'] for t in TOOLS}
STATE_FIELDS = ('status', 'result', 'manifest', 'log', 'heartbeat', 'draft_sha256')


class ToolError(Exception):
    def __init__(self, result):
        self.result = result


def validate(name, args):
    if name not in SCHEMAS:
        raise ValueError('unknown tool')
    schema = SCHEMAS[name]
    if not isinstance(args, dict) or set(args) - set(schema['properties']):
        raise ValueError('unexpected tool arguments')
    for key in schema['required']:
        if key not in args:
            raise ValueError('missing ' + key)
    for key, value in args.items():
        if key == 'max_chars':
            if type(value) is not int or not 1000 <= value <= 16000:
                raise ValueError('max_chars must be an integer from 1000 to 16000')
        elif not isinstance(value, str) or not value or '\x00' in value:
            raise ValueError('invalid ' + key)
    if not m.TARGET.fullmatch(args['target']):
        raise ValueError('invalid target')
    if 'draft' in args:
        path = Path(args['draft'])
        if not path.is_absolute() or not path.is_file():
            raise ValueError('draft must be an existing absolute file')


def compact(target, task):
    return dict(target=target, **{key: task[key][:1000] if isinstance(task[key], str) else task[key]
                                for key in STATE_FIELDS if key in task})


class MatchingTools:
    def __init__(self, queue, scratch_root=None):
        self.queue = queue
        self.scratch_root = Path(scratch_root or m.ROOT / "try").resolve()

    def call(self, name, args):
        validate(name, args)
        if args.get('draft') and not Path(args['draft']).resolve().is_relative_to(self.scratch_root):
            raise ValueError('draft must resolve inside the configured scratch root')
        target, owner, token = (args[key] for key in ('target', 'owner', 'token'))
        with self.queue.state() as state:
            task = self.queue.owned(state, target, owner, token)
            if task['status'] not in ('claimed', 'running', 'submitted', 'blocked', 'rejected'):
                raise ValueError('claim is no longer active')
            if name == 'heartbeat':
                task['heartbeat'] = m.now()
            result = compact(target, task)
        if name in ('heartbeat', 'status'):
            return result
        if name == 'get_target_bundle':
            with self.queue.integration(shared=True):
                limit = args.get('max_chars', 8000)
                text = bundle(target, args.get('draft'), max_chars=limit, score_draft=False)
                result.update(bundle=text[:limit], truncated=len(text) > limit)
            return result
        # Reuse the CLI's main-checkout guard, reader lock, input/ownership checks,
        # run directory, heartbeat and retained-error evidence. No shell involved.
        command = [sys.executable, str(m.ROOT / 'tools/matching.py'), 'run', target,
                   '--owner', owner, '--token', token]
        if args.get('draft'):
            command += ['--draft', args['draft']]
        process = subprocess.run(command, cwd=m.ROOT, stdin=subprocess.DEVNULL,
                                 capture_output=True, text=True)
        with self.queue.state() as state:
            result = compact(target, self.queue.owned(state, target, owner, token))
        if process.returncode:
            # Evidence paths remain available; never echo command credentials or a traceback.
            raise ToolError(dict(result, error='runner failed; inspect retained manifest/log; stop on infrastructure failure'))
        return result


def tool_result(result, error=False):
    return dict(content=[dict(type='text', text=json.dumps(result))],
                structuredContent=result, isError=error)


class Protocol:
    def __init__(self, service):
        self.service = service
        self.initialized = self.ready = False

    def handle(self, request):
        ident = request.get('id') if isinstance(request, dict) else None
        def error(code, message):
            return dict(jsonrpc='2.0', id=ident, error=dict(code=code, message=message))
        if (not isinstance(request, dict) or request.get('jsonrpc') != '2.0'
                or not isinstance(request.get('method'), str)
                or ('id' in request and (type(ident) not in (str, int)))):
            return error(-32600, 'Invalid Request')
        method, params = request['method'], request.get('params', {})
        if 'id' not in request:
            if method == 'notifications/initialized' and self.initialized:
                self.ready = True
            return None
        if not isinstance(params, dict):
            return error(-32602, 'Invalid params')
        if method == 'initialize':
            if self.initialized:
                return error(-32600, 'Already initialized')
            if (not isinstance(params.get('protocolVersion'), str)
                    or not isinstance(params.get('capabilities'), dict)
                    or not isinstance(params.get('clientInfo'), dict)):
                return error(-32602, 'Invalid initialize params')
            version = params['protocolVersion']
            self.initialized = True
            result = dict(protocolVersion=version if version in VERSIONS else VERSIONS[0],
                          capabilities=dict(tools=dict(listChanged=False)),
                          serverInfo=dict(name='cvs2-matching', version='1.0.0'),
                          instructions='Use only supplied target/owner/token and scratch; run counts as one scored attempt. Stop at MATCH or assignment limit. Integration belongs to coordinator.')
        elif method == 'ping':
            result = {}
        elif not self.ready:
            return error(-32600, 'Initialize and send notifications/initialized first')
        elif method == 'tools/list':
            result = dict(tools=TOOLS)
        elif method == 'tools/call':
            name, args = params.get('name'), params.get('arguments', {})
            if not isinstance(name, str) or name not in SCHEMAS:
                return error(-32602, 'Unknown tool')
            try:
                validate(name, args)
            except ValueError as exc:
                return error(-32602, str(exc))
            try:
                result = tool_result(self.service.call(name, args))
            except ToolError as exc:
                result = tool_result(exc.result, True)
            except (ValueError, KeyError, OSError, subprocess.SubprocessError):
                result = tool_result(dict(error='claim/input/tool failure; check assignment and retained evidence before retrying'), True)
        else:
            return error(-32601, 'Method not found')
        return dict(jsonrpc='2.0', id=ident, result=result)


def serve(service, source, output):
    protocol = Protocol(service)
    for line in source:
        try:
            request = json.loads(line)
        except (ValueError, UnicodeError):
            response = dict(jsonrpc='2.0', id=None, error=dict(code=-32700, message='Parse error'))
        else:
            response = protocol.handle(request)
        if response is not None:
            output.write(json.dumps(response) + '\n')
            output.flush()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--scratch-root', type=Path, default=m.ROOT / 'try',
                        help='allowed candidate root (default: repository try/); symlinks are resolved')
    args = parser.parse_args()
    if not args.scratch_root.is_absolute() or not args.scratch_root.is_dir():
        parser.error('--scratch-root must be an existing absolute directory')
    queue = m.default_queue()
    if m.ROOT.resolve() != queue.parent.parent.resolve():
        raise ValueError('start server from the main checkout, not a worktree')
    serve(MatchingTools(m.Queue(queue), args.scratch_root), sys.stdin, sys.stdout)


if __name__ == '__main__':
    main()
