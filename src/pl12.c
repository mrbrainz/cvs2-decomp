#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl12_sp0_tbl__426[])();
void pl12_sp0();
void vs29_appear0();
void vs17_appear0_00202370();
void vs16_appear0_002022E0();
void pl12_win0();
void pl12_appear0();
s32 pl_atck_move();
void pl12_sit_p02();
s32 efct12_set();
void pl12_init();
void em12_special();

void pl12_init(PLW *wk) {
    efct12_set();
}

extern void (*pl12_win_tbl__42[])();
void pl12_win();
void pl12_win(PLW *wk) {
    pl12_win_tbl__42[wk->step]();
}

void pl12_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl12_win1();
void pl12_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_win2);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_win3);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_appear);

void pl12_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_appear1);

M2C_UNK pls12_set(PLW *, M2C_UNK);
void vs01_appear0_00202200();
void vs01_appear0_00202200(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x51);
    pls12_set(wk, 2);
}

INCLUDE_ASM("asm/nonmatchings/pl12", vs01_appear1_00202250);

void vs16_appear0_002022E0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl12", vs16_appear1_00202300);

void vs17_appear0_00202370(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x52);
}

void vs17_appear1_00202390();
void vs17_appear1_00202390(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            pl_char_set(wk, 0, 0x53);
        }
    }
}

void vs17_appear2();
void vs17_appear2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (temp_s0->frm_03 == 2) {
        wk->step += 1;
        pl_char_set(wk, 0, 0x54);
    }
}

void vs17_appear3();
void vs17_appear3(PLW *wk) {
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

void vs29_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x55);
}

INCLUDE_ASM("asm/nonmatchings/pl12", vs29_appear1);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_atck);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sit_p00);

void pl12_sit_p02(PLW *wk) {
    wk->unk_1B7 = 0;
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_gc12_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_rtackle_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_powerg_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_bwolf_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_pdunk_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_pwave_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_barn_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_cshoot_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_provoke_ck_00203080);

INCLUDE_ASM("asm/nonmatchings/pl12", em12_special_ck);

void em12_special(PLW *wk) {
    pl12_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_special);

void pl12_sp0(PLW *wk) {
    pl12_sp0_tbl__426[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp00);

M2C_UNK pshl12_00_set(PLW *, s32);
void pl12_sp01();
void pl12_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl12_00_set(wk, (wk->unk_142 + 6) & 0xFF);
    }
}

extern void (*pl12_sp1_tbl__441[])();
void pl12_sp1();
void pl12_sp1(PLW *wk) {
    pl12_sp1_tbl__441[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp10);

M2C_UNK pls12_set(PLW *, M2C_UNK);
void pl12_sp11();
void pl12_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pls12_set(wk, 3);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp12);

extern void (*pl12_sp2_tbl__466[])();
void pl12_sp2();
void pl12_sp2(PLW *wk) {
    pl12_sp2_tbl__466[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp20);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp21);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp22);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp23);

extern void (*pl12_sp3_tbl__509[])();
void pl12_sp3();
void pl12_sp3(PLW *wk) {
    pl12_sp3_tbl__509[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp30);

void pl12_sp31();
void pl12_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp32);

extern void (*pl12_sp4_tbl__534[2])();
void pl12_sp4();
void pl12_sp4(PLW *wk) {
    pl12_sp4_tbl__534[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl12_sp40();
void pl12_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0x14);
}

extern void (*pl12_sp5_tbl__543[])();
void pl12_sp5();
void pl12_sp5(PLW *wk) {
    pl12_sp5_tbl__543[wk->step]();
}

M2C_UNK combo_calc();
void pl12_sp50();
void pl12_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    wk->unk_3C0[0] = 0;
    pl_char_set(wk, 2, wk->unk_142 + 0x15);
}

void pl12_sp51();
void pl12_sp51(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0, 0x70);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl12_sp52();
void pl12_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp53);

extern void (*pl12_sp6_tbl__575[])();
void pl12_sp6();
void pl12_sp6(PLW *wk) {
    pl12_sp6_tbl__575[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp60);

void pl12_sp61();
void pl12_sp61(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0, 0x34);
    }
    pl_char_move(wk);
}

void pl12_sp62();
void pl12_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

void pl12_sp63();
void pl12_sp63(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pls12_set(wk, 5);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp64);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp66);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp67);

extern void (*pl12_sp7_tbl__631[])();
void pl12_sp7();
void pl12_sp7(PLW *wk) {
    pl12_sp7_tbl__631[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp70);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp71);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp72);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp73);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp74);

extern void (*pl12_sp8_tbl__670[])();
void pl12_sp8();
void pl12_sp8(PLW *wk) {
    pl12_sp8_tbl__670[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp80);

void pl12_sp81();
void pl12_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl12_00_set(wk, (wk->unk_142 + 6) & 0xFF);
    }
}

extern void (*pl12_sp9_tbl__688[])();
void pl12_sp9();
void pl12_sp9(PLW *wk) {
    pl12_sp9_tbl__688[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp90);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp91);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp92);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp93);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage0);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage1);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage2);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_jnage0);

void pl12_jnage1();
void pl12_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->unk_157 = 0;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
