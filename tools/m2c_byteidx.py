import re,sys,shutil,os
# Rewrite m2c byte-indexed scalar PLW fields (wk->timer[6]) in try/am/FN.c to s8 M2C_FIELD; usage: tools/m2c_byteidx.py FN...
F={}
for l in open('include/fields/PLW.txt'):
    m=re.match(r'(0x[0-9A-Fa-f]+)\+?\s+(.*?)\s+(\w+)\s*(#|$)',l)
    if m and '[' not in m.group(2)+m.group(3): F[m.group(3)]=(int(m.group(1).rstrip('+'),16),m.group(2))
SZ={'s8':1,'u8':1,'s16':2,'u16':2,'s32':4,'u32':4,'f32':4}
def sub(m):
    v,f,i=m.group(1),m.group(2),m.group(3)
    if f not in F or F[f][1] not in SZ: return m.group(0)
    off,t=F[f]; return 'M2C_FIELD(%s, s8 *, 0x%X)'%(v,off+int(i,0))
for fn in sys.argv[1:]:
    p=f'try/am/{fn}.c'
    if not os.path.exists(p+'.orig'): shutil.copy(p,p+'.orig')
    t=open(p+'.orig').read()
    t=re.sub(r'\b(\w+)->(\w+)\[(0x[0-9A-Fa-f]+|\d+)\]',sub,t)
    t=t.replace('extern s16 scroll_work[];\n','').replace('scroll_work[0x3]','scroll_work.h[3]')
    t=t.replace('crule[1]','M2C_FIELD(&crule, s32 *, 4)')
    open(p,'w').write(t)
