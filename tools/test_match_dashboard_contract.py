"""Wholly synthetic portability contract acceptance; no project inventory read."""
import copy
import json
from pathlib import Path
import unittest

from match_dashboard_contract import ContractError, loads, validate

FIXTURE = Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.fixtures.json'


class ContractTests(unittest.TestCase):
    def setUp(self):
        self.f = json.loads(FIXTURE.read_text())
        self.s = self.f['snapshot']

    def mutate(self, path, value):
        d = copy.deepcopy(self.s)
        row = d
        for k in path[:-1]:
            row = row[k]
        row[path[-1]] = value
        return d

    def test_valid_snapshot_and_detail_preserve_independent_states(self):
        for kind in ('snapshot', 'target_detail'):
            result = validate(self.f[kind])
            self.assertEqual(result['errors'], {})
            self.assertEqual(result['document'], self.f[kind])
        t = self.s['panels']['targets']['items'][0]
        self.assertEqual((t['source']['state'], t['workflow']['state'], t['scores'][0]['value']['value']),
                         ('assembly', 'working', 0))
        self.assertEqual(t['evidence'][0]['level'], 'candidate')
        self.assertNotIn('address', t)

    def test_invalid_fixtures_isolate_panels_and_do_not_mutate_input(self):
        for case in self.f['invalid_mutations']:
            with self.subTest(case=case['name']):
                d = self.mutate(case['path'], case['value'])
                before = copy.deepcopy(d)
                if case.get('envelope_error'):
                    with self.assertRaises(ContractError):
                        validate(d)
                else:
                    r = validate(d)
                    bad = case['panel_error']
                    self.assertEqual(set(r['errors']), {bad})
                    self.assertNotIn(bad, r['document']['panels'])
                    for name, panel in self.s['panels'].items():
                        if name != bad:
                            self.assertEqual(r['document']['panels'][name], panel)
                self.assertEqual(d, before)

    def test_numeric_and_score_semantics(self):
        metric = ['panels', 'progress', 'items', 0, 'metrics', 0, 'value', 'value']
        for value in (-1, True, float('nan'), float('inf'), 0.5):
            self.assertIn('progress', validate(self.mutate(metric, value))['errors'])
        path = ['panels', 'targets', 'items', 0, 'scores', 0]
        score = copy.deepcopy(self.s['panels']['targets']['items'][0]['scores'][0])
        for kind, unit, direction, value, valid in (
                ('similarity', 'percent', 'higher', 99.5, True),
                ('similarity', 'percent', 'higher', 101, False),
                ('byte_diff', 'bytes', 'lower', 12, True),
                ('line_diff', 'lines', 'lower', 1.5, False),
                ('custom', 'cycles', 'none', 3, True)):
            score.update(kind=kind, unit=unit, direction=direction)
            score['value']['value'] = value
            self.assertEqual(not validate(self.mutate(path, score))['errors'], valid)

    def test_unknown_empty_unavailable_unsupported_zero_are_distinct(self):
        r = validate(self.s)['document']['panels']
        self.assertEqual(r['workers']['items'], [])
        self.assertEqual(r['events']['state'], 'unavailable')
        self.assertEqual(r['evidence']['state'], 'unsupported')
        metrics = r['progress']['items'][0]['metrics']
        self.assertEqual(metrics[1]['value']['value'], 0)
        self.assertEqual(metrics[1]['denominator']['state'], 'unknown')
        self.assertIsNone(metrics[1]['denominator']['value'])
        for state in ('unknown', 'unsupported', 'unavailable'):
            d = self.mutate(['panels', 'workers', 'state'], state)
            d['capabilities']['workers'] = state
            d['panels']['workers'].update(items=None, reason='Synthetic reason')
            self.assertFalse(validate(d)['errors'])

    def test_envelope_security_and_time_validation(self):
        for path, value in ((['project','timezone'],'Made/Up'), (['generated_at'],'2026-01-01'),
                            (['project','links',0,'url'],'javascript:alert(1)'),
                            (['project','links',0,'url'],'https://user:secret@example.invalid'),
                            (['project','token'],'synthetic-secret'), (['contract_version'],'1.1')):
            with self.subTest(path=path), self.assertRaises(ContractError):
                validate(self.mutate(path, value))
        d = copy.deepcopy(self.f['target_detail']); d['target_id'] = 'other'
        self.assertIn('targets', validate(d)['errors'])

    def test_strict_json_decoder(self):
        self.assertEqual(loads(json.dumps(self.s))['errors'], {})
        for raw in ('{"kind":"snapshot","kind":"target_detail"}', '{"x":NaN}',
                    '{"x":Infinity}', '{', 'null'):
            with self.subTest(raw=raw), self.assertRaises(ContractError):
                loads(raw)

    def test_capabilities_duplicates_freshness_and_total(self):
        for path, value, panel in (
                (['capabilities','workers'],'unsupported','workers'),
                (['panels','progress','items',0,'metrics',1,'id'],'implemented-functions','progress'),
                (['panels','runs','provenance','measured_at'],None,'runs'),
                (['panels','targets','items',1,'id'],'fn:alpha','targets'),
                (['panels','workers','total'],{'state':'available','value':-1},'workers')):
            self.assertIn(panel, validate(self.mutate(path, value))['errors'])
        d = copy.deepcopy(self.s); del d['panels']['workers']
        self.assertIn('workers', validate(d)['errors'])
        d = copy.deepcopy(self.s); d['panels']['new'] = {}; d['capabilities']['new'] = 'available'
        self.assertIn('new', validate(d)['errors'])


if __name__ == '__main__':
    unittest.main()
