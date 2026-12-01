#!/usr/bin/env python3
"""Queue concurrency and integration safety tests; no real compiler or repo edits."""
import concurrent.futures
import hashlib
import io
import json
import os
import multiprocessing
from pathlib import Path
import subprocess
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch


def rescore_match(args, kw):
    if 'tools/tucmp.py' in args: kw['stdout'].write('tu/f: MATCH\n')
    return subprocess.CompletedProcess(args, 0)
import matching as m


def claim_one(args):
    path, owner = args
    try:
        return m.Queue(path).claim(owner)['target']
    except ValueError:
        return None


def lock_probe(path, shared):
    try:
        with m.Queue(path).integration(shared=shared):
            return True
    except ValueError:
        return False


class MatchingInputGuard(unittest.TestCase):
    def test_automatch_context_strips_mwcc_asm_qualifier(self):
        import automatch
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'src').mkdir()
            (root / 'include').mkdir()
            (root / 'src/example.c').write_text('asm void handler(void);\nvoid normal(void);\n')
            with patch.object(automatch.os, 'listdir', side_effect=lambda path: {'src': ['example.c'], 'include': []}[path]), \
                    patch('builtins.open', side_effect=lambda path, *a, **kw: (root / path).open(*a, **kw)):
                decl = automatch.prototypes()
            self.assertEqual(decl['handler'], 'void handler(void);')
            self.assertEqual(decl['normal'], 'void normal(void);')

    def test_handwritten_instruction_classification(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            asm = root / 'asm/nonmatchings/tu/f.s'
            asm.parent.mkdir(parents=True)
            with patch.object(m, 'ROOT', root):
                for opcode in ('syscall', 'ei', 'di', 'sync', 'break', 'mtc0', 'mfc0'):
                    with self.subTest(opcode=opcode):
                        asm.write_text('/* Handwritten function */\n    /* address */  ' + opcode + ' $v0 /* handwritten instruction */\n')
                        self.assertEqual(m.unmatchable('tu/f'), 'handwritten asm')
                for instruction in ('addi $v0, $v0, 1 /* handwritten instruction */',
                                    'syscall 0', 'addi $v0, $v0, 1 /* handwritten instruction */ # syscall'):
                    with self.subTest(instruction=instruction):
                        asm.write_text('/* Handwritten function */\n    /* address */  ' + instruction + '\n')
                        self.assertIsNone(m.unmatchable('tu/f'))

    def test_library_tu_classification(self):
        for tu in ('lobby', 'cleanup', 'errno', 'dvci_2F9568', 'srd'):
            with self.subTest(tu=tu):
                self.assertIn('SDK/library', m.unmatchable(tu + '/example'))

    def test_dirty_variant_module_blocks_work(self):
        def status(args, **kwargs):
            self.assertIn('tools/automatch_variants.py', args)
            return subprocess.CompletedProcess(args, 0, ' M tools/automatch_variants.py\n')
        with patch.object(m, 'command', side_effect=status):
            with self.assertRaisesRegex(ValueError, 'uncommitted changes'):
                m.ensure_inputs()


class QueueTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.q = m.Queue(Path(self.temp.name) / 'queue')

    def test_phase_whitelist_owner_and_recovery(self):
        self.q.add(['tu/f'])
        task = self.q.claim('daemon')
        m.set_phase(self.q, 'tu/f', 'daemon', task['token'], dict(stage='tier0', secret='hidden'))
        with self.q.state() as state:
            self.assertEqual(state['tasks']['tu/f']['phase'], dict(stage='tier0'))
        for owner, token in [('other', task['token']), ('daemon', 'wrong')]:
            with self.assertRaises(ValueError):
                m.set_phase(self.q, 'tu/f', owner, token, dict(stage='committing'))
        with self.assertRaises(ValueError):
            m.set_phase(self.q, 'tu/f', 'daemon', task['token'], dict(stage='model', tier='cheap',
                        model='/private/prompt', attempt=1, total=3))
        m.recover(self.q, SimpleNamespace(target='tu/f', expected_owner='daemon', force=True,
                                        reason='fixture', stale_after=120))
        with self.q.state() as state:
            self.assertIsNone(state['tasks']['tu/f']['phase'])

    def test_r232_record_tucmp_attempt_on_own_claim_only(self):
        import match_db
        self.q.add(['tu/f'])
        task = self.q.claim('swarm-r9-w1')
        row = m.record_tucmp(self.q, 'tu/f', 'swarm-r9-w1', task['token'], 'diff=3', 'void f(void) {}\n')
        self.assertEqual((row['kind'], row['diff_after'], row['outcome'], row['owner']), ('tucmp', 'diff=3', 'diff', 'swarm-r9-w1'))
        self.assertTrue(row['evidence'].startswith('sha256:'))
        m.record_tucmp(self.q, 'tu/f', 'swarm-r9-w1', task['token'], 'MATCH', 'x')
        for owner, token in [('other', task['token']), ('swarm-r9-w1', 'wrong')]:
            with self.assertRaises(ValueError):
                m.record_tucmp(self.q, 'tu/f', owner, token, 'MATCH', 'x')
        with self.assertRaises(ValueError):
            m.record_tucmp(self.q, 'tu/nope', 'swarm-r9-w1', task['token'], 'MATCH', 'x')
        con = match_db.connect(match_db.db_path(self.q.path))
        try:
            rows = con.execute("SELECT diff_after, outcome FROM attempts WHERE kind='tucmp' ORDER BY created_at").fetchall()
        finally:
            con.close()
        self.assertEqual([tuple(r) for r in rows], [('diff=3', 'diff'), ('MATCH', 'match')])
        with self.q.state() as state:  # the claim itself is untouched
            self.assertEqual(state['tasks']['tu/f']['status'], 'claimed')
            self.assertFalse(state['tasks']['tu/f'].get('visit_runs'))

    def set_bands(self, diffs, parked=()):
        import match_db
        con = match_db.connect(match_db.db_path(self.q.path))
        try:
            with match_db.tx(con):
                for t, d in diffs.items():
                    con.execute('UPDATE targets SET best_diff=?, parked_reason=? WHERE target=?',
                                (d, 'fixture' if t in parked else None, t))
        finally:
            con.close()

    def test_r191_best_draft_writes_stored_text_or_stops(self):
        import match_db
        self.q.add(['tu/kept', 'tu/empty'])
        con = match_db.connect(match_db.db_path(self.q.path))
        try:
            with match_db.tx(con):
                self.assertTrue(match_db.offer_draft(con, 'tu/kept', 2, 'void kept(void) {}\n'))
        finally:
            con.close()
        out = Path(self.temp.name) / 'sub' / 'best.c'
        with patch('sys.stdout', new_callable=io.StringIO) as stdout:
            m.cmd_best_draft(self.q, SimpleNamespace(target='tu/kept', out=str(out)))
        self.assertEqual(out.read_text(), 'void kept(void) {}\n')
        self.assertEqual(json.loads(stdout.getvalue())['best_diff'], 2)
        with self.assertRaisesRegex(SystemExit, 'no stored best draft'):
            m.cmd_best_draft(self.q, SimpleNamespace(target='tu/empty', out=str(out)))

    def test_r181_band_claim_order_and_exclusions(self):
        diffs = {'a/far': 61, 'a/mid': 12, 'a/none': None, 'a/zero': 0, 'b/near': 4, 'b/edge': 60,
                 'b/parked': 2, 'c/near': 3}
        self.q.add(list(diffs))
        self.set_bands(diffs, parked={'b/parked'})
        got = [self.q.claim('w%d' % i, max_diff=60)['target'] for i in range(4)]
        self.assertEqual(got, ['c/near', 'b/near', 'a/mid', 'b/edge'])
        with self.assertRaisesRegex(ValueError, 'no available tasks in the model band'):
            self.q.claim('w9', max_diff=60)
        # Without routing the old queue order still applies.
        self.assertEqual(self.q.claim('plain')['target'], 'a/far')

    def test_r181_prefer_tu_only_within_bucket(self):
        diffs = {'x/near': 2, 'y/mid': 15, 'y/near': 5}
        self.q.add(list(diffs))
        self.set_bands(diffs)
        self.assertEqual(self.q.claim('w1', max_diff=60, prefer_tu='y')['target'], 'y/near')
        self.assertEqual(self.q.claim('w2', max_diff=60, prefer_tu='y')['target'], 'x/near')
        with self.assertRaises(ValueError):
            self.q.claim('w4', max_diff=10)

    def test_r198_band_routes_on_tu_context_diff(self):
        import match_db
        from diff_causes import sha
        diffs = {'tu/broken': 2, 'tu/worse': 3, 'tu/better': 40, 'tu/stale': 4, 'tu/plain': 10}
        self.q.add(list(diffs))
        self.set_bands(diffs)
        con = match_db.connect(match_db.db_path(self.q.path))
        try:
            with match_db.tx(con):
                for t in diffs:
                    con.execute('UPDATE targets SET best_draft_text=? WHERE target=?', (t + ' text', t))
        finally:
            con.close()
        src = Path(self.temp.name) / 'src'
        src.mkdir()
        (src / 'tu.c').write_text('INCLUDE_ASM("asm/nonmatchings/tu", f);\n')
        key = lambda t: sha(t + ' text') + ':' + sha((src / 'tu.c').read_text())  # noqa: E731
        cache = {'tu/broken': dict(primary='compile', diff=None, key=key('tu/broken')),   # isolated 2, no TU compile
                 'tu/worse': dict(primary='calls', diff=70, key=key('tu/worse')),         # 3 isolated, 70 in TU
                 'tu/better': dict(primary='regalloc', diff=1, key=key('tu/better')),
                 'tu/stale': dict(primary='compile', diff=None, key='0' * 16 + ':' + '0' * 16)}  # old draft: ignored
        path = Path(self.temp.name) / 'cache.json'
        path.write_text(json.dumps(cache))
        with patch.object(m, 'TU_CAUSES', path), patch.object(m, 'TU_SRC', src):
            plan = m.band_plan(self.q, 60)
            self.assertEqual([r['target'] for r in plan['order']], ['tu/better', 'tu/stale', 'tu/plain'])
            self.assertEqual(plan['counts']['tu-compile (repair first)'], 1)
            self.assertEqual(self.q.claim('w1', max_diff=60)['target'], 'tu/better')
            self.assertEqual(m.band_info(self.q.path)['tu/better'][0], 40)  # visit bookkeeping keeps the stored diff

    def test_r199_seeded_tu_ignores_pre_seeded_cache_key(self):
        """A TU-context score cached before the seeded build (no :seeded epoch) is stale for a seeded TU."""
        import match_db
        from diff_causes import sha
        self.q.add(['tu/old', 'tu/new'])
        self.set_bands({'tu/old': 3, 'tu/new': 3})
        con = match_db.connect(match_db.db_path(self.q.path))
        try:
            with match_db.tx(con):
                for t in ('tu/old', 'tu/new'):
                    con.execute('UPDATE targets SET best_draft_text=? WHERE target=?', (t + ' text', t))
        finally:
            con.close()
        src = Path(self.temp.name) / 'src'
        src.mkdir()
        (src / 'tu.c').write_text('INCLUDE_ASM("asm/nonmatchings/tu", f);\n')
        key = lambda t: sha(t + ' text') + ':' + sha((src / 'tu.c').read_text())  # noqa: E731
        cache = {'tu/old': dict(primary='regalloc', diff=1, key=key('tu/old')),
                 'tu/new': dict(primary='regalloc', diff=9, key=key('tu/new') + ':seeded')}
        path = Path(self.temp.name) / 'cache.json'
        path.write_text(json.dumps(cache))
        with patch.object(m, 'TU_CAUSES', path), patch.object(m, 'TU_SRC', src), \
                patch.dict(os.environ, {'MWCC_SEED': '1'}):
            info = m.band_info_tu(self.q.path)
        self.assertEqual((info['tu/old'][0], info['tu/new'][0]), (3, 9))  # old key ignored, seeded key used

    def test_r181_band_plan(self):
        diffs = {'a/one': 1, 'a/far': 99, 'a/none': None, 'a/mid': 30, 'a/park': 3}
        self.q.add(list(diffs))
        self.set_bands(diffs, parked={'a/park'})
        plan = m.band_plan(self.q, 60, limit=5)
        self.assertEqual((plan['available'], plan['eligible']), (5, 2))
        self.assertEqual([r['target'] for r in plan['order']], ['a/one', 'a/mid'])
        self.assertEqual(plan['counts'], {'1-5': 1, '21-60': 1, 'far (>60, not sent to models)': 1,
                                          'no-draft (CPU tiers first)': 1, 'parked': 1})

    def sup_root(self):
        root = Path(self.temp.name) / 'repo'
        (root / 'include').mkdir(parents=True, exist_ok=True)
        (root / 'include/types.h').write_text('x')
        return root

    def test_r182_visit_block_rules(self):
        v = lambda before, inputs='i', hyp='': dict(inputs=inputs, hypothesis=hyp, best_before=before, run='r0')
        self.assertIsNone(m.visit_block([], 'i', '', 9, 3))
        self.assertEqual(m.visit_block([v(9)], 'i', '', 9, 3), 'no improvement and inputs unchanged since the last visit')
        self.assertIsNone(m.visit_block([v(9)], 'i', '', 4, 3))           # improved since last visit
        self.assertIsNone(m.visit_block([v(9)], 'j', '', 9, 3))           # inputs changed
        self.assertIsNone(m.visit_block([v(9)], 'i', 'new idea', 9, 3))   # new hypothesis
        self.assertEqual(m.visit_block([v(9)] * 3, 'i', '', 1, 3), 'visit cap 3 reached')
        self.assertIsNone(m.visit_block([v(9)] * 3, 'i', 'new idea', 9, 3))  # retry reason passes the cap
        self.assertIsNotNone(m.visit_block([v(9, hyp='new idea')], 'i', 'new idea', 9, 3))
        legacy = [dict(inputs='i', hypothesis='')]                          # pre-R182 record: never "improved"
        self.assertIsNotNone(m.visit_block(legacy, 'i', '', 2, 3))
        self.assertEqual(m.visit_block([v(9)], 'j', '', 1, 3, supervisor_run='r0'), 'already assigned in this run')

    def test_r182_attempt_limit_enforced_by_run(self):
        self.q.add(['tu/f'])
        task = self.q.claim('worker', attempt_limit=1)
        a = SimpleNamespace(target='tu/f', owner='worker', token=task['token'], draft=None)
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), \
                patch.object(m.tempfile, 'mkdtemp', side_effect=OSError('setup')):
            with self.assertRaises(OSError): m.run_task(self.q, a)
            with self.assertRaisesRegex(ValueError, 'attempt limit reached'): m.run_task(self.q, a)
        with self.q.state() as s:
            self.assertEqual(s['tasks']['tu/f']['visit_runs'], 1)

    def test_r182_visits_park_and_retry(self):
        import match_db
        self.q.add(['tu/near', 'tu/sub'])
        self.set_bands({'tu/near': 9, 'tu/sub': 30})
        with self.q.state() as s:   # a near miss another runner left submitted
            s['tasks']['tu/sub'].update(status='submitted', result='diff=30')
        root = self.sup_root()
        with patch.object(m, 'ROOT', root):
            c = self.q.claim('w1', supervisor=True, supervisor_run='r1', max_diff=60, max_visits=3, attempt_limit=4)
            self.assertEqual((c['target'], c['attempt_limit'], c['supervisor_attempts'][-1]['best_before']), ('tu/near', 4, 9))
            c2 = self.q.claim('w2', supervisor=True, supervisor_run='r1', max_diff=60, max_visits=3)
            self.assertEqual(c2['target'], 'tu/sub')
            for t in ('tu/near', 'tu/sub'):
                with self.q.state() as s: s['tasks'][t].update(status='available', owner=None, token=None)
            # tu/near improved 9 -> 4 during the visit; tu/sub did not.
            self.set_bands({'tu/near': 4, 'tu/sub': 30})
            r = m.record_visit(self.q, 'tu/near', 'r1', 'tried decl order; swapped temps', tokens_in=1000, max_visits=3,
                               cache_read=800)
            self.assertIsNone(r['parked'])
            r = m.record_visit(self.q, 'tu/sub', 'r1', 'tried casts', max_visits=3)
            self.assertIn('did not improve', r['parked'])
            c = self.q.claim('w3', supervisor=True, supervisor_run='r2', max_diff=60, max_visits=3)
            self.assertEqual(c['target'], 'tu/near')
            self.assertEqual(c['hypotheses'], ['tried decl order; swapped temps'])
            with self.assertRaises(ValueError):  # tu/sub parked, tu/near taken
                self.q.claim('w4', supervisor=True, supervisor_run='r2', max_diff=60, max_visits=3)
            c = self.q.claim('w5', supervisor=True, supervisor_run='r3', max_diff=60, max_visits=3, retry_reason='new idea')
            self.assertEqual(c['target'], 'tu/sub')
        con = match_db.connect(match_db.db_path(self.q.path), readonly=True)
        self.assertIsNone(con.execute("SELECT parked_reason FROM targets WHERE target='tu/sub'").fetchone()[0])
        rows = con.execute("SELECT tokens_in, outcome FROM attempts WHERE kind='visit' ORDER BY rowid").fetchall()
        extra = json.loads(con.execute("SELECT extra_json FROM attempts WHERE kind='visit' ORDER BY rowid").fetchone()[0])
        self.assertEqual(extra.get('cache_read'), 800)
        con.close()
        self.assertEqual([tuple(r) for r in rows], [(1000, 'improved'), (None, 'parked')])

    def test_r182_visit_cap_parks_even_when_improving(self):
        self.q.add(['tu/f'])
        root = self.sup_root()
        with patch.object(m, 'ROOT', root):
            for i, diff in enumerate((20, 10)):
                self.set_bands({'tu/f': diff})
                self.q.claim('w%d' % i, supervisor=True, supervisor_run='r%d' % i, max_diff=60, max_visits=2)
                with self.q.state() as s: s['tasks']['tu/f'].update(status='available', owner=None, token=None)
                self.set_bands({'tu/f': diff - 5})
                r = m.record_visit(self.q, 'tu/f', 'r%d' % i, max_visits=2)
            self.assertIn('visit cap 2', r['parked'])

    def test_r183_record_run_writes_runs_row(self):
        import match_db
        self.q.add(['tu/f'])
        summary = Path(self.temp.name) / 'summary.json'
        summary.write_text(json.dumps({'accepted': ['tu/f'], 'stop': 'yield: x', 'stop_code': 'yield', 'targets': [1, 2]}))
        m.cmd_record_run(self.q, SimpleNamespace(run_id='sup-1', purpose='supervisor', status='completed',
                                                stop_reason='yield: yield: x', summary=str(summary)))
        row = match_db.runs_list(self.q.path, purpose='supervisor')[0]
        self.assertEqual((row['run_id'], row['status'], row['stop_reason']), ('sup-1', 'completed', 'yield: yield: x'))
        self.assertEqual(row['summary']['stop_code'], 'yield')
        self.assertNotIn('targets', row['summary'])

    def test_concurrent_claims_are_unique(self):
        self.q.add(['tu/f' + str(i) for i in range(8)])
        ctx = multiprocessing.get_context('spawn')
        with concurrent.futures.ProcessPoolExecutor(4, mp_context=ctx) as pool:
            result = list(pool.map(claim_one, [(str(self.q.path), 'worker' + str(i)) for i in range(16)]))
        taken = [x for x in result if x]
        self.assertEqual(len(taken), 8)
        self.assertEqual(len(set(taken)), 8)

    def test_reader_writer_exclusion(self):
        ctx = multiprocessing.get_context('spawn')
        with concurrent.futures.ProcessPoolExecutor(1, mp_context=ctx) as pool:
            with self.q.integration(shared=True):
                self.assertTrue(pool.submit(lock_probe, str(self.q.path), True).result())
                self.assertFalse(pool.submit(lock_probe, str(self.q.path), False).result())
            with self.q.integration():
                self.assertFalse(pool.submit(lock_probe, str(self.q.path), True).result())
            self.assertTrue(pool.submit(lock_probe, str(self.q.path), False).result())

    def test_owner_and_token_required(self):
        self.q.add(['tu/f'])
        task = self.q.claim('claude')
        with self.q.state() as s:
            with self.assertRaises(ValueError): self.q.owned(s, 'tu/f', 'codex', task['token'])
            with self.assertRaises(ValueError): self.q.owned(s, 'tu/f', 'claude', 'wrong')
        with self.q.state() as s:
            self.assertEqual(s['tasks']['tu/f']['owner'], 'claude')

    def test_failed_transaction_preserves_state(self):
        self.q.add(['tu/f'])
        with self.assertRaises(RuntimeError):
            with self.q.state() as s:
                s['tasks'].clear()
                raise RuntimeError()
        with self.q.state() as s: self.assertIn('tu/f', s['tasks'])

    def test_supervisor_parks_unchanged_targets_across_restarts(self):
        root = Path(self.temp.name) / 'repo'
        (root / 'src').mkdir(parents=True)
        (root / 'src/tu.c').write_text('INCLUDE_ASM("asm/nonmatchings/tu", f);\n')
        (root / 'src/unrelated.c').write_text('original')
        self.q.add(['tu/f'])
        with patch.object(m, 'ROOT', root):
            c = self.q.claim('first', supervisor=True, evidence='/tmp/first.json')
            with self.q.state() as s: s['tasks']['tu/f'].update(status='available', owner=None)
            restarted = m.Queue(self.q.path)
            with self.assertRaisesRegex(ValueError, 'no available'):
                restarted.claim('restart', supervisor=True)
            (root / 'src/unrelated.c').write_text('unrelated change')
            with self.assertRaises(ValueError): restarted.claim('still-parked', supervisor=True)
            c = restarted.claim('hypothesis', supervisor=True, retry_reason='use unsigned load', evidence='/tmp/second.json')
            self.assertEqual(c['previous_evidence'], '/tmp/first.json')
            with self.q.state() as s: s['tasks']['tu/f'].update(status='available', owner=None)
            with self.assertRaises(ValueError):
                restarted.claim('same-hypothesis', supervisor=True, retry_reason='use unsigned load')
            (root / 'src/tu.c').write_text('/* changed declarations */\nINCLUDE_ASM("asm/nonmatchings/tu", f);\n')
            self.assertEqual(restarted.claim('new-inputs', supervisor=True)['target'], 'tu/f')

    def test_supervisor_run_never_repeats_even_if_inputs_change(self):
        self.q.add(['tu/f', 'other/g'])
        with patch.object(m, 'matching_inputs', return_value='v1'):
            self.q.claim('w1', supervisor=True, supervisor_run='run1', targets=['tu/f'])
        with self.q.state() as s: s['tasks']['tu/f'].update(status='available', owner=None)
        with patch.object(m, 'matching_inputs', return_value='v2'):
            with self.assertRaises(ValueError):
                self.q.claim('w2', supervisor=True, supervisor_run='run1', targets=['tu/f'])
            self.assertEqual(self.q.claim('w3', supervisor=True, supervisor_run='run2', targets=['tu/f'])['target'], 'tu/f')

    def test_supervisor_shared_inputs_and_related_claims(self):
        root = Path(self.temp.name) / 'repo'
        (root / 'include').mkdir(parents=True)
        header = root / 'include/types.h'; header.write_text('original')
        self.q.add(['other/a', 'related/a', 'related/b'])
        with patch.object(m, 'ROOT', root):
            self.assertEqual(self.q.claim('w1', supervisor=True, prefer_tu='related')['target'], 'related/a')
            with self.q.state() as s: s['tasks']['related/a'].update(status='available', owner=None)
            self.assertEqual(self.q.claim('w2', supervisor=True, prefer_tu='related')['target'], 'related/b')
            header.write_text('changed')
            self.assertEqual(self.q.claim('w3', supervisor=True, prefer_tu='related')['target'], 'related/a')

    def integration_fixture(self):
        root = Path(self.temp.name) / 'repo'
        (root / 'src').mkdir(parents=True)
        source = root / 'src/tu.c'
        original = 'INCLUDE_ASM("asm/nonmatchings/tu", f);\n'
        source.write_text(original)
        (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | paths | – | free |\n')
        draft = root / 'f.c'; draft.write_text('void f(void) {}\n')
        manifest = root / 'manifest.json'
        manifest.write_text(json.dumps({'candidates': [{'draft_path': str(draft)}]}))
        self.q.add(['tu/f'])
        with self.q.state() as s:
            s['tasks']['tu/f'].update(status='submitted', manifest=str(manifest),
                                     draft_sha256=hashlib.sha256(draft.read_bytes()).hexdigest())
        return root, source, original, draft

    def test_r186_quality_gate_blocks_before_rescore(self):
        root, source, original, draft = self.integration_fixture()
        draft.write_text('void f(void) { asm("nop"); }\n')
        with self.q.state() as s:
            s['tasks']['tu/f']['draft_sha256'] = hashlib.sha256(draft.read_bytes()).hexdigest()
        calls = []
        def cmd(args, **kw):
            calls.append(args); return subprocess.CompletedProcess(args, 0)
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda *x: draft.read_text())
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake):
            with self.assertRaisesRegex(ValueError, 'quality gate: asm'):
                m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
        self.assertEqual(calls, [])  # no tucmp, no ninja
        self.assertEqual(source.read_text(), original)
        with self.q.state() as s:
            self.assertEqual(s['tasks']['tu/f']['gate_rejected']['reasons'], ['asm: inline assembly'])

    def test_non_match_rescore_skips_gates(self):
        root, source, original, draft = self.integration_fixture()
        calls = []
        def cmd(args, **kw):
            calls.append(args)
            if 'tools/tucmp.py' in args: kw['stdout'].write('tu/f: 4 diff lines\n')
            return subprocess.CompletedProcess(args, 0)
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda *x: draft.read_text())
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake):
            with self.assertRaisesRegex(ValueError, 'not MATCH'):
                m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
        self.assertNotIn(['ninja'], calls)
        self.assertEqual(source.read_text(), original)
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'submitted')

    def test_batch_bisects_to_the_failing_candidate(self):
        root = Path(self.temp.name) / 'repo'
        (root / 'src').mkdir(parents=True)
        (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | paths | – | free |\n')
        texts = {'a': 'INCLUDE_ASM("x", f);\nINCLUDE_ASM("x", g);\n', 'b': 'INCLUDE_ASM("x", h);\nINCLUDE_ASM("x", bad);\n'}
        for tu, text in texts.items(): (root / 'src' / (tu + '.c')).write_text(text)
        targets = ['a/f', 'a/g', 'b/h', 'b/bad']
        self.q.add(targets)
        for t in targets:
            draft = root / (t.replace('/', '_') + '.c'); draft.write_text('void %s(void) {}\n' % t.split('/')[1])
            manifest = root / (t.replace('/', '_') + '.json')
            manifest.write_text(json.dumps({'candidates': [{'draft_path': str(draft)}]}))
            with self.q.state() as s:
                s['tasks'][t].update(status='submitted', manifest=str(manifest),
                                     draft_sha256=hashlib.sha256(draft.read_bytes()).hexdigest())
        def cmd(args, **kw):
            if 'tools/tucmp.py' in args: kw['stdout'].write(f'{args[2]}/{args[3]}: MATCH\n')
            if args == ['ninja'] and 'void bad' in (root / 'src/b.c').read_text():
                raise subprocess.CalledProcessError(1, args)
            return subprocess.CompletedProcess(args, 0)
        apply = lambda text, tu, fn: text.replace(f'INCLUDE_ASM("x", {fn});', f'void {fn}(void) {{}}')
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda text, tu, fn, path: apply(text, tu, fn))
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake):
            r = m.integrate_batch(self.q, SimpleNamespace(targets=targets, owner='codex'))
        self.assertEqual(r['verified'], ['a/f', 'a/g', 'b/h'])
        self.assertEqual(list(r['rejected']), ['b/bad'])
        # baseline, all four (fail), [f,g] ok, [f,g,h] ok; bad inferred, nothing to rebuild
        self.assertEqual(r['builds'], 4)
        self.assertEqual((root / 'src/b.c').read_text(), 'void h(void) {}\nINCLUDE_ASM("x", bad);\n')
        with self.q.state() as s:
            self.assertEqual([s['tasks'][t]['status'] for t in targets], ['verified'] * 3 + ['rejected'])

    def batch_fixture(self, text, targets):
        root = Path(self.temp.name) / 'repo'
        (root / 'src').mkdir(parents=True)
        (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | paths | – | free |\n')
        (root / 'src/a.c').write_text(text)
        self.q.add(targets)
        for t in targets:
            draft = root / (t.replace('/', '_') + '.c'); draft.write_text('void %s(void) {}\n' % t.split('/')[1])
            manifest = root / (t.replace('/', '_') + '.json')
            manifest.write_text(json.dumps({'candidates': [{'draft_path': str(draft)}]}))
            with self.q.state() as s:
                s['tasks'][t].update(status='submitted', result='MATCH', manifest=str(manifest),
                                     draft_sha256=hashlib.sha256(draft.read_bytes()).hexdigest())
        apply = lambda text, tu, fn: text.replace(f'INCLUDE_ASM("x", {fn});', f's32 {fn}(s32 a) {{}}')
        return root, SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda text, tu, fn, path: apply(text, tu, fn))

    def test_batch_integrates_two_same_tu_matches(self):
        # R56: both pl01-style siblings rescore against one base and land in one build.
        targets = ['a/f', 'a/g']
        root, fake = self.batch_fixture('INCLUDE_ASM("x", f);\nINCLUDE_ASM("x", g);\n', targets)
        def cmd(args, **kw):
            if 'tools/tucmp.py' in args: kw['stdout'].write(f'{args[2]}/{args[3]}: MATCH\n')
            return subprocess.CompletedProcess(args, 0)
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake):
            r = m.integrate_batch(self.q, SimpleNamespace(targets=targets, owner='codex'))
        self.assertEqual((r['verified'], r['skipped'], r['builds']), (targets, {}, 2))
        self.assertEqual((root / 'src/a.c').read_text(), 's32 f(s32 a) {}\ns32 g(s32 a) {}\n')

    def test_batch_declares_local_match_static_and_rescores_callers(self):
        # R178: a static-safe ELF-LOCAL match lands static in the gated tree; callers are re-scored.
        targets = ['a/f', 'a/g']
        root, fake = self.batch_fixture('s32 f();\nINCLUDE_ASM("x", f);\nINCLUDE_ASM("x", g);\nINCLUDE_ASM("x", h);\n', targets)
        def cmd(args, **kw):
            if 'tools/tucmp.py' in args: kw['stdout'].write(f'{args[2]}/{args[3]}: MATCH\n')
            return subprocess.CompletedProcess(args, 0)
        seen = {}
        def rescore(q, static, logdir):
            seen['static'] = static
            return {'a/h': 3}
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), \
                patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake), \
                patch.object(m, 'static_policy', return_value={'a/f': True, 'a/g': False}), \
                patch.object(m, 'rescore_callers', side_effect=rescore):
            r = m.integrate_batch(self.q, SimpleNamespace(targets=targets, owner='codex'))
        self.assertEqual(r['verified'], targets)
        self.assertEqual((r['static'], r['rescored'], seen['static']), ({'a/f': 2}, {'a/h': 3}, ['a/f']))
        self.assertEqual((root / 'src/a.c').read_text(),
                         'static s32 f();\nstatic s32 f(s32 a) {}\ns32 g(s32 a) {}\nINCLUDE_ASM("x", h);\n')

    def test_batch_auto_static_can_be_disabled(self):
        targets = ['a/f']
        root, fake = self.batch_fixture('INCLUDE_ASM("x", f);\n', targets)
        def cmd(args, **kw):
            if 'tools/tucmp.py' in args: kw['stdout'].write(f'{args[2]}/{args[3]}: MATCH\n')
            return subprocess.CompletedProcess(args, 0)
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), \
                patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake), \
                patch.object(m, 'static_policy', return_value={'a/f': True}):
            r = m.integrate_batch(self.q, SimpleNamespace(targets=targets, owner='codex', auto_static=False))
        self.assertEqual(r['static'], {})
        self.assertEqual((root / 'src/a.c').read_text(), 's32 f(s32 a) {}\n')

    def test_parse_tucmp_and_callee_ready_rows(self):
        self.assertEqual(m.parse_tucmp('x\na/f: MATCH\n', 'a/f'), 'MATCH')
        self.assertEqual(m.parse_tucmp('a/f: 12 diff lines\nLUI MISMATCH\n', 'a/f'), 12)
        self.assertEqual(m.parse_tucmp('error\ncompile\n', 'a/f'), 'compile')
        rows = [dict(target='a/x', best_diff=1), dict(target='a/y', best_diff=2),
                dict(target='a/z', best_diff=3), dict(target='a/w', best_diff=4)]
        ready = {'a/x': dict(ready=False, callers_blocked=5, blockers=['q']),
                 'a/y': dict(ready=True, callers_blocked=0, blockers=[]),
                 'a/z': dict(ready=True, callers_blocked=2, blockers=[])}
        out = m.callee_ready_rows(rows, ready)
        self.assertEqual([(r['target'], r['callers_blocked']) for r in out], [('a/z', 2), ('a/y', 0)])
        self.assertEqual(len(m.callee_ready_rows(rows, ready, 1)), 1)

    def test_batch_names_signature_clash_and_keeps_sibling(self):
        # R56: tucmp exit 1 on a prototype clash is a named skip, not a bare CalledProcessError.
        targets = ['a/f', 'a/g']
        root, fake = self.batch_fixture('s32 g();\nINCLUDE_ASM("x", f);\nINCLUDE_ASM("x", g);\n', targets)
        def cmd(args, **kw):
            if 'tools/tucmp.py' in args:
                if args[3] == 'g':
                    kw['stdout'].write("#   function call 'g()' does not match\ncompile\n")
                    raise subprocess.CalledProcessError(1, args)
                kw['stdout'].write(f'{args[2]}/{args[3]}: MATCH\n')
            return subprocess.CompletedProcess(args, 0)
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake):
            r = m.integrate_batch(self.q, SimpleNamespace(targets=targets, owner='codex'))
        self.assertEqual(r['verified'], ['a/f'])
        self.assertRegex(str(r['skipped']['a/g']), 'signature clashes')
        with self.q.state() as s: self.assertEqual(s['tasks']['a/g']['status'], 'submitted')

    def test_retry_submitted_keeps_best_seed_and_history(self):
        # R52: CPU-only run leaves diff=N submitted; a model-tier run re-claims without recover.
        root = Path(self.temp.name)
        self.q.add(['tu/f', 'tu/m'])
        def submit(target, result, name):
            draft = root / name; draft.write_text(name)
            manifest = root / (name + '.json')
            manifest.write_text(json.dumps({'candidates': [{'draft_path': str(draft)}]}))
            with self.q.state() as s:
                s['tasks'][target].update(status='submitted', result=result, manifest=str(manifest), owner='cpu')
            return str(draft)
        best = submit('tu/f', 'diff=3', 'a.c')
        submit('tu/m', 'MATCH', 'm.c')
        with self.assertRaisesRegex(ValueError, r'tu/f: already submitted \(diff=3\); use --retry-submitted'):
            self.q.claim('model', targets=['tu/f'])
        with self.assertRaisesRegex(ValueError, 'tu/m: submitted'):
            self.q.claim('model', targets=['tu/m'], retry_submitted=True)  # MATCHes go to integration
        task = self.q.claim('model', targets=['tu/f'], retry_submitted=True)
        self.assertEqual((task['status'], task['seed']), ('claimed', {'draft': best, 'score': 3}))
        submit('tu/f', 'diff=7', 'b.c')  # worse retry: earlier draft stays the seed
        task = self.q.claim('model', targets=['tu/f'], retry_submitted=True)
        self.assertEqual(task['seed'], {'draft': best, 'score': 3})
        events = [h['event'] for h in task['history']]
        self.assertEqual(events.count('retry submitted'), 2)
        with self.q.state() as s:
            s['tasks']['tu/f']['status'] = 'integrating'
        with self.assertRaisesRegex(ValueError, 'tu/f: integrating'):
            self.q.claim('model', targets=['tu/f'], retry_submitted=True)

    def test_uninitialized_local_static_skipped_before_gates(self):
        root, source, original, draft = self.integration_fixture()
        draft.write_text('s32 f(void) {\n    static s32 cnt;\n    return ++cnt;\n}\n')
        with self.q.state() as s: s['tasks']['tu/f']['draft_sha256'] = hashlib.sha256(draft.read_bytes()).hexdigest()
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda *x: draft.read_text())
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=lambda a, **kw: rescore_match(a, kw)) as cmd, patch.dict('sys.modules', automatch=fake):
            with self.assertRaisesRegex(ValueError, 'local static'):
                m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
        self.assertEqual(cmd.call_count, 0)

    def test_reopen_only_rejected(self):
        self.q.add(['tu/f'])
        with self.assertRaisesRegex(ValueError, 'only rejected'):
            m.reopen(self.q, SimpleNamespace(target='tu/f', reason='x'))
        with self.q.state() as s: s['tasks']['tu/f'].update(status='rejected', result='integration failed', owner='a')
        m.reopen(self.q, SimpleNamespace(target='tu/f', reason='tucmp fixed'))
        with self.q.state() as s:
            task = s['tasks']['tu/f']
            self.assertEqual((task['status'], task['owner'], task['result']), ('available', None, None))
            self.assertEqual(task['history'][-1]['previous']['status'], 'rejected')

    def test_integration_restores_failed_candidate(self):
        root, source, original, draft = self.integration_fixture()
        ninjas = []
        def cmd(args, **kw):
            if args == ['ninja']:
                ninjas.append(1)
                if len(ninjas) == 2: raise subprocess.CalledProcessError(1, args)
            rescore_match(args, kw)
            return subprocess.CompletedProcess(args, 0)
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda *x: draft.read_text())
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake):
            with self.assertRaises(subprocess.CalledProcessError):
                m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
        self.assertEqual(source.read_text(), original)
        self.assertEqual(len(ninjas), 3)  # baseline, candidate, restored
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'rejected')

    def test_verified_requires_gates_and_blocks_next_integration(self):
        root, source, original, draft = self.integration_fixture()
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda *x: draft.read_text())
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=lambda a, **kw: rescore_match(a, kw)) as cmd, patch.dict('sys.modules', automatch=fake):
            m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
            checks = [c.args[0] for c in cmd.call_args_list]
            self.assertEqual(checks.count(['ninja']), 2)
            self.assertEqual(sum('tools/check.py' in c for c in checks), 2)
            with self.assertRaisesRegex(ValueError, 'pending integration'):
                m.integrate(self.q, SimpleNamespace(target='tu/f', owner='claude'))
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'verified')

    def test_baseline_skipped_when_tree_unchanged_since_green(self):
        root, source, original, draft = self.integration_fixture()
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda *x: draft.read_text())
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=lambda a, **kw: rescore_match(a, kw)) as cmd, patch.dict('sys.modules', automatch=fake):
            (self.q.path / 'green.json').write_text(json.dumps({'key': m.build_key()}))
            m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
            self.assertEqual([c.args[0] for c in cmd.call_args_list].count(['ninja']), 1)  # candidate only
            self.assertEqual(json.loads((self.q.path / 'green.json').read_text())['key'], m.build_key())
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'verified')

    def test_failed_restore_keeps_integration_pending(self):
        root, source, original, draft = self.integration_fixture()
        ninjas = []
        def cmd(args, **kw):
            if args == ['ninja']:
                ninjas.append(1)
                if len(ninjas) >= 2: raise subprocess.CalledProcessError(1, args)
            rescore_match(args, kw)
            return subprocess.CompletedProcess(args, 0)
        fake = SimpleNamespace(_fn_tables=lambda *x: [], splice_draft=lambda *x: draft.read_text())
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'), patch.object(m, 'revision', return_value='abc'), patch.object(m, 'command', side_effect=cmd), patch.dict('sys.modules', automatch=fake):
            with self.assertRaises(subprocess.CalledProcessError):
                m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
        self.assertEqual(source.read_text(), original)
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'integrating')

    def test_failed_smoke_blocks_submission(self):
        self.q.add(['tu/f'])
        task = self.q.claim('claude-worker3')
        manifest = Path(self.temp.name) / 'manifest.json'
        manifest.write_text(json.dumps({'smoke': 'm2c', 'candidates': []}))
        def worker(args, **kw):
            kw['stdout'].write(str(manifest) + '\n')
            return subprocess.CompletedProcess(args, 1)
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.subprocess, 'run', side_effect=worker):
            with self.assertRaisesRegex(ValueError, 'worker failed'):
                m.run_task(self.q, SimpleNamespace(target='tu/f', owner='claude-worker3', token=task['token'], draft=None))
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'blocked')

    def test_recover_requires_stale_heartbeat_or_force(self):
        self.q.add(['tu/f'])
        self.q.claim('worker')
        a = SimpleNamespace(target='tu/f', expected_owner='worker', reason='test', force=False, stale_after=120)
        with self.assertRaisesRegex(ValueError, 'heartbeat is fresh'): m.recover(self.q, a)
        with self.q.state() as s: s['tasks']['tu/f']['heartbeat'] = '2000-01-01T00:00:00+00:00'
        m.recover(self.q, a)
        self.q.claim('worker')
        a.force = True
        m.recover(self.q, a)
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'available')

    def test_running_worker_refreshes_heartbeat(self):
        import time
        self.q.add(['tu/f'])
        task = self.q.claim('worker')
        a = SimpleNamespace(target='tu/f', owner='worker', token=task['token'])
        with self.q.state() as s:
            s['tasks']['tu/f'].update(status='running', heartbeat='2000-01-01T00:00:00+00:00')
        with m.worker_heartbeat(self.q, a, interval=0.01):
            deadline = time.monotonic() + 2
            while time.monotonic() < deadline:
                with self.q.state() as s:
                    if not s['tasks']['tu/f']['heartbeat'].startswith('2000-'): break
                time.sleep(0.01)
            else: self.fail('heartbeat not refreshed')

    def test_worker_exception_and_interrupt_release_running(self):
        for exc in (KeyError('candidates'), KeyboardInterrupt(), OSError('setup failed')):
            with self.subTest(exception=type(exc).__name__):
                self.q.add(['tu/' + type(exc).__name__])
                task = self.q.claim('worker')
                a = SimpleNamespace(target=task['target'], owner='worker', token=task['token'], draft=None)
                with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.subprocess, 'run', side_effect=exc):
                    with self.assertRaises(type(exc)):
                        m.run_task(self.q, a)
                with self.q.state() as s:
                    row = s['tasks'][a.target]
                    self.assertEqual(row['status'], 'blocked')
                    self.assertIn(type(exc).__name__, row['result'])

    def test_worker_setup_failure_and_reclaimed_token(self):
        self.q.add(['tu/f'])
        task = self.q.claim('worker')
        a = SimpleNamespace(target='tu/f', owner='worker', token=task['token'], draft=None)
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.tempfile, 'mkdtemp', side_effect=OSError('setup')):
            with self.assertRaises(OSError): m.run_task(self.q, a)
        with self.q.state() as s:
            self.assertEqual(s['tasks']['tu/f']['status'], 'blocked')
        def reclaim(*args, **kw):
            with self.q.state() as s:
                s['tasks']['tu/f'].update(token='new-token', owner='new-worker', status='claimed')
            raise KeyboardInterrupt()
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.subprocess, 'run', side_effect=reclaim):
            with self.assertRaises(KeyboardInterrupt): m.run_task(self.q, a)
        with self.q.state() as s:
            self.assertEqual(s['tasks']['tu/f']['status'], 'claimed')
            self.assertEqual(s['tasks']['tu/f']['token'], 'new-token')

    def test_warning_before_manifest_path(self):
        self.q.add(['tu/f'])
        task = self.q.claim('claude-worker5')
        draft = Path(self.temp.name) / 'f5.c'; draft.write_text('void f(void) {}')
        manifest = Path(self.temp.name) / 'm5.json'
        manifest.write_text(json.dumps({'smoke': 'MATCH', 'candidates': [
            {'draft_path': str(draft), 'comparison_result': 'diff=3'}]}))
        def worker(args, **kw):
            kw['stdout'].write('warning: something on stderr\n' + str(manifest) + '\n')
            return subprocess.CompletedProcess(args, 0)
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.subprocess, 'run', side_effect=worker):
            m.run_task(self.q, SimpleNamespace(target='tu/f', owner='claude-worker5', token=task['token'], draft=None))
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'submitted')

    def test_attempts_logged_for_submit_and_error(self):
        self.q.add(['tu/f'])
        task = self.q.claim('claude-worker6')
        draft = Path(self.temp.name) / 'f6.c'; draft.write_text('void f(void) {}')
        manifest = Path(self.temp.name) / 'm6.json'
        manifest.write_text(json.dumps({'smoke': 'MATCH', 'candidates': [
            {'draft_path': str(draft), 'comparison_result': 'diff=2'}]}))
        def worker(args, **kw):
            kw['stdout'].write(str(manifest) + '\n')
            return subprocess.CompletedProcess(args, 0)
        a = SimpleNamespace(target='tu/f', owner='claude-worker6', token=task['token'], draft=None,
                            tier='1', model='haiku', tokens_in=900, tokens_out=200, cost_usd=None, limitations=None)
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.subprocess, 'run', side_effect=worker):
            m.run_task(self.q, a)
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.subprocess, 'run', side_effect=OSError('boom')):
            with self.assertRaises(OSError): m.run_task(self.q, a)
        import match_db
        rows = list(match_db.iter_attempts(self.q.path))
        self.assertEqual([r['outcome'] for r in rows], ['submitted', 'error'])
        self.assertEqual(rows[0]['diff_after'], 'diff=2'); self.assertEqual(rows[0]['model'], 'haiku')
        self.assertEqual(rows[1]['diff_before'], 'diff=2'); self.assertIn('boom', rows[1]['limitations'])
        self.assertEqual(set(rows[0]), set(m.ATTEMPT_FIELDS))

    def test_compile_error_is_not_a_submission(self):
        self.q.add(['tu/f'])
        task = self.q.claim('codex-worker4')
        draft = Path(self.temp.name) / 'f.c'; draft.write_text('invalid C')
        manifest = Path(self.temp.name) / 'manifest.json'
        manifest.write_text(json.dumps({'smoke': 'MATCH', 'candidates': [
            {'draft_path': str(draft), 'comparison_result': 'compile'}]}))
        def worker(args, **kw):
            kw['stdout'].write(str(manifest) + '\n')
            return subprocess.CompletedProcess(args, 0)
        with patch.object(m, 'legacy_claim', return_value=False), patch.object(m, 'ensure_inputs'), patch.object(m.subprocess, 'run', side_effect=worker):
            with self.assertRaisesRegex(ValueError, 'worker failed'):
                m.run_task(self.q, SimpleNamespace(target='tu/f', owner='codex-worker4', token=task['token'], draft=None))
        with self.q.state() as s: self.assertEqual(s['tasks']['tu/f']['status'], 'blocked')

    def test_interrupted_worker_blocks_integration(self):
        self.q.add(['tu/f'])
        with self.q.state() as s: s['tasks']['tu/f']['status'] = 'running'
        with self.assertRaisesRegex(ValueError, 'worker still running'):
            m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))

    def test_modified_submission_refused(self):
        root, source, original, draft = self.integration_fixture()
        draft.write_text('changed')
        with patch.object(m, 'ROOT', root), patch.object(m, 'ensure_inputs'):
            with self.assertRaisesRegex(ValueError, 'draft changed'):
                m.integrate(self.q, SimpleNamespace(target='tu/f', owner='codex'))
        self.assertEqual(source.read_text(), original)

    def test_claim_excludes_handwritten_and_matched(self):
        root = Path(self.temp.name) / 'repo'
        (root / 'asm/nonmatchings/tu').mkdir(parents=True)
        (root / 'src').mkdir()
        (root / 'asm/nonmatchings/tu/stub.s').write_text('/* Handwritten function */\n /* 0 */ syscall 0 /* handwritten instruction */\n')
        (root / 'asm/nonmatchings/tu/done.s').write_text('glabel done\n')
        (root / 'asm/nonmatchings/tu/open.s').write_text('glabel open\n')
        (root / 'src/tu.c').write_text('void done(void) {}\nINCLUDE_ASM("asm/nonmatchings/tu", open);\n')
        self.q.add(['tu/stub', 'tu/done', 'tu/open'])
        with patch.object(m, 'ROOT', root):
            self.assertEqual(self.q.claim('w')['target'], 'tu/open')
            with self.assertRaisesRegex(ValueError, 'no available'):
                self.q.claim('w')
        with self.q.state() as s:
            self.assertEqual(s['tasks']['tu/stub']['result'], 'handwritten asm')
            self.assertEqual(s['tasks']['tu/done']['status'], 'excluded')


