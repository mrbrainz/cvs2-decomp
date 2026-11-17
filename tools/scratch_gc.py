#!/usr/bin/env python3
"""Preview-first scratch collection. Apply only a plan explicitly approved by the user."""
import argparse
import hashlib
import xplat
import json
import os
import re
import shutil
from pathlib import Path
import time

import scratch_inventory as inv
import scratch_runs as runs


def safe_path(root, rel):
    rel = Path(rel)
    if rel.is_absolute() or '..' in rel.parts or not rel.parts:
        raise ValueError('unsafe relative path')
    path = root / rel
    if any(p.is_symlink() for p in [path, *path.parents] if p == root or p.is_relative_to(root)):
        raise ValueError('symlink in candidate path')
    if not path.resolve().is_relative_to(root.resolve()):
        raise ValueError('candidate escapes root')
    return path


def identity(row):
    return {k:row[k] for k in ('path','kind','dev','ino','mtime_ns','size')}


def eligible(report, min_age_days=1):
    """Only old empty daemon dirs or explicitly declared, finished-run cache files."""
    root = Path(report['root'])
    live = report['liveness']
    if not live['known'] or live['matching_pids'] or report['active_claims']:
        return [], ['matching liveness unknown or active; collection disabled']
    if any('queue.json' in e for e in report['errors']):
        return [], ['queue could not be read; collection disabled']
    candidates = []
    manifests = {}
    # Built once: per-file scans of every reference were quadratic (hours on a full try/).
    ref_paths = set(report['references'])
    ref_index = set()  # each reference plus all of its ancestors
    for ref in ref_paths:
        ref_index.add(ref); ref_index.update(str(p) for p in Path(ref).parents)
    cache_ok = {}
    for row in report['entries']:
        rel = Path(row['path'])
        if row['kind'] == 'file' and rel.name == 'run.json':
            try: manifests[rel.parent] = runs.read(root/rel.parent)
            except (OSError, ValueError): pass
    for row in report['entries']:
        rel = Path(row['path'])
        if row['age_days'] < min_age_days:
            continue
        reason = None; owner = None
        if len(rel.parts)==1 and rel.name.startswith('daemon-') and row['kind']=='directory' and row.get('empty') and not row['referenced']:
            # A reference to a descendant would imply the directory is not empty.
            reason = 'old empty legacy daemon directory'
        if row['kind']=='file' and row['nlink']==1:
            for runrel in rel.parents:  # nearest first = deepest enclosing run
                if runrel not in manifests: continue
                data=manifests[runrel]
                if data['status'] not in runs.TERMINAL or data.get('pinned'): break
                sub=rel.relative_to(runrel)
                declaration=next((a for a in data.get('artifacts',[]) if a['path']==str(sub) and a['retention']=='cache'),None)
                # Only individual files under the run's cache namespace; no directory recursion.
                if declaration and sub.parts[0]=='cache':
                    sources=[source for ancestor in [rel,*rel.parents] if str(ancestor)!='.' for source in report['references'].get(str(ancestor),[])]
                    own_manifest=str((root/runrel/'run.json').relative_to(root.parent))
                    if not any(s!=own_manifest for s in sources):
                        reason='declared cache in finished, unpinned run'; owner=str(runrel)
                break
        # m2c documents these exact sidecars as disposable parsed-context caches.
        # Keep the source context and all evidence/drafts; never unpickle during GC.
        if row['kind']=='file' and row['nlink']==1 and not row['referenced'] and re.fullmatch(r'am/w[0-9]+/ctx\.h\.m2c', str(rel)):
            try:
                header=safe_path(root,str(rel.with_name('ctx.h')))
                if header.is_file() and not header.is_symlink() and header.stat().st_size>0:
                    reason='legacy automatch m2c parsed cache; source ctx.h retained'
            except (OSError,ValueError): pass
        cache_entry = None
        if row['kind']=='file' and row['nlink']==1 and len(rel.parts)==4 and rel.parts[:2]==('cache','contexts') and rel.name in {'ctx.h','ctx.h.m2c','cache.json'}:
            entry=rel.parent
            try:
                meta_path=safe_path(root,str(entry/'cache.json'))
                if entry not in cache_ok:
                    cache_ok[entry]=False
                    meta=json.loads(meta_path.read_text())
                    # A reference to the entry, inside it, or to one of its ancestors keeps it.
                    has_ref=str(entry) in ref_index or any(str(p) in ref_paths for p in entry.parents)
                    if meta.get('schema')=='cvs2-context-cache-v1' and meta.get('key')==entry.name and not has_ref and (time.time()-meta_path.stat().st_mtime)/86400>=min_age_days:
                        cache_ok[entry]=inv.digest(safe_path(root,str(entry/'ctx.h')))==meta['context_sha256']
                if cache_ok[entry]:
                    reason='unreferenced content-addressed context cache'; cache_entry=str(entry)
            except (OSError,ValueError,KeyError): pass
        if reason:
            try: safe_path(root,str(rel))
            except ValueError: continue
            candidates.append(dict(**identity(row), reason=reason, run=owner, cache_entry=cache_entry, allocated_bytes=row['allocated_bytes']))
    return candidates, []


