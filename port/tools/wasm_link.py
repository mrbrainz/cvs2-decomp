#!/usr/bin/env python3
"""P130: link the wasm32 boot slice (called by tools/wasm_boot.sh).

  holes             hole_stubs.py, as the native boot_link.sh, with llvm-nm
  data              guest_image.py: asm-side data and bss at their PS2 addresses (the block's object first, global
                    base = its address); function pointers in it are written at start-up
  shim wins         a TU defining a shim name is recompiled with -D<name>=<name>__matched
  signatures        wasm traps a call whose signature differs from the definition's (MIPS did not care). Each
                    calling object (found by wasm_sig.py, then by wasm-ld's warnings) is recompiled with -D<name>=<name>__as_<sig>, and a generated
                    adapter converts to the definition: integer and float arguments are matched in their own
                    order (the PS2 passes them in separate register files), missing ones are 0, a missing
                    return value is 0. Adapters make the link run; they are not proof the behaviour is right
                    (adapters.txt lists every one)."""
import argparse, concurrent.futures, os, pathlib, re, subprocess, sys

import ee_float_ir
import guest_image
import wasm_sig

here = pathlib.Path(__file__).resolve().parent
CTYPE = {'i32': 'int', 'i64': 'long long', 'f32': 'float', 'f64': 'double', 'void': 'void'}
MISMATCH = re.compile(r'function signature mismatch: (\w+)\n((?:>>> defined as .*\n)+)')
DEFINED = re.compile(r'>>> defined as \(([^)]*)\) -> (\w+) in (.+)')


def parse_mismatches(log):
    """[(name, [((params, result), object)])] from wasm-ld's warnings."""
    out = []
    for name, block in MISMATCH.findall(log):
        sides = [((tuple(p.split(', ')) if p else ()), r, o.strip()) for p, r, o in DEFINED.findall(block)]
        out.append((name, [((p, r), o) for p, r, o in sides]))
    return out


def sig_code(sig):
    return ''.join(sig[0]) + '_' + sig[1]


def adapter(name, new, have, want):
    """C source of `new`, which has the caller's signature `want` and calls `name`, defined as `have`."""
    params = ', '.join('%s a%d' % (CTYPE[t], i) for i, t in enumerate(want[0])) or 'void'
    ints = ['a%d' % i for i, t in enumerate(want[0]) if t[0] == 'i']
    floats = ['a%d' % i for i, t in enumerate(want[0]) if t[0] == 'f']
    args = []
    for t in have[0]:
        pool = ints if t[0] == 'i' else floats
        args.append(pool.pop(0) if pool else '0')
    decl = '%s %s(%s);' % (CTYPE[have[1]], name, ', '.join(CTYPE[t] for t in have[0]) or 'void')
    call = '%s(%s)' % (name, ', '.join(args))
    if want[1] == 'void':
        body = call + ';'
    elif have[1] == 'void':
        body = call + '; return 0;'
    else:
        body = 'return %s;' % call
    return decl, '%s %s(%s) { %s }' % (CTYPE[want[1]], new, params, body)


