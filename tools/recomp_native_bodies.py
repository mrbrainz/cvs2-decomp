#!/usr/bin/env python3
"""P85: native matched bodies for the recomp hybrid (pointer-safe subset).

The static recomp is the runtime (P65 route). A matched game body may replace its recompiled body only when it is
pointer-safe, which this tool decides in two independent passes:

1. Machine code (build/SLUS_202.46.elf, mipsel objdump): a leaf (no jal/jalr/syscall/break, no jump table),
   no $gp, no COP1/COP2 instructions (native float code would round differently from the EE, P07), every load or
   store based on $sp or on a register derived only from a pointer parameter, no such pointer stored to memory or
   returned in v0.
2. C (src/<tu>.c): the definition is extracted and compiled alone with the TU's #includes against guest-layout
   headers (include/plw.h with every pointer member as u32; its PLW_CHECK asserts prove the PS2 offsets on the
   host). The object may define only the body and its wrapper and may reference no symbol (nm -u empty): no
   globals, no TU statics, no calls.

Pointer parameters become rdram + guest address in a generated C wrapper (port/recomp/native_bodies.cpp passes
null and non-RAM pointers to the recompiled body). Output in OUT: <name>.c/.o per accepted body,
native_bodies_table.inc (included by port/recomp/native_bodies.cpp), objects.txt (linked by
tools/recomp_build.py) and report.json.

  python3 tools/recomp_native_bodies.py --coverage try/scratch/p68/fight_cov.json --out port/build/native-bodies
"""
import argparse
import json
import pathlib
import re
import shlex
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
OBJDUMP = 'mipsel-linux-gnu-objdump'
REG = re.compile(r'\b(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|s8|ra)\b')
MEM = re.compile(r'^(lb|lbu|lh|lhu|lw|lwu|ld|lwl|lwr|ldl|ldr|lq|sb|sh|sw|sd|swl|swr|sdl|sdr|sq)$')
CALL = {'jal', 'jalr', 'syscall', 'break', 'bal', 'bgezal', 'bltzal', 'bgezall', 'bltzall', 'teq', 'tne'}
PTR_ARITH = {'move', 'addu', 'daddu', 'addiu', 'daddiu', 'or', 'subu', 'dsubu'}
ARG_REGS = ('a0', 'a1', 'a2', 'a3')
CFLAGS = ['-std=gnu89', '-w', '-fno-builtin', '-fwrapv', '-fsigned-char', '-fno-common', '-O1']


def parse_objdump(text):
    """[(op, args)] from `objdump -d` lines (address, encoding, op, operands)."""
    out = []
    for line in text.splitlines():
        m = re.match(r'^\s+[0-9a-f]+:\t[0-9a-f]+ \t(\S+)\s*(.*)$', line)
        if m:
            out.append((m[1], m[2].split('#')[0].strip()))
    return out


def is_cop(op):
    """COP1 (FPU) and COP2/VU macro-mode instructions."""
    return (op.endswith(('.s', '.d', '.w')) or op in ('mfc1', 'mtc1', 'cfc1', 'ctc1', 'lwc1', 'swc1', 'ldc1', 'sdc1',
            'lqc2', 'sqc2', 'qmfc2', 'qmtc2', 'cfc2', 'ctc2') or op.startswith(('bc1', 'bc2', 'v')))


def classify(ins, ptr_args=ARG_REGS):
    """'ok' or the first rejection reason for one body. ptr_args: argument registers that hold pointers."""
    for op, args in ins:
        regs = REG.findall(args)
        if op in CALL:
            return 'call'
        if op == 'jr' and args != 'ra':
            return 'jumptable'
        if is_cop(op):
            return 'fpu-vu'
        if 'gp' in regs:
            return 'gp'
    # Flow-insensitive taint: a register is a pointer when every definition derives from a pointer.
    ptr, data = set(ptr_args), {r for r in ARG_REGS if r not in ptr_args}
    changed = True
    while changed:
        changed = False
        for op, args in ins:
            regs = REG.findall(args)
            if not regs or op.startswith(('b', 'j')) or (MEM.match(op) and op.startswith('s')):
                continue
            dst, srcs = regs[0], regs[1:]
            if dst in ('sp', 'zero'):
                continue
            derived = not MEM.match(op) and op in PTR_ARITH and any(s in ptr for s in srcs)
            if derived and dst not in ptr:
                ptr.add(dst); changed = True
            if not derived and dst not in data:
                data.add(dst); changed = True
    for op, args in ins:
        regs = REG.findall(args)
        if MEM.match(op):
            m = re.search(r'\((\w+)\)', args)
            base = m[1] if m else '?'
            if base == 'sp':
                continue
            if base not in ptr or base in data:
                return 'mem-not-arg'
            if op.startswith('s') and regs and regs[0] in ptr:
                return 'stores-ptr'
        elif regs and regs[0] == 'v0' and regs[0] in ptr and not op.startswith(('b', 'j')):
            return 'returns-ptr'
    return 'ok'


