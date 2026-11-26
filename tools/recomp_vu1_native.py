#!/usr/bin/env python3
"""P92: translate flib VU1 microprograms into host C++ for port/recomp/vu1_native.cpp.

Each program is read from its shader descriptor's MPG uploads (tools/recomp_vu1_inventory.py) and translated pair
by pair into code that calls port/recomp/vu1_native_ops.h, which repeats PS2Recomp's stock VU1 core operation for
operation. The stock core is a cycle-scheduled interpreter; this translation runs each pair to completion. The
two give the same results because the stock core stalls every VF/VI/ACC read until the producer's write lands and
lets stores land one cycle later, so those reads see program order. It does not stall upper-slot Q reads, MFP,
or the MAC/status/clip flag reads. A program is accepted only if:
- each such read is at least the producer's latency (pairs, a lower bound on cycles) after it on every path within
  one execution (executions start with flushed pipelines);
- a program where a store or second XGKICK can follow an XGKICK before the execution stops is translated with the
  P110 kick guard: the stock core copies the packet from VU memory as the transfer runs (one qword per 2 cycles),
  so each such store checks at run time whether it may reach a qword the kick has not copied yet (vu1n::kick_hit,
  proven safe when it is more than 2j pairs after the kick for qword j); if so the execution is undone and runs on
  the stock core. Packets of a guarded execution are submitted when it ends;
- branches, delay slots and E-bit stops have the simple shapes handled below, no writes to VF0 (D/T bits are
  accepted: the program falls back to the stock core while FBRST enables D or T stops),
  no FSSET/FCSET, no RNEXT pairs with flags (see reject()).
Everything else falls back to the stock interpreter at run time (unknown program or entry pc).

The output is byte-derived from the disc (program code), so it goes to port/build/vu1-native/ (gitignored).

  python3 tools/recomp_vu1_native.py build/SLUS_202.46.elf [--programs param_0023_0002,...] [--all] [--report]
"""
import argparse
import pathlib
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import recomp_vu1_inventory as inventory  # noqa: E402

DEFAULT = ['param_0023_0002', 'param_0025_0002', 'param_0011_0006', 'param_0012_0006', 'param_002b_0002',
           'param_002f_0002', 'param_0031_0002',
           'param_001f_0002', 'param_0027_0002']  # P111: stage 04 (sweep/st04_N.pad)
CODE_SIZE = 0x4000
DESTS = {8: 'x', 4: 'y', 2: 'z', 1: 'w'}

# Latencies the stock core uses for the reads it does not stall (ps2_vu1_lower.cpp / ps2_vu1_core.cpp).
Q_LAT = {0x38: 7, 0x39: 7, 0x3A: 13}
EFU_LAT = {0x70: 11, 0x71: 18, 0x72: 18, 0x73: 24, 0x74: 54, 0x75: 54, 0x76: 12, 0x77: 18, 0x78: 12, 0x79: 29,
           0x7A: 12, 0x7C: 54, 0x7D: 44}
FLAG_LAT = 4


class Reject(Exception):
    pass


def s11(w):
    v = w & 0x7FF
    return v - 0x800 if v & 0x400 else v


def dest(w):
    return (w >> 21) & 0xF


class Pair:
    def __init__(self, pc, lower, upper):
        self.pc, self.lower, self.upper = pc, lower, upper
        self.ibit = bool(upper & 0x80000000)
        self.ebit = bool(upper & 0x40000000)
        self.dbit = bool(upper & 0x10000000)
        self.tbit = bool(upper & 0x08000000)
        self.up = decode_upper(upper)
        self.lo = {'kind': 'loi'} if self.ibit else decode_lower(lower, pc)


