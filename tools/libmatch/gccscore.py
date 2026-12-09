#!/usr/bin/env python3
"""Byte-exact ee-gcc scorer: compile C drafts, apply their relocations at the function's real address and compare
every word with the splat .s (gcccmp.py drops branch targets and most address offsets; this does not).
Usage: gccscore.py TU FN DRAFT.c [-v]            score one draft
       gccscore.py --installed [--list FILE]     re-verify tools/libmatch/{adx,sdk}/*.c
Flags come from the draft's first line, `/* TU/FN ee-gcc2.9-991111 -O2 -G0 */`; default `-O2 -G0`.
`ee-gcc2.9-991111+as2.96` compiles with 2.9 but assembles with ee-gcc2.96's gas, which moves a volatile load/store
into the next branch, jal or jr delay slot (Sony libdma, libgraph and libcdvd code needs it).
Symbol addresses come from build/SLUS_202.46.elf (or $GCCSCORE_ELF, a copy that a running ninja cannot replace). References to the draft's own data sections (string literals,
jump tables, file statics) have no known address: those fields are masked and counted, and read-only data is compared
with the ELF's bytes at the address the target uses."""
import os, re, struct, subprocess, sys, tempfile
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gcccmp  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'try/scratch/libgcc_work'
NAME = 'cvs2_gccscore'
DEFAULT = ('ee-gcc2.9-991111', '-O2 -G0')


def container():
    if subprocess.run(['docker', 'exec', NAME, 'true'], capture_output=True).returncode == 0:
        return
    WORK.mkdir(parents=True, exist_ok=True)
    subprocess.run(['docker', 'run', '-d', '--rm', '--name', NAME, '--platform', 'linux/amd64', '-v',
                    f'{gcccmp.CCDIR}:/cc:ro', '-v', f'{WORK}:/w', 'eegcc', 'sleep', 'infinity'], capture_output=True)


def flags_of(text):
    m = re.search(r'(ee-gcc[\w.\-]+(?:\+as2\.96)?)\s+(-[^*]+?)\s*\*/', text.split('\n', 1)[0])
    return (m.group(1), m.group(2)) if m else DEFAULT


def compile_c(text, stem):
    """(object path, '') or (None, error)."""
    cc, flags = flags_of(text)
    if not re.fullmatch(r'[\w.\-=, ]+', flags):
        return None, f'bad flags {flags!r}'
    d = Path(tempfile.mkdtemp(prefix=stem + '_', dir=WORK))
    os.chmod(d, 0o777)
    (d / 'a.c').write_text(text)
    cc, _, newer = cc.partition('+')
    cmd = gcccmp.gcc_cmd(cc, flags, 'a.c', 'a.o')
    if newer:
        cmd = cmd.replace(f'-B/cc/{cc}/ee/bin/', '-B/cc/ee-gcc2.96/ee/bin/')
    r = subprocess.run(['docker', 'exec', NAME, 'sh', '-c',
                        f'cd /w/{d.name} && {cmd}'], capture_output=True, text=True)
    return (d / 'a.o', '') if r.returncode == 0 and (d / 'a.o').exists() else (None, r.stderr or r.stdout)


def target_words(asm):
    """(address, [words]) from splat's `/* off vram BYTES */` comments, trailing nops dropped."""
    w = re.findall(r'^\s*/\*\s*\w+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/', Path(asm).read_text(), re.M)
    words = [struct.unpack('<I', bytes.fromhex(b))[0] for _, b in w]
    while words and words[-1] == 0:
        words.pop()
    return int(w[0][0], 16), words


