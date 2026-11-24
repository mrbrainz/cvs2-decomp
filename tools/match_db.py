#!/usr/bin/env python3
"""Unified SQLite match store (roadmap R143): try/matching/matching.db.

One source of truth for the queue, ladder tiers, automatch results, attempts and runs.
Python stdlib sqlite3 only, WAL mode: many readers (dashboard) alongside writers (workers).
Every state transition is one BEGIN IMMEDIATE transaction, so claims/submits are atomic
across processes without flock files.

  match_db.py migrate [--db PATH] [--no-reconcile]   idempotent import of the legacy stores
  match_db.py stats   [--db PATH]
  match_db.py query   [--max-diff N] [--status S] [--unparked] [--tu TU] [--limit K] [--json]

Target status: available, claimed, running, submitted, blocked, integrated, excluded, rejected.
"""
import argparse
import contextlib
import hashlib
import json
import os
import re
import sqlite3
import sys
import time
import uuid
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_DB = ROOT / 'try/matching/matching.db'
SCHEMA_VERSION = 1

SCHEMA = """
CREATE TABLE IF NOT EXISTS targets(
  target TEXT PRIMARY KEY, tu TEXT NOT NULL, fn TEXT NOT NULL,
  status TEXT NOT NULL DEFAULT 'available', owner TEXT, token TEXT, worker_pid INTEGER,
  heartbeat_at REAL, phase_json TEXT, best_diff INTEGER, best_draft_text TEXT, best_draft_sha TEXT,
  tiers_json TEXT, sent_fps_json TEXT, parked_reason TEXT, parked_fp TEXT,
  integration_failed_json TEXT, commit_sha TEXT, history_json TEXT NOT NULL DEFAULT '[]',
  updated_at TEXT NOT NULL, extra_json TEXT, queued INTEGER NOT NULL DEFAULT 0);
CREATE INDEX IF NOT EXISTS targets_status ON targets(status, best_diff);
CREATE INDEX IF NOT EXISTS targets_tu ON targets(tu);
CREATE TABLE IF NOT EXISTS attempts(
  attempt_id TEXT PRIMARY KEY, run_id TEXT, session_id TEXT, kind TEXT, target TEXT, owner TEXT,
  tier TEXT, model TEXT, tokens_in INTEGER, tokens_out INTEGER, cost_usd REAL, wall_s REAL,
  diff_before, diff_after, outcome TEXT, limitations TEXT, created_at TEXT, extra_json TEXT);
CREATE INDEX IF NOT EXISTS attempts_target ON attempts(target);
CREATE INDEX IF NOT EXISTS attempts_run ON attempts(run_id);
CREATE TABLE IF NOT EXISTS runs(
  run_id TEXT PRIMARY KEY, purpose TEXT, owner TEXT, pid INTEGER, status TEXT,
  settings_json TEXT, summary_json TEXT, started_at TEXT, finished_at TEXT, stop_reason TEXT);
CREATE TABLE IF NOT EXISTS meta(key TEXT PRIMARY KEY, value TEXT);
CREATE TABLE IF NOT EXISTS drafts(sha TEXT PRIMARY KEY, text TEXT NOT NULL, created_at TEXT);
"""

TERMINAL = ('integrated', 'excluded')
TARGET_RE = re.compile(r'[A-Za-z0-9_.+-]+/[A-Za-z0-9_.+-]+')


def now():
    return datetime.now(timezone.utc).isoformat()


def diff_score(result):
    """'MATCH' -> 0, 'diff=N' -> N, anything else None."""
    if result == 'MATCH':
        return 0
    m = re.fullmatch(r'diff=(\d+)', str(result or ''))
    return int(m.group(1)) if m else None


def sha(text):
    return hashlib.sha256(text.encode()).hexdigest() if text is not None else None


def dumps(v):
    return None if v is None else json.dumps(v, sort_keys=True)


def loads(s, default=None):
    return default if s is None else json.loads(s)


def connect(path=None, readonly=False):
    path = Path(path or DEFAULT_DB)
    if readonly:
        con = sqlite3.connect(f'file:{path}?mode=ro', uri=True, timeout=30, isolation_level=None)
    else:
        path.parent.mkdir(parents=True, exist_ok=True)
        con = sqlite3.connect(path, timeout=30, isolation_level=None)  # explicit transactions
        con.execute('PRAGMA journal_mode=WAL')
        con.executescript(SCHEMA)
        if 'queued' not in {r[1] for r in con.execute('PRAGMA table_info(targets)')}:
            con.execute('ALTER TABLE targets ADD COLUMN queued INTEGER NOT NULL DEFAULT 0')
        con.execute('INSERT OR IGNORE INTO meta VALUES(?,?)', ('schema_version', str(SCHEMA_VERSION)))
    con.row_factory = sqlite3.Row
    con.execute('PRAGMA busy_timeout=30000')
    if not readonly:
        con.execute('PRAGMA synchronous=NORMAL')
    return con


@contextlib.contextmanager
def tx(con):
    """Write transaction: takes the write lock up front so check-then-update is atomic."""
    con.execute('BEGIN IMMEDIATE')
    try:
        yield con
    except BaseException:
        con.execute('ROLLBACK')
        raise
    else:
        con.execute('COMMIT')


def split_target(target):
    if not TARGET_RE.fullmatch(target):
        raise ValueError('invalid target: ' + target)
    tu, fn = target.split('/', 1)
    return tu, fn


def _event(con, target, event, **kw):
    row = con.execute('SELECT history_json FROM targets WHERE target=?', (target,)).fetchone()
    hist = json.loads(row['history_json'])
    hist.append({'event': event, 'time': now(), **kw})
    con.execute('UPDATE targets SET history_json=?, updated_at=? WHERE target=?', (json.dumps(hist), now(), target))


def _get(con, target):
    row = con.execute('SELECT * FROM targets WHERE target=?', (target,)).fetchone()
    if row is None:
        raise ValueError('unknown target: ' + target)
    return row


def _owned(con, target, owner, token):
    row = _get(con, target)
    if row['owner'] != owner or row['token'] != token:
        raise ValueError('claim owner/token mismatch')
    return row


def db_path(path):
    """Resolve a queue dir, a legacy queue.json/attempts.jsonl path, or a .db path to matching.db."""
    p = Path(path)
    if p.suffix == '.db':
        return p
    return (p.parent if p.suffix in ('.json', '.jsonl', '.txt') else p) / 'matching.db'  # a bare path is the queue directory


