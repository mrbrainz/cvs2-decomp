#!/usr/bin/env python3
"""P218: does a release package hold data from the game disc? Give it the packages, or single files or folders.

  release_check.py PACKAGE...              compare every file inside with your disc folder (default disc/), locally
                                           before publishing. Lists the byte runs in common of --min bytes or more
  release_check.py --no-disc PACKAGE...    the part that needs no disc, for CI: no disc file packed (by name, or a PBP
                                           section that is for disc data), and no piece of the ELF's data block
                                           (hashes of 64-byte windows every 2 KB, port/tools/release_anchors.txt)
  release_check.py --write-anchors         write that file from disc/SLUS_202.46

Both check names and PBP sections. Exit 0: nothing found. 1: something found that the allow list does not accept. 2: cannot
tell (a package type it cannot open, or no disc).

Packages are opened all the way down: folders (.app), zip, tar, gz/bz2/xz and PSP EBOOT.PBP sections. A type it cannot
look into (.dmg, .msi, .deb, .rpm, .AppImage, .7z, encrypted PSP code) is exit 2: check the folder it is made from.
Disc side: every file of the disc, and the Meltw-packed parts of AFS02 unpacked. Not seen: data stored in a changed
form (recoded images or sound, other compression, files a program embeds compressed), and runs made only of 12-byte
pieces with fewer than 4 different bytes (zeros, flag tables).

--objects WASM_OUT names the source file of each run (the wasm build's folder, e.g. try/scratch/p130/wasm).
Function and data names the game took over from the ELF's symbol table (or share with the IRX files) are counted, not
findings: that table is not loaded data (--names lists them). So are runs under 96 bytes in the ELF's code or the IRX
files: a PSP build is MIPS code too, and compilers save and restore registers the same way. So are runs that only count (1, 2, 3, ... as bytes, halfwords or words), which unrelated tables share.
--allow FILE: accepted places (default port/tools/release_allow.txt, the user's decision of 2026-12-07 for the desktop
packages), one `PLACE START END comment` line each: PLACE is ELF (START and END are addresses) or a
disc file's path (offsets), both in hex. A run is accepted when its bytes, less zeros at its ends, lie inside one.
Add a place only when the user accepts it. A PLACE with spaces (an unpacked part, 'PS2/AFS02.AFS #260 unpacked') writes
them as %20. --suggest FILE appends such a line for each run not accepted, for review: copy only the ones the user accepts."""
import argparse
import bisect
import bz2
import collections
import gzip
import hashlib
import io
import lzma
import multiprocessing
import os
import pathlib
import re
import struct
import sys
import tarfile
import zipfile
import zlib

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path[:0] = [str(HERE), str(ROOT / 'tools')]
import data_init     # noqa: E402
import guest_image   # noqa: E402

ANCHORS = HERE / 'release_anchors.txt'
CHUNK = 12            # an informative aligned piece of a release file: every run of 2 * CHUNK - 1 bytes holds one
ALLOW = HERE / 'release_allow.txt'
WINDOW, STEP = 64, 2048
DISC_NAME = re.compile(r'(SLUS_\d{3}\.\d\d(\.elf)?|SYSTEM\.CNF|0FLIST\.DIR|FONT8_8\.TM2|IOPRP\d+\.IMG|USBDRV\.CNF|'
                       r'guest_image\.bin|relocs\.elf|.*\.(AFS|IRX|ISO|ADX|TM2))$', re.I)
OPAQUE = re.compile(r'.*\.(dmg|pkg|msi|deb|rpm|appimage|7z|rar|cab)$', re.I)
PBP = ('PARAM.SFO', 'ICON0.PNG', 'ICON1.PMF', 'PIC0.PNG', 'PIC1.PNG', 'SND0.AT3', 'DATA.PSP', 'DATA.PSAR')
PBP_OURS = ('PARAM.SFO', 'DATA.PSP')   # the others hold disc data (port/psp/tools/check_release_eboot.py)


class Unknown(Exception):
    pass


# ---- release side

