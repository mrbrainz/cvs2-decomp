"""Which textures the disp_flags 0x4000 objects draw (P221), for tools/hd_catalogue.py `scroll`.

An object with 0x4000 in its disp_flags (+0x28) adds its +0x100/+0x104 to the ST of every mesh it draws whose
render flags have bit 1 (draw_work_model_atrb 0x13DC20; the flags are the u32s at +0x20 of the model file).
It draws the tree `model_id` (+0x88) of one model slot (draw_work_model_exec 0x13D900).

SITES lists every store of 0x4000 into +0x28 in the game code (found by a scan of the disassembly of all functions):
(function, address of the store, where, model ids). `where` = load ids (load_file_eng 0x38A790) or "stN" (stage_type N).
The other writers of +0x28 only copy a flag word: bat.c and darkness.c take the owner player's, which never holds
0x4000, and gauge_pull 0x1B23F8 takes the pull_tbl_tbl 0x38BB70 rows, which hold 0 or 0x11.
Model ids come from constants in the code or from set tables read from the ELF by Rows, filtered by the handler
number that the table gives the object (index in the jump table named in the comment)."""
import struct


class Rows:
    """Model ids of the rows at addr that pass `when`; fmt is the struct format of a row, `ids(row)` its model ids."""
    def __init__(self, addr, count, fmt, when, ids=lambda r: r[:1], deref=False):
        self.addr, self.count, self.fmt, self.when, self.ids, self.deref = addr, count, "<" + fmt, when, ids, deref

    def models(self, read):
        addr = struct.unpack("<I", read(self.addr, 4))[0] if self.deref else self.addr
        size, out = struct.calcsize(self.fmt), set()
        for i in range(self.count):
            row = struct.unpack(self.fmt, read(addr + i * size, size))
            if self.when(row):
                out.update(self.ids(row))
        return out


AD = "8B"          # ad_item*, dm15, sel_item01/10: {model, handler, unk_021, unk_023, ...}
DM = "HbBbbh"      # dm03/dm06: {u16 model, s8 pos, u8 ang, s8 timer, s8 handler, s16}

