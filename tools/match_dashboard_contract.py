"""Portable dashboard contract v1. Offline validation only; no legacy HTTP changes.

The declarations below are the executable field schema. Unknown fields are errors
(public allowlist). validate() isolates invalid panels; envelope errors raise.
"""
from copy import deepcopy
from datetime import datetime
import math
import json
from urllib.parse import urlsplit
from zoneinfo import ZoneInfo, ZoneInfoNotFoundError

VERSION = '1.0'
STATES = ('available', 'unsupported', 'unavailable', 'unknown')


class ContractError(ValueError):
    pass


def need(ok, message):
    if not ok:
        raise ContractError(message)


def string(x):
    need(isinstance(x, str) and 0 < len(x) <= 1000, 'expected nonempty public text <=1000 characters')


def number(x):
    need(type(x) in (int, float) and math.isfinite(x) and x >= 0, 'expected finite nonnegative number')


def integer(x):
    number(x)
    need(type(x) is int, 'expected integer')


def stamp(x):
    string(x)
    try:
        d = datetime.fromisoformat(x.replace('Z', '+00:00'))
        need(d.tzinfo is not None, 'timestamp needs offset')
    except ValueError as e:
        raise ContractError('invalid timestamp') from e


def zone(x):
    string(x)
    try:
        ZoneInfo(x)
    except (ZoneInfoNotFoundError, ValueError) as e:
        raise ContractError('invalid IANA timezone') from e


def url(x):
    string(x)
    try:
        p = urlsplit(x)
        need(p.scheme in ('http', 'https') and bool(p.hostname) and not p.username
             and not p.password, 'expected public http(s) URL without credentials')
    except ValueError as e:
        raise ContractError('invalid URL') from e


def enum(*values):
    return lambda x: need(x in values, 'expected one of ' + repr(values))


def nullable(check):
    return lambda x: None if x is None else check(x)


def array(check):
    def validate(x):
        need(isinstance(x, list) and len(x) <= 20000, 'expected bounded array')
        for i, row in enumerate(x):
            try:
                check(row)
            except ContractError as e:
                raise ContractError(f'[{i}]: {e}') from e
    return validate


def obj(required, optional=None):
    optional = optional or {}
    def validate(x):
        need(isinstance(x, dict), 'expected object')
        need(not (set(required) - x.keys()), 'missing required fields: ' + str(sorted(set(required)-x.keys())))
        need(not (x.keys() - (required.keys() | optional.keys())), 'unknown public field')
        for k, v in x.items():
            try:
                (required.get(k) or optional[k])(v)
            except ContractError as e:
                raise ContractError(f'{k}: {e}') from e
    return validate


def unique(rows):
    ids = [r['id'] for r in rows]
    need(len(ids) == len(set(ids)), 'duplicate id')


LINK = obj({'label': string, 'url': url})
META = obj({'source': string, 'measured_at': nullable(stamp),
            'revision': nullable(string), 'freshness': enum('fresh', 'stale', 'unknown'),
            'limitations': array(string)}, {'stale_after_s': number})


def meta(x):
    META(x)
    need(x['measured_at'] is not None or x['freshness'] == 'unknown', 'undated freshness must be unknown')


# All quantities carry availability: null alone is never an implicit zero.
def quantity(check):
    def validate(x):
        obj({'state': enum(*STATES), 'value': nullable(check)}, {'reason': string})(x)
        need((x['state'] == 'available') == (x['value'] is not None), 'availability/value mismatch')
        need(x['state'] == 'available' or bool(x.get('reason')), 'missing availability reason')
    return validate


COUNT = quantity(integer)
AMOUNT = quantity(number)


def metric(x):
    obj({'id': string, 'label': string, 'unit': enum('functions', 'bytes'),
         'value': COUNT, 'denominator': COUNT, 'meaning': string, 'provenance': meta})(x)
    a, b = x['value']['value'], x['denominator']['value']
    need(a is None or b is None or a <= b, 'numerator exceeds denominator')


SCORE_RULES = {
    'line_diff': ('lines', 'lower', None),
    'byte_diff': ('bytes', 'lower', None),
    'similarity': ('percent', 'higher', 100),
    'custom': (None, None, None),
}


def score(x):
    obj({'kind': enum(*SCORE_RULES), 'unit': string, 'direction': enum('lower', 'higher', 'none'),
         'value': AMOUNT, 'meaning': string, 'tool': string, 'provenance': meta})(x)
    unit, direction, limit = SCORE_RULES[x['kind']]
    need(unit is None or (x['unit'], x['direction']) == (unit, direction), 'invalid score unit/direction')
    value = x['value']['value']
    need(value is None or limit is None or value <= limit, 'score outside range')
    need(value is None or x['kind'] not in ('line_diff', 'byte_diff') or type(value) is int,
         'diff score must be integral')


EVIDENCE = obj({'id': string, 'level': enum('source', 'candidate', 'object', 'full_build', 'integration'),
                'result': enum('passed', 'failed', 'unknown'), 'provenance': meta},
               {'target_id': string, 'commit': string, 'links': array(LINK)})
