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
  updated_at TEXT NOT NULL, extra_json TEXT);
CREATE INDEX IF NOT EXISTS targets_status ON targets(status, best_diff);
CREATE INDEX IF NOT EXISTS targets_tu ON targets(tu);
CREATE TABLE IF NOT EXISTS attempts(
  attempt_id TEXT PRIMARY KEY, run_id TEXT, session_id TEXT, kind TEXT, target TEXT, owner TEXT,
  tier TEXT, model TEXT, tokens_in INTEGER, tokens_out INTEGER, cost_usd REAL, wall_s REAL,
  diff_before TEXT, diff_after TEXT, outcome TEXT, limitations TEXT, created_at TEXT, extra_json TEXT);
CREATE INDEX IF NOT EXISTS attempts_target ON attempts(target);
CREATE INDEX IF NOT EXISTS attempts_run ON attempts(run_id);
CREATE TABLE IF NOT EXISTS runs(
  run_id TEXT PRIMARY KEY, purpose TEXT, owner TEXT, pid INTEGER, status TEXT,
  settings_json TEXT, summary_json TEXT, started_at TEXT, finished_at TEXT, stop_reason TEXT);
CREATE TABLE IF NOT EXISTS meta(key TEXT PRIMARY KEY, value TEXT);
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


def add(con, targets, status='available'):
    """Seed targets; existing rows are untouched. Returns the newly added ones."""
    added = []
    with tx(con):
        for t in targets:
            tu, fn = split_target(t)
            cur = con.execute('INSERT OR IGNORE INTO targets(target,tu,fn,status,updated_at) VALUES(?,?,?,?,?)',
                              (t, tu, fn, status, now()))
            if cur.rowcount:
                added.append(t)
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
    core = {'status', 'history', 'created', 'owner', 'token', 'heartbeat', 'worker_pid', 'phase', 'commit', 'result'}
    for target, t in tasks.items():
        if not _ensure(con, target, t.get('status', 'available')):
            rep['skipped'] += 1
            continue
        extra = {k: v for k, v in t.items() if k not in core}
        if t.get('result') is not None:
            extra['result'] = t['result']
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
                    ' commit_sha=?, history_json=?, extra_json=?, updated_at=? WHERE target=?',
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
            rec = {k: (json.dumps(v) if isinstance(v, (dict, list)) else v) for k, v in rec.items()}
            before = con.total_changes
            log_attempt_raw(con, aid, rec)
            rep['attempts'] += con.total_changes - before > 0


def log_attempt_raw(con, aid, rec):
    cols = ('run_id', 'session_id', 'kind', 'target', 'owner', 'tier', 'model', 'tokens_in', 'tokens_out',
            'cost_usd', 'wall_s', 'diff_before', 'diff_after', 'outcome', 'limitations')
    known = {c: rec.pop(c, None) for c in cols}
    created = rec.pop('time', None) or rec.pop('created_at', None)
    con.execute(f'INSERT OR IGNORE INTO attempts(attempt_id,{",".join(cols)},created_at,extra_json) VALUES(?,{",".join("?" * len(cols))},?,?)',
                (aid, *[known[c] for c in cols], created, dumps(rec) if rec else None))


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
                        cur[name] = {k: v for k, v in tier.items() if k != 'draft'}
                sent = sorted(set(loads(_get(con, target)['sent_fps_json'], [])) | set(map(str, st.get('sent', []))))
                con.execute('UPDATE targets SET tiers_json=?, sent_fps_json=?, extra_json=? WHERE target=?',
                            (dumps(cur), dumps(sent),
                             dumps({**loads(_get(con, target)['extra_json'], {}),
                                    **({'gate': st['gate']} if st.get('gate') else {}),
                                    **({'ladder_done': True} if st.get('done') else {})}), target))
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
    best = {}
    for line in res.read_text().splitlines():
        p = line.split()
        if len(p) < 3:
            continue
        fn, tu, result = p[0], p[1], p[2]
        score = diff_score(result)
        if score is None:
            continue
        key = f'{tu}/{fn}'
        if key not in best or score < best[key]:
            best[key] = score
    for target, score in best.items():
        if not _ensure(con, target):
            continue
        fn = target.split('/', 1)[1]
        draft = _read(root / 'try/am' / (fn + '.c'))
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


def migrate(db=None, root=ROOT, reconcile=True):
    root = Path(root)
    con = connect(db)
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
    rep['stats'] = stats(con)
    con.close()
    return rep


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--db', default=str(DEFAULT_DB))
    sub = ap.add_subparsers(dest='cmd', required=True)
    m = sub.add_parser('migrate')
    m.add_argument('--no-reconcile', action='store_true')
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
        print(json.dumps(migrate(a.db, ROOT, not a.no_reconcile), indent=2))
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
