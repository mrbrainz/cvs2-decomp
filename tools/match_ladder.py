#!/usr/bin/env python3
"""CPU-first matching ladder with gated Codex Terra refinement (roadmap R102).

Each target walks a fixed ladder and stops at the first MATCH:
  t0  m2c draft + automatch variants (try/am/<fn>.c)
  t_fix  Gate Auto-Fixer on a draft that does not compile (R161, tools/match_gate_fix.py; only when named in --tiers)
  t1  twin-shape repair (R101, tools/match_twin_repair.py)
  t2  deterministic CPU repair of the best draft (tools/match_repair.py)
  t3  time-capped permuter on the best draft (near misses only)
  gate  0 < diff <= --max-diff, not parked, best-C fingerprint not already sent
  t4  Codex Terra/low refinement (only with --codex; per-run call cap: plan-auth Codex reports no dollars)
  t5  t2 + t3 again on an improved Codex draft

Thin wrapper: every tier calls the existing tool. Matches remain candidates until the
locked integrate command passes the full build and coverage gates. Per-target state is kept in --state (JSON) so a
rerun resumes after the last finished tier and never resends unchanged C to Codex. The live
grid (targets x tiers) is written to the scratch-run manifest for the dashboard.

  match_ladder.py run TARGETS.txt [--tiers 0-5 | t0,t_fix,t2] [--rerun] [--codex --codex-calls 20 --codex-attempts 2]
                      [--max-diff 8] [--perm-time 0] [--repair-seconds 30] [--state PATH]
  match_ladder.py report [--state PATH]
  match_ladder.py integrate [--state PATH | --all]
TARGETS.txt: one TU/FN per line.
"""
import argparse
import hashlib
import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))

TIERS = ['t0', 't1', 't2', 't3', 't4', 't5']
STEPS = ['t0', 't_fix', 't1', 't2', 't3', 't4', 't5']  # running order; t_fix has no grid column
DEFAULT_STATE = ROOT / 'try/matching/matching.db'  # R144: ladder tiers live in the unified store
LEGACY_OUT = ROOT / 'try/ladder'
OWNER = 'match_ladder'
LLM_PROVIDERS = ('codex', 'claude', 'gemini')
DEFAULT_LLM_MODELS = {
    'codex': 'gpt-6.1-terra',
    'claude': 'claude-sonnet-5-5',
    'gemini': 'gemini-3.8-flash-low' if (Path('/opt/homebrew/bin/agy').is_file() or __import__('shutil').which('agy')) else 'gemini-2.5-flash',
}
_LLM_BACKEND_KEYS = {
    ('codex', 'gpt-6.1-terra'): ('codex-terra-low', 'gpt-6.1-terra'),
    ('codex', 'codex-terra-low'): ('codex-terra-low', 'gpt-6.1-terra'),
    ('codex', 'gpt-6-luna'): ('codex-luna-low', 'gpt-6-luna'),
    ('codex', 'codex-luna-low'): ('codex-luna-low', 'gpt-6-luna'),
    ('codex', 'gpt-6.1-sol'): ('codex-sol-low', 'gpt-6.1-sol'),
    ('codex', 'codex-sol-low'): ('codex-sol-low', 'gpt-6.1-sol'),
    ('codex', 'default'): ('codex', 'codex'),
    ('codex', 'codex'): ('codex', 'codex'),
    ('claude', 'claude-sonnet-5-5'): ('claude-sonnet-5-5-low', 'claude-sonnet-5-5'),
    ('claude', 'claude-sonnet-5-5-low'): ('claude-sonnet-5-5-low', 'claude-sonnet-5-5'),
    ('claude', 'claude-opus-5-5'): ('claude-opus-5-5-low', 'claude-opus-5-5'),
    ('claude', 'claude-opus-5-5-low'): ('claude-opus-5-5-low', 'claude-opus-5-5'),
    ('claude', 'haiku'): ('claude-haiku', 'haiku'),
    ('claude', 'claude-haiku'): ('claude-haiku', 'haiku'),
    ('claude', 'sonnet'): ('claude-sonnet', 'sonnet'),
    ('claude', 'claude-sonnet'): ('claude-sonnet', 'sonnet'),
    ('claude', 'opus'): ('claude-opus', 'opus'),
    ('claude', 'claude-opus'): ('claude-opus', 'opus'),
    ('gemini', 'gemini-4-argon-low'): (None, 'gemini-4-argon-low'),
    ('gemini', 'gemini-4-argon-medium'): (None, 'gemini-4-argon-medium'),
    ('gemini', 'gemini-4-argon-high'): (None, 'gemini-4-argon-high'),
    ('gemini', 'gemini-3.8-flash-low'): (None, 'gemini-3.8-flash-low'),
    ('gemini', 'gemini-3.8-flash-medium'): (None, 'gemini-3.8-flash-medium'),
    ('gemini', 'gemini-3.8-flash-high'): (None, 'gemini-3.8-flash-high'),
    ('gemini', 'claude-sonnet-5-5-low'): (None, 'claude-sonnet-5-5-low'),
    ('gemini', 'claude-sonnet-5-5-medium'): (None, 'claude-sonnet-5-5-medium'),
    ('gemini', 'claude-sonnet-5-5-high'): (None, 'claude-sonnet-5-5-high'),
    ('gemini', 'claude-sonnet-5-5'): (None, 'claude-sonnet-5-5-low'),
    ('gemini', 'claude-opus-5-5-low'): (None, 'claude-opus-5-5-low'),
    ('gemini', 'claude-opus-5-5-medium'): (None, 'claude-opus-5-5-medium'),
    ('gemini', 'claude-opus-5-5-high'): (None, 'claude-opus-5-5-high'),
    ('gemini', 'claude-opus-5-5'): (None, 'claude-opus-5-5-low'),
    ('gemini', 'gpt-oss-120b-medium'): (None, 'gpt-oss-120b-medium'),
    ('gemini', 'gpt-oss-120b'): (None, 'gpt-oss-120b-medium'),
    ('gemini', 'gemini-2.5-pro'): ('gemini-pro', 'gemini-2.5-pro'),
    ('gemini', 'gemini-pro'): ('gemini-pro', 'gemini-2.5-pro'),
    ('gemini', 'gemini-2.5-flash'): ('gemini-flash', 'gemini-2.5-flash'),
    ('gemini', 'gemini-flash'): ('gemini-flash', 'gemini-2.5-flash'),
    ('gemini', 'default'): ('gemini', 'gemini'),
    ('gemini', 'gemini'): ('gemini', 'gemini'),
}