class RecoverAndLegacyRow(unittest.TestCase):
    """TD-019: stuck-running paths, recovery refusals and the legacy Match ownership row."""
    setUp = QueueTests.setUp

    def args(self, **kw):
        return SimpleNamespace(**{**dict(target='tu/f', expected_owner='worker', reason='test', force=False,
                                         stale_after=120), **kw})

    def test_stuck_running_task_recovers_once_stale_and_keeps_history(self):
        self.q.add(['tu/f'])
        self.q.claim('worker')
        with self.q.state() as s:
            s['tasks']['tu/f'].update(status='running', worker_pid=4242, heartbeat='2000-01-01T00:00:00+00:00')
        m.recover(self.q, self.args())
        with self.q.state() as s:
            task = s['tasks']['tu/f']
            self.assertEqual((task['status'], task['owner'], task['token'], task['worker_pid']),
                             ('available', None, None, None))
            event = task['history'][-1]
            self.assertEqual((event['event'], event['previous']['status'], event['previous']['worker_pid']),
                             ('explicit recovery', 'running', 4242))

    def test_missing_or_invalid_heartbeat_needs_force(self):
        for heartbeat in (None, 'not a time'):
            with self.subTest(heartbeat=heartbeat):
                self.setUp()
                self.q.add(['tu/f'])
                self.q.claim('worker')
                with self.q.state() as s:
                    if heartbeat is None:
                        s['tasks']['tu/f'].pop('heartbeat', None)
                    else:
                        s['tasks']['tu/f']['heartbeat'] = heartbeat
                with self.assertRaisesRegex(ValueError, 'missing/invalid heartbeat'):
                    m.recover(self.q, self.args())
                m.recover(self.q, self.args(force=True))
                with self.q.state() as s:
                    self.assertEqual(s['tasks']['tu/f']['status'], 'available')

    def test_recover_refuses_changed_owner_and_live_integration(self):
        self.q.add(['tu/f'])
        self.q.claim('worker')
        with self.assertRaisesRegex(ValueError, 'owner changed'):
            m.recover(self.q, self.args(expected_owner='someone else', force=True))
        for status in ('integrating', 'integrated', 'verified'):
            with self.subTest(status=status):
                with self.q.state() as s:
                    s['tasks']['tu/f']['status'] = status
                with self.assertRaisesRegex(ValueError, 'manual source/build inspection'):
                    m.recover(self.q, self.args(force=True))
        with self.q.state() as s:
            self.assertEqual(s['tasks']['tu/f']['owner'], 'worker')

    def legacy(self, text, owner=None):
        root = Path(self.temp.name)
        (root / 'CONTEXT.md').write_text(text)
        env = {'MATCH_ROW_OWNER': owner} if owner else {}
        with patch.object(m, 'ROOT', root), patch.dict(m.os.environ, env, clear=False):
            if not owner:
                m.os.environ.pop('MATCH_ROW_OWNER', None)
            return m.legacy_claim()

    def test_failed_state_write_leaves_no_temp_and_keeps_queue(self):
        # TD-020: an unserialisable state aborts the write (transaction rolls back); no queue-*.tmp is left.
        import match_db
        self.q.add(['tu/f'])
        before = match_db.read_tasks(self.q.path)
        with self.assertRaises(TypeError):
            with self.q.state() as s:
                s['tasks']['tu/f']['bad'] = object()
        self.assertEqual(match_db.read_tasks(self.q.path), before)
        self.assertEqual(list(self.q.path.glob('queue-*.tmp')), [])

    def test_legacy_row_free_claimed_own_and_missing(self):
        row = '| Match | Matching / automatch | src/*.c | {} | {} |\n'
        self.assertFalse(self.legacy(row.format('–', 'free')))
        self.assertTrue(self.legacy(row.format('agent/s1', 'claimed')))
        self.assertFalse(self.legacy(row.format('daemon/s2', 'claimed'), owner='daemon/s2'))
        self.assertTrue(self.legacy(row.format('agent/s1', 'claimed'), owner='daemon/s2'))
        with self.assertRaisesRegex(ValueError, 'no "\\| Match \\| Matching / automatch \\|" ownership row'):
            self.legacy('| Docs | Operating manual | x | – | free |\n')



