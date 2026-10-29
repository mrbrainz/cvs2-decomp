#!/usr/bin/env python3
"""Preview-first scratch collection. Apply only a plan explicitly approved by the user."""
import argparse
import hashlib
import fcntl
import json
import os
import re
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
            for runrel in sorted(manifests, key=lambda p:len(p.parts), reverse=True):
                if not rel.is_relative_to(runrel): continue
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
                meta=json.loads(meta_path.read_text())
                has_ref=any(Path(ref).is_relative_to(entry) or entry.is_relative_to(Path(ref)) for ref in report['references'])
                if meta.get('schema')=='cvs2-context-cache-v1' and meta.get('key')==entry.name and not has_ref and (time.time()-meta_path.stat().st_mtime)/86400>=min_age_days:
                    if inv.digest(safe_path(root,str(entry/'ctx.h')))==meta['context_sha256']:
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
                fcntl.flock(lock,fcntl.LOCK_EX | fcntl.LOCK_NB)
                remove()
        else: remove()
        audit.append(dict(path=row['path'],allocated_bytes=row['allocated_bytes']))
        if audit_path: runs.atomic_json(audit_path,dict(approval_id=approved_id,removed=audit,status='applying',before_allocated_bytes=before))
    after=sum(g['allocated_bytes'] for g in inv.inventory(repo,hash_files=False)['groups'].values())
    return dict(approval_id=approved_id,removed=audit,before_allocated_bytes=before,after_allocated_bytes=after,status='completed',removed_allocated_bytes=sum(r['allocated_bytes'] for r in audit),
                note='st_blocks estimate; APFS physical free-space change may differ')


def main():
    ap=argparse.ArgumentParser(description=__doc__); sub=ap.add_subparsers(dest='cmd',required=True)
    p=sub.add_parser('plan'); p.add_argument('--root',type=Path,default=inv.ROOT); p.add_argument('--min-age-days',type=float,default=1); p.add_argument('--output',type=Path,required=True)
    p=sub.add_parser('apply'); p.add_argument('plan',type=Path); p.add_argument('--approved-plan',required=True); p.add_argument('--audit',type=Path,required=True)
    a=ap.parse_args()
    if a.cmd=='plan':
        result=plan(a.root,a.min_age_days); a.output.parent.mkdir(parents=True,exist_ok=True); runs.atomic_json(a.output,result)
        print(json.dumps({k:v for k,v in result.items() if k!='candidates'},indent=2)); print('candidates:',len(result['candidates']))
    else:
        a.audit.parent.mkdir(parents=True,exist_ok=True); result=apply(json.loads(a.plan.read_text()),a.approved_plan,a.audit); runs.atomic_json(a.audit,result); print(json.dumps(result,indent=2))


if __name__=='__main__': main()
