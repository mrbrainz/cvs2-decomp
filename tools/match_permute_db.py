#!/usr/bin/env python3
"""R200/R212: bounded CPU permuter over near misses, starting from each target's matching.db best draft (the ladder's t3
permutes its own `best` path and gates on isolated diff/similarity). Every permuter output's function is spliced back into
the draft and scored in TU context (tools/tucmp.py, the integration splice); a lower TU diff is offered with
match_db.offer_draft. TU MATCHes are written as drafts for `match_queue_integrate.py stage TU/FN=DRAFT --flush`
(R211 unparks them). No model tokens.
R224: a draft that only compiles inside its TU (swarm drafts without includes) is retried with tu_prelude() in front:
the TU text before FN's INCLUDE_ASM, function bodies (K&R ones too) reduced to prototypes. A permuter that ends without
running (e.g. 'Unable to compile base.c' after its own parse) is recorded as `permuter_error`, not a silent outputs=0.

  match_permute_db.py select [--max-diff 20] [--exclude FILE] [--out FILE]   game targets at TU diff 1..N (diff_causes)
  match_permute_db.py run TARGETS [--time 600] [--par 4] [-j 2]            results: try/reports/permute_db/results.jsonl
"""
import argparse
import glob
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
OUT = ROOT / 'try/reports/permute_db'
CAUSES = ROOT / 'try/reports/diff_causes/cache.json'


def defs(text):
    """name -> full text of every top-level function definition (as tools/permute_splice.py)."""
    out, i = {}, 0
    for m in re.finditer(r"^[A-Za-z_][^;{}()\n]*?\b(\w+)\s*\([^;{}]*\)\s*\{", text, re.M):
        if m.start() < i:
            continue
        d, j = 0, m.end() - 1
        while j < len(text):
            d += {"{": 1, "}": -1}.get(text[j], 0)
            if d == 0:
                break
            j += 1
        out[m.group(1)] = text[m.start():j + 1]
        i = j + 1
    return out


def _knr(text):
    """Old-style definitions `T f(a) PLW *a; {...}` -> `T f();` (defs() misses them; decomp-permuter's parser would
    otherwise rewrite them into an invalid prototype and refuse base.c)."""
    out, i = [], 0
    for m in re.finditer(r"^([A-Za-z_][\w \t\*]*?\b\w+)\([^()]*\)[^{};\n]*;[^{}\n]*\{", text, re.M):
        if m.start() < i:
            continue
        d, j = 0, m.end() - 1
        while j < len(text):
            d += {"{": 1, "}": -1}.get(text[j], 0)
            if d == 0:
                break
            j += 1
        out.append(text[i:m.start()] + m.group(1) + "();")
        i = j + 1
    return "".join(out) + text[i:]


def tu_prelude(src, fn):
    """Declarations a TU-context draft of fn relies on: src before fn's INCLUDE_ASM, bodies reduced to prototypes."""
    cut = re.search(r"^INCLUDE_ASM\([^)]*\b%s\);" % re.escape(fn), src, re.M)
    head = src[:cut.start()] if cut else src
    for body in defs(head).values():
        head = head.replace(body, body[:body.index("{")].rstrip() + ";", 1)
    head = _knr(head)
    return "".join(l for l in head.splitlines(True) if not l.startswith("INCLUDE_ASM"))


def permuter_error(output):
    """Why a permuter run produced nothing, from permute.py's combined output, else None."""
    for pat, why in (("does not compile", "draft does not compile on its own"),
                     ("Unable to compile", "permuter could not compile its normalized base.c"),
                     ("permuter exited with status", "permuter exited with an error")):
        if pat in output:
            return why
    return None


def splice(draft, output, fn):
    """The draft with fn's definition replaced by the one in a permuter output (clang -E'd source.c), or None."""
    old, new = defs(draft).get(fn), defs(output).get(fn)
    if not old or not new:
        return None
    return draft.replace(old, new, 1)


def select(cache, live, max_diff, exclude=()):
    """Live game targets whose current TU-context diff is 1..max_diff, nearest first."""
    rows = sorted((r['diff'], t) for t, r in cache.items()
                  if t in live and t not in exclude and r.get('diff') is not None and 0 < r['diff'] <= max_diff)
    return [t for _, t in rows]


