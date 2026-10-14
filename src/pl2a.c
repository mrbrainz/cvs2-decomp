#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl2a_win0();
void pl2a_sp90();
void pl2a_sp7a();
void pl2a_sp40();
void pl2a_sp30();
extern void (*pl2a_sp3_tbl__711[])();
void pl2a_sp3();
void pl2a_sit_p01();
void pl2a_sit_k01();
void pl2a_nml_p01();
s32 pl_atck_move();
void pl2a_nml_k01();
s32 efct2a_set();
void pl2a_init();
void em2a_special();

void pl2a_init(PLW *wk) {
    wk->unk_195[1] = 1;
    efct2a_set();
}

extern void (*pl2a_win_tbl__42[])();
void pl2a_win();
void pl2a_win(PLW *wk) {
    pl2a_win_tbl__42[wk->step]();
}

void pl2a_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl2a_win1();
void pl2a_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2a_win2();
void pl2a_win2(PLW *wk) {
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win3);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win4);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win5);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win6);

extern void (*pl2a_appear_tbl__116[])();
extern void (*vs2f_appear_tbl__117[])();
void pl2a_appear();
void pl2a_appear(PLW *wk) {
    if (wk->opp->unk_001 == 0x2F) {
        vs2f_appear_tbl__117[wk->step]();
        return;
    }
    pl2a_appear_tbl__116[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_appear0);

void pl2a_appear1();
void pl2a_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear1);

void vs2f_appear2();
void vs2f_appear2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear3);

void vs2f_appear4();
void vs2f_appear4(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 0x28;
        M2C_FIELD(wk, s16 *, 0x1E) = 0;
        pl_char_set(wk, 0, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear5);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_atck);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nml_p00);

void pl2a_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nml_k00);

void pl2a_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sit_p00);

void pl2a_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sit_k00);

void pl2a_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_sp_kiri);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_sp_iai_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_sp_touma);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_sp_button);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_sp_ranbu_ck_00250A40);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_sake_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_touma_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_chika_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_mizo_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_atemi_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_provoke_ck_00250FC0);

INCLUDE_ASM("asm/nonmatchings/pl2a", cmd_gc2a_ck);

INCLUDE_ASM("asm/nonmatchings/pl2a", em2a_special_ck);

void em2a_special(PLW *wk) {
    pl2a_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_special);

extern void (*pl2a_sp0_tbl__576[2])();
void pl2a_sp0();
void pl2a_sp0(PLW *wk) {
    pl2a_sp0_tbl__576[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp00);

void pl2a_sp01();
void pl2a_sp01(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        pls2a_set(wk, 1, ((s8) temp_v1 - 1) & 0xFF);
        wk->frm_02 = 0;
    }
}

extern void (*pl2a_sp1_tbl__601[])();
void pl2a_sp1();
void pl2a_sp1(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl2a_sp1_tbl__601[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp10);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp11);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp12);

void pl2a_sp13();
void pl2a_sp13(PLW *wk) {
    s8 temp_v1;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
    }
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        pls2a_set(wk, 1, ((s8) temp_v1 - 1) & 0xFF);
        wk->frm_02 = 0;
    }
}

void pl2a_sp14();
void pl2a_sp14(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp15);

void pl2a_sp16();
void pl2a_sp16(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if (wk->unk_090 < 0) {
        wk->unk_090 = 0;
        wk->unk_098 = 0;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

void pl2a_sp17();
void pl2a_sp17(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->unk_1B6;
        pl_to_normal(wk);
    }
}

extern void (*pl2a_sp2_tbl__702[2])();
void pl2a_sp2();
void pl2a_sp2(PLW *wk) {
    pl2a_sp2_tbl__702[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp20);

void pl2a_sp3(PLW *wk) {
    pl2a_sp3_tbl__711[wk->step]();
}

void pl2a_sp30(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x17);
}

void pl2a_sp31();
void pl2a_sp31(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

M2C_UNK ef_pgcancel_set(PLW *, M2C_UNK, M2C_UNK);
void pl2a_sp32();
void pl2a_sp32(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    ok_catch(wk);
    pl_catch_sd(wk);
    pl_char_set(wk, 2, 0x18);
    ef_pgcancel_set(wk, -0x32, 0x40);
}

M2C_UNK catch_hosei0(PLW *);
void pl2a_sp33();
void pl2a_sp33(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        catch_hosei0(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp34);

void pl2a_sp35();
void pl2a_sp35(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->unk_1B6;
        temp_s0->unk_183 = 0;
        temp_s0->unk_240[9] = 0;
        pl_to_normal(wk);
    }
}

extern void (*pl2a_sp4_tbl__751[])();
void pl2a_sp4();
void pl2a_sp4(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl2a_sp4_tbl__751[wk->step]();
}

void pl2a_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_1EE[7] = -1;
    pl_char_set(wk, 2, 3);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp41);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp42);