def add(con, targets, status='available'):
    """Seed targets; existing rows are untouched. Returns the newly added ones."""
    added = []
    with tx(con):
        for t in targets:
            tu, fn = split_target(t)
            cur = con.execute('INSERT OR IGNORE INTO targets(target,tu,fn,status,updated_at,queued) VALUES(?,?,?,?,?,1)',
                              (t, tu, fn, status, now()))
            if cur.rowcount:
                added.append(t)
            else:
                con.execute('UPDATE targets SET queued=1 WHERE target=?', (t,))
    return added


def get(con, target):
    return dict(_get(con, target))


def claim(con, owner, targets=None, prefer_tu=None):
    """Atomically claim one available target. Raises ValueError when nothing is claimable."""
    with tx(con):
        rows = con.execute("SELECT target,tu FROM targets WHERE status='available' ORDER BY target").fetchall()
        if targets:
            rows = [r for r in rows if r['target'] in set(targets)]
        if prefer_tu:
            rows.sort(key=lambda r: r['tu'] != prefer_tu)
        if not rows:
            raise ValueError('no available tasks')
        t, token = rows[0]['target'], uuid.uuid4().hex
        con.execute("UPDATE targets SET status='claimed', owner=?, token=?, heartbeat_at=?, phase_json=NULL,"
                    " worker_pid=NULL WHERE target=?", (owner, token, time.time(), t))
        _event(con, t, 'claimed', owner=owner)
        return dict(_get(con, t))


def heartbeat(con, target, owner, token, pid=None):
    with tx(con):
        _owned(con, target, owner, token)
        con.execute('UPDATE targets SET heartbeat_at=?, worker_pid=COALESCE(?,worker_pid) WHERE target=?',
                    (time.time(), pid, target))


def set_phase(con, target, owner, token, phase):
    with tx(con):
        _owned(con, target, owner, token)
        con.execute('UPDATE targets SET phase_json=?, heartbeat_at=?, status=? WHERE target=?',
                    (dumps(phase), time.time(), 'running' if phase else 'claimed', target))


def offer_draft(con, target, diff, draft_text):
    """Keep the lowest compiling diff (strictly lower wins). Caller holds a transaction. True when kept."""
    if diff is None:
        return False
    row = _get(con, target)
    if row['status'] == 'integrated':
        return False  # integrated targets keep no intermediate draft text
    if row['best_diff'] is not None and row['best_diff'] <= diff and row['best_draft_text'] is not None:
        return False
    if draft_text is None and row['best_diff'] is not None and row['best_diff'] <= diff:
        return False
    con.execute('UPDATE targets SET best_diff=?, best_draft_text=?, best_draft_sha=?, updated_at=? WHERE target=?',
                (diff, draft_text, sha(draft_text), now(), target))
    return True


def rescore(con, target, diff, draft_text=None, source=''):
    """R199: replace best_diff (and the draft when given) with a score from the current compiler, even when it is
    higher. offer_draft keeps only strictly lower diffs, so scores measured before a compiler change (the D27
    seeded build) would otherwise stay optimistic. Caller holds a transaction. True when written."""
    if diff is None:
        return False
    row = _get(con, target)
    if row['status'] == 'integrated':
        return False
    text = row['best_draft_text'] if draft_text is None else draft_text
    if text is None:
        return False
    con.execute('UPDATE targets SET best_diff=?, best_draft_text=?, best_draft_sha=?, updated_at=? WHERE target=?',
                (diff, text, sha(text), now(), target))
    _event(con, target, 'rescore', diff=diff, old=row['best_diff'], source=source)
    return True


def replace_failing_draft(con, target, diff, draft_text, failing_text):
    """R197: replace the stored draft with a repaired one when the stored text (`failing_text`) was verified not
    to compile in TU context, so its best_diff (isolated scoring) cannot integrate. Caller holds a transaction."""
    if diff is None or draft_text is None:
        return False
    row = _get(con, target)
    if row['status'] == 'integrated' or row['best_draft_text'] != failing_text:
        return False
    con.execute('UPDATE targets SET best_diff=?, best_draft_text=?, best_draft_sha=?, updated_at=? WHERE target=?',
                (diff, draft_text, sha(draft_text), now(), target))
    return True


def submit(con, target, owner, token, result, draft_text=None, **extra):
    """Worker finished: record result and (if improved) the draft; MATCH/diff -> submitted, else blocked."""
    score = diff_score(result)
    with tx(con):
        _owned(con, target, owner, token)
        kept = offer_draft(con, target, score, draft_text)
        con.execute('UPDATE targets SET status=?, owner=NULL, token=NULL, phase_json=NULL, worker_pid=NULL,'
                    ' extra_json=? WHERE target=?',
                    ('submitted' if score is not None else 'blocked',
                     dumps({**loads(_get(con, target)['extra_json'], {}), 'result': result, **extra}), target))
        _event(con, target, 'submitted' if score is not None else 'blocked', owner=owner, result=result)
    return kept


def integrate(con, target, commit_sha=None):
    with tx(con):
        _get(con, target)
        con.execute("UPDATE targets SET status='integrated', commit_sha=?, owner=NULL, token=NULL, phase_json=NULL,"
                    " worker_pid=NULL, best_draft_text=NULL, integration_failed_json=NULL WHERE target=?",
                    (commit_sha, target))  # intermediate draft text is purged on integration (R145)
        _event(con, target, 'integrated', commit=commit_sha)


def integration_failed(con, target, info):
    with tx(con):
        _get(con, target)
        con.execute('UPDATE targets SET integration_failed_json=? WHERE target=?', (dumps(info), target))
        _event(con, target, 'integration failed', info=info)


def park(con, target, reason, fingerprint=None):
    with tx(con):
        _get(con, target)
        con.execute('UPDATE targets SET parked_reason=?, parked_fp=?, status=CASE WHEN status IN '
                    "('claimed','running') THEN 'available' ELSE status END, owner=NULL, token=NULL WHERE target=?",
                    (reason, fingerprint, target))
        _event(con, target, 'parked', reason=reason)


def unpark(con, target, reason=''):
    """R182: clear a park without touching status/claim (a retry reason earned one more visit)."""
    with tx(con):
        _get(con, target)
        con.execute('UPDATE targets SET parked_reason=NULL, parked_fp=NULL WHERE target=?', (target,))
        _event(con, target, 'unparked', reason=reason)


def reopen(con, target, reason=''):
    """Back to available, keeping the best draft as seed and clearing the park."""
    with tx(con):
        row = _get(con, target)
        if row['status'] == 'integrated':
            raise ValueError('cannot reopen an integrated target; roll back the commit first')
        con.execute("UPDATE targets SET status='available', owner=NULL, token=NULL, phase_json=NULL, worker_pid=NULL,"
                    " parked_reason=NULL, parked_fp=NULL WHERE target=?", (target,))
        _event(con, target, 'reopened', reason=reason)


