#!/usr/bin/env python3
"""Tests for the wasm32 boot-slice tools (wasm_fix.py, wasm_link.py); synthetic inputs, no disc data."""
import os
import pathlib
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_tus
import hole_report
import adapter_scan
import live_args
import wasm_fix
import wasm_link
import wasm_sig


class Fix(unittest.TestCase):
    def test_asm_function_becomes_extern(self):
        src = 'static asm void f(void);\nvoid g(void) { f(); }\nstatic asm void f(void) {\n    jr ra\n}\nint h;\n'
        out, bodies = wasm_fix.strip_asm(src)
        self.assertEqual(bodies, 1)
        self.assertEqual(out, 'extern void f(void);\nvoid g(void) { f(); }\nint h;\n')

    def test_function_declared_as_data(self):
        out = wasm_fix.fix_function_decls('extern u8 cb[];\nextern u8 tbl[];\n    extern s32 cb;\n', {'cb'})
        self.assertEqual(out, 'extern void cb();\nextern u8 tbl[];\n    extern void cb();\n')

    def test_wrapper_returns_the_result(self):
        src = 'void bupA();\nvoid bupA(void) {\n    chk(0);\n}\nvoid other(void) {\n    chk(1);\n}\n'
        out, count = wasm_fix.pass_returns(src, r'bup\w+')
        self.assertEqual(count, 1)
        self.assertEqual(out, 's32 bupA();\ns32 bupA(void) {\n    return chk(0);\n}\nvoid other(void) {\n    chk(1);\n}\n')

    def test_short_table_call_forwards_the_second_register(self):
        # P177: pet1e_mvNN(wk) tail-jumps through its table with a1 (the owner) untouched
        text = 'void f(PLW *wk) {\n    t_jmp__1[wk->k](wk);\n}\nvoid g(void *a, void *arg1) {\n    u_jmp__2[a->k](a);\n}\n'
        wasm_fix.SHORT_CALLS['x'] = (('void f(PLW *wk) {', 'void f(PLW *wk, PLW *arg1) {'),
                                     ('t_jmp__1[', None, 'wk'), ('u_jmp__2[', None, 'a'))
        try:
            out = wasm_fix.short_calls('x', text)
            self.assertIn('void f(PLW *wk, PLW *arg1) {\n    t_jmp__1[wk->k](wk, arg1);', out)
            self.assertIn('u_jmp__2[a->k](a, arg1);', out)
            with self.assertRaises(SystemExit):
                wasm_fix.short_calls('x', out)   # applied twice: the one-argument calls are gone
        finally:
            del wasm_fix.SHORT_CALLS['x']

    def test_void_handler_returns_its_tail_calls(self):
        # P157: dash_ck_exit's check_ok leaves 1 in $v0 for dash_check's table call
        src = ('void h();\nvoid h(void *a, void *b) {\n    if (x) {\n        ok(b);\n    } else {\n        reset(b);\n'
               '    }\n    if (y) {\n        reset(b);\n        return;\n    }\n    ok(b);\n    until(b);\n}\n')
        out = wasm_fix.tail_results(src, ('ok', 'until', 'reset'), ('h',))
        self.assertEqual(out, 's32 h();\ns32 h(void *a, void *b) {\n    if (x) {\n        ok(b);\n    } else {\n'
                         '        reset(b);\n    }\n    if (y) {\n        return reset(b);\n        return 0;\n    }\n'
                         '    ok(b);\n    return until(b);\n}\n')

    def test_missing_returns_whose_value_is_used(self):
        # P213: CPU Rolento (em2f_sp_move) trapped; run over the real sources, as the build does
        src = pathlib.Path(__file__).resolve().parents[2] / 'src'
        names = live_args.names_in([(src / 'pl2f.c').read_text()])
        out = {tu: wasm_fix.short_calls(tu, live_args.native_copy((src / (tu + '.c')).read_text(), names, tu, tu + '.c'))
               for tu in wasm_fix.LAST_RESULTS}
        self.assertIn('    return em2f_sp_move_jmp__1591[(wk->lever_act & 0xF)](wk);\n}', out['pl2f'])
        self.assertIn('extern s32 (*em2f_sp_move_jmp__1591[])();', out['pl2f'])
        body = out['pls1b'].split('efct_set_00280BF0(PLW *arg0, s8 arg1, s32 arg2, s8 arg3) {')[1]
        self.assertTrue(body[:body.index('\n}\n')].endswith('    return temp_v0;'))
        body = out['cmd'].split('s32 chg_ck_shot(PLW *arg0, s32 arg1, s32 arg2, s32 arg3) {')[1]
        self.assertNotIn('return;', body[:body.index('\n}\n')])

    def test_the_hawk_flying_back_gets_its_owner(self):
        # pet1e_ere_ck() in pet1e_mv02 reads a1 (the owner); run over the real source, as the build does
        src = pathlib.Path(__file__).resolve().parents[2] / 'src'
        text = (src / 'pet1e.c').read_text()
        out = wasm_fix.short_calls('pet1e', live_args.native_copy(text, live_args.names_in([text]), 'pet1e', 'pet1e.c'))
        body = out[out.index('void pet1e_mv02(PLW *arg0, PLW *arg1) {'):]
        self.assertIn('pet1e_ere_ck(arg0, arg1)', body[:body.index('\n}\n')])

    def test_static_guest_functions_are_exported(self):
        src = 'static void demo(void);\nstatic s32 *demo(s32 a) {\nstatic s32 table[4];\nstatic void helper(void) {\n'
        out = wasm_fix.export_statics(src, {'demo'})
        self.assertEqual(out, 'void demo(void);\ns32 *demo(s32 a) {\nstatic s32 table[4];\nstatic void helper(void) {\n')

    def test_dispatcher_passes_its_first_argument(self):
        src = 'void mv(PLW *wk) {\n    jmp[wk->id]();\n    if (ck[wk->id]() == 1) return;\n}\n'
        out, sites = live_args.rewrite_indirect(src)
        self.assertEqual(out, src.replace('jmp[wk->id]();', 'jmp[wk->id](wk);').replace('ck[wk->id]()', 'ck[wk->id](wk)'))
        self.assertEqual(len(sites), 2)

    def test_parameterless_dispatcher_passes_its_live_argument_on(self):
        # P167: stage_wk_move(void) { stage_wk_jmp_tbl__170[stage_type](); } keeps Work_move's work in $a0
        src = 'void top(void);\nvoid top(void) {\n    jmp[Sys[1]]();\n}\n'
        out, _ = live_args.rewrite_indirect(src)
        self.assertEqual(out, 'void top();\nvoid top(port_a0) s32 port_a0; {\n    jmp[Sys[1]](port_a0);\n}\n')

    def test_void_table_takes_the_live_argument(self):
        src = 'extern void (*jmp[])(void);\nvoid f(PLW *wk) {\n    jmp[0]();\n}\n'
        out, _ = live_args.rewrite_indirect(src)
        self.assertEqual(out, 'extern void (*jmp[])();\nvoid f(PLW *wk) {\n    jmp[0](wk);\n}\n')

    def test_casts_and_float_callers_are_not_dispatches(self):
        src = ('void f(void *p) {\n    *(void (**)())((u8 *)p + 0x10) = g;\n}\n'
               'void h(f32 x) {\n    jmp[0]();\n}\n')
        self.assertEqual(live_args.rewrite_indirect(src), (src, []))

    def test_static_helpers_pass_their_live_argument(self):
        # P167: cmd.c btn_check_next(arg0) -> check_until(), both static
        src = ('static s32 check_until();\nstatic void next(void *arg0) {\n    check_until();\n}\n'
               'static s32 check_until(void *arg0) {\n    return 0;\n}\n')
        out, _ = live_args.rewrite(src, set())
        self.assertIn('    check_until(arg0);\n', out)

    def test_void_prototype_of_a_live_argument_callee_is_relaxed(self):
        src = 'void Push_work(void);\nstatic void f(PLW *wk) {\n    Push_work();\n}\n'
        out, _ = live_args.rewrite(src, {'Push_work'})
        self.assertEqual(out, 'void Push_work();\nstatic void f(PLW *wk) {\n    Push_work(wk);\n}\n')

    def test_later_externs_get_their_own_name(self):
        src = ('void a(void) {\n    extern V t[];\n    t[0] = v;\n}\n'
               'void b(void) {\n    extern W t[];\n    t[1] = w;\n}\nvoid c(void) { p->t = 0; }\n')
        out = wasm_fix.alias_externs('x', src, 't', '_')
        self.assertIn('extern W t__d2[] __asm__("_t");\n    t__d2[1] = w;', out)
        self.assertIn('extern V t[];\n    t[0] = v;', out)
        self.assertIn('p->t = 0;', out)

    def test_stale_alias_stops(self):
        with self.assertRaises(SystemExit):
            wasm_fix.alias_externs('x', 'extern int t;\n', 't')

    def test_static_after_another_declaration_is_exported(self):
        self.assertEqual(wasm_fix.export_statics('extern int a[];static void f(void *p);\n', {'f'}),
                         'extern int a[];void f(void *p);\n')

    def test_kr_bodies_pass_their_live_argument(self):  # P211: pl15 sp8_rate_sub(arg0) PLW *arg0; -> pl_jump_sub()
        src = 's32 sp8_rate_sub(arg0) PLW *arg0; {\n    pl_jump_sub();\n}\nvoid f(x) f32 x; {\n    g();\n}\n'
        out, sites = live_args.rewrite(src, {'pl_jump_sub', 'g'})
        self.assertIn('pl_jump_sub(arg0);', out)
        self.assertIn('    g();', out)   # a float first parameter is in $f12, not $a0
        self.assertEqual([s[1] for s in sites], ['sp8_rate_sub'])

    def test_undeclared_variadic_call_gets_a_prototype(self):  # P212: replay.c sprintf with 6 args, undeclared
        src = 'void f(void) {\n    sprintf(buf, fmt, 1, 2, 3, 4);\n}\n'
        self.assertIn('int sprintf(char *, const char *, ...);', live_args.variadic_protos(src))
        self.assertEqual(live_args.variadic_protos('void sprintf(s8 *, const char *, ...);\n' + src), '')
        out = live_args.native_copy(src, set(), 'replay', '/x/replay.c')
        self.assertLess(out.index('int sprintf('), out.index('#line 1'))   # line numbers kept

    def test_adapter_scan_flags_dropped_variadic_arguments(self):
        fwd = adapter_scan.forwarded(
            'int sprintf__as_i32i32i32i32_i32(int a0, int a1, int a2, int a3) { HIT("x"); return sprintf(a0, a1, a2); }\n'
            'void sprintf__as_i32i32i32_void(int a0, int a1, int a2) { HIT("y"); sprintf(a0, a1, a2); }\n')
        self.assertEqual(fwd['sprintf__as_i32i32i32i32_i32'], ('sprintf', 3))
        ll = ('  %1 = call i32 @sprintf__as_i32i32i32i32_i32(ptr noundef @b, ptr noundef @f, i32 noundef %2, i32 1)\n'
              '  call void (ptr, ptr, ...) @sprintf__as_i32i32i32_void(ptr noundef @b, ptr noundef @f, i32 1, i32 2)\n')
        self.assertEqual(adapter_scan.scan([('replay.ee.ll', ll)], fwd),
                         [('replay.ee.ll', 1, 'sprintf__as_i32i32i32i32_i32', 4, 3)])

    def test_block_declaration_is_not_a_call(self):
        src = 'void f(PLW *wk) {\n    extern s32 g();\n    g();\n}\n'
        out, sites = live_args.rewrite(src, {'g'})
        self.assertEqual(out, src.replace('    g();\n}', '    g(wk);\n}'))

    def test_shim_bodies_with_arguments_take_the_live_argument(self):
        # P158: CpSnd_stream_play(arg0) calls sdStreamStartN() with arg0 still in $a0; the shim reads it
        self.assertIn('sdStreamStartN', live_args.names_in(live_args.shim_texts()))
        out, _ = live_args.rewrite('void CpSnd_stream_play(s32 arg0) {\n    sdStreamStartN();\n}\n', {'sdStreamStartN'})
        self.assertIn('sdStreamStartN(arg0);', out)

    def test_game_hole_bodies_take_the_live_argument(self):
        # P157: CS_PauseMove07(arg0) calls the asm-bodied CS_PauseMove072() with arg0 still in $a0
        self.assertIn('CS_PauseMove072', live_args.names_in(live_args.game_hole_texts()))
        src = 'void CS_PauseMove072(void);\nvoid CS_PauseMove07(void *arg0) {\n    CS_PauseMove072();\n}\n'
        out, _ = live_args.rewrite(src, {'CS_PauseMove072'})
        self.assertIn('CS_PauseMove072(arg0);', out)
        self.assertIn('void CS_PauseMove072();', out)

    def test_forwarder_passes_its_live_argument(self):
        # P157: ef_piyo_ers(void) { Push_work(); } frees the work in $a0; natively Push_work got 0
        src = 'void ef_piyo_ers(void);\nvoid ef_piyo_ers(void) {\n    Push_work();\n}\n'
        self.assertEqual(live_args.forwarder_names([src], {'Push_work'}), {'Push_work', 'ef_piyo_ers'})
        out = live_args.pass_forwarded(src, {'Push_work'})
        self.assertIn('void ef_piyo_ers(port_a0) s32 port_a0;', out)
        self.assertIn('Push_work(port_a0);', out)
        self.assertIn('void ef_piyo_ers();', out)
        # not when another call comes first ($a0 is gone) or the callee takes nothing
        self.assertEqual(live_args.forwarder_names(['void f(void) {\n    g(1);\n    Push_work();\n}\n'], {'Push_work', 'g'}),
                         {'Push_work', 'g'})
        self.assertEqual(live_args.forwarder_names(['void f(void) {\n    h();\n}\n'], {'g'}), {'g'})

    def test_forwarded_callee_prototype_takes_the_argument(self):
        # TD-103: flmatmul33 declares `extern void mflRelease(void);` and forwards the caller's $a0 to it
        src = 'extern void mflRelease(void);\nvoid f(void) {\n    mflRelease();\n}\n'
        out = live_args.pass_forwarded(src, {'mflRelease'})
        self.assertIn('extern void mflRelease();', out)
        self.assertIn('mflRelease(port_a0);', out)

    def test_forwarder_passes_as_many_registers_as_the_callee_reads(self):
        # P185: cmd_6321463214p_check(void) forwards wk and the command buffer ($a0, $a1); with $a0 only the
        # buffer was 0 and command_check wrote address 5. A float parameter ($f12) is not forwarded.
        callee = 's32 cmd_632163214p_check(void *a0, void *a1) {\n    return 0;\n}\n'
        fwd = 's32 cmd_6321463214p_check(void) {\n    return cmd_632163214p_check();\n}\n'
        names = live_args.forwarder_names([callee, fwd], live_args.names_in([callee]))
        out = live_args.pass_forwarded(fwd, names)
        self.assertIn('cmd_6321463214p_check(port_a0, port_a1) s32 port_a0; s32 port_a1;', out)
        self.assertIn('return cmd_632163214p_check(port_a0, port_a1);', out)
        self.assertEqual(live_args.int_arity('PLW *wk, f32 x, s32 y'), 1)
        self.assertEqual(live_args.int_arity('s32 a, s32 b, s32 c, s32 d, s32 e'), 4)

    def test_return_of_a_call_is_not_a_block_prototype(self):
        src = 's32 g(s32 a, s32 b);\ns32 f(s32 x) {\n    extern s32 g(s32, s32);\n    if (x)\n        return g(x, 4);\n    return 0;\n}\n'
        self.assertEqual(live_args.drop_block_protos(src, set()), src.replace('    extern s32 g(s32, s32);\n', '\n'))

    def test_data_named_like_a_libc_function_gets_its_address_name(self):
        out = wasm_fix.rename_libc_clashes('extern s8 signal;\nextern u8 signal2;\nvoid f(void) { signal = 0; }\n')
        self.assertEqual(out, 'extern s8 signal __asm__("D_003F27D8");\nextern u8 signal2;\nvoid f(void) { signal = 0; }\n')

    def test_stale_redeclaration_fix_stops(self):
        with self.assertRaises(SystemExit):
            wasm_fix.fix_redecl('key', 'int x;\n')


