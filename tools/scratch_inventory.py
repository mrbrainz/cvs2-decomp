#!/usr/bin/env python3
"""Read-only scratch inventory. No game payloads or process arguments in reports."""
import argparse
from collections import Counter, defaultdict
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import re
import stat
import subprocess
import time

ROOT = Path(__file__).resolve().parent.parent
ACTIVE = {'claimed', 'running', 'integrating', 'active', 'in progress'}
TEXT = {'.json', '.jsonl', '.md', '.txt', '.log', '.py', '.sh', '.toml', '.js'}


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()


def walk(root):
    """lstat only; never traverse symlink directories."""
    for base, dirs, files in os.walk(root, followlinks=False):
        for name in sorted(dirs + files):
            yield Path(base) / name


def processes():
    """Conservative global legacy-job gate. Failure means liveness is unknown."""
    try:
        r = subprocess.run(['ps', '-axo', 'pid=,command='], capture_output=True,
                           text=True, check=True, timeout=10)
    except (OSError, subprocess.SubprocessError):
        return {'known': False, 'matching_pids': []}
    names = re.compile(r'(?:^|[/\s])(?:match_daemon|match_supervisor|match_worker|matching|automatch|permute(?:_batch|_splice)?|cmpfn|tucmp)\.py(?:\s|$)')
    pids = []
    for line in r.stdout.splitlines():
        parts = line.strip().split(None, 1)
        if len(parts) == 2 and names.search(parts[1]):
            pid = int(parts[0])
            if pid != os.getpid():
                pids.append(pid)
    return {'known': True, 'matching_pids': pids}


def strings(obj):
    if isinstance(obj, str):
        yield obj
    elif isinstance(obj, dict):
        for value in obj.values():
            yield from strings(value)
    elif isinstance(obj, list):
        for value in obj:
            yield from strings(value)


def references(repo, scratch):
    """Extract existing paths conservatively. False positives preserve extra evidence.

    Raw documents/queue records never appear in the output (may contain claim tokens).
    """
    refs = defaultdict(set)
    errors = []
    queue_active = []
    sources = list((repo / 'docs').rglob('*.md')) + [repo / 'NOTES.md', repo / 'CONTEXT.md']
    sources += [p for p in walk(scratch) if p.suffix in TEXT and not p.is_symlink() and p.is_file() and 'reports' not in p.relative_to(scratch).parts]
    path_re = re.compile(r'(?:try/|/private/tmp/cvs2-)[^\s`\"\'<>|;,()\[\]{}]+')
    db_records = []
    db = scratch / 'matching/matching.db'
    if db.is_file():  # R144: the live queue and ladder state; queue.json/state.json files are frozen history
        try:
            import match_db
            tasks = match_db.read_tasks(scratch / 'matching')
            db_records = [{'tasks': tasks}, match_db.ladder_load(scratch / 'matching')]
            for target, task in tasks.items():
                if str(task.get('status', '')).lower() in ACTIVE:
                    queue_active.append({'target': target, 'status': task['status'],
                                         'owner': task.get('owner'), 'heartbeat': task.get('heartbeat')})
        except Exception as e:  # noqa: BLE001
            errors.append(f'queue.json: matching.db unreadable ({type(e).__name__})')
    for source in sources + ([db] if db_records else []):
        try:
            if source != db and source.stat().st_size > 32 * 1024 * 1024:
                errors.append(f'reference source too large: {source.relative_to(repo)}')
                continue
            if source == db:
                text, candidates = '', []
                for record in db_records:
                    candidates.extend(strings(record))
                    candidates.extend(path_re.findall(json.dumps(record)))
                records = []
            else:
                text = source.read_text(errors='replace')
                candidates = path_re.findall(text)
            # Absolute paths containing spaces are preserved in structured records.
            records = []
            if source.suffix == '.json':
                records = [json.loads(text)]
            elif source.suffix == '.jsonl':
                for line in text.splitlines():
                    if line.strip():
                        try:
                            records.append(json.loads(line))
                        except ValueError:
                            errors.append(f'invalid JSONL record: {source.relative_to(repo)}')
            for record in records:
                candidates.extend(strings(record))
                if source.name == 'queue.json' and not db_records:
                    for target, task in record.get('tasks', {}).items():
                        if str(task.get('status', '')).lower() in ACTIVE:
                            queue_active.append({'target': target, 'status': task['status'],
                                                 'owner': task.get('owner'), 'heartbeat': task.get('heartbeat')})
            for value in candidates:
                if '\n' in value or len(value) > 4096:
                    continue
                candidate = Path(value.rstrip('.:'))
                if not candidate.is_absolute():
                    local = source.parent / candidate
                    candidate = local if local.exists() and local.is_relative_to(scratch) else repo / candidate
                # Lexical path: do not resolve symlinks into arbitrary locations.
                candidate = Path(os.path.abspath(candidate))
                if candidate.is_relative_to(scratch) and candidate.exists():
                    # Namespace mentions in operating guides are not artifact references.
                    if str(candidate.relative_to(scratch)) in {'.','am','matching','cache','cache/contexts','runs','experiments','legacy','reports','perm'}:
                        continue
                    refs[str(candidate.relative_to(scratch))].add(str(source.relative_to(repo)))
        except (OSError, ValueError, TypeError, AttributeError) as e:
            errors.append(f'{source}: {type(e).__name__}')
    return {k: sorted(v) for k, v in refs.items()}, queue_active, errors