def plan_id(plan):
    data={k:v for k,v in plan.items() if k!='approval_id'}
    return hashlib.sha256(json.dumps(data,sort_keys=True).encode()).hexdigest()


def plan(repo=inv.ROOT,min_age_days=1):
    report=inv.inventory(repo,hash_files=False)
    candidates, blockers=eligible(report,min_age_days)
    result=dict(schema='cvs2-scratch-gc-v1',root=report['root'],repo=str(Path(repo).resolve()),
                created=runs.now(),min_age_days=min_age_days,candidates=candidates,blockers=blockers,
                estimated_allocated_bytes=sum(r['allocated_bytes'] for r in candidates),
                warnings=report['errors'])
    result['approval_id']=plan_id(result)
    return result


def apply(plan,approved_id,audit_path=None):
    if plan.get('schema')!='cvs2-scratch-gc-v1' or approved_id!=plan_id(plan) or approved_id!=plan['approval_id']:
        raise ValueError('approval does not match exact plan')
    if plan['blockers']: raise ValueError('blocked plan')
    repo=Path(plan['repo']).resolve(); root=Path(plan['root'])
    if root!=repo/'try' or root.is_symlink(): raise ValueError('unexpected scratch root')
    fresh=inv.inventory(repo,hash_files=False)
    current,blockers=eligible(fresh,plan['min_age_days'])
    if blockers: raise ValueError('; '.join(blockers))
    allowed={r['path']:r for r in current}
    # Validate the whole plan before modifying anything.
    for row in plan['candidates']:
        if row['path'] not in allowed or identity(row)!=identity(allowed[row['path']]):
            raise ValueError('candidate changed or protected: '+row['path'])
        safe_path(root,row['path'])
    audit=[]
    before=sum(g['allocated_bytes'] for g in fresh['groups'].values())
    if audit_path: runs.atomic_json(audit_path,dict(approval_id=approved_id,removed=audit,status='applying',before_allocated_bytes=before))
    for row in plan['candidates']:
        live=inv.processes()
        if not live['known'] or live['matching_pids']: raise ValueError('matching activity changed; stop and re-plan')
        path=safe_path(root,row['path'])
        def remove():
            st=path.lstat()
            actual=dict(path=row['path'],kind='directory' if path.is_dir() else 'file',dev=st.st_dev,ino=st.st_ino,mtime_ns=st.st_mtime_ns,size=st.st_size)
            if identity(actual)!=identity(row): raise ValueError('candidate changed: '+row['path'])
            if row['kind']=='directory': path.rmdir()
            else: path.unlink()
        if row['run']:
            with runs.locked(safe_path(root,row['run'])) as data:
                if data['status'] not in runs.TERMINAL or data.get('pinned'): raise ValueError('run became active/pinned')
                remove()
                data.setdefault('collected',[]).append(dict(path=str(path.relative_to(root/row['run'])),time=runs.now(),approval_id=approved_id))
        elif row.get('cache_entry'):
            entry=safe_path(root,row['cache_entry'])
            lockpath=safe_path(root,str(Path(row['cache_entry'])/'cache.lock'))
            with lockpath.open('a+') as lock:
                xplat.lock(lock, block=False)
                remove()
        else: remove()
        audit.append(dict(path=row['path'],allocated_bytes=row['allocated_bytes']))
        if audit_path: runs.atomic_json(audit_path,dict(approval_id=approved_id,removed=audit,status='applying',before_allocated_bytes=before))
    after=sum(g['allocated_bytes'] for g in inv.inventory(repo,hash_files=False)['groups'].values())
    return dict(approval_id=approved_id,removed=audit,before_allocated_bytes=before,after_allocated_bytes=after,status='completed',removed_allocated_bytes=sum(r['allocated_bytes'] for r in audit),
                note='st_blocks estimate; APFS physical free-space change may differ')


# ---- R145: one-time cleanup of attempt/run directories that predate the ephemeral work layout ------