def decode_upper(w):
    op = w & 0x3F
    d, ft, fs, fd = dest(w), (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
    u = dict(op=op, dest=d, ft=ft, fs=fs, fd=fd, wvf=None, acc=False, flags=False, q=False, clip=False)
    def fm(kind, t, to_acc=False, flagged=True):
        u.update(kind=kind, t=t, acc=to_acc, flags=flagged and d != 0, q=(t == 'Q'))
        if not to_acc:
            u['wvf'] = (fd, d)
        return u
    if op <= 0x2F:
        bc = op & 3
        groups = {0x00: 'ADD', 0x04: 'SUB', 0x08: 'MADD', 0x0C: 'MSUB', 0x10: 'MAX', 0x14: 'MINI', 0x18: 'MUL'}
        if op < 0x1C:
            k = groups[op & ~3]
            return fm(k, bc, flagged=k not in ('MAX', 'MINI'))
        table = {0x1C: ('MUL', 'Q'), 0x1D: ('MAX', 'I'), 0x1E: ('MUL', 'I'), 0x1F: ('MINI', 'I'), 0x20: ('ADD', 'Q'),
                 0x21: ('MADD', 'Q'), 0x22: ('ADD', 'I'), 0x23: ('MADD', 'I'), 0x24: ('SUB', 'Q'),
                 0x25: ('MSUB', 'Q'), 0x26: ('SUB', 'I'), 0x27: ('MSUB', 'I'), 0x28: ('ADD', 'V'),
                 0x29: ('MADD', 'V'), 0x2A: ('MUL', 'V'), 0x2B: ('MAX', 'V'), 0x2C: ('SUB', 'V'),
                 0x2D: ('MSUB', 'V'), 0x2E: ('OPMSUB', 'V'), 0x2F: ('MINI', 'V')}
        k, t = table[op]
        return fm(k, t, flagged=k not in ('MAX', 'MINI'))
    if op < 0x3C:
        raise Reject(f'reserved upper 0x{w:08x}')
    sp = (w & 3) | ((w >> 4) & 0x7C)
    if sp < 0x10:
        k = ['ADD', 'SUB', 'MADD', 'MSUB'][sp >> 2]
        return fm(k, sp & 3, to_acc=True)
    if 0x10 <= sp <= 0x13:
        u.update(kind='ITOF', shift=[0, 4, 12, 15][sp & 3], wvf=(ft, d))
        return u
    if 0x14 <= sp <= 0x17:
        u.update(kind='FTOI', scale=['1.0f', '16.0f', '4096.0f', '32768.0f'][sp & 3], wvf=(ft, d))
        return u
    acc_ops = {0x18: ('MUL', 0), 0x19: ('MUL', 1), 0x1A: ('MUL', 2), 0x1B: ('MUL', 3), 0x1C: ('MUL', 'Q'),
               0x1E: ('MUL', 'I'), 0x20: ('ADD', 'Q'), 0x21: ('MADD', 'Q'), 0x22: ('ADD', 'I'), 0x23: ('MADD', 'I'),
               0x24: ('SUB', 'Q'), 0x25: ('MSUB', 'Q'), 0x26: ('SUB', 'I'), 0x27: ('MSUB', 'I'),
               0x28: ('ADD', 'V'), 0x29: ('MADD', 'V'), 0x2A: ('MUL', 'V'), 0x2C: ('SUB', 'V'),
               0x2D: ('MSUB', 'V'), 0x2E: ('OPMULA', 'V')}
    if sp in acc_ops:
        k, t = acc_ops[sp]
        return fm(k, t, to_acc=True)
    if sp == 0x1D:
        u.update(kind='ABS', wvf=(ft, d))
        return u
    if sp == 0x1F:
        u.update(kind='CLIP', clip=True)
        return u
    if sp in (0x2F, 0x30):
        u.update(kind='NOP')
        return u
    raise Reject(f'reserved upper special 0x{sp:x}')


def decode_lower(w, pc):
    if w in (0, 0x8000033C):
        return {'kind': 'nop'}
    hi = (w >> 25) & 0x7F
    vft, vfs = (w >> 16) & 31, (w >> 11) & 31
    vit, vis, vid = (w >> 16) & 15, (w >> 11) & 15, (w >> 6) & 15
    d = dest(w)
    imm11 = s11(w)
    L = dict(kind=None, wvi=None, rvi=set(), wvf=None, rvf=set(), delays=False, store=False, branch=None)
    target = (pc + 8 + imm11 * 8) & 0x3FFF
    simple = {0x00: 'lq', 0x01: 'sq', 0x04: 'ilw', 0x05: 'isw', 0x08: 'iaddiu', 0x09: 'isubiu'}
    if hi in simple:
        k = simple[hi]
        L.update(kind=k, d=d, ft=vft, fs=vfs, it=vit, is_=vis, imm=imm11)
        if k == 'lq':
            L.update(rvi={vis}, wvf=(vft, d))
        elif k == 'sq':
            L.update(rvi={vit}, rvf={vfs}, store=True)
        elif k == 'ilw':
            L.update(rvi={vis}, wvi=vit)
        elif k == 'isw':
            L.update(rvi={vis, vit}, store=True)
        else:
            L.update(rvi={vis}, wvi=vit, delays=True, imm=(w & 0x7FF) | ((w >> 10) & 0x7800))
        return L
    if hi in (0x10, 0x12, 0x13):
        L.update(kind={0x10: 'fceq', 0x12: 'fcand', 0x13: 'fcor'}[hi], imm=w & 0xFFFFFF, wvi=1, readclip=True)
        return L
    if hi in (0x11, 0x15):
        raise Reject('FCSET/FSSET')
    if hi in (0x14, 0x16, 0x17):
        L.update(kind={0x14: 'fseq', 0x16: 'fsand', 0x17: 'fsor'}[hi], it=vit,
                 imm=(((w >> 21) & 1) << 11) | (w & 0x7FF), wvi=vit, readstatus=True)
        return L
    if hi in (0x18, 0x1A, 0x1B):
        L.update(kind={0x18: 'fmeq', 0x1A: 'fmand', 0x1B: 'fmor'}[hi], it=vit, is_=vis, rvi={vis}, wvi=vit,
                 readmac=True)
        return L
    if hi == 0x1C:
        L.update(kind='fcget', it=vit, wvi=vit, readclip=True)
        return L
    if hi in (0x20, 0x21):
        L.update(kind='b' if hi == 0x20 else 'bal', it=vit, branch=('b', target))
        if hi == 0x21:
            L['wvi'] = vit
        return L
    if hi in (0x24, 0x25):
        L.update(kind='jr' if hi == 0x24 else 'jalr', is_=vis, it=vit, rvi={vis}, branch=('jr', None))
        if hi == 0x25:
            L['wvi'] = vit
        return L
    conds = {0x28: '==', 0x29: '!=', 0x2C: '<', 0x2D: '>', 0x2E: '<=', 0x2F: '>='}
    if hi in conds:
        two = hi in (0x28, 0x29)
        L.update(kind='bc', cond=conds[hi], is_=vis, it=vit, rvi={vis, vit} if two else {vis}, two=two,
                 branch=('c', target))
        return L
    if hi != 0x40:
        raise Reject(f'reserved lower 0x{w:08x}')
    funct = w & 0x3F
    if funct in (0x30, 0x31, 0x34, 0x35):
        L.update(kind={0x30: 'iadd', 0x31: 'isub', 0x34: 'iand', 0x35: 'ior'}[funct], is_=vis, it=vit, id_=vid,
                 rvi={vis, vit}, wvi=vid, delays=True)
        return L
    if funct == 0x32:
        imm5 = (w >> 6) & 0x1F
        L.update(kind='iaddi', is_=vis, it=vit, imm=imm5 - 32 if imm5 & 0x10 else imm5, rvi={vis}, wvi=vit,
                 delays=True)
        return L
    if funct < 0x3C:
        raise Reject(f'reserved lower 0x{w:08x}')
    sp = (w & 3) | ((w >> 4) & 0x7C)
    fsf, ftf = (w >> 21) & 3, (w >> 23) & 3
    L.update(d=d, ft=vft, fs=vfs, it=vit, is_=vis, fsf=fsf, ftf=ftf)
    if sp == 0x30:
        L.update(kind='move', rvf={vfs}, wvf=(vft, d))
    elif sp == 0x31:
        L.update(kind='mr32', rvf={vfs}, wvf=(vft, d))
    elif sp in (0x34, 0x36):
        L.update(kind='lqi' if sp == 0x34 else 'lqd', rvi={vis}, wvi=vis, wvf=(vft, d), delays=True)
    elif sp in (0x35, 0x37):
        L.update(kind='sqi' if sp == 0x35 else 'sqd', rvi={vit}, wvi=vit, rvf={vfs}, delays=True, store=True)
    elif sp in Q_LAT:
        L.update(kind={0x38: 'div', 0x39: 'sqrt', 0x3A: 'rsqrt'}[sp], qprod=Q_LAT[sp], rvf={vfs, vft})
    elif sp == 0x3B:
        L.update(kind='waitq')
    elif sp == 0x3C:
        L.update(kind='mtir', rvf={vfs}, wvi=vit, delays=True)
    elif sp == 0x3D:
        L.update(kind='mfir', rvi={vis}, wvf=(vft, d))
    elif sp == 0x3E:
        L.update(kind='ilwr', rvi={vis}, wvi=vit)
    elif sp == 0x3F:
        L.update(kind='iswr', rvi={vis, vit}, store=True)
    elif sp in (0x40, 0x41):
        L.update(kind='rnext' if sp == 0x40 else 'rget', wvf=(vft, d))
    elif sp in (0x42, 0x43):
        L.update(kind='rinit' if sp == 0x42 else 'rxor', rvf={vfs})
    elif sp == 0x64:
        L.update(kind='mfp', wvf=(vft, d), readp=True)
    elif sp in (0x68, 0x69):
        L.update(kind='xtop' if sp == 0x68 else 'xitop', wvi=vit)
    elif sp == 0x6C:
        L.update(kind='xgkick', rvi={vis})
    elif sp in EFU_LAT:
        L.update(kind='efu', sp=sp, pprod=EFU_LAT[sp], rvf={vfs})
    elif sp == 0x7B:
        L.update(kind='waitp')
    else:
        raise Reject(f'reserved lower special 0x{sp:x}')
    if L['wvi'] == 0:
        L['wvi'] = None
    return L


class Program:
    def __init__(self, name, mpgs):
        self.name = name
        self.ranges = [(a, c) for a, _, c in mpgs]
        image = bytearray(CODE_SIZE)
        self.valid = set()
        for a, c in self.ranges:
            image[a:a + len(c)] = c
            self.valid.update(range(a, a + len(c), 8))
        self.pairs = {pc: Pair(pc, *struct.unpack_from('<II', image, pc)) for pc in sorted(self.valid)}

    # Dynamic successors of each pair; stop edges are kept apart (pipelines are flushed there).
    def analyse(self):
        P = self.pairs
        def get(pc):
            if pc not in P:
                raise Reject(f'control reaches 0x{pc:x} outside the uploaded code')
            return P[pc]
        bals = [p.pc + 16 for p in P.values() if not p.ibit and p.lo['kind'] in ('bal', 'jalr')]
        entries, seen, succ, stops = {0}, set(), {}, {}
        self.has_dt = False
        work = [0]
        jump_targets = set()
        while work:
            pc = work.pop()
            if pc in seen:
                continue
            seen.add(pc)
            p = get(pc)
            if p.dbit or p.tbit:
                self.has_dt = True  # no-op unless FBRST enables D/T stops; the program then runs on the stock core
            prev = P.get(pc - 8)
            is_delay = prev is not None and pc - 8 in seen | {pc - 8} and prev.lo.get('branch') and not prev.ibit
            outs, stop = [], None
            if p.lo.get('branch'):
                if prev is not None and not prev.ibit and prev.lo.get('branch'):
                    raise Reject(f'branch in delay slot 0x{pc:x}')
                outs = [pc + 8]          # the delay slot always runs
            elif is_delay:
                kind, target = prev.lo['branch']
                nxt = []
                if kind == 'b':
                    nxt = [target]
                elif kind == 'c':
                    nxt = [target, pc + 8]
                else:
                    nxt = bals
                    if not bals:
                        raise Reject('JR without BAL return addresses')
                jump_targets.update(t for t in nxt if t != pc + 8)
                if prev.ebit:
                    stop = nxt
                else:
                    outs = nxt
            elif prev is not None and prev.ebit:
                stop = [pc + 8]
            else:
                outs = [pc + 8]
            if p.ebit:
                if is_delay:
                    raise Reject(f'E bit in a delay slot 0x{pc:x}')
                nxt_pair = get(pc + 8)
                if nxt_pair.ebit or (not nxt_pair.ibit and nxt_pair.lo.get('branch') and not p.lo.get('branch')):
                    raise Reject(f'E-bit delay pair 0x{pc + 8:x} has a branch or E bit')
            succ[pc] = outs
            if stop is not None:
                stops[pc] = stop
                for t in stop:
                    entries.add(t)
                    work.append(t)
            work.extend(outs)
        # A delay slot or E-bit delay pair must not be reachable any other way (its follow-up depends on how).
        for pc in seen:
            prev = P.get(pc - 8)
            special = prev is not None and ((not prev.ibit and prev.lo.get('branch')) or prev.ebit)
            if special and (pc in jump_targets or pc in entries):
                raise Reject(f'delay pair 0x{pc:x} is also a jump target or entry')
        preds = {pc: [] for pc in seen}
        for pc, outs in succ.items():
            for t in outs:
                preds[t].append(pc)
        self.seen, self.succ, self.stops, self.preds, self.entries = seen, succ, stops, preds, entries
        self.bals = bals
        self.check_hazards()
        self.check_kicks()
        self.check_misc()

    def back(self, pc, depth):
        """Yield (pair pc, distance) for pairs up to depth before pc on any path (distance 0 = pc itself)."""
        frontier, seen = [(pc, 0)], set()
        while frontier:
            q, d = frontier.pop()
            if (q, d) in seen:
                continue
            seen.add((q, d))
            yield q, d
            if d < depth:
                frontier.extend((r, d + 1) for r in self.preds[q])

    def check_hazards(self):
        P = self.pairs
        for pc in self.seen:
            p = P[pc]
            lo, up = p.lo, p.up
            reads = []
            if up.get('q'):
                reads.append(('Q', 'upper'))
            if lo.get('readp'):
                reads.append(('P', 'lower'))
            if lo.get('readclip'):
                reads.append(('clip', 'lower'))
            if lo.get('readmac') or lo.get('readstatus'):
                reads.append(('macstatus', 'lower'))
            for res, slot in reads:
                for q, d in self.back(pc, 60):
                    r = P[q]
                    lat = None
                    if res == 'Q' and lo_get(r, 'qprod'):
                        lat = r.lo['qprod']
                    elif res == 'P' and lo_get(r, 'pprod'):
                        lat = r.lo['pprod']
                    elif res == 'clip' and r.up.get('clip'):
                        lat = FLAG_LAT
                    elif res == 'macstatus' and (r.up.get('flags') or lo_get(r, 'qprod')):
                        lat = FLAG_LAT if r.up.get('flags') else r.lo['qprod']
                    if lat is None:
                        continue
                    if d == 0:
                        continue  # same pair: the read precedes the producer, as in the stock core
                    if d < lat:
                        raise Reject(f'{res} read at 0x{pc:x} only {d} pairs after its producer at 0x{q:x} '
                                     f'(latency {lat})')

    def check_kicks(self):
        P = self.pairs
        self.guard = False
        for pc in self.seen:
            if lo_get(P[pc], 'kind') != 'xgkick':
                continue
            # Walk forward to every stop; no store or second kick on the way (the kick pair itself excluded).
            work, seen = [pc], set()
            while work:
                q = work.pop()
                if q in seen:
                    continue
                seen.add(q)
                if q != pc and (lo_get(P[q], 'store') or lo_get(P[q], 'kind') == 'xgkick'):
                    self.guard = True  # P110: checked at run time (kick_hit)
                    return
                work.extend(self.succ.get(q, []))

    def check_misc(self):
        P = self.pairs
        for pc in self.seen:
            p = P[pc]
            for w in (p.up.get('wvf'), p.lo.get('wvf') if not p.ibit else None):
                if w and w[0] == 0 and w[1]:
                    raise Reject(f'VF0 written at 0x{pc:x}')
            # Branch reading a VI the previous pair wrote with delaysNextBranchRead reads the old value. Supported
            # when every dynamic predecessor (stop edges included) agrees, see emit.
            if not p.ibit and p.lo.get('branch') and p.lo['rvi']:
                kinds = set()
                for q in self.all_preds(pc):
                    r = P[q]
                    hit = not r.ibit and r.lo.get('delays') and r.lo.get('wvi') in p.lo['rvi']
                    kinds.add((r.lo['wvi'] if hit else None))
                if len(kinds) > 1:
                    raise Reject(f'branch at 0x{pc:x} reads a VI that only some predecessors just wrote')
                p.backup = kinds.pop() if kinds else None
                if p.backup is not None and pc in self.entries:
                    raise Reject(f'branch at entry 0x{pc:x} reads a VI its predecessor just wrote')
                if p.backup is not None and any(q not in self.preds[pc] for q in self.all_preds(pc)):
                    raise Reject(f'branch at 0x{pc:x} reads a VI written just before an E-bit stop')

    def all_preds(self, pc):
        out = list(self.preds.get(pc, []))
        out += [q for q, ts in self.stops.items() if pc in ts]
        return out


def lo_get(p, key):
    return None if p.ibit else p.lo.get(key)


# ---------------------------------------------------------------------------------------------------------------
def tsel(t):
    return {'Q': 'vu1n::TQ', 'I': 'vu1n::TI', 'V': 'vu1n::TV'}.get(t, str(t))


def emit_upper(p):
    u = p.up
    k = u['kind']
    d = u['dest']
    if k == 'NOP' or (d == 0 and k != 'CLIP'):
        return [], []
    pre, post = [], []
    if k in ('ADD', 'SUB', 'MADD', 'MSUB', 'MUL', 'MAX', 'MINI', 'OPMSUB', 'OPMULA'):
        pre.append(f'float u[4]; vu1n::Flags uf; vu1n::fmac<vu1n::{k}, {tsel(u["t"])}, {d}>(v, {u["fs"]}, {u["ft"]}, u, uf);')
        post.append(f'vu1n::commit<{d}>(v.acc, u);' if u['acc'] else f'vu1n::commit<{d}>(v.vf[{u["fd"]}], u);')
        if u['flags']:
            post.append('vu1n::commit_flags(v, uf);')
    elif k == 'ITOF':
        pre.append(f'float u[4]; vu1n::itof<{d}>(v, {u["fs"]}, {u["shift"]}, u);')
        post.append(f'vu1n::commit<{d}>(v.vf[{u["ft"]}], u);')
    elif k == 'FTOI':
        pre.append(f'float u[4]; vu1n::ftoi<{d}>(v, {u["fs"]}, {u["scale"]}, u);')
        post.append(f'vu1n::commit<{d}>(v.vf[{u["ft"]}], u);')
    elif k == 'ABS':
        pre.append(f'float u[4]; vu1n::vabs<{d}>(v, {u["fs"]}, u);')
        post.append(f'vu1n::commit<{d}>(v.vf[{u["ft"]}], u);')
    elif k == 'CLIP':
        pre.append(f'const uint32_t uc = vu1n::clip_flags(v, {u["fs"]}, {u["ft"]});')
        post.append('vu1n::commit_clip(v, uc);')
    else:
        raise Reject(f'upper {k}')
    return pre, post


def emit_lower(prog, p):
    """Lower op on the pre-pair state (upper results are still in temporaries). Returns (code, branch cond)."""
    if p.ibit:
        return [], None
    L = p.lo
    k = L['kind']
    vi = lambda r: '0' if r == 0 else f'v.vi[{r}]'
    def setvi(r, expr):
        return [] if not r else [f'v.vi[{r}] = vu1n::s16({expr});']
    up_w = p.up.get('wvf')
    def lower_vf_ok(reg):  # an upper write to the same VF register suppresses the lower write (stock core)
        return not (up_w and up_w[1] and up_w[0] == reg)
    d = L.get('d', 0)
    out = []
    if k in ('nop', 'waitq', 'waitp'):
        return [], None
    if k == 'lq':
        if lower_vf_ok(L['ft']) and d:
            out.append(f'vu1n::lq<{d}>(v, {L["ft"]}, vu1n::addr_imm({vi(L["is_"])}, {L["imm"]}));')
    elif k == 'sq':
        out.append(guarded(prog, f'vu1n::addr_imm({vi(L["it"])}, {L["imm"]})', f'vu1n::sq<{d}>(v, v.vf[{L["fs"]}], a);'))
    elif k == 'ilw':
        out += setvi(L['it'], f'vu1n::ilw<{d or 1}>(v, vu1n::addr_imm({vi(L["is_"])}, {L["imm"]}))')
    elif k == 'isw':
        out.append(guarded(prog, f'vu1n::addr_imm({vi(L["is_"])}, {L["imm"]})', f'vu1n::isw<{d}>(v, {vi(L["it"])}, a);'))
    elif k == 'iaddiu':
        out += setvi(L['it'], f'{vi(L["is_"])} + {L["imm"]}')
    elif k == 'isubiu':
        out += setvi(L['it'], f'{vi(L["is_"])} - {L["imm"]}')
    elif k == 'fceq':
        out.append(f'v.vi[1] = (v.clip & 0xFFFFFFu) == 0x{L["imm"]:x}u ? 1 : 0;')
    elif k == 'fcand':
        out.append(f'v.vi[1] = (v.clip & 0x{L["imm"]:x}u) != 0 ? 1 : 0;')
    elif k == 'fcor':
        out.append(f'v.vi[1] = ((v.clip | 0x{L["imm"]:x}u) & 0xFFFFFFu) == 0xFFFFFFu ? 1 : 0;')
    elif k == 'fcget':
        out += setvi(L['it'], 'static_cast<int32_t>(v.clip & 0x0FFFu)')
    elif k == 'fseq':
        out += setvi(L['it'], f'(v.status & 0xFFFu) == 0x{L["imm"]:x}u ? 1 : 0')
    elif k == 'fsand':
        out += setvi(L['it'], f'static_cast<int32_t>(v.status & 0x{L["imm"]:x}u)')
    elif k == 'fsor':
        out += setvi(L['it'], f'static_cast<int32_t>((v.status & 0xFFFu) | 0x{L["imm"]:x}u)')
    elif k in ('fmeq', 'fmand', 'fmor'):
        m = f'static_cast<uint32_t>(static_cast<uint16_t>({vi(L["is_"])}))'
        e = {'fmeq': f'(v.mac & 0xFFFFu) == {m} ? 1 : 0', 'fmand': f'static_cast<int32_t>(v.mac & {m})',
             'fmor': f'static_cast<int32_t>(v.mac | {m})'}[k]
        out += setvi(L['it'], e)
    elif k in ('b', 'bal', 'jr', 'jalr', 'bc'):
        if k in ('bal', 'jalr'):
            out += setvi(L['it'], f'{(p.pc + 16) // 8}')
    elif k in ('iadd', 'isub', 'iand', 'ior'):
        op = {'iadd': '+', 'isub': '-', 'iand': '&', 'ior': '|'}[k]
        out += setvi(L['id_'], f'{vi(L["is_"])} {op} {vi(L["it"])}')
    elif k == 'iaddi':
        out += setvi(L['it'], f'{vi(L["is_"])} + ({L["imm"]})')
    elif k == 'move':
        if lower_vf_ok(L['ft']) and d:
            out.append(f'{{ float t[4]; std::memcpy(t, v.vf[{L["fs"]}], 16); vu1n::commit<{d}>(v.vf[{L["ft"]}], t); }}')
    elif k == 'mr32':
        s = L['fs']
        if lower_vf_ok(L['ft']) and d:
            out.append(f'{{ float t[4] = {{v.vf[{s}][1], v.vf[{s}][2], v.vf[{s}][3], v.vf[{s}][0]}}; '
                       f'vu1n::commit<{d}>(v.vf[{L["ft"]}], t); }}')
    elif k in ('lqi', 'lqd'):
        r = L['is_']
        if k == 'lqd' and r:
            out.append(f'v.vi[{r}] = vu1n::s16(v.vi[{r}] - 1);')
        if lower_vf_ok(L['ft']) and d:
            out.append(f'vu1n::lq<{d}>(v, {L["ft"]}, vu1n::addr_reg({vi(r)}));')
        if k == 'lqi' and r:
            out.append(f'v.vi[{r}] = vu1n::s16(v.vi[{r}] + 1);')
    elif k in ('sqi', 'sqd'):
        r = L['it']
        if k == 'sqd' and r:
            out.append(f'v.vi[{r}] = vu1n::s16(v.vi[{r}] - 1);')
        out.append(guarded(prog, f'vu1n::addr_reg({vi(r)})', f'vu1n::sq<{d}>(v, v.vf[{L["fs"]}], a);'))
        if k == 'sqi' and r:
            out.append(f'v.vi[{r}] = vu1n::s16(v.vi[{r}] + 1);')
    elif k == 'div':
        out.append(f'vu1n::vdiv(v, v.vf[{L["fs"]}][{L["fsf"]}], v.vf[{L["ft"]}][{L["ftf"]}]);')
    elif k == 'sqrt':
        out.append(f'vu1n::vsqrt(v, v.vf[{L["ft"]}][{L["ftf"]}]);')
    elif k == 'rsqrt':
        out.append(f'vu1n::vrsqrt(v, v.vf[{L["fs"]}][{L["fsf"]}], v.vf[{L["ft"]}][{L["ftf"]}]);')
    elif k == 'mtir':
        out += setvi(L['it'], f'static_cast<int32_t>(vu1n::f_bits(v.vf[{L["fs"]}][{L["fsf"]}]) & 0xFFFFu)')
    elif k == 'mfir':
        if lower_vf_ok(L['ft']) and d:
            out.append(f'{{ const int32_t t0 = vu1n::s16({vi(L["is_"])} & 0xFFFF); float t[4]; std::memcpy(&t[0], &t0, 4); '
                       f't[1] = t[2] = t[3] = t[0]; vu1n::commit<{d}>(v.vf[{L["ft"]}], t); }}')
    elif k == 'ilwr':
        out += setvi(L['it'], f'vu1n::ilw<{d or 1}>(v, vu1n::addr_reg({vi(L["is_"])}))')
    elif k == 'iswr':
        out.append(guarded(prog, f'vu1n::addr_reg({vi(L["is_"])})', f'vu1n::isw<{d}>(v, {vi(L["it"])}, a);'))
    elif k == 'mfp':
        if lower_vf_ok(L['ft']) and d:
            out.append(f'{{ const float t[4] = {{v.p, v.p, v.p, v.p}}; vu1n::commit<{d}>(v.vf[{L["ft"]}], t); }}')
    elif k == 'xtop':
        out += setvi(L['it'], 'static_cast<int32_t>(v.top & 0x3FFu)')
    elif k == 'xitop':
        out += setvi(L['it'], 'static_cast<int32_t>(v.itop & 0x3FFu)')
    elif k == 'xgkick':
        if getattr(prog, 'guard', False):
            out.append(f'if (!vu1n::xgkick(v, {vi(L["is_"])})) return -1;')
        else:
            out.append(f'vu1n::xgkick(v, {vi(L["is_"])});')
    else:
        raise Reject(f'lower {k} not translated')
    return out, None


def guarded(prog, addr, store):
    """A store; in a kick-guarded program (P110) it first checks the running kick (return -1: stock core)."""
    check = 'if (vu1n::kick_hit(v, a)) return -1; ' if getattr(prog, 'guard', False) else ''
    return f'{{ const uint32_t a = {addr}; {check}{store} }}'


def branch_read(p, r):
    if r == 0:
        return '0'
    if getattr(p, 'backup', None) == r:
        return 'bk'
    return f'v.vi[{r}]'


def emit_program(prog, index):
    P = prog.pairs
    fn = f'prog{index}'
    lines = [f'// {prog.name}: {len(prog.seen)} reachable pairs, entries ' +
             ', '.join(f'0x{e:x}' for e in sorted(prog.entries)),
             f'static int {fn}(vu1n::Ctx &v, uint32_t pc) {{',
             '    bool taken = false; uint32_t jr = 0; int32_t bk = 0; (void)taken; (void)jr; (void)bk;',
             '    uint32_t next = 0;',
             '    switch (pc) {']
    lines += [f'    case 0x{e:x}: goto L{e:04x};' for e in sorted(prog.entries)]
    lines += ['    default: return 0;', '    }']
    if prog.has_dt:
        lines.insert(3, '    if (v.dt_enabled) return 0;  // D/T bits in the code stop the stock core when enabled')
    labels = set(prog.entries)
    for outs in prog.succ.values():
        labels.update(outs)
    for pc in sorted(prog.seen):
        p = P[pc]
        prev = P.get(pc - 8)
        lines.append(f'L{pc:04x}:  // {describe(p)}')
        body = ['++v.pairs;']
        pre, post = emit_upper(p)
        lower, _ = emit_lower(prog, p)
        # Old value for the next pair's branch read (delaysNextBranchRead), when that branch needs it.
        nxt = P.get(pc + 8)
        for q in prog.succ.get(pc, []):
            b = P[q]
            if getattr(b, 'backup', None) is not None and not p.ibit and p.lo.get('wvi') == b.backup and p.lo.get('delays'):
                body.append(f'bk = v.vi[{b.backup}];')
                break
        L = None if p.ibit else p.lo
        if L and L.get('branch'):
            kind, target = L['branch']
            if L['kind'] == 'bc':
                a = branch_read(p, L['is_'])
                b = branch_read(p, L['it']) if L['two'] else '0'
                body.append(f'taken = static_cast<int16_t>({a}) {L["cond"]} static_cast<int16_t>({b});')
                body.append(f'if (taken) v.branchTarget = 0x{target:x}, v.branchDelay = 0;')
            elif kind == 'b':
                body.append(f'v.branchTarget = 0x{target:x}; v.branchDelay = 0;')
            else:
                body.append(f'jr = (static_cast<uint32_t>(static_cast<uint16_t>({branch_read(p, L["is_"])})) * 8u) & 0x3FFFu; '
                            'v.branchTarget = jr; v.branchDelay = 0;')
        body += pre + lower + post
        if p.ibit:
            body.append(f'v.i = vu1n::nop_(vu1n::bits_f(0x{p.lower:08x}u)); /* LOI */')
        lines.append('    { ' + ' '.join(body) + ' }')
        # Control after this pair.
        if prev is not None and not prev.ibit and prev.lo.get('branch') and pc in prog.seen and (pc - 8) in prog.seen:
            kind, target = prev.lo['branch']
            if kind == 'b':
                dst = f'0x{target:x}'
                if prev.ebit:
                    lines.append(f'    next = {dst}; goto stop;')
                else:
                    lines.append(f'    goto L{target:04x};')
            elif kind == 'c':
                if prev.ebit:
                    lines.append(f'    next = taken ? 0x{target:x} : 0x{pc + 8:x}; goto stop;')
                else:
                    lines.append(f'    if (taken) goto L{target:04x};')
            else:
                if prev.ebit:
                    lines.append('    next = jr; goto stop;')
                else:
                    cases = ' '.join(f'case 0x{t:x}: goto L{t:04x};' for t in sorted(set(prog.bals)))
                    lines.append(f'    switch (jr) {{ {cases} default: v.escape_pc = jr; next = jr; goto stop; }}')
        elif prev is not None and prev.ebit and (pc - 8) in prog.seen:
            lines.append(f'    next = 0x{pc + 8:x}; goto stop;')
        elif pc + 8 not in prog.seen and (not p.lo.get('branch') if not p.ibit else True):
            if not (prev is not None and prev.ebit):
                lines.append(f'    v.escape_pc = 0x{pc + 8:x}; next = 0x{pc + 8:x}; goto stop;  // unreachable')
    lines += ['stop:', '    return static_cast<int>(next) + 1;', '}', '']
    return lines


def describe(p):
    return f'0x{p.lower:08x} 0x{p.upper:08x}' + (' E' if p.ebit else '') + (' I' if p.ibit else '')


def generate(elf, names, report=False):
    symbols, funcs = inventory.read_symbols(ROOT / 'config/symbol_addrs.txt')
    rows = {r['name']: r for r in inventory.descriptors(elf, symbols, funcs)}
    names = names or sorted(rows)
    accepted, results = [], []
    for name in names:
        prog = Program(name, rows[name]['mpgs'])
        try:
            prog.analyse()
            for pc in prog.seen:  # translation errors count as rejections too
                emit_upper(prog.pairs[pc]); emit_lower(prog, prog.pairs[pc])
            accepted.append(prog)
            results.append((name, 'native', f'{len(prog.seen)} pairs' + (', kick guard' if prog.guard else '')))
        except Reject as e:
            results.append((name, 'stock', str(e)))
    out = ['// Generated by tools/recomp_vu1_native.py (P92) from the flib shader descriptors; do not edit or commit.',
           '// Byte-derived from the game code: port/build only.', '']
    for i, prog in enumerate(accepted):
        for j, (a, c) in enumerate(prog.ranges):
            out.append(f'static const uint8_t prog{i}_code{j}[{len(c)}] = {{' +
                       ','.join(str(b) for b in c) + '};')
        out.append(f'static const Range prog{i}_ranges[] = {{' +
                   ', '.join(f'{{0x{a:x}, {len(c)}, prog{i}_code{j}}}' for j, (a, c) in enumerate(prog.ranges)) + '};')
        out += emit_program(prog, i)
    out.append('static const Program kPrograms[] = {')
    out += [f'    {{"{p.name}", prog{i}_ranges, {len(p.ranges)}, prog{i}, {"true" if p.guard else "false"}}},'
            for i, p in enumerate(accepted)]
    if not accepted:
        out.append('    {nullptr, nullptr, 0, nullptr, false},')
    out.append('};')
    out.append(f'static constexpr int kProgramCount = {len(accepted)};')
    return '\n'.join(out) + '\n', results


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('elf')
    ap.add_argument('--programs', help='comma-separated descriptor names (default: the P68-path programs)')
    ap.add_argument('--all', action='store_true', help='try every descriptor')
    ap.add_argument('--out', default=str(ROOT / 'port/build/vu1-native/vu1_programs.inc'))
    ap.add_argument('--report', action='store_true', help='print the verdict per program')
    a = ap.parse_args(argv)
    names = None if a.all else (a.programs.split(',') if a.programs else DEFAULT)
    text, results = generate(a.elf, names)
    out = pathlib.Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    if not out.exists() or out.read_text() != text:
        out.write_text(text)
    for name, verdict, why in results:
        if a.report or verdict == 'stock':
            print(f'{name}: {verdict} ({why})')
    print(f'{sum(v == "native" for _, v, _ in results)} of {len(results)} programs translated -> {out}')


if __name__ == '__main__':
    main()
