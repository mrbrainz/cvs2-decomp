import re, sys
sys.argv=[sys.argv[0]]+sys.argv[1:]
exec(open('tools/s66_swsort.py').read().split('res = {')[0].replace('def variants','def _v'))
def variants(code):
    yield re.sub(r'\(([^()?]+) == 0\) \? (-?\w+) : (-?\w+)', r'(\1 != 0) ? \3 : \2', code)
    yield re.sub(r'\(([^()?]+) != 0\) \? (-?\w+) : (-?\w+)', r'(\1 == 0) ? \3 : \2', code)
    yield re.sub(r'\(([^()?]+) ([=!])= 0\) \? (-?\w+) : (-?\w+)', lambda m: f'({m.group(1)} {"!" if m.group(2)=="=" else "="}= 0) ? {m.group(4)} : {m.group(3)}', code)
res = {l.split()[0]: l.split() for l in open('try/am/results.txt')}
for fn in open(sys.argv[1]).read().split():
    tu = res[fn][1]; code = open(f'try/am/{fn}.c').read()
    base = score(tu, fn, f'try/am/{fn}.c'); best = (base, None)
    for k, v in enumerate(variants(code)):
        if v == code: continue
        p = f'try/s66/t_{fn}_{k}.c'; open(p, 'w').write(v)
        s = score(tu, fn, p)
        if s < best[0]: best = (s, p)
    print(fn, tu, base, best[0], best[1], flush=True)