LEGACY_SCHEMA = 'cvs2-scratch-legacy-gc-v1'


def tree_stats(path):
    files = size = 0
    for base, dirs, names in os.walk(path):
        for name in names:
            try:
                st = os.lstat(os.path.join(base, name))
            except OSError:
                continue
            files += 1
            size += st.st_blocks * 512
    return files, size


def draft_references(scratch):
    """Paths the store still points at (retry seeds, ladder best drafts, undrafted manifests)."""
    import match_db
    refs = set()
    tasks = match_db.read_tasks(scratch / 'matching')
    con = match_db.connect(scratch / 'matching/matching.db', readonly=True)
    try:
        stored = {r[0] for r in con.execute('SELECT sha FROM drafts')}
    finally:
        con.close()
    for task in tasks.values():
        seed = task.get('seed') or {}
        if seed.get('draft'):
            refs.add(seed['draft'])
        if task.get('status') not in ('integrated', 'excluded') and task.get('manifest') \
                and task.get('draft_sha256') not in stored:
            refs.add(task['manifest'])
    for rec in match_db.ladder_load(scratch / 'matching').values():
        for value in [rec.get('best'), *[t.get('draft') for t in rec.get('tiers', {}).values()]]:
            if value:
                refs.add(value)
    return {str(Path(os.path.abspath(r))) for r in refs if isinstance(r, str)}


def legacy_candidates(repo=inv.ROOT, min_age_days=1):
    repo = Path(repo).resolve(); scratch = repo / 'try'
    live = inv.processes()
    if not live['known'] or live['matching_pids']:
        return [], ['matching liveness unknown or active; collection disabled']
    db = scratch / 'matching/matching.db'
    import match_db
    if not db.is_file():
        return [], ['matching.db missing; migrate first']
    con = match_db.connect(db, readonly=True)
    try:
        if not con.execute("SELECT 1 FROM meta WHERE key='cutover'").fetchone():
            return [], ['matching.db is not the live store (no cutover); collection disabled']
    finally:
        con.close()
    if any(str(t.get('status')).lower() in inv.ACTIVE for t in match_db.read_tasks(scratch / 'matching').values()):
        return [], ['active queue claims; collection disabled']
    refs = draft_references(scratch)
    cutoff = time.time() - min_age_days * 86400
    found = []

    def add(path, reason):
        if path.is_symlink() or path.stat().st_mtime < 0 or path.lstat().st_mtime > cutoff:
            return
        shown = str(path)
        if any(r == shown or r.startswith(shown + os.sep) for r in refs):
            return  # a draft the store still points at lives here; run backfill-drafts first
        st = path.lstat()
        if path.is_dir():
            files, size = tree_stats(path)
        else:
            files, size = 1, st.st_blocks * 512
        found.append(dict(path=str(path.relative_to(scratch)), kind='directory' if path.is_dir() else 'file',
                          dev=st.st_dev, ino=st.st_ino, mtime_ns=st.st_mtime_ns, size=st.st_size,
                          files=files, allocated_bytes=size, reason=reason))

    for d in sorted(scratch.glob('daemon-*')):
        if d.is_dir():
            add(d, 'legacy daemon directory')
    for d in sorted((scratch / 'matching').glob('attempt-*')):
        if d.is_dir():
            add(d, 'legacy attempt directory (draft promoted to matching.db)')
    for d in sorted((scratch / 'runs').glob('*')):
        if not d.is_dir() or d.is_symlink():
            continue
        try:
            data = runs.read(d)
            if data['status'] not in runs.TERMINAL or data.get('pinned'):
                continue
        except (OSError, ValueError):
            pass  # no valid manifest: old and unreferenced is enough
        add(d, 'finished run directory')
    for d in sorted((scratch / 'ladder').glob('*')):
        add(d, 'legacy ladder state/run (tiers live in matching.db)')
    for d in sorted((scratch / 'dashboard-local').glob('*')):
        if d.is_dir():
            add(d, 'legacy dashboard local run')
    for name in ('results.txt', 'results.txt.lock'):
        if (scratch / 'am' / name).is_file():
            add(scratch / 'am' / name, 'superseded automatch register (matching.db)')
    for d in sorted((scratch / 'am').glob('w[0-9]*')):
        if d.is_dir():
            add(d, 'automatch per-process work directory')
    return found, []


