#!/usr/bin/env python3
"""R162: Function Workbench backend for the dashboard app. One function: its C, the original instructions, a
compile-and-diff through tucmp.py, look-alikes and callee signatures, a permuter run, and promotion to src/.

  match_workbench.py load|compile|refs     JSON request on stdin ({target, text?}), one JSON object on stdout
  match_workbench.py permute TU/FN --draft FILE --work NEWDIR --result FILE [--time S] [-j N]
  match_workbench.py promote TU/FN --draft FILE --result FILE [--row-owner NAME]

Source always means git HEAD, as in tucmp.py. A function that is still INCLUDE_ASM is compared with its splat .s and
the draft goes through the integration splice. A function already in C has no .s: its definition is replaced in place,
and the target is the committed function's own code, accepted only when every word equals disc/SLUS_202.46 (fields
the linker fills are skipped; the byte-identical build covers those). Assembly stays in try/cache/workbench (gitignored).
Promotion is match_queue_integrate.py: draft gate, tucmp, queue lock, free Match row, full-ELF equality, one target.
"""
import argparse
import difflib
import hashlib
import json
import os
import re
import sqlite3
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
BASE = 0xFFF80  # vaddr = file offset + BASE (config/cvs2.yaml)
TARGET = re.compile(r'[A-Za-z0-9_]+/[A-Za-z0-9_]+')
COMPILE_S = 60  # an interactive compile never waits longer
RELOC = {'R_MIPS_HI16': '%hi', 'R_MIPS_LO16': '%lo', 'R_MIPS_GPREL16': '%gp_rel', 'R_MIPS_26': ''}


# ------------------------------------------------------------------ C source

