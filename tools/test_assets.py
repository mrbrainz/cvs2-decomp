"""TD-067: asset decoders on synthetic inputs built from each format's documented layout (no disc bytes)."""
import contextlib
import io
import os
import random
import struct
import tempfile
import unittest

import clay
import gen_struct
import melt
import snd
import ss
import tex
import vudis


def words(*ws):
    return struct.pack(f"<{len(ws)}H", *ws)


class ClayVertexColors(unittest.TestCase):
    def test_pvc_pack_checks_parallel_rgba_stream(self):
        rgba = struct.pack("<8f", 255, 128, 96, 255, 187, 150, 150, 255)
        data = bytes(12) + rgba
        model = {"kind": 2, "attrs": {0x800: (2, 0), 0x8000: (2, 12)}}
        self.assertEqual(clay.pvc_pack(data, {"models": [model]}),
                         b"PVC1" + struct.pack("<II", 1, 2) + bytes((255, 128, 96, 255, 187, 150, 150, 255)))
        model["attrs"][0x8000] = (1, 12)
        with self.assertRaisesRegex(ValueError, "count/extent"):
            clay.pvc_pack(data, {"models": [model]})
        model["attrs"][0x8000] = (2, 12)
        with self.assertRaisesRegex(ValueError, "integral"):
            clay.pvc_pack(bytes(12) + struct.pack("<f", 255.5) + rgba[4:], {"models": [model]})


def amo_file(materials, tex_ids):
    """Model file with no models: materials = [(+0x34 has texture, +0x100 AMO texture)], AMO texture k has index tex_ids[k]."""
    chunk = lambda kind, n, data: struct.pack("<3I", kind, n, 12 + len(data)) + data
    mats = b"".join(chunk(0, 1, struct.pack("<13fI200xI", *[0.5] * 13, has, k)) for has, k in materials)
    texs = b"".join(chunk(0, 1, struct.pack("<3I", t, 64, 64)) for t in tex_ids)
    body = chunk(2, len(materials), mats) + chunk(4, len(tex_ids), texs)
    return struct.pack("<4I", 16, 0, 0, 0) + struct.pack("<3I", 6, 2, 12 + len(body)) + body


class ClayMaterialTexture(unittest.TestCase):
    DATA = amo_file([(1, 2), (1, 0), (0, 1)], [4, 9, 6])   # TD-116: +0x100 -> AMO texture -> its index; flag 0 = none

    def test_pmd_binds_texture_at_0x100(self):
        pmd = clay.pmd_pack(clay.parse(self.DATA), [])
        mats = 16 + 3 * 12
        self.assertEqual([struct.unpack_from("<i", pmd, mats + 56 * i + 52)[0] for i in range(3)], [6, 4, -1])

    def test_obj_binds_texture_at_0x100(self):
        with tempfile.TemporaryDirectory() as d:
            with open(f"{d}/m", "wb") as f:
                f.write(self.DATA)
            with contextlib.redirect_stdout(io.StringIO()):
                clay.main(["obj", f"{d}/m", d])
            with open(f"{d}/amom.mtl") as f:
                lines = f.read().split()
        self.assertEqual([x for x in lines if x.endswith(".png") or x.startswith("mat")],
                         ["mat0", "tex6.png", "mat1", "tex4.png", "mat2"])


class ClayMaterialColours(unittest.TestCase):
    """AMO +0x00 ambient, +0x10 diffuse, +0x20 specular (plAMOSetMaterialData 0x138250); PMD stores diffuse first."""
    AMBIENT, DIFFUSE, SPECULAR = (0.5, 0.25, 0.125, 0.0), (1.0, 0.75, 0.5, 1.0), (0.0, 0.25, 1.0, 0.0)
    DATA = amo_file([(0, 0)], []).replace(struct.pack("<13f", *[0.5] * 13),
                                          struct.pack("<13f", *AMBIENT, *DIFFUSE, *SPECULAR, 50.0))

    def test_pmd_vectors(self):
        pmd = clay.pmd_pack(clay.parse(self.DATA), [])
        self.assertEqual(struct.unpack_from("<13f", pmd, 16), self.DIFFUSE + self.AMBIENT + self.SPECULAR + (50.0,))

    def test_obj_kd_is_diffuse(self):
        with tempfile.TemporaryDirectory() as d:
            with open(f"{d}/m", "wb") as f:
                f.write(self.DATA)
            with contextlib.redirect_stdout(io.StringIO()):
                clay.main(["obj", f"{d}/m", d])
            with open(f"{d}/amom.mtl") as f:
                self.assertIn("Kd 1.0000 0.7500 0.5000\n", f.read())


