#!/usr/bin/env python3
"""Inventory direct init edges in local PS2Recomp output; never copies guest code.

Stops at fl* boundaries and includes main's pre-loop callees only. Indirect
edges are intentionally not guessed: execution must stop on a missing target.
"""
import argparse
import sys
import json
import pathlib
import re

ROOTS = [0x134D00, 0x126A10, 0x144F00, 0x13C410, 0x13C050, 0x2D7C80,
         0x2D7A30,  # s79r: Main_Loop, JAL main 0x145138
         # s79r: main frame loop JALs 0x145140..0x145184 (flClear/flFlip stay boundaries)
         0x304AE0, 0x1451A0, 0x2D7BE0, 0x2D7CD0, 0x142630, 0x1451E0, 0x13C820]
LEAF_ROOTS = {0x2D7C80}  # SysTransReset: 3-instruction leaf called directly from main
# flInitialize's IOP/GS callees from its JALs 0x1350EC..0x1356F4 (the init thunk
# calls them synchronously). fl* names here are guest bodies, not host shims.
FLINIT_CALLEES = [0x106648, 0x10AC30, 0x10CD88, 0x10D260, 0x10BE30, 0x10BDF8,
                  0x107E68, 0x124020, 0x2D9680, 0x2EA090, 0x2EA190, 0x100348,
                  0x1021A0, 0x102178, 0x1038F0, 0x123750, 0x1001A8, 0x101DF8,
                  0x134460,
                  # 0x135700..0x135784: memcard/sound/ADX/pad init, VRAM clear,
                  # sceGsSyncV, sceGsSyncVCallback, flPS2InitRenderState.
                  0x2D96D0, 0x2EA120, 0x2EA1C0, 0x2D8CC0, 0x135C00, 0x100B80,
                  0x101A68, 0x1269A0]