def resolve_llm_backend(provider='codex', model=None, budget=None):
    import match_daemon as d
    provider = (provider or 'codex').strip().lower()
    if provider not in LLM_PROVIDERS:
        raise ValueError(f'Unknown LLM provider {provider!r}; expected one of {LLM_PROVIDERS}')
    raw_model = (model or '').strip() or DEFAULT_LLM_MODELS[provider]
    key, label = _LLM_BACKEND_KEYS.get((provider, raw_model), (None, raw_model))
    if key and key in d.BACKENDS:
        fn = d.configured_backend(key, budget)
    else:
        arg = None if raw_model in ('default', provider) else raw_model
        raw_fn = (d.codex_backend(arg, 'low') if provider == 'codex'
                  else d.claude_backend(arg, 'low') if provider == 'claude'
                  else d.gemini_backend(arg))
        fn = budget.wrap(raw_fn) if budget is not None else raw_fn
    return fn, f'ladder-{provider}', label


def fingerprint(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()[:16] if path and Path(path).is_file() else None


def better(new, old):
    return new is not None and (old is None or new < old)


# ---- tiers: (target, score, draft, cfg) -> (score, draft, info) -------------------------

def tier_t0(target, score, draft, cfg):
    import match_daemon as d
    t = time.time()
    s, dr, notes = d.tier0(target, perm_time=0)  # permuter is t3
    d.log_tier0(target, OWNER, s, notes, round(time.time() - t, 1), 'match' if s == 0 else 'draft' if dr else 'fail')
    return s, dr, {'notes': notes}


def tier_fix(target, score, draft, cfg):
    """R163: the Gate Auto-Fixer as a ladder step. It repairs the draft the ladder just recorded."""
    import match_db
    import match_gate_fix as g
    r = g.fix_one(target, reconcile=False)
    if r['status'] != 'fixed' or r.get('score') is None:
        return None, None, {'skipped': r['detail']}
    best = match_db.ladder_load(ROOT / 'try/matching', {target})[target]['best']
    return r['score'], best, {'detail': r['detail']}


def tier_t1(target, score, draft, cfg):
    import match_daemon as d
    import tempfile
    with tempfile.TemporaryDirectory(prefix='cvs2-work-twin-') as tmp:  # R145: ephemeral
        s, dr, info = d.twin_repair(target, draft, out=Path(tmp))
        if dr:
            dr = keep(dr)
    d.log_twin_repair(target, OWNER, score, s, info)
    if s is None and not info.get('twin'):
        info = dict(info, skipped='no twin')  # R103: no matched exact twin, nothing to transplant
    return s, dr, info


def perm_plan(score, sim, cfg):
    """R103: (seconds, None) to run the permuter, or (None, skip reason). Small functions reach
    a low similarity at a few diff lines, so a diff limit admits them alongside the 0.95 rule;
    the closest misses get a longer run."""
    import match_daemon as d
    if not cfg['perm_time']:
        return None, 'perm-time 0'
    if score is None:
        return None, 'no compile'
    if score > cfg.get('perm_max_diff', 6) and (sim is None or sim < d.PERM_SIMILARITY):
        return None, f'diff {score}, similarity {sim:.3f}' if sim is not None else f'diff {score}'
    seconds = cfg['perm_time']
    if score <= 3:
        seconds = max(seconds, cfg.get('perm_time_close', 300))
    return seconds, None


def tier_t2(target, score, draft, cfg):
    import match_daemon as d
    s, dr, info = d.repair_best(target, draft, score, seconds=cfg['repair_seconds'])
    d.log_repair(target, OWNER, info)
    return s, dr, {k: info.get(k) for k in ('stopped', 'improved', 'evidence')}


def tier_t3(target, score, draft, cfg):
    """Permuter on the best draft (any path, not only try/am); returns the clang -E'd source.c,
    which needs tools/permute_splice.py before integration."""
    import glob, re, subprocess, tempfile, uuid
    import match_daemon as d
    import matching as m
    import scratch_runs
    from match_bundle import cause, diff
    if not cfg['perm_time']:
        return None, None, {'skipped': 'perm-time 0'}
    if cause(diff(target, draft, 40)[1]) == 'target-only paddub':
        return None, None, {'skipped': 'target-only paddub'}
    sim = d.similarity(target, score)
    seconds, reason = perm_plan(score, sim, cfg)
    if reason:
        return None, None, {'skipped': reason}
    fn = target.split('/')[1]
    asm = str(ROOT / 'asm/nonmatchings' / (target + '.s'))
    t = time.time()
    best = None
    with scratch_runs.scope('ladder-permute', target, ROOT) as run:
        work = Path(tempfile.mkdtemp(dir=run)) / 'run'
        d.cpu('tools/permute.py', fn, '--draft', str(Path(draft).resolve()), '--work-dir', str(work),
              '--time', str(seconds), '-j', '2', '--extra=--stop-on-zero')
        for src in glob.glob(str(work / 'output-*/source.c')):
            out = d.cpu('tools/cmpfn.py', asm, src, '-c -O3,p', timeout=120).stdout.strip().splitlines()
            last = out[-1] if out else ''
            n = 0 if 'MATCH' in last else int(mm.group(1)) if (mm := re.search(r'(\d+) diff lines', last)) else None
            if better(n, best and best[0]):
                best = (n, src)
            if n == 0:
                break
    s, dr = best if best else (None, None)
    if dr:  # R145: the work directory is deleted on scope exit; keep only the improved draft
        import match_db
        dr = match_db.promote_file(m.default_queue(), dr)
    m.log_attempt(m.Queue(m.default_queue()), kind='cpu', target=target, owner=OWNER, tier='permuter',
                  model='none', tokens_in=0, tokens_out=0, cost_usd=0.0, wall_s=round(time.time() - t, 1),
                  diff_before=score, diff_after=s, outcome='match' if s == 0 else 'fail', run_id=uuid.uuid4().hex)
    return s, dr, {'needs_splice': bool(dr), 'similarity': round(sim, 3) if sim is not None else None, 'seconds': seconds}


def tier_t4(target, score, draft, cfg):
    import match_daemon as d
    budget = cfg.get('budget')
    used = getattr(budget, 'used', 0)
    provider = (cfg.get('llm_provider') or 'codex').strip().lower()
    backend, tier_label, model_label = resolve_llm_backend(provider, cfg.get('llm_model'), budget)
    attempts = cfg.get('llm_attempts', cfg.get('codex_attempts', 2))
    try:
        s, dr, usage = d.attempt_loop(target, backend, attempts, draft=draft,
                                      log=d.call_recorder(target, OWNER, tier_label, model_label))
    except d.BundleTooLarge as e:  # one oversized target must not end the whole round
        return None, None, {'skipped': 'prompt too large: ' + str(e)[:200]}
    except (d.OpenAICapBlocked, d.BackendError) as e:
        if budget is not None and not getattr(budget, 'reason', None):
            budget.reason = str(e)
        return None, None, {'blocked': str(e), 'error': str(e), 'provider': provider, 'model': model_label}
    actual_model = (usage or {}).get('model') or model_label
    return s, dr, {'usage': usage, 'cap': getattr(budget, 'reason', None), 'calls': getattr(budget, 'used', 0) - used,
                   'provider': provider, 'model': actual_model}


TIER_FNS = {'t0': tier_t0, 't_fix': tier_fix, 't1': tier_t1, 't2': tier_t2, 't3': tier_t3, 't4': tier_t4}


class CallBudget:
    """Per-run dispatch cap counted in calls. ChatGPT-plan Codex reports no dollar cost, so
    match_daemon.OpenAIBudget would block every call; this counts dispatches instead."""
    def __init__(self, limit, label='codex'):
        self.limit, self.used, self.reason = limit, 0, None
        self.label = label

    def wrap(self, name):
        import match_daemon as d
        backend = name if callable(name) else d.BACKENDS[name]

        def call(prompt, system):
            if self.reason:
                raise d.OpenAICapBlocked(self.reason)
            if self.used >= self.limit:
                self.reason = f'max-{self.label}-calls'
                raise d.OpenAICapBlocked(self.reason)
            self.used += 1  # counted before dispatch: a failed call still counts
            return backend(prompt, system)
        return call


# ---- ladder ------------------------------------------------------------------------------

def gate(rec, cfg, parked):
    """Why a target may not go to the LLM (None = eligible)."""
    s = rec['best_score']
    if s is None:
        return 'no-compile'
    if s == 0:
        return 'match'
    if s > cfg['max_diff']:
        return f'diff {s} > {cfg["max_diff"]}'
    if rec['target'] in parked:
        return 'parked'
    provider = (cfg.get('llm_provider') or 'codex').strip().lower()
    if fingerprint(rec['best']) in rec['sent']:
        return f'unchanged-since-{provider}'
    return None


def keep(draft):
    """R145: tier work directories are deleted; an improved draft is promoted into matching.db and
    referenced by its stable cache path (drafts already in try/am or the cache stay as they are)."""
    path = Path(draft).resolve()
    stable = (ROOT / 'try/am', ROOT / 'try/cache/drafts')
    if any(path.is_relative_to(p.resolve()) for p in stable if p.exists()):
        return str(path)
    import match_db
    return match_db.promote_file(ROOT / 'try/matching', path)


def run_target(rec, cfg, fns, parked, on_change):
    say = cfg.get('say') or (lambda text: None)  # live progress for the run's log

    def step(name, tier_fn):
        if rec['best_score'] == 0:
            return
        current_fp = fingerprint(rec['best'])
        prior = rec['tiers'].get(name)
        if prior is not None:
            # If input_sha recorded matches current_fp, skip; if fingerprint changed or t0 already ran, keep skipping or re-run
            if name == 't0':
                return
            if isinstance(prior, dict) and prior.get('input_sha') == current_fp:
                return
            if current_fp is None and isinstance(prior, dict) and prior.get('skipped') == 'no draft':
                return
        if name not in cfg['tiers']:
            return
        if name == 't_fix' and rec['best_score'] is not None:
            rec['tiers'][name] = {'skipped': 'draft compiles', 'input_sha': current_fp}
            return
        if name not in ('t0', 't_fix') and rec['best'] is None:
            say(f"{rec['target']} {name}: no draft")
            rec['tiers'][name] = {'skipped': 'no draft', 'input_sha': current_fp}
            return
        on_change(rec, name)
        say(f"{rec['target']} {name}: running")
        t = time.time()
        s, dr, info = tier_fn(rec['target'], rec['best_score'], rec['best'], cfg)
        improved = dr is not None and (rec['best'] is None or better(s, rec['best_score']))
        if improved:
            dr = keep(dr)
        rec['tiers'][name] = dict(info or {}, score=s, draft=str(dr) if (dr and improved) else None,
                                  improved=improved, wall_s=round(time.time() - t, 1),
                                  input_sha=current_fp)
        if improved:
            rec['best'], rec['best_score'] = str(dr), s
        note = why(rec['tiers'][name])
        say(f"{rec['target']} {name}: {'MATCH' if s == 0 else note if note else f'diff {s}'} ({rec['tiers'][name]['wall_s']} s)")

    for name in ('t0', 't_fix', 't1', 't2', 't3'):
        if name in fns:
            step(name, fns[name])
    if rec['best_score'] != 0 and 't4' in cfg['tiers']:
        current_fp = fingerprint(rec['best'])
        prior_t4 = rec['tiers'].get('t4')
        t4_needed = prior_t4 is None or (isinstance(prior_t4, dict) and prior_t4.get('input_sha') != current_fp)
        if t4_needed:
            llm_enabled = bool(cfg.get('llm') or cfg.get('codex'))
            provider = (cfg.get('llm_provider') or 'codex').strip().lower()
            reason = gate(rec, cfg, parked) if llm_enabled else f'{provider} not enabled'
            rec['gate'] = reason or 'pass'
            if reason:
                say(f"{rec['target']} t4: not sent ({reason})")
            if reason is None:
                rec['sent'].append(current_fp)
                before = rec['best_score']
                step('t4', fns['t4'])
                if better(rec['best_score'], before):
                    rec['tiers'].pop('t5', None)  # new LLM draft: re-run CPU repair on it
    if 't5' in cfg['tiers'] and rec['tiers'].get('t4', {}).get('improved') and 't5' not in rec['tiers']:
        sub = {}
        for name in ('t2', 't3'):
            if rec['best_score'] == 0:
                break
            s, dr, info = fns[name](rec['target'], rec['best_score'], rec['best'], cfg)
            sub[name] = dict(info or {}, score=s)
            if better(s, rec['best_score']) and dr:
                rec['best'], rec['best_score'] = keep(dr), s
        rec['tiers']['t5'] = dict(sub, score=rec['best_score'])
    rec['done'] = rec['best_score'] == 0 or all(t in rec['tiers'] for t in cfg['tiers'] if t != 't4' or rec.get('gate') == 'pass')
    on_change(rec, None)
    return rec


def new_record(target):
    return {'target': target, 'best': None, 'best_score': None, 'tiers': {}, 'sent': [], 'gate': None, 'done': False}


def load_state(path, targets=None):
    if str(path).endswith('.db'):
        import match_db
        return match_db.ladder_load(path, targets)
    return json.loads(Path(path).read_text()) if Path(path).is_file() else {}


def save_state(path, state):
    if str(path).endswith('.db'):
        import match_db
        return match_db.ladder_save(path, state)
    from atomic_write import write_atomic
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    write_atomic(str(path), json.dumps(state, indent=1) + '\n')


def why(r):
    """Plain-language reason a step gave no usable result (dashboard tooltip), else None."""
    if r is None or (r.get('score') is not None and 'skipped' not in r and 'blocked' not in r):
        return None
    skipped, blocked = r.get('skipped') or '', r.get('blocked') or ''
    if blocked:
        if blocked.startswith('max-') and blocked.endswith('-calls'):
            provider = blocked[4:-6]
            pn = {'codex': 'Codex', 'claude': 'Claude', 'gemini': 'Gemini', 'llm': 'LLM'}.get(provider, 'LLM')
            return f'{pn} call limit reached'
        return blocked
    for key, text in (('no twin', 'No matched twin to copy'), ('perm-time 0', 'Shuffle turned off'),
                      ('target-only paddub', "Needs padding the compiler won't add"), ('no draft', 'No draft to work on'),
                      ('no compile', "Draft doesn't compile"), ('library', 'Library code, kept as assembly'),
                      ('diff', 'Too far off to shuffle'), ('similarity', 'Too far off to shuffle')):
        if skipped.startswith(key):
            return text
    if r.get('needs_splice') is False or 'similarity' in r:
        return 'Shuffled, nothing better found'
    return skipped or 'No better version found'


def grid_row(rec, current=None):
    """One dashboard row: cells[t] = diff | 'skip' | None (not reached); notes[t] = plain reason."""
    cells, notes = {}, {}
    for t in TIERS:
        r = rec['tiers'].get(t)
        cells[t] = None if r is None else 'skip' if why(r) else r['score']
        if why(r):
            notes[t] = why(r)
    return dict(target=rec['target'], best=rec['best_score'], gate=rec.get('gate'),
                current=current if current is not None else rec.get('current'), cells=cells, notes=notes, integrated=rec.get('integrated'))


def report(state):
    """Per-tier yield: entered, improved, matches (first MATCH tier), LLM calls/cost."""
    out = {t: dict(ran=0, improved=0, match=0) for t in TIERS}
    calls, usd, gated = 0, 0.0, {}
    for rec in state.values():
        first = None
        for t in TIERS:
            r = rec['tiers'].get(t)
            if r is None or 'skipped' in r:
                continue
            out[t]['ran'] += 1
            out[t]['improved'] += bool(r.get('improved'))
            if r.get('score') == 0 and first is None:
                first = t
        if first:
            out[first]['match'] += 1
        t4 = rec['tiers'].get('t4') or {}
        u = t4.get('usage') or {}
        calls += t4.get('calls', 1 if t4 and 'blocked' not in t4 else 0)
        usd += u.get('cost_usd') or 0
        if rec.get('gate'):
            g = rec['gate'].split(' ')[0]
            gated[g] = gated.get(g, 0) + 1
    return dict(tiers=out, targets=len(state), matched=sum(r['best_score'] == 0 for r in state.values()),
                llm_calls=calls, llm_usd=round(usd, 4),
                codex_calls=calls, codex_usd=round(usd, 4), gate=gated)


def parse_tiers(spec):
    """'0-3', '2', or a list of steps such as 't0,t_fix,t2'; always returned in running order."""
    if ',' in spec or spec.startswith('t'):
        want = set(spec.split(','))
        if not want <= set(STEPS):
            raise SystemExit('unknown step: ' + ', '.join(sorted(want - set(STEPS))))
        return [t for t in STEPS if t in want]
    lo, _, hi = spec.partition('-')
    return [f't{i}' for i in range(int(lo), int(hi or lo) + 1)]


def reopen(state, targets, tiers):
    """R163 --rerun: forget the chosen steps' old results so they run again. The best draft, its score and the list of
    drafts already sent to a model stay, so an unchanged draft is never paid for twice."""
    for t in targets:
        rec = state.get(t)
        if rec and rec['best_score'] != 0:
            for name in tiers:
                if name != 't4' or fingerprint(rec['best']) not in rec['sent']:
                    rec['tiers'].pop(name, None)
            rec['done'] = False


def run(targets, cfg, fns=None, parked=None, manifest=None):
    import scratch_runs
    """Walk every target; state saved after each tier. manifest(rows) mirrors the grid."""
    fns = fns or TIER_FNS
    is_db = str(cfg['state']).endswith('.db')
    state = load_state(cfg['state'], set(targets) if is_db else None)
    for t in targets:
        state.setdefault(t, new_record(t))
    if cfg.get('rerun'):
        reopen(state, targets, cfg['tiers'])

    def on_change(rec, current):
        rec['current'] = current
        save_state(cfg['state'], {rec['target']: rec} if is_db else state)
        if manifest:
            manifest([grid_row(r, current if r is rec else None) for r in state.values() if r['target'] in targets])

    import match_db
    if is_db:
        match_db.ladder_clear_current(ROOT / 'try/matching')  # R159: markers left by a killed run are not live
    try:
        for n, t in enumerate(targets, 1):
            if cfg.get('say'):
                cfg['say'](f"[{n}/{len(targets)}] {t}" + (': already a match' if state[t]['best_score'] == 0 else ''))
            if state[t]['best_score'] != 0:  # finished tiers are skipped inside
                run_target(state[t], cfg, fns, parked or {}, on_change)
                scratch_runs.release_children()  # R145: per-target tier work is not needed once its drafts are promoted
            if cfg.get('budget') is not None and cfg['budget'].reason:
                break
    finally:
        if is_db:
            match_db.ladder_clear_current(ROOT / 'try/matching')
    return state


def resolve_targets(a):
    """Targets from matching.db (--run, --set) or, for old callers, a file. Exactly one source."""
    given = [x for x in (a.targets, a.run_id, a.target_set) if x]
    if len(given) != 1:
        raise SystemExit('give exactly one target source: --set NAME, --run ID or a targets file')
    if a.run_id:
        import match_db
        row = match_db.run_get(ROOT / 'try/matching', a.run_id)
        listed = (row or {}).get('settings', {}).get('targets')
        if not isinstance(listed, list) or not listed:
            raise SystemExit(f'run {a.run_id} has no targets in matching.db')
        return [str(t).split()[0] for t in listed]
    if a.target_set:
        import match_dashboard_cvs2 as dash
        try:
            return dash.Cvs2Adapter.for_selection(ROOT).ladder_targets(
                dict(set=a.target_set, tu=a.tu or '', count=a.count, llm_provider=a.llm_provider), a.max_diff)
        except (ValueError, OSError) as error:
            raise SystemExit(str(error))
    return [l.split()[0] for l in Path(a.targets).read_text().splitlines() if l.strip()]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('targets', nargs='?', help='legacy: file of TU/FN lines; prefer --run or --set (targets live in matching.db)')
    src = r.add_argument_group('target source (matching.db)')
    src.add_argument('--run', dest='run_id', help='read targets from this runs row (settings.targets), as the dashboard records them')
    src.add_argument('--set', dest='target_set', choices=('near', 'rank', 'tu', 'blocked', 'retry'), help='select targets the way the dashboard does')
    src.add_argument('--tu', help='TU name for --set tu')
    src.add_argument('--count', type=int, default=10, help='how many targets for --set (1-100)')
    r.add_argument('--callee-first', action='store_true',
                   help='R178: run targets with no unmatched ELF-LOCAL callee first, most callers unblocked first')
    r.add_argument('--tiers', default='0-5', help='range (0-3) or steps in any order (t0,t_fix,t1,t2,t3,t4,t5)')
    r.add_argument('--rerun', action='store_true', help='run the chosen steps again even where they already ran on this draft')
    r.add_argument('--llm', '--codex', dest='llm', action='store_true', help='allow t4 LLM refinement calls (spends tokens)')
    r.add_argument('--llm-calls', '--codex-calls', dest='llm_calls', type=int, default=20, help='per-run LLM call cap (dispatches, not dollars)')
    r.add_argument('--llm-attempts', '--codex-attempts', dest='llm_attempts', type=int, default=2, help='attempts per target')
    r.add_argument('--llm-provider', choices=LLM_PROVIDERS, default='codex', help='t4 LLM CLI provider (codex, claude, gemini)')
    r.add_argument('--llm-model', default=None, help='t4 LLM model name (default: provider default)')
    r.add_argument('--max-diff', type=int, default=8)
    r.add_argument('--perm-time', type=int, default=0, help='permuter seconds per function; 0 = off (R110: 0 matches in R68 and ladder runs)')
    r.add_argument('--perm-max-diff', type=int, default=6, help='permute when diff <= this even below 0.95 similarity')
    r.add_argument('--perm-time-close', type=int, default=300, help='minimum permuter seconds when diff <= 3')
    r.add_argument('--repair-seconds', type=int, default=30)
    r.add_argument('--reopen-t4', action='store_true', help='clear prior t4 results in matching.db so targets can be retried with updated bundle')
    r.add_argument('--state', default=str(DEFAULT_STATE))
    p = sub.add_parser('report')
    p.add_argument('--state', default=str(DEFAULT_STATE))
    i = sub.add_parser('integrate', help='apply and commit verified matches; never pushes')
    selection = i.add_mutually_exclusive_group()
    selection.add_argument('--state', help='run state (default: latest run)')
    selection.add_argument('--all', action='store_true', help='deduplicate outstanding matches across all ladder runs')
    i.add_argument('--result', help='write structured result JSON here')
    i.add_argument('--targets', help='file of TU/FN lines: integrate only these ladder matches')
    a = ap.parse_args()
    if a.cmd == 'integrate':
        import match_ladder_integrate as integration
        paths = integration.states(ROOT)[:None if a.all else 1]
        try:
            only = {l.split()[0] for l in Path(a.targets).read_text().splitlines() if l.strip()} if a.targets else None
            result = integration.integrate(ROOT, paths, only)
            if a.result:
                save_state(a.result, result)
            print(json.dumps(result, indent=1))
        except (ValueError, OSError) as error:
            result = dict(error=str(error))
            if a.result:
                save_state(a.result, result)
            print(json.dumps(result))
            return 1
        return 0
    if a.cmd == 'report':
        print(json.dumps(report(load_state(DEFAULT_STATE)), indent=1))
        return
    import match_daemon as d
    import matching as m
    import scratch_runs
    targets = resolve_targets(a)
    if getattr(a, 'callee_first', False):
        import match_callee_order as mco
        targets = mco.order_callee_first(targets, mco.readiness_now())
    state_path = DEFAULT_STATE  # --state is accepted for old callers but ignored (R144)
    cfg = dict(tiers=parse_tiers(a.tiers), llm=a.llm, codex=a.llm,
               llm_attempts=a.llm_attempts, codex_attempts=a.llm_attempts, max_diff=a.max_diff,
               perm_time=a.perm_time, perm_max_diff=a.perm_max_diff, perm_time_close=a.perm_time_close, repair_seconds=a.repair_seconds, state=state_path,
               out=LEGACY_OUT, budget=CallBudget(a.llm_calls, a.llm_provider) if a.llm else None,
               llm_provider=a.llm_provider, llm_model=a.llm_model, rerun=a.rerun,
               say=lambda text: print(time.strftime('%H:%M:%S'), text, flush=True))
    parked = d.parked_targets(m.default_queue() / 'attempts.jsonl')
    # Readers share the queue context lock; integration needs exclusive access.
    if getattr(a, 'reopen_t4', False):
        import match_db
        store = Path(a.state).parent if str(a.state).endswith('.db') else DEFAULT_STATE.parent
        loaded = match_db.ladder_load(store, set(targets))
        modified = {}
        for t, r in loaded.items():
            tiers = r.get('tiers')
            if isinstance(tiers, dict) and 't4' in tiers:
                tiers.pop('t4', None)
                tiers.pop('t5', None)
                r.pop('gate', None)
                r['done'] = False
                modified[t] = r
        if modified:
            match_db.ladder_save(store, modified)

    with m.Queue(m.default_queue()).integration(shared=True), scratch_runs.scope('ladder', repo=ROOT) as run_dir:
        if m.legacy_claim():
            raise ValueError('Matching / automatch row is claimed; wait for release.')
        def manifest(rows):
            with scratch_runs.locked(run_dir) as data:
                data['settings'] = dict(total=len(targets), tiers=cfg['tiers'], llm=a.llm, codex=a.llm, max_diff=a.max_diff,
                                        llm_provider=a.llm_provider if a.llm else None,
                                        llm_model=(a.llm_model or DEFAULT_LLM_MODELS[a.llm_provider]) if a.llm else None)
                data['ladder'] = rows
        state = run(targets, cfg, parked=parked, manifest=manifest)
        rep = report({t: state[t] for t in targets})
        (run_dir / 'logs').mkdir(exist_ok=True)
        (run_dir / 'logs/report.json').write_text(json.dumps(rep, indent=1) + '\n')
    print(json.dumps(rep, indent=1))


if __name__ == '__main__':
    sys.exit(main())