def recover(con, stale_s=300):
    """Return claims whose heartbeat is older than stale_s to available."""
    cutoff, out = time.time() - stale_s, []
    with tx(con):
        for r in con.execute("SELECT target FROM targets WHERE status IN ('claimed','running')"
                             ' AND COALESCE(heartbeat_at,0)<?', (cutoff,)).fetchall():
            con.execute("UPDATE targets SET status='available', owner=NULL, token=NULL, phase_json=NULL,"
                        ' worker_pid=NULL WHERE target=?', (r['target'],))
            _event(con, r['target'], 'recovered')
            out.append(r['target'])
    return out


def set_tiers(con, target, tiers=None, sent_fps=None):
    with tx(con):
        _get(con, target)
        if tiers is not None:
            con.execute('UPDATE targets SET tiers_json=? WHERE target=?', (dumps(tiers), target))
        if sent_fps is not None:
            con.execute('UPDATE targets SET sent_fps_json=? WHERE target=?', (dumps(sent_fps), target))


def log_attempt(con, **rec):
    aid = rec.pop('attempt_id', None) or uuid.uuid4().hex
    cols = ('run_id', 'session_id', 'kind', 'target', 'owner', 'tier', 'model', 'tokens_in', 'tokens_out',
            'cost_usd', 'wall_s', 'diff_before', 'diff_after', 'outcome', 'limitations', 'created_at')
    known = {c: rec.pop(c, None) for c in cols}
    known['created_at'] = known['created_at'] or rec.pop('time', None) or now()
    rec.pop('time', None)
    with tx(con):
        con.execute(f'INSERT OR IGNORE INTO attempts(attempt_id,{",".join(cols)},extra_json) VALUES(?,{",".join("?" * len(cols))},?)',
                    (aid, *[known[c] if not isinstance(known[c], (dict, list)) else json.dumps(known[c]) for c in cols],
                     dumps(rec) if rec else None))
    return aid


def run_start(con, purpose, owner, pid=None, settings=None, run_id=None):
    rid = run_id or uuid.uuid4().hex[:16]
    with tx(con):
        con.execute("INSERT OR REPLACE INTO runs(run_id,purpose,owner,pid,status,settings_json,started_at)"
                    " VALUES(?,?,?,?,'running',?,?)", (rid, purpose, owner, pid, dumps(settings), now()))
    return rid


def run_finish(con, run_id, status='done', summary=None, stop_reason=None):
    with tx(con):
        con.execute('UPDATE runs SET status=?, summary_json=?, stop_reason=?, finished_at=? WHERE run_id=?',
                    (status, dumps(summary), stop_reason, now(), run_id))


def query(con, max_diff=None, status=None, unparked=False, tu=None, limit=None):
    sql, args = ['SELECT target,tu,fn,status,best_diff,parked_reason,owner,commit_sha FROM targets WHERE 1=1'], []
    if max_diff is not None:
        sql.append('AND best_diff IS NOT NULL AND best_diff<=?')
        args.append(max_diff)
    if status:
        sql.append('AND status=?')
        args.append(status)
    if unparked:
        sql.append('AND parked_reason IS NULL')
    if tu:
        sql.append('AND tu=?')
        args.append(tu)
    sql.append('ORDER BY COALESCE(best_diff,1e9), target')
    if limit:
        sql.append('LIMIT ?')
        args.append(limit)
    return [dict(r) for r in con.execute(' '.join(sql), args)]


def stats(con):
    return {
        'targets': {r[0]: r[1] for r in con.execute('SELECT status,COUNT(*) FROM targets GROUP BY status')},
        'with_draft': con.execute('SELECT COUNT(*) FROM targets WHERE best_draft_text IS NOT NULL').fetchone()[0],
        'attempts': con.execute('SELECT COUNT(*) FROM attempts').fetchone()[0],
        'runs': con.execute('SELECT COUNT(*) FROM runs').fetchone()[0],
    }


# ---------------------------------------------------------------- migration

def _read(path):
    try:
        return Path(path).read_text()
    except (OSError, UnicodeDecodeError, TypeError):
        return None


def _ensure(con, target, status='available'):
    try:
        tu, fn = split_target(target)
    except ValueError:
        return False
    con.execute('INSERT OR IGNORE INTO targets(target,tu,fn,status,updated_at) VALUES(?,?,?,?,?)',
                (target, tu, fn, status, now()))
    return True


def _migrate_queue(con, root, rep):
    path = root / 'try/matching/queue.json'
    if not path.is_file():
        return
    tasks = json.loads(path.read_text()).get('tasks', {})
    core = {'status', 'history', 'owner', 'token', 'heartbeat', 'worker_pid', 'phase', 'commit', 'result'}
    for target, t in tasks.items():
        if not _ensure(con, target, t.get('status', 'available')):
            rep['skipped'] += 1
            continue
        extra = {k: v for k, v in t.items() if k not in core}
        if t.get('result') is not None:
            extra['result'] = t['result']
        if 'heartbeat' in t:
            extra['heartbeat'] = t['heartbeat']
        extra.update({k: v for k, v in loads(_get(con, target)['extra_json'], {}).items()
                      if k.startswith('_') and k != '_null'})
        nulls = [k for k in ('owner', 'token', 'worker_pid', 'commit', 'phase') if k in t and t[k] is None]
        if nulls:
            extra['_null'] = nulls
        hb = t.get('heartbeat')
        try:
            hbt = datetime.fromisoformat(hb).timestamp() if hb else None
        except ValueError:
            hbt = None
        # the queue is the lifecycle authority, except that a source-reconciled integration is never undone
        cur = _get(con, target)
        if cur['status'] == 'integrated' and t.get('status') != 'integrated':
            t = {**t, 'status': 'integrated', 'owner': None, 'token': None, 'worker_pid': None, 'phase': None,
                 'commit': cur['commit_sha'], 'history': json.loads(cur['history_json'])}
        con.execute('UPDATE targets SET status=?, owner=?, token=?, worker_pid=?, heartbeat_at=?, phase_json=?,'
                    ' commit_sha=?, history_json=?, extra_json=?, updated_at=?, queued=1 WHERE target=?',
                    (t.get('status', 'available'), t.get('owner'), t.get('token'), t.get('worker_pid'), hbt,
                     dumps(t.get('phase')), t.get('commit'), json.dumps(t.get('history', [])), dumps(extra), now(), target))
        score = diff_score(t.get('result'))
        draft = None
        with contextlib.suppress(Exception):
            man = json.loads(Path(t['manifest']).read_text())
            draft = _read(man['candidates'][0]['draft_path'])
        if draft is None and (t.get('seed') or {}).get('draft'):
            draft = _read(t['seed']['draft'])
        if score is None and t.get('seed') and t['seed'].get('score') is not None:
            score = t['seed']['score']
        offer_draft(con, target, score, draft)
        rep['queue'] += 1


