#!/usr/bin/env python3
"""R230: commit one byte-identical TU prep edit for a matching target (orchestrator step 6, docs/matching-swarm.md).

  match_prep.py apply TU/FN "OLD=>NEW" [...] [--dry-run] [--coauthor "Name <mail>"]

A worker RESULT may carry `prep: "OLD=>NEW"` (a caller cast, a prototype, a forward `static` declaration). Each
OLD must occur exactly once in src/TU.c (`\\n` and `\\t` in OLD/NEW are newline and tab). The edits are applied
together, then the build gates run (ninja, tools/check.py byte-identical, tools/coverage.py --check). Any failure
restores src/TU.c and exits 1. On success src/TU.c is committed alone as
`Match: TU prep for TU/FN, +0 matched (N game INCLUDE_ASM)`; a prep that changes the game INCLUDE_ASM count is
refused. Refuses while the Matching / automatch row is held by someone other than MATCH_ROW_OWNER, or while
src/TU.c has uncommitted changes. --dry-run checks the replacements only (no build, no commit).
"""
import argparse
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
SEP = '=>'


class PrepError(ValueError):
    pass


def unescape(text):
    return text.replace('\\n', '\n').replace('\\t', '\t')


def parse_edit(spec):
    if spec.count(SEP) != 1:
        raise PrepError(f'edit must contain exactly one "{SEP}": {spec!r}')
    old, new = (unescape(x) for x in spec.split(SEP))
    if not old:
        raise PrepError('OLD is empty')
    if old == new:
        raise PrepError(f'OLD and NEW are the same: {old!r}')
    return old, new


def apply_edits(text, edits):
    """Exact-once replacement of every OLD (each counted in the text as it stands before that edit)."""
    for old, new in edits:
        n = text.count(old)
        if n != 1:
            raise PrepError(f'{old!r} occurs {n} times in the TU (need exactly 1)')
        text = text.replace(old, new, 1)
    return text


def game_include_asm(root):
    import match_progress
    inv = match_progress.inventory(Path(root))
    if not inv.get('game'):
        raise PrepError('match_progress has no game/library split (missing disc ELF or splat yaml)')
    return inv['game']['include_asm'] + inv.get('uncounted_asm', {}).get('game', 0)


def row_held(root):
    """Matching / automatch row held by someone other than MATCH_ROW_OWNER."""
    line = next((x for x in (Path(root) / 'CONTEXT.md').read_text().splitlines()
                 if '| Match | Matching / automatch |' in x), None)
    if line is None:
        raise PrepError('CONTEXT.md has no Matching / automatch ownership row')
    cells = line.split('|')
    owner, status = cells[-3].strip(), cells[-2].strip()
    return None if status == 'free' or owner == os.environ.get('MATCH_ROW_OWNER') else owner


def git(root, *args, **kw):
    return subprocess.run(['git', *args], cwd=root, stdin=subprocess.DEVNULL, check=True,
                          capture_output=True, text=True, **kw)


def build_gates(root, log):
    import matching
    with Path(log).open('w') as out:
        for args in matching.BUILD_GATES:
            r = subprocess.run(args, cwd=root, stdin=subprocess.DEVNULL, stdout=out, stderr=subprocess.STDOUT)
            if r.returncode:
                return f'{" ".join(Path(x).name for x in args)} failed (exit {r.returncode}); see {log}'
    return None


def apply(target, specs, root=ROOT, dry_run=False, coauthor=None, gates=build_gates, count=game_include_asm):
    """Returns a result dict; raises PrepError on refusal or failure (src/TU.c restored)."""
    root = Path(root)
    if target.count('/') != 1:
        raise PrepError('target must be TU/FN')
    tu, fn = target.split('/')
    path = root / 'src' / (tu + '.c')
    if not path.is_file():
        raise PrepError(f'no src/{tu}.c')
    edits = [parse_edit(s) for s in specs]
    if not edits:
        raise PrepError('no edits given')
    original = path.read_text()
    changed = apply_edits(original, edits)
    if dry_run:
        return dict(target=target, edits=len(edits), applied=False)
    holder = row_held(root)
    if holder:
        raise PrepError(f'Matching / automatch row is held by {holder}; set MATCH_ROW_OWNER to its owner cell')
    rel = f'src/{tu}.c'
    if git(root, 'status', '--porcelain', '--', rel).stdout.strip():
        raise PrepError(f'{rel} has uncommitted changes')
    before = count(root)
    log = root / 'try/reports' / f'prep-{tu}-{fn}.log'
    log.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(changed)
    try:
        failure = gates(root, log)
        if failure:
            raise PrepError('build gates: ' + failure)
        after = count(root)
        if after != before:
            raise PrepError(f'game INCLUDE_ASM changed {before} -> {after}; a prep must be +0')
        message = f'Match: TU prep for {target}, +0 matched ({after} game INCLUDE_ASM)'
        body = ['-m', message]
        if coauthor:
            body += ['-m', f'Co-Authored-By: {coauthor}']
        git(root, 'commit', '-q', *body, '--', rel)
    except BaseException:
        path.write_text(original)
        raise
    return dict(target=target, edits=len(edits), applied=True, include_asm=after,
                commit=git(root, 'rev-parse', '--short', 'HEAD').stdout.strip(), message=message)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('apply', help='exact-once edits to src/TU.c, byte-identical gate, commit alone')
    p.add_argument('target', help='TU/FN the prep is for')
    p.add_argument('edits', nargs='+', help='"OLD=>NEW" (\\n = newline)')
    p.add_argument('--dry-run', action='store_true')
    p.add_argument('--coauthor', help='Co-Authored-By trailer value')
    a = ap.parse_args(argv)
    try:
        r = apply(a.target, a.edits, dry_run=a.dry_run, coauthor=a.coauthor)
    except (PrepError, subprocess.CalledProcessError) as e:
        detail = getattr(e, 'stderr', None)
        print(f'REFUSED {a.target}: {e}' + (f'\n{detail.strip()}' if detail else ''), file=sys.stderr)
        return 1
    print(r['message'] + f' [{r["commit"]}]' if r['applied'] else f'OK {a.target}: {r["edits"]} edit(s) apply cleanly')
    return 0


if __name__ == '__main__':
    sys.exit(main())