def members(name, data):
    """[(name, bytes)] of the files in a package file, opened all the way down."""
    if OPAQUE.match(name) or data[:4] == b'~PSP':
        raise Unknown('%s: cannot look inside this type; check the folder it is made from' % name)
    if data[:4] == b'PK\3\4':
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            return [m for i in z.infolist() if not i.is_dir() for m in members(name + '/' + i.filename, z.read(i))]
    for magic, unpack in ((b'\x1f\x8b', gzip.decompress), (b'BZh', bz2.decompress), (b'\xfd7zXZ\0', lzma.decompress)):
        if data.startswith(magic):
            return members(re.sub(r'\.(gz|bz2|xz)$', '', re.sub(r'\.tgz$', '.tar', name)), unpack(data))
    if data[257:262] == b'ustar':
        with tarfile.open(fileobj=io.BytesIO(data)) as t:
            return [m for i in t if i.isfile() for m in members(name + '/' + i.name, t.extractfile(i).read())]
    if data[:4] == b'\0PBP' and len(data) >= 40:
        at = [*struct.unpack_from('<8I', data, 8), len(data)]
        return [m for i, n in enumerate(PBP) if at[i + 1] > at[i] for m in members(name + '/' + n, data[at[i]:at[i + 1]])]
    return [(name, data)]


def release_files(paths):
    out = []
    for path in map(pathlib.Path, paths):
        if not path.exists():
            raise Unknown('no such file: %s' % path)
        files = sorted(p for p in path.rglob('*') if p.is_file()) if path.is_dir() else [path]
        for p in files:
            out += members(str(p.relative_to(path.parent)), p.read_bytes())
    if not out:
        raise Unknown('no files in %s' % ' '.join(map(str, paths)))
    return out


def informative(piece):
    return len(set(piece)) >= 4


# ---- the part without the disc

def anchor_lines(block):
    """`crc32 sha256` of the block's informative windows."""
    for at in range(0, len(block) - WINDOW + 1, STEP):
        w = block[at:at + WINDOW]
        if len(set(w)) >= 16:
            yield '%08x %s' % (zlib.crc32(w), hashlib.sha256(w).hexdigest())


def load_anchors(path=ANCHORS):
    with open(path) as f:
        rows = [line.split() for line in f if line.strip() and line[0] != '#']
    return {int(crc, 16): sha for crc, sha in rows}


def anchor_hits(data, anchors):
    """Offsets of data that hold a window of the ELF's data block."""
    crc32, hits = zlib.crc32, []
    view = memoryview(data)
    for i in range(len(data) - WINDOW + 1):
        sha = anchors.get(crc32(view[i:i + WINDOW]))
        if sha and hashlib.sha256(view[i:i + WINDOW]).hexdigest() == sha:
            hits.append(i)
    return hits


def no_disc_problems(files, anchors):
    out = []
    for name, data in files:
        parts = name.split('/')
        if DISC_NAME.match(parts[-1]):
            out.append('%s: a file of the disc, by its name' % name)
        if len(parts) > 1 and re.search(r'\.PBP$', parts[-2], re.I) and parts[-1] in PBP and parts[-1] not in PBP_OURS:
            out.append('%s: a PBP section for disc data (%d bytes)' % (name, len(data)))
        hits = anchor_hits(data, anchors) if anchors else []
        if hits:
            out.append("%s: %d pieces of the ELF's data block, first at 0x%X" % (name, len(hits), hits[0]))
    return out


# ---- the comparison with the disc

def unpacked(d, name, depth=0):
    """(name, bytes) of the Meltw-packed data in an AFS entry: the entry itself, or the parts of its offset table."""
    import tex
    m = tex.try_melt(d)
    if m and len(m) > 256:
        yield name + ' unpacked', bytes(m)
    offs = tex.offset_table(d) if depth < 3 else None
    ends = sorted({o for o in offs or () if o} | {len(d)})
    for i, o in enumerate(offs or ()):
        if o and o < len(d):
            yield from unpacked(d[o:ends[bisect.bisect_right(ends, o)]], '%s_%d' % (name, i), depth + 1)


def afs_entries(data):
    """[(index, offset, size)]"""
    if data[:4] != b'AFS\0':
        return []
    n, = struct.unpack_from('<I', data, 4)
    return [(i, *struct.unpack_from('<II', data, 8 + 8 * i)) for i in range(n)]


