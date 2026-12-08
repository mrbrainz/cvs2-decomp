"""Offline regression fixtures for comparison, data stripping and ELF alignment."""
import ast
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

from match_normalize import (norm, compare_instructions, reconcile_large_relocations, annotate_branches,
                             s_branch_offsets, objdump_branch_offsets)

ROOT = Path(__file__).resolve().parent.parent


class Normalization(unittest.TestCase):
    def test_paired_large_relocation_and_rejections(self):
        asm = [' /* x */ lui $v0, %hi(work + 0x175c0)',
               ' /* x */ addiu $v0, $v0, %lo(work + 0x175c0)']
        obj = [' 0: lui v0,0x1', ' 0: R_MIPS_HI16 work',
               ' 4: addiu v0,v0,30144', ' 4: R_MIPS_LO16 work']
        target = ['lui v0', 'addiu v0,v0,95680']
        candidate = ['lui v0', 'addiu v0,v0,30144']
        self.assertEqual(reconcile_large_relocations(asm, obj, target, candidate), candidate)
        for bad in ([' 0: lui v0,0x2', *obj[1:]],
                    [*obj[:3], ' 4: R_MIPS_LO16 other'],
                    obj[:1] + obj[2:]):
            self.assertEqual(reconcile_large_relocations(asm, bad, target, candidate), target)
        self.assertEqual(reconcile_large_relocations(asm, obj, target, ['lui v0', 'addiu v1,v0,30144']), target)

    def test_signed_low_half_addend_below_0x10000(self):
        """R219: %lo(mem + 0xBB68) is lui 0x1 + addiu -17560 in the object (is_356080/init_univmem)."""
        asm = [' /* x */ lui $v1, %hi(mem + 0xBB68)',
               ' /* x */ addiu $a0, $v1, %lo(mem + 0xBB68)']
        obj = [' 0: lui v1,0x1', ' 0: R_MIPS_HI16 mem',
               ' 4: addiu a0,v1,-17560', ' 4: R_MIPS_LO16 mem']
        target = ['lui v1', 'addiu a0,v1,47976']
        candidate = ['lui v1', 'addiu a0,v1,-17560']
        self.assertEqual(reconcile_large_relocations(asm, obj, target, candidate), candidate)
        self.assertEqual(reconcile_large_relocations(asm, [' 0: lui v1,0x0', *obj[1:]], target, candidate), target)
        self.assertEqual(reconcile_large_relocations(asm, obj, target, ['lui v1', 'addiu a1,v1,-17560']), target)
        small = [' /* x */ lui $v1, %hi(mem + 0x10)', ' /* x */ addiu $a0, $v1, %lo(mem + 0x10)']
        self.assertEqual(reconcile_large_relocations(small, obj, ['lui v1', 'addiu a0,v1,16'], candidate),
                         ['lui v1', 'addiu a0,v1,16'])

    def test_intra_function_branch_offsets_are_compared(self):
        """R223: switch cases 0/2 that fall through (+5) instead of break (+0x24) must not score MATCH."""
        asm = ['glabel f',
               '    /* 0 00100000 02006324 */  addiu      $v1, $zero, 0x2',
               '    /* 4 00100004 24008310 */  beq        $a0, $v1, .L00100098',
               '    /* 8 00100008 00000000 */  nop',
               '    /* C 0010000C 0C000010 */  b          ext_fn',
               '    /* 10 00100010 00000000 */  nop',
               '    /* 14 00100014 00000000 */  nop',
               '.L00100098:', '    /* 98 00100098 0800E003 */  jr         $ra']
        def obj(off):
            return ('00000000 <f>:\n'
                    '   0:\taddiu\tv1,zero,2\n'
                    f'   4:\tbeq\ta0,v1,{off:x} <f+0x{off:x}>\n'
                    '   8:\tnop\n'
                    '   c:\tbeq\tzero,zero,0 <ext_fn>\n'
                    '  10:\tnop\n  14:\tnop\n  98:\tjr\tra\n')
        self.assertEqual(s_branch_offsets(asm), [None, 37, None, None, None, None, None])
        self.assertEqual(objdump_branch_offsets(obj(0x98)), [None, 37, None, None, None, None, None])
        self.assertEqual(objdump_branch_offsets(obj(0x18))[1], 5)
        a = annotate_branches(['addiu v1,zero,2', 'beq a0,v1', 'nop', 'b ', 'nop', 'nop', 'jr ra'], s_branch_offsets(asm))
        good = annotate_branches(['addiu v1,zero,2', 'beq a0,v1', 'nop', 'b ', 'nop', 'nop', 'jr ra'], objdump_branch_offsets(obj(0x98)))
        bad = annotate_branches(['addiu v1,zero,2', 'beq a0,v1', 'nop', 'b ', 'nop', 'nop', 'jr ra'], objdump_branch_offsets(obj(0x18)))
        self.assertEqual(compare_instructions(a, good, 'tu'), [])
        self.assertNotEqual(compare_instructions(a, bad, 'tu'), [])
        self.assertEqual(annotate_branches(['x'], [1, 2]), ['x'])  # misaligned: unchanged

    def test_aliases_and_equivalent_encodings(self):
        pairs = [
            (('sll', '$zero, $zero, 0'), ('nop', '')),
            (('beq', '$zero, $zero, .L123'), ('b', '.L456')),
            (('bne', '$a0, $zero, .L123'), ('bnez', '$a0, .L456')),
            (('beq', '$v1, $zero, .L123'), ('beqz', '$v1, .L456')),
            (('mult', '$zero, $a0, $a1'), ('mult', '$a0, $a1')),
            (('divu', '$zero, $v0, $a2'), ('divu', '$v0, $a2')),
            (('dli', '$a0, 32'), ('ori', '$a0, $zero, 0x20')),
            (('not', '$a2,$a2'), ('nor', '$a2,$a2,$zero')),
            (('sq', '$fp, 0x80($sp)'), ('sq', '$s8, 0x80($sp)')),
            (('paddub', '$fp, $a0, $zero'), ('paddub', '$s8, $a0, $zero')),
        ]
        for left, right in pairs:
            with self.subTest(left=left):
                self.assertEqual(norm(*left), norm(*right))

    def test_relocations_and_splat_expressions(self):
        cases = [
            ('lw', '$v0, %lo(table + 0x8)($v1)', 'lw v0,8(v1)'),
            ('lw', '$v0, %gp_rel(table)($gp)', 'lw v0,0(gp)'),
            ('lw', '$v0, %gp_rel(table + 12)($gp)', 'lw v0,12(gp)'),
            ('lui', '$v0, %hi(table)', 'lui v0'),
            ('ori', '$a0,$a0,(0x12345678 & 0xFFFF)', 'ori a0,a0,22136'),
            ('lui', '$a0,(0x12345678 >> 16)', 'lui a0'),
            ('addiu', '$sp, $sp, -0x10', 'addiu sp,sp,-16'),
        ]
        for mnemonic, operands, expected in cases:
            with self.subTest(operands=operands):
                self.assertEqual(norm(mnemonic, operands), expected)

    def test_only_destinations_are_ignored(self):
        self.assertEqual(norm('jal', 'one'), norm('jal', 'two'))
        self.assertNotEqual(norm('bne', 'a0,a1,label'), norm('bne', 'a0,a2,label'))
        self.assertNotEqual(norm('lw', 'v0,4(a0)'), norm('lw', 'v0,8(a0)'))
        self.assertNotEqual(norm('lbu', 'v0,4(a0)'), norm('lb', 'v0,4(a0)'))
        self.assertNotEqual(norm('paddub', 'v0,a0,zero'), norm('paddub', 'v1,a0,zero'))
        self.assertNotEqual(norm('jr', 'ra'), norm('jr', 'a0'))
        self.assertNotEqual(norm('not', 'a2,a2'), norm('nor', 'a2,a2,a1'))

    def test_padding_and_internal_nops(self):
        left = ['jr ra', 'nop ', 'nop ']
        right = ['jr ra', 'nop ']
        self.assertEqual(compare_instructions(left, right, 'tu'), [])
        self.assertEqual(len(left), 3)  # comparison does not mutate caller data
        self.assertTrue(compare_instructions(['nop ', 'jr ra'], ['jr ra'], 'tu'))

    def test_empty_disassembly_never_matches(self):
        for left, right in (([], []), ([], ['jr ra']), (['jr ra'], [])):
            with self.subTest(left=left, right=right):
                with self.assertRaisesRegex(ValueError, 'empty disassembly'):
                    compare_instructions(left, right, 'tu')

    def test_diff_format_and_count(self):
        self.assertEqual(compare_instructions(['lw v0,0(a0)'], ['lw v1,0(a0)'], 'tu'),
                         ['--- target', '+++ tu', '@@ -1 +1 @@',
                          '-lw v0,0(a0)', '+lw v1,0(a0)'])

    def test_both_scorers_import_same_rules(self):
        for filename in ('cmpfn.py', 'tucmp.py'):
            tree = ast.parse((ROOT / 'tools' / filename).read_text())
            imports = [n for n in ast.walk(tree) if isinstance(n, ast.ImportFrom)
                       and n.module == 'match_normalize']
            self.assertEqual(len(imports), 1)
            self.assertIn('norm', [a.name for a in imports[0].names])
            self.assertIn('compare_instructions', [a.name for a in imports[0].names])
            self.assertFalse(any(isinstance(n, ast.Call) and isinstance(n.func, ast.Name)
                                 and n.func.id == 'exec' for n in ast.walk(tree)))