WORKFLOW = obj({'state': enum('idle', 'queued', 'working', 'submitted', 'verifying',
                            'integrating', 'integrated', 'blocked', 'parked', 'excluded', 'unknown')},
               {'phase': string, 'owner': string, 'since': nullable(stamp)})
SOURCE = obj({'state': enum('assembly', 'implemented', 'unknown'), 'provenance': meta})
TARGET = obj({'id': string, 'name': string, 'source_unit': nullable(string),
              'source': SOURCE, 'workflow': WORKFLOW, 'evidence': array(EVIDENCE)},
             {'address': quantity(string), 'size_bytes': COUNT, 'scores': array(score),
              'links': array(LINK)})
SCOPE = obj({'id': string, 'label': string, 'meaning': string, 'metrics': array(metric)})
ATTEMPT = obj({'id': string, 'target_id': string, 'kind': enum('call', 'cpu', 'summary', 'other'),
               'time': nullable(stamp), 'scores': array(score), 'provenance': meta},
              {'run_id': string, 'worker_id': string, 'outcome': string, 'model': string,
               'tier': string, 'cost': obj({'currency': string, 'amount': AMOUNT}),
               'duration_s': AMOUNT, 'tokens_in': COUNT, 'tokens_out': COUNT})
WORKER = obj({'id': string, 'state': enum('active', 'idle', 'stale', 'unknown'), 'provenance': meta},
             {'target_id': string, 'run_id': string, 'owner': string,
              'heartbeat_at': nullable(stamp), 'workflow': WORKFLOW})
RUN = obj({'id': string, 'kind': string, 'state': enum('active', 'stopped', 'unknown'),
           'provenance': meta}, {'started_at': nullable(stamp), 'ended_at': nullable(stamp),
                                'stop_reason': string, 'target_ids': array(string)})
EVENT = obj({'id': string, 'kind': string, 'time': nullable(stamp), 'provenance': meta},
            {'target_id': string, 'run_id': string, 'worker_id': string,
             'message': string, 'commit': string, 'evidence': array(EVIDENCE)})
PROJECT = obj({'id': string, 'name': string, 'platform': string, 'revision': nullable(string),
               'timezone': zone, 'links': array(LINK)})
PANELS = {'progress': SCOPE, 'targets': TARGET, 'attempts': ATTEMPT,
          'workers': WORKER, 'runs': RUN, 'events': EVENT, 'evidence': EVIDENCE}


def panel(x, check):
    obj({'state': enum(*STATES), 'items': nullable(array(check)), 'provenance': meta},
        {'reason': string, 'truncated': lambda v: need(type(v) is bool, 'expected boolean'),
         'total': COUNT})(x)
    need((x['state'] == 'available') == (x['items'] is not None), 'panel availability/items mismatch')
    need(x['state'] == 'available' or bool(x.get('reason')), 'missing panel reason')
    if x['items'] is not None:
        unique(x['items'])
        if x.get('total', {}).get('value') is not None:
            need(x['total']['value'] >= len(x['items']), 'total below item count')
        if check is SCOPE:
            for scope in x['items']:
                unique(scope['metrics'])


def validate(document):
    """Return {document, errors}; rejected panels omitted, valid panels preserved.

    Envelope/version/project failures raise ContractError: consumer retains its
    last good snapshot. No caller-owned data is mutated. No filesystem/network IO.
    """
    obj({'contract_version': string, 'kind': enum('snapshot', 'target_detail'),
         'project': PROJECT, 'generated_at': stamp, 'capabilities': lambda x: need(isinstance(x, dict), 'expected object'),
         'panels': lambda x: need(isinstance(x, dict), 'expected object')},
        {'target_id': string})(document)
    need(document['contract_version'] == VERSION, 'unsupported contract_version')
    need((document['kind'] == 'target_detail') == ('target_id' in document), 'target_detail requires target_id only')
    d, errors = deepcopy(document), {}
    names = set(d['panels']) | set(d['capabilities'])
    for name in names:
        try:
            need(name in PANELS, 'unknown capability/panel')
            enum(*STATES)(d['capabilities'].get(name))
            need(name in d['panels'], 'capability requires panel')
            panel(d['panels'][name], PANELS[name])
            need(d['panels'][name]['state'] == d['capabilities'][name], 'capability/panel disagreement')
            if name == 'targets' and d['kind'] == 'target_detail' and d['panels'][name]['items'] is not None:
                need([t['id'] for t in d['panels'][name]['items']] == [d['target_id']], 'detail target mismatch')
        except ContractError as e:
            errors[name] = str(e)
            d['panels'].pop(name, None)
            d['capabilities'].pop(name, None)
    return {'document': d, 'errors': errors}


def loads(payload):
    """Strict JSON entry point: no duplicate keys or nonstandard constants."""
    def pairs(items):
        out = {}
        for key, value in items:
            need(key not in out, 'duplicate JSON key')
            out[key] = value
        return out

    def constant(value):
        raise ContractError('nonstandard JSON constant: ' + value)

    try:
        return validate(json.loads(payload, object_pairs_hook=pairs, parse_constant=constant))
    except (ValueError, TypeError, RecursionError) as e:
        raise ContractError(str(e)) from e
