"""Small public phase schema shared by queue writers and read-only telemetry."""
import re

STAGES = ('tier0', 'model', 'build-gates', 'committing')


def clean(value):
    if not isinstance(value, dict) or value.get('stage') not in STAGES:
        return None
    out = {'stage': value['stage']}
    if value['stage'] == 'model':
        for key in ('tier', 'model'):
            v = value.get(key)
            if not isinstance(v, str) or not re.fullmatch(r'[a-zA-Z0-9_.-]{1,64}', v):
                return None
            out[key] = v
        for key in ('attempt', 'total'):
            v = value.get(key)
            if type(v) is not int or not 1 <= v <= 10000:
                return None
            out[key] = v
        if out['attempt'] > out['total']:
            return None
    return out
