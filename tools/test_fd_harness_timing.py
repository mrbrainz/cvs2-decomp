"""D75: fd_harness_timing.apply overlays chained measured sides and keeps the disc numbers."""
import unittest

import fd_harness_timing as H


class Apply(unittest.TestCase):
    def setUp(self):
        self._sites, self._addrs = H._sites, H._addrs
        H._sites = lambda cid: [("pl10_sp44", {2}, {37, 40})]
        H._addrs = lambda: {"pl10_sp44": 0x1FC9C0}

    def tearDown(self):
        H._sites, H._addrs = self._sites, self._addrs

    def doc(self):
        m = dict(kind=2, no=34, startup=5, startup_community=4, active=4, recovery=20, total=28, adv_hit=0, adv_block=0)
        return {"characters": [{"id": 16, "moves": [m]}]}

    def measured(self, **block):
        hit = dict(startup=5, active=1, recovery=87, total=92, advantage=46, chain=[[2, 40]])
        blk = dict(dict(startup=5, active=21, recovery=22, total=47, advantage=-6, chain=[[2, 37]]), **block)
        return {"characters": [{"id": 16, "moves": [dict(kind=2, no=34, input="236K", hit=hit, block=blk)]}]}

    def test_both_sides(self):
        d = self.doc()
        self.assertEqual(H.apply(d, self.measured()), 1)
        m = d["characters"][0]["moves"][0]
        self.assertEqual((m["total"], m["active"], m["adv_hit"], m["adv_block"], m["timing_source"]), (92, 1, 46, -6, "harness"))
        self.assertEqual(m["disc"]["total"], 28)
        self.assertEqual(m["harness"]["handlers"], {"2/40": [{"fn": "pl10_sp44", "addr": "0x1fc9c0"}],
                                                    "2/37": [{"fn": "pl10_sp44", "addr": "0x1fc9c0"}]})

    def test_unchained_or_flagged_side_kept(self):
        d = self.doc()
        H.apply(d, self.measured(chain=[]))
        m = d["characters"][0]["moves"][0]
        self.assertEqual((m["harness"]["sides"], m["adv_block"]), (["hit"], 0))
        d = self.doc()
        meas = self.measured(reason="not guarded")
        meas["characters"][0]["moves"][0]["hit"]["chain"] = []
        self.assertEqual(H.apply(d, meas), 0)
        self.assertNotIn("harness", d["characters"][0]["moves"][0])


if __name__ == "__main__":
    unittest.main()
