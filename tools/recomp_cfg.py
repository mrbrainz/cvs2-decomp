#!/usr/bin/env python3
"""Generate a PS2Recomp TOML from ps2_analyzer output (port/recomp/README.md).

  tools/recomp_cfg.py ANALYZER.toml OUT.toml --funcs RECOMP_OUT_DIR [--overrides port/recomp/overrides.txt]

- Functions at or above --limit (default 0x36B080: VU1 microcode + .data sub_*) go to general.skip.
- Functions named in the override list, plus every function holding an analyzer [mmio] access,
  go to general.stubs (host HLE instead of recompiled guest code).
RECOMP_OUT_DIR is a previous ps2_recomp output dir; its NAME_0xADDR.cpp file names give the
function starts (the analyzer TOML does not list them). Text-level edit: only the stubs/skip
arrays and output path change.
"""
import argparse, os, re, bisect

SOFT_DOUBLE_LIBM = {"atan", "atan2", "cos", "sin", "fabs", "floor", "sqrt", "rint", "__ieee754_rem_pio2",
                    "__ieee754_sqrt", "__kernel_cos", "__kernel_sin", "__kernel_rem_pio2",
                    # P07: single-precision internals (also renamed in the analyzer's ELF copy, recomp_regen.py
                    # GUEST_RENAMES, because PS2Recomp stubs them by name too). Host float math is not the PS2's.
                    "__ieee754_rem_pio2f", "__kernel_cosf", "__kernel_sinf"}
SYM = os.path.join(os.path.dirname(__file__), "..", "config", "symbol_addrs.txt")


def func_starts(d):
    out = {}
    for f in os.listdir(d):
        m = re.match(r"(.+)_0x([0-9A-Fa-f]+)\.cpp$", f)
        if m:
            out[int(m.group(2), 16)] = m.group(1)
    return out


def symbols():
    s = {}
    for line in open(SYM):
        m = re.match(r"\s*([A-Za-z_][\w.]*)\s*=\s*0x([0-9A-Fa-f]+)", line)
        if m:
            s[m.group(1)] = int(m.group(2), 16)
    return s


def replace_array(text, key, items):
    body = "".join('  "%s",\n' % i for i in items)
    new = "%s = [\n%s]" % (key, body)
    pat = re.compile(r"^%s = \[.*?\]" % key, re.S | re.M)
    if not pat.search(text):
        raise SystemExit("no %s array in analyzer toml" % key)
    return pat.sub(lambda _: new, text, count=1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("analyzer_toml")
    ap.add_argument("out_toml")
    ap.add_argument("--funcs", required=True)
    ap.add_argument("--overrides", default="port/recomp/overrides.txt")
    ap.add_argument("--limit", type=lambda x: int(x, 0), default=0x36B080)
    ap.add_argument("--output", help="ps2_recomp output dir")
    a = ap.parse_args()

    text = open(a.analyzer_toml).read()
    starts = func_starts(a.funcs)
    order = sorted(starts)
    syms = symbols()

    stub_array = re.search(r"^stubs = \[(.*?)\]", text, re.S | re.M)
    if stub_array is None:
        raise SystemExit("no stubs array in analyzer toml")
    old_stubs = re.findall(r'"([^"]+@0x[0-9A-Fa-f]+)"', stub_array.group(1))
    stubs = {int(s.split("@")[1], 16): s for s in old_stubs}

    for line in open(a.overrides):
        name = line.split("#")[0].strip()
        if not name:
            continue
        if name not in syms:
            raise SystemExit("override %s not in symbol_addrs.txt" % name)
        stubs.setdefault(syms[name], "%s@0x%08X" % (name, syms[name]))

    # The analyzer auto-stubs libm names to host handlers that read floats from $f12/$f0. This game's
    # libm is the soft-double one (doubles in GPR pairs, dp* helpers): stubbing cos/sin/... returns
    # garbage (P41: cos(0) came back 0, zeroing every joint matrix). Keep these as recompiled guest code.
    for st in [k for k, v in stubs.items() if v.split("@")[0] in SOFT_DOUBLE_LIBM]:
        del stubs[st]

    mmio = [int(k, 16) for k in re.findall(r'^"(0x[0-9A-Fa-f]+)" = "0x[0-9A-Fa-f]+"', text, re.M)]
    for addr in mmio:
        i = bisect.bisect_right(order, addr) - 1
        if i >= 0 and order[i] < a.limit:
            st = order[i]
            stubs.setdefault(st, "%s@0x%08X" % (starts[st], st))

    skip = ["%s@0x%08X" % (starts[s], s) for s in order if s >= a.limit]
    stubs = [v for k, v in sorted(stubs.items()) if k < a.limit]

    text = replace_array(text, "stubs", stubs)
    text = re.sub(r"^skip = \[.*?\]", lambda _: "skip = []", text, count=1, flags=re.S | re.M)
    text = replace_array(text, "skip", skip)
    if a.output:
        text = re.sub(r'^output = ".*"', 'output = "%s/"' % a.output.rstrip("/"), text, count=1, flags=re.M)
    open(a.out_toml, "w").write(text)
    print("stubs %d (was %d), skip %d, mmio funcs added from %d accesses" % (len(stubs), len(old_stubs), len(skip), len(mmio)))


if __name__ == "__main__":
    main()
