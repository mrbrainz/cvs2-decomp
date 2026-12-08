"""D52 objdiff report: fixture project, totals against match_progress, and the real build and objdiff-cli when present."""
import json
from pathlib import Path
import platform
import shutil
import struct
import subprocess
import tempfile
import unittest

import match_progress
import objdiff_report as r


def elf(path, symbols):
    """ELF32 LE with a symtab of STT_FUNC (name, address, size) and its string table."""
    names, syms = b'\0', b'\0' * 16
    for name, address, size in symbols:
        syms += struct.pack('<IIIBBH', len(names), address, size, 0x12, 0, 1)
        names += name.encode() + b'\0'
    header = bytearray(0x34)
    header[:6] = b'\x7fELF\x01\x01'
    struct.pack_into('<I', header, 0x20, 0x34 + len(syms) + len(names))
    struct.pack_into('<HH', header, 0x2e, 40, 3)
    path.write_bytes(bytes(header) + syms + names + b'\0' * 40
                     + struct.pack('<10I', 0, 2, 0, 0, 0x34, len(syms), 2, 0, 4, 16)
                     + struct.pack('<10I', 0, 3, 0, 0, 0x34 + len(syms), len(names), 0, 0, 1, 0))


def objdiff_cli():
    local = r.ROOT / 'tools/bin/objdiff-cli-macos-arm64'
    if platform.system() == 'Darwin' and platform.machine() == 'arm64' and local.is_file():
        return str(local)
    return shutil.which('objdiff-cli')


class ReportTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for d in ('src', 'build', 'config'):
            (self.root / d).mkdir()
        (self.root / 'config/library_tus.txt').write_text('crt0\nsdk\nfn sce\\w+\n')
        (self.root / 'config/cvs2.yaml').write_text(
            '  - [0x80, c, crt0]\n  - [0x180, c, game]  # 2 funcs\n  - [0x280, c, mixed]  # 2 funcs\n  - [0x380, c, sdk]  # 1 funcs\n')
        for tu, text in dict(crt0='INCLUDE_ASM("asm/nonmatchings/crt0", start);\n', game='void a(void) {}\nvoid b(void) {}\n',
                             mixed='void c(void) {}\nINCLUDE_ASM("asm/nonmatchings/mixed", sceX);\n',
                             sdk='void d(void) {}\n').items():
            (self.root / 'src' / (tu + '.c')).write_text(text)
        elf(self.root / match_progress.ELF, [('start', 0x100000, 8), ('a', 0x100100, 16), ('b', 0x100110, 32),
                                             ('c', 0x100200, 4), ('sceX', 0x100210, 12), ('d', 0x100300, 20)])
        match_progress._cache.clear()
        self.addCleanup(match_progress._cache.clear)

    def test_split_sizes_and_totals(self):
        report = r.generate(self.root)
        self.assertEqual(report['version'], 2)
        units = {u['name']: u for u in report['units']}
        self.assertEqual(list(units), ['crt0', 'game', 'mixed', 'mixed.library', 'sdk'])
        self.assertEqual([u['metadata']['progress_categories'] for u in units.values()],
                         [[], ['game'], ['game'], ['library'], ['library']])
        self.assertEqual([u['metadata']['complete'] for u in units.values()], [False, True, True, False, True])
        self.assertEqual(units['mixed.library']['metadata']['source_path'], 'src/mixed.c')
        self.assertEqual(units['game']['functions'][1], dict(name='b', size='32', fuzzy_match_percent=100.0,
                         metadata=dict(virtual_address=str(0x100110)), address='16'))
        game, library = (c['measures'] for c in report['categories'])
        self.assertEqual((game['total_functions'], game['matched_functions'], game['total_code']), (3, 3, '52'))
        self.assertEqual((library['total_functions'], library['matched_functions'], library['matched_code']), (2, 1, '20'))
        whole = report['measures']
        self.assertEqual((whole['total_functions'], whole['matched_functions'], whole['total_code'], whole['matched_code'],
                          whole['complete_code'], whole['total_units'], whole['complete_units']), (6, 4, '92', '72', '72', 5, 3))

    def test_disagreement_and_missing_build_stop(self):
        report = r.generate(self.root)
        inventory = match_progress.inventory(self.root)
        r.check_totals(report, inventory)
        with self.assertRaisesRegex(ValueError, 'game: report has 3'):
            r.check_totals(report, dict(inventory, game=dict(inventory['game'], matched=2)))
        (self.root / match_progress.ELF).unlink()
        with self.assertRaisesRegex(ValueError, 'run ninja first'):
            r.generate(self.root)

    @unittest.skipUnless(objdiff_cli(), 'no objdiff-cli')
    def test_objdiff_cli_reads_it(self):
        before, after, out = (self.root / n for n in ('before.json', 'after.json', 'changes.json'))
        after.write_text(json.dumps(r.generate(self.root)))
        (self.root / 'src/sdk.c').write_text('INCLUDE_ASM("asm/nonmatchings/sdk", d);\n')
        before.write_text(json.dumps(r.generate(self.root)))
        subprocess.run([objdiff_cli(), 'report', 'changes', '-o', out, before, after], check=True, capture_output=True,
                       stdin=subprocess.DEVNULL)
        changes = json.loads(out.read_text())
        self.assertEqual((changes['from']['matched_functions'], changes['to']['matched_functions']), (3, 4))
        self.assertEqual([u['name'] for u in changes['units']], ['sdk'])

    @unittest.skipUnless((r.ROOT / match_progress.ELF).is_file(), 'no local build')
    def test_real_build(self):
        report = r.generate()  # raises when the totals differ from match_progress
        self.assertEqual(len({u['name'] for u in report['units']}), len(report['units']))


if __name__ == '__main__':
    unittest.main()
