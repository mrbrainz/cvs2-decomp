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
  missing returns         a function matched without `return` whose callers read $v0 returns its last call's result
                          (LAST_RESULTS)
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
    # P166's esel_work_die fix (forwards $a0 to Push_work) is now live_args.py forwarders (P157)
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


# Calls through dispatch tables (`jmp[wk->id]()`) get the caller's live $a0 in live_args.rewrite_indirect (P167).


# tu -> matched definitions replaced by a boot_slice.c stand-in
# P157: tu -> (helpers that return a value, void functions whose callers read $v0). The command checks dispatch
# through tables whose result is the handler's $v0: a handler matched as void leaves its tail call's result there
# (check_ok 1, check_until 0), e.g. dash_ck_exit -> check_ok made bdash_check 1. Each listed function returns
# its tail calls (calls followed only by `}`, skipped else blocks or `return;`); other exits return 0.
TAIL_RESULTS = {'cmd': (('check_ok', 'check_until', 'chg_ck_shot', 'rapid_ck_move'),
                        ('chg_ck_init', 'chg_ck_move', 'rapid_ck_init', 'check_reset', 'cmd_check_next', 'rnd_check_next', 'dash_check_next', 'btn_check_next',
                         'btn_ck_ok_ck', 'cmd_ck_init', 'cmd_ck_move', 'cmd_ck_shot', 'chg_ck_wait', 'chg_ck_levr',
                         'rnd_ck_init', 'rnd_ck_lev0', 'rnd_ck_lev1', 'rnd_ck_lev2', 'rnd_ck_shot', 'cmd_st_ck_move',
                         'cmd_st_ck_shot', 'dash_ck_init', 'dash_ck_move', 'dash_ck_move2', 'dash_ck_exit',
                         'button0_ck_init', 'button0_ck_move', 'button1_ck_init', 'button1_ck_move'))}


def skip_block(text, at):
    """text[at] == '{': the index after its matching '}'."""
    depth = 0
    for i in range(at, len(text)):
        depth += {'{': 1, '}': -1}.get(text[i], 0)
        if not depth:
            return i + 1
    raise SystemExit('wasm_fix: unbalanced block')


def is_tail(body, at):
    """Nothing runs after body[at:] but closing braces, skipped else blocks and `return;`."""
    while True:
        m = re.compile(r'\s*(?:\}|else\s*\{|return;|$)').match(body, at)
        if not m or m.end() == at and at < len(body):
            return False
        token = m.group(0).strip()
        if token == '' or token == 'return;':
            return True
        at = skip_block(body, m.end() - 1) if token.startswith('else') else m.end()


def tail_results(text, values, voids):
    calls = re.compile(r'(?<![\w.>])(%s)\(' % '|'.join(values + voids))
    for name in voids:
        m = re.compile(r'^void %s\([^)]*\)(?:\s*[^;{}()]+;)*\s*\{' % name, re.M).search(text)   # K&R too
        if not m:
            raise SystemExit('wasm_fix: %s: no void definition (stale fix)' % name)
        start, end = m.end(), skip_block(text, m.end() - 1) - 1
        body, out, last = text[start:end], [], 0
        for c in calls.finditer(body):
            line = body.rfind('\n', 0, c.start()) + 1
            if body[line:c.start()].strip():
                continue    # inside an expression: its value is used already
            if not is_tail(body, body.index(';', c.start()) + 1):
                continue    # a later call's $v0 is the result
            out += [body[last:c.start()], 'return ']
            last = c.start()
        body = ''.join(out) + body[last:]
        body = re.sub(r'\breturn;', 'return 0;', body)
        if not re.search(r'return [^;]+;\s*$', body):
            body += '    return 0;\n'
        text = text[:m.start()] + 's32' + text[m.start() + 4:start] + body + text[end:]
    for name in voids:
        text = re.sub(r'^void %s(\([^)]*\);)' % name, r's32 %s\1' % name, text, flags=re.M)
    return text


# P157: calls matched with fewer arguments than the K&R definition takes; the PS2 callee reads the missing ones
# from registers the caller has not touched (object code of the matched build):
#   dm  gp_at_checker -> gp_fko_sub: a2 still holds gp_at_checker's keep (dm.c.o +0x60), the buffer gp_at_sub
#       fills and gp_fko_calc reads (its "def"); without it the KO bonus took the wrong fko_level_tbl column
#   cmd chg_ck_init -> chg_ck_move: a tail jump with a1/a2 untouched (cmd.c.o chg_ck_init +0x30)
#   pet1e (P177) pet1e_move -> pet1e_jmp_tbl: a1 = owner, a2 = owner->opp at the jalr (pet1e.c.o pet1e_move +0x8/+0xC,
#       +0x74); pet1e_mov reads a1 as the owner and erased the pet when it got 0 (arcade: one object fewer drawn,
#       owner+0x3C9 never set). pet1e_mvNN -> pet1e_mvNN_jmp: a tail jump (or a call after an early-return branch)
#       with a0/a1 = (pet, owner) untouched (pet1e_mv00 +0x14), the mvNN_00.. callees read a1 (mv00_00 +0x28)
#       pet1e_mv02 -> pet1e_ere_ck: a1 is still the owner at the jal (pet1e_mv02 +0x14); clang passed a null owner, so the
#       hawk flying back read 0x3C0: a bus error on a real PSP, and on the desktop the Mamahaha call was not seen
PET1E_MV = (('mv00', '72', 'wk'), ('mv01', '117', 'wk'), ('mv03', '168', 'wk'), ('mv04', '217', 'arg0'),
            ('mv05', '246', 'arg0'), ('mv06', '280', 'arg0'), ('mv07', '306', 'wk'), ('mv08', '331', 'wk'),
            ('mv09', '356', 'wk'), ('mv0a', '379', 'arg0'), ('mv0b', '423', 'wk'), ('mv0c', '445', 'wk'))