class Link(unittest.TestCase):
    def test_parse(self):
        log = ('wasm-ld: warning: function signature mismatch: f\n'
               '>>> defined as (i32, f32) -> void in a.o\n>>> defined as () -> i32 in lib.a(b.o)\n')
        self.assertEqual(wasm_link.parse_mismatches(log),
                         [('f', [((('i32', 'f32'), 'void'), 'a.o'), (((), 'i32'), 'lib.a(b.o)')])])

    def test_adapter_matches_arguments_by_register_file(self):
        decl, body = wasm_link.adapter('f', 'g', (('f32', 'i32', 'i32'), 'void'), (('i32', 'f32'), 'i32'))
        self.assertEqual(decl, 'void f(float, int, int);')
        self.assertEqual(body, 'int g(int a0, float a1) { f(a1, a0, 0); return 0; }')

    def test_adapter_drops_extra_arguments(self):
        _, body = wasm_link.adapter('f', 'g', ((), 'i32'), (('i32',), 'void'))
        self.assertEqual(body, 'void g(int a0) { f(); }')


class GameTus(unittest.TestCase):
    def test_library_classed_tus_are_left_out_unless_listed(self):
        self.assertEqual(game_tus.game_tus(['pl00', 'sjmem', 'flcreatetexturefrommemory', 'lobby']),
                         ['flcreatetexturefrommemory', 'pl00'])