def disc_files(disc):
    disc = pathlib.Path(disc)
    elf = disc / 'SLUS_202.46'
    if not elf.is_file() or not (disc / 'PS2').is_dir():
        raise Unknown('no disc folder at %s (SLUS_202.46 and PS2/): pass --disc, or --no-disc for the part without it' % disc)
    for folder, _dirs, names in os.walk(disc, followlinks=True):   # a worktree's disc/PS2 can be a link
        for n in sorted(names):
            if not n.startswith('.'):
                p = pathlib.Path(folder, n)
                yield str(p.relative_to(disc)), p.read_bytes()


def build_index(files):
    """{informative aligned piece: [(file number, offset)]}, at most 8 places each."""
    index = {}
    for k, (_name, data) in enumerate(files):
        for i in range(0, len(data) - CHUNK + 1, CHUNK):
            piece = data[i:i + CHUNK]
            if informative(piece):
                at = index.setdefault(piece, [])
                if len(at) < 8:
                    at.append((k, i))
    return index


def common(a, i, b, j):
    """How far a and b agree before and after the equal pieces at i and j."""
    s = 0
    while i > s and j > s and a[i - s - 1] == b[j - s - 1]:
        s += 1
    e = CHUNK
    while i + e < len(a) and j + e < len(b) and a[i + e] == b[j + e]:
        e += 1
    return s, e


def scan(data, start, end, files, index, least):
    """[(length, file number, offset in it, offset in data)] for disc bytes data[start:end]."""
    runs, i = [], start
    end = min(end, len(data) - CHUNK + 1)
    while i < end:
        places = index.get(data[i:i + CHUNK])
        if places is None:
            i += 1
            continue
        step = 1
        for k, j in places:
            s, e = common(data, i, files[k][1], j)
            if s + e >= least:
                runs.append((s + e, k, j - s, i - s))
                step = max(step, e - CHUNK + 1)
        i += step
    return runs


JOB = None   # (files, index, least, [disc blobs]) inherited by forked workers


def scan_job(job):
    blob, start, end = job
    files, index, least, blobs = JOB
    return [(*r, blob) for r in scan(blobs[blob][1], start, end, files, index, least)]


def compare(files, blobs, least, part=4 << 20):
    """[(length, file number, offset, disc blob number, offset)], longest first; no run lies inside a longer one."""
    global JOB
    JOB = (files, build_index(files), least, blobs)
    jobs = [(b, i, i + part) for b, (_n, d) in enumerate(blobs) for i in range(0, len(d), part)]
    if 'fork' in multiprocessing.get_all_start_methods() and len(jobs) > 8:
        with multiprocessing.get_context('fork').Pool(min(6, os.cpu_count() or 1)) as pool:
            found = [r for rs in pool.imap_unordered(scan_job, jobs, 4) for r in rs]
    else:
        found = [r for j in jobs for r in scan_job(j)]
    found.sort(key=lambda r: (-r[0], r[1], r[2], r[4], r[3]))
    kept, out = {}, []
    for n, k, at, disc_at, blob in found:
        if not any(a <= at and at + n <= b for a, b in kept.setdefault(k, [])):
            kept[k].append((at, at + n))
            out.append((n, k, at, blob, disc_at))
    return out


ELF_BIAS = 0x100000 - 0x80          # address - file offset of SLUS_202.46's one loaded segment (config/cvs2.yaml)
ELF_LOADED = 0x3F1F00 - ELF_BIAS    # file offset where it ends; symbol names follow


CODE_RUN = 96                       # shorter runs in the disc's MIPS code are compiler habits, not copies


def is_short_code(name, at, n):
    return n < CODE_RUN and (name.startswith('MODULES/') or (name == 'SLUS_202.46' and at < guest_image.LO - ELF_BIAS))


def is_counting(run):
    """Equal steps between bytes, halfwords or words, less zeros at the ends and one cut value on each side."""
    run = run.strip(b'\0')
    for code, width in (('B', 1), ('H', 2), ('I', 4)):
        for shift in range(width):
            n = (len(run) - shift) // width
            words = struct.unpack_from('<%d%s' % (n, code), run, shift)[1:-1]
            if n >= 5 and len({b - a for a, b in zip(words, words[1:])}) == 1:
                return True
    return False


def is_names(name, at, run):
    """Identifiers of the ELF's symbol table or of an IRX file."""
    return ((name == 'SLUS_202.46' and at >= ELF_LOADED) or name.startswith('MODULES/')) and bool(
        re.fullmatch(rb'[\w.\0]+', run))


