#!/usr/bin/env python3
"""Local scratch run lifecycle. Runtime manifests and payloads remain ignored."""
import argparse
import contextvars
from contextlib import contextmanager
from datetime import datetime, timezone
import fcntl
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import uuid

ROOT = Path(__file__).resolve().parent.parent
CURRENT = contextvars.ContextVar('scratch_run', default=None)
# R145: per-attempt work directories are ephemeral, under the OS temp area, never under try/.
WORK_ROOT = Path('/private/tmp') if Path('/private/tmp').is_dir() else Path(tempfile.gettempdir())
WORK_PREFIX = 'cvs2-work-'
TERMINAL = {'completed', 'failed', 'interrupted'}
SECRET = re.compile(r'token|password|secret|api.?key|credential|authorization', re.I)


def now():
    return datetime.now(timezone.utc).isoformat()


def clean(value):
    """Allow structured settings, never arbitrary CLI/environment credential dumps."""
    if isinstance(value, dict):
        return {k: clean(v) for k, v in value.items() if not SECRET.search(k)}
    if isinstance(value, (list, tuple)):
        return [clean(v) for v in value]
    if isinstance(value, Path):
        return str(value)
    return value


def atomic_json(path, value):
    path = Path(path)
    name = path.parent / ('.' + path.name + '-' + uuid.uuid4().hex + '.tmp')
    try:
        with name.open('x') as f:
            json.dump(value, f, indent=2)
            f.write('\n'); f.flush(); os.fsync(f.fileno())
        os.replace(name, path)
    finally:
        if name.exists():
            name.unlink()  # only our own incomplete atomic write


def fingerprint(repo):
    """Tracked context inputs and uncommitted content; not just HEAD."""
    repo = Path(repo)
    try:
        rev = subprocess.check_output(['git', '-C', str(repo), 'rev-parse', 'HEAD'], stderr=subprocess.DEVNULL, text=True).strip()
        if not isinstance(rev, str):
            raise OSError('revision unavailable')
        paths = subprocess.check_output(['git', '-C', str(repo), 'ls-files', '-z', '--', 'src', 'include', 'config', 'tools'], stderr=subprocess.DEVNULL).decode().split('\0')
        h = hashlib.sha256()
        for rel in sorted(p for p in paths if p):
            path = repo / rel
            h.update(rel.encode() + b'\0')
            h.update(path.read_bytes() if path.is_file() else b'MISSING')
            h.update(b'\0')
        return {'source_revision': rev, 'inputs_sha256': h.hexdigest()}
    except (OSError, subprocess.SubprocessError):
        return {'source_revision': None, 'inputs_sha256': None}


def read(run):
    run = Path(run)
    if run.is_symlink() or (run / 'run.json').is_symlink():
        raise ValueError('run and manifest must not be symlinks')
    data = json.loads((run / 'run.json').read_text())
    if data.get('schema') != 'cvs2-scratch-run-v1' or data.get('id') != run.name:
        raise ValueError('invalid scratch run manifest')
    return data


def mirror(data, status=None):
    """R145: copy the manifest into matching.db `runs` (compact JSON) so it outlives the work directory."""
    db = data.get('db')
    if not db:
        return
    try:
        import match_db
        con = match_db.connect(db)
        try:
            with match_db.tx(con):
                con.execute('INSERT OR IGNORE INTO runs(run_id,purpose,owner,pid,status,started_at) VALUES(?,?,?,?,?,?)',
                            (data['id'], data.get('purpose'), data.get('owner'), data.get('pid'), 'running', data.get('created')))
                con.execute('UPDATE runs SET status=?, settings_json=?, summary_json=?, finished_at=? WHERE run_id=?',
                            (status or data.get('status'), json.dumps(data.get('settings') or {}),
                             json.dumps({k: v for k, v in data.items() if k not in ('settings', 'artifacts')}),
                             data.get('finished'), data['id']))
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - run bookkeeping must never fail a matching run
        pass


@contextmanager
def locked(run):
    run = Path(run)
    if (run / 'run.lock').is_symlink():
        raise ValueError('lock must not be a symlink')
    with (run / 'run.lock').open('a+') as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        data = read(run)
        yield data
        data['updated'] = now()
        atomic_json(run / 'run.json', data)
        mirror(data)


def create(topic, owner='manual', targets=(), settings=None, repo=ROOT, parent=None, kind='run'):
    if not re.fullmatch(r'[A-Za-z0-9_-]{1,80}', topic):
        raise ValueError('topic must be a short filename-safe identifier')
    parent = Path(parent or Path(repo) / 'try/runs')
    parent.mkdir(parents=True, exist_ok=True)
    prefix = (WORK_PREFIX if parent == WORK_ROOT else '') + datetime.now(timezone.utc).strftime('%Y%m%d-%H%M%S_') + topic + '_'
    run = Path(tempfile.mkdtemp(prefix=prefix, dir=parent)).resolve()
    for sub in ('logs', 'targets', 'cache'):
        (run / sub).mkdir()
    data = dict(schema='cvs2-scratch-run-v1', id=run.name, purpose=topic, kind=kind,
                owner=owner, pid=os.getpid(), created=now(), updated=now(), status='running', pinned=False,
                targets=list(targets), settings=clean(settings or {}), artifacts=[], **fingerprint(repo))
    atomic_json(run / 'run.json', data)
    (run / 'summary.md').write_text(f'# {topic}\n\nStatus: running. See run.json for inputs and outcome.\n')
    return run


