#!/usr/bin/env python3
"""R45: normalized-JSON dashboard adapter for any project (no CVS2 parsers).

A project-side exporter writes one local file chosen on the command line, never over
HTTP: {"snapshot": <contract 1.0 snapshot>, "details": {"<target id>": <detail>}}.
Every document is strictly parsed and validated; IDs are looked up, never parsed."""
import json
from pathlib import Path

from match_dashboard_contract import ContractError, validate

MAX_BYTES = 16 * 1024 * 1024


def strict(payload):
    def pairs(items):
        out = {}
        for key, value in items:
            if key in out:
                raise ContractError('duplicate JSON key')
            out[key] = value
        return out

    def constant(value):
        raise ContractError('nonstandard JSON constant: ' + value)

    try:
        return json.loads(payload, object_pairs_hook=pairs, parse_constant=constant)
    except (ValueError, RecursionError) as e:
        raise ContractError(f'invalid JSON: {str(e)[:200]}') from e


class JsonAdapter:
    """Read-only; the export file is reread only when its size or mtime changes.
    The cache lives on the instance, so two projects never share parsed state."""
    name = 'json'
    page = Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html'  # contract mode (R46)

    def __init__(self, path):
        self.path = Path(path).resolve()
        self._key, self._data = None, None

    def load(self):
        try:
            stat = self.path.stat()
        except OSError as e:
            raise ContractError('project export unreadable') from e
        key = (stat.st_mtime_ns, stat.st_size)
        if key != self._key:
            if stat.st_size > MAX_BYTES:
                raise ContractError(f'project export exceeds {MAX_BYTES} bytes')
            data = strict(self.path.read_bytes())
            if not isinstance(data, dict) or set(data) - {'snapshot', 'details'} or 'snapshot' not in data:
                raise ContractError('export needs a "snapshot" and optional "details" object only')
            details = data.get('details', {})
            if not isinstance(details, dict):
                raise ContractError('"details" must map target IDs to detail documents')
            self._key, self._data = key, (data['snapshot'], details)
        return self._data

    def contract_snapshot(self):
        result = validate(self.load()[0])
        if result['document']['kind'] != 'snapshot':
            raise ContractError('"snapshot" is not a snapshot document')
        return result

    def contract_detail(self, target_id):
        snapshot, details = self.load()
        document = details.get(target_id) if isinstance(target_id, str) else None
        if document is None:
            return None
        result = validate(document)
        if result['document']['kind'] != 'target_detail' or result['document'].get('target_id') != target_id:
            raise ContractError('detail document does not describe the requested target')
        if result['document']['project']['id'] != snapshot.get('project', {}).get('id'):
            raise ContractError('detail project differs from snapshot project')
        return result