def main():
    ap = argparse.ArgumentParser()
    for a in ('elf', 'symbols', 'out', 'llvm', 'lib', 'cflags', 'shim-cflags'):
        ap.add_argument('--' + a, required=True)
    ap.add_argument('objs', nargs='+')
    o = ap.parse_args()
    out = pathlib.Path(o.out)
    env = dict(os.environ, PORT_NM=o.llvm + '/llvm-nm')

    def run(*c):
        subprocess.run(list(map(str, c)), check=True, env=env, stdin=subprocess.DEVNULL)

    def defs(paths, kinds='TDSW'):
        r = subprocess.run([o.llvm + '/llvm-nm', '-U', *map(str, paths)], capture_output=True, text=True, check=True)
        return {l.split()[-1] for l in r.stdout.splitlines() if len(l.split()) == 3 and l.split()[1] in kinds}

    # object -> [source, cflags, renames]
    units = {}
    for obj in o.objs:
        p = pathlib.Path(obj)
        if p.parent.name == 'libm':  # tools/wasm_libm.sh: consistent signatures, never rebuilt here
            continue
        if p.parent.name == 'game':
            units[obj] = [out / 'src' / (p.stem + '.c'), o.cflags, []]
        else:
            src = here / (p.stem + '.c') if p.stem == 'boot_slice' else here.parent / 'game' / (p.stem + '.c')
            if p.parent == out and (out / (p.stem + '.c')).exists():   # generated in the build (rule_hooks.c)
                src = out / (p.stem + '.c')
            units[obj] = [src, o.cflags, []]
    shim_units = {s.stem: [s, o.shim_cflags, []] for s in sorted((here.parent / 'shims').glob('*.c'))}

    def compile_unit(obj, unit):
        flags = [*unit[1].split(), *('-D%s=%s' % r for r in unit[2])]
        stem = pathlib.Path(unit[0]).stem
        if pathlib.Path(obj).parent.name == 'game' or stem == 'live_arg':
            ee_float_ir.compile_ee(flags, unit[0], obj)  # guest code: EE float behaviour (P156)
        elif stem == 'host_math':
            ee_float_ir.compile_ee(flags, unit[0], obj, sqrtf=True)
        else:
            run('emcc', *flags, '-c', unit[0], '-o', obj)

    shim = defs([o.lib])
    for obj, unit in units.items():
        clash = sorted(defs([obj]) & shim)
        if clash and pathlib.Path(obj).parent.name == 'game':
            unit[2] += [(n, n + '__matched') for n in clash]
            compile_unit(obj, unit)
            print('wasm_link: shim wins in %s: %s' % (unit[0].stem, ' '.join(clash)))

    run('python3', here / 'hole_stubs.py', o.symbols, out / 'holes0.c', *o.objs, '-L', o.lib)
    wanted = re.findall(r'^unsigned char (\w+)\[', (out / 'holes0.c').read_text(), re.M)
    relocated = guest_image.relocations(here.parent.parent, out)
    aliases, calls, moved, unresolved = guest_image.generate(
        o.elf, o.symbols, relocated, wanted, defs([*o.objs, o.lib], 'DRSBC'),
        defs([*o.objs, o.lib], 'drsb'), out)
    print('wasm_link: guest image: %d data symbols, %d function pointers, %d moved, %d unresolved'
          % (len(aliases), len(calls), len(moved), len(unresolved)))
    run('emcc', '-c', out / 'guest_image.s', '-o', out / 'guest_image.o')
    fixups_unit = [out / 'guest_fixups.c', '-w -fno-builtin', []]
    units[str(out / 'guest_fixups.o')] = fixups_unit
    compile_unit(out / 'guest_fixups.o', fixups_unit)
    linked = [str(out / 'guest_image.o'), *o.objs, str(out / 'guest_fixups.o')]
    run('python3', here / 'hole_stubs.py', o.symbols, out / 'holes.c', *linked, '-L', o.lib)
    holes_unit = [out / 'holes.c', '-w', []]
    units[str(out / 'holes.o')] = holes_unit
    compile_unit(out / 'holes.o', holes_unit)
    # P188: every global symbol by name, for rule modules (shims/host_rules.c)
    nm = subprocess.run([o.llvm + '/llvm-nm', '-U', *linked, str(out / 'holes.o'), o.lib], capture_output=True,
                        text=True, check=True).stdout
    (out / 'guest_symbols.c').write_text(guest_symbols(nm, out / 'guest_symbols.txt'))
    run('emcc', '-w', '-fno-builtin', '-c', out / 'guest_symbols.c', '-o', out / 'guest_symbols.o')
    linked.append(str(out / 'guest_symbols.o'))

    adapters = {}
    link = ['emcc', *linked, str(out / 'holes.o'), str(out / 'adapters.o'), o.lib,
            '-sGLOBAL_BASE=%d' % guest_image.LO,
            # guest memory comes from the flib heap (flAllocMemory), so memory must grow; NODERAWFS reads the
            # P70 capture; function pointer casts: jump tables call functions typed unlike the table
            '-sENVIRONMENT=node', '-sERROR_ON_UNDEFINED_SYMBOLS=0', '-sALLOW_MEMORY_GROWTH=1',
            '-sSTACK_SIZE=1048576', '-sSTACK_OVERFLOW_CHECK=2', '-sEMULATE_FUNCTION_POINTER_CASTS=1', '-sNODERAWFS=1', '-sEXIT_RUNTIME=1',
            '--js-library', str(here / 'wasm_sleep.js'),
            '--profiling-funcs', '--pre-js', str(here / 'wasm_env.js'), '-sEXPORTED_RUNTIME_METHODS=ENV',
            '-Wl,--error-limit=0', *os.environ.get('WASM_SAN', '').split(), '-o', str(out / 'boot_slice.js')]

    def write_adapters():
        decls = sorted({a[0] for a in adapters.values()})
        # P158: each adapter reports its first call (boot_slice.c port_adapter_used; the weak default does nothing)
        hit = ['__attribute__((weak)) void port_adapter_used(const char *name) { (void)name; }',
               '#define HIT(n) do { static char once; if (!once) { once = 1; port_adapter_used(n); } } while (0)']
        bodies = [a[1].replace(' { ', ' { HIT("%s"); ' % new, 1) for new, a in adapters.items()]
        (out / 'adapters.c').write_text('/* GENERATED by port/tools/wasm_link.py */\n' + '\n'.join(
            decls + hit + bodies) + '\n')
        run('emcc', '-w', '-fno-builtin', '-c', out / 'adapters.c', '-o', out / 'adapters.o')

    write_adapters()
    pool = concurrent.futures.ThreadPoolExecutor(os.cpu_count())

    def shim_object(member):
        return str(out / 'shims' / (member + '.o'))

    def adapt(name, have, want, unit, dirty, key):
        """Point unit (the object `key`) at an adapter for name; False if it already is."""
        if any(old == name for old, _ in unit[2]):
            return False
        new = '%s__as_%s' % (name, sig_code(want))
        adapters[new] = adapter(name, new, have, want)
        unit[2].append((name, new))
        dirty[key] = unit
        return True

    def rebuild(dirty):
        list(pool.map(compile_unit, dirty.keys(), dirty.values()))
        if any('shims' == pathlib.Path(k).parent.name for k in dirty):
            os.remove(o.lib)
            run('emar', 'rcs', o.lib, *sorted((out / 'shims').glob('*.o')))
        write_adapters()

    # every clash between our objects at once, from their own symbol tables
    own = {str(k): u for k, u in units.items()}
    own.update((shim_object(m), u) for m, u in shim_units.items())
    objects = {}
    for path in [*linked, str(out / 'holes.o'), *map(str, sorted((out / 'shims').glob('*.o')))]:
        if path.endswith('.o') and path != str(out / 'guest_image.o'):
            objects[path] = wasm_sig.functions(pathlib.Path(path).read_bytes())
    dirty = {}
    found = wasm_sig.clashes(objects)
    for name, have, want, path in found:
        if path in own:
            adapt(name, have, want, own[path], dirty, path)
    print('wasm_link: %d signature clashes, %d objects to rebuild' % (len(found), len(dirty)))
    rebuild(dirty)

    # what is left only the linker sees (definitions in system libraries)
    for round_ in range(8):
        r = subprocess.run(link, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        (out / 'link.log').write_text(r.stderr)
        if r.returncode:
            sys.exit('wasm_link: link failed, see %s' % (out / 'link.log'))
        found = parse_mismatches(r.stderr)
        dirty, skipped = {}, []
        for name, sides in found:
            have = [s for s, obj in sides if defs_of(name, obj, defs)]
            if len(set(have)) != 1:
                skipped.append(name)
                continue
            for want, obj in sides:
                if want == have[0]:
                    continue
                m = re.search(r'\((\w+)\.o\)$', obj)
                key = shim_object(m.group(1)) if m else obj
                if key not in own or not adapt(name, have[0], want, own[key], dirty, key):
                    skipped.append(name)
        print('wasm_link: round %d: %d mismatches, %d objects to rebuild' % (round_, len(found), len(dirty)))
        if not dirty:
            break
        rebuild(dirty)
    (out / 'adapters.txt').write_text(''.join('%s\n' % a[1] for a in adapters.values()))
    left = sorted({n for n, _ in parse_mismatches((out / 'link.log').read_text())})
    print('wasm_link: %d adapters; unresolved mismatches (these trap): %s' % (len(adapters), ' '.join(left) or 'none'))
    return 0


SYMBOL = re.compile(r'[A-Za-z]\w*$')


def guest_symbols(nm, txt):
    """C source of port_guest_symbols[] (sorted by name: address, function or data) from llvm-nm output of the
    linked objects; writes the same list as text to txt (tools/rules_module.py --symbols)."""
    kinds = {}
    for line in nm.splitlines():
        f = line.split()
        if len(f) != 3 or f[1] not in 'TDBRC' or not SYMBOL.match(f[2]) or f[2] == 'main':
            continue
        k = 'f' if f[1] == 'T' else 'd'
        kinds[f[2]] = k if kinds.get(f[2], k) == k else None
    names = sorted(n for n, k in kinds.items() if k)
    txt.write_text(''.join('%s %s\n' % (kinds[n], n) for n in names))
    out = ['/* GENERATED by port/tools/wasm_link.py: global symbols of the build for rule modules (P188). */']
    out += ['extern void %s();' % n if kinds[n] == 'f' else 'extern unsigned char %s[];' % n for n in names]
    out.append('const struct port_guest_symbol { const char *name; unsigned int addr; unsigned char func; } '
               'port_guest_symbols[] = {')
    out += ['    {"%s", (unsigned int)%s, %d},' % (n, n, kinds[n] == 'f') for n in names]
    out.append('    {0, 0, 0}};')
    out.append('const int port_guest_symbol_count = %d;' % len(names))
    return '\n'.join(out) + '\n'


def defs_of(name, obj, defs):
    """Whether one object of a wasm-ld message (a path, or archive.a(member.o)) defines name. A member of a
    system library (libc) counts as the definition; a member of the shim archive is read from its .o."""
    m = re.match(r'(.*\.a)\((.*)\)$', obj)
    if not m:
        return name in defs([obj])
    if pathlib.Path(m.group(1)).name != 'libport_shims.a':
        return True
    return name in defs([pathlib.Path(m.group(1)).parent / 'shims' / m.group(2)])


if __name__ == '__main__':
    sys.exit(main())
