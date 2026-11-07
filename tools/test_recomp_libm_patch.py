#!/usr/bin/env python3
import pathlib, sys, tempfile, unittest
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import recomp_libm_patch as P

STUB = ('void cos_0x113de8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime) {\n'
        '    ctx->pc = getRegU32(ctx, 31);\n    ps2_stubs::cos(rdram, ctx, runtime); \n}\n')


class T(unittest.TestCase):
    def test_patch_and_idempotent(self):
        with tempfile.TemporaryDirectory() as d:
            d = pathlib.Path(d)
            (d / 'cos_0x113de8.cpp').write_text(STUB)
            (d / 'other_0x1.cpp').write_text(STUB)
            self.assertEqual(P.patch(d), dict(patched=1, already=0))
            t = (d / 'cos_0x113de8.cpp').read_text()
            self.assertIn('std::cos(x)', t)
            self.assertNotIn('ps2_stubs::cos', t)
            self.assertIn('ps2_stubs::cos', (d / 'other_0x1.cpp').read_text())
            self.assertEqual(P.patch(d), dict(patched=0, already=1))


if __name__ == '__main__':
    unittest.main()