class LiveArgsHeader(unittest.TestCase):
    def test_names_come_from_the_tracked_header(self):   # P217: not from port/build, which a fresh checkout lacks
        self.assertNotIn('build', pathlib.Path(live_args.PLW_H).resolve().relative_to(
            pathlib.Path(live_args.__file__).resolve().parents[2]).parts)
        self.assertIn('at_shl_ck', live_args.header_functions())


class HoleReport(unittest.TestCase):
    def test_every_kind(self):
        sources = {'game': 'INCLUDE_ASM("a/game", g_asm);\nstatic asm void g_body(void) {\n}\nvoid g_lost(void) {\n}\n',
                   'lib': 'INCLUDE_ASM("a/lib", l_asm);\nvoid l_c(void) {\n}\n'}
        ranges = hole_report.text_ranges('  - [0x0, bin, elf_header]\n    start: 0x80\n    vram: 0x100000\n'
                                         '      - [0x80, c, game]  # 4 funcs\n      - [0xB0, c, lib]\n'
                                         '      - [0xC0, data, game]\n')
        self.assertEqual(ranges, [(0x100000, 0x100030, 'game'), (0x100030, 0x100040, 'lib')])
        addresses = {'g_body': 0x100010, 'g_lost': 0x100020, 'l_c': 0x100030, 'nowhere': 0x200000}
        rows = hole_report.classify(['g_asm', 'g_body', 'g_lost', 'l_asm', 'l_c', 'nowhere'], sources, {'game'},
                                    ranges, addresses)
        self.assertEqual([(n, k) for n, k, _ in rows],
                         [('g_asm', 'asm'), ('g_body', 'asm'), ('g_lost', 'ERROR'), ('l_asm', 'asm-lib'),
                          ('l_c', 'lib-c'), ('nowhere', 'ERROR')])