class Elf:
    """The parts of a little-endian ELF32 this tool needs: sections, symbols (name, value, type, section), REL entries."""
    def __init__(self, path):
        d = self.d = Path(path).read_bytes()
        off, = struct.unpack_from('<I', d, 32)
        size, num, stri = struct.unpack_from('<3H', d, 46)
        self.sh = [struct.unpack_from('<10I', d, off + i * size) for i in range(num)]
        self.names = [self.string(self.sh[stri], h[0]) for h in self.sh]
        tab = next(h for h in self.sh if h[1] == 2)
        self.syms = []
        for o in range(tab[4], tab[4] + tab[5], 16):
            n, v, _, info, _, shndx = struct.unpack_from('<3I2BH', d, o)
            self.syms.append((self.string(self.sh[tab[6]], n), v, info & 15, shndx))

    def string(self, sec, n):
        return self.d[sec[4] + n:self.d.index(b'\0', sec[4] + n)].decode('latin1')

    def data(self, i):
        return self.d[self.sh[i][4]:self.sh[i][4] + self.sh[i][5]]

    def relocs(self, i):
        """(offset, type, symbol index) of the REL section for section i, in file order."""
        for h in self.sh:
            if h[1] == 9 and h[7] == i:
                for o in range(h[4], h[4] + h[5], 8):
                    off, info = struct.unpack_from('<2I', self.d, o)
                    yield off, info & 255, info >> 8


    def at(self, addr, n):
        """n bytes of memory image at addr (None outside loaded data)."""
        for h in self.sh:
            if h[2] & 2 and h[1] != 8 and h[3] <= addr and addr + n <= h[3] + h[5]:
                return self.d[h[4] + addr - h[3]:h[4] + addr - h[3] + n]
        return None


def symbols(elf):
    """{name: {addresses}}; the ELF itself is kept under the key '' for the literal check."""
    image = Elf(elf)
    out = {'': image}
    for name, value, _, shndx in image.syms:
        if name and shndx:
            out.setdefault(name, set()).add(value)
    return out


def sx(v, bits=16):
    return (v & ((1 << bits) - 1)) - ((v & (1 << (bits - 1))) << 1)


def linked(obj, fn, addr, syms):
    """(words, masks, unknown symbols): fn's words relocated as if linked at addr."""
    e = Elf(obj)
    me = [s for s in e.syms if s[0] == fn and 0 < s[3] < 0xFF00]
    if not me:
        return None, None, [f'{fn} not defined']
    _, base, _, sec = me[0]
    data = e.data(sec)
    end = min([s[1] for s in e.syms if s[3] == sec and s[2] == 2 and s[1] > base] or [len(data)])
    words = list(struct.unpack(f'<{(end - base) // 4}I', data[base:end - (end - base) % 4]))
    masks, unknown, hi, local = [0xFFFFFFFF] * len(words), [], [], []
    for off, t, y in e.relocs(sec):
        i = (off - base) // 4
        if not 0 <= i < len(words):
            continue
        name, value, typ, shndx = e.syms[y]
        issec = typ == 3
        if issec and shndx == sec:
            cand = [addr - base]
        elif name in syms and not issec and not name.startswith('@'):  # @N: MWCC's own switch tables and literals
            cand = sorted(syms[name])
        else:
            cand = []
            if not 0 < shndx < 0xFF00:
                unknown.append(name)
        if t == 5:
            hi.append((i, y))
        elif t == 6:
            lo = sx(words[i])
            mine = [h for h, k in hi if k == y]
            hi = [h for h in hi if h[1] != y]
            for h in mine:
                if cand:
                    v = cand[0] + ((words[h] & 0xFFFF) << 16) + lo
                    words[h] = words[h] & 0xFFFF0000 | ((v + 0x8000) >> 16) & 0xFFFF
                else:
                    masks[h] = 0xFFFF0000
                    local.append((h, i, shndx, value + ((words[h] & 0xFFFF) << 16) + lo))
            if cand:
                words[i] = words[i] & 0xFFFF0000 | (cand[0] + lo) & 0xFFFF
            else:
                masks[i] = 0xFFFF0000
        elif t == 4:
            if cand:
                v = cand[0] + ((words[i] & 0x3FFFFFF) << 2)
                words[i] = words[i] & 0xFC000000 | (v >> 2) & 0x3FFFFFF
            else:
                masks[i] = 0xFC000000
        elif t in (7, 8):
            gp = min(syms.get('_gp', {0}))
            if cand and gp:
                words[i] = words[i] & 0xFFFF0000 | (cand[0] + sx(words[i]) - gp) & 0xFFFF
            else:
                masks[i] = 0xFFFF0000
        else:
            unknown.append(f'reloc type {t}')
    for h, _ in hi:
        unknown.append(f'unpaired HI16 at {h * 4:#x}')
    while words and words[-1] == 0:
        words.pop()
    linked.local = (e, sec, addr - base, local)
    return words, masks[:len(words)], unknown


