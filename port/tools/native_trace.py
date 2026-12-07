#!/usr/bin/env python3
"""P159, P192: what the game calls on the native slice, without touching the normal build.

  build WASM OUT     translate and compile a traced boot_slice in OUT (tools/wasm_native.sh with a compiler wrapper
                     that patches the generated C). Run it as usual with PORT_NATIVE_TRACE=<file>; it writes each
                     distinct line once:
                       F fn caller format output args...   a sprintf or vsprintf call (hex; args i<u32> s<bytes>)
                       H function caller                   the first entry to a function of a watched TU (WATCHED)
  formats            every format a variadic call site in src/ names, from the user's ELF, with edge arguments,
                     through musl and newlib (tools/newlib_fmt.c); exit 1 on a difference
  check TRACE...     summary of trace files: formats by caller (conversions only: the text is the disc's), each call
                     run again through musl and newlib and compared with what the game got; exit 1 on a difference, a
                     conversion that reads a `long` (64 bits on the EE, 32 here), or a watched function
  protos WASM_OUT    every call of a variadic function in the guest IR is a varargs call; exit 1 if not (a call through
                     a `()` declaration passes its first argument where the callee expects a pointer to them)"""
import collections
import os
import pathlib
import re
import subprocess
import sys

here = pathlib.Path(__file__).resolve().parent
root = here.parent.parent

# docs/native-port.md section 5: library TUs the port hides or does not need. None may be linked.
HIDDEN = set('''sceusbkbinit setresult usbkbdm
    comsifcallrpc modem_19ADC0 modem_2DF580 lobby sock tcpinitialize pppgetstatus
    apiask dic tmp api free_34CE70 free_356B90
    crt0 rfu000 sceresetttyinit scesdc disableintc topthread scedeci2open queueinit kputchar scesifsendcmd request scefs
    scesifinitiopheap lf scesifresetiop dintr supplement'''.split())
# linked game-classed TUs that must not run offline: the rest of the kana-kanji dictionary (0x34CE70-0x358390) and its
# key input, the TCP/IP wrapper that calls sceSifCallRpc, the dial-up and name lookup code
WATCHED = 'make select to can init_3522D0 kh is_356080 is_357AE0 key ave dialing adns'.split()
# in those TUs but run offline: a soft reset check that answers 0 outside network mode (Sys+0x46 != 5), 3D code, and
# the autosave init; eef_* are the port's float helpers, in every TU (tools/ee_float_ir.py)
OFFLINE = re.compile(r'kbd_reset_ck$|plClayGetPrimitiveSize$|AutoSaveInit$|eef_|\.L')
CONV = re.compile(rb'%([-+ 0#]*)(\*|\d*)(?:\.(\*|\d*))?([hlLqjzt]*)(.)', re.S)