class StripData(unittest.TestCase):
    # the tool reads original addresses from config/symbol_addrs.txt of the folder it runs in
    SYMBOLS = 'gone = 0x00300100; // size:0x4\nsecond = 0x00300114; // size:0x4\n'

    def run_tool(self, root, text, section='data', names='gone\n', symbols=SYMBOLS):
        asm = root / ('sample.' + section + '.s')
        asm.write_text(text)
        config = root / 'c_data.txt'
        config.write_text(names)
        (root / 'config').mkdir(exist_ok=True)
        (root / 'config/symbol_addrs.txt').write_text(symbols)
        result = subprocess.run([sys.executable, str(ROOT / 'tools/strip_c_data.py'),
                                 str(config), str(root)], cwd=root, capture_output=True, text=True)
        return result, asm

    def test_sections_padding_multiple_blocks_and_idempotence(self):
        for section, flags in (('data', '"wa"'), ('rodata', '"a"'), ('sdata', '"wa"')):
            with self.subTest(section=section), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                text = ('.align 4\nnonmatching keep\ndlabel keep\n.word 9\nenddlabel keep\n'
                        'nonmatching gone\ndlabel gone\n.word 1\nenddlabel gone\n'
                        '.word 0 # explicit padding\n.align 4\n'
                        'nonmatching second\ndlabel second\n.word 2\nenddlabel second\n'
                        '.align 3\n.word 7\n')
                result, asm = self.run_tool(root, text, section, '# comment\ngone\nsecond # C-owned\n')
                self.assertEqual(result.returncode, 0, result.stderr)
                expected = ('.align 4\nnonmatching keep\ndlabel keep\n.word 9\nenddlabel keep\n'
                            f'.section .{section}.after_gone, {flags}\n.Lafter_gone:\n'
                            '.word 0 # explicit padding\n'
                            # gone ended at 0x300104: not 16-aligned, so the padding is computed from that address
                            f'.space (-((. - .Lafter_gone) + {0x300104})) & 15\n'
                            f'.section .{section}.after_second, {flags}\n.Lafter_second:\n'
                            '.align 3\n.word 7\n')  # second ended at 0x300118: 8-aligned, the directive pads the same
                self.assertEqual(asm.read_text(), expected)
                result, asm = self.run_tool(root, expected, section, 'gone\nsecond\n')
                self.assertEqual(result.returncode, 0, result.stderr)
                self.assertEqual(asm.read_text(), expected)

    def test_unaligned_cut_uses_unaligned_directives(self):
        with tempfile.TemporaryDirectory() as tmp:
            text = 'nonmatching gone\nenddlabel gone\n.word 1\n.half 2\n.byte 3\n'
            result, asm = self.run_tool(Path(tmp), text, symbols='gone = 0x00300100; // size:0x3\n')
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(asm.read_text(), '.section .data.after_gone, "wa"\n.Lafter_gone:\n.4byte 1\n.2byte 2\n.byte 3\n')

    def test_symbol_without_address_leaves_file_unchanged(self):
        with tempfile.TemporaryDirectory() as tmp:
            text = 'nonmatching gone\n.word 1\nenddlabel gone\n'
            result, asm = self.run_tool(Path(tmp), text, symbols='')
            self.assertIn('no original address and size', result.stderr)
            self.assertEqual(asm.read_text(), text)

    def test_unselected_file_unchanged(self):
        with tempfile.TemporaryDirectory() as tmp:
            text = '.align 4\nnonmatching keep\n.word 1\nenddlabel keep\n'
            result, asm = self.run_tool(Path(tmp), text)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(asm.read_text(), text)

    def test_bad_block_and_unsupported_section_leave_file_unchanged(self):
        for section, text, error in (
            ('data', 'nonmatching gone\n.word 1\n', 'no \'enddlabel'),
            ('bss', 'nonmatching gone\nenddlabel gone\n', 'not supported'),
        ):
            with self.subTest(section=section), tempfile.TemporaryDirectory() as tmp:
                result, asm = self.run_tool(Path(tmp), text, section)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn(error, result.stderr)
                self.assertEqual(asm.read_text(), text)


