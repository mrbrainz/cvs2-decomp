#!/usr/bin/env python3
"""Preview and migrate explicitly reviewed completed legacy logs; preserve old paths."""
import argparse
import json
import os
from pathlib import Path
import time

import scratch_gc as gc
import scratch_inventory as inv
import scratch_runs as runs


def plan(paths,topic,repo=inv.ROOT,min_age_days=1):
    repo=Path(repo).resolve(); root=repo/'try'
    report=inv.inventory(repo,hash_files=False)
    _,blockers=gc.eligible(report)
    rows={r['path']:r for r in report['entries']}
    selected=[]
    if not paths: raise ValueError('explicit reviewed paths required')
    for rel in paths:
        path=gc.safe_path(root,rel); rel=str(path.relative_to(root))
        row=rows[rel]
        if len(Path(rel).parts)!=1 or Path(rel).suffix!='.log' or row['kind']!='file' or row['age_days']<min_age_days:
            raise ValueError('only old, explicitly reviewed top-level log files may be migrated')
        selected.append(dict(**gc.identity(row),sha256=inv.digest(path),destination='logs/'+path.name,compatibility='symlink'))
    p=dict(schema='cvs2-scratch-migration-v1',topic=topic,repo=str(repo),created=runs.now(),min_age_days=min_age_days,
           candidates=selected,blockers=blockers,note='Operator has reviewed these logs as completed. Every old path remains a symlink; this saves no disk space.')
    p['plan_id']=gc.plan_id(p)
    return p


def apply(p):
    if p.get('schema')!='cvs2-scratch-migration-v1': raise ValueError('invalid migration plan')
    expected=dict(p); expected.pop('plan_id',None)
    if p['plan_id']!=gc.plan_id(expected): raise ValueError('modified migration plan')
    if p['blockers']: raise ValueError('blocked migration')
    fresh=plan([r['path'] for r in p['candidates']],p['topic'],p['repo'],p['min_age_days'])
    if fresh['blockers'] or fresh['candidates']!=p['candidates']: raise ValueError('files or liveness changed; re-plan')
    root=Path(p['repo'])/'try'
    run=runs.create(p['topic'],kind='legacy-import',repo=p['repo'],parent=root/'legacy')
    with runs.locked(run) as data:
        data.update(source_revision=None,inputs_sha256=None,origin='legacy logs; original revision UNVERIFIED')
    mapping=[]
    for row in p['candidates']:
        live=inv.processes()
        if not live['known'] or live['matching_pids']: raise ValueError('matching activity changed; stop migration')
        src=gc.safe_path(root,row['path']); dst=run/row['destination']
        st=src.lstat()
        if st.st_ino!=row['ino'] or st.st_mtime_ns!=row['mtime_ns'] or inv.digest(src)!=row['sha256']:
            raise ValueError('source changed')
        src.rename(dst)
        try: src.symlink_to(os.path.relpath(dst,src.parent))
        except OSError:
            dst.rename(src)
            raise
        mapping.append(dict(old=str(src.relative_to(root)),new=str(dst.relative_to(root)),sha256=row['sha256']))
        runs.artifact(run,dst,'evidence')
        runs.atomic_json(run/'path-map.json',mapping)
        if inv.digest(src)!=row['sha256']: raise ValueError('compatibility reference failed')
    runs.finish(run,outcome={'imported':len(mapping),'bytes_reclaimed':0})
    (run/'summary.md').write_text(
        f'# {p["topic"]}\n\nStatus: completed legacy import.\n\n'
        'Reviewed historical validation logs; original source revision UNVERIFIED.\n'
        'Organization only: zero bytes reclaimed. Original paths remain compatibility symlinks.\n'
        'See path-map.json for SHA-256 hashes.\n\n'
        + '\n'.join(f'- `try/{r["old"]}` → `try/{r["new"]}`' for r in mapping) + '\n')
    return dict(run=str(run),path_map=mapping,bytes_reclaimed=0)


def main():
    ap=argparse.ArgumentParser(description=__doc__); sub=ap.add_subparsers(dest='cmd',required=True)
    q=sub.add_parser('plan'); q.add_argument('paths',nargs='+'); q.add_argument('--topic',required=True); q.add_argument('--root',type=Path,default=inv.ROOT); q.add_argument('--output',type=Path,required=True)
    q=sub.add_parser('apply'); q.add_argument('plan',type=Path)
    a=ap.parse_args()
    if a.cmd=='plan':
        result=plan(a.paths,a.topic,a.root); a.output.parent.mkdir(parents=True,exist_ok=True); runs.atomic_json(a.output,result)
    else: result=apply(json.loads(a.plan.read_text()))
    print(json.dumps(result,indent=2))


if __name__=='__main__': main()