TRACE_C = r'''
/* ---- tools/native_trace.py ---- */
static FILE *trace_f;
static uint64_t trace_seen[1 << 20];
static int trace_depth;
static void trace_line(const char *s) {
    uint64_t h = 1469598103934665603ull;
    const char *p;
    uint32_t i;
    if (!trace_f) { const char *e = getenv("PORT_NATIVE_TRACE"); trace_f = e && *e ? fopen(e, "w") : stderr; if (!trace_f) abort(); }
    for (p = s; *p; p++) h = (h ^ (unsigned char)*p) * 1099511628211ull;
    for (i = (uint32_t)(h >> 20) & 0xFFFFF; trace_seen[i]; i = (i + 1) & 0xFFFFF) if (trace_seen[i] == h) return;
    {   static uint32_t n;
        if (++n > 1000000) { fprintf(stderr, "native_trace: too many lines\n"); abort(); } }
    trace_seen[i] = h;
    fputs(s, trace_f); fflush(trace_f);
}
/* the two guest functions above the traced one, without adapters (an inlined caller shows as the one it is in) */
static void trace_caller(char *out, size_t n) {
    static struct { void *pc; const char *name; } cache[4096];
    void *pc[12];
    int k = backtrace(pc, 12), i, found = 0;
    out[0] = 0;
    for (i = 3; i < k && found < 2; i++) {
        uint32_t c = (uint32_t)((uintptr_t)pc[i] >> 2) & 4095;
        const char *s;
        if (cache[c].pc != pc[i]) { Dl_info d; cache[c].pc = pc[i]; cache[c].name = dladdr(pc[i], &d) && d.dli_sname ? d.dli_sname : "?"; }
        s = cache[c].name;
        if (!strncmp(s, "w2c_boot_", 9)) s += 9;
        if (strstr(s, "as_i32") || strstr(s, "as_i64") || strstr(s, "byn0x24fpcast") || strstr(s, "byn$fpcast")) continue;
        snprintf(out + strlen(out), n - strlen(out), "%s%s", found ? "<" : "", s);
        found++;
    }
}
static size_t trace_hex(char *o, const unsigned char *s) { size_t n = 0; while (*s && n < 4000) { sprintf(o + n, "%02x", *s++); n += 2; } o[n] = 0; return n; }
static __attribute__((noinline)) void trace_fmt(w2c_boot *in, const char *fn, u32 fmt, const char *args, u32 out) {
    static char l[16384];
    char who[256];
    size_t n;
    trace_caller(who, sizeof who);
    n = (size_t)sprintf(l, "F %s %s ", fn, who);
    n += trace_hex(l + n, in->w2c_memory.data + fmt);
    n += (size_t)sprintf(l + n, " ");
    if (out) n += trace_hex(l + n, in->w2c_memory.data + out); else n += (size_t)sprintf(l + n, "-");
    snprintf(l + n, sizeof l - n, "%s\n", args);
    trace_line(l);
}
/* the arguments, read before the call (the output may overwrite a %s source) */
static void trace_args(w2c_boot *in, u32 fmt, u32 va, char *o) {
    const unsigned char *m = in->w2c_memory.data, *f = m + fmt;
    size_t n = 0;
    o[0] = 0;
    while (*f && n < 4000) {
        u32 v;
        if (*f++ != '%') continue;
        while (*f && strchr("-+ 0#123456789.*hlLqjzt", *f)) {
            if (*f == '*') { memcpy(&v, m + va, 4); va += 4; n += (size_t)sprintf(o + n, " i%x", v); }
            f++;
        }
        if (*f == '%') { f++; continue; }
        if (!*f) break;
        memcpy(&v, m + va, 4); va += 4;
        if (*f++ == 's') { n += (size_t)sprintf(o + n, " s"); n += trace_hex(o + n, m + v); }
        else n += (size_t)sprintf(o + n, " i%x", v);
    }
}
static __attribute__((noinline)) void trace_hit(const char *name) {
    char who[256], l[512];
    trace_caller(who, sizeof who);
    snprintf(l, sizeof l, "H %s %s\n", name, who);
    trace_line(l);
}
static __attribute__((noinline)) u32 w2c_boot_sprintf(w2c_boot *in, u32 b, u32 f, u32 va) {
    static char a[8192]; u32 r; int top = !trace_depth++;
    if (top) trace_args(in, f, va, a);
    r = trace_inner_sprintf(in, b, f, va);
    trace_depth--; if (top) trace_fmt(in, "sprintf", f, a, b);
    return r;
}
static __attribute__((noinline)) u32 w2c_boot_vsprintf(w2c_boot *in, u32 b, u32 f, u32 va) {
    static char a[8192]; u32 r; int top = !trace_depth++;
    if (top) trace_args(in, f, va, a);
    r = trace_inner_vsprintf(in, b, f, va);
    trace_depth--; if (top) trace_fmt(in, "vsprintf", f, a, b);
    return r;
}
'''
HEAD = ('#include <dlfcn.h>\n#include <execinfo.h>\n#include <stdint.h>\n#include <stdio.h>\n#include <stdlib.h>\n'
        '#include <string.h>\n')


