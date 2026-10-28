#!/usr/bin/env python3
"""Preview project-local matching MCP setup for both clients; --apply writes it.

Requires Python 3.11+. Never invokes a client, model, compiler or package manager.
"""
import argparse
import json
from pathlib import Path
import sys
import tomllib

NAME = 'cvs2-matching'
ROOT = Path(__file__).resolve().parent.parent


def plan(root, python):
    """Validate every destination before returning changed files (no writes)."""
    root = root.resolve()
    for name in ('tools/match_mcp.py', 'docs/matching-worker.md', 'AGENTS.md'):
        if not (root / name).is_file():
            raise ValueError('missing checkout file: ' + name)
    agents = (root / 'AGENTS.md').read_text()
    if 'docs/matching-worker.md' not in agents or 'CONTEXT.md' not in agents:
        raise ValueError('AGENTS.md must route bounded workers to docs/matching-worker.md')
    paths = [root / name for name in ('.mcp.json', '.codex/config.toml', 'CLAUDE.md')]
    for path in paths:
        if path.is_symlink() or not path.resolve().is_relative_to(root):
            raise ValueError('setup destination must not escape checkout: ' + str(path))
    command = dict(command=str(python), args=[str(root / 'tools/match_mcp.py')])
    mcp_path, codex_path, claude_path = paths
    mcp_old = mcp_path.read_text() if mcp_path.exists() else ''
    mcp = json.loads(mcp_old) if mcp_old else {}
    servers = mcp.setdefault('mcpServers', {})
    expected = dict(type='stdio', **command)
    if NAME in servers and servers[NAME] != expected:
        raise ValueError('conflicting Claude matching registration; resolve manually')
    servers[NAME] = expected
    codex_old = codex_path.read_text() if codex_path.exists() else ''
    codex = tomllib.loads(codex_old)
    existing = codex.get('mcp_servers', {}).get(NAME)
    if existing is not None and existing != command:
        raise ValueError('conflicting Codex matching registration; resolve manually')
    codex_new = codex_old
    if existing is None:
        codex_new = codex_old.rstrip() + '\n\n[mcp_servers."' + NAME + '"]\n'
        codex_new += 'command = ' + json.dumps(command['command']) + '\n'
        codex_new += 'args = ' + json.dumps(command['args']) + '\n'
        tomllib.loads(codex_new)
    claude_old = claude_path.read_text() if claude_path.exists() else ''
    # Import exactly the same routing instructions Codex reads. Do not leave an
    # unconditional CONTEXT import that loads coordinator context for workers.
    if claude_old.strip() not in ('', '@CONTEXT.md', '@AGENTS.md'):
        raise ValueError('custom CLAUDE.md; reconcile with @AGENTS.md manually')
    candidates = {mcp_path: json.dumps(mcp, indent=2) + '\n',
                  codex_path: codex_new, claude_path: '@AGENTS.md\n'}
    return {path: text for path, text in candidates.items()
            if not path.exists() or path.read_text() != text}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=ROOT, help='checkout to configure')
    parser.add_argument('--python', type=Path, default=Path(sys.executable),
                        help='absolute existing Python interpreter for both clients')
    parser.add_argument('--apply', action='store_true', help='write the previewed project files')
    args = parser.parse_args()
    try:
        if not args.python.is_absolute() or not args.python.is_file():
            raise ValueError('--python must be an existing absolute interpreter path')
        changes = plan(args.root, args.python)
        for path, text in changes.items():
            print(('Write: ' if args.apply else 'Would write: ') + str(path))
        if args.apply:
            for path, text in changes.items():
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(text)
        print(('Applied' if args.apply else 'Preview only; use --apply to write') +
              f': {len(changes)} changed files. Client trust/approval remains required; no workers started.')
    except (ValueError, OSError, TypeError, AttributeError) as exc:
        parser.exit(2, f'setup: {exc}\n')


if __name__ == '__main__':
    main()
