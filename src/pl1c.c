#include "common.h"
#include "plw.h"
void pl1c_win0();
void pl1c_sp12();
#include "m2c.h"
extern void (*pl1c_appear_tbl__81[])();
void pl1c_appear();
void pl1c_win5();
s32 efct1c_set();
void pl1c_init();
void em1c_special();

void pl1c_init(PLW *wk) {
    efct1c_set();
}

extern void (*pl1c_win_tbl__42[])();
void pl1c_win();
void pl1c_win(PLW *wk) {
    pl1c_win_tbl__42[wk->step]();
}

void pl1c_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl1c_win1();
void pl1c_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038F8E0[];
void pl1c_win2();
void pl1c_win2(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1FC) = 0x4B0;
    if (Sys->unk_03B[0xE0] == 1) {
        pl_char_set(wk, 0, 0x2E);
        return;
    }
    pl_char_set(wk, 0, *((u8 *)win_chr_tbl__57_0038F8E0 + wk->unk_1D9) + 0x2C);
}

s16 pl_speech(PLW *, s8);
void pl1c_win3();
void pl1c_win3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        M2C_FIELD(wk, s16 *, 0x1FC) = pl_speech(wk, wk->frm_03);
        wk->frm_03 = 0;
    }
}

void pl1c_win4();
void pl1c_win4(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1FC) - 1;
    M2C_FIELD(wk, s16 *, 0x1FC) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
}

void pl1c_win5(PLW *wk) {
    score_wait_wait(wk);
}

void pl1c_appear(PLW *wk) {
    pl1c_appear_tbl__81[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_appear0);

void pl1c_appear1();
void pl1c_appear1(PLW *wk) {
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

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_appear2);

void pl1c_appear3();
void pl1c_appear3(PLW *wk) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(wk, s16 *, 0x1FC) - 1;
    M2C_FIELD(wk, s16 *, 0x1FC) = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl1c_appear4();
void pl1c_appear4(PLW *wk) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(wk, s16 *, 0x1FC) - 1;
    M2C_FIELD(wk, s16 *, 0x1FC) = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step = 1;
        pl_char_set(wk, 0, 0x53);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_atck);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", cmd_gc1c_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_hyaku_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_ukuuga_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_kuuga_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_koou_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_raiou_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_saiha_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_provoke_ck_00224820);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_haou_ck_00224890);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_hien_p_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", com_sp_hien_k_ck);

INCLUDE_ASM("asm/nonmatchings/pl1c", em1c_special_ck);

void em1c_special(PLW *wk) {
    pl1c_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_special);

extern void (*pl1c_sp0_tbl__426[])();
void pl1c_sp0();
void pl1c_sp0(PLW *wk) {
    pl1c_sp0_tbl__426[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp00);

void pl1c_sp01();
void pl1c_sp01(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_rate_add_y();
    }
    if (wk->unk_094 <= 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 3);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp02);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp03);

extern void (*pl1c_sp1_tbl__464[])();
void pl1c_sp1();
void pl1c_sp1(PLW *wk) {
    pl1c_sp1_tbl__464[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp10);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp11);

void pl1c_sp12(PLW *wk) {
    if (M2C_FIELD(wk, s32 *, 0x3AC) == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern void (*pl1c_sp2_tbl__485[])();
void pl1c_sp2();
void pl1c_sp2(PLW *wk) {
    pl1c_sp2_tbl__485[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp20);

M2C_UNK pshl1c_00_set(PLW *, s32);
void pl1c_sp21();
void pl1c_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pshl1c_00_set(wk, (wk->unk_142 + 9) & 0xFF);
    }
}

void pl1c_sp22();
void pl1c_sp22(PLW *wk) {
    if (M2C_FIELD(wk, s32 *, 0x3AC) == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0xF);
    }
    pl_char_move(wk);
}

extern void (*pl1c_sp3_tbl__506[])();
void pl1c_sp3();
void pl1c_sp3(PLW *wk) {
    pl1c_sp3_tbl__506[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp30);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp31);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp32);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp33);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp34);

extern void (*pl1c_sp4_tbl__606[])();
void pl1c_sp4();
void pl1c_sp4(PLW *wk) {
    pl1c_sp4_tbl__606[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp40);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp41);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp42);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp43);

extern void (*pl1c_sp5_tbl__677[])();
void pl1c_sp5();
void pl1c_sp5(PLW *wk) {
    pl1c_sp5_tbl__677[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp50);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp51);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp52);

extern void (*pl1c_sp6_tbl__703[2])();
void pl1c_sp6();
void pl1c_sp6(PLW *wk) {
    pl1c_sp6_tbl__703[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl1c_sp60();
void pl1c_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0x2D);
}

extern void (*pl1c_sp7_tbl__712[])();
void pl1c_sp7();
void pl1c_sp7(PLW *wk) {
    pl1c_sp7_tbl__712[wk->step]();
}

M2C_UNK combo_calc();
void pl1c_sp70();
void pl1c_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x2E);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp71);

M2C_UNK shl_super_time_set();
void pl1c_sp72();
void pl1c_sp72(PLW *wk) {
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        shl_super_time_set();
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp73);

void pl1c_sp74();
void pl1c_sp74(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x31);
    }
}

extern void (*pl1c_sp8_tbl__745[])();
void pl1c_sp8();
void pl1c_sp8(PLW *wk) {
    pl1c_sp8_tbl__745[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp80);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp81);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp82);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp83);

void pl1c_sp84();
void pl1c_sp84(PLW *wk) {
    pl_rate_add_y();
    if (wk->unk_094 < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0x35);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp85);

extern void (*pl1c_sp9_tbl__805[])();
void pl1c_sp9();
void pl1c_sp9(PLW *wk) {
    pl1c_sp9_tbl__805[wk->step]();
}

void pl1c_sp90();
void pl1c_sp90(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x3B);
}

void pl1c_sp91();
void pl1c_sp91(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0x10, 0x3D);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp92);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp93);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp94);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp95);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp96);

void pl1c_sp97();
void pl1c_sp97(PLW *wk) {
    pl_rate_add_x();
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1c_sp98();
void pl1c_sp98(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_y();
    }
    if (wk->frm_02 != 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl1c_sp99();
void pl1c_sp99(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_y();
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x54);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp9a);

extern void (*pl1c_spa_tbl__913[])();
void pl1c_spa();
void pl1c_spa(PLW *wk) {
    pl1c_spa_tbl__913[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_spa0);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_spa1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_spa2);

void pl1c_spa3();
void pl1c_spa3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage0);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage3);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage4);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage5);

void pl1c_nage6();
void pl1c_nage6(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

M2C_UNK pl_jump_sub();
void pl1c_jnage0();
void pl1c_jnage0(PLW *wk) {
    pl_jump_sub();
    wk->step += 1;
    pl_char_set(wk, 2, 0x57);
    if (wk->unk_094 > 0) {
        wk->unk_094 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage3);

void pl1c_jnage4();
void pl1c_jnage4(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
    }
    pl_char_move(wk);
}