# flPS2GetSystemMemoryHandle 0x1243B0 (JAL 0x123788) allocates via guest mflRegister.
# Indirect (JALR) targets observed by the s74r probe, target -> calling site (only keys
# are followed). Evidence only for this init path; not a complete indirect closure.
INDIRECT = {
    0x1B62C0: 0x1B52C0,  # rs_sel_end (s84r loop)
    0x2C08D0: 0x2C07C0,  # wipe_out02 (s84r loop)
    0x2C0890: 0x2C07C0,  # wipe_out01 (s84r loop)
    0x179740: 0x2D7CF4,  # draw_wipe (s84r loop)
    0x2C0960: 0x2D8130,  # wipe_screen_mv (s84r loop)
    # screen_tbl 0x00395700 called from screen_move 0x2C0934 (P01)
    0x2C03A0: 0x2C0934,  # screen_fade_in: screen_tbl[0]
    0x2C0450: 0x2C0934,  # screen_fade_out: screen_tbl[1]
    0x2C04E0: 0x2C0934,  # screen_stop_in: screen_tbl[2]
    0x2C0580: 0x2C0934,  # screen_stop_out: screen_tbl[3]
    0x2C0620: 0x2C0934,  # screen_stop_here: screen_tbl[4]
    0x2C0630: 0x2C0934,  # screen_wipe_in: screen_tbl[5]
    0x2C0790: 0x2C0934,  # screen_wipe_out: screen_tbl[6]
    # screen_tbl_sub 0x003956D8 called from screen_wipe_in 0x2C0660 / screen_wipe_out 0x2C07C0 (P01)
    0x2C0680: 0x2C0660,  # wipe_in00: screen_tbl_sub[0]
    0x2C0710: 0x2C0660,  # wipe_in01: screen_tbl_sub[1]
    0x2C0750: 0x2C0660,  # wipe_in02: screen_tbl_sub[2]
    0x2C07E0: 0x2C07C0,  # wipe_out00: screen_tbl_sub[4]
    0x2C07E0: 0x2C07C0,  # wipe_out00 (s84r loop)
    0x2C0790: 0x2C0934,  # screen_wipe_out (s84r loop)
    0x2BFEC0: 0x2BFDD8,  # ratio_sub_sel (s84r loop)
    0x2C0120: 0x2BFDD8,  # ratio_sub_end (s84r loop)
    0x2C0060: 0x2BFDD8,  # ratio_sub_dec (s84r loop)
    0x2BFE80: 0x2BFDD8,  # ratio_sub_wait (s84r loop)
    0x2BFDE0: 0x2BFDD8,  # ratio_sub_init (s84r loop)
    0x1B7980: 0x1B6958,  # pl_sel_sub_time_over: pl_sel_grv_sub_jmp__523 0x38BE40[12] in pl_select_pl_sub (s84r4, from the table)
    0x163190: 0x163138,  # dm02_move_001: dm02_id_jmp__38 0x3830D0[1] in dm02_move (s84r4, from the table)
    0x163680: 0x163138,  # dm02_move_003: dm02_id_jmp__38 0x3830D0[3] in dm02_move (s84r4, from the table)
    0x163820: 0x163138,  # dm02_move_004: dm02_id_jmp__38 0x3830D0[4] in dm02_move (s84r4, from the table)
    0x163AE0: 0x163138,  # dm02_move_005: dm02_id_jmp__38 0x3830D0[5] in dm02_move (s84r4, from the table)
    0x163D40: 0x163138,  # dm02_move_006: dm02_id_jmp__38 0x3830D0[6] in dm02_move (s84r4, from the table)
    0x163DE0: 0x163138,  # dm02_move_007: dm02_id_jmp__38 0x3830D0[7] in dm02_move (s84r4, from the table)
    0x1647D0: 0x163138,  # dm02_move_009: dm02_id_jmp__38 0x3830D0[9] in dm02_move (s84r4, from the table)
    0x164A60: 0x163138,  # dm02_move_010: dm02_id_jmp__38 0x3830D0[10] in dm02_move (s84r4, from the table)
    0x164EE0: 0x163138,  # dm02_move_011: dm02_id_jmp__38 0x3830D0[11] in dm02_move (s84r4, from the table)
    0x1650C0: 0x163138,  # dm02_move_012: dm02_id_jmp__38 0x3830D0[12] in dm02_move (s84r4, from the table)
    0x165380: 0x163138,  # dm02_move_013: dm02_id_jmp__38 0x3830D0[13] in dm02_move (s84r4, from the table)
    0x165410: 0x163138,  # dm02_move_014: dm02_id_jmp__38 0x3830D0[14] in dm02_move (s84r4, from the table)
    0x1654D0: 0x163138,  # dm02_move_015: dm02_id_jmp__38 0x3830D0[15] in dm02_move (s84r4, from the table)
    0x1657E0: 0x163138,  # dm02_move_017: dm02_id_jmp__38 0x3830D0[17] in dm02_move (s84r4, from the table)
    0x163F00: 0x163138,  # dm02_move_008 (s84r loop)
    0x163500: 0x163138,  # dm02_move_002 (s84r loop)
    0x163140: 0x163138,  # dm02_move_000 (s84r loop)
    0x1B6230: 0x1B52C0,  # rs_sel_main (s84r loop)
    0x1B6090: 0x1B52C0,  # rs_sel_init (s84r loop)
    0x1B5FE0: 0x1B52C0,  # pl_sel_wait (s84r loop)
    0x1B7500: 0x1B6958,  # pl_sel_sub_wait1 (s84r loop)
    0x1B73C0: 0x1B6958,  # pl_sel_sub_end (s84r loop)
    0x1B77B0: 0x1B6958,  # pl_sel_sub_end_ck (s84r loop)
    0x1B6A60: 0x1B6958,  # pl_sel_sub_pl (s84r loop)
    0x1B6960: 0x1B6958,  # pl_sel_sub_ck (s84r loop)
    0x1B5ED0: 0x1B52C0,  # pl_sel_main (s84r loop)
    0x1C18A0: 0x1BEA38,  # sel_item10_09: sel_item10_jmp__51 0x38BEF0[9] in sel_item10 (s84r4, from the table)
    0x1C1C30: 0x1BEA38,  # sel_item10_10: sel_item10_jmp__51 0x38BEF0[10] in sel_item10 (s84r4, from the table)
    0x1C1F60: 0x1BEA38,  # sel_item10_11: sel_item10_jmp__51 0x38BEF0[11] in sel_item10 (s84r4, from the table)
    0x1C2200: 0x1BEA38,  # sel_item10_12: sel_item10_jmp__51 0x38BEF0[12] in sel_item10 (s84r4, from the table)
    0x1C15B0: 0x1BEA38,  # sel_item10_08 (s84r loop)
    0x1C1100: 0x1BEA38,  # sel_item10_07 (s84r loop)
    0x1C0CC0: 0x1BEA38,  # sel_item10_06 (s84r loop)
    0x1C01E0: 0x1BEA38,  # sel_item10_05 (s84r loop)
    0x1BFDF0: 0x1BEA38,  # sel_item10_04 (s84r loop)
    0x1BF5A0: 0x1BEA38,  # sel_item10_03 (s84r loop)
    0x1BF320: 0x1BEA38,  # sel_item10_02 (s84r loop)
    0x1BEFD0: 0x1BEA38,  # sel_item10_01 (s84r loop)
    0x1BEA40: 0x1BEA38,  # sel_item10_00 (s84r loop)
    0x1BEA20: 0x2D8130,  # sel_item10 (s84r loop)
    0x1B5E40: 0x1B52C0,  # pl_sel_demo (s84r loop)
    0x1B5770: 0x1B52C0,  # pl_sel_init2 (s84r loop)
    0x1B5620: 0x1B52C0,  # pl_sel_init1 (s84r loop)
    0x1B5560: 0x1B52C0,  # gr_sel_wait (s84r loop)
    0x1B68F0: 0x1B6668,  # pl_sel_sub_grv_end: pl_sel_grv_sub_jmp__471 0x38BE30[2] in pl_select_grv_sub (s84r4, from the table)
    0x1B7970: 0x1B6668,  # pl_sel_sub_wait: pl_sel_grv_sub_jmp__471 0x38BE30[3] in pl_select_grv_sub (s84r4, from the table)
    0x1B6370: 0x1B4C9C,  # sel_exit: sel_main_jmp__38 0x38BDE8[2] in SelectMainMove (s84r4, from the table)
    0x2D70E0: 0x2D6E9C,  # game_main: gm_root_m_jmp__76 0x39A530[2] in game_root_main (s84r4, from the table)
    0x2D70F0: 0x2D6E9C,  # continue_main: gm_root_m_jmp__76 0x39A530[3] in game_root_main (s84r4, from the table)
    0x2D7110: 0x2D6E9C,  # ending_main: gm_root_m_jmp__76 0x39A530[4] in game_root_main (s84r4, from the table)
    0x2D7100: 0x2D6E9C,  # game_over_main: gm_root_m_jmp__76 0x39A530[5] in game_root_main (s84r4, from the table)
    0x2D7120: 0x2D6E9C,  # game_exit: gm_root_m_jmp__76 0x39A530[6] in game_root_main (s84r4, from the table)
    # game_main_jmp__41 0x389EA0 called from GameMainMove 0x1911AC (P01)
    0x191220: 0x1911AC,  # stage_init: game_main_jmp__41[0]
    0x191670: 0x1911AC,  # start_demo: game_main_jmp__41[1]
    0x191D60: 0x1911AC,  # game_body: game_main_jmp__41[2]
    0x193870: 0x1911AC,  # clear_demo: game_main_jmp__41[3]
    0x1938B0: 0x1911AC,  # boss_demo: game_main_jmp__41[4]
    0x193A60: 0x1911AC,  # replay_save: game_main_jmp__41[5]
    0x193A80: 0x1911AC,  # net_wait: game_main_jmp__41[6]
    0x1911F0: 0x1911AC,  # rival_demo: game_main_jmp__41[7]
    0x193A70: 0x1911AC,  # replay_resave: game_main_jmp__41[8]
    # game_body_jmp__259 0x389ED0 called from game_body 0x191D7C (P01)
    0x191D90: 0x191D7C,  # body_load: game_body_jmp__259[0]
    0x192070: 0x191D7C,  # body_init: game_body_jmp__259[1]
    0x1921E0: 0x191D7C,  # body_sync: game_body_jmp__259[2]
    0x192260: 0x191D7C,  # body_round: game_body_jmp__259[3]
    0x192660: 0x191D7C,  # body_main: game_body_jmp__259[4]
    0x192950: 0x191D7C,  # body_wait: game_body_jmp__259[5]
    0x192B90: 0x191D7C,  # body_score: game_body_jmp__259[6]
    0x1931A0: 0x191D7C,  # body_exit: game_body_jmp__259[7]
    # here_demo_jmp__38 0x38A340 called from HereDemoMain 0x198320 (P01)
    0x198330: 0x198320,  # here_demo00: here_demo_jmp__38[0]
    0x198390: 0x198320,  # here_demo01: here_demo_jmp__38[1]
    0x198450: 0x198320,  # here_demo02: here_demo_jmp__38[2]
    0x1984A0: 0x198320,  # here_demo03: here_demo_jmp__38[3]
    0x1984E0: 0x198320,  # here_demo05: here_demo_jmp__38[4]
    # here_demo_jmp__71 0x38A360 called from CpuHereMain 0x198598 (P01)
    0x1985C0: 0x198598,  # cpu_here00: here_demo_jmp__71[0]
    0x198610: 0x198598,  # cpu_here05: here_demo_jmp__71[4]
    # start_demo dm03 object moves (P01)
    # Work_move 0x2D8138 calls dm03_mv
    0x166BA0: 0x2D8138,  # dm03_mv: called by Work_move
    # dm03_id_jmp__168 0x383D10 called from dm03_mv 0x166BB8
    0x166BC0: 0x166BB8,  # dm03_id00: dm03_id_jmp__168[0]
    0x166D60: 0x166BB8,  # dm03_id01: dm03_id_jmp__168[1]
    0x166F40: 0x166BB8,  # dm03_id02: dm03_id_jmp__168[2]
    0x1670A0: 0x166BB8,  # dm03_id03: dm03_id_jmp__168[3]
    0x1671B0: 0x166BB8,  # dm03_id04: dm03_id_jmp__168[4]
    0x1672D0: 0x166BB8,  # dm03_id05: dm03_id_jmp__168[5]
    0x167420: 0x166BB8,  # dm03_id06: dm03_id_jmp__168[6]
    0x1676F0: 0x166BB8,  # dm03_id07: dm03_id_jmp__168[7]
    0x167810: 0x166BB8,  # dm03_id08: dm03_id_jmp__168[8]
    0x167970: 0x166BB8,  # dm03_id09: dm03_id_jmp__168[9]
    0x167A40: 0x166BB8,  # dm03_id0a: dm03_id_jmp__168[10]
    0x167C80: 0x166BB8,  # dm03_id0b: dm03_id_jmp__168[11]
    0x167DB0: 0x166BB8,  # dm03_id0c: dm03_id_jmp__168[12]
    0x168080: 0x166BB8,  # dm03_id0d: dm03_id_jmp__168[13]
    0x1682C0: 0x166BB8,  # dm03_id0e: dm03_id_jmp__168[14]
    0x168450: 0x166BB8,  # dm03_id0f: dm03_id_jmp__168[15]
    0x1685E0: 0x166BB8,  # dm03_id10: dm03_id_jmp__168[16]
    0x168760: 0x166BB8,  # dm03_id11: dm03_id_jmp__168[17]
    0x168820: 0x166BB8,  # dm03_id12: dm03_id_jmp__168[18]
    # dm03_idXX sub-tables (dm03_idXX_jmp: [init, move])
    0x166BE0: 0x166BD4,  # dm03_id00_init (also dm03_id11_init)
    0x166CC0: 0x166BD4,  # dm03_id00_move
    0x166D80: 0x166D74,  # dm03_id01_init
    0x166E70: 0x166D74,  # dm03_id01_move
    0x166F60: 0x166F54,  # dm03_id02_init
    0x167040: 0x166F54,  # dm03_id02_move
    0x1670C0: 0x1670B4,  # dm03_id03_init
    0x167140: 0x1670B4,  # dm03_id03_move
    0x1671D0: 0x1671C4,  # dm03_id04_init
    0x167260: 0x1671C4,  # dm03_id04_move
    0x1672F0: 0x1672E4,  # dm03_id05_init
    0x1673C0: 0x1672E4,  # dm03_id05_move
    0x1675C0: 0x167434,  # dm03_id06_init
    0x167650: 0x167434,  # dm03_id06_move
    0x167710: 0x167704,  # dm03_id07_init
    0x1677A0: 0x167704,  # dm03_id07_move
    0x167830: 0x167824,  # dm03_id08_init
    0x1678F0: 0x167824,  # dm03_id08_move
    0x167990: 0x167984,  # dm03_id09_init
    0x167A10: 0x167984,  # dm03_id09_move
    0x167A60: 0x167A54,  # dm03_id0a_init
    0x167B80: 0x167A54,  # dm03_id0a_move
    0x167CA0: 0x167C94,  # dm03_id0b_init
    0x167D20: 0x167C94,  # dm03_id0b_move
    0x167DD0: 0x167DC4,  # dm03_id0c_init
    0x167FD0: 0x167DC4,  # dm03_id0c_move
    0x1680A0: 0x168094,  # dm03_id0d_init
    0x168290: 0x168094,  # dm03_id0d_move
    0x1682E0: 0x1682D4,  # dm03_id0e_init
    0x168350: 0x1682D4,  # dm03_id0e_move
    0x168470: 0x168464,  # dm03_id0f_init
    0x168520: 0x168464,  # dm03_id0f_move
    0x168600: 0x1685F4,  # dm03_id10_init
    0x1686B0: 0x1685F4,  # dm03_id10_move
    0x168780: 0x168774,  # dm03_id11_move
    0x168840: 0x168834,  # dm03_id12_init
    0x1688A0: 0x168834,  # dm03_id12_move
    0x1B6710: 0x1B6668,  # pl_sel_sub_grb (s84r loop)
    0x1B6670: 0x1B6668,  # pl_sel_sub_grv_ck (s84r loop)
    0x1B5450: 0x1B52C0,  # gr_sel_main (s84r loop)
    0x165700: 0x163138,  # dm02_move_016 (s84r loop)
    0x163120: 0x2D8130,  # dm02_move (s84r loop)
    0x1BE5D0: 0x2D8130,  # sel_item05 (s84r loop)
    0x1BE190: 0x2D8130,  # sel_item04 (s84r loop)
    0x1BD980: 0x2D8130,  # sel_item03 (s84r loop)
    0x1BD020: 0x2D8130,  # sel_item02 (s84r loop)
    0x1BA040: 0x2D8130,  # sel_item01 (s84r loop)
    0x1B53E0: 0x1B52C0,  # gr_sel_demo (s84r loop)
    0x1B5340: 0x1B52C0,  # gr_sel_init (s84r loop)
    0x1B5230: 0x1B4C9C,  # sel_main (s84r loop)
    0x1B4CB0: 0x1B4C9C,  # sel_init (s84r loop)
    0x2D70A0: 0x2D6E9C,  # select_main (s84r loop)
    0x2D6EB0: 0x2D6E9C,  # initialize (s84r loop)
    0x2D6E80: 0x2D6C74,  # game_root_main (s84r loop)
    0x19DFD0: 0x19DFB8,  # pl_move01 (s84r loop)
    0x2D6C90: 0x2D6C74,  # game_root_init (s84r loop)
    0x19DDF0: 0x19DDE8,  # pl_wait (s84r loop)
    0x19DFC0: 0x19DFB8,  # pl_move00 (s84r loop)
    0x19DFA0: 0x19DDE8,  # pl_move (s84r loop)
    0x153B20: 0x153458,  # cs_menu_005: cs_menu_move_jp__432 0x3819D0[5] (s84r3, from the table)
    0x153DF0: 0x153458,  # cs_menu_006: cs_menu_move_jp__432 0x3819D0[6] (s84r3, from the table)
    0x152000: 0x151DE4,  # cs_main_menu02: cs_main_menu_jmp__66 0x381950[2] (s84r3, from the table)
    0x152070: 0x151DE4,  # cs_main_menu03: cs_main_menu_jmp__66 0x381950[3] (s84r3, from the table)
    0x1523C0: 0x151DE4,  # cs_main_menu31: cs_main_menu_jmp__66 0x381950[4] (s84r3, from the table)
    0x1527E0: 0x151DE4,  # cs_main_menu04: cs_main_menu_jmp__66 0x381950[5] (s84r3, from the table)
    0x1528E0: 0x151DE4,  # cs_main_menu05: cs_main_menu_jmp__66 0x381950[6] (s84r3, from the table)
    0x152B40: 0x151DE4,  # cs_main_menu06: cs_main_menu_jmp__66 0x381950[7] (s84r3, from the table)
    0x152BD0: 0x151DE4,  # cs_main_menu08: cs_main_menu_jmp__66 0x381950[8] (s84r3, from the table)
    0x152C10: 0x151DE4,  # cs_main_menu09: cs_main_menu_jmp__66 0x381950[9] (s84r3, from the table)
    0x153EE0: 0x153458,  # cs_menu_007 (s84r loop)
    0x1538D0: 0x153458,  # cs_menu_002 (s84r loop)
    0x153960: 0x153458,  # cs_menu_003 (s84r loop)
    0x1539F0: 0x153458,  # cs_menu_004 (s84r loop)
    0x153510: 0x153458,  # cs_menu_001 (s84r loop)
    0x153460: 0x153458,  # cs_menu_000 (s84r loop)
    0x153440: 0x2D8130,  # cs_menu_move (s84r loop)
    0x151E50: 0x151DE4,  # cs_main_menu01 (s84r loop)
    0x1789E0: 0x2D7C04,  # draw_dm23 (s84r loop)
    0x151E30: 0x151DE4,  # cs_main_menu00 (s84r loop)
    0x178AE0: 0x2D7C04,  # draw_AdDemo (s84r loop)
    0x3587F0: 0x2D8130,  # dm15_00_00 (s84r loop)
    0x2D5EF0: 0x2D5CD4,  # demo_demo: main_demo_jmp__38 0x39A4B0[2] (s84r2, from the table)
    0x2D5F00: 0x2D5CD4,  # demo_play: main_demo_jmp__38[4] (s84r2, from the table)
    0x2D6460: 0x2D5CD4,  # demo_wait: main_demo_jmp__38[5] (Start forces state 5) (s84r2, from the table)
    0x2D6440: 0x2D5CD4,  # demo_pal: main_demo_jmp__38[10] (s84r2, from the table)
    0x2D64B0: 0x2D6484,  # demo_wait00: demo_wait_jmp__145 0x39A4E0[0], calls TitleLogoDispInit (s84r2, from the table)
    0x2D6520: 0x2D6484,  # demo_wait01: demo_wait_jmp__145[1] (s84r2, from the table)
    0x2D6640: 0x2D6484,  # demo_wait02: demo_wait_jmp__145[2] (s84r2, from the table)
    0x2BF3A0: 0x2BEF44,  # rank_demo03: rank_demo_jmp__38 0x395690[3] (s84r2, from the table)
    0x2BF340: 0x2BEF44,  # rank_demo02 (s84r loop)
    0x2FEDA0: 0x2FDA20,  # SJUNI_GetNumData (s84r loop)
    0x2EBC88: 0x2EC6FC,  # adxb_DefAddWr (s84r loop)
    0x2F1F18: 0x2EC694,  # adxsjd_get_wr (s84r loop)
    0x2FF0B0: 0x2F88EC,  # SJUNI_UngetChunk (s84r loop)
    0x2D8370: 0x2D820C,  # Pull_work_next (s84r loop)
    0x2BF120: 0x2BEF44,  # rank_demo01 (s84r loop)
    0x12AFE0: 0x12A0F8,  # flPS2AddMatrix_0000: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12B400: 0x12A0F8,  # flPS2AddMatrix_0001: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12B850: 0x12A0F8,  # flPS2AddMatrix_0002: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12BDB0: 0x12A0F8,  # flPS2AddMatrix_0003: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12C2B0: 0x12A0F8,  # flPS2AddMatrix_0005: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12C4E0: 0x12A0F8,  # flPS2AddMatrix_0006: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12C930: 0x12A0F8,  # flPS2AddMatrix_0007: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12CB90: 0x12A0F8,  # flPS2AddMatrix_0008: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12D020: 0x12A0F8,  # flPS2AddMatrix_0009: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12D2D0: 0x12A0F8,  # flPS2AddMatrix_000A: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12D790: 0x12A0F8,  # flPS2AddMatrix_000B: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12DA70: 0x12A0F8,  # flPS2AddMatrix_000C: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12DCB0: 0x12A0F8,  # flPS2AddMatrix_000D: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12E000: 0x12A0F8,  # flPS2AddMatrix_000E: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12E550: 0x12A0F8,  # flPS2AddMatrix_000F: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12E8C0: 0x12A0F8,  # flPS2AddMatrix_0010: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12EE40: 0x12A0F8,  # flPS2AddMatrix_0011: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12F1E0: 0x12A0F8,  # flPS2AddMatrix_0012: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12F7B0: 0x12A0F8,  # flPS2AddMatrix_0013: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x12FB90: 0x12A0F8,  # flPS2AddMatrix_0014: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x130190: 0x12A0F8,  # flPS2AddMatrix_0015: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x1305A0: 0x12A0F8,  # flPS2AddMatrix_0016: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x130950: 0x12A0F8,  # flPS2AddMatrix_0017: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x130D70: 0x12A0F8,  # flPS2AddMatrix_0018: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x1311A0: 0x12A0F8,  # flPS2AddMatrix_0019: flExecuteClay JALR via clay+0x40->+0x10 (s84r)
    0x16B210: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16B720: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16B900: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16B9F0: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16BA90: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16BAD0: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16BBF0: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16BCA0: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16C000: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16C160: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16C2A0: 0x16B1C8,  # dm08_id_jmp__254 0x384AD0 entry (dm08_mv JR, s84r)
    0x16B200: 0x16B1E4,  # dm08_id00_jmp[1] (dispatcher JR at +0x14, s84r)
    0x16B230: 0x16B224,  # dm08_id01_jmp[0] (dispatcher JR at +0x14, s84r)
    0x16B270: 0x16B224,  # dm08_id01_jmp[1] (dispatcher JR at +0x14, s84r)
    0x16B2E0: 0x16B294,  # dm08_id02_jmp[1] (dispatcher JR at +0x14, s84r)
    0x16B570: 0x16B494,  # dm08_id03_jmp[1] (dispatcher JR at +0x14, s84r)
    0x16B1F0: 0x16B1E4,  # dm08_id00_init (s84r loop)
    0x16B1D0: 0x16B1C8,  # dm08_id00 (s84r loop)
    0x16B2A0: 0x16B294,  # dm08_id02_init (s84r loop)
    0x16B280: 0x16B1C8,  # dm08_id02 (s84r loop)
    0x16B510: 0x16B494,  # dm08_id03_init (s84r loop)
    0x16B480: 0x16B1C8,  # dm08_id03 (s84r loop)
    0x16C380: 0x16B1C8,  # dm08_id0e (s84r loop)
    0x16B1B0: 0x2D8130,  # dm08_mv (s84r loop)
    0x1B9CC0: 0x2D8130,  # sel_item00 (s84r loop)
    0x2D8240: 0x2D820C,  # Pull_work_top (s84r loop)
    0x2BEF70: 0x2BEF44,  # rank_demo00 (s84r loop)
    0x2D6230: 0x2D5CD4,  # demo_rank (s84r loop)
    0x2C0450: 0x2C0934,  # screen_fade_out (s84r loop)
    0x1789B0: 0x2D7C04,  # draw_dm00 (s84r loop)
    0x2D6790: 0x2D8130,  # demo_spr_work_move (s84r loop)
    0x179710: 0x2D7CF4,  # draw_screen (s84r loop)
    0x2C03A0: 0x2C0934,  # screen_fade_in (s84r loop)
    0x2D82B0: 0x2D820C,  # Pull_work_end (s84r loop)
    0x2D62F0: 0x2D62E8,  # demo_adx00 via demo_adx_jmp__124 0x3F17F0[0] (tail JR, s84r)
    0x2D6390: 0x2D62E8,  # demo_adx01 via demo_adx_jmp__124 0x3F17F0[1]
    0x2D62D0: 0x2D5CD4,  # demo_adx (s80r2, MainDemo state 9)
    0x2D62B0: 0x2D5CD4,  # demo_acc
    0x2D6290: 0x2D5CD4,  # demo_flush
    0x2D6270: 0x2D5CD4,  # ngp_check
    0x345AC0: 0x344B7C,  # auto_load10
    0x2F0750: 0x2FFBDC,  # adxm_unlock_002F0750
    0x2F06D0: 0x2FFBB4,  # adxm_lock_002F06D0
    0x2F9710: 0x2F6700,  # dvCiEntryErrFunc
    0x2F9568: 0x2F6740,  # dvCiGetInterface
    0x2FAAD0: 0x2F6700,  # htCiEntryErrFunc
    0x2FA770: 0x2F6740,  # htCiGetInterface via addDevice
    0x2FEF48: 0x2FCE24,  # SJUNI_PutChunk via ps2rna_init_psj (s77r)
    0x2FE640: 0x2FD63C,  # SJRBF_GetNumData from PS2RNA_Create+0x2d4 (s77r)
    0x2F97A0: 0x2F72C4,  # dvCiGetFileSize from cvFsGetFileSize+0x94 (s77r)
    0x2F9890: 0x2F6C84,  # dvCiOpen from cvFsOpen+0xcc (s77r)
    0x2F9A28: 0x2F700C,  # dvCiSeek from cvFsSeek+0x34 (s77r)
    0x2F9AC0: 0x2F6FA4,  # dvCiTell from cvFsTell+0x34 (s77r)
    # s77r: CreateThread entry pointers (ee_thread_t +4), not JALR edges.
    0x2F08B0: 0x2F0C98,  # adxm_safe_proc, adxm_SetupSafeThrd
    0x2F0960: 0x2F0DA8,  # adxm_vsync_proc, adxm_SetupVsyncThrd
    0x2F09E8: 0x2F0E20,  # adxm_mwidle_proc, adxm_SetupMwIdleThrd
    0x1357C0: 0x13576C,  # interrupt, sceGsSyncVCallback handler (flInitialize, s77r)
    0x2F1580: 0x3001F8,  # ADXPS2_ExecServerEx from SVM_ExecSvrFunc+0x60 (s77r)
    0x2FAA50: 0x2F71A0,  # htCiExecServer from cvFsExecServer+0x38 (s77r)
    0x2F96B0: 0x2F71A0,  # dvCiExecServer from cvFsExecServer+0x38 (s77r)
    0x2FE690: 0x2F3084,  # SJRBF_GetChunk from adxstmf_stat_exec+0x1cc (s77r)
    0x2F9AF8: 0x2F7074,  # dvCiReqRd from cvFsReqRd+0x34 (s77r)
    0x2FF7C8: 0x2F923C,  # sjx_sndcbf from DTX_ExecHndl+0x94 (s77r)
    0x2FEE18: 0x2FF87C,  # SJUNI_GetChunk from sjx_sndcbf+0xb4 (s77r)
    0x2FD090: 0x2F923C,  # ps2rna_sndcbf from DTX_ExecHndl+0x94 (s77r)
    0x2F9CE8: 0x2F7200,  # dvCiGetStat from cvFsGetStat+0x38 (s77r)
    0x2FE7D8: 0x2F2F30,  # SJRBF_PutChunk from adxstmf_stat_exec+0x78 (s77r)
    0x2FE910: 0x2F2F48,  # SJRBF_UngetChunk from adxstmf_stat_exec+0x90 (s77r)
    0x2FF728: 0x2F920C,  # sjx_rcvcbf from DTX_ExecHndl+0x64 (s77r)
    0x2FD038: 0x2F920C,  # ps2rna_rcvcbf from DTX_ExecHndl+0x64 (s77r)
    0x2FE5D0: 0x2EF8D4,  # SJRBF_Destroy from adxf_CloseSjStm+0x54 (s77r)
    0x2F99D0: 0x2F6F3C,  # dvCiClose from cvFsClose+0x3c (s77r)
    0x1238C0: 0x1237B8,  # flPS2DmaInterrupt: AddDmacHandler handler from flPS2DmaInitControl+0x68 (s79r3)
    0x2D78C0: 0x2D7AB8,  # MainInit: main_loop_jmp__50[0] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x2D5CB0: 0x2D7AB8,  # MainDemo: main_loop_jmp__50[1] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x2D6C20: 0x2D7AB8,  # MainGame: main_loop_jmp__50[2] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x151DB0: 0x2D7AB8,  # MainMenu: main_loop_jmp__50[3] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x2D78E0: 0x2D78D8,  # init_system: IndirectJump from MainInit+0x18 (s79r3)
    0x2D7900: 0x2D78D8,  # init_exit: IndirectJump from MainInit+0x18 (s79r3)
    0x2D5DB0: 0x2D5CD4,  # demo_init: IndirectCall from MainDemo+0x24 (s79r3)
    0x2D6260: 0x2D5CD4,  # demo_auto: IndirectCall from MainDemo+0x24 (s79r3)
    0x345380: 0x344B7C,  # auto_load00: IndirectJump from auto_load+0x1c (s79r3)
    0x345C50: 0x344B7C,  # auto_load14: IndirectJump from auto_load+0x1c (s79r3)
    0x3453D0: 0x344B7C,  # auto_load01: IndirectJump from auto_load+0x1c (s79r3)
    0x345450: 0x344B7C,  # auto_load02: IndirectJump from auto_load+0x1c (s79r3)
    0x345500: 0x344B7C,  # auto_load03: IndirectJump from auto_load+0x1c (s79r3)
    0x345790: 0x344B7C,  # auto_load07: IndirectJump from auto_load+0x1c (s79r3)
}
# Reached from flInitialize's tail (s74r): leaf/guest-RAM flib bodies.
GUEST_FLIB = {0x124020, 0x123750, 0x134460, 0x1243B0, 0x135C00, 0x1269A0,
              0x124290, 0x124420, 0x124430, 0x127320, 0x127790, 0x135ED0,
              0x135EE0, 0x2D8BE0, 0x2D8D30,
              # s76r: flPS2GetSystemTmpBuff, bump over state+0x3E0/0x3E4 (guest RAM).
              0x124570,
              # s76r: flPS2DmaAddQueue, guest DMA queue under DI/EI (flPS2SendRenderState_ALPHA 0x127B9C).
              0x1237F0,
              # s76r: flSetRenderState (JAL main 0x145108) and its leaf math / GS packet callees.
              0x126A10, 0x1248F0, 0x1255F0, 0x125A60, 0x1275E0, 0x127BC0, 0x127C70,
              0x127300,  # flPS2SetClearColor: one store to 0x45F150
              # s76r: flmatrMakeProjection (JAL flSetRenderState) and leaf matrix/trig
              # callees over the guest matrix tables at 0x4553F0..0x455D30.
              0x1246E0, 0x124760, 0x124840, 0x124660, 0x125C30, 0x125CB0, 0x125830,
              0x1249E0, 0x124D50,  # flmatMakeViewport / flmatMakeClipViewport (flmatrMakeViewport)
              0x12A2B0,  # flCompactClay: `return 1` (JAL AR_free_model_all 0x143F50)
              # s79r: flCreateTextureFromTIM2_2 (JAL CS_InitLoad 0x13C42C, a1=4) and its fl
              # callees: flTexture/flPalette tables, guest VRAM list (flVramControl), VIF1
              # load-image packets queued via flPS2DmaAddQueue; mode 4 returns before VRAM/DMA
              # (flPS2CreateTextureHandle 0x131A70 -> 0x131B78). flLogOut stays a boundary.
              0x2DFFE0, 0x131BA0, 0x131860, 0x133640, 0x133540, 0x1335F0, 0x133DE0,
              0x131F30, 0x131CD0, 0x133710, 0x1245E0, 0x131E10, 0x131A20,
              0x123290, 0x122F00, 0x122FA0, 0x123230, 0x134890, 0x1349E0, 0x1345A0,
              0x1345E0, 0x1344C0, 0x134570,
              # s79r: mlPADGetALL pad helpers over flpad_adr/flpad_io_map/flpad_config (guest
              # RAM): VBlankInIrq 0x13C050 -> CS_IORead JAL 0x13BCE0 -> mlPADGetALL JAL
              # 0x2D8F08/0x2D8F14/0x2D8F54. flupdate_pad_stick_dir 0x2D9500 via flPADACRConf.
              0x2D95A0, 0x2D95F0, 0x2D8F80, 0x2D9500,
              # s79r: frame loop: flBeginRender/flEndRender store flPs2State+0x3D4 (1/2);
              # flClear 0x135DC0 queues flClear_prim via flpsAddQueue 0x1260B0 (guest DMA queue).
              0x126970, 0x126980, 0x135DC0, 0x1260B0,
              # s79r: leaf vector/matrix math over guest stack/tables: flmatMakeLookAt (JAL
              # 0x143764) + flvecOuter/InnerProduct; flvecrRotTransPers, flvecApplyMat(Trans), flRoundOff.
              0x1253B0, 0x125AF0, 0x125AC0, 0x125BB0, 0x1259B0, 0x125900, 0x125CA0,
              # s79r2: flFlip 0x1358F0 (JAL main 0x14518C) and its DMA callees from asm:
              # flPS2DmaSend 0x123C70 / flPS2GIFSetDma 0x123110 end in SDK sceDmaSend;
              # flPS2DmaWait spins on flPs2GIF/VIF1Control+0x14; TmpBuffFlush; SetMaterialDmaData.
              0x1358F0, 0x123C70, 0x123110, 0x123EA0, 0x1244D0, 0x1293A0,
              # s79r3: flPS2DmaInterrupt (DMAC handler, INDIRECT): clears the busy flags
              # flPS2DmaWait spins on and sends the next queued chain via sceDmaSend.
              0x1238C0,
              # s79r3: flCreateTextureFromMemory (auto_load path): same guest-RAM callees as
              # flCreateTextureFromTIM2_2 plus PaletteConvertRECtoNATIVE.
              0x1448D0,
              # s79r3: flLock/UnlockTexture/Palette (nfReload_Texture JAL 0x13CB6C): guest
              # tables + VIF1 packets; flPS2StoreImage 0x123690 reads VRAM back through SDK
              # sceGsExecStoreImage, i.e. PS2Recomp's GS VRAM (UNVERIFIED contents).
              0x132100, 0x132160, 0x132C30, 0x132C90, 0x132220, 0x132CF0, 0x123690,
              0x134860, 0x134520, 0x123000, 0x123280, 0x1230F0, 0x123630,
              # s79r3: flReloadTexture (JAL 0x13D130): guest VRAM list + queued VIF1 upload.
              0x133230, 0x134AB0, 0x134780,
              # s79r3: flps0F00 sprite draw (JAL 0x13D144) -> flpsAddQueue; TEX0/CLAMP, colour conv.
              0x126650, 0x127ED0, 0x127DD0,
              # s79r3: rest of the flps* draw family (flps0D00 JAL 0x13FA00): queue packets only.
              0x126180, 0x1264B0, 0x127D40, 0x127D60, 0x127DA0,
              # s84r: flReleasePaletteHandle (Palette_Init via demo_adx00): flPalette table,
              # flCTNum; flReleaseTextureHandle 0x131FA0 is the same over flTexture; flPS2DmaTerminate clears flPs2GIF/VIF1Control busy words, then
              # flPS2DmaWait/TmpBuffFlush (already guest).
              0x132050, 0x131FA0, 0x123F10,
              # s84r: flGetRenderState 0x1271C0 (rank_demo path): getter, jump table anon_252 over
              # flSystemRenderState/flMATRIX/flMATERIAL/flACRVIEWPORT; flPS2GetClearColor reads flPs2State.
              0x1271C0, 0x127310,
              # s84r: flCreateClayHandle 0x128130 (rank_demo path) subtree from asm: clay header
              # copy/size (flPS2GetClaySize/CreateClay/ConvClayData), shader params, material and
              # texture lists, VIF1 MSCNT/UNPACK + DMA tags into guest system buffers; no hardware
              # addresses or COP2. flReleaseClayHandle 0x12A1E0 mirrors the texture release.
              0x128130, 0x12A1E0, 0x1282E0, 0x1283D0, 0x128670, 0x12A2C0, 0x129BD0, 0x1293C0,
              0x129460, 0x129A90, 0x129B00, 0x123060, 0x1230B0, 0x129D30, 0x129D90,
              # s84r: flReleaseFrame 0x124380 tail-jumps to fmsReleaseFrame 0x137140 on flFMS
              # 0x45F1F0 (fms+0xC = frame[0]), the layout host guest_frame writes for flGetFrame.
              0x124380,
              # s84r: flCreate/ReleaseInitMotionSetHandle 0x125D00/0x125D80: byte copy into a
              # flPS2GetSystemMemoryHandle block / flPS2ReleaseSystemMemory (guest RAM only).
              0x125D00, 0x125D80,
              # s84r: flGetHierarchy/Num/Data 0x125DA0/0x126080/0x125F00: bone records in a guest
              # system buffer + pl matrix/vector math (plmatInit, plInitPostureHierarchy).
              0x125DA0, 0x126080, 0x125F00,
              # s84r: flmatSetTrans 0x124FF0 (JAL draw_work_model_sub 0x13D7AC): leaf matrix store.
              0x124FF0,
              # s84r: flExecuteClay 0x129E80 (JAL draw_work_model_sub 0x13D9B0) + flPS2RetouchMaterialTexData
              # 0x129930 / flPS2GetMLCLAY 0x128360: flPS2Clay/material tables and VIF1 packet queueing
              # only; VU1 execution of those packets in PS2Recomp UNVERIFIED.
              0x129E80, 0x129930, 0x128360,
              # s84r: flPS2AddMatrix_0000..0019 (INDIRECT from flExecuteClay 0x12A0F8) and callees:
              # VIF1 UNPACK/MSCALF codes, DMA NEXT tags, flmatTranspose, flmatMul33 (VU0 macro ops,
              # as in 42 already-generated sceVu0* bodies); packets into guest buffers only.
              0x12AFE0, 0x12B400, 0x12B850, 0x12BDB0, 0x12C2B0, 0x12C4E0, 0x12C930, 0x12CB90, 0x12D020, 0x12D2D0, 0x12D790, 0x12DA70, 0x12DCB0, 0x12E000, 0x12E550, 0x12E8C0, 0x12EE40, 0x12F1E0, 0x12F7B0, 0x12FB90, 0x130190, 0x1305A0, 0x130950, 0x130D70, 0x1311A0,
              0x122F40, 0x123040, 0x123080, 0x125550, 0x1256C0,
              # s84r: flmat* matrix builders reached from draw_work_model_sub 0x13D500 (flmatMakeScale/
              # MakeTrans/RotX/Y/Z/XYZ33/SetXYZ33) + flSinCos 0x125C40 (sinf/cosf): guest stack/tables only.
              # flUpdateSSPalette 0x122E00: flLock/UnlockPalette (guest) + plDrawPixel_3.
              0x124EA0, 0x124F60, 0x125000, 0x1250C0, 0x125190, 0x125250, 0x125350, 0x125C40,
              0x122E00,
              0x124300,  # s79r3: flMemcpy body for the host copy's non-RAM fallback (scratchpad)
              # P01: guest flib helpers reachable from stage_init / GameMainMove
              0x145210, 0x145250,  # flMeltTransInitialize, flMeltTransChangeData (guest struct setup)
              0x34C8D0, 0x34C8F0}  # flMISCGetSerialID, flMISCGetDate (RTC decode)