class Melt(unittest.TestCase):
    def test_literal_overlapping_copy_zero_run_and_end(self):
        # flags 0111...: literal 'AB', copy 3 words from 1 back (overlap), 2 zero words, end (n read as 0)
        src = words(0x7000, 0x4241, (3 << 11) | 1, (2 << 11) | 0, 0, 0)
        self.assertEqual(melt.melt(src), b"AB" * 4 + bytes(4))

    def test_reference_before_start_and_limit(self):
        with self.assertRaises(ValueError):
            melt.melt(words(0x8000, (1 << 11) | 1))
        with self.assertRaises(ValueError):
            melt.melt(words(0x8000, (0 << 11) | 0, 1000), limit=100)  # 1000 zero words > limit


class LzExt3(unittest.TestCase):
    def test_literal_then_backreference(self):
        # flag 0b01000000: literal 'x', then b = 0x01: copy (1 & 15) + 2 = 3 bytes from 1 back
        self.assertEqual(ss.lz_ext3(bytes([0x40]) + b"x" + bytes([0x01]), 4), b"xxxx")
        self.assertEqual(ss.lz_ext3(bytes([0x00]) + b"abcdefgh", 5), b"abcde")  # stops at n

    def test_reference_before_output_start(self):
        with self.assertRaises(IndexError):
            ss.lz_ext3(bytes([0x80, 0x00]), 2)


def synthetic_set(chars, frames, pal=bytes(0x200)):
    """Minimal sprite set: header (ct 0x20), char table, chars (raw 4 header bytes + lz data), frame table."""
    ct = 0x20; body = bytearray()
    ctab = 4 * len(chars); offs = []
    for c in chars:
        offs.append(ctab + len(body)); body += c
    ft = ct + ctab + len(body)
    blob = b"".join(struct.pack("<I", o) for o in offs) + bytes(body)
    ftab = 4 * len(frames); foffs = []; fb = bytearray()
    for fr in frames:
        foffs.append(ftab + len(fb)); fb += struct.pack("<h", len(fr)) + b"".join(struct.pack("<hhhh", *p) for p in fr)
    size = ft + ftab + len(fb)
    hdr = struct.pack("<6I", 0, ct, 0, ft, 0, size) + bytes(8)
    return hdr + blob + b"".join(struct.pack("<I", o) for o in foffs) + bytes(fb) + pal


def opaque_palette(n):
    """0x200 palette bytes with n BGR555 words flagged opaque (bit 15)."""
    return b"".join(struct.pack("<H", 0x8000 | 0x1F if i < n else 0x1F) for i in range(256))


class SsPlausible(unittest.TestCase):
    GOOD = bytes([0, 0, 1, 1]) + bytes([0x00]) + bytes(32)

    def test_needs_opaque_palette(self):
        frames = [[(0, 0, 0, 0)]]
        self.assertTrue(ss.plausible(synthetic_set([self.GOOD], frames, opaque_palette(240))))
        self.assertFalse(ss.plausible(synthetic_set([self.GOOD], frames, opaque_palette(1))))   # like 308
        self.assertFalse(ss.plausible(synthetic_set([self.GOOD], frames, bytes(0x200))))        # like 320
        self.assertFalse(ss.plausible(synthetic_set([self.GOOD], frames, opaque_palette(240)[:350])))  # like 303


class SsCharBounds(unittest.TestCase):
    GOOD = bytes([0, 0, 1, 1]) + bytes([0x00]) + bytes(32)  # 8x8 char, 32 literal bytes

    def test_valid_and_bad_keys(self):
        empty = bytes([3, 0, 3, 0])  # 24x0: empty char
        d = synthetic_set([self.GOOD, empty], [[(0, 0, 0, 0)], [(0, 0, 0, 7)], [(0, 0, 0, 1)]])
        self.assertEqual(ss.counts(d), (2, 3))
        self.assertEqual(ss.char_index(d, 0)[2:4], (8, 8))
        with self.assertRaises(ss.BadChar):
            ss.char_index(d, 2)   # key past table
        with self.assertRaises(ss.BadChar):
            ss.char_index(d, 1)   # empty header
        pals = ss.palettes(d)
        self.assertIsNotNone(ss.frame_png(d, 0, pals))
        with self.assertRaises(ss.BadChar):
            ss.frame_png(d, 1, pals)


