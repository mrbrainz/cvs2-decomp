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
from zoneinfo import ZoneInfo

from match_telemetry import COUNTED, aggregate, kind, known

ROOT = Path(__file__).resolve().parents[1]
ELF = 'build/SLUS_202.46.elf'
YAML = 'config/cvs2.yaml'
TEXT = (0x100000, 0x36B080)  # main vram 0x100000 .. first non-c subsegment (0x26B100 file)
SERIES = re.compile(r'\((?:[\d,]+ -> )?([\d,]+) game INCLUDE_ASM')  # game code only; older whole-tree counts are not comparable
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


def function_symbols(path):
    """Only ELF symbol metadata; never expose bytes or infer missing names."""
    d = path.read_bytes()
    if d[:6] != b'\x7fELF\x01\x01':
        raise ValueError('expected ELF32 little endian')
    shoff, = struct.unpack_from('<I', d, 0x20)
    size, count = struct.unpack_from('<HH', d, 0x2e)
    sections = [struct.unpack_from('<IIIIIIIIII', d, shoff+i*size) for i in range(count)]
    for sh in sections:
        if sh[1] != 2:
            continue
        strings = sections[sh[6]]
        names = d[strings[4]:strings[4]+strings[5]]
        out = []
        for j in range(sh[5] // 16):
            name, address, _, info, _, _ = struct.unpack_from('<IIIBBH', d, sh[4]+j*16)
            if info & 15 == 2 and TEXT[0] <= address < TEXT[1]:
                label = names[name:].split(b'\0', 1)[0].decode('utf-8', 'replace') if name else ''
                out.append(dict(address=address, name=label or None))
        return sorted(out, key=lambda f: f['address'])
    raise ValueError('no symtab')


def function_map(tasks, root=None, now=None):
    """Mtime-cached ROM-order inventory; cheap queue overlays remain live."""
    from bisect import bisect_right
    from library import load as load_library
    lib_tus, lib_fn = load_library(root or ROOT)
    root = root or ROOT
    now = now or datetime.now(timezone.utc)
    paths = [root / ELF, root / YAML, *sorted((root / 'src').glob('*.c'))]
    stamp = tuple((str(p), p.stat().st_mtime_ns, p.stat().st_size) if p.exists() else (str(p), None) for p in paths)
    def scan():
        try:
            symbols = function_symbols(root / ELF)
            ranges = [(int(m[1], 16)+0x100000-0x80, m[2]) for m in re.finditer(
                r'\[0x([0-9A-Fa-f]+), c, (\w+)\]', (root / YAML).read_text())]
            starts = [a for a, _ in ranges]
            asm = {p.stem: set(re.findall(r'^INCLUDE_ASM\([^\n]*,\s*(\w+)\s*\);', p.read_text(), re.M))
                   for p in paths[2:]}
            functions = []
            for f in symbols:
                index = bisect_right(starts, f['address'])-1
                tu = ranges[index][1] if index >= 0 else None
                name = f['name']
                state = ('asm' if name in asm[tu] else 'matched') if tu in asm and name else 'unknown'
                is_lib = bool((tu and tu in lib_tus) or (lib_fn and name and lib_fn.match(name)))
                functions.append(dict(**f, tu=tu, target=f'{tu}/{name}' if tu and name else None,
                                      library=is_lib, state=state))
            return dict(functions=functions, error=None)
        except (OSError, ValueError, IndexError, struct.error) as e:
            return dict(functions=[], error='Function mapping unavailable: local ELF symbols or TU ranges unreadable.')
    base = cached(('function_map', root), stamp, scan)
    queue = {t['target']: t for t in tasks}
    today = now.astimezone(ZoneInfo('Europe/London')).date()
    functions = []
    for f in base['functions']:
        state = f['state']
        task = queue.get(f['target'])
        if task and state == 'asm':
            state = 'active' if task.get('status') in ('claimed', 'running', 'integrating', 'verified') else 'queued' if task.get('status') == 'available' else state
        if task and state == 'matched' and any(h.get('event') in ('integrated', 'hand-integrated') and
                (t := parse_time(h.get('time'))) and t <= now and t.astimezone(ZoneInfo('Europe/London')).date() == today
                for h in task.get('history', [])):
            state = 'matched-today'
        functions.append(dict(f, state=state))
    inv = inventory(root)
    reconciliation = {}
    for label, library in (('game', False), ('library', True), ('whole', None)):
        selected = functions if label == 'whole' else [f for f in functions if f['library'] == library and f['tu'] not in inv['uncounted_tus']]
        expected = inv if label == 'whole' else inv.get(label)
        reconciliation[label] = dict(mapped=len(selected), expected=expected['functions'] if expected else None,
            asm=sum(f['state'] in ('asm', 'queued', 'active') for f in selected),
            expected_asm=expected['include_asm'] if expected else None)
    return dict(functions=functions, reconciliation=reconciliation, error=base['error'],
        note='ELF symbols ordered by address; splat file offsets + 0xFFF80 define TU ranges. Source state is not a fresh build verification. Matched today uses timed queue integration evidence only; unlogged matches cannot be dated. Unknown mappings are labelled; no synthetic cells fill count gaps.')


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
    Game vs library uses config/library_tus.txt (tools/library.py)."""
    from library import load as load_library
    lib_tus, lib_fn = load_library(root or ROOT)
    lib = lib_tus
    root = root or ROOT
    sources = sorted((root / 'src').glob('*.c'))
    stamp = tuple((p.name, p.stat().st_mtime_ns, p.stat().st_size) for p in sources)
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
               split_source=f'{YAML} per-TU counts; library = config/library_tus.txt' if per_tu else None)
    if stamp_of is not None:
        out['scanned'] = datetime.fromtimestamp(stamp_of.stat().st_mtime, timezone.utc).isoformat()
    if total:
        out.update(matched=total - remaining, percent=round(100 * (total - remaining) / total, 2))
    if per_tu:
        if lib_fn and source == f'{ELF} STT_FUNC symbols in .text':
            from bisect import bisect_right
            ranges = [(int(m[1], 16)+0x100000-0x80, m[2]) for m in re.finditer(
                r'\[0x([0-9A-Fa-f]+), c, (\w+)\]', yaml.read_text())]
            starts = [a for a, _ in ranges]
            asm_names = {p.stem: set(re.findall(r'^INCLUDE_ASM\([^\n]*,\s*(\w+)\s*\);', p.read_text(), re.M))
                         for p in sources}
            uncounted = set(out['uncounted_tus'])
            g_tus, l_tus = set(), set()
            g_fn = g_asm = l_fn = l_asm = ug_asm = ul_asm = 0
            for f in cached(('elf_syms', root), elf.stat().st_mtime_ns, lambda: function_symbols(elf)):
                idx = bisect_right(starts, f['address']) - 1
                tu = ranges[idx][1] if idx >= 0 else None
                name = f['name']
                is_lib = bool((tu and tu in lib_tus) or (lib_fn and name and lib_fn.match(name)))
                is_asm = bool(tu in asm_names and name in asm_names[tu])
                if tu in uncounted:
                    if is_asm:
                        if is_lib: ul_asm += 1
                        else: ug_asm += 1
                    continue
                if is_lib:
                    if tu: l_tus.add(tu)
                    l_fn += 1
                    if is_asm: l_asm += 1
                else:
                    if tu: g_tus.add(tu)
                    g_fn += 1
                    if is_asm: g_asm += 1
            out['game'] = dict(tus=len(g_tus), functions=g_fn, include_asm=g_asm, matched=g_fn - g_asm,
                               percent=round(100 * (g_fn - g_asm) / g_fn, 2) if g_fn else None)
            out['library'] = dict(tus=len(l_tus), functions=l_fn, include_asm=l_asm, matched=l_fn - l_asm,
                                  percent=round(100 * (l_fn - l_asm) / l_fn, 2) if l_fn else None)
            out['uncounted_asm'] = dict(game=ug_asm, library=ul_asm)
        else:
            out['game'] = scope({t: n for t, n in per_tu.items() if t not in lib}, asm)
            out['library'] = scope({t: n for t, n in per_tu.items() if t in lib}, asm)
            # INCLUDE_ASM in TUs without a function count (e.g. crt0): in neither scope above, so
            # game + library + these = whole tree
            extra = {t: n for t, n in asm.items() if t not in per_tu}
            out['uncounted_asm'] = dict(game=sum(n for t, n in extra.items() if t not in lib),
                                        library=sum(n for t, n in extra.items() if t in lib))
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


def match_changes(root=None, now=None):
    """Recent first-parent committed INCLUDE_ASM reductions; no patch text is served."""
    from library import load as load_library
    lib_tus, lib_fn = load_library(root or ROOT)
    lib = lib_tus
    root = root or ROOT
    now = now or datetime.now(timezone.utc)
    def compute():
        try:
            result = subprocess.run(['git', '-C', str(root), 'log', '--first-parent',
                '--diff-merges=first-parent', '--since=' + (now - timedelta(days=3)).isoformat(),
                '--format=CHANGE:%H%x09%cI', '--no-ext-diff', '--no-renames', '--unified=0',
                '-G', '^INCLUDE_ASM\\(', '-p', '--', 'src/*.c'],
                capture_output=True, text=True, timeout=10, stdin=subprocess.DEVNULL)
        except (OSError, subprocess.TimeoutExpired):
            return None
        if result.returncode:
            return None
        changes, current, game = [], None, False
        for line in result.stdout.splitlines():
            if line.startswith('CHANGE:'):
                commit, when = line[7:].split('\t', 1)
                current = dict(commit=commit, time=when, game_delta=0, total_delta=0)
                changes.append(current)
                game = False
            elif line.startswith('diff --git '):
                path = line.rsplit(' b/', 1)[-1]
                game = path.startswith('src/') and Path(path).stem not in lib
            elif current is not None and line.startswith(('-INCLUDE_ASM(', '+INCLUDE_ASM(')):
                delta = 1 if line[0] == '-' else -1
                current['total_delta'] += delta
                if game:
                    current['game_delta'] += delta
        return changes
    return cached(('changes', root), (head(root), now.date()), compute)


def headlines(rows, tasks, changes, now=None, zone='Europe/London'):
    """Unfiltered overview: local day spend/change, rolling 24-hour committed pace."""
    now = now or datetime.now(timezone.utc)
    since = now - timedelta(hours=24)
    today = now.astimezone(ZoneInfo(zone)).replace(hour=0, minute=0, second=0, microsecond=0)
    timed = [(r, parse_time(r.get('time'))) for r in (changes or [])]
    bins = [dict(time=(since + timedelta(hours=i)).isoformat(), matches=0) for i in range(24)]
    daily = pace = 0
    for record, when in timed:
        if when is None or when > now:
            continue
        if when >= today:
            daily += record['game_delta']
        if when >= since:
            i = min(23, int((when - since).total_seconds() // 3600))
            bins[i]['matches'] += max(0, record['game_delta'])
            pace += max(0, record['game_delta'])
    attempts = [r for r in rows if kind(r) in COUNTED and
                (t := parse_time(r.get('time'))) is not None and today <= t <= now]
    costs = [r['cost_usd'] for r in attempts if known(r.get('cost_usd')) and r['cost_usd'] >= 0]
    active = [t for t in tasks if t.get('status') in ('claimed', 'running', 'integrating', 'verified')]
    return dict(game_today=daily if changes is not None else None,
                pace=pace if changes is not None else None, hours=bins if changes is not None else [],
                active=len(active), owners=sorted({t.get('owner') or 'unknown owner' for t in active}),
                cost_usd=round(sum(costs), 6) if costs else None,
                known_cost=len(costs), unknown_cost=len(attempts)-len(costs), attempts=len(attempts),
                untimed=sum(1 for r in rows if kind(r) in COUNTED and parse_time(r.get('time')) is None),
                timezone=zone, today=today.isoformat(), since=since.isoformat())


def runs(rows):
    """Run ids newest first; rows without one are grouped as 'legacy'."""
    seen = {}
    for r in rows:
        seen[r.get('run_id') or 'legacy'] = max(seen.get(r.get('run_id') or 'legacy', ''), r.get('time') or '')
    return [k for k, _ in sorted(seen.items(), key=lambda kv: kv[1], reverse=True)][:50]


if __name__ == '__main__':
    print(json.dumps(dict(inventory=inventory(), series=commit_series()[:5]), indent=1))