def _migrate_attempts(con, root, rep):
    path = root / 'try/matching/attempts.jsonl'
    if not path.is_file():
        return
    with path.open() as f:
        for i, line in enumerate(f):
            try:
                rec = json.loads(line)
            except ValueError:
                rep['skipped'] += 1
                continue
            # deterministic id => re-running migrate never duplicates
            aid = hashlib.sha1(line.encode()).hexdigest()[:20]
            before = con.total_changes
            log_attempt_raw(con, aid, rec)
            rep['attempts'] += con.total_changes - before > 0


def log_attempt_raw(con, aid, rec):
    cols = ('run_id', 'session_id', 'kind', 'target', 'owner', 'tier', 'model', 'tokens_in', 'tokens_out',
            'cost_usd', 'wall_s', 'diff_before', 'diff_after', 'outcome', 'limitations')
    keys = sorted(k for k in rec if k not in ('attempt_id', 'time', 'session', 'session_id', 'created_at'))
    sess = rec.pop('session', None) or rec.pop('session_id', None)
    known = {c: rec.pop(c, None) for c in cols}
    known['session_id'] = known['session_id'] or sess
    for c in cols:
        if isinstance(known[c], (dict, list)):
            rec[c], known[c] = known[c], None
    created = rec.pop('time', None) or rec.pop('created_at', None)
    rec['_keys'] = keys
    con.execute(f'INSERT OR IGNORE INTO attempts(attempt_id,{",".join(cols)},created_at,extra_json) VALUES(?,{",".join("?" * len(cols))},?,?)',
                (aid, *[known[c] for c in cols], created, dumps(rec)))


def _migrate_ladder(con, root, rep):
    for path in sorted((root / 'try/ladder').rglob('state.json')):
        with contextlib.suppress(OSError, ValueError):
            state = json.loads(path.read_text())
            for target, st in state.items():
                if not _ensure(con, target):
                    rep['skipped'] += 1
                    continue
                tiers = st.get('tiers') or {}
                cur = loads(_get(con, target)['tiers_json'], {})
                for name, tier in tiers.items():  # merge per tier; keep the better score
                    old = cur.get(name)
                    if old is None or (tier.get('score') is not None and
                                       (old.get('score') is None or tier['score'] < old['score'])):
                        cur[name] = dict(tier)
                sent = sorted(set(loads(_get(con, target)['sent_fps_json'], [])) | set(map(str, st.get('sent', []))))
                ex = loads(_get(con, target)['extra_json'], {})
                ex['_ladder'] = {k: v for k, v in st.items() if k not in ('tiers', 'sent', 'target')}
                con.execute('UPDATE targets SET tiers_json=?, sent_fps_json=?, extra_json=? WHERE target=?',
                            (dumps(cur), dumps(sent), dumps(ex), target))
                scores = [t.get('score') for t in tiers.values() if isinstance(t.get('score'), int)]
                best_txt = _read(st.get('best'))
                score = st.get('best_score')
                if score is None and scores:
                    score = min(scores)
                offer_draft(con, target, score, best_txt)
                rep['ladder'] += 1


def _migrate_automatch(con, root, rep):
    res = root / 'try/am/results.txt'
    if not res.is_file():
        return
    best, latest = {}, {}
    for line in res.read_text().splitlines():
        p = line.split()
        if len(p) < 3:
            continue
        fn, tu, result = p[0], p[1], p[2]
        key = f'{tu}/{fn}'
        latest[key] = {'result': result, 'n': p[3] if len(p) > 3 else None}
        score = diff_score(result)
        if score is not None and (key not in best or score < best[key]):
            best[key] = score
    for target, rec in latest.items():
        if not _ensure(con, target):
            continue
        ex = loads(_get(con, target)['extra_json'], {})
        ex['_am'] = rec
        con.execute('UPDATE targets SET extra_json=? WHERE target=?', (dumps(ex), target))
        score = best.get(target)
        draft = _read(root / 'try/am' / (target.split('/', 1)[1] + '.c')) if score is not None else None
        if offer_draft(con, target, score, draft):
            rep['automatch'] += 1


def _migrate_dashboard_runs(con, root, rep):
    for path in sorted((root / 'try/dashboard-local').glob('*/run.json')):
        with contextlib.suppress(OSError, ValueError):
            d = json.loads(path.read_text())
            rid = d.get('run_id') or d.get('id') or path.parent.name
            con.execute('INSERT OR IGNORE INTO runs(run_id,purpose,owner,pid,status,settings_json,summary_json,'
                        'started_at,finished_at,stop_reason) VALUES(?,?,?,?,?,?,?,?,?,?)',
                        (rid, d.get('purpose') or 'dashboard-local', d.get('owner'), d.get('pid'),
                         d.get('status'), dumps(d.get('settings')), dumps(d.get('summary')),
                         d.get('started_at') or d.get('started'), d.get('finished_at') or d.get('finished'),
                         d.get('stop_reason')))
            rep['runs'] += 1


def reconcile_integrated(con, root, rep):
    """Mark targets integrated when src/<tu>.c now defines fn in C (no INCLUDE_ASM line for it)."""
    cache = {}
    for r in con.execute("SELECT target,tu,fn,status FROM targets WHERE status!='integrated'").fetchall():
        if r['tu'] not in cache:
            text = _read(root / 'src' / (r['tu'] + '.c'))
            cache[r['tu']] = None if text is None else (
                text, set(re.findall(r'INCLUDE_ASM\([^)]*?,\s*(\w+)\s*\)', text)))
        if cache[r['tu']] is None:
            continue
        text, asm = cache[r['tu']]
        if r['fn'] not in asm and re.search(r'\b' + re.escape(r['fn']) + r'\s*\(', text):
            if r['status'] != 'excluded':
                integrate(con, r['target'], loads(_get(con, r['target'])['extra_json'], {}).get('commit'))
                rep['reconciled'] += 1


