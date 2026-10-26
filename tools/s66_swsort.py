import re, sys, subprocess, itertools
# variant: sort grouped case labels ascending in switches; optionally drop the last `break;` before the switch's closing brace
def groups(lines):
    i = 0
    while i < len(lines):
        if re.match(r'\s*case -?\w+:\s*$', lines[i]) or re.match(r'\s*/\* fallthrough \*/', lines[i]):
            j = i
            while j < len(lines) and (re.match(r'\s*case -?\w+:\s*$', lines[j]) or re.match(r'\s*/\* fallthrough \*/\s*$', lines[j])):
                j += 1
            yield i, j; i = j
        else:
            i += 1
def key(s):
    v = s.strip()[5:-1]
    return int(v, 0) if re.match(r'-?(0x)?[0-9a-fA-F]+$', v) else 1 << 40
def variants(code):
    lines = code.split('\n')
    out = lines[:]
    for i, j in list(groups(lines))[::-1]:
        cs = [l for l in lines[i:j] if 'case' in l]
        out[i:j] = sorted(cs, key=key)
    a = '\n'.join(out)
    yield a
    # drop break right before a switch-closing brace
    b = re.sub(r'\n(\s*)break;\n(\s*)\}', lambda m: '\n' + m.group(2) + '}', a)
    yield b
    yield re.sub(r'\n(\s*)break;\n(\s*)\}', lambda m: '\n' + m.group(2) + '}', code)
def score(tu, fn, path):
    r = subprocess.run(['python3', 'tools/tucmp.py', tu, fn, path], capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=180).stdout.strip().split('\n')[-1]
    return 0 if 'MATCH' in r else int(re.search(r'(\d+) diff', r).group(1)) if 'diff' in r else 999
res = {l.split()[0]: l.split() for l in open('try/am/results.txt')}
for fn in open(sys.argv[1]).read().split():
    tu = res[fn][1]; code = open(f'try/am/{fn}.c').read()
    base = score(tu, fn, f'try/am/{fn}.c'); best = (base, None)
    for k, v in enumerate(variants(code)):
        if v == code: continue
        p = f'try/s66/v_{fn}_{k}.c'; open(p, 'w').write(v)
        s = score(tu, fn, p)
        if s < best[0]: best = (s, p)
    print(fn, tu, base, best[0], best[1], flush=True)