def patch(text, watched):
    """The wasm2c output with the two sprintf bodies wrapped and an entry hook in each watched function."""
    out, hits, inner = [HEAD], [], []
    define = re.compile(r'^(?:static )?\w+ w2c_boot_(\w+)\(w2c_boot\* instance.*\) \{$')
    for line in text.splitlines(True):
        m = define.match(line) if line.endswith('{\n') else None
        if m and m.group(1) in ('sprintf', 'vsprintf'):
            line = line.replace('w2c_boot_' + m.group(1), 'trace_inner_' + m.group(1), 1)
            line = line if line.startswith('static') else 'static ' + line
            inner.append(m.group(1))
        out.append(line)
        if m and (m.group(1) in watched):
            out.append('  trace_hit("%s");\n' % m.group(1))
            hits.append(m.group(1))
    if sorted(inner) != ['sprintf', 'vsprintf']:
        sys.exit('native_trace: sprintf and vsprintf not found in the generated C')
    body = ''.join(out)   # trace_hit is used before its body
    i = re.search(r'^static .*w2c_boot_', body, re.M).start()
    return body[:i] + 'static void trace_hit(const char *);\n' + body[i:] + TRACE_C, hits


def functions(nm, objs):
    r = subprocess.run([nm, '--defined-only', *map(str, objs)], capture_output=True, text=True, check=True).stdout
    return {l.split()[2] for l in r.splitlines() if len(l.split()) == 3 and l.split()[1] in 'Tt'}


