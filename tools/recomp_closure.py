#!/usr/bin/env python3
"""Inventory direct init edges in local PS2Recomp output; never copies guest code.

Stops at fl* boundaries and includes main's pre-loop callees only. Indirect
edges are intentionally not guessed: execution must stop on a missing target.
Address-taken edges (P52) are evidence, not guesses: an included body that builds
the exact start address of a generated function with lui + addiu/ori (e.g.
pshl00_set 0x29B3C4 -> pshl00_00_move 0x29B440, called later through a PLW move
pointer from Hitck_move 0x2D85AC) pulls that function in.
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
    # pl_sp_clr_jmp 0x392C30 called from pl_com_all_clr 0x267B34 (P02)
    0x267B60: 0x267B34,  # pl_command_clr: pl_sp_clr_jmp[0..23, 25..31, 33..47]
    0x2187D0: 0x267B34,  # pl18_command_clr: pl_sp_clr_jmp[24]
    0x232FE0: 0x267B34,  # pl20_command_clr: pl_sp_clr_jmp[32]
    0x19DFC0: 0x19DFB8,  # pl_move_jmp target from pl_move
    0x19DFD0: 0x19DFB8,  # pl_move_jmp target from pl_move
    0x19E010: 0x19DFB8,  # pl_move_jmp target from pl_move
    0x1C2920: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1C37B0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1C5390: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1C5E90: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1C87F0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1C9CE0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1CB310: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1CBE70: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1CD580: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1CE370: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1D1610: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1D21B0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1D41C0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1D4AD0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1D71D0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1D7900: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1DA7A0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1DB350: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1DF320: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1DFB50: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1E1A00: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1E2A00: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1E5F70: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1E6CB0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1E9D90: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1EA5A0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1EE0C0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1EE9C0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1F2160: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1F2E50: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1F6C60: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1F7840: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1FA6C0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1FB270: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x1FE8F0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x1FFA00: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x201F10: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x202B10: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x204680: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x2050A0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x207970: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x2082D0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x20A4E0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x20ADA0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x20DC50: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x20E990: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x210620: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x211420: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x214C90: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x2156C0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x218850: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x219330: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x21BD80: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x21C950: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x220250: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x220F00: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x2237E0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x224300: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x2270A0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x2279F0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x22A5B0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x22ADE0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x22DE00: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x22E6D0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x2309B0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x2312A0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x233040: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x233B20: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x236090: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x236AE0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x238BD0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x239810: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x23B340: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x23C250: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x2403D0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x240C30: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x243650: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x244140: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x246C50: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x247AC0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x249570: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x24A100: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x24B2B0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x24C130: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x24F5D0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x250450: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x253120: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x253E30: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x2553B0: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x256CF0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x258E70: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x259990: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x25CE80: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x25D730: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x261220: 0x273390,  # pl_init_jmp character init target from pl_init_set
    0x2627C0: 0x273E30,  # pl_sp_ck_jmp character special move check from pl_sp_ck_sub
    0x268620: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x26CE30: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x26F980: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x26FCB0: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x270070: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x270250: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x2703C0: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x270530: 0x267C5C,  # pl_move_tbl target from pl_move_sub
    0x2D86C0: 0x2D8690,  # Pull_hitck_jmp target from Pull_hitck
    0x2D8720: 0x2D8690,  # Pull_hitck_jmp target from Pull_hitck
    0x2D8790: 0x2D8690,  # Pull_hitck_jmp target from Pull_hitck
    0x2D87E0: 0x2D8690,  # Pull_hitck_jmp target from Pull_hitck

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
    0x345790: 0x344B7C,  # auto_load07: IndirectJump from auto_load+0x1c (s79r3)    0x1C3020: 0x26AF50,  # pl_mv05_jmp[0]: 0x392570
    0x1C5970: 0x26AF50,  # pl_mv05_jmp[1]: 0x392570
    0x1C9170: 0x26AF50,  # pl_mv05_jmp[2]: 0x392570
    0x1CB660: 0x26AF50,  # pl_mv05_jmp[3]: 0x392570
    0x1CDD80: 0x26AF50,  # pl_mv05_jmp[4]: 0x392570
    0x1D1920: 0x26AF50,  # pl_mv05_jmp[5]: 0x392570
    0x1D4390: 0x26AF50,  # pl_mv05_jmp[6]: 0x392570
    0x1D7370: 0x26AF50,  # pl_mv05_jmp[7]: 0x392570
    0x1DAB40: 0x26AF50,  # pl_mv05_jmp[8]: 0x392570
    0x1DF5E0: 0x26AF50,  # pl_mv05_jmp[9]: 0x392570
    0x1E22E0: 0x26AF50,  # pl_mv05_jmp[10]: 0x392570
    0x1E6680: 0x26AF50,  # pl_mv05_jmp[11]: 0x392570
    0x1EA0B0: 0x26AF50,  # pl_mv05_jmp[12]: 0x392570
    0x1EE2B0: 0x26AF50,  # pl_mv05_jmp[13]: 0x392570
    0x1F2580: 0x26AF50,  # pl_mv05_jmp[14]: 0x392570
    0x1F6F50: 0x26AF50,  # pl_mv05_jmp[15]: 0x392570
    0x1FAC60: 0x26AF50,  # pl_mv05_jmp[16]: 0x392570
    0x1FF3E0: 0x26AF50,  # pl_mv05_jmp[17]: 0x392570
    0x202540: 0x26AF50,  # pl_mv05_jmp[18]: 0x392570
    0x204B00: 0x26AF50,  # pl_mv05_jmp[19]: 0x392570
    0x207CB0: 0x26AF50,  # pl_mv05_jmp[20]: 0x392570
    0x20A820: 0x26AF50,  # pl_mv05_jmp[21]: 0x392570
    0x20E2C0: 0x26AF50,  # pl_mv05_jmp[22]: 0x392570
    0x210F20: 0x26AF50,  # pl_mv05_jmp[23]: 0x392570
    0x215130: 0x26AF50,  # pl_mv05_jmp[24]: 0x392570
    0x218E40: 0x26AF50,  # pl_mv05_jmp[25]: 0x392570
    0x21C460: 0x26AF50,  # pl_mv05_jmp[26]: 0x392570
    0x220630: 0x26AF50,  # pl_mv05_jmp[27]: 0x392570
    0x223CB0: 0x26AF50,  # pl_mv05_jmp[28]: 0x392570
    0x2273B0: 0x26AF50,  # pl_mv05_jmp[29]: 0x392570
    0x22A7D0: 0x26AF50,  # pl_mv05_jmp[30]: 0x392570
    0x22E0B0: 0x26AF50,  # pl_mv05_jmp[31]: 0x392570
    0x230BF0: 0x26AF50,  # pl_mv05_jmp[32]: 0x392570
    0x2336B0: 0x26AF50,  # pl_mv05_jmp[33]: 0x392570
    0x2364F0: 0x26AF50,  # pl_mv05_jmp[34]: 0x392570
    0x2392A0: 0x26AF50,  # pl_mv05_jmp[35]: 0x392570
    0x23B880: 0x26AF50,  # pl_mv05_jmp[36]: 0x392570
    0x240650: 0x26AF50,  # pl_mv05_jmp[37]: 0x392570
    0x2438B0: 0x26AF50,  # pl_mv05_jmp[38]: 0x392570
    0x2472D0: 0x26AF50,  # pl_mv05_jmp[39]: 0x392570
    0x2499B0: 0x26AF50,  # pl_mv05_jmp[40]: 0x392570
    0x24BAE0: 0x26AF50,  # pl_mv05_jmp[41]: 0x392570
    0x24FE00: 0x26AF50,  # pl_mv05_jmp[42]: 0x392570
    0x2536E0: 0x26AF50,  # pl_mv05_jmp[43]: 0x392570
    0x255D10: 0x26AF50,  # pl_mv05_jmp[44]: 0x392570
    0x2591B0: 0x26AF50,  # pl_mv05_jmp[45]: 0x392570
    0x25D240: 0x26AF50,  # pl_mv05_jmp[46]: 0x392570
    0x262100: 0x26AF50,  # pl_mv05_jmp[47]: 0x392570
    0x1C3F00: 0x26B920,  # pl_mv08_jmp[0]: 0x392630
    0x1C6720: 0x26B920,  # pl_mv08_jmp[1]: 0x392630
    0x1CA240: 0x26B920,  # pl_mv08_jmp[2]: 0x392630
    0x1CC3E0: 0x26B920,  # pl_mv08_jmp[3]: 0x392630
    0x1CE970: 0x26B920,  # pl_mv08_jmp[4]: 0x392630
    0x1D2D30: 0x26B920,  # pl_mv08_jmp[5]: 0x392630
    0x1D5090: 0x26B920,  # pl_mv08_jmp[6]: 0x392630
    0x1D7FF0: 0x26B920,  # pl_mv08_jmp[7]: 0x392630
    0x1DBAD0: 0x26B920,  # pl_mv08_jmp[8]: 0x392630
    0x1E02C0: 0x26B920,  # pl_mv08_jmp[9]: 0x392630
    0x1E33A0: 0x26B920,  # pl_mv08_jmp[10]: 0x392630
    0x1E74F0: 0x26B920,  # pl_mv08_jmp[11]: 0x392630
    0x1EAD50: 0x26B920,  # pl_mv08_jmp[12]: 0x392630
    0x1EF6E0: 0x26B920,  # pl_mv08_jmp[13]: 0x392630
    0x1F3770: 0x26B920,  # pl_mv08_jmp[14]: 0x392630
    0x1F8450: 0x26B920,  # pl_mv08_jmp[15]: 0x392630
    0x1FBB70: 0x26B920,  # pl_mv08_jmp[16]: 0x392630
    0x200100: 0x26B920,  # pl_mv08_jmp[17]: 0x392630
    0x203180: 0x26B920,  # pl_mv08_jmp[18]: 0x392630
    0x205850: 0x26B920,  # pl_mv08_jmp[19]: 0x392630
    0x208B20: 0x26B920,  # pl_mv08_jmp[20]: 0x392630
    0x20B600: 0x26B920,  # pl_mv08_jmp[21]: 0x392630
    0x20F110: 0x26B920,  # pl_mv08_jmp[22]: 0x392630
    0x211C20: 0x26B920,  # pl_mv08_jmp[23]: 0x392630
    0x216150: 0x26B920,  # pl_mv08_jmp[24]: 0x392630
    0x219A80: 0x26B920,  # pl_mv08_jmp[25]: 0x392630
    0x21D210: 0x26B920,  # pl_mv08_jmp[26]: 0x392630
    0x221790: 0x26B920,  # pl_mv08_jmp[27]: 0x392630
    0x224B20: 0x26B920,  # pl_mv08_jmp[28]: 0x392630
    0x2280F0: 0x26B920,  # pl_mv08_jmp[29]: 0x392630
    0x22B780: 0x26B920,  # pl_mv08_jmp[30]: 0x392630
    0x22ED10: 0x26B920,  # pl_mv08_jmp[31]: 0x392630
    0x231CE0: 0x26B920,  # pl_mv08_jmp[32]: 0x392630
    0x234350: 0x26B920,  # pl_mv08_jmp[33]: 0x392630
    0x237220: 0x26B920,  # pl_mv08_jmp[34]: 0x392630
    0x239E40: 0x26B920,  # pl_mv08_jmp[35]: 0x392630
    0x23CC10: 0x26B920,  # pl_mv08_jmp[36]: 0x392630
    0x241680: 0x26B920,  # pl_mv08_jmp[37]: 0x392630
    0x244A10: 0x26B920,  # pl_mv08_jmp[38]: 0x392630
    0x248230: 0x26B920,  # pl_mv08_jmp[39]: 0x392630
    0x24A6A0: 0x26B920,  # pl_mv08_jmp[40]: 0x392630
    0x24CAD0: 0x26B920,  # pl_mv08_jmp[41]: 0x392630
    0x251130: 0x26B920,  # pl_mv08_jmp[42]: 0x392630
    0x2543F0: 0x26B920,  # pl_mv08_jmp[43]: 0x392630
    0x257510: 0x26B920,  # pl_mv08_jmp[44]: 0x392630
    0x25A760: 0x26B920,  # pl_mv08_jmp[45]: 0x392630
    0x25E410: 0x26B920,  # pl_mv08_jmp[46]: 0x392630
    0x263040: 0x26B920,  # pl_mv08_jmp[47]: 0x392630
    0x1C5230: 0x26BF00,  # pl_move2_jmp[0]: 0x3926f0
    0x1C83B0: 0x26BF00,  # pl_move2_jmp[1]: 0x3926f0
    0x1CAF10: 0x26BF00,  # pl_move2_jmp[2]: 0x3926f0
    0x1CCFF0: 0x26BF00,  # pl_move2_jmp[3]: 0x3926f0
    0x1D1010: 0x26BF00,  # pl_move2_jmp[4]: 0x3926f0
    0x1D3EA0: 0x26BF00,  # pl_move2_jmp[5]: 0x3926f0
    0x1D6EA0: 0x26BF00,  # pl_move2_jmp[6]: 0x3926f0
    0x1DA020: 0x26BF00,  # pl_move2_jmp[7]: 0x3926f0
    0x1DED30: 0x26BF00,  # pl_move2_jmp[8]: 0x3926f0
    0x1E1730: 0x26BF00,  # pl_move2_jmp[9]: 0x3926f0
    0x1E5CC0: 0x26BF00,  # pl_move2_jmp[10]: 0x3926f0
    0x1E97D0: 0x26BF00,  # pl_move2_jmp[11]: 0x3926f0
    0x1ED6F0: 0x26BF00,  # pl_move2_jmp[12]: 0x3926f0
    0x1F1FB0: 0x26BF00,  # pl_move2_jmp[13]: 0x3926f0
    0x1F6620: 0x26BF00,  # pl_move2_jmp[14]: 0x3926f0
    0x1FA550: 0x26BF00,  # pl_move2_jmp[15]: 0x3926f0
    0x1FE5F0: 0x26BF00,  # pl_move2_jmp[16]: 0x3926f0
    0x201D60: 0x26BF00,  # pl_move2_jmp[17]: 0x3926f0
    0x2043F0: 0x26BF00,  # pl_move2_jmp[18]: 0x3926f0
    0x2077E0: 0x26BF00,  # pl_move2_jmp[19]: 0x3926f0
    0x20A0A0: 0x26BF00,  # pl_move2_jmp[20]: 0x3926f0
    0x20DA30: 0x26BF00,  # pl_move2_jmp[21]: 0x3926f0
    0x210390: 0x26BF00,  # pl_move2_jmp[22]: 0x3926f0
    0x214940: 0x26BF00,  # pl_move2_jmp[23]: 0x3926f0
    0x2184D0: 0x26BF00,  # pl_move2_jmp[24]: 0x3926f0
    0x21BAE0: 0x26BF00,  # pl_move2_jmp[25]: 0x3926f0
    0x220090: 0x26BF00,  # pl_move2_jmp[26]: 0x3926f0
    0x223150: 0x26BF00,  # pl_move2_jmp[27]: 0x3926f0
    0x226A20: 0x26BF00,  # pl_move2_jmp[28]: 0x3926f0
    0x229FE0: 0x26BF00,  # pl_move2_jmp[29]: 0x3926f0
    0x22D7E0: 0x26BF00,  # pl_move2_jmp[30]: 0x3926f0
    0x230800: 0x26BF00,  # pl_move2_jmp[31]: 0x3926f0
    0x232DD0: 0x26BF00,  # pl_move2_jmp[32]: 0x3926f0
    0x235E70: 0x26BF00,  # pl_move2_jmp[33]: 0x3926f0
    0x2388B0: 0x26BF00,  # pl_move2_jmp[34]: 0x3926f0
    0x23AFB0: 0x26BF00,  # pl_move2_jmp[35]: 0x3926f0
    0x2400E0: 0x26BF00,  # pl_move2_jmp[36]: 0x3926f0
    0x243470: 0x26BF00,  # pl_move2_jmp[37]: 0x3926f0
    0x246900: 0x26BF00,  # pl_move2_jmp[38]: 0x3926f0
    0x2493F0: 0x26BF00,  # pl_move2_jmp[39]: 0x3926f0
    0x24B110: 0x26BF00,  # pl_move2_jmp[40]: 0x3926f0
    0x24F370: 0x26BF00,  # pl_move2_jmp[41]: 0x3926f0
    0x252F20: 0x26BF00,  # pl_move2_jmp[42]: 0x3926f0
    0x2551F0: 0x26BF00,  # pl_move2_jmp[43]: 0x3926f0
    0x258D10: 0x26BF00,  # pl_move2_jmp[44]: 0x3926f0
    0x25CCD0: 0x26BF00,  # pl_move2_jmp[45]: 0x3926f0
    0x260F80: 0x26BF00,  # pl_move2_jmp[46]: 0x3926f0
    0x265FB0: 0x26BF00,  # pl_move2_jmp[47]: 0x3926f0
    0x1C2930: 0x270230,  # pl_move4_jmp[0]: 0x3927b0
    0x1C53A0: 0x270230,  # pl_move4_jmp[1]: 0x3927b0
    0x1C8800: 0x270230,  # pl_move4_jmp[2]: 0x3927b0
    0x1CB320: 0x270230,  # pl_move4_jmp[3]: 0x3927b0
    0x1CD590: 0x270230,  # pl_move4_jmp[4]: 0x3927b0
    0x1D1620: 0x270230,  # pl_move4_jmp[5]: 0x3927b0
    0x1D41D0: 0x270230,  # pl_move4_jmp[6]: 0x3927b0
    0x1D71E0: 0x270230,  # pl_move4_jmp[7]: 0x3927b0
    0x1DA440: 0x270230,  # pl_move4_jmp[8]: 0x3927b0
    0x1DF330: 0x270230,  # pl_move4_jmp[9]: 0x3927b0
    0x1E1A10: 0x270230,  # pl_move4_jmp[10]: 0x3927b0
    0x1E5F80: 0x270230,  # pl_move4_jmp[11]: 0x3927b0
    0x1E9DA0: 0x270230,  # pl_move4_jmp[12]: 0x3927b0
    0x1EE0F0: 0x270230,  # pl_move4_jmp[13]: 0x3927b0
    0x1F21C0: 0x270230,  # pl_move4_jmp[14]: 0x3927b0
    0x1F6C70: 0x270230,  # pl_move4_jmp[15]: 0x3927b0
    0x1FA6D0: 0x270230,  # pl_move4_jmp[16]: 0x3927b0
    0x1FE900: 0x270230,  # pl_move4_jmp[17]: 0x3927b0
    0x201F20: 0x270230,  # pl_move4_jmp[18]: 0x3927b0
    0x204690: 0x270230,  # pl_move4_jmp[19]: 0x3927b0
    0x207980: 0x270230,  # pl_move4_jmp[20]: 0x3927b0
    0x20A4F0: 0x270230,  # pl_move4_jmp[21]: 0x3927b0
    0x20DC60: 0x270230,  # pl_move4_jmp[22]: 0x3927b0
    0x210650: 0x270230,  # pl_move4_jmp[23]: 0x3927b0
    0x214CA0: 0x270230,  # pl_move4_jmp[24]: 0x3927b0
    0x218860: 0x270230,  # pl_move4_jmp[25]: 0x3927b0
    0x21BD90: 0x270230,  # pl_move4_jmp[26]: 0x3927b0
    0x2202C0: 0x270230,  # pl_move4_jmp[27]: 0x3927b0
    0x2237F0: 0x270230,  # pl_move4_jmp[28]: 0x3927b0
    0x2270B0: 0x270230,  # pl_move4_jmp[29]: 0x3927b0
    0x22A370: 0x270230,  # pl_move4_jmp[30]: 0x3927b0
    0x22DE10: 0x270230,  # pl_move4_jmp[31]: 0x3927b0
    0x2309C0: 0x270230,  # pl_move4_jmp[32]: 0x3927b0
    0x233050: 0x270230,  # pl_move4_jmp[33]: 0x3927b0
    0x2360A0: 0x270230,  # pl_move4_jmp[34]: 0x3927b0
    0x238BE0: 0x270230,  # pl_move4_jmp[35]: 0x3927b0
    0x23B350: 0x270230,  # pl_move4_jmp[36]: 0x3927b0
    0x2403E0: 0x270230,  # pl_move4_jmp[37]: 0x3927b0
    0x243660: 0x270230,  # pl_move4_jmp[38]: 0x3927b0
    0x246C60: 0x270230,  # pl_move4_jmp[39]: 0x3927b0
    0x249580: 0x270230,  # pl_move4_jmp[40]: 0x3927b0
    0x24B2C0: 0x270230,  # pl_move4_jmp[41]: 0x3927b0
    0x24F5E0: 0x270230,  # pl_move4_jmp[42]: 0x3927b0
    0x253130: 0x270230,  # pl_move4_jmp[43]: 0x3927b0
    0x2553F0: 0x270230,  # pl_move4_jmp[44]: 0x3927b0
    0x258EC0: 0x270230,  # pl_move4_jmp[45]: 0x3927b0
    0x25CEA0: 0x270230,  # pl_move4_jmp[46]: 0x3927b0
    0x261250: 0x270230,  # pl_move4_jmp[47]: 0x3927b0
    0x270270: 0x270400,  # pl_move5_jmp[0]: 0x392870
    0x261860: 0x270400,  # pl_move5_jmp[47]: 0x392870
    0x1C29D0: 0x27064C,  # pl_move7_jmp[0]: 0x392930
    0x1C54C0: 0x27064C,  # pl_move7_jmp[1]: 0x392930
    0x1C88F0: 0x27064C,  # pl_move7_jmp[2]: 0x392930
    0x1CB3C0: 0x27064C,  # pl_move7_jmp[3]: 0x392930
    0x1CD640: 0x27064C,  # pl_move7_jmp[4]: 0x392930
    0x1D1810: 0x27064C,  # pl_move7_jmp[5]: 0x392930
    0x1D4270: 0x27064C,  # pl_move7_jmp[6]: 0x392930
    0x1D7280: 0x27064C,  # pl_move7_jmp[7]: 0x392930
    0x1DA7E0: 0x27064C,  # pl_move7_jmp[8]: 0x392930
    0x1DF4A0: 0x27064C,  # pl_move7_jmp[9]: 0x392930
    0x1E1B20: 0x27064C,  # pl_move7_jmp[10]: 0x392930
    0x1E6280: 0x27064C,  # pl_move7_jmp[11]: 0x392930
    0x1E9E50: 0x27064C,  # pl_move7_jmp[12]: 0x392930
    0x1EE1D0: 0x27064C,  # pl_move7_jmp[13]: 0x392930
    0x1F23F0: 0x27064C,  # pl_move7_jmp[14]: 0x392930
    0x1F6D70: 0x27064C,  # pl_move7_jmp[15]: 0x392930
    0x1FA7E0: 0x27064C,  # pl_move7_jmp[16]: 0x392930
    0x1FEBA0: 0x27064C,  # pl_move7_jmp[17]: 0x392930
    0x202040: 0x27064C,  # pl_move7_jmp[18]: 0x392930
    0x204740: 0x27064C,  # pl_move7_jmp[19]: 0x392930
    0x207A30: 0x27064C,  # pl_move7_jmp[20]: 0x392930
    0x20A5A0: 0x27064C,  # pl_move7_jmp[21]: 0x392930
    0x20DD10: 0x27064C,  # pl_move7_jmp[22]: 0x392930
    0x210A20: 0x27064C,  # pl_move7_jmp[23]: 0x392930
    0x214D50: 0x27064C,  # pl_move7_jmp[24]: 0x392930
    0x218910: 0x27064C,  # pl_move7_jmp[25]: 0x392930
    0x21BFD0: 0x27064C,  # pl_move7_jmp[26]: 0x392930
    0x220460: 0x27064C,  # pl_move7_jmp[27]: 0x392930
    0x223980: 0x27064C,  # pl_move7_jmp[28]: 0x392930
    0x227280: 0x27064C,  # pl_move7_jmp[29]: 0x392930
    0x22A640: 0x27064C,  # pl_move7_jmp[30]: 0x392930
    0x22DF50: 0x27064C,  # pl_move7_jmp[31]: 0x392930
    0x230B10: 0x27064C,  # pl_move7_jmp[32]: 0x392930
    0x2331C0: 0x27064C,  # pl_move7_jmp[33]: 0x392930
    0x236150: 0x27064C,  # pl_move7_jmp[34]: 0x392930
    0x238D10: 0x27064C,  # pl_move7_jmp[35]: 0x392930
    0x23B530: 0x27064C,  # pl_move7_jmp[36]: 0x392930
    0x240520: 0x27064C,  # pl_move7_jmp[37]: 0x392930
    0x243710: 0x27064C,  # pl_move7_jmp[38]: 0x392930
    0x246D10: 0x27064C,  # pl_move7_jmp[39]: 0x392930
    0x249770: 0x27064C,  # pl_move7_jmp[40]: 0x392930
    0x24B780: 0x27064C,  # pl_move7_jmp[41]: 0x392930
    0x24F930: 0x27064C,  # pl_move7_jmp[42]: 0x392930
    0x253300: 0x27064C,  # pl_move7_jmp[43]: 0x392930
    0x255650: 0x27064C,  # pl_move7_jmp[44]: 0x392930
    0x259050: 0x27064C,  # pl_move7_jmp[45]: 0x392930
    0x25D010: 0x27064C,  # pl_move7_jmp[46]: 0x392930
    0x261BB0: 0x27064C,  # pl_move7_jmp[47]: 0x392930
    0x1C35D0: 0x2713B4,  # pl_jatck_jmp[0]: 0x392ab0
    0x1C5CB0: 0x2713B4,  # pl_jatck_jmp[1]: 0x392ab0
    0x1C97D0: 0x2713B4,  # pl_jatck_jmp[2]: 0x392ab0
    0x1CBC90: 0x2713B4,  # pl_jatck_jmp[3]: 0x392ab0
    0x1CE0D0: 0x2713B4,  # pl_jatck_jmp[4]: 0x392ab0
    0x1D1E00: 0x2713B4,  # pl_jatck_jmp[5]: 0x392ab0
    0x1D4720: 0x2713B4,  # pl_jatck_jmp[6]: 0x392ab0
    0x1D7720: 0x2713B4,  # pl_jatck_jmp[7]: 0x392ab0
    0x1DB170: 0x2713B4,  # pl_jatck_jmp[8]: 0x392ab0
    0x1DF970: 0x2713B4,  # pl_jatck_jmp[9]: 0x392ab0
    0x1E2810: 0x2713B4,  # pl_jatck_jmp[10]: 0x392ab0
    0x1E69E0: 0x2713B4,  # pl_jatck_jmp[11]: 0x392ab0
    0x1EA3C0: 0x2713B4,  # pl_jatck_jmp[12]: 0x392ab0
    0x1EE760: 0x2713B4,  # pl_jatck_jmp[13]: 0x392ab0
    0x1F2BA0: 0x2713B4,  # pl_jatck_jmp[14]: 0x392ab0
    0x1F75F0: 0x2713B4,  # pl_jatck_jmp[15]: 0x392ab0
    0x1FB040: 0x2713B4,  # pl_jatck_jmp[16]: 0x392ab0
    0x1FF7F0: 0x2713B4,  # pl_jatck_jmp[17]: 0x392ab0
    0x202930: 0x2713B4,  # pl_jatck_jmp[18]: 0x392ab0
    0x204E20: 0x2713B4,  # pl_jatck_jmp[19]: 0x392ab0
    0x2080F0: 0x2713B4,  # pl_jatck_jmp[20]: 0x392ab0
    0x20ABC0: 0x2713B4,  # pl_jatck_jmp[21]: 0x392ab0
    0x20E7B0: 0x2713B4,  # pl_jatck_jmp[22]: 0x392ab0
    0x211240: 0x2713B4,  # pl_jatck_jmp[23]: 0x392ab0
    0x2154C0: 0x2713B4,  # pl_jatck_jmp[24]: 0x392ab0
    0x219150: 0x2713B4,  # pl_jatck_jmp[25]: 0x392ab0
    0x21C770: 0x2713B4,  # pl_jatck_jmp[26]: 0x392ab0
    0x220CA0: 0x2713B4,  # pl_jatck_jmp[27]: 0x392ab0
    0x224120: 0x2713B4,  # pl_jatck_jmp[28]: 0x392ab0
    0x227810: 0x2713B4,  # pl_jatck_jmp[29]: 0x392ab0
    0x22AC00: 0x2713B4,  # pl_jatck_jmp[30]: 0x392ab0
    0x22E4C0: 0x2713B4,  # pl_jatck_jmp[31]: 0x392ab0
    0x230F30: 0x2713B4,  # pl_jatck_jmp[32]: 0x392ab0
    0x2339B0: 0x2713B4,  # pl_jatck_jmp[33]: 0x392ab0
    0x236900: 0x2713B4,  # pl_jatck_jmp[34]: 0x392ab0
    0x239620: 0x2713B4,  # pl_jatck_jmp[35]: 0x392ab0
    0x23C020: 0x2713B4,  # pl_jatck_jmp[36]: 0x392ab0
    0x240A50: 0x2713B4,  # pl_jatck_jmp[37]: 0x392ab0
    0x243EF0: 0x2713B4,  # pl_jatck_jmp[38]: 0x392ab0
    0x2478E0: 0x2713B4,  # pl_jatck_jmp[39]: 0x392ab0
    0x249F20: 0x2713B4,  # pl_jatck_jmp[40]: 0x392ab0
    0x24BF50: 0x2713B4,  # pl_jatck_jmp[41]: 0x392ab0
    0x250270: 0x2713B4,  # pl_jatck_jmp[42]: 0x392ab0
    0x253C50: 0x2713B4,  # pl_jatck_jmp[43]: 0x392ab0
    0x256A00: 0x2713B4,  # pl_jatck_jmp[44]: 0x392ab0
    0x259740: 0x2713B4,  # pl_jatck_jmp[45]: 0x392ab0
    0x25D550: 0x2713B4,  # pl_jatck_jmp[46]: 0x392ab0
    0x262570: 0x2713B4,  # pl_jatck_jmp[47]: 0x392ab0
    0x2687A0: 0x268770,  # pl_mv_sub_tbl[0]: 0x392180
    0x268D20: 0x268770,  # pl_mv_sub_tbl[1]: 0x392180
    0x269360: 0x268770,  # pl_mv_sub_tbl[2]: 0x392180
    0x269A60: 0x268770,  # pl_mv_sub_tbl[3]: 0x392180
    0x26A9C0: 0x268770,  # pl_mv_sub_tbl[4]: 0x392180
    0x26AE60: 0x268770,  # pl_mv_sub_tbl[5]: 0x392180
    0x26B010: 0x268770,  # pl_mv_sub_tbl[6]: 0x392180
    0x26B8D0: 0x268770,  # pl_mv_sub_tbl[7]: 0x392180
    0x26B8E0: 0x268770,  # pl_mv_sub_tbl[8]: 0x392180
    0x26B970: 0x268770,  # pl_mv_sub_tbl[9]: 0x392180
    0x26B980: 0x268770,  # pl_mv_sub_tbl[10]: 0x392180
    0x26B9C0: 0x268770,  # pl_mv_sub_tbl[11]: 0x392180
    0x26BB60: 0x268770,  # pl_mv_sub_tbl[12]: 0x392180
    0x26BD60: 0x268770,  # pl_mv_sub_tbl[13]: 0x392180
    0x26C210: 0x268770,  # pl_mv_sub_tbl[14]: 0x392180
    0x26C6A0: 0x268770,  # pl_mv_sub_tbl[15]: 0x392180
    0x26C860: 0x268770,  # pl_mv_sub_tbl[16]: 0x392180
    0x26C8B0: 0x268770,  # pl_mv_sub_tbl[17]: 0x392180
    0x26CA00: 0x268770,  # pl_mv_sub_tbl[18]: 0x392180
    0x26CD70: 0x268770,  # pl_mv_sub_tbl[19]: 0x392180
    0x26CE80: 0x26CE58,  # pl_mv01_tbl[0]: 0x3922c0
    0x26DCE0: 0x26CE58,  # pl_mv01_tbl[1]: 0x3922c0
    0x26F3F0: 0x26CE58,  # pl_mv01_tbl[2]: 0x3922c0
    0x26CEA0: 0x26CE58,  # pl_mv01_tbl[4]: 0x3922c0
    0x26DB40: 0x26CE58,  # pl_mv01_tbl[5]: 0x3922c0
    0x26DC00: 0x26CE58,  # pl_mv01_tbl[6]: 0x3922c0
    0x26CF30: 0x26CF10,  # pl_mv02_tbl[0]: 0x3922e0
    0x26D000: 0x26CF10,  # pl_mv02_tbl[12]: 0x3922e0
    0x26D0E0: 0x26CF10,  # pl_mv02_tbl[13]: 0x3922e0
    0x26D0C0: 0x26CF10,  # pl_mv02_tbl[14]: 0x3922e0
    0x26D430: 0x26CF10,  # pl_mv02_tbl[15]: 0x3922e0
    0x26D0D0: 0x26CF10,  # pl_mv02_tbl[18]: 0x3922e0
    0x26D480: 0x26CF10,  # pl_mv02_tbl[19]: 0x3922e0
    0x26DD70: 0x26DD54,  # pl_mv03_tbl[0]: 0x3923b0
    0x26DF40: 0x26DD54,  # pl_mv03_tbl[1]: 0x3923b0
    0x26E240: 0x26DD54,  # pl_mv03_tbl[2]: 0x3923b0
    0x26E600: 0x26DD54,  # pl_mv03_tbl[3]: 0x3923b0
    0x26E710: 0x26DD54,  # pl_mv03_tbl[4]: 0x3923b0
    0x26ECF0: 0x26DD54,  # pl_mv03_tbl[5]: 0x3923b0
    0x26EEB0: 0x26DD54,  # pl_mv03_tbl[6]: 0x3923b0
    0x26F000: 0x26DD54,  # pl_mv03_tbl[7]: 0x3923b0
    0x26F130: 0x26DD54,  # pl_mv03_tbl[8]: 0x3923b0
    0x26F190: 0x26DD54,  # pl_mv03_tbl[9]: 0x3923b0
    0x26DD90: 0x26DD54,  # pl_mv03_tbl[12]: 0x3923b0
    0x26DDA0: 0x26DD54,  # pl_mv03_tbl[13]: 0x3923b0
    0x26DEB0: 0x26DD54,  # pl_mv03_tbl[14]: 0x3923b0
    0x26DF00: 0x26DD54,  # pl_mv03_tbl[15]: 0x3923b0
    0x26DF60: 0x26DD54,  # pl_mv03_tbl[16]: 0x3923b0
    0x26DFF0: 0x26DD54,  # pl_mv03_tbl[17]: 0x3923b0
    0x26E170: 0x26DD54,  # pl_mv03_tbl[18]: 0x3923b0
    0x26E1C0: 0x26DD54,  # pl_mv03_tbl[19]: 0x3923b0
    0x26F9E0: 0x26F9A8,  # pl_mv04_tbl[0]: 0x392460
    0x26FA90: 0x26F9A8,  # pl_mv04_tbl[1]: 0x392460
    0x26FBA0: 0x26F9A8,  # pl_mv04_tbl[2]: 0x392460
    0x26FBE0: 0x26F9A8,  # pl_mv04_tbl[3]: 0x392460
    0x26FD00: 0x26FCD8,  # pl_mv05_tbl[0]: 0x392470
    0x26FD50: 0x26FCD8,  # pl_mv05_tbl[1]: 0x392470
    0x26FE40: 0x26FCD8,  # pl_mv05_tbl[2]: 0x392470
    0x2C0D70: 0x2C0CF4,  # scr_main_jmp[0]: 0x3957d8
    0x2C0DB0: 0x2C0CF4,  # scr_main_jmp[1]: 0x3957d8
    0x2C1290: 0x2C0CF4,  # scr_main_jmp[2]: 0x3957d8
    0x2D5480: 0x2D5464,  # stage_mv_jmp_tbl[0]: 0x39a430
    0x2D5490: 0x2D5464,  # stage_mv_jmp_tbl[1]: 0x39a430
    0x2D5510: 0x2D5464,  # stage_mv_jmp_tbl[2]: 0x39a430
    0x2D5520: 0x2D5464,  # stage_mv_jmp_tbl[3]: 0x39a430
    0x2D5600: 0x2D5464,  # stage_mv_jmp_tbl[4]: 0x39a430
    0x2D5610: 0x2D5464,  # stage_mv_jmp_tbl[5]: 0x39a430
    0x2D5690: 0x2D5464,  # stage_mv_jmp_tbl[6]: 0x39a430
    0x2D56A0: 0x2D5464,  # stage_mv_jmp_tbl[7]: 0x39a430
    0x2D58D0: 0x2D5464,  # stage_mv_jmp_tbl[8]: 0x39a430
    0x2D5920: 0x2D5464,  # stage_mv_jmp_tbl[9]: 0x39a430
    0x2D59F0: 0x2D5464,  # stage_mv_jmp_tbl[10]: 0x39a430
    0x1C3DF0: 0x18B5D8,  # em_sp_ck_jmp[0]: 0x389240
    0x1C5F60: 0x18B5D8,  # em_sp_ck_jmp[1]: 0x389240
    0x1CA170: 0x18B5D8,  # em_sp_ck_jmp[2]: 0x389240
    0x1CBF00: 0x18B5D8,  # em_sp_ck_jmp[3]: 0x389240
    0x1CE8E0: 0x18B5D8,  # em_sp_ck_jmp[4]: 0x389240
    0x1D2C00: 0x18B5D8,  # em_sp_ck_jmp[5]: 0x389240
    0x1D4FE0: 0x18B5D8,  # em_sp_ck_jmp[6]: 0x389240
    0x1D7F70: 0x18B5D8,  # em_sp_ck_jmp[7]: 0x389240
    0x1DBA20: 0x18B5D8,  # em_sp_ck_jmp[8]: 0x389240
    0x1E0200: 0x18B5D8,  # em_sp_ck_jmp[9]: 0x389240
    0x1E32F0: 0x18B5D8,  # em_sp_ck_jmp[10]: 0x389240
    0x1E6BC0: 0x18B5D8,  # em_sp_ck_jmp[11]: 0x389240
    0x1EAC80: 0x18B5D8,  # em_sp_ck_jmp[12]: 0x389240
    0x1EF590: 0x18B5D8,  # em_sp_ck_jmp[13]: 0x389240
    0x1F3640: 0x18B5D8,  # em_sp_ck_jmp[14]: 0x389240
    0x1F8310: 0x18B5D8,  # em_sp_ck_jmp[15]: 0x389240
    0x1FB3D0: 0x18B5D8,  # em_sp_ck_jmp[16]: 0x389240
    0x200060: 0x18B5D8,  # em_sp_ck_jmp[17]: 0x389240
    0x2030F0: 0x18B5D8,  # em_sp_ck_jmp[18]: 0x389240
    0x205000: 0x18B5D8,  # em_sp_ck_jmp[19]: 0x389240
    0x208A50: 0x18B5D8,  # em_sp_ck_jmp[20]: 0x389240
    0x20AEF0: 0x18B5D8,  # em_sp_ck_jmp[21]: 0x389240
    0x20F050: 0x18B5D8,  # em_sp_ck_jmp[22]: 0x389240
    0x211B90: 0x18B5D8,  # em_sp_ck_jmp[23]: 0x389240
    0x215830: 0x18B5D8,  # em_sp_ck_jmp[24]: 0x389240
    0x2199E0: 0x18B5D8,  # em_sp_ck_jmp[25]: 0x389240
    0x21D180: 0x18B5D8,  # em_sp_ck_jmp[26]: 0x389240
    0x221700: 0x18B5D8,  # em_sp_ck_jmp[27]: 0x389240
    0x224A80: 0x18B5D8,  # em_sp_ck_jmp[28]: 0x389240
    0x228060: 0x18B5D8,  # em_sp_ck_jmp[29]: 0x389240
    0x22B690: 0x18B5D8,  # em_sp_ck_jmp[30]: 0x389240
    0x22EC80: 0x18B5D8,  # em_sp_ck_jmp[31]: 0x389240
    0x231C70: 0x18B5D8,  # em_sp_ck_jmp[32]: 0x389240
    0x234290: 0x18B5D8,  # em_sp_ck_jmp[33]: 0x389240
    0x237160: 0x18B5D8,  # em_sp_ck_jmp[34]: 0x389240
    0x239DD0: 0x18B5D8,  # em_sp_ck_jmp[35]: 0x389240
    0x23CB00: 0x18B5D8,  # em_sp_ck_jmp[36]: 0x389240
    0x2415C0: 0x18B5D8,  # em_sp_ck_jmp[37]: 0x389240
    0x244950: 0x18B5D8,  # em_sp_ck_jmp[38]: 0x389240
    0x248180: 0x18B5D8,  # em_sp_ck_jmp[39]: 0x389240
    0x24A5F0: 0x18B5D8,  # em_sp_ck_jmp[40]: 0x389240
    0x24CA10: 0x18B5D8,  # em_sp_ck_jmp[41]: 0x389240
    0x2510B0: 0x18B5D8,  # em_sp_ck_jmp[42]: 0x389240
    0x254350: 0x18B5D8,  # em_sp_ck_jmp[43]: 0x389240
    0x257470: 0x18B5D8,  # em_sp_ck_jmp[44]: 0x389240
    0x25A610: 0x18B5D8,  # em_sp_ck_jmp[45]: 0x389240
    0x25E320: 0x18B5D8,  # em_sp_ck_jmp[46]: 0x389240
    0x262FA0: 0x18B5D8,  # em_sp_ck_jmp[47]: 0x389240
    0x1C3EF0: 0x26B950,  # em_mv8_jmp[0]: 0x389300
    0x1C6710: 0x26B950,  # em_mv8_jmp[1]: 0x389300
    0x1CA230: 0x26B950,  # em_mv8_jmp[2]: 0x389300
    0x1CC3D0: 0x26B950,  # em_mv8_jmp[3]: 0x389300
    0x1CE960: 0x26B950,  # em_mv8_jmp[4]: 0x389300
    0x1D2D20: 0x26B950,  # em_mv8_jmp[5]: 0x389300
    0x1D5080: 0x26B950,  # em_mv8_jmp[6]: 0x389300
    0x1D8010: 0x26B950,  # em_mv8_jmp[7]: 0x389300
    0x1DBAC0: 0x26B950,  # em_mv8_jmp[8]: 0x389300
    0x1E02E0: 0x26B950,  # em_mv8_jmp[9]: 0x389300
    0x1E3390: 0x26B950,  # em_mv8_jmp[10]: 0x389300
    0x1E7510: 0x26B950,  # em_mv8_jmp[11]: 0x389300
    0x1EAD70: 0x26B950,  # em_mv8_jmp[12]: 0x389300
    0x1EF6D0: 0x26B950,  # em_mv8_jmp[13]: 0x389300
    0x1F3790: 0x26B950,  # em_mv8_jmp[14]: 0x389300
    0x1F8440: 0x26B950,  # em_mv8_jmp[15]: 0x389300
    0x1FBB60: 0x26B950,  # em_mv8_jmp[16]: 0x389300
    0x2000F0: 0x26B950,  # em_mv8_jmp[17]: 0x389300
    0x203170: 0x26B950,  # em_mv8_jmp[18]: 0x389300
    0x205870: 0x26B950,  # em_mv8_jmp[19]: 0x389300
    0x208B10: 0x26B950,  # em_mv8_jmp[20]: 0x389300
    0x20B5E0: 0x26B950,  # em_mv8_jmp[21]: 0x389300
    0x20F100: 0x26B950,  # em_mv8_jmp[22]: 0x389300
    0x211C00: 0x26B950,  # em_mv8_jmp[23]: 0x389300
    0x216130: 0x26B950,  # em_mv8_jmp[24]: 0x389300
    0x219A70: 0x26B950,  # em_mv8_jmp[25]: 0x389300
    0x21D200: 0x26B950,  # em_mv8_jmp[26]: 0x389300
    0x221780: 0x26B950,  # em_mv8_jmp[27]: 0x389300
    0x224B10: 0x26B950,  # em_mv8_jmp[28]: 0x389300
    0x2280E0: 0x26B950,  # em_mv8_jmp[29]: 0x389300
    0x22B770: 0x26B950,  # em_mv8_jmp[30]: 0x389300
    0x22ED00: 0x26B950,  # em_mv8_jmp[31]: 0x389300
    0x231D00: 0x26B950,  # em_mv8_jmp[32]: 0x389300
    0x234340: 0x26B950,  # em_mv8_jmp[33]: 0x389300
    0x237210: 0x26B950,  # em_mv8_jmp[34]: 0x389300
    0x239E30: 0x26B950,  # em_mv8_jmp[35]: 0x389300
    0x23CC00: 0x26B950,  # em_mv8_jmp[36]: 0x389300
    0x241670: 0x26B950,  # em_mv8_jmp[37]: 0x389300
    0x244A00: 0x26B950,  # em_mv8_jmp[38]: 0x389300
    0x248220: 0x26B950,  # em_mv8_jmp[39]: 0x389300
    0x24A690: 0x26B950,  # em_mv8_jmp[40]: 0x389300
    0x24CAC0: 0x26B950,  # em_mv8_jmp[41]: 0x389300
    0x251120: 0x26B950,  # em_mv8_jmp[42]: 0x389300
    0x2543E0: 0x26B950,  # em_mv8_jmp[43]: 0x389300
    0x257500: 0x26B950,  # em_mv8_jmp[44]: 0x389300
    0x25A750: 0x26B950,  # em_mv8_jmp[45]: 0x389300
    0x25E400: 0x26B950,  # em_mv8_jmp[46]: 0x389300
    0x263030: 0x26B950,  # em_mv8_jmp[47]: 0x389300
    0x279190: 0x27917C,  # type_0006_jp[0]: 0x3f0f70
    0x279260: 0x27917C,  # type_0006_jp[1]: 0x3f0f70
    0x2D5A00: 0x2D8130,  # stage_wk_move: Work_move callback
    0x175900: 0x2D8130,  # Work_move callback
    0x27A3C0: 0x2D8130,  # Work_move callback
    0x28E560: 0x2D8130,  # Work_move callback
    0x291B70: 0x2D8130,  # Work_move callback
    0x2C89C0: 0x2D8130,  # sign_control: Work_move callback
    # Character and battle action jump tables (0x3F0xxx..0x3F1xxx)
    0x0017D850: 0x295834,  # from table 0x003F01E0
    0x00186B50: 0x295834,  # from table 0x003F01F0
    0x00186C00: 0x295834,  # from table 0x003F01F0
    0x00188270: 0x295834,  # from table 0x003F01F8
    0x001882C0: 0x295834,  # from table 0x003F01F8
    0x001C2C10: 0x295834,  # from table 0x003F0478
    0x001C2C30: 0x295834,  # from table 0x003F0478
    0x001C2CA0: 0x295834,  # from table 0x003F0480
    0x001C2CC0: 0x295834,  # from table 0x003F0480
    0x001C2D30: 0x295834,  # from table 0x003F0488
    0x001C2D50: 0x295834,  # from table 0x003F0488
    0x001C34D0: 0x295834,  # from table 0x003F0490
    0x001C3550: 0x295834,  # from table 0x003F0498
    0x001C4C70: 0x295834,  # from table 0x003F04A0
    0x001C4EB0: 0x295834,  # from table 0x003F04A8
    0x001C58E0: 0x295834,  # from table 0x003F04B0
    0x001C5900: 0x295834,  # from table 0x003F04B0
    0x001C5A40: 0x295834,  # from table 0x003F04B8
    0x001C5AD0: 0x295834,  # from table 0x003F04C0
    0x001C5BB0: 0x295834,  # from table 0x003F04C8
    0x001C5C30: 0x295834,  # from table 0x003F04D0
    0x001C77C0: 0x295834,  # from table 0x003F04E0
    0x001C7810: 0x295834,  # from table 0x003F04E0
    0x001C7890: 0x295834,  # from table 0x003F04E8
    0x001C8910: 0x295834,  # from table 0x003F04F8
    0x001C8A70: 0x295834,  # from table 0x003F04F8
    0x001C9280: 0x295834,  # from table 0x003F0500
    0x001C95E0: 0x295834,  # from table 0x003F0508
    0x001CA480: 0x295834,  # from table 0x003F0510
    0x001CAEF0: 0x295834,  # from table 0x003F0518
    0x001CAF60: 0x295834,  # from table 0x003F0520
    0x001CB000: 0x295834,  # from table 0x003F0520
    0x001CB040: 0x295834,  # from table 0x003F0528
    0x001CB110: 0x295834,  # from table 0x003F0530
    0x001CB1B0: 0x295834,  # from table 0x003F0530
    0x001CB2A0: 0x295834,  # from table 0x003F0538
    0x001CB5B0: 0x295834,  # from table 0x003F0540
    0x001CB5D0: 0x295834,  # from table 0x003F0540
    0x001CB730: 0x295834,  # from table 0x003F0548
    0x001CBB90: 0x295834,  # from table 0x003F0550
    0x001CBC10: 0x295834,  # from table 0x003F0558
    0x001CCD60: 0x295834,  # from table 0x003F0560
    0x001CCFD0: 0x295834,  # from table 0x003F0568
    0x001CD660: 0x295834,  # from table 0x003F0578
    0x001CD6F0: 0x295834,  # from table 0x003F0578
    0x001CDE50: 0x295834,  # from table 0x003F0580
    0x001CDEE0: 0x295834,  # from table 0x003F0588
    0x001CDF90: 0x295834,  # from table 0x003F0590
    0x001CE010: 0x295834,  # from table 0x003F0598
    0x001D1060: 0x295834,  # from table 0x003F05A8
    0x001D1130: 0x295834,  # from table 0x003F05A8
    0x001D1490: 0x295834,  # from table 0x003F05B0
    0x001D1580: 0x295834,  # from table 0x003F05B0
    0x001D1830: 0x295834,  # from table 0x003F05B8
    0x001D18C0: 0x295834,  # from table 0x003F05B8
    0x001D1A30: 0x295834,  # from table 0x003F05C0
    0x001D1AC0: 0x295834,  # from table 0x003F05C8
    0x001D1B70: 0x295834,  # from table 0x003F05D0
    0x001D2140: 0x295834,  # from table 0x003F05D8
    0x001D3350: 0x295834,  # from table 0x003F05E0
    0x001D33C0: 0x295834,  # from table 0x003F05E8
    0x001D3430: 0x295834,  # from table 0x003F05E8
    0x001D4290: 0x295834,  # from table 0x003F05F0
    0x001D42E0: 0x295834,  # from table 0x003F05F0
    0x001D44A0: 0x295834,  # from table 0x003F05F8
    0x001D4530: 0x295834,  # from table 0x003F0600
    0x001D4620: 0x295834,  # from table 0x003F0608
    0x001D46A0: 0x295834,  # from table 0x003F0610
    0x001D4950: 0x295834,  # from table 0x003F0618
    0x001D6E80: 0x295834,  # from table 0x003F0620
    0x001D6EF0: 0x295834,  # from table 0x003F0628
    0x001D6F80: 0x295834,  # from table 0x003F0628
    0x001D6FA0: 0x295834,  # from table 0x003F0630
    0x001D7030: 0x295834,  # from table 0x003F0630
    0x001D7050: 0x295834,  # from table 0x003F0638
    0x001D7150: 0x295834,  # from table 0x003F0638
    0x001D72A0: 0x295834,  # from table 0x003F0640
    0x001D7310: 0x295834,  # from table 0x003F0640
    0x001D7440: 0x295834,  # from table 0x003F0648
    0x001D74E0: 0x295834,  # from table 0x003F0650
    0x001D7590: 0x295834,  # from table 0x003F0658
    0x001D7660: 0x295834,  # from table 0x003F0658
    0x001D76A0: 0x295834,  # from table 0x003F0660
    0x001D8740: 0x295834,  # from table 0x003F0668
    0x001D8790: 0x295834,  # from table 0x003F0668
    0x001DA000: 0x295834,  # from table 0x003F0670
    0x001DA800: 0x295834,  # from table 0x003F0678
    0x001DA910: 0x295834,  # from table 0x003F0678
    0x001DAC20: 0x295834,  # from table 0x003F0680
    0x001DAFF0: 0x295834,  # from table 0x003F0688
    0x001DBB10: 0x295834,  # from table 0x003F0690
    0x001DEDC0: 0x295834,  # from table 0x003F06A0
    0x001DEE90: 0x295834,  # from table 0x003F06A0
    0x001DEED0: 0x295834,  # from table 0x003F06A8
    0x001DEF80: 0x295834,  # from table 0x003F06A8
    0x001DF020: 0x295834,  # from table 0x003F06B0
    0x001DF070: 0x295834,  # from table 0x003F06B0
    0x001DF110: 0x295834,  # from table 0x003F06B8
    0x001DF170: 0x295834,  # from table 0x003F06B8
    0x001DF210: 0x295834,  # from table 0x003F06C0
    0x001DF4C0: 0x295834,  # from table 0x003F06C8
    0x001DF570: 0x295834,  # from table 0x003F06C8
    0x001DF6B0: 0x295834,  # from table 0x003F06D0
    0x001DF870: 0x295834,  # from table 0x003F06D8
    0x001DF8F0: 0x295834,  # from table 0x003F06E0
    0x001E0AC0: 0x295834,  # from table 0x003F06E8
    0x001E1B40: 0x295834,  # from table 0x003F06F8
    0x001E1C00: 0x295834,  # from table 0x003F06F8
    0x001E23F0: 0x295834,  # from table 0x003F0700
    0x001E2480: 0x295834,  # from table 0x003F0708
    0x001E2530: 0x295834,  # from table 0x003F0710
    0x001E26F0: 0x295834,  # from table 0x003F0718
    0x001E27B0: 0x295834,  # from table 0x003F0718
    0x001E35A0: 0x295834,  # from table 0x003F0720
    0x001E5D10: 0x295834,  # from table 0x003F0748
    0x001E5D90: 0x295834,  # from table 0x003F0748
    0x001E5DB0: 0x295834,  # from table 0x003F0750
    0x001E5DD0: 0x295834,  # from table 0x003F0758
    0x001E5E50: 0x295834,  # from table 0x003F0750
    0x001E5E70: 0x295834,  # from table 0x003F075C
    0x001E6320: 0x295834,  # from table 0x003F0760
    0x001E6370: 0x295834,  # from table 0x003F0760
    0x001E6750: 0x295834,  # from table 0x003F0768
    0x001E67E0: 0x295834,  # from table 0x003F0770
    0x001E68A0: 0x295834,  # from table 0x003F0770
    0x001E68E0: 0x295834,  # from table 0x003F0778
    0x001E6960: 0x295834,  # from table 0x003F0780
    0x001E7BA0: 0x295834,  # from table 0x003F0790
    0x001E9EC0: 0x295834,  # from table 0x003F0798
    0x001E9F30: 0x295834,  # from table 0x003F0798
    0x001EA180: 0x295834,  # from table 0x003F07A0
    0x001EA210: 0x295834,  # from table 0x003F07A8
    0x001EA2C0: 0x295834,  # from table 0x003F07B0
    0x001EA340: 0x295834,  # from table 0x003F07B8
    0x001EC420: 0x295834,  # from table 0x003F07C0
    0x001EC4B0: 0x295834,  # from table 0x003F07C0
    0x001EC780: 0x295834,  # from table 0x003F07C8
    0x001EC7D0: 0x295834,  # from table 0x003F07C8
    0x001EE1F0: 0x295834,  # from table 0x003F07D0
    0x001EE240: 0x295834,  # from table 0x003F07D0
    0x001EE4F0: 0x295834,  # from table 0x003F07D8
    0x001EE5A0: 0x295834,  # from table 0x003F07E0
    0x001EE620: 0x295834,  # from table 0x003F07E8
    0x001EE6A0: 0x295834,  # from table 0x003F07F0
    0x001EE6F0: 0x295834,  # from table 0x003F07F0
    0x001F0400: 0x295834,  # from table 0x003F07F8
    0x001F13D0: 0x295834,  # from table 0x003F0800
    0x001F1420: 0x295834,  # from table 0x003F0800
    0x001F14A0: 0x295834,  # from table 0x003F0808
    0x001F14F0: 0x295834,  # from table 0x003F0808
    0x001F1F90: 0x295834,  # from table 0x003F0810
    0x001F2690: 0x295834,  # from table 0x003F0818
    0x001F2720: 0x295834,  # from table 0x003F0820
    0x001F27D0: 0x295834,  # from table 0x003F0828
    0x001F2850: 0x295834,  # from table 0x003F0830
    0x001F7420: 0x295834,  # from table 0x003F0838
    0x001F74A0: 0x295834,  # from table 0x003F0840
    0x001F7520: 0x295834,  # from table 0x003F0848
    0x001F7580: 0x295834,  # from table 0x003F0848
    0x001F9170: 0x295834,  # from table 0x003F0850
    0x001F91C0: 0x295834,  # from table 0x003F0850
    0x001F9790: 0x295834,  # from table 0x003F0858
    0x001FA100: 0x295834,  # from table 0x003F0860
    0x001FA880: 0x295834,  # from table 0x003F0868
    0x001FA8F0: 0x295834,  # from table 0x003F0868
    0x001FAD60: 0x295834,  # from table 0x003F0870
    0x001FAE00: 0x295834,  # from table 0x003F0878
    0x001FAEC0: 0x295834,  # from table 0x003F0880
    0x001FAF40: 0x295834,  # from table 0x003F0888
    0x001FAFE0: 0x295834,  # from table 0x003F0890
    0x001FE840: 0x295834,  # from table 0x003F0898
    0x001FE890: 0x295834,  # from table 0x003F0898
    0x001FF630: 0x295834,  # from table 0x003F08A8
    0x001FF6F0: 0x295834,  # from table 0x003F08B0
    0x001FF770: 0x295834,  # from table 0x003F08B8
    0x00202170: 0x295834,  # from table 0x003F08C0
    0x00202190: 0x295834,  # from table 0x003F08C0
    0x00202200: 0x295834,  # from table 0x003F08C8
    0x00202250: 0x295834,  # from table 0x003F08C8
    0x002022E0: 0x295834,  # from table 0x003F08D0
    0x00202300: 0x295834,  # from table 0x003F08D0
    0x002024B0: 0x295834,  # from table 0x003F08D8
    0x002024D0: 0x295834,  # from table 0x003F08D8
    0x00202740: 0x295834,  # from table 0x003F08E0
    0x002028B0: 0x295834,  # from table 0x003F08E8
    0x00203850: 0x295834,  # from table 0x003F08F0
    0x002045D0: 0x295834,  # from table 0x003F08F8
    0x00204620: 0x295834,  # from table 0x003F08F8
    0x002047B0: 0x295834,  # from table 0x003F0900
    0x00204840: 0x295834,  # from table 0x003F0900
    0x00204BD0: 0x295834,  # from table 0x003F0908
    0x00204C70: 0x295834,  # from table 0x003F0910
    0x00204D20: 0x295834,  # from table 0x003F0918
    0x00204DA0: 0x295834,  # from table 0x003F0920
    0x002066B0: 0x295834,  # from table 0x003F0928
    0x00206700: 0x295834,  # from table 0x003F0928
    0x00207B00: 0x295834,  # from table 0x003F0938
    0x00207B20: 0x295834,  # from table 0x003F0938
    0x00207B90: 0x295834,  # from table 0x003F0940
    0x00207BB0: 0x295834,  # from table 0x003F0940
    0x00207C20: 0x295834,  # from table 0x003F0948
    0x00207C40: 0x295834,  # from table 0x003F0948
    0x00207D90: 0x295834,  # from table 0x003F0950
    0x00207F50: 0x295834,  # from table 0x003F0958
    0x00208C20: 0x295834,  # from table 0x003F0960
    0x00208C90: 0x295834,  # from table 0x003F0968
    0x00208CE0: 0x295834,  # from table 0x003F0968
    0x00209FD0: 0x295834,  # from table 0x003F0970
    0x00209FF0: 0x295834,  # from table 0x003F0970
    0x0020A5C0: 0x295834,  # from table 0x003F0978
    0x0020A730: 0x295834,  # from table 0x003F0978
    0x0020A8F0: 0x295834,  # from table 0x003F0980
    0x0020AAC0: 0x295834,  # from table 0x003F0988
    0x0020AB40: 0x295834,  # from table 0x003F0990
    0x0020C260: 0x295834,  # from table 0x003F0998
    0x0020C2D0: 0x295834,  # from table 0x003F0998
    0x0020C610: 0x295834,  # from table 0x003F09A0
    0x0020DD30: 0x295834,  # from table 0x003F09B0
    0x0020DE10: 0x295834,  # from table 0x003F09B0
    0x0020E190: 0x295834,  # from table 0x003F09B8
    0x0020E270: 0x295834,  # from table 0x003F09C0
    0x0020E6B0: 0x295834,  # from table 0x003F09C8
    0x0020E730: 0x295834,  # from table 0x003F09D0
    0x0020F150: 0x295834,  # from table 0x003F09D8
    0x0020F1A0: 0x295834,  # from table 0x003F09D8
    0x0020FD10: 0x295834,  # from table 0x003F09F0
    0x0020FD60: 0x295834,  # from table 0x003F09F0
    0x0020FEA0: 0x295834,  # from table 0x003F09F8
    0x0020FEF0: 0x295834,  # from table 0x003F09F8
    0x002102C0: 0x295834,  # from table 0x003F0A08
    0x002102E0: 0x295834,  # from table 0x003F0A08
    0x00210370: 0x295834,  # from table 0x003F0A10
    0x002103E0: 0x295834,  # from table 0x003F0A18
    0x00210470: 0x295834,  # from table 0x003F0A18
    0x00210490: 0x295834,  # from table 0x003F0A20
    0x00210530: 0x295834,  # from table 0x003F0A20
    0x00210B00: 0x295834,  # from table 0x003F0A28
    0x00210B50: 0x295834,  # from table 0x003F0A28
    0x00210FF0: 0x295834,  # from table 0x003F0A30
    0x00211090: 0x295834,  # from table 0x003F0A38
    0x00211140: 0x295834,  # from table 0x003F0A40
    0x002111C0: 0x295834,  # from table 0x003F0A48
    0x002121E0: 0x295834,  # from table 0x003F0A50
    0x00212260: 0x295834,  # from table 0x003F0A50
    0x002122E0: 0x295834,  # from table 0x003F0A58
    0x00212330: 0x295834,  # from table 0x003F0A58
    0x00212A20: 0x295834,  # from table 0x003F0A60
    0x00212A70: 0x295834,  # from table 0x003F0A60
    0x00213E40: 0x295834,  # from table 0x003F0A70
    0x00213F30: 0x295834,  # from table 0x003F0A70
    0x002148B0: 0x295834,  # from table 0x003F0A78
    0x002148D0: 0x295834,  # from table 0x003F0A78
    0x00214BD0: 0x295834,  # from table 0x003F0A80
    0x00214C20: 0x295834,  # from table 0x003F0A80
    0x00214DD0: 0x295834,  # from table 0x003F0A88
    0x00214E80: 0x295834,  # from table 0x003F0A88
    0x00215200: 0x295834,  # from table 0x003F0A90
    0x002153A0: 0x295834,  # from table 0x003F0A98
    0x00215420: 0x295834,  # from table 0x003F0AA0
    0x00216460: 0x295834,  # from table 0x003F0AA8
    0x002184B0: 0x295834,  # from table 0x003F0AB0
    0x00218A20: 0x295834,  # from table 0x003F0AB8
    0x00218AD0: 0x295834,  # from table 0x003F0AB8
    0x00218B40: 0x295834,  # from table 0x003F0AC0
    0x00218B90: 0x295834,  # from table 0x003F0AC0
    0x00218CE0: 0x295834,  # from table 0x003F0AC8
    0x00218D30: 0x295834,  # from table 0x003F0AC8
    0x00218DB0: 0x295834,  # from table 0x003F0AD0
    0x00218DD0: 0x295834,  # from table 0x003F0AD0
    0x00218F10: 0x295834,  # from table 0x003F0AD8
    0x00218FA0: 0x295834,  # from table 0x003F0AE0
    0x00219050: 0x295834,  # from table 0x003F0AE8
    0x002190D0: 0x295834,  # from table 0x003F0AF0
    0x00219AC0: 0x295834,  # from table 0x003F0AF8
    0x00219B10: 0x295834,  # from table 0x003F0AF8
    0x0021B940: 0x295834,  # from table 0x003F0B00
    0x0021BCD0: 0x295834,  # from table 0x003F0B08
    0x0021BD20: 0x295834,  # from table 0x003F0B08
    0x0021C100: 0x295834,  # from table 0x003F0B10
    0x0021C120: 0x295834,  # from table 0x003F0B10
    0x0021C190: 0x295834,  # from table 0x003F0B18
    0x0021C1E0: 0x295834,  # from table 0x003F0B18
    0x0021C2A0: 0x295834,  # from table 0x003F0B20
    0x0021C2F0: 0x295834,  # from table 0x003F0B20
    0x0021C3A0: 0x295834,  # from table 0x003F0B30
    0x0021C3F0: 0x295834,  # from table 0x003F0B30
    0x0021C530: 0x295834,  # from table 0x003F0B38
    0x0021C5C0: 0x295834,  # from table 0x003F0B40
    0x0021C670: 0x295834,  # from table 0x003F0B48
    0x0021C6F0: 0x295834,  # from table 0x003F0B50
    0x0021D590: 0x295834,  # from table 0x003F0B58
    0x00220480: 0x295834,  # from table 0x003F0B60
    0x00220540: 0x295834,  # from table 0x003F0B60
    0x00220740: 0x295834,  # from table 0x003F0B68
    0x002209F0: 0x295834,  # from table 0x003F0B70
    0x00220A70: 0x295834,  # from table 0x003F0B78
    0x002220E0: 0x295834,  # from table 0x003F0B80
    0x00223D80: 0x295834,  # from table 0x003F0B98
    0x00224020: 0x295834,  # from table 0x003F0BA0
    0x002240A0: 0x295834,  # from table 0x003F0BA8
    0x00225B30: 0x295834,  # from table 0x003F0BB0
    0x002272A0: 0x295834,  # from table 0x003F0BB8
    0x00227340: 0x295834,  # from table 0x003F0BB8
    0x00227480: 0x295834,  # from table 0x003F0BC0
    0x00227510: 0x295834,  # from table 0x003F0BC8
    0x002275C0: 0x295834,  # from table 0x003F0BD0
    0x00229CC0: 0x295834,  # from table 0x003F0BD8
    0x0022A2A0: 0x295834,  # from table 0x003F0BE0
    0x0022A2F0: 0x295834,  # from table 0x003F0BE0
    0x0022A8B0: 0x295834,  # from table 0x003F0BF0
    0x0022AB80: 0x295834,  # from table 0x003F0BF8
    0x0022B7C0: 0x295834,  # from table 0x003F0C00
    0x0022D870: 0x295834,  # from table 0x003F0C10
    0x0022D8D0: 0x295834,  # from table 0x003F0C10
    0x0022D8F0: 0x295834,  # from table 0x003F0C18
    0x0022DAC0: 0x295834,  # from table 0x003F0C18
    0x0022DAE0: 0x295834,  # from table 0x003F0C20
    0x0022DC00: 0x295834,  # from table 0x003F0C20
    0x0022E300: 0x295834,  # from table 0x003F0C30
    0x0022E3C0: 0x295834,  # from table 0x003F0C38
    0x0022E440: 0x295834,  # from table 0x003F0C40
    0x0022F0B0: 0x295834,  # from table 0x003F0C48
    0x002307E0: 0x295834,  # from table 0x003F0C50
    0x00230B30: 0x295834,  # from table 0x003F0C58
    0x00230B90: 0x295834,  # from table 0x003F0C58
    0x00230CF0: 0x295834,  # from table 0x003F0C60
    0x00230D80: 0x295834,  # from table 0x003F0C68
    0x00230E30: 0x295834,  # from table 0x003F0C70
    0x00230EB0: 0x295834,  # from table 0x003F0C78
    0x00231120: 0x295834,  # from table 0x003F0C80
    0x00232E50: 0x295834,  # from table 0x003F0C88
    0x00232E70: 0x295834,  # from table 0x003F0C88
    0x00232EF0: 0x295834,  # from table 0x003F0C90
    0x00232F30: 0x295834,  # from table 0x003F0C90
    0x00233780: 0x295834,  # from table 0x003F0C98
    0x00233800: 0x295834,  # from table 0x003F0C98
    0x00233810: 0x295834,  # from table 0x003F0CA0
    0x002338A0: 0x295834,  # from table 0x003F0CA0
    0x002338B0: 0x295834,  # from table 0x003F0CA8
    0x00233920: 0x295834,  # from table 0x003F0CA8
    0x00233930: 0x295834,  # from table 0x003F0CB0
    0x002339A0: 0x295834,  # from table 0x003F0CB0
    0x00234E90: 0x295834,  # from table 0x003F0CB8
    0x00234F70: 0x295834,  # from table 0x003F0CB8
    0x002365D0: 0x295834,  # from table 0x003F0CD0
    0x002367B0: 0x295834,  # from table 0x003F0CD8
    0x002374A0: 0x295834,  # from table 0x003F0CE0
    0x002374F0: 0x295834,  # from table 0x003F0CE0
    0x00237E80: 0x295834,  # from table 0x003F0CE8
    0x002393A0: 0x295834,  # from table 0x003F0CF0
    0x00239430: 0x295834,  # from table 0x003F0CF0
    0x00239440: 0x295834,  # from table 0x003F0CF8
    0x002394F0: 0x295834,  # from table 0x003F0CF8
    0x00239500: 0x295834,  # from table 0x003F0D00
    0x00239580: 0x295834,  # from table 0x003F0D00
    0x00239590: 0x295834,  # from table 0x003F0D08
    0x00239610: 0x295834,  # from table 0x003F0D08
    0x0023AF40: 0x295834,  # from table 0x003F0D18
    0x0023AF80: 0x295834,  # from table 0x003F0D18
    0x0023B6D0: 0x295834,  # from table 0x003F0D20
    0x0023B6F0: 0x295834,  # from table 0x003F0D20
    0x0023BF00: 0x295834,  # from table 0x003F0D28
    0x0023BF80: 0x295834,  # from table 0x003F0D28
    0x0023BF90: 0x295834,  # from table 0x003F0D30
    0x0023C010: 0x295834,  # from table 0x003F0D30
    0x00240730: 0x295834,  # from table 0x003F0D38
    0x002407C0: 0x295834,  # from table 0x003F0D38
    0x002408F0: 0x295834,  # from table 0x003F0D40
    0x00240970: 0x295834,  # from table 0x003F0D40
    0x00242C80: 0x295834,  # from table 0x003F0D48
    0x00242D10: 0x295834,  # from table 0x003F0D48
    0x00243CA0: 0x295834,  # from table 0x003F0D50
    0x00243D20: 0x295834,  # from table 0x003F0D50
    0x00243D30: 0x295834,  # from table 0x003F0D58
    0x00243DB0: 0x295834,  # from table 0x003F0D58
    0x00243DC0: 0x295834,  # from table 0x003F0D60
    0x00243E90: 0x295834,  # from table 0x003F0D60
    0x00246620: 0x295834,  # from table 0x003F0D68
    0x00247850: 0x295834,  # from table 0x003F0D70
    0x002478D0: 0x295834,  # from table 0x003F0D70
    0x00248470: 0x295834,  # from table 0x003F0D78
    0x00248540: 0x295834,  # from table 0x003F0D78
    0x00248820: 0x295834,  # from table 0x003F0D80
    0x00248890: 0x295834,  # from table 0x003F0D88
    0x00248900: 0x295834,  # from table 0x003F0D90
    0x002492D0: 0x295834,  # from table 0x003F0D98
    0x00249340: 0x295834,  # from table 0x003F0DA0
    0x002493A0: 0x295834,  # from table 0x003F0DA0
    0x00249E90: 0x295834,  # from table 0x003F0DA8
    0x00249F10: 0x295834,  # from table 0x003F0DA8
    0x0024B080: 0x295834,  # from table 0x003F0DB0
    0x0024B0F0: 0x295834,  # from table 0x003F0DB8
    0x0024BBC0: 0x295834,  # from table 0x003F0DC0
    0x0024BC50: 0x295834,  # from table 0x003F0DC0
    0x0024BEC0: 0x295834,  # from table 0x003F0DC8
    0x0024BF40: 0x295834,  # from table 0x003F0DC8
    0x0024EFE0: 0x295834,  # from table 0x003F0DF8
    0x00250150: 0x295834,  # from table 0x003F0E10
    0x002501D0: 0x295834,  # from table 0x003F0E10
    0x002501E0: 0x295834,  # from table 0x003F0E18
    0x00250260: 0x295834,  # from table 0x003F0E18
    0x00251170: 0x295834,  # from table 0x003F0E20
    0x00251230: 0x295834,  # from table 0x003F0E20
    0x00251840: 0x295834,  # from table 0x003F0E28
    0x00252E90: 0x295834,  # from table 0x003F0E30
    0x00252F00: 0x295834,  # from table 0x003F0E38
    0x00253AF0: 0x295834,  # from table 0x003F0E40
    0x002546C0: 0x295834,  # from table 0x003F0E48
    0x00254710: 0x295834,  # from table 0x003F0E48
    0x002549C0: 0x295834,  # from table 0x003F0E50
    0x00254FE0: 0x295834,  # from table 0x003F0E58
    0x00256670: 0x295834,  # from table 0x003F0E60
    0x00256830: 0x295834,  # from table 0x003F0E68
    0x00257CE0: 0x295834,  # from table 0x003F0E70
    0x00257D70: 0x295834,  # from table 0x003F0E70
    0x002583C0: 0x295834,  # from table 0x003F0E78
    0x00259070: 0x295834,  # from table 0x003F0E80
    0x00259120: 0x295834,  # from table 0x003F0E80
    0x002594D0: 0x295834,  # from table 0x003F0E88
    0x00259580: 0x295834,  # from table 0x003F0E90
    0x00259600: 0x295834,  # from table 0x003F0E98
    0x00259680: 0x295834,  # from table 0x003F0EA0
    0x002596D0: 0x295834,  # from table 0x003F0EA0
    0x0025C5D0: 0x295834,  # from table 0x003F0EA8
    0x0025C620: 0x295834,  # from table 0x003F0EA8
    0x0025D310: 0x295834,  # from table 0x003F0EB0
    0x0025D3A0: 0x295834,  # from table 0x003F0EB8
    0x0025D450: 0x295834,  # from table 0x003F0EC0
    0x0025D4D0: 0x295834,  # from table 0x003F0EC8
    0x0025E450: 0x295834,  # from table 0x003F0ED0
    0x0025E4A0: 0x295834,  # from table 0x003F0ED0
    0x002603B0: 0x295834,  # from table 0x003F0ED8
    0x00261170: 0x295834,  # from table 0x003F0EE0
    0x002611C0: 0x295834,  # from table 0x003F0EE0
    0x002621E0: 0x295834,  # from table 0x003F0EE8
    0x002623A0: 0x295834,  # from table 0x003F0EF0
    0x00265AE0: 0x295834,  # from table 0x003F0F00
    0x00265B60: 0x295834,  # from table 0x003F0F00
    0x0026A9E0: 0x295834,  # from table 0x003F0F10
    0x0026AC50: 0x295834,  # from table 0x003F0F10
    0x0026BD80: 0x295834,  # from table 0x003F0F18
    0x0026CA30: 0x295834,  # from table 0x003F0F1C
    0x0026E620: 0x295834,  # from table 0x003F0F20
    0x0026E680: 0x295834,  # from table 0x003F0F20
    0x0026F020: 0x295834,  # from table 0x003F0F28
    0x0026F070: 0x295834,  # from table 0x003F0F28
    0x0026F1B0: 0x295834,  # from table 0x003F0F30
    0x0026F210: 0x295834,  # from table 0x003F0F30
    0x00275B70: 0x295834,  # from table 0x003F0F40
    0x00276410: 0x295834,  # from table 0x003F0F44
    0x00276500: 0x295834,  # from table 0x003F0F48
    0x00276590: 0x295834,  # from table 0x003F0F48
    0x00276770: 0x295834,  # from table 0x003F0F50
    0x00276860: 0x295834,  # from table 0x003F0F54
    0x00276E40: 0x295834,  # from table 0x003F0F58
    0x00277150: 0x295834,  # from table 0x003F0F58
    0x00277270: 0x295834,  # from table 0x003F0F60
    0x002772E0: 0x295834,  # from table 0x003F0F60
    0x00277580: 0x295834,  # from table 0x003F0F68
    0x00277810: 0x295834,  # from table 0x003F0F6C
    0x00279B30: 0x295834,  # from table 0x003F0F88
    0x0027A2F0: 0x295834,  # from table 0x003F0F88
    0x0027AD90: 0x295834,  # from table 0x003F0F90
    0x0027AE20: 0x295834,  # from table 0x003F0F90
    0x0027B830: 0x295834,  # from table 0x003F0F98
    0x0027CA40: 0x295834,  # from table 0x003F0FA0
    0x0027CB70: 0x295834,  # from table 0x003F0FA0
    0x0027CD80: 0x295834,  # from table 0x003F0FA8
    0x0027CF20: 0x295834,  # from table 0x003F0FA8
    0x0027D0A0: 0x295834,  # from table 0x003F0FB0
    0x0027D140: 0x295834,  # from table 0x003F0FB0
    0x0027D580: 0x295834,  # from table 0x003F0FB8
    0x0027DB00: 0x295834,  # from table 0x003F0FC0
    0x0027DB80: 0x295834,  # from table 0x003F0FC0
    0x0027DCD0: 0x295834,  # from table 0x003F0FC8
    0x0027EF30: 0x295834,  # from table 0x003F0FD0
    0x0027EFE0: 0x295834,  # from table 0x003F0FD0
    0x0027F190: 0x295834,  # from table 0x003F0FD8
    0x0027F200: 0x295834,  # from table 0x003F0FD8
    0x0027FA00: 0x295834,  # from table 0x003F0FE0
    0x0027FBA0: 0x295834,  # from table 0x003F0FE4
    0x0027FD80: 0x295834,  # from table 0x003F0FE8
    0x00281430: 0x295834,  # from table 0x003F0FF0
    0x00281480: 0x295834,  # from table 0x003F0FF0
    0x00283770: 0x295834,  # from table 0x003F0FF8
    0x002837A0: 0x295834,  # from table 0x003F0FF8
    0x00284020: 0x295834,  # from table 0x003F1000
    0x002840B0: 0x295834,  # from table 0x003F1000
    0x002843B0: 0x295834,  # from table 0x003F1008
    0x00284700: 0x295834,  # from table 0x003F1008
    0x002875D0: 0x295834,  # from table 0x003F1010
    0x00287710: 0x295834,  # from table 0x003F1010
    0x002885F0: 0x295834,  # from table 0x003F1018
    0x00288620: 0x295834,  # from table 0x003F1018
    0x0028ACA0: 0x295834,  # from table 0x003F1020
    0x0028AEB0: 0x295834,  # from table 0x003F1020
    0x00290AC0: 0x295834,  # from table 0x003F1048
    0x00290B70: 0x295834,  # from table 0x003F1048
    0x00290D20: 0x295834,  # from table 0x003F1050
    0x00290D90: 0x295834,  # from table 0x003F1050
    0x00291590: 0x295834,  # from table 0x003F1058
    0x00291740: 0x295834,  # from table 0x003F105C
    0x00291920: 0x295834,  # from table 0x003F1060
    0x002954D0: 0x295834,  # from table 0x003F1158
    0x00295500: 0x295834,  # from table 0x003F1158
    0x00295850: 0x295834,  # from table 0x003F1160
    0x00295940: 0x295834,  # from table 0x003F1160
    0x00295AF0: 0x295834,  # from table 0x003F1168
    0x00295B60: 0x295834,  # from table 0x003F1168
    0x00298EA0: 0x295834,  # from table 0x003F0EE8
    0x00299A60: 0x295834,  # from table 0x003F1170
    0x00299AF0: 0x295834,  # from table 0x003F1170
    0x0029A010: 0x295834,  # from table 0x003F0ED8
    0x0029BA30: 0x295834,  # from table 0x003F11A0
    0x0029BAF0: 0x295834,  # from table 0x003F11A0
    0x0029BBD0: 0x295834,  # from table 0x003F11A8
    0x0029BE90: 0x295834,  # from table 0x003F11B0
    0x0029BF00: 0x295834,  # from table 0x003F11B0
    0x0029C060: 0x295834,  # from table 0x003F11B8
    0x0029C2E0: 0x295834,  # from table 0x003F11C0
    0x0029C380: 0x295834,  # from table 0x003F11C0
    0x0029C3B0: 0x295834,  # from table 0x003F11B8
    0x0029CD80: 0x295834,  # from table 0x003F11C8
    0x0029CE90: 0x295834,  # from table 0x003F11C8
    0x0029CFE0: 0x295834,  # from table 0x003F11D0
    0x0029E1D0: 0x295834,  # from table 0x003F11D8
    0x0029E260: 0x295834,  # from table 0x003F11E0
    0x0029E2C0: 0x295834,  # from table 0x003F11E0
    0x0029E750: 0x295834,  # from table 0x003F11E8
    0x0029EED0: 0x295834,  # from table 0x003F11F0
    0x0029EF70: 0x295834,  # from table 0x003F11F0
    0x0029FD10: 0x295834,  # from table 0x003F11F8
    0x0029FD90: 0x295834,  # from table 0x003F11F8
    0x0029FDE0: 0x295834,  # from table 0x003F1200
    0x0029FE90: 0x295834,  # from table 0x003F1200
    0x0029FEE0: 0x295834,  # from table 0x003F1208
    0x0029FF40: 0x295834,  # from table 0x003F1208
    0x002A0C10: 0x295834,  # from table 0x003F1210
    0x002A0D40: 0x295834,  # from table 0x003F1210
    0x002A15D0: 0x295834,  # from table 0x003F1218
    0x002A16C0: 0x295834,  # from table 0x003F1218
    0x002A1710: 0x295834,  # from table 0x003F1220
    0x002A20B0: 0x295834,  # from table 0x003F1228
    0x002A21A0: 0x295834,  # from table 0x003F1228
    0x002A2B30: 0x295834,  # from table 0x003F1230
    0x002A2C00: 0x295834,  # from table 0x003F1230
    0x002A2CF0: 0x295834,  # from table 0x003F1238
    0x002A2D50: 0x295834,  # from table 0x003F1238
    0x002A3270: 0x295834,  # from table 0x003F1240
    0x002A32C0: 0x295834,  # from table 0x003F1240
    0x002A3340: 0x295834,  # from table 0x003F1248
    0x002A33E0: 0x295834,  # from table 0x003F1248
    0x002A38A0: 0x295834,  # from table 0x003F1250
    0x002A3900: 0x295834,  # from table 0x003F1250
    0x002A4000: 0x295834,  # from table 0x003F1258
    0x002A4070: 0x295834,  # from table 0x003F1258
    0x002A40C0: 0x295834,  # from table 0x003F1260
    0x002A4110: 0x295834,  # from table 0x003F1260
    0x002A4190: 0x295834,  # from table 0x003F1268
    0x002A42B0: 0x295834,  # from table 0x003F1268
    0x002A4990: 0x295834,  # from table 0x003F1270
    0x002A4A00: 0x295834,  # from table 0x003F1270
    0x002A5320: 0x295834,  # from table 0x003F1278
    0x002A5410: 0x295834,  # from table 0x003F1280
    0x002A54E0: 0x295834,  # from table 0x003F1278
    0x002A7020: 0x295834,  # from table 0x003F1288
    0x002A70F0: 0x295834,  # from table 0x003F1288
    0x002A7D40: 0x295834,  # from table 0x003F1290
    0x002A7DB0: 0x295834,  # from table 0x003F1290
    0x002A81F0: 0x295834,  # from table 0x003F1298
    0x002A8280: 0x295834,  # from table 0x003F1298
    0x002A86A0: 0x295834,  # from table 0x003F12A0
    0x002A8740: 0x295834,  # from table 0x003F12A0
    0x002A8B00: 0x295834,  # from table 0x003F12A8
    0x002A8BA0: 0x295834,  # from table 0x003F12A8
    0x002A8DA0: 0x295834,  # from table 0x003F12B0
    0x002A8E70: 0x295834,  # from table 0x003F12B0
    0x002A9000: 0x295834,  # from table 0x003F12B8
    0x002A90A0: 0x295834,  # from table 0x003F12B8
    0x002A9330: 0x295834,  # from table 0x003F12C0
    0x002A9530: 0x295834,  # from table 0x003F12C0
    0x002AA6B0: 0x295834,  # from table 0x003F12C8
    0x002AA780: 0x295834,  # from table 0x003F12C8
    0x002AADF0: 0x295834,  # from table 0x003F12D0
    0x002AAEC0: 0x295834,  # from table 0x003F12D0
    0x002AB2A0: 0x295834,  # from table 0x003F12D8
    0x002AB310: 0x295834,  # from table 0x003F12D8
    0x002AC390: 0x295834,  # from table 0x003F12E0
    0x002AC400: 0x295834,  # from table 0x003F12E0
    0x002AE980: 0x295834,  # from table 0x003F12F0
    0x002AE9E0: 0x295834,  # from table 0x003F12F0
    0x002AFD70: 0x295834,  # from table 0x003F12F8
    0x002AFDD0: 0x295834,  # from table 0x003F12F8
    0x002B00E0: 0x295834,  # from table 0x003F1300
    0x002B0140: 0x295834,  # from table 0x003F1300
    0x002B0750: 0x295834,  # from table 0x003F1308
    0x002B07B0: 0x295834,  # from table 0x003F1308
    0x002B1060: 0x295834,  # from table 0x003F1310
    0x002B10D0: 0x295834,  # from table 0x003F1310
    0x002B1460: 0x295834,  # from table 0x003F1318
    0x002B14C0: 0x295834,  # from table 0x003F1318
    0x002B24A0: 0x295834,  # from table 0x003F1320
    0x002B2550: 0x295834,  # from table 0x003F1320
    0x002B2910: 0x295834,  # from table 0x003F1328
    0x002B29A0: 0x295834,  # from table 0x003F1328
    0x002B31E0: 0x295834,  # from table 0x003F1330
    0x002B3270: 0x295834,  # from table 0x003F1330
    0x002B3A40: 0x295834,  # from table 0x003F1338
    0x002B3AF0: 0x295834,  # from table 0x003F1338
    0x002B3BF0: 0x295834,  # from table 0x003F1340
    0x002B3EE0: 0x295834,  # from table 0x003F1348
    0x002B3F30: 0x295834,  # from table 0x003F1348
    0x002B5160: 0x295834,  # from table 0x003F1350
    0x002B51F0: 0x295834,  # from table 0x003F1350
    0x002B62C0: 0x295834,  # from table 0x003F1358
    0x002B6330: 0x295834,  # from table 0x003F1358
    0x002B6360: 0x295834,  # from table 0x003F1340
    0x002B7180: 0x295834,  # from table 0x003F1378
    0x002B71E0: 0x295834,  # from table 0x003F1378
    0x002B7610: 0x295834,  # from table 0x003F1380
    0x002B7670: 0x295834,  # from table 0x003F1380
    0x002B8310: 0x295834,  # from table 0x003F138C
    0x002B85F0: 0x295834,  # from table 0x003F1390
    0x002B86F0: 0x295834,  # from table 0x003F1390
    0x002B8ED0: 0x295834,  # from table 0x003F1398
    0x002B8F30: 0x295834,  # from table 0x003F1398
    0x002B93A0: 0x295834,  # from table 0x003F13A0
    0x002B9400: 0x295834,  # from table 0x003F13A0
    0x002BA520: 0x295834,  # from table 0x003F13B0
    0x002BA6F0: 0x295834,  # from table 0x003F13B0
    0x002BAB10: 0x295834,  # from table 0x003F13B8
    0x002BABF0: 0x295834,  # from table 0x003F13B8
    0x002BAF90: 0x295834,  # from table 0x003F13C0
    0x002BB070: 0x295834,  # from table 0x003F13C0
    0x002BB270: 0x295834,  # from table 0x003F13C8
    0x002BB360: 0x295834,  # from table 0x003F13C8
    0x002BB4F0: 0x295834,  # from table 0x003F13D0
    0x002BB5B0: 0x295834,  # from table 0x003F13D0
    0x002BB840: 0x295834,  # from table 0x003F13D8
    0x002BBA40: 0x295834,  # from table 0x003F13D8
    0x002DAAB0: 0x295834,  # from table 0x003F1818
    # Command engine jump tables (0x393Dxx..0x3945xx)
    0x00290100: 0x002900E0,  # from tbl 0x00393DB0
    0x002901B0: 0x002900E0,  # from tbl 0x00393DB0
    0x00290280: 0x0029026C,  # from tbl 0x00393DC0
    0x00290390: 0x0029026C,  # from tbl 0x00393DC0
    0x002906C0: 0x002906AC,  # from tbl 0x00393DD0
    0x00290770: 0x002906AC,  # from tbl 0x00393DD0
    0x00290870: 0x00290850,  # from tbl 0x00393DE0
    0x00290890: 0x00290850,  # from tbl 0x00393DE0
    0x002908B0: 0x00290850,  # from tbl 0x00393DE0
    0x002908D0: 0x00290850,  # from tbl 0x00393DE0
    0x002908F0: 0x00290850,  # from tbl 0x00393DE0
    0x00290910: 0x00290850,  # from tbl 0x00393DE0
    0x00290930: 0x00290850,  # from tbl 0x00393DE0
    0x00290950: 0x00290888,  # from tbl 0x00393E00
    0x00290A80: 0x00290888,  # from tbl 0x00393E00
    0x00290BB0: 0x002908A8,  # from tbl 0x00393E10
    0x00290CE0: 0x002908A8,  # from tbl 0x00393E10
    0x00290DD0: 0x002908C8,  # from tbl 0x00393E20
    0x00290F50: 0x002908C8,  # from tbl 0x00393E20
    0x00290FA0: 0x00290F80,  # from tbl 0x00393E70
    0x00291040: 0x00290F80,  # from tbl 0x00393E70
    0x002910A0: 0x00290F80,  # from tbl 0x00393E70
    0x00291140: 0x002908E8,  # from tbl 0x00393E30
    0x00291280: 0x002908E8,  # from tbl 0x00393E30
    0x002912D0: 0x002912B0,  # from tbl 0x00393E80
    0x00291390: 0x002912B0,  # from tbl 0x00393E80
    0x00291410: 0x002912B0,  # from tbl 0x00393E80
    0x002914B0: 0x00290908,  # from tbl 0x00393E40
    0x00291570: 0x00290908,  # from tbl 0x00393E40
    0x00291640: 0x00290928,  # from tbl 0x00393E50
    0x00291720: 0x00290928,  # from tbl 0x00393E50
    0x00291820: 0x00290948,  # from tbl 0x00393E60
    0x00291900: 0x00290948,  # from tbl 0x00393E60
    0x002919C0: 0x00290948,  # from tbl 0x00393E60
    0x002919D0: 0x00290948,  # from tbl 0x00393E60
    0x00291BE0: 0x00291BC4,  # from tbl 0x00393E90
    0x00291DF0: 0x00291BC4,  # from tbl 0x00393E90
    0x00291F00: 0x00291BC4,  # from tbl 0x00393E90
    0x002920F0: 0x002920CC,  # from tbl 0x00393EE0
    0x00292190: 0x002920CC,  # from tbl 0x00393EE0
    0x00292230: 0x002920CC,  # from tbl 0x00393EE0
    0x002922B0: 0x00291BC4,  # from tbl 0x00393E90
    0x00292420: 0x00291BC4,  # from tbl 0x00393E90
    0x002924F0: 0x00291BC4,  # from tbl 0x00393E90
    0x00292700: 0x002926DC,  # from tbl 0x00393F40
    0x00292830: 0x002926DC,  # from tbl 0x00393F40
    0x00292870: 0x002926DC,  # from tbl 0x00393F40
    0x00292A10: 0x00291BC4,  # from tbl 0x00393E90
    0x00292AC0: 0x00292AAC,  # from tbl 0x00393F90
    0x00292B70: 0x00292AAC,  # from tbl 0x00393F90
    0x00292BF0: 0x00292BCC,  # from tbl 0x00393FA0
    0x00292C90: 0x00292BCC,  # from tbl 0x00393FA0
    0x00292D30: 0x00292BCC,  # from tbl 0x00393FA0
    0x00292DD0: 0x00292BCC,  # from tbl 0x00393FA0
    0x00292E10: 0x00291BC4,  # from tbl 0x00393E90
    0x00293030: 0x00292AAC,  # from tbl 0x00393F90
    0x00293040: 0x002934A8,  # from tbl 0x00394000
    0x00293110: 0x002926DC,  # from tbl 0x00393F40
    0x00293290: 0x00293278,  # from tbl 0x00393FC0
    0x002932F0: 0x00293278,  # from tbl 0x00393FC0
    0x00293360: 0x00293278,  # from tbl 0x00393FC0
    0x002934B0: 0x002934A8,  # from tbl 0x00394000
    0x00293660: 0x002934A8,  # from tbl 0x00394000
    0x00293740: 0x002934A8,  # from tbl 0x00394000
    0x002942F0: 0x00295028,  # from tbl 0x00394288
    0x002943E0: 0x002942C8,  # from tbl 0x00394238
    0x00294500: 0x002942C8,  # from tbl 0x00394238
    0x00294730: 0x0029471C,  # from tbl 0x00394250
    0x00294770: 0x0029471C,  # from tbl 0x00394250
    0x00294820: 0x0029471C,  # from tbl 0x00394250
    0x002948E0: 0x0029471C,  # from tbl 0x00394250
    0x002949D0: 0x0029471C,  # from tbl 0x00394250
    0x00294B40: 0x00294B18,  # from tbl 0x00394270
    0x00294C00: 0x00294B18,  # from tbl 0x00394270
    0x00294D30: 0x00294B18,  # from tbl 0x00394270
    0x00294E10: 0x00294B18,  # from tbl 0x00394270
    0x00294F00: 0x00294B18,  # from tbl 0x00394270
    0x00295050: 0x00295028,  # from tbl 0x00394288
    0x00295170: 0x00295028,  # from tbl 0x00394288
    0x00295280: 0x00295268,  # from tbl 0x003942A0
    0x002952C0: 0x00295268,  # from tbl 0x003942A0
    0x00295320: 0x00295268,  # from tbl 0x003942A0
    0x00295390: 0x00295268,  # from tbl 0x003942A0
    0x00295C60: 0x00295C48,  # from tbl 0x003942B0
    0x00295CF0: 0x00295C48,  # from tbl 0x003942B0
    0x00295D80: 0x00295C48,  # from tbl 0x003942B0
    0x00299390: 0x00299388,  # from tbl 0x003942C0
    0x002993D0: 0x00299388,  # from tbl 0x003942C0
    0x002994B0: 0x00299388,  # from tbl 0x003942C0
    0x002995F0: 0x00299388,  # from tbl 0x003942C0
    0x00299670: 0x00299668,  # from tbl 0x003942D0
    0x002996F0: 0x00299668,  # from tbl 0x003942D0
    0x002998E0: 0x00299668,  # from tbl 0x003942D0
    0x0029A640: 0x0029A3DC,  # from tbl 0x003943D0
    0x0029A660: 0x0029A3DC,  # from tbl 0x003943D0
    0x0029A7B0: 0x0029A3DC,  # from tbl 0x003943D0
    0x0029A800: 0x0029A3DC,  # from tbl 0x003943D0
    0x0029B500: 0x0029B4E4,  # from tbl 0x003943F0
    0x0029B780: 0x0029B484,  # from tbl 0x003943E0
    0x0029B8A0: 0x0029B4E4,  # from tbl 0x003943F0
    0x0029BA10: 0x0029B4E4,  # from tbl 0x003943F0
    0x0029BB20: 0x0029B4E4,  # from tbl 0x003943F0
    0x0029BC30: 0x0029BC14,  # from tbl 0x00394400
    0x0029BDD0: 0x0029BC14,  # from tbl 0x00394400
    0x0029BE70: 0x0029BC14,  # from tbl 0x00394400
    0x0029BF30: 0x0029BC14,  # from tbl 0x00394400
    0x0029C080: 0x0029C078,  # from tbl 0x00394410
    0x0029C230: 0x0029C078,  # from tbl 0x00394410
    0x0029C2C0: 0x0029C078,  # from tbl 0x00394410
    0x0029C3D0: 0x0029C3C8,  # from tbl 0x00394420
    0x0029C4C0: 0x0029C3C8,  # from tbl 0x00394420
    0x0029C5E0: 0x0029C3C8,  # from tbl 0x00394420
    0x0029C610: 0x0029C3C8,  # from tbl 0x00394420
    0x0029C7C0: 0x0029C744,  # from tbl 0x00394440
    0x0029C990: 0x0029C7A4,  # from tbl 0x00394450
    0x0029CB30: 0x0029C744,  # from tbl 0x00394440
    0x0029CC40: 0x0029C7A4,  # from tbl 0x00394450
    0x0029CD60: 0x0029C7A4,  # from tbl 0x00394450
    0x0029CEC0: 0x0029C7A4,  # from tbl 0x00394450
    0x0029D000: 0x0029CFF8,  # from tbl 0x00394460
    0x0029D0F0: 0x0029CFF8,  # from tbl 0x00394460
    0x0029D200: 0x0029CFF8,  # from tbl 0x00394460
    0x0029D220: 0x0029CFF8,  # from tbl 0x00394460
    0x0029D350: 0x0029D334,  # from tbl 0x00394470
    0x0029D370: 0x0029D368,  # from tbl 0x00394490
    0x0029D520: 0x0029D368,  # from tbl 0x00394490
    0x0029D580: 0x0029D334,  # from tbl 0x00394470
    0x0029D5A0: 0x0029D598,  # from tbl 0x003944A0
    0x0029D6B0: 0x0029D598,  # from tbl 0x003944A0
    0x0029D7A0: 0x0029D334,  # from tbl 0x00394470
    0x0029D7C0: 0x0029D7B8,  # from tbl 0x003944B0
    0x0029D8D0: 0x0029D7B8,  # from tbl 0x003944B0
    0x0029D9C0: 0x0029D334,  # from tbl 0x00394470
    0x0029D9E0: 0x0029D9D8,  # from tbl 0x003944C0
    0x0029DB10: 0x0029D9D8,  # from tbl 0x003944C0
    0x0029DC60: 0x0029D334,  # from tbl 0x00394470
    0x0029DC80: 0x0029DC78,  # from tbl 0x003944D0
    0x0029DDB0: 0x0029DC78,  # from tbl 0x003944D0
    0x0029DF00: 0x0029D334,  # from tbl 0x00394470
    0x0029DF20: 0x0029DF18,  # from tbl 0x003944E0
    0x0029E050: 0x0029DF18,  # from tbl 0x003944E0
    0x0029E1B0: 0x0029DF18,  # from tbl 0x003944E0
    0x0029E2A0: 0x0029D598,  # from tbl 0x003944A0
    0x0029E330: 0x0029DF18,  # from tbl 0x003944E0
    0x0029E770: 0x0029E768,  # from tbl 0x00394500
    0x0029E860: 0x0029E768,  # from tbl 0x00394500
    0x0029E880: 0x0029E878,  # from tbl 0x00394510
    0x0029E920: 0x0029E878,  # from tbl 0x00394510
    0x0029E940: 0x0029E768,  # from tbl 0x00394500
    0x0029E960: 0x0029E768,  # from tbl 0x00394500
    0x0029EA70: 0x0029EA54,  # from tbl 0x00394520
    0x0029ED90: 0x0029EA54,  # from tbl 0x00394520
    0x0029EEB0: 0x0029EA54,  # from tbl 0x00394520
    0x0029EFA0: 0x0029EA54,  # from tbl 0x00394520
    0x0029F0B0: 0x0029F094,  # from tbl 0x00394530
    0x0029F1A0: 0x0029F094,  # from tbl 0x00394530
    0x0029F240: 0x0029F094,  # from tbl 0x00394530
    0x0029F260: 0x0029F094,  # from tbl 0x00394530
    0x0029F3E0: 0x0029F364,  # from tbl 0x00394560
    0x0029F5B0: 0x0029F3C4,  # from tbl 0x00394570
    0x0029F750: 0x0029F364,  # from tbl 0x00394560
    0x0029F870: 0x0029F3C4,  # from tbl 0x00394570
    0x0029FA70: 0x0029FA54,  # from tbl 0x00394580
    0x0029FBF0: 0x0029FA54,  # from tbl 0x00394580
    0x0029FCF0: 0x0029F364,  # from tbl 0x00394560
    0x0029FDC0: 0x0029F3C4,  # from tbl 0x00394570
    0x0029FEC0: 0x0029FA54,  # from tbl 0x00394580
    0x0029FF70: 0x0029FA54,  # from tbl 0x00394580
    # GameTrans / GameTransSet callbacks (0x2D7C04)
    0x001788B0: 0x2D7C04,  # GameTrans callback
    0x00178970: 0x2D7C04,  # GameTrans callback
    0x001789B0: 0x2D7C04,  # GameTrans callback
    0x001789E0: 0x2D7C04,  # GameTrans callback
    0x00178A40: 0x2D7C04,  # GameTrans callback
    0x00178A90: 0x2D7C04,  # GameTrans callback
    0x00178AE0: 0x2D7C04,  # GameTrans callback
    0x00178B50: 0x2D7C04,  # GameTrans callback
    0x00178BA0: 0x2D7C04,  # GameTrans callback
    0x00178BF0: 0x2D7C04,  # GameTrans callback
    0x00178C40: 0x2D7C04,  # GameTrans callback
    0x00178CA0: 0x2D7C04,  # GameTrans callback
    0x00190790: 0x2D7C04,  # GameTrans callback
    0x002D6850: 0x2D7C04,  # GameTrans callback
    # Battle pit and work_prog tables (0x38BB90, 0x38BDxx..0x38BExx)
    0x001B25D0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B26A0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B2890: 0x002D8130,  # from tbl 0x0038BB90
    0x001B28F0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B2A80: 0x002D8130,  # from tbl 0x0038BB90
    0x001B2AD0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B2C50: 0x002D8130,  # from tbl 0x0038BB90
    0x001B2CF0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B2DB0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B32B0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B34B0: 0x002D8130,  # from tbl 0x0038BB90
    0x001B3860: 0x002D8130,  # from tbl 0x0038BB90
    0x001B8250: 0x001B8248,  # from tbl 0x0038BE80
    0x001B8270: 0x001B8248,  # from tbl 0x0038BE80
    0x001B8390: 0x001B8248,  # from tbl 0x0038BE80
    0x001B8510: 0x001B8248,  # from tbl 0x0038BE80
    0x001B8640: 0x001B8248,  # from tbl 0x0038BE80
    0x001B8670: 0x001B8248,  # from tbl 0x0038BE80
    0x001B8690: 0x001B8248,  # from tbl 0x0038BE80
    0x001B8720: 0x001B8248,  # from tbl 0x0038BE80
    # Stage and sign jump tables (0x395xxx, 0x396xxx, 0x398xxx, 0x399xxx)
    0x002C2220: 0x002C2218,  # from tbl 0x00395A70
    0x002C22D0: 0x002C2218,  # from tbl 0x00395A70
    0x002C2480: 0x002C2218,  # from tbl 0x00395A70
    0x002C25D0: 0x002C2218,  # from tbl 0x00395A70
    0x002C46E0: 0x002C4304,  # from tbl 0x00395D80
    0x002C4840: 0x002C46C4,  # from tbl 0x00395E20
    0x002C4850: 0x002C44E4,  # from tbl 0x00395DD0
    0x002C48A0: 0x002C4544,  # from tbl 0x00395DE0
    0x002C48B0: 0x002C45A4,  # from tbl 0x00395DF0
    0x002C48C0: 0x002C4604,  # from tbl 0x00395E00
    0x002C4AE0: 0x002C4304,  # from tbl 0x00395D80
    0x002C4B40: 0x002C4364,  # from tbl 0x00395D90
    0x002C4BB0: 0x002C43C4,  # from tbl 0x00395DA0
    0x002C4C10: 0x002C4424,  # from tbl 0x00395DB0
    0x002C4C70: 0x002C4484,  # from tbl 0x00395DC0
    0x002C4D10: 0x002C44E4,  # from tbl 0x00395DD0
    0x002C4D50: 0x002C4544,  # from tbl 0x00395DE0
    0x002C4DB0: 0x002C45A4,  # from tbl 0x00395DF0
    0x002C4E30: 0x002C4604,  # from tbl 0x00395E00
    0x002C4EC0: 0x002C4664,  # from tbl 0x00395E10
    0x002C4F20: 0x002C46C4,  # from tbl 0x00395E20
    0x002C4FE0: 0x002C46C4,  # from tbl 0x00395E20
    0x002C5000: 0x002C46C4,  # from tbl 0x00395E20
    0x002C92A0: 0x002C9990,  # from tbl 0x003963E0
    0x002C9680: 0x002C9990,  # from tbl 0x003963E0
    0x002C9750: 0x002C9990,  # from tbl 0x003963E0
    0x002C9900: 0x002C9990,  # from tbl 0x003963E0
    0x002D2EA0: 0x002D2E64,  # from tbl 0x003998F0
    0x002D3040: 0x002D2E64,  # from tbl 0x003998F0
    0x002D32D0: 0x002D2E64,  # from tbl 0x003998F0
    0x002D3400: 0x002D2E64,  # from tbl 0x003998F0
    0x002D3BC0: 0x002D3BB8,  # from tbl 0x00399910
    0x002D3D40: 0x002D3BB8,  # from tbl 0x00399910
    0x002D3F10: 0x002D3BB8,  # from tbl 0x00399910
    0x002D4110: 0x002D3BB8,  # from tbl 0x00399910
    0x002D4120: 0x002D3BB8,  # from tbl 0x00399910
    0x002D4740: 0x002D3BB8,  # from tbl 0x00399910
    0x002D4AD0: 0x002D3BB8,  # from tbl 0x00399910
    0x002D4C80: 0x002D3BB8,  # from tbl 0x00399910
    0x002D4D50: 0x002D3BB8,  # from tbl 0x00399910
    0x002D4F70: 0x002D3BB8,  # from tbl 0x00399910
    0x002D5010: 0x002D3BB8,  # from tbl 0x00399910
    0x2C9FB0: 0x2D5A18,  # stage_wk[0]: stage_wk_jmp_tbl
    0x2CAE90: 0x2D5A18,  # stage_wk[1]: stage_wk_jmp_tbl
    0x2CB170: 0x2D5A18,  # stage_wk[2]: stage_wk_jmp_tbl
    0x2CC420: 0x2D5A18,  # stage_wk[3]: stage_wk_jmp_tbl
    0x2CCBD0: 0x2D5A18,  # stage_wk[4]: stage_wk_jmp_tbl
    0x2CD6B0: 0x2D5A18,  # stage_wk[5]: stage_wk_jmp_tbl
    0x2D04F0: 0x2D5A18,  # stage_wk[6]: stage_wk_jmp_tbl
    0x2D0DD0: 0x2D5A18,  # stage_wk[7]: stage_wk_jmp_tbl
    0x2D2860: 0x2D5A18,  # stage_wk[8]: stage_wk_jmp_tbl
    0x145360: 0x2D5A18,  # stage_wk[9]: stage_wk_jmp_tbl
    0x2D2E10: 0x2D5A18,  # stage_wk[10]: stage_wk_jmp_tbl
    0x1505C0: 0x2D8130,  # Work_set callback from Work_move
    0x150F60: 0x2D8130,  # Work_set callback from Work_move
    0x1518D0: 0x2D8130,  # Work_set callback from Work_move
    0x157960: 0x2D8130,  # Work_set callback from Work_move
    0x15C2B0: 0x2D8130,  # Work_set callback from Work_move
    0x15F820: 0x2D8130,  # Work_set callback from Work_move
    0x160C20: 0x2D8130,  # Work_set callback from Work_move
    0x168F80: 0x2D8130,  # Work_set callback from Work_move
    0x16C440: 0x2D8130,  # Work_set callback from Work_move
    0x16EC20: 0x2D8130,  # Work_set callback from Work_move
    0x16F640: 0x2D8130,  # Work_set callback from Work_move
    0x170B20: 0x2D8130,  # Work_set callback from Work_move
    0x171BE0: 0x2D8130,  # Work_set callback from Work_move
    0x1737C0: 0x2D8130,  # Work_set callback from Work_move
    0x1744F0: 0x2D8130,  # Work_set callback from Work_move
    0x174AF0: 0x2D8130,  # Work_set callback from Work_move
    0x1768D0: 0x2D8130,  # Work_set callback from Work_move
    0x178140: 0x2D8130,  # Work_set callback from Work_move
    0x179890: 0x2D8130,  # Work_set callback from Work_move
    0x179DA0: 0x2D8130,  # Work_set callback from Work_move
    0x17A500: 0x2D8130,  # Work_set callback from Work_move
    0x17A5B0: 0x2D8130,  # Work_set callback from Work_move
    0x17AAB0: 0x2D8130,  # Work_set callback from Work_move
    0x17AD90: 0x2D8130,  # Work_set callback from Work_move
    0x17B080: 0x2D8130,  # Work_set callback from Work_move
    0x17B360: 0x2D8130,  # Work_set callback from Work_move
    0x17B670: 0x2D8130,  # Work_set callback from Work_move
    0x17B9C0: 0x2D8130,  # Work_set callback from Work_move
    0x17BC90: 0x2D8130,  # Work_set callback from Work_move
    0x17C190: 0x2D8130,  # Work_set callback from Work_move
    0x17C4D0: 0x2D8130,  # Work_set callback from Work_move
    0x17C9E0: 0x2D8130,  # Work_set callback from Work_move
    0x17CCE0: 0x2D8130,  # Work_set callback from Work_move
    0x17CFE0: 0x2D8130,  # Work_set callback from Work_move
    0x17D2D0: 0x2D8130,  # Work_set callback from Work_move
    0x17D730: 0x2D8130,  # Work_set callback from Work_move
    0x17DAA0: 0x2D8130,  # Work_set callback from Work_move
    0x17DEE0: 0x2D8130,  # Work_set callback from Work_move
    0x1802C0: 0x2D8130,  # Work_set callback from Work_move
    0x1804D0: 0x2D8130,  # Work_set callback from Work_move
    0x1807F0: 0x2D8130,  # Work_set callback from Work_move
    0x180BC0: 0x2D8130,  # Work_set callback from Work_move
    0x180C90: 0x2D8130,  # Work_set callback from Work_move
    0x181130: 0x2D8130,  # Work_set callback from Work_move
    0x181440: 0x2D8130,  # Work_set callback from Work_move
    0x181810: 0x2D8130,  # Work_set callback from Work_move
    0x1818F0: 0x2D8130,  # Work_set callback from Work_move
    0x181F60: 0x2D8130,  # Work_set callback from Work_move
    0x182010: 0x2D8130,  # Work_set callback from Work_move
    0x182490: 0x2D8130,  # Work_set callback from Work_move
    0x182760: 0x2D8130,  # Work_set callback from Work_move
    0x182A40: 0x2D8130,  # Work_set callback from Work_move
    0x182E20: 0x2D8130,  # Work_set callback from Work_move
    0x182ED0: 0x2D8130,  # Work_set callback from Work_move
    0x1833F0: 0x2D8130,  # Work_set callback from Work_move
    0x1834F0: 0x2D8130,  # Work_set callback from Work_move
    0x1839B0: 0x2D8130,  # Work_set callback from Work_move
    0x183CE0: 0x2D8130,  # Work_set callback from Work_move
    0x183FA0: 0x2D8130,  # Work_set callback from Work_move
    0x184280: 0x2D8130,  # Work_set callback from Work_move
    0x18CF90: 0x2D8130,  # Work_set callback from Work_move
    0x1969A0: 0x2D8130,  # Work_set callback from Work_move
    0x1974F0: 0x2D8130,  # Work_set callback from Work_move
    0x197A10: 0x2D8130,  # Work_set callback from Work_move
    0x198680: 0x2D8130,  # Work_set callback from Work_move
    0x1A4830: 0x2D8130,  # Work_set callback from Work_move
    0x1A5C20: 0x2D8130,  # Work_set callback from Work_move
    0x1A88A0: 0x2D8130,  # Work_set callback from Work_move
    0x1AA310: 0x2D8130,  # Work_set callback from Work_move
    0x1AB7A0: 0x2D8130,  # Work_set callback from Work_move
    0x1AD260: 0x2D8130,  # Work_set callback from Work_move
    0x1AEC60: 0x2D8130,  # Work_set callback from Work_move
    0x1B1920: 0x2D8130,  # Work_set callback from Work_move
    0x1B1C40: 0x2D8130,  # Work_set callback from Work_move
    0x1B2330: 0x2D8130,  # Work_set callback from Work_move
    0x1B2440: 0x2D8130,  # Work_set callback from Work_move
    0x1B25C0: 0x2D8130,  # Work_set callback from Work_move
    0x1B3950: 0x2D8130,  # Work_set callback from Work_move
    0x1B3FA0: 0x2D8130,  # Work_set callback from Work_move
    0x1B4100: 0x2D8130,  # Work_set callback from Work_move
    0x1B4250: 0x2D8130,  # Work_set callback from Work_move
    0x1B4460: 0x2D8130,  # Work_set callback from Work_move
    0x1B45E0: 0x2D8130,  # Work_set callback from Work_move
    0x1B4600: 0x2D8130,  # Work_set callback from Work_move
    0x1B4850: 0x2D8130,  # Work_set callback from Work_move
    0x1B4A00: 0x2D8130,  # Work_set callback from Work_move
    0x1B4AC0: 0x2D8130,  # Work_set callback from Work_move
    0x1B4BA0: 0x2D8130,  # Work_set callback from Work_move
    0x275490: 0x2D8130,  # Work_set callback from Work_move
    0x275800: 0x2D8130,  # Work_set callback from Work_move
    0x275AB0: 0x2D8130,  # Work_set callback from Work_move
    0x275FF0: 0x2D8130,  # Work_set callback from Work_move
    0x276380: 0x2D8130,  # Work_set callback from Work_move
    0x2766B0: 0x2D8130,  # Work_set callback from Work_move
    0x2769D0: 0x2D8130,  # Work_set callback from Work_move
    0x276DA0: 0x2D8130,  # Work_set callback from Work_move
    0x2773E0: 0x2D8130,  # Work_set callback from Work_move
    0x277F10: 0x2D8130,  # Work_set callback from Work_move
    0x2780F0: 0x2D8130,  # Work_set callback from Work_move
    0x278950: 0x2D8130,  # Work_set callback from Work_move
    0x27BBC0: 0x2D8130,  # Work_set callback from Work_move
    0x27BC90: 0x2D8130,  # Work_set callback from Work_move
    0x27C7F0: 0x2D8130,  # Work_set callback from Work_move
    0x27D3A0: 0x2D8130,  # Work_set callback from Work_move
    0x27DEA0: 0x2D8130,  # Work_set callback from Work_move
    0x27E190: 0x2D8130,  # Work_set callback from Work_move
    0x27E3C0: 0x2D8130,  # Work_set callback from Work_move
    0x27E670: 0x2D8130,  # Work_set callback from Work_move
    0x27E9D0: 0x2D8130,  # Work_set callback from Work_move
    0x27EC20: 0x2D8130,  # Work_set callback from Work_move
    0x27FFD0: 0x2D8130,  # Work_set callback from Work_move
    0x283190: 0x2D8130,  # Work_set callback from Work_move
    0x285020: 0x2D8130,  # Work_set callback from Work_move
    0x285E40: 0x2D8130,  # Work_set callback from Work_move
    0x286C80: 0x2D8130,  # Work_set callback from Work_move
    0x287000: 0x2D8130,  # Work_set callback from Work_move
    0x287090: 0x2D8130,  # Work_set callback from Work_move
    0x287540: 0x2D8130,  # Work_set callback from Work_move
    0x2879B0: 0x2D8130,  # Work_set callback from Work_move
    0x287ED0: 0x2D8130,  # Work_set callback from Work_move
    0x289A40: 0x2D8130,  # Work_set callback from Work_move
    0x28A6C0: 0x2D8130,  # Work_set callback from Work_move
    0x28A750: 0x2D8130,  # Work_set callback from Work_move
    0x28ABF0: 0x2D8130,  # Work_set callback from Work_move
    0x28B210: 0x2D8130,  # Work_set callback from Work_move
    0x28D090: 0x2D8130,  # Work_set callback from Work_move
    0x28D120: 0x2D8130,  # Work_set callback from Work_move
    0x28D440: 0x2D8130,  # Work_set callback from Work_move
    0x28DDF0: 0x2D8130,  # Work_set callback from Work_move
    0x28F7B0: 0x2D8130,  # Work_set callback from Work_move
    0x28FFF0: 0x2D8130,  # Work_set callback from Work_move
    0x2905E0: 0x2D8130,  # Work_set callback from Work_move
    0x2907B0: 0x2D8130,  # Work_set callback from Work_move
    0x2931F0: 0x2D8130,  # Work_set callback from Work_move
    0x293490: 0x2D8130,  # Work_set callback from Work_move
    0x29B4A0: 0x2D8130,  # Work_set callback from Work_move
    0x29C000: 0x2D8130,  # Work_set callback from Work_move
    0x29CF80: 0x2D8130,  # Work_set callback from Work_move
    0x29D2F0: 0x2D8130,  # Work_set callback from Work_move
    0x29E6F0: 0x2D8130,  # Work_set callback from Work_move
    0x29EA10: 0x2D8130,  # Work_set callback from Work_move
    0x29F050: 0x2D8130,  # Work_set callback from Work_move
    0x2A0EE0: 0x2D8130,  # Work_set callback from Work_move
    0x2A0F40: 0x2D8130,  # Work_set callback from Work_move
    0x2A1950: 0x2D8130,  # Work_set callback from Work_move
    0x2A19B0: 0x2D8130,  # Work_set callback from Work_move
    0x2A2270: 0x2D8130,  # Work_set callback from Work_move
    0x2A34F0: 0x2D8130,  # Work_set callback from Work_move
    0x2A3960: 0x2D8130,  # Work_set callback from Work_move
    0x2A4400: 0x2D8130,  # Work_set callback from Work_move
    0x2A55D0: 0x2D8130,  # Work_set callback from Work_move
    0x2A6A00: 0x2D8130,  # Work_set callback from Work_move
    0x2A79F0: 0x2D8130,  # Work_set callback from Work_move
    0x2A7EA0: 0x2D8130,  # Work_set callback from Work_move
    0x2A8380: 0x2D8130,  # Work_set callback from Work_move
    0x2AC5F0: 0x2D8130,  # Work_set callback from Work_move
    0x2AD4E0: 0x2D8130,  # Work_set callback from Work_move
    0x2AD820: 0x2D8130,  # Work_set callback from Work_move
    0x2AEC20: 0x2D8130,  # Work_set callback from Work_move
    0x2B2130: 0x2D8130,  # Work_set callback from Work_move
    0x2B3BD0: 0x2D8130,  # Work_set callback from Work_move
    0x2B6860: 0x2D8130,  # Work_set callback from Work_move
    0x2B7770: 0x2D8130,  # Work_set callback from Work_move
    0x2B82B0: 0x2D8130,  # Work_set callback from Work_move
    0x2B87E0: 0x2D8130,  # Work_set callback from Work_move
    0x2BA7E0: 0x2D8130,  # Work_set callback from Work_move
    0x2C15E0: 0x2D8130,  # Work_set callback from Work_move
    0x2C1880: 0x2D8130,  # Work_set callback from Work_move
    0x2C2200: 0x2D8130,  # Work_set callback from Work_move
    0x2C2A00: 0x2D8130,  # Work_set callback from Work_move
    0x2C3100: 0x2D8130,  # Work_set callback from Work_move
    0x2C3940: 0x2D8130,  # Work_set callback from Work_move
    0x2C5490: 0x2D8130,  # Work_set callback from Work_move
    0x2C5AB0: 0x2D8130,  # Work_set callback from Work_move
    0x2C5E70: 0x2D8130,  # Work_set callback from Work_move
    0x2C61D0: 0x2D8130,  # Work_set callback from Work_move
    0x2C64A0: 0x2D8130,  # Work_set callback from Work_move
    0x2C6A70: 0x2D8130,  # Work_set callback from Work_move
    0x2C6E00: 0x2D8130,  # Work_set callback from Work_move
    0x2C6ED0: 0x2D8130,  # Work_set callback from Work_move
    0x2C70A0: 0x2D8130,  # Work_set callback from Work_move
    0x2C7220: 0x2D8130,  # Work_set callback from Work_move
    0x2C76D0: 0x2D8130,  # Work_set callback from Work_move
    0x2C9990: 0x2D8130,  # Work_set callback from Work_move
    0x2C99C0: 0x2D8130,  # Work_set callback from Work_move
    0x2D3BA0: 0x2D8130,  # Work_set callback from Work_move
    0x2DAA50: 0x2D8130,  # Work_set callback from Work_move
    0x2E5B80: 0x2D8130,  # Work_set callback from Work_move
    0x3015D0: 0x2D8130,  # Work_set callback from Work_move
    0x337D50: 0x2D8130,  # Work_set callback from Work_move
    0x33C530: 0x2D8130,  # Work_set callback from Work_move
    0x341C30: 0x2D8130,  # Work_set callback from Work_move
    0x34A160: 0x2D8130,  # Work_set callback from Work_move
    0x3594B0: 0x2D8130,  # Work_set callback from Work_move
    0x35B4C0: 0x2D8130,  # Work_set callback from Work_move
    0x35E6F0: 0x2D8130,  # Work_set callback from Work_move
    0x35F9C0: 0x2D8130,  # Work_set callback from Work_move
    0x3635E0: 0x2D8130,  # Work_set callback from Work_move
    0x365640: 0x2D8130,  # Work_set callback from Work_move
    0x2C9FE0: 0x2C9FD0,  # st00_wk_jmp_tbl[0]
    0x2C9FF0: 0x2C9FD0,  # st00_wk_jmp_tbl[1]
    0x2CA060: 0x2C9FD0,  # st00_wk_jmp_tbl[2]
    0x2CA0B0: 0x2C9FD0,  # st00_wk_jmp_tbl[3]
    0x2CA140: 0x2C9FD0,  # st00_wk_jmp_tbl[4]
    0x2CA1C0: 0x2C9FD0,  # st00_wk_jmp_tbl[5]
    0x2CA260: 0x2C9FD0,  # st00_wk_jmp_tbl[6]
    0x2CA400: 0x2C9FD0,  # st00_wk_jmp_tbl[7]
    0x2CA660: 0x2C9FD0,  # st00_wk_jmp_tbl[8]
    0x2CA890: 0x2C9FD0,  # st00_wk_jmp_tbl[9]
    0x2CACE0: 0x2C9FD0,  # st00_wk_jmp_tbl[10]
    0x2CACF0: 0x2C9FD0,  # st00_wk_jmp_tbl[11]
    0x2CAD60: 0x2C9FD0,  # st00_wk_jmp_tbl[12]
    0x2CADD0: 0x2C9FD0,  # st00_wk_jmp_tbl[13]
    0x2CAE40: 0x2C9FD0,  # st00_wk_jmp_tbl[14]
    0x2CAEC0: 0x2CAEB0,  # st01_wk_jmp_tbl[0]
    0x2CAED0: 0x2CAEB0,  # st01_wk_jmp_tbl[1]
    0x2CAEF0: 0x2CAEB0,  # st01_wk_jmp_tbl[2]
    0x2CAF50: 0x2CAEB0,  # st01_wk_jmp_tbl[3]
    0x2CB0B0: 0x2CAEB0,  # st01_wk_jmp_tbl[4]
    0x2CB120: 0x2CAEB0,  # st01_wk_jmp_tbl[5]
    0x2CB1A0: 0x2CB190,  # st02_wk_jmp_tbl[0]
    0x2CB1B0: 0x2CB190,  # st02_wk_jmp_tbl[1]
    0x2CB250: 0x2CB190,  # st02_wk_jmp_tbl[2]
    0x2CB320: 0x2CB190,  # st02_wk_jmp_tbl[3]
    0x2CB6E0: 0x2CB190,  # st02_wk_jmp_tbl[4]
    0x2CBCD0: 0x2CB190,  # st02_wk_jmp_tbl[5]
    0x2CBD70: 0x2CB190,  # st02_wk_jmp_tbl[6]
    0x2CBF40: 0x2CB190,  # st02_wk_jmp_tbl[7]
    0x2CBFB0: 0x2CB190,  # st02_wk_jmp_tbl[8]
    0x2CC140: 0x2CB190,  # st02_wk_jmp_tbl[9]
    0x2CC290: 0x2CB190,  # st02_wk_jmp_tbl[10]
    0x2CC360: 0x2CB190,  # st02_wk_jmp_tbl[11]
    0x2CC450: 0x2CC440,  # st03_wk_jmp_tbl[0]
    0x2CC460: 0x2CC440,  # st03_wk_jmp_tbl[1]
    0x2CC490: 0x2CC440,  # st03_wk_jmp_tbl[2]
    0x2CC910: 0x2CC440,  # st03_wk_jmp_tbl[3]
    0x2CC940: 0x2CC440,  # st03_wk_jmp_tbl[4]
    0x2CC9C0: 0x2CC440,  # st03_wk_jmp_tbl[5]
    0x2CCA50: 0x2CC440,  # st03_wk_jmp_tbl[6]
    0x2CCC00: 0x2CCBF0,  # st04_wk_jmp_tbl[0]
    0x2CCD50: 0x2CCBF0,  # st04_wk_jmp_tbl[1]
    0x2CD0F0: 0x2CCBF0,  # st04_wk_jmp_tbl[2]
    0x2CD340: 0x2CCBF0,  # st04_wk_jmp_tbl[3]
    0x2CD370: 0x2CCBF0,  # st04_wk_jmp_tbl[4]
    0x2CD410: 0x2CCBF0,  # st04_wk_jmp_tbl[5]
    0x2CD440: 0x2CCBF0,  # st04_wk_jmp_tbl[6]
    0x2CD470: 0x2CCBF0,  # st04_wk_jmp_tbl[7]
    0x2CD580: 0x2CCBF0,  # st04_wk_jmp_tbl[8]
    0x2CD5F0: 0x2CCBF0,  # st04_wk_jmp_tbl[9]
    0x2CD6D0: 0x2CD6D0,  # st05_wk_jmp_tbl[0]
    0x2CD730: 0x2CD6D0,  # st05_wk_jmp_tbl[1]
    0x2CDA60: 0x2CD6D0,  # st05_wk_jmp_tbl[2]
    0x2CDB30: 0x2CD6D0,  # st05_wk_jmp_tbl[3]
    0x2CDC40: 0x2CD6D0,  # st05_wk_jmp_tbl[4]
    0x2CDD10: 0x2CD6D0,  # st05_wk_jmp_tbl[5]
    0x2CDEC0: 0x2CD6D0,  # st05_wk_jmp_tbl[6]
    0x2CDFB0: 0x2CD6D0,  # st05_wk_jmp_tbl[7]
    0x2CE170: 0x2CD6D0,  # st05_wk_jmp_tbl[8]
    0x2CE390: 0x2CD6D0,  # st05_wk_jmp_tbl[9]
    0x2CE490: 0x2CD6D0,  # st05_wk_jmp_tbl[10]
    0x2CE610: 0x2CD6D0,  # st05_wk_jmp_tbl[11]
    0x2CE860: 0x2CD6D0,  # st05_wk_jmp_tbl[12]
    0x2CEA30: 0x2CD6D0,  # st05_wk_jmp_tbl[13]
    0x2CEAD0: 0x2CD6D0,  # st05_wk_jmp_tbl[14]
    0x2CECE0: 0x2CD6D0,  # st05_wk_jmp_tbl[15]
    0x2CED50: 0x2CD6D0,  # st05_wk_jmp_tbl[16]
    0x2CEEB0: 0x2CD6D0,  # st05_wk_jmp_tbl[17]
    0x2CEFC0: 0x2CD6D0,  # st05_wk_jmp_tbl[18]
    0x2D0520: 0x2D0510,  # st06_wk_jmp_tbl[0]
    0x2D05D0: 0x2D0510,  # st06_wk_jmp_tbl[1]
    0x2D0670: 0x2D0510,  # st06_wk_jmp_tbl[2]
    0x2D07D0: 0x2D0510,  # st06_wk_jmp_tbl[3]
    0x2D0A60: 0x2D0510,  # st06_wk_jmp_tbl[4]
    0x2D0AD0: 0x2D0510,  # st06_wk_jmp_tbl[5]
    0x2D0B40: 0x2D0510,  # st06_wk_jmp_tbl[6]
    0x2D0BD0: 0x2D0510,  # st06_wk_jmp_tbl[7]
    0x2D0C70: 0x2D0510,  # st06_wk_jmp_tbl[8]
    0x2D0D10: 0x2D0510,  # st06_wk_jmp_tbl[9]
    0x2D0E00: 0x2D0DF0,  # st07_wk_jmp_tbl[0]
    0x2D0E50: 0x2D0DF0,  # st07_wk_jmp_tbl[1]
    0x2D1320: 0x2D0DF0,  # st07_wk_jmp_tbl[2]
    0x2D1440: 0x2D0DF0,  # st07_wk_jmp_tbl[3]
    0x2D14F0: 0x2D0DF0,  # st07_wk_jmp_tbl[4]
    0x2D17D0: 0x2D0DF0,  # st07_wk_jmp_tbl[5]
    0x2D18C0: 0x2D0DF0,  # st07_wk_jmp_tbl[6]
    0x2D1A00: 0x2D0DF0,  # st07_wk_jmp_tbl[7]
    0x2D1AF0: 0x2D0DF0,  # st07_wk_jmp_tbl[8]
    0x2D1C60: 0x2D0DF0,  # st07_wk_jmp_tbl[9]
    0x2D1ED0: 0x2D0DF0,  # st07_wk_jmp_tbl[10]
    0x2D21F0: 0x2D0DF0,  # st07_wk_jmp_tbl[11]
    0x2D23F0: 0x2D0DF0,  # st07_wk_jmp_tbl[12]
    0x2D26A0: 0x2D0DF0,  # st07_wk_jmp_tbl[13]
    0x2D26B0: 0x2D0DF0,  # st07_wk_jmp_tbl[14]
    0x2D2730: 0x2D0DF0,  # st07_wk_jmp_tbl[15]
    0x2D2890: 0x2D2880,  # st08_wk_jmp_tbl[0]
    0x2D28A0: 0x2D2880,  # st08_wk_jmp_tbl[1]
    0x2D2980: 0x2D2880,  # st08_wk_jmp_tbl[2]
    0x2D2A10: 0x2D2880,  # st08_wk_jmp_tbl[3]
    0x2D2A50: 0x2D2880,  # st08_wk_jmp_tbl[4]
    0x2D2AA0: 0x2D2880,  # st08_wk_jmp_tbl[5]
    0x2D2CA0: 0x2D2880,  # st08_wk_jmp_tbl[6]
    0x2D2D00: 0x2D2880,  # st08_wk_jmp_tbl[7]
    0x2D2D90: 0x2D2880,  # st08_wk_jmp_tbl[8]
    0x145390: 0x145380,  # st09_wk_jmp_tbl[0]
    0x1453A0: 0x145380,  # st09_wk_jmp_tbl[1]
    0x145510: 0x145380,  # st09_wk_jmp_tbl[2]
    0x145640: 0x145380,  # st09_wk_jmp_tbl[3]
    0x145840: 0x145380,  # st09_wk_jmp_tbl[4]
    0x145910: 0x145380,  # st09_wk_jmp_tbl[5]
    0x2D2E30: 0x2D2E30,  # st0a_wk_jmp_tbl[0]

    # Effect engine jump tables (pls/efct across 0x17xxxx and 0x28xxxx)
    0x00170290: 0x00385960,
    0x00170350: 0x00385960,
    0x001703B0: 0x00385960,
    0x00170480: 0x00385960,
    0x001704C0: 0x00385960,
    0x00171130: 0x00386710,
    0x00171260: 0x00386710,
    0x00171300: 0x00386710,
    0x00171520: 0x00386710,
    0x00171CE0: 0x00386720,
    0x00172110: 0x00386720,
    0x001724C0: 0x00386720,
    0x00172870: 0x00386720,
    0x00172A00: 0x00386720,
    0x00172C00: 0x00386720,
    0x00172D30: 0x00386720,
    0x00172FA0: 0x003868D0,
    0x00173090: 0x003868D0,
    0x00173130: 0x003868D0,
    0x00173250: 0x003868D0,
    0x00173A10: 0x00386BD0,
    0x00173B20: 0x00386BD0,
    0x00173BC0: 0x00386BD0,
    0x00173D00: 0x00386BD0,
    0x00174CA0: 0x00387510,
    0x00174DC0: 0x00387510,
    0x00174E70: 0x00387510,
    0x00174FF0: 0x00387510,
    0x001762B0: 0x00387A80,
    0x001763B0: 0x00387A80,
    0x00176450: 0x00387A80,
    0x00176570: 0x00387A80,
    0x00176920: 0x00387A90,
    0x00176930: 0x00387A90,
    0x001769E0: 0x00387A90,
    0x00176B40: 0x00387A90,
    0x00176E50: 0x00387A90,
    0x001771F0: 0x00387A90,
    0x00177430: 0x00387A90,
    0x00177B40: 0x00387D60,
    0x00177C40: 0x00387D60,
    0x00177CE0: 0x00387D60,
    0x00177E00: 0x00387D60,
    0x0017A660: 0x00387ED0,
    0x0017A700: 0x00387EE0,
    0x0017A7A0: 0x00387ED0,
    0x0017A810: 0x00387EE0,
    0x0017A880: 0x00387ED0,
    0x0017A880: 0x00387EE0,
    0x0017A890: 0x00387ED0,
    0x0017A890: 0x00387EE0,
    0x0017AB60: 0x00387EF0,
    0x0017AC00: 0x00387EF0,
    0x0017AC70: 0x00387EF0,
    0x0017AC80: 0x00387EF0,
    0x0017AE50: 0x00387F00,
    0x0017AEF0: 0x00387F00,
    0x0017AF60: 0x00387F00,
    0x0017AF70: 0x00387F00,
    0x0017B130: 0x00387F10,
    0x0017B1D0: 0x00387F10,
    0x0017B240: 0x00387F10,
    0x0017B250: 0x00387F10,
    0x0017B440: 0x00387F20,
    0x0017B4E0: 0x00387F20,
    0x0017B550: 0x00387F20,
    0x0017B560: 0x00387F20,
    0x0017B720: 0x00387F30,
    0x0017B7C0: 0x00387F30,
    0x0017B830: 0x00387F30,
    0x0017B830: 0x00387F50,
    0x0017B830: 0x00387F70,
    0x0017B840: 0x00387F30,
    0x0017B840: 0x00387F50,
    0x0017B840: 0x00387F70,
    0x0017BD40: 0x00387F50,
    0x0017BEB0: 0x00387F50,
    0x0017C580: 0x00387F70,
    0x0017C6F0: 0x00387F70,
    0x0017CA90: 0x00387F80,
    0x0017CB30: 0x00387F80,
    0x0017CBA0: 0x00387F80,
    0x0017CBB0: 0x00387F80,
    0x0017CD60: 0x00387F90,
    0x0017CE00: 0x00387F90,
    0x0017CE70: 0x00387F90,
    0x0017CE80: 0x00387F90,
    0x0017D090: 0x00387FA0,
    0x0017D130: 0x00387FA0,
    0x0017D1A0: 0x00387FA0,
    0x0017D1A0: 0x00387FB0,
    0x0017D1C0: 0x00387FA0,
    0x0017D1C0: 0x00387FB0,
    0x0017D390: 0x00387FB0,
    0x0017D500: 0x00387FB0,
    0x0017D7D0: 0x00387FC0,
    0x0017D830: 0x00387FC0,
    0x0017DA00: 0x00387FC0,
    0x0017DA20: 0x00387FC0,
    0x0017DB50: 0x00387FD0,
    0x0017DBF0: 0x00387FD0,
    0x0017DC90: 0x00387FD0,
    0x0017DCA0: 0x00387FD0,
    0x0017E010: 0x00388E70,
    0x0017E0A0: 0x00388E70,
    0x0017E340: 0x00388E70,
    0x0017E7D0: 0x00388E70,
    0x0017EA60: 0x00388E70,
    0x0017EC10: 0x00388E70,
    0x0017EC10: 0x00388E70,
    0x0017EE50: 0x00388E70,
    0x0017F010: 0x00388E70,
    0x0017F460: 0x00388E70,
    0x0017F660: 0x00388E70,
    0x0017F7D0: 0x00388E70,
    0x0017FAA0: 0x00388E70,
    0x0017FCB0: 0x00388E70,
    0x00180580: 0x00388F70,
    0x00180620: 0x00388F70,
    0x001806D0: 0x00388F70,
    0x001806E0: 0x00388F70,
    0x001808C0: 0x00388F80,
    0x00180960: 0x00388F80,
    0x001809D0: 0x00388F80,
    0x001809E0: 0x00388F80,
    0x00180D60: 0x00388F90,
    0x00180E00: 0x00388FA0,
    0x00180EA0: 0x00388F90,
    0x00180F10: 0x00388FA0,
    0x00180F80: 0x00388F90,
    0x00180F80: 0x00388FA0,
    0x00180F90: 0x00388F90,
    0x00180F90: 0x00388FA0,
    0x00181210: 0x00388FB0,
    0x001812B0: 0x00388FB0,
    0x00181320: 0x00388FB0,
    0x00181330: 0x00388FB0,
    0x001814F0: 0x00388FC0,
    0x00181580: 0x00388FC0,
    0x001816B0: 0x00388FC0,
    0x001816D0: 0x00388FC0,
    0x001819C0: 0x00388FD0,
    0x00181A80: 0x00388FE0,
    0x00181B30: 0x00388FD0,
    0x00181BE0: 0x00388FE0,
    0x00181C80: 0x00388FD0,
    0x00181C80: 0x00388FE0,
    0x00181C90: 0x00388FD0,
    0x00181C90: 0x00388FE0,
    0x001820C0: 0x00388FF0,
    0x00182160: 0x00389000,
    0x00182200: 0x00388FF0,
    0x00182270: 0x00389000,
    0x001822E0: 0x00388FF0,
    0x001822E0: 0x00389000,
    0x001822F0: 0x00388FF0,
    0x001822F0: 0x00389000,
    0x00182530: 0x00389010,
    0x001825D0: 0x00389010,
    0x00182640: 0x00389010,
    0x00182650: 0x00389010,
    0x00182810: 0x00389020,
    0x001828B0: 0x00389020,
    0x00182920: 0x00389020,
    0x00182930: 0x00389020,
    0x00182AF0: 0x00389030,
    0x00182B90: 0x00389030,
    0x00182C00: 0x00389030,
    0x00182C10: 0x00389030,
    0x00182F80: 0x00389040,
    0x00183020: 0x00389050,
    0x001830C0: 0x00389040,
    0x00183130: 0x00389050,
    0x001831A0: 0x00389040,
    0x001831A0: 0x00389050,
    0x001831B0: 0x00389040,
    0x001831B0: 0x00389050,
    0x001835E0: 0x00389060,
    0x00183680: 0x00389070,
    0x00183720: 0x00389060,
    0x00183790: 0x00389070,
    0x00183800: 0x00389060,
    0x00183800: 0x00389070,
    0x00183810: 0x00389060,
    0x00183810: 0x00389070,
    0x00183A70: 0x00389080,
    0x00183B20: 0x00389080,
    0x00183B90: 0x00389080,
    0x00183B90: 0x00389090,
    0x00183BA0: 0x00389080,
    0x00183BA0: 0x00389090,
    0x00183D90: 0x00389090,
    0x00183E50: 0x00389090,
    0x00184050: 0x003890A0,
    0x001840F0: 0x003890A0,
    0x00184190: 0x003890A0,
    0x001841A0: 0x003890A0,
    0x00184360: 0x003890B0,
    0x00184400: 0x003890B0,
    0x00184470: 0x003890B0,
    0x00184480: 0x003890B0,
    0x001845A0: 0x00389520,
    0x001846B0: 0x00389520,
    0x00184810: 0x00389520,
    0x001849B0: 0x00389520,
    0x00185410: 0x00389540,
    0x001854E0: 0x00389580,
    0x00185520: 0x00389580,
    0x00185570: 0x00389580,
    0x001855C0: 0x00389580,
    0x00185610: 0x00389580,
    0x00185710: 0x00389580,
    0x00185790: 0x00389580,
    0x00185830: 0x00389580,
    0x001858F0: 0x00389580,
    0x00185960: 0x00389580,
    0x001859B0: 0x00389580,
    0x00185A00: 0x00389580,
    0x00185A50: 0x00389580,
    0x00185A70: 0x00389580,
    0x00185AB0: 0x00389580,
    0x00185B30: 0x00389580,
    0x00185BB0: 0x00389580,
    0x00185C00: 0x00389580,
    0x00185C80: 0x00389580,
    0x00185CA0: 0x00389540,
    0x00185D20: 0x003895D0,
    0x00185DA0: 0x003895D0,
    0x00185E20: 0x003895D0,
    0x00185EF0: 0x003895D0,
    0x00185F50: 0x003895D0,
    0x00185FB0: 0x003895D0,
    0x00186040: 0x003895D0,
    0x001860D0: 0x003895D0,
    0x001861B0: 0x003895D0,
    0x00186200: 0x003895D0,
    0x00186290: 0x003895D0,
    0x00186320: 0x003895D0,
    0x001863D0: 0x003895D0,
    0x001864A0: 0x00389540,
    0x00186520: 0x00389610,
    0x00186520: 0x00389610,
    0x00186640: 0x00389610,
    0x00186690: 0x00389610,
    0x00186790: 0x00389540,
    0x00186810: 0x00389620,
    0x00186890: 0x00389620,
    0x00186910: 0x00389620,
    0x00186990: 0x00389620,
    0x00186A20: 0x00389540,
    0x00186AD0: 0x00389540,
    0x00186CB0: 0x00389540,
    0x00186D20: 0x00389630,
    0x00186DB0: 0x003893C0,
    0x00186E10: 0x003893C0,
    0x00186E70: 0x003893C0,
    0x00186EC0: 0x003893C0,
    0x00186FB0: 0x003893C0,
    0x00186FF0: 0x003893C0,
    0x00187030: 0x003893C0,
    0x001870D0: 0x003893C0,
    0x00187150: 0x003893C0,
    0x00187220: 0x003893C0,
    0x001872F0: 0x003893C0,
    0x00187340: 0x003893C0,
    0x001873A0: 0x003893C0,
    0x00187400: 0x003893C0,
    0x00187460: 0x003893C0,
    0x001874B0: 0x003893C0,
    0x00187510: 0x003893C0,
    0x00187570: 0x003893C0,
    0x001875D0: 0x003893C0,
    0x00187640: 0x003893C0,
    0x00187690: 0x003893C0,
    0x001876F0: 0x003893C0,
    0x00187750: 0x003893C0,
    0x001877C0: 0x003893C0,
    0x00187830: 0x003893C0,
    0x00187840: 0x003893C0,
    0x00187850: 0x003893C0,
    0x001878B0: 0x003893C0,
    0x00187900: 0x003893C0,
    0x00187960: 0x003893C0,
    0x001879C0: 0x003893C0,
    0x001879C0: 0x003893C0,
    0x00187A00: 0x003893C0,
    0x00187A40: 0x003893C0,
    0x00187A50: 0x003893C0,
    0x00187AB0: 0x003893C0,
    0x00187B20: 0x003893C0,
    0x00187B60: 0x003893C0,
    0x00187BB0: 0x003893C0,
    0x00187BB0: 0x003893C0,
    0x00187BB0: 0x003893C0,
    0x00187BB0: 0x003893C0,
    0x00187BB0: 0x003893C0,
    0x00187BB0: 0x003893C0,
    0x00187BC0: 0x00389630,
    0x00187C00: 0x00389630,
    0x00187C90: 0x00389640,
    0x00187D20: 0x00389640,
    0x00187DB0: 0x00389640,
    0x00187DF0: 0x00389640,
    0x00187DF0: 0x00389640,
    0x00187DF0: 0x00389640,
    0x00187DF0: 0x00389640,
    0x00187E30: 0x00389640,
    0x00187EB0: 0x00389708,
    0x00187F50: 0x00389708,
    0x00187F80: 0x00389708,
    0x00187FD0: 0x00389640,
    0x00187FD0: 0x00389640,
    0x00188000: 0x00389640,
    0x00188090: 0x00389640,
    0x00188110: 0x00389730,
    0x00188110: 0x00389730,
    0x001881A0: 0x00389730,
    0x001881A0: 0x00389730,
    0x001881A0: 0x00389730,
    0x001881B0: 0x00389640,
    0x00188200: 0x00389540,
    0x00188310: 0x00389540,
    0x00188370: 0x00389540,
    0x001883E0: 0x00389750,
    0x00188450: 0x00389750,
    0x001884C0: 0x00389750,
    0x001884D0: 0x00389750,
    0x001884E0: 0x00389540,
    0x00188550: 0x00389760,
    0x00188560: 0x00389760,
    0x001885E0: 0x00389780,
    0x00188640: 0x00389780,
    0x001886A0: 0x00389780,
    0x001886F0: 0x00389780,
    0x001887E0: 0x00389780,
    0x00188820: 0x00389780,
    0x00188860: 0x00389780,
    0x001888A0: 0x00389780,
    0x00188900: 0x00389780,
    0x001889A0: 0x00389780,
    0x00188A40: 0x00389780,
    0x00188A90: 0x00389780,
    0x00188AE0: 0x00389780,
    0x00188B30: 0x00389780,
    0x00188B80: 0x00389780,
    0x00188BD0: 0x00389780,
    0x00188C40: 0x00389780,
    0x00188CB0: 0x00389780,
    0x00188D00: 0x00389780,
    0x00188D70: 0x00389780,
    0x00188DC0: 0x00389780,
    0x00188E10: 0x00389780,
    0x00188E60: 0x00389780,
    0x00188ED0: 0x00389780,
    0x00188F40: 0x00389780,
    0x00188F50: 0x00389780,
    0x00188F60: 0x00389780,
    0x00188FD0: 0x00389780,
    0x00189020: 0x00389780,
    0x00189090: 0x00389780,
    0x001890F0: 0x00389780,
    0x00189130: 0x00389760,
    0x00189140: 0x00389760,
    0x00189150: 0x00389760,
    0x00189160: 0x00389540,
    0x00189270: 0x00389540,
    0x001894B0: 0x00389830,
    0x00189550: 0x00389830,
    0x001895F0: 0x00389830,
    0x00189630: 0x00389830,
    0x00189630: 0x00389830,
    0x00189630: 0x00389830,
    0x00189670: 0x00389830,
    0x00189790: 0x00389830,
    0x00189790: 0x00389830,
    0x001897C0: 0x00389830,
    0x00189860: 0x00389830,
    0x00189B50: 0x00389900,
    0x00189BF0: 0x00389900,
    0x00189C90: 0x00389900,
    0x00189CD0: 0x00389900,
    0x00189CD0: 0x00389900,
    0x00189CD0: 0x00389900,
    0x00189D10: 0x00389900,
    0x00189E30: 0x00389900,
    0x00189E30: 0x00389900,
    0x00189E60: 0x00389900,
    0x00189F00: 0x00389900,
    0x0018B6B0: 0x00389680,
    0x0018B6B0: 0x00389680,
    0x0018B6B0: 0x003896D0,
    0x0018B6B0: 0x003896D0,
    0x0018B6B0: 0x003896D0,
    0x0018B6B0: 0x00389720,
    0x0018B6B0: 0x00389720,
    0x0018B6B0: 0x00389860,
    0x0018B6B0: 0x00389860,
    0x0018B6B0: 0x003898B0,
    0x0018B6B0: 0x003898B0,
    0x0018B6B0: 0x003898B0,
    0x0018B6B0: 0x003898F0,
    0x0018B6B0: 0x003898F0,
    0x0018B6B0: 0x00389930,
    0x0018B6B0: 0x00389930,
    0x0018B6B0: 0x00389980,
    0x0018B6B0: 0x00389980,
    0x0018B6B0: 0x00389980,
    0x0018B6B0: 0x003899C0,
    0x0018B6B0: 0x003899C0,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389470,
    0x0018B6C0: 0x00389680,
    0x0018B6C0: 0x00389680,
    0x0018B6C0: 0x00389680,
    0x0018B6C0: 0x00389680,
    0x0018B6C0: 0x00389680,
    0x0018B6C0: 0x003896D0,
    0x0018B6C0: 0x003896D0,
    0x0018B6C0: 0x003896D0,
    0x0018B6C0: 0x003896D0,
    0x0018B6C0: 0x003896D0,
    0x0018B6C0: 0x003896D0,
    0x0018B6C0: 0x003896D0,
    0x0018B6C0: 0x00389860,
    0x0018B6C0: 0x00389860,
    0x0018B6C0: 0x00389860,
    0x0018B6C0: 0x00389860,
    0x0018B6C0: 0x00389860,
    0x0018B6C0: 0x003898B0,
    0x0018B6C0: 0x003898B0,
    0x0018B6C0: 0x003898B0,
    0x0018B6C0: 0x003898B0,
    0x0018B6C0: 0x003898B0,
    0x0018B6C0: 0x003898B0,
    0x0018B6C0: 0x003898B0,
    0x0018B6C0: 0x00389930,
    0x0018B6C0: 0x00389930,
    0x0018B6C0: 0x00389930,
    0x0018B6C0: 0x00389930,
    0x0018B6C0: 0x00389930,
    0x0018B6C0: 0x00389980,
    0x0018B6C0: 0x00389980,
    0x0018B6C0: 0x00389980,
    0x0018B6C0: 0x00389980,
    0x0018B6C0: 0x00389980,
    0x0018B6C0: 0x00389980,
    0x0018B6C0: 0x00389980,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389470,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x00389680,
    0x0018B6D0: 0x003896D0,
    0x0018B6D0: 0x003896D0,
    0x0018B6D0: 0x003896D0,
    0x0018B6D0: 0x00389720,
    0x0018B6D0: 0x00389720,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x00389860,
    0x0018B6D0: 0x003898B0,
    0x0018B6D0: 0x003898B0,
    0x0018B6D0: 0x003898B0,
    0x0018B6D0: 0x003898F0,
    0x0018B6D0: 0x003898F0,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389930,
    0x0018B6D0: 0x00389980,
    0x0018B6D0: 0x00389980,
    0x0018B6D0: 0x00389980,
    0x0018B6D0: 0x003899C0,
    0x0018B6D0: 0x003899C0,
    0x002800C0: 0x00393210,
    0x00280330: 0x00393220,
    0x002803F0: 0x00393220,
    0x002804B0: 0x00393210,
    0x002808F0: 0x00393210,
    0x002808F0: 0x00393220,
    0x00280900: 0x00393210,
    0x00280900: 0x00393220,
    0x00280E70: 0x00393280,
    0x00280E70: 0x003932A0,
    0x00280E70: 0x003932B0,
    0x00280E70: 0x003932C0,
    0x00280F30: 0x00393280,
    0x00280F30: 0x00393290,
    0x002810C0: 0x00393290,
    0x002811C0: 0x003932A0,
    0x002811C0: 0x003932E0,
    0x00281300: 0x003932B0,
    0x00281410: 0x003932C0,
    0x00281580: 0x003932D0,
    0x00281670: 0x003932D0,
    0x00281770: 0x003932E0,
    0x00281940: 0x003932F0,
    0x002819D0: 0x003932F0,
    0x00281B80: 0x00393300,
    0x00281C00: 0x00393300,
    0x00281C50: 0x00393310,
    0x00281CD0: 0x00393310,
    0x00281CE0: 0x00393310,
    0x00281CE0: 0x00393310,
    0x00281D50: 0x00393310,
    0x00281DA0: 0x00393310,
    0x00281DB0: 0x00393310,
    0x00282250: 0x00393330,
    0x00282290: 0x00393330,
    0x00282380: 0x00393340,
    0x002823B0: 0x00393340,
    0x00282580: 0x00393280,
    0x00282580: 0x00393290,
    0x00282580: 0x003932A0,
    0x00282580: 0x003932B0,
    0x00282580: 0x003932C0,
    0x00282580: 0x003932D0,
    0x00282580: 0x003932E0,
    0x00282580: 0x003932F0,
    0x00282580: 0x00393300,
    0x00282580: 0x00393330,
    0x00282580: 0x00393340,
    0x002825A0: 0x00393280,
    0x002825A0: 0x00393290,
    0x002825A0: 0x003932A0,
    0x002825A0: 0x003932B0,
    0x002825A0: 0x003932C0,
    0x002825A0: 0x003932D0,
    0x002825A0: 0x003932E0,
    0x002825A0: 0x003932F0,
    0x002825A0: 0x00393300,
    0x002825A0: 0x00393330,
    0x002825A0: 0x00393340,
    0x00282B20: 0x003933A0,
    0x00282B50: 0x003933A0,
    0x00282D70: 0x003933C0,
    0x00282DE0: 0x003933C0,
    0x00282F60: 0x003933D0,
    0x00282FB0: 0x003933D0,
    0x00283000: 0x003933A0,
    0x00283000: 0x003933C0,
    0x00283000: 0x003933D0,
    0x00283010: 0x003933A0,
    0x00283010: 0x003933C0,
    0x00283010: 0x003933D0,
    0x002831F0: 0x003933E0,
    0x00283270: 0x00393400,
    0x00283360: 0x00393400,
    0x00283440: 0x00393410,
    0x002834D0: 0x00393410,
    0x00283500: 0x00393410,
    0x00283560: 0x003933E0,
    0x002835B0: 0x00393420,
    0x002836C0: 0x00393420,
    0x00283810: 0x003933E0,
    0x00283890: 0x00393430,
    0x00283990: 0x00393430,
    0x00283A10: 0x003933E0,
    0x00283A90: 0x00393440,
    0x00283B90: 0x00393440,
    0x00283C10: 0x003933E0,
    0x00283C80: 0x00393450,
    0x00283DE0: 0x00393450,
    0x00283E40: 0x003933E0,
    0x00283EB0: 0x00393460,
    0x00284000: 0x00393460,
    0x00284160: 0x00393400,
    0x00284160: 0x00393420,
    0x00284160: 0x00393430,
    0x00284160: 0x00393440,
    0x00284160: 0x00393450,
    0x00284160: 0x00393460,
    0x00284180: 0x00393400,
    0x00284180: 0x00393420,
    0x00284180: 0x00393430,
    0x00284180: 0x00393440,
    0x00284180: 0x00393450,
    0x00284180: 0x00393460,
    0x002847E0: 0x00393490,
    0x002847E0: 0x003934D0,
    0x002848A0: 0x003934A0,
    0x00284950: 0x003934B0,
    0x00284A80: 0x003934C0,
    0x00284B30: 0x00393490,
    0x00284BD0: 0x003934A0,
    0x00284C20: 0x003934B0,
    0x00284C60: 0x003934C0,
    0x00284CB0: 0x003934D0,
    0x00284D50: 0x00393490,
    0x00284D50: 0x003934A0,
    0x00284D50: 0x003934B0,
    0x00284D50: 0x003934C0,
    0x00284D50: 0x003934D0,
    0x00284D60: 0x00393490,
    0x00284D60: 0x003934A0,
    0x00284D60: 0x003934B0,
    0x00284D60: 0x003934C0,
    0x00284D60: 0x003934D0,
    0x002850D0: 0x003934E0,
    0x00285110: 0x003934E0,
    0x00285990: 0x00393560,
    0x00285A00: 0x00393560,
    0x00285C50: 0x003934E0,
    0x00285C50: 0x00393560,
    0x00285C70: 0x003934E0,
    0x00285C70: 0x00393560,
    0x00285EB0: 0x00393580,
    0x00286030: 0x00393580,
    0x002862D0: 0x00393580,
    0x002864F0: 0x00393580,
    0x00286730: 0x00393580,
    0x002868B0: 0x00393580,
    0x002868B0: 0x00393580,
    0x00286BE0: 0x00393600,
    0x00286C70: 0x00393600,
    0x00286D50: 0x00393600,
    0x00286E10: 0x00393600,
    0x00287120: 0x00393610,
    0x002871D0: 0x00393620,
    0x00287280: 0x00393610,
    0x00287310: 0x00393620,
    0x002873A0: 0x00393610,
    0x002873A0: 0x00393620,
    0x002873B0: 0x00393610,
    0x002873B0: 0x00393620,
    0x00287A20: 0x00393650,
    0x00287BA0: 0x00393650,
    0x00287C00: 0x00393650,
    0x00287F40: 0x00393690,
    0x00287FA0: 0x003936D0,
    0x002880B0: 0x003936D0,
    0x002881D0: 0x00393690,
    0x00288230: 0x003936F0,
    0x00288360: 0x003936F0,
    0x00288460: 0x00393690,
    0x002884C0: 0x00393720,
    0x002885D0: 0x00393720,
    0x00288660: 0x00393690,
    0x00288810: 0x00393690,
    0x002889E0: 0x00393690,
    0x00288B90: 0x00393690,
    0x00288E70: 0x00393690,
    0x00289050: 0x00393690,
    0x002891D0: 0x00393690,
    0x00289230: 0x00393690,
    0x00289460: 0x00393690,
    0x00289610: 0x00393690,
    0x002897F0: 0x00393690,
    0x00289990: 0x003936D0,
    0x00289990: 0x003936F0,
    0x00289990: 0x00393720,
    0x002899A0: 0x003936D0,
    0x002899A0: 0x003936F0,
    0x002899A0: 0x00393720,
    0x00289AB0: 0x00393800,
    0x00289AB0: 0x00393800,
    0x00289CC0: 0x00393800,
    0x00289F40: 0x00393800,
    0x0028A130: 0x00393800,
    0x0028A420: 0x00393800,
    0x0028A7E0: 0x00393870,
    0x0028A8A0: 0x00393880,
    0x0028A970: 0x00393870,
    0x0028A9E0: 0x00393880,
    0x0028AA50: 0x00393870,
    0x0028AA50: 0x00393880,
    0x0028AA60: 0x00393870,
    0x0028AA60: 0x00393880,
    0x0028B280: 0x00393990,
    0x0028B480: 0x00393990,
    0x0028B6D0: 0x003939E0,
    0x0028B7B0: 0x003939E0,
    0x0028B860: 0x003939E0,
    0x0028B900: 0x00393990,
    0x0028BE30: 0x00393990,
    0x0028C1C0: 0x00393990,
    0x0028C3C0: 0x00393990,
    0x0028C600: 0x00393990,
    0x0028C8F0: 0x00393990,
    0x0028CA70: 0x00393990,
    0x0028CC00: 0x00393990,
    0x0028CCE0: 0x00393990,
    0x0028D1B0: 0x00393A80,
    0x0028D260: 0x00393A90,
    0x0028D320: 0x00393A80,
    0x0028D3B0: 0x00393A90,
    0x0028D4B0: 0x00393AA0,
    0x0028D610: 0x00393AA0,
    0x0028D7F0: 0x00393AA0,
    0x0028D970: 0x00393AA0,
    0x0028DBE0: 0x00393A80,
    0x0028DBE0: 0x00393A90,
    0x0028DBF0: 0x00393A80,
    0x0028DBF0: 0x00393A90,
    0x0028DE70: 0x00393BE0,
    0x0028DE90: 0x00393BE0,
    0x0028DEB0: 0x00393BE0,
    0x0028E5D0: 0x00393C20,
    0x0028E770: 0x00393C20,
    0x0028E9D0: 0x00393C20,
    0x0028EB90: 0x00393C20,
    0x0028EDB0: 0x00393C20,
    0x0028F000: 0x00393C20,
    0x0028F870: 0x00393D50,
    0x0028F960: 0x00393D60,
    0x0028FA30: 0x00393D70,
    0x0028FB20: 0x00393D80,
    0x0028FC10: 0x00393D90,
    0x0028FCF0: 0x00393D50,
    0x0028FD50: 0x00393D60,
    0x0028FED0: 0x00393D70,
    0x0028FF10: 0x00393D80,
    0x0028FF70: 0x00393D90,
    0x0028FFD0: 0x00393D50,
    0x0028FFD0: 0x00393D60,
    0x0028FFD0: 0x00393D70,
    0x0028FFD0: 0x00393D80,
    0x0028FFD0: 0x00393D90,
    0x0028FFE0: 0x00393D50,
    0x0028FFE0: 0x00393D60,
    0x0028FFE0: 0x00393D70,
    0x0028FFE0: 0x00393D80,
    0x0028FFE0: 0x00393D90,

    # P02: all function pointer tables from rodata/data (0x380000..0x3F6000) for fight gameplay
    0x147CD0: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147D80: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147DC0: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147E00: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147E40: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147E80: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147EC0: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147F00: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147F10: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147F20: 0x3814E0,  # from dm_set_nml_jmp$536
    0x147F30: 0x3815B0,  # from dm_set_jmp_jmp$537
    0x147FA0: 0x381680,  # from dm_set_die_jmp$612
    0x147FC0: 0x381680,  # from dm_set_die_jmp$612
    0x147FE0: 0x3815B0,  # from dm_set_jmp_jmp$537
    0x148000: 0x3814E0,  # from dm_set_nml_jmp$536
    0x148010: 0x381680,  # from dm_set_die_jmp$612
    0x148020: 0x3814E0,  # from dm_set_nml_jmp$536
    0x148030: 0x3814E0,  # from dm_set_nml_jmp$536
    0x148040: 0x3815B0,  # from dm_set_jmp_jmp$537
    0x148070: 0x381680,  # from dm_set_die_jmp$612
    0x1480B0: 0x381680,  # from dm_set_die_jmp$612
    0x1480D0: 0x381680,  # from dm_set_die_jmp$612
    0x1480F0: 0x381680,  # from dm_set_die_jmp$612
    0x148110: 0x381680,  # from dm_set_die_jmp$612
    0x148130: 0x381680,  # from dm_set_die_jmp$612
    0x148150: 0x381680,  # from dm_set_die_jmp$612
    0x148170: 0x381680,  # from dm_set_die_jmp$612
    0x148190: 0x381680,  # from dm_set_die_jmp$612
    0x1481B0: 0x3814E0,  # from dm_set_nml_jmp$536
    0x1481D0: 0x3815B0,  # from dm_set_jmp_jmp$537
    0x1481E0: 0x3815B0,  # from dm_set_jmp_jmp$537
    0x14E2B0: 0x381780,  # from win_demo_jmp$241
    0x14E660: 0x381780,  # from win_demo_jmp$241
    0x14E890: 0x381780,  # from win_demo_jmp$241
    0x14EA60: 0x381780,  # from win_demo_jmp$241
    0x14EC00: 0x381780,  # from win_demo_jmp$241
    0x14ED70: 0x381780,  # from win_demo_jmp$241
    0x14EDA0: 0x381780,  # from win_demo_jmp$241
    0x150930: 0x381830,  # from continue_main_jmp$38
    0x1509A0: 0x381830,  # from continue_main_jmp$38
    0x150AE0: 0x381830,  # from continue_main_jmp$38
    0x150C10: 0x381830,  # from continue_main_jmp$38
    0x150C80: 0x381830,  # from continue_main_jmp$38
    0x150FF0: 0x381850,  # from cont_move_jp$150
    0x151230: 0x381850,  # from cont_move_jp$150
    0x151350: 0x381850,  # from cont_move_jp$150
    0x1514A0: 0x381850,  # from cont_move_jp$150
    0x154D00: 0x381C80,  # from groove_main_jp$75
    0x154E30: 0x381C80,  # from groove_main_jp$75
    0x155380: 0x381C80,  # from groove_main_jp$75
    0x1553B0: 0x381C98,  # from groove_mode_jp$190
    0x1553E0: 0x381CB0,  # from mode_edit$195
    0x155480: 0x381CB0,  # from mode_edit$195
    0x1557F0: 0x381CB0,  # from mode_edit$195
    0x155860: 0x381CB0,  # from mode_edit$195
    0x155CF0: 0x381CB0,  # from mode_edit$195
    0x155D60: 0x381CB0,  # from mode_edit$195
    0x156410: 0x381CB0,  # from mode_edit$195
    0x156490: 0x381CB0,  # from mode_edit$195
    0x1567D0: 0x381CB0,  # from mode_edit$195
    0x156800: 0x381CB0,  # from mode_edit$195
    0x156840: 0x381C98,  # from groove_mode_jp$190
    0x156A00: 0x381C98,  # from groove_mode_jp$190
    0x156B40: 0x381C80,  # from groove_main_jp$75
    0x156EE0: 0x381C80,  # from groove_main_jp$75
    0x156F40: 0x381C80,  # from groove_main_jp$75
    0x157980: 0x381CE0,  # from gr_mode_move_jp$751
    0x1579F0: 0x381CE0,  # from gr_mode_move_jp$751
    0x157BC0: 0x381CE0,  # from gr_mode_move_jp$751
    0x157D00: 0x381CE0,  # from gr_mode_move_jp$751
    0x157FE0: 0x381CE0,  # from gr_mode_move_jp$751
    0x158190: 0x381CE0,  # from gr_mode_move_jp$751
    0x1582A0: 0x381CE0,  # from gr_mode_move_jp$751
    0x158520: 0x381CE0,  # from gr_mode_move_jp$751
    0x158600: 0x381CE0,  # from gr_mode_move_jp$751
    0x158670: 0x381CE0,  # from gr_mode_move_jp$751
    0x158AB0: 0x381CE0,  # from gr_mode_move_jp$751
    0x158E10: 0x381CE0,  # from gr_mode_move_jp$751
    0x159320: 0x381CE0,  # from gr_mode_move_jp$751
    0x159560: 0x381CE0,  # from gr_mode_move_jp$751
    0x159680: 0x381CE0,  # from gr_mode_move_jp$751
    0x1598C0: 0x381CE0,  # from gr_mode_move_jp$751
    0x159B00: 0x381CE0,  # from gr_mode_move_jp$751
    0x159CE0: 0x381CE0,  # from gr_mode_move_jp$751
    0x159DD0: 0x381CE0,  # from gr_mode_move_jp$751
    0x159F60: 0x381CE0,  # from gr_mode_move_jp$751
    0x15BA90: 0x382460,  # from network_mode_jmp$52
    0x15BB10: 0x382460,  # from network_mode_jmp$52
    0x15BD90: 0x382460,  # from network_mode_jmp$52
    0x15BF40: 0x382460,  # from network_mode_jmp$52
    0x15BF70: 0x382460,  # from network_mode_jmp$52
    0x15C2D0: 0x382480,  # from net_menu_jmp$200
    0x15C450: 0x382480,  # from net_menu_jmp$200
    0x15C5E0: 0x382480,  # from net_menu_jmp$200
    0x15C730: 0x382480,  # from net_menu_jmp$200
    0x15C7D0: 0x382480,  # from net_menu_jmp$200
    0x15C880: 0x382480,  # from net_menu_jmp$200
    0x15D7F0: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15D890: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15D910: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15D950: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15D980: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15DA80: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15DB10: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15DB40: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15DBA0: 0x3828C0,  # from cs_c_edit_main_jmp$46
    0x15DC80: 0x3828F0,  # from cedit_main_jmp$84
    0x15DEC0: 0x3828F0,  # from cedit_main_jmp$84
    0x15E340: 0x3828F0,  # from cedit_main_jmp$84
    0x15E370: 0x382920,  # from ce_pcng_jmp$242
    0x15E5A0: 0x382920,  # from ce_pcng_jmp$242
    0x15E920: 0x3828F0,  # from cedit_main_jmp$84
    0x15ED00: 0x3828F0,  # from cedit_main_jmp$84
    0x15EE80: 0x3828F0,  # from cedit_main_jmp$84
    0x15EFD0: 0x3828F0,  # from cedit_main_jmp$84
    0x15F120: 0x3828F0,  # from cedit_main_jmp$84
    0x15F840: 0x382930,  # from cedit_work_jmp$611
    0x15F850: 0x382930,  # from cedit_work_jmp$611
    0x15F950: 0x382930,  # from cedit_work_jmp$611
    0x15F970: 0x3EFEA0,  # from ce_work_mov02_jmp$633
    0x15FAA0: 0x3EFEA0,  # from ce_work_mov02_jmp$633
    0x15FBA0: 0x382930,  # from cedit_work_jmp$611
    0x15FBD0: 0x3EFEA8,  # from ce_work_mov03_jmp$665
    0x15FC80: 0x3EFEA8,  # from ce_work_mov03_jmp$665
    0x15FEF0: 0x382930,  # from cedit_work_jmp$611
    0x15FF10: 0x3EFEB0,  # from ce_work_mov04_jmp$712
    0x15FF80: 0x3EFEB0,  # from ce_work_mov04_jmp$712
    0x160050: 0x382930,  # from cedit_work_jmp$611
    0x160070: 0x3EFEB8,  # from ce_work_mov05_jmp$733
    0x1600A0: 0x3EFEB8,  # from ce_work_mov05_jmp$733
    0x160130: 0x382930,  # from cedit_work_jmp$611
    0x160150: 0x3EFEC0,  # from ce_work_mov06_jmp$755
    0x1601D0: 0x3EFEC0,  # from ce_work_mov06_jmp$755
    0x160320: 0x382930,  # from cedit_work_jmp$611
    0x160370: 0x382930,  # from cedit_work_jmp$611
    0x160390: 0x3EFEC8,  # from ce_work_mov08_jmp$796
    0x160460: 0x3EFEC8,  # from ce_work_mov08_jmp$796
    0x160480: 0x382980,  # from ce_work_mov08_01_jmp$808
    0x160570: 0x382980,  # from ce_work_mov08_01_jmp$808
    0x1605B0: 0x382980,  # from ce_work_mov08_01_jmp$808
    0x1605F0: 0x382930,  # from cedit_work_jmp$611
    0x160640: 0x3EFED0,  # from ce_work_mov09_jmp$839
    0x160680: 0x3EFED0,  # from ce_work_mov09_jmp$839
    0x1607D0: 0x382930,  # from cedit_work_jmp$611
    0x160940: 0x382930,  # from cedit_work_jmp$611
    0x1609E0: 0x382930,  # from cedit_work_jmp$611
    0x160AA0: 0x382930,  # from cedit_work_jmp$611
    0x161650: 0x382920,  # from ce_pcng_jmp$242
    0x161880: 0x382A30,  # from omakeini_jmp_tbl$1177
    0x1618A0: 0x382A30,  # from omakeini_jmp_tbl$1177
    0x1618D0: 0x382A30,  # from omakeini_jmp_tbl$1177
    0x161910: 0x382A50,  # from omake_jmp_tbl$1194
    0x161BC0: 0x382A50,  # from omake_jmp_tbl$1194
    0x161EA0: 0x382A50,  # from omake_jmp_tbl$1194
    0x161FF0: 0x382A50,  # from omake_jmp_tbl$1194
    0x162140: 0x382A50,  # from omake_jmp_tbl$1194
    0x1622C0: 0x382A50,  # from omake_jmp_tbl$1194
    0x162610: 0x382A50,  # from omake_jmp_tbl$1194
    0x162770: 0x382A50,  # from omake_jmp_tbl$1194
    0x162C70: 0x382A70,  # from omake_sub_mess_jmp_tbl$1545
    0x162D40: 0x382A70,  # from omake_sub_mess_jmp_tbl$1545
    0x162E20: 0x382A70,  # from omake_sub_mess_jmp_tbl$1545
    0x162F00: 0x382A70,  # from omake_sub_mess_jmp_tbl$1545
    0x163110: 0x382A70,  # from omake_sub_mess_jmp_tbl$1545
    0x169000: 0x384840,  # from dm06_id_jmp$167
    0x169020: 0x3F0070,  # from dm06_id00_jmp$180
    0x169080: 0x3F0070,  # from dm06_id00_jmp$180
    0x1690F0: 0x384840,  # from dm06_id_jmp$167
    0x169110: 0x3F0078,  # from dm06_id01_jmp$201
    0x169160: 0x3F0078,  # from dm06_id01_jmp$201
    0x169170: 0x384840,  # from dm06_id_jmp$167
    0x169190: 0x3F0080,  # from dm06_id02_jmp$216
    0x1691E0: 0x3F0080,  # from dm06_id02_jmp$216
    0x1691F0: 0x384840,  # from dm06_id_jmp$167
    0x169210: 0x3F0088,  # from dm06_id03_jmp$231
    0x169220: 0x3F0088,  # from dm06_id03_jmp$231
    0x169230: 0x384840,  # from dm06_id_jmp$167
    0x169250: 0x3F0090,  # from dm06_id04_jmp$244
    0x169360: 0x3F0090,  # from dm06_id04_jmp$244
    0x1693E0: 0x384840,  # from dm06_id_jmp$167
    0x169400: 0x3F0098,  # from dm06_id05_jmp$272
    0x169690: 0x3F0098,  # from dm06_id05_jmp$272
    0x169760: 0x384840,  # from dm06_id_jmp$167
    0x169780: 0x3F00A0,  # from dm06_id09_jmp$348
    0x1697E0: 0x3F00A0,  # from dm06_id09_jmp$348
    0x1698C0: 0x384840,  # from dm06_id_jmp$167
    0x1698E0: 0x3F00B0,  # from dm06_id0a_jmp$375
    0x169980: 0x3F00C0,  # from dm06_id0c_jmp$427
    0x1699F0: 0x384840,  # from dm06_id_jmp$167
    0x169A10: 0x3F00B8,  # from dm06_id0b_jmp$401
    0x169AE0: 0x384840,  # from dm06_id_jmp$167
    0x169B00: 0x3F00C0,  # from dm06_id0c_jmp$427
    0x169E00: 0x384840,  # from dm06_id_jmp$167
    0x169E20: 0x3F00C8,  # from dm06_id0d_jmp$486
    0x169EB0: 0x3F00C8,  # from dm06_id0d_jmp$486
    0x16A1D0: 0x384840,  # from dm06_id_jmp$167
    0x16A1F0: 0x3F00D0,  # from dm06_id0e_jmp$536
    0x16A260: 0x3F00D0,  # from dm06_id0e_jmp$536
    0x16A310: 0x384840,  # from dm06_id_jmp$167
    0x16A330: 0x3F00D8,  # from dm06_id0f_jmp$553
    0x16A3C0: 0x3F00D8,  # from dm06_id0f_jmp$553
    0x16A3E0: 0x384840,  # from dm06_id_jmp$167
    0x16A400: 0x3F00E0,  # from dm06_id10_jmp$570
    0x16A410: 0x3F00E0,  # from dm06_id10_jmp$570
    0x16A550: 0x384840,  # from dm06_id_jmp$167
    0x16A570: 0x3F00E8,  # from dm06_id11_jmp$598
    0x16A580: 0x3F00E8,  # from dm06_id11_jmp$598
    0x16C460: 0x384C80,  # from dm09_00_move_jp$38
    0x16C5E0: 0x384C80,  # from dm09_00_move_jp$38
    0x16C6C0: 0x384C80,  # from dm09_00_move_jp$38
    0x16C760: 0x384C80,  # from dm09_00_move_jp$38
    0x16C8C0: 0x384C80,  # from dm09_00_move_jp$38
    0x16CAE0: 0x384C80,  # from dm09_00_move_jp$38
    0x16CDE0: 0x384C80,  # from dm09_00_move_jp$38
    0x16D110: 0x384C80,  # from dm09_00_move_jp$38
    0x16D300: 0x384C80,  # from dm09_00_move_jp$38
    0x16D4E0: 0x384C80,  # from dm09_00_move_jp$38
    0x16EC40: 0x385320,  # from dm09_01_move_jp$38
    0x16EDC0: 0x385320,  # from dm09_01_move_jp$38
    0x16EF40: 0x385320,  # from dm09_01_move_jp$38
    0x16F080: 0x385320,  # from dm09_01_move_jp$38
    0x16F660: 0x385330,  # from dm09_02_move_jp$38
    0x16F880: 0x385330,  # from dm09_02_move_jp$38
    0x16FA90: 0x385330,  # from dm09_02_move_jp$38
    0x16FD20: 0x385330,  # from dm09_02_move_jp$38
    0x170B40: 0x3F0130,  # from dm20_work_move_jp$176
    0x170C50: 0x3F0130,  # from dm20_work_move_jp$176
    0x171D00: 0x3F0158,  # from dm20_01_work_move00_jp$228
    0x171E30: 0x3F0158,  # from dm20_01_work_move00_jp$228
    0x172130: 0x3F0160,  # from dm20_01_work_move01_jp$256
    0x172310: 0x3F0160,  # from dm20_01_work_move01_jp$256
    0x1724E0: 0x3F0168,  # from dm20_01_work_move02_jp$285
    0x1726E0: 0x3F0168,  # from dm20_01_work_move02_jp$285
    0x1737E0: 0x3F0178,  # from dm21_work_move_jp$156
    0x1738C0: 0x3F0178,  # from dm21_work_move_jp$156
    0x174510: 0x3F0188,  # from dm22_work_move_jp$179
    0x174610: 0x3F0188,  # from dm22_work_move_jp$179
    0x175920: 0x387520,  # from dm23_work_move_jp$230
    0x175930: 0x387520,  # from dm23_work_move_jp$230
    0x175940: 0x387520,  # from dm23_work_move_jp$230
    0x175AD0: 0x387520,  # from dm23_work_move_jp$230
    0x175BA0: 0x387520,  # from dm23_work_move_jp$230
    0x178160: 0x387D70,  # from dm25_work_move_jp$141
    0x178170: 0x387D70,  # from dm25_work_move_jp$141
    0x1782C0: 0x387D70,  # from dm25_work_move_jp$141
    0x178350: 0x387D70,  # from dm25_work_move_jp$141
    0x1798B0: 0x387DF0,  # from ef_fire_jmp_tbl$65
    0x179AD0: 0x387DF0,  # from ef_fire_jmp_tbl$65
    0x179C40: 0x387DF0,  # from ef_fire_jmp_tbl$65
    0x179C50: 0x387DF0,  # from ef_fire_jmp_tbl$65
    0x179DC0: 0x387EC0,  # from ef_piyo_jmp_tbl$54
    0x179ED0: 0x387EC0,  # from ef_piyo_jmp_tbl$54
    0x17A240: 0x387EC0,  # from ef_piyo_jmp_tbl$54
    0x17A260: 0x387EC0,  # from ef_piyo_jmp_tbl$54
    0x17BA40: 0x387F40,  # from efct08_mask_jmp_tbl$95
    0x17BAD0: 0x387F40,  # from efct08_mask_jmp_tbl$95
    0x17BF30: 0x3F01D0,  # from mask_mov_jmp$150
    0x17BFB0: 0x3F01D0,  # from mask_mov_jmp$150
    0x17C210: 0x387F60,  # from efct08_nail_jmp_tbl$207
    0x17C2A0: 0x387F60,  # from efct08_nail_jmp_tbl$207
    0x17C770: 0x3F01D8,  # from nail_mov_jmp$264
    0x17C7F0: 0x3F01D8,  # from nail_mov_jmp$264
    0x17E0F0: 0x388EB0,  # from bat_100_jp$84
    0x17E2B0: 0x388F20,  # from bat_900_jp$284
    0x17E390: 0x388EC0,  # from bat_200_jp$112
    0x17E5B0: 0x388ED0,  # from bat_300_jp$148
    0x17E820: 0x388ED0,  # from bat_300_jp$148
    0x17EA80: 0x388EE0,  # from bat_400_jp$163
    0x17EAF0: 0x388EE0,  # from bat_400_jp$163
    0x17EC60: 0x388EF0,  # from bat_500_jp$185
    0x17EDD0: 0x388EF0,  # from bat_500_jp$185
    0x17EE70: 0x388F00,  # from bat_700_jp$208
    0x17EF70: 0x388F00,  # from bat_700_jp$208
    0x17F030: 0x388F10,  # from bat_800_jp$223
    0x17F250: 0x388F10,  # from bat_800_jp$223
    0x17F350: 0x388F10,  # from bat_800_jp$223
    0x17F4B0: 0x388F20,  # from bat_900_jp$284
    0x17F680: 0x388F30,  # from bat_a00_jp$306
    0x17F7A0: 0x388F30,  # from bat_a00_jp$306
    0x17F7F0: 0x388F40,  # from PRIO_BAT_FR00_jp$323
    0x17F990: 0x388F40,  # from PRIO_BAT_FR00_jp$323
    0x17FA70: 0x388F40,  # from PRIO_BAT_FR00_jp$323
    0x17FAC0: 0x388F50,  # from bat_c00_jp$346
    0x17FC60: 0x388F50,  # from bat_c00_jp$346
    0x17FCD0: 0x388F60,  # from bat_d00_jp$366
    0x17FEC0: 0x388F60,  # from bat_d00_jp$366
    0x180050: 0x388F60,  # from bat_d00_jp$366
    0x180160: 0x388F50,  # from bat_c00_jp$346
    0x180180: 0x388F40,  # from PRIO_BAT_FR00_jp$323
    0x1815E0: 0x3F01E8,  # from efct13_mov_jp$56
    0x1851F0: 0x389530,  # from next_read_tbl$303
    0x185260: 0x389530,  # from next_read_tbl$303
    0x185340: 0x389530,  # from next_read_tbl$303
    0x18A0B0: 0x3899D0,  # from em_read_tbl$1649
    0x18A0D0: 0x3899F0,  # from em_read_tbl$1654
    0x18A130: 0x3899F0,  # from em_read_tbl$1654
    0x18A190: 0x3899F0,  # from em_read_tbl$1654
    0x18A1F0: 0x3899F0,  # from em_read_tbl$1654
    0x18A250: 0x3899F0,  # from em_read_tbl$1654
    0x18A2F0: 0x3899F0,  # from em_read_tbl$1654
    0x18A300: 0x3899F0,  # from em_read_tbl$1654
    0x18A3C0: 0x3899F0,  # from em_read_tbl$1654
    0x18A480: 0x3899F0,  # from em_read_tbl$1654
    0x18A4C0: 0x3899F0,  # from em_read_tbl$1654
    0x18A530: 0x3899F0,  # from em_read_tbl$1654
    0x18A590: 0x3899F0,  # from em_read_tbl$1654
    0x18A610: 0x3899F0,  # from em_read_tbl$1654
    0x18A690: 0x3899F0,  # from em_read_tbl$1654
    0x18A6F0: 0x3899D0,  # from em_read_tbl$1649
    0x18A7C0: 0x389A30,  # from em_move1_tbl$1790
    0x18A860: 0x389A30,  # from em_move1_tbl$1790
    0x18A900: 0x389A30,  # from em_move1_tbl$1790
    0x18AA00: 0x389A30,  # from em_move1_tbl$1790
    0x18AAB0: 0x389A30,  # from em_move1_tbl$1790
    0x18AB80: 0x389A30,  # from em_move1_tbl$1790
    0x18AC50: 0x389A30,  # from em_move1_tbl$1790
    0x18AD80: 0x389A30,  # from em_move1_tbl$1790
    0x18ADB0: 0x389A30,  # from em_move1_tbl$1790
    0x18AE70: 0x389A30,  # from em_move1_tbl$1790
    0x18AF30: 0x3899D0,  # from em_read_tbl$1649
    0x18AF60: 0x3899D0,  # from em_read_tbl$1649
    0x18AF80: 0x389A60,  # from em_move3_tbl$1975
    0x18AFB0: 0x389A60,  # from em_move3_tbl$1975
    0x18B030: 0x389A60,  # from em_move3_tbl$1975
    0x18B0E0: 0x389A60,  # from em_move3_tbl$1975
    0x18B110: 0x3899D0,  # from em_read_tbl$1649
    0x18B140: 0x3899D0,  # from em_read_tbl$1649
    0x18B170: 0x3899D0,  # from em_read_tbl$1649
    0x18B1C0: 0x3899D0,  # from em_read_tbl$1649
    0x18B720: 0x389AF0,  # from em_read_tbl$2169
    0x18B730: 0x389AF0,  # from em_read_tbl$2169
    0x18B7C0: 0x389AF0,  # from em_read_tbl$2169
    0x18B980: 0x389BC0,  # from ending_main_jmp$38
    0x18BB80: 0x389BC0,  # from ending_main_jmp$38
    0x18BBB0: 0x389BD0,  # from ending_move_jp$60
    0x18BCE0: 0x389BD0,  # from ending_move_jp$60
    0x18BDF0: 0x389BD0,  # from ending_move_jp$60
    0x18C4D0: 0x389BD0,  # from ending_move_jp$60
    0x18CFB0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18D020: 0x389D20,  # from exbs_set_move_tbl$348
    0x18D230: 0x389D20,  # from exbs_set_move_tbl$348
    0x18D4A0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18D920: 0x389D20,  # from exbs_set_move_tbl$348
    0x18DC10: 0x389D20,  # from exbs_set_move_tbl$348
    0x18DCA0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18DE10: 0x389D20,  # from exbs_set_move_tbl$348
    0x18DF70: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E060: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E2D0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E3C0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E480: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E600: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E6E0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E820: 0x389D20,  # from exbs_set_move_tbl$348
    0x18E9B0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18EAC0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18EBB0: 0x389D20,  # from exbs_set_move_tbl$348
    0x18ED70: 0x389D20,  # from exbs_set_move_tbl$348
    0x18F0D0: 0x389D20,  # from exbs_set_move_tbl$348
    0x190420: 0x389BC0,  # from ending_main_jmp$38
    0x190430: 0x389BC0,  # from ending_main_jmp$38
    0x1963E0: 0x38A180,  # from gameover_main_jmp$38
    0x196550: 0x38A180,  # from gameover_main_jmp$38
    0x196610: 0x38A180,  # from gameover_main_jmp$38
    0x1968C0: 0x38A180,  # from gameover_main_jmp$38
    0x196900: 0x38A180,  # from gameover_main_jmp$38
    0x1969C0: 0x3F0270,  # from gover_move_jp$136
    0x196DD0: 0x3F0270,  # from gover_move_jp$136
    0x1986A0: 0x38A378,  # from here_work_move_jp$86
    0x198840: 0x38A378,  # from here_work_move_jp$86
    0x198D70: 0x38A378,  # from here_work_move_jp$86
    0x19ADC0: 0x38AC30,  # from matching_connect_jmp$437
    0x19ADD0: 0x38AC30,  # from matching_connect_jmp$437
    0x19ADE0: 0x38AC30,  # from matching_connect_jmp$437
    0x19B030: 0x38AC30,  # from matching_connect_jmp$437
    0x19B040: 0x38AC30,  # from matching_connect_jmp$437
    0x19B140: 0x38AC30,  # from matching_connect_jmp$437
    0x19B2A0: 0x38AC30,  # from matching_connect_jmp$437
    0x19B340: 0x38AC30,  # from matching_connect_jmp$437
    0x19B640: 0x38AC30,  # from matching_connect_jmp$437
    0x19B8A0: 0x38AC30,  # from matching_connect_jmp$437
    0x19B9B0: 0x38AC30,  # from matching_connect_jmp$437
    0x19BBA0: 0x38AC30,  # from matching_connect_jmp$437
    0x19BDA0: 0x38AC30,  # from matching_connect_jmp$437
    0x19BDE0: 0x38AC30,  # from matching_connect_jmp$437
    0x19BDF0: 0x38AC30,  # from matching_connect_jmp$437
    0x19BE20: 0x38AC30,  # from matching_connect_jmp$437
    0x19CA80: 0x38AC90,  # from rebattle_jump_tbl$919
    0x19CD80: 0x38AC90,  # from rebattle_jump_tbl$919
    0x19CFD0: 0x38AC90,  # from rebattle_jump_tbl$919
    0x19D650: 0x38AC90,  # from rebattle_jump_tbl$919
    0x19D960: 0x38AC90,  # from rebattle_jump_tbl$919
    0x19D9C0: 0x38AC90,  # from rebattle_jump_tbl$919
    0x19E120: 0x38ADE0,  # from pl_over_jmp$102
    0x19E360: 0x38ADE0,  # from pl_over_jmp$102
    0x19E3D0: 0x3F0290,  # from pl_entry_jmp$237
    0x19E5C0: 0x3F0290,  # from pl_entry_jmp$237
    0x19ED70: 0x38AE10,  # from pl_entry_jp$292
    0x19F040: 0x38AE10,  # from pl_entry_jp$292
    0x19F260: 0x38AE10,  # from pl_entry_jp$292
    0x19F2B0: 0x38AE10,  # from pl_entry_jp$292
    0x19F520: 0x38ADE0,  # from pl_over_jmp$102
    0x1A3850: 0x38AF60,  # from rank_put_tbl_jmp$60
    0x1A3900: 0x38AF60,  # from rank_put_tbl_jmp$60
    0x1A39B0: 0x38AF60,  # from rank_put_tbl_jmp$60
    0x1A4890: 0x38AF90,  # from hr_work_move_jp$318
    0x1A48D0: 0x38AF90,  # from hr_work_move_jp$318
    0x1A4940: 0x38AF90,  # from hr_work_move_jp$318
    0x1A4AB0: 0x38AF90,  # from hr_work_move_jp$318
    0x1A4D00: 0x38B0E0,  # from cs_option_main_jmp$38
    0x1A4D60: 0x38B0E0,  # from cs_option_main_jmp$38
    0x1A50A0: 0x38B0E0,  # from cs_option_main_jmp$38
    0x1A5100: 0x38B100,  # from cs_option_02_jp$110
    0x1A5720: 0x38B0E0,  # from cs_option_main_jmp$38
    0x1A5760: 0x38B0E0,  # from cs_option_main_jmp$38
    0x1A57C0: 0x38B0E0,  # from cs_option_main_jmp$38
    0x1A5C70: 0x38B120,  # from op_mode_move_jp$326
    0x1A5CE0: 0x38B120,  # from op_mode_move_jp$326
    0x1A5DF0: 0x38B120,  # from op_mode_move_jp$326
    0x1A5F40: 0x38B120,  # from op_mode_move_jp$326
    0x1A6240: 0x38B120,  # from op_mode_move_jp$326
    0x1A6460: 0x38B120,  # from op_mode_move_jp$326
    0x1A65F0: 0x38B120,  # from op_mode_move_jp$326
    0x1A6700: 0x38B120,  # from op_mode_move_jp$326
    0x1A6850: 0x38B120,  # from op_mode_move_jp$326
    0x1A8160: 0x38B100,  # from cs_option_02_jp$110
    0x1A88C0: 0x38B450,  # from ex_mode_move_jp$133
    0x1A8930: 0x38B450,  # from ex_mode_move_jp$133
    0x1A8AA0: 0x38B450,  # from ex_mode_move_jp$133
    0x1A8D50: 0x38B450,  # from ex_mode_move_jp$133
    0x1A8FE0: 0x38B450,  # from ex_mode_move_jp$133
    0x1A91B0: 0x38B450,  # from ex_mode_move_jp$133
    0x1A97D0: 0x38B100,  # from cs_option_02_jp$110
    0x1AA330: 0x38B680,  # from op_sound_move_jp$342
    0x1AA3A0: 0x38B680,  # from op_sound_move_jp$342
    0x1AA4E0: 0x38B680,  # from op_sound_move_jp$342
    0x1AA780: 0x38B680,  # from op_sound_move_jp$342
    0x1AAA90: 0x38B680,  # from op_sound_move_jp$342
    0x1AABC0: 0x38B680,  # from op_sound_move_jp$342
    0x1AABD0: 0x38B680,  # from op_sound_move_jp$342
    0x1AB2D0: 0x38B100,  # from cs_option_02_jp$110
    0x1AB7C0: 0x38B720,  # from adj_mode_move_jp$118
    0x1AB940: 0x38B720,  # from adj_mode_move_jp$118
    0x1ABC40: 0x38B720,  # from adj_mode_move_jp$118
    0x1ABFD0: 0x38B720,  # from adj_mode_move_jp$118
    0x1AC140: 0x38B720,  # from adj_mode_move_jp$118
    0x1AC3B0: 0x38B720,  # from adj_mode_move_jp$118
    0x1AC5C0: 0x38B720,  # from adj_mode_move_jp$118
    0x1AC6F0: 0x38B720,  # from adj_mode_move_jp$118
    0x1ACB20: 0x38B100,  # from cs_option_02_jp$110
    0x1AD280: 0x38B800,  # from his_mode_move_jp$144
    0x1AD2F0: 0x38B800,  # from his_mode_move_jp$144
    0x1AD430: 0x38B800,  # from his_mode_move_jp$144
    0x1AD6E0: 0x38B800,  # from his_mode_move_jp$144
    0x1AD9B0: 0x38B800,  # from his_mode_move_jp$144
    0x1ADC00: 0x38B800,  # from his_mode_move_jp$144
    0x1ADD10: 0x38B800,  # from his_mode_move_jp$144
    0x1ADE20: 0x38B800,  # from his_mode_move_jp$144
    0x1AECF0: 0x38B900,  # from pet1e_jmp_tbl$48
    0x1AEDE0: 0x38B900,  # from pet1e_jmp_tbl$48
    0x1AEEC0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1AEEE0: 0x3F0408,  # from pet1e_mv00_jmp$72
    0x1AEF50: 0x3F0408,  # from pet1e_mv00_jmp$72
    0x1AF160: 0x38B910,  # from pet1e_mv_jmp$59
    0x1AF180: 0x3F0410,  # from pet1e_mv01_jmp$117
    0x1AF250: 0x3F0410,  # from pet1e_mv01_jmp$117
    0x1AF2C0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1AF320: 0x3F0418,  # from pet1e_mv02_jmp$137
    0x1AF370: 0x3F0418,  # from pet1e_mv02_jmp$137
    0x1AF4D0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1AF4F0: 0x38B968,  # from pet1e_mv03_jmp$168
    0x1AF610: 0x38B968,  # from pet1e_mv03_jmp$168
    0x1AF700: 0x38B968,  # from pet1e_mv03_jmp$168
    0x1AF8C0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1AF930: 0x38B9B0,  # from pet1e_mv04_jmp$217
    0x1AF990: 0x38B9B0,  # from pet1e_mv04_jmp$217
    0x1AFAF0: 0x38B9B0,  # from pet1e_mv04_jmp$217
    0x1AFBA0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1AFC10: 0x38B9C0,  # from pet1e_mv05_jmp$246
    0x1AFD20: 0x38B9C0,  # from pet1e_mv05_jmp$246
    0x1AFE50: 0x38B9C0,  # from pet1e_mv05_jmp$246
    0x1AFEF0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1AFF60: 0x38B9E0,  # from pet1e_mv06_jmp$280
    0x1AFFD0: 0x38B9E0,  # from pet1e_mv06_jmp$280
    0x1B0080: 0x38B9E0,  # from pet1e_mv06_jmp$280
    0x1B00D0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1B00F0: 0x38B9F0,  # from pet1e_mv07_jmp$306
    0x1B0150: 0x38B9F0,  # from pet1e_mv07_jmp$306
    0x1B01E0: 0x38B9F0,  # from pet1e_mv07_jmp$306
    0x1B0230: 0x38B9F0,  # from pet1e_mv07_jmp$306
    0x1B0240: 0x38B910,  # from pet1e_mv_jmp$59
    0x1B0260: 0x38BA00,  # from pet1e_mv08_jmp$331
    0x1B02C0: 0x38BA00,  # from pet1e_mv08_jmp$331
    0x1B0350: 0x38BA00,  # from pet1e_mv08_jmp$331
    0x1B03A0: 0x38BA00,  # from pet1e_mv08_jmp$331
    0x1B03B0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1B03D0: 0x38BA10,  # from pet1e_mv09_jmp$356
    0x1B0470: 0x38BA10,  # from pet1e_mv09_jmp$356
    0x1B04E0: 0x38BA10,  # from pet1e_mv09_jmp$356
    0x1B0530: 0x38B910,  # from pet1e_mv_jmp$59
    0x1B05B0: 0x38BA20,  # from pet1e_mv0a_jmp$379
    0x1B0610: 0x38BA20,  # from pet1e_mv0a_jmp$379
    0x1B06A0: 0x38BA20,  # from pet1e_mv0a_jmp$379
    0x1B07C0: 0x38BA20,  # from pet1e_mv0a_jmp$379
    0x1B0970: 0x38B910,  # from pet1e_mv_jmp$59
    0x1B0990: 0x3F0430,  # from pet1e_mv0b_jmp$423
    0x1B0A60: 0x3F0430,  # from pet1e_mv0b_jmp$423
    0x1B0AF0: 0x38B910,  # from pet1e_mv_jmp$59
    0x1B0B10: 0x38BA80,  # from pet1e_mv0c_jmp$445
    0x1B0B70: 0x38BA80,  # from pet1e_mv0c_jmp$445
    0x1B0CA0: 0x38BA80,  # from pet1e_mv0c_jmp$445
    0x1B0CF0: 0x38BA80,  # from pet1e_mv0c_jmp$445
    0x1B0D00: 0x38B900,  # from pet1e_jmp_tbl$48
    0x1B0D20: 0x38B900,  # from pet1e_jmp_tbl$48
    0x1C2950: 0x38BF30,  # from pl00_win_tbl$42
    0x1C2970: 0x38BF30,  # from pl00_win_tbl$42
    0x1C29A0: 0x38BF30,  # from pl00_win_tbl$42
    0x1C29C0: 0x38BF30,  # from pl00_win_tbl$42
    0x1C2AD0: 0x38BF40,  # from pl00_appear_tbl$65
    0x1C2B20: 0x38BF40,  # from pl00_appear_tbl$65
    0x1C2BB0: 0x38BF40,  # from pl00_appear_tbl$65
    0x1C2DC0: 0x38BF50,  # from vs13_appear_tbl$69
    0x1C2E10: 0x38BF50,  # from vs13_appear_tbl$69
    0x1C2E70: 0x38BF50,  # from vs13_appear_tbl$69
    0x1C2F00: 0x38BF50,  # from vs13_appear_tbl$69
    0x1C2FC0: 0x38BF50,  # from vs13_appear_tbl$69
    0x1C3020: 0x392570,  # from pl_mv05_jmp
    0x1C3100: 0x38BF70,  # from pl00_np_tbl$184
    0x1C3210: 0x38BF70,  # from pl00_np_tbl$184
    0x1C3280: 0x38BF70,  # from pl00_np_tbl$184
    0x1C32E0: 0x38BF80,  # from pl00_nk_tbl$185
    0x1C33F0: 0x38BF80,  # from pl00_nk_tbl$185
    0x1C3490: 0x38BF80,  # from pl00_nk_tbl$185
    0x1C3F20: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C3F40: 0x38BFC0,  # from pl00_sp0_tbl$488
    0x1C4000: 0x38BFC0,  # from pl00_sp0_tbl$488
    0x1C4050: 0x38BFC0,  # from pl00_sp0_tbl$488
    0x1C40A0: 0x38BFC0,  # from pl00_sp0_tbl$488
    0x1C4130: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C4150: 0x38BFD8,  # from pl00_sp1_tbl$519
    0x1C41C0: 0x38BFD8,  # from pl00_sp1_tbl$519
    0x1C4240: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C4260: 0x38BFF0,  # from pl00_sp2_tbl$544
    0x1C4340: 0x38BFF0,  # from pl00_sp2_tbl$544
    0x1C43B0: 0x38BFF0,  # from pl00_sp2_tbl$544
    0x1C4440: 0x38BFF0,  # from pl00_sp2_tbl$544
    0x1C44D0: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C44F0: 0x38C010,  # from pl00_sp3_tbl$579
    0x1C4610: 0x38C010,  # from pl00_sp3_tbl$579
    0x1C46C0: 0x38C010,  # from pl00_sp3_tbl$579
    0x1C4750: 0x38C010,  # from pl00_sp3_tbl$579
    0x1C4810: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C4830: 0x38C030,  # from pl00_sp4_tbl$638
    0x1C4870: 0x38C030,  # from pl00_sp4_tbl$638
    0x1C48C0: 0x38C030,  # from pl00_sp4_tbl$638
    0x1C4910: 0x38C030,  # from pl00_sp4_tbl$638
    0x1C4990: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C49B0: 0x38C040,  # from pl00_sp5_tbl$671
    0x1C4A10: 0x38C040,  # from pl00_sp5_tbl$671
    0x1C4A60: 0x38C040,  # from pl00_sp5_tbl$671
    0x1C4AB0: 0x38C040,  # from pl00_sp5_tbl$671
    0x1C4B50: 0x38C040,  # from pl00_sp5_tbl$671
    0x1C4BD0: 0x38C040,  # from pl00_sp5_tbl$671
    0x1C4C50: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C4CF0: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C4D10: 0x38C060,  # from pl00_sp7_tbl$729
    0x1C4D70: 0x38C060,  # from pl00_sp7_tbl$729
    0x1C4DC0: 0x38C060,  # from pl00_sp7_tbl$729
    0x1C4E10: 0x38C060,  # from pl00_sp7_tbl$729
    0x1C4E90: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C4ED0: 0x38BF90,  # from pl00_sp_tbl$483
    0x1C4EF0: 0x38C080,  # from pl00_spa_tbl$765
    0x1C4F40: 0x38C080,  # from pl00_spa_tbl$765
    0x1C4FA0: 0x38C080,  # from pl00_spa_tbl$765
    0x1C5030: 0x38C080,  # from pl00_spa_tbl$765
    0x1C50E0: 0x38C080,  # from pl00_spa_tbl$765
    0x1C5170: 0x38C080,  # from pl00_spa_tbl$765
    0x1C51C0: 0x38C080,  # from pl00_spa_tbl$765
    0x1C5280: 0x38C0A8,  # from pl00_nage_tbl$827
    0x1C52E0: 0x38C0A8,  # from pl00_nage_tbl$827
    0x1C5350: 0x38C0A8,  # from pl00_nage_tbl$827
    0x1C53C0: 0x38C0C0,  # from pl01_win_tbl$42
    0x1C53E0: 0x38C0C0,  # from pl01_win_tbl$42
    0x1C5410: 0x38C0C0,  # from pl01_win_tbl$42
    0x1C54B0: 0x38C0C0,  # from pl01_win_tbl$42
    0x1C5560: 0x38C0D0,  # from pl01_appear_tbl$70
    0x1C55B0: 0x38C0D0,  # from pl01_appear_tbl$70
    0x1C5640: 0x38C0D0,  # from pl01_appear_tbl$70
    0x1C56A0: 0x38C0E0,  # from vs00_appear_tbl$71
    0x1C56E0: 0x38C0E0,  # from vs00_appear_tbl$71
    0x1C5750: 0x38C0E0,  # from vs00_appear_tbl$71
    0x1C57F0: 0x38C0E0,  # from vs00_appear_tbl$71
    0x1C5880: 0x38C0E0,  # from vs00_appear_tbl$71
    0x1C6740: 0x38C100,  # from pl01_sp_tbl$449
    0x1C6760: 0x38C140,  # from pl01_sp0_tbl$454
    0x1C6830: 0x38C140,  # from pl01_sp0_tbl$454
    0x1C6880: 0x38C140,  # from pl01_sp0_tbl$454
    0x1C68F0: 0x38C140,  # from pl01_sp0_tbl$454
    0x1C6980: 0x38C100,  # from pl01_sp_tbl$449
    0x1C69A0: 0x38C158,  # from pl01_sp1_tbl$489
    0x1C69F0: 0x38C158,  # from pl01_sp1_tbl$489
    0x1C6A50: 0x38C100,  # from pl01_sp_tbl$449
    0x1C6A70: 0x38C170,  # from pl01_sp2_tbl$504
    0x1C6B60: 0x38C170,  # from pl01_sp2_tbl$504
    0x1C6BD0: 0x38C170,  # from pl01_sp2_tbl$504
    0x1C6C50: 0x38C170,  # from pl01_sp2_tbl$504
    0x1C6CE0: 0x38C100,  # from pl01_sp_tbl$449
    0x1C6D00: 0x38C190,  # from pl01_sp3_tbl$539
    0x1C6E20: 0x38C190,  # from pl01_sp3_tbl$539
    0x1C6ED0: 0x38C190,  # from pl01_sp3_tbl$539
    0x1C6F60: 0x38C190,  # from pl01_sp3_tbl$539
    0x1C6FC0: 0x38C190,  # from pl01_sp3_tbl$539
    0x1C7060: 0x38C100,  # from pl01_sp_tbl$449
    0x1C7080: 0x38C1B0,  # from pl01_sp4_tbl$605
    0x1C70F0: 0x38C1B0,  # from pl01_sp4_tbl$605
    0x1C7160: 0x38C1B0,  # from pl01_sp4_tbl$605
    0x1C7210: 0x38C1B0,  # from pl01_sp4_tbl$605
    0x1C72B0: 0x38C1B0,  # from pl01_sp4_tbl$605
    0x1C73B0: 0x38C1B0,  # from pl01_sp4_tbl$605
    0x1C7430: 0x38C100,  # from pl01_sp_tbl$449
    0x1C7450: 0x38C1E0,  # from pl01_sp5_tbl$676
    0x1C74C0: 0x38C1E0,  # from pl01_sp5_tbl$676
    0x1C7510: 0x38C1E0,  # from pl01_sp5_tbl$676
    0x1C7620: 0x38C1E0,  # from pl01_sp5_tbl$676
    0x1C76B0: 0x38C1E0,  # from pl01_sp5_tbl$676
    0x1C7700: 0x38C1E0,  # from pl01_sp5_tbl$676
    0x1C77A0: 0x38C100,  # from pl01_sp_tbl$449
    0x1C7870: 0x38C100,  # from pl01_sp_tbl$449
    0x1C7910: 0x38C100,  # from pl01_sp_tbl$449
    0x1C7930: 0x38C220,  # from pl01_sp8_tbl$767
    0x1C79A0: 0x38C220,  # from pl01_sp8_tbl$767
    0x1C7A00: 0x38C220,  # from pl01_sp8_tbl$767
    0x1C7A90: 0x38C220,  # from pl01_sp8_tbl$767
    0x1C7AA0: 0x38C100,  # from pl01_sp_tbl$449
    0x1C7AC0: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7B10: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7B70: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7BC0: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7C10: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7C80: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7CF0: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7D60: 0x38C230,  # from pl01_sp9_tbl$794
    0x1C7E30: 0x38C100,  # from pl01_sp_tbl$449
    0x1C7E50: 0x38C260,  # from pl01_spa_tbl$856
    0x1C7EC0: 0x38C260,  # from pl01_spa_tbl$856
    0x1C7FA0: 0x38C260,  # from pl01_spa_tbl$856
    0x1C8040: 0x38C260,  # from pl01_spa_tbl$856
    0x1C8080: 0x38C100,  # from pl01_sp_tbl$449
    0x1C80A0: 0x38C270,  # from pl01_spb_tbl$889
    0x1C8160: 0x38C270,  # from pl01_spb_tbl$889
    0x1C81E0: 0x38C270,  # from pl01_spb_tbl$889
    0x1C8200: 0x38C100,  # from pl01_sp_tbl$449
    0x1C8220: 0x38C280,  # from pl01_spe_tbl$922
    0x1C8280: 0x38C280,  # from pl01_spe_tbl$922
    0x1C82D0: 0x38C280,  # from pl01_spe_tbl$922
    0x1C8320: 0x38C280,  # from pl01_spe_tbl$922
    0x1C8470: 0x38C298,  # from pl01_nage_tbl$955
    0x1C84B0: 0x38C298,  # from pl01_nage_tbl$955
    0x1C8500: 0x38C2A8,  # from pl01_nage_tbl1$956
    0x1C8540: 0x38C2A8,  # from pl01_nage_tbl1$956
    0x1C85A0: 0x38C2A8,  # from pl01_nage_tbl1$956
    0x1C8610: 0x38C2C0,  # from pl01_jnage_tbl$957
    0x1C8680: 0x38C2C0,  # from pl01_jnage_tbl$957
    0x1C86B0: 0x38C2C0,  # from pl01_jnage_tbl$957
    0x1C8740: 0x38C2C0,  # from pl01_jnage_tbl$957
    0x1C87A0: 0x38C2C0,  # from pl01_jnage_tbl$957
    0x1C8820: 0x38C2E0,  # from pl02_win_tbl$42
    0x1C8840: 0x38C2E0,  # from pl02_win_tbl$42
    0x1C8870: 0x38C2E0,  # from pl02_win_tbl$42
    0x1C88E0: 0x38C2E0,  # from pl02_win_tbl$42
    0x1C8A90: 0x38C2F0,  # from app_move_tbl$100
    0x1C8B40: 0x38C2F0,  # from app_move_tbl$100
    0x1C8C80: 0x38C2F0,  # from app_move_tbl$100
    0x1C8CA0: 0x38C310,  # from type02_app_tbl$143
    0x1C8CF0: 0x38C310,  # from type02_app_tbl$143
    0x1C8D60: 0x38C310,  # from type02_app_tbl$143
    0x1C8DC0: 0x38C310,  # from type02_app_tbl$143
    0x1C8E30: 0x38C310,  # from type02_app_tbl$143
    0x1C8EC0: 0x38C310,  # from type02_app_tbl$143
    0x1C8F00: 0x38C2F0,  # from app_move_tbl$100
    0x1C9040: 0x38C2F0,  # from app_move_tbl$100
    0x1C9310: 0x38C330,  # from pl02_nk_tbl$235
    0x1C9430: 0x38C330,  # from pl02_nk_tbl$235
    0x1C94C0: 0x38C330,  # from pl02_nk_tbl$235
    0x1C9540: 0x38C330,  # from pl02_nk_tbl$235
    0x1C9580: 0x38C330,  # from pl02_nk_tbl$235
    0x1C9660: 0x38C350,  # from pl02_sk_tbl$237
    0x1C9740: 0x38C350,  # from pl02_sk_tbl$237
    0x1C97C0: 0x38C350,  # from pl02_sk_tbl$237
    0x1C9A50: 0x38C360,  # from pl02_jatck_tbl$238
    0x1C9BC0: 0x38C360,  # from pl02_jatck_tbl$238
    0x1C9C80: 0x38C360,  # from pl02_jatck_tbl$238
    0x1CA260: 0x38C370,  # from pl02_sp_tbl$560
    0x1CA280: 0x38C390,  # from pl02_sp0_tbl$565
    0x1CA2E0: 0x38C390,  # from pl02_sp0_tbl$565
    0x1CA360: 0x38C390,  # from pl02_sp0_tbl$565
    0x1CA3F0: 0x38C390,  # from pl02_sp0_tbl$565
    0x1CA460: 0x38C370,  # from pl02_sp_tbl$560
    0x1CA4D0: 0x38C370,  # from pl02_sp_tbl$560
    0x1CA4F0: 0x38C3A0,  # from pl02_sp2_tbl$606
    0x1CA540: 0x38C3A0,  # from pl02_sp2_tbl$606
    0x1CA590: 0x38C370,  # from pl02_sp_tbl$560
    0x1CA5B0: 0x38C3B0,  # from pl02_sp3_tbl$621
    0x1CA600: 0x38C3B0,  # from pl02_sp3_tbl$621
    0x1CA660: 0x38C3B0,  # from pl02_sp3_tbl$621
    0x1CA6B0: 0x38C3B0,  # from pl02_sp3_tbl$621
    0x1CA720: 0x38C3B0,  # from pl02_sp3_tbl$621
    0x1CA780: 0x38C3B0,  # from pl02_sp3_tbl$621
    0x1CA7E0: 0x38C3B0,  # from pl02_sp3_tbl$621
    0x1CA860: 0x38C370,  # from pl02_sp_tbl$560
    0x1CA880: 0x38C3D0,  # from pl02_sp4_tbl$671
    0x1CA8D0: 0x38C3D0,  # from pl02_sp4_tbl$671
    0x1CA970: 0x38C3D0,  # from pl02_sp4_tbl$671
    0x1CAC40: 0x38C370,  # from pl02_sp_tbl$560
    0x1CAC60: 0x38C3E0,  # from pl02_sp5_tbl$736
    0x1CACB0: 0x38C3E0,  # from pl02_sp5_tbl$736
    0x1CAD10: 0x38C3E0,  # from pl02_sp5_tbl$736
    0x1CAD60: 0x38C3E0,  # from pl02_sp5_tbl$736
    0x1CADC0: 0x38C3E0,  # from pl02_sp5_tbl$736
    0x1CAE50: 0x38C3E0,  # from pl02_sp5_tbl$736
    0x1CAED0: 0x38C370,  # from pl02_sp_tbl$560
    0x1CB020: 0x38C400,  # from pl02_nage_mov_tbl$811
    0x1CB0F0: 0x38C400,  # from pl02_nage_mov_tbl$811
    0x1CB250: 0x38C400,  # from pl02_nage_mov_tbl$811
    0x1CB340: 0x38C410,  # from pl03_win_tbl$42
    0x1CB360: 0x38C410,  # from pl03_win_tbl$42
    0x1CB390: 0x38C410,  # from pl03_win_tbl$42
    0x1CB3B0: 0x38C410,  # from pl03_win_tbl$42
    0x1CB440: 0x38C420,  # from pl03_appear_tbl$65
    0x1CB490: 0x38C420,  # from pl03_appear_tbl$65
    0x1CB550: 0x38C420,  # from pl03_appear_tbl$65
    0x1CB7D0: 0x38C430,  # from pl03_nk_tbl$114
    0x1CB9B0: 0x38C430,  # from pl03_nk_tbl$114
    0x1CBA10: 0x38C430,  # from pl03_nk_tbl$114
    0x1CBA90: 0x38C430,  # from pl03_nk_tbl$114
    0x1CBB00: 0x38C430,  # from pl03_nk_tbl$114
    0x1CC400: 0x38C450,  # from pl03_sp_tbl$371
    0x1CC420: 0x38C470,  # from pl03_sp0_tbl$376
    0x1CC470: 0x38C470,  # from pl03_sp0_tbl$376
    0x1CC530: 0x38C470,  # from pl03_sp0_tbl$376
    0x1CC5D0: 0x38C470,  # from pl03_sp0_tbl$376
    0x1CC610: 0x38C450,  # from pl03_sp_tbl$371
    0x1CC630: 0x38C480,  # from pl03_sp1_tbl$408
    0x1CC680: 0x38C480,  # from pl03_sp1_tbl$408
    0x1CC6D0: 0x38C450,  # from pl03_sp_tbl$371
    0x1CC6F0: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CC740: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CC790: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CC7E0: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CC870: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CC8D0: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CC940: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CC9E0: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CCA90: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CCB40: 0x38C490,  # from pl03_sp2_tbl$423
    0x1CCBA0: 0x38C450,  # from pl03_sp_tbl$371
    0x1CCBC0: 0x38C4C0,  # from pl03_sp3_tbl$503
    0x1CCC10: 0x38C4C0,  # from pl03_sp3_tbl$503
    0x1CCC60: 0x38C4C0,  # from pl03_sp3_tbl$503
    0x1CCCE0: 0x38C4C0,  # from pl03_sp3_tbl$503
    0x1CCD30: 0x38C4C0,  # from pl03_sp3_tbl$503
    0x1CCD40: 0x38C450,  # from pl03_sp_tbl$371
    0x1CCDE0: 0x38C450,  # from pl03_sp_tbl$371
    0x1CCE00: 0x38C4E0,  # from pl03_sp5_tbl$550
    0x1CCE60: 0x38C4E0,  # from pl03_sp5_tbl$550
    0x1CCEB0: 0x38C4E0,  # from pl03_sp5_tbl$550
    0x1CCF10: 0x38C4E0,  # from pl03_sp5_tbl$550
    0x1CCF60: 0x38C4E0,  # from pl03_sp5_tbl$550
    0x1CCFB0: 0x38C450,  # from pl03_sp_tbl$371
    0x1CD0B0: 0x38C500,  # from pl03_nage_tbl$596
    0x1CD120: 0x38C500,  # from pl03_nage_tbl$596
    0x1CD160: 0x38C500,  # from pl03_nage_tbl$596
    0x1CD1B0: 0x38C500,  # from pl03_nage_tbl$596
    0x1CD1F0: 0x38C500,  # from pl03_nage_tbl$596
    0x1CD250: 0x38C500,  # from pl03_nage_tbl$596
    0x1CD2A0: 0x38C530,  # from pl03_jnage_tbl_k$598
    0x1CD380: 0x38C520,  # from pl03_jnage_tbl$597
    0x1CD3D0: 0x38C520,  # from pl03_jnage_tbl$597
    0x1CD440: 0x38C530,  # from pl03_jnage_tbl_k$598
    0x1CD470: 0x38C530,  # from pl03_jnage_tbl_k$598
    0x1CD530: 0x38C530,  # from pl03_jnage_tbl_k$598
    0x1CD5B0: 0x38C550,  # from pl04_win_tbl$42
    0x1CD5D0: 0x38C550,  # from pl04_win_tbl$42
    0x1CD600: 0x38C550,  # from pl04_win_tbl$42
    0x1CD630: 0x38C550,  # from pl04_win_tbl$42
    0x1CD710: 0x38C560,  # from app_move_tbl$84
    0x1CD790: 0x38C560,  # from app_move_tbl$84
    0x1CD7B0: 0x38C570,  # from type01_app_tbl$101
    0x1CD800: 0x38C570,  # from type01_app_tbl$101
    0x1CD8E0: 0x38C570,  # from type01_app_tbl$101
    0x1CD9B0: 0x38C570,  # from type01_app_tbl$101
    0x1CD9F0: 0x38C560,  # from app_move_tbl$84
    0x1CDA10: 0x38C580,  # from type01_app_tbl$138
    0x1CDA80: 0x38C580,  # from type01_app_tbl$138
    0x1CDC30: 0x38C580,  # from type01_app_tbl$138
    0x1CDCE0: 0x38C580,  # from type01_app_tbl$138
    0x1CDD40: 0x38C580,  # from type01_app_tbl$138
    0x1CE990: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1CE9B0: 0x38C5C8,  # from pl04_sp0_tbl$436
    0x1CEA10: 0x38C5C8,  # from pl04_sp0_tbl$436
    0x1CEA70: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1CEA90: 0x38C5E0,  # from pl04_sp1_tbl$451
    0x1CEB50: 0x38C5E0,  # from pl04_sp1_tbl$451
    0x1CEC70: 0x38C5E0,  # from pl04_sp1_tbl$451
    0x1CED20: 0x38C5E0,  # from pl04_sp1_tbl$451
    0x1CEDE0: 0x38C5E0,  # from pl04_sp1_tbl$451
    0x1CEF20: 0x38C5E0,  # from pl04_sp1_tbl$451
    0x1CEFC0: 0x38C5E0,  # from pl04_sp1_tbl$451
    0x1CF000: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1CF020: 0x38C600,  # from pl04_sp2_tbl$521
    0x1CF070: 0x38C600,  # from pl04_sp2_tbl$521
    0x1CF0D0: 0x38C600,  # from pl04_sp2_tbl$521
    0x1CF170: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1CF190: 0x38C630,  # from pl04_sp3_tbl$548
    0x1CF1F0: 0x38C640,  # from pl04_sp4_tbl$584
    0x1CF260: 0x38C640,  # from pl04_sp4_tbl$584
    0x1CF300: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1CF320: 0x38C640,  # from pl04_sp4_tbl$584
    0x1CF380: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1CF3D0: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CF420: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CF4A0: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CF540: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CF6C0: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CF800: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CF970: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CF9E0: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CFB00: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CFB80: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CFC00: 0x38C650,  # from pl04_sp5_tbl$593
    0x1CFC50: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1CFCA0: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1CFCC0: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1CFD60: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1CFE20: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1CFF00: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1CFF60: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1CFFF0: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1D00C0: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1D0140: 0x38C6B0,  # from pl04_sp6_tbl$706
    0x1D0180: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1D01D0: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D0220: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D02B0: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D0360: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D0440: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D04B0: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D0540: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D0610: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D0690: 0x38C770,  # from pl04_sp7_tbl$765
    0x1D06E0: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1D0730: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0780: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D07D0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D08D0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D09F0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0A70: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0AB0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0B10: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0B80: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0BD0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0C70: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0CF0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0D70: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0DC0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0E00: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0EA0: 0x38C810,  # from pl04_sp8_tbl$830
    0x1D0F20: 0x38C5A0,  # from pl04_sp_tbl$431
    0x1D0F40: 0x38C880,  # from pl04_sp9_tbl$938
    0x1D0F60: 0x38C880,  # from pl04_sp9_tbl$938
    0x1D0FC0: 0x38C880,  # from pl04_sp9_tbl$938
    0x1D1150: 0x38C890,  # from pl04_nage_mov_tbl$978
    0x1D1220: 0x38C890,  # from pl04_nage_mov_tbl$978
    0x1D1240: 0x38C8A0,  # from nage_pdrive_tbl$995
    0x1D12C0: 0x38C8A0,  # from nage_pdrive_tbl$995
    0x1D1360: 0x38C8A0,  # from nage_pdrive_tbl$995
    0x1D13F0: 0x38C8A0,  # from nage_pdrive_tbl$995
    0x1D1470: 0x38C890,  # from pl04_nage_mov_tbl$978
    0x1D1640: 0x38C8B8,  # from pl05_win_tbl$42
    0x1D1660: 0x38C8B8,  # from pl05_win_tbl$42
    0x1D16B0: 0x38C8B8,  # from pl05_win_tbl$42
    0x1D16D0: 0x38C8D0,  # from win_move_tbl$57
    0x1D1790: 0x38C8D0,  # from win_move_tbl$57
    0x1D1C50: 0x38C8E8,  # from pl05_sk_tbl$109
    0x1D1D90: 0x38C8E8,  # from pl05_sk_tbl$109
    0x1D2D50: 0x38C900,  # from pl05_sp_tbl$509
    0x1D2D70: 0x38C938,  # from pl05_sp0_tbl$514
    0x1D2DC0: 0x38C938,  # from pl05_sp0_tbl$514
    0x1D2E20: 0x38C900,  # from pl05_sp_tbl$509
    0x1D2E40: 0x38C950,  # from pl05_sp1_tbl$529
    0x1D2E90: 0x38C950,  # from pl05_sp1_tbl$529
    0x1D2EF0: 0x38C950,  # from pl05_sp1_tbl$529
    0x1D2F40: 0x38C900,  # from pl05_sp_tbl$509
    0x1D2F60: 0x38C960,  # from pl05_sp2_tbl$550
    0x1D2FB0: 0x38C960,  # from pl05_sp2_tbl$550
    0x1D3010: 0x38C960,  # from pl05_sp2_tbl$550
    0x1D3050: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3080: 0x38C970,  # from pl05_sp3_tbl$571
    0x1D30C0: 0x38C970,  # from pl05_sp3_tbl$571
    0x1D31A0: 0x38C9B0,  # from pl05_sp7_tbl$687
    0x1D3240: 0x38C9B0,  # from pl05_sp7_tbl$687
    0x1D3330: 0x38C900,  # from pl05_sp_tbl$509
    0x1D33A0: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3500: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3520: 0x38C990,  # from pl05_sp6_tbl$653
    0x1D3570: 0x38C990,  # from pl05_sp6_tbl$653
    0x1D35E0: 0x38C990,  # from pl05_sp6_tbl$653
    0x1D3650: 0x38C990,  # from pl05_sp6_tbl$653
    0x1D36A0: 0x38C990,  # from pl05_sp6_tbl$653
    0x1D3700: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3730: 0x38C9B0,  # from pl05_sp7_tbl$687
    0x1D3770: 0x38C9B0,  # from pl05_sp7_tbl$687
    0x1D3860: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3880: 0x38C9D0,  # from pl05_sp8_tbl$712
    0x1D38D0: 0x38C9D0,  # from pl05_sp8_tbl$712
    0x1D3930: 0x38C9D0,  # from pl05_sp8_tbl$712
    0x1D3980: 0x38C9D0,  # from pl05_sp8_tbl$712
    0x1D39F0: 0x38C9D0,  # from pl05_sp8_tbl$712
    0x1D3A30: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3A50: 0x38C9F0,  # from pl05_sp9_tbl$745
    0x1D3AA0: 0x38C9F0,  # from pl05_sp9_tbl$745
    0x1D3B00: 0x38C9F0,  # from pl05_sp9_tbl$745
    0x1D3B50: 0x38C9F0,  # from pl05_sp9_tbl$745
    0x1D3BB0: 0x38C9F0,  # from pl05_sp9_tbl$745
    0x1D3BF0: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3C10: 0x38CA10,  # from pl05_spa_tbl$778
    0x1D3C60: 0x38CA10,  # from pl05_spa_tbl$778
    0x1D3CC0: 0x38CA10,  # from pl05_spa_tbl$778
    0x1D3D10: 0x38CA10,  # from pl05_spa_tbl$778
    0x1D3D70: 0x38CA10,  # from pl05_spa_tbl$778
    0x1D3DB0: 0x38C900,  # from pl05_sp_tbl$509
    0x1D3DD0: 0x38CA28,  # from pl05_spd_tbl$811
    0x1D3E30: 0x38CA28,  # from pl05_spd_tbl$811
    0x1D3F20: 0x38CA40,  # from pl05_P_nage_tbl$832
    0x1D3F70: 0x38CA40,  # from pl05_P_nage_tbl$832
    0x1D4070: 0x38CA40,  # from pl05_P_nage_tbl$832
    0x1D40E0: 0x38CA50,  # from pl05_K_nage_tbl$833
    0x1D4130: 0x38CA50,  # from pl05_K_nage_tbl$833
    0x1D4180: 0x38CA50,  # from pl05_K_nage_tbl$833
    0x1D41F0: 0x38CA60,  # from pl06_win_tbl$42
    0x1D4210: 0x38CA60,  # from pl06_win_tbl$42
    0x1D4240: 0x38CA60,  # from pl06_win_tbl$42
    0x1D4260: 0x38CA60,  # from pl06_win_tbl$42
    0x1D50B0: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D50D0: 0x38CA90,  # from pl06_sp0_tbl$360
    0x1D5170: 0x38CA90,  # from pl06_sp0_tbl$360
    0x1D51E0: 0x38CA90,  # from pl06_sp0_tbl$360
    0x1D52B0: 0x38CA90,  # from pl06_sp0_tbl$360
    0x1D5350: 0x38CA90,  # from pl06_sp0_tbl$360
    0x1D5370: 0x38CA90,  # from pl06_sp0_tbl$360
    0x1D53D0: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D53F0: 0x38CAB0,  # from pl06_sp1_tbl$420
    0x1D54B0: 0x38CAB0,  # from pl06_sp1_tbl$420
    0x1D5500: 0x38CAB0,  # from pl06_sp1_tbl$420
    0x1D5580: 0x38CAB0,  # from pl06_sp1_tbl$420
    0x1D55A0: 0x38CAB0,  # from pl06_sp1_tbl$420
    0x1D5630: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D5650: 0x38CB00,  # from pl06_sp2_tbl$458
    0x1D56D0: 0x38CB00,  # from pl06_sp2_tbl$458
    0x1D5720: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D5740: 0x38CB10,  # from pl06_sp3_tbl$476
    0x1D5790: 0x38CB10,  # from pl06_sp3_tbl$476
    0x1D5870: 0x38CB10,  # from pl06_sp3_tbl$476
    0x1D5B70: 0x38CB10,  # from pl06_sp3_tbl$476
    0x1D5BB0: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D5BD0: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D5C80: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D5CD0: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D5D30: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D5DC0: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D5E70: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D5F50: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D5FA0: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D6050: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D6180: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D61E0: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D6230: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D62E0: 0x38CB40,  # from pl06_sp4_tbl$551
    0x1D6360: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D6380: 0x38CB90,  # from pl06_sp5_tbl$697
    0x1D63A0: 0x38CB90,  # from pl06_sp5_tbl$697
    0x1D6450: 0x38CB90,  # from pl06_sp5_tbl$697
    0x1D6540: 0x38CB90,  # from pl06_sp5_tbl$697
    0x1D6630: 0x38CB90,  # from pl06_sp5_tbl$697
    0x1D66E0: 0x38CB90,  # from pl06_sp5_tbl$697
    0x1D6750: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D6770: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D67E0: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6840: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D68A0: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6940: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6A50: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6B40: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6C10: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6D30: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6E00: 0x38CBB0,  # from pl06_sp6_tbl$753
    0x1D6E60: 0x38CA70,  # from pl06_sp_tbl$355
    0x1D7200: 0x38CBE0,  # from pl07_win_tbl$42
    0x1D7220: 0x38CBE0,  # from pl07_win_tbl$42
    0x1D7250: 0x38CBE0,  # from pl07_win_tbl$42
    0x1D7270: 0x38CBE0,  # from pl07_win_tbl$42
    0x1D8020: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D8040: 0x38CC20,  # from pl07_sp0_tbl$339
    0x1D8110: 0x38CC20,  # from pl07_sp0_tbl$339
    0x1D8160: 0x38CC20,  # from pl07_sp0_tbl$339
    0x1D8240: 0x38CC20,  # from pl07_sp0_tbl$339
    0x1D8300: 0x38CCB0,  # from pl07_sp6_tbl$676
    0x1D8340: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D8360: 0x38CC40,  # from pl07_sp1_tbl$388
    0x1D83F0: 0x38CC40,  # from pl07_sp1_tbl$388
    0x1D8440: 0x38CC40,  # from pl07_sp1_tbl$388
    0x1D84D0: 0x38CC40,  # from pl07_sp1_tbl$388
    0x1D85E0: 0x38CC40,  # from pl07_sp1_tbl$388
    0x1D8640: 0x38CC40,  # from pl07_sp1_tbl$388
    0x1D86E0: 0x38CC40,  # from pl07_sp1_tbl$388
    0x1D8720: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D87E0: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D8800: 0x38CC60,  # from pl07_sp3_tbl$462
    0x1D8920: 0x38CC60,  # from pl07_sp3_tbl$462
    0x1D89D0: 0x38CC60,  # from pl07_sp3_tbl$462
    0x1D8A80: 0x38CC60,  # from pl07_sp3_tbl$462
    0x1D8AC0: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D8AE0: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D8B30: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D8B80: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D8BD0: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D8CB0: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D8D30: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D8F60: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D9060: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D9100: 0x38CC70,  # from pl07_sp4_tbl$502
    0x1D9150: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D9170: 0x38CCA0,  # from pl07_sp5_tbl$603
    0x1D91C0: 0x38CCA0,  # from pl07_sp5_tbl$603
    0x1D9260: 0x38CCA0,  # from pl07_sp5_tbl$603
    0x1D9550: 0x38CCA0,  # from pl07_sp5_tbl$603
    0x1D9590: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D95B0: 0x38CCB0,  # from pl07_sp6_tbl$676
    0x1D9660: 0x38CCB0,  # from pl07_sp6_tbl$676
    0x1D96C0: 0x38CCB0,  # from pl07_sp6_tbl$676
    0x1D9710: 0x38CCB0,  # from pl07_sp6_tbl$676
    0x1D9790: 0x38CCB0,  # from pl07_sp6_tbl$676
    0x1D9910: 0x38CCB0,  # from pl07_sp6_tbl$676
    0x1D99A0: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D99C0: 0x38CCD0,  # from pl07_sp7_tbl$730
    0x1D9A10: 0x38CCD0,  # from pl07_sp7_tbl$730
    0x1D9A70: 0x38CCD0,  # from pl07_sp7_tbl$730
    0x1D9B20: 0x38CCD0,  # from pl07_sp7_tbl$730
    0x1D9BE0: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D9C00: 0x38CCF0,  # from pl07_sp8_tbl$769
    0x1D9C20: 0x38CCF0,  # from pl07_sp8_tbl$769
    0x1D9CB0: 0x38CCF0,  # from pl07_sp8_tbl$769
    0x1D9D00: 0x38CCF0,  # from pl07_sp8_tbl$769
    0x1D9D80: 0x38CD10,  # from pl07_sp9_tbl$803
    0x1D9DC0: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1D9DE0: 0x38CD10,  # from pl07_sp9_tbl$803
    0x1D9E00: 0x38CD10,  # from pl07_sp9_tbl$803
    0x1D9E90: 0x38CD10,  # from pl07_sp9_tbl$803
    0x1D9F00: 0x38CD10,  # from pl07_sp9_tbl$803
    0x1D9FE0: 0x38CBF0,  # from pl07_sp_tbl$330
    0x1DA0D0: 0x38CD28,  # from pl07_nage_tbl$847
    0x1DA150: 0x38CD28,  # from pl07_nage_tbl$847
    0x1DA1E0: 0x38CD40,  # from pl07_nage_tbl1$848
    0x1DA230: 0x38CD40,  # from pl07_nage_tbl1$848
    0x1DA380: 0x38CD40,  # from pl07_nage_tbl1$848
    0x1DA3E0: 0x38CD40,  # from pl07_nage_tbl1$848
    0x1DA460: 0x38CD50,  # from pl08_win_tbl$38
    0x1DA480: 0x38CD50,  # from pl08_win_tbl$38
    0x1DA540: 0x38CD50,  # from pl08_win_tbl$38
    0x1DA560: 0x38CD60,  # from win_move_tbl$60
    0x1DA5C0: 0x38CD60,  # from win_move_tbl$60
    0x1DA5E0: 0x38CD80,  # from type3_win_tbl$73
    0x1DA600: 0x38CD80,  # from type3_win_tbl$73
    0x1DA6A0: 0x38CD80,  # from type3_win_tbl$73
    0x1DA710: 0x38CD80,  # from type3_win_tbl$73
    0x1DA720: 0x38CD60,  # from win_move_tbl$60
    0x1DA930: 0x38CD90,  # from app_move_tbl$142
    0x1DA950: 0x38CDA0,  # from type00_app_tbl$147
    0x1DA970: 0x38CDA0,  # from type00_app_tbl$147
    0x1DA9B0: 0x38CD90,  # from app_move_tbl$142
    0x1DAA30: 0x38CD90,  # from app_move_tbl$142
    0x1DAAE0: 0x38CD90,  # from app_move_tbl$142
    0x1DACD0: 0x38CDB0,  # from pl08_nk_tbl$197
    0x1DADC0: 0x38CDB0,  # from pl08_nk_tbl$197
    0x1DAE30: 0x38CDB0,  # from pl08_nk_tbl$197
    0x1DAEC0: 0x38CDB0,  # from pl08_nk_tbl$197
    0x1DAF60: 0x38CDB0,  # from pl08_nk_tbl$197
    0x1DB090: 0x38CDD0,  # from pl08_sk_tbl$199
    0x1DB120: 0x38CDD0,  # from pl08_sk_tbl$199
    0x1DBAF0: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DBB60: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DBB80: 0x38CE20,  # from pl08_sp1_tbl$532
    0x1DBBE0: 0x38CE20,  # from pl08_sp1_tbl$532
    0x1DBC50: 0x38CE20,  # from pl08_sp1_tbl$532
    0x1DBD00: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DBD20: 0x38CE80,  # from pl08_sp4_tbl$773
    0x1DBD80: 0x38CE80,  # from pl08_sp4_tbl$773
    0x1DBF00: 0x38CE80,  # from pl08_sp4_tbl$773
    0x1DBFE0: 0x38CE80,  # from pl08_sp4_tbl$773
    0x1DC060: 0x38CE30,  # from pl08_sp2_tbl$557
    0x1DC160: 0x38CE30,  # from pl08_sp2_tbl$557
    0x1DC2A0: 0x38CE30,  # from pl08_sp2_tbl$557
    0x1DC300: 0x38CE30,  # from pl08_sp2_tbl$557
    0x1DC330: 0x38CE30,  # from pl08_sp2_tbl$557
    0x1DC3D0: 0x38CE30,  # from pl08_sp2_tbl$557
    0x1DC5A0: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DC5F0: 0x38CE60,  # from pl08_sp3_tbl$723
    0x1DC6E0: 0x38CE60,  # from pl08_sp3_tbl$723
    0x1DC710: 0x38CE60,  # from pl08_sp3_tbl$723
    0x1DC760: 0x38CE60,  # from pl08_sp3_tbl$723
    0x1DC7C0: 0x38CE60,  # from pl08_sp3_tbl$723
    0x1DC860: 0x38CE60,  # from pl08_sp3_tbl$723
    0x1DC8B0: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DC8D0: 0x38CE80,  # from pl08_sp4_tbl$773
    0x1DC9F0: 0x38CE80,  # from pl08_sp4_tbl$773
    0x1DCBF0: 0x38CE80,  # from pl08_sp4_tbl$773
    0x1DCC80: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DCCA0: 0x38CED0,  # from pl08_sp5_tbl$823
    0x1DCCF0: 0x38CED0,  # from pl08_sp5_tbl$823
    0x1DCDD0: 0x38CED0,  # from pl08_sp5_tbl$823
    0x1DCE70: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DCE90: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DCEB0: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DCF80: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DD050: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DD120: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DD1D0: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DD310: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DD370: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DD3A0: 0x38CF10,  # from pl08_sp6_tbl$848
    0x1DD530: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DD580: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD660: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD690: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD6E0: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD740: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD7E0: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD850: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD920: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DD9C0: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DDA50: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DDAB0: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DDB40: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DDBA0: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DDCC0: 0x38CF40,  # from pl08_sp7_tbl$971
    0x1DDD10: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DDD30: 0x38CF90,  # from pl08_sp8_tbl$1090
    0x1DDD80: 0x38CF90,  # from pl08_sp8_tbl$1090
    0x1DDDE0: 0x38CF90,  # from pl08_sp8_tbl$1090
    0x1DDE90: 0x38CF90,  # from pl08_sp8_tbl$1090
    0x1DDF70: 0x38CF90,  # from pl08_sp8_tbl$1090
    0x1DE000: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DE020: 0x38D000,  # from pl08_sp9_tbl$1127
    0x1DE070: 0x38D000,  # from pl08_sp9_tbl$1127
    0x1DE0D0: 0x38D000,  # from pl08_sp9_tbl$1127
    0x1DE120: 0x38D000,  # from pl08_sp9_tbl$1127
    0x1DE1A0: 0x38D000,  # from pl08_sp9_tbl$1127
    0x1DE210: 0x38D000,  # from pl08_sp9_tbl$1127
    0x1DE280: 0x38D000,  # from pl08_sp9_tbl$1127
    0x1DE2C0: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DE2E0: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE340: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE390: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE3E0: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE450: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE500: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE5B0: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE690: 0x38D020,  # from pl08_spa_tbl$1178
    0x1DE710: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DE730: 0x38D040,  # from pl08_spb_tbl$1250
    0x1DE7C0: 0x38D040,  # from pl08_spb_tbl$1250
    0x1DE820: 0x38D040,  # from pl08_spb_tbl$1250
    0x1DE8B0: 0x38D040,  # from pl08_spb_tbl$1250
    0x1DE920: 0x38D040,  # from pl08_spb_tbl$1250
    0x1DE990: 0x38D040,  # from pl08_spb_tbl$1250
    0x1DEA30: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DEA50: 0x38D060,  # from pl08_spc_tbl$1296
    0x1DEAE0: 0x38D060,  # from pl08_spc_tbl$1296
    0x1DEB30: 0x38D060,  # from pl08_spc_tbl$1296
    0x1DEBD0: 0x38CDE0,  # from pl08_sp_tbl$518
    0x1DEBF0: 0x38D070,  # from pl08_spe_tbl$1321
    0x1DEC10: 0x38D070,  # from pl08_spe_tbl$1321
    0x1DECA0: 0x38D070,  # from pl08_spe_tbl$1321
    0x1DEEB0: 0x38D080,  # from pl08_nage_mov_tbl$1374
    0x1DF000: 0x38D080,  # from pl08_nage_mov_tbl$1374
    0x1DF0F0: 0x38D080,  # from pl08_nage_mov_tbl$1374
    0x1DF1F0: 0x38D080,  # from pl08_nage_mov_tbl$1374
    0x1DF2E0: 0x38D070,  # from pl08_spe_tbl$1321
    0x1DF350: 0x38D090,  # from pl09_win_tbl$42
    0x1DF370: 0x38D090,  # from pl09_win_tbl$42
    0x1DF3A0: 0x38D090,  # from pl09_win_tbl$42
    0x1DF3D0: 0x38D090,  # from pl09_win_tbl$42
    0x1DF450: 0x38D090,  # from pl09_win_tbl$42
    0x1DF740: 0x38D0C0,  # from pl09_nk_tbl$104
    0x1DF7F0: 0x38D0C0,  # from pl09_nk_tbl$104
    0x1E0330: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E0350: 0x38D100,  # from pl09_sp0_tbl$377
    0x1E0410: 0x38D100,  # from pl09_sp0_tbl$377
    0x1E0480: 0x38D100,  # from pl09_sp0_tbl$377
    0x1E04D0: 0x38D100,  # from pl09_sp0_tbl$377
    0x1E0540: 0x38D100,  # from pl09_sp0_tbl$377
    0x1E05F0: 0x38D100,  # from pl09_sp0_tbl$377
    0x1E0630: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E0670: 0x38D118,  # from pl09_sp1_tbl$430
    0x1E06F0: 0x38D118,  # from pl09_sp1_tbl$430
    0x1E0770: 0x38D118,  # from pl09_sp1_tbl$430
    0x1E07D0: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E07F0: 0x38D130,  # from pl09_sp3_tbl$464
    0x1E08D0: 0x38D130,  # from pl09_sp3_tbl$464
    0x1E0950: 0x38D130,  # from pl09_sp3_tbl$464
    0x1E09E0: 0x38D130,  # from pl09_sp3_tbl$464
    0x1E0A60: 0x38D130,  # from pl09_sp3_tbl$464
    0x1E0AA0: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E0B10: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E0B30: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0BA0: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0BF0: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0C40: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0CC0: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0D30: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0DC0: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0E90: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0EE0: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0FB0: 0x38D150,  # from pl09_sp5_tbl$522
    0x1E0FF0: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E1010: 0x38D1C0,  # from pl09_sp6_tbl$601
    0x1E1080: 0x38D1C0,  # from pl09_sp6_tbl$601
    0x1E10D0: 0x38D1C0,  # from pl09_sp6_tbl$601
    0x1E1120: 0x38D1C0,  # from pl09_sp6_tbl$601
    0x1E11B0: 0x38D1C0,  # from pl09_sp6_tbl$601
    0x1E1200: 0x38D1C0,  # from pl09_sp6_tbl$601
    0x1E1270: 0x38D1C0,  # from pl09_sp6_tbl$601
    0x1E12B0: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E12D0: 0x38D1E0,  # from pl09_sp7_tbl$652
    0x1E1340: 0x38D1E0,  # from pl09_sp7_tbl$652
    0x1E13C0: 0x38D1E0,  # from pl09_sp7_tbl$652
    0x1E1410: 0x38D1E0,  # from pl09_sp7_tbl$652
    0x1E14B0: 0x38D0D0,  # from pl09_sp_tbl$361
    0x1E14D0: 0x38D1F0,  # from pl09_sp9_tbl$691
    0x1E1510: 0x38D1F0,  # from pl09_sp9_tbl$691
    0x1E1580: 0x38D1F0,  # from pl09_sp9_tbl$691
    0x1E15D0: 0x38D1F0,  # from pl09_sp9_tbl$691
    0x1E1640: 0x38D1F0,  # from pl09_sp9_tbl$691
    0x1E16F0: 0x38D1F0,  # from pl09_sp9_tbl$691
    0x1E17B0: 0x38D208,  # from pl09_nage_tbl$740
    0x1E17D0: 0x38D208,  # from pl09_nage_tbl$740
    0x1E1820: 0x38D220,  # from pl09_nage_tbl1$741
    0x1E1850: 0x38D220,  # from pl09_nage_tbl1$741
    0x1E18A0: 0x38D220,  # from pl09_nage_tbl1$741
    0x1E19A0: 0x38D220,  # from pl09_nage_tbl1$741
    0x1E1A30: 0x38D240,  # from pl0a_win_tbl$42
    0x1E1A50: 0x38D240,  # from pl0a_win_tbl$42
    0x1E1AA0: 0x38D240,  # from pl0a_win_tbl$42
    0x1E1AF0: 0x38D240,  # from pl0a_win_tbl$42
    0x1E1C20: 0x38D250,  # from app_move_tbl$84
    0x1E1C40: 0x38D260,  # from type00_app_tbl$89
    0x1E1C60: 0x38D260,  # from type00_app_tbl$89
    0x1E1D10: 0x38D260,  # from type00_app_tbl$89
    0x1E1D60: 0x38D260,  # from type00_app_tbl$89
    0x1E1DD0: 0x38D250,  # from app_move_tbl$84
    0x1E1DF0: 0x38D270,  # from type01_app_tbl$125
    0x1E1E10: 0x38D270,  # from type01_app_tbl$125
    0x1E1E50: 0x38D270,  # from type01_app_tbl$125
    0x1E1ED0: 0x38D270,  # from type01_app_tbl$125
    0x1E1F40: 0x38D250,  # from app_move_tbl$84
    0x1E1F60: 0x38D2A0,  # from type02_app_tbl$153
    0x1E2020: 0x38D2A0,  # from type02_app_tbl$153
    0x1E2090: 0x38D2A0,  # from type02_app_tbl$153
    0x1E20E0: 0x38D2A0,  # from type02_app_tbl$153
    0x1E2130: 0x38D2A0,  # from type02_app_tbl$153
    0x1E21E0: 0x38D2A0,  # from type02_app_tbl$153
    0x1E2290: 0x38D2A0,  # from type02_app_tbl$153
    0x1E25B0: 0x38D2C0,  # from pl0a_sk_tbl$208
    0x1E2630: 0x38D2C0,  # from pl0a_sk_tbl$208
    0x1E26A0: 0x38D2C0,  # from pl0a_sk_tbl$208
    0x1E33C0: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E33E0: 0x38D320,  # from pl0a_sp00_tbl$542
    0x1E3430: 0x38D320,  # from pl0a_sp00_tbl$542
    0x1E34F0: 0x38D320,  # from pl0a_sp00_tbl$542
    0x1E3580: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E35F0: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E3620: 0x38D360,  # from pl0a_sp03_tbl$590
    0x1E3670: 0x38D360,  # from pl0a_sp03_tbl$590
    0x1E36E0: 0x38D360,  # from pl0a_sp03_tbl$590
    0x1E38C0: 0x38D360,  # from pl0a_sp03_tbl$590
    0x1E38F0: 0x38D360,  # from pl0a_sp03_tbl$590
    0x1E3960: 0x38D360,  # from pl0a_sp03_tbl$590
    0x1E39A0: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E39C0: 0x38D380,  # from pl0a_sp05_tbl$657
    0x1E3A10: 0x38D380,  # from pl0a_sp05_tbl$657
    0x1E3AD0: 0x38D380,  # from pl0a_sp05_tbl$657
    0x1E3B90: 0x38D380,  # from pl0a_sp05_tbl$657
    0x1E3C20: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E3C40: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E3C90: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E3CF0: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E3D40: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E3E20: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E3F40: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E4060: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E40E0: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E4130: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E41C0: 0x38D3A0,  # from pl0a_sp06_tbl$695
    0x1E4250: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E4270: 0x38D430,  # from pl0a_sp07_tbl$776
    0x1E4310: 0x38D430,  # from pl0a_sp07_tbl$776
    0x1E43E0: 0x38D430,  # from pl0a_sp07_tbl$776
    0x1E4560: 0x38D430,  # from pl0a_sp07_tbl$776
    0x1E46E0: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E4700: 0x38D450,  # from pl0a_sp08_tbl$849
    0x1E4790: 0x38D450,  # from pl0a_sp08_tbl$849
    0x1E4860: 0x38D450,  # from pl0a_sp08_tbl$849
    0x1E4910: 0x38D450,  # from pl0a_sp08_tbl$849
    0x1E49D0: 0x38D450,  # from pl0a_sp08_tbl$849
    0x1E4AC0: 0x38D450,  # from pl0a_sp08_tbl$849
    0x1E4C60: 0x38D450,  # from pl0a_sp08_tbl$849
    0x1E4D50: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E4D70: 0x38D470,  # from pl0a_sp09_tbl$946
    0x1E4DC0: 0x38D470,  # from pl0a_sp09_tbl$946
    0x1E4E10: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E4E30: 0x38D480,  # from pl0a_sp0a_tbl$961
    0x1E4F00: 0x38D480,  # from pl0a_sp0a_tbl$961
    0x1E4FE0: 0x38D480,  # from pl0a_sp0a_tbl$961
    0x1E5050: 0x38D480,  # from pl0a_sp0a_tbl$961
    0x1E5100: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E5120: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E5180: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E51E0: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E5230: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E52C0: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E5490: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E55A0: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E5640: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E56C0: 0x38D4D0,  # from pl0a_sp0b_tbl$1008
    0x1E5760: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E5780: 0x38D520,  # from pl0a_sp0c_tbl$1090
    0x1E5810: 0x38D520,  # from pl0a_sp0c_tbl$1090
    0x1E58C0: 0x38D520,  # from pl0a_sp0c_tbl$1090
    0x1E5930: 0x38D520,  # from pl0a_sp0c_tbl$1090
    0x1E59E0: 0x38D2E0,  # from pl0a_sp_tbl$537
    0x1E5A00: 0x38D530,  # from pl0a_sp0e_tbl$1137
    0x1E5A50: 0x38D530,  # from pl0a_sp0e_tbl$1137
    0x1E5AB0: 0x38D530,  # from pl0a_sp0e_tbl$1137
    0x1E5B00: 0x38D530,  # from pl0a_sp0e_tbl$1137
    0x1E5B80: 0x38D530,  # from pl0a_sp0e_tbl$1137
    0x1E5C30: 0x38D530,  # from pl0a_sp0e_tbl$1137
    0x1E5FA0: 0x38D550,  # from pl0b_win_tbl$42
    0x1E5FF0: 0x38D550,  # from pl0b_win_tbl$42
    0x1E6020: 0x38D550,  # from pl0b_win_tbl$42
    0x1E6040: 0x38D550,  # from pl0b_win_tbl$42
    0x1E6060: 0x38D560,  # from win3_jp$65
    0x1E6150: 0x38D560,  # from win3_jp$65
    0x1E61C0: 0x38D560,  # from win3_jp$65
    0x1E63E0: 0x38D580,  # from pl0b_appear_yuri_tbl$107
    0x1E6400: 0x38D580,  # from pl0b_appear_yuri_tbl$107
    0x1E6490: 0x38D580,  # from pl0b_appear_yuri_tbl$107
    0x1E64C0: 0x38D580,  # from pl0b_appear_yuri_tbl$107
    0x1E6510: 0x38D580,  # from pl0b_appear_yuri_tbl$107
    0x1E6570: 0x38D5A0,  # from pl0b_appear_vs26_tbl$108
    0x1E6590: 0x38D5A0,  # from pl0b_appear_vs26_tbl$108
    0x1E65F0: 0x38D5A0,  # from pl0b_appear_vs26_tbl$108
    0x1E6620: 0x38D5A0,  # from pl0b_appear_vs26_tbl$108
    0x1E7520: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E7540: 0x38D5F0,  # from pl0b_sp0_tbl$511
    0x1E7590: 0x38D5F0,  # from pl0b_sp0_tbl$511
    0x1E7670: 0x38D5F0,  # from pl0b_sp0_tbl$511
    0x1E76D0: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E76F0: 0x38D600,  # from pl0b_sp1_tbl$540
    0x1E7760: 0x38D600,  # from pl0b_sp1_tbl$540
    0x1E7850: 0x38D600,  # from pl0b_sp1_tbl$540
    0x1E7900: 0x38D600,  # from pl0b_sp1_tbl$540
    0x1E7940: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E7960: 0x38D610,  # from pl0b_sp2_tbl$579
    0x1E79B0: 0x38D610,  # from pl0b_sp2_tbl$579
    0x1E7A80: 0x38D610,  # from pl0b_sp2_tbl$579
    0x1E7B40: 0x38D650,  # from pl0b_sp6_tbl$686
    0x1E7B80: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E7BF0: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E7C10: 0x38D620,  # from pl0b_sp4_tbl$624
    0x1E7D40: 0x38D620,  # from pl0b_sp4_tbl$624
    0x1E7DE0: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E7E00: 0x38D630,  # from pl0b_sp5_tbl$658
    0x1E7E40: 0x38D630,  # from pl0b_sp5_tbl$658
    0x1E7EA0: 0x38D630,  # from pl0b_sp5_tbl$658
    0x1E7F10: 0x38D630,  # from pl0b_sp5_tbl$658
    0x1E7F70: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E7F90: 0x38D650,  # from pl0b_sp6_tbl$686
    0x1E7FF0: 0x38D650,  # from pl0b_sp6_tbl$686
    0x1E8050: 0x38D650,  # from pl0b_sp6_tbl$686
    0x1E8170: 0x38D650,  # from pl0b_sp6_tbl$686
    0x1E8200: 0x38D650,  # from pl0b_sp6_tbl$686
    0x1E8250: 0x38D650,  # from pl0b_sp6_tbl$686
    0x1E82E0: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E8300: 0x38D690,  # from pl0b_sp7_tbl$755
    0x1E8350: 0x38D690,  # from pl0b_sp7_tbl$755
    0x1E83B0: 0x38D690,  # from pl0b_sp7_tbl$755
    0x1E8410: 0x38D690,  # from pl0b_sp7_tbl$755
    0x1E8470: 0x38D690,  # from pl0b_sp7_tbl$755
    0x1E8510: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E8530: 0x38D6B0,  # from pl0b_sp8_tbl$799
    0x1E85F0: 0x38D6B0,  # from pl0b_sp8_tbl$799
    0x1E86C0: 0x38D6B0,  # from pl0b_sp8_tbl$799
    0x1E8730: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E8750: 0x38D6C0,  # from pl0b_sp9_tbl$829
    0x1E87C0: 0x38D6C0,  # from pl0b_sp9_tbl$829
    0x1E8830: 0x38D6C0,  # from pl0b_sp9_tbl$829
    0x1E8880: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E88A0: 0x38D6D0,  # from pl0b_spa_tbl$855
    0x1E88F0: 0x38D6D0,  # from pl0b_spa_tbl$855
    0x1E8950: 0x38D6D0,  # from pl0b_spa_tbl$855
    0x1E89C0: 0x38D6D0,  # from pl0b_spa_tbl$855
    0x1E8A10: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E8A30: 0x38D6F0,  # from pl0b_spb_tbl$883
    0x1E8A80: 0x38D6F0,  # from pl0b_spb_tbl$883
    0x1E8B10: 0x38D6F0,  # from pl0b_spb_tbl$883
    0x1E8B90: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E8BB0: 0x38D700,  # from pl0b_sp1_tbl$910
    0x1E8C70: 0x38D700,  # from pl0b_sp1_tbl$910
    0x1E8D50: 0x38D700,  # from pl0b_sp1_tbl$910
    0x1E8DC0: 0x38D700,  # from pl0b_sp1_tbl$910
    0x1E8E00: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E8E20: 0x38D720,  # from pl0b_spd_tbl$953
    0x1E8E80: 0x38D720,  # from pl0b_spd_tbl$953
    0x1E8F20: 0x38D720,  # from pl0b_spd_tbl$953
    0x1E8FD0: 0x38D720,  # from pl0b_spd_tbl$953
    0x1E9010: 0x38D5B0,  # from pl0b_sp_tbl$502
    0x1E9030: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9090: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9170: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9280: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E92C0: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9390: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9410: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9480: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E94C0: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9560: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E95F0: 0x38D730,  # from pl0b_spe_tbl$988
    0x1E9850: 0x38D760,  # from pl0b_nage_tbl$1134
    0x1E98A0: 0x38D760,  # from pl0b_nage_tbl$1134
    0x1E9990: 0x38D760,  # from pl0b_nage_tbl$1134
    0x1E99E0: 0x38D760,  # from pl0b_nage_tbl$1134
    0x1E9A80: 0x38D760,  # from pl0b_nage_tbl$1134
    0x1E9B10: 0x38D760,  # from pl0b_nage_tbl$1134
    0x1E9B50: 0x38D760,  # from pl0b_nage_tbl$1134
    0x1E9BE0: 0x38D780,  # from pl0b_nage_tbl1$1135
    0x1E9C00: 0x38D780,  # from pl0b_nage_tbl1$1135
    0x1E9CA0: 0x38D780,  # from pl0b_nage_tbl1$1135
    0x1E9D10: 0x38D780,  # from pl0b_nage_tbl1$1135
    0x1E9DC0: 0x38D7A0,  # from pl0c_win_tbl$42
    0x1E9DE0: 0x38D7A0,  # from pl0c_win_tbl$42
    0x1E9E10: 0x38D7A0,  # from pl0c_win_tbl$42
    0x1E9E40: 0x38D7A0,  # from pl0c_win_tbl$42
    0x1E9FE0: 0x38D7C0,  # from pl0c_appear_vic_tbl$67
    0x1EA000: 0x38D7C0,  # from pl0c_appear_vic_tbl$67
    0x1EA050: 0x38D7C0,  # from pl0c_appear_vic_tbl$67
    0x1EA080: 0x38D7C0,  # from pl0c_appear_vic_tbl$67
    0x1EAD80: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1EADA0: 0x38D800,  # from pl0c_sp0_tbl$380
    0x1EADF0: 0x38D800,  # from pl0c_sp0_tbl$380
    0x1EAF20: 0x38D800,  # from pl0c_sp0_tbl$380
    0x1EAFF0: 0x38D800,  # from pl0c_sp0_tbl$380
    0x1EB090: 0x38D800,  # from pl0c_sp0_tbl$380
    0x1EB130: 0x38D800,  # from pl0c_sp0_tbl$380
    0x1EB170: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1EB190: 0x38D820,  # from pl0c_sp1_tbl$444
    0x1EB1E0: 0x38D820,  # from pl0c_sp1_tbl$444
    0x1EB2D0: 0x38D820,  # from pl0c_sp1_tbl$444
    0x1EB3A0: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1EB3C0: 0x38D830,  # from pl0c_sp2_tbl$476
    0x1EB450: 0x38D830,  # from pl0c_sp2_tbl$476
    0x1EB530: 0x38D830,  # from pl0c_sp2_tbl$476
    0x1EB690: 0x38D830,  # from pl0c_sp2_tbl$476
    0x1EB6E0: 0x38D830,  # from pl0c_sp2_tbl$476
    0x1EB720: 0x38D830,  # from pl0c_sp2_tbl$476
    0x1EB7D0: 0x38D830,  # from pl0c_sp2_tbl$476
    0x1EB880: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1EB8A0: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EB930: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EBA10: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EBBA0: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EBD20: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EBD90: 0x38D910,  # from pl16_flt_tbl$628
    0x1EBDD0: 0x38D910,  # from pl16_flt_tbl$628
    0x1EBE30: 0x38D910,  # from pl16_flt_tbl$628
    0x1EBF00: 0x38D910,  # from pl16_flt_tbl$628
    0x1EBF70: 0x38D910,  # from pl16_flt_tbl$628
    0x1EBFF0: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EC010: 0x38D930,  # from pl16_csp_tbl$672
    0x1EC0A0: 0x38D930,  # from pl16_csp_tbl$672
    0x1EC160: 0x38D930,  # from pl16_csp_tbl$672
    0x1EC1F0: 0x38D930,  # from pl16_csp_tbl$672
    0x1EC260: 0x38D930,  # from pl16_csp_tbl$672
    0x1EC2F0: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EC310: 0x38D948,  # from pl16_les_tbl$719
    0x1EC340: 0x38D948,  # from pl16_les_tbl$719
    0x1EC3C0: 0x38D948,  # from pl16_les_tbl$719
    0x1EC400: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EC4F0: 0x38D880,  # from pl0c_sp3_tbl$545
    0x1EC510: 0x38D960,  # from pl16_str_tbl$765
    0x1EC5F0: 0x38D960,  # from pl16_str_tbl$765
    0x1EC650: 0x38D960,  # from pl16_str_tbl$765
    0x1EC6D0: 0x38D960,  # from pl16_str_tbl$765
    0x1EC760: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1EC810: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1EC830: 0x38D980,  # from pl0c_sp5_tbl$816
    0x1EC8F0: 0x38D980,  # from pl0c_sp5_tbl$816
    0x1EC950: 0x38D980,  # from pl0c_sp5_tbl$816
    0x1EC9D0: 0x38D980,  # from pl0c_sp5_tbl$816
    0x1ECA60: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1ECA80: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECAD0: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECB20: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECC10: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECCC0: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECD30: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECDE0: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECEC0: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ECF70: 0x38D9A0,  # from pl0c_sp6_tbl$851
    0x1ED000: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1ED020: 0x38D9E0,  # from pl0c_sp7_tbl$938
    0x1ED070: 0x38D9E0,  # from pl0c_sp7_tbl$938
    0x1ED0D0: 0x38D9E0,  # from pl0c_sp7_tbl$938
    0x1ED120: 0x38D9E0,  # from pl0c_sp7_tbl$938
    0x1ED1F0: 0x38D9E0,  # from pl0c_sp7_tbl$938
    0x1ED2F0: 0x38D9E0,  # from pl0c_sp7_tbl$938
    0x1ED390: 0x38D9E0,  # from pl0c_sp7_tbl$938
    0x1ED430: 0x38D7D0,  # from pl0c_sp_tbl$371
    0x1ED450: 0x38DA20,  # from pl0c_spa_tbl$1011
    0x1ED470: 0x38DA20,  # from pl0c_spa_tbl$1011
    0x1ED530: 0x38DA20,  # from pl0c_spa_tbl$1011
    0x1ED5B0: 0x38DA20,  # from pl0c_spa_tbl$1011
    0x1ED650: 0x38DA20,  # from pl0c_spa_tbl$1011
    0x1ED7C0: 0x38DA40,  # from pl0c_nage_tbl$1057
    0x1ED820: 0x38DA40,  # from pl0c_nage_tbl$1057
    0x1ED8A0: 0x38DA40,  # from pl0c_nage_tbl$1057
    0x1ED930: 0x38DA40,  # from pl0c_nage_tbl$1057
    0x1ED9A0: 0x38DA40,  # from pl0c_nage_tbl$1057
    0x1EDA30: 0x38DA40,  # from pl0c_nage_tbl$1057
    0x1EDAC0: 0x38DA60,  # from pl0c_nage_tbl1$1058
    0x1EDAE0: 0x38DA60,  # from pl0c_nage_tbl1$1058
    0x1EDB40: 0x38DA60,  # from pl0c_nage_tbl1$1058
    0x1EDBC0: 0x38DA60,  # from pl0c_nage_tbl1$1058
    0x1EDC30: 0x38DA80,  # from pl0c_jnage_tbl$1059
    0x1EDD00: 0x38DA80,  # from pl0c_jnage_tbl$1059
    0x1EDD30: 0x38DA80,  # from pl0c_jnage_tbl$1059
    0x1EDD80: 0x38DA80,  # from pl0c_jnage_tbl$1059
    0x1EDE10: 0x38DA90,  # from pl0c_jnage_tbl1$1060
    0x1EDE80: 0x38DA90,  # from pl0c_jnage_tbl1$1060
    0x1EDEB0: 0x38DA90,  # from pl0c_jnage_tbl1$1060
    0x1EDF80: 0x38DA90,  # from pl0c_jnage_tbl1$1060
    0x1EDFF0: 0x38DA90,  # from pl0c_jnage_tbl1$1060
    0x1EE080: 0x38DA90,  # from pl0c_jnage_tbl1$1060
    0x1EE110: 0x38DAB0,  # from pl0d_win_tbl$42
    0x1EE130: 0x38DAB0,  # from pl0d_win_tbl$42
    0x1EE160: 0x38DAB0,  # from pl0d_win_tbl$42
    0x1EE190: 0x38DAB0,  # from pl0d_win_tbl$42
    0x1EE3C0: 0x38DAD0,  # from pl0d_np_tbl$106
    0x1EE490: 0x38DAD0,  # from pl0d_np_tbl$106
    0x1EF700: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1EF720: 0x38DB30,  # from pl0d_sp00_tbl$499
    0x1EF7E0: 0x38DB30,  # from pl0d_sp00_tbl$499
    0x1EF830: 0x38DB30,  # from pl0d_sp00_tbl$499
    0x1EF880: 0x38DB30,  # from pl0d_sp00_tbl$499
    0x1EF910: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1EF930: 0x38DB48,  # from pl0d_sp01_tbl$530
    0x1EF980: 0x38DB48,  # from pl0d_sp01_tbl$530
    0x1EF9E0: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1EFA00: 0x38DB60,  # from pl0d_sp02_tbl$545
    0x1EFAF0: 0x38DB60,  # from pl0d_sp02_tbl$545
    0x1EFB80: 0x38DB60,  # from pl0d_sp02_tbl$545
    0x1EFC10: 0x38DB60,  # from pl0d_sp02_tbl$545
    0x1EFCA0: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1EFCC0: 0x38DB80,  # from pl0d_sp03_tbl$580
    0x1EFDE0: 0x38DB80,  # from pl0d_sp03_tbl$580
    0x1EFE90: 0x38DB80,  # from pl0d_sp03_tbl$580
    0x1EFF20: 0x38DB80,  # from pl0d_sp03_tbl$580
    0x1EFFF0: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F0010: 0x38DBA0,  # from pl0d_sp04_tbl$636
    0x1F0060: 0x38DBA0,  # from pl0d_sp04_tbl$636
    0x1F00F0: 0x38DBA0,  # from pl0d_sp04_tbl$636
    0x1F0180: 0x38DBA0,  # from pl0d_sp04_tbl$636
    0x1F0240: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F0260: 0x38DBC0,  # from pl0d_sp05_tbl$675
    0x1F02A0: 0x38DBC0,  # from pl0d_sp05_tbl$675
    0x1F0300: 0x38DBC0,  # from pl0d_sp05_tbl$675
    0x1F0370: 0x38DBC0,  # from pl0d_sp05_tbl$675
    0x1F03E0: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F0420: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F0440: 0x38DBD0,  # from pl0d_sp07_tbl$715
    0x1F04B0: 0x38DBD0,  # from pl0d_sp07_tbl$715
    0x1F0500: 0x38DBD0,  # from pl0d_sp07_tbl$715
    0x1F0630: 0x38DBD0,  # from pl0d_sp07_tbl$715
    0x1F06C0: 0x38DBD0,  # from pl0d_sp07_tbl$715
    0x1F0710: 0x38DBD0,  # from pl0d_sp07_tbl$715
    0x1F07B0: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F07D0: 0x38DC10,  # from pl0d_sp08_tbl$773
    0x1F0850: 0x38DC10,  # from pl0d_sp08_tbl$773
    0x1F08A0: 0x38DC10,  # from pl0d_sp08_tbl$773
    0x1F09E0: 0x38DC10,  # from pl0d_sp08_tbl$773
    0x1F0A30: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F0A50: 0x38DC20,  # from pl0d_sp09_tbl$819
    0x1F0AA0: 0x38DC20,  # from pl0d_sp09_tbl$819
    0x1F0B20: 0x38DC20,  # from pl0d_sp09_tbl$819
    0x1F0B90: 0x38DC20,  # from pl0d_sp09_tbl$819
    0x1F0CA0: 0x38DC20,  # from pl0d_sp09_tbl$819
    0x1F0D30: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F0D50: 0x38DC40,  # from pl0d_sp0a_tbl$874
    0x1F0DA0: 0x38DC40,  # from pl0d_sp0a_tbl$874
    0x1F0DF0: 0x38DC40,  # from pl0d_sp0a_tbl$874
    0x1F0E50: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F0EA0: 0x38DC50,  # from pl0d_sp0b_tbl$895
    0x1F0F00: 0x38DC50,  # from pl0d_sp0b_tbl$895
    0x1F0F70: 0x38DC50,  # from pl0d_sp0b_tbl$895
    0x1F0FD0: 0x38DC50,  # from pl0d_sp0b_tbl$895
    0x1F1160: 0x38DC50,  # from pl0d_sp0b_tbl$895
    0x1F11C0: 0x38DC50,  # from pl0d_sp0b_tbl$895
    0x1F1360: 0x38DC50,  # from pl0d_sp0b_tbl$895
    0x1F13B0: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F1480: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F1550: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F1570: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F15C0: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1670: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F16C0: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F19D0: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1A80: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1B40: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1C00: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1CE0: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1D40: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1DD0: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1E80: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1EF0: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F1F70: 0x38DAE0,  # from pl0d_sp_tbl$494
    0x1F2000: 0x38DCC0,  # from pl0d_nage_tbl$1162
    0x1F2070: 0x38DCC0,  # from pl0d_nage_tbl$1162
    0x1F20E0: 0x38DCC0,  # from pl0d_nage_tbl$1162
    0x1F2120: 0x38DC70,  # from pl0d_sp0e_tbl$1010
    0x1F21E0: 0x38DCD0,  # from pl0e_win_tbl$47
    0x1F2200: 0x38DCD0,  # from pl0e_win_tbl$47
    0x1F2230: 0x38DCD0,  # from pl0e_win_tbl$47
    0x1F22E0: 0x38DCD0,  # from pl0e_win_tbl$47
    0x1F2410: 0x38DCF0,  # from pl0e_appear_tbl$92
    0x1F24B0: 0x38DCF0,  # from pl0e_appear_tbl$92
    0x1F24D0: 0x38DCF0,  # from pl0e_appear_tbl$92
    0x1F28D0: 0x38DD00,  # from pl0e_jatck_tbl$130
    0x1F2960: 0x38DD00,  # from pl0e_jatck_tbl$130
    0x1F2A60: 0x38DD00,  # from pl0e_jatck_tbl$130
    0x1F2B20: 0x38DD00,  # from pl0e_jatck_tbl$130
    0x1F37A0: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F37C0: 0x38DD50,  # from pl0e_sp0_tbl$498
    0x1F3810: 0x38DD50,  # from pl0e_sp0_tbl$498
    0x1F3860: 0x38DD50,  # from pl0e_sp0_tbl$498
    0x1F38B0: 0x38DD50,  # from pl0e_sp0_tbl$498
    0x1F3910: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F3930: 0x38DD70,  # from pl0e_sp09_tbl$527
    0x1F39E0: 0x38DD70,  # from pl0e_sp09_tbl$527
    0x1F3A30: 0x38DD70,  # from pl0e_sp09_tbl$527
    0x1F3A80: 0x38DD70,  # from pl0e_sp09_tbl$527
    0x1F3B50: 0x38DD70,  # from pl0e_sp09_tbl$527
    0x1F3BB0: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F3BD0: 0x38DD88,  # from pl0e_sp0_tbl$573
    0x1F3C20: 0x38DD88,  # from pl0e_sp0_tbl$573
    0x1F3C80: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F3CA0: 0x38DDA0,  # from pl0e_sp020_tbl$590
    0x1F3D60: 0x38DDA0,  # from pl0e_sp020_tbl$590
    0x1F3E30: 0x38DDA0,  # from pl0e_sp020_tbl$590
    0x1F3E80: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F3EA0: 0x38DDB0,  # from pl0e_sp03_tbl$624
    0x1F3F50: 0x38DDB0,  # from pl0e_sp03_tbl$624
    0x1F3FE0: 0x38DDB0,  # from pl0e_sp03_tbl$624
    0x1F4040: 0x38DDB0,  # from pl0e_sp03_tbl$624
    0x1F40E0: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F4150: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F4190: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F41E0: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F4200: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F42A0: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F42E0: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F4320: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F4380: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F4410: 0x38DF70,  # from pl0e_jnage_tbl$1309
    0x1F4490: 0x38DF70,  # from pl0e_jnage_tbl$1309
    0x1F4520: 0x38DF70,  # from pl0e_jnage_tbl$1309
    0x1F4580: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F4650: 0x38DE00,  # from pl0e_sp040_tbl$682
    0x1F4710: 0x38DF70,  # from pl0e_jnage_tbl$1309
    0x1F4760: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F4780: 0x38DE40,  # from pl0e_sp050_tbl$777
    0x1F4820: 0x38DE40,  # from pl0e_sp050_tbl$777
    0x1F48D0: 0x38DE40,  # from pl0e_sp050_tbl$777
    0x1F4930: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F4950: 0x38DE50,  # from pl0e_sp060_tbl$816
    0x1F49D0: 0x38DE50,  # from pl0e_sp060_tbl$816
    0x1F4A60: 0x38DE50,  # from pl0e_sp060_tbl$816
    0x1F4AB0: 0x38DE50,  # from pl0e_sp060_tbl$816
    0x1F4CF0: 0x38DE50,  # from pl0e_sp060_tbl$816
    0x1F4D70: 0x38DE50,  # from pl0e_sp060_tbl$816
    0x1F4E90: 0x38DE50,  # from pl0e_sp060_tbl$816
    0x1F4EE0: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F4F00: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F4F70: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F4FD0: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F5020: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F50E0: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F5190: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F51C0: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F5250: 0x38DE70,  # from pl0e_sp070_tbl$897
    0x1F5390: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F54B0: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F5510: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F5530: 0x38DEA0,  # from pl0e_sp0a0_tbl$1005
    0x1F5590: 0x38DEA0,  # from pl0e_sp0a0_tbl$1005
    0x1F55E0: 0x38DEA0,  # from pl0e_sp0a0_tbl$1005
    0x1F5650: 0x38DEA0,  # from pl0e_sp0a0_tbl$1005
    0x1F56C0: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F56E0: 0x38DEB0,  # from pl0e_sp0c0_tbl$1033
    0x1F5800: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F5820: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F5910: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F5970: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F59C0: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F5A30: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F5A80: 0x38DEE0,  # from pl0e_sp03_tbl$1056
    0x1F5B10: 0x38DD10,  # from pl0e_sp_tbl$483
    0x1F5B30: 0x38DF00,  # from pl0e_sp0e_tbl$1107
    0x1F5BC0: 0x38DF00,  # from pl0e_sp0e_tbl$1107
    0x1F5C50: 0x38DF00,  # from pl0e_sp0e_tbl$1107
    0x1F5CB0: 0x38DF00,  # from pl0e_sp0e_tbl$1107
    0x1F5D50: 0x38DF00,  # from pl0e_sp0e_tbl$1107
    0x1F5DC0: 0x38DF00,  # from pl0e_sp0e_tbl$1107
    0x1F5EA0: 0x38DF20,  # from rate_run_tbl$1171
    0x1F5F30: 0x38DF20,  # from rate_run_tbl$1171
    0x1F6140: 0x38DF20,  # from rate_run_tbl$1171
    0x1F62E0: 0x38DF20,  # from rate_run_tbl$1171
    0x1F6440: 0x38DF20,  # from rate_run_tbl$1171
    0x1F6450: 0x38DF20,  # from rate_run_tbl$1171
    0x1F66E0: 0x38DF40,  # from pl0e_nage_tbl$1307
    0x1F6700: 0x38DF40,  # from pl0e_nage_tbl$1307
    0x1F6780: 0x38DF40,  # from pl0e_nage_tbl$1307
    0x1F67D0: 0x38DF50,  # from pl0e_nage_tbl1$1308
    0x1F67F0: 0x38DF50,  # from pl0e_nage_tbl1$1308
    0x1F68D0: 0x38DF50,  # from pl0e_nage_tbl1$1308
    0x1F69C0: 0x38DF50,  # from pl0e_nage_tbl1$1308
    0x1F6A00: 0x38DF50,  # from pl0e_nage_tbl1$1308
    0x1F6A50: 0x38DF70,  # from pl0e_jnage_tbl$1309
    0x1F6AE0: 0x38DF70,  # from pl0e_jnage_tbl$1309
    0x1F6BA0: 0x38DF70,  # from pl0e_jnage_tbl$1309
    0x1F6C90: 0x38DF90,  # from pl0f_win_tbl$42
    0x1F6CB0: 0x38DF90,  # from pl0f_win_tbl$42
    0x1F6CE0: 0x38DF90,  # from pl0f_win_tbl$42
    0x1F6D60: 0x38DF90,  # from pl0f_win_tbl$42
    0x1F6D90: 0x38DFB0,  # from pl0f_appear_tbl$68
    0x1F6DE0: 0x38DFB0,  # from pl0f_appear_tbl$68
    0x1F6EA0: 0x38DFB0,  # from pl0f_appear_tbl$68
    0x1F6EF0: 0x38DFB0,  # from pl0f_appear_tbl$68
    0x1F7060: 0x38DFC0,  # from pl0f_np_tbl$104
    0x1F7150: 0x38DFC0,  # from pl0f_np_tbl$104
    0x1F71B0: 0x38DFC0,  # from pl0f_np_tbl$104
    0x1F7270: 0x38DFD0,  # from pl0f_nk_tbl$105
    0x1F7380: 0x38DFD0,  # from pl0f_nk_tbl$105
    0x1F8470: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F8490: 0x38E030,  # from pl0f_sp00_tbl$507
    0x1F8550: 0x38E030,  # from pl0f_sp00_tbl$507
    0x1F85A0: 0x38E030,  # from pl0f_sp00_tbl$507
    0x1F85F0: 0x38E030,  # from pl0f_sp00_tbl$507
    0x1F8680: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F86A0: 0x38E048,  # from pl0f_sp01_tbl$538
    0x1F8710: 0x38E048,  # from pl0f_sp01_tbl$538
    0x1F8790: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F87B0: 0x38E060,  # from pl0f_sp02_tbl$563
    0x1F8890: 0x38E060,  # from pl0f_sp02_tbl$563
    0x1F8900: 0x38E060,  # from pl0f_sp02_tbl$563
    0x1F8980: 0x38E060,  # from pl0f_sp02_tbl$563
    0x1F8A10: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F8A30: 0x38E080,  # from pl0f_sp03_tbl$598
    0x1F8B50: 0x38E080,  # from pl0f_sp03_tbl$598
    0x1F8BF0: 0x38E080,  # from pl0f_sp03_tbl$598
    0x1F8C70: 0x38E080,  # from pl0f_sp03_tbl$598
    0x1F8D20: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F8D40: 0x38E0A0,  # from pl0f_sp04_tbl$655
    0x1F8D80: 0x38E0A0,  # from pl0f_sp04_tbl$655
    0x1F8DD0: 0x38E0A0,  # from pl0f_sp04_tbl$655
    0x1F8E20: 0x38E0A0,  # from pl0f_sp04_tbl$655
    0x1F8EA0: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F8EC0: 0x38E0B0,  # from pl0f_sp05_tbl$688
    0x1F8F20: 0x38E0B0,  # from pl0f_sp05_tbl$688
    0x1F8F70: 0x38E0B0,  # from pl0f_sp05_tbl$688
    0x1F8FC0: 0x38E0B0,  # from pl0f_sp05_tbl$688
    0x1F9060: 0x38E0B0,  # from pl0f_sp05_tbl$688
    0x1F90E0: 0x38E0B0,  # from pl0f_sp05_tbl$688
    0x1F9150: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F9220: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F9270: 0x38E0D0,  # from pl0f_sp07_tbl$752
    0x1F92D0: 0x38E0D0,  # from pl0f_sp07_tbl$752
    0x1F9340: 0x38E0D0,  # from pl0f_sp07_tbl$752
    0x1F93A0: 0x38E0D0,  # from pl0f_sp07_tbl$752
    0x1F9530: 0x38E0D0,  # from pl0f_sp07_tbl$752
    0x1F9590: 0x38E0D0,  # from pl0f_sp07_tbl$752
    0x1F9720: 0x38E0D0,  # from pl0f_sp07_tbl$752
    0x1F9770: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F97B0: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F97D0: 0x38E0F0,  # from pl0f_sp0a_tbl$837
    0x1F9820: 0x38E0F0,  # from pl0f_sp0a_tbl$837
    0x1F9880: 0x38E0F0,  # from pl0f_sp0a_tbl$837
    0x1F9900: 0x38E0F0,  # from pl0f_sp0a_tbl$837
    0x1F9990: 0x38E0F0,  # from pl0f_sp0a_tbl$837
    0x1F9A20: 0x38E0F0,  # from pl0f_sp0a_tbl$837
    0x1F9A70: 0x38E0F0,  # from pl0f_sp0a_tbl$837
    0x1F9AE0: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F9B00: 0x38E120,  # from pl0f_sp0b_tbl$889
    0x1F9B70: 0x38E120,  # from pl0f_sp0b_tbl$889
    0x1F9BC0: 0x38E120,  # from pl0f_sp0b_tbl$889
    0x1F9CF0: 0x38E120,  # from pl0f_sp0b_tbl$889
    0x1F9D80: 0x38E120,  # from pl0f_sp0b_tbl$889
    0x1F9DD0: 0x38E120,  # from pl0f_sp0b_tbl$889
    0x1F9E60: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1F9E80: 0x38E160,  # from pl0f_sp0c_tbl$947
    0x1F9F00: 0x38E160,  # from pl0f_sp0c_tbl$947
    0x1F9F50: 0x38E160,  # from pl0f_sp0c_tbl$947
    0x1FA090: 0x38E160,  # from pl0f_sp0c_tbl$947
    0x1FA0E0: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1FA120: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1FA140: 0x38E170,  # from pl0f_sp0e_tbl$1002
    0x1FA190: 0x38E170,  # from pl0f_sp0e_tbl$1002
    0x1FA1E0: 0x38E170,  # from pl0f_sp0e_tbl$1002
    0x1FA230: 0x38E170,  # from pl0f_sp0e_tbl$1002
    0x1FA2A0: 0x38DFE0,  # from pl0f_sp_tbl$502
    0x1FA2C0: 0x38E180,  # from pl0f_sp0f_tbl$1035
    0x1FA3A0: 0x38E180,  # from pl0f_sp0f_tbl$1035
    0x1FA410: 0x38E180,  # from pl0f_sp0f_tbl$1035
    0x1FA460: 0x38E180,  # from pl0f_sp0f_tbl$1035
    0x1FA4B0: 0x38E180,  # from pl0f_sp0f_tbl$1035
    0x1FA5A0: 0x38E198,  # from pl0f_nage_tbl$1090
    0x1FA610: 0x38E198,  # from pl0f_nage_tbl$1090
    0x1FA680: 0x38E198,  # from pl0f_nage_tbl$1090
    0x1FA6F0: 0x38E1B0,  # from pl10_win_tbl$42
    0x1FA710: 0x38E1B0,  # from pl10_win_tbl$42
    0x1FA740: 0x38E1B0,  # from pl10_win_tbl$42
    0x1FA7D0: 0x38E1B0,  # from pl10_win_tbl$42
    0x1FA960: 0x38E1D0,  # from vs00_appear_tbl$71
    0x1FA9B0: 0x38E1D0,  # from vs00_appear_tbl$71
    0x1FAA20: 0x38E1D0,  # from vs00_appear_tbl$71
    0x1FAA80: 0x38E1D0,  # from vs00_appear_tbl$71
    0x1FAAE0: 0x38E1E0,  # from vs11_appear_tbl$72
    0x1FAB30: 0x38E1E0,  # from vs11_appear_tbl$72
    0x1FAB90: 0x38E1E0,  # from vs11_appear_tbl$72
    0x1FABC0: 0x38E1E0,  # from vs11_appear_tbl$72
    0x1FAC00: 0x38E1E0,  # from vs11_appear_tbl$72
    0x1FBB90: 0x38E200,  # from pl10_sp_tbl$457
    0x1FBBB0: 0x38E230,  # from pl10_sp0_tbl$462
    0x1FBC40: 0x38E230,  # from pl10_sp0_tbl$462
    0x1FBC70: 0x38E230,  # from pl10_sp0_tbl$462
    0x1FBCC0: 0x38E200,  # from pl10_sp_tbl$457
    0x1FBCE0: 0x38E240,  # from pl10_sp1_tbl$487
    0x1FBDC0: 0x38E240,  # from pl10_sp1_tbl$487
    0x1FBE90: 0x38E240,  # from pl10_sp1_tbl$487
    0x1FBEE0: 0x38E240,  # from pl10_sp1_tbl$487
    0x1FBF70: 0x38E200,  # from pl10_sp_tbl$457
    0x1FBF90: 0x38E260,  # from pl10_sp2_tbl$528
    0x1FC000: 0x38E260,  # from pl10_sp2_tbl$528
    0x1FC0D0: 0x38E260,  # from pl10_sp2_tbl$528
    0x1FC170: 0x38E260,  # from pl10_sp2_tbl$528
    0x1FC1B0: 0x38E200,  # from pl10_sp_tbl$457
    0x1FC1D0: 0x38E270,  # from pl10_sp3_tbl$561
    0x1FC250: 0x38E270,  # from pl10_sp3_tbl$561
    0x1FC390: 0x38E270,  # from pl10_sp3_tbl$561
    0x1FC510: 0x38E270,  # from pl10_sp3_tbl$561
    0x1FC670: 0x38E270,  # from pl10_sp3_tbl$561
    0x1FC6B0: 0x38E270,  # from pl10_sp3_tbl$561
    0x1FC730: 0x38E270,  # from pl10_sp3_tbl$561
    0x1FC7D0: 0x38E200,  # from pl10_sp_tbl$457
    0x1FC820: 0x38E290,  # from pl10_sp4_tbl$664
    0x1FC8A0: 0x38E290,  # from pl10_sp4_tbl$664
    0x1FC8F0: 0x38E290,  # from pl10_sp4_tbl$664
    0x1FC9C0: 0x38E290,  # from pl10_sp4_tbl$664
    0x1FCA70: 0x38E290,  # from pl10_sp4_tbl$664
    0x1FCAC0: 0x38E290,  # from pl10_sp4_tbl$664
    0x1FCB30: 0x38E290,  # from pl10_sp4_tbl$664
    0x1FCBD0: 0x38E200,  # from pl10_sp_tbl$457
    0x1FCBF0: 0x38E2B0,  # from pl10_sp5_tbl$735
    0x1FCC80: 0x38E2B0,  # from pl10_sp5_tbl$735
    0x1FCCE0: 0x38E2B0,  # from pl10_sp5_tbl$735
    0x1FCD60: 0x38E2B0,  # from pl10_sp5_tbl$735
    0x1FCDF0: 0x38E2B0,  # from pl10_sp5_tbl$735
    0x1FCEA0: 0x38E2B0,  # from pl10_sp5_tbl$735
    0x1FCF20: 0x38E200,  # from pl10_sp_tbl$457
    0x1FCF40: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FCF90: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FCFF0: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD080: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD090: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD110: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD190: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD340: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD3F0: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD4B0: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD500: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD590: 0x38E2D0,  # from pl10_sp6_tbl$793
    0x1FD5E0: 0x38E200,  # from pl10_sp_tbl$457
    0x1FD600: 0x38E308,  # from pl10_sp7_tbl$906
    0x1FD650: 0x38E308,  # from pl10_sp7_tbl$906
    0x1FD6B0: 0x38E200,  # from pl10_sp_tbl$457
    0x1FD6D0: 0x38E320,  # from pl10_sp8_tbl$921
    0x1FD7B0: 0x38E320,  # from pl10_sp8_tbl$921
    0x1FD860: 0x38E320,  # from pl10_sp8_tbl$921
    0x1FD980: 0x38E320,  # from pl10_sp8_tbl$921
    0x1FDA70: 0x38E320,  # from pl10_sp8_tbl$921
    0x1FDAC0: 0x38E320,  # from pl10_sp8_tbl$921
    0x1FDB40: 0x38E320,  # from pl10_sp8_tbl$921
    0x1FDB80: 0x38E200,  # from pl10_sp_tbl$457
    0x1FDC00: 0x38E340,  # from pl10_sp9_tbl$997
    0x1FDCB0: 0x38E340,  # from pl10_sp9_tbl$997
    0x1FDDA0: 0x38E340,  # from pl10_sp9_tbl$997
    0x1FDE80: 0x38E340,  # from pl10_sp9_tbl$997
    0x1FDF30: 0x38E340,  # from pl10_sp9_tbl$997
    0x1FDFB0: 0x38E200,  # from pl10_sp_tbl$457
    0x1FDFD0: 0x38E360,  # from pl10_spa_tbl$1062
    0x1FE050: 0x38E360,  # from pl10_spa_tbl$1062
    0x1FE120: 0x38E360,  # from pl10_spa_tbl$1062
    0x1FE170: 0x38E360,  # from pl10_spa_tbl$1062
    0x1FE200: 0x38E200,  # from pl10_sp_tbl$457
    0x1FE220: 0x38E380,  # from pl10_spb_tbl$1099
    0x1FE2A0: 0x38E380,  # from pl10_spb_tbl$1099
    0x1FE380: 0x38E380,  # from pl10_spb_tbl$1099
    0x1FE490: 0x38E380,  # from pl10_spb_tbl$1099
    0x1FE510: 0x38E380,  # from pl10_spb_tbl$1099
    0x1FE560: 0x38E380,  # from pl10_spb_tbl$1099
    0x1FE670: 0x38E3A0,  # from pl10_nage_tbl$1171
    0x1FE6E0: 0x38E3A0,  # from pl10_nage_tbl$1171
    0x1FE7E0: 0x38E3A0,  # from pl10_nage_tbl$1171
    0x1FE920: 0x38E3B0,  # from pl11_win_tbl$42
    0x1FE950: 0x38E3B0,  # from pl11_win_tbl$42
    0x1FE980: 0x38E3B0,  # from pl11_win_tbl$42
    0x1FE9A0: 0x38E3C0,  # from pl11_win2_tbl$57
    0x1FEA60: 0x38E3C0,  # from pl11_win2_tbl$57
    0x1FEAE0: 0x38E3C0,  # from pl11_win2_tbl$57
    0x1FEB60: 0x38E3C0,  # from pl11_win2_tbl$57
    0x1FEB90: 0x38E3B0,  # from pl11_win_tbl$42
    0x1FEC50: 0x38E3D0,  # from pl11_appear_tbl$99
    0x1FECA0: 0x38E3D0,  # from pl11_appear_tbl$99
    0x1FED40: 0x38E3D0,  # from pl11_appear_tbl$99
    0x1FED90: 0x38E3D0,  # from pl11_appear_tbl$99
    0x1FEDF0: 0x38E3E0,  # from vs10_appear_tbl$100
    0x1FEE10: 0x38E3E0,  # from vs10_appear_tbl$100
    0x1FEE50: 0x38E3E0,  # from vs10_appear_tbl$100
    0x1FEEE0: 0x38E3E0,  # from vs10_appear_tbl$100
    0x1FEF40: 0x38E3E0,  # from vs10_appear_tbl$100
    0x1FEFA0: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF050: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF0A0: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF100: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF160: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF1C0: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF290: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF340: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF3A0: 0x38E400,  # from vs0a_appear_tbl$101
    0x1FF4B0: 0x38E428,  # from pl11_np_tbl$244
    0x1FF570: 0x38E428,  # from pl11_np_tbl$244
    0x200120: 0x38E440,  # from pl11_sp_tbl$504
    0x200140: 0x38E470,  # from pl11_sp0_tbl$509
    0x200210: 0x38E470,  # from pl11_sp0_tbl$509
    0x2002D0: 0x38E470,  # from pl11_sp0_tbl$509
    0x200320: 0x38E470,  # from pl11_sp0_tbl$509
    0x2003B0: 0x38E440,  # from pl11_sp_tbl$504
    0x2003D0: 0x38E488,  # from pl11_sp1_tbl$549
    0x200420: 0x38E488,  # from pl11_sp1_tbl$549
    0x200480: 0x38E440,  # from pl11_sp_tbl$504
    0x2004A0: 0x38E4A0,  # from pl11_sp2_tbl$564
    0x2004F0: 0x38E4A0,  # from pl11_sp2_tbl$564
    0x200570: 0x38E4A0,  # from pl11_sp2_tbl$564
    0x2005C0: 0x38E440,  # from pl11_sp_tbl$504
    0x200610: 0x38E4B0,  # from pl11_sp3_tbl$588
    0x200630: 0x38E4B0,  # from pl11_sp3_tbl$588
    0x2006D0: 0x38E4B0,  # from pl11_sp3_tbl$588
    0x200740: 0x38E4B0,  # from pl11_sp3_tbl$588
    0x200780: 0x38E440,  # from pl11_sp_tbl$504
    0x2007A0: 0x38E4D0,  # from pl11_sp4_tbl$621
    0x200820: 0x38E4D0,  # from pl11_sp4_tbl$621
    0x200840: 0x38E4E0,  # from pl11_sp41_tbl$632
    0x200890: 0x38E4E0,  # from pl11_sp41_tbl$632
    0x2008F0: 0x38E4E0,  # from pl11_sp41_tbl$632
    0x2009B0: 0x38E4D0,  # from pl11_sp4_tbl$621
    0x2009D0: 0x38E4F0,  # from pl11_sp42_tbl$666
    0x200A20: 0x38E4F0,  # from pl11_sp42_tbl$666
    0x200A80: 0x38E4F0,  # from pl11_sp42_tbl$666
    0x200B40: 0x38E4D0,  # from pl11_sp4_tbl$621
    0x200B60: 0x38E500,  # from pl11_sp43_tbl$700
    0x200BA0: 0x38E500,  # from pl11_sp43_tbl$700
    0x200C20: 0x38E500,  # from pl11_sp43_tbl$700
    0x200D90: 0x38E440,  # from pl11_sp_tbl$504
    0x200DE0: 0x38E510,  # from pl11_sp5_tbl$738
    0x200E60: 0x38E510,  # from pl11_sp5_tbl$738
    0x200E80: 0x38E510,  # from pl11_sp5_tbl$738
    0x200F40: 0x38E510,  # from pl11_sp5_tbl$738
    0x200FE0: 0x38E510,  # from pl11_sp5_tbl$738
    0x201060: 0x38E510,  # from pl11_sp5_tbl$738
    0x2010F0: 0x38E440,  # from pl11_sp_tbl$504
    0x201140: 0x38E530,  # from pl11_sp6_tbl$802
    0x201190: 0x38E530,  # from pl11_sp6_tbl$802
    0x201210: 0x38E530,  # from pl11_sp6_tbl$802
    0x201280: 0x38E530,  # from pl11_sp6_tbl$802
    0x2013A0: 0x38E530,  # from pl11_sp6_tbl$802
    0x201450: 0x38E530,  # from pl11_sp6_tbl$802
    0x201680: 0x38E530,  # from pl11_sp6_tbl$802
    0x2016E0: 0x38E530,  # from pl11_sp6_tbl$802
    0x201890: 0x38E440,  # from pl11_sp_tbl$504
    0x2018B0: 0x38E560,  # from pl11_sp7_tbl$918
    0x201950: 0x38E560,  # from pl11_sp7_tbl$918
    0x2019C0: 0x38E560,  # from pl11_sp7_tbl$918
    0x201A40: 0x38E560,  # from pl11_sp7_tbl$918
    0x201AB0: 0x38E560,  # from pl11_sp7_tbl$918
    0x201B30: 0x38E440,  # from pl11_sp_tbl$504
    0x201B50: 0x38E580,  # from pl11_sp8_tbl$965
    0x201BC0: 0x38E580,  # from pl11_sp8_tbl$965
    0x201C80: 0x38E580,  # from pl11_sp8_tbl$965
    0x201CD0: 0x38E580,  # from pl11_sp8_tbl$965
    0x201DD0: 0x38E598,  # from pl11_nage_tbl$1005
    0x201E60: 0x38E598,  # from pl11_nage_tbl$1005
    0x201F40: 0x38E5B0,  # from pl12_win_tbl$42
    0x201F60: 0x38E5B0,  # from pl12_win_tbl$42
    0x201F90: 0x38E5B0,  # from pl12_win_tbl$42
    0x202000: 0x38E5B0,  # from pl12_win_tbl$42
    0x202370: 0x38E5D0,  # from vs17_appear_tbl$74
    0x202390: 0x38E5D0,  # from vs17_appear_tbl$74
    0x2023F0: 0x38E5D0,  # from vs17_appear_tbl$74
    0x202450: 0x38E5D0,  # from vs17_appear_tbl$74
    0x202620: 0x38E5E0,  # from pl12_np_tbl$168
    0x2026B0: 0x38E5E0,  # from pl12_np_tbl$168
    0x2027F0: 0x38E5F0,  # from pl12_sp_tbl$170
    0x2028A0: 0x38E5F0,  # from pl12_sp_tbl$170
    0x2031A0: 0x38E600,  # from pl12_sp_tbl$421
    0x2031C0: 0x38E628,  # from pl12_sp0_tbl$426
    0x203210: 0x38E628,  # from pl12_sp0_tbl$426
    0x203260: 0x38E600,  # from pl12_sp_tbl$421
    0x203280: 0x38E640,  # from pl12_sp1_tbl$441
    0x203340: 0x38E640,  # from pl12_sp1_tbl$441
    0x203390: 0x38E640,  # from pl12_sp1_tbl$441
    0x203400: 0x38E600,  # from pl12_sp_tbl$421
    0x203420: 0x38E650,  # from pl12_sp2_tbl$466
    0x2034E0: 0x38E650,  # from pl12_sp2_tbl$466
    0x203580: 0x38E650,  # from pl12_sp2_tbl$466
    0x203620: 0x38E650,  # from pl12_sp2_tbl$466
    0x203690: 0x38E600,  # from pl12_sp_tbl$421
    0x2036B0: 0x38E670,  # from pl12_sp3_tbl$509
    0x203770: 0x38E670,  # from pl12_sp3_tbl$509
    0x2037C0: 0x38E670,  # from pl12_sp3_tbl$509
    0x203830: 0x38E600,  # from pl12_sp_tbl$421
    0x2038A0: 0x38E600,  # from pl12_sp_tbl$421
    0x2038C0: 0x38E680,  # from pl12_sp5_tbl$543
    0x203910: 0x38E680,  # from pl12_sp5_tbl$543
    0x203970: 0x38E680,  # from pl12_sp5_tbl$543
    0x2039C0: 0x38E680,  # from pl12_sp5_tbl$543
    0x203A80: 0x38E600,  # from pl12_sp_tbl$421
    0x203AA0: 0x38E6A0,  # from pl12_sp6_tbl$575
    0x203B70: 0x38E6A0,  # from pl12_sp6_tbl$575
    0x203BD0: 0x38E6A0,  # from pl12_sp6_tbl$575
    0x203C20: 0x38E6A0,  # from pl12_sp6_tbl$575
    0x203C70: 0x38E6A0,  # from pl12_sp6_tbl$575
    0x203D50: 0x38E6A0,  # from pl12_sp6_tbl$575
    0x203DF0: 0x38E6A0,  # from pl12_sp6_tbl$575
    0x203E40: 0x38E600,  # from pl12_sp_tbl$421
    0x203E60: 0x38E6C0,  # from pl12_sp7_tbl$631
    0x203EB0: 0x38E6C0,  # from pl12_sp7_tbl$631
    0x203F80: 0x38E6C0,  # from pl12_sp7_tbl$631
    0x203FF0: 0x38E6C0,  # from pl12_sp7_tbl$631
    0x204070: 0x38E6C0,  # from pl12_sp7_tbl$631
    0x204100: 0x38E600,  # from pl12_sp_tbl$421
    0x204120: 0x38E6D8,  # from pl12_sp8_tbl$670
    0x204180: 0x38E6D8,  # from pl12_sp8_tbl$670
    0x2041D0: 0x38E600,  # from pl12_sp_tbl$421
    0x2041F0: 0x38E6F0,  # from pl12_sp9_tbl$688
    0x204250: 0x38E6F0,  # from pl12_sp9_tbl$688
    0x2042E0: 0x38E6F0,  # from pl12_sp9_tbl$688
    0x204380: 0x38E6F0,  # from pl12_sp9_tbl$688
    0x204470: 0x38E708,  # from pl12_nage_tbl$731
    0x2044E0: 0x38E708,  # from pl12_nage_tbl$731
    0x204560: 0x38E708,  # from pl12_nage_tbl$731
    0x2046B0: 0x38E720,  # from pl13_win_tbl$42
    0x2046D0: 0x38E720,  # from pl13_win_tbl$42
    0x204700: 0x38E720,  # from pl13_win_tbl$42
    0x204730: 0x38E720,  # from pl13_win_tbl$42
    0x2048B0: 0x38E740,  # from vs00_appear_tbl$67
    0x2048F0: 0x38E740,  # from vs00_appear_tbl$67
    0x204950: 0x38E740,  # from vs00_appear_tbl$67
    0x2049E0: 0x38E740,  # from vs00_appear_tbl$67
    0x204AA0: 0x38E740,  # from vs00_appear_tbl$67
    0x205880: 0x38E760,  # from pl13_sp_tbl$396
    0x2058A0: 0x38E790,  # from pl13_sp0_tbl$405
    0x2058F0: 0x38E790,  # from pl13_sp0_tbl$405
    0x205950: 0x38E790,  # from pl13_sp0_tbl$405
    0x2059E0: 0x38E790,  # from pl13_sp0_tbl$405
    0x205A20: 0x38E760,  # from pl13_sp_tbl$396
    0x205A40: 0x38E7A0,  # from pl13_sp1_tbl$433
    0x205AB0: 0x38E7A0,  # from pl13_sp1_tbl$433
    0x205B00: 0x38E7A0,  # from pl13_sp1_tbl$433
    0x205B50: 0x38E7A0,  # from pl13_sp1_tbl$433
    0x205BB0: 0x38E7A0,  # from pl13_sp1_tbl$433
    0x205C50: 0x38E760,  # from pl13_sp_tbl$396
    0x205CA0: 0x38E7C0,  # from pl13_sp2_tbl$470
    0x205CF0: 0x38E7C0,  # from pl13_sp2_tbl$470
    0x205DA0: 0x38E7C0,  # from pl13_sp2_tbl$470
    0x205DF0: 0x38E7C0,  # from pl13_sp2_tbl$470
    0x205E60: 0x38E760,  # from pl13_sp_tbl$396
    0x205E80: 0x38E7E0,  # from pl13_sp3_tbl$505
    0x205F50: 0x38E7E0,  # from pl13_sp3_tbl$505
    0x205FC0: 0x38E7E0,  # from pl13_sp3_tbl$505
    0x206020: 0x38E7E0,  # from pl13_sp3_tbl$505
    0x2060B0: 0x38E760,  # from pl13_sp_tbl$396
    0x2060D0: 0x38E800,  # from pl13_sp4_tbl$536
    0x2061C0: 0x38E800,  # from pl13_sp4_tbl$536
    0x206230: 0x38E800,  # from pl13_sp4_tbl$536
    0x206320: 0x38E800,  # from pl13_sp4_tbl$536
    0x206350: 0x38E800,  # from pl13_sp4_tbl$536
    0x206400: 0x38E800,  # from pl13_sp4_tbl$536
    0x206440: 0x38E760,  # from pl13_sp_tbl$396
    0x206460: 0x38E820,  # from pl13_sp5_tbl$587
    0x206550: 0x38E820,  # from pl13_sp5_tbl$587
    0x2065C0: 0x38E820,  # from pl13_sp5_tbl$587
    0x206650: 0x38E820,  # from pl13_sp5_tbl$587
    0x206690: 0x38E760,  # from pl13_sp_tbl$396
    0x206770: 0x38E760,  # from pl13_sp_tbl$396
    0x2067C0: 0x38E830,  # from pl13_sp7_jp$643
    0x206800: 0x38E830,  # from pl13_sp7_jp$643
    0x206860: 0x38E830,  # from pl13_sp7_jp$643
    0x2068B0: 0x38E830,  # from pl13_sp7_jp$643
    0x2069D0: 0x38E830,  # from pl13_sp7_jp$643
    0x206B30: 0x38E830,  # from pl13_sp7_jp$643
    0x206B90: 0x38E830,  # from pl13_sp7_jp$643
    0x206C10: 0x38E830,  # from pl13_sp7_jp$643
    0x206CA0: 0x38E830,  # from pl13_sp7_jp$643
    0x206D00: 0x38E830,  # from pl13_sp7_jp$643
    0x206DB0: 0x38E830,  # from pl13_sp7_jp$643
    0x206E80: 0x38E830,  # from pl13_sp7_jp$643
    0x206F10: 0x38E830,  # from pl13_sp7_jp$643
    0x206FA0: 0x38E760,  # from pl13_sp_tbl$396
    0x206FC0: 0x38E890,  # from pl13_sp8_jp$753
    0x207010: 0x38E890,  # from pl13_sp8_jp$753
    0x207070: 0x38E890,  # from pl13_sp8_jp$753
    0x2070C0: 0x38E890,  # from pl13_sp8_jp$753
    0x207180: 0x38E890,  # from pl13_sp8_jp$753
    0x2071C0: 0x38E760,  # from pl13_sp_tbl$396
    0x2071E0: 0x38E8B0,  # from pl13_sp9_jp$798
    0x207230: 0x38E8B0,  # from pl13_sp9_jp$798
    0x2072F0: 0x38E8B0,  # from pl13_sp9_jp$798
    0x2073C0: 0x38E8B0,  # from pl13_sp9_jp$798
    0x207430: 0x38E8B0,  # from pl13_sp9_jp$798
    0x207490: 0x38E8B0,  # from pl13_sp9_jp$798
    0x207520: 0x38E8B0,  # from pl13_sp9_jp$798
    0x2075D0: 0x38E760,  # from pl13_sp_tbl$396
    0x2075F0: 0x38E8D0,  # from pl13_spa_tbl$863
    0x207600: 0x38E8D0,  # from pl13_spa_tbl$863
    0x207610: 0x38E8D0,  # from pl13_spa_tbl$863
    0x207620: 0x38E760,  # from pl13_sp_tbl$396
    0x207640: 0x38E8E0,  # from pl13_spb_tbl$880
    0x207680: 0x38E8E0,  # from pl13_spb_tbl$880
    0x2076F0: 0x38E8E0,  # from pl13_spb_tbl$880
    0x207750: 0x38E8E0,  # from pl13_spb_tbl$880
    0x207830: 0x38E8F8,  # from pl13_nage_tbl$911
    0x2078A0: 0x38E8F8,  # from pl13_nage_tbl$911
    0x207920: 0x38E8F8,  # from pl13_nage_tbl$911
    0x2079A0: 0x38E910,  # from pl14_win_tbl$42
    0x2079C0: 0x38E910,  # from pl14_win_tbl$42
    0x2079F0: 0x38E910,  # from pl14_win_tbl$42
    0x207A20: 0x38E910,  # from pl14_win_tbl$42
    0x207E20: 0x38E930,  # from pl14_nk_tbl$120
    0x207EF0: 0x38E930,  # from pl14_nk_tbl$120
    0x207FD0: 0x38E940,  # from pl14_sk_tbl$122
    0x208080: 0x38E940,  # from pl14_sk_tbl$122
    0x208B40: 0x38E950,  # from pl14_sp_tbl$395
    0x208B60: 0x38E980,  # from pl14_sp0_tbl$400
    0x208BB0: 0x38E980,  # from pl14_sp0_tbl$400
    0x208C00: 0x38E950,  # from pl14_sp_tbl$395
    0x208C70: 0x38E950,  # from pl14_sp_tbl$395
    0x208D90: 0x38E950,  # from pl14_sp_tbl$395
    0x208DB0: 0x38E990,  # from pl14_sp3_tbl$448
    0x208E00: 0x38E990,  # from pl14_sp3_tbl$448
    0x208E60: 0x38E990,  # from pl14_sp3_tbl$448
    0x208EB0: 0x38E990,  # from pl14_sp3_tbl$448
    0x208F70: 0x38E950,  # from pl14_sp_tbl$395
    0x208F90: 0x38E9B0,  # from pl14_sp4_tbl$486
    0x209050: 0x38E9B0,  # from pl14_sp4_tbl$486
    0x209110: 0x38E9B0,  # from pl14_sp4_tbl$486
    0x209190: 0x38E950,  # from pl14_sp_tbl$395
    0x2091B0: 0x38E9C0,  # from pl14_sp5_tbl$519
    0x209270: 0x38E9C0,  # from pl14_sp5_tbl$519
    0x2092F0: 0x38E9C0,  # from pl14_sp5_tbl$519
    0x209340: 0x38E9C0,  # from pl14_sp5_tbl$519
    0x209400: 0x38E9C0,  # from pl14_sp5_tbl$519
    0x209520: 0x38E950,  # from pl14_sp_tbl$395
    0x209540: 0x38E9E0,  # from pl14_sp6_tbl$580
    0x209600: 0x38E9E0,  # from pl14_sp6_tbl$580
    0x209650: 0x38E9E0,  # from pl14_sp6_tbl$580
    0x2096C0: 0x38E9E0,  # from pl14_sp6_tbl$580
    0x209720: 0x38E950,  # from pl14_sp_tbl$395
    0x209740: 0x38E9F0,  # from pl14_sp7_tbl$615
    0x2097E0: 0x38E9F0,  # from pl14_sp7_tbl$615
    0x209880: 0x38E950,  # from pl14_sp_tbl$395
    0x2098A0: 0x38EA00,  # from pl14_sp8_tbl$637
    0x2099D0: 0x38EA00,  # from pl14_sp8_tbl$637
    0x209B50: 0x38EA00,  # from pl14_sp8_tbl$637
    0x209C20: 0x38EA00,  # from pl14_sp8_tbl$637
    0x209D60: 0x38E950,  # from pl14_sp_tbl$395
    0x209D80: 0x38EA20,  # from pl14_sp9_tbl$711
    0x209DF0: 0x38EA20,  # from pl14_sp9_tbl$711
    0x209E50: 0x38EA20,  # from pl14_sp9_tbl$711
    0x209EA0: 0x38EA20,  # from pl14_sp9_tbl$711
    0x209EF0: 0x38EA20,  # from pl14_sp9_tbl$711
    0x209FB0: 0x38E950,  # from pl14_sp_tbl$395
    0x20A170: 0x38EA38,  # from pl14_nage_tbl$777
    0x20A1F0: 0x38EA38,  # from pl14_nage_tbl$777
    0x20A2A0: 0x38EA38,  # from pl14_nage_tbl$777
    0x20A310: 0x38EA50,  # from pl14_jnage_tbl$778
    0x20A340: 0x38EA50,  # from pl14_jnage_tbl$778
    0x20A410: 0x38EA50,  # from pl14_jnage_tbl$778
    0x20A460: 0x38EA50,  # from pl14_jnage_tbl$778
    0x20A510: 0x38EA60,  # from pl15_win_tbl$42
    0x20A530: 0x38EA60,  # from pl15_win_tbl$42
    0x20A560: 0x38EA60,  # from pl15_win_tbl$42
    0x20A590: 0x38EA60,  # from pl15_win_tbl$42
    0x20A980: 0x38EA80,  # from pl15_nk_tbl$117
    0x20AA60: 0x38EA80,  # from pl15_nk_tbl$117
    0x20B620: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20B640: 0x38EB08,  # from pl15_sp0_tbl$391
    0x20B6A0: 0x38EB08,  # from pl15_sp0_tbl$391
    0x20B8F0: 0x38EB20,  # from pl15_sp0_tbl$445
    0x20B950: 0x38EA90,  # from pl15_sp_tbl$381
    0x20B970: 0x38EB20,  # from pl15_sp0_tbl$445
    0x20B9F0: 0x38EB20,  # from pl15_sp0_tbl$445
    0x20BA50: 0x38EB20,  # from pl15_sp0_tbl$445
    0x20BAB0: 0x38EB20,  # from pl15_sp0_tbl$445
    0x20BD20: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20BD40: 0x38EB40,  # from pl15_sp1_tbl$501
    0x20BE10: 0x38EB40,  # from pl15_sp1_tbl$501
    0x20BE60: 0x38EB40,  # from pl15_sp1_tbl$501
    0x20BEF0: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20BF10: 0x38EB50,  # from pl15_sp2_tbl$526
    0x20BF60: 0x38EB50,  # from pl15_sp2_tbl$526
    0x20C0B0: 0x38EB50,  # from pl15_sp2_tbl$526
    0x20C190: 0x38EB50,  # from pl15_sp2_tbl$526
    0x20C200: 0x38EB50,  # from pl15_sp2_tbl$526
    0x20C240: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20C440: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20C460: 0x38EB70,  # from pl15_sp4_tbl$626
    0x20C510: 0x38EB70,  # from pl15_sp4_tbl$626
    0x20C550: 0x38EB70,  # from pl15_sp4_tbl$626
    0x20C5F0: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20C660: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20C680: 0x38EB80,  # from pl15_sp6_tbl$664
    0x20C6D0: 0x38EB80,  # from pl15_sp6_tbl$664
    0x20C780: 0x38EB80,  # from pl15_sp6_tbl$664
    0x20C830: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20C880: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20C8D0: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20C930: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20C980: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20CA50: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20CBA0: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20CC00: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20CCC0: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20CD40: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20CDC0: 0x38EBB0,  # from pl15_sp6_tbl$689
    0x20CE40: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20CE60: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20CEA0: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20CF00: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20D030: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20D150: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20D190: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20D240: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20D290: 0x38EBF0,  # from pl15_sp6_tbl$774
    0x20D310: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20D330: 0x38EC20,  # from pl15_spa_tbl$853
    0x20D380: 0x38EC20,  # from pl15_spa_tbl$853
    0x20D3E0: 0x38EC20,  # from pl15_spa_tbl$853
    0x20D430: 0x38EC20,  # from pl15_spa_tbl$853
    0x20D4F0: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20D510: 0x38EC40,  # from pl15_spb_tbl$890
    0x20D530: 0x38EC40,  # from pl15_spb_tbl$890
    0x20D5B0: 0x38EC40,  # from pl15_spb_tbl$890
    0x20D670: 0x38EAD0,  # from pl15_sp_tbl$386
    0x20D690: 0x38EC50,  # from pl15_spc_tbl$915
    0x20D6F0: 0x38EC50,  # from pl15_spc_tbl$915
    0x20D7A0: 0x38EC50,  # from pl15_spc_tbl$915
    0x20D8D0: 0x38EC50,  # from pl15_spc_tbl$915
    0x20D950: 0x38EC50,  # from pl15_spc_tbl$915
    0x20D9E0: 0x38EC50,  # from pl15_spc_tbl$915
    0x20DAB0: 0x38EC68,  # from pl15_nage_tbl$970
    0x20DAF0: 0x38EC68,  # from pl15_nage_tbl$970
    0x20DB40: 0x38EC68,  # from pl15_nage_tbl$970
    0x20DB80: 0x38EC78,  # from pl15_nage_tbl2$971
    0x20DBA0: 0x38EC78,  # from pl15_nage_tbl2$971
    0x20DC80: 0x38EC90,  # from pl16_win_tbl$42
    0x20DCA0: 0x38EC90,  # from pl16_win_tbl$42
    0x20DCD0: 0x38EC90,  # from pl16_win_tbl$42
    0x20DD00: 0x38EC90,  # from pl16_win_tbl$42
    0x20DE30: 0x38ECB0,  # from app_move_tbl$87
    0x20DE50: 0x38ECC8,  # from type00_app_tbl$92
    0x20DE70: 0x38ECC8,  # from type00_app_tbl$92
    0x20DEF0: 0x38ECC8,  # from type00_app_tbl$92
    0x20DF70: 0x38ECB0,  # from app_move_tbl$87
    0x20DF90: 0x38ECE0,  # from type01_app_tbl$121
    0x20DFB0: 0x38ECE0,  # from type01_app_tbl$121
    0x20E000: 0x38ECE0,  # from type01_app_tbl$121
    0x20E110: 0x38ECE0,  # from type01_app_tbl$121
    0x20E170: 0x38ECB0,  # from app_move_tbl$87
    0x20E1E0: 0x38ECB0,  # from app_move_tbl$87
    0x20E200: 0x38ECF0,  # from type03_app_tbl$169
    0x20E220: 0x38ECF0,  # from type03_app_tbl$169
    0x20E250: 0x38ECB0,  # from app_move_tbl$87
    0x20E3A0: 0x38ED00,  # from pl16_np_tbl$195
    0x20E450: 0x38ED00,  # from pl16_np_tbl$195
    0x20E4B0: 0x38ED00,  # from pl16_np_tbl$195
    0x20E560: 0x38ED10,  # from pl16_nk_tbl$196
    0x20E620: 0x38ED10,  # from pl16_nk_tbl$196
    0x20F130: 0x38ED40,  # from pl16_sp_tbl$491
    0x20F290: 0x38ED40,  # from pl16_sp_tbl$491
    0x20F2B0: 0x38ED70,  # from pl16_sp1_tbl$519
    0x20F350: 0x38ED70,  # from pl16_sp1_tbl$519
    0x20F390: 0x38ED70,  # from pl16_sp1_tbl$519
    0x20F3E0: 0x38ED70,  # from pl16_sp1_tbl$519
    0x20F4F0: 0x38ED70,  # from pl16_sp1_tbl$519
    0x20F550: 0x38ED70,  # from pl16_sp1_tbl$519
    0x20F680: 0x38ED40,  # from pl16_sp_tbl$491
    0x20F6A0: 0x38ED90,  # from pl16_sp2_tbl$578
    0x20F6F0: 0x38ED90,  # from pl16_sp2_tbl$578
    0x20F7F0: 0x38ED90,  # from pl16_sp2_tbl$578
    0x20F870: 0x38ED40,  # from pl16_sp_tbl$491
    0x20F890: 0x38EDD0,  # from pl16_sp3_tbl$601
    0x20F8E0: 0x38EDD0,  # from pl16_sp3_tbl$601
    0x20F930: 0x38EDD0,  # from pl16_sp3_tbl$601
    0x20F980: 0x38EDD0,  # from pl16_sp3_tbl$601
    0x20FA10: 0x38EDD0,  # from pl16_sp3_tbl$601
    0x20FA90: 0x38ED40,  # from pl16_sp_tbl$491
    0x20FAB0: 0x38EDF0,  # from pl16_sp4_tbl$636
    0x20FB00: 0x38EDF0,  # from pl16_sp4_tbl$636
    0x20FB90: 0x38EDF0,  # from pl16_sp4_tbl$636
    0x20FC50: 0x38EDF0,  # from pl16_sp4_tbl$636
    0x20FCF0: 0x38ED40,  # from pl16_sp_tbl$491
    0x20FE80: 0x38ED40,  # from pl16_sp_tbl$491
    0x20FF70: 0x38ED40,  # from pl16_sp_tbl$491
    0x20FF90: 0x38EE20,  # from pl16_sp7_tbl$716
    0x20FFF0: 0x38EE20,  # from pl16_sp7_tbl$716
    0x210050: 0x38EE20,  # from pl16_sp7_tbl$716
    0x2100A0: 0x38EE20,  # from pl16_sp7_tbl$716
    0x210110: 0x38EE20,  # from pl16_sp7_tbl$716
    0x2101B0: 0x38EE20,  # from pl16_sp7_tbl$716
    0x2102A0: 0x38ED40,  # from pl16_sp_tbl$491
    0x210350: 0x38ED40,  # from pl16_sp_tbl$491
    0x210670: 0x38EE40,  # from pl17_win_tbl$42
    0x210690: 0x38EE40,  # from pl17_win_tbl$42
    0x2106C0: 0x38EE40,  # from pl17_win_tbl$42
    0x2107F0: 0x38EE40,  # from pl17_win_tbl$42
    0x210870: 0x38EE40,  # from pl17_win_tbl$42
    0x2108A0: 0x38EE40,  # from pl17_win_tbl$42
    0x2108D0: 0x38EE40,  # from pl17_win_tbl$42
    0x210920: 0x38EE40,  # from pl17_win_tbl$42
    0x210980: 0x38EE40,  # from pl17_win_tbl$42
    0x2109E0: 0x38EE40,  # from pl17_win_tbl$42
    0x210BC0: 0x38EE70,  # from vs02_appear_tbl$114
    0x210BE0: 0x38EE70,  # from vs02_appear_tbl$114
    0x210C50: 0x38EE70,  # from vs02_appear_tbl$114
    0x210CA0: 0x38EE80,  # from vs12_appear_tbl$115
    0x210CC0: 0x38EE80,  # from vs12_appear_tbl$115
    0x210D20: 0x38EE80,  # from vs12_appear_tbl$115
    0x210DB0: 0x38EE80,  # from vs12_appear_tbl$115
    0x210E10: 0x38EE80,  # from vs12_appear_tbl$115
    0x210E70: 0x38EEA0,  # from vs24_appear_tbl$116
    0x210E90: 0x38EEA0,  # from vs24_appear_tbl$116
    0x210ED0: 0x38EEA0,  # from vs24_appear_tbl$116
    0x211C40: 0x38EEB0,  # from em17_sp_tbl$486
    0x211C60: 0x38EF10,  # from pl17_sp0_tbl$496
    0x211CA0: 0x38EF10,  # from pl17_sp0_tbl$496
    0x211E20: 0x38EF10,  # from pl17_sp0_tbl$496
    0x211E80: 0x38EEB0,  # from em17_sp_tbl$486
    0x211EA0: 0x38EF20,  # from pl17_sp1_tbl$537
    0x211F30: 0x38EF20,  # from pl17_sp1_tbl$537
    0x211FA0: 0x38EF20,  # from pl17_sp1_tbl$537
    0x211FF0: 0x38EEB0,  # from em17_sp_tbl$486
    0x212010: 0x38EF30,  # from pl17_sp2_tbl$567
    0x212070: 0x38EF30,  # from pl17_sp2_tbl$567
    0x2120E0: 0x38EF30,  # from pl17_sp2_tbl$567
    0x212100: 0x38EF30,  # from pl17_sp2_tbl$567
    0x2121C0: 0x38EEB0,  # from em17_sp_tbl$486
    0x2122C0: 0x38EEB0,  # from em17_sp_tbl$486
    0x2123F0: 0x38EEB0,  # from em17_sp_tbl$486
    0x212440: 0x38EF50,  # from pl17_sp5_tbl$644
    0x212490: 0x38EF50,  # from pl17_sp5_tbl$644
    0x212520: 0x38EF50,  # from pl17_sp5_tbl$644
    0x2125A0: 0x38EF50,  # from pl17_sp5_tbl$644
    0x212760: 0x38EEB0,  # from em17_sp_tbl$486
    0x212780: 0x38EF70,  # from pl17_sp6_tbl$680
    0x2127E0: 0x38EF70,  # from pl17_sp6_tbl$680
    0x212960: 0x38EF70,  # from pl17_sp6_tbl$680
    0x212A00: 0x38EEB0,  # from em17_sp_tbl$486
    0x212B00: 0x38EEB0,  # from em17_sp_tbl$486
    0x212B50: 0x38EF80,  # from pl17_sp8_tbl$750
    0x212C10: 0x38EF80,  # from pl17_sp8_tbl$750
    0x212D70: 0x38EF80,  # from pl17_sp8_tbl$750
    0x212E90: 0x38EF80,  # from pl17_sp8_tbl$750
    0x212EE0: 0x38EEB0,  # from em17_sp_tbl$486
    0x212F30: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x212F50: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x212FB0: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x213050: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x213170: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x2132C0: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x213360: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x2133B0: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x213490: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x213530: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x213580: 0x38EFA0,  # from pl17_sp9_tbl$803
    0x2135C0: 0x38EEB0,  # from em17_sp_tbl$486
    0x213610: 0x38EFF0,  # from em17_spa_tbl$916
    0x213710: 0x38EFF0,  # from em17_spa_tbl$916
    0x2137D0: 0x38EFF0,  # from em17_spa_tbl$916
    0x213880: 0x38EFF0,  # from em17_spa_tbl$916
    0x213920: 0x38EEE0,  # from pl17_sp_tbl$491
    0x213970: 0x38EFF0,  # from em17_spa_tbl$916
    0x213990: 0x38EFF0,  # from em17_spa_tbl$916
    0x213A00: 0x38EFF0,  # from em17_spa_tbl$916
    0x213A50: 0x38EFF0,  # from em17_spa_tbl$916
    0x213B00: 0x38EFF0,  # from em17_spa_tbl$916
    0x213B10: 0x38F030,  # from pl17_spa_tbl$967
    0x213B90: 0x38F030,  # from pl17_spa_tbl$967
    0x213C30: 0x38F030,  # from pl17_spa_tbl$967
    0x213CD0: 0x38F030,  # from pl17_spa_tbl$967
    0x213D70: 0x38EFF0,  # from em17_spa_tbl$916
    0x213E00: 0x38EFF0,  # from em17_spa_tbl$916
    0x213E20: 0x38F068,  # from pl17_spa9_tbl$1047
    0x214070: 0x38F068,  # from pl17_spa9_tbl$1047
    0x214090: 0x38F078,  # from pl17_spa_L2_tbl$1079
    0x2141D0: 0x38F078,  # from pl17_spa_L2_tbl$1079
    0x2142F0: 0x38F078,  # from pl17_spa_L2_tbl$1079
    0x214440: 0x38F068,  # from pl17_spa9_tbl$1047
    0x214460: 0x38F088,  # from pl17_spa_L3_tbl$1121
    0x2145D0: 0x38F088,  # from pl17_spa_L3_tbl$1121
    0x2146F0: 0x38F088,  # from pl17_spa_L3_tbl$1121
    0x214840: 0x38EFF0,  # from em17_spa_tbl$916
    0x214890: 0x38EEB0,  # from em17_sp_tbl$486
    0x214A00: 0x38F098,  # from pl17_nage_tbl$1195
    0x214A20: 0x38F098,  # from pl17_nage_tbl$1195
    0x214AB0: 0x38F098,  # from pl17_nage_tbl$1195
    0x214AC0: 0x38F0A8,  # from pl17_Knage_tbl$1196
    0x214AF0: 0x38F0A8,  # from pl17_Knage_tbl$1196
    0x214B60: 0x38F0A8,  # from pl17_Knage_tbl$1196
    0x214CC0: 0x38F0C0,  # from pl18_win_tbl$42
    0x214CE0: 0x38F0C0,  # from pl18_win_tbl$42
    0x214D10: 0x38F0C0,  # from pl18_win_tbl$42
    0x214D40: 0x38F0C0,  # from pl18_win_tbl$42
    0x214EF0: 0x38F0E0,  # from vs04_appear_tbl$67
    0x214F50: 0x38F0E0,  # from vs04_appear_tbl$67
    0x215000: 0x38F0E0,  # from vs04_appear_tbl$67
    0x2150D0: 0x38F0E0,  # from vs04_appear_tbl$67
    0x215290: 0x38F0F0,  # from pl18_nk_tbl$124
    0x215370: 0x38F0F0,  # from pl18_nk_tbl$124
    0x216170: 0x38F150,  # from pl18_sp_tbl$439
    0x216190: 0x38F1A0,  # from pl18_sp0_tbl$444
    0x2161E0: 0x38F1A0,  # from pl18_sp0_tbl$444
    0x216230: 0x38F1A0,  # from pl18_sp0_tbl$444
    0x216280: 0x38F150,  # from pl18_sp_tbl$439
    0x2162A0: 0x38F1B0,  # from pl18_sp1_tbl$465
    0x2162F0: 0x38F1B0,  # from pl18_sp1_tbl$465
    0x216350: 0x38F1B0,  # from pl18_sp1_tbl$465
    0x2163A0: 0x38F1B0,  # from pl18_sp1_tbl$465
    0x2163F0: 0x38F1B0,  # from pl18_sp1_tbl$465
    0x216440: 0x38F150,  # from pl18_sp_tbl$439
    0x2164B0: 0x38F150,  # from pl18_sp_tbl$439
    0x2164D0: 0x38F1D0,  # from pl18_sp3_tbl$507
    0x216580: 0x38F1D0,  # from pl18_sp3_tbl$507
    0x2165D0: 0x38F1D0,  # from pl18_sp3_tbl$507
    0x216630: 0x38F150,  # from pl18_sp_tbl$439
    0x216650: 0x38F1E0,  # from pl18_sp4_tbl$532
    0x216760: 0x38F1F0,  # from pl18_sp4_em_tbl$573
    0x2167D0: 0x38F1F0,  # from pl18_sp4_em_tbl$573
    0x216870: 0x38F1F0,  # from pl18_sp4_em_tbl$573
    0x216910: 0x38F100,  # from pl18_emsp_tbl$434
    0x216930: 0x38F1F0,  # from pl18_sp4_em_tbl$573
    0x216A50: 0x38F150,  # from pl18_sp_tbl$439
    0x216AA0: 0x38F200,  # from pl18_sp5_tbl$587
    0x216B60: 0x38F200,  # from pl18_sp5_tbl$587
    0x216BD0: 0x38F200,  # from pl18_sp5_tbl$587
    0x216C70: 0x38F200,  # from pl18_sp5_tbl$587
    0x216CF0: 0x38F200,  # from pl18_sp5_tbl$587
    0x216D40: 0x38F200,  # from pl18_sp5_tbl$587
    0x216DB0: 0x38F150,  # from pl18_sp_tbl$439
    0x216DD0: 0x38F220,  # from pl18_sp6_tbl$634
    0x216DF0: 0x38F220,  # from pl18_sp6_tbl$634
    0x216EB0: 0x38F220,  # from pl18_sp6_tbl$634
    0x217000: 0x38F220,  # from pl18_sp6_tbl$634
    0x217060: 0x38F220,  # from pl18_sp6_tbl$634
    0x2171B0: 0x38F220,  # from pl18_sp6_tbl$634
    0x217250: 0x38F220,  # from pl18_sp6_tbl$634
    0x2172D0: 0x38F220,  # from pl18_sp6_tbl$634
    0x217310: 0x38F150,  # from pl18_sp_tbl$439
    0x217330: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x217380: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x217450: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x2174A0: 0x38F250,  # from pl18_sp7_tbl$717
    0x217540: 0x38F150,  # from pl18_sp_tbl$439
    0x217560: 0x38F280,  # from pl18_sp8_em_tbl$782
    0x2175F0: 0x38F280,  # from pl18_sp8_em_tbl$782
    0x217640: 0x38F280,  # from pl18_sp8_em_tbl$782
    0x217690: 0x38F100,  # from pl18_emsp_tbl$434
    0x2176B0: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x2176F0: 0x38F150,  # from pl18_sp_tbl$439
    0x217740: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x217770: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x2177E0: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x217830: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x2178F0: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x217960: 0x38F2C0,  # from pl18_sp9_em_tbl$845
    0x2179D0: 0x38F100,  # from pl18_emsp_tbl$434
    0x217A20: 0x38F150,  # from pl18_sp_tbl$439
    0x217A70: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217AC0: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217B20: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217B70: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217C10: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217D50: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217DA0: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217E20: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217EC0: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217F30: 0x38F2F0,  # from pl18_spa_tbl$850
    0x217F80: 0x38F150,  # from pl18_sp_tbl$439
    0x217FD0: 0x38F320,  # from pl18_spc_tbl$930
    0x218020: 0x38F320,  # from pl18_spc_tbl$930
    0x218070: 0x38F320,  # from pl18_spc_tbl$930
    0x2180C0: 0x38F320,  # from pl18_spc_tbl$930
    0x218110: 0x38F320,  # from pl18_spc_tbl$930
    0x218130: 0x38F338,  # from pl18_spc_each_tbl$957
    0x218250: 0x38F338,  # from pl18_spc_each_tbl$957
    0x218370: 0x38F338,  # from pl18_spc_each_tbl$957
    0x218490: 0x38F150,  # from pl18_sp_tbl$439
    0x218550: 0x38F348,  # from pl18_Pnage_tbl$1017
    0x218570: 0x38F348,  # from pl18_Pnage_tbl$1017
    0x218610: 0x38F360,  # from pl18_Knage_tbl$1018
    0x218660: 0x38F360,  # from pl18_Knage_tbl$1018
    0x218760: 0x38F360,  # from pl18_Knage_tbl$1018
    0x218880: 0x38F370,  # from pl19_win_tbl$42
    0x2188A0: 0x38F370,  # from pl19_win_tbl$42
    0x2188D0: 0x38F370,  # from pl19_win_tbl$42
    0x218900: 0x38F370,  # from pl19_win_tbl$42
    0x219AA0: 0x38F390,  # from pl19_sp_tbl$415
    0x219B70: 0x38F390,  # from pl19_sp_tbl$415
    0x219B90: 0x38F3C0,  # from pl19_sp0_tbl$438
    0x219BF0: 0x38F3C0,  # from pl19_sp0_tbl$438
    0x219C40: 0x38F3C0,  # from pl19_sp0_tbl$438
    0x219DA0: 0x38F3C0,  # from pl19_sp0_tbl$438
    0x219E00: 0x38F390,  # from pl19_sp_tbl$415
    0x219E20: 0x38F3E0,  # from pl19_sp2_tbl$486
    0x219E70: 0x38F3E0,  # from pl19_sp2_tbl$486
    0x219EC0: 0x38F3E0,  # from pl19_sp2_tbl$486
    0x219F10: 0x38F390,  # from pl19_sp_tbl$415
    0x219F30: 0x38F3F0,  # from pl19_sp3_tbl$507
    0x219FF0: 0x38F3F0,  # from pl19_sp3_tbl$507
    0x21A070: 0x38F3F0,  # from pl19_sp3_tbl$507
    0x21A0F0: 0x38F390,  # from pl19_sp_tbl$415
    0x21A140: 0x38F400,  # from pl19_sp4_tbl$534
    0x21A200: 0x38F400,  # from pl19_sp4_tbl$534
    0x21A260: 0x38F400,  # from pl19_sp4_tbl$534
    0x21A3A0: 0x38F400,  # from pl19_sp4_tbl$534
    0x21A520: 0x38F400,  # from pl19_sp4_tbl$534
    0x21A5A0: 0x38F390,  # from pl19_sp_tbl$415
    0x21A5C0: 0x38F420,  # from pl19_sp5_tbl$598
    0x21A640: 0x38F420,  # from pl19_sp5_tbl$598
    0x21A6B0: 0x38F420,  # from pl19_sp5_tbl$598
    0x21A750: 0x38F420,  # from pl19_sp5_tbl$598
    0x21A7A0: 0x38F390,  # from pl19_sp_tbl$415
    0x21A7C0: 0x38F430,  # from pl19_sp6_tbl$638
    0x21A810: 0x38F430,  # from pl19_sp6_tbl$638
    0x21A880: 0x38F430,  # from pl19_sp6_tbl$638
    0x21A910: 0x38F390,  # from pl19_sp_tbl$415
    0x21A960: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AA20: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AA80: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AAD0: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AB30: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AC90: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AEE0: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AF80: 0x38F440,  # from pl19_sp7_tbl$665
    0x21AFE0: 0x38F440,  # from pl19_sp7_tbl$665
    0x21B1D0: 0x38F440,  # from pl19_sp7_tbl$665
    0x21B250: 0x38F390,  # from pl19_sp_tbl$415
    0x21B2A0: 0x38F470,  # from pl19_sp8_tbl$796
    0x21B2F0: 0x38F470,  # from pl19_sp8_tbl$796
    0x21B400: 0x38F470,  # from pl19_sp8_tbl$796
    0x21B500: 0x38F470,  # from pl19_sp8_tbl$796
    0x21B5A0: 0x38F390,  # from pl19_sp_tbl$415
    0x21B5C0: 0x38F490,  # from pl19_sp9_tbl$847
    0x21B610: 0x38F490,  # from pl19_sp9_tbl$847
    0x21B670: 0x38F490,  # from pl19_sp9_tbl$847
    0x21B6D0: 0x38F490,  # from pl19_sp9_tbl$847
    0x21B770: 0x38F490,  # from pl19_sp9_tbl$847
    0x21B840: 0x38F490,  # from pl19_sp9_tbl$847
    0x21B8C0: 0x38F490,  # from pl19_sp9_tbl$847
    0x21B920: 0x38F390,  # from pl19_sp_tbl$415
    0x21B990: 0x38F390,  # from pl19_sp_tbl$415
    0x21B9B0: 0x38F4B0,  # from pl19_spb_tbl$911
    0x21B9F0: 0x38F4B0,  # from pl19_spb_tbl$911
    0x21BA60: 0x38F4B0,  # from pl19_spb_tbl$911
    0x21BB60: 0x38F4C0,  # from pl19_nage_tbl$938
    0x21BBD0: 0x38F4C0,  # from pl19_nage_tbl$938
    0x21BC70: 0x38F4C0,  # from pl19_nage_tbl$938
    0x21BDB0: 0x38F4D0,  # from pl1a_win_tbl$42
    0x21BDD0: 0x38F4D0,  # from pl1a_win_tbl$42
    0x21BE00: 0x38F4D0,  # from pl1a_win_tbl$42
    0x21BEE0: 0x38F4D0,  # from pl1a_win_tbl$42
    0x21BFC0: 0x38F4D0,  # from pl1a_win_tbl$42
    0x21D230: 0x38F510,  # from pl1a_sp_tbl$457
    0x21D250: 0x38F550,  # from pl1a_sp0_tbl$462
    0x21D2C0: 0x38F550,  # from pl1a_sp0_tbl$462
    0x21D330: 0x38F550,  # from pl1a_sp0_tbl$462
    0x21D3E0: 0x38F550,  # from pl1a_sp0_tbl$462
    0x21D450: 0x38F510,  # from pl1a_sp_tbl$457
    0x21D470: 0x38F570,  # from pl1a_sp1_tbl$499
    0x21D4C0: 0x38F570,  # from pl1a_sp1_tbl$499
    0x21D500: 0x38F570,  # from pl1a_sp1_tbl$499
    0x21D570: 0x38F510,  # from pl1a_sp_tbl$457
    0x21D5E0: 0x38F510,  # from pl1a_sp_tbl$457
    0x21D650: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21D6A0: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21D700: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21D750: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21D800: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21D8C0: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21D9D0: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21DAF0: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21DB80: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21DC00: 0x38F580,  # from pl1a_sp3_tbl$529
    0x21DCD0: 0x38F510,  # from pl1a_sp_tbl$457
    0x21DCF0: 0x38F5B0,  # from pl1a_sp4_tbl$633
    0x21DDF0: 0x38F5B0,  # from pl1a_sp4_tbl$633
    0x21DFC0: 0x38F5B0,  # from pl1a_sp4_tbl$633
    0x21E050: 0x38F510,  # from pl1a_sp_tbl$457
    0x21E0A0: 0x38F5C0,  # from pl1a_sp5_tbl$682
    0x21E0D0: 0x38F5C0,  # from pl1a_sp5_tbl$682
    0x21E210: 0x38F5C0,  # from pl1a_sp5_tbl$682
    0x21E350: 0x38F5C0,  # from pl1a_sp5_tbl$682
    0x21E480: 0x38F510,  # from pl1a_sp_tbl$457
    0x21E4D0: 0x38F5E0,  # from pl1a_sp6_tbl$742
    0x21E4F0: 0x38F5E0,  # from pl1a_sp6_tbl$742
    0x21E590: 0x38F5E0,  # from pl1a_sp6_tbl$742
    0x21E680: 0x38F510,  # from pl1a_sp_tbl$457
    0x21E6D0: 0x38F600,  # from pl1a_sp7_tbl$776
    0x21E790: 0x38F600,  # from pl1a_sp7_tbl$776
    0x21E8A0: 0x38F600,  # from pl1a_sp7_tbl$776
    0x21E910: 0x38F600,  # from pl1a_sp7_tbl$776
    0x21E990: 0x38F600,  # from pl1a_sp7_tbl$776
    0x21EA40: 0x38F600,  # from pl1a_sp7_tbl$776
    0x21EB20: 0x38F510,  # from pl1a_sp_tbl$457
    0x21EB70: 0x38F620,  # from pl1a_sp8_tbl$845
    0x21EBC0: 0x38F620,  # from pl1a_sp8_tbl$845
    0x21ECA0: 0x38F620,  # from pl1a_sp8_tbl$845
    0x21ECF0: 0x38F620,  # from pl1a_sp8_tbl$845
    0x21ED60: 0x38F510,  # from pl1a_sp_tbl$457
    0x21EDB0: 0x38F640,  # from pl1a_sp9_tbl$888
    0x21EE00: 0x38F640,  # from pl1a_sp9_tbl$888
    0x21EEE0: 0x38F640,  # from pl1a_sp9_tbl$888
    0x21EF70: 0x38F640,  # from pl1a_sp9_tbl$888
    0x21F030: 0x38F510,  # from pl1a_sp_tbl$457
    0x21F080: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F0D0: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F130: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F180: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F220: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F2F0: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F380: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F400: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F470: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F4F0: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F550: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F630: 0x38F660,  # from pl1a_spa_tbl$938
    0x21F730: 0x38F510,  # from pl1a_sp_tbl$457
    0x21F780: 0x38F6A0,  # from pl1a_spb_tbl$1044
    0x21F7E0: 0x38F6A0,  # from pl1a_spb_tbl$1044
    0x21F8C0: 0x38F6A0,  # from pl1a_spb_tbl$1044
    0x21F950: 0x38F6A0,  # from pl1a_spb_tbl$1044
    0x21FA10: 0x38F510,  # from pl1a_sp_tbl$457
    0x21FA60: 0x38F6C0,  # from pl1a_spc_tbl$1094
    0x21FAE0: 0x38F6C0,  # from pl1a_spc_tbl$1094
    0x21FBD0: 0x38F6C0,  # from pl1a_spc_tbl$1094
    0x21FC40: 0x38F6C0,  # from pl1a_spc_tbl$1094
    0x21FCC0: 0x38F6C0,  # from pl1a_spc_tbl$1094
    0x21FD50: 0x38F6C0,  # from pl1a_spc_tbl$1094
    0x21FE30: 0x38F510,  # from pl1a_sp_tbl$457
    0x21FE50: 0x38F6D8,  # from pl1a_spd_tbl$1154
    0x21FEC0: 0x38F6D8,  # from pl1a_spd_tbl$1154
    0x220050: 0x38F6D8,  # from pl1a_spd_tbl$1154
    0x2200E0: 0x38F6E8,  # from pl1a_nage_tbl$1197
    0x220140: 0x38F6E8,  # from pl1a_nage_tbl$1197
    0x2201C0: 0x38F6E8,  # from pl1a_nage_tbl$1197
    0x2202E0: 0x38F700,  # from pl1b_win_tbl$47
    0x220300: 0x38F700,  # from pl1b_win_tbl$47
    0x220330: 0x38F700,  # from pl1b_win_tbl$47
    0x220450: 0x38F700,  # from pl1b_win_tbl$47
    0x2207D0: 0x38F720,  # from pl1b_nk_tbl$126
    0x220930: 0x38F720,  # from pl1b_nk_tbl$126
    0x220990: 0x38F720,  # from pl1b_nk_tbl$126
    0x220AF0: 0x38F730,  # from pl1b_jatck_tbl$129
    0x220B30: 0x38F730,  # from pl1b_jatck_tbl$129
    0x220C20: 0x38F730,  # from pl1b_jatck_tbl$129
    0x2217B0: 0x38F740,  # from pl1b_sp_tbl$473
    0x2217D0: 0x38F770,  # from pl1b_sp0_tbl$478
    0x221820: 0x38F770,  # from pl1b_sp0_tbl$478
    0x221870: 0x38F770,  # from pl1b_sp0_tbl$478
    0x2218C0: 0x38F740,  # from pl1b_sp_tbl$473
    0x2218E0: 0x38F780,  # from pl1b_sp1_tbl$499
    0x221940: 0x38F780,  # from pl1b_sp1_tbl$499
    0x221990: 0x38F780,  # from pl1b_sp1_tbl$499
    0x2219E0: 0x38F740,  # from pl1b_sp_tbl$473
    0x221A00: 0x38F790,  # from pl1b_sp2_tbl$520
    0x221A50: 0x38F790,  # from pl1b_sp2_tbl$520
    0x221B40: 0x38F790,  # from pl1b_sp2_tbl$520
    0x221C30: 0x38F790,  # from pl1b_sp2_tbl$520
    0x221C90: 0x38F790,  # from pl1b_sp2_tbl$520
    0x221D20: 0x38F740,  # from pl1b_sp_tbl$473
    0x221D40: 0x38F7B0,  # from pl1b_sp3_tbl$564
    0x221DA0: 0x38F7B0,  # from pl1b_sp3_tbl$564
    0x221DF0: 0x38F7B0,  # from pl1b_sp3_tbl$564
    0x221E50: 0x38F7B0,  # from pl1b_sp3_tbl$564
    0x221EA0: 0x38F7B0,  # from pl1b_sp3_tbl$564
    0x221EF0: 0x38F740,  # from pl1b_sp_tbl$473
    0x221F10: 0x38F7D0,  # from pl1b_sp4_tbl$597
    0x221F70: 0x38F7D0,  # from pl1b_sp4_tbl$597
    0x221FC0: 0x38F7D0,  # from pl1b_sp4_tbl$597
    0x222020: 0x38F7D0,  # from pl1b_sp4_tbl$597
    0x222070: 0x38F7D0,  # from pl1b_sp4_tbl$597
    0x2220C0: 0x38F740,  # from pl1b_sp_tbl$473
    0x222160: 0x38F740,  # from pl1b_sp_tbl$473
    0x222180: 0x38F7E8,  # from pl1b_sp6_tbl$642
    0x2221E0: 0x38F7E8,  # from pl1b_sp6_tbl$642
    0x222270: 0x38F7E8,  # from pl1b_sp6_tbl$642
    0x222300: 0x38F740,  # from pl1b_sp_tbl$473
    0x222330: 0x38F800,  # from pl1b_sp7_tbl$674
    0x222380: 0x38F800,  # from pl1b_sp7_tbl$674
    0x222410: 0x38F800,  # from pl1b_sp7_tbl$674
    0x222490: 0x38F800,  # from pl1b_sp7_tbl$674
    0x2225A0: 0x38F800,  # from pl1b_sp7_tbl$674
    0x2226F0: 0x38F800,  # from pl1b_sp7_tbl$674
    0x222780: 0x38F800,  # from pl1b_sp7_tbl$674
    0x2227D0: 0x38F740,  # from pl1b_sp_tbl$473
    0x2227F0: 0x38F820,  # from pl1b_sp8_tbl$742
    0x2228C0: 0x38F820,  # from pl1b_sp8_tbl$742
    0x222920: 0x38F820,  # from pl1b_sp8_tbl$742
    0x2229B0: 0x38F740,  # from pl1b_sp_tbl$473
    0x2229D0: 0x38F830,  # from pl1b_sp9_tbl$767
    0x2229F0: 0x38F830,  # from pl1b_sp9_tbl$767
    0x222AF0: 0x38F830,  # from pl1b_sp9_tbl$767
    0x222C10: 0x38F740,  # from pl1b_sp_tbl$473
    0x222C30: 0x38F850,  # from pl1b_spa_tbl$798
    0x222C80: 0x38F850,  # from pl1b_spa_tbl$798
    0x222D00: 0x38F850,  # from pl1b_spa_tbl$798
    0x222E30: 0x38F850,  # from pl1b_spa_tbl$798
    0x222F80: 0x38F850,  # from pl1b_spa_tbl$798
    0x222FF0: 0x38F740,  # from pl1b_sp_tbl$473
    0x223010: 0x38F870,  # from pl1b_spb_tbl$850
    0x223080: 0x38F870,  # from pl1b_spb_tbl$850
    0x2230D0: 0x38F870,  # from pl1b_spb_tbl$850
    0x2231E0: 0x38F880,  # from pl1b_nage_tbl$875
    0x223240: 0x38F880,  # from pl1b_nage_tbl$875
    0x223290: 0x38F880,  # from pl1b_nage_tbl$875
    0x223320: 0x38F880,  # from pl1b_nage_tbl$875
    0x2233B0: 0x38F880,  # from pl1b_nage_tbl$875
    0x223400: 0x38F880,  # from pl1b_nage_tbl$875
    0x223470: 0x38F8A0,  # from pl1b_jnage_tbl$876
    0x2234B0: 0x38F8A0,  # from pl1b_jnage_tbl$876
    0x223520: 0x38F8A0,  # from pl1b_jnage_tbl$876
    0x223570: 0x38F8A0,  # from pl1b_jnage_tbl$876
    0x223650: 0x38F8A0,  # from pl1b_jnage_tbl$876
    0x2236B0: 0x38F8A0,  # from pl1b_jnage_tbl$876
    0x223750: 0x38F8A0,  # from pl1b_jnage_tbl$876
    0x223810: 0x38F8C0,  # from pl1c_win_tbl$42
    0x223830: 0x38F8C0,  # from pl1c_win_tbl$42
    0x223860: 0x38F8C0,  # from pl1c_win_tbl$42
    0x2238D0: 0x38F8C0,  # from pl1c_win_tbl$42
    0x223920: 0x38F8C0,  # from pl1c_win_tbl$42
    0x223970: 0x38F8C0,  # from pl1c_win_tbl$42
    0x2239A0: 0x38F8F0,  # from pl1c_appear_tbl$81
    0x223AB0: 0x38F8F0,  # from pl1c_appear_tbl$81
    0x223B20: 0x38F8F0,  # from pl1c_appear_tbl$81
    0x223C20: 0x38F8F0,  # from pl1c_appear_tbl$81
    0x223C50: 0x38F8F0,  # from pl1c_appear_tbl$81
    0x223E10: 0x38F910,  # from pl1c_nk_tbl$139
    0x223F20: 0x38F910,  # from pl1c_nk_tbl$139
    0x223FA0: 0x38F910,  # from pl1c_nk_tbl$139
    0x224B40: 0x38F930,  # from pl1c_sp_tbl$421
    0x224B60: 0x38F960,  # from pl1c_sp0_tbl$426
    0x224C30: 0x38F960,  # from pl1c_sp0_tbl$426
    0x224CA0: 0x38F960,  # from pl1c_sp0_tbl$426
    0x224D20: 0x38F960,  # from pl1c_sp0_tbl$426
    0x224DC0: 0x38F930,  # from pl1c_sp_tbl$421
    0x224DE0: 0x38F980,  # from pl1c_sp1_tbl$464
    0x224E30: 0x38F980,  # from pl1c_sp1_tbl$464
    0x224E80: 0x38F980,  # from pl1c_sp1_tbl$464
    0x224EA0: 0x38F930,  # from pl1c_sp_tbl$421
    0x224EC0: 0x38F990,  # from pl1c_sp2_tbl$485
    0x224F10: 0x38F990,  # from pl1c_sp2_tbl$485
    0x224F70: 0x38F990,  # from pl1c_sp2_tbl$485
    0x224FC0: 0x38F930,  # from pl1c_sp_tbl$421
    0x224FE0: 0x38F9A0,  # from pl1c_sp3_tbl$506
    0x2250F0: 0x38F9A0,  # from pl1c_sp3_tbl$506
    0x225300: 0x38F9A0,  # from pl1c_sp3_tbl$506
    0x225430: 0x38F9A0,  # from pl1c_sp3_tbl$506
    0x225510: 0x38F9A0,  # from pl1c_sp3_tbl$506
    0x2255D0: 0x38F930,  # from pl1c_sp_tbl$421
    0x2255F0: 0x38F9C0,  # from pl1c_sp4_tbl$606
    0x225730: 0x38F9C0,  # from pl1c_sp4_tbl$606
    0x225840: 0x38F9C0,  # from pl1c_sp4_tbl$606
    0x2258E0: 0x38F9C0,  # from pl1c_sp4_tbl$606
    0x225960: 0x38F930,  # from pl1c_sp_tbl$421
    0x225980: 0x38F9D0,  # from pl1c_sp5_tbl$677
    0x2259F0: 0x38F9D0,  # from pl1c_sp5_tbl$677
    0x225A80: 0x38F9D0,  # from pl1c_sp5_tbl$677
    0x225B10: 0x38F930,  # from pl1c_sp_tbl$421
    0x225B80: 0x38F930,  # from pl1c_sp_tbl$421
    0x225BA0: 0x38F9E0,  # from pl1c_sp7_tbl$712
    0x225BF0: 0x38F9E0,  # from pl1c_sp7_tbl$712
    0x225C40: 0x38F9E0,  # from pl1c_sp7_tbl$712
    0x225C90: 0x38F9E0,  # from pl1c_sp7_tbl$712
    0x225CE0: 0x38F9E0,  # from pl1c_sp7_tbl$712
    0x225D40: 0x38F930,  # from pl1c_sp_tbl$421
    0x225D60: 0x38FA00,  # from pl1c_sp8_tbl$745
    0x225DC0: 0x38FA00,  # from pl1c_sp8_tbl$745
    0x225E10: 0x38FA00,  # from pl1c_sp8_tbl$745
    0x225F10: 0x38FA00,  # from pl1c_sp8_tbl$745
    0x225FC0: 0x38FA00,  # from pl1c_sp8_tbl$745
    0x226020: 0x38FA00,  # from pl1c_sp8_tbl$745
    0x2260C0: 0x38F930,  # from pl1c_sp_tbl$421
    0x2260E0: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226130: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226190: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226230: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226410: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226530: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x2265C0: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226650: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x2266A0: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226700: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226770: 0x38FA40,  # from pl1c_sp9_tbl$805
    0x226800: 0x38F930,  # from pl1c_sp_tbl$421
    0x226820: 0x38FA70,  # from pl1c_spa_tbl$913
    0x226870: 0x38FA70,  # from pl1c_spa_tbl$913
    0x226940: 0x38FA70,  # from pl1c_spa_tbl$913
    0x2269E0: 0x38FA70,  # from pl1c_spa_tbl$913
    0x226AB0: 0x38FA80,  # from pl1c_nage_tbl$964
    0x226B30: 0x38FA80,  # from pl1c_nage_tbl$964
    0x226BC0: 0x38FA80,  # from pl1c_nage_tbl$964
    0x226C60: 0x38FA80,  # from pl1c_nage_tbl$964
    0x226D30: 0x38FA80,  # from pl1c_nage_tbl$964
    0x226DC0: 0x38FA80,  # from pl1c_nage_tbl$964
    0x226E10: 0x38FAA0,  # from pl1c_jnage_tbl$965
    0x226E60: 0x38FAA0,  # from pl1c_jnage_tbl$965
    0x226F10: 0x38FAA0,  # from pl1c_jnage_tbl$965
    0x226FD0: 0x38FAA0,  # from pl1c_jnage_tbl$965
    0x227060: 0x38FAA0,  # from pl1c_jnage_tbl$965
    0x2270D0: 0x38FAC0,  # from pl1d_win_tbl$42
    0x2270F0: 0x38FAC0,  # from pl1d_win_tbl$42
    0x227120: 0x38FAC0,  # from pl1d_win_tbl$42
    0x2271B0: 0x38FAC0,  # from pl1d_win_tbl$42
    0x227230: 0x38FAC0,  # from pl1d_win_tbl$42
    0x227640: 0x38FAF0,  # from pl1d_sk_tbl$115
    0x2276F0: 0x38FAF0,  # from pl1d_sk_tbl$115
    0x227760: 0x38FAF0,  # from pl1d_sk_tbl$115
    0x227780: 0x38FAF0,  # from pl1d_sk_tbl$115
    0x2277D0: 0x38FAF0,  # from pl1d_sk_tbl$115
    0x228110: 0x38FB10,  # from pl1d_sp_tbl$392
    0x228130: 0x38FB40,  # from pl1d_sp0_tbl$397
    0x228180: 0x38FB40,  # from pl1d_sp0_tbl$397
    0x2281D0: 0x38FB40,  # from pl1d_sp0_tbl$397
    0x228230: 0x38FB10,  # from pl1d_sp_tbl$392
    0x228250: 0x38FB50,  # from pl1d_sp1_tbl$420
    0x2282A0: 0x38FB50,  # from pl1d_sp1_tbl$420
    0x228390: 0x38FB50,  # from pl1d_sp1_tbl$420
    0x2283F0: 0x38FB50,  # from pl1d_sp1_tbl$420
    0x228490: 0x38FB50,  # from pl1d_sp1_tbl$420
    0x2284D0: 0x38FB10,  # from pl1d_sp_tbl$392
    0x2284F0: 0x38FB70,  # from pl1d_sp2_tbl$457
    0x228550: 0x38FB70,  # from pl1d_sp2_tbl$457
    0x228620: 0x38FB70,  # from pl1d_sp2_tbl$457
    0x228710: 0x38FB70,  # from pl1d_sp2_tbl$457
    0x2287E0: 0x38FB70,  # from pl1d_sp2_tbl$457
    0x228850: 0x38FB10,  # from pl1d_sp_tbl$392
    0x228870: 0x38FB88,  # from pl1d_sp3_tbl$521
    0x228940: 0x38FB88,  # from pl1d_sp3_tbl$521
    0x228990: 0x38FB10,  # from pl1d_sp_tbl$392
    0x2289B0: 0x38FBA0,  # from pl1d_sp4_tbl$551
    0x228A80: 0x38FBA0,  # from pl1d_sp4_tbl$551
    0x228B30: 0x38FBA0,  # from pl1d_sp4_tbl$551
    0x228BB0: 0x38FB10,  # from pl1d_sp_tbl$392
    0x228BD0: 0x38FBB0,  # from pl1d_sp5_tbl$591
    0x228C20: 0x38FBB0,  # from pl1d_sp5_tbl$591
    0x228C70: 0x38FBB0,  # from pl1d_sp5_tbl$591
    0x228CC0: 0x38FBB0,  # from pl1d_sp5_tbl$591
    0x228D10: 0x38FB10,  # from pl1d_sp_tbl$392
    0x228D30: 0x38FBD0,  # from pl1d_sp6_tbl$618
    0x228D80: 0x38FBD0,  # from pl1d_sp6_tbl$618
    0x228E60: 0x38FBD0,  # from pl1d_sp6_tbl$618
    0x228F40: 0x38FBD0,  # from pl1d_sp6_tbl$618
    0x229000: 0x38FBD0,  # from pl1d_sp6_tbl$618
    0x2290F0: 0x38FBD0,  # from pl1d_sp6_tbl$618
    0x229180: 0x38FB10,  # from pl1d_sp_tbl$392
    0x2291A0: 0x38FBF0,  # from pl1d_sp7_tbl$677
    0x229210: 0x38FBF0,  # from pl1d_sp7_tbl$677
    0x229270: 0x38FBF0,  # from pl1d_sp7_tbl$677
    0x2293A0: 0x38FBF0,  # from pl1d_sp7_tbl$677
    0x229400: 0x38FBF0,  # from pl1d_sp7_tbl$677
    0x2294D0: 0x38FB10,  # from pl1d_sp_tbl$392
    0x2294F0: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x229530: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x229590: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x229600: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x229700: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x229860: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x229990: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x2299F0: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x229A90: 0x38FB10,  # from pl1d_sp_tbl$392
    0x229AB0: 0x38FC80,  # from pl1d_sp9_tbl$818
    0x229B00: 0x38FC80,  # from pl1d_sp9_tbl$818
    0x229B60: 0x38FC80,  # from pl1d_sp9_tbl$818
    0x229BB0: 0x38FC80,  # from pl1d_sp9_tbl$818
    0x229C00: 0x38FC80,  # from pl1d_sp9_tbl$818
    0x229C50: 0x38FC80,  # from pl1d_sp9_tbl$818
    0x229CA0: 0x38FB10,  # from pl1d_sp_tbl$392
    0x229D10: 0x38FB10,  # from pl1d_sp_tbl$392
    0x229D30: 0x38FCA0,  # from pl1d_spb_tbl$866
    0x229D50: 0x38FCA0,  # from pl1d_spb_tbl$866
    0x229DF0: 0x38FCA0,  # from pl1d_spb_tbl$866
    0x229EC0: 0x38FCA0,  # from pl1d_spb_tbl$866
    0x229F80: 0x38FCA0,  # from pl1d_spb_tbl$866
    0x22A070: 0x38FCB8,  # from pl1d_nage_tbl$916
    0x22A0D0: 0x38FCB8,  # from pl1d_nage_tbl$916
    0x22A1E0: 0x38FCB8,  # from pl1d_nage_tbl$916
    0x22A360: 0x38FC30,  # from pl1d_sp8_tbl$727
    0x22A390: 0x38FCD0,  # from pl1e_win_tbl$38
    0x22A3B0: 0x38FCD0,  # from pl1e_win_tbl$38
    0x22A3E0: 0x38FCD0,  # from pl1e_win_tbl$38
    0x22A560: 0x38FCD0,  # from pl1e_win_tbl$38
    0x22A570: 0x38FCD0,  # from pl1e_win_tbl$38
    0x22A660: 0x38FCE8,  # from pl1e_appear_tbl$108
    0x22A720: 0x38FCE8,  # from pl1e_appear_tbl$108
    0x22A770: 0x38FCE8,  # from pl1e_appear_tbl$108
    0x22A940: 0x38FCF8,  # from pl1e_nk_tbl$141
    0x22A9F0: 0x38FCF8,  # from pl1e_nk_tbl$141
    0x22AA50: 0x38FD08,  # from pl1e_sp_tbl$142
    0x22AB20: 0x38FD08,  # from pl1e_sp_tbl$142
    0x22B7A0: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22B810: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22B830: 0x38FD60,  # from pl1e_sp1_tbl$468
    0x22B890: 0x38FD60,  # from pl1e_sp1_tbl$468
    0x22B930: 0x38FD60,  # from pl1e_sp1_tbl$468
    0x22B9F0: 0x38FD60,  # from pl1e_sp1_tbl$468
    0x22BA50: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22BA70: 0x38FD70,  # from pl1e_sp2_tbl$504
    0x22BAD0: 0x38FD70,  # from pl1e_sp2_tbl$504
    0x22BB30: 0x38FD70,  # from pl1e_sp2_tbl$504
    0x22BBB0: 0x38FD70,  # from pl1e_sp2_tbl$504
    0x22BCF0: 0x38FD70,  # from pl1e_sp2_tbl$504
    0x22BD10: 0x38FD70,  # from pl1e_sp2_tbl$504
    0x22BD60: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22BD80: 0x38FD90,  # from pl1e_sp3_tbl$559
    0x22BDD0: 0x38FD90,  # from pl1e_sp3_tbl$559
    0x22BE20: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22BE40: 0x38FDA0,  # from pl1e_sp4_tbl$574
    0x22BE90: 0x38FDA0,  # from pl1e_sp4_tbl$574
    0x22BF30: 0x38FDA0,  # from pl1e_sp4_tbl$574
    0x22BFA0: 0x38FDA0,  # from pl1e_sp4_tbl$574
    0x22C040: 0x38FDA0,  # from pl1e_sp4_tbl$574
    0x22C080: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22C0A0: 0x38FDB8,  # from pl1e_sp5_tbl$609
    0x22C0F0: 0x38FDB8,  # from pl1e_sp5_tbl$609
    0x22C140: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22C160: 0x38FDD0,  # from pl1e_sp6_tbl$624
    0x22C1F0: 0x38FDD0,  # from pl1e_sp6_tbl$624
    0x22C270: 0x38FDD0,  # from pl1e_sp6_tbl$624
    0x22C2C0: 0x38FDD0,  # from pl1e_sp6_tbl$624
    0x22C6E0: 0x38FDD0,  # from pl1e_sp6_tbl$624
    0x22C760: 0x38FDD0,  # from pl1e_sp6_tbl$624
    0x22C7A0: 0x38FDD0,  # from pl1e_sp6_tbl$624
    0x22C800: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22C820: 0x38FE20,  # from pl1e_sp7_tbl$726
    0x22C8F0: 0x38FE20,  # from pl1e_sp7_tbl$726
    0x22C9A0: 0x38FE20,  # from pl1e_sp7_tbl$726
    0x22CA00: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22CA20: 0x38FE48,  # from pl1e_sp8_tbl$753
    0x22CAD0: 0x38FE48,  # from pl1e_sp8_tbl$753
    0x22CB80: 0x38FE48,  # from pl1e_sp8_tbl$753
    0x22CBC0: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22CBE0: 0x38FE60,  # from pl1e_sp9_tbl$778
    0x22CC20: 0x38FE60,  # from pl1e_sp9_tbl$778
    0x22CCD0: 0x38FE60,  # from pl1e_sp9_tbl$778
    0x22CD20: 0x38FE60,  # from pl1e_sp9_tbl$778
    0x22CD70: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22CD90: 0x38FE78,  # from pl1e_spa_tbl$812
    0x22CDF0: 0x38FE78,  # from pl1e_spa_tbl$812
    0x22CED0: 0x38FE78,  # from pl1e_spa_tbl$812
    0x22CFA0: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22CFC0: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D050: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D120: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D210: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D360: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D3C0: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D450: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D520: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D5C0: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D610: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D670: 0x38FE90,  # from pl1e_spb_tbl$859
    0x22D6C0: 0x38FD20,  # from pl1e_sp_tbl$454
    0x22D6E0: 0x38FED8,  # from pl1e_spc_tbl$969
    0x22D700: 0x38FED8,  # from pl1e_spc_tbl$969
    0x22D770: 0x38FED8,  # from pl1e_spc_tbl$969
    0x22D910: 0x38FEE8,  # from nage_ruten_tbl$1018
    0x22D9E0: 0x38FEE8,  # from nage_ruten_tbl$1018
    0x22DA50: 0x38FEE8,  # from nage_ruten_tbl$1018
    0x22DE30: 0x38FF40,  # from pl1f_win_tbl$42
    0x22DE60: 0x38FF40,  # from pl1f_win_tbl$42
    0x22DE90: 0x38FF40,  # from pl1f_win_tbl$42
    0x22DF40: 0x38FF40,  # from pl1f_win_tbl$42
    0x22DF70: 0x38FF50,  # from pl1f_appear_tbl$72
    0x22DFC0: 0x38FF50,  # from pl1f_appear_tbl$72
    0x22E050: 0x38FF50,  # from pl1f_appear_tbl$72
    0x22E180: 0x38FF60,  # from pl1f_np_tbl$99
    0x22E240: 0x38FF60,  # from pl1f_np_tbl$99
    0x22ED30: 0x38FF70,  # from pl1f_sp_tbl$345
    0x22ED50: 0x38FFA0,  # from pl1f_sp0_tbl$350
    0x22EE20: 0x38FFA0,  # from pl1f_sp0_tbl$350
    0x22EEE0: 0x38FFA0,  # from pl1f_sp0_tbl$350
    0x22EF30: 0x38FFA0,  # from pl1f_sp0_tbl$350
    0x22EFC0: 0x38FF70,  # from pl1f_sp_tbl$345
    0x22EFE0: 0x38FFB8,  # from pl1f_sp1_tbl$390
    0x22F030: 0x38FFB8,  # from pl1f_sp1_tbl$390
    0x22F090: 0x38FF70,  # from pl1f_sp_tbl$345
    0x22F100: 0x38FF70,  # from pl1f_sp_tbl$345
    0x22F150: 0x38FFD0,  # from pl1f_sp3_tbl$414
    0x22F170: 0x38FFD0,  # from pl1f_sp3_tbl$414
    0x22F210: 0x38FFD0,  # from pl1f_sp3_tbl$414
    0x22F280: 0x38FFD0,  # from pl1f_sp3_tbl$414
    0x22F2C0: 0x38FF70,  # from pl1f_sp_tbl$345
    0x22F2E0: 0x38FFF0,  # from pl1f_sp4_tbl$447
    0x22F360: 0x38FFF0,  # from pl1f_sp4_tbl$447
    0x22F380: 0x390000,  # from pl1f_sp41_tbl$458
    0x22F3D0: 0x390000,  # from pl1f_sp41_tbl$458
    0x22F430: 0x390000,  # from pl1f_sp41_tbl$458
    0x22F4F0: 0x38FFF0,  # from pl1f_sp4_tbl$447
    0x22F510: 0x390010,  # from pl1f_sp42_tbl$492
    0x22F560: 0x390010,  # from pl1f_sp42_tbl$492
    0x22F5D0: 0x390010,  # from pl1f_sp42_tbl$492
    0x22F690: 0x38FFF0,  # from pl1f_sp4_tbl$447
    0x22F6B0: 0x390020,  # from pl1f_sp43_tbl$528
    0x22F6F0: 0x390020,  # from pl1f_sp43_tbl$528
    0x22F770: 0x390020,  # from pl1f_sp43_tbl$528
    0x22F8E0: 0x38FF70,  # from pl1f_sp_tbl$345
    0x22F930: 0x390030,  # from pl1f_sp5_tbl$566
    0x22F9B0: 0x390030,  # from pl1f_sp5_tbl$566
    0x22F9D0: 0x390030,  # from pl1f_sp5_tbl$566
    0x22FA90: 0x390030,  # from pl1f_sp5_tbl$566
    0x22FB30: 0x390030,  # from pl1f_sp5_tbl$566
    0x22FBB0: 0x390030,  # from pl1f_sp5_tbl$566
    0x22FC40: 0x38FF70,  # from pl1f_sp_tbl$345
    0x22FC90: 0x390050,  # from pl1f_sp6_tbl$630
    0x22FCE0: 0x390050,  # from pl1f_sp6_tbl$630
    0x22FD60: 0x390050,  # from pl1f_sp6_tbl$630
    0x22FDD0: 0x390050,  # from pl1f_sp6_tbl$630
    0x22FEF0: 0x390050,  # from pl1f_sp6_tbl$630
    0x22FFA0: 0x390050,  # from pl1f_sp6_tbl$630
    0x2301D0: 0x390050,  # from pl1f_sp6_tbl$630
    0x230230: 0x390050,  # from pl1f_sp6_tbl$630
    0x2303E0: 0x38FF70,  # from pl1f_sp_tbl$345
    0x230400: 0x390080,  # from pl1f_sp7_tbl$746
    0x230460: 0x390080,  # from pl1f_sp7_tbl$746
    0x2304B0: 0x390080,  # from pl1f_sp7_tbl$746
    0x230600: 0x390080,  # from pl1f_sp7_tbl$746
    0x2306D0: 0x390080,  # from pl1f_sp7_tbl$746
    0x230720: 0x390080,  # from pl1f_sp7_tbl$746
    0x2307C0: 0x38FF70,  # from pl1f_sp_tbl$345
    0x230870: 0x3900B8,  # from pl1f_nage_tbl$827
    0x230900: 0x3900B8,  # from pl1f_nage_tbl$827
    0x2309E0: 0x3900D0,  # from pl20_win_tbl$42
    0x230A00: 0x3900D0,  # from pl20_win_tbl$42
    0x230A30: 0x3900D0,  # from pl20_win_tbl$42
    0x230A70: 0x3900D0,  # from pl20_win_tbl$42
    0x231D10: 0x3900F0,  # from pl20_sp_tbl$403
    0x231D30: 0x390130,  # from pl20_sp0_tbl$412
    0x231EB0: 0x390130,  # from pl20_sp0_tbl$412
    0x231FE0: 0x390130,  # from pl20_sp0_tbl$412
    0x232040: 0x390130,  # from pl20_sp0_tbl$412
    0x2320A0: 0x3900F0,  # from pl20_sp_tbl$403
    0x2320C0: 0x390140,  # from pl20_sp4_tbl$472
    0x232190: 0x390140,  # from pl20_sp4_tbl$472
    0x232200: 0x390140,  # from pl20_sp4_tbl$472
    0x232270: 0x390140,  # from pl20_sp4_tbl$472
    0x2322F0: 0x3900F0,  # from pl20_sp_tbl$403
    0x232310: 0x390160,  # from pl20_sp5_tbl$507
    0x232370: 0x390160,  # from pl20_sp5_tbl$507
    0x2323F0: 0x390160,  # from pl20_sp5_tbl$507
    0x232450: 0x3900F0,  # from pl20_sp_tbl$403
    0x232470: 0x3901A0,  # from pl20_sp6_tbl$530
    0x2324F0: 0x3901A0,  # from pl20_sp6_tbl$530
    0x232540: 0x3901A0,  # from pl20_sp6_tbl$530
    0x232590: 0x3901A0,  # from pl20_sp6_tbl$530
    0x2325E0: 0x3900F0,  # from pl20_sp_tbl$403
    0x232600: 0x3901C0,  # from pl20_sp7_tbl$560
    0x232680: 0x3901C0,  # from pl20_sp7_tbl$560
    0x2326D0: 0x3901C0,  # from pl20_sp7_tbl$560
    0x232720: 0x3901C0,  # from pl20_sp7_tbl$560
    0x2327C0: 0x3901C0,  # from pl20_sp7_tbl$560
    0x232810: 0x3900F0,  # from pl20_sp_tbl$403
    0x232830: 0x3901F0,  # from pl20_sp8_tbl$593
    0x2328A0: 0x3901F0,  # from pl20_sp8_tbl$593
    0x2328F0: 0x3901F0,  # from pl20_sp8_tbl$593
    0x2329C0: 0x3901F0,  # from pl20_sp8_tbl$593
    0x232AF0: 0x3901F0,  # from pl20_sp8_tbl$593
    0x232B30: 0x3901F0,  # from pl20_sp8_tbl$593
    0x232C00: 0x3900F0,  # from pl20_sp_tbl$403
    0x232C20: 0x390210,  # from pl20_spc_tbl$669
    0x232C70: 0x390210,  # from pl20_spc_tbl$669
    0x232CE0: 0x390210,  # from pl20_spc_tbl$669
    0x232D50: 0x390210,  # from pl20_spc_tbl$669
    0x233070: 0x390230,  # from pl21_win_tbl$42
    0x233090: 0x390230,  # from pl21_win_tbl$42
    0x2330C0: 0x390230,  # from pl21_win_tbl$42
    0x233170: 0x390230,  # from pl21_win_tbl$42
    0x2332A0: 0x390260,  # from pl21_appear_tbl$77
    0x2332F0: 0x390260,  # from pl21_appear_tbl$77
    0x233370: 0x390260,  # from pl21_appear_tbl$77
    0x2333E0: 0x390270,  # from vs09_appear_tbl$78
    0x233400: 0x390270,  # from vs09_appear_tbl$78
    0x233480: 0x390270,  # from vs09_appear_tbl$78
    0x2334F0: 0x390280,  # from vs1c_appear_tbl$79
    0x233510: 0x390280,  # from vs1c_appear_tbl$79
    0x2335A0: 0x390280,  # from vs1c_appear_tbl$79
    0x233600: 0x390290,  # from vs22_appear_tbl$80
    0x233620: 0x390290,  # from vs22_appear_tbl$80
    0x234370: 0x3902A0,  # from pl21_sp_tbl$469
    0x234390: 0x3902E0,  # from pl21_sp0_tbl$474
    0x2344A0: 0x3902E0,  # from pl21_sp0_tbl$474
    0x234540: 0x3902E0,  # from pl21_sp0_tbl$474
    0x2345C0: 0x3902E0,  # from pl21_sp0_tbl$474
    0x234650: 0x3902A0,  # from pl21_sp_tbl$469
    0x234670: 0x3902F8,  # from pl21_sp1_tbl$520
    0x2346C0: 0x3902F8,  # from pl21_sp1_tbl$520
    0x234720: 0x3902A0,  # from pl21_sp_tbl$469
    0x234740: 0x390310,  # from pl21_sp2_tbl$535
    0x2347B0: 0x390310,  # from pl21_sp2_tbl$535
    0x234890: 0x390310,  # from pl21_sp2_tbl$535
    0x234920: 0x3902A0,  # from pl21_sp_tbl$469
    0x234940: 0x390320,  # from pl21_sp3_tbl$564
    0x234990: 0x390320,  # from pl21_sp3_tbl$564
    0x234A10: 0x3902A0,  # from pl21_sp_tbl$469
    0x234A30: 0x390330,  # from pl21_sp4_tbl$579
    0x234A70: 0x390330,  # from pl21_sp4_tbl$579
    0x234AC0: 0x390330,  # from pl21_sp4_tbl$579
    0x234B10: 0x390330,  # from pl21_sp4_tbl$579
    0x234B90: 0x3902A0,  # from pl21_sp_tbl$469
    0x234BB0: 0x390340,  # from pl21_sp5_tbl$612
    0x234C20: 0x390340,  # from pl21_sp5_tbl$612
    0x234C70: 0x390340,  # from pl21_sp5_tbl$612
    0x234CF0: 0x390340,  # from pl21_sp5_tbl$612
    0x234D60: 0x390340,  # from pl21_sp5_tbl$612
    0x234DE0: 0x390340,  # from pl21_sp5_tbl$612
    0x234E70: 0x3902A0,  # from pl21_sp_tbl$469
    0x234FE0: 0x3902A0,  # from pl21_sp_tbl$469
    0x235000: 0x390360,  # from pl21_sp7_tbl$692
    0x235050: 0x390360,  # from pl21_sp7_tbl$692
    0x2350A0: 0x390360,  # from pl21_sp7_tbl$692
    0x2350F0: 0x390360,  # from pl21_sp7_tbl$692
    0x235130: 0x390360,  # from pl21_sp7_tbl$692
    0x2351C0: 0x390360,  # from pl21_sp7_tbl$692
    0x235230: 0x390360,  # from pl21_sp7_tbl$692
    0x2352C0: 0x3902A0,  # from pl21_sp_tbl$469
    0x2352E0: 0x390380,  # from pl21_sp8_tbl$746
    0x235380: 0x390380,  # from pl21_sp8_tbl$746
    0x235430: 0x390380,  # from pl21_sp8_tbl$746
    0x235480: 0x3902A0,  # from pl21_sp_tbl$469
    0x2354A0: 0x390390,  # from pl21_spa_tbl$776
    0x235590: 0x390390,  # from pl21_spa_tbl$776
    0x235630: 0x3902A0,  # from pl21_sp_tbl$469
    0x235650: 0x3903A0,  # from pl21_spb_tbl$798
    0x2356B0: 0x3903A0,  # from pl21_spb_tbl$798
    0x235710: 0x3903A0,  # from pl21_spb_tbl$798
    0x235780: 0x3903A0,  # from pl21_spb_tbl$798
    0x235800: 0x3903A0,  # from pl21_spb_tbl$798
    0x235930: 0x3903A0,  # from pl21_spb_tbl$798
    0x2359A0: 0x3903A0,  # from pl21_spb_tbl$798
    0x235A40: 0x3903A0,  # from pl21_spb_tbl$798
    0x235C80: 0x3903A0,  # from pl21_spb_tbl$798
    0x235CE0: 0x3902A0,  # from pl21_sp_tbl$469
    0x235D00: 0x3903F0,  # from pl21_spc_tbl$895
    0x235D40: 0x3903F0,  # from pl21_spc_tbl$895
    0x235D90: 0x3903F0,  # from pl21_spc_tbl$895
    0x235DE0: 0x3903F0,  # from pl21_spc_tbl$895
    0x235EC0: 0x390410,  # from pl21_nage_tbl$929
    0x235F20: 0x390410,  # from pl21_nage_tbl$929
    0x235F90: 0x390410,  # from pl21_nage_tbl$929
    0x236020: 0x390410,  # from pl21_nage_tbl$929
    0x2360C0: 0x390420,  # from pl22_win_tbl$42
    0x2360E0: 0x390420,  # from pl22_win_tbl$42
    0x236110: 0x390420,  # from pl22_win_tbl$42
    0x236140: 0x390420,  # from pl22_win_tbl$42
    0x2361C0: 0x390440,  # from pl22_appear_tbl$66
    0x2362B0: 0x390440,  # from pl22_appear_tbl$66
    0x236350: 0x390440,  # from pl22_appear_tbl$66
    0x2363B0: 0x390440,  # from pl22_appear_tbl$66
    0x236410: 0x390450,  # from vs14_appear_tbl$67
    0x236430: 0x390450,  # from vs14_appear_tbl$67
    0x236660: 0x390480,  # from pl22_nk_tbl$143
    0x236710: 0x390480,  # from pl22_nk_tbl$143
    0x236760: 0x390480,  # from pl22_nk_tbl$143
    0x236820: 0x390490,  # from pl22_sk_tbl$145
    0x2368B0: 0x390490,  # from pl22_sk_tbl$145
    0x237240: 0x3904A0,  # from pl22_sp_tbl$411
    0x237260: 0x3904D0,  # from pl22_sp0_tbl$416
    0x237310: 0x3904D0,  # from pl22_sp0_tbl$416
    0x237370: 0x3904D0,  # from pl22_sp0_tbl$416
    0x2373D0: 0x3904D0,  # from pl22_sp0_tbl$416
    0x237480: 0x3904A0,  # from pl22_sp_tbl$411
    0x237590: 0x3904A0,  # from pl22_sp_tbl$411
    0x2375B0: 0x3904F0,  # from pl22_sp2_tbl$477
    0x237670: 0x3904F0,  # from pl22_sp2_tbl$477
    0x2376A0: 0x3904F0,  # from pl22_sp2_tbl$477
    0x237770: 0x3904F0,  # from pl22_sp2_tbl$477
    0x237800: 0x3904A0,  # from pl22_sp_tbl$411
    0x237820: 0x390510,  # from pl22_sp3_tbl$524
    0x237870: 0x390510,  # from pl22_sp3_tbl$524
    0x2378C0: 0x390510,  # from pl22_sp3_tbl$524
    0x237910: 0x390510,  # from pl22_sp3_tbl$524
    0x2379D0: 0x3904A0,  # from pl22_sp_tbl$411
    0x2379F0: 0x390520,  # from pl22_sp4_tbl$561
    0x237A40: 0x390520,  # from pl22_sp4_tbl$561
    0x237AA0: 0x390520,  # from pl22_sp4_tbl$561
    0x237B20: 0x390520,  # from pl22_sp4_tbl$561
    0x237BB0: 0x390520,  # from pl22_sp4_tbl$561
    0x237CF0: 0x390520,  # from pl22_sp4_tbl$561
    0x237D40: 0x390520,  # from pl22_sp4_tbl$561
    0x237DB0: 0x390520,  # from pl22_sp4_tbl$561
    0x237E60: 0x3904A0,  # from pl22_sp_tbl$411
    0x237ED0: 0x3904A0,  # from pl22_sp_tbl$411
    0x237EF0: 0x390550,  # from pl22_sp6_tbl$652
    0x237F70: 0x390550,  # from pl22_sp6_tbl$652
    0x238020: 0x390550,  # from pl22_sp6_tbl$652
    0x238290: 0x390550,  # from pl22_sp6_tbl$652
    0x2382D0: 0x3904A0,  # from pl22_sp_tbl$411
    0x2382F0: 0x390580,  # from pl22_sp7_tbl$722
    0x238340: 0x390580,  # from pl22_sp7_tbl$722
    0x238430: 0x390580,  # from pl22_sp7_tbl$722
    0x2384F0: 0x3904A0,  # from pl22_sp_tbl$411
    0x238510: 0x390590,  # from pl22_sp8_tbl$752
    0x238560: 0x390590,  # from pl22_sp8_tbl$752
    0x2385B0: 0x390590,  # from pl22_sp8_tbl$752
    0x238610: 0x390590,  # from pl22_sp8_tbl$752
    0x2386A0: 0x390590,  # from pl22_sp8_tbl$752
    0x238720: 0x3904A0,  # from pl22_sp_tbl$411
    0x238740: 0x3905B0,  # from pl22_sp9_tbl$794
    0x238780: 0x3905B0,  # from pl22_sp9_tbl$794
    0x2387E0: 0x3905B0,  # from pl22_sp9_tbl$794
    0x238830: 0x3905B0,  # from pl22_sp9_tbl$794
    0x238930: 0x3905C8,  # from pl22_nage_tbl$825
    0x238960: 0x3905C8,  # from pl22_nage_tbl$825
    0x2389B0: 0x3905C8,  # from pl22_nage_tbl$825
    0x2389F0: 0x3905E0,  # from pl22_K_nage_tbl$826
    0x238A40: 0x3905E0,  # from pl22_K_nage_tbl$826
    0x238B40: 0x3905E0,  # from pl22_K_nage_tbl$826
    0x238C00: 0x3905F0,  # from pl23_win_tbl$42
    0x238C20: 0x3905F0,  # from pl23_win_tbl$42
    0x238C50: 0x3905F0,  # from pl23_win_tbl$42
    0x238C80: 0x3905F0,  # from pl23_win_tbl$42
    0x238CD0: 0x3905F0,  # from pl23_win_tbl$42
    0x238DC0: 0x390620,  # from pl23_appear_tbl$75
    0x238E10: 0x390620,  # from pl23_appear_tbl$75
    0x238E50: 0x390620,  # from pl23_appear_tbl$75
    0x238EB0: 0x390630,  # from vs04_appear_tbl$76
    0x238F20: 0x390630,  # from vs04_appear_tbl$76
    0x2390A0: 0x390630,  # from vs04_appear_tbl$76
    0x239140: 0x390650,  # from vs27_appear_tbl$77
    0x239160: 0x390650,  # from vs27_appear_tbl$77
    0x2391D0: 0x390650,  # from vs27_appear_tbl$77
    0x239E60: 0x390670,  # from pl23_sp_tbl$399
    0x239E80: 0x390698,  # from pl23_sp0_tbl$404
    0x239F50: 0x390698,  # from pl23_sp0_tbl$404
    0x239FE0: 0x390670,  # from pl23_sp_tbl$399
    0x23A000: 0x3906B0,  # from pl23_sp1_tbl$429
    0x23A050: 0x3906B0,  # from pl23_sp1_tbl$429
    0x23A160: 0x3906B0,  # from pl23_sp1_tbl$429
    0x23A200: 0x390670,  # from pl23_sp_tbl$399
    0x23A220: 0x3906C0,  # from pl23_sp2_tbl$457
    0x23A2C0: 0x3906C0,  # from pl23_sp2_tbl$457
    0x23A320: 0x3906C0,  # from pl23_sp2_tbl$457
    0x23A370: 0x3906C0,  # from pl23_sp2_tbl$457
    0x23A410: 0x390670,  # from pl23_sp_tbl$399
    0x23A430: 0x3906D8,  # from pl23_sp3_tbl$490
    0x23A480: 0x3906D8,  # from pl23_sp3_tbl$490
    0x23A590: 0x390670,  # from pl23_sp_tbl$399
    0x23A5B0: 0x3906E8,  # from pl23_sp4_tbl$516
    0x23A610: 0x3906E8,  # from pl23_sp4_tbl$516
    0x23A710: 0x3906E8,  # from pl23_sp4_tbl$516
    0x23A7E0: 0x390670,  # from pl23_sp_tbl$399
    0x23A830: 0x390700,  # from pl23_sp5_tbl$554
    0x23A890: 0x390700,  # from pl23_sp5_tbl$554
    0x23A8F0: 0x390700,  # from pl23_sp5_tbl$554
    0x23A940: 0x390700,  # from pl23_sp5_tbl$554
    0x23A9F0: 0x390700,  # from pl23_sp5_tbl$554
    0x23AAA0: 0x390700,  # from pl23_sp5_tbl$554
    0x23AB10: 0x390700,  # from pl23_sp5_tbl$554
    0x23AB60: 0x390670,  # from pl23_sp_tbl$399
    0x23AB80: 0x390720,  # from pl23_sp6_tbl$616
    0x23ABD0: 0x390720,  # from pl23_sp6_tbl$616
    0x23AC30: 0x390720,  # from pl23_sp6_tbl$616
    0x23AC80: 0x390720,  # from pl23_sp6_tbl$616
    0x23AD20: 0x390720,  # from pl23_sp6_tbl$616
    0x23AD70: 0x390720,  # from pl23_sp6_tbl$616
    0x23ADD0: 0x390720,  # from pl23_sp6_tbl$616
    0x23AE50: 0x390670,  # from pl23_sp_tbl$399
    0x23AE70: 0x390740,  # from pl23_sp7_tbl$672
    0x23AEC0: 0x390740,  # from pl23_sp7_tbl$672
    0x23AF20: 0x390670,  # from pl23_sp_tbl$399
    0x23B000: 0x390750,  # from pl23_nage_tbl$705
    0x23B050: 0x390750,  # from pl23_nage_tbl$705
    0x23B1D0: 0x390750,  # from pl23_nage_tbl$705
    0x23B210: 0x390750,  # from pl23_nage_tbl$705
    0x23B260: 0x390750,  # from pl23_nage_tbl$705
    0x23B370: 0x390770,  # from pl24_win_tbl$42
    0x23B390: 0x390770,  # from pl24_win_tbl$42
    0x23B3C0: 0x390770,  # from pl24_win_tbl$42
    0x23B3E0: 0x390770,  # from pl24_win_tbl$42
    0x23B4F0: 0x390770,  # from pl24_win_tbl$42
    0x23B5D0: 0x390788,  # from pl24_appear_tbl$86
    0x23B620: 0x390788,  # from pl24_appear_tbl$86
    0x23B670: 0x390788,  # from pl24_appear_tbl$86
    0x23B760: 0x3907A0,  # from vs28_appear_tbl$88
    0x23B780: 0x3907A0,  # from vs28_appear_tbl$88
    0x23B7D0: 0x3907A0,  # from vs28_appear_tbl$88
    0x23B820: 0x3907A0,  # from vs28_appear_tbl$88
    0x23B960: 0x3907C0,  # from pl24_np_tbl$155
    0x23B9F0: 0x3907C0,  # from pl24_np_tbl$155
    0x23BA00: 0x3907C0,  # from pl24_np_tbl$155
    0x23BAF0: 0x3907C0,  # from pl24_np_tbl$155
    0x23BBB0: 0x3907C0,  # from pl24_np_tbl$155
    0x23BD30: 0x3907C0,  # from pl24_np_tbl$155
    0x23BD90: 0x3907C0,  # from pl24_np_tbl$155
    0x23BDD0: 0x3907E0,  # from pl24_nk_tbl$156
    0x23BEA0: 0x3907E0,  # from pl24_nk_tbl$156
    0x23BEB0: 0x3907E0,  # from pl24_nk_tbl$156
    0x23CC30: 0x3907F0,  # from pl24_sp_tbl$539
    0x23CC50: 0x390820,  # from pl24_sp0_tbl$544
    0x23CD00: 0x390820,  # from pl24_sp0_tbl$544
    0x23CD80: 0x3907F0,  # from pl24_sp_tbl$539
    0x23CDA0: 0x390830,  # from pl24_sp1_tbl$568
    0x23CE60: 0x390830,  # from pl24_sp1_tbl$568
    0x23D060: 0x390830,  # from pl24_sp1_tbl$568
    0x23D0C0: 0x390830,  # from pl24_sp1_tbl$568
    0x23D160: 0x390830,  # from pl24_sp1_tbl$568
    0x23D220: 0x390830,  # from pl24_sp1_tbl$568
    0x23D2C0: 0x390830,  # from pl24_sp1_tbl$568
    0x23D380: 0x390830,  # from pl24_sp1_tbl$568
    0x23D420: 0x390830,  # from pl24_sp1_tbl$568
    0x23D4A0: 0x390830,  # from pl24_sp1_tbl$568
    0x23D540: 0x390830,  # from pl24_sp1_tbl$568
    0x23D610: 0x390830,  # from pl24_sp1_tbl$568
    0x23D6B0: 0x390830,  # from pl24_sp1_tbl$568
    0x23D730: 0x390830,  # from pl24_sp1_tbl$568
    0x23D8E0: 0x3907F0,  # from pl24_sp_tbl$539
    0x23D900: 0x390870,  # from pl24_sp2_tbl$744
    0x23D920: 0x390870,  # from pl24_sp2_tbl$744
    0x23DA80: 0x390870,  # from pl24_sp2_tbl$744
    0x23DB10: 0x390870,  # from pl24_sp2_tbl$744
    0x23DBC0: 0x390870,  # from pl24_sp2_tbl$744
    0x23DC50: 0x390870,  # from pl24_sp2_tbl$744
    0x23DD20: 0x390870,  # from pl24_sp2_tbl$744
    0x23DDD0: 0x390870,  # from pl24_sp2_tbl$744
    0x23DE50: 0x390870,  # from pl24_sp2_tbl$744
    0x23DF30: 0x3907F0,  # from pl24_sp_tbl$539
    0x23DF50: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E0D0: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E1D0: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E250: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E290: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E330: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E3B0: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E450: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E580: 0x3908A0,  # from pl24_sp3_tbl$838
    0x23E5D0: 0x3907F0,  # from pl24_sp_tbl$539
    0x23E5F0: 0x3908D0,  # from pl24_sp4_tbl$933
    0x23E650: 0x3908D0,  # from pl24_sp4_tbl$933
    0x23E6E0: 0x3908D0,  # from pl24_sp4_tbl$933
    0x23E760: 0x3908D0,  # from pl24_sp4_tbl$933
    0x23E7E0: 0x3907F0,  # from pl24_sp_tbl$539
    0x23E800: 0x3908F0,  # from pl24_sp5_tbl$970
    0x23E850: 0x3908F0,  # from pl24_sp5_tbl$970
    0x23E8A0: 0x3908F0,  # from pl24_sp5_tbl$970
    0x23E910: 0x3908F0,  # from pl24_sp5_tbl$970
    0x23E9E0: 0x3908F0,  # from pl24_sp5_tbl$970
    0x23EA60: 0x3907F0,  # from pl24_sp_tbl$539
    0x23EA80: 0x390910,  # from pl24_sp6_tbl$1011
    0x23EB00: 0x390910,  # from pl24_sp6_tbl$1011
    0x23EB90: 0x390910,  # from pl24_sp6_tbl$1011
    0x23EBE0: 0x390910,  # from pl24_sp6_tbl$1011
    0x23EDD0: 0x390910,  # from pl24_sp6_tbl$1011
    0x23EF00: 0x390910,  # from pl24_sp6_tbl$1011
    0x23EFB0: 0x390910,  # from pl24_sp6_tbl$1011
    0x23F090: 0x390910,  # from pl24_sp6_tbl$1011
    0x23F200: 0x390910,  # from pl24_sp6_tbl$1011
    0x23F2A0: 0x390910,  # from pl24_sp6_tbl$1011
    0x23F440: 0x390910,  # from pl24_sp6_tbl$1011
    0x23F510: 0x390910,  # from pl24_sp6_tbl$1011
    0x23F590: 0x3907F0,  # from pl24_sp_tbl$539
    0x23F5B0: 0x390950,  # from pl24_sp7_tbl$1162
    0x23F600: 0x390950,  # from pl24_sp7_tbl$1162
    0x23F650: 0x390950,  # from pl24_sp7_tbl$1162
    0x23F6A0: 0x390950,  # from pl24_sp7_tbl$1162
    0x23F720: 0x390950,  # from pl24_sp7_tbl$1162
    0x23F800: 0x390950,  # from pl24_sp7_tbl$1162
    0x23F8A0: 0x390950,  # from pl24_sp7_tbl$1162
    0x23F910: 0x3907F0,  # from pl24_sp_tbl$539
    0x23F930: 0x390970,  # from pl24_sp8_tbl$1224
    0x23F990: 0x390970,  # from pl24_sp8_tbl$1224
    0x23FA00: 0x3907F0,  # from pl24_sp_tbl$539
    0x23FA20: 0x390980,  # from pl24_sp9_tbl$1242
    0x23FA50: 0x390980,  # from pl24_sp9_tbl$1242
    0x23FAE0: 0x390980,  # from pl24_sp9_tbl$1242
    0x23FB60: 0x390980,  # from pl24_sp9_tbl$1242
    0x23FBE0: 0x3907F0,  # from pl24_sp_tbl$539
    0x23FC00: 0x3909A0,  # from pl24_spa_tbl$1275
    0x23FCA0: 0x3909A0,  # from pl24_spa_tbl$1275
    0x23FE00: 0x3909A0,  # from pl24_spa_tbl$1275
    0x23FE60: 0x3909A0,  # from pl24_spa_tbl$1275
    0x23FED0: 0x3909A0,  # from pl24_spa_tbl$1275
    0x23FF40: 0x3909A0,  # from pl24_spa_tbl$1275
    0x240160: 0x3909C0,  # from pl24_nage_tbl00$1377
    0x240180: 0x3909C0,  # from pl24_nage_tbl00$1377
    0x2401D0: 0x3909D0,  # from pl24_nage_tbl10$1378
    0x240220: 0x3909D0,  # from pl24_nage_tbl10$1378
    0x240310: 0x3909D0,  # from pl24_nage_tbl10$1378
    0x240360: 0x3909D0,  # from pl24_nage_tbl10$1378
    0x240400: 0x3909E0,  # from pl25_win_tbl$42
    0x240420: 0x3909E0,  # from pl25_win_tbl$42
    0x240450: 0x3909E0,  # from pl25_win_tbl$42
    0x2404E0: 0x3909E0,  # from pl25_win_tbl$42
    0x240540: 0x390A00,  # from pl25_appear_tbl$72
    0x2405A0: 0x390A00,  # from pl25_appear_tbl$72
    0x2405F0: 0x390A00,  # from pl25_appear_tbl$72
    0x2407D0: 0x390A10,  # from pl25_nk_tbl$98
    0x240860: 0x390A10,  # from pl25_nk_tbl$98
    0x240870: 0x390A20,  # from pl25_sk_tbl$100
    0x240980: 0x390A20,  # from pl25_sk_tbl$100
    0x240A40: 0x390A20,  # from pl25_sk_tbl$100
    0x2416A0: 0x390A30,  # from pl25_sp_tbl$407
    0x2416C0: 0x390A60,  # from pl25_sp0_tbl$412
    0x241710: 0x390A60,  # from pl25_sp0_tbl$412
    0x241760: 0x390A30,  # from pl25_sp_tbl$407
    0x241780: 0x390A70,  # from pl25_sp1_tbl$427
    0x2417D0: 0x390A70,  # from pl25_sp1_tbl$427
    0x241820: 0x390A70,  # from pl25_sp1_tbl$427
    0x241860: 0x390A30,  # from pl25_sp_tbl$407
    0x241880: 0x390A80,  # from pl25_sp2_tbl$448
    0x2418D0: 0x390A80,  # from pl25_sp2_tbl$448
    0x2419A0: 0x390A80,  # from pl25_sp2_tbl$448
    0x241A20: 0x390A30,  # from pl25_sp_tbl$407
    0x241A40: 0x390A90,  # from pl25_sp3_tbl$471
    0x241A90: 0x390A90,  # from pl25_sp3_tbl$471
    0x241B50: 0x390A90,  # from pl25_sp3_tbl$471
    0x241BF0: 0x390A30,  # from pl25_sp_tbl$407
    0x241C10: 0x390AA0,  # from pl25_sp4_tbl$498
    0x241CE0: 0x390AA0,  # from pl25_sp4_tbl$498
    0x241E30: 0x390AA0,  # from pl25_sp4_tbl$498
    0x241EF0: 0x390AA0,  # from pl25_sp4_tbl$498
    0x242000: 0x390A30,  # from pl25_sp_tbl$407
    0x242020: 0x390AC0,  # from pl25_sp5_tbl$556
    0x242060: 0x390AC0,  # from pl25_sp5_tbl$556
    0x2420B0: 0x390AC0,  # from pl25_sp5_tbl$556
    0x242100: 0x390AC0,  # from pl25_sp5_tbl$556
    0x242270: 0x390A30,  # from pl25_sp_tbl$407
    0x242290: 0x390AE0,  # from pl25_sp6_tbl$587
    0x2422E0: 0x390AE0,  # from pl25_sp6_tbl$587
    0x242340: 0x390AE0,  # from pl25_sp6_tbl$587
    0x242390: 0x390AE0,  # from pl25_sp6_tbl$587
    0x242420: 0x390AE0,  # from pl25_sp6_tbl$587
    0x2424A0: 0x390AE0,  # from pl25_sp6_tbl$587
    0x242540: 0x390AE0,  # from pl25_sp6_tbl$587
    0x242600: 0x390A30,  # from pl25_sp_tbl$407
    0x242620: 0x390B00,  # from pl25_sp7_tbl$640
    0x242690: 0x390B00,  # from pl25_sp7_tbl$640
    0x2426E0: 0x390B00,  # from pl25_sp7_tbl$640
    0x242730: 0x390B00,  # from pl25_sp7_tbl$640
    0x242800: 0x390B00,  # from pl25_sp7_tbl$640
    0x2428F0: 0x390B00,  # from pl25_sp7_tbl$640
    0x242A60: 0x390B00,  # from pl25_sp7_tbl$640
    0x242AB0: 0x390B00,  # from pl25_sp7_tbl$640
    0x242BE0: 0x390B00,  # from pl25_sp7_tbl$640
    0x242C60: 0x390A30,  # from pl25_sp_tbl$407
    0x242D70: 0x390A30,  # from pl25_sp_tbl$407
    0x242D90: 0x390B30,  # from pl25_sp9_tbl$748
    0x242DE0: 0x390B30,  # from pl25_sp9_tbl$748
    0x242E30: 0x390B30,  # from pl25_sp9_tbl$748
    0x242E80: 0x390B30,  # from pl25_sp9_tbl$748
    0x242ED0: 0x390B30,  # from pl25_sp9_tbl$748
    0x242F70: 0x390A30,  # from pl25_sp_tbl$407
    0x242F90: 0x390B50,  # from pl25_spa_tbl$786
    0x242FB0: 0x390B50,  # from pl25_spa_tbl$786
    0x243040: 0x390B50,  # from pl25_spa_tbl$786
    0x243100: 0x390A30,  # from pl25_sp_tbl$407
    0x243120: 0x390B60,  # from pl25_spb_tbl$813
    0x243170: 0x390B60,  # from pl25_spb_tbl$813
    0x2431D0: 0x390B60,  # from pl25_spb_tbl$813
    0x243220: 0x390B60,  # from pl25_spb_tbl$813
    0x2432B0: 0x390B60,  # from pl25_spb_tbl$813
    0x2433B0: 0x390B60,  # from pl25_spb_tbl$813
    0x2434E0: 0x390B80,  # from pl25_nage_tbl$866
    0x243540: 0x390B80,  # from pl25_nage_tbl$866
    0x2435E0: 0x390B80,  # from pl25_nage_tbl$866
    0x243680: 0x390B90,  # from pl26_win_tbl$42
    0x2436A0: 0x390B90,  # from pl26_win_tbl$42
    0x2436D0: 0x390B90,  # from pl26_win_tbl$42
    0x243700: 0x390B90,  # from pl26_win_tbl$42
    0x243730: 0x390BB0,  # from pl26_appear_tbl$66
    0x2437C0: 0x390BB0,  # from pl26_appear_tbl$66
    0x243800: 0x390BB0,  # from pl26_appear_tbl$66
    0x2439C0: 0x390BC0,  # from pl26_np_tbl$98
    0x243A60: 0x390BC0,  # from pl26_np_tbl$98
    0x243A70: 0x390BC0,  # from pl26_np_tbl$98
    0x243B40: 0x390BD0,  # from pl26_nk_tbl$99
    0x243C00: 0x390BD0,  # from pl26_nk_tbl$99
    0x243C10: 0x390BD0,  # from pl26_nk_tbl$99
    0x244A30: 0x390BF0,  # from pl26_sp_tbl$439
    0x244A50: 0x390C20,  # from pl26_sp0_tbl$444
    0x244AA0: 0x390C20,  # from pl26_sp0_tbl$444
    0x244B00: 0x390BF0,  # from pl26_sp_tbl$439
    0x244B20: 0x390C30,  # from pl26_sp1_tbl$459
    0x244C00: 0x390C30,  # from pl26_sp1_tbl$459
    0x244D90: 0x390C30,  # from pl26_sp1_tbl$459
    0x244E10: 0x390C30,  # from pl26_sp1_tbl$459
    0x244EB0: 0x390C30,  # from pl26_sp1_tbl$459
    0x244F40: 0x390BF0,  # from pl26_sp_tbl$439
    0x244F60: 0x390C50,  # from pl26_sp2_tbl$534
    0x244FB0: 0x390C50,  # from pl26_sp2_tbl$534
    0x245080: 0x390C50,  # from pl26_sp2_tbl$534
    0x245110: 0x390C50,  # from pl26_sp2_tbl$534
    0x245180: 0x390C50,  # from pl26_sp2_tbl$534
    0x2451D0: 0x390BF0,  # from pl26_sp_tbl$439
    0x2451F0: 0x390C70,  # from pl26_sp3_tbl$579
    0x245300: 0x390C70,  # from pl26_sp3_tbl$579
    0x245320: 0x390C70,  # from pl26_sp3_tbl$579
    0x245400: 0x390C70,  # from pl26_sp3_tbl$579
    0x245460: 0x390BF0,  # from pl26_sp_tbl$439
    0x245480: 0x390C80,  # from pl26_sp4_tbl$623
    0x2454A0: 0x390C80,  # from pl26_sp4_tbl$623
    0x245570: 0x390C80,  # from pl26_sp4_tbl$623
    0x2455D0: 0x390C80,  # from pl26_sp4_tbl$623
    0x245620: 0x390BF0,  # from pl26_sp_tbl$439
    0x245640: 0x390C90,  # from pl26_sp5_tbl$654
    0x245660: 0x390C90,  # from pl26_sp5_tbl$654
    0x245740: 0x390C90,  # from pl26_sp5_tbl$654
    0x245860: 0x390BF0,  # from pl26_sp_tbl$439
    0x2458D0: 0x390CA0,  # from pl26_sp6_tbl$691
    0x2459A0: 0x390CA0,  # from pl26_sp6_tbl$691
    0x245A20: 0x390CA0,  # from pl26_sp6_tbl$691
    0x245AC0: 0x390CA0,  # from pl26_sp6_tbl$691
    0x245C10: 0x390CA0,  # from pl26_sp6_tbl$691
    0x245C50: 0x390CA0,  # from pl26_sp6_tbl$691
    0x245CF0: 0x390BF0,  # from pl26_sp_tbl$439
    0x245D10: 0x390CC0,  # from pl26_sp7_tbl$778
    0x245DC0: 0x390CC0,  # from pl26_sp7_tbl$778
    0x245F30: 0x390CC0,  # from pl26_sp7_tbl$778
    0x245F80: 0x390CC0,  # from pl26_sp7_tbl$778
    0x246020: 0x390CC0,  # from pl26_sp7_tbl$778
    0x246190: 0x390CC0,  # from pl26_sp7_tbl$778
    0x2461D0: 0x390BF0,  # from pl26_sp_tbl$439
    0x2461F0: 0x390CE0,  # from pl26_sp8_tbl$867
    0x246230: 0x390CE0,  # from pl26_sp8_tbl$867
    0x246280: 0x390CE0,  # from pl26_sp8_tbl$867
    0x246350: 0x390CE0,  # from pl26_sp8_tbl$867
    0x246400: 0x390CE0,  # from pl26_sp8_tbl$867
    0x2465A0: 0x390CE0,  # from pl26_sp8_tbl$867
    0x246600: 0x390BF0,  # from pl26_sp_tbl$439
    0x246670: 0x390BF0,  # from pl26_sp_tbl$439
    0x246690: 0x390D00,  # from pl26_spa_tbl$939
    0x246700: 0x390D00,  # from pl26_spa_tbl$939
    0x246760: 0x390D00,  # from pl26_spa_tbl$939
    0x2467E0: 0x390D00,  # from pl26_spa_tbl$939
    0x246880: 0x390D00,  # from pl26_spa_tbl$939
    0x246980: 0x390D18,  # from pl26_nage_tbl$988
    0x246A00: 0x390D18,  # from pl26_nage_tbl$988
    0x246AA0: 0x390D18,  # from pl26_nage_tbl$988
    0x246AF0: 0x390D30,  # from pl26_jnage_tbl$989
    0x246B10: 0x390D30,  # from pl26_jnage_tbl$989
    0x246B90: 0x390D30,  # from pl26_jnage_tbl$989
    0x246C10: 0x390D30,  # from pl26_jnage_tbl$989
    0x246C80: 0x390D40,  # from pl27_win_tbl$42
    0x246CA0: 0x390D40,  # from pl27_win_tbl$42
    0x246CD0: 0x390D40,  # from pl27_win_tbl$42
    0x246D00: 0x390D40,  # from pl27_win_tbl$42
    0x246DC0: 0x390D60,  # from pl27_appear_tbl$66
    0x246E50: 0x390D60,  # from pl27_appear_tbl$66
    0x246EE0: 0x390D60,  # from pl27_appear_tbl$66
    0x246FA0: 0x390D60,  # from pl27_appear_tbl$66
    0x247010: 0x390D60,  # from pl27_appear_tbl$66
    0x247070: 0x390D60,  # from pl27_appear_tbl$66
    0x2470D0: 0x390D78,  # from vs15_appear_tbl$67
    0x2470F0: 0x390D78,  # from vs15_appear_tbl$67
    0x247130: 0x390D78,  # from vs15_appear_tbl$67
    0x2471B0: 0x390D90,  # from vs23_appear_tbl$68
    0x2471D0: 0x390D90,  # from vs23_appear_tbl$68
    0x247220: 0x390D90,  # from vs23_appear_tbl$68
    0x247270: 0x390D90,  # from vs23_appear_tbl$68
    0x2473B0: 0x390DA8,  # from pl27_np_tbl$171
    0x2474C0: 0x390DA8,  # from pl27_np_tbl$171
    0x2474D0: 0x390DA8,  # from pl27_np_tbl$171
    0x2475A0: 0x390DB8,  # from pl27_nk_tbl$172
    0x2476C0: 0x390DB8,  # from pl27_nk_tbl$172
    0x2476D0: 0x390DB8,  # from pl27_nk_tbl$172
    0x247720: 0x390DC8,  # from pl27_sp_tbl$173
    0x2477F0: 0x390DC8,  # from pl27_sp_tbl$173
    0x247800: 0x390DC8,  # from pl27_sp_tbl$173
    0x248250: 0x390DE0,  # from pl27_sp_tbl$469
    0x248270: 0x390E10,  # from pl27_sp0_tbl$474
    0x2482D0: 0x390E10,  # from pl27_sp0_tbl$474
    0x248320: 0x390E10,  # from pl27_sp0_tbl$474
    0x248450: 0x390DE0,  # from pl27_sp_tbl$469
    0x2485A0: 0x390DE0,  # from pl27_sp_tbl$469
    0x2485C0: 0x390E20,  # from pl27_sp2_tbl$530
    0x2485E0: 0x390E20,  # from pl27_sp2_tbl$530
    0x2486A0: 0x390E20,  # from pl27_sp2_tbl$530
    0x2487C0: 0x390E20,  # from pl27_sp2_tbl$530
    0x248800: 0x390DE0,  # from pl27_sp_tbl$469
    0x248870: 0x390DE0,  # from pl27_sp_tbl$469
    0x2488E0: 0x390DE0,  # from pl27_sp_tbl$469
    0x248950: 0x390DE0,  # from pl27_sp_tbl$469
    0x248970: 0x390E40,  # from pl27_sp6_tbl$595
    0x2489B0: 0x390E40,  # from pl27_sp6_tbl$595
    0x248A00: 0x390E40,  # from pl27_sp6_tbl$595
    0x248AC0: 0x390E40,  # from pl27_sp6_tbl$595
    0x248BB0: 0x390E40,  # from pl27_sp6_tbl$595
    0x248C30: 0x390E40,  # from pl27_sp6_tbl$595
    0x248C70: 0x390E40,  # from pl27_sp6_tbl$595
    0x248EA0: 0x390E40,  # from pl27_sp6_tbl$595
    0x248EF0: 0x390E40,  # from pl27_sp6_tbl$595
    0x248F70: 0x390E40,  # from pl27_sp6_tbl$595
    0x248FB0: 0x390E40,  # from pl27_sp6_tbl$595
    0x249000: 0x390E40,  # from pl27_sp6_tbl$595
    0x249110: 0x390E40,  # from pl27_sp6_tbl$595
    0x249150: 0x390DE0,  # from pl27_sp_tbl$469
    0x249170: 0x390E80,  # from pl27_sp7_tbl$719
    0x2491B0: 0x390E80,  # from pl27_sp7_tbl$719
    0x249200: 0x390E80,  # from pl27_sp7_tbl$719
    0x249250: 0x390E80,  # from pl27_sp7_tbl$719
    0x2492B0: 0x390DE0,  # from pl27_sp_tbl$469
    0x249320: 0x390DE0,  # from pl27_sp_tbl$469
    0x249440: 0x390E98,  # from pl27_nage_tbl$776
    0x2494A0: 0x390E98,  # from pl27_nage_tbl$776
    0x249530: 0x390E98,  # from pl27_nage_tbl$776
    0x2495A0: 0x390EB0,  # from pl28_win_tbl$42
    0x2495C0: 0x390EB0,  # from pl28_win_tbl$42
    0x2495F0: 0x390EB0,  # from pl28_win_tbl$42
    0x249650: 0x390EB0,  # from pl28_win_tbl$42
    0x249720: 0x390EB0,  # from pl28_win_tbl$42
    0x249790: 0x390ED0,  # from pl28_appear_tbl$87
    0x249810: 0x390ED0,  # from pl28_appear_tbl$87
    0x2498E0: 0x390ED0,  # from pl28_appear_tbl$87
    0x249950: 0x390ED0,  # from pl28_appear_tbl$87
    0x249A90: 0x390EE0,  # from pl28_np_tbl$130
    0x249B20: 0x390EE0,  # from pl28_np_tbl$130
    0x249B30: 0x390EE0,  # from pl28_np_tbl$130
    0x249BC0: 0x390EF0,  # from pl28_nk_tbl$131
    0x249CE0: 0x390EF0,  # from pl28_nk_tbl$131
    0x249CF0: 0x390EF0,  # from pl28_nk_tbl$131
    0x249D80: 0x390F00,  # from pl28_sp_tbl$132
    0x249E00: 0x390F00,  # from pl28_sp_tbl$132
    0x249E10: 0x390F00,  # from pl28_sp_tbl$132
    0x24A6C0: 0x390F50,  # from pl28_sp_tbl$390
    0x24A6E0: 0x390F70,  # from pl28_sp0_tbl$395
    0x24A730: 0x390F70,  # from pl28_sp0_tbl$395
    0x24A7A0: 0x390F50,  # from pl28_sp_tbl$390
    0x24A7C0: 0x390F80,  # from pl28_sp1_tbl$410
    0x24A810: 0x390F80,  # from pl28_sp1_tbl$410
    0x24A880: 0x390F50,  # from pl28_sp_tbl$390
    0x24A8A0: 0x390F90,  # from pl28_sp2_tbl$425
    0x24A8F0: 0x390F90,  # from pl28_sp2_tbl$425
    0x24A980: 0x390F90,  # from pl28_sp2_tbl$425
    0x24A9E0: 0x390F90,  # from pl28_sp2_tbl$425
    0x24AA60: 0x390F50,  # from pl28_sp_tbl$390
    0x24AA80: 0x390FB0,  # from pl28_sp3_tbl$454
    0x24AAA0: 0x390FB0,  # from pl28_sp3_tbl$454
    0x24AB50: 0x390FB0,  # from pl28_sp3_tbl$454
    0x24ABC0: 0x390F50,  # from pl28_sp_tbl$390
    0x24ABE0: 0x390FC0,  # from pl28_sp4_tbl$479
    0x24AC20: 0x390FC0,  # from pl28_sp4_tbl$479
    0x24AC70: 0x390FC0,  # from pl28_sp4_tbl$479
    0x24ACC0: 0x390FC0,  # from pl28_sp4_tbl$479
    0x24AD60: 0x390F50,  # from pl28_sp_tbl$390
    0x24AD80: 0x390FE0,  # from pl28_sp5_tbl$506
    0x24ADC0: 0x390FE0,  # from pl28_sp5_tbl$506
    0x24AE10: 0x390FE0,  # from pl28_sp5_tbl$506
    0x24AEB0: 0x390FE0,  # from pl28_sp5_tbl$506
    0x24AEF0: 0x390FE0,  # from pl28_sp5_tbl$506
    0x24AF60: 0x390FE0,  # from pl28_sp5_tbl$506
    0x24AFB0: 0x390FE0,  # from pl28_sp5_tbl$506
    0x24B060: 0x390F50,  # from pl28_sp_tbl$390
    0x24B0D0: 0x390F50,  # from pl28_sp_tbl$390
    0x24B160: 0x391000,  # from pl28_nage_tbl$577
    0x24B1C0: 0x391000,  # from pl28_nage_tbl$577
    0x24B260: 0x391000,  # from pl28_nage_tbl$577
    0x24B2E0: 0x391010,  # from pl29_win_tbl$42
    0x24B300: 0x391010,  # from pl29_win_tbl$42
    0x24B330: 0x391010,  # from pl29_win_tbl$42
    0x24B400: 0x391010,  # from pl29_win_tbl$42
    0x24B420: 0x391020,  # from win_move_tbl$72
    0x24B4F0: 0x391020,  # from win_move_tbl$72
    0x24B5A0: 0x391020,  # from win_move_tbl$72
    0x24B650: 0x391020,  # from win_move_tbl$72
    0x24B7F0: 0x391030,  # from pl29_appear_tbl$137
    0x24B850: 0x391030,  # from pl29_appear_tbl$137
    0x24B8C0: 0x391030,  # from pl29_appear_tbl$137
    0x24B970: 0x391040,  # from vs16_appear_tbl$138
    0x24B990: 0x391040,  # from vs16_appear_tbl$138
    0x24B9D0: 0x391040,  # from vs16_appear_tbl$138
    0x24BA60: 0x391040,  # from vs16_appear_tbl$138
    0x24BC60: 0x391050,  # from pl29_nk_tbl$209
    0x24BD60: 0x391050,  # from pl29_nk_tbl$209
    0x24BD70: 0x391050,  # from pl29_nk_tbl$209
    0x24BDB0: 0x391060,  # from pl29_sp_tbl$210
    0x24BE50: 0x391060,  # from pl29_sp_tbl$210
    0x24BE60: 0x391060,  # from pl29_sp_tbl$210
    0x24CB60: 0x391090,  # from pl29_sp_tbl$538
    0x24CB80: 0x3910C0,  # from pl29_sp0_tbl$552
    0x24CBD0: 0x3910C0,  # from pl29_sp0_tbl$552
    0x24CC80: 0x391090,  # from pl29_sp_tbl$538
    0x24CCA0: 0x3910D0,  # from pl29_sp1_tbl$570
    0x24CD70: 0x3910D0,  # from pl29_sp1_tbl$570
    0x24CE00: 0x3910D0,  # from pl29_sp1_tbl$570
    0x24CE60: 0x3910D0,  # from pl29_sp1_tbl$570
    0x24CED0: 0x391090,  # from pl29_sp_tbl$538
    0x24CEF0: 0x3910F0,  # from pl29_sp2_tbl$607
    0x24CFC0: 0x3910F0,  # from pl29_sp2_tbl$607
    0x24D070: 0x3910F0,  # from pl29_sp2_tbl$607
    0x24D1A0: 0x3910F0,  # from pl29_sp2_tbl$607
    0x24D2D0: 0x3910F0,  # from pl29_sp2_tbl$607
    0x24D390: 0x391090,  # from pl29_sp_tbl$538
    0x24D3B0: 0x391110,  # from pl29_sp3_tbl$669
    0x24D470: 0x391110,  # from pl29_sp3_tbl$669
    0x24D690: 0x391110,  # from pl29_sp3_tbl$669
    0x24D6E0: 0x391110,  # from pl29_sp3_tbl$669
    0x24D7A0: 0x391110,  # from pl29_sp3_tbl$669
    0x24D960: 0x391090,  # from pl29_sp_tbl$538
    0x24D980: 0x391130,  # from pl29_sp4_tbl$772
    0x24D9B0: 0x391130,  # from pl29_sp4_tbl$772
    0x24DA70: 0x391130,  # from pl29_sp4_tbl$772
    0x24DC80: 0x391130,  # from pl29_sp4_tbl$772
    0x24DD20: 0x391130,  # from pl29_sp4_tbl$772
    0x24DDF0: 0x391130,  # from pl29_sp4_tbl$772
    0x24DE90: 0x391130,  # from pl29_sp4_tbl$772
    0x24DF80: 0x391090,  # from pl29_sp_tbl$538
    0x24DFA0: 0x391150,  # from pl29_sp5_tbl$896
    0x24DFF0: 0x391150,  # from pl29_sp5_tbl$896
    0x24E030: 0x391150,  # from pl29_sp5_tbl$896
    0x24E0C0: 0x391150,  # from pl29_sp5_tbl$896
    0x24E150: 0x391150,  # from pl29_sp5_tbl$896
    0x24E280: 0x391090,  # from pl29_sp_tbl$538
    0x24E2A0: 0x391170,  # from pl29_sp6_tbl$939
    0x24E310: 0x391170,  # from pl29_sp6_tbl$939
    0x24E3A0: 0x391170,  # from pl29_sp6_tbl$939
    0x24E410: 0x391170,  # from pl29_sp6_tbl$939
    0x24E4D0: 0x391170,  # from pl29_sp6_tbl$939
    0x24E5C0: 0x391170,  # from pl29_sp6_tbl$939
    0x24E660: 0x391090,  # from pl29_sp_tbl$538
    0x24E680: 0x391190,  # from pl29_sp7_tbl$1009
    0x24E6D0: 0x391190,  # from pl29_sp7_tbl$1009
    0x24E720: 0x391190,  # from pl29_sp7_tbl$1009
    0x24E770: 0x391190,  # from pl29_sp7_tbl$1009
    0x24E850: 0x391190,  # from pl29_sp7_tbl$1009
    0x24E950: 0x391190,  # from pl29_sp7_tbl$1009
    0x24E9A0: 0x391190,  # from pl29_sp7_tbl$1009
    0x24EAB0: 0x391190,  # from pl29_sp7_tbl$1009
    0x24EB10: 0x391190,  # from pl29_sp7_tbl$1009
    0x24EB80: 0x391090,  # from pl29_sp_tbl$538
    0x24EBA0: 0x3911C0,  # from pl29_sp8_tbl$1092
    0x24EC00: 0x3911C0,  # from pl29_sp8_tbl$1092
    0x24EC60: 0x3911C0,  # from pl29_sp8_tbl$1092
    0x24ECB0: 0x3911C0,  # from pl29_sp8_tbl$1092
    0x24ED20: 0x3911C0,  # from pl29_sp8_tbl$1092
    0x24EDE0: 0x3911C0,  # from pl29_sp8_tbl$1092
    0x24EED0: 0x391090,  # from pl29_sp_tbl$538
    0x24EEF0: 0x3911E0,  # from pl29_sp9_tbl$1145
    0x24EF60: 0x3911E0,  # from pl29_sp9_tbl$1145
    0x24EFC0: 0x391090,  # from pl29_sp_tbl$538
    0x24F030: 0x391090,  # from pl29_sp_tbl$538
    0x24F050: 0x3911F0,  # from pl29_spb_tbl$1176
    0x24F0B0: 0x3911F0,  # from pl29_spb_tbl$1176
    0x24F160: 0x3911F0,  # from pl29_spb_tbl$1176
    0x24F240: 0x3911F0,  # from pl29_spb_tbl$1176
    0x24F3C0: 0x391208,  # from pl29_nage_tbl$1224
    0x24F420: 0x391208,  # from pl29_nage_tbl$1224
    0x24F510: 0x391208,  # from pl29_nage_tbl$1224
    0x24F560: 0x3911F0,  # from pl29_spb_tbl$1176
    0x24F600: 0x391220,  # from pl2a_win_tbl$42
    0x24F620: 0x391220,  # from pl2a_win_tbl$42
    0x24F650: 0x391220,  # from pl2a_win_tbl$42
    0x24F680: 0x391220,  # from pl2a_win_tbl$42
    0x24F790: 0x391220,  # from pl2a_win_tbl$42
    0x24F7F0: 0x391220,  # from pl2a_win_tbl$42
    0x24F8A0: 0x391220,  # from pl2a_win_tbl$42
    0x24F9A0: 0x391240,  # from pl2a_appear_tbl$116
    0x24FA20: 0x391240,  # from pl2a_appear_tbl$116
    0x24FA60: 0x391240,  # from pl2a_appear_tbl$116
    0x24FB10: 0x391250,  # from vs2f_appear_tbl$117
    0x24FB70: 0x391250,  # from vs2f_appear_tbl$117
    0x24FC10: 0x391250,  # from vs2f_appear_tbl$117
    0x24FC60: 0x391250,  # from vs2f_appear_tbl$117
    0x24FD10: 0x391250,  # from vs2f_appear_tbl$117
    0x24FD70: 0x391250,  # from vs2f_appear_tbl$117
    0x24FEE0: 0x391278,  # from pl2a_np_tbl$194
    0x24FF70: 0x391278,  # from pl2a_np_tbl$194
    0x24FF80: 0x391278,  # from pl2a_np_tbl$194
    0x250000: 0x391288,  # from pl2a_nk_tbl$195
    0x2500B0: 0x391288,  # from pl2a_nk_tbl$195
    0x2500C0: 0x391288,  # from pl2a_nk_tbl$195
    0x251150: 0x391320,  # from pl2a_sp_tbl$571
    0x2512A0: 0x391320,  # from pl2a_sp_tbl$571
    0x2512D0: 0x391350,  # from pl2a_sp1_tbl$601
    0x2513A0: 0x391350,  # from pl2a_sp1_tbl$601
    0x251490: 0x391350,  # from pl2a_sp1_tbl$601
    0x251640: 0x391350,  # from pl2a_sp1_tbl$601
    0x2516B0: 0x391350,  # from pl2a_sp1_tbl$601
    0x2516F0: 0x391350,  # from pl2a_sp1_tbl$601
    0x251780: 0x391350,  # from pl2a_sp1_tbl$601
    0x2517E0: 0x391350,  # from pl2a_sp1_tbl$601
    0x251820: 0x391320,  # from pl2a_sp_tbl$571
    0x251890: 0x391320,  # from pl2a_sp_tbl$571
    0x2518B0: 0x391370,  # from pl2a_sp3_tbl$711
    0x2518D0: 0x391370,  # from pl2a_sp3_tbl$711
    0x251910: 0x391370,  # from pl2a_sp3_tbl$711
    0x251980: 0x391370,  # from pl2a_sp3_tbl$711
    0x2519D0: 0x391370,  # from pl2a_sp3_tbl$711
    0x251A80: 0x391370,  # from pl2a_sp3_tbl$711
    0x251AE0: 0x391320,  # from pl2a_sp_tbl$571
    0x251B10: 0x3913A0,  # from pl2a_sp4_tbl$751
    0x251B30: 0x3913A0,  # from pl2a_sp4_tbl$751
    0x251D80: 0x3913A0,  # from pl2a_sp4_tbl$751
    0x251E80: 0x3913A0,  # from pl2a_sp4_tbl$751
    0x251EC0: 0x3913A0,  # from pl2a_sp4_tbl$751
    0x251F10: 0x3913A0,  # from pl2a_sp4_tbl$751
    0x251FC0: 0x391320,  # from pl2a_sp_tbl$571
    0x251FF0: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x252030: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x252080: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x2520D0: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x252170: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x2522B0: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x252360: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x252400: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x252460: 0x3913C0,  # from pl2a_sp5_tbl$830
    0x2524E0: 0x391320,  # from pl2a_sp_tbl$571
    0x252500: 0x3913F0,  # from pl2a_sp6_tbl$908
    0x252550: 0x3913F0,  # from pl2a_sp6_tbl$908
    0x2525A0: 0x3913F0,  # from pl2a_sp6_tbl$908
    0x252600: 0x3913F0,  # from pl2a_sp6_tbl$908
    0x252700: 0x3913F0,  # from pl2a_sp6_tbl$908
    0x252760: 0x3913F0,  # from pl2a_sp6_tbl$908
    0x252810: 0x3913F0,  # from pl2a_sp6_tbl$908
    0x2528D0: 0x391320,  # from pl2a_sp_tbl$571
    0x2528F0: 0x391410,  # from pl2a_sp7_tbl$969
    0x252940: 0x391410,  # from pl2a_sp7_tbl$969
    0x252990: 0x391410,  # from pl2a_sp7_tbl$969
    0x252A10: 0x391410,  # from pl2a_sp7_tbl$969
    0x252AC0: 0x391410,  # from pl2a_sp7_tbl$969
    0x252B80: 0x391410,  # from pl2a_sp7_tbl$969
    0x252CD0: 0x391410,  # from pl2a_sp7_tbl$969
    0x252D10: 0x391410,  # from pl2a_sp7_tbl$969
    0x252D70: 0x391410,  # from pl2a_sp7_tbl$969
    0x252DD0: 0x391410,  # from pl2a_sp7_tbl$969
    0x252E10: 0x391410,  # from pl2a_sp7_tbl$969
    0x252E30: 0x391410,  # from pl2a_sp7_tbl$969
    0x252E70: 0x391320,  # from pl2a_sp_tbl$571
    0x252EE0: 0x391320,  # from pl2a_sp_tbl$571
    0x252F70: 0x391440,  # from pl2a_nage_tbl$1097
    0x252FD0: 0x391440,  # from pl2a_nage_tbl$1097
    0x2530D0: 0x391440,  # from pl2a_nage_tbl$1097
    0x253150: 0x391460,  # from pl2b_win_tbl$42
    0x253170: 0x391460,  # from pl2b_win_tbl$42
    0x2531A0: 0x391460,  # from pl2b_win_tbl$42
    0x253230: 0x391460,  # from pl2b_win_tbl$42
    0x2532C0: 0x391460,  # from pl2b_win_tbl$42
    0x2533A0: 0x391480,  # from pl2b_appear_tbl$90
    0x253440: 0x391480,  # from pl2b_appear_tbl$90
    0x253480: 0x391480,  # from pl2b_appear_tbl$90
    0x2534D0: 0x391480,  # from pl2b_appear_tbl$90
    0x253540: 0x391480,  # from pl2b_appear_tbl$90
    0x2535C0: 0x391498,  # from pl2b_appear_tbl2$91
    0x2535E0: 0x391498,  # from pl2b_appear_tbl2$91
    0x253680: 0x391498,  # from pl2b_appear_tbl2$91
    0x2537C0: 0x3914A8,  # from pl2b_np_tbl$167
    0x253880: 0x3914A8,  # from pl2b_np_tbl$167
    0x253910: 0x3914C0,  # from pl2b_nk_tbl$168
    0x2539D0: 0x3914C0,  # from pl2b_nk_tbl$168
    0x253A60: 0x3914C0,  # from pl2b_nk_tbl$168
    0x253B70: 0x3914D0,  # from pl2b_sk_tbl$170
    0x253C00: 0x3914D0,  # from pl2b_sk_tbl$170
    0x254410: 0x391550,  # from pl2b_sp_tbl$420
    0x254430: 0x391570,  # from pl2b_sp0_tbl$425
    0x2544D0: 0x391570,  # from pl2b_sp0_tbl$425
    0x2545C0: 0x391570,  # from pl2b_sp0_tbl$425
    0x254610: 0x391570,  # from pl2b_sp0_tbl$425
    0x2546A0: 0x391550,  # from pl2b_sp_tbl$420
    0x2547C0: 0x391550,  # from pl2b_sp_tbl$420
    0x2547E0: 0x3915C0,  # from pl2b_sp2_tbl$484
    0x2548B0: 0x3915C0,  # from pl2b_sp2_tbl$484
    0x254900: 0x3915C0,  # from pl2b_sp2_tbl$484
    0x2549A0: 0x391550,  # from pl2b_sp_tbl$420
    0x2549E0: 0x391550,  # from pl2b_sp_tbl$420
    0x254A00: 0x3915D0,  # from pl2b_sp4_tbl$521
    0x254A50: 0x3915D0,  # from pl2b_sp4_tbl$521
    0x254AA0: 0x3915D0,  # from pl2b_sp4_tbl$521
    0x254B70: 0x3915D0,  # from pl2b_sp4_tbl$521
    0x254BF0: 0x3915D0,  # from pl2b_sp4_tbl$521
    0x254CF0: 0x3915D0,  # from pl2b_sp4_tbl$521
    0x254D40: 0x3915D0,  # from pl2b_sp4_tbl$521
    0x254DD0: 0x391550,  # from pl2b_sp_tbl$420
    0x254DF0: 0x3915F0,  # from pl2b_sp5_tbl$580
    0x254E40: 0x3915F0,  # from pl2b_sp5_tbl$580
    0x254E90: 0x3915F0,  # from pl2b_sp5_tbl$580
    0x254EC0: 0x3915F0,  # from pl2b_sp5_tbl$580
    0x254F10: 0x3915F0,  # from pl2b_sp5_tbl$580
    0x254FC0: 0x391550,  # from pl2b_sp_tbl$420
    0x255030: 0x391550,  # from pl2b_sp_tbl$420
    0x255050: 0x391640,  # from pl2b_sp7_tbl$626
    0x255080: 0x391640,  # from pl2b_sp7_tbl$626
    0x255120: 0x391640,  # from pl2b_sp7_tbl$626
    0x255170: 0x391640,  # from pl2b_sp7_tbl$626
    0x255240: 0x391658,  # from pl2b_nage_tbl$660
    0x2552A0: 0x391658,  # from pl2b_nage_tbl$660
    0x255360: 0x391658,  # from pl2b_nage_tbl$660
    0x255410: 0x391670,  # from pl2c_win_tbl$42
    0x255430: 0x391670,  # from pl2c_win_tbl$42
    0x255460: 0x391670,  # from pl2c_win_tbl$42
    0x2554E0: 0x391670,  # from pl2c_win_tbl$42
    0x2555F0: 0x391670,  # from pl2c_win_tbl$42
    0x2556C0: 0x3916A0,  # from pl2c_appear_tbl$98
    0x255840: 0x3916A0,  # from pl2c_appear_tbl$98
    0x255890: 0x3916A0,  # from pl2c_appear_tbl$98
    0x2558F0: 0x3916C0,  # from pl2c_appear_mov_tbl$121
    0x2559E0: 0x3916C0,  # from pl2c_appear_mov_tbl$121
    0x255B50: 0x3916C0,  # from pl2c_appear_mov_tbl$121
    0x255BF0: 0x3916B0,  # from vs02_appear_tbl$99
    0x255C30: 0x3916B0,  # from vs02_appear_tbl$99
    0x255E20: 0x3916E0,  # from pl2c_np_tbl$201
    0x255ED0: 0x3916E0,  # from pl2c_np_tbl$201
    0x255F90: 0x3916E0,  # from pl2c_np_tbl$201
    0x256070: 0x3916E0,  # from pl2c_np_tbl$201
    0x2560B0: 0x3916E0,  # from pl2c_np_tbl$201
    0x2561A0: 0x3916E0,  # from pl2c_np_tbl$201
    0x256250: 0x3916E0,  # from pl2c_np_tbl$201
    0x2562B0: 0x391700,  # from pl2c_nk_tbl$202
    0x2563B0: 0x391700,  # from pl2c_nk_tbl$202
    0x256470: 0x391700,  # from pl2c_nk_tbl$202
    0x2564F0: 0x391700,  # from pl2c_nk_tbl$202
    0x256580: 0x391700,  # from pl2c_nk_tbl$202
    0x256610: 0x391700,  # from pl2c_nk_tbl$202
    0x2566F0: 0x391720,  # from pl2c_sk_tbl$204
    0x2567A0: 0x391720,  # from pl2c_sk_tbl$204
    0x257530: 0x391750,  # from pl2c_sp_tbl$668
    0x257550: 0x391780,  # from pl2c_sp0_tbl$673
    0x2575B0: 0x391780,  # from pl2c_sp0_tbl$673
    0x257690: 0x391750,  # from pl2c_sp_tbl$668
    0x2576B0: 0x3917B0,  # from pl2c_sp1_tbl$700
    0x257700: 0x3917B0,  # from pl2c_sp1_tbl$700
    0x257820: 0x3917B0,  # from pl2c_sp1_tbl$700
    0x2578B0: 0x391750,  # from pl2c_sp_tbl$668
    0x2578D0: 0x3917C0,  # from pl2c_sp2_tbl$736
    0x257960: 0x3917C0,  # from pl2c_sp2_tbl$736
    0x257A60: 0x3917C0,  # from pl2c_sp2_tbl$736
    0x257AD0: 0x3917C0,  # from pl2c_sp2_tbl$736
    0x257B60: 0x3917C0,  # from pl2c_sp2_tbl$736
    0x257BF0: 0x3917C0,  # from pl2c_sp2_tbl$736
    0x257C80: 0x3917C0,  # from pl2c_sp2_tbl$736
    0x257CC0: 0x391750,  # from pl2c_sp_tbl$668
    0x257DD0: 0x391750,  # from pl2c_sp_tbl$668
    0x257DF0: 0x3917E0,  # from pl2c_sp4_tbl$818
    0x257E10: 0x3917E0,  # from pl2c_sp4_tbl$818
    0x257EC0: 0x3917E0,  # from pl2c_sp4_tbl$818
    0x257F50: 0x391750,  # from pl2c_sp_tbl$668
    0x257F70: 0x3917F0,  # from pl2c_sp5_tbl$843
    0x257FC0: 0x3917F0,  # from pl2c_sp5_tbl$843
    0x258010: 0x3917F0,  # from pl2c_sp5_tbl$843
    0x258070: 0x3917F0,  # from pl2c_sp5_tbl$843
    0x258150: 0x3917F0,  # from pl2c_sp5_tbl$843
    0x258210: 0x391750,  # from pl2c_sp_tbl$668
    0x258230: 0x391810,  # from pl2c_sp6_tbl$892
    0x258280: 0x391810,  # from pl2c_sp6_tbl$892
    0x2582D0: 0x391810,  # from pl2c_sp6_tbl$892
    0x258330: 0x391810,  # from pl2c_sp6_tbl$892
    0x2583A0: 0x391750,  # from pl2c_sp_tbl$668
    0x258440: 0x391750,  # from pl2c_sp_tbl$668
    0x258460: 0x391820,  # from pl2c_sp8_tbl$934
    0x2584A0: 0x391820,  # from pl2c_sp8_tbl$934
    0x258500: 0x391820,  # from pl2c_sp8_tbl$934
    0x258560: 0x391820,  # from pl2c_sp8_tbl$934
    0x258580: 0x391750,  # from pl2c_sp_tbl$668
    0x2585A0: 0x391840,  # from pl2c_sp9_tbl$961
    0x2585F0: 0x391840,  # from pl2c_sp9_tbl$961
    0x258640: 0x391840,  # from pl2c_sp9_tbl$961
    0x2586D0: 0x391840,  # from pl2c_sp9_tbl$961
    0x258860: 0x391840,  # from pl2c_sp9_tbl$961
    0x2588E0: 0x391840,  # from pl2c_sp9_tbl$961
    0x258920: 0x391840,  # from pl2c_sp9_tbl$961
    0x258950: 0x391840,  # from pl2c_sp9_tbl$961
    0x2589E0: 0x391840,  # from pl2c_sp9_tbl$961
    0x258A30: 0x391840,  # from pl2c_sp9_tbl$961
    0x258AB0: 0x391840,  # from pl2c_sp9_tbl$961
    0x258B30: 0x391750,  # from pl2c_sp_tbl$668
    0x258B50: 0x391870,  # from pl2c_spa_tbl$1048
    0x258B70: 0x391870,  # from pl2c_spa_tbl$1048
    0x258C20: 0x391870,  # from pl2c_spa_tbl$1048
    0x258C80: 0x391870,  # from pl2c_spa_tbl$1048
    0x258D60: 0x391888,  # from pl2c_nage_tbl$1085
    0x258DC0: 0x391888,  # from pl2c_nage_tbl$1085
    0x258E30: 0x391888,  # from pl2c_nage_tbl$1085
    0x258EE0: 0x3918A0,  # from pl2d_win_tbl$44
    0x258F00: 0x3918A0,  # from pl2d_win_tbl$44
    0x258F30: 0x3918A0,  # from pl2d_win_tbl$44
    0x258F70: 0x3918A0,  # from pl2d_win_tbl$44
    0x258FF0: 0x3918A0,  # from pl2d_win_tbl$44
    0x259020: 0x3918A0,  # from pl2d_win_tbl$44
    0x2592C0: 0x3918C0,  # from pl2d_np_tbl$109
    0x2593B0: 0x3918C0,  # from pl2d_np_tbl$109
    0x259410: 0x3918C0,  # from pl2d_np_tbl$109
    0x25A780: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25A7A0: 0x391920,  # from pl2d_sp00_tbl$534
    0x25A860: 0x391920,  # from pl2d_sp00_tbl$534
    0x25A8B0: 0x391920,  # from pl2d_sp00_tbl$534
    0x25A900: 0x391920,  # from pl2d_sp00_tbl$534
    0x25A990: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25A9B0: 0x391938,  # from pl2d_sp01_tbl$565
    0x25AA00: 0x391938,  # from pl2d_sp01_tbl$565
    0x25AA60: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25AA80: 0x391950,  # from pl2d_sp02_tbl$580
    0x25AB70: 0x391950,  # from pl2d_sp02_tbl$580
    0x25AC00: 0x391950,  # from pl2d_sp02_tbl$580
    0x25AC90: 0x391950,  # from pl2d_sp02_tbl$580
    0x25AD20: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25AD40: 0x391970,  # from pl2d_sp03_tbl$615
    0x25AE60: 0x391970,  # from pl2d_sp03_tbl$615
    0x25AF10: 0x391970,  # from pl2d_sp03_tbl$615
    0x25AFA0: 0x391970,  # from pl2d_sp03_tbl$615
    0x25B070: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25B090: 0x391990,  # from pl2d_sp04_tbl$671
    0x25B0E0: 0x391990,  # from pl2d_sp04_tbl$671
    0x25B1B0: 0x391990,  # from pl2d_sp04_tbl$671
    0x25B240: 0x391990,  # from pl2d_sp04_tbl$671
    0x25B2F0: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25B310: 0x3919A0,  # from pl2d_sp05_tbl$712
    0x25B350: 0x3919A0,  # from pl2d_sp05_tbl$712
    0x25B3B0: 0x3919A0,  # from pl2d_sp05_tbl$712
    0x25B420: 0x3919A0,  # from pl2d_sp05_tbl$712
    0x25B490: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25B4B0: 0x3919B0,  # from pl2d_sp06_tbl$743
    0x25B510: 0x3919B0,  # from pl2d_sp06_tbl$743
    0x25B560: 0x3919B0,  # from pl2d_sp06_tbl$743
    0x25B5B0: 0x3919B0,  # from pl2d_sp06_tbl$743
    0x25B630: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25B650: 0x3919D0,  # from pl2d_sp07_tbl$770
    0x25B6C0: 0x3919D0,  # from pl2d_sp07_tbl$770
    0x25B710: 0x3919D0,  # from pl2d_sp07_tbl$770
    0x25B840: 0x3919D0,  # from pl2d_sp07_tbl$770
    0x25B8D0: 0x3919D0,  # from pl2d_sp07_tbl$770
    0x25B920: 0x3919D0,  # from pl2d_sp07_tbl$770
    0x25B9C0: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25B9E0: 0x391A08,  # from pl2d_sp08_tbl$828
    0x25BA60: 0x391A08,  # from pl2d_sp08_tbl$828
    0x25BAB0: 0x391A08,  # from pl2d_sp08_tbl$828
    0x25BBC0: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25BBE0: 0x391A20,  # from pl2d_sp09_tbl$867
    0x25BC30: 0x391A20,  # from pl2d_sp09_tbl$867
    0x25BCB0: 0x391A20,  # from pl2d_sp09_tbl$867
    0x25BD20: 0x391A20,  # from pl2d_sp09_tbl$867
    0x25BE30: 0x391A20,  # from pl2d_sp09_tbl$867
    0x25BEB0: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25BED0: 0x391A40,  # from pl2d_sp0a_tbl$922
    0x25BF20: 0x391A40,  # from pl2d_sp0a_tbl$922
    0x25BF70: 0x391A40,  # from pl2d_sp0a_tbl$922
    0x25BFD0: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25C020: 0x391A50,  # from pl2d_sp0b_tbl$943
    0x25C080: 0x391A50,  # from pl2d_sp0b_tbl$943
    0x25C0F0: 0x391A50,  # from pl2d_sp0b_tbl$943
    0x25C150: 0x391A50,  # from pl2d_sp0b_tbl$943
    0x25C2E0: 0x391A50,  # from pl2d_sp0b_tbl$943
    0x25C360: 0x391A50,  # from pl2d_sp0b_tbl$943
    0x25C560: 0x391A50,  # from pl2d_sp0b_tbl$943
    0x25C5B0: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25C680: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25C690: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25C6B0: 0x391AB0,  # from pl2d_sp0e_tbl$1045
    0x25C710: 0x391AB0,  # from pl2d_sp0e_tbl$1045
    0x25C800: 0x391AB0,  # from pl2d_sp0e_tbl$1045
    0x25C890: 0x3918D0,  # from pl2d_sp_tbl$529
    0x25C8B0: 0x391AD0,  # from pl2d_sp12_tbl$1075
    0x25C900: 0x391AD0,  # from pl2d_sp12_tbl$1075
    0x25C960: 0x391AD0,  # from pl2d_sp12_tbl$1075
    0x25CA80: 0x391AD0,  # from pl2d_sp12_tbl$1075
    0x25CB30: 0x391AD0,  # from pl2d_sp12_tbl$1075
    0x25CBC0: 0x391AD0,  # from pl2d_sp12_tbl$1075
    0x25CC60: 0x391AD0,  # from pl2d_sp12_tbl$1075
    0x25CD20: 0x391AF0,  # from pl2d_nage_tbl$1138
    0x25CD90: 0x391AF0,  # from pl2d_nage_tbl$1138
    0x25CE00: 0x391AF0,  # from pl2d_nage_tbl$1138
    0x25CE40: 0x391970,  # from pl2d_sp03_tbl$615
    0x25CEC0: 0x391B00,  # from pl2e_win_tbl$42
    0x25CEE0: 0x391B00,  # from pl2e_win_tbl$42
    0x25CF10: 0x391B00,  # from pl2e_win_tbl$42
    0x25CFD0: 0x391B00,  # from pl2e_win_tbl$42
    0x25D030: 0x391B10,  # from pl2e_appear_tbl$84
    0x25D0B0: 0x391B10,  # from pl2e_appear_tbl$84
    0x25D0F0: 0x391B10,  # from pl2e_appear_tbl$84
    0x25D150: 0x391B10,  # from pl2e_appear_tbl$84
    0x25D180: 0x391B10,  # from pl2e_appear_tbl$84
    0x25D1E0: 0x391B10,  # from pl2e_appear_tbl$84
    0x25E430: 0x391B30,  # from pl2e_sp_tbl$474
    0x25E500: 0x391B30,  # from pl2e_sp_tbl$474
    0x25E520: 0x391B80,  # from pl2e_sp0_tbl$497
    0x25E570: 0x391B80,  # from pl2e_sp0_tbl$497
    0x25E5C0: 0x391B80,  # from pl2e_sp0_tbl$497
    0x25E720: 0x391B80,  # from pl2e_sp0_tbl$497
    0x25E780: 0x391B30,  # from pl2e_sp_tbl$474
    0x25E7A0: 0x391BA0,  # from pl2e_sp2_tbl$545
    0x25E7F0: 0x391BA0,  # from pl2e_sp2_tbl$545
    0x25E840: 0x391BA0,  # from pl2e_sp2_tbl$545
    0x25E890: 0x391B30,  # from pl2e_sp_tbl$474
    0x25E8B0: 0x391BB0,  # from pl2e_sp3_tbl$566
    0x25E980: 0x391BB0,  # from pl2e_sp3_tbl$566
    0x25EA40: 0x391BB0,  # from pl2e_sp3_tbl$566
    0x25EAC0: 0x391BB0,  # from pl2e_sp3_tbl$566
    0x25EB10: 0x391B30,  # from pl2e_sp_tbl$474
    0x25EB60: 0x391BD0,  # from pl2e_sp4_tbl$602
    0x25EC20: 0x391BD0,  # from pl2e_sp4_tbl$602
    0x25EC80: 0x391BD0,  # from pl2e_sp4_tbl$602
    0x25EDC0: 0x391BD0,  # from pl2e_sp4_tbl$602
    0x25EF40: 0x391BD0,  # from pl2e_sp4_tbl$602
    0x25EFC0: 0x391B30,  # from pl2e_sp_tbl$474
    0x25EFE0: 0x391BF0,  # from pl2e_sp5_tbl$666
    0x25F060: 0x391BF0,  # from pl2e_sp5_tbl$666
    0x25F0D0: 0x391BF0,  # from pl2e_sp5_tbl$666
    0x25F170: 0x391BF0,  # from pl2e_sp5_tbl$666
    0x25F1C0: 0x391B30,  # from pl2e_sp_tbl$474
    0x25F1E0: 0x391C00,  # from pl2e_sp6_tbl$706
    0x25F240: 0x391C00,  # from pl2e_sp6_tbl$706
    0x25F2B0: 0x391C00,  # from pl2e_sp6_tbl$706
    0x25F320: 0x391B30,  # from pl2e_sp_tbl$474
    0x25F370: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F430: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F490: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F4E0: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F540: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F6A0: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F8F0: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F990: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25F9F0: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25FBE0: 0x391C10,  # from pl2e_sp7_tbl$731
    0x25FC60: 0x391B30,  # from pl2e_sp_tbl$474
    0x25FCB0: 0x391C40,  # from pl2e_sp8_tbl$862
    0x25FD00: 0x391C40,  # from pl2e_sp8_tbl$862
    0x25FE50: 0x391C40,  # from pl2e_sp8_tbl$862
    0x25FF30: 0x391C40,  # from pl2e_sp8_tbl$862
    0x260010: 0x391B30,  # from pl2e_sp_tbl$474
    0x260030: 0x391C60,  # from pl2e_sp9_tbl$914
    0x260080: 0x391C60,  # from pl2e_sp9_tbl$914
    0x2600E0: 0x391C60,  # from pl2e_sp9_tbl$914
    0x260140: 0x391C60,  # from pl2e_sp9_tbl$914
    0x2601E0: 0x391C60,  # from pl2e_sp9_tbl$914
    0x2602B0: 0x391C60,  # from pl2e_sp9_tbl$914
    0x260330: 0x391C60,  # from pl2e_sp9_tbl$914
    0x260390: 0x391B30,  # from pl2e_sp_tbl$474
    0x260400: 0x391B30,  # from pl2e_sp_tbl$474
    0x260420: 0x391C80,  # from pl2e_spb_tbl$978
    0x260460: 0x391C80,  # from pl2e_spb_tbl$978
    0x2604D0: 0x391C80,  # from pl2e_spb_tbl$978
    0x260550: 0x391B30,  # from pl2e_sp_tbl$474
    0x2605A0: 0x391C90,  # from pl2e_spc_tbl$1001
    0x260600: 0x391C90,  # from pl2e_spc_tbl$1001
    0x260670: 0x391C90,  # from pl2e_spc_tbl$1001
    0x2606D0: 0x391C90,  # from pl2e_spc_tbl$1001
    0x260860: 0x391C90,  # from pl2e_spc_tbl$1001
    0x2608C0: 0x391C90,  # from pl2e_spc_tbl$1001
    0x260A40: 0x391C90,  # from pl2e_spc_tbl$1001
    0x260A90: 0x391B30,  # from pl2e_sp_tbl$474
    0x260AE0: 0x391CB0,  # from pl2e_spd_tbl$1076
    0x260B30: 0x391CB0,  # from pl2e_spd_tbl$1076
    0x260B80: 0x391CB0,  # from pl2e_spd_tbl$1076
    0x260BD0: 0x391CB0,  # from pl2e_spd_tbl$1076
    0x260C70: 0x391CB0,  # from pl2e_spd_tbl$1076
    0x260D20: 0x391CB0,  # from pl2e_spd_tbl$1076
    0x260D90: 0x391B30,  # from pl2e_sp_tbl$474
    0x260DB0: 0x391CD0,  # from pl2e_spe_tbl$1124
    0x260E30: 0x391CD0,  # from pl2e_spe_tbl$1124
    0x260E70: 0x391CD0,  # from pl2e_spe_tbl$1124
    0x261000: 0x391CE0,  # from pl2e_nage_tbl$1167
    0x261070: 0x391CE0,  # from pl2e_nage_tbl$1167
    0x261110: 0x391CE0,  # from pl2e_nage_tbl$1167
    0x261270: 0x391D80,  # from pl2f_lose_jmp$155
    0x2612A0: 0x391CF0,  # from pl2f_win_tbl$42
    0x2612D0: 0x391CF0,  # from pl2f_win_tbl$42
    0x2613C0: 0x391CF0,  # from pl2f_win_tbl$42
    0x261430: 0x391D10,  # from pl2f_win3_jmp$77
    0x2614F0: 0x391D10,  # from pl2f_win3_jmp$77
    0x261560: 0x391D60,  # from pl2f_win31_jmp$97
    0x2615B0: 0x391D90,  # from pl2f_lose3_jmp$173
    0x2615E0: 0x391D60,  # from pl2f_win31_jmp$97
    0x261660: 0x391D60,  # from pl2f_win31_jmp$97
    0x261700: 0x391D60,  # from pl2f_win31_jmp$97
    0x261780: 0x391D60,  # from pl2f_win31_jmp$97
    0x261810: 0x391D60,  # from pl2f_win31_jmp$97
    0x261820: 0x391D10,  # from pl2f_win3_jmp$77
    0x261880: 0x391D80,  # from pl2f_lose_jmp$155
    0x2618B0: 0x391D80,  # from pl2f_lose_jmp$155
    0x261910: 0x391D80,  # from pl2f_lose_jmp$155
    0x261980: 0x391D90,  # from pl2f_lose3_jmp$173
    0x2619D0: 0x391D90,  # from pl2f_lose3_jmp$173
    0x261A50: 0x391D90,  # from pl2f_lose3_jmp$173
    0x261AD0: 0x391D90,  # from pl2f_lose3_jmp$173
    0x261B30: 0x391D90,  # from pl2f_lose3_jmp$173
    0x261BA0: 0x3920E0,  # from em2f_sp_set_jmp$1642
    0x261C20: 0x391DB0,  # from pl2f_appear_tbl$218
    0x261C90: 0x391DB0,  # from pl2f_appear_tbl$218
    0x261CE0: 0x391DB0,  # from pl2f_appear_tbl$218
    0x261D60: 0x391DB0,  # from pl2f_appear_tbl$218
    0x261DC0: 0x391DC0,  # from vs2a_appear_tbl$219
    0x261E40: 0x391DC0,  # from vs2a_appear_tbl$219
    0x261EE0: 0x391DC0,  # from vs2a_appear_tbl$219
    0x261F30: 0x391DC0,  # from vs2a_appear_tbl$219
    0x261FA0: 0x391DC0,  # from vs2a_appear_tbl$219
    0x262000: 0x391DC0,  # from vs2a_appear_tbl$219
    0x2620A0: 0x391DC0,  # from vs2a_appear_tbl$219
    0x262270: 0x391DE0,  # from pl2f_nk_tbl$303
    0x262360: 0x391DE0,  # from pl2f_nk_tbl$303
    0x262430: 0x391DF0,  # from pl2f_sk_tbl$305
    0x262510: 0x391DF0,  # from pl2f_sk_tbl$305
    0x263060: 0x391E00,  # from pl2f_sp_tbl$637
    0x263080: 0x391E40,  # from pl2f_sp0_tbl$642
    0x2630D0: 0x391E40,  # from pl2f_sp0_tbl$642
    0x2631B0: 0x391E40,  # from pl2f_sp0_tbl$642
    0x263410: 0x391E40,  # from pl2f_sp0_tbl$642
    0x263460: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x2634B0: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x263500: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x263550: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x2635D0: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x263660: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x2636F0: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x263780: 0x391E70,  # from pl2f_sp0_lv0_jmp$699
    0x263900: 0x391E00,  # from pl2f_sp_tbl$637
    0x263920: 0x391E90,  # from pl2f_sp1_tbl$773
    0x263960: 0x391E90,  # from pl2f_sp1_tbl$773
    0x263A30: 0x391E90,  # from pl2f_sp1_tbl$773
    0x263B20: 0x391E00,  # from pl2f_sp_tbl$637
    0x263B50: 0x391EA0,  # from pl2f_sp2_tbl$812
    0x263B90: 0x391EA0,  # from pl2f_sp2_tbl$812
    0x263C20: 0x391EA0,  # from pl2f_sp2_tbl$812
    0x263D30: 0x391E00,  # from pl2f_sp_tbl$637
    0x263D60: 0x391F10,  # from pl2f_sp3_tbl$857
    0x263DE0: 0x391F10,  # from pl2f_sp3_tbl$857
    0x263EF0: 0x391F10,  # from pl2f_sp3_tbl$857
    0x263FE0: 0x391F10,  # from pl2f_sp3_tbl$857
    0x264050: 0x391FD0,  # from pl2f_sp7_tbl$1267
    0x264310: 0x391E00,  # from pl2f_sp_tbl$637
    0x264340: 0x391F50,  # from pl2f_sp4_tbl$959
    0x2643A0: 0x391F50,  # from pl2f_sp4_tbl$959
    0x264460: 0x391F50,  # from pl2f_sp4_tbl$959
    0x264530: 0x391F50,  # from pl2f_sp4_tbl$959
    0x2645A0: 0x391F50,  # from pl2f_sp4_tbl$959
    0x264600: 0x391F50,  # from pl2f_sp4_tbl$959
    0x264730: 0x391E00,  # from pl2f_sp_tbl$637
    0x264750: 0x391F90,  # from pl2f_sp6_tbl$1027
    0x2647A0: 0x391F90,  # from pl2f_sp6_tbl$1027
    0x264840: 0x391F90,  # from pl2f_sp6_tbl$1027
    0x2648E0: 0x391F90,  # from pl2f_sp6_tbl$1027
    0x264AB0: 0x391F90,  # from pl2f_sp6_tbl$1027
    0x264C20: 0x391F90,  # from pl2f_sp6_tbl$1027
    0x264C70: 0x391F90,  # from pl2f_sp6_tbl$1027
    0x264D80: 0x391E00,  # from pl2f_sp_tbl$637
    0x264DA0: 0x391FB0,  # from pl2f_sp6_tbl$1142
    0x264DF0: 0x391FB0,  # from pl2f_sp6_tbl$1142
    0x264EC0: 0x391FB0,  # from pl2f_sp6_tbl$1142
    0x264F90: 0x391FB0,  # from pl2f_sp6_tbl$1142
    0x265030: 0x391FB0,  # from pl2f_sp6_tbl$1142
    0x265180: 0x391FB0,  # from pl2f_sp6_tbl$1142
    0x2651E0: 0x391FB0,  # from pl2f_sp6_tbl$1142
    0x2653D0: 0x391E00,  # from pl2f_sp_tbl$637
    0x2653F0: 0x391FD0,  # from pl2f_sp7_tbl$1267
    0x265480: 0x391FD0,  # from pl2f_sp7_tbl$1267
    0x265530: 0x391FD0,  # from pl2f_sp7_tbl$1267
    0x2655F0: 0x391FD0,  # from pl2f_sp7_tbl$1267
    0x265710: 0x391E00,  # from pl2f_sp_tbl$637
    0x265730: 0x392020,  # from pl2f_sp8_tbl$1321
    0x265790: 0x392020,  # from pl2f_sp8_tbl$1321
    0x265830: 0x392020,  # from pl2f_sp8_tbl$1321
    0x2658F0: 0x392020,  # from pl2f_sp8_tbl$1321
    0x265950: 0x392020,  # from pl2f_sp8_tbl$1321
    0x2659C0: 0x391E00,  # from pl2f_sp_tbl$637
    0x2659E0: 0x392038,  # from pl2f_sp9_tbl$1385
    0x265A40: 0x392038,  # from pl2f_sp9_tbl$1385
    0x265AC0: 0x391E00,  # from pl2f_sp_tbl$637
    0x265BC0: 0x391E00,  # from pl2f_sp_tbl$637
    0x265D10: 0x391E00,  # from pl2f_sp_tbl$637
    0x265D30: 0x392050,  # from pl2f_spc_tbl$1450
    0x265D80: 0x392050,  # from pl2f_spc_tbl$1450
    0x265E50: 0x392050,  # from pl2f_spc_tbl$1450
    0x265F10: 0x392050,  # from pl2f_spc_tbl$1450
    0x266030: 0x392068,  # from pl2f_nage0_tbl$1498
    0x266090: 0x392068,  # from pl2f_nage0_tbl$1498
    0x2660E0: 0x392068,  # from pl2f_nage0_tbl$1498
    0x266120: 0x392080,  # from pl2f_nage1_tbl$1499
    0x2661B0: 0x392080,  # from pl2f_nage1_tbl$1499
    0x266250: 0x392080,  # from pl2f_nage1_tbl$1499
    0x2662F0: 0x392080,  # from pl2f_nage1_tbl$1499
    0x266370: 0x392080,  # from pl2f_nage1_tbl$1499
    0x266410: 0x392080,  # from pl2f_nage1_tbl$1499
    0x266490: 0x392080,  # from pl2f_nage1_tbl$1499
    0x266570: 0x3920A0,  # from em2f_sp_move_jmp$1591
    0x266590: 0x3920A0,  # from em2f_sp_move_jmp$1591
    0x2665A0: 0x3920A0,  # from em2f_sp_move_jmp$1591
    0x2665B0: 0x3920A0,  # from em2f_sp_move_jmp$1591
    0x2665C0: 0x3920A0,  # from em2f_sp_move_jmp$1591
    0x266620: 0x3920A0,  # from em2f_sp_move_jmp$1591
    0x2666F0: 0x3920E0,  # from em2f_sp_set_jmp$1642
    0x266720: 0x3920E0,  # from em2f_sp_set_jmp$1642
    0x266730: 0x3920E0,  # from em2f_sp_set_jmp$1642
    0x266740: 0x3920E0,  # from em2f_sp_set_jmp$1642
    0x2687D0: 0x3921D0,  # from pl_mv00_tbl$896
    0x268860: 0x3921D0,  # from pl_mv00_tbl$896
    0x268B10: 0x3921D0,  # from pl_mv00_tbl$896
    0x268D10: 0x3921D0,  # from pl_mv00_tbl$896
    0x268D50: 0x3921E0,  # from pl_mv01_tbl$1006
    0x268DA0: 0x3921E0,  # from pl_mv01_tbl$1006
    0x269080: 0x3921E0,  # from pl_mv01_tbl$1006
    0x2690D0: 0x3921E0,  # from pl_mv01_tbl$1006
    0x269390: 0x3921F0,  # from pl_mv02_tbl$1133
    0x269420: 0x3921F0,  # from pl_mv02_tbl$1133
    0x269710: 0x3921F0,  # from pl_mv02_tbl$1133
    0x269770: 0x3921F0,  # from pl_mv02_tbl$1133
    0x269A90: 0x392200,  # from pl_mv03_tbl$1275
    0x269BD0: 0x392200,  # from pl_mv03_tbl$1275
    0x269ED0: 0x392200,  # from pl_mv03_tbl$1275
    0x26A090: 0x392200,  # from pl_mv03_tbl$1275
    0x26A1E0: 0x392200,  # from pl_mv03_tbl$1275
    0x26A430: 0x392200,  # from pl_mv03_tbl$1275
    0x26A4F0: 0x392200,  # from pl_mv03_tbl$1275
    0x26A6D0: 0x392200,  # from pl_mv03_tbl$1275
    0x26A780: 0x392200,  # from pl_mv03_tbl$1275
    0x26A790: 0x392200,  # from pl_mv03_tbl$1275
    0x26A900: 0x392200,  # from pl_mv03_tbl$1275
    0x26B040: 0x392230,  # from pl_mv06_jmp$1687
    0x26B260: 0x392230,  # from pl_mv06_jmp$1687
    0x26B410: 0x392230,  # from pl_mv06_jmp$1687
    0x26B670: 0x392230,  # from pl_mv06_jmp$1687
    0x26B830: 0x392230,  # from pl_mv06_jmp$1687
    0x26B9F0: 0x392248,  # from pl_mv0B_tbl$1877
    0x26BA90: 0x392248,  # from pl_mv0B_tbl$1877
    0x26BB10: 0x392248,  # from pl_mv0B_tbl$1877
    0x26BB90: 0x392258,  # from pl_mv0C_tbl$1908
    0x26BC60: 0x392258,  # from pl_mv0C_tbl$1908
    0x26BD20: 0x392258,  # from pl_mv0C_tbl$1908
    0x26C240: 0x392270,  # from pl_mv0E_tbl$2023
    0x26C2B0: 0x392270,  # from pl_mv0E_tbl$2023
    0x26C3C0: 0x392270,  # from pl_mv0E_tbl$2023
    0x26C440: 0x392270,  # from pl_mv0E_tbl$2023
    0x26C6D0: 0x392288,  # from pl_mv0F_tbl$2120
    0x26C730: 0x392288,  # from pl_mv0F_tbl$2120
    0x26C7A0: 0x392288,  # from pl_mv0F_tbl$2120
    0x26C8E0: 0x392298,  # from pl_mv11_tbl$2154
    0x26C900: 0x392298,  # from pl_mv11_tbl$2154
    0x26C990: 0x392298,  # from pl_mv11_tbl$2154
    0x26CDA0: 0x3922B0,  # from pl_mv13_tbl$2238
    0x26CE20: 0x3922B0,  # from pl_mv13_tbl$2238
    0x26CFA0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D180: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D1F0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D260: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D2D0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D340: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D3B0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D4F0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D530: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D5A0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D5E0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D620: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D690: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D6D0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D740: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D7C0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D7D0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D7E0: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D830: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26D870: 0x3922E0,  # from pl_dm_init0_jmp$2264
    0x26E200: 0x3923F0,  # from dm1_jmp_tbl$2593
    0x26E260: 0x392410,  # from dm2_jmp_tbl$2666
    0x26E3F0: 0x392410,  # from dm2_jmp_tbl$2666
    0x26E450: 0x392410,  # from dm2_jmp_tbl$2666
    0x26E520: 0x392410,  # from dm2_jmp_tbl$2666
    0x26E540: 0x392410,  # from dm2_jmp_tbl$2666
    0x26E730: 0x392448,  # from dm5_jmp_tbl$2832
    0x26E7B0: 0x392430,  # from dm4_jmp_tbl$2736
    0x26E880: 0x392430,  # from dm4_jmp_tbl$2736
    0x26E920: 0x392430,  # from dm4_jmp_tbl$2736
    0x26EB10: 0x392430,  # from dm4_jmp_tbl$2736
    0x26EB90: 0x392430,  # from dm4_jmp_tbl$2736
    0x26ED10: 0x392448,  # from dm5_jmp_tbl$2832
    0x26EDD0: 0x392448,  # from dm5_jmp_tbl$2832
    0x270090: 0x392480,  # from pl_mv04_jmp$3177
    0x270130: 0x392480,  # from pl_mv04_jmp$3177
    0x270170: 0x392480,  # from pl_mv04_jmp$3177
    0x2701C0: 0x392480,  # from pl_mv04_jmp$3177
    0x270290: 0x392490,  # from plxx_lost_tbl$3227
    0x270330: 0x392490,  # from plxx_lost_tbl$3227
    0x270360: 0x392490,  # from plxx_lost_tbl$3227
    0x2703B0: 0x392490,  # from plxx_lost_tbl$3227
    0x2703E0: 0x3F0F38,  # from pl_move6_jmp$3265
    0x270480: 0x3F0F38,  # from pl_move6_jmp$3265
    0x270550: 0x3924A0,  # from pl_move7_jmp$3302
    0x270710: 0x3924A0,  # from pl_move7_jmp$3302
    0x270730: 0x3924A0,  # from pl_move7_jmp$3302
    0x275550: 0x392CF0,  # from pls00_jmp_tbl$50
    0x275610: 0x392CF0,  # from pls00_jmp_tbl$50
    0x2756E0: 0x392CF0,  # from pls00_jmp_tbl$50
    0x275720: 0x392CF0,  # from pls00_jmp_tbl$50
    0x2758C0: 0x392D00,  # from pls01_jmp_tbl$51
    0x275980: 0x392D00,  # from pls01_jmp_tbl$51
    0x275A00: 0x392D00,  # from pls01_jmp_tbl$51
    0x275A10: 0x392D00,  # from pls01_jmp_tbl$51
    0x275B90: 0x392D10,  # from pls02_jmp_tbl$53
    0x275D00: 0x392D10,  # from pls02_jmp_tbl$53
    0x275D20: 0x392D20,  # from type00_mov_tbl$68
    0x275DA0: 0x392D20,  # from type00_mov_tbl$68
    0x275E10: 0x392D20,  # from type00_mov_tbl$68
    0x275ED0: 0x392D20,  # from type00_mov_tbl$68
    0x275F20: 0x392D10,  # from pls02_jmp_tbl$53
    0x275F30: 0x392D10,  # from pls02_jmp_tbl$53
    0x2760B0: 0x392D30,  # from pls04_jmp_tbl$50
    0x276170: 0x392D30,  # from pls04_jmp_tbl$50
    0x2762A0: 0x392D30,  # from pls04_jmp_tbl$50
    0x2762E0: 0x392D30,  # from pls04_jmp_tbl$50
    0x276430: 0x392D40,  # from pls05_jmp_tbl$53
    0x2764E0: 0x392D40,  # from pls05_jmp_tbl$53
    0x276600: 0x392D40,  # from pls05_jmp_tbl$53
    0x276610: 0x392D40,  # from pls05_jmp_tbl$53
    0x276790: 0x392D50,  # from pls06_jmp_tbl$53
    0x276840: 0x392D50,  # from pls06_jmp_tbl$53
    0x2768A0: 0x392D50,  # from pls06_jmp_tbl$53
    0x2768B0: 0x392D50,  # from pls06_jmp_tbl$53
    0x276AD0: 0x392D60,  # from pls07_jmp_tbl$53
    0x276B90: 0x392D60,  # from pls07_jmp_tbl$53
    0x276CF0: 0x392D60,  # from pls07_jmp_tbl$53
    0x276D00: 0x392D60,  # from pls07_jmp_tbl$53
    0x276E60: 0x392D70,  # from pls08_jmp_tbl$53
    0x276F10: 0x392D70,  # from pls08_jmp_tbl$53
    0x276F30: 0x392D80,  # from type00_mov_tbl$63
    0x277030: 0x392D80,  # from type00_mov_tbl$63
    0x2770B0: 0x392D80,  # from type00_mov_tbl$63
    0x277100: 0x392D80,  # from type00_mov_tbl$63
    0x277170: 0x392D90,  # from pls08_jmp_tbl$99
    0x277250: 0x392D90,  # from pls08_jmp_tbl$99
    0x277320: 0x392D90,  # from pls08_jmp_tbl$99
    0x277340: 0x392D90,  # from pls08_jmp_tbl$99
    0x277450: 0x392DA0,  # from pls0a_jmp_tbl$44
    0x2774D0: 0x392DB0,  # from pls0a_jmp_tbl$53
    0x277560: 0x392DB0,  # from pls0a_jmp_tbl$53
    0x277630: 0x392DA0,  # from pls0a_jmp_tbl$44
    0x277680: 0x392DC0,  # from pls0a_jmp_tbl$78
    0x2777F0: 0x392DC0,  # from pls0a_jmp_tbl$78
    0x277870: 0x392DA0,  # from pls0a_jmp_tbl$44
    0x2778C0: 0x392DD0,  # from pls0a_jmp_tbl$104
    0x2779C0: 0x392DD0,  # from pls0a_jmp_tbl$104
    0x277A20: 0x392DD0,  # from pls0a_jmp_tbl$104
    0x277A40: 0x392DD0,  # from pls0a_jmp_tbl$104
    0x277C80: 0x392DE0,  # from free_mv_tbl$50
    0x277D10: 0x392DE0,  # from free_mv_tbl$50
    0x277DA0: 0x392DE0,  # from free_mv_tbl$50
    0x277E50: 0x392DE0,  # from free_mv_tbl$50
    0x277FF0: 0x392E40,  # from pls0d_fr4_jmp_tbl$105
    0x2780B0: 0x392E40,  # from pls0d_fr4_jmp_tbl$105
    0x2781B0: 0x392E00,  # from pls0d_fr1_jmp_tbl$69
    0x2782D0: 0x392E10,  # from pls0d_fr2_jmp_tbl$78
    0x2783E0: 0x392E20,  # from pls0d_fr5_jmp_tbl$87
    0x278420: 0x392E30,  # from pls0d_fr3_jmp_tbl$96
    0x2784D0: 0x392E50,  # from pls0d_jmp_tbl$127
    0x278590: 0x392E00,  # from pls0d_fr1_jmp_tbl$69
    0x278680: 0x392E10,  # from pls0d_fr2_jmp_tbl$78
    0x278740: 0x392E20,  # from pls0d_fr5_jmp_tbl$87
    0x2787D0: 0x392E50,  # from pls0d_jmp_tbl$127
    0x278830: 0x392E30,  # from pls0d_fr3_jmp_tbl$96
    0x2788A0: 0x392E50,  # from pls0d_jmp_tbl$127
    0x2788B0: 0x392E50,  # from pls0d_jmp_tbl$127
    0x278A00: 0x392E60,  # from eff_jmp_tbl$44
    0x278A40: 0x392E60,  # from eff_jmp_tbl$44
    0x278A60: 0x392E70,  # from eff_move_tbl$57
    0x278BA0: 0x392E98,  # from type_0000_jp$62
    0x278C10: 0x392E98,  # from type_0000_jp$62
    0x278D20: 0x392E98,  # from type_0000_jp$62
    0x278D60: 0x392E70,  # from eff_move_tbl$57
    0x278DA0: 0x392EA8,  # from type_0004_jp$105
    0x278F00: 0x392EA8,  # from type_0004_jp$105
    0x278F60: 0x392EA8,  # from type_0004_jp$105
    0x278FB0: 0x392E70,  # from eff_move_tbl$57
    0x279150: 0x392E70,  # from eff_move_tbl$57
    0x2792A0: 0x392E70,  # from eff_move_tbl$57
    0x2792E0: 0x3F0F78,  # from type_0007_jp$179
    0x279410: 0x392E70,  # from eff_move_tbl$57
    0x279430: 0x3F0F80,  # from type_0008_jp$192
    0x279540: 0x3F0F80,  # from type_0008_jp$192
    0x279630: 0x392E60,  # from eff_jmp_tbl$44
    0x279650: 0x392E60,  # from eff_jmp_tbl$44
    0x279C30: 0x392EF0,  # from free_mv_tbl$61
    0x279D30: 0x392EF0,  # from free_mv_tbl$61
    0x279E30: 0x392EF0,  # from free_mv_tbl$61
    0x279F30: 0x392EF0,  # from free_mv_tbl$61
    0x27A020: 0x392EF0,  # from free_mv_tbl$61
    0x27A110: 0x392EF0,  # from free_mv_tbl$61
    0x27A200: 0x392EF0,  # from free_mv_tbl$61
    0x27A4B0: 0x392F20,  # from pls10_jmp_tbl$95
    0x27A570: 0x392F30,  # from pls10_fr_1_jmp_tbl$108
    0x27A620: 0x392F80,  # from pls10_fr_7_jmp_tbl$169
    0x27A750: 0x392F50,  # from pls10_fr_3_jmp_tbl$134
    0x27A860: 0x392F90,  # from pls10_fr_8_jmp_tbl$180
    0x27A910: 0x392F70,  # from pls10_fr_6_jmp_tbl$158
    0x27AA40: 0x392FA0,  # from pls10_bk_1_jmp_tbl$191
    0x27AB00: 0x392FB0,  # from pls10_jmp_tbl$204
    0x27ABA0: 0x392F20,  # from pls10_jmp_tbl$95
    0x27AC50: 0x392F30,  # from pls10_fr_1_jmp_tbl$108
    0x27ACD0: 0x392F40,  # from pls10_fr_2_jmp_tbl$121
    0x27AD70: 0x392F50,  # from pls10_fr_3_jmp_tbl$134
    0x27AE60: 0x392F60,  # from pls10_fr_5_jmp_tbl$147
    0x27AEE0: 0x392F70,  # from pls10_fr_6_jmp_tbl$158
    0x27AF70: 0x392F80,  # from pls10_fr_7_jmp_tbl$169
    0x27AFD0: 0x392F90,  # from pls10_fr_8_jmp_tbl$180
    0x27B010: 0x392FA0,  # from pls10_bk_1_jmp_tbl$191
    0x27B0E0: 0x392FB0,  # from pls10_jmp_tbl$204
    0x27B120: 0x392FB0,  # from pls10_jmp_tbl$204
    0x27B130: 0x392F60,  # from pls10_fr_5_jmp_tbl$147
    0x27B180: 0x392FB0,  # from pls10_jmp_tbl$204
    0x27B920: 0x392FC0,  # from free_mv_tbl$60
    0x27BA00: 0x392FC0,  # from free_mv_tbl$60
    0x27BAE0: 0x392FC0,  # from free_mv_tbl$60
    0x27BD70: 0x392FD0,  # from pls11_jmp_tbl$86
    0x27BE30: 0x392FE0,  # from pls11_fr_1_jmp_tbl$99
    0x27BEE0: 0x392FF0,  # from pls11_fr_2_jmp_tbl$110
    0x27C010: 0x393000,  # from pls11_fr_3_jmp_tbl$121
    0x27C0C0: 0x393020,  # from pls11_jmp_tbl$141
    0x27C1F0: 0x393010,  # from yami_kasu11_jmp_tbl$132
    0x27C290: 0x392FD0,  # from pls11_jmp_tbl$86
    0x27C330: 0x392FE0,  # from pls11_fr_1_jmp_tbl$99
    0x27C380: 0x393010,  # from yami_kasu11_jmp_tbl$132
    0x27C3C0: 0x393000,  # from pls11_fr_3_jmp_tbl$121
    0x27C410: 0x393020,  # from pls11_jmp_tbl$141
    0x27C450: 0x393010,  # from yami_kasu11_jmp_tbl$132
    0x27C460: 0x393010,  # from yami_kasu11_jmp_tbl$132
    0x27C8A0: 0x393030,  # from pls12_mvjmp_tbl$56
    0x27C8C0: 0x393050,  # from pls12_jmp_tbl$65
    0x27CA20: 0x393050,  # from pls12_jmp_tbl$65
    0x27CBB0: 0x393030,  # from pls12_mvjmp_tbl$56
    0x27CC00: 0x393060,  # from pls12_jmp_tbl1$104
    0x27CD60: 0x393060,  # from pls12_jmp_tbl1$104
    0x27CF60: 0x393030,  # from pls12_mvjmp_tbl$56
    0x27CF80: 0x393070,  # from pls12_jmp_tbl2$151
    0x27D050: 0x393070,  # from pls12_jmp_tbl2$151
    0x27D180: 0x393030,  # from pls12_mvjmp_tbl$56
    0x27D1A0: 0x393080,  # from pls12_jmp_tbl3$187
    0x27D2B0: 0x393080,  # from pls12_jmp_tbl3$187
    0x27D2F0: 0x393080,  # from pls12_jmp_tbl3$187
    0x27D300: 0x393080,  # from pls12_jmp_tbl3$187
    0x27D450: 0x393090,  # from pls16_jmp_tbl$44
    0x27D470: 0x3930B0,  # from type00_jmp_tbl$53
    0x27D510: 0x3930B0,  # from type00_jmp_tbl$53
    0x27D5E0: 0x393090,  # from pls16_jmp_tbl$44
    0x27D630: 0x3930C0,  # from type01_jmp_tbl$78
    0x27D6F0: 0x3930C0,  # from type01_jmp_tbl$78
    0x27D790: 0x393090,  # from pls16_jmp_tbl$44
    0x27D7E0: 0x3930D0,  # from type02_jmp_tbl$103
    0x27D8A0: 0x3930D0,  # from type02_jmp_tbl$103
    0x27D940: 0x393090,  # from pls16_jmp_tbl$44
    0x27D990: 0x3930E0,  # from type03_jmp_tbl$128
    0x27DA50: 0x3930E0,  # from type03_jmp_tbl$128
    0x27DBC0: 0x393090,  # from pls16_jmp_tbl$44
    0x27DC00: 0x3930F0,  # from type04_jmp_tbl$172
    0x27DCB0: 0x3930F0,  # from type04_jmp_tbl$172
    0x27DD30: 0x3930F0,  # from type04_jmp_tbl$172
    0x27DD50: 0x3930F0,  # from type04_jmp_tbl$172
    0x27DF70: 0x393100,  # from pls17_jmp_tbl$56
    0x27E070: 0x393150,  # from pls17_jmp5_tbl$211
    0x27E260: 0x393110,  # from pls17_jmp2_tbl$91
    0x27E2A0: 0x393110,  # from pls17_jmp2_tbl$91
    0x27E4A0: 0x393150,  # from pls17_jmp5_tbl$211
    0x27E730: 0x393130,  # from pls17_jmp4_tbl$159
    0x27E7F0: 0x393130,  # from pls17_jmp4_tbl$159
    0x27E860: 0x393140,  # from pls17_jmp_mv4_tbl$181
    0x27E910: 0x393140,  # from pls17_jmp_mv4_tbl$181
    0x27E9A0: 0x393140,  # from pls17_jmp_mv4_tbl$181
    0x27EAC0: 0x393150,  # from pls17_jmp5_tbl$211
    0x27EAD0: 0x393150,  # from pls17_jmp5_tbl$211
    0x27ECE0: 0x393160,  # from pls19_mvjmp_tbl$57
    0x27ED00: 0x393160,  # from pls19_mvjmp_tbl$57
    0x27ED20: 0x393160,  # from pls19_mvjmp_tbl$57
    0x27ED40: 0x393160,  # from pls19_mvjmp_tbl$57
    0x27ED60: 0x393160,  # from pls19_mvjmp_tbl$57
    0x27ED80: 0x393160,  # from pls19_mvjmp_tbl$57
    0x27EDA0: 0x393160,  # from pls19_mvjmp_tbl$57
    0x27EDC0: 0x393180,  # from pls19_jmp_tbl$70
    0x27EEF0: 0x393180,  # from pls19_jmp_tbl$70
    0x27F020: 0x393190,  # from pls19_jmp_tbl1$75
    0x27F150: 0x393190,  # from pls19_jmp_tbl1$75
    0x27F240: 0x3931A0,  # from pls19_jmp_tbl2$80
    0x27F3C0: 0x3931A0,  # from pls19_jmp_tbl2$80
    0x27F410: 0x3931F0,  # from pls19_mjmp_tbl2$186
    0x27F4B0: 0x3931F0,  # from pls19_mjmp_tbl2$186
    0x27F510: 0x3931F0,  # from pls19_mjmp_tbl2$186
    0x27F5B0: 0x3931B0,  # from pls19_jmp_tbl3$85
    0x27F6F0: 0x3931B0,  # from pls19_jmp_tbl3$85
    0x27F740: 0x393200,  # from pls19_mjmp_tbl0$231
    0x27F800: 0x393200,  # from pls19_mjmp_tbl0$231
    0x27F880: 0x393200,  # from pls19_mjmp_tbl0$231
    0x27F920: 0x3931C0,  # from pls19_jmp_tbl4$90
    0x27F9E0: 0x3931C0,  # from pls19_jmp_tbl4$90
    0x27FAA0: 0x3931D0,  # from pls19_jmp_tbl5$95
    0x27FB80: 0x3931D0,  # from pls19_jmp_tbl5$95
    0x27FC80: 0x3931E0,  # from pls19_jmp_tbl6$100
    0x27FD60: 0x3931E0,  # from pls19_jmp_tbl6$100
    0x27FE20: 0x3931E0,  # from pls19_jmp_tbl6$100
    0x27FE30: 0x3931E0,  # from pls19_jmp_tbl6$100
    0x280D80: 0x393268,  # from efct_mv_tbl$77
    0x281010: 0x393230,  # from free_mv_tbl$63
    0x281100: 0x393230,  # from free_mv_tbl$63
    0x281250: 0x393230,  # from free_mv_tbl$63
    0x281360: 0x393230,  # from free_mv_tbl$63
    0x2814D0: 0x393230,  # from free_mv_tbl$63
    0x2816D0: 0x393230,  # from free_mv_tbl$63
    0x281880: 0x393268,  # from efct_mv_tbl$77
    0x281AA0: 0x393268,  # from efct_mv_tbl$77
    0x2821B0: 0x393230,  # from free_mv_tbl$63
    0x2822E0: 0x393230,  # from free_mv_tbl$63
    0x282A60: 0x393390,  # from free_mv_tbl$46
    0x282B70: 0x3933B0,  # from pls1d_mv0_jmp_tbl$75
    0x282BE0: 0x3933B0,  # from pls1d_mv0_jmp_tbl$75
    0x282C60: 0x3933B0,  # from pls1d_mv0_jmp_tbl$75
    0x282CA0: 0x3933B0,  # from pls1d_mv0_jmp_tbl$75
    0x282CB0: 0x393390,  # from free_mv_tbl$46
    0x282E30: 0x393390,  # from free_mv_tbl$46
    0x284490: 0x393470,  # from free_mv_tbl$61
    0x284560: 0x393470,  # from free_mv_tbl$61
    0x284630: 0x393470,  # from free_mv_tbl$61
    0x285130: 0x3934F0,  # from eff_move_tbl$58
    0x285150: 0x393510,  # from type_0000_jp$63
    0x285240: 0x393520,  # from type_1000_jp$86
    0x2852F0: 0x3934F0,  # from eff_move_tbl$58
    0x285310: 0x393520,  # from type_1000_jp$86
    0x285400: 0x3934F0,  # from eff_move_tbl$58
    0x285420: 0x393530,  # from type_2000_jp$98
    0x2854E0: 0x393530,  # from type_2000_jp$98
    0x2855F0: 0x3934F0,  # from eff_move_tbl$58
    0x285610: 0x393540,  # from type_3000_jp$125
    0x2856D0: 0x393540,  # from type_3000_jp$125
    0x2857F0: 0x3934F0,  # from eff_move_tbl$58
    0x285810: 0x393550,  # from type_4000_jp$153
    0x2858C0: 0x393550,  # from type_4000_jp$153
    0x285910: 0x3934F0,  # from eff_move_tbl$58
    0x285AF0: 0x3934F0,  # from eff_move_tbl$58
    0x285B10: 0x393570,  # from type_7000_jp$200
    0x285B60: 0x393570,  # from type_7000_jp$200
    0x285F30: 0x3935A0,  # from type00_jmp_tbl$66
    0x285FC0: 0x3935A0,  # from type00_jmp_tbl$66
    0x2860B0: 0x3935B0,  # from type01_jmp_tbl$81
    0x286140: 0x3935B0,  # from type01_jmp_tbl$81
    0x2861F0: 0x3935B0,  # from type01_jmp_tbl$81
    0x286350: 0x3935C0,  # from type02_jmp_tbl$116
    0x286430: 0x3935C0,  # from type02_jmp_tbl$116
    0x286570: 0x3935D0,  # from type03_jmp_tbl$137
    0x2866C0: 0x3935D0,  # from type03_jmp_tbl$137
    0x2867B0: 0x3935E0,  # from type04_jmp_tbl$169
    0x286830: 0x3935E0,  # from type04_jmp_tbl$169
    0x286920: 0x3935F0,  # from type05_jmp_tbl$192
    0x286A60: 0x3935F0,  # from type05_jmp_tbl$192
    0x286B00: 0x3935F0,  # from type05_jmp_tbl$192
    0x2875F0: 0x393630,  # from type00_jmp_tbl$133
    0x2876D0: 0x393630,  # from type00_jmp_tbl$133
    0x287730: 0x393640,  # from type01_jmp_tbl$149
    0x287800: 0x393640,  # from type01_jmp_tbl$149
    0x287A40: 0x393670,  # from pls25_ty01_tbl$70
    0x287B40: 0x393660,  # from pls25_ty00_tbl$54
    0x287BC0: 0x393670,  # from pls25_ty01_tbl$70
    0x287C20: 0x393680,  # from pls25_ty02_tbl$81
    0x287D40: 0x393680,  # from pls25_ty02_tbl$81
    0x287E10: 0x393680,  # from pls25_ty02_tbl$81
    0x287E20: 0x393680,  # from pls25_ty02_tbl$81
    0x2880D0: 0x3936E0,  # from type00_mov_tbl$66
    0x288100: 0x3936E0,  # from type00_mov_tbl$66
    0x288180: 0x3936E0,  # from type00_mov_tbl$66
    0x288680: 0x393730,  # from pls26_ty03_tbl$146
    0x288790: 0x393730,  # from pls26_ty03_tbl$146
    0x288830: 0x393740,  # from pls26_ty04_tbl$164
    0x288940: 0x393740,  # from pls26_ty04_tbl$164
    0x288A00: 0x393750,  # from pls26_ty05_tbl$181
    0x288B10: 0x393750,  # from pls26_ty05_tbl$181
    0x288BB0: 0x393760,  # from pls26_ty06_tbl$199
    0x288D60: 0x393760,  # from pls26_ty06_tbl$199
    0x288E90: 0x393770,  # from pls26_ty07_tbl$227
    0x289010: 0x393770,  # from pls26_ty07_tbl$227
    0x289070: 0x393790,  # from pls26_ty09_tbl$262
    0x289170: 0x393780,  # from pls26_ty08_tbl$246
    0x2891F0: 0x393790,  # from pls26_ty09_tbl$262
    0x289250: 0x3937A0,  # from pls26_ty0A_tbl$273
    0x2893F0: 0x3937A0,  # from pls26_ty0A_tbl$273
    0x289480: 0x3937B0,  # from pls26_ty0B_tbl$292
    0x2895A0: 0x3937B0,  # from pls26_ty0B_tbl$292
    0x289630: 0x3937C0,  # from pls26_ty0C_tbl$308
    0x2897B0: 0x3937C0,  # from pls26_ty0C_tbl$308
    0x289810: 0x3937F0,  # from pls26_ty0D_tbl$328
    0x289910: 0x3937F0,  # from pls26_ty0D_tbl$328
    0x289AD0: 0x393820,  # from pls27_ty01_tbl$54
    0x289BE0: 0x393820,  # from pls27_ty01_tbl$54
    0x289C60: 0x393820,  # from pls27_ty01_tbl$54
    0x289CE0: 0x393830,  # from pls27_ty02_tbl$79
    0x289E10: 0x393830,  # from pls27_ty02_tbl$79
    0x289EE0: 0x393830,  # from pls27_ty02_tbl$79
    0x289F60: 0x393840,  # from pls27_ty03_tbl$107
    0x28A0E0: 0x393840,  # from pls27_ty03_tbl$107
    0x28A150: 0x393850,  # from pls27_ty04_tbl$128
    0x28A280: 0x393850,  # from pls27_ty04_tbl$128
    0x28A440: 0x393860,  # from pls27_ty05_tbl$154
    0x28A550: 0x393860,  # from pls27_ty05_tbl$154
    0x28A590: 0x393860,  # from pls27_ty05_tbl$154
    0x28A5A0: 0x393860,  # from pls27_ty05_tbl$154
    0x28ACC0: 0x393890,  # from type00_jmp_tbl$138
    0x28ADC0: 0x393890,  # from type00_jmp_tbl$138
    0x28AED0: 0x3938A0,  # from type01_jmp_tbl$165
    0x28AFE0: 0x3938A0,  # from type01_jmp_tbl$165
    0x28B060: 0x3938A0,  # from type01_jmp_tbl$165
    0x28B080: 0x3938A0,  # from type01_jmp_tbl$165
    0x28B300: 0x3939C0,  # from type00_jmp_tbl$59
    0x28B3E0: 0x3939C0,  # from type00_jmp_tbl$59
    0x28B520: 0x3939D0,  # from type01_jmp_tbl$81
    0x28B610: 0x3939D0,  # from type01_jmp_tbl$81
    0x28B980: 0x3939F0,  # from type02_jmp_tbl$146
    0x28BCC0: 0x3939F0,  # from type02_jmp_tbl$146
    0x28BCE0: 0x393A00,  # from type02_mov_tbl$177
    0x28BDC0: 0x393A00,  # from type02_mov_tbl$177
    0x28BE20: 0x393A00,  # from type02_mov_tbl$177
    0x28BEB0: 0x393A10,  # from type03_jmp_tbl$204
    0x28BFA0: 0x393A10,  # from type03_jmp_tbl$204
    0x28C030: 0x393A10,  # from type03_jmp_tbl$204
    0x28C240: 0x393A20,  # from type04_jmp_tbl$244
    0x28C340: 0x393A20,  # from type04_jmp_tbl$244
    0x28C440: 0x393A30,  # from type05_jmp_tbl$265
    0x28C580: 0x393A30,  # from type05_jmp_tbl$265
    0x28C680: 0x393A40,  # from type06_jmp_tbl$292
    0x28C850: 0x393A40,  # from type06_jmp_tbl$292
    0x28C970: 0x393A50,  # from type07_jmp_tbl$320
    0x28CA00: 0x393A50,  # from type07_jmp_tbl$320
    0x28CAF0: 0x393A60,  # from type08_jmp_tbl$339
    0x28CB80: 0x393A60,  # from type08_jmp_tbl$339
    0x28CD60: 0x393A70,  # from type0a_jmp_tbl$376
    0x28CDF0: 0x393A70,  # from type0a_jmp_tbl$376
    0x28CEA0: 0x393A70,  # from type0a_jmp_tbl$376
    0x28CEC0: 0x393A70,  # from type0a_jmp_tbl$376
    0x28D4D0: 0x393AB0,  # from pls2a_ty00_tbl$106
    0x28D5D0: 0x393AC0,  # from pls2a_ty01_tbl$122
    0x28D630: 0x393AC0,  # from pls2a_ty01_tbl$122
    0x28D810: 0x393B00,  # from pls2a_ty02_tbl$139
    0x28D940: 0x393B00,  # from pls2a_ty02_tbl$139
    0x28D990: 0x393B10,  # from pls2a_ty03_tbl$155
    0x28DB70: 0x393B10,  # from pls2a_ty03_tbl$155
    0x28DED0: 0x393BF0,  # from pls2b_jmp_tbl$59
    0x28E000: 0x393BF0,  # from pls2b_jmp_tbl$59
    0x28E110: 0x393C00,  # from pls2b_jmp_tbl1$64
    0x28E240: 0x393C00,  # from pls2b_jmp_tbl1$64
    0x28E350: 0x393C10,  # from pls2b_jmp_tbl1$69
    0x28E430: 0x393C10,  # from pls2b_jmp_tbl1$69
    0x28E480: 0x393C10,  # from pls2b_jmp_tbl1$69
    0x28E490: 0x393C10,  # from pls2b_jmp_tbl1$69
    0x28E5F0: 0x393C40,  # from pls2c_ty00_tbl$54
    0x28E700: 0x393C40,  # from pls2c_ty00_tbl$54
    0x28E790: 0x393C50,  # from pls2c_ty01_tbl$72
    0x28E930: 0x393C50,  # from pls2c_ty01_tbl$72
    0x28E9F0: 0x393C60,  # from pls2c_ty02_tbl$94
    0x28EAF0: 0x393C60,  # from pls2c_ty02_tbl$94
    0x28EBB0: 0x393C70,  # from pls2c_ty03_tbl$117
    0x28ED00: 0x393C70,  # from pls2c_ty03_tbl$117
    0x28EDD0: 0x393C80,  # from pls2c_ty04_tbl$141
    0x28EEB0: 0x393C80,  # from pls2c_ty04_tbl$141
    0x28F020: 0x393D00,  # from pls2c_ty05_tbl$169
    0x28F100: 0x393D00,  # from pls2c_ty05_tbl$169
    0x28F250: 0x393D00,  # from pls2c_ty05_tbl$169
    0x28F260: 0x393D00,  # from pls2c_ty05_tbl$169
    0x28F590: 0x393D30,  # from free_mv_tbl$53
    0x28F620: 0x393D30,  # from free_mv_tbl$53
    0x28F6A0: 0x393D30,  # from free_mv_tbl$53
    0x28F720: 0x393D30,  # from free_mv_tbl$53
    0x28FD70: 0x393DA0,  # from pls2d_fr2_mov_jmp_tbl$158
    0x28FE00: 0x393DA0,  # from pls2d_fr2_mov_jmp_tbl$158
    0x28FE60: 0x393DA0,  # from pls2d_fr2_mov_jmp_tbl$158
    0x2901F0: 0x393D30,  # from free_mv_tbl$53
    0x291C60: 0x393EB0,  # from type00_move_jmp_tbl$68
    0x291D40: 0x393EB0,  # from type00_move_jmp_tbl$68
    0x291DA0: 0x3F1068,  # from type00_mv_jmp$85
    0x291E70: 0x393EC0,  # from type01_move_jmp_tbl$99
    0x291EB0: 0x393EC0,  # from type01_move_jmp_tbl$99
    0x291FD0: 0x393ED0,  # from type02_move_jmp_tbl$114
    0x292080: 0x393ED0,  # from type02_move_jmp_tbl$114
    0x292330: 0x393EF0,  # from type03_move_jmp_tbl$153
    0x292370: 0x393EF0,  # from type03_move_jmp_tbl$153
    0x2924A0: 0x393F00,  # from type04_move_jmp_tbl$180
    0x2924E0: 0x393F00,  # from type04_move_jmp_tbl$180
    0x2925C0: 0x393F10,  # from type05_move_jmp_tbl$193
    0x292690: 0x393F10,  # from type05_move_jmp_tbl$193
    0x292EE0: 0x393FB0,  # from type07_move_jmp_tbl$308
    0x292F80: 0x393FB0,  # from type07_move_jmp_tbl$308
    0x29A9D0: 0x3943B0,  # from set_col_tbl
    0x29AB30: 0x3943B0,  # from set_col_tbl
    0x29ACA0: 0x3943B0,  # from set_col_tbl
    0x29AE70: 0x3943B0,  # from set_col_tbl
    0x29AFF0: 0x3943B0,  # from set_col_tbl
    0x29B160: 0x3943B0,  # from set_col_tbl
    0x29B1C0: 0x3943B0,  # from set_col_tbl
    0x29C700: 0x394430,  # from pshl03_set_tbl$38
    0x29C760: 0x394430,  # from pshl03_set_tbl$38
    0x29F320: 0x394540,  # from pshl0b_set_tbl$38
    0x29F380: 0x394540,  # from pshl0b_set_tbl$38
    0x29FA10: 0x394540,  # from pshl0b_set_tbl$38
    0x2A0030: 0x394590,  # from pshl0d_set_tbl$38
    0x2A0090: 0x394590,  # from pshl0d_set_tbl$38
    0x2A00F0: 0x394590,  # from pshl0d_set_tbl$38
    0x2A0150: 0x394590,  # from pshl0d_set_tbl$38
    0x2A01B0: 0x394590,  # from pshl0d_set_tbl$38
    0x2A0210: 0x3945C0,  # from pshl0d_00_jmp_tbl$45
    0x2A03B0: 0x3945D0,  # from pshl0d_01_jmp_tbl$53
    0x2A0560: 0x3945E0,  # from pshl0d_02_jmp_tbl$61
    0x2A0710: 0x3945F0,  # from pshl0d_05_jmp_tbl$69
    0x2A08C0: 0x394600,  # from pshl0d_08_jmp_tbl$77
    0x2A0A80: 0x394600,  # from pshl0d_08_jmp_tbl$77
    0x2A0BF0: 0x394600,  # from pshl0d_08_jmp_tbl$77
    0x2A0D70: 0x394600,  # from pshl0d_08_jmp_tbl$77
    0x2A0FA0: 0x394650,  # from pshl0e_000_jmp_tbl$50
    0x2A1170: 0x394660,  # from pshl0e_es_jmp_tbl$58
    0x2A1350: 0x394650,  # from pshl0e_000_jmp_tbl$50
    0x2A1480: 0x394660,  # from pshl0e_es_jmp_tbl$58
    0x2A15B0: 0x394650,  # from pshl0e_000_jmp_tbl$50
    0x2A16F0: 0x394660,  # from pshl0e_es_jmp_tbl$58
    0x2A17E0: 0x394660,  # from pshl0e_es_jmp_tbl$58
    0x2A1A10: 0x3946D0,  # from pshl0e_001_jmp_tbl$50
    0x2A1BD0: 0x3946E0,  # from pshl0e_esj_jmp_tbl$58
    0x2A1D90: 0x3946D0,  # from pshl0e_001_jmp_tbl$50
    0x2A1F10: 0x3946E0,  # from pshl0e_esj_jmp_tbl$58
    0x2A2090: 0x3946E0,  # from pshl0e_esj_jmp_tbl$58
    0x2A21D0: 0x3946E0,  # from pshl0e_esj_jmp_tbl$58
    0x2A2300: 0x3946F0,  # from dark_jmp_tbl$44
    0x2A23F0: 0x3946F0,  # from dark_jmp_tbl$44
    0x2A2610: 0x3946F0,  # from dark_jmp_tbl$44
    0x2A2630: 0x3946F0,  # from dark_jmp_tbl$44
    0x2A2750: 0x394700,  # from pshl0f_00_jmp_tbl$44
    0x2A29F0: 0x394700,  # from pshl0f_00_jmp_tbl$44
    0x2A2B10: 0x394700,  # from pshl0f_00_jmp_tbl$44
    0x2A2C30: 0x394700,  # from pshl0f_00_jmp_tbl$44
    0x2A2DB0: 0x394710,  # from pshl10_00_jmp_tbl$45
    0x2A2EF0: 0x394720,  # from pshl10_01_jmp_tbl$53
    0x2A3090: 0x394710,  # from pshl10_00_jmp_tbl$45
    0x2A31B0: 0x394720,  # from pshl10_01_jmp_tbl$53
    0x2A3250: 0x394710,  # from pshl10_00_jmp_tbl$45
    0x2A3320: 0x394720,  # from pshl10_01_jmp_tbl$53
    0x2A3410: 0x394720,  # from pshl10_01_jmp_tbl$53
    0x2A35A0: 0x394730,  # from pls11_yasakazuki_jmp_tbl$44
    0x2A3650: 0x394730,  # from pls11_yasakazuki_jmp_tbl$44
    0x2A3710: 0x394730,  # from pls11_yasakazuki_jmp_tbl$44
    0x2A39C0: 0x394740,  # from pshl11_00_jmp_tbl$91
    0x2A3B40: 0x394750,  # from pshl11_01_jmp_tbl$99
    0x2A3CC0: 0x394760,  # from pshl11_02_jmp_tbl$107
    0x2A3DD0: 0x394740,  # from pshl11_00_jmp_tbl$91
    0x2A3E90: 0x394750,  # from pshl11_01_jmp_tbl$99
    0x2A3F50: 0x394760,  # from pshl11_02_jmp_tbl$107
    0x2A3FE0: 0x394740,  # from pshl11_00_jmp_tbl$91
    0x2A40A0: 0x394750,  # from pshl11_01_jmp_tbl$99
    0x2A4170: 0x394760,  # from pshl11_02_jmp_tbl$107
    0x2A4340: 0x394760,  # from pshl11_02_jmp_tbl$107
    0x2A4460: 0x394770,  # from pshl12_jmp_tbl$44
    0x2A4480: 0x3947A0,  # from pshl12_00_jmp_tbl$52
    0x2A4620: 0x3947A0,  # from pshl12_00_jmp_tbl$52
    0x2A46C0: 0x3947A0,  # from pshl12_00_jmp_tbl$52
    0x2A4700: 0x3947B0,  # from pshl12_08_jmp_tbl$91
    0x2A4710: 0x394770,  # from pshl12_jmp_tbl$44
    0x2A4730: 0x3947B0,  # from pshl12_08_jmp_tbl$91
    0x2A4900: 0x3947B0,  # from pshl12_08_jmp_tbl$91
    0x2A4970: 0x3947B0,  # from pshl12_08_jmp_tbl$91
    0x2A4AF0: 0x3947C0,  # from adrs_13_tbl$38
    0x2A4B50: 0x3947D0,  # from pshl13_00_jmp_tbl$45
    0x2A4D70: 0x3947D0,  # from pshl13_00_jmp_tbl$45
    0x2A4ED0: 0x3947C0,  # from adrs_13_tbl$38
    0x2A4F30: 0x394810,  # from pshl13_01_jmp_tbl$83
    0x2A5190: 0x394810,  # from pshl13_01_jmp_tbl$83
    0x2A5300: 0x394810,  # from pshl13_01_jmp_tbl$83
    0x2A53F0: 0x3947D0,  # from pshl13_00_jmp_tbl$45
    0x2A5510: 0x394810,  # from pshl13_01_jmp_tbl$83
    0x2A5630: 0x394840,  # from pshl14_jmp_tbl$44
    0x2A5650: 0x394860,  # from pshl14_00_jmp_tbl$52
    0x2A5820: 0x394860,  # from pshl14_00_jmp_tbl$52
    0x2A58E0: 0x394860,  # from pshl14_00_jmp_tbl$52
    0x2A59C0: 0x3948B0,  # from pshl14_02_jmp_tbl$269
    0x2A59D0: 0x394840,  # from pshl14_jmp_tbl$44
    0x2A59F0: 0x394870,  # from pshl14_04_jmp_tbl$99
    0x2A5B00: 0x394870,  # from pshl14_04_jmp_tbl$99
    0x2A5BD0: 0x394870,  # from pshl14_04_jmp_tbl$99
    0x2A5BF0: 0x394840,  # from pshl14_jmp_tbl$44
    0x2A5C10: 0x394880,  # from pshl14_06_jmp_tbl$131
    0x2A5F20: 0x394880,  # from pshl14_06_jmp_tbl$131
    0x2A6050: 0x394880,  # from pshl14_06_jmp_tbl$131
    0x2A6130: 0x394840,  # from pshl14_jmp_tbl$44
    0x2A6150: 0x394890,  # from pshl14_08_jmp_tbl$197
    0x2A6310: 0x394890,  # from pshl14_08_jmp_tbl$197
    0x2A6440: 0x394890,  # from pshl14_08_jmp_tbl$197
    0x2A6520: 0x394840,  # from pshl14_jmp_tbl$44
    0x2A6540: 0x3948A0,  # from pshl14_0a_jmp_tbl$245
    0x2A6650: 0x3948A0,  # from pshl14_0a_jmp_tbl$245
    0x2A6700: 0x394840,  # from pshl14_jmp_tbl$44
    0x2A6720: 0x3948B0,  # from pshl14_02_jmp_tbl$269
    0x2A6830: 0x3948B0,  # from pshl14_02_jmp_tbl$269
    0x2A6900: 0x3948B0,  # from pshl14_02_jmp_tbl$269
    0x2A6920: 0x3948A0,  # from pshl14_0a_jmp_tbl$245
    0x2A6A60: 0x3948C0,  # from pshl16_move_jmp_tbl$44
    0x2A6A80: 0x3948E0,  # from type00_move_jmp_tbl$52
    0x2A6C60: 0x3948E0,  # from type00_move_jmp_tbl$52
    0x2A6D10: 0x3948C0,  # from pshl16_move_jmp_tbl$44
    0x2A6D30: 0x394910,  # from type01_move_jmp_tbl$78
    0x2A6ED0: 0x394910,  # from type01_move_jmp_tbl$78
    0x2A7000: 0x394930,  # from type02_move_jmp_tbl$139
    0x2A7120: 0x3948C0,  # from pshl16_move_jmp_tbl$44
    0x2A7140: 0x394930,  # from type02_move_jmp_tbl$139
    0x2A72A0: 0x394930,  # from type02_move_jmp_tbl$139
    0x2A7390: 0x3948C0,  # from pshl16_move_jmp_tbl$44
    0x2A73B0: 0x394940,  # from type03_move_jmp_tbl$170
    0x2A7520: 0x394940,  # from type03_move_jmp_tbl$170
    0x2A7650: 0x3948C0,  # from pshl16_move_jmp_tbl$44
    0x2A7670: 0x394950,  # from type04_move_jmp_tbl$202
    0x2A7800: 0x394950,  # from type04_move_jmp_tbl$202
    0x2A78D0: 0x394950,  # from type04_move_jmp_tbl$202
    0x2A7930: 0x394950,  # from type04_move_jmp_tbl$202
    0x2A7A50: 0x394960,  # from pshl17_00_jmp_tbl$44
    0x2A7C60: 0x394960,  # from pshl17_00_jmp_tbl$44
    0x2A7D20: 0x394960,  # from pshl17_00_jmp_tbl$44
    0x2A7DE0: 0x394960,  # from pshl17_00_jmp_tbl$44
    0x2A7F00: 0x394970,  # from pshl18_00_jmp_tbl$44
    0x2A8060: 0x394970,  # from pshl18_00_jmp_tbl$44
    0x2A81D0: 0x394970,  # from pshl18_00_jmp_tbl$44
    0x2A82C0: 0x394970,  # from pshl18_00_jmp_tbl$44
    0x2A83E0: 0x394980,  # from pshl19_jmp_tbl$44
    0x2A8400: 0x3949A0,  # from pshl19_00_jmp_tbl$52
    0x2A85E0: 0x3949A0,  # from pshl19_00_jmp_tbl$52
    0x2A8680: 0x3949A0,  # from pshl19_00_jmp_tbl$52
    0x2A8770: 0x394980,  # from pshl19_jmp_tbl$44
    0x2A8790: 0x3949B0,  # from pshl19_01_jmp_tbl$106
    0x2A89D0: 0x3949B0,  # from pshl19_01_jmp_tbl$106
    0x2A8AE0: 0x3949B0,  # from pshl19_01_jmp_tbl$106
    0x2A8BD0: 0x394980,  # from pshl19_jmp_tbl$44
    0x2A8BF0: 0x3949C0,  # from pshl19_02_jmp_tbl$164
    0x2A8D50: 0x3949C0,  # from pshl19_02_jmp_tbl$164
    0x2A8FE0: 0x3949C0,  # from pshl19_02_jmp_tbl$164
    0x2A9120: 0x394980,  # from pshl19_jmp_tbl$44
    0x2A9140: 0x3949D0,  # from pshl19_03_jmp_tbl$239
    0x2A92E0: 0x3949D0,  # from pshl19_03_jmp_tbl$239
    0x2A9620: 0x3949D0,  # from pshl19_03_jmp_tbl$239
    0x2A9650: 0x394980,  # from pshl19_jmp_tbl$44
    0x2A9670: 0x3949E0,  # from pshl19_04_jmp_tbl$309
    0x2A9770: 0x3949E0,  # from pshl19_04_jmp_tbl$309
    0x2A98B0: 0x3949E0,  # from pshl19_04_jmp_tbl$309
    0x2A98F0: 0x394980,  # from pshl19_jmp_tbl$44
    0x2A9910: 0x3949F0,  # from pshl19_05_jmp_tbl$345
    0x2A9AA0: 0x3949F0,  # from pshl19_05_jmp_tbl$345
    0x2A9B90: 0x3949F0,  # from pshl19_05_jmp_tbl$345
    0x2A9BC0: 0x3949F0,  # from pshl19_05_jmp_tbl$345
    0x2A9C90: 0x394A00,  # from pshl1b_set_tbl$38
    0x2A9CF0: 0x394A20,  # from pshl1b_00_jmp_tbl$45
    0x2A9E50: 0x394A20,  # from pshl1b_00_jmp_tbl$45
    0x2A9FC0: 0x394A00,  # from pshl1b_set_tbl$38
    0x2AA020: 0x394A30,  # from pshl1b_01_jmp_tbl$90
    0x2AA1A0: 0x394A30,  # from pshl1b_01_jmp_tbl$90
    0x2AA360: 0x394A00,  # from pshl1b_set_tbl$38
    0x2AA3C0: 0x394A40,  # from pshl1b_02_jmp_tbl$142
    0x2AA510: 0x394A40,  # from pshl1b_02_jmp_tbl$142
    0x2AA690: 0x394A40,  # from pshl1b_02_jmp_tbl$142
    0x2AA7B0: 0x394A40,  # from pshl1b_02_jmp_tbl$142
    0x2AA9A0: 0x394A50,  # from adrs1c_tbl$38
    0x2AAA00: 0x394A90,  # from pshl1c_00_jmp_tbl$45
    0x2AAC60: 0x394A90,  # from pshl1c_00_jmp_tbl$45
    0x2AADD0: 0x394A90,  # from pshl1c_00_jmp_tbl$45
    0x2AAEF0: 0x394AA0,  # from pshl1c_02_jmp_tbl$119
    0x2AB120: 0x394A50,  # from adrs1c_tbl$38
    0x2AB180: 0x394AA0,  # from pshl1c_02_jmp_tbl$119
    0x2AB280: 0x394AA0,  # from pshl1c_02_jmp_tbl$119
    0x2AB340: 0x394A50,  # from adrs1c_tbl$38
    0x2AB3A0: 0x394AB0,  # from pshl1c_03_jmp_tbl$161
    0x2AB3E0: 0x394AB0,  # from pshl1c_03_jmp_tbl$161
    0x2AB490: 0x394AC0,  # from pshl1c_04_jmp_tbl$198
    0x2AB540: 0x394A50,  # from adrs1c_tbl$38
    0x2AB5A0: 0x394AC0,  # from pshl1c_04_jmp_tbl$198
    0x2AB5E0: 0x394AC0,  # from pshl1c_04_jmp_tbl$198
    0x2AB690: 0x394A50,  # from adrs1c_tbl$38
    0x2AB6F0: 0x394AD0,  # from pshl1c_05_jmp_tbl$224
    0x2AB7F0: 0x394AD0,  # from pshl1c_05_jmp_tbl$224
    0x2AB870: 0x394AD0,  # from pshl1c_05_jmp_tbl$224
    0x2AB8D0: 0x394AD0,  # from pshl1c_05_jmp_tbl$224
    0x2AB9A0: 0x394AE0,  # from pshl1d_set_tbl$38
    0x2ABA00: 0x394B00,  # from pshl1d_00_jmp_tbl$45
    0x2ABBC0: 0x394B30,  # from pshl1d_03_jmp_tbl$118
    0x2ABC40: 0x394AE0,  # from pshl1d_set_tbl$38
    0x2ABCA0: 0x394B10,  # from pshl1d_01_jmp_tbl$70
    0x2ABD00: 0x394AE0,  # from pshl1d_set_tbl$38
    0x2ABD60: 0x394B20,  # from pshl1d_02_jmp_tbl$84
    0x2ABEB0: 0x394B20,  # from pshl1d_02_jmp_tbl$84
    0x2ABFB0: 0x394AE0,  # from pshl1d_set_tbl$38
    0x2AC010: 0x394B30,  # from pshl1d_03_jmp_tbl$118
    0x2AC0A0: 0x394AE0,  # from pshl1d_set_tbl$38
    0x2AC100: 0x394B40,  # from pshl1d_04_jmp_tbl$133
    0x2AC260: 0x394B40,  # from pshl1d_04_jmp_tbl$133
    0x2AC370: 0x394B40,  # from pshl1d_04_jmp_tbl$133
    0x2AC430: 0x394B40,  # from pshl1d_04_jmp_tbl$133
    0x2AC650: 0x394B50,  # from pshl1e_jmp_tbl$50
    0x2AC670: 0x394B70,  # from type00_jmp_tbl$58
    0x2AC7A0: 0x394B70,  # from type00_jmp_tbl$58
    0x2AC890: 0x394B70,  # from type00_jmp_tbl$58
    0x2AC8A0: 0x394B50,  # from pshl1e_jmp_tbl$50
    0x2AC8C0: 0x394B80,  # from type01_jmp_tbl$83
    0x2ACA00: 0x394B80,  # from type01_jmp_tbl$83
    0x2ACA90: 0x394B80,  # from type01_jmp_tbl$83
    0x2ACAA0: 0x394B50,  # from pshl1e_jmp_tbl$50
    0x2ACAC0: 0x394B90,  # from type02_jmp_tbl$109
    0x2ACC00: 0x394B90,  # from type02_jmp_tbl$109
    0x2ACD80: 0x394B90,  # from type02_jmp_tbl$109
    0x2ACE30: 0x394B50,  # from pshl1e_jmp_tbl$50
    0x2ACE50: 0x394BA0,  # from type03_jmp_tbl$154
    0x2ACFA0: 0x394BA0,  # from type03_jmp_tbl$154
    0x2AD020: 0x394BA0,  # from type03_jmp_tbl$154
    0x2AD110: 0x394B50,  # from pshl1e_jmp_tbl$50
    0x2AD130: 0x394BB0,  # from type04_jmp_tbl$189
    0x2AD270: 0x394BB0,  # from type04_jmp_tbl$189
    0x2AD3F0: 0x394BB0,  # from type04_jmp_tbl$189
    0x2AD430: 0x394BB0,  # from type04_jmp_tbl$189
    0x2AD540: 0x394BC0,  # from pshl20_000_jmp_tbl$44
    0x2AD650: 0x394BC0,  # from pshl20_000_jmp_tbl$44
    0x2AD670: 0x394BD0,  # from pshl20_00_mov_jp$57
    0x2AD700: 0x394BD0,  # from pshl20_00_mov_jp$57
    0x2AD720: 0x394BC0,  # from pshl20_000_jmp_tbl$44
    0x2AD770: 0x394BC0,  # from pshl20_000_jmp_tbl$44
    0x2AD880: 0x394BE0,  # from pshl21_00_jmp_tbl$44
    0x2ADAD0: 0x394BE0,  # from pshl21_00_jmp_tbl$44
    0x2ADC00: 0x394BE0,  # from pshl21_00_jmp_tbl$44
    0x2ADC20: 0x394BF0,  # from pshl21_00_die_tbl$90
    0x2ADCB0: 0x394BF0,  # from pshl21_00_die_tbl$90
    0x2ADD90: 0x394BF0,  # from pshl21_00_die_tbl$90
    0x2ADDE0: 0x394BF0,  # from pshl21_00_die_tbl$90
    0x2ADE20: 0x394BE0,  # from pshl21_00_jmp_tbl$44
    0x2ADF40: 0x394C00,  # from pshl22_set_tbl$38
    0x2ADFA0: 0x394C40,  # from pshl22_00_jmp_tbl$45
    0x2AE150: 0x394C40,  # from pshl22_00_jmp_tbl$45
    0x2AE1F0: 0x394C00,  # from pshl22_set_tbl$38
    0x2AE250: 0x394C50,  # from pshl22_01_jmp_tbl$81
    0x2AE360: 0x394C50,  # from pshl22_01_jmp_tbl$81
    0x2AE3F0: 0x394C00,  # from pshl22_set_tbl$38
    0x2AE450: 0x394C60,  # from pshl22_02_jmp_tbl$107
    0x2AE570: 0x394C60,  # from pshl22_02_jmp_tbl$107
    0x2AE690: 0x394C00,  # from pshl22_set_tbl$38
    0x2AE6F0: 0x394C70,  # from pshl22_03_jmp_tbl$140
    0x2AE7F0: 0x394C70,  # from pshl22_03_jmp_tbl$140
    0x2AE930: 0x394C70,  # from pshl22_03_jmp_tbl$140
    0x2AEA10: 0x394C70,  # from pshl22_03_jmp_tbl$140
    0x2AEC80: 0x394C80,  # from pshl23_jmp_tbl$53
    0x2AEE20: 0x394C80,  # from pshl23_jmp_tbl$53
    0x2AEF00: 0x394C80,  # from pshl23_jmp_tbl$53
    0x2AEFC0: 0x394C80,  # from pshl23_jmp_tbl$53
    0x2AF1E0: 0x394C90,  # from pshl25_set_tbl$38
    0x2AF240: 0x394CB0,  # from pshl25_00_jmp_tbl$54
    0x2AF4E0: 0x394CB0,  # from pshl25_00_jmp_tbl$54
    0x2AF570: 0x394CC0,  # from pshl25_00_mov_tbl$83
    0x2AF830: 0x394CC0,  # from pshl25_00_mov_tbl$83
    0x2AF880: 0x394CC0,  # from pshl25_00_mov_tbl$83
    0x2AF8F0: 0x394DF0,  # from pshl25_07_jmp_tbl$549
    0x2AF910: 0x394D30,  # from pshl25_00_die_tbl$142
    0x2AF9E0: 0x394D30,  # from pshl25_00_die_tbl$142
    0x2AFA70: 0x394D30,  # from pshl25_00_die_tbl$142
    0x2AFAC0: 0x394C90,  # from pshl25_set_tbl$38
    0x2AFB20: 0x394D40,  # from pshl25_01_jmp_tbl$176
    0x2AFCC0: 0x394D40,  # from pshl25_01_jmp_tbl$176
    0x2AFD50: 0x394D40,  # from pshl25_01_jmp_tbl$176
    0x2AFE20: 0x394C90,  # from pshl25_set_tbl$38
    0x2AFE80: 0x394D50,  # from pshl25_02_jmp_tbl$226
    0x2AFFD0: 0x394D50,  # from pshl25_02_jmp_tbl$226
    0x2B00C0: 0x394D50,  # from pshl25_02_jmp_tbl$226
    0x2B0190: 0x394C90,  # from pshl25_set_tbl$38
    0x2B01F0: 0x394D60,  # from pshl25_03_jmp_tbl$273
    0x2B0360: 0x394D60,  # from pshl25_03_jmp_tbl$273
    0x2B0380: 0x394D70,  # from pshl25_03_mov_tbl$289
    0x2B0430: 0x394D70,  # from pshl25_03_mov_tbl$289
    0x2B0570: 0x394D70,  # from pshl25_03_mov_tbl$289
    0x2B0640: 0x394D70,  # from pshl25_03_mov_tbl$289
    0x2B06E0: 0x394D70,  # from pshl25_03_mov_tbl$289
    0x2B0730: 0x394D90,  # from pshl25_04_jmp_tbl$373
    0x2B0800: 0x394C90,  # from pshl25_set_tbl$38
    0x2B0860: 0x394D90,  # from pshl25_04_jmp_tbl$373
    0x2B09D0: 0x394D90,  # from pshl25_04_jmp_tbl$373
    0x2B09F0: 0x394DA0,  # from pshl25_04_mov_tbl$389
    0x2B0AE0: 0x394DA0,  # from pshl25_04_mov_tbl$389
    0x2B0CA0: 0x394DA0,  # from pshl25_04_mov_tbl$389
    0x2B0CF0: 0x394C90,  # from pshl25_set_tbl$38
    0x2B0D50: 0x394DD0,  # from pshl25_05_jmp_tbl$436
    0x2B0F20: 0x394DD0,  # from pshl25_05_jmp_tbl$436
    0x2B1040: 0x394DD0,  # from pshl25_05_jmp_tbl$436
    0x2B1120: 0x394C90,  # from pshl25_set_tbl$38
    0x2B1180: 0x394DE0,  # from pshl25_06_jmp_tbl$495
    0x2B12E0: 0x394DE0,  # from pshl25_06_jmp_tbl$495
    0x2B1440: 0x394DE0,  # from pshl25_06_jmp_tbl$495
    0x2B1510: 0x394C90,  # from pshl25_set_tbl$38
    0x2B1570: 0x394DF0,  # from pshl25_07_jmp_tbl$549
    0x2B1800: 0x394DF0,  # from pshl25_07_jmp_tbl$549
    0x2B1890: 0x394E80,  # from pshl25_07_mov_tbl$573
    0x2B1FB0: 0x394E80,  # from pshl25_07_mov_tbl$573
    0x2B2000: 0x394E80,  # from pshl25_07_mov_tbl$573
    0x2B2070: 0x394DF0,  # from pshl25_07_jmp_tbl$549
    0x2B2150: 0x394FB0,  # from pshl26_jmp_tbl$44
    0x2B21B0: 0x394FD0,  # from pshl26_00_jmp_tbl$49
    0x2B2350: 0x394FD0,  # from pshl26_00_jmp_tbl$49
    0x2B2480: 0x394FD0,  # from pshl26_00_jmp_tbl$49
    0x2B2580: 0x394FB0,  # from pshl26_jmp_tbl$44
    0x2B25E0: 0x394FE0,  # from pshl26_01_jmp_tbl$110
    0x2B2770: 0x394FE0,  # from pshl26_01_jmp_tbl$110
    0x2B28F0: 0x394FE0,  # from pshl26_01_jmp_tbl$110
    0x2B2A00: 0x394FB0,  # from pshl26_jmp_tbl$44
    0x2B2A60: 0x394FF0,  # from pshl26_02_jmp_tbl$176
    0x2B2C50: 0x394FF0,  # from pshl26_02_jmp_tbl$176
    0x2B2DE0: 0x395000,  # from pshl26_02_mov_tbl$205
    0x2B2FB0: 0x395000,  # from pshl26_02_mov_tbl$205
    0x2B3160: 0x395000,  # from pshl26_02_mov_tbl$205
    0x2B31C0: 0x394FF0,  # from pshl26_02_jmp_tbl$176
    0x2B32A0: 0x394FB0,  # from pshl26_jmp_tbl$44
    0x2B3300: 0x395010,  # from pshl26_04_jmp_tbl$286
    0x2B3520: 0x395010,  # from pshl26_04_jmp_tbl$286
    0x2B3690: 0x395038,  # from pshl26_04_mov_tbl$312
    0x2B3870: 0x395038,  # from pshl26_04_mov_tbl$312
    0x2B39F0: 0x395038,  # from pshl26_04_mov_tbl$312
    0x2B3A20: 0x395010,  # from pshl26_04_jmp_tbl$286
    0x2B3B20: 0x395010,  # from pshl26_04_jmp_tbl$286
    0x2B3C80: 0x395050,  # from pshl27_00_jmp_tbl$51
    0x2B3E40: 0x395050,  # from pshl27_00_jmp_tbl$51
    0x2B3EC0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B3FF0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B40C0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B4100: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B4120: 0x3950B0,  # from pshl27_00_03_tbl$146
    0x2B41B0: 0x3950B0,  # from pshl27_00_03_tbl$146
    0x2B42D0: 0x3950B0,  # from pshl27_00_03_tbl$146
    0x2B43A0: 0x3950B0,  # from pshl27_00_03_tbl$146
    0x2B44A0: 0x3950B0,  # from pshl27_00_03_tbl$146
    0x2B44E0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B4500: 0x3950D0,  # from pshl27_00_04_tbl$208
    0x2B4530: 0x3950D0,  # from pshl27_00_04_tbl$208
    0x2B4630: 0x3950D0,  # from pshl27_00_04_tbl$208
    0x2B4790: 0x3950D0,  # from pshl27_00_04_tbl$208
    0x2B4850: 0x3950D0,  # from pshl27_00_04_tbl$208
    0x2B48D0: 0x3950D0,  # from pshl27_00_04_tbl$208
    0x2B4980: 0x3950D0,  # from pshl27_00_04_tbl$208
    0x2B49C0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B4A60: 0x3950F0,  # from pshl27_00_05_tbl$282
    0x2B4B00: 0x3950F0,  # from pshl27_00_05_tbl$282
    0x2B4BF0: 0x3950F0,  # from pshl27_00_05_tbl$282
    0x2B4C90: 0x3950F0,  # from pshl27_00_05_tbl$282
    0x2B4D30: 0x3950F0,  # from pshl27_00_05_tbl$282
    0x2B4D70: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B4D90: 0x395110,  # from pshl27_00_06_tbl$338
    0x2B4E40: 0x395110,  # from pshl27_00_06_tbl$338
    0x2B4F70: 0x395110,  # from pshl27_00_06_tbl$338
    0x2B5090: 0x395110,  # from pshl27_00_06_tbl$338
    0x2B50F0: 0x395110,  # from pshl27_00_06_tbl$338
    0x2B5140: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B52C0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B52E0: 0x395128,  # from pshl27_00_08_tbl$449
    0x2B5380: 0x395128,  # from pshl27_00_08_tbl$449
    0x2B5420: 0x395128,  # from pshl27_00_08_tbl$449
    0x2B5460: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B5480: 0x395140,  # from pshl27_00_09_tbl$472
    0x2B54D0: 0x395140,  # from pshl27_00_09_tbl$472
    0x2B55F0: 0x395140,  # from pshl27_00_09_tbl$472
    0x2B5660: 0x395140,  # from pshl27_00_09_tbl$472
    0x2B5750: 0x395140,  # from pshl27_00_09_tbl$472
    0x2B5790: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B57E0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B5830: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B5880: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B58D0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B5920: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B5940: 0x395158,  # from pshl27_00_0f_tbl$554
    0x2B59C0: 0x395158,  # from pshl27_00_0f_tbl$554
    0x2B5A30: 0x395158,  # from pshl27_00_0f_tbl$554
    0x2B5A70: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B5AC0: 0x395060,  # from pshl27_00_mov_tbl$77
    0x2B62A0: 0x395050,  # from pshl27_00_jmp_tbl$51
    0x2B63D0: 0x395230,  # from pshl27_01_jmp_tbl$762
    0x2B6500: 0x395230,  # from pshl27_01_jmp_tbl$762
    0x2B66A0: 0x395230,  # from pshl27_01_jmp_tbl$762
    0x2B66C0: 0x395230,  # from pshl27_01_jmp_tbl$762
    0x2B6880: 0x395260,  # from pshl28_jmp_tbl$44
    0x2B68E0: 0x395270,  # from pshl28_00_jmp_tbl$49
    0x2B6BA0: 0x395260,  # from pshl28_jmp_tbl$44
    0x2B6C00: 0x395280,  # from pshl28_01_jmp_tbl$80
    0x2B6DE0: 0x395260,  # from pshl28_jmp_tbl$44
    0x2B6E40: 0x395290,  # from pshl28_02_jmp_tbl$102
    0x2B7050: 0x395290,  # from pshl28_02_jmp_tbl$102
    0x2B7160: 0x395290,  # from pshl28_02_jmp_tbl$102
    0x2B7210: 0x395260,  # from pshl28_jmp_tbl$44
    0x2B7270: 0x3952A0,  # from pshl28_03_jmp_tbl$165
    0x2B7460: 0x3952A0,  # from pshl28_03_jmp_tbl$165
    0x2B75F0: 0x3952A0,  # from pshl28_03_jmp_tbl$165
    0x2B76A0: 0x3952A0,  # from pshl28_03_jmp_tbl$165
    0x2B77D0: 0x3952B0,  # from pshl29_move_jmp_tbl$44
    0x2B77F0: 0x3952C0,  # from type00_move_jmp_tbl$52
    0x2B79A0: 0x3952C0,  # from type00_move_jmp_tbl$52
    0x2B7A00: 0x3952B0,  # from pshl29_move_jmp_tbl$44
    0x2B7A20: 0x3952E0,  # from type01_move_jmp_tbl$81
    0x2B7B70: 0x3952E0,  # from type01_move_jmp_tbl$81
    0x2B7C10: 0x3952B0,  # from pshl29_move_jmp_tbl$44
    0x2B7C30: 0x3952F0,  # from type02_move_jmp_tbl$106
    0x2B7DB0: 0x3952F0,  # from type02_move_jmp_tbl$106
    0x2B7E90: 0x3952B0,  # from pshl29_move_jmp_tbl$44
    0x2B7EB0: 0x395300,  # from type03_move_jmp_tbl$136
    0x2B8010: 0x395300,  # from type03_move_jmp_tbl$136
    0x2B8140: 0x395300,  # from type03_move_jmp_tbl$136
    0x2B8200: 0x395300,  # from type03_move_jmp_tbl$136
    0x2B8330: 0x395310,  # from pshl2b_00_jmp_tbl$52
    0x2B84B0: 0x395310,  # from pshl2b_00_jmp_tbl$52
    0x2B85D0: 0x395310,  # from pshl2b_00_jmp_tbl$52
    0x2B8720: 0x395310,  # from pshl2b_00_jmp_tbl$52
    0x2B8800: 0x395320,  # from pshl2c_jmp_tbl$44
    0x2B8860: 0x395330,  # from pshl2c_00_jmp_tbl$49
    0x2B8A50: 0x395330,  # from pshl2c_00_jmp_tbl$49
    0x2B8A80: 0x395340,  # from pshl2c_00_jmp_tbl$71
    0x2B8BD0: 0x395340,  # from pshl2c_00_jmp_tbl$71
    0x2B8C30: 0x395340,  # from pshl2c_00_jmp_tbl$71
    0x2B8CB0: 0x395340,  # from pshl2c_00_jmp_tbl$71
    0x2B8DC0: 0x395340,  # from pshl2c_00_jmp_tbl$71
    0x2B8E60: 0x395340,  # from pshl2c_00_jmp_tbl$71
    0x2B8EB0: 0x395330,  # from pshl2c_00_jmp_tbl$49
    0x2B8F60: 0x395320,  # from pshl2c_jmp_tbl$44
    0x2B8FC0: 0x395360,  # from pshl2c_01_jmp_tbl$158
    0x2B9170: 0x395360,  # from pshl2c_01_jmp_tbl$158
    0x2B91A0: 0x395370,  # from pshl2c_01_jmp_tbl$176
    0x2B9230: 0x395370,  # from pshl2c_01_jmp_tbl$176
    0x2B92F0: 0x395370,  # from pshl2c_01_jmp_tbl$176
    0x2B9380: 0x395360,  # from pshl2c_01_jmp_tbl$158
    0x2B9430: 0x395320,  # from pshl2c_jmp_tbl$44
    0x2B9490: 0x395380,  # from pshl2c_02_jmp_tbl$227
    0x2B95B0: 0x395380,  # from pshl2c_02_jmp_tbl$227
    0x2B95D0: 0x395390,  # from pshl2c_02_jmp_tbl$242
    0x2B9670: 0x395390,  # from pshl2c_02_jmp_tbl$242
    0x2B9690: 0x395380,  # from pshl2c_02_jmp_tbl$227
    0x2B96C0: 0x395380,  # from pshl2c_02_jmp_tbl$227
    0x2B98C0: 0x3953A0,  # from pshl2d_set_tbl$38
    0x2B9920: 0x3953A0,  # from pshl2d_set_tbl$38
    0x2B9980: 0x3953A0,  # from pshl2d_set_tbl$38
    0x2B99E0: 0x3953A0,  # from pshl2d_set_tbl$38
    0x2B9A40: 0x3953A0,  # from pshl2d_set_tbl$38
    0x2B9AA0: 0x3953D0,  # from pshl2d_00_jmp_tbl$45
    0x2B9C60: 0x3953E0,  # from pshl2d_01_jmp_tbl$53
    0x2B9E30: 0x3953F0,  # from pshl2d_02_jmp_tbl$61
    0x2B9FF0: 0x395400,  # from pshl2d_05_jmp_tbl$69
    0x2BA1B0: 0x395410,  # from pshl2d_08_jmp_tbl$77
    0x2BA390: 0x395410,  # from pshl2d_08_jmp_tbl$77
    0x2BA500: 0x395410,  # from pshl2d_08_jmp_tbl$77
    0x2BA720: 0x395410,  # from pshl2d_08_jmp_tbl$77
    0x2BA840: 0x395420,  # from pshl2e_jmp_tbl$44
    0x2BA860: 0x395440,  # from pshl2e_00_jmp_tbl$52
    0x2BAA50: 0x395440,  # from pshl2e_00_jmp_tbl$52
    0x2BAAF0: 0x395440,  # from pshl2e_00_jmp_tbl$52
    0x2BAC20: 0x395420,  # from pshl2e_jmp_tbl$44
    0x2BAC40: 0x395450,  # from pshl2e_01_jmp_tbl$110
    0x2BAE60: 0x395450,  # from pshl2e_01_jmp_tbl$110
    0x2BAF70: 0x395450,  # from pshl2e_01_jmp_tbl$110
    0x2BB0A0: 0x395420,  # from pshl2e_jmp_tbl$44
    0x2BB0C0: 0x395460,  # from pshl2e_02_jmp_tbl$170
    0x2BB220: 0x395460,  # from pshl2e_02_jmp_tbl$170
    0x2BB4D0: 0x395460,  # from pshl2e_02_jmp_tbl$170
    0x2BB630: 0x395420,  # from pshl2e_jmp_tbl$44
    0x2BB650: 0x395470,  # from pshl2e_03_jmp_tbl$249
    0x2BB7F0: 0x395470,  # from pshl2e_03_jmp_tbl$249
    0x2BBB30: 0x395470,  # from pshl2e_03_jmp_tbl$249
    0x2BBB60: 0x395420,  # from pshl2e_jmp_tbl$44
    0x2BBB80: 0x395480,  # from pshl2e_04_jmp_tbl$319
    0x2BBCB0: 0x395480,  # from pshl2e_04_jmp_tbl$319
    0x2BBE40: 0x395480,  # from pshl2e_04_jmp_tbl$319
    0x2BBE80: 0x395420,  # from pshl2e_jmp_tbl$44
    0x2BBEA0: 0x395490,  # from pshl2e_05_jmp_tbl$361
    0x2BC030: 0x3954A0,  # from pshl2e_06_jmp_tbl$398
    0x2BC120: 0x3954A0,  # from pshl2e_06_jmp_tbl$398
    0x2BC150: 0x395420,  # from pshl2e_jmp_tbl$44
    0x2BC170: 0x3954A0,  # from pshl2e_06_jmp_tbl$398
    0x2BC310: 0x3954A0,  # from pshl2e_06_jmp_tbl$398
    0x2BC440: 0x3954B0,  # from pshl2f_move_jmp_tbl$44
    0x2BC460: 0x3954C0,  # from pshl2f0_jmp_tbl$52
    0x2BC670: 0x3954C0,  # from pshl2f0_jmp_tbl$52
    0x2BC840: 0x3954C0,  # from pshl2f0_jmp_tbl$52
    0x2BC890: 0x395580,  # from pshl2f0_die_tbl$97
    0x2BC910: 0x395580,  # from pshl2f0_die_tbl$97
    0x2BC980: 0x395580,  # from pshl2f0_die_tbl$97
    0x2BCA10: 0x3954C0,  # from pshl2f0_jmp_tbl$52
    0x2BCA40: 0x3954B0,  # from pshl2f_move_jmp_tbl$44
    0x2BCAB0: 0x395590,  # from pshl2f1_jmp_tbl$129
    0x2BCB70: 0x395590,  # from pshl2f1_jmp_tbl$129
    0x2BCC10: 0x3955A0,  # from pshl2f1_mov_jmp$143
    0x2BCCA0: 0x3955A0,  # from pshl2f1_mov_jmp$143
    0x2BCD20: 0x3955A0,  # from pshl2f1_mov_jmp$143
    0x2BCD70: 0x395590,  # from pshl2f1_jmp_tbl$129
    0x2BCDD0: 0x395590,  # from pshl2f1_jmp_tbl$129
    0x2BCEC0: 0x3954B0,  # from pshl2f_move_jmp_tbl$44
    0x2BCF30: 0x3955F0,  # from pshl2f2_jmp_tbl$196
    0x2BCFB0: 0x3955F0,  # from pshl2f2_jmp_tbl$196
    0x2BD050: 0x3955F0,  # from pshl2f2_jmp_tbl$196
    0x2BD070: 0x3955F0,  # from pshl2f2_jmp_tbl$196
    0x2BDA70: 0x395620,  # from hit_sd_tbl$730
    0x2BDAA0: 0x395620,  # from hit_sd_tbl$730
    0x2BDAD0: 0x395620,  # from hit_sd_tbl$730
    0x2BDB00: 0x395620,  # from hit_sd_tbl$730
    0x2BDB30: 0x395620,  # from hit_sd_tbl$730
    0x2BDB60: 0x395620,  # from hit_sd_tbl$730
    0x2BDB90: 0x395620,  # from hit_sd_tbl$730
    0x2BDBF0: 0x395620,  # from hit_sd_tbl$730
    0x2BDC50: 0x395620,  # from hit_sd_tbl$730
    0x2BDCB0: 0x395620,  # from hit_sd_tbl$730
    0x2BDCE0: 0x395620,  # from hit_sd_tbl$730
    0x2BDD10: 0x395620,  # from hit_sd_tbl$730
    0x2BDD40: 0x395620,  # from hit_sd_tbl$730
    0x2BDD70: 0x395620,  # from hit_sd_tbl$730
    0x2BDDA0: 0x395620,  # from hit_sd_tbl$730
    0x2BDE70: 0x395620,  # from hit_sd_tbl$730
    0x2BDEC0: 0x395620,  # from hit_sd_tbl$730
    0x2BE270: 0x395620,  # from hit_sd_tbl$730
    0x2BE4D0: 0x395620,  # from hit_sd_tbl$730
    0x2BE510: 0x395620,  # from hit_sd_tbl$730
    0x2BE9C0: 0x395620,  # from hit_sd_tbl$730
    0x2BE9D0: 0x395620,  # from hit_sd_tbl$730
    0x2BE9E0: 0x395620,  # from hit_sd_tbl$730
    0x2BE9F0: 0x395620,  # from hit_sd_tbl$730
    0x2BEA00: 0x395620,  # from hit_sd_tbl$730
    0x2C3B10: 0x395CF0,  # from set04_type_jmp$107
    0x2C3BD0: 0x395CF0,  # from set04_type_jmp$107
    0x2C3C10: 0x395CF0,  # from set04_type_jmp$107
    0x2C3C50: 0x395CF0,  # from set04_type_jmp$107
    0x2C3E20: 0x395CF0,  # from set04_type_jmp$107
    0x2C4020: 0x395CF0,  # from set04_type_jmp$107
    0x2C40D0: 0x395CF0,  # from set04_type_jmp$107
    0x2C42C0: 0x395D50,  # from add_tbl$38
    0x2C4320: 0x395D50,  # from add_tbl$38
    0x2C4380: 0x395D50,  # from add_tbl$38
    0x2C43E0: 0x395D50,  # from add_tbl$38
    0x2C4440: 0x395D50,  # from add_tbl$38
    0x2C44A0: 0x395D50,  # from add_tbl$38
    0x2C4500: 0x395D50,  # from add_tbl$38
    0x2C4560: 0x395D50,  # from add_tbl$38
    0x2C45C0: 0x395D50,  # from add_tbl$38
    0x2C4620: 0x395D50,  # from add_tbl$38
    0x2C4680: 0x395D50,  # from add_tbl$38
    0x2D5F20: 0x3F17E8,  # from demo_play_jmp$77
    0x2D6180: 0x3F17E8,  # from demo_play_jmp$77
    0x2D8320: 0x39A590,  # from Pull_work_jmp$111
    0x2DAAD0: 0x39B930,  # from type00_move_jmp_tbl$52
    0x2DABD0: 0x39B930,  # from type00_move_jmp_tbl$52
    0x2DABF0: 0x39B940,  # from type00_mov_jp$62
    0x2DAC90: 0x39B940,  # from type00_mov_jp$62
    0x2DACB0: 0x39B930,  # from type00_move_jmp_tbl$52
    0x2DACD0: 0x39B930,  # from type00_move_jmp_tbl$52
    0x2DF7C0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DF8D0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DF9C0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFA00: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFA60: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFBA0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFBC0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFBE0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFD00: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFDE0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFED0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFEF0: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFF30: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFF50: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFF70: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2DFF90: 0x39E4F0,  # from modem_module_initialize_jmp
    0x2E0840: 0x39F120,  # from easy_sel_main_jmp$66
    0x2E0900: 0x39F120,  # from easy_sel_main_jmp$66
    0x2E0A80: 0x39F120,  # from easy_sel_main_jmp$66
    0x2E0C40: 0x39F120,  # from easy_sel_main_jmp$66
    0x2E0DD0: 0x39F120,  # from easy_sel_main_jmp$66
    0x2E18C0: 0x39F0E0,  # from esel_type05_jmp
    0x2E1AA0: 0x39F0E0,  # from esel_type05_jmp
    0x2E1E70: 0x39F0E0,  # from esel_type05_jmp
    0x2E20C0: 0x39F0C0,  # from esel_type03_jmp
    0x2E22D0: 0x39F0C0,  # from esel_type03_jmp
    0x2E2590: 0x39F0E0,  # from esel_type05_jmp
    0x2E28B0: 0x39F090,  # from esel_type01_jmp
    0x2E2A30: 0x39F0C0,  # from esel_type03_jmp
    0x2E2AB0: 0x39F0E0,  # from esel_type05_jmp
    0x2E5BA0: 0x39F140,  # from esel_work_jmp$1531
    0x2E5BB0: 0x39F140,  # from esel_work_jmp$1531
    0x2E5C50: 0x39F140,  # from esel_work_jmp$1531
    0x2E5C70: 0x3F1880,  # from esel_work_mov02_jmp$1558
    0x2E5D00: 0x3F1880,  # from esel_work_mov02_jmp$1558
    0x2E5DA0: 0x39F140,  # from esel_work_jmp$1531
    0x2E60F0: 0x39F140,  # from esel_work_jmp$1531
    0x2E6340: 0x39F140,  # from esel_work_jmp$1531
    0x2E66A0: 0x39F140,  # from esel_work_jmp$1531
    0x2E66D0: 0x3F1898,  # from esel_work_mov06_jmp$1717
    0x2E67E0: 0x3F1898,  # from esel_work_mov06_jmp$1717
    0x2E6A40: 0x39F140,  # from esel_work_jmp$1531
    0x2E6D50: 0x39F140,  # from esel_work_jmp$1531
    0x2E6ED0: 0x39F140,  # from esel_work_jmp$1531
    0x2E6F70: 0x39F200,  # from esel_work_mov09_jmp$1834
    0x2E71D0: 0x39F200,  # from esel_work_mov09_jmp$1834
    0x2E7320: 0x39F200,  # from esel_work_mov09_jmp$1834
    0x2E7480: 0x39F140,  # from esel_work_jmp$1531
    0x2E7700: 0x39F140,  # from esel_work_jmp$1531
    0x2E7970: 0x39F140,  # from esel_work_jmp$1531
    0x2E7A60: 0x39F140,  # from esel_work_jmp$1531
    0x2E7AE0: 0x39F140,  # from esel_work_jmp$1531
    0x2E7D10: 0x39F140,  # from esel_work_jmp$1531
    0x2E7D50: 0x39F210,  # from esel_work_mov0f_jmp$2008
    0x2E8040: 0x39F210,  # from esel_work_mov0f_jmp$2008
    0x2E8180: 0x39F210,  # from esel_work_mov0f_jmp$2008
    0x2E8260: 0x39F140,  # from esel_work_jmp$1531
    0x2E84C0: 0x39F140,  # from esel_work_jmp$1531
    0x2E8800: 0x39F140,  # from esel_work_jmp$1531
    0x2E89C0: 0x39F140,  # from esel_work_jmp$1531
    0x2E8AA0: 0x39F220,  # from esel_work_mov13_jmp$2178
    0x2E8CD0: 0x39F220,  # from esel_work_mov13_jmp$2178
    0x2E8D40: 0x39F220,  # from esel_work_mov13_jmp$2178
    0x2E8DA0: 0x39F140,  # from esel_work_jmp$1531
    0x2E8E70: 0x3F18A0,  # from esel_work_mov14_jmp$2222
    0x2E8F20: 0x3F18A0,  # from esel_work_mov14_jmp$2222
    0x2E8FB0: 0x39F140,  # from esel_work_jmp$1531
    0x2E9190: 0x39F140,  # from esel_work_jmp$1531
    0x2E9320: 0x39F140,  # from esel_work_jmp$1531
    0x2E9770: 0x39F140,  # from esel_work_jmp$1531
    0x2E97C0: 0x39F140,  # from esel_work_jmp$1531
    0x2F9C60: 0x3AB600,  # from dvg_ci_vtbl
    0x2F9D20: 0x3AB600,  # from dvg_ci_vtbl
    0x2F9D28: 0x3AB600,  # from dvg_ci_vtbl
    0x2FAAE8: 0x3AC348,  # from htci_vtbl
    0x2FACC8: 0x3AC348,  # from htci_vtbl
    0x2FAE48: 0x3AC348,  # from htci_vtbl
    0x2FAED0: 0x3AC348,  # from htci_vtbl
    0x2FAF68: 0x3AC348,  # from htci_vtbl
    0x2FAFA0: 0x3AC348,  # from htci_vtbl
    0x2FB0A8: 0x3AC348,  # from htci_vtbl
    0x2FB158: 0x3AC348,  # from htci_vtbl
    0x2FB190: 0x3AC348,  # from htci_vtbl
    0x2FB198: 0x3AC348,  # from htci_vtbl
    0x2FE0B0: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE0E8: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE0F0: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE100: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE110: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE158: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE210: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE2A8: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE3A8: 0x3B0EE0,  # from sjmem_vtbl
    0x2FE610: 0x3B1390,  # from sjrbf_vtbl
    0x2FE618: 0x3B1390,  # from sjrbf_vtbl
    0x2FE628: 0x3B1390,  # from sjrbf_vtbl
    0x2FEA70: 0x3B1390,  # from sjrbf_vtbl
    0x2FECB0: 0x3B1FC0,  # from sjuni_vtbl
    0x2FECE8: 0x3B1FC0,  # from sjuni_vtbl
    0x2FECF0: 0x3B1FC0,  # from sjuni_vtbl
    0x2FED00: 0x3B1FC0,  # from sjuni_vtbl
    0x2FF1E8: 0x3B1FC0,  # from sjuni_vtbl
    0x3015F0: 0x3B4030,  # from dc13_jmp_tbl$338
    0x301600: 0x3B4030,  # from dc13_jmp_tbl$338
    0x3019C0: 0x3B4030,  # from dc13_jmp_tbl$338
    0x301CF0: 0x3B4030,  # from dc13_jmp_tbl$338
    0x301F60: 0x3B4030,  # from dc13_jmp_tbl$338
    0x3024C0: 0x3B4030,  # from dc13_jmp_tbl$338
    0x3027B0: 0x3B4030,  # from dc13_jmp_tbl$338
    0x302A50: 0x3B4030,  # from dc13_jmp_tbl$338
    0x302BB0: 0x3B4030,  # from dc13_jmp_tbl$338
    0x303040: 0x3B4030,  # from dc13_jmp_tbl$338
    0x3030A0: 0x3B4030,  # from dc13_jmp_tbl$338
    0x303988: 0x3B4158,  # from RESULT_FUNC
    0x3039E0: 0x3B4158,  # from RESULT_FUNC
    0x303F58: 0x3B4158,  # from RESULT_FUNC
    0x303FA8: 0x3B4158,  # from RESULT_FUNC
    0x303FC8: 0x3B4158,  # from RESULT_FUNC
    0x3137B0: 0x3B96B0,  # from dial_jmp_tbl$186
    0x3137F0: 0x3B96A0,  # from dial10_jmp_tbl$90
    0x313A30: 0x3B96A0,  # from dial10_jmp_tbl$90
    0x313AA0: 0x3B96A0,  # from dial10_jmp_tbl$90
    0x313B40: 0x3B96B0,  # from dial_jmp_tbl$186
    0x313B60: 0x3B96B0,  # from dial_jmp_tbl$186
    0x313BF0: 0x3B96B0,  # from dial_jmp_tbl$186
    0x313DB0: 0x3B96B0,  # from dial_jmp_tbl$186
    0x313E90: 0x3B96B0,  # from dial_jmp_tbl$186
    0x313EE0: 0x3B96B0,  # from dial_jmp_tbl$186
    0x313F30: 0x3B96B0,  # from dial_jmp_tbl$186
    0x314260: 0x38AC30,  # from matching_connect_jmp$437
    0x314270: 0x38AC30,  # from matching_connect_jmp$437
    0x314300: 0x38AC30,  # from matching_connect_jmp$437
    0x314470: 0x38AC30,  # from matching_connect_jmp$437
    0x314550: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x314770: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x314A10: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x314DE0: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x315030: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x3152C0: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x315460: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x315500: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x3158F0: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x315D90: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x315F10: 0x3B9740,  # from lobby_act_00_jmp$3345
    0x316160: 0x3B9920,  # from lobby_act_21_jmp$3425
    0x3161B0: 0x3B9920,  # from lobby_act_21_jmp$3425
    0x316230: 0x3B9920,  # from lobby_act_21_jmp$3425
    0x316300: 0x3B9920,  # from lobby_act_21_jmp$3425
    0x316310: 0x3F1B98,  # from lobby_act_22_jmp$3430
    0x316370: 0x3F1B98,  # from lobby_act_22_jmp$3430
    0x3163E0: 0x3B9930,  # from lobby_act_23_jmp$3435
    0x316430: 0x3B9930,  # from lobby_act_23_jmp$3435
    0x3164B0: 0x3B9930,  # from lobby_act_23_jmp$3435
    0x316510: 0x3B9940,  # from lobby_act_24_jmp$3440
    0x316560: 0x3B9940,  # from lobby_act_24_jmp$3440
    0x316600: 0x3B9940,  # from lobby_act_24_jmp$3440
    0x316670: 0x3B9950,  # from lobby_act_25_jmp$3445
    0x3166C0: 0x3B9950,  # from lobby_act_25_jmp$3445
    0x316730: 0x3B9950,  # from lobby_act_25_jmp$3445
    0x316870: 0x3B9950,  # from lobby_act_25_jmp$3445
    0x3169C0: 0x3B9960,  # from lobby_act_26_jmp$3450
    0x316A10: 0x3B9960,  # from lobby_act_26_jmp$3450
    0x316A90: 0x3B9960,  # from lobby_act_26_jmp$3450
    0x316B70: 0x3B9960,  # from lobby_act_26_jmp$3450
    0x316CB0: 0x3B9970,  # from lobby_act_27_jmp$3455
    0x316D00: 0x3B9970,  # from lobby_act_27_jmp$3455
    0x316DA0: 0x3B9970,  # from lobby_act_27_jmp$3455
    0x316F40: 0x3B9980,  # from lobby_act_28_jmp$3460
    0x316FD0: 0x3B9980,  # from lobby_act_28_jmp$3460
    0x3170C0: 0x3B9980,  # from lobby_act_28_jmp$3460
    0x317240: 0x3B9980,  # from lobby_act_28_jmp$3460
    0x3172D0: 0x3B9850,  # from lobby_act_13_jmp$3395
    0x317340: 0x3B9850,  # from lobby_act_13_jmp$3395
    0x3174C0: 0x3B9850,  # from lobby_act_13_jmp$3395
    0x317530: 0x3B9850,  # from lobby_act_13_jmp$3395
    0x3175E0: 0x3B9850,  # from lobby_act_13_jmp$3395
    0x317650: 0x3B9850,  # from lobby_act_13_jmp$3395
    0x317690: 0x3B9770,  # from lobby_act_01_jmp$3350
    0x3176B0: 0x3B9770,  # from lobby_act_01_jmp$3350
    0x317710: 0x3B9770,  # from lobby_act_01_jmp$3350
    0x317740: 0x3B9770,  # from lobby_act_01_jmp$3350
    0x3178E0: 0x3B9770,  # from lobby_act_01_jmp$3350
    0x317A40: 0x3B9770,  # from lobby_act_01_jmp$3350
    0x317AF0: 0x3B9770,  # from lobby_act_01_jmp$3350
    0x317C30: 0x3B9790,  # from lobby_act_02_jmp$3355
    0x317CC0: 0x3B9790,  # from lobby_act_02_jmp$3355
    0x317DB0: 0x3B9790,  # from lobby_act_02_jmp$3355
    0x3180B0: 0x3B9790,  # from lobby_act_02_jmp$3355
    0x318370: 0x3B9790,  # from lobby_act_02_jmp$3355
    0x318420: 0x3B9790,  # from lobby_act_02_jmp$3355
    0x318570: 0x3B9790,  # from lobby_act_02_jmp$3355
    0x3186B0: 0x3B9830,  # from lobby_act_11_jmp$3390
    0x3186C0: 0x3B9830,  # from lobby_act_11_jmp$3390
    0x3186F0: 0x3B9830,  # from lobby_act_11_jmp$3390
    0x318760: 0x3B9830,  # from lobby_act_11_jmp$3390
    0x318A60: 0x3B9830,  # from lobby_act_11_jmp$3390
    0x318BC0: 0x3B9830,  # from lobby_act_11_jmp$3390
    0x318D10: 0x3B9830,  # from lobby_act_11_jmp$3390
    0x318ED0: 0x3B97B0,  # from lobby_act_03_jmp$3360
    0x319130: 0x3B97B0,  # from lobby_act_03_jmp$3360
    0x319280: 0x3B97B0,  # from lobby_act_03_jmp$3360
    0x319750: 0x3B9800,  # from lobby_act_07_jmp$3380
    0x319820: 0x3B9800,  # from lobby_act_07_jmp$3380
    0x319AD0: 0x3B9800,  # from lobby_act_07_jmp$3380
    0x319C20: 0x3B9800,  # from lobby_act_07_jmp$3380
    0x319CB0: 0x3B9800,  # from lobby_act_07_jmp$3380
    0x319EC0: 0x3B9800,  # from lobby_act_07_jmp$3380
    0x31A010: 0x3B97F0,  # from lobby_act_06_jmp$3375
    0x31A160: 0x3B97F0,  # from lobby_act_06_jmp$3375
    0x31A330: 0x3B97F0,  # from lobby_act_06_jmp$3375
    0x31A410: 0x3B97F0,  # from lobby_act_06_jmp$3375
    0x31A540: 0x3B99E0,  # from lobby_act_jmp$3477
    0x31A560: 0x3B96E0,  # from lobby_act_16_jmp$1525
    0x31A5D0: 0x3B96E0,  # from lobby_act_16_jmp$1525
    0x31A740: 0x3B96E0,  # from lobby_act_16_jmp$1525
    0x31A8B0: 0x3B96E0,  # from lobby_act_16_jmp$1525
    0x31A9B0: 0x3B9990,  # from lobby_act_10_jmp$3465
    0x31AA50: 0x3B9990,  # from lobby_act_10_jmp$3465
    0x31AC90: 0x3B9990,  # from lobby_act_10_jmp$3465
    0x31AD60: 0x3B99D0,  # from lobby_act_10xx_jmp$3467
    0x31B030: 0x3B99B0,  # from lobby_act_10x_jmp$3466
    0x31B110: 0x3B99B0,  # from lobby_act_10x_jmp$3466
    0x31B350: 0x3B99B0,  # from lobby_act_10x_jmp$3466
    0x31B4A0: 0x3B99B0,  # from lobby_act_10x_jmp$3466
    0x31B570: 0x3B99B0,  # from lobby_act_10x_jmp$3466
    0x31B7E0: 0x3B99B0,  # from lobby_act_10x_jmp$3466
    0x31B970: 0x3B99B0,  # from lobby_act_10x_jmp$3466
    0x31BD50: 0x3B99D0,  # from lobby_act_10xx_jmp$3467
    0x31BE90: 0x3B99D0,  # from lobby_act_10xx_jmp$3467
    0x31C160: 0x3B9818,  # from lobby_act_08_jmp$3385
    0x31C190: 0x3B9818,  # from lobby_act_08_jmp$3385
    0x31C290: 0x3B9818,  # from lobby_act_08_jmp$3385
    0x31CAD0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x31CB80: 0x3B9870,  # from lobby_act_14_jmp$3400
    0x31CBC0: 0x3B9870,  # from lobby_act_14_jmp$3400
    0x31CC10: 0x3B9870,  # from lobby_act_14_jmp$3400
    0x31CC80: 0x3B9870,  # from lobby_act_14_jmp$3400
    0x31CD20: 0x3B99E0,  # from lobby_act_jmp$3477
    0x31CEB0: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31CFE0: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31D070: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31D0D0: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31D1F0: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31D770: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31D8A0: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31D9E0: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31DA10: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31DD40: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31DF70: 0x3B9880,  # from lobby_act_17_jmp$3405
    0x31E230: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E2B0: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E2C0: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E2F0: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E420: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E580: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E830: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E880: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31E9A0: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31EAD0: 0x3B98B0,  # from lobby_act_18_jmp$3410
    0x31EE30: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31EEE0: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31F210: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31F400: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31F510: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31F6A0: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31F780: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31F9C0: 0x3B98E0,  # from lobby_act_19_jmp$3415
    0x31FED0: 0x3B9900,  # from lobby_act_20_jmp$3420
    0x31FF60: 0x3B9900,  # from lobby_act_20_jmp$3420
    0x31FFF0: 0x3B9900,  # from lobby_act_20_jmp$3420
    0x3202B0: 0x3B9900,  # from lobby_act_20_jmp$3420
    0x320410: 0x3B9900,  # from lobby_act_20_jmp$3420
    0x3205E0: 0x3B9900,  # from lobby_act_20_jmp$3420
    0x321770: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321790: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3217B0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3217D0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3217F0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321810: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321830: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321850: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321870: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321890: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3218B0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3218D0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321910: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321930: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321950: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321970: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321990: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3219B0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3219D0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x3219F0: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321A10: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321A30: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321A50: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321A70: 0x3B99E0,  # from lobby_act_jmp$3477
    0x321B40: 0x38AC30,  # from matching_connect_jmp$437
    0x32C830: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32C840: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32C850: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32C9E0: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32CAD0: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32CE70: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32CE80: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32D010: 0x3B9EC0,  # from dm0d_04_tbl$564
    0x32D670: 0x3B9EE0,  # from message_move_tbl$720
    0x32D680: 0x3B9EE0,  # from message_move_tbl$720
    0x32D690: 0x3B9EE0,  # from message_move_tbl$720
    0x32D810: 0x3B9EE0,  # from message_move_tbl$720
    0x32D900: 0x3B9EE0,  # from message_move_tbl$720
    0x32D910: 0x3B9EE0,  # from message_move_tbl$720
    0x3300F0: 0x3B9FC0,  # from tk_eff_mv_jmp$123
    0x330100: 0x3B9FC0,  # from tk_eff_mv_jmp$123
    0x330190: 0x3B9FC0,  # from tk_eff_mv_jmp$123
    0x330220: 0x3B9FC0,  # from tk_eff_mv_jmp$123
    0x3304A0: 0x3B9FC0,  # from tk_eff_mv_jmp$123
    0x330550: 0x3F1BE0,  # from tk_cursor_mv_jmp$241
    0x3306C0: 0x3F1BE0,  # from tk_cursor_mv_jmp$241
    0x330850: 0x3B9FD8,  # from tk_string_mv_jmp$286
    0x330980: 0x3B9FD8,  # from tk_string_mv_jmp$286
    0x330A00: 0x3B9FD8,  # from tk_string_mv_jmp$286
    0x333D00: 0x3BA170,  # from net_jmp_tbl$61
    0x333FA0: 0x3BA170,  # from net_jmp_tbl$61
    0x334020: 0x3BA170,  # from net_jmp_tbl$61
    0x334150: 0x3BA170,  # from net_jmp_tbl$61
    0x334300: 0x3BA1A0,  # from net_jmp_tbl$112
    0x3343D0: 0x3BA1A0,  # from net_jmp_tbl$112
    0x3344A0: 0x3BA1A0,  # from net_jmp_tbl$112
    0x334530: 0x3BA1A0,  # from net_jmp_tbl$112
    0x3345E0: 0x3BA1A0,  # from net_jmp_tbl$112
    0x3347B0: 0x3BA170,  # from net_jmp_tbl$61
    0x3347E0: 0x3BA170,  # from net_jmp_tbl$61
    0x3348D0: 0x3BA170,  # from net_jmp_tbl$61
    0x337380: 0x38B100,  # from cs_option_02_jp$110
    0x337D70: 0x3BA1C0,  # from bt_mode_move_jp$156
    0x337EE0: 0x3BA1C0,  # from bt_mode_move_jp$156
    0x338040: 0x3BA1C0,  # from bt_mode_move_jp$156
    0x338150: 0x3BA1C0,  # from bt_mode_move_jp$156
    0x338540: 0x3BA1C0,  # from bt_mode_move_jp$156
    0x338980: 0x38B100,  # from cs_option_02_jp$110
    0x33C550: 0x3BA5A0,  # from mc_card_move$1213
    0x33C690: 0x3BA5A0,  # from mc_card_move$1213
    0x33C700: 0x3BA5A0,  # from mc_card_move$1213
    0x33C7F0: 0x3BA5A0,  # from mc_card_move$1213
    0x33CAA0: 0x3BA5A0,  # from mc_card_move$1213
    0x33CBC0: 0x3BA5A0,  # from mc_card_move$1213
    0x33CD40: 0x3BA5A0,  # from mc_card_move$1213
    0x33D040: 0x3BA5A0,  # from mc_card_move$1213
    0x33D0F0: 0x3BA5A0,  # from mc_card_move$1213
    0x33D280: 0x3BA5A0,  # from mc_card_move$1213
    0x33D3F0: 0x3BA5A0,  # from mc_card_move$1213
    0x33D6E0: 0x3BA5A0,  # from mc_card_move$1213
    0x33D9D0: 0x3BA5A0,  # from mc_card_move$1213
    0x33DAF0: 0x3BA5A0,  # from mc_card_move$1213
    0x33E2F0: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E400: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E5B0: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E700: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E710: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E720: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E730: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E740: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E840: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E850: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E8C0: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E8D0: 0x3BA8B0,  # from auto_save_jmp$1583
    0x33E8E0: 0x3BA8B0,  # from auto_save_jmp$1583
    0x341D10: 0x3BAFE0,  # from pls0f_fr4_jmp_tbl$50
    0x341DB0: 0x3BAFE0,  # from pls0f_fr4_jmp_tbl$50
    0x341DF0: 0x3BAFE0,  # from pls0f_fr4_jmp_tbl$50
    0x341E00: 0x3BAFE0,  # from pls0f_fr4_jmp_tbl$50
    0x345610: 0x3BB490,  # from auto_load_jmp$121
    0x3456B0: 0x3BB490,  # from auto_load_jmp$121
    0x345730: 0x3BB490,  # from auto_load_jmp$121
    0x3457F0: 0x3BB490,  # from auto_load_jmp$121
    0x345850: 0x3BB490,  # from auto_load_jmp$121
    0x3458B0: 0x3BB490,  # from auto_load_jmp$121
    0x345960: 0x3BB490,  # from auto_load_jmp$121
    0x3459E0: 0x3BB490,  # from auto_load_jmp$121
    0x345A40: 0x3BB490,  # from auto_load_jmp$121
    0x345AA0: 0x3BB490,  # from auto_load_jmp$121
    0x345AB0: 0x3BB490,  # from auto_load_jmp$121
    0x345B00: 0x3BB490,  # from auto_load_jmp$121
    0x345B60: 0x3BB490,  # from auto_load_jmp$121
    0x345BF0: 0x3BB490,  # from auto_load_jmp$121
    0x348950: 0x3BBA30,  # from cs_replay_jmp$57
    0x348990: 0x3BBA30,  # from cs_replay_jmp$57
    0x3489D0: 0x3BBA30,  # from cs_replay_jmp$57
    0x348E90: 0x3BBA30,  # from cs_replay_jmp$57
    0x348EA0: 0x3BBA30,  # from cs_replay_jmp$57
    0x34A1B0: 0x3BBA50,  # from replay_work_move_jp$501
    0x34A220: 0x3BBA50,  # from replay_work_move_jp$501
    0x34A300: 0x3BBA50,  # from replay_work_move_jp$501
    0x34A3E0: 0x3BBA50,  # from replay_work_move_jp$501
    0x34BB40: 0x3BBA50,  # from replay_work_move_jp$501
    0x34BB50: 0x3BBA50,  # from replay_work_move_jp$501
    0x34BCB0: 0x3BBA50,  # from replay_work_move_jp$501
    0x34C010: 0x3BBA50,  # from replay_work_move_jp$501
    0x34C020: 0x3BBA50,  # from replay_work_move_jp$501
    0x3540B0: 0x3BD4F0,  # from api_func
    0x354240: 0x3BD4F0,  # from api_func
    0x3543A0: 0x3BD4F0,  # from api_func
    0x354500: 0x3BD4F0,  # from api_func
    0x3545D0: 0x3BD4F0,  # from api_func
    0x354640: 0x3BD4F0,  # from api_func
    0x354780: 0x3BD4F0,  # from api_func
    0x3547E0: 0x3BD4F0,  # from api_func
    0x354820: 0x3BD4F0,  # from api_func
    0x354A20: 0x3BD4F0,  # from api_func
    0x354A50: 0x3BD4F0,  # from api_func
    0x354B30: 0x3BD4F0,  # from api_func
    0x354C00: 0x3BD4F0,  # from api_func
    0x354D00: 0x3BD4F0,  # from api_func
    0x354DD0: 0x3BD4F0,  # from api_func
    0x354EA0: 0x3BD4F0,  # from api_func
    0x3594D0: 0x3BD9D0,  # from ad_item00_jmp$90
    0x3597D0: 0x3BD9D0,  # from ad_item00_jmp$90
    0x359AD0: 0x3BD9D0,  # from ad_item00_jmp$90
    0x35A200: 0x3BD9D0,  # from ad_item00_jmp$90
    0x35A3A0: 0x3BD9D0,  # from ad_item00_jmp$90
    0x35AA00: 0x3BD9D0,  # from ad_item00_jmp$90
    0x35B060: 0x3BD9D0,  # from ad_item00_jmp$90
    0x35B4E0: 0x3BF120,  # from ad_item10_jmp$76
    0x35B580: 0x3BF120,  # from ad_item10_jmp$76
    0x35BE20: 0x3BF120,  # from ad_item10_jmp$76
    0x35C2D0: 0x3BF120,  # from ad_item10_jmp$76
    0x35C880: 0x3BF120,  # from ad_item10_jmp$76
    0x35D120: 0x3BF120,  # from ad_item10_jmp$76
    0x35D7D0: 0x3BF120,  # from ad_item10_jmp$76
    0x35DE70: 0x3BF120,  # from ad_item10_jmp$76
    0x35E710: 0x3BF420,  # from ad_item20_jmp$64
    0x35E7B0: 0x3BF420,  # from ad_item20_jmp$64
    0x35EC50: 0x3BF420,  # from ad_item20_jmp$64
    0x35EDC0: 0x3BF420,  # from ad_item20_jmp$64
    0x35F140: 0x3BF420,  # from ad_item20_jmp$64
    0x35F9E0: 0x3BF610,  # from ad_item30_jmp$77
    0x35FA80: 0x3BF610,  # from ad_item30_jmp$77
    0x35FFA0: 0x3BF610,  # from ad_item30_jmp$77
    0x3603E0: 0x3BF610,  # from ad_item30_jmp$77
    0x3607C0: 0x3BF610,  # from ad_item30_jmp$77
    0x360F30: 0x3BF610,  # from ad_item30_jmp$77
    0x361670: 0x3BF610,  # from ad_item30_jmp$77
    0x361A10: 0x3BF610,  # from ad_item30_jmp$77
    0x361F30: 0x3BF610,  # from ad_item30_jmp$77
    0x3625F0: 0x3BF610,  # from ad_item30_jmp$77
    0x362A80: 0x3BF610,  # from ad_item30_jmp$77
    0x362D10: 0x3BF610,  # from ad_item30_jmp$77
    0x363600: 0x3BF700,  # from ad_item40_jmp$64
    0x363650: 0x3BF700,  # from ad_item40_jmp$64
    0x3638A0: 0x3BF700,  # from ad_item40_jmp$64
    0x363D90: 0x3BF700,  # from ad_item40_jmp$64
    0x364460: 0x3BF700,  # from ad_item40_jmp$64
    0x364760: 0x3BF700,  # from ad_item40_jmp$64
    0x364D30: 0x3BF700,  # from ad_item40_jmp$64
    0x3651C0: 0x3BF700,  # from ad_item40_jmp$64
    0x365660: 0x3BF800,  # from ad_item50_jmp$64
    0x3657F0: 0x3BF800,  # from ad_item50_jmp$64
    0x365CA0: 0x3BF800,  # from ad_item50_jmp$64
    0x366030: 0x3BF800,  # from ad_item50_jmp$64
    0x366430: 0x3BF800,  # from ad_item50_jmp$64
    0x3669B0: 0x3BF800,  # from ad_item50_jmp$64
    0x366B50: 0x3BF800,  # from ad_item50_jmp$64
    0x366E60: 0x3BF800,  # from ad_item50_jmp$64
    0x367080: 0x3BF800,  # from ad_item50_jmp$64
    0x3672B0: 0x3BF800,  # from ad_item50_jmp$64
    0x367630: 0x3BF880,  # from ad_demo_jmp$39
    0x367710: 0x3BF880,  # from ad_demo_jmp$39
    0x3677B0: 0x3BF880,  # from ad_demo_jmp$39
    0x367860: 0x3BF880,  # from ad_demo_jmp$39
    0x3679A0: 0x3BF880,  # from ad_demo_jmp$39
    0x367A40: 0x3BF880,  # from ad_demo_jmp$39
    0x367B30: 0x3BF880,  # from ad_demo_jmp$39
    0x367BE0: 0x3BF880,  # from ad_demo_jmp$39
    0x367F70: 0x3BF880,  # from ad_demo_jmp$39
    0x368020: 0x3BF880,  # from ad_demo_jmp$39
    0x368110: 0x3BF880,  # from ad_demo_jmp$39
    0x3681B0: 0x3BF880,  # from ad_demo_jmp$39
    0x3682A0: 0x3BF880,  # from ad_demo_jmp$39
    0x368340: 0x3BF880,  # from ad_demo_jmp$39
    0x368570: 0x3BF880,  # from ad_demo_jmp$39
    0x36AC20: 0x3BF8C0,  # from usbkbdm_init_tbl
    0x36AC40: 0x3BF8C0,  # from usbkbdm_init_tbl
    0x36ACC0: 0x3BF8E0,  # from usbkbdm_pnp_init_tbl
    0x36AD60: 0x3BF8E0,  # from usbkbdm_pnp_init_tbl
    0x36AE30: 0x3BF8E0,  # from usbkbdm_pnp_init_tbl
    0x36AEB0: 0x3BF8E0,  # from usbkbdm_pnp_init_tbl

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
              0x125C20, 0x125C90, 0x125CF0,  # P07: flArcTan/flPow/flTan -> guest newlib atanf/powf/tanf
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
              # P43: fighters are drawn by cptrans_sub -> flMeltTrans -> flTransSS (was a no-op thunk)
              0x1452F0, 0x1219D0,
              # P54: flMeltTransUpdate -> flUpdateSSSystem ages the flTransSS sprite cache (was a no-op thunk;
              # without aging the cache fills and fighter sprites vanish)
              0x1452E0, 0x121920,
              0x34C8D0, 0x34C8F0, 0x34CAC0, 0x34CAE0,  # flMISCGetSerialID, flMISCGetDate (RTC decode)
              # P02: sprite/SS handle creation during body_load / edit_player_set
              0x121570, 0x121820,  # flCreateSSHandle, flReleaseSSHandle
              0x1317B0, 0x131BE0,  # flCreateTextureHandle, flCreatePaletteHandle
              0x133770, 0x133AB0,  # flPS2ConvertTextureFromContext, flPS2ConvertContext
              0x124440}            # flCompact (compaction before assert in flPS2GetSystemMemoryHandle)


_INSN = re.compile(r'// 0x[0-9a-fA-F]+: 0x([0-9a-fA-F]{8})')


def address_taken(text):
    """Values built by lui rt,hi then addiu/ori rX,rt,lo in the instruction comments of a body."""
    hi, out = {}, set()
    for m in _INSN.finditer(text):
        w = int(m[1], 16)
        op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if op == 0x0F:
            hi[rt] = imm << 16
        elif op == 0x09 and rs in hi:
            out.add((hi[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF)
        elif op == 0x0D and rs in hi:
            out.add(hi[rs] | imm)
    return out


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
        taken = [a for a in address_taken(text) if a in files]
        if not edges and address in ROOTS and address not in LEAF_ROOTS:
            # Roots are call-heavy (init, main loop): none found means the PS2Recomp output format
            # no longer matches the edge regexes and the closure would shrink silently (TD-034).
            raise ValueError(f'root {name} 0x{address:08X} yields no edges: check the generated call format')
        pending.extend(edges + taken)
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