SITES = [
    # fight HUD, load id 1 (model 238, archive 240)
    ("pit01_00", 0x1B1D94, (0x01,), [{0, 4}]),
    ("pit01_01", 0x1B2140, (0x01,), [{1, 5}]),
    ("pit01_02", 0x1B2200, (0x01,), [{0xA, 0xE}]),
    # handler 1 of work_prog_adrs: rows {prog, unk_020, u16 flags} of pull_tbl_tbl[0] 0x38BB10
    ("pit01_mv02_c1", 0x1B26C4, (0x01,), [Rows(0x38BB70, 5, "BBH", lambda r: r[0] == 1,
                                               lambda r: (0x4C + r[1], 0x56 + r[1]), deref=True)]),
    ("pit01_mv02_a1", 0x1B2950, (0x01,), [{0x60, 0x67}]),
    ("pit01_mv02_p1", 0x1B2B1C, (0x01,), [{0x6E, 0x6F, 0x74, 0x75}]),
    ("pit02_mv01", 0x1B4174, (0x01,), [{0x14, 8}]),
    ("pit02_mv08", 0x1B4BF0, (0x01,), [{0xEC}]),
    # 0xDA/0xFA + line of the sign (pull_sign_sub arg2 = 0..2)
    ("sign_pit05_mv", 0x2C9F00, (0x01,), [{0xDA, 0xDB, 0xDC, 0xFA, 0xFB, 0xFC}]),
    # character, team and order select
    ("sel_item01", 0x1BA42C, (0x03,), [{0x5D}]),       # also 0x1BAD24, 0x1BAD94
    ("sel_item01", 0x1BA75C, (0x03,), [Rows(0x3CD730, 0x47, AD, lambda r: r[1] == 4)]),          # sel_item01_data
    ("sel_item02", 0x1BD400, (0x03,), [Rows(0x3CE100, 10, "4B", lambda r: r[1] == 9),            # sel_item02_data0
                                       Rows(0x3CE130, 12, "4B", lambda r: r[1] == 9)]),          # sel_item02_data1
    ("sel_item05", 0x1BE68C, (0x03, 0x04), [Rows(0x3CE4D0, 3, "4B", lambda r: r[1] != 0)]),      # sel_item05_data
    ("sel_item10_07", 0x1C1250, (0x04,), [Rows(0x3CE580, 0x2F, AD, lambda r: r[1] == 7)]),       # sel_item10_jmp__51
    # dm02_00_tbl, dm02_00_tbl2: {u16 model, pos, ang, f4, handler, unk_021, f7, s16}; dm02_id_jmp__38
    ("dm02_move_001", 0x163230, (0x05,), [Rows(a, n, "HbBbbbbh", lambda r: r[4] == 1 and r[5] != 0)
                                          for a, n in ((0x382AB0, 22), (0x382B90, 4))]),
    ("dm02_move_004", 0x1638EC, (0x05,), [Rows(a, n, "HbBbbbbh", lambda r: r[4] == 4)
                                          for a, n in ((0x382AB0, 22), (0x382B90, 4))]),
    # 0x11, then 0x11 + 3 - order byte (0x3956A0, 3 team sizes x 3 orders x 3 members, -1 = no member)
    ("dm02_move_005", 0x163B54, (0x05,), [{0x11}, Rows(0x3956A0, 27, "b", lambda r: r[0] >= 0,
                                                       lambda r: (0x14 - r[0],))]),
    ("dm02_move_009", 0x164890, (0x05,), [set(range(0x59, 0x5F))]),
    # dm03_00_tbl, dm03_id_jmp__168
    ("dm03_id01_init", 0x166E3C, (0x06,), [Rows(0x383320, 0x36, DM, lambda r: r[4] == 1)]),
    ("dm03_id06_init", 0x167614, (0x06,), [set(range(0x5F, 0x63))]),
    ("dm03_id0a_init", 0x167AB4, (0x06,), [Rows(0x383320, 0x36, DM, lambda r: r[4] == 0xA)]),
    ("dm03_id12_init", 0x168890, (0x06,), [Rows(0x383320, 0x36, DM, lambda r: r[4] == 0x12)]),
    # dm06_00_tbl, dm06_id_jmp__167
    ("dm06_id09_init", 0x1697D0, (0x08,), [Rows(0x383E30, 0x37, DM, lambda r: r[4] == 9)]),
    ("dm06_id0c_init", 0x169B6C, (0x08,), [Rows(0x383E30, 0x37, DM, lambda r: r[4] == 0xC)]),
    ("dm06_id0d_init", 0x169E78, (0x08,), [Rows(0x383E30, 0x37, DM, lambda r: r[4] == 0xD)]),
    ("sand_storm", 0x197540, (0x08,), [{0x41}]),
    # dm08_set_tbl {u16 model, s8 unk_020, u8 unk_021, s8 handler, u8}, dm08_id_jmp__254
    ("dm08_id02_init", 0x16B2C8, (0x0A,), [Rows(0x384900, 0x19, "HbBbB", lambda r: r[3] == 2,
                                                lambda r: (r[0], r[2] + 8, r[2] + 3))]),
    ("dm08_id03_init", 0x16B558, (0x0A,), [Rows(0x384900, 0x19, "HbBbB", lambda r: r[3] == 3,
                                                lambda r: (r[0], r[0] + 0x33))]),
    ("dm08_id04", 0x16B834, (0x0A,), [{0x27}]),
    ("dm08_id05", 0x16B940, (0x0A,), [{0x28, 0x29}]),
    ("dm08_id06", 0x16BA38, (0x0A,), [{0x2A, 0x2B, 0x2C, 0x2D, 0x2F, 0x30, 0x31}]),
    ("dm08_id0b", 0x16C050, (0x0A,), [{0x32, 0x33, 0x34}]),
    ("dm08_id0c", 0x16C1C8, (0x0A,), [{0x35, 0x36, 0x37, 0x38, 0x3A, 0x3B, 0x3C}]),
    # attract demos
    ("ad_item10_07", 0x35E014, (0x0D,), [Rows(a, n, AD, lambda r: r[1] == 7 and r[3] in (1, 2))
                                         for a, n in ((0x3E44F0, 0x96), (0x3E49A0, 0x23))]),     # ad_item10/11_data
    ("ad_item20_03", 0x35EEA4, (0x0E,), [Rows(a, n, AD, lambda r: r[1] == 3 and r[7] == 0)
                                         for a, n in ((0x3E7970, 15), (0x3E79F0, 78))]),         # ad_item20/21_data
    ("ad_item20_04", 0x35F224, (0x0E,), [Rows(a, n, AD, lambda r: r[1] == 4 and r[7] == 0)
                                         for a, n in ((0x3E7970, 15), (0x3E79F0, 78))]),
    ("ad_item30_07", 0x361B54, (0x0F,), [{0x21, 0x22}]),
    ("ad_item40_02", 0x36395C, (0x10,), [{0xB, 0xC}]),
    ("ad_item40_05", 0x364814, (0x10,), [Rows(a, n, AD, lambda r: r[1] == 5 and r[2] == 0)
                                         for a, n in ((0x3EBE20, 3), (0x3EBE40, 0x22))]),        # ad_item40/41_data
    ("ad_item50_01", 0x3658AC, (0x11,), [Rows(a, n, AD, lambda r: r[1] == 1 and r[2] == 0)
                                         for a, n in ((0x3ECFD0, 3), (0x3ECFF0, 16))]),          # ad_item50/51_data
    ("dm15_00_00", 0x3588D0, (0x11,), [Rows(0x3E3810, 8, AD, lambda r: r[1] == 1)]),             # dm15_00_data
    # dm20_01_set_tbl[0], [1]: {model, x, handler, unk_023}, dm20_01_work_move_jp__213
    ("dm20_01_work_move_04", 0x172B14, (0x17,), [Rows(0x3F0150, 43, "4B", lambda r: r[2] == 4, deref=True),
                                                 Rows(0x3F0154, 50, "4B", lambda r: r[2] == 4, deref=True)]),
    # ending: exbs_set00_tbl {handler, step, pos, ang, scl, model}, the one table with handler 4 of
    # exbs_set_move_tbl__348; exbs_set00 is called by exbs_g_ending (ending_move_jp__60[3]), which runs after load(0x1E)
    ("exbs_set_move04", 0x18D988, (0x1E,), [Rows(0x389DB0, 3, "6b", lambda r: r[0] == 4, lambda r: r[5:])]),
    ("staff_name_set", 0x2D3A20, (0x20,), [{0x21}]),
    ("staff_mv0a", 0x2D5064, (0x20,), [{0x21}]),
    # main menu: menu_model_set00 pulls model i + 4 with handler i + 2 of cs_menu_move_jp__432
    ("cs_menu_004", 0x153A30, (0x2E,), [{6}]),
    # replay list: dc11_model_tbl2 rows with byte 1 == 6; + 3 per player side, + chr_id / 16
    ("gr_face_rewrite", 0x34C100, (0x2F,), [Rows(0x3BBF90, 18, "4b", lambda r: r[1] == 6,
                                                 lambda r: range(r[3] * 6 + 0x28, r[3] * 6 + 0x2E))]),
    # easy_sel_tbl {model, handler, unk_023, pos}, esel_work_jmp__1531. mov11 clears 0x4000 when it shows the empty plate 0x13
    ("esel_work_mov05", 0x2E63E4, (0x30,), [Rows(0x39ED50, 186, "4b", lambda r: r[1] == 5)]),    # also 0x2E6608
    ("esel_work_mov07", 0x2E6C98, (0x30,), [Rows(0x39ED50, 186, "4b", lambda r: r[1] == 7)]),
    ("esel_work_mov11", 0x2E870C, (0x30,), [Rows(0x39ED50, 186, "4b", lambda r: r[1] == 0x11,
                                                 lambda r: range(r[0] - 3 * (r[2] // 3 == 1), r[0] + 3))]),
    # Dc13SetData {model, handler, unk_020, unk_021, ...}: set_data_tbl, set_data_tbl2, set_data_tbl3; dc13_jmp_tbl__338
    ("Dc13_result_set", 0x301338, (0x31,), [set(range(0x35, 0x3C))]),
    ("Dc13_result_set", 0x301448, (0x31,), [set(range(0x3F, 0x46))]),
    ("dc13_mv01", 0x301818, (0x31,), [{6, 7, 8}]),
    ("dc13_mv02", 0x301AAC, (0x31,), [Rows(a, n, AD, lambda r: r[1] == 2 and r[2] == 2)
                                      for a, n in ((0x3B3840, 0x40), (0x3B3A40, 0x26), (0x3B3B70, 0x13))]),
    ("dc13_mv04", 0x3020B0, (0x31,), [set(range(6, 12))]),
    ("dc13_mv08", 0x3025A8, (0x31,), [Rows(0x3F1B30, 6, "B", lambda r: True)]),                  # mdl_tbl__491
    # network tournament lobby (net_char_load(1) 0x39): tournament_char_tbl 0x3F1BE8 [0], [2], [4] + 0..7, 0..3, 0..1
    ("tk_tournament_mv", 0x330D40, (0x39,), [Rows(0x3F1BE8, 1, "6B", lambda r: True, lambda r: [
        *range(r[0], r[0] + 8), *range(r[2], r[2] + 4), *range(r[4], r[4] + 2)])]),
    # stages: stage_set_tbl[stage_type] 0x39A3A0 rows {model, pos, ang, handler, ...}; st02/st09_wk_jmp_tbl__38
    ("st02_02_move", 0x2CB2D4, ("st2",), [Rows(0x39A3A8, 18, AD, lambda r: r[3] == 2, deref=True)]),
    ("st02_04_pull_sub2", 0x2CB5BC, ("st2",), [{0x16, 0x17}]),
    ("st02_04_pull_sub3", 0x2CB6BC, ("st2",), [{0x15}]),
    ("st09_01_move", 0x145460, ("st9",), [Rows(0x39A3C4, 27, AD, lambda r: r[3] == 1, deref=True)]),
]


def site_models(site, read):
    """Model ids of one SITES entry; read(addr, size) -> ELF bytes."""
    out = set()
    for src in site[3]:
        out |= src.models(read) if isinstance(src, Rows) else src
    return out


def tree_meshes(d, model_id):
    """AMO model indexes draw_work_model_exec draws for tree `model_id` of model file d: the root, then always the child
    if there is one, else the sibling (it never climbs back up)."""
    ahi, = struct.unpack_from("<I", d, 4)
    _, blocks, _ = struct.unpack_from("<3I", d, ahi)
    p, roots, nodes = ahi + 12, [], {}
    for _ in range(blocks):
        kind, _, size = struct.unpack_from("<3I", d, p)
        if size < 12:
            raise ValueError("not an AHI hierarchy")
        if kind & 0xFF == 0:
            n, = struct.unpack_from("<I", d, p + 4)
            roots = struct.unpack_from(f"<{n}I", d, p + 12)
        else:
            mid, _, _, child, sib = struct.unpack_from("<HHiii", d, p + 12)
            mesh, = struct.unpack_from("<H", d, p + 12 + 0x40)
            nodes[mid] = (child, sib, mesh)
        p += size
    if model_id >= len(roots):
        raise ValueError(f"no tree {model_id:#x} ({len(roots)} trees)")
    out, node, seen = [], roots[model_id], set()
    while node in nodes and node not in seen:
        seen.add(node)
        child, sib, mesh = nodes[node]
        if mesh != 0xFFFF:
            out.append(mesh)
        node = child if child != -1 else sib
    return out


def scrolled_meshes(d, model_id):
    """The meshes of the tree whose render flags take the ST shift (bit 1, draw_work_model_atrb)."""
    flags = struct.unpack_from(f"<{struct.unpack_from('<I', d, 12)[0]}I", d, 0x20)
    return [m for m in tree_meshes(d, model_id) if flags[m] & 2]
