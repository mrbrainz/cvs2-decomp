"""Bounded scalar MIPS (R5900 subset) interpreter over the original ELF, for RE experiments.

NOT a PS2 emulator: no COP0/COP1/VU/MMI beyond scalar moves, no DMA/IRQ.
Loads disc/SLUS_202.46 PT_LOAD segments at runtime (never embeds ELF bytes),
gp = 0x3F7C70, a synthetic PLW at W = 0x1000000 (CHAR_DATA at W+0x2000, script at
W+0x1000). Only functions passed to CPU.allow() may execute; anything else must be
a hook (stub) or the run raises an error. Every result is conditional on those stubs.
Writes inside the PLW are logged (pc, offset, size, old, new); hooked calls are logged.

python3 -I tools/ee_interp.py  -> session 43 attack-word / op 0223 experiment as JSON
(docs/mechanics.md "Session 44: synthetic CPU AI traces"). Run from the repo root.
"""
import struct,re,json
from pathlib import Path
def _require(condition, message):
    """Keep safety/format checks active under python -O."""
    if not condition:
        raise RuntimeError(message)


def load_inputs():
 """Load local RE inputs on first CPU use, rather than during import."""
 if 'base' in globals(): return
 syms={n:(int(a,16),int(z,16)) for n,a,z in re.findall(r'^(\w+) = 0x([0-9A-Fa-f]+); // type:func size:0x([0-9A-Fa-f]+)',Path('config/symbol_addrs.txt').read_text(),re.M)}
 data=Path('disc/SLUS_202.46').read_bytes()
 base=bytearray(32*1024*1024)
 phoff=struct.unpack_from('<I',data,28)[0]
 for i in range(struct.unpack_from('<H',data,44)[0]):
  t,o,v,p,fs,ms,fl,al=struct.unpack_from('<8I',data,phoff+i*32)
  if t==1: base[v:v+fs]=data[o:o+fs]
 globals().update(syms=syms, base=base)

def __getattr__(name):
 # Preserve experimental scripts importing the historical input globals.
 if name in ('syms', 'base'):
  load_inputs()
  return globals()[name]
 raise AttributeError(name)