def alignment_fixture():
    """Synthetic ELF32 sections/symbols; contains no disc-derived bytes."""
    names = b'\0.text\0.data\0.symtab\0.strtab\0.shstrtab\0'
    symbols = b'\0aligned\0half_aligned\0unknown\0func_00123458\0data_fn\0late\0'
    sections = [(0, 0, b'', 0, 0)]
    sections += [(names.index(b'.text'), 1, b'\0' * 16, 0, 16)] * 4
    sections += [(names.index(b'.data'), 1, b'\0' * 16, 0, 32)]
    records = bytearray(b'\0' * 16)
    for name, section, value in [('aligned', 1, 0), ('half_aligned', 2, 0),
                                 ('unknown', 3, 0), ('func_00123458', 4, 0),
                                 ('data_fn', 5, 0), ('late', 2, 4)]:
        records.extend(struct.pack('<IIIBBH', symbols.index(name.encode()), value, 4, 0x12, 0, section))
    sections += [(names.index(b'.symtab'), 2, records, 7, 4),
                 (names.index(b'.strtab'), 3, symbols, 0, 1),
                 (names.index(b'.shstrtab'), 3, names, 0, 1)]
    data = bytearray(52)
    data[:7] = b'\x7fELF\x01\x01\x01'
    headers = []
    for name, kind, payload, link, align in sections:
        offset = len(data)
        data.extend(payload)
        headers.append((name, kind, 0, 0, offset, len(payload), link, 0, align, 16 if kind == 2 else 0))
    shoff = len(data)
    struct.pack_into('<I', data, 0x20, shoff)
    struct.pack_into('<HH', data, 0x30, len(sections), 8)
    for header in headers:
        data.extend(struct.pack('<10I', *header))
    return bytes(data), shoff


class FixAlign(unittest.TestCase):
    def test_only_known_zero_offset_text_functions_change(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            obj, symbols = root / 'fixture.o', root / 'symbols.txt'
            before, shoff = alignment_fixture()
            obj.write_bytes(before)
            symbols.write_text('aligned = 0x00120000; // type:func\n'
                               'half_aligned = 0x00120008; // type:func\n'
                               'late = 0x00120000; // type:func\n'
                               'data_fn = 0x00120008; // type:func\n')
            args = [sys.executable, str(ROOT / 'tools/fix_align.py'), str(obj), str(symbols)]
            subprocess.run(args, check=True, capture_output=True, text=True)
            expected = bytearray(before)
            for section in (2, 4):  # symbol-map and func_ADDRESS fallback
                struct.pack_into('<I', expected, shoff + section * 40 + 32, 8)
            self.assertEqual(obj.read_bytes(), expected)
            subprocess.run(args, check=True, capture_output=True, text=True)
            self.assertEqual(obj.read_bytes(), expected)


if __name__ == '__main__':
    unittest.main()
