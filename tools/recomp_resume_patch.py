#!/usr/bin/env python3
"""P35: add entry-switch cases for registered resume labels missing from generated copies.

recomp_build.py registers every label in switch_resume_labels.json as an entry
(rt.replaceFunction(label, fn)); the generated function only dispatches labels in its
`switch (ctx->pc)` prologue. A label without a case restarts the function at its top
and livelocks. Idempotent; edits ignored generated output only.
"""
import json, pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
FUNC_RE = re.compile(r'^void \w+_0x([0-9a-f]+)\(uint8_t\*')


def patch(generated, labels_json):
    labels = {int(k, 16): [int(x, 16) for x in v] for k, v in json.loads(labels_json.read_text()).items()}
    stats = dict(files=0, added=0, missing_label=0)
    for path in sorted(generated.glob('*.cpp')):
        m = re.search(r'_0x([0-9a-f]+)\.cpp$', path.name)
        if not m or int(m[1], 16) not in labels:
            continue
        text = path.read_text()
        entry = int(m[1], 16)
        have = {int(x, 16) for x in re.findall(r'case 0x([0-9a-fA-F]+)u:', text)}
        want = []
        for lab in labels[entry]:
            if lab == entry or lab in have:
                continue
            if f'label_{lab:x}:' not in text:
                c = f'    // 0x{lab:x}: '
                if lab % 4 == 0 and text.count(c) == 1 and '(Delay Slot)' not in text.split(c, 1)[1].split('\n', 1)[0]:
                    text = text.replace(c, f'label_{lab:x}:;\n' + c, 1)  # no branch targeted it: add label
                else:
                    stats['missing_label'] += 1  # unaligned/non-instruction: bogus table entry
                    continue
            want.append(lab)
        if not want:
            continue
        cases = ''.join(f'        case 0x{l:X}u: goto label_{l:x};\n' for l in want)
        if 'switch (ctx->pc) {' in text:
            text = text.replace('switch (ctx->pc) {\n', 'switch (ctx->pc) {\n' + cases, 1)
        else:
            anchor = f'    ctx->pc = 0x{entry:x}u;\n'
            i = text.index(anchor)
            text = text[:i] + '    switch (ctx->pc) {\n' + cases + '        default: break;\n    }\n\n' + text[i:]
        path.write_text(text)
        stats['files'] += 1
        stats['added'] += len(want)
    return stats


if __name__ == '__main__':
    gen = pathlib.Path(sys.argv[1])
    js = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT / 'port/build/recomp/switch_resume_labels.json'
    print(patch(gen, js))
