#!/usr/bin/env python3
"""Local integration test; requires disc/build/compiler inputs. Retains scratch evidence."""
from pathlib import Path
import hashlib, subprocess, concurrent.futures, json, tempfile, os
os.chdir(Path(__file__).resolve().parent.parent)
fixture = Path(tempfile.mkdtemp(prefix="cvs2-isolation-", dir="/private/tmp"))
assignments = fixture / "assignments.json"
assignments.write_text(json.dumps({"worker-a": ["adns/ADNS_Initialize"], "worker-b": ["sceresetttyinit/ioctl"]}))

def snapshot():
 out={}
 for name in ['src','include','config','asm','expected','build']:
  for p in Path(name).rglob('*'):
   if p.is_file():out[str(p)]=hashlib.sha256(p.read_bytes()).hexdigest()
 return out
before=snapshot()
def run(w):
 r=subprocess.run(['.venv/bin/python','tools/match_worker.py',str(assignments),w],capture_output=True,text=True,check=True)
 path=r.stdout.splitlines()[0];m=json.loads(Path(path).read_text())
 assert m['smoke']=='MATCH'
 print(r.stdout.strip())
 return m['run_directory']
with concurrent.futures.ThreadPoolExecutor(2) as e: dirs=list(e.map(run,['worker-a','worker-b']))
assert dirs[0]!=dirs[1]
after=snapshot()
assert before==after, [p for p in before.keys()|after.keys() if before.get(p)!=after.get(p)]
print('PASS: two concurrent jobs; all protected file hashes unchanged:',len(before))

# Force the context preprocessor to fail: no assigned candidate may run.
bin_dir = fixture / 'bin'
bin_dir.mkdir()
clang = bin_dir / 'clang'
clang.write_text('#!/bin/sh\nexit 1\n')
clang.chmod(0o755)
env = dict(os.environ, PATH=str(bin_dir) + os.pathsep + os.environ['PATH'])
r = subprocess.run(['.venv/bin/python', 'tools/match_worker.py', str(assignments),
                    'worker-a'], env=env, capture_output=True, text=True)
assert r.returncode != 0
manifest = json.loads(Path(r.stdout.splitlines()[0]).read_text())
assert manifest['smoke'] != 'MATCH' and manifest['candidates'] == []
assert before == snapshot()
print('PASS: broken context stops before candidate work')
