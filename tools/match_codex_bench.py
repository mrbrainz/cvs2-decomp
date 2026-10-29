#!/usr/bin/env python3
"""R58 opt-in frozen, single-attempt Codex CLI comparison. Never queues or integrates.

prepare freezes payloads without compiling or model calls; run requires --allow-calls.
Raw prompt renders and CLI outputs stay in ignored scratch, never in Git.
"""
import argparse
import hashlib
import json
import os
import re
from pathlib import Path
import subprocess
import tempfile
import time
from types import SimpleNamespace
import tomllib

from match_bundle import ROOT, bundle, diff, parse_score
from match_daemon import system_prompt, extract_c, with_includes
from match_telemetry import efficiency_report

MINIMAL_INSTRUCTIONS = '''You are a bounded C matching solver. Use only the supplied assembly,
C draft, compiler notes and feedback. Return one complete C file in a fenced c block.
Preserve behavior, includes and declarations. Do not use tools, access files, launch
commands, delegate, or modify the environment. Do not invent fields or use inline asm.
The coordinator compiles and verifies your answer. Stop after the C block.
'''
# Per-invocation overrides; never replace the user's base configuration or rules.
MINIMAL_CONFIG = {
    'features.apps': False, 'features.plugins': False, 'features.multi_agent': False,
    'features.shell_tool': False, 'features.unified_exec': False,
    'features.browser_use': False, 'features.browser_use_external': False,
    'features.in_app_browser': False, 'features.computer_use': False,
    'features.image_generation': False, 'tools.view_image': False,
    'web_search': 'disabled', 'skills.max_context_tokens': 1,
}


def digest(text):
    return hashlib.sha256(text.encode()).hexdigest()


def config_args(config):
    args = []
    for key, value in config.items():
        args += ['-c', key + '=' + json.dumps(value)]
    return args


def user_config():
    home = Path(os.environ.get('CODEX_HOME', str(Path.home() / '.codex')))
    path = home / 'config.toml'
    return tomllib.loads(path.read_text()) if path.exists() else {}


def compiler_inputs(targets):
    """Freeze source/include/compiler wrappers used by later standalone scoring."""
    from matching import hash_paths
    paths = [*ROOT.glob('include/**/*'), *ROOT.glob('config/**/*'),
             ROOT / 'tools/mwcc.sh', ROOT / 'tools/cmpfn.py',
             *ROOT.glob('tools/compilers/**/*')]
    paths += [ROOT / 'src' / (t.split('/')[0] + '.c') for t in targets]
    return hash_paths(paths)


