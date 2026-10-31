"""Session 61: for automatch drafts with m2c uninit_<a0-a3,t0-t3>, add the missing params; writes try/s61/u/FN.c. Usage: tools/fix_uninit_args.py FN..."""
import re,os,sys,subprocess,glob
REGS=['a0','a1','a2','a3','t0','t1','t2','t3']
def fix(s,fn,typ):
    m=re.search(r'^(\w[\w\s\*]*?)\b'+re.escape(fn)+r'\((.*?)\) \{',s,re.M)
    if not m: return None
    params=[p.strip() for p in m.group(2).split(',')] if m.group(2).strip() not in ('','void') else []
    un=sorted(set(re.findall(r'\buninit_(a[0-3]|t[0-3])\b',s)),key=REGS.index)
    if not un: return None
    for r in un:
        k=REGS.index(r)
        while len(params)<k: params.append(f's32 arg{len(params)}')
        name=f'arg{k}'
        if len(params)==k: params.append(f'{typ} {name}')
        else: name=params[k].split()[-1].lstrip('*')
        s=re.sub(r'^\s+\w[\w ]*\*? *uninit_'+r+r';\n','',s,flags=re.M)
        s=re.sub(r'\buninit_'+r+r'\b',name,s)
    if re.search(r'\buninit_',s): return None
    return s[:m.start(2)]+', '.join(params)+s[m.end(2):]
def score(target, path):
    py = Path('.venv/bin/python')
    py_bin = str(py) if (py.is_file() and os.access(py, os.X_OK)) else sys.executable
    o=subprocess.run([py_bin,'tools/cmpfn.py',target,path,'-c -O3,p'],stdin=subprocess.DEVNULL,capture_output=True,text=True).stdout.strip().splitlines()
    r=o[-1] if o else 'err'
    return 0 if 'MATCH' in r else int(re.search(r'(\d+) diff',r).group(1)) if 'diff' in r else 999

for fn in sys.argv[1:]:
    targets=glob.glob(f'asm/nonmatchings/*/{fn}.s')
    if not targets:
        print(fn, 'skip (no assembly target)')
        continue
    tg=targets[0]
    src=open(f'try/am/{fn}.c').read()
    best=(score(tg,f'try/am/{fn}.c'),"original",src)
    attempted=False
    for typ in ('s32','s16','s8','u8','u16','void *'):
        s=fix(src,fn,typ)
        if s is None: break
        os.makedirs('try/s61/u',exist_ok=True)
        open(f'try/s61/u/{fn}.c','w').write(s)
        attempted=True
        n=score(tg,f'try/s61/u/{fn}.c')
        if n<best[0]: best=(n,typ,s)
        if n==0: break
    if attempted:
        print(fn,best[0],best[1]); open(f'try/s61/u/{fn}.c','w').write(best[2])
    else: print(fn,'skip')