def load_allowed(path):
    out = []
    with open(path) as f:
        for line in f:
            if line.strip() and line[0] != '#':
                place, start, end = line.split()[:3]
                place = place.replace('%20', ' ')
                bias = ELF_BIAS if place == 'ELF' else 0
                out.append(('SLUS_202.46' if place == 'ELF' else place, int(start, 16) - bias, int(end, 16) - bias))
    return out


def is_allowed(name, at, run, allowed):
    start, end = at + len(run) - len(run.lstrip(b'\0')), at + len(run.rstrip(b'\0'))
    return any(n == name and a <= start and end <= b for n, a, b in allowed)


def disc_place(name, data, at, elf_names):
    """Where a run lies on the disc: an ELF symbol, an AFS entry or a file offset."""
    if name == 'SLUS_202.46' and at >= ELF_LOADED:
        return 'ELF symbol names'
    if name == 'SLUS_202.46':
        address = at + ELF_BIAS
        i = bisect.bisect_right(elf_names, (address, '~')) - 1
        return 'ELF 0x%06X' % address + (' %s+0x%X' % (elf_names[i][1], address - elf_names[i][0]) if i >= 0 else '')
    for i, off, size in afs_entries(data):
        if off <= at < off + size:
            return '%s #%d+0x%X' % (name, i, at - off)
    return '%s+0x%X' % (name, at)


# ---- where our copy comes from

def object_sources(folder):
    """[(source file, object bytes)] of a wasm build folder."""
    folder, out = pathlib.Path(folder), []
    for o in sorted([*folder.glob('*.o'), *folder.glob('*/*.o')]):
        stem = o.stem
        where = {'game': 'src/%s.c', 'shims': 'port/shims/%s.c', 'libm': 'port/third_party/newlib (%s.c)'}.get(o.parent.name)
        if not where:
            where = ('port/game/%s.c' if (HERE.parent / 'game' / (stem + '.c')).exists() else
                     'port/tools/%s.c' if (HERE / (stem + '.c')).exists() else 'generated %s.c')
        out.append((where % stem, o.read_bytes()))
    return out


def source_of(run, sources):
    """The sources whose object holds the run, or most of its pieces (a run can span two objects' data)."""
    whole = [n for n, d in sources if run in d]
    if not whole:
        pieces = [run[i:i + CHUNK] for i in range(0, len(run) - CHUNK + 1, 4) if informative(run[i:i + CHUNK])]
        score = [(sum(p in d for p in pieces), n) for n, d in sources]
        best = max(score, default=(0, ''))[0]
        whole = ['%s (part)' % n for s, n in score if s == best and s]
    ours = [n for n in whole if not n.startswith('generated')] or whole
    return ', '.join(ours[:3]) + (' and %d more' % (len(ours) - 3) if len(ours) > 3 else '') if ours else ''


