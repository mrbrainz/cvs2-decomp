#!/usr/bin/env python3
"""Project-wide and session progress for the dashboard (R31). Read-only, cached.

Inventory (denominator): STT_FUNC symbols inside the code segment of the local
build ELF (build/SLUS_202.46.elf, byte-identical to the disc when `ninja` passes);
fallback: the per-TU "# N funcs" comments that tools/find_files.py wrote into
config/cvs2.yaml. Remaining = INCLUDE_ASM lines in src/*.c. Both are rescanned only
when file mtimes change. No build, git write or model call is made.

  match_progress.py            print project inventory and committed-match series JSON
"""
import json
from pathlib import Path
import re
import statistics
import struct
import subprocess
from datetime import datetime, timedelta, timezone

from match_telemetry import COUNTED, aggregate, kind, known

ROOT = Path(__file__).resolve().parents[1]
ELF = 'build/SLUS_202.46.elf'
YAML = 'config/cvs2.yaml'
TEXT = (0x100000, 0x36B080)  # main vram 0x100000 .. first non-c subsegment (0x26B100 file)
SERIES = re.compile(r'\(([\d,]+) INCLUDE_ASM')
RANGES = {'1h': timedelta(hours=1), '24h': timedelta(days=1), '7d': timedelta(days=7)}
_cache = {}


