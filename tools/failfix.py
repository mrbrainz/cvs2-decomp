import sys,re,subprocess,shutil,json
def build():
    r=subprocess.run('ninja',shell=True,capture_output=True,text=True,stdin=subprocess.DEVNULL); return r.stdout+r.stderr
def draft(fn):
    t=open(f'try/am/{fn}.c').read()
    pre,_,body=t.partition('#include "m2c.h"\n')
    if not body: pre,body='',t
    dec=[l for l in pre.splitlines() if l and not l.startswith('#') and 'M2C_FIELD' not in l]
    return dec,body
def toplevel_decl_lines(body):
    out=[];depth=0
    for i,l in enumerate(body.split('\n')):
        if depth==0 and l.rstrip().endswith(';') and not l.startswith((' ','\t')): out.append(i)
        depth+=l.count('{')-l.count('}')
    return out

def split_args(t,i):
    # t[i]=='('; return (end index of ')', [(start,end) of each arg])
    d=0;st=i+1;out=[]
    for j in range(i,len(t)):
        c=t[j]
        if c in '([': d+=1
        elif c in ')]':
            d-=1
            if d==0: out.append((st,j)); return j,out
        elif c==',' and d==1: out.append((st,j)); st=j+1
    return None,[]
def proto_params(x,*srcs):
    for src in srcs:
        m=re.search(r'^[^\s#][^\n;{=]*\b%s\s*\(([^;{)]*)\)\s*[;{]'%re.escape(x),src,re.M)
        if m and m.group(1).strip() not in ('','void'): return [a.strip() for a in m.group(1).split(',')]
def cast_line(line,callees_src):
    for m in list(re.finditer(r'\b(\w+)\s*\(',line))[::-1]:
        x=m.group(1); ps=proto_params(x,*callees_src)
        if not ps: continue
        e,args=split_args(line,m.end()-1)
        if not e or len(args)!=len(ps): continue
        for (a,b),pt in list(zip(args,ps))[::-1]:
            if '*' not in pt: continue
            ty=re.sub(r'\s*\w+$','',pt) if not pt.endswith('*') else pt
            line=line[:a]+'('+ty+')('+line[a:b].strip()+')'+line[b:]
    return line
def run(tu,fn):
    # Restore the shared TU on any exception/interrupt (MATCH and KEEP return normally, kept).
    p=f'src/{tu}.c'; orig0=open(p).read()
    try:
        return _run(tu,fn,p,orig0)
    except BaseException:
        open(p,'w').write(orig0); build()
        raise
def _run(tu,fn,p,orig0):
    orig=orig0
    dec,body=draft(fn); drop=set()
    key=f'INCLUDE_ASM("asm/nonmatchings/{tu}", {fn});\n'
    if key not in orig: return 'nokey'
    mode={}
    hm=re.search(r'^([^\n;{]*\b%s\s*\([^;{]*\))\s*\{'%re.escape(fn),body,re.M)
    if '%s(...)\' redeclared'%fn in open('/dev/null').read(): pass
    for it in range(8):
        dl=[l for l in dec if not any(re.search(r'\b%s\b'%re.escape(x),l) for x in drop)]
        bl=body.split('\n'); tl=set(toplevel_decl_lines(body))
        bl=[l for i,l in enumerate(bl) if not (i in tl and any(re.search(r'\b%s\b'%re.escape(x),l) and not l.startswith(x) for x in drop) and not re.match(r'^\S.*\b%s\s*\(.*\)\s*\{'%fn,l))]
        rep=[]
        for x in drop:
            m=re.search(r'^((?:static )?[\w ]+?\**)\s*\b%s\s*\(([^;{]*)\)\s*[;{]'%re.escape(x),orig,re.M)
            if not m:
                v=re.search(r'^(?:extern )?([^\n(;=]*?\b%s\b(?:\[[^\]]*\])*)\s*(?:=[^;]*)?;'%re.escape(x),orig,re.M)
                if v: rep.append('extern '+re.sub(r'\[[^\]]*\]','[]',v.group(1),count=1).replace('static ','')+';')
                continue
            ret=m.group(1).strip()
            rep.append(f'{ret} {x}({m.group(2)});' if mode.get(x)=='proto' else f'{ret} {x}();')
        d='\n'.join(rep+dl)+'\n'+'\n'.join(bl)
        open(p,'w').write(orig.replace(key,d,1))
        out=build()
        if 'OK: byte-identical' in out: return 'MATCH'
        if hm and re.search(r"identifier '%s\([^']*\)' redeclared"%re.escape(fn),out) and not mode.get('_self'):
            mode['_self']=1
            orig=re.sub(r'^[^\s;{#][^\n;{#=]*\b%s\s*\([^;{\n]*\);'%re.escape(fn),hm.group(1)+';',orig,flags=re.M)
            continue
        bad=re.findall(r"#\s+\d+: (.*)\n#\s*Error: [\^ ]*\n#\s+illegal implicit conversion",out)
        castdone=False
        for bt in bad:
            bt=bt.strip()
            for i,l in enumerate(body.split('\n')):
                if l.strip()==bt and not mode.get(('cast',bt)):
                    mode[('cast',bt)]=1; nl=cast_line(l,[orig]+[x for x in [chr(10).join(dec)]])
                    if nl!=l: body=body.replace(l,nl,1); castdone=True
            if not mode.get(('ocast',bt)):
                mode[('ocast',bt)]=1
                ol=[l for l in orig.split('\n') if l.strip()==bt]
                if ol:
                    for x in re.findall(r'\b(\w+)\s*\(',bt):
                        if x!=fn and x not in drop and any(re.search(r'\b%s\s*\('%x,l) for l in dec+[l for l in body.split(chr(10)) if l[:1].isalpha() and l.rstrip().endswith(';')]): drop.add(x); castdone=True
                for l in ol:
                    nl=cast_line(l,[chr(10).join(dec),body,orig])
                    if nl!=l: orig=orig.replace(l,nl); castdone=True
        if castdone: continue
        new={m for m in re.findall(r"identifier '(\w+)(?:\([^']*\))?' redeclared",out) if m!=fn}
        calls={m for m in re.findall(r"function call '(\w+)\([^']*\)' does not match",out)}
        pro={x for x in new&drop if x not in mode}
        for x in pro: mode[x]='proto'
        if not (new-drop) and not pro: break
        drop|=new
    import os
    if os.environ.get('KEEP'): return 'KEPT'
    open(p,'w').write(orig0); build()
    errs=re.findall(r"# *\d+: .*\n#\s*Error: [\^ ]*\n#\s+(.*)",out)
    return 'FAIL '+('; '.join(errs[:2]) if errs else ('BYTE' if 'check' in out and 'FAILED' in out else out[-200:].replace('\n',' ')))
for a in sys.argv[1:]:
    tu,fn=a.split(':'); print(fn,tu,run(tu,fn),flush=True)