W=0x1000000; SCRIPT=W+0x1000; CD=W+0x2000; RT=W+0x3000
GP=0x3F7C70 # a0 0x3F2078 minus sign-extended immediate 0xA408
SENT=0x1fffffc
sx=lambda x,n:(x&((1<<n)-1))-(1<<n) if x&(1<<(n-1)) else x&((1<<n)-1)
class CPU:
 def __init__(self):
  load_inputs()
  self.m=bytearray(base); self.r=[0]*32; self.r[28]=GP; self.r[29]=0x1f00000
  self.writes=[]; self.calls=[]; self.pc=0; self.hooks={}; self.allowed=set(); self.steps=0
 def get(self,a,n):
  _require(0<=a<=len(self.m)-n, hex(a))
  return int.from_bytes(self.m[a:a+n],'little')
 def put(self,a,n,v):
  _require(0<=a<=len(self.m)-n, hex(a))
  old=self.get(a,n); v&=(1<<(n*8))-1; self.m[a:a+n]=v.to_bytes(n,'little')
  if W<=a<W+0x600: self.writes.append((hex(self.pc),hex(a-W),n,old,v))
 def allow(self,*names):
  for n in names:
   a,z=syms[n]; self.allowed.update(range(a,a+z,4))
 def call(self,name,*args):
  for i,v in enumerate(args): self.r[4+i]=v
  self.r[31]=SENT; self.pc=syms[name][0]; start=self.steps
  while self.pc!=SENT:
   _require(self.steps-start<30000, ('limit',name,hex(self.pc)))
   if self.pc in self.hooks:
    self.calls.append((hex(self.pc),self.r[4],self.r[5],self.r[6])); self.hooks[self.pc](self); self.pc=self.r[31]; continue
   self.step()
  return self.r[2]
 def step(self,delay=False):
  p=self.pc; _require(p in self.allowed, ('unallowed',hex(p)))
  w=self.get(p,4); self.steps+=1
  op=w>>26; rs=w>>21&31; rt=w>>16&31; rd=w>>11&31; sh=w>>6&31; f=w&63; im=w&65535; si=sx(im,16); r=self.r
  target=None; likely=False; take=False
  def setr(i,v):
   if i:r[i]=v&((1<<128)-1)
  if op==0:
   if f in (8,9):
    target=r[rs]&0xffffffff; take=True
    if f==9:setr(rd,p+8)
   elif f in (0,2,3):setr(rd,[lambda:(r[rt]<<sh)&0xffffffff,lambda:(r[rt]&0xffffffff)>>sh,lambda:sx(r[rt],32)>>sh][{0:0,2:1,3:2}[f]]())
   elif f==0x3c:setr(rd,(r[rt]<<(32+sh))&((1<<64)-1))
   elif f==0x3f:setr(rd,sx(r[rt],64)>>(32+sh))
   elif f in (0x21,0x23):setr(rd,sx((r[rs]+(r[rt] if f==0x21 else -r[rt]))&0xffffffff,32))
   elif f in (0x24,0x25,0x26):setr(rd,{0x24:lambda:r[rs]&r[rt],0x25:lambda:r[rs]|r[rt],0x26:lambda:r[rs]^r[rt]}[f]())
   elif f in (0x2a,0x2b):setr(rd,int((sx(r[rs],64)<sx(r[rt],64)) if f==0x2a else (r[rs]&((1<<64)-1))<(r[rt]&((1<<64)-1))))
   elif f in (4,6,7):setr(rd,[lambda:(r[rt]<<(r[rs]&31))&0xffffffff,lambda:(r[rt]&0xffffffff)>>(r[rs]&31),lambda:sx(r[rt],32)>>(r[rs]&31)][{4:0,6:1,7:2}[f]]())
   elif f in (0xa,0xb):
    if (r[rt]==0)==(f==0xa):setr(rd,r[rs])
   else:raise AssertionError((hex(p),hex(w),'special'))
  elif op==0x1c:
   _require(f==0x28 and sh==0x18 and (rs==0 or rt==0), (hex(p),hex(w),'not scalar move'))
   setr(rd,r[rs]|r[rt])
  elif op in (2,3):
   target=((p+4)&0xf0000000)|((w&0x3ffffff)<<2);take=True
   if op==3:setr(31,p+8)
  elif op in (1,4,5,6,7,0x14,0x15,0x16,0x17):
   target=p+4+(si<<2);likely=op in (0x14,0x15,0x16,0x17)
   if op==1:
    _require(rt in (0,1,2,3), 'validation failed');likely=rt>=2;take=(sx(r[rs],64)>=0) if rt&1 else (sx(r[rs],64)<0)
   else:M=(1<<64)-1;take={4:lambda:r[rs]&M==r[rt]&M,5:lambda:r[rs]&M!=r[rt]&M,6:lambda:sx(r[rs],64)<=0,7:lambda:sx(r[rs],64)>0,0x14:lambda:r[rs]&M==r[rt]&M,0x15:lambda:r[rs]&M!=r[rt]&M,0x16:lambda:sx(r[rs],64)<=0,0x17:lambda:sx(r[rs],64)>0}[op]()  # GPRs are 128-bit: compare the low 64
  elif op in (8,9,0xa,0xb,0xc,0xd,0xe,0xf):
   setr(rt,{0xe:lambda:r[rs]^im,9:lambda:sx((r[rs]+si)&0xffffffff,32),8:lambda:sx((r[rs]+si)&0xffffffff,32),0xa:lambda:int(sx(r[rs],64)<si),0xb:lambda:int((r[rs]&((1<<64)-1))<(si&((1<<64)-1))),0xc:lambda:r[rs]&im,0xd:lambda:r[rs]|im,0xf:lambda:sx(im<<16,32)}[op]())
  elif op in (0x20,0x21,0x23,0x24,0x25,0x1e,0x28,0x29,0x2b,0x1f):
   a=((r[rs]&0xffffffff)+si)&0xffffffff
   n={0x20:1,0x21:2,0x23:4,0x24:1,0x25:2,0x1e:16,0x28:1,0x29:2,0x2b:4,0x1f:16}[op]
   if op in (0x28,0x29,0x2b,0x1f):self.put(a,n,r[rt])
   else:
    v=self.get(a,n);setr(rt,sx(v,n*8) if op in (0x20,0x21,0x23) else v)
  else:raise AssertionError((hex(p),hex(w),'opcode'))
  if target is not None:
   _require(not delay, 'branch in delay slot')
   if take or not likely:self.pc=p+4;self.step(True)
   self.pc=target if take else p+8
  else:self.pc=p+4

def noop(c):pass
def setup(ch=0):
 c=CPU();c.allow('em_atck_read','read23','a0_read','a0_work_calc','a0_work_clear','a0_adrs_ret','em_read','em_read_sub','em_read2','em_move','em_move2','em_jatck_ck','pl_jatck_set','pl_atck_sub','cancel_time_set','pl00_jatck_set','pl0e_jatck_set','pl_mv037','pl_mv030','em_eye_set','enemy_read','em_eye','eye_reset','em_readb')
 c.put(W+1,1,ch);c.put(W+0x549,1,1);c.put(W+0x42,2,80);c.put(W+0x202,2,10)
 c.put(W+0xA0,4,CD);c.put(CD+0x2c,4,RT);c.put(RT,4,0x20)
 for n in ['pl_char_set','pl_char_move','pl_jump_rate','pl_jump_sd','ef_jmp_set','pl_atck_nml']:
  c.hooks[syms[n][0]]=noop
 return c

def opcode(c,words):
 for i,w in enumerate(words):c.put(SCRIPT+i*2,2,w)
 c.put(W+0x4c4,4,SCRIPT);c.call('em_read',W)

def snap(c):return [c.get(W+o,n) for o,n in [(0x1f9,1),(0x142,1),(0x206,2),(0x1f8,1),(0x1dc,1)]]

def run():
 out=[]
 for ch in [0,14]:
  for prior in [0x0000,0x2000,0x4500,0x4502]:
   c=setup(ch);c.call('em_atck_read',W,prior);before=snap(c);c.writes=[]
   opcode(c,[0x0203,0x0100,0,100]);after=snap(c)
   c.call('pl_mv037',W)
   for _ in range(2):c.call('pl_mv030',W)
   pre=snap(c);v=c.call('em_jatck_ck',W)
   out.append(dict(ch=ch,prior=hex(prior),before=before,after=after,pre_attack=pre,result=v,final=snap(c),calls=c.calls,writes=c.writes,steps=c.steps))
 print(json.dumps(out,indent=2))
if __name__=='__main__':run()