class Swizzle8(unittest.TestCase):
    def test_round_trip_and_permutation(self):
        rnd = random.Random(67)
        for w, h in ((16, 16), (32, 32), (64, 32)):
            buf = bytes(rnd.randrange(256) for _ in range(w * h))
            self.assertEqual(tex.unswizzle8(tex.swizzle8(buf, w, h), w, h), buf)
            ident = bytes(range(256)) * (w * h // 256)
            # every source byte lands somewhere distinct: swizzling a permutation of indices keeps all
            idx = list(range(w * h))
            pos = {}
            for i in idx:
                one = bytearray(w * h); one[i] = 1
                pos[i] = tex.swizzle8(bytes(one), w, h).index(1)
                if i > 300:
                    break
            self.assertEqual(len(set(pos.values())), len(pos))
            self.assertEqual(len(tex.swizzle8(ident, w, h)), w * h)



    def test_reference_vectors_from_flib_conv8to32(self):
        # Values at fixed offsets of port/shims/host_tex.c flPS2Conv4_8_32(128, 64, src, dst, 1), the
        # table-driven conversion from the game's own swizzle tables (independent of swizzle8's formula),
        # for src[i] = i * 7 + (i >> 8) * 13. Full 128x64 outputs were byte-identical on 2026-10-29.
        src = bytes((i * 7 + (i >> 8) * 13) & 0xFF for i in range(128 * 64))
        ref = {0: 0, 1: 41, 2: 56, 3: 97, 4: 7, 5: 48, 16: 28, 17: 13, 100: 87, 127: 170, 128: 192, 255: 106,
               256: 128, 511: 234, 1000: 212, 2048: 104, 4095: 188, 4096: 208, 6000: 238, 8191: 140}
        out = tex.swizzle8(src, 128, 64)
        self.assertEqual({o: out[o] for o in ref}, ref)


class OffsetTable(unittest.TestCase):
    def test_valid_and_rejected_tables(self):
        d = struct.pack("<3I", 12, 12, 16) + bytes(8)
        self.assertEqual(tex.offset_table(d), [12, 12, 16])
        self.assertEqual(tex.offset_table(struct.pack("<3I", 12, 0, 16) + bytes(8)), [12, 0, 16])  # zero = empty
        for bad in (bytes(4), struct.pack("<2I", 6, 8), struct.pack("<3I", 12, 16, 14) + bytes(8),
                    struct.pack("<2I", 8, 64)):
            self.assertIsNone(tex.offset_table(bad), bad)


def tim2(img_t, w, h, pixels, clut=b"", clut_t=0, clut_n=0):
    hdr_sz = 0x30
    pic = struct.pack("<IIIHHBBBBHH", hdr_sz + len(pixels) + len(clut), len(clut), len(pixels), hdr_sz, clut_n,
                      0, 1, clut_t, img_t, w, h)
    pic += bytes(hdr_sz - len(pic))
    return b"TIM2" + struct.pack("<BBH", 4, 0, 1) + bytes(8) + pic + pixels + clut


class Tim2(unittest.TestCase):
    def test_32bit_direct(self):
        d = tim2(3, 2, 1, bytes((1, 2, 3, 0x80, 4, 5, 6, 0)))
        self.assertTrue(tex.tim2_ok(d + bytes(0x40)))
        (w, h, rgba, info), = tex.tim2_pictures(d)
        self.assertEqual((w, h), (2, 1))
        self.assertEqual(rgba[:3] + rgba[4:7], bytes((1, 2, 3, 4, 5, 6)))
        self.assertEqual(rgba[7], 0)

    def test_4bit_with_16bit_clut(self):
        clut = struct.pack("<16H", *([0] + [0x801F] + [0] * 14))  # entry 1 = opaque red
        d = tim2(4, 2, 1, bytes((0x10,)), clut, clut_t=1, clut_n=16)
        (w, h, rgba, _), = tex.tim2_pictures(d)
        self.assertEqual(rgba, bytes((0, 0, 0, 0, 255, 0, 0, 255)))  # low nibble first

    def test_rejects_bad_headers(self):
        self.assertFalse(tex.tim2_ok(b"TIM2" + bytes(8)))
        self.assertFalse(tex.tim2_ok(tim2(9, 2, 1, bytes(8)) + bytes(0x40)))  # unknown image type
        with self.assertRaises(ValueError):
            list(tex.tim2_pictures(b"XXXX" + bytes(0x40)))



def pic(w, h, packets, rows):
    """Softimage PIC: magic, width/height at 0x5C, packet list at 0x68 (chained, size, type, channels)."""
    head = bytearray(0x68)
    struct.pack_into(">I", head, 0, 0x5380F634)
    struct.pack_into(">HH", head, 0x5C, w, h)
    for k, (ptype, chans) in enumerate(packets):
        head += bytes((1 if k < len(packets) - 1 else 0, 8, ptype, chans))
    return bytes(head) + b"".join(rows)


class Pic(unittest.TestCase):
    def test_mixed_rle_rgb_then_pure_rle_alpha(self):
        # row: RGB packet type 2 (c=0: one literal pixel; c=129: run of 2), then alpha packet type 1 (run of 3)
        row = bytes((0, 1, 2, 3, 129, 9, 8, 7)) + bytes((3, 0x40))
        w, h, rgba = tex.pic_image(pic(3, 1, [(2, 0xE0), (1, 0x10)], [row]))
        self.assertEqual((w, h), (3, 1))
        self.assertEqual(rgba, bytes((1, 2, 3, 0x40, 9, 8, 7, 0x40, 9, 8, 7, 0x40)))

    def test_uncompressed_and_long_run(self):
        # type 0 RGBA raw for 2 pixels; second row: type 2 with c=128 (16-bit run count)
        raw = pic(2, 1, [(0, 0xF0)], [bytes((1, 2, 3, 4, 5, 6, 7, 8))])
        self.assertEqual(tex.pic_image(raw)[2], bytes(range(1, 9)))
        long_run = pic(2, 1, [(2, 0xE0)], [bytes((128, 0, 2, 4, 5, 6))])
        self.assertEqual(tex.pic_image(long_run)[2], bytes((4, 5, 6, 255, 4, 5, 6, 255)))  # alpha default 0xFF

    def test_bad_magic(self):
        with self.assertRaises(ValueError):
            tex.pic_image(bytes(0x70))


class Vag(unittest.TestCase):
    def test_constant_frame_end_flag_and_padding(self):
        frame = bytes((0x00, 0x01)) + bytes([0x11] * 14)   # shift 0, filter 0, end flag; every nibble 1
        out = snd.decode_vag(frame + bytes((0, 0)) + bytes(14), 0)
        self.assertEqual(out, [4096] * 28)                  # 1 << 12, second frame not read
        self.assertEqual(snd.decode_vag(bytes((0, 7)) + bytes(14), 0), [])   # flag 7: padding
        shifted = bytes((0x04, 0x01)) + bytes([0xFF] * 14)  # nibble -1, shift 4
        self.assertEqual(snd.decode_vag(shifted, 0), [-256] * 28)


class Adx(unittest.TestCase):
    def adx(self, total=32, enc=3):
        off = 0x20
        head = bytes((0x80, 0)) + struct.pack(">HBBBBIIH", off, enc, 18, 4, 1, 32000, total, 500)
        head += bytes(off + 4 - len(head))
        frame = struct.pack(">H", 0) + bytes([0x10] + [0] * 15)  # scale 1; sample 0 = +1, rest 0
        return head + frame

    def test_header_and_first_samples(self):
        ch, rate, out = snd.decode_adx(self.adx())
        self.assertEqual((ch, rate, len(out)), (1, 32000, 32))
        self.assertEqual(out[0], 1)  # nibble 1 * scale 1, no history yet

    def test_rejects_other_encodings(self):
        with self.assertRaises(ValueError):
            snd.decode_adx(self.adx(enc=4))
        with self.assertRaises(ValueError):
            snd.decode_adx(b"\x00" + self.adx()[1:])


class VuDisasm(unittest.TestCase):
    def test_nop_pair_and_loi(self):
        # lower NOP 0x8000033C, upper NOP 0x000002FF; upper bit 31 (I) makes the lower word a float for LOI
        self.assertEqual(vudis.disasm(struct.pack("<II", 0x8000033C, 0x000002FF)).split(), ["0000", "nop", "nop"])
        text = vudis.disasm(struct.pack("<II", 0x3F800000, 0x800002FF))
        self.assertIn("loi 1.0", text)
        self.assertIn(" I ", text)


class GenStruct(unittest.TestCase):
    def test_gaps_union_overlay_and_tail(self):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, "F.txt")
            open(path, "w").write("0x000 s8 a  # first\n0x004 s32 b\n0x004+ s16 b_lo\n0x00C u8 c[2]\n")
            out, checks = gen_struct.gen("T", path, 0x10)
        text = "\n".join(out)
        self.assertIn("/* 0x001 */ s8 unk_001[0x3];", text)
        self.assertIn("union {", text)
        self.assertIn("s16 b_lo;", text)
        self.assertIn("/* 0x008 */ s8 unk_008[0x4];", text)
        self.assertIn("/* 0x00E */ s8 unk_00E[0x2];", text)
        self.assertIn("s8 a; /* first */", text)
        self.assertEqual(checks[0], "PLW_CHECK(T, a, 0x0);")

    def test_comment_terminator_rejected(self):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, "F.txt")
            open(path, "w").write("0x000 s8 a  # bad */ comment\n")
            with self.assertRaises(ValueError):
                gen_struct.parse(path)


if __name__ == "__main__":
    unittest.main()