def initialize(run, topic, owner='manual', repo=ROOT):
    """Add lifecycle metadata to an existing canonical supervisor run directory."""
    run=Path(run)
    run.mkdir(parents=True, exist_ok=True)
    if (run/'run.json').exists():
        read(run)
        raise ValueError('run already initialized')
    for sub in ('logs','targets','cache'): (run/sub).mkdir(exist_ok=True)
    atomic_json(run/'run.json',dict(schema='cvs2-scratch-run-v1',id=run.name,purpose=topic,
        owner=owner,pid=os.getpid(),created=now(),updated=now(),status='running',pinned=False,
        targets=[],settings={},artifacts=[],**fingerprint(repo)))
    return run


def finish(run, status='completed', outcome=None):
    if status not in TERMINAL:
        raise ValueError('invalid terminal status')
    run=Path(run)
    generated=[str(p.relative_to(run)) for p in (run/'cache').rglob('*')
               if p.is_file() and not p.is_symlink() and p.suffix in {'.o','.m2c'}]
    with locked(run) as data:
        declared={r['path'] for r in data['artifacts']}
        data['artifacts'].extend({'path':path,'retention':'cache'} for path in generated if path not in declared)
        data.update(status=status, finished=now(), outcome=clean(outcome))
    (Path(run) / 'summary.md').write_text(f'# {data["purpose"]}\n\nStatus: {status}.\n\nSee run.json for recorded outcome and artifacts.\n')


def pin(run, value=True):
    with locked(run) as data:
        data['pinned'] = value


def artifact(run, path, retention='evidence'):
    if retention not in {'evidence', 'draft', 'cache'}:
        raise ValueError('invalid retention class')
    path = Path(path).resolve(); run = Path(run).resolve()
    if not path.is_relative_to(run):
        raise ValueError('artifact outside run')
    with locked(run) as data:
        rel = str(path.relative_to(run))
        data['artifacts'] = [r for r in data['artifacts'] if r['path'] != rel]
        data['artifacts'].append({'path': rel, 'retention': retention})


@contextmanager
def operation(topic, **kwargs):
    run = create(topic, **kwargs)
    try:
        yield run
    except BaseException as exc:
        finish(run, 'completed' if isinstance(exc, SystemExit) and exc.code in (None, 0) else 'interrupted' if isinstance(exc, KeyboardInterrupt) else 'failed', {'error_type': type(exc).__name__})
        raise
    else:
        finish(run)


def child(topic, target=None, repo=ROOT):
    """A unique child operation, optionally nested in a caller-supplied run root."""
    parent = CURRENT.get() or os.environ.get('MATCH_RUN_ROOT')
    if parent:
        read(parent)
        parent = Path(parent) / 'operations'
    return create(topic, targets=[target] if target else [], repo=repo, parent=parent or WORK_ROOT)


CLEANING = ('daemon-target', 'daemon-session', 'ladder', 'ladder-permute', 'permuter-batch')


@contextmanager
def scope(topic, target=None, repo=ROOT, cleanup=None):
    """Run directory for one operation. Nested scopes live inside their parent's tree. Directories of
    `cleanup` scopes (default: those in CLEANING, whose callers promote what they keep) are deleted on exit (R145);
    set MATCH_KEEP_WORK=1 to keep them for debugging. The manifest is mirrored into matching.db."""
    nested = bool(CURRENT.get() or os.environ.get('MATCH_RUN_ROOT'))
    run = child(topic, target, repo)
    if cleanup is None:
        cleanup = topic in CLEANING or topic.startswith('automatch-')  # scopes whose results escape stay until their owner exits
    with locked(run) as data:
        data['db'] = str(Path(repo) / 'try/matching/matching.db')
    token = CURRENT.set(run)
    failed = False
    try:
        yield run
    except BaseException as exc:
        failed = True
        finish(run, 'completed' if isinstance(exc, SystemExit) and exc.code in (None, 0) else 'interrupted' if isinstance(exc, KeyboardInterrupt) else 'failed', {'error_type': type(exc).__name__})
        raise
    else:
        finish(run)
    finally:
        CURRENT.reset(token)
        if cleanup and not os.environ.get('MATCH_KEEP_WORK'):
            shutil.rmtree(run, ignore_errors=True)


def release_children():
    """Delete the finished child work directories of the current scope (keeps its manifest and logs)."""
    run = CURRENT.get()
    if run and not os.environ.get('MATCH_KEEP_WORK'):
        shutil.rmtree(Path(run) / 'operations', ignore_errors=True)


def environment():
    """Per-call subprocess environment; do not mutate process-global env in threads."""
    env = dict(os.environ)
    run = CURRENT.get()
    if run:
        env.update(MATCH_RUN_ROOT=str(run), MATCH_SCRATCH=str(run / 'cache'), TMPDIR=str(run / 'cache'))
    return env


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('create'); p.add_argument('topic'); p.add_argument('--owner', default='manual')
    p.add_argument('--target', action='append', default=[]); p.add_argument('--parent', type=Path)
    p = sub.add_parser('list'); p.add_argument('--parent', type=Path, default=ROOT/'try/runs')
    for cmd in ('show', 'finish', 'pin', 'unpin'):
        p = sub.add_parser(cmd); p.add_argument('run', type=Path)
        if cmd == 'finish': p.add_argument('--status', choices=sorted(TERMINAL), default='completed')
    a = ap.parse_args()
    if a.cmd == 'create':
        print(create(a.topic, a.owner, a.target, parent=a.parent))
    elif a.cmd == 'list':
        for path in sorted(a.parent.glob('*/run.json')):
            data = read(path.parent)
            print(json.dumps({k: data[k] for k in ('id', 'purpose', 'owner', 'status', 'pinned', 'updated')}))
    elif a.cmd == 'show': print(json.dumps(read(a.run), indent=2))
    elif a.cmd == 'finish': finish(a.run, a.status)
    else: pin(a.run, a.cmd == 'pin')


if __name__ == '__main__': main()
