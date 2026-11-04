#!/usr/bin/env python3
"""Transactional ladder candidate integration. Called by match_ladder.py, never pushes."""
from contextlib import contextmanager
from datetime import datetime
import fcntl
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import uuid

from atomic_write import write_atomic
from candidates import LIB
import matching

MATCH = '| Match | Matching / automatch |'
DOCS = '| Docs | Operating manual |'
COAUTHOR = 'Codex <noreply@openai.com>'


def apply_reasons(log):
    """{function: reason} from the `fn: REJECTED reason` lines automatch apply prints."""
    try:
        text = Path(log).read_text(errors='replace')
    except OSError:
        return {}
    return {m.group(1): m.group(2).strip()[:300] for m in re.finditer(r'^(\w+): REJECTED (.+)$', text, re.M)}


def command(root, args, log=None):
    result = subprocess.run(args, cwd=root, stdin=subprocess.DEVNULL,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if log:
        Path(log).write_text(result.stdout)
    if result.returncode:
        raise ValueError(f'{args[0]} failed ({result.returncode}); see {log}' if log else result.stdout.strip())
    return result.stdout


def active_runs(root):
    """Detect legacy ladder readers too: their live PID is recorded before taking any tier.

    Locks cover new readers; manifests cover runs launched before locking was added.
    A stale running record with a dead PID does not block integration.
    """
    running = []
    import match_db
    for r in match_db.runs_list(Path(root) / 'try/matching', purpose='ladder', status='running', limit=500):  # R146
        pid = r.get('pid')
        if type(pid) is int and pid > 0:
            try:
                os.kill(pid, 0)
            except ProcessLookupError:
                continue
            except PermissionError:
                pass
            running.append('runs:' + r['run_id'])
    base = Path(root) / 'try/runs'
    paths = set(base.glob('*/run.json')) | set(base.glob('*/operations/*/run.json'))
    for path in paths:
        try:
            data = json.loads(path.read_text())
            pid = data.get('pid')
            if data.get('purpose') != 'ladder' or data.get('status') != 'running' or type(pid) is not int or pid <= 0:
                continue
            try:
                os.kill(pid, 0)
            except ProcessLookupError:
                continue
            except PermissionError:
                pass  # process exists but cannot be signalled: still a reader
            running.append(str(path.relative_to(root)))
        except (OSError, ValueError, TypeError):
            continue
    return running


def load_state(path):
    if str(path).endswith('.db'):
        import match_db
        return match_db.ladder_load(path)
    return json.loads(Path(path).read_text())


def store_state(path, state):
    if str(path).endswith('.db'):
        import match_db
        return match_db.ladder_save(path, state)
    write_atomic(str(path), json.dumps(state, indent=1) + '\n')


def states(root):
    db = Path(root) / 'try/matching/matching.db'
    if db.is_file():
        return [db]  # R144: one store; legacy try/ladder/**/state.json only before migrate
    return sorted((Path(root) / 'try/ladder').rglob('state.json'),
                  key=lambda p: (p.stat().st_mtime_ns, str(p)), reverse=True)


def unmatched(root, target):
    if not re.fullmatch(r'\w+/\w+', target):
        return False
    tu, fn = target.split('/')
    path = Path(root) / 'src' / (tu + '.c')
    return path.is_file() and bool(re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', path.read_text()))


def _defined(text, fn):
    return bool(re.search(r'(?m)^[\w *]+\b' + re.escape(fn) + r'\s*\([^;{)]*\)\s*\{', text)) \
        and not re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', text)


def source_status(root, target, git=None):
    """How a best_score-0 scratch record stands in tracked source, without an integration marker:
    dict(state='committed', commit=short|None) when HEAD already has a C definition (older or manual
    commit); dict(state='uncommitted') when only the working tree does; None when the function is
    still INCLUDE_ASM / absent. Never writes anything."""
    if not re.fullmatch(r'\w+/\w+', target):
        return None
    tu, fn = target.split('/')
    path = Path(root) / 'src' / (tu + '.c')
    if not path.is_file() or not _defined(path.read_text(), fn):
        return None
    git = git or (lambda *args: subprocess.run(['git', *args], cwd=root, capture_output=True, text=True,
                                               stdin=subprocess.DEVNULL).stdout)
    try:
        head = git('show', f'HEAD:src/{tu}.c')
    except Exception:  # noqa: BLE001 - display-only evidence; any git failure leaves the label alone
        return None  # no git evidence: leave the label alone
    if not _defined(head, fn):
        return dict(state='uncommitted')
    try:
        sha = git('log', '-1', '--format=%h', f'-S{fn});', '--', f'src/{tu}.c').strip()
    except Exception:  # noqa: BLE001
        sha = ''
    return dict(state='committed', commit=sha or None)


def fingerprint(root, target, draft):
    """A rejected draft is retried only once it or its TU source changes."""
    src = Path(root) / 'src' / (target.split('/')[0] + '.c')
    return hashlib.sha1(str(draft).encode() + b'\0' + (src.read_bytes() if src.is_file() else b'')).hexdigest()


def rejected(root, target, rec):
    failed = rec.get('integration_failed')
    return isinstance(failed, dict) and failed.get('key') == fingerprint(root, target, rec.get('best'))


def candidates(root, paths, needs_fix=None, only=None):
    """Newest draft wins; retain all origins so duplicate run records are marked together.
    Drafts integration already rejected go to needs_fix ({target: reason}) instead."""
    found = {}
    for path in paths:
        state = load_state(path)
        for target, rec in state.items():
            if only is not None and target not in only:
                continue
            if not isinstance(rec, dict) or rec.get('best_score') != 0 or not unmatched(root, target):
                continue
            tu, fn = target.split('/')
            if LIB.match(tu) or matching.SDK_FN.match(fn):
                continue
            if rejected(root, target, rec):
                if needs_fix is not None and target not in found:
                    needs_fix.setdefault(target, rec['integration_failed'].get('reason'))
                continue
            item = found.setdefault(target, dict(draft=rec.get('best'), origins=[]))
            item['origins'].append(str(path))
    if needs_fix is not None:
        for target in found:
            needs_fix.pop(target, None)
    return found


def compiler_message(text):
    """MWCC's message after the last '#   Error:' caret line, on one line."""
    lines = text.split('Errors caused tool to abort.')[0].splitlines()
    starts = [i for i, line in enumerate(lines) if re.match(r'#\s+Error:', line)]
    if not starts:
        return ''
    message = []
    for line in lines[starts[-1] + 1:]:
        if not line.startswith('#') or line.startswith('# ---'):
            break
        message.append(line.lstrip('#').strip())
    return ' '.join(x for x in message if x)


def readable(root, reason):
    """Say what failed and where its log is, with repo-relative paths."""
    m = re.fullmatch(r'\S+ failed \(\d+\); see (.+\.rescore\.log)', reason)
    if m:
        log = Path(m.group(1))
        text = log.read_text(errors='replace') if log.is_file() else ''
        message = compiler_message(text) if 'Errors caused tool to abort.' in text else ''
        reason = ('Does not compile in its source file' + (': ' + message if message else '')
                  if 'Errors caused tool to abort.' in text else 'Re-scoring in its source file failed')
        reason += f' (log: {m.group(1)})'
    else:
        m = re.fullmatch(r'Not MATCH in current TU; see (.+)', reason)
        diff = re.search(r': (\d+) diff lines?\s*$', Path(m.group(1)).read_text(errors='replace')) if m and Path(m.group(1)).is_file() else None
        if m:
            reason = 'Not a match in its source file' + (f' ({diff.group(1)} diff lines)' if diff else '') + f'; see {m.group(1)}'
        reason = re.sub(r'; see (\S.*)$', r' (log: \1)', reason)
    for prefix in {str(Path(root).resolve()), str(Path(root).absolute())}:
        reason = reason.replace(prefix + '/', '')
    return reason


def mark_rejected(root, paths, failed, tried):
    """Record each rejection on its run record so it leaves the outstanding count."""
    time = datetime.now().astimezone().isoformat(timespec='seconds')
    for path in paths:
        state = load_state(path)
        changed = False
        for target, reason in failed.items():
            rec = state.get(target)
            if (isinstance(rec, dict) and rec.get('best_score') == 0 and rec.get('best') == tried.get(target)
                    and unmatched(root, target)):
                rec['integration_failed'] = dict(reason=reason, time=time, key=fingerprint(root, target, rec.get('best')))
                changed = True
        if changed:
            store_state(path, state)


def row(text, marker):
    line = next((s for s in text.splitlines() if s.startswith(marker)), None)
    if line is None:
        raise ValueError('Missing ownership row: ' + marker)
    parts = line.split('|')
    return line, parts[-3].strip(), parts[-2].strip()


def set_row(root, marker, owner, status):
    path = Path(root) / 'CONTEXT.md'
    text = path.read_text()
    line, _, _ = row(text, marker)
    parts = line.split('|')
    parts[-3], parts[-2] = ' ' + owner + ' ', ' ' + status + ' '
    write_atomic(str(path), text.replace(line, '|'.join(parts), 1))


@contextmanager
def locks(root):
    """Same lock as queue workers/integration plus the Qwen dashboard process lock."""
    root = Path(root)
    folder = root / 'try/matching'  # R146: one pipeline lock beside the store
    folder.mkdir(parents=True, exist_ok=True)
    with (folder / 'pipeline.lock').open('a+') as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            raise ValueError('A local Qwen run is active.') from None
        with matching.Queue(root / 'try/matching').integration():
            if active_runs(root):
                raise ValueError('A ladder run is active (including a run started before integration locking).')
            import match_db
            if any(t.get('status') in {'claimed', 'running', 'integrating', 'verified'}
                   for t in match_db.read_tasks(root / 'try/matching').values()):
                raise ValueError('Queue work is active or awaiting integration; finish or recover it first.')
            yield


def build(root, log):
    for i, args in enumerate(matching.BUILD_GATES):
        command(root, args, Path(log).with_suffix(f'.{i}.log'))


def score(root, target, draft, log):
    tu, fn = target.split('/')
    output = command(root, [sys.executable, 'tools/tucmp.py', tu, fn, str(draft), '--base', 'HEAD'], log)
    if not output.rstrip().endswith(target + ': MATCH'):
        raise ValueError('Not MATCH in current TU; see ' + str(log))


def has_tables(root, target):
    import automatch
    tu, fn = target.split('/')
    return bool(automatch._fn_tables((Path(root) / 'src' / (tu + '.c')).read_text(), fn))


def count(root):
    return sum(p.read_text().count('INCLUDE_ASM(') for p in (Path(root) / 'src').glob('*.c'))


def commit(root, message, paths):
    command(root, ['git', 'add', '--', *paths])
    command(root, ['git', 'commit', '-m', message, '--', *paths])
    return command(root, ['git', 'rev-parse', 'HEAD']).strip()


def integrate(root, paths, only=None):
    tried = {t: item['draft'] for t, item in candidates(root, paths, only=only).items()}
    result = integrate_once(root, paths, only)
    result['failed'] = {t: readable(root, r) for t, r in result['failed'].items()}
    if result['failed']:
        mark_rejected(Path(root).resolve(), paths, result['failed'], tried)
    return result


def integrate_once(root, paths, only=None):
    root = Path(root).resolve()
    result = dict(integrated=[], failed={}, commit=None)
    with locks(root):
        context = root / 'CONTEXT.md'
        for marker in (MATCH, DOCS):
            _, owner, status = row(context.read_text(), marker)
            if status != 'free':
                raise ValueError(f'{marker} claimed by {owner}; wait for release.')
        # No staged changes, and no tracked WIP: build, re-score and commit share one baseline.
        if command(root, ['git', 'status', '--porcelain', '--untracked-files=no']).strip():
            raise ValueError('Tracked changes are outstanding; commit them before integrating.')
        if command(root, ['git', 'rev-parse', '--show-toplevel']).strip() != str(root) or command(root, ['git', 'rev-parse', '--git-dir']).strip() != '.git':
            raise ValueError('Integrate from the main checkout, not a worktree.')
        selected = candidates(root, paths, only=only)
        if not selected:
            return result
        folder = root / 'try/ladder/integration' / uuid.uuid4().hex
        folder.mkdir(parents=True)
        result['logs'] = str(folder.relative_to(root))
        owner = 'Codex/ladder-integrate ' + datetime.now().astimezone().date().isoformat()
        set_row(root, MATCH, owner, 'claimed')
        commit(root, 'CONTEXT: claim Matching for ladder integration', ['CONTEXT.md'])
        backups, scratch, accepted = {}, {}, []
        committed = False
        docs_claimed = False
        status_backup = None
        def backup(path, collection):
            collection.setdefault(path, path.read_bytes() if path.exists() else None)
            data = collection[path]
            if data is not None:
                dest = folder / 'backup' / path.relative_to(root)
                dest.parent.mkdir(parents=True, exist_ok=True)
                dest.write_bytes(data)
        register_undo = []  # R144: the default register lives in matching.db, not a file to copy back
        def restore(collection):
            if collection is scratch:
                for undo in register_undo:
                    undo()
            for path, data in collection.items():
                if data is None:
                    path.unlink(missing_ok=True)
                else:
                    path.write_bytes(data)
        try:
            before = count(root)
            build(root, folder / 'baseline')
            am = root / 'try/am'
            am.mkdir(parents=True, exist_ok=True)
            # Reject unsupported splices before automatch can migrate tables/config/asm.
            for target, item in selected.items():
                tu, fn = target.split('/')
                try:
                    draft = Path(item['draft'] or '')
                    if not draft.is_absolute():
                        draft = root / draft
                    if not draft.is_file():
                        raise ValueError('Best draft is missing.')
                    if has_tables(root, target):
                        raise ValueError('Switch-table migration needs manual integration.')
                    if any(t != target and t.split('/')[1] == fn for t in selected):
                        raise ValueError('Duplicate function name across TUs; integrate separately.')
                    # Every draft is re-scored, including old runs with no source fingerprint.
                    score(root, target, draft, folder / f'{tu}.{fn}.rescore.log')
                    backup(root / 'src' / (tu + '.c'), backups)
                    backup(am / (fn + '.c'), scratch)
                    (am / (fn + '.c')).write_bytes(draft.read_bytes())
                    accepted.append(target)
                except (ValueError, OSError) as error:
                    result['failed'][target] = str(error)
            if not accepted:
                return result
            import match_results
            register = am / 'results.txt'
            backup(am / 'applied.txt', scratch)
            old_lines = match_results.read_lines(register)
            if match_results.default_register(register):
                register_undo.append(lambda: match_results.rewrite_results(register, lambda _rows: old_lines))
            else:
                backup(register, scratch)
            # Isolate this apply from unrelated/stale results for the same function name.
            names = {t.split('/')[1] for t in accepted}
            rows = [s for s in old_lines if s.split() and s.split()[0] not in names]
            rows += [f'{t.split("/")[1]} {t.split("/")[0]} MATCH' for t in accepted]
            match_results.rewrite_results(register, lambda _rows: rows)
            only = folder / 'only.txt'
            only.write_text('\n'.join(sorted(names)) + '\n')
            command(root, [sys.executable, 'tools/automatch.py', 'apply', '--only', str(only)], folder / 'apply.log')
            kept = [t for t in accepted if not unmatched(root, t)]
            reasons = apply_reasons(folder / 'apply.log')
            for target in accepted:
                if target not in kept:
                    why = reasons.get(target.split('/')[1])
                    result['failed'][target] = ('Apply did not pass' + (f': {why}' if why else '')
                                                + '; see ' + str(folder / 'apply.log'))
            if not kept:
                restore(backups)
                restore(scratch)
                return result
            build(root, folder / 'final')
            after = count(root)
            if before - after != len(kept):
                raise ValueError('INCLUDE_ASM change does not equal the accepted function count.')
            # Claim Docs only now, immediately before the HISTORY/Status edit.
            if row(context.read_text(), DOCS)[2] != 'free':
                raise ValueError('Docs row was claimed during the build; retry after release.')
            if command(root, ['git', 'status', '--porcelain', '--', 'CONTEXT.md', 'docs/HISTORY.md']).strip():
                raise ValueError('Docs files have outstanding changes; retry after their owner finishes.')
            set_row(root, DOCS, owner, 'claimed')
            commit(root, 'CONTEXT: claim Docs for ladder integration handoff', ['CONTEXT.md'])
            docs_claimed = True
            history = root / 'docs/HISTORY.md'
            backup(history, backups)
            date = datetime.now().astimezone().date().isoformat()
            with history.open('a') as out:
                out.write(f'\n- {date} (Match: Auto-match integration; Codex): integrated {", ".join(kept)}. '
                          f'{before} -> {after} INCLUDE_ASM; ninja, explicit byte equality and coverage --check passed. '
                          f'Failed candidates: {json.dumps(result["failed"], sort_keys=True)}. '
                          'Uncommitted: none. Running: none. Released: Matching / automatch, Docs.\n')
            status_backup = context.read_text()
            text = status_backup
            text = re.sub(r'^- Last updated [^\n]*',
                          lambda m: f'- Last updated {date} (Auto-match integrated +{len(kept)}, {before} -> {after} INCLUDE_ASM; byte-identical and coverage passed; see HISTORY).' , text, count=1, flags=re.M)
            context.write_text(text)
            set_row(root, MATCH, '–', 'free')
            set_row(root, DOCS, '–', 'free')
            source_paths = sorted({f'src/{t.split("/")[0]}.c' for t in kept})
            message = (f'match: Auto-match, +{len(kept)} matched ({before} -> {after} INCLUDE_ASM)\n\n'
                       f'Full ELF byte-identical; coverage --check passed.\n\nCo-Authored-By: {COAUTHOR}')
            result['commit'] = commit(root, message, [*source_paths, 'CONTEXT.md', 'docs/HISTORY.md'])
            committed = True
            result['integrated'] = kept
            for path in {p for t in kept for p in selected[t]['origins']}:
                state = load_state(path)
                for t in kept:
                    if t in state and path in selected[t]['origins']:
                        state[t]['integrated'] = dict(commit=result['commit'], time=date)
                store_state(path, state)
            return result
        finally:
            if not committed:
                restore(backups)
                restore(scratch)
                if status_backup is not None:
                    context.write_text(status_backup)
                # Do not retain staged source after a failed commit/hook.
                if backups:
                    command(root, ['git', 'reset', '--', *[str(p.relative_to(root)) for p in backups]])
                if row(context.read_text(), MATCH)[1] == owner:
                    set_row(root, MATCH, '–', 'free')
                if docs_claimed and row(context.read_text(), DOCS)[1] == owner:
                    set_row(root, DOCS, '–', 'free')
                commit(root, 'CONTEXT: release ladder integration ownership', ['CONTEXT.md'])