class Signatures(unittest.TestCase):
    def test_only_direct_calls_and_definitions_clash(self):
        with tempfile.TemporaryDirectory() as d:
            found = {}
            for name, src in (('def', 'int f(int a) { return a; }\nint g(int a) { return a; }\n'),
                              ('use', 'void f(); void g(); void (*p)();\nvoid h(void) { p = g; f(1, 2); }\n')):
                path = pathlib.Path(d) / (name + '.c')
                path.write_text(src)
                obj = path.with_suffix('.o')
                subprocess.run(['emcc', '-std=gnu89', '-w', '-O1', '-c', str(path), '-o', str(obj)], check=True,
                               stdin=subprocess.DEVNULL)
                found[name] = wasm_sig.functions(obj.read_bytes())
        self.assertEqual(wasm_sig.clashes(found),
                         [('f', (('i32',), 'i32'), (('i32', 'i32'), 'void'), 'use')])


class ModeSweep(unittest.TestCase):
    def test_every_mode_has_a_pad_and_unknown_modes_fail(self):
        tools = pathlib.Path(__file__).resolve().parent
        script = tools / 'mode_sweep.sh'
        modes = [m for flag in ('--list', '--list-extra')   # with a baseline, without one (P163)
                 for m in subprocess.run([script, flag], capture_output=True, text=True, check=True).stdout.split()]
        pads = sorted(p.stem for p in (tools.parent / 'tests' / 'pads' / 'modes').glob('*.pad'))
        self.assertEqual(sorted(modes), pads)
        with tempfile.TemporaryDirectory() as out:
            bad = subprocess.run([script, 'no_such_mode'], capture_output=True, text=True, env={**os.environ, 'OUT': out})
        self.assertEqual(bad.returncode, 2)


if __name__ == '__main__':
    unittest.main()
