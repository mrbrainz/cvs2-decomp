#!/usr/bin/env python3
"""P130: make the boot-slice TU snapshot acceptable to a standard C compiler. Edits copies only, never src/.

  MWCC asm functions      `[static] asm T f(...) { ... }` is removed and its `static asm` prototype becomes
                          extern, so f is a hole at link time
  clashing redeclarations a block-scope and a file-scope extern with different types (MWCC accepts them) get
                          a second C name bound to the same symbol with an asm label
  dropped return values       a wrapper matched as `void f() { g(); }` whose callers read g's result from $v0
                          (the bup* memory-card wrappers) returns it
  static functions        a guest function that is `static` in its TU is exported: asm-side jump tables name it, and
                          it would otherwise be replaced by a hole
  dispatcher arguments    `table[i]();` inside a function with parameters relies on $a0 still holding the first one;
                          it is passed explicitly (live_args.py does the same for direct calls)
  stand-ins               a matched body the slice cannot run yet is renamed <name>__matched; boot_slice.c supplies
                          a logged stand-in under the real name
  functions declared as data  `extern u8 f[];` used to take f's address: wasm separates function and data
                          symbols, so the declaration becomes `extern void f();`
Usage: wasm_fix.py SNAPSHOT_DIR SYMBOL_ADDRS"""
import re
import sys

import live_args

ASM_BODY = re.compile(r'^(?:static\s+)?asm\s+[^;{()]*\([^)]*\)\s*\{.*?^\}\n', re.M | re.S)
ASM_PROTO = re.compile(r'^static\s+asm\s+([^;{]*\);)', re.M)


def strip_asm(text):
    text, bodies = ASM_BODY.subn('', text)
    text = ASM_PROTO.sub(r'extern \1', text)
    return text, bodies


# tu -> [(declaration line with its indentation, replacement)]; a fix that no longer matches stops the build
REDECL = {
    'check_310540': [
        ('extern u8 user_prof[];',
         'extern u8 user_prof_u8[] __asm__("user_prof");\n#define user_prof user_prof_u8'),
        ('extern u8 anon_185_003DF3D0[];',
         'extern u8 anon_185_u8[] __asm__("anon_185_003DF3D0");\n#define anon_185_003DF3D0 anon_185_u8'),
    ],
    # block-scope strcpy declared void * while earlier calls declared it implicitly (int)
    'key': [('    extern char *strcpy(void *, void *);', '')],
}


def fix_redecl(tu, text, prefix=''):
    """prefix is the host's C symbol prefix inside __asm__ names ('_' for Mach-O, none for wasm and ELF)."""
    for old, new in REDECL.get(tu, []):
        new = new.replace('__asm__("', '__asm__("' + prefix)
        pattern = re.compile('^' + re.escape(old) + '$', re.M)
        text, n = pattern.subn(lambda _m: new, text)
        if not n:
            raise SystemExit('wasm_fix: %s: %r not found (stale fix)' % (tu, old))
    return text


# tu -> pattern of the wrapper names whose single call's result is the wrapper's result
PASSTHROUGH = {'vms': r'bup\w+'}


def pass_returns(text, pattern):
    body = re.compile(r'^void (%s)(\([^)]*\)) \{\n[ \t]+(\w+\([^;{}]*\);)\n\}' % pattern, re.M)
    names = [m.group(1) for m in body.finditer(text)]
    text = body.sub(lambda m: 's32 %s%s {\n    return %s\n}' % (m.group(1), m.group(2), m.group(3)), text)
    for name in names:
        text = re.sub(r'^void %s(\([^)]*\);)' % name, r's32 %s\1' % name, text, flags=re.M)
    return text, len(names)


DATA_DECL = re.compile(r'\bextern\s+(?:u8|s8|u16|s16|u32|s32|char|int|M2C_UNK)\s+(\w+)\s*(?:\[\w*\])?\s*;')


def load_functions(path):
    return set(re.findall(r'^(\w+)\s*=\s*0x[0-9A-Fa-f]+;\s*//.*type:func', open(path).read(), re.M))


STATIC_FN = re.compile(r'^static[ \t]+(?=[^=;{}()\n]*?\b(\w+)[ \t]*\()', re.M)


def export_statics(text, functions):
    return STATIC_FN.sub(lambda m: '' if m.group(1) in functions else m.group(0), text)


FUNCTION = re.compile(r'^(?!typedef\b|extern\b)[A-Za-z_][\w \t*]*?\b\w+\(([^;{}()]*)\)[ \t]*\{\n.*?^\}', re.M | re.S)
DISPATCH = re.compile(r'^([ \t]*\w+\[[^;\n]*\])\(\);', re.M)


def pass_dispatch_args(text):
    def body(m):
        first = live_args.first_param(m.group(1))
        return m.group(0) if not first else DISPATCH.sub(lambda c: '%s(%s);' % (c.group(1), first), m.group(0))
    return FUNCTION.sub(body, text)


# tu -> matched definitions replaced by a boot_slice.c stand-in
STAND_INS = {'draw_13D3E0': ['draw_work_model_sub']}
# P153: the TU with the guest's main; include/port_guest_renames.h lets the host program own main()
GUEST_MAIN_TU = 'flcreatetexturefrommemory'


def rename_definition(text, name):
    new, n = re.subn(r'^(void %s)(\([^;{}]*\) \{)$' % name, r'\1__matched\2', text, flags=re.M)
    if n != 1:
        raise SystemExit('wasm_fix: no single definition of %s (stale stand-in)' % name)
    return new


def fix_function_decls(text, functions):
    return DATA_DECL.sub(lambda m: 'extern void %s();' % m.group(1) if m.group(1) in functions else m.group(0), text)


def host_main(directory, prefix):
    """--host DIR PREFIX: only what the 64-bit slice's copies need, the redeclaration fixes and the guest main."""
    import pathlib
    for path in sorted(pathlib.Path(directory).glob('*.c')):
        old = path.read_text(errors='surrogateescape')
        new = fix_redecl(path.stem, old, prefix)
        if path.stem == GUEST_MAIN_TU:
            new = '#include "port_guest_renames.h"\n' + new
        if new != old:
            path.write_text(new, errors='surrogateescape')
    return 0


def main(argv):
    import pathlib
    if argv[0] == '--host':
        return host_main(argv[1], argv[2] if len(argv) > 2 else '')
    functions = load_functions(argv[1])
    for path in sorted(pathlib.Path(argv[0]).glob('*.c')):
        old = path.read_text(errors='surrogateescape')
        new, bodies = strip_asm(old)
        new = export_statics(fix_function_decls(fix_redecl(path.stem, new), functions), functions)
        new = pass_dispatch_args(new)
        if path.stem == GUEST_MAIN_TU:
            new = '#include "port_guest_renames.h"\n' + new
        for name in STAND_INS.get(path.stem, []):
            new = rename_definition(new, name)
        if path.stem in PASSTHROUGH:
            new, count = pass_returns(new, PASSTHROUGH[path.stem])
            if not count:
                raise SystemExit('wasm_fix: %s: no wrapper to give a return value (stale fix)' % path.stem)
            print('wasm_fix: %s: %d wrappers return their result' % (path.stem, count))
        if bodies:
            print('wasm_fix: %s: %d asm function bodies -> holes' % (path.stem, bodies))
        if new != old:
            path.write_text(new, errors='surrogateescape')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