def literal_errors(want, syms):
    """Read-only data of the last linked() draft (strings, jump tables, constants) that differs from the ELF's bytes at
    the address the target code uses. File statics in .data/.bss are not compared."""
    e, text, delta, local = linked.local
    bad = []
    for h, i, sec, off in local:
        if not e.names[sec].startswith(('.rodata', '.rdata', '.lit')):
            continue
        at = ((want[h] & 0xFFFF) << 16) + sx(want[i])
        data, rel = e.data(sec), {o: y for o, t, y in e.relocs(sec) if t == 2}
        if off in rel:
            mine = b''
            while off + len(mine) in rel and (not mine or len(mine) < 4096):
                o = off + len(mine)
                v, = struct.unpack_from('<I', data, o)
                mine += struct.pack('<I', (v + delta + e.syms[rel[o]][1]) & 0xFFFFFFFF if e.syms[rel[o]][3] == text else 0)
            n = len(mine)
            real = syms[''].at(at, n) or b''
            k = next((j for j in range(0, n, 4) if mine[j:j + 4] != real[j:j + 4]), n)
            if k < n:
                bad.append(f'jump table entry {k // 4} at {at + k:#x}')
            continue
        op = want[i] >> 26
        n = {0x37: 8, 0x35: 8, 0x31: 4, 0x23: 4}.get(op) or data.find(b'\0', off) + 1 - off
        if n > 0 and data[off:off + n] != syms[''].at(at, n):
            bad.append(f'literal {data[off:off + min(n, 40)]!r}, target {at:#x} has {(syms[""].at(at, max(n, 40)) or b"")[:60]!r}')
    return bad


def compare(want, got, masks):
    """Indexes of differing words (a length difference counts every extra word)."""
    n = max(len(want), len(got))
    return [i for i in range(n) if i >= len(want) or i >= len(got) or (want[i] ^ got[i]) & masks[i]]


def score(asm, text, fn, syms, verbose=False):
    """(ok, message)."""
    o, err = compile_c(text, fn)
    if not o:
        return False, 'COMPILE ERROR\n' + err[:1500]
    addr, want = target_words(asm)
    got, masks, unknown = linked(o, fn, addr, syms)
    if got is None or unknown:
        return False, f'UNRESOLVED {unknown}' if got is None else 'UNRESOLVED ' + ' '.join(map(str, unknown)) + \
            f' (insn diff={gcccmp.diff_count(gcccmp.target(str(asm)), gcccmp.objdump_fns(str(o)).get(fn, []))[0]})'
    bad = compare(want, got, masks)
    if not bad and (lit := literal_errors(want, syms)):
        return False, 'diff=1 LITERAL MISMATCH ' + '; '.join(lit[:4])
    if not bad:
        m = sum(x != 0xFFFFFFFF for x in masks)
        return True, 'MATCH' + (f' ({m} local-data fields masked)' if m else '')
    n, d = gcccmp.diff_count(gcccmp.target(str(asm)), gcccmp.objdump_fns(str(o)).get(fn, []))
    msg = f'diff={n} words={len(bad)} size {len(got)}/{len(want)}'
    if not n:
        msg += ' (same instructions; wrong symbol, offset or branch target at ' + \
            ' '.join(f'{addr + i * 4:#x}:want {want[i]:08x} got {got[i]:08x}' if i < min(len(want), len(got)) else hex(i)
                     for i in bad[:6]) + ')'
    return False, msg + ('\n' + '\n'.join(d[:90]) if verbose and n else '')


def main(argv):
    container()
    syms = symbols(os.environ.get('GCCSCORE_ELF') or ROOT / 'build/SLUS_202.46.elf')
    if '--installed' in argv:
        bad = total = 0
        for p in sorted((ROOT / 'tools/libmatch').glob('[as]d[xk]/*.c')):
            a = sorted((ROOT / 'asm/nonmatchings').glob(f'*/{p.stem}.s'))
            ok, msg = score(a[0], p.read_text(), p.stem, syms) if a else (False, 'no asm')
            total += 1
            bad += not ok
            if not ok:
                print(p.parent.name, p.stem, msg[:300].replace('\n', ' '))
        print(f'{total - bad}/{total} byte-exact')
        return bool(bad)
    v = '-v' in argv
    tu, fn, draft = [a for a in argv if a != '-v']
    ok, msg = score(ROOT / f'asm/nonmatchings/{tu}/{fn}.s', Path(draft).read_text(), fn, syms, v)
    print(f'{tu}/{fn}: {msg}')
    return not ok


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