def migrate(db=None, root=ROOT, reconcile=True, force=False, cutover=False):
    root = Path(root)
    con = connect(db)
    if not force and con.execute("SELECT 1 FROM meta WHERE key='cutover'").fetchone():
        con.close()
        raise ValueError('matching.db is the live store (cutover done); re-importing legacy files would overwrite '
                         'newer state. Pass --force only to rebuild from legacy files.')
    rep = dict(queue=0, attempts=0, ladder=0, automatch=0, runs=0, reconciled=0, skipped=0)
    with tx(con):
        _migrate_queue(con, root, rep)
        _migrate_ladder(con, root, rep)
        _migrate_automatch(con, root, rep)
        _migrate_dashboard_runs(con, root, rep)
    with tx(con):
        _migrate_attempts(con, root, rep)
    if reconcile:
        reconcile_integrated(con, root, rep)
    con.execute("INSERT OR REPLACE INTO meta VALUES('migrated_at', ?)", (now(),))
    if cutover:
        con.execute("INSERT OR REPLACE INTO meta VALUES('cutover', ?)", (now(),))
    rep['stats'] = stats(con)
    con.close()
    return rep


# ---------------------------------------------------------------- tool-facing views (R144)
# The CLI tools keep their data shapes; these functions translate between those shapes and rows.

TASK_COLS = {'status', 'owner', 'token', 'worker_pid', 'phase', 'commit', 'history'}


def _iso_ts(iso):
    try:
        return datetime.fromisoformat(iso).timestamp() if iso else None
    except ValueError:
        return None


def task_from_row(r):
    t = {k: v for k, v in loads(r['extra_json'], {}).items() if not k.startswith('_')}
    t['status'] = r['status']
    t['history'] = json.loads(r['history_json'])
    for key, col in (('owner', 'owner'), ('token', 'token'), ('worker_pid', 'worker_pid'), ('commit', 'commit_sha')):
        if r[col] is not None:
            t[key] = r[col]
    if r['phase_json'] is not None:
        t['phase'] = json.loads(r['phase_json'])
    for k in loads(r['extra_json'], {}).get('_null', []):  # keys that were present with value None
        t.setdefault(k, None)
    return t


def load_tasks(con):
    return {r['target']: task_from_row(r) for r in
            con.execute('SELECT * FROM targets WHERE queued=1 ORDER BY target')}


def save_tasks(con, tasks, before):
    """Write back only the tasks whose JSON changed since `before` (target -> canonical JSON)."""
    for target, task in tasks.items():
        blob = json.dumps(task, sort_keys=True)
        if before.get(target) == blob:
            continue
        tu, fn = split_target(target)
        old = con.execute('SELECT extra_json FROM targets WHERE target=?', (target,)).fetchone()
        keep = {k: v for k, v in loads(old['extra_json'] if old else None, {}).items()
                if k.startswith('_') and k != '_null'}
        extra = {k: v for k, v in task.items() if k not in TASK_COLS}
        extra.update(keep)
        nulls = [k for k in ('owner', 'token', 'worker_pid', 'commit', 'phase') if k in task and task[k] is None]
        if nulls:
            extra['_null'] = nulls
        if old is None:
            con.execute('INSERT INTO targets(target,tu,fn,status,updated_at) VALUES(?,?,?,?,?)',
                        (target, tu, fn, task.get('status', 'available'), now()))
        con.execute('UPDATE targets SET status=?, owner=?, token=?, worker_pid=?, heartbeat_at=?, phase_json=?,'
                    ' commit_sha=?, history_json=?, extra_json=?, updated_at=?, queued=1 WHERE target=?',
                    (task.get('status', 'available'), task.get('owner'), task.get('token'), task.get('worker_pid'),
                     _iso_ts(task.get('heartbeat')), dumps(task.get('phase')), task.get('commit'),
                     json.dumps(task.get('history', [])), dumps(extra), now(), target))
        score = diff_score(task.get('result'))
        if score is None and (task.get('seed') or {}).get('score') is not None:
            score = task['seed']['score']
        if task.get('status') == 'integrated':
            con.execute('UPDATE targets SET best_draft_text=NULL WHERE target=?', (target,))
            if task.get('draft_sha256'):
                con.execute('DELETE FROM drafts WHERE sha=?', (task['draft_sha256'],))
        elif task.get('draft_sha256') and task.get('manifest'):
            with contextlib.suppress(Exception):  # the submission's exact draft outlives its work directory
                text = _read(json.loads(Path(task['manifest']).read_text())['candidates'][0]['draft_path'])
                if text is not None and sha(text) == task['draft_sha256']:
                    con.execute('INSERT OR IGNORE INTO drafts VALUES(?,?,?)', (task['draft_sha256'], text, now()))
        if task.get('status') == 'integrated':
            pass
        elif score is not None:
            draft = None
            with contextlib.suppress(Exception):
                draft = _read(json.loads(Path(task['manifest']).read_text())['candidates'][0]['draft_path'])
            offer_draft(con, target, score, draft)
    for target in set(before) - set(tasks):
        con.execute('UPDATE targets SET queued=0 WHERE target=?', (target,))


def draft_cache(path):
    return db_path(path).parent.parent / 'cache/drafts'


def materialize(path, digest):
    """Write drafts[digest] to try/cache/drafts/<sha>.c (a regenerable cache) and return the file, or None."""
    out = draft_cache(path) / (digest + '.c')
    if out.is_file():
        return out
    p = db_path(path)
    if not p.is_file():
        return None
    con = connect(p, readonly=True)
    try:
        row = con.execute('SELECT text FROM drafts WHERE sha=?', (digest,)).fetchone()
    finally:
        con.close()
    if row is None:
        return None
    out.parent.mkdir(parents=True, exist_ok=True)
    tmp = out.with_suffix('.tmp%d' % os.getpid())
    tmp.write_text(row['text'])
    os.replace(tmp, out)
    return out


def task_draft(path, task):
    """The submitted draft of a queue task as a readable file: the manifest's while it exists, else the store's."""
    with contextlib.suppress(Exception):
        draft = Path(json.loads(Path(task['manifest']).read_text())['candidates'][0]['draft_path'])
        if draft.is_file():
            return draft
    return materialize(path, task['draft_sha256']) if task.get('draft_sha256') else None


def put_draft_text(path, text):
    """Store a draft by content hash; returns the hash."""
    con = connect(db_path(path))
    try:
        with tx(con):
            con.execute('INSERT OR IGNORE INTO drafts VALUES(?,?,?)', (sha(text), text, now()))
    finally:
        con.close()
    return sha(text)