def legacy_plan(repo=inv.ROOT, min_age_days=1):
    found, blockers = legacy_candidates(repo, min_age_days)
    result = dict(schema=LEGACY_SCHEMA, repo=str(Path(repo).resolve()), created=runs.now(), min_age_days=min_age_days,
                  candidates=found, blockers=blockers,
                  estimated_allocated_bytes=sum(c['allocated_bytes'] for c in found),
                  summary={r: sum(1 for c in found if c['reason'] == r) for r in sorted({c['reason'] for c in found})})
    result['approval_id'] = plan_id(result)
    return result


def legacy_apply(plan, approved_id, audit_path=None):
    if plan.get('schema') != LEGACY_SCHEMA or approved_id != plan_id(plan) or approved_id != plan['approval_id']:
        raise ValueError('approval does not match exact plan')
    if plan['blockers']:
        raise ValueError('blocked plan')
    repo = Path(plan['repo']).resolve(); scratch = repo / 'try'
    current, blockers = legacy_candidates(repo, plan['min_age_days'])
    if blockers:
        raise ValueError('; '.join(blockers))
    allowed = {c['path']: c for c in current}
    for row in plan['candidates']:
        if row['path'] not in allowed or identity(row) != identity(allowed[row['path']]):
            raise ValueError('candidate changed or protected: ' + row['path'])
        safe_path(scratch, row['path'])
    removed = []
    for row in plan['candidates']:
        live = inv.processes()
        if not live['known'] or live['matching_pids']:
            raise ValueError('matching activity changed; stop and re-plan')
        path = safe_path(scratch, row['path'])
        if path.is_symlink():
            raise ValueError('candidate became a symlink: ' + row['path'])
        if row['kind'] == 'directory':
            shutil.rmtree(path)
        else:
            path.unlink()
        removed.append(dict(path=row['path'], allocated_bytes=row['allocated_bytes']))
        if audit_path:
            runs.atomic_json(audit_path, dict(approval_id=approved_id, removed=removed, status='applying'))
    return dict(approval_id=approved_id, removed=removed, status='completed',
                removed_allocated_bytes=sum(r['allocated_bytes'] for r in removed))


def main():
    ap=argparse.ArgumentParser(description=__doc__); sub=ap.add_subparsers(dest='cmd',required=True)
    p=sub.add_parser('plan'); p.add_argument('--root',type=Path,default=inv.ROOT); p.add_argument('--min-age-days',type=float,default=1); p.add_argument('--output',type=Path,required=True)
    p=sub.add_parser('apply'); p.add_argument('plan',type=Path); p.add_argument('--approved-plan',required=True); p.add_argument('--audit',type=Path,required=True)
    p=sub.add_parser('legacy-plan',help='R145: preview deletion of pre-ephemeral attempt/run directories'); p.add_argument('--root',type=Path,default=inv.ROOT); p.add_argument('--min-age-days',type=float,default=1); p.add_argument('--output',type=Path,required=True)
    p=sub.add_parser('legacy-apply',help='R145: apply an exact, user-approved legacy plan'); p.add_argument('plan',type=Path); p.add_argument('--approved-plan',required=True); p.add_argument('--audit',type=Path,required=True)
    p=sub.add_parser('backfill-drafts',help='R145: store referenced drafts in matching.db before legacy cleanup')
    a=ap.parse_args()
    if a.cmd=='backfill-drafts':
        import match_db; print(json.dumps(match_db.backfill_drafts(inv.ROOT/'try/matching'))); return
    if a.cmd=='legacy-plan':
        result=legacy_plan(a.root,a.min_age_days); a.output.parent.mkdir(parents=True,exist_ok=True); runs.atomic_json(a.output,result)
        print(json.dumps({k:v for k,v in result.items() if k!='candidates'},indent=2)); print('candidates:',len(result['candidates'])); return
    if a.cmd=='legacy-apply':
        a.audit.parent.mkdir(parents=True,exist_ok=True); result=legacy_apply(json.loads(a.plan.read_text()),a.approved_plan,a.audit); runs.atomic_json(a.audit,result); print(json.dumps(result,indent=2)); return
    if a.cmd=='plan':
        result=plan(a.root,a.min_age_days); a.output.parent.mkdir(parents=True,exist_ok=True); runs.atomic_json(a.output,result)
        print(json.dumps({k:v for k,v in result.items() if k!='candidates'},indent=2)); print('candidates:',len(result['candidates']))
    else:
        a.audit.parent.mkdir(parents=True,exist_ok=True); result=apply(json.loads(a.plan.read_text()),a.approved_plan,a.audit); runs.atomic_json(a.audit,result); print(json.dumps(result,indent=2))


if __name__=='__main__': main()