class CommandLine(unittest.TestCase):
    """TD-020: drive main() through the simple commands on a temp checkout (characterises the CLI)."""
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        for t in ('tu/f', 'tu/g'):
            (self.root / 'asm/nonmatchings' / (t + '.s')).parent.mkdir(parents=True, exist_ok=True)
            (self.root / 'asm/nonmatchings' / (t + '.s')).write_text('glabel ' + t.split('/')[1] + '\n')

    def main(self, *argv):
        import contextlib, io, os, sys
        out = io.StringIO()
        self.addCleanup(os.chdir, os.getcwd())  # main() chdirs into ROOT (the temp checkout)
        with patch.object(m, 'ROOT', self.root), \
                patch.object(m, 'default_queue', return_value=self.root / 'try' / 'matching'), \
                patch.object(m, 'unmatchable', return_value=None), \
                patch.object(sys, 'argv', ['matching.py', *argv]), contextlib.redirect_stdout(out):
            m.main()
        return out.getvalue()

    def test_seed_status_claim_heartbeat_phase_recover_reopen(self):
        self.assertIn('Seeded 2 targets', self.main('seed', 'tu/f', 'tu/g'))
        status = json.loads(self.main('status'))
        self.assertEqual({t: row['status'] for t, row in status.items()}, {'tu/f': 'available', 'tu/g': 'available'})
        claim = json.loads(self.main('claim', '--owner', 'w1', '--target', 'tu/f'))
        self.assertEqual(claim['target'], 'tu/f')
        self.main('heartbeat', 'tu/f', '--owner', 'w1', '--token', claim['token'])
        self.main('phase', 'tu/f', '--owner', 'w1', '--token', claim['token'], '--value', '{"stage": "tier0"}')
        task = json.loads(self.main('status', '--target', 'tu/f'))
        self.assertEqual((task['status'], task['owner'], task['phase']), ('claimed', 'w1', {'stage': 'tier0'}))
        self.main('recover', 'tu/f', '--expected-owner', 'w1', '--reason', 'cli test', '--force')
        self.assertEqual(json.loads(self.main('status', '--target', 'tu/f'))['status'], 'available')
        with self.assertRaisesRegex(ValueError, 'only rejected tasks can be reopened'):
            self.main('reopen', 'tu/f', '--reason', 'x')
        with self.assertRaisesRegex(ValueError, 'unknown target'):
            self.main('seed', 'tu/missing')
        with self.assertRaisesRegex(ValueError, 'alphanumeric'):
            self.main('claim', '--owner', 'bad owner')



