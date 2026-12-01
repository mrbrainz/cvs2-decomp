#!/usr/bin/env python3
"""Heuristic game-code complexity survey promoted from try/survey.py.

Run from any directory. Counts assembly patterns; classifications are estimates,
not verified function semantics. Requires local extracted assembly.
"""
from pathlib import Path
import re,glob,os,collections,sys
from library import is_library_tu


def main():
    os.chdir(Path(__file__).resolve().parent.parent)
    rows=[]
    for src in glob.glob("src/*.c"):
        tu=os.path.basename(src)[:-2]
        if is_library_tu(tu): continue
        for m in re.finditer(r'INCLUDE_ASM\("asm/nonmatchings/([^"]+)", (\w+)\);',open(src).read()):
            s=f"asm/nonmatchings/{m.group(1)}/{m.group(2)}.s"
            if not os.path.exists(s): continue
            L=[l for l in open(s) if re.match(r"\s+/\*.*\*/\s+\S",l)]
            n=len(L)
            if n<=30: continue
            t=open(s).read()
            ops=[re.sub(r"^\s+/\*.*?\*/\s+","",l).split()[0] for l in L]
            fr=0
            for l in L:
                mm=re.search(r"addiu\s+\$sp, \$sp, -(0x[0-9A-F]+|\d+)",l,re.I)
                if mm: fr=int(mm.group(1),0);break
            f=dict(
              jtbl=any(o=='jr' for o,l in zip(ops,L) if '$ra' not in l) or 'jtbl' in t,
              float=any(o.endswith(('.s','c1')) or o in('mtc1','mfc1','ctc1','cfc1') for o in ops),
              mmi=any((o in('lq','sq') and '($sp)' not in l) or o.startswith(('pmf','pmt','pext','ppac','pcpy','psub','pand','por','pnor','pxor','qfsrv','psll','psrl','psra')) for o,l in zip(ops,L)),
              varargs=bool(re.search(r"sw\s+\$a[1-3], 0x[0-9A-F]+\(\$sp\)[\s\S]*?sw\s+\$a[2-3]",t[:3000])) and ops.count('sw')>0 and bool(re.search(r"sd\s+\$a[4-7]|sw\s+\$a3, 0x",t[:2000])),
              callees=sum(o=='jal' for o in ops)>=15,
              stack=fr>=0x100)
            rows.append((n,tu,f))
    B=[(31,50),(51,100),(101,200),(201,10**9)]
    print("bucket count instrs")
    for a,b in B:
        r=[x for x in rows if a<=x[0]<=b]; print(a,b,len(r),sum(x[0] for x in r))
    print("total",len(rows))
    c=collections.Counter(x[1] for x in rows)
    print("TOP");[print(tu,k,sum(x[0] for x in rows if x[1]==tu)) for tu,k in c.most_common(20)]
    print("PATTERNS (count; in 31-100)")
    for k in ('jtbl', 'float', 'mmi', 'varargs', 'callees', 'stack'):
        print(k,sum(x[2][k] for x in rows),sum(x[2][k] for x in rows if x[0]<=100))
    print("none",sum(not any(x[2].values()) for x in rows),sum(not any(x[2].values()) for x in rows if x[0]<=100))


if __name__ == "__main__":
    main()