def writes_v0(ins):
    """True when the guest body defines v0 (a C return type alone is not proof: matched C can declare s32 and
    never return, leaving the caller's v0)."""
    for op, args in ins:
        regs = REG.findall(args)
        if regs and regs[0] == 'v0' and not op.startswith(('b', 'j')) and not (MEM.match(op) and op.startswith('s')):
            return True
    return False


def extract(src, name):
    """(return type, [(type, param name)], definition text) of a column-0 definition, or None."""
    m = re.search(r'^((?:static\s+)?[\w ]+?\s*\**)\s*\b' + re.escape(name) + r'\s*\(([^;{)]*)\)\s*\{', src, re.M)
    if not m:
        return None
    end = src.find('\n}', m.end())
    if end < 0:
        return None
    ret = re.sub(r'^static\s+', '', m[1]).strip()
    params = []
    for p in [p.strip() for p in m[2].split(',') if p.strip() and p.strip() != 'void']:
        pm = re.match(r'^(.*?)(\w+)$', p)
        if not pm or '(' in p:
            return None
        params.append((pm[1].strip(), pm[2]))
    body = src[m.start():end + 2]
    body = re.sub(r'^static\s+', '', body)
    return ret, params, body


def guest_plw(text):
    """include/plw.h with pointer members as u32 (guest layout); PLW_CHECK stays active."""
    member = re.compile(r'^(\s*(?:/\*[^*]*?\*/\s*)?)((?:const\s+|struct\s+|unsigned\s+|signed\s+)*\w+)\s*(\*+)\s*'
                        r'(\w+)((?:\[[^\]]*\])*)\s*;', re.M)
    fnptr = re.compile(r'^(\s*(?:/\*[^*]*?\*/\s*)?)[\w\s\*]+\(\s*\*\s*(\w+)\s*\)\s*\([^;]*\)\s*;', re.M)
    text = member.sub(lambda m: f'{m[1]}u32 {m[4]}{m[5]}; /* guest {m[2]}{m[3]} */', text)
    text = fnptr.sub(lambda m: f'{m[1]}u32 {m[2]}; /* guest function pointer */', text)
    return '/* GENERATED by tools/recomp_native_bodies.py: guest layout, pointers as u32. */\n' + text


def wrapper_source(name, ret, params, includes, body):
    """C for one body: TU includes, the renamed definition and cvs2w_<name>(ram, args)."""
    native = 'cvs2n_' + name
    body = re.sub(r'\b' + re.escape(name) + r'\s*\(', native + '(', body, count=1)
    args = []
    for i, (ctype, _) in enumerate(params):
        if '*' in ctype:
            args.append(f'({ctype})(ram + (a[{i}] & 0x1FFFFFFu))')
        else:
            args.append(f'({ctype})(s32)a[{i}]')
    call = f'{native}({", ".join(args)})'
    tail = (f'    {call};\n    return 0;\n' if ret == 'void' else f'    return (unsigned long long)(long long){call};\n')
    return (''.join(includes) + body + '\n\n'
            f'unsigned long long cvs2w_{name}(unsigned char *ram, const unsigned int *a) {{\n'
            '    (void)ram; (void)a;\n' + tail + '}\n')


def symbols(elf):
    out = subprocess.run([OBJDUMP, '-t', str(elf)], capture_output=True, text=True, check=True).stdout
    table = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 6 and p[2] == 'F':
            table[int(p[0], 16)] = (p[-1], int(p[4], 16))
    return table


def disassemble(elf, address, size):
    return parse_objdump(subprocess.run([OBJDUMP, '-d', '--start-address', hex(address), '--stop-address',
                                         hex(address + size), str(elf)], capture_output=True, text=True,
                                        check=True).stdout)