def pick(scores):
    """(diff, candidate) with the lowest compiling diff from [(diff or None, candidate)], else (None, None)."""
    best = (None, None)
    for d, c in scores:
        if d is not None and (best[0] is None or d < best[0]):
            best = (d, c)
    return best


def tucmp(tu, fn, text, scratch):
    import match_tu_repair as R
    return R.tucmp(tu, fn, text, scratch)[0]


def one(target, a, lock, log, py):
    import match_db
    tu, fn = target.split('/')
    con = match_db.connect()
    row = con.execute('SELECT best_diff, best_draft_text FROM targets WHERE target=?', (target,)).fetchone()
    con.close()
    draft = row['best_draft_text'] if row else None
    rec = dict(target=target, stored=row['best_diff'] if row else None)
    if not draft or fn not in defs(draft):
        rec['skipped'] = 'no draft definition'
    else:
        work = Path(tempfile.mkdtemp(prefix=fn + '-', dir=OUT / 'work'))
        src = work / f'{fn}.c'
        src.write_text(draft)
        t0 = time.time()
        rec['tu_before'] = tucmp(tu, fn, draft, work / 'tu')
        def permute(perm):
            r = subprocess.run([py, 'tools/permute.py', fn, '--draft', str(src), '--work-dir', str(work / perm),
                                '--time', str(a.time), '-j', str(a.j), '--extra=--stop-on-zero'],
                               cwd=ROOT, stdin=subprocess.DEVNULL, capture_output=True, text=True)
            return r.stdout + r.stderr
        out = permute('perm')
        if 'does not compile' in out:  # TU-context draft: give it the TU's declarations
            src.write_text(tu_prelude((ROOT / 'src' / f'{tu}.c').read_text(), fn) + draft)
            rec['prelude'] = True
            out = permute('perm2')
        err = permuter_error(out)
        if err:
            rec['permuter_error'] = err
        scores = [(rec['tu_before'], None)]
        outs = sorted(glob.glob(str(work / 'perm*/output-*/source.c')))
        rec['outputs'] = len(outs)
        for o in outs:
            cand = splice(draft, open(o).read(), fn)
            if cand:
                d = tucmp(tu, fn, cand, work / 'tu')
                scores.append((d, cand))
                if d == 0:
                    break
        best = pick(scores)
        rec.update(tu_after=best[0], wall_s=round(time.time() - t0))
        if best[1] is not None:
            p = OUT / 'best' / f'{tu}.{fn}.c'
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(best[1])
            rec['draft'] = str(p)
            con = match_db.connect()
            try:
                with match_db.tx(con):
                    rec['offered'] = match_db.offer_draft(con, target, best[0], best[1])
                    if rec['offered']:
                        match_db._event(con, target, 'permute_db', diff=best[0])
            finally:
                con.close()
    with lock:
        log.write(json.dumps(rec) + '\n')
        log.flush()
        print(json.dumps({k: v for k, v in rec.items() if k != 'draft'}), flush=True)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('select')
    s.add_argument('--max-diff', type=int, default=20)
    s.add_argument('--exclude', help='file of TU/FN lines to leave out')
    s.add_argument('--out')
    r = sub.add_parser('run')
    r.add_argument('targets')
    r.add_argument('--time', type=int, default=600)
    r.add_argument('--par', type=int, default=4)
    r.add_argument('-j', type=int, default=2)
    a = ap.parse_args(argv)
    os.chdir(ROOT)
    if a.cmd == 'select':
        from diff_causes import game_targets
        exclude = set(open(a.exclude).read().split()) if a.exclude else set()
        got = select(json.loads(CAUSES.read_text()), set(game_targets()), a.max_diff, exclude)
        text = '\n'.join(got) + ('\n' if got else '')
        if a.out:
            Path(a.out).write_text(text)
            print(f'{len(got)} targets -> {a.out}')
        else:
            print(text, end='')
        return
    (OUT / 'work').mkdir(parents=True, exist_ok=True)
    venv = ROOT / '.venv/bin/python'
    py = str(venv) if venv.is_file() else sys.executable
    targets = [l.strip() for l in open(a.targets) if l.strip()]
    lock = threading.Lock()
    with open(OUT / 'results.jsonl', 'a') as log, ThreadPoolExecutor(a.par) as ex:
        list(ex.map(lambda t: one(t, a, lock, log, py), targets))


if __name__ == '__main__':
    main()