def promote_file(path, file):
    """Keep an improved draft: store its text in matching.db and return the stable cache file path."""
    digest = put_draft_text(path, Path(file).read_text())
    return str(materialize(path, digest))


def backfill_drafts(path):
    """Before deleting legacy attempt directories: copy every referenced draft into the store and
    repoint retry seeds at the content-addressed cache. Returns counts."""
    n = dict(submitted=0, seeds=0)
    con = connect(db_path(path))
    try:
        with tx(con):
            for r in con.execute('SELECT target,extra_json FROM targets WHERE queued=1'):
                ex = loads(r['extra_json'], {})
                if ex.get('draft_sha256') and ex.get('manifest'):
                    with contextlib.suppress(Exception):
                        text = _read(json.loads(Path(ex['manifest']).read_text())['candidates'][0]['draft_path'])
                        if text is not None and sha(text) == ex['draft_sha256']:
                            con.execute('INSERT OR IGNORE INTO drafts VALUES(?,?,?)', (ex['draft_sha256'], text, now()))
                            n['submitted'] += 1
    finally:
        con.close()
    cache = str(draft_cache(path))
    todo = {t: v['seed']['draft'] for t, v in read_tasks(path).items()
            if isinstance(v.get('seed'), dict) and v['seed'].get('draft') and Path(v['seed']['draft']).is_file()
            and not str(v['seed']['draft']).startswith(cache)}
    digests = {t: put_draft_text(path, Path(f).read_text()) for t, f in todo.items()}  # own connections, before the state tx
    for digest in set(digests.values()):
        materialize(path, digest)
    with tasks_state(path) as data:
        for target, digest in digests.items():
            data['tasks'][target]['seed']['draft'] = str(draft_cache(path) / (digest + '.c'))
            n['seeds'] += 1
    # ladder records: best/tier drafts that live in scratch directories move to the stable cache
    stable = (str(draft_cache(path)), str(db_path(path).parent.parent / 'am'))
    recs = ladder_load(path)
    changed = {}
    for target, rec in recs.items():
        def move(value):
            if value and Path(value).is_file() and not str(value).startswith(stable):
                n['ladder'] = n.get('ladder', 0) + 1
                return promote_file(path, value)
            return value
        new_best = move(rec.get('best'))
        tiers = {k: dict(t, draft=move(t.get('draft'))) if t.get('draft') else t for k, t in rec.get('tiers', {}).items()}
        if new_best != rec.get('best') or tiers != rec.get('tiers'):
            changed[target] = dict(rec, best=new_best, tiers=tiers)
    if changed:
        ladder_save(path, changed)
    return n


@contextlib.contextmanager
def tasks_state(path):
    """Replacement for the queue.json read-modify-write: yields {'version':1,'tasks':{...}} atomically."""
    con = connect(db_path(path))
    try:
        with tx(con):
            data = {'version': 1, 'tasks': load_tasks(con)}
            before = {t: json.dumps(v, sort_keys=True) for t, v in data['tasks'].items()}
            yield data
            save_tasks(con, data['tasks'], before)
    finally:
        con.close()


def read_tasks(path):
    """Read-only task dict. Before the first migrate (no database) falls back to a legacy queue.json."""
    p = db_path(path)
    if not p.is_file():
        legacy = p.parent / 'queue.json'
        return json.loads(legacy.read_text()).get('tasks', {}) if legacy.is_file() else {}
    con = connect(p, readonly=True)
    try:
        return load_tasks(con)
    finally:
        con.close()


ATTEMPT_COLS = ('run_id', 'session_id', 'kind', 'target', 'owner', 'tier', 'model', 'tokens_in', 'tokens_out',
                'cost_usd', 'wall_s', 'diff_before', 'diff_after', 'outcome', 'limitations')


def append_attempt(path, row):
    """Store one attempts.jsonl-shaped row."""
    row = dict(row)
    keys = sorted(k for k in row if k not in ('attempt_id', 'time', 'session', 'session_id'))
    aid = row.pop('attempt_id', None) or uuid.uuid4().hex
    row['session_id'] = row.pop('session', None) or row.pop('session_id', None)
    rec = {c: row.pop(c, None) for c in ATTEMPT_COLS}
    for c in ATTEMPT_COLS:  # non-scalar values keep their exact shape in extra_json
        if isinstance(rec[c], (dict, list)):
            row[c], rec[c] = rec[c], None
    rec['created_at'] = row.pop('time', None) or now()
    con = connect(db_path(path))
    try:
        with tx(con):
            cols = ATTEMPT_COLS + ('created_at',)
            con.execute(f'INSERT OR REPLACE INTO attempts(attempt_id,{",".join(cols)},extra_json)'
                        f' VALUES(?,{",".join("?" * len(cols))},?)',
                        (aid, *[rec[c] for c in cols], dumps({**row, '_keys': keys})))
    finally:
        con.close()


def iter_attempts(path):
    """Yield attempts.jsonl-shaped dicts in insertion order (empty when no database)."""
    for _rowid, row in attempts_since(path, 0):
        yield row


def attempts_since(path, rowid):
    """Yield (rowid, row) for attempts newer than `rowid` (dashboards poll incrementally)."""
    p = db_path(path)
    if not p.is_file():
        legacy = p.parent / 'attempts.jsonl'
        if legacy.is_file():
            for line in legacy.read_text().splitlines():
                with contextlib.suppress(ValueError):
                    yield 0, json.loads(line)
        return
    con = connect(p, readonly=True)
    try:
        for r in con.execute('SELECT rowid,* FROM attempts WHERE rowid>? ORDER BY rowid', (rowid,)):
            extra = loads(r['extra_json'], {})
            keys = extra.pop('_keys', None)
            row = {c: r[c] for c in ATTEMPT_COLS if c != 'session_id' and
                   (c in keys if keys is not None else r[c] is not None)}
            row.update(extra)
            row.update(attempt_id=r['attempt_id'], time=r['created_at'], session=r['session_id'])
            yield r['rowid'], row
    finally:
        con.close()


def ladder_load(path, targets=None):
    """Ladder records (the former state.json dict) for every target that has one."""
    p = db_path(path)
    if not p.is_file():
        return {}
    con = connect(p, readonly=True)
    try:
        out = {}
        for r in con.execute("SELECT target,tiers_json,sent_fps_json,extra_json FROM targets"
                             " WHERE tiers_json IS NOT NULL OR extra_json LIKE '%\"_ladder\"%'"):
            if targets is not None and r['target'] not in targets:
                continue
            ex = loads(r['extra_json'], {}).get('_ladder', {})
            out[r['target']] = {'target': r['target'], 'best': ex.get('best'), 'best_score': ex.get('best_score'),
                                'tiers': loads(r['tiers_json'], {}), 'sent': loads(r['sent_fps_json'], []),
                                'gate': ex.get('gate'), 'done': ex.get('done', False), 'current': ex.get('current'),
                                **{k: v for k, v in ex.items() if k not in
                                   ('best', 'best_score', 'gate', 'done', 'current')}}
        return out
    finally:
        con.close()


