#!/usr/bin/env python3
"""P188: tools/rule_hooks.py. Every hook of rule_hooks.txt still has one definition in src/, and the split keeps the
vanilla body and adds a dispatcher with the right wasm signature, for prototyped and K&R definitions."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rule_hooks  # noqa: E402

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src')


def hooks():
    return [(i, tu, name) for i, (tu, name) in enumerate(rule_hooks.read_list())]


def test_src_applies():
    for tu in sorted({tu for _, tu, _ in hooks()}):
        text = open(os.path.join(SRC, tu + '.c'), errors='surrogateescape').read()
        new, sigs = rule_hooks.rewrite_tu(tu, text, hooks())
        for i, t, name in hooks():
            if t == tu:
                assert new.count(name + '_vanilla(') >= 2, (tu, name)
                assert 'port_rule_hook_on[%d]' % i in new and name in sigs, (tu, name)


def test_split():
    text = ('int f(int a, float x);\nint f(int a, float x) {\n    return a + 1;\n}\n'
            'void g(wk, x)\nPLW *wk;\nu8 x;\n{\n    x = 3;\n}\nint h(void) { return f(1, 2.0f); }\n'
            'u8 *k(void) {\n    return 0;\n}\n')
    out, sigs = rule_hooks.rewrite_tu('t', text, [(0, 't', 'f'), (1, 't', 'g'), (2, 't', 'k')])
    assert sigs == {'f': 'if:i', 'g': 'ii:v', 'k': ':i'}, sigs
    assert 'int f_vanilla(int a, float x) {\n    return a + 1;\n}' in out
    assert 'a_[1] = port_rule_f2v(x);' in out and 'return (int)(unsigned int)(port_rules_call(0, a_));' in out
    assert 'return f_vanilla(a, x);' in out
    assert 'void g();\nvoid g_vanilla(wk, x)\nPLW *wk;\nu8 x;\n{' in out
    assert 'port_rules_call(1, a_);\n        return;\n    }\n    g_vanilla(wk, x);' in out
    assert 'return (u8 *)(unsigned int)(port_rules_call(2, 0));' in out
    assert 'return f(1, 2.0f);' in out          # callers keep the real name
    reg = rule_hooks.registry([(0, 't', 'f'), (1, 't', 'g')], sigs)
    assert '{"f", "if:i"},' in reg and 'int port_rule_hook_on[2];' in reg
    try:
        rule_hooks.rewrite_tu('t', text, [(0, 't', 'nothere')])
        raise AssertionError('missing hook not refused')
    except rule_hooks.Stale:
        pass


if __name__ == '__main__':
    for name, fn in sorted(globals().items()):
        if name.startswith('test_'):
            fn()
    print('test_rule_hooks: OK')