def prepare(path, targets, model):
    path.mkdir(parents=True, exist_ok=False)
    config = user_config()
    minimal = dict(MINIMAL_CONFIG)
    for name in config.get('mcp_servers', {}):
        # CLI dotted overrides treat quotes literally; refuse ambiguous server keys.
        if not re.fullmatch(r'[A-Za-z0-9_-]+', name):
            raise ValueError('unsupported MCP key for dotted override: ' + name)
        minimal[f'mcp_servers.{name}.enabled'] = False
    instructions = path / 'solver.txt'
    instructions.write_text(MINIMAL_INSTRUCTIONS)
    minimal['model_instructions_file'] = str(instructions.resolve())
    rows = []
    for target in targets:
        draft = ROOT / 'try/am' / (target.split('/')[1] + '.c')
        if not draft.is_file():
            raise ValueError('missing seed draft: ' + str(draft))
        # Read-only bundle: identical frozen context for both profiles, no compiler.
        prompt = system_prompt() + '\n\n' + bundle(target, draft, score_draft=False)
        name = target.replace('/', '__')
        (path / (name + '.prompt')).write_text(prompt)
        (path / (name + '.seed.c')).write_text(draft.read_text())
        rows.append(dict(target=target, prompt=name + '.prompt', sha256=digest(prompt),
                         includes=with_includes('', target.split('/')[0]),
                         asm_sha256=digest((ROOT / 'asm/nonmatchings' / (target + '.s')).read_text())))
    # Pin model and reasoning in both arms. No default-model guessing.
    common = {'model': model, 'model_reasoning_effort': 'low', 'sandbox_mode': 'read-only'}
    manifest = dict(model=model, effort='low', targets=rows, calls=2 * len(rows),
                    profiles={'baseline': common, 'minimal': dict(common, **minimal)},
                    cli_version=subprocess.run(['codex', '--version'], capture_output=True,
                                               text=True, check=True).stdout.strip(),
                    config_sha256=digest(json.dumps(config, sort_keys=True)),
                    compiler_inputs=compiler_inputs(targets),
                    limitations=['Single attempt per target/profile; no adaptive feedback.',
                                 'No integration: integrated match rate is unknown.',
                                 'Read-only seed bundles omit initial compiler diff feedback.',
                                 'Requested model is pinned; effective model remains unknown unless CLI reports it.',
                                 'debug prompt-input shows context, not necessarily the complete inference request.'])
    (path / 'manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
    return manifest


def load(path):
    manifest = json.loads((path / 'manifest.json').read_text())
    if digest(json.dumps(user_config(), sort_keys=True)) != manifest['config_sha256']:
        raise ValueError('user config changed; prepare a new comparison')
    for row in manifest['targets']:
        if digest((path / row['prompt']).read_text()) != row['sha256']:
            raise ValueError('frozen prompt changed')
        if digest((ROOT / 'asm/nonmatchings' / (row['target'] + '.s')).read_text()) != row['asm_sha256']:
            raise ValueError('target assembly changed')
    if compiler_inputs([r['target'] for r in manifest['targets']]) != manifest['compiler_inputs']:
        raise ValueError('compiler/source/include inputs changed; prepare a new comparison')
    if (path / 'solver.txt').read_text() != MINIMAL_INSTRUCTIONS:
        raise ValueError('solver instructions changed')
    return manifest


def render(path):
    """Local context rendering only; does not dispatch an inference request."""
    return render_profiles(path, load(path))


def render_profiles(path, manifest):
    summary = {}
    for name, config in manifest['profiles'].items():
        cmd = ['codex', *config_args(config), 'debug', 'prompt-input', 'Return one C function only.']
        result = subprocess.run(cmd, cwd=tempfile.gettempdir(), capture_output=True, text=True, timeout=90)
        (path / (name + '.render.stderr')).write_text(result.stderr)
        if result.returncode:
            raise RuntimeError(name + ' render failed; see scratch stderr')
        (path / (name + '.render.json')).write_text(result.stdout)
        rows = json.loads(result.stdout)
        summary[name] = dict(serialized_bytes=len(result.stdout.encode()),
                             text_characters=sum(len(c.get('text', '')) for r in rows for c in r.get('content', [])),
                             items=len(rows), token_count=None)
    (path / 'render-summary.json').write_text(json.dumps(summary, indent=2) + '\n')
    return summary


def run(path, allowance, resume=False):
    manifest = load(path)
    if allowance < manifest['calls']:
        raise ValueError('allowance below frozen comparison call count')
    output = path / 'live'
    previous = {}
    if resume:
        previous = {(r['target'], r['model']): r for r in
                    map(json.loads, (output / 'calls.jsonl').read_text().splitlines())}
        expected = {(r['target'], name) for r in manifest['targets'] for name in manifest['profiles']}
        if not set(previous) <= expected:
            raise ValueError('unexpected previous target/profile')
        for raw in output.glob('*.jsonl'):
            if raw.name == 'calls.jsonl':
                continue
            if not any(raw.name == target.replace('/', '__') + '.' + name + '.jsonl'
                       for target, name in previous):
                raise ValueError('unaccounted prior launch; refuse resume')
        record_path = output / 'calls-resumed.jsonl'
        record_path.touch(exist_ok=False)  # One recovery only; never repeat completed launches.
    else:
        output.mkdir()  # Refuse reruns/overwriting evidence or accidental duplicate spend.
        record_path = output / 'calls.jsonl'
    records = []
    for index, row in enumerate(manifest['targets']):
        # Alternate order to reduce systematic warm-cache/order bias; no cache reset claimed.
        names = ['baseline', 'minimal'] if index % 2 == 0 else ['minimal', 'baseline']
        for name in names:
            stem = output / (row['target'].replace('/', '__') + '.' + name)
            config = manifest['profiles'][name]
            cmd = ['codex', 'exec', '--json', '--ephemeral', '--skip-git-repo-check',
                   '-s', 'read-only', *config_args(config), '-']
            started = time.monotonic()
            reused = (row['target'], name) in previous
            try:
                if reused:
                    prior = previous[(row['target'], name)]
                    result = SimpleNamespace(
                        stdout=stem.with_suffix(stem.suffix + '.jsonl').read_text(),
                        stderr=stem.with_suffix(stem.suffix + '.stderr').read_text(),
                        returncode=prior['returncode'])
                else:
                    result = subprocess.run(cmd, input=(path / row['prompt']).read_text(),
                                            cwd=tempfile.gettempdir(), capture_output=True, text=True, timeout=180)
            except subprocess.TimeoutExpired as error:
                for suffix, content in (('.jsonl', error.stdout), ('.stderr', error.stderr)):
                    content = content or b''
                    stem.with_suffix(stem.suffix + suffix).write_bytes(
                        content.encode() if isinstance(content, str) else content)
                raise RuntimeError('CLI timeout; partial evidence saved; stopping remaining calls') from error
            stem.with_suffix(stem.suffix + '.jsonl').write_text(result.stdout)
            stem.with_suffix(stem.suffix + '.stderr').write_text(result.stderr)
            reply, usage, effective_model = '', {}, None
            tool_calls, warnings = 0, []
            for line in result.stdout.splitlines():
                try:
                    event = json.loads(line)
                except ValueError:
                    continue
                if event.get('model'):
                    effective_model = event['model']
                if event.get('type') == 'turn.completed':
                    usage = event.get('usage', {})
                if event.get('type') == 'item.completed':
                    item = event.get('item', {})
                    if item.get('type') == 'agent_message':
                        reply = item.get('text', '')
                    elif item.get('type') == 'error':
                        warnings.append(item.get('message', ''))
                    elif item.get('type') != 'reasoning':
                        tool_calls += 1
            code, rejected = extract_c(reply)
            score = None
            if code and not tool_calls and result.returncode == 0:
                stem.mkdir(exist_ok=reused)
                candidate = stem / (row['target'].split('/')[1] + '.c')
                candidate.write_text(code if '#include' in code else row['includes'] + code)
                head, body, more = diff(row['target'], candidate)
                score = parse_score(head)
                stem.with_suffix(stem.suffix + '.score.json').write_text(json.dumps(dict(head=head, body=body, more=more)))
            record = dict(kind='call', model=name, requested_model=manifest['model'],
                          effective_model=effective_model, run_id=stem.name, target=row['target'],
                          tokens_in=usage.get('input_tokens'), cache_read=usage.get('cached_input_tokens'),
                          tokens_out=usage.get('output_tokens'), diff_after=score,
                          wall_s=prior['wall_s'] if reused else round(time.monotonic() - started, 3),
                          tool_calls=tool_calls, warnings=warnings, reused=reused,
                          rejected=rejected, returncode=result.returncode)
            records.append(record)
            with record_path.open('a') as file:
                file.write(json.dumps(record) + '\n')
            if tool_calls or result.returncode:
                raise RuntimeError('unexpected tools or CLI error; stopping remaining calls')
    report = efficiency_report(records)
    report['limitations'] = manifest['limitations']
    report['latency_s'] = {name: sum(r['wall_s'] for r in records if r['model'] == name)
                           for name in manifest['profiles']}
    (output / 'report.json').write_text(json.dumps(report, indent=2) + '\n')
    return report


def require_plan_login():
    """R61 must use the existing subscription, never a separate API credential."""
    if any(os.environ.get(name) for name in ('OPENAI_API_KEY', 'CODEX_API_KEY')):
        raise ValueError('R61 requires ChatGPT-plan CLI auth; API key environment is present')
    result = subprocess.run(['codex', 'login', 'status'], capture_output=True, text=True, timeout=15)
    if result.returncode or 'Logged in using ChatGPT' not in result.stdout + result.stderr:
        raise ValueError('R61 requires a confirmed ChatGPT CLI login')


def prepare_feedback(path, targets, model, attempts=2):
    """R61: reuse R59 independent-target feedback/scoring; compare CLI profiles only."""
    import match_request_bench as bench
    if type(attempts) is not int or not 1 <= attempts <= 2:
        raise ValueError('R61 permits at most two attempts per target/profile')
    require_plan_login()
    bench.prepare(path, targets, model, attempts)
    manifest = bench.load(path)
    minimal = {k: v for k, v in MINIMAL_CONFIG.items() if k != 'tools.view_image'}
    minimal['features.view_image'] = False  # Verified by installed CLI feature listing.
    for name in user_config().get('mcp_servers', {}):
        if not re.fullmatch(r'[A-Za-z0-9_-]+', name):
            raise ValueError('unsupported MCP key for dotted override: ' + name)
        minimal[f'mcp_servers.{name}.enabled'] = False
    solver = MINIMAL_INSTRUCTIONS.replace(
        'Return one complete C file in a fenced c block.',
        'Return only a JSON object mapping each requested target to its complete C source string.').replace(
            'Stop after the C block.', 'Stop after the JSON object.')
    file = path / 'feedback-solver.txt'
    file.write_text(solver)
    minimal['model_instructions_file'] = str(file.resolve())
    common = dict(model=model, model_reasoning_effort='low', sandbox_mode='read-only')
    manifest.update(profiles={'baseline': common, 'minimal': dict(common, **minimal)},
                    max_dispatches=2 * len(targets) * attempts,
                    max_cli_launches=2 * len(targets) * attempts,
                    solver_sha256=digest(solver), owner='r61-profile-feedback', required_auth='chatgpt')
    bench.dump(path / 'manifest.json', manifest)
    (path / 'manifest.sha256').write_text(digest((path / 'manifest.json').read_text()))
    return dict(targets=targets, model=model, attempts_per_target_per_profile=attempts,
                max_cli_launches=manifest['max_dispatches'], seed_scores=[r['score'] for r in manifest['targets']],
                network_calls=0, separate_api_spend=False)


def load_feedback(path):
    import match_request_bench as bench
    manifest = bench.load(path)
    if digest((path / 'feedback-solver.txt').read_text()) != manifest['solver_sha256']:
        raise ValueError('frozen feedback solver instructions changed')
    return manifest


def run_feedback(path, allowance):
    import match_request_bench as bench
    load_feedback(path)
    require_plan_login()
    return bench.run(path, allowance, modes=('baseline', 'minimal'))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('prepare'); p.add_argument('path', type=Path)
    p.add_argument('--model', required=True); p.add_argument('--target', action='append', required=True)
    p = sub.add_parser('render'); p.add_argument('path', type=Path)
    p = sub.add_parser('run'); p.add_argument('path', type=Path)
    p.add_argument('--allow-calls', type=int, required=True)
    p.add_argument('--resume-existing', action='store_true',
                   help='one recovery: reuse recorded launches, consume only the remainder of the same allowance')
    p = sub.add_parser('prepare-feedback'); p.add_argument('path', type=Path)
    p.add_argument('--model', required=True); p.add_argument('--target', action='append', required=True)
    p.add_argument('--attempts', type=int, default=2)
    p = sub.add_parser('render-feedback'); p.add_argument('path', type=Path)
    p = sub.add_parser('run-feedback'); p.add_argument('path', type=Path)
    p.add_argument('--allow-calls', type=int, required=True)
    args = parser.parse_args()
    if args.command == 'prepare-feedback':
        result = prepare_feedback(args.path.resolve(), args.target, args.model, args.attempts)
    elif args.command == 'render-feedback':
        result = render_profiles(args.path.resolve(), load_feedback(args.path.resolve()))
    elif args.command == 'run-feedback':
        result = run_feedback(args.path.resolve(), args.allow_calls)
    elif args.command == 'prepare':
        # Validate before creating a scratch directory or reading target paths.
        if any(not re.fullmatch(r'[A-Za-z0-9_]+/[A-Za-z0-9_]+', t) for t in args.target):
            parser.error('invalid target')
        if len(set(args.target)) != len(args.target):
            parser.error('duplicate target')
        result = prepare(args.path.resolve(), args.target, args.model)
    elif args.command == 'render':
        result = render(args.path.resolve())
    else:
        result = run(args.path.resolve(), args.allow_calls, args.resume_existing)
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