def ladder_recent(path, limit=200):
    """Targets with ladder records, most recently updated first."""
    p = db_path(path)
    if not p.is_file():
        return []
    con = connect(p, readonly=True)
    try:
        return [r[0] for r in con.execute('SELECT target FROM targets WHERE tiers_json IS NOT NULL'
                                          ' ORDER BY updated_at DESC, target LIMIT ?', (limit,))]
    finally:
        con.close()


def ladder_save(path, records):
    """Persist ladder records; best_score also feeds best_diff (lowest wins)."""
    con = connect(db_path(path))
    try:
        with tx(con):
            for target, rec in records.items():
                if not _ensure(con, target):
                    continue
                ex = loads(_get(con, target)['extra_json'], {})
                ex['_ladder'] = {k: v for k, v in rec.items() if k not in ('tiers', 'sent', 'target')}
                con.execute('UPDATE targets SET tiers_json=?, sent_fps_json=?, extra_json=?, updated_at=? WHERE target=?',
                            (dumps(rec.get('tiers', {})), dumps(rec.get('sent', [])), dumps(ex), now(), target))
                score = rec.get('best_score')
                if score is None:
                    scores = [t.get('score') for t in rec.get('tiers', {}).values() if isinstance(t.get('score'), int)]
                    score = min(scores) if scores else None
                offer_draft(con, target, score, _read(rec.get('best')) if rec.get('best') else None)
                integ = rec.get('integrated')
                if isinstance(integ, dict) and _get(con, target)['status'] != 'integrated':
                    con.execute("UPDATE targets SET status='integrated', commit_sha=?, owner=NULL, token=NULL,"
                                " phase_json=NULL, worker_pid=NULL, best_draft_text=NULL WHERE target=?",
                                (integ.get('commit'), target))
                    _event(con, target, 'integrated', commit=integ.get('commit'))
    finally:
        con.close()


def am_rows(path):
    """Latest automatch result per target as results.txt-shaped rows [fn, tu, result, n]."""
    p = db_path(path)
    if not p.is_file():
        return []
    con = connect(p, readonly=True)
    try:
        rows = []
        for r in con.execute("SELECT tu,fn,extra_json FROM targets WHERE extra_json LIKE '%\"_am\"%' ORDER BY rowid"):
            am = loads(r['extra_json'], {}).get('_am')
            if am:
                rows.append([r['fn'], r['tu'], am['result']] + ([am['n']] if am.get('n') is not None else []))
        return rows
    finally:
        con.close()


def runs_upsert(path, run_id, **cols):
    """Create/update a `runs` row (purpose, owner, pid, status, settings, summary, started_at, finished_at, stop_reason)."""
    con = connect(db_path(path))
    try:
        with tx(con):
            con.execute('INSERT OR IGNORE INTO runs(run_id,started_at) VALUES(?,?)', (run_id, now()))
            for key, value in cols.items():
                if key in ('settings', 'summary'):
                    key, value = key + '_json', dumps(value)
                if key not in ('purpose', 'owner', 'pid', 'status', 'settings_json', 'summary_json', 'started_at',
                               'finished_at', 'stop_reason'):
                    raise ValueError('unknown runs column: ' + key)
                con.execute(f'UPDATE runs SET {key}=? WHERE run_id=?', (value, run_id))
    finally:
        con.close()


def runs_list(path, purpose=None, limit=20, status=None):
    """Newest-first run rows as dicts with settings/summary parsed (empty when no database)."""
    p = db_path(path)
    if not p.is_file():
        return []
    con = connect(p, readonly=True)
    try:
        sql, args = 'SELECT rowid,* FROM runs WHERE 1=1', []
        if purpose:
            sql += ' AND purpose=?'; args.append(purpose)
        if status:
            sql += ' AND status=?'; args.append(status)
        out = []
        for r in con.execute(sql + ' ORDER BY rowid DESC LIMIT ?', (*args, limit)):
            d = dict(r)
            d['settings'] = loads(d.pop('settings_json'), {})
            d['summary'] = loads(d.pop('summary_json'), None)
            out.append(d)
        return out
    finally:
        con.close()


def ladder_clear_current(path):
    """Drop `current` step markers left by a ladder run that was killed; call at ladder start and end."""
    p = db_path(path)
    if not p.is_file():
        return
    con = connect(p)
    try:
        with tx(con):
            con.execute("UPDATE targets SET extra_json=json_set(extra_json,'$._ladder.current',json('null'))"
                        " WHERE json_extract(extra_json,'$._ladder.current') IS NOT NULL")
    finally:
        con.close()


def run_get(path, run_id):
    """One `runs` row as a dict with settings/summary parsed, or None."""
    p = db_path(path)
    if not p.is_file():
        return None
    con = connect(p, readonly=True)
    try:
        r = con.execute('SELECT rowid,* FROM runs WHERE run_id=?', (run_id,)).fetchone()
        if r is None:
            return None
        d = dict(r)
        d['settings'] = loads(d.pop('settings_json'), {})
        d['summary'] = loads(d.pop('summary_json'), None)
        return d
    finally:
        con.close()


def meta_set(path, key, value):
    con = connect(db_path(path))
    try:
        with tx(con):
            con.execute('INSERT OR REPLACE INTO meta VALUES(?,?)', (key, value))
    finally:
        con.close()


def meta_get(path, key, default=None):
    p = db_path(path)
    if not p.is_file():
        return default
    con = connect(p, readonly=True)
    try:
        row = con.execute('SELECT value FROM meta WHERE key=?', (key,)).fetchone()
        return row[0] if row else default
    finally:
        con.close()


PIPELINE_STATES = ('open', 'all', 'candidate', 'parked', 'available', 'claimed', 'running', 'submitted', 'blocked',
                   'rejected', 'integrated', 'excluded')