def build(wasm, out):
    wasm, out = pathlib.Path(wasm).resolve(), pathlib.Path(out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    llvm = subprocess.run(['em-config', 'LLVM_ROOT'], capture_output=True, text=True, check=True).stdout.strip()
    names = functions(llvm + '/llvm-nm', [wasm.parent / 'game' / (t + '.o') for t in WATCHED])
    names = {n for n in names if not OFFLINE.match(n)}
    (out / 'watched.txt').write_text('\n'.join(sorted(names)) + '\n')
    cc = out / 'cc.sh'
    cc.write_text('#!/bin/sh\n"%s" "%s" patch "%s" || exit 1\nexec clang "$@" '
                  '-fno-optimize-sibling-calls -fno-omit-frame-pointer\n' % (sys.executable, here / 'native_trace.py', out))
    cc.chmod(0o755)
    return subprocess.run([str(here / 'wasm_native.sh'), str(wasm), str(out), 'wasm2c'],
                          env=dict(os.environ, NATIVE_CC=str(cc))).returncode


def conversions(fmt):
    """[(conversion text, kind)] of a format: kind s, i (one int) or the letter of anything else; '*' adds an int."""
    out = []
    for m in CONV.finditer(fmt):
        if m.group(5) == b'%':
            continue
        out += [('*', 'i')] * sum(g == b'*' for g in (m.group(2), m.group(3)))
        c = m.group(5).decode('latin1')
        kind = 's' if c == 's' else 'i' if c in 'diuxXoc' and not m.group(4).strip(b'h') else m.group(4).decode() + c
        out.append((m.group(0).decode('latin1'), kind))
    return out


INTS = (0, 1, 9, 10, 0x41, 99, 100, 12345, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF)
STRS = (b'', b'A', b'ABC', b'0123456789ABCDEF' * 4, b'\x83\x5c\x95\x5c\x8e\xa6', b'%d%s')   # Shift-JIS with 0x5C bytes


def edge_cases(fmt):
    """The format with edge arguments, the argument lists rotated so each conversion sees every value."""
    kinds = [k for _, k in conversions(fmt)]
    for r in range(max(len(INTS), len(STRS))):
        yield ' '.join([fmt.hex()] + ['s' + STRS[(r + i) % len(STRS)].hex() if k == 's' else
                                      'i%x' % INTS[(r + i) % len(INTS)] for i, k in enumerate(kinds)])


def both(cases, work):
    """[(musl, newlib)] output lines for the cases."""
    work.mkdir(parents=True, exist_ok=True)
    lib = here.parent / 'third_party/newlib/newlib/libc'
    flags = ['-std=gnu89', '-w', '-O1', '-fno-builtin', '-include', 'stdarg.h', '-D__IEEE_LITTLE_ENDIAN',
             '-I%s/stdio' % lib, '-I%s/stdlib' % lib, '-isystem', '%s/include' % lib]
    flags += ['-D%s=nl_%s' % (s, s) for s in ('vfprintf', '_vfprintf_r', 'vsprintf', 'vsprintf_r', '__sfvwrite')]
    objs = []
    for s in ('stdio/vfprintf', 'stdio/vsprintf', 'stdio/fvwrite', 'stdlib/mprec', 'stdlib/dtoa'):
        objs.append(str(work / (s.split('/')[1] + '.o')))
        subprocess.run(['emcc', *flags, '-c', '%s/%s.c' % (lib, s), '-o', objs[-1]], check=True, stdin=subprocess.DEVNULL)
    js = work / 'newlib_fmt.js'
    subprocess.run(['emcc', '-w', '-O1', '-fno-builtin', str(here / 'newlib_fmt.c'), *objs, '-sENVIRONMENT=node',
                    '-sNODERAWFS=1', '-o', str(js)], check=True, stdin=subprocess.DEVNULL)
    r = subprocess.run(['node', str(js)], input='\n'.join(cases) + '\n', capture_output=True, text=True, check=True)
    lines = [tuple(l.split(' ')) for l in r.stdout.splitlines()]
    if len(lines) != len(cases):
        sys.exit('native_trace: %d cases, %d answers' % (len(cases), len(lines)))
    return lines


def bad_kinds(fmts):
    return sorted({t for f in fmts for t, k in conversions(f) if k not in 'is'})


def source_formats(src, symbols, elf):
    """{(tu, line): format or None} of the calls of a variadic function in src/ (None: not a named constant)."""
    import struct
    data = elf.read_bytes()
    off, = struct.unpack_from('<I', data, 28)
    count, = struct.unpack_from('<H', data, 44)
    segs = [struct.unpack_from('<5I', data, off + 32 * i) for i in range(count)]
    addr = {m.group(1): int(m.group(2), 16) for m in re.finditer(r'^(\w+) = (0x\w+)', symbols.read_text(), re.M)}
    out = {}
    for p in sorted(src.glob('*.c')):
        text = p.read_text(errors='replace')
        for m in re.finditer(r'\b(?:sprintf|printf|GTrPrint|pause_pr|plReport|MMSG)\s*\(([^;{]*)\)\s*;', text):
            if '...' in m.group(1) or not m.group(1).strip():
                continue
            fmt, name = None, re.search(r'\banon_\w+', m.group(1))
            at = addr.get(name.group(0)) if name else None
            for _, o, v, _, size in segs if at else ():
                if v <= at < v + size:
                    fmt = data[o + at - v:data.index(b'\0', o + at - v)]
            out[p.stem, text.count('\n', 0, m.start()) + 1] = fmt
    return out


def cmd_formats():
    sites = source_formats(root / 'src', root / 'config/symbol_addrs.txt', root / 'disc/SLUS_202.46')
    fmts = sorted({f for f in sites.values() if f is not None})
    cases = [c for f in fmts for c in edge_cases(f)]
    diff = [c for c, (a, b) in zip(cases, both(cases, root / 'try/scratch/newlib_fmt')) if a != b]
    for c in diff[:20]:
        print('DIFFERS', c)
    other = sorted('%s.c:%d' % k for k, f in sites.items() if f is None)
    print('conversions:', ' '.join('"%s"' % t for t in sorted({t for f in fmts for t, _ in conversions(f)})))
    print('format not a named constant (seen in the traces only): %s' % (' '.join(other) or 'none'))
    bad = bad_kinds(fmts)
    print('formats: %d call sites, %d formats, %d cases, %d differ; long, float or pointer conversions: %s'
          % (len(sites), len(fmts), len(cases), len(diff), ' '.join(bad) or 'none'))
    return 1 if diff or bad else 0


def cmd_check(paths):
    calls, hits = {}, collections.Counter()
    for p in paths:
        for line in open(p, encoding='latin1'):
            f = line.rstrip('\n').split(' ')
            if f[0] == 'H' and not OFFLINE.match(f[1]):
                hits[f[1] + ' from ' + f[2]] += 1
            elif f[0] == 'F':
                calls[(f[2], f[3], ' '.join(f[5:]))] = f[4]
    sites = collections.defaultdict(set)
    for (who, fmt, _), _ in calls.items():
        sites[who].add(' '.join('"%s"' % t for t, _ in conversions(bytes.fromhex(fmt))) or 'text only')
    for who in sorted(sites):
        print('%-48s %s' % (who, ' / '.join(sorted(sites[who]))))
    keys = sorted(calls)
    cases = [' '.join([fmt, args]).strip() for _, fmt, args in keys]
    diff = 0
    for k, (a, b) in zip(keys, both(cases, root / 'try/scratch/newlib_fmt') if cases else ()):
        if a != b or a.split(':')[0] != calls[k]:
            diff += 1
            if diff <= 20:
                print('DIFFERS', k, 'game', calls[k], 'musl', a, 'newlib', b)
    bad = bad_kinds({bytes.fromhex(k[1]) for k in keys})
    for h in sorted(hits):
        print('WATCHED', h)
    print('check: %d traces, %d callers, %d formats, %d distinct calls, %d differ; long, float or pointer conversions: '
          '%s; watched functions entered: %d' % (len(paths), len(sites), len({k[1] for k in keys}), len(keys), diff,
                                                  ' '.join(bad) or 'none', len(hits)))
    return 1 if diff or bad or hits else 0


DEFINE = re.compile(r'^define [^@\n]*@([\w.]+)\([^\n]*\.\.\.\)', re.M)
CALL = re.compile(r'\bcall ([^@\n]*)@(\w+?)(?:__as_\w+)?\(')


def unprototyped(lls, host=('sprintf', 'printf')):
    """([(file, line, callee)], number of good calls) for calls of variadic functions in {file: IR text}."""
    names = set(host).union(*(DEFINE.findall(t) for t in lls.values()))
    bad, good = [], 0
    for fn, text in lls.items():
        for no, line in enumerate(text.splitlines(), 1):
            m = CALL.search(line)
            if m and m.group(2) in names:
                if '...)' in m.group(1):
                    good += 1
                else:
                    bad.append((fn, no, m.group(2)))
    return bad, good


def cmd_protos(out):
    lls = {p.name: p.read_text() for p in sorted((pathlib.Path(out) / 'game').glob('*.ee.ll'))}
    bad, good = unprototyped(lls)
    for b in bad:
        print('%s:%d %s called without its varargs prototype' % b)
    print('protos: %d TUs, %d varargs calls, %d without a prototype' % (len(lls), good, len(bad)))
    return 1 if bad or not good else 0


def main(argv):
    if len(argv) == 3 and argv[0] == 'build':
        return build(*argv[1:])
    if len(argv) == 2 and argv[0] == 'patch':
        c = pathlib.Path(argv[1]) / 'boot.c'
        text, hits = patch(c.read_text(), set((c.parent / 'watched.txt').read_text().split()))
        c.write_text(text)
        print('native_trace: %d functions watched' % len(hits))
        return 0
    if argv == ['formats']:
        return cmd_formats()
    if len(argv) > 1 and argv[0] == 'check':
        return cmd_check(argv[1:])
    if len(argv) == 2 and argv[0] == 'protos':
        return cmd_protos(argv[1])
    sys.exit(__doc__)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
