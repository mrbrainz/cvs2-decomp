#!/usr/bin/env python3
"""P130: make the boot-slice TU snapshot acceptable to a standard C compiler. Edits copies only, never src/.

  MWCC asm functions      `[static] asm T f(...) { ... }` is removed and its `static asm` prototype becomes
                          extern, so f is a hole at link time
  clashing redeclarations a block-scope and a file-scope extern with different types (MWCC accepts them) get
                          a second C name bound to the same symbol with an asm label
  differing redeclarations  externs of one name with different types (block against file scope; MWCC accepts
                          them): every extern after the first gets its own C name bound to the same symbol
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
    # P161: mes_window passes nfDisp's string last; the PS2 takes it in $a0 and the floats in $f12-$f14 either
    # way. live_args.py blanks the two block prototypes, so they are restated at file scope
    'ce': [
        ('void mes_window(s8 arg0, s32 arg1) {',
         'void mes_yesno_put(f32);\nvoid nfDisp(char *, f32, f32, f32);\nvoid mes_window(s8 arg0, s32 arg1) {'),
        ('        nfDisp(x, y, 2.0f, ce_mes_tbl[arg0][i]);', '        nfDisp(ce_mes_tbl[arg0][i], x, y, 2.0f);'),
        ('                nfDisp(x, y, 2.0f, ce_mes_tbl[arg0][n]);',
         '                nfDisp(ce_mes_tbl[arg0][n], x, y, 2.0f);'),
    ],
    # P166: nfDisp leaves x, y, z in $f12-$f14 for nfDisp_Sprite (matched in src/nfreload.c as (nf, x, y, z, str))
    'check_19A440': [
        ('s32 nfDisp_Sprite(s32, PLW *);', 'void nfDisp_Sprite(s32, f32, f32, f32, PLW *);'),
        ('void nfDisp();', 'void nfDisp(PLW *, f32, f32, f32);'),
        ('void nfDisp(PLW *wk) {', 'void nfDisp(PLW *wk, f32 x, f32 y, f32 z) {'),
        ('    nfDisp_Sprite(np, wk);', '    nfDisp_Sprite(np, x, y, z, wk);'),
    ],
    # P161: pit01_04 takes one argument; the second was left in $a1
    'pit01': [('    pit01_04(a0, M2C_FIELD(a0, s32 *, 0x18));', '    pit01_04(a0);')],
    # P166: st09 CpSnd_st_vol_Req implicitly declared before its block prototype
    'st09': [('    void CpSnd_st_vol_Req(PLW *, s32, u8);', '')],
    # P166: esel_work_die forwards $a0 to Push_work; both callers pass arg0 in $a0
    'esel': [
        ('static void esel_work_die();', 'static void esel_work_die(void *arg0);'),
        ('static void esel_work_die(void) {', 'static void esel_work_die(void *arg0) {'),
        ('    Push_work();', '    Push_work(arg0);'),
        ('            esel_work_die();', '            esel_work_die(arg0);'),
        ('        esel_work_die();', '        esel_work_die(arg0);'),
    ],
}

# P161: tu -> names whose extern declarations differ in type
ALIASES = {
    'dm15': ['cam_w'], 'dm21': ['cam_w'], 'dm22': ['cam_w'], 'dm23': ['cam_w'], 'dm20_1701B0': ['cam_w'],
    'dm20_170F70': ['cam_w', 'dm20_01_campos_tbl', 'dm20_01_camtar_tbl'],
    'ef_2C4190': ['dt_tbl'],
    'ge': ['op_argb_tbl', 'ge_pos_tbl'], 'his': ['op_p3_tbl'], 'mc': ['msg_no'], 'op_1A4C40': ['op_p3_tbl'],
    'pl_1B4C80': ['cursor_map', 'map_id'],
    'pshl1c': ['pshl1c_00_spd_tbl', 'range1c_tbl'],
    'st09': ['scroll_work', 'st09_s018_scl'],
    'win': ['ReplayWork'],
}


def fix_redecl(tu, text, prefix=''):
    """prefix is the host's C symbol prefix inside __asm__ names ('_' for Mach-O, none for wasm and ELF)."""
    for old, new in REDECL.get(tu, []):
        new = new.replace('__asm__("', '__asm__("' + prefix)
        pattern = re.compile('^' + re.escape(old) + '$', re.M)
        text, n = pattern.subn(lambda _m: new, text)
        if not n:
            raise SystemExit('wasm_fix: %s: %r not found (stale fix)' % (tu, old))
    for name in ALIASES.get(tu, []):
        text = alias_externs(tu, text, name, prefix)
    return text