def build(candidates, out, cc='clang'):
    """Compile accepted bodies; returns report rows. candidates: [(address, tu, name, ins)]."""
    ginc = out / 'ginc'
    ginc.mkdir(parents=True, exist_ok=True)
    (ginc / 'plw.h').write_text(guest_plw((ROOT / 'include/plw.h').read_text()))
    rows, sources = [], {}
    for address, tu, name, ins in candidates:
        row = dict(address=f'0x{address:06X}', tu=tu, name=name, instructions=len(ins))
        rows.append(row)
        if tu not in sources:
            sources[tu] = (ROOT / 'src' / (tu + '.c')).read_text()
        src = sources[tu]
        found = extract(src, name)
        if not found:
            row['status'] = 'no-c-definition'; continue
        ret, params, body = found
        if '*' in ret:
            row['status'] = 'returns-pointer-type'; continue
        if len(params) > 4:
            row['status'] = 'more-than-4-args'; continue
        ptr_args = tuple(ARG_REGS[i] for i, (t, _) in enumerate(params) if '*' in t)
        reason = classify(ins, ptr_args)
        if reason != 'ok':
            row['status'] = reason; continue
        sets_v0 = writes_v0(ins)
        if ret == 'void' and sets_v0:
            row['status'] = 'void-but-sets-v0'; continue  # the guest leaves a v0 value the native body cannot
        if ret != 'void' and not sets_v0:
            row['note'] = f'C returns {ret} but the body never sets v0: bound as void'
            ret = 'void'
        includes = [l + '\n' for l in src.splitlines() if l.startswith('#include')]
        c_path, o_path = out / (name + '.c'), out / (name + '.o')
        c_path.write_text(wrapper_source(name, ret, params, includes, body))  # ret 'void': value discarded
        cmd = [cc, *CFLAGS, '-I', str(ginc), '-I', str(ROOT / 'include'), '-include',
               str(ROOT / 'port/include/host_compat.h'), '-c', str(c_path), '-o', str(o_path)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            row['status'] = 'c-compile'; row['detail'] = r.stderr.strip().splitlines()[-1][:200] if r.stderr else ''
            o_path.unlink(missing_ok=True); continue
        undefined = subprocess.run(['nm', '-u', str(o_path)], capture_output=True, text=True).stdout.split()
        defined = [l.split()[-1] for l in subprocess.run(['nm', '-g', '--defined-only', str(o_path)],
                                                          capture_output=True, text=True).stdout.splitlines()]
        want = {'_cvs2n_' + name, '_cvs2w_' + name, 'cvs2n_' + name, 'cvs2w_' + name}
        if undefined or not set(defined) <= want:
            row['status'] = 'c-references'; row['detail'] = ' '.join(undefined + [d for d in defined if d not in want])
            o_path.unlink(missing_ok=True); continue
        row.update(status='bound', returns=ret, params=[t for t, _ in params],
                   ptrmask=sum(1 << i for i, (t, _) in enumerate(params) if '*' in t), object=o_path.name)
    return rows


def table_source(rows):
    bound = [r for r in rows if r['status'] == 'bound']
    lines = ['// GENERATED by tools/recomp_native_bodies.py (P85): do not edit.\n']
    lines += [f'extern "C" unsigned long long cvs2w_{r["name"]}(unsigned char *, const unsigned int *);\n' for r in bound]
    lines.append('static const NativeBody kNative[] = {\n')
    lines += [f'    {{{r["address"]}u, "{r["name"]}", {0 if r["returns"] == "void" else 1}, {len(r["params"])}, '
              f'{r["ptrmask"]}u, cvs2w_{r["name"]}}},\n' for r in bound]
    if not bound:
        lines.append('    {0u, "", 0, 0, 0u, nullptr},\n')
    lines.append('};\n')
    lines.append(f'static constexpr unsigned kNativeCount = {len(bound)};\n')
    return ''.join(lines)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--coverage', type=pathlib.Path, required=True,
                    help='tools/recomp_boot_coverage.py --json output; its game-matched bodies are the candidates')
    ap.add_argument('--out', type=pathlib.Path, default=ROOT / 'port/build/native-bodies')
    ap.add_argument('--elf', type=pathlib.Path, default=ROOT / 'build/SLUS_202.46.elf')
    ap.add_argument('--cc', default='clang')
    args = ap.parse_args(argv)
    data = json.loads(args.coverage.read_text())
    table = symbols(args.elf)
    candidates = []
    for item in data['game-matched']:
        address = int(item['address'], 16)
        if address not in table:
            continue
        name, size = table[address]
        candidates.append((address, item['tu'], name, disassemble(args.elf, address, size)))
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    for stale in list(out.glob('*.c')) + list(out.glob('*.o')):
        stale.unlink()
    rows = build(candidates, out, args.cc)
    (out / 'native_bodies_table.inc').write_text(table_source(rows))
    bound = [r for r in rows if r['status'] == 'bound']
    (out / 'objects.txt').write_text(''.join(str(out / r['object']) + '\n' for r in bound))
    (out / 'report.json').write_text(json.dumps(rows, indent=1) + '\n')
    counts = {}
    for r in rows:
        counts[r['status']] = counts.get(r['status'], 0) + 1
    print(f'{len(rows)} candidates: ' + ', '.join(f'{k} {v}' for k, v in sorted(counts.items(), key=lambda x: -x[1])))
    print(f'bound {len(bound)} bodies ({sum(r["instructions"] for r in bound)} instructions); {out}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