def inventory(repo=ROOT, scratch=None, hash_files=True, temp_roots=()):
    repo = Path(repo).resolve()
    scratch = Path(scratch or repo / 'try').absolute()
    if scratch.is_symlink() or not scratch.is_dir():
        raise ValueError('scratch root must be a real directory')
    refs, active, errors = references(repo, scratch)
    live = processes()
    entries = []
    inodes = set()
    hashes = defaultdict(list)
    groups = defaultdict(lambda: {'files': 0, 'logical_bytes': 0, 'allocated_bytes': 0})
    now = time.time()
    for path in walk(scratch):
        try:
            st = path.lstat()
            rel = str(path.relative_to(scratch))
            kind = 'symlink' if stat.S_ISLNK(st.st_mode) else 'directory' if stat.S_ISDIR(st.st_mode) else 'file' if stat.S_ISREG(st.st_mode) else 'special'
            inode = (st.st_dev, st.st_ino)
            physical = st.st_blocks * 512 if inode not in inodes else 0
            inodes.add(inode)
            parent_refs = [str(p) for p in Path(rel).parents if str(p) != '.']
            referenced = rel in refs or any(p in refs for p in parent_refs)
            group = 'live-state/evidence' if Path(rel).parts[0] == 'matching' else 'retained-draft' if path.suffix in {'.c', '.orig'} else 'context-cache-candidate' if path.name.startswith('ctx.h') else 'compiler-output-candidate' if path.suffix == '.o' else 'python-cache-candidate' if '__pycache__' in path.parts else 'unknown-legacy'
            row = dict(path=rel, kind=kind, classification=group, referenced=referenced,
                       size=st.st_size, allocated_bytes=physical, dev=st.st_dev, ino=st.st_ino,
                       nlink=st.st_nlink, mtime_ns=st.st_mtime_ns, age_days=round((now-st.st_mtime)/86400, 3))
            if kind == 'directory':
                row['empty'] = not any(path.iterdir())
            if kind == 'file':
                groups[group]['files'] += 1
                groups[group]['logical_bytes'] += st.st_size
                groups[group]['allocated_bytes'] += physical
                if hash_files:
                    row['sha256'] = digest(path)
                    hashes[row['sha256']].append(row)
            entries.append(row)
        except OSError as e:
            errors.append(f'{path}: {type(e).__name__}')
    duplicates = []
    for h, rows in hashes.items():
        distinct = {}
        for r in rows:
            key = (r['dev'], r['ino'])
            if key not in distinct or r['allocated_bytes'] > distinct[key]['allocated_bytes']:
                distinct[key] = r
        if len(rows) > 1:
            duplicates.append(dict(sha256=h, paths=[r['path'] for r in rows],
                                   logical_duplicate_bytes=sum(r['size'] for r in rows[1:]),
                                   allocated_upper_bound_bytes=max(0, sum(r['allocated_bytes'] for r in distinct.values())-max(r['allocated_bytes'] for r in distinct.values()))))
    # Temp roots must be explicitly supplied; never enumerate the system temp tree.
    temp = []
    for root in temp_roots:
        root = Path(root).absolute()
        if root.parent != Path('/private/tmp') or not root.name.startswith('cvs2-') or root.is_symlink():
            raise ValueError('temp scope must be an explicit real /private/tmp/cvs2-* directory')
        temp.append(inventory(repo, root, hash_files, ()))
    return dict(version=1, created=datetime.now(timezone.utc).isoformat(), root=str(scratch),
                entries=entries, groups=dict(groups), references=refs, active_claims=active,
                liveness=live, errors=errors, duplicates=duplicates, temp_scopes=temp,
                note='Allocated bytes deduplicate hard links; APFS clone/compression savings are unverified. Candidates are not deletion authorization.')


def summary(report):
    groups = report['groups']
    return dict(root=report['root'], files=sum(g['files'] for g in groups.values()),
                logical_bytes=sum(g['logical_bytes'] for g in groups.values()),
                allocated_bytes=sum(g['allocated_bytes'] for g in groups.values()), groups=groups,
                duplicate_allocated_upper_bound_bytes=sum(d['allocated_upper_bound_bytes'] for d in report['duplicates']),
                empty_daemon_directories=sum(r['kind']=='directory' and r.get('empty') and Path(r['path']).name.startswith('daemon-') for r in report['entries']),
                active_claims=report['active_claims'], liveness=report['liveness'], errors=report['errors'])


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=ROOT)
    ap.add_argument('--scratch', type=Path)
    ap.add_argument('--temp-root', type=Path, action='append', default=[])
    ap.add_argument('--output', type=Path, required=True, help='local ignored report destination')
    ap.add_argument('--no-hash', action='store_true')
    a = ap.parse_args()
    report = inventory(a.root, a.scratch, not a.no_hash, a.temp_root)
    a.output.parent.mkdir(parents=True, exist_ok=True)
    a.output.write_text(json.dumps(report, indent=2)+'\n')
    print(json.dumps(summary(report), indent=2))


if __name__ == '__main__':
    main()