def scope_end(text, at):
    """End of the block that holds position `at` (the end of the file at file scope)."""
    depth = 0
    for m in re.finditer(r'[{}]', text[at:]):
        depth += 1 if m.group(0) == '{' else -1
        if depth < 0:
            return at + m.start()
    return len(text)


def alias_externs(tu, text, name, prefix=''):
    """Each extern declaration of name after the first, and the uses in its scope, get their own C name."""
    decl = re.compile(r'^[ \t]*extern\b[^\n]*?[ *}](%s)((?:[ \t]*\[[^\]\n]*\])*)[ \t]*;' % re.escape(name), re.M)
    later = list(decl.finditer(text))[1:]
    if not later:
        raise SystemExit('wasm_fix: %s: %s is not declared twice (stale alias)' % (tu, name))
    # last first: positions before a rewritten declaration stay valid
    for n, m in reversed(list(enumerate(later, 2))):
        alias = '%s__d%d' % (name, n)
        block = text[m.start()] in ' \t'
        end = scope_end(text, m.end()) if block else len(text)
        head = text[m.start():m.start(1)] + alias + m.group(2) + ' __asm__("%s%s");' % (prefix, name)
        rest = re.sub(r'(?<![\w.>"])%s\b' % re.escape(name), alias, text[m.end():end])
        text = text[:m.start()] + head + rest + text[end:]
    return text


# P161: guest data names that the module's libc defines as functions -> the splat data name of the same address,
# which guest_image.py places like any other (wasm-ld crashes or fails on the data / function clash)
LIBC_CLASHES = {'signal': 'D_003F27D8'}


def rename_libc_clashes(text):
    for name, to in LIBC_CLASHES.items():
        decl = re.compile(r'^([ \t]*extern\b[^;()\n]*[ *]%s(?:[ \t]*\[[^\]\n]*\])*)[ \t]*;' % name, re.M)
        text = decl.sub(r'\1 __asm__("%s");' % to, text)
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


STATIC_FN = re.compile(r'(^|;[ \t]*)static[ \t]+(?=[^=;{}()\n]*?\b(\w+)[ \t]*\()', re.M)


def export_statics(text, functions):
    return STATIC_FN.sub(lambda m: m.group(1) if m.group(2) in functions else m.group(0), text)


FUNCTION = re.compile(r'^(?!typedef\b|extern\b)[A-Za-z_][\w \t*]*?\b\w+\(([^;{}()]*)\)[ \t]*\{\n.*?^\}', re.M | re.S)
DISPATCH = re.compile(r'^([ \t]*\w+\[[^;\n]*\])\(\);', re.M)


VOID_TABLE = re.compile(r'\(\s*\*\s*(\w+)\s*(?:\[[^\]\n]*\])+\s*\)\s*\(\s*void\s*\)')


def pass_dispatch_args(text):
    no_args = set(VOID_TABLE.findall(text))   # a (void) table takes nothing

    def body(m):
        first = live_args.first_param(m.group(1))

        def call(c):
            if c.group(1).split('[')[0].strip() in no_args:
                return c.group(0)
            return '%s(%s);' % (c.group(1), first)
        return m.group(0) if not first else DISPATCH.sub(call, m.group(0))
    return FUNCTION.sub(body, text)


# tu -> matched definitions replaced by a boot_slice.c stand-in
STAND_INS = {}   # P175: draw_work_model_sub runs its matched C (host_amo.c parses the models)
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
        new = rename_libc_clashes(pass_dispatch_args(new))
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
