#!/usr/bin/env python3
"""Tests for port/tools/release_check.py on made-up disc data (no disc needed)."""
import contextlib
import io
import os
import pathlib
import random
import struct
import sys
import tarfile
import tempfile
import unittest
import unittest.mock
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import release_check as rc

RNG = random.Random(218)
BLOCK, ENTRY, NOISE = (RNG.randbytes(n) for n in (8192, 4096, 3000))


def packed(data):
    """data as a Meltw stream: literal words, then the end token (tools/melt.py)."""
    words = [data[i:i + 2] for i in range(0, len(data), 2)]
    out = b''
    for i in range(0, len(words), 16):
        chunk = words[i:i + 16]
        if len(chunk) < 16:
            return out + struct.pack('<H', 0x8000 >> len(chunk)) + b''.join(chunk) + bytes(4)
        out += bytes(2) + b''.join(chunk)
    return out + struct.pack('<H', 0x8000) + bytes(4)


def pbp(**sections):
    body, at = b'', [40]
    for n in rc.PBP:
        body += sections.get(n.replace('.', '_'), b'')
        at.append(40 + len(body))
    return b'\0PBP' + bytes(4) + struct.pack('<8I', *at[:8]) + body


class ReleaseCheck(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = pathlib.Path(tmp.name)
        patch = unittest.mock.patch.multiple(rc, ELF_LOADED=0x80 + len(BLOCK), CODE_RUN=0)   # a small ELF, all data
        patch.start()
        self.addCleanup(patch.stop)
        self.secret = RNG.randbytes(2000)
        entry2 = packed(self.secret)
        afs = b'AFS\0' + struct.pack('<5I', 2, 64, len(ENTRY), 64 + len(ENTRY), len(entry2)) + bytes(40) + ENTRY + entry2
        (self.dir / 'disc/PS2').mkdir(parents=True)
        (self.dir / 'disc/PS2/AFS02.AFS').write_bytes(afs)
        names = b'\0first_function_name\0second_function_name\0'
        (self.dir / 'disc/SLUS_202.46').write_bytes(bytes(0x80) + BLOCK + names)
        (self.dir / 'anchors').write_text('# x\n' + '\n'.join(rc.anchor_lines(BLOCK)) + '\n')

    def check(self, data, *args, name='game'):
        path = self.dir / name
        path.write_bytes(data)
        with contextlib.redirect_stdout(io.StringIO()) as o, contextlib.redirect_stderr(o):
            code = rc.main([str(path), '--disc', str(self.dir / 'disc'), '--anchors', str(self.dir / 'anchors'), *args])
        return code, o.getvalue()

    def test_clean_file(self):
        self.assertEqual(self.check(NOISE + bytes(5000))[0], 0)
        self.assertEqual(self.check(NOISE, '--no-disc')[0], 0)

    def test_elf_run_length_and_threshold(self):
        game = NOISE + BLOCK[101:141] + NOISE[::-1]
        code, said = self.check(game)
        self.assertEqual(code, 1)
        self.assertIn('    40  game+0xBB8  = ELF 0x100065', said)
        self.assertEqual(self.check(game, '--min', '41')[0], 0)
        self.assertEqual(self.check(game, '--no-disc')[0], 0)   # too short for the part without the disc

    def test_every_run_of_the_shortest_length_is_found(self):
        for at in range(24):
            self.assertEqual(self.check(NOISE[:at + 1] + BLOCK[7:31] + NOISE)[0], 1, at)

    def test_data_block_without_the_disc(self):
        code, said = self.check(NOISE + BLOCK, '--no-disc')
        self.assertEqual(code, 1)
        self.assertIn("4 pieces of the ELF's data block, first at 0xBB8", said)

    def test_afs_raw_and_unpacked(self):
        code, said = self.check(NOISE + ENTRY[500:600])
        self.assertEqual(code, 1)
        self.assertIn('PS2/AFS02.AFS #0+0x1F4', said)
        code, said = self.check(NOISE + self.secret[40:140])
        self.assertEqual(code, 1)
        self.assertIn('PS2/AFS02.AFS #1 unpacked+0x28', said)

    def test_symbol_names_are_counted_not_findings(self):
        code, said = self.check(NOISE + b'first_function_name\0second_function_name\0')
        self.assertEqual(code, 0)
        self.assertIn('function and data names: 1 runs', said)

    def test_short_code_runs_are_counted_not_findings(self):
        with unittest.mock.patch.object(rc, 'CODE_RUN', 96):
            code, said = self.check(NOISE + BLOCK[4:99])
            self.assertEqual(code, 0)
            self.assertIn("short runs in the disc's code: 1, longest 95", said)
            self.assertEqual(self.check(NOISE + BLOCK[4:100])[0], 1)

    def test_runs_that_only_count(self):
        for code, step in (('B', 1), ('H', 1), ('I', 8)):
            table = struct.pack('<20' + code, *range(3, 3 + 20 * step, step))
            self.assertTrue(rc.is_counting(bytes(9) + table), code)
        self.assertFalse(rc.is_counting(BLOCK[:40]))
        self.assertFalse(rc.is_counting(struct.pack('<8I', 1, 2, 3, 4, 6, 7, 8, 9)))

    def test_allow_list_accepts_a_place_not_more(self):
        allow = self.dir / 'allow'
        allow.write_text('# reviewed\nELF 100000 100040 a table\n')
        self.assertEqual(self.check(NOISE + BLOCK[:64], '--allow', str(allow))[0], 0)
        self.assertEqual(self.check(NOISE + BLOCK[:80], '--allow', str(allow))[0], 1)

    def test_suggest_writes_lines_the_allow_list_accepts(self):
        sug = self.dir / 'suggest'
        for run in (BLOCK[:64], self.secret[40:140]):   # an ELF place and an unpacked part (a name with spaces)
            sug.unlink(missing_ok=True)
            self.assertEqual(self.check(NOISE + run, '--suggest', str(sug))[0], 1)
            lines = sug.read_text().splitlines()
            self.assertEqual(len(lines), 1, lines)
            self.assertEqual(self.check(NOISE + run, '--allow', str(sug))[0], 0, lines)
        self.assertTrue(lines[0].startswith('PS2/AFS02.AFS%20#1%20unpacked '), lines)

    def test_tracked_allow_list(self):
        places = rc.load_allowed(rc.ALLOW)
        self.assertGreater(len(places), 20)
        for name, start, end in places:   # tables, never a whole file or the data block
            self.assertTrue(0 < end - start <= 1024, (name, hex(start), hex(end)))

    def test_packages_are_opened(self):
        tar, outer = io.BytesIO(), io.BytesIO()
        with tarfile.open(fileobj=tar, mode='w:gz') as t:
            info = tarfile.TarInfo('app/bin/game')
            info.size = len(BLOCK)
            t.addfile(info, io.BytesIO(BLOCK))
        with zipfile.ZipFile(outer, 'w', zipfile.ZIP_DEFLATED) as z:
            z.writestr('inner.tar.gz', tar.getvalue())
        for args in ((), ('--no-disc',)):
            code, said = self.check(outer.getvalue(), *args, name='pack.zip')
            self.assertEqual(code, 1)
            self.assertIn('pack.zip/inner.tar/app/bin/game', said)

    def test_disc_file_names_and_pbp_sections(self):
        for name in ('SLUS_202.46', 'afs01.afs', 'PADMAN.IRX', 'my game.iso', 'relocs.elf'):
            self.assertEqual(self.check(NOISE, '--no-disc', name=name)[0], 1, name)
        self.assertEqual(self.check(pbp(DATA_PSP=NOISE), '--no-disc', name='EBOOT.PBP')[0], 0)
        code, said = self.check(pbp(DATA_PSP=NOISE, DATA_PSAR=b'x' * 99), '--no-disc', name='EBOOT.PBP')
        self.assertEqual(code, 1)
        self.assertIn('EBOOT.PBP/DATA.PSAR: a PBP section for disc data (99 bytes)', said)

    def test_cannot_tell_is_not_a_pass(self):
        self.assertEqual(self.check(NOISE, name='CvS2.dmg')[0], 2)
        self.assertEqual(self.check(b'PK\3\4 broken', name='x.zip')[0], 2)
        self.assertEqual(self.check(NOISE, '--disc', str(self.dir / 'none'))[0], 2)

    def test_tracked_anchors_are_hashes(self):
        self.assertGreater(len(rc.load_anchors()), 100)


if __name__ == '__main__':
    unittest.main()
