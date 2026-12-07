#!/usr/bin/env python3
"""Unit tests for port/psp/tools/psp_build.py."""
import pathlib
import struct
import sys
import tempfile
import unittest

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import psp_build  # noqa: E402


class TestPspBuild(unittest.TestCase):
    def test_narrow_variadic_prototypes_only(self):
        src = 's32 P(s64, s8, const char *, ...);\nvoid q(s64, s32);\nvoid r(u64 *, ...);\n'
        self.assertEqual(psp_build.narrow_variadic(src),
                         's32 P(s32, s8, const char *, ...);\nvoid q(s64, s32);\nvoid r(u64 *, ...);\n')

    def test_emit_bss_guest_image_s_no_disc_bytes(self):
        with tempfile.TemporaryDirectory() as d:
            s_path = pathlib.Path(d) / 'guest_image.s'
            syms = {
                'Sys': (0x37C780, False, 0x204),
                'Psw': (0x37CA00, False, 0x50),
            }
            psp_build.emit_bss_guest_image_s(s_path, syms, {'Sys', 'Psw'}, 0x1000, lo=0x37C780)
            txt = s_path.read_text()
            self.assertIn('.section\t.bss.port_guest_image,"aw",@nobits', txt)
            self.assertIn('.space\t4096', txt)
            self.assertNotIn('.incbin', txt)
            self.assertIn('.set\tSys, port_guest_image+0', txt)
            self.assertIn('.set\tPsw, port_guest_image+640', txt)

    def test_compute_data_relocs_filters_non_data_and_not_pointers(self):
        lo, hi = 0x37C780, 0x37C800
        blob = bytearray(hi - lo)
        # +0x00: valid pointer to exact data symbol target
        struct.pack_into('<I', blob, 0x00, 0x37C7A0)
        # +0x04: in calls -> excluded
        struct.pack_into('<I', blob, 0x04, 0x37C7A0)
        # +0x08: in moved -> excluded
        struct.pack_into('<I', blob, 0x08, 0x37C7A0)
        # +0x0C: below lo -> excluded
        struct.pack_into('<I', blob, 0x0C, 0x100000)
        # +0x10: above hi -> excluded
        struct.pack_into('<I', blob, 0x10, 0x37C800)
        np_addr = next(iter(psp_build.guest_image.NOT_POINTERS))
        syms = {'target_sym': (0x37C7A0, False, 4)}
        relocated = {lo + 0x00, lo + 0x04, lo + 0x08, lo + 0x0C, lo + 0x10, np_addr}
        calls = {lo + 0x04: 'some_fn'}
        moved = {lo + 0x08: 'some_sym'}
        got = psp_build.compute_data_relocs(bytes(blob), relocated, calls, moved, syms, lo=lo, hi=hi)
        self.assertEqual(got, [0x00])

    def test_compute_data_relocs_rejects_false_positives(self):
        lo, hi = 0x37C780, 0x56B300
        blob = bytearray(0x200000)
        # Non-exact BSS target inside dm08_set_tbl (packed bytes 0x00540003) -> must NOT relocate
        dm08_off = 0x384900 - lo
        struct.pack_into('<I', blob, dm08_off + 0x88, 0x00540003)
        # Exact-match buffer offset inside load_adrs_tbl -> must NOT relocate
        la_off = 0x38A570 - lo
        struct.pack_into('<I', blob, la_off, 0x3D5000)
        # Genuine pointer inside a pointer table to exact data symbol
        pt_off = 0x380000 - lo
        struct.pack_into('<I', blob, pt_off, 0x37C7A0)
        syms = {
            'target_sym': (0x37C7A0, False, 4),
            'ptr_tbl': (0x380000, False, 4),
            'dm08_set_tbl': (0x384900, False, 0x96),
            'load_adrs_tbl': (0x38A570, False, 0x100),
            'anon_625': (0x3D5000, False, 4),
        }
        relocated = {0x384988, 0x38A570, 0x380000}
        got = psp_build.compute_data_relocs(bytes(blob), relocated, {}, {}, syms, lo=lo, hi=hi)
        self.assertEqual(got, [0x380000 - lo])

    def test_parse_ll_sigs_handles_clang23_attrs(self):
        ll = '''
define dso_local range(i32 0, 2) i32 @na_check(ptr nofree noundef captures(none) initializes((0, 4)) %0, float noundef %1) local_unnamed_addr #0 {
  %3 = tail call i32 @hit_range_ck(ptr noundef nonnull %0, ptr noundef nonnull getelementptr inbounds nuw (i8, ptr @player_work, i32 1488)) #13
  tail call void @CpSnd_na_vo_Req(i32 noundef signext 140, i32 noundef signext 8) #14
  %4 = tail call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef 1)
  ret i32 0
}
'''
        defs, calls = psp_build.parse_ll_sigs(ll)
        self.assertEqual(defs['na_check'], (('i32', 'f32'), 'i32'))
        self.assertEqual(calls['hit_range_ck'], {(('i32', 'i32'), 'i32')})
        self.assertEqual(calls['CpSnd_na_vo_Req'], {(('i32', 'i32'), 'void')})
        self.assertNotIn('printf', calls)

    def test_make_adapter(self):
        decl, body = psp_build.make_adapter('foo', 'foo__as_f64_i32', (('f32',), 'void'), (('f64',), 'i32'))
        self.assertEqual(decl, 'void foo(float);')
        self.assertEqual(body, 'int foo__as_f64_i32(double a0) { foo(a0); return 0; }')

    def test_exclude_shims_keeps_required_and_trims_desktop(self):
        for trimmed in ('host_mem', 'host_clay', 'host_iso', 'host_hal', 'host_hal_batch', 'host_fit', 'host_asset', 'host_padscript'):
            self.assertIn(trimmed, psp_build.EXCLUDE_SHIMS)
        for kept in ('host_image', 'host_file', 'host_draw', 'host_render', 'host_tex', 'host_ss'):
            self.assertNotIn(kept, psp_build.EXCLUDE_SHIMS)

    def test_prx_bss_trimmed_when_built(self):
        prx = HERE.parent.parent.parent / 'build' / 'port-psp' / 'cvs2_psp.prx'
        if not prx.exists():
            self.skipTest('build/port-psp/cvs2_psp.prx not built')
        data = prx.read_bytes()
        e_shoff, = struct.unpack_from('<I', data, 32)
        e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<HHH', data, 46)
        shstr_off, = struct.unpack_from('<I', data, e_shoff + e_shstrndx * e_shentsize + 16)
        bss_size = None
        for i in range(e_shnum):
            off = e_shoff + i * e_shentsize
            sh_name, sh_type, _, _, _, sh_size = struct.unpack_from('<6I', data, off)
            end = data.index(b'\0', shstr_off + sh_name)
            name = data[shstr_off + sh_name:end].decode('ascii', 'replace')
            if name == '.bss':
                bss_size = sh_size
                self.assertEqual(sh_type, 8)  # SHT_NOBITS
        self.assertIsNotNone(bss_size)
        # P179 (psp_settings_apply -> psp_gu_2d 512 KB gu2d_list) brings PRX .bss to ~3.09 MB
        # (vs 5.13 MB pre-P14 baseline; 34.5 MB free RAM remains in PPSSPP).
        self.assertLess(bss_size, 3_500_000)

    def test_parse_args_function_sections_flag(self):
        base = ['--out', '/tmp/out', '--clang', '/tmp/clang', '--pspdev', '/tmp/pspdev']
        args_default = psp_build.parse_args(base)
        self.assertFalse(args_default.function_sections)
        args_enabled = psp_build.parse_args([*base, '--function-sections'])
        self.assertTrue(args_enabled.function_sections)


if __name__ == '__main__':
    unittest.main()