def pipeline_rows(path, q='', status='open', tu='', sort='active', limit=None):
    """Targets for the pipeline grid: every queued function plus any with ladder tiers. Filters run in SQL.
    Returns (total_matching, counts_by_state, rows) where rows carry the ladder record parts and queue fields."""
    p = db_path(path)
    if not p.is_file():
        return 0, {}, []
    con = connect(p, readonly=True)
    try:
        base = '(queued=1 OR tiers_json IS NOT NULL)'
        counts = {r[0]: r[1] for r in con.execute(f'SELECT status,COUNT(*) FROM targets WHERE {base} GROUP BY status')}
        where, args = [base], []
        if status == 'open':
            where.append("status NOT IN ('integrated','excluded')")
        elif status == 'candidate':
            where.append("best_diff=0 AND status!='integrated'")
        elif status == 'parked':
            where.append('parked_reason IS NOT NULL')
        elif status not in ('all', ''):
            where.append('status=?'); args.append(status)
        if tu:
            where.append('tu=?'); args.append(tu)
        if q:
            where.append("(target LIKE ? ESCAPE '\\' OR COALESCE(owner,'') LIKE ? ESCAPE '\\')")
            like = '%' + q.replace('\\', '\\\\').replace('%', '\\%').replace('_', '\\_') + '%'
            args += [like, like]
        w = ' AND '.join(where)
        total = con.execute(f'SELECT COUNT(*) FROM targets WHERE {w}', args).fetchone()[0]
        order = {'name': 'target',
                 'near': 'CASE WHEN best_diff>0 THEN 0 ELSE 1 END, best_diff, target'}.get(
            sort, "CASE WHEN status IN ('claimed','running') OR json_extract(extra_json,'$._ladder.current') IS NOT NULL THEN 0 WHEN best_diff=0 AND status!='integrated' THEN 1"
                  " WHEN best_diff>0 THEN 2 ELSE 3 END, COALESCE(best_diff,1e9), target")
        sql = f'SELECT target,tu,fn,status,owner,heartbeat_at,best_diff,parked_reason,tiers_json,extra_json,' \
              f'integration_failed_json,commit_sha FROM targets WHERE {w} ORDER BY {order}'
        if limit:
            sql += f' LIMIT {int(limit)}'
        return total, counts, [dict(r) for r in con.execute(sql, args)]
    finally:
        con.close()


ATTEMPT_STAGE = {'tier0': 't0', 'twin-repair': 't1', 'cpu-repair': 't2', 'permuter': 't3'}


def attempt_stages(path, targets):
    """{target: {stage: lowest diff_after}} from the attempts table, for targets without a ladder record.
    Model calls (kind 'call') count as t4."""
    p = db_path(path)
    out = {}
    if not p.is_file() or not targets:
        return out
    con = connect(p, readonly=True)
    try:
        targets = list(targets)
        for i in range(0, len(targets), 500):
            chunk = targets[i:i + 500]
            marks = ','.join('?' * len(chunk))
            for r in con.execute(f"SELECT target,kind,tier,diff_after FROM attempts WHERE target IN ({marks})"
                                 f" AND kind IN ('cpu','call')", chunk):
                stage = 't4' if r['kind'] == 'call' else ATTEMPT_STAGE.get(r['tier'])
                if not stage:
                    continue
                d = r['diff_after']
                score = 0 if d in (0, 'MATCH') else int(str(d)[5:]) if str(d).startswith('diff=') and str(d)[5:].isdigit() \
                    else d if isinstance(d, int) else None
                cur = out.setdefault(r['target'], {})
                if stage not in cur or (score is not None and (cur[stage] is None or score < cur[stage])):
                    cur[stage] = score
        return out
    finally:
        con.close()


def compile_blocked(path):
    """Queued targets with no compiling draft: a blocked task or an automatch 'compile'/'m2c' result."""
    p = db_path(path)
    if not p.is_file():
        return []
    con = connect(p, readonly=True)
    try:
        return [r[0] for r in con.execute(
            "SELECT target FROM targets WHERE status!='integrated' AND status!='excluded' AND parked_reason IS NULL AND best_diff IS NULL"
            " AND (status='blocked' OR extra_json LIKE '%\"result\": \"compile\"%' OR extra_json LIKE '%\"result\": \"m2c\"%')"
            " ORDER BY target")]
    finally:
        con.close()


def am_clear(path, targets):
    con = connect(db_path(path))
    try:
        with tx(con):
            for target in targets:
                row = con.execute('SELECT extra_json FROM targets WHERE target=?', (target,)).fetchone()
                if row:
                    ex = loads(row['extra_json'], {})
                    if ex.pop('_am', None) is not None:
                        con.execute('UPDATE targets SET extra_json=? WHERE target=?', (dumps(ex), target))
    finally:
        con.close()


def am_set(path, rows):
    """Record automatch rows [(fn, tu, result[, n])]; also keeps best_diff/best draft in step."""
    con = connect(db_path(path))
    try:
        with tx(con):
            for row in rows:
                fn, tu, result = row[0], row[1], row[2]
                target = f'{tu}/{fn}'
                if not _ensure(con, target):
                    continue
                ex = loads(_get(con, target)['extra_json'], {})
                ex['_am'] = {'result': result, 'n': row[3] if len(row) > 3 else None}
                con.execute('UPDATE targets SET extra_json=?, updated_at=? WHERE target=?', (dumps(ex), now(), target))
                score = diff_score(result)
                if score is not None:
                    offer_draft(con, target, score, _read(ROOT / 'try/am' / (fn + '.c')))
    finally:
        con.close()



def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--db', default=str(DEFAULT_DB))
    sub = ap.add_subparsers(dest='cmd', required=True)
    m = sub.add_parser('migrate')
    m.add_argument('--no-reconcile', action='store_true')
    m.add_argument('--force', action='store_true')
    m.add_argument('--cutover', action='store_true', help='mark matching.db as the live store (later migrates need --force)')
    sub.add_parser('stats')
    q = sub.add_parser('query')
    q.add_argument('--max-diff', type=int)
    q.add_argument('--status')
    q.add_argument('--unparked', action='store_true')
    q.add_argument('--tu')
    q.add_argument('--limit', type=int)
    q.add_argument('--json', action='store_true')
    a = ap.parse_args()
    if a.cmd == 'migrate':
        print(json.dumps(migrate(a.db, ROOT, not a.no_reconcile, a.force, a.cutover), indent=2))
    elif a.cmd == 'stats':
        print(json.dumps(stats(connect(a.db, readonly=True)), indent=2))
    else:
        rows = query(connect(a.db, readonly=True), a.max_diff, a.status, a.unparked, a.tu, a.limit)
        if a.json:
            print(json.dumps(rows))
        else:
            for r in rows:
                print(r['target'], r['status'], r['best_diff'], r['parked_reason'] or '')


if __name__ == '__main__':
    sys.exit(main())