class IndexGameCatalogTest(unittest.TestCase):
    def test_index_queues_game_functions_once_and_preserves_attempts(self):
        import match_classify
        with tempfile.TemporaryDirectory() as folder:
            q = m.Queue(Path(folder) / 'queue')
            with patch.object(m, 'unmatchable', return_value=None):
                q.add(['pl1d/old'])
            with q.state() as state:
                state['tasks']['pl1d/old']['status'] = 'blocked'
            names = ['pl1d/old', 'pl1d/new', 'lobby/example', 'srd/SDK', 'libc/printf']
            with patch.object(m, 'unmatchable', side_effect=lambda t: 'handwritten asm' if t == 'libc/printf' else None), \
                 patch.object(match_classify, 'remaining', side_effect=lambda: iter(names)):
                self.assertEqual(m.index_game_catalog(q), ['libc/printf', 'pl1d/new'])
                self.assertEqual(m.index_game_catalog(q), [])  # unchanged list: fingerprint short-circuits
                with q.state() as state:
                    self.assertEqual(state['tasks']['pl1d/old']['status'], 'blocked')
                    self.assertEqual(state['tasks']['pl1d/new']['status'], 'available')
                    self.assertEqual(state['tasks']['libc/printf']['status'], 'excluded')
                    self.assertNotIn('lobby/example', state['tasks'])
                    self.assertNotIn('srd/SDK', state['tasks'])




