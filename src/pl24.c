#include "common.h"
#include "plw.h"
#include "m2c.h"
void vs28_appear0();
void vs17_appear0();
void pl24_win2();
void pl24_win0();
void pl24_sp20();
extern void (*pl24_sp0_tbl__544[])();
void pl24_sp0();
void pl24_nage00();
void kabe_jmp_set_R_0023DEA0();
extern s32 scroll_work[];
void kabe_jmp_set_L_0023DEC0();
void pl24_sit_p01();
void pl24_sit_k01();
void pl24_nml_p01();
s32 pl_atck_move();
void pl24_nml_k01();
s32 efct24_set();
void pl24_init();
void em24_special();

void pl24_init(PLW *wk) {
    efct24_set();
}

extern void (*pl24_win_tbl__42[])();
void pl24_win();
void pl24_win(PLW *wk) {
    pl24_win_tbl__42[wk->step]();
}

void pl24_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl24_win1();
void pl24_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl24_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_win3);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_win4);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_appear);

void pl24_appear0();
void pl24_appear0(PLW *wk) {
    if (wk->unk_548 == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, 0, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_appear1);

void pl24_appear2();
void pl24_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void vs17_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x52);
}

void vs17_appear1();
void vs17_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->unk_004 = 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, 0, 0);
            return;
        }
        pl_char_move(wk);
    }
}

void vs28_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl24", vs28_appear1);

s16 pl_speech(PLW *, M2C_UNK);
void vs28_appear2();
void vs28_appear2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = pl_speech(wk, 1);
    }
}

void vs28_appear3();
void vs28_appear3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_set(wk, 0, 0x51);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_atck);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p00);

void pl24_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p04);

void pl24_nml_p05();
void pl24_nml_p05(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x28);
        return;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

void pl24_nml_p06();
void pl24_nml_p06(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_k00);

void pl24_nml_k01(PLW *wk) {
    pl_atck_move();
}

void pl24_nml_k02();
void pl24_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sit_p00);

void pl24_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sit_k00);

void pl24_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_sp_ranbu_ck_0023C320);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_sp_kick_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_sp_izuna_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_hayagake_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_tonfa_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_izuna_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_delta_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_delta2_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_reppu_ck_0023C990);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_provoke_ck_0023CA10);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_gc24_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", em24_special_ck);

void em24_special(PLW *wk) {
    pl24_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_special);

void pl24_sp0(PLW *wk) {
    pl24_sp0_tbl__544[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp00);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp01);

extern void (*pl24_sp1_tbl__568[])();
void pl24_sp1();
void pl24_sp1(PLW *wk) {
    pl24_sp1_tbl__568[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp10);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp11);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp12);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp13);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp14);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp15);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp16);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp17);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp18);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp19);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1a);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1b);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1c);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1e);

void pl24_sp1_set0();
void pl24_sp1_set0(PLW *wk) {
    wk->step = 2;
    wk->unk_098 = -0x8000;
    if (wk->dir == 0) {
        wk->unk_098 = -wk->unk_098;
    }
    pl_char_set(wk, 2, 0xC);
    pl_rune_sd(wk);
}

void pl24_sp1_set1();
void pl24_sp1_set1(PLW *wk) {
    wk->step = 3;
    wk->unk_195[3] = 1;
    wk->unk_090 = 0x80000;
    wk->unk_098 = -0x4000;
    if (wk->dir == 0) {
        wk->unk_090 = -wk->unk_090;
        wk->unk_098 = -wk->unk_098;
    }
    pl_char_set(wk, 2, 0xD);
}

void pl24_sp1_set2();
void pl24_sp1_set2(PLW *wk) {
    wk->step = 4;
    wk->unk_157 = 1;
    wk->unk_090 = 0x40000;
    wk->unk_098 = -0x1000;
    wk->unk_094 = 0x78000;
    wk->unk_09C = -0x8000;
    if (wk->dir == 0) {
        wk->unk_090 = -wk->unk_090;
        wk->unk_098 = -wk->unk_098;
    }
    pl_char_set(wk, 2, 0xE);
}

extern void (*pl24_sp2_tbl__744[])();
void pl24_sp2();
void pl24_sp2(PLW *wk) {
    pl24_sp2_tbl__744[wk->step]();
}

void pl24_sp20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 4);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp21);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp22);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp23);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp24);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp25);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp26);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp27);

