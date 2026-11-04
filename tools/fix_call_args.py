"""Session 61: for diff=1..8 drafts whose diff lacks `addiu a0,zero,K`, try f(K) on zero-arg calls; writes try/s61/c/FN.c. Usage: tools/fix_call_args.py"""
import re,os,sys,subprocess,glob
def score(fn,path):
    tg=glob.glob(f'asm/nonmatchings/*/{fn}.s')
    if not tg: return 999,''
    o=subprocess.run(['.venv/bin/python','tools/cmpfn.py',tg[0],path,'-c -O3,p','-v'],stdin=subprocess.DEVNULL,capture_output=True,text=True,timeout=60).stdout
    if 'MATCH' in o.splitlines()[0] if o else False: return 0,o
    m=re.search(r'(\d+) diff lines',o); return (int(m.group(1)) if m else 999),o
fns=[]
sys.path.insert(0, 'tools')
from match_results import read_lines
for l in read_lines('try/am/results.txt'):
    t=l.split()
    if len(t)>=3 and re.match(r'diff=[1-8]$',t[2]) and os.path.exists(f'try/am/{t[0]}.c'): fns.append(t[0])
os.makedirs('try/s61/c',exist_ok=True)
for fn in fns:
    src=open(f'try/am/{fn}.c').read()
    n0,o=score(fn,f'try/am/{fn}.c')
    ks=set(re.findall(r'^-addiu a0,zero,(-?\d+)',o,re.M))
    if not ks or n0==0: continue
    calls=[m for m in re.finditer(r'\b(\w+)\(\);',src) if not re.search(r'\b'+m.group(1)+r'\(\)\s*\{',src)]
    best=(n0,src)
    for m in calls:
        for k in ks:
            s=src[:m.start()]+f'{m.group(1)}({k});'+src[m.end():]
            p=f'try/s61/c/{fn}.c'; open(p,'w').write(s)
            n,_=score(fn,p)
            if n<best[0]: best=(n,s)
    open(f'try/s61/c/{fn}.c','w').write(best[1])
    if best[0] < n0:
        print(fn,n0,'->',best[0],flush=True)