class ReconcileTests(unittest.TestCase):
    def test_marks_stale_entries_only_when_function_left_include_asm(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            q = m.Queue(Path(folder) / 'queue')
            def task(status):
                return {'status': status, 'history': []}
            with q.state() as s:
                s['tasks'].update({
                    'a/stale_submitted': task('submitted'), 'a/stale_available': task('available'),
                    'a/stale_blocked': task('blocked'), 'a/still_asm': task('submitted'),
                    'a/running': task('claimed'), 'a/integrated': task('integrated'),
                    'b/no_file': task('available'), 'a/not_defined': task('available')})
            src = ('void stale_submitted(void) {\n}\nvoid stale_available(int x) {\n}\nvoid stale_blocked(void) {\n}\n'
                   'void running(void) {\n}\nINCLUDE_ASM("asm/nonmatchings/a", still_asm);\n')
            sources = {'a': src}
            found = m.reconcile(q, lambda tu: sources.get(tu, ''), lambda tu, fn: 'abc1234')
            self.assertEqual([(t, old) for t, old, _ in found],
                             [('a/stale_available', 'available'), ('a/stale_blocked', 'blocked'),
                              ('a/stale_submitted', 'submitted')])
            with q.state() as s:  # dry run changed nothing
                self.assertEqual(s['tasks']['a/stale_blocked']['status'], 'blocked')
            m.reconcile(q, lambda tu: sources.get(tu, ''), lambda tu, fn: 'abc1234', apply=True)
            with q.state() as s:
                done = s['tasks']['a/stale_blocked']
                self.assertEqual((done['status'], done['commit'], done['history'][-1]['event']), ('integrated', 'abc1234', 'hand-integrated'))
                self.assertEqual(s['tasks']['a/still_asm']['status'], 'submitted')
                self.assertEqual(s['tasks']['a/running']['status'], 'claimed')
                self.assertEqual(s['tasks']['a/not_defined']['status'], 'available')

    def test_skips_entries_without_commit_evidence(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            q = m.Queue(Path(folder) / 'queue')
            with q.state() as s:
                s['tasks']['a/f'] = {'status': 'submitted', 'history': []}
            self.assertEqual(m.reconcile(q, lambda tu: 'void f(void) {\n}\n', lambda tu, fn: None, apply=True), [])

    def test_kr_definitions_count_and_library_rows_are_left_alone(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            q = m.Queue(Path(folder) / 'queue')
            with q.state() as s:
                for t in ('a/kr', 'a/kr_untyped', 'a/proto_only', 'sprint/__sprint'):
                    s['tasks'][t] = {'status': 'blocked', 'history': []}
            sources = {'a': 'void proto_only();\nvoid kr(wk, n)\n    PLW *wk;\n    s32 n;\n{\n}\n'
                            'M2C_UNK kr_untyped(arg0)\n{\n}\n',
                       'sprint': 'int __sprint(int x) {\n}\n'}
            found = m.reconcile(q, lambda tu: sources.get(tu, ''), lambda tu, fn: 'abc1234')
            self.assertEqual([t for t, _, _ in found], ['a/kr', 'a/kr_untyped'])

    def test_sync_with_source_integrates_game_rows_then_excludes_library_rows(self):
        import tempfile
        from unittest import mock
        with tempfile.TemporaryDirectory() as folder:
            q = m.Queue(Path(folder) / 'queue')
            with q.state() as s:
                s['tasks'].update({'a/done': {'status': 'blocked', 'history': []},
                                   'sprint/__sprint': {'status': 'available', 'history': []}})
            with mock.patch.object(m, 'head_source', lambda: (lambda tu: 'void done(void) {\n}\n' if tu == 'a' else '')), \
                    mock.patch.object(m, 'commit_for', lambda tu, fn: 'abc1234'):
                self.assertEqual(m.sync_with_source(q), dict(excluded=1, integrated=['a/done']))
            with q.state() as s:
                self.assertEqual(s['tasks']['a/done']['status'], 'integrated')
                self.assertEqual(s['tasks']['sprint/__sprint']['status'], 'excluded')

class SwitchTransactionTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        for path in ('src', 'config', 'asm/data', 'logs'):
            (self.root / path).mkdir(parents=True)
        self.src = self.root / 'src/tu.c'
        self.src.write_text('INCLUDE_ASM("asm/nonmatchings/tu", f);\n')
        self.config = self.root / 'config/c_data.txt'
        self.config.write_text('# existing\n')
        self.data = self.root / 'asm/data/tu.rodata.s'
        self.data.write_text('nonmatching table\n.word 0\nenddlabel table\n')
        self.q = m.Queue(self.root / 'queue')
        self.q.add(['tu/f'])
        self.draft = self.root / 'draft.c'
        self.draft.write_text('void f(void) {}\n')
        self.before = {p: p.read_bytes() for p in (self.src, self.config, self.data)}
        self.fake = SimpleNamespace(splice_draft=lambda *args: 'void f(void) {}\n')

    def tearDown(self):
        self.tmp.cleanup()

    def command(self, args, **kw):
        if 'tools/strip_c_data.py' in args:
            (Path(args[-1]) / 'tu.rodata.s').write_text('.section .rodata.after_table\n')
        if args[:2] == ['git', 'show']:
            rel = args[2].split(':', 1)[1]
            return SimpleNamespace(stdout=self.before[self.root / rel])
        return subprocess.CompletedProcess(args, 0)

    def run_transaction(self, gates):
        with patch.object(m, 'ROOT', self.root), patch.object(m, 'command', side_effect=self.command), \
                patch.object(m, 'build_gates', side_effect=gates), patch.object(m, 'revision', return_value='abc'), \
                patch.dict('sys.modules', automatch=self.fake):
            return m.switch_transaction(self.q, 'tu/f', 'owner', self.draft, self.src.read_text(),
                                        [('rodata', 'table', ['.L1'])], self.root / 'logs')

    def test_success_retains_verified_transaction_and_config_commit_path(self):
        result = self.run_transaction(lambda path: None)
        self.assertEqual(result['commit_paths'], ['src/tu.c', 'config/c_data.txt'])
        self.assertIn('table', self.config.read_text())
        with self.q.state() as state:
            task = state['tasks']['tu/f']
            self.assertEqual(task['status'], 'verified')
            records = json.loads(Path(task['switch_transaction']).read_text())
            self.assertEqual(len(records), 3)
        with patch.object(m, 'ROOT', self.root), patch.object(m, 'command', side_effect=self.command):
            m.restore_switch_transaction(records)
        self.assertEqual({p: p.read_bytes() for p in self.before}, self.before)

    def test_gate_failure_restores_every_input(self):
        calls = []
        def gate(path):
            calls.append(path.name)
            if path.name == 'candidate.log':
                raise subprocess.CalledProcessError(1, ['ninja'])
        with self.assertRaises(subprocess.CalledProcessError):
            self.run_transaction(gate)
        self.assertEqual(calls, ['candidate.log', 'recovery.log'])
        self.assertEqual({p: p.read_bytes() for p in self.before}, self.before)
        with self.q.state() as state:
            self.assertEqual(state['tasks']['tu/f']['status'], 'rejected')

    def test_finish_requires_committed_config(self):
        self.run_transaction(lambda path: None)
        def command(args, **kw):
            if args[:2] == ['git', 'show']:
                path = args[2].split(':', 1)[1]
                return SimpleNamespace(stdout=(self.src.read_bytes() if path.startswith('src/') else b'old config'))
            return subprocess.CompletedProcess(args, 0)
        with patch.object(m, 'ROOT', self.root), patch.object(m, 'command', side_effect=command):
            with self.assertRaisesRegex(ValueError, 'verified switch data configuration'):
                m.cmd_finish(self.q, SimpleNamespace(target='tu/f', commit='abc'))
        with self.q.state() as state:
            self.assertEqual(state['tasks']['tu/f']['status'], 'verified')

    def test_configure_failure_restores_and_recovery_failure_stays_integrating(self):
        configure_calls = []
        def command(args, **kw):
            if args[-1] == 'configure.py':
                configure_calls.append(args)
                raise subprocess.CalledProcessError(1, args)
            return self.command(args, **kw)
        with patch.object(m, 'ROOT', self.root), patch.object(m, 'command', side_effect=command), \
                patch.object(m, 'build_gates'), patch.dict('sys.modules', automatch=self.fake):
            with self.assertRaises(subprocess.CalledProcessError):
                m.switch_transaction(self.q, 'tu/f', 'owner', self.draft, self.src.read_text(),
                                     [('rodata', 'table', ['.L1'])], self.root / 'logs')
        self.assertEqual(len(configure_calls), 2)
        self.assertEqual({p: p.read_bytes() for p in self.before}, self.before)
        with self.q.state() as state:
            task = state['tasks']['tu/f']
            self.assertEqual(task['status'], 'integrating')
            self.assertIn('recovery failed', task['result'])

    def test_recovery_refuses_intervening_edit_before_any_write(self):
        self.run_transaction(lambda path: None)
        with self.q.state() as state:
            records = json.loads(Path(state['tasks']['tu/f']['switch_transaction']).read_text())
        self.data.write_text('unrelated edit\n')
        current = {p: p.read_bytes() for p in self.before}
        with patch.object(m, 'ROOT', self.root), patch.object(m, 'command', side_effect=self.command):
            with self.assertRaisesRegex(ValueError, 'additional edits'):
                m.restore_switch_transaction(records)
        self.assertEqual({p: p.read_bytes() for p in self.before}, current)


class BundleAutoSize(unittest.TestCase):
    """R230: dm/jd_ok_ck needed 15680 chars; the bundle is rebuilt at that size instead of failing."""

    def test_rebuilds_at_needed_size(self):
        import match_bundle
        calls = []

        def fake(target, draft, max_chars):
            calls.append(max_chars)
            if max_chars < 15680:
                raise match_bundle.BundleTooLarge('too large', None, 15680)
            return 'BUNDLE\n'
        out, err = io.StringIO(), io.StringIO()
        with patch.object(match_bundle, 'bundle', fake), patch('sys.stdout', out), patch('sys.stderr', err):
            m.cmd_bundle(None, SimpleNamespace(target='dm/jd_ok_ck', draft=None, max_chars=12000))
        self.assertEqual(calls, [12000, 15680 + m.BUNDLE_HEADROOM])
        self.assertEqual(out.getvalue(), 'BUNDLE\n')
        self.assertIn('15680', err.getvalue())

    def test_reraises_without_size(self):
        import match_bundle

        def fake(target, draft, max_chars):
            raise match_bundle.BundleTooLarge('too large')
        with patch.object(match_bundle, 'bundle', fake), self.assertRaises(match_bundle.BundleTooLarge):
            m.cmd_bundle(None, SimpleNamespace(target='a/b', draft=None, max_chars=100))


if __name__ == '__main__':
    unittest.main()