def elf_functions(path):
    """STT_FUNC symbols in TEXT from an ELF32 little-endian symtab."""
    d = path.read_bytes()
    shoff, = struct.unpack_from('<I', d, 0x20)
    size, count = struct.unpack_from('<HH', d, 0x2e)
    for i in range(count):
        sh = struct.unpack_from('<IIIIIIIIII', d, shoff + i * size)
        if sh[1] == 2:  # SHT_SYMTAB
            return sum(1 for j in range(sh[5] // 16)
                       if struct.unpack_from('<B', d, sh[4] + j * 16 + 12)[0] & 0xf == 2
                       and TEXT[0] <= struct.unpack_from('<I', d, sh[4] + j * 16 + 4)[0] < TEXT[1])
    raise ValueError('no symtab')


def cached(key, stamp, compute):
    if key not in _cache or _cache[key][0] != stamp:
        _cache[key] = (stamp, compute())
    return _cache[key][1]


def scope(per_tu, asm):
    """Functions, INCLUDE_ASM and matched for a set of TUs; percent only when counts exist."""
    functions = sum(per_tu.values())
    remaining = sum(asm.get(tu, 0) for tu in per_tu)
    return dict(tus=len(per_tu), functions=functions, include_asm=remaining, matched=functions - remaining,
                percent=round(100 * (functions - remaining) / functions, 2) if functions else None)


def inventory(root=None):
    """Game-code progress is the headline; libraries and the whole ELF are context.
    Game vs library uses candidates.LIB (the `candidates.py --game` rule)."""
    from candidates import LIB
    root = root or ROOT
    sources = sorted((root / 'src').glob('*.c'))
    stamp = tuple(p.stat().st_mtime_ns for p in sources)
    asm = cached(('asm', root), stamp, lambda: {p.stem: len(re.findall(
        r'^INCLUDE_ASM\(', p.read_text(errors='replace'), re.M)) for p in sources})
    remaining = sum(asm.values())
    elf, yaml = root / ELF, root / YAML
    try:
        per_tu = cached(('yaml', root), yaml.stat().st_mtime_ns, lambda: {
            m.group(1): int(m.group(2)) for m in re.finditer(r', c, (\w+)\]\s+# (\d+) funcs', yaml.read_text())})
    except OSError:
        per_tu = {}
    total, source, stamp_of = None, None, None
    try:
        total = cached(('elf', root), elf.stat().st_mtime_ns, lambda: elf_functions(elf))
        source, stamp_of = f'{ELF} STT_FUNC symbols in .text', elf
    except (OSError, ValueError, struct.error):
        if per_tu:
            total = sum(per_tu.values())
            source, stamp_of = f'{YAML} per-TU "# N funcs" comments (find_files.py)', yaml
    out = dict(include_asm=remaining, tus=len(sources), functions=total, source=source,
               revision=head(root), scanned=None, matched=None, percent=None, game=None, library=None,
               uncounted_tus=sorted(set(asm) - set(per_tu)),
               split_source=f'{YAML} per-TU counts; library = tools/candidates.py LIB' if per_tu else None)
    if stamp_of is not None:
        out['scanned'] = datetime.fromtimestamp(stamp_of.stat().st_mtime, timezone.utc).isoformat()
    if total:
        out.update(matched=total - remaining, percent=round(100 * (total - remaining) / total, 2))
    if per_tu:
        out['game'] = scope({t: n for t, n in per_tu.items() if not LIB.match(t)}, asm)
        out['library'] = scope({t: n for t, n in per_tu.items() if LIB.match(t)}, asm)
    return out


def head(root):
    """Current commit from .git files (no subprocess); None outside a checkout."""
    try:
        git = root / '.git'
        ref = (git / 'HEAD').read_text().strip()
        if ref.startswith('ref: '):
            path = git / ref[5:]
            if path.exists():
                return path.read_text().strip()[:7]
            packed = (git / 'packed-refs').read_text()
            return next(l.split()[0][:7] for l in packed.splitlines() if l.endswith(' ' + ref[5:]))
        return ref[:7]
    except (OSError, StopIteration):
        return None


def commit_series(root=None):
    """[(iso time, commit, INCLUDE_ASM)] newest first, from commit messages; cached by HEAD."""
    root = root or ROOT
    def compute():
        try:
            log = subprocess.run(['git', '-C', str(root), 'log', '--format=%h%x09%cI%x09%s'],
                                 capture_output=True, text=True, timeout=10, stdin=subprocess.DEVNULL)
        except (OSError, subprocess.TimeoutExpired):
            return []
        out = []
        for line in log.stdout.splitlines():
            commit, when, subject = (line.split('\t', 2) + ['', ''])[:3]
            m = SERIES.search(subject)
            if m:
                out.append(dict(time=when, commit=commit, include_asm=int(m.group(1).replace(',', ''))))
        return out
    return cached(('series', root), head(root), compute)


def parse_time(value):
    try:
        t = datetime.fromisoformat(value)
        return t if t.tzinfo else t.replace(tzinfo=timezone.utc)
    except (TypeError, ValueError):
        return None


def session(rows, tasks, series, range_='all', run=None, now=None):
    """Attempt/commit statistics for a time range and/or run id. Untimed rows are only in 'all'."""
    now = now or datetime.now(timezone.utc)
    since = now - RANGES[range_] if range_ in RANGES else None
    def keep(row):
        if run and (row.get('run_id') or 'legacy') != run:
            return False
        t = parse_time(row.get('time'))
        return since is None or (t is not None and t >= since)
    picked = [r for r in rows if keep(r)]
    counted = [r for r in picked if kind(r) in COUNTED]
    walls = [r['wall_s'] for r in counted if known(r.get('wall_s'))]
    tiers, coverage = aggregate(picked)
    committed = {}
    for t in tasks:
        for h in t['history']:
            when = parse_time(h.get('time'))
            if h.get('event') in ('integrated', 'hand-integrated') and (since is None or (when and when >= since)):
                committed[t['target']] = max(committed.get(t['target'], ''), h.get('time') or '')
    in_range = [s for s in series if since is None or (parse_time(s['time']) or now) >= since]
    before = (series[-1] if series else None) if since is None else next(
        (s for s in series if parse_time(s['time']) and parse_time(s['time']) < since), None)
    delta = (before['include_asm'] - series[0]['include_asm']) if (series and before) else None
    return dict(range=range_, run=run, since=since.isoformat() if since else None, records=len(picked),
                untimed=sum(1 for r in rows if parse_time(r.get('time')) is None),
                attempts=len(counted), targets=len({r.get('target') for r in counted}),
                wall_s=round(sum(walls), 1), median_wall_s=statistics.median(walls) if walls else None,
                unknown_wall=len(counted) - len(walls),
                known_cost=sum(1 for r in counted if known(r.get('cost_usd'))),
                cost_usd=round(sum(r['cost_usd'] for r in counted if known(r.get('cost_usd'))), 6),
                known_tokens=sum(1 for r in counted if known(r.get('tokens_in')) and known(r.get('tokens_out'))),
                coverage=coverage, tiers=tiers,
                queue_committed=len(committed),  # distinct targets; repeat events not recounted
                commits=len(in_range), include_asm_delta=delta,
                series=in_range[:60])


def runs(rows):
    """Run ids newest first; rows without one are grouped as 'legacy'."""
    seen = {}
    for r in rows:
        seen[r.get('run_id') or 'legacy'] = max(seen.get(r.get('run_id') or 'legacy', ''), r.get('time') or '')
    return [k for k, _ in sorted(seen.items(), key=lambda kv: kv[1], reverse=True)][:50]


if __name__ == '__main__':
    print(json.dumps(dict(inventory=inventory(), series=commit_series()[:5]), indent=1))