def mask_c(source):
    """Comments and literals blanked, offsets kept."""
    return re.sub(r'/\*[\s\S]*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r'[^\n]', ' ', m.group()), source)


def definition_span(source, fn):
    """(start, body brace, end) of fn's file-scope definition, old-style parameters included; None without one."""
    clean = re.sub(r'^[ \t]*#(?:[^\n]*\\\n)*[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group())[:-1] + ';', mask_c(source), flags=re.M)
    for m in re.finditer(r'(?<![\w.>])' + re.escape(fn) + r'\s*\(', clean):
        before = clean[:m.start()]
        if before.count('{') != before.count('}'):
            continue
        i, depth = m.end(), 1
        while i < len(clean) and depth:
            depth += {'(': 1, ')': -1}.get(clean[i], 0)
            i += 1
        head = re.compile(r'\s*(?:[A-Za-z_][\w \t\n*,\[\]]*;\s*)*\{').match(clean, i)
        if not head or re.search(r'[()]', clean[i:head.end()]):
            continue
        if '=' in clean[max(before.rfind(';'), before.rfind('}')) + 1:m.start()]:
            continue
        # "f(a); int b; void g() {" never gets here: the gap may hold declarations only when they name parameters
        gap = clean[i:head.end() - 1].strip()
        if gap:
            names = set(re.findall(r'\w+', clean[m.end():i - 1]))
            if not names or not all(set(re.findall(r'\w+', d)) & names for d in gap.split(';') if d.strip()):
                continue
        start = max(before.rfind(';'), before.rfind('}')) + 1
        start += len(clean[start:]) - len(clean[start:].lstrip())
        i, depth = head.end(), 1
        while i < len(clean) and depth:
            depth += {'{': 1, '}': -1}.get(clean[i], 0)
            i += 1
        if not depth:
            return start, head.end() - 1, i
    return None


def check_draft(text):
    """A draft may only read the project's own headers: anything that makes the preprocessor, mwccgap or the assembler
    open another file is refused before a compiler sees it."""
    if '\0' in text:
        raise ValueError('The draft is not text.')
    for a, b in (('??=', '#'), ('??/', '\\'), ('%:', '#')):  # trigraphs, digraph
        text = text.replace(a, b)
    text = re.sub(r'\\[ \t]*\r?\n', '', text).replace('\r', '\n')
    bare = re.sub(r'/\*[\s\S]*?\*/', ' ', text)
    for version in (text, bare):  # both: a comment marker inside a string hides nothing
        for m in re.finditer(r'#\s*(?:include\w*|import|embed)\b([^\n]*)', version):
            name = re.match(r'\s*"([\w./-]+\.h)"\s*(?:$|/[/*])', m[1])
            if not name or name[1].startswith('/') or '..' in name[1]:
                raise ValueError('A draft can include only project headers, as #include "name.h".')
        if re.search(r'INCLUDE_(?:ASM|RODATA)|\.\s*inc(?:bin|lude)\b', version):
            raise ValueError('A draft cannot pull in assembly or binary files.')


def include_asm(source, fn):
    return re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source)


def head_source(tu, root=ROOT):
    r = subprocess.run(['git', 'show', f'HEAD:src/{tu}.c'], cwd=root, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    if r.returncode:
        raise ValueError(f'src/{tu}.c is not in the last commit.')
    return r.stdout


# ------------------------------------------------------------------ functions and original bytes

def inventory(root=ROOT):
    """[(address, size, name, tu)] of every function symbol, by address."""
    starts = [(int(a, 16) + BASE, tu) for a, tu in re.findall(
        r'^\s+- \[(0x[0-9A-Fa-f]+), c, (\S+)\]', (root / 'config/cvs2.yaml').read_text(), re.M)]
    found = sorted((int(a, 16), int(s, 16), n) for n, a, s in re.findall(
        r'^(\S+) = (0x[0-9A-Fa-f]+); // type:func size:(0x[0-9A-Fa-f]+)', (root / 'config/symbol_addrs.txt').read_text(), re.M))
    out, i = [], -1
    for addr, size, name in found:
        while i + 1 < len(starts) and starts[i + 1][0] <= addr:
            i += 1
        if i >= 0:
            out.append((addr, size, name, starts[i][1]))
    return out


def words(elf, addr, count):
    off = addr - BASE
    return struct.unpack(f'<{count}I', elf[off:off + 4 * count]) if 0 <= off and off + 4 * count <= len(elf) else ()


def objdump_rows(text):
    """objdump -dr lines -> [dict(op, ops, word, kind, sym)]; word is None without raw instructions."""
    rows = []
    for line in text.splitlines():
        m = re.match(r'\s+[0-9a-f]+:\s+(R_MIPS_\w+)\s+(\S+)', line)
        if m:
            if rows and m[1] != 'R_MIPS_NONE':
                rows[-1].update(kind=m[1], sym=m[2])
            continue
        m = re.match(r'\s+([0-9a-f]+):\s+(?:([0-9a-f]{8})\s+)?([a-z][\w.]*)\s*(.*)', line)
        if m:
            rows.append(dict(at=int(m[1], 16), word=int(m[2], 16) if m[2] else None, op=m[3], ops=m[4].strip(), kind=None, sym=None))
    return rows


def pretty(text):
    """One spelling for splat and objdump text: numbers (0-9 plain, else hex) and branches against zero."""
    def number(m):
        n = int(m[2], 0)
        return (m[1] if n else '') + (str(n) if n < 10 else hex(n))
    text = re.sub(r'(?<![\w.+$])(-?)(0x[0-9A-Fa-f]+|\d+)\b', number, text)
    return re.sub(r'^(beq|bne)(l?) (\w+),zero,', r'\1z\2 \3,', text).strip()


def show(row):
    """One instruction as the diff pane prints it, with the symbol the linker will fill in."""
    ops = row['ops']
    dest = re.search(r'<[^>+]+(?:\+0x([0-9a-f]+))?>$', ops)
    ops = re.sub(r'\s*<[^>]*>$', '', ops)
    if row['sym'] and row['kind'] in RELOC:
        if row['kind'] == 'R_MIPS_26':
            return f"{row['op']} {row['sym']}"
        ops = re.sub(r'(-?(?:0x[0-9a-f]+|\d+))(\(\w+\))?$',
                     lambda m: f"{RELOC[row['kind']]}({row['sym']}{'' if int(m[1], 0) == 0 else f'{int(m[1], 0):+#x}'}){m[2] or ''}", ops)
    elif dest and row['op'][0] == 'b':
        ops = re.sub(r'[^,]*$', '+0x' + (dest[1] or '0'), ops, count=1)
    return pretty(f"{row['op']} {ops}")


def splat_rows(text):
    """What the diff pane prints for each instruction of a target .s."""
    out = []
    first = re.search(r'/\*\s*\w+\s+([0-9A-Fa-f]{8})\s', text)
    base = int(first[1], 16) if first else 0
    for line in text.splitlines():
        m = re.match(r'\s+/\*.*?\*/\s+(\S+)\s*(.*)', line)
        if not m:
            continue
        kept = re.search(r'/\*\| (.*?) \*/', m[2])
        if kept:
            out.append(kept[1])
            continue
        ops = re.sub(r'/\*.*?\*/', '', m[2]).strip().replace('$', '')
        ops = re.sub(r'\((0x[0-9A-Fa-f]+) >> 16\)', lambda x: hex(int(x[1], 16) >> 16), ops)
        ops = re.sub(r'\.L([0-9A-Fa-f]{8})$', lambda x: f'+0x{int(x[1], 16) - base:x}' if int(x[1], 16) >= base else x[0], ops)
        out.append(pretty(f"{m[1]} {re.sub(r',\s+', ',', ops).replace(' + ', '+')}"))
    return out


def compile_tu(text, tu, folder, root=ROOT):
    """Compile a TU exactly as the build does; returns the object path."""
    import mwcc_guard
    import mwcc_seeded
    if mwcc_guard.stuck_message():
        raise ValueError(mwcc_guard.stuck_message())
    c, o = Path(folder) / f'{tu}.c', Path(folder) / f'{tu}.o'
    c.write_text(text)
    cmd = ['.venv/bin/python', 'tools/mwccgap/mwccgap.py', str(c), str(o), *mwcc_seeded.mwccgap_args(tu).split(),
           '--as-march', 'r5900', '--as-mabi', 'o64', '--macro-inc-path', 'include/gap_prelude.inc', '-O3,p', '-c', '-Iinclude']
    rc, out, late = mwcc_guard.run_bounded(cmd, COMPILE_S, cwd=root, env=dict(os.environ, MWCIncludes='.'))
    if rc or late or not o.is_file():
        raise ValueError(f'The committed src/{tu}.c did not compile: ' + out[-300:].strip())
    return o


def committed_target(tu, fn, source, root=ROOT):
    """Target .s text for a function that is already C: its committed code, proven against the original executable."""
    with tempfile.TemporaryDirectory(prefix='workbench-') as folder:
        obj = compile_tu(source, tu, folder, root)
        dump = subprocess.run(['mipsel-linux-gnu-objdump', '-dr', '-z', '-M', 'no-aliases', f'--disassemble={fn}', str(obj)],
                              capture_output=True, text=True, check=True).stdout
    rows = objdump_rows(dump)
    while rows and rows[-1]['word'] == 0:
        rows.pop()
    if not rows:
        raise ValueError(f'src/{tu}.c compiles to no code named {fn}.')
    elf = (root / 'disc/SLUS_202.46').read_bytes()
    masks = [0xFFFFFFFF if not r['kind'] else 0xFC000000 if r['kind'] == 'R_MIPS_26' else 0xFFFF0000 for r in rows]
    mine = [r['word'] & m for r, m in zip(rows, masks)]
    places = sorted((f for f in inventory(root) if f[3] == tu), key=lambda f: f[2] != fn)
    at = next((f[0] for f in places if [w & m for w, m in zip(words(elf, f[0], len(rows)), masks)] == mine), None)
    if at is None:
        raise ValueError(f'The committed {fn} does not reproduce the original instructions; run ninja.')
    out, start = [f'glabel {fn}'], rows[0]['at']
    for r in rows:
        v = at + r['at'] - start
        ops = re.sub(r'\s*<[^>]*>$', '', r['ops'])
        if r['op'][0] == 'b' and r['op'] != 'break' and '<' in r['ops']:
            ops = re.sub(r'[^,]*$', '.L%08X' % (at + int(ops.split(',')[-1], 16) - start), ops, count=1)
        elif r['op'] == 'lui' and not r['kind']:
            reg, value = ops.split(',')
            ops = f'${reg}, (0x{int(value, 0) << 16:X} >> 16)'  # as splat writes constants, for lui_check
        out.append(f"    /* {v - BASE:X} {v:08X} {struct.pack('<I', r['word']).hex().upper()} */  {r['op']} {ops} /*| {show(r)} */")
    return '\n'.join(out) + f'\nendlabel {fn}\n'


def target_asm(tu, fn, source, root=ROOT):
    """(path of the target .s, origin 'splat' or 'committed')."""
    if include_asm(source, fn):
        for path in [root / f'asm/nonmatchings/{tu}/{fn}.s', *sorted((root / f'asm/nonmatchings/{tu}').rglob(f'{fn}.s'))]:
            if path.is_file():
                return path, 'splat'
        raise ValueError(f'No assembly for {tu}/{fn} under asm/nonmatchings; split the disc first.')
    if not definition_span(source, fn):
        raise ValueError(f'src/{tu}.c has no function {fn}.')
    key = hashlib.sha256(source.encode() + Path(__file__).read_bytes()).hexdigest()[:16]
    path = root / f'try/cache/workbench/{tu}.{fn}.{key}.s'
    if not path.is_file():
        text = committed_target(tu, fn, source, root)
        path.parent.mkdir(parents=True, exist_ok=True)
        tmp = path.with_suffix(f'.tmp{os.getpid()}')
        tmp.write_text(text)
        os.replace(tmp, path)
    return path, 'committed'


# ------------------------------------------------------------------ operations

def split(target):
    if not isinstance(target, str) or not TARGET.fullmatch(target):
        raise ValueError('Give a function as TU/name.')
    return target.split('/')


def stored_drafts(target, root=ROOT, limit=6):
    """Distinct drafts matching.db holds for target, best first, then newest attempts."""
    db = root / 'try/matching/matching.db'
    if not db.is_file():
        return []
    con = sqlite3.connect(f'file:{db}?mode=ro', uri=True, timeout=10)
    out, seen = [], set()

    def add(label, text):
        if text and text not in seen and len(out) < limit:
            seen.add(text)
            out.append(dict(label=label, text=text))
    try:
        stored = lambda sha: (con.execute('SELECT text FROM drafts WHERE sha=?', (sha,)).fetchone() or [None])[0] if sha else None
        row = con.execute('SELECT best_diff, best_draft_text, best_draft_sha, extra_json FROM targets WHERE target=?', (target,)).fetchone()
        if row:
            add('Best draft' + (f', diff {row[0]}' if row[0] is not None else ''), row[1] or stored(row[2]))
            add('Submitted draft', stored(json.loads(row[3] or '{}').get('draft_sha256')))
        for diff, kind, extra in con.execute('SELECT diff_after, kind, extra_json FROM attempts WHERE target=? ORDER BY created_at DESC LIMIT 100', (target,)):
            extra = json.loads(extra or '{}')
            add(f"Attempt ({kind or 'run'}, {diff if diff is not None else 'no score'})", stored(extra.get('draft_sha256') or extra.get('draft_sha')))
    except sqlite3.Error:
        pass
    finally:
        con.close()
    return out


def load(req, root=ROOT):
    tu, fn = split(req.get('target'))
    source = head_source(tu, root)
    path, origin = target_asm(tu, fn, source, root)
    drafts = []
    span = None if origin == 'splat' else definition_span(source, fn)
    if span:
        drafts.append(dict(label='src/%s.c (committed)' % tu, text=source[span[0]:span[2]] + '\n'))
    drafts += stored_drafts(f'{tu}/{fn}', root)
    if not drafts:
        drafts.append(dict(label='Empty draft', text=f'#include "common.h"\n#include "plw.h"\n\nvoid {fn}(void) {{\n}}\n'))
    from library import is_library
    return dict(target=f'{tu}/{fn}', origin=origin, drafts=drafts, asm=splat_rows(path.read_text()),
                promotable=origin == 'splat' and not is_library(tu, fn), permutable=origin == 'splat',
                why='' if origin == 'splat' and not is_library(tu, fn) else
                'Library code stays assembly.' if is_library(tu, fn) else 'Already matched in src/.')


SYM = re.compile(r'%(?:hi|lo|gp_rel)\(([A-Za-z_]\w*)|^jal? ([A-Za-z_]\w*)')


def hidden(t, c):
    """What the instruction scorer ignores on purpose: another symbol, or another constant in lui."""
    a, b = SYM.search(t), SYM.search(c)
    if a and b and (a[1] or a[2]) != (b[1] or b[2]):
        return 'symbol'
    a, b = re.match(r'lui \w+,(0x[0-9a-f]+|\d+)$', t), re.match(r'lui \w+,(0x[0-9a-f]+|\d+)$', c)
    return 'constant' if a and b and int(a[1], 0) != int(b[1], 0) else ''


def diff_rows(target, compiled, target_text, compiled_text):
    """Side-by-side rows [mark, target, compiled]; mark: '' same, '~' changed, '-' missing, '+' extra, 'symbol', 'constant'."""
    def trim(keys):
        n = len(keys)
        while n and keys[n - 1].strip() == 'nop':
            n -= 1
        return keys[:n]
    a, b, rows = trim(target), trim(compiled), []
    for tag, i, i2, j, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        for k in range(max(i2 - i, j2 - j)):
            t = target_text[i + k] if i + k < i2 else None
            c = compiled_text[j + k] if j + k < j2 else None
            rows.append([hidden(t, c) if tag == 'equal' else '+' if t is None else '-' if c is None else '~', t, c])
    return rows


def compiler_message(text):
    """MWCC's own lines without its banner, temporary paths and rulers."""
    text = re.sub(r'^.*(?:### mwccps2|^#\s+File: |workbench-\w+|^# -{20,}).*\n?', '', text, flags=re.M)
    return re.sub(r'^#\s*\n|^# ?', '', text, flags=re.M).strip()[-2000:]


def compile_diff(req, root=ROOT):
    began = time.monotonic()
    tu, fn = split(req.get('target'))
    text = req.get('text')
    if not isinstance(text, str) or not text.strip():
        raise ValueError('The draft is empty.')
    check_draft(text)
    source = head_source(tu, root)
    path, origin = target_asm(tu, fn, source, root)
    with tempfile.TemporaryDirectory(prefix='workbench-') as folder:
        folder = Path(folder)
        draft, result = folder / f'{fn}.c', folder / 'result.json'
        draft.write_text(text if text.endswith('\n') else text + '\n')
        cmd = [sys.executable, 'tools/tucmp.py', tu, fn, str(draft), '--json', str(result), '--asm', str(path)]
        if origin == 'committed':
            if not definition_span(text, fn):
                return dict(result='compile', message=f'The draft has no definition of {fn}.', ms=0)
            a, _, b = definition_span(source, fn)
            whole = folder / 'tu.c'
            whole.write_text(source[:a] + text.rstrip() + source[b:])
            cmd += ['--srcfile', str(whole), '--spliced']
        r = subprocess.run(cmd, cwd=root, stdin=subprocess.DEVNULL, capture_output=True, text=True,
                           env=dict(os.environ, MATCH_SCRATCH=str(folder), TUCMP_TIMEOUT=str(COMPILE_S), PYTHONDONTWRITEBYTECODE='1'))
        if not result.is_file():
            raise ValueError('tucmp: ' + ((r.stdout + r.stderr).strip().splitlines() or ['no output'])[-1][:400])
        out = json.loads(result.read_text())
    ms = round((time.monotonic() - began) * 1000)
    if out['result'] == 'compile':
        return dict(result='compile', message=compiler_message(out['error']) or 'The compiler gave no message.', ms=ms)
    rows = diff_rows(out['target'], out['compiled'], splat_rows(path.read_text()), [show(x) for x in objdump_rows(out['objdump'])])
    return dict(result=out['result'], diff=out['diff'], rows=rows, hidden=sum(r[0] in ('symbol', 'constant') for r in rows), ms=ms)


def twin_keys(ws):
    """(exact, shape): immediates and jump targets masked; then registers too."""
    exact, shape = [], []
    for w in ws:
        op = w >> 26
        if op in (2, 3):
            exact.append(op << 26); shape.append(op)
        elif op in (0, 16, 17, 18, 28):
            shift = op == 0 and w & 63 in (0, 2, 3, 56, 58, 59, 60, 62, 63)
            exact.append(w & ~0x7C0 if shift else w)
            shape.append((op, w & 63, (w >> 21) & 31 if op in (16, 17, 18) else (w >> 6) & 31 if op == 28 else 0))
        else:
            exact.append(w & 0xFFFF0000); shape.append((op, (w >> 16) & 31 if op == 1 else 0))
    return tuple(exact), tuple(shape)


def refs(req, root=ROOT, limit=6):
    """Look-alikes over the original code of every function, and the signatures of what this one calls."""
    tu, fn = split(req.get('target'))
    elf, funcs = (root / 'disc/SLUS_202.46').read_bytes(), inventory(root)
    source = head_source(tu, root)
    path, _ = target_asm(tu, fn, source, root)
    first = re.search(r'/\*\s*\w+\s+([0-9A-Fa-f]{8})\s', path.read_text())
    addr = int(first[1], 16) if first else None
    cache = {tu: source}

    def c_of(t, name):
        if t not in cache:
            try:
                cache[t] = head_source(t, root)
            except ValueError:
                cache[t] = ''
        s = definition_span(cache[t], name)
        return s and (cache[t][s[0]:s[2]], cache[t][s[0]:s[1]].strip())

    def code(f):
        ws = list(words(elf, f[0], f[1] // 4))
        while ws and ws[-1] == 0:
            ws.pop()
        return ws
    me = next((f for f in funcs if f[0] == addr), None)
    twins = []
    if me and len(code(me)) >= 4:
        mine, n = twin_keys(code(me)), len(code(me))
        near = []
        for f in funcs:
            if f[0] != addr and me[1] - 16 <= f[1] <= me[1] + 16:  # same length up to padding
                ws = code(f)
                if len(ws) == n:
                    k = twin_keys(ws)
                    if k[1] == mine[1]:
                        near.append((k[0] != mine[0], f[3] != tu, f[0], f))
        for shape, _, _, f in sorted(near):
            body = c_of(f[3], f[2])
            if body and len(twins) < limit:
                twins.append(dict(target=f'{f[3]}/{f[2]}', kind='look-alike' if shape else 'exact twin', text=body[0]))
    home = {}
    for f in funcs:
        home.setdefault(f[2], f[3])
    callees = []
    for name in dict.fromkeys(m[1] for m in (re.match(r'jal ([A-Za-z_]\w*)$', x) for x in splat_rows(path.read_text())) if m):
        t = tu if definition_span(source, name) else home.get(name)
        body = c_of(t, name) if t else None
        callees.append(dict(name=name, tu=t, signature=re.sub(r'\s+', ' ', body[1]) + ';' if body else None))
    return dict(twins=twins, callees=callees)


def permute(a, root=ROOT):
    tu, fn = split(a.target)
    check_draft(Path(a.draft).read_text())
    child = subprocess.Popen([sys.executable, 'tools/permute.py', fn, '--draft', a.draft, '--time', str(a.time), '-j', str(a.j),
                        '--work-dir', a.work, '--extra=--stop-on-zero'], cwd=root, stdin=subprocess.DEVNULL)
    stopped = False
    while child.returncode is None:
        try:
            child.wait()
        except KeyboardInterrupt:  # Stop signals the group: permute.py ends its own permuter processes, so let it finish
            stopped = True
    found = sorted((int(m[1]), p) for p in Path(a.work).glob('output-*/source.c') for m in [re.search(r'output-(\d+)-', str(p))] if m)
    out = dict(target=a.target, exit=child.returncode, stopped=stopped)
    if found:
        text = found[0][1].read_text()
        span, draft = definition_span(text, fn), Path(a.draft).read_text()
        mine = definition_span(draft, fn)
        if span and mine:
            out.update(score=found[0][0], text=draft[:mine[0]] + text[span[0]:span[2]] + draft[mine[2]:])
    elif child.returncode and not stopped:
        out['error'] = 'The permuter stopped. It compiles the draft on its own, so the draft needs its includes and declarations.'
    return out


def promote(a, root=ROOT):
    """One draft through the normal integration: nothing here writes src/ itself."""
    tu, fn = split(a.target)
    check_draft(Path(a.draft).read_text())
    from library import is_library
    import match_queue_integrate as mqi
    if is_library(tu, fn):
        raise ValueError('Library code stays assembly.')
    if not include_asm((root / f'src/{tu}.c').read_text(), fn):
        raise ValueError(f'{a.target} is already C in src/.')
    staged = mqi.stage_targets([f'{a.target}={a.draft}'], jobs=1, root=root)
    if a.target not in staged['staged']:
        why = [f"{x['diff']} diff lines left" for x in staged['near_misses']] + [x['error'] for x in staged['compile_failures']] \
            + ['; '.join(x['reasons']) for x in staged['gate_rejected']]
        return dict(integrated=[], commit=None, failed={a.target: 'not staged: ' + ('; '.join(why) or 'no match')})
    return mqi.integrate_queue([a.target], row_owner=a.row_owner)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    ops = dict(load=load, compile=compile_diff, refs=refs)
    for name in ops:
        sub.add_parser(name)
    for name in ('permute', 'promote'):
        s = sub.add_parser(name)
        s.add_argument('target')
        s.add_argument('--draft', required=True)
        s.add_argument('--result', required=True)
        if name == 'permute':
            s.add_argument('--work', required=True)
            s.add_argument('--time', type=int, default=120)
            s.add_argument('-j', type=int, default=2)
        else:
            s.add_argument('--row-owner')
    a = ap.parse_args(argv)
    try:
        out = ops[a.cmd](json.loads(sys.stdin.read() or '{}')) if a.cmd in ops else (permute if a.cmd == 'permute' else promote)(a)
    except (ValueError, OSError, RuntimeError, subprocess.SubprocessError) as error:
        out = dict(error=str(error)[-500:])
    if a.cmd in ops:
        print(json.dumps(out))
        return 0
    tmp = Path(a.result + '.tmp')
    tmp.write_text(json.dumps(out))
    os.replace(tmp, a.result)
    print(json.dumps({k: v for k, v in out.items() if k != 'text'}, indent=1))
    return 1 if out.get('error') else 0


if __name__ == '__main__':
    sys.exit(main())