void pl2a_sp43();
void pl2a_sp43(PLW *wk) {
    pl_rate_add_x();
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl2a_sp44();
void pl2a_sp44(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp45);

extern void (*pl2a_sp5_tbl__830[])();
void pl2a_sp5();
void pl2a_sp5(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl2a_sp5_tbl__830[wk->step]();
}

M2C_UNK combo_calc();
void pl2a_sp50();
void pl2a_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, 0x19);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp51);

M2C_UNK super_time_set(PLW *);
void pl2a_sp52();
void pl2a_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp53);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp54);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp55);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp56);

void pl2a_sp57();
void pl2a_sp57(PLW *wk) {
    if ((u8) wk->unk_1DE[2] != 0) {
        wk->unk_098 = 0;
        wk->unk_090 = 0;
    }
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
        return;
    }
    wk->step += 1;
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp58);

extern void (*pl2a_sp6_tbl__908[])();
void pl2a_sp6();
void pl2a_sp6(PLW *wk) {
    pl2a_sp6_tbl__908[wk->step]();
}

void pl2a_sp60();
void pl2a_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, 0x39);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp61);

M2C_UNK pls2a_set(PLW *, M2C_UNK, M2C_UNK);
void pl2a_sp62();
void pl2a_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        wk->unk_153 = 0;
        super_time_set(wk);
        pls2a_set(wk, 1, 4);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp63);

void pl2a_sp64();
void pl2a_sp64(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        hibiki_mp_on1();
        temp_s0->unk_189[1] = 5;
        wk->unk_189[1] = 5;
        M2C_FIELD(wk, s16 *, 0x1C) = 0x48;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp65);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp66);

extern void (*pl2a_sp7_tbl__969[])();
void pl2a_sp7();
void pl2a_sp7(PLW *wk) {
    pl2a_sp7_tbl__969[wk->step]();
}

void pl2a_sp70();
void pl2a_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, 0x26);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp71);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp72);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp73);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp74);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp75);

void pl2a_sp76();
void pl2a_sp76(PLW *wk) {
    wk->step += 1;
    wk->unk_090 = 0xA0000;
    wk->unk_098 = 0;
    if (wk->dir == 0) {
        wk->unk_090 = -wk->unk_090;
    }
    pl_char_set(wk, 2, 0x31);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp77);

void pl2a_sp78();
void pl2a_sp78(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if (wk->unk_090 < 0) {
        wk->unk_090 = 0;
        wk->unk_098 = 0;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

void pl2a_sp79();
void pl2a_sp79(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->unk_1B6;
        pl_to_normal(wk);
    }
}

void pl2a_sp7a(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x38);
}

void pl2a_sp7b();
void pl2a_sp7b(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl2a_sp8_tbl__1075[2])();
void pl2a_sp8();
void pl2a_sp8(PLW *wk) {
    pl2a_sp8_tbl__1075[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl2a_sp80();
void pl2a_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0);
}

extern void (*pl2a_sp9_tbl__1084[2])();
void pl2a_sp9();
void pl2a_sp9(PLW *wk) {
    pl2a_sp9_tbl__1084[wk->step]();
}

void pl2a_sp90(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x3E);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nage);

void pl2a_nage0();
void pl2a_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, 2, 1);
        return;
    }
    pl_char_set(wk, 2, 2);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nage1);

void pl2a_nage2();
void pl2a_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