SHORT_CALLS = {'dm': (('gp_fko_sub(atk, def->hit_atk)', 'gp_fko_sub(atk, def->hit_atk, keep)'),),
               'cmd': (('    chg_ck_move(arg0);', '    chg_ck_move(arg0, arg1, arg2);'),),
               'pet1e': (('pet1e_jmp_tbl__48[wk->routine_0](wk);', 'pet1e_jmp_tbl__48[wk->routine_0](wk, temp_a1, temp_a2);'),)
               + tuple(('void pet1e_%s(PLW *wk) {' % mv, 'void pet1e_%s(PLW *wk, PLW *arg1) {' % mv)
                       for mv, _, p0 in PET1E_MV if p0 == 'wk')
               + (('    if (pet1e_ere_ck(arg0) == 0) {', '    if (pet1e_ere_ck(arg0, arg1) == 0) {'),)
               + tuple(('pet1e_%s_jmp__%s[' % (mv, n), None, p0) for mv, n, p0 in PET1E_MV)}


# P213: functions matched without a `return` whose callers read $v0. Natively the value is undefined: clang turned the
# caller's test into a trap (CPU Rolento). The PS2 value is the last call's, untouched to the end (object code):
#   pl2f   em2f_sp_move -> em2f_sp_move_jmp: the handlers return s32, the table is declared void
#   pls1b  efct_set_00280BF0 (pls1b.c.o): v0 keeps Pull_work's work; efct_set_k links the two effects with it
#   cmd    chg_ck_shot +0x24: a timed-out charge leaves check_reset's result
# Every other function clang's -Wreturn-type lists (83 in all) has no caller that uses the value: docs/native-port.md.
CHG_CK_SHOT = ('s32 chg_ck_shot(PLW *arg0, s32 arg1, s32 arg2, s32 arg3) {\n'
               '    u16 c;\n'
               '    s32 lev;\n'
               '    u16 var_v0;\n'
               '    s8 temp_v0;\n'
               '\n'
               '    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;\n'
               '    M2C_FIELD(arg1, s8 *, 3) = temp_v0;\n'
               '    if ((s8) temp_v0 == 0) {\n')
LAST_RESULTS = {'pl2f': (('extern void (*em2f_sp_move_jmp__1591[])();', 'extern s32 (*em2f_sp_move_jmp__1591[])();'),
                         ('    em2f_sp_move_jmp__1591[', '    return em2f_sp_move_jmp__1591[')),
                'pls1b': (('        temp_v0->sort_prio = 1;\n    }\n}\n\nextern u8 efct_mv_tbl__77[];',
                           '        temp_v0->sort_prio = 1;\n    }\n    return temp_v0;\n}\n\nextern u8 efct_mv_tbl__77[];'),),
                'cmd': ((CHG_CK_SHOT + '        check_reset(arg1);\n        return;\n',
                         CHG_CK_SHOT + '        return check_reset(arg1);\n'),)}


def short_calls(tu, text):
    for old, new, *p0 in SHORT_CALLS.get(tu, ()) + LAST_RESULTS.get(tu, ()):
        if new is None:   # `tbl[index](p0);`: forward the second register too
            m = re.findall(r'%s[^;]*\]\(%s\);' % (re.escape(old), p0[0]), text)
            if len(m) != 1:
                raise SystemExit('wasm_fix: %s: %r call not found once (stale fix)' % (tu, old))
            old, new = m[0], m[0][:-2] + ', arg1);'
        if text.count(old) != 1:
            raise SystemExit('wasm_fix: %s: %r not found once (stale fix)' % (tu, old))
        text = text.replace(old, new)
    return text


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
        new = rename_libc_clashes(new)
        if path.stem == GUEST_MAIN_TU:
            new = '#include "port_guest_renames.h"\n' + new
        for name in STAND_INS.get(path.stem, []):
            new = rename_definition(new, name)
        if path.stem in PASSTHROUGH:
            new, count = pass_returns(new, PASSTHROUGH[path.stem])
            if not count:
                raise SystemExit('wasm_fix: %s: no wrapper to give a return value (stale fix)' % path.stem)
            print('wasm_fix: %s: %d wrappers return their result' % (path.stem, count))
        new = short_calls(path.stem, new)
        if path.stem in TAIL_RESULTS:
            new = tail_results(new, *TAIL_RESULTS[path.stem])
            print('wasm_fix: %s: %d void handlers return their tail call' % (path.stem, len(TAIL_RESULTS[path.stem][1])))
        if bodies:
            print('wasm_fix: %s: %d asm function bodies -> holes' % (path.stem, bodies))
        if new != old:
            path.write_text(new, errors='surrogateescape')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