def printable(b):
    return repr(b[:32].decode('latin-1')) if sum(32 <= c < 127 for c in b) >= 0.8 * len(b) else b[:12].hex(' ')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('packages', nargs='*')
    ap.add_argument('--no-disc', action='store_true')
    ap.add_argument('--write-anchors', action='store_true')
    ap.add_argument('--disc', default=ROOT / 'disc')
    ap.add_argument('--min', type=int, default=24, help='shortest run to report (default 24, at least %d)' % (2 * CHUNK - 1))
    ap.add_argument('--objects', help='wasm build folder, to name the source file of each run')
    ap.add_argument('--names', action='store_true', help='list the shared function and data names')
    ap.add_argument('--allow', default=ALLOW, help='file of accepted places')
    ap.add_argument('--suggest', help='append an allow line for each run not accepted to this file (review before use)')
    ap.add_argument('--anchors', default=ANCHORS, help=argparse.SUPPRESS)
    o = ap.parse_args(argv)
    if o.min < 2 * CHUNK - 1:
        ap.error('--min must be at least %d' % (2 * CHUNK - 1))
    if o.write_anchors:
        elf, segs = data_init.load_elf(str(pathlib.Path(o.disc, 'SLUS_202.46')))
        block = guest_image.block(elf, segs)[:guest_image.initialised(segs)]
        with open(o.anchors, 'w') as f:
            f.write('# GENERATED by port/tools/release_check.py --write-anchors: crc32 and sha256 of %d-byte windows, every\n'
                    "# %d bytes, of SLUS-20246's data block. Hashes only.\n" % (WINDOW, STEP))
            f.writelines(line + '\n' for line in anchor_lines(block))
        return 0
    if not o.packages:
        ap.error('name a package, file or folder')
    try:
        files = release_files(o.packages)
        print('release_check: %d files, %d bytes unpacked' % (len(files), sum(len(d) for _, d in files)))
        problems = no_disc_problems(files, load_anchors(o.anchors) if o.no_disc else None)
        for p in problems:
            print('FOUND ' + p)
        if o.no_disc:
            print('release_check: %s (the part without the disc)' % ('FAIL' if problems else 'OK'))
            return 1 if problems else 0
        blobs = list(disc_files(o.disc))
        for name, data in list(blobs):
            for i, off, size in afs_entries(data) if name.upper().endswith('AFS02.AFS') else ():
                blobs += unpacked(data[off:off + size], '%s #%d' % (name, i))
    except (Unknown, zipfile.BadZipFile, tarfile.TarError, OSError, EOFError, lzma.LZMAError) as e:
        print('release_check: cannot tell: %s' % e, file=sys.stderr)
        return 2
    print('release_check: disc side %d files and unpacked parts, %d bytes' % (len(blobs), sum(len(d) for _, d in blobs)))
    allowed = load_allowed(o.allow)
    symbols = ROOT / guest_image.SYMBOLS
    names = sorted((a, n) for n, (a, _f, _s) in data_init.load_symbols(symbols).items()) if symbols.exists() else []
    sources = object_sources(o.objects) if o.objects else []
    groups, accepted, shared, code, counting = collections.defaultdict(list), 0, [], [], []
    for n, k, at, blob, disc_at in compare(files, blobs, o.min):
        run = files[k][1][at:at + n]
        if is_names(blobs[blob][0], disc_at, run):
            shared.append((n, run))
            continue
        if is_short_code(blobs[blob][0], disc_at, n):
            code.append(n)
            continue
        if is_counting(run):
            counting.append(n)
            continue
        if is_allowed(blobs[blob][0], disc_at, run, allowed):
            accepted += 1
            continue
        if o.suggest:
            name = blobs[blob][0]
            lo, hi = disc_at + len(run) - len(run.lstrip(b'\0')), disc_at + len(run.rstrip(b'\0'))
            bias = ELF_BIAS if name == 'SLUS_202.46' else 0
            with open(o.suggest, 'a') as f:
                f.write('%s %X %X  %s: %s\n' % ('ELF' if bias else name.replace(' ', '%20'), lo + bias, hi + bias,
                        os.path.basename(files[k][0]), disc_place(*blobs[blob], disc_at, names)))
        group = source_of(run, sources) if sources and n < 65536 and b'[boot]' in files[k][1] else ''   # the game, not SDL
        groups[group or files[k][0]].append((n, '%6d  %s+0x%X  = %s  %s' % (
            n, files[k][0], at, disc_place(*blobs[blob], disc_at, names), printable(run))))
    for group, rows in sorted(groups.items(), key=lambda g: -sum(n for n, _ in g[1])):
        print('%s: %d runs, %d bytes, longest %d' % (group, len(rows), sum(n for n, _ in rows), rows[0][0]))
        for _, text in rows:
            print('  ' + text)
    if shared:
        print('function and data names: %d runs, %d bytes, longest %d (not findings)'
              % (len(shared), sum(n for n, _ in shared), shared[0][0]))
        for n, run in shared if o.names else ():
            print('  %6d  %s' % (n, run.decode('latin-1').replace('\0', ' ')))
    if code:
        print("short runs in the disc's code: %d, longest %d (not findings)" % (len(code), code[0]))
    if counting:
        print('runs that only count: %d, longest %d (not findings)' % (len(counting), counting[0]))
    left = sum(map(len, groups.values()))
    print('release_check: %s: %d runs of %d bytes or more not accepted, %d accepted, %d other findings'
          % ('FAIL' if left or problems else 'OK', left, o.min, accepted, len(problems)))
    return 1 if left or problems else 0


if __name__ == '__main__':
    sys.exit(main())
