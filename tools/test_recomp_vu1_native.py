#!/usr/bin/env python3
"""Tests for tools/recomp_vu1_native.py (synthetic VU1 programs; no ELF needed)."""
import pathlib
import struct
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import recomp_vu1_native as gen

UNOP, LNOP = 0x000002FF, 0x8000033C
E, I = 0x40000000, 0x80000000


def iaddiu(it, is_, imm):
    return (0x08 << 25) | (it << 16) | (is_ << 11) | (imm & 0x7FF) | (((imm >> 11) & 0xF) << 21)


def ibne(it, is_, offset):
    return (0x29 << 25) | (it << 16) | (is_ << 11) | (offset & 0x7FF)


def b(offset):
    return (0x20 << 25) | (offset & 0x7FF)


def div(fs, fsf, ft, ftf):
    return I | (ftf << 23) | (fsf << 21) | (ft << 16) | (fs << 11) | 0x3BC


def mulq(fd, fs, dest=0xF):
    return (dest << 21) | (fs << 11) | (fd << 6) | 0x1C


def clipw(fs, ft):
    return (0xE << 21) | (ft << 16) | (fs << 11) | 0x1FF


def fcand(imm):
    return (0x12 << 25) | imm


def xgkick(is_):
    return I | (is_ << 11) | 0x6FC


def sq(fs, it, imm):
    return (0x01 << 25) | (0xF << 21) | (it << 16) | (fs << 11) | (imm & 0x7FF)


def lq(ft, is_, imm):
    return (0xF << 21) | (ft << 16) | (is_ << 11) | (imm & 0x7FF)


def program(pairs):
    """pairs: [(lower, upper)] from VU address 0."""
    code = b''.join(struct.pack('<II', lo, up) for lo, up in pairs)
    return gen.Program('test', [(0, len(pairs), code)])


def nops(n):
    return [(LNOP, UNOP)] * n


def stop():
    """E-bit pair, its delay pair, then the resume pair (a branch to itself) and its delay slot."""
    return [(LNOP, UNOP | E), (LNOP, UNOP), (b(-1), UNOP), (LNOP, UNOP)]


class AnalyseTest(unittest.TestCase):
    def accepted(self, pairs):
        p = program(pairs)
        p.analyse()
        return p

    def rejected(self, pairs, text):
        with self.assertRaises(gen.Reject) as cm:
            program(pairs).analyse()
        self.assertIn(text, str(cm.exception))

    def test_entries_are_start_and_every_stop_successor(self):
        p = self.accepted(stop() + [(b(-3), UNOP), (LNOP, UNOP)])  # resume at 0x10 jumps back to 0
        self.assertEqual(p.entries, {0, 0x10})
        self.assertEqual(p.stops, {0x8: [0x10]})

    def test_q_read_needs_the_div_latency(self):
        far = [(div(1, 3, 2, 3), UNOP)] + nops(6) + [(LNOP, mulq(3, 4))] + stop()
        self.accepted(far)  # mulq is the 7th pair after DIV: the stock core has committed Q
        near = [(div(1, 3, 2, 3), UNOP)] + nops(5) + [(LNOP, mulq(3, 4))] + stop()
        self.rejected(near, 'Q read')

    def test_same_pair_q_read_is_fine(self):
        self.accepted([(div(1, 3, 2, 3), mulq(3, 4))] + stop())

    def test_clip_read_needs_four_pairs(self):
        self.accepted([(LNOP, clipw(1, 2))] + nops(3) + [(fcand(0x3F), UNOP)] + stop())
        self.rejected([(LNOP, clipw(1, 2))] + nops(2) + [(fcand(0x3F), UNOP)] + stop(), 'clip read')

    def test_clip_hazard_is_found_across_a_loop_back_edge(self):
        # fcand at the loop head; the clip at the end of the loop body is only 2 pairs before it on the back edge
        loop = [(fcand(0x3F), UNOP), (LNOP, UNOP), (LNOP, clipw(1, 2)), (ibne(0, 5, -4), UNOP), (LNOP, UNOP)]
        self.rejected(loop + stop(), 'clip read')

    def test_store_after_a_kick_gets_the_kick_guard(self):
        p = self.accepted([(xgkick(3), UNOP | E), (LNOP, UNOP), (b(-1), UNOP), (LNOP, UNOP)])
        self.assertFalse(p.guard)
        self.assertNotIn('kick_hit', '\n'.join(gen.emit_program(p, 0)))
        p = self.accepted([(xgkick(3), UNOP), (sq(1, 0, 4), UNOP)] + stop())  # P110
        self.assertTrue(p.guard)
        text = '\n'.join(gen.emit_program(p, 0))
        self.assertIn('if (vu1n::kick_hit(v, a)) return -1;', text)
        self.assertIn('if (!vu1n::xgkick(v, v.vi[3])) return -1;', text)

    def test_vf0_write_is_rejected(self):
        self.rejected([(lq(0, 0, 1), UNOP)] + stop(), 'VF0')

    def test_branch_reads_the_old_vi_after_an_ialu_write(self):
        p = self.accepted([(LNOP, UNOP), (iaddiu(5, 5, 1), UNOP), (ibne(0, 5, -3), UNOP), (LNOP, UNOP)] + stop())
        self.assertEqual(p.pairs[0x10].backup, 5)
        text = '\n'.join(gen.emit_program(p, 0))
        self.assertIn('bk = v.vi[5];', text)
        self.assertIn('static_cast<int16_t>(bk)', text)

    def test_branch_after_unrelated_write_reads_the_register(self):
        p = self.accepted([(iaddiu(6, 6, 1), UNOP), (ibne(0, 5, -2), UNOP), (LNOP, UNOP)] + stop())
        self.assertIsNone(p.pairs[0x8].backup)

    def test_e_bit_in_a_delay_slot_is_rejected(self):
        self.rejected([(b(1), UNOP), (LNOP, UNOP | E), (LNOP, UNOP)] + stop(), 'delay slot')

    def test_control_outside_the_upload_is_rejected(self):
        self.rejected([(LNOP, UNOP)], 'outside the uploaded code')

    def test_dt_bits_get_a_runtime_guard(self):
        p = self.accepted([(LNOP, UNOP | 0x10000000)] + stop())
        self.assertTrue(p.has_dt)
        self.assertIn('if (v.dt_enabled) return 0;', '\n'.join(gen.emit_program(p, 0)))


class EmitTest(unittest.TestCase):
    def test_loi_sets_i_after_the_upper_op(self):
        p = program([(0x43000000, UNOP | I)] + stop())
        p.analyse()
        text = '\n'.join(gen.emit_program(p, 0))
        self.assertIn('v.i = vu1n::nop_(vu1n::bits_f(0x43000000u)); /* LOI */ }', text)

    def test_upper_write_suppresses_the_lower_write_to_the_same_register(self):
        p = program([(lq(3, 0, 1), mulq(3, 4))] + stop())
        p.analyse()
        line = next(l for l in gen.emit_program(p, 0) if 'fmac' in l)
        self.assertNotIn('lq<', line)
        self.assertIn('commit<15>(v.vf[3], u)', line)

    def test_stop_returns_the_resume_pc(self):
        p = program(stop() + [(b(-3), UNOP), (LNOP, UNOP)])
        p.analyse()
        text = '\n'.join(gen.emit_program(p, 0))
        self.assertIn('next = 0x10; goto stop;', text)
        self.assertIn('case 0x10: goto L0010;', text)


if __name__ == '__main__':
    unittest.main()
