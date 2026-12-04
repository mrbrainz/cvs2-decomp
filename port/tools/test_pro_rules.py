#!/usr/bin/env python3
"""P184: tools/pro_rules.py. Every PRO change still applies to src/ (exactly once), and the split keeps the
vanilla body, adds the changed body and a dispatcher, for prototyped and K&R definitions."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pro_rules  # noqa: E402

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src')


def test_src_applies():
    for tu in pro_rules.tus():
        text = open(os.path.join(SRC, tu + '.c'), errors='surrogateescape').read()
        new = pro_rules.rewrite_tu(tu, text)
        for t, name, changes, _ in pro_rules.CHANGES:
            if t != tu:
                continue
            for suffix in ('_vanilla(', '_pro('):
                assert new.count(name + suffix) >= 1, (tu, name, suffix)
            for old, repl in changes:
                assert repl == '' or repl in new, (tu, name, repl)


def test_split():
    saved = pro_rules.CHANGES
    pro_rules.CHANGES = [('t', 'f', [('return a + 1;', 'return a + 2;')], ''),
                         ('t', 'g', [('x = 3;', 'x = 4;')], '')]
    try:
        text = ('int f(int a);\nint f(int a) {\n    return a + 1;\n}\n'
                'void g(wk, x)\nPLW *wk;\nu8 x;\n{\n    x = 3;\n}\nint h(void) { return f(1); }\n')
        out = pro_rules.rewrite_tu('t', text)
        assert 'int f_vanilla(int a) {\n    return a + 1;\n}' in out
        assert 'int f_pro(int a) {\n    return a + 2;\n}' in out
        assert 'if (port_rules_pro()) return f_pro(a);\n    return f_vanilla(a);' in out
        assert 'void g();\nvoid g_vanilla(wk, x)\nPLW *wk;\nu8 x;\n{' in out
        assert 'g_pro(wk, x);\n        return;\n    }\n    g_vanilla(wk, x);' in out
        assert 'return f(1);' in out          # callers keep the real name
        try:
            pro_rules.CHANGES = [('t', 'f', [('return a + 9;', '')], '')]
            pro_rules.rewrite_tu('t', text)
            raise AssertionError('stale change not refused')
        except pro_rules.Stale:
            pass
    finally:
        pro_rules.CHANGES = saved


def test_patch_overlap():
    fixups = 'static const struct { uint32_t at; void (*to)(); } calls[] = {\n    {0x3D0068, pl_x},\n    {0, 0}};\n'
    assert pro_rules.patch_overlaps(fixups, [(0x3D0060, 9)]) == [0x3D0068]
    assert pro_rules.patch_overlaps(fixups, [(0x3D0060, 8), (0x3D006C, 4)]) == [] and pro_rules.patch_overlaps(fixups, [(0x3D006B, 1)]) == [0x3D0068]
    assert pro_rules.patch_overlaps(fixups, [(0x3D006C, 4)]) == []


if __name__ == '__main__':
    for name, fn in sorted(globals().items()):
        if name.startswith('test_'):
            fn()
    print('test_pro_rules: OK')