void pl24_sp28();
void pl24_sp28(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

void kabe_jmp_set_R_0023DEA0(void *a0) {
    kabe_jmp_set_0023DEE0(a0, scroll_work[1] + 0x03400000);
}

void kabe_jmp_set_L_0023DEC0(void *a0) {
    kabe_jmp_set_0023DEE0(a0, scroll_work[1] + 0x01C00000);
}

INCLUDE_ASM("asm/nonmatchings/pl24", kabe_jmp_set_0023DEE0);

extern void (*pl24_sp3_tbl__838[])();
void pl24_sp3();
void pl24_sp3(PLW *wk) {
    pl24_sp3_tbl__838[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp30);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp31);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp32);

void pl24_sp33();
void pl24_sp33(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp34);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp35);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp36);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp37);

void pl24_sp38();
void pl24_sp38(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl24_sp4_tbl__933[])();
void pl24_sp4();
void pl24_sp4(PLW *wk) {
    pl24_sp4_tbl__933[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp40);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp41);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp42);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp43);

extern void (*pl24_sp5_tbl__970[])();
void pl24_sp5();
void pl24_sp5(PLW *wk) {
    pl24_sp5_tbl__970[wk->step]();
}

M2C_UNK combo_calc();
void pl24_sp50();
void pl24_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x31);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp51);

void pl24_sp52();
void pl24_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        wk->unk_098 = 0;
        wk->unk_090 = 0x100000;
        if (wk->dir == 0) {
            wk->unk_090 = -wk->unk_090;
        }
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp53);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp54);

extern void (*pl24_sp6_tbl__1011[])();
void pl24_sp6();
void pl24_sp6(PLW *wk) {
    pl24_sp6_tbl__1011[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp60);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp61);

M2C_UNK super_time_set(PLW *);
void pl24_sp62();
void pl24_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp63);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp64);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp65);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp66);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp67);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp68);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp69);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp6a);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp6b);

extern void (*pl24_sp7_tbl__1162[])();
void pl24_sp7();
void pl24_sp7(PLW *wk) {
    pl24_sp7_tbl__1162[wk->step]();
}

void pl24_sp70();
void pl24_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x28);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp71);

void pl24_sp72();
void pl24_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp73);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp74);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp75);

M2C_UNK ef_smoke_dash_set(PLW *, u8);
void pl24_sp76();
void pl24_sp76(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl24_sp8_tbl__1224[])();
void pl24_sp8();
void pl24_sp8(PLW *wk) {
    pl24_sp8_tbl__1224[wk->step]();
}

void pl24_sp80();
void pl24_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    CpSnd_pl_vo_Req(wk, 0x11);
    M2C_FIELD(wk, s16 *, 0x1C) = 0x54;
    provoke_gauge_up(wk);
    pl_char_set(wk, 2, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp81);

extern void (*pl24_sp9_tbl__1242[])();
void pl24_sp9();
void pl24_sp9(PLW *wk) {
    pl24_sp9_tbl__1242[wk->step]();
}

void pl24_sp90();
void pl24_sp90(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 3;
    wk->unk_01C[5] = 1;
    pl_char_set(wk, 2, 0x37);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp91);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp92);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp93);

extern void (*pl24_spa_tbl__1275[])();
void pl24_spa();
void pl24_spa(PLW *wk) {
    pl24_spa_tbl__1275[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa0);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa1);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa2);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa3);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa4);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa6);

void pl24_spa_set0();
void pl24_spa_set0(PLW *wk) {
    wk->step = 2;
    wk->unk_098 = 0x8000;
    if (wk->dir == 0) {
        wk->unk_098 = -wk->unk_098;
    }
    pl_char_set(wk, 2, 0x3C);
    pl_rune_sd(wk);
}

void pl24_spa_set1();
void pl24_spa_set1(PLW *wk) {
    wk->step = 3;
    wk->unk_098 = 0x8000;
    if (wk->dir == 0) {
        wk->unk_098 = -wk->unk_098;
    }
    pl_char_set(wk, 2, 0x3F);
    pl_rune_sd(wk);
}

void pl24_spa_set2();
void pl24_spa_set2(PLW *wk) {
    wk->step = 4;
    wk->unk_098 = 0x8000;
    if (wk->dir == 0) {
        wk->unk_098 = -wk->unk_098;
    }
    pl_char_set(wk, 2, 0x40);
    pl_rune_sd(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage);

void pl24_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 2);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage01);

void pl24_nage10();
void pl24_nage10(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1FC) = 0xB4;
    M2C_FIELD(wk, s16 *, 0x1C) = 0;
    pl_char_set(wk, 2, 0x35);
    pl24_nage11(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage11);

void pl24_nage12();
void pl24_nage12(PLW *wk) {
    if (wk->frm_02 == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x36);
        return;
    }
    pl_char_move(wk);
}

void pl24_nage13();
void pl24_nage13(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x44);
        ef_phit_set(wk, -0x48, 0x50);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}