def inventory(directory):
    files = {}
    for f in pathlib.Path(directory).glob('*_0x*.cpp'):
        name, address = f.stem.rsplit('_0x', 1)
        try:
            files[int(address, 16)] = (name, f)
        except ValueError:
            continue  # not a generated function body
    seen, boundary, pending = set(), {}, ROOTS + FLINIT_CALLEES + list(INDIRECT)
    while pending:
        address = pending.pop()
        if address in seen:
            continue
        seen.add(address)
        if address not in files:
            continue
        name, path = files[address]
        if re.match(r'^fl[A-Z0-9]', name) and address not in GUEST_FLIB:
            boundary[address] = name
            continue
        text = path.read_text()
        edges = [int(a, 16) for a in re.findall(r'dispatchGuestBranch\(rdram, ctx, 0x([0-9a-fA-F]+)u', text)]
        edges += [int(a, 16) for a in re.findall(r'\b\w+_0x([0-9a-fA-F]+)\(rdram, ctx, runtime\)', text)]
        if not edges and address in ROOTS and address not in LEAF_ROOTS:
            # Roots are call-heavy (init, main loop): none found means the PS2Recomp output format
            # no longer matches the edge regexes and the closure would shrink silently (TD-034).
            raise ValueError(f'root {name} 0x{address:08X} yields no edges: check the generated call format')
        pending.extend(edges)
    return files, seen, boundary


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('generated')
    ap.add_argument('--json', action='store_true')
    args = ap.parse_args()
    files, seen, boundary = inventory(args.generated)
    missing = sorted(seen - files.keys())  # reached but no generated .cpp: fails at runtime
    if args.json:
        print(json.dumps({f'0x{a:08X}': n for a, n in sorted(boundary.items())}, indent=2))
        if missing:
            print('missing bodies: ' + ' '.join(f'0x{a:08X}' for a in missing), file=sys.stderr)
    else:
        print(f'direct init closure: {len(seen) - len(missing)} addresses; {len(boundary)} flib boundaries; '
              f'{len(missing)} missing bodies')
        for a, name in sorted(boundary.items()):
            print(f'{name} 0x{a:08X}')
        for a in missing:
            print(f'missing 0x{a:08X}')


if __name__ == '__main__':
    main()
