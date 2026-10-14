#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl1f_sp80();
void pl1f_sp51();
void pl1f_sp30();
extern void (*pl1f_appear_tbl__72[])();
void pl1f_appear();
void pl1f_win3();
s32 efct1f_set();
void pl1f_init();
void em1f_special();

void pl1f_init(PLW *wk) {
    wk->unk_195[1] = 1;
    efct1f_set();
}

extern void (*pl1f_win_tbl__42[])();
void pl1f_win();
void pl1f_win(PLW *wk) {
    pl1f_win_tbl__42[wk->step]();
}

void pl1f_win0();
void pl1f_win0(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[1] = 0;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl1f_win1();
void pl1f_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_win2);

void pl1f_win3(PLW *wk) {
    score_wait_wait(wk);
}

void pl1f_appear(PLW *wk) {
    pl1f_appear_tbl__72[wk->step]();
}

void pl1f_appear0();
void pl1f_appear0(PLW *wk) {
    if (wk->unk_548 == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, 0, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_appear1);

void pl1f_appear2();
void pl1f_appear2(PLW *wk) {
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

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_atck);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_gc1f_ck);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_yaotome_ck_0022E7F0);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_reppa_ck_0022E890);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_kototuki_ck_0022E930);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_oniyaki_ck_0022E9C0);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_yamibarai_ck_0022EA50);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_aoihana_ck_0022EAF0);

INCLUDE_ASM("asm/nonmatchings/pl1f", cmd_provoke_ck_0022EC10);

INCLUDE_ASM("asm/nonmatchings/pl1f", em1f_special_ck);

void em1f_special(PLW *wk) {
    pl1f_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_special);

extern void (*pl1f_sp0_tbl__350[])();
void pl1f_sp0();
void pl1f_sp0(PLW *wk) {
    pl1f_sp0_tbl__350[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp00);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp01);

M2C_UNK pl_jump_sub();
void pl1f_sp02();
void pl1f_sp02(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_090 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp03);

extern void (*pl1f_sp1_tbl__390[])();
void pl1f_sp1();
void pl1f_sp1(PLW *wk) {
    pl1f_sp1_tbl__390[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp10);

void pl1f_sp11();
void pl1f_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pshl11_set(wk, 0);
        wk->unk_1D6 += 1;
        wk->step += 1;
    }
}

extern void (*pl1f_sp2_tbl__405[2])();
void pl1f_sp2();
void pl1f_sp2(PLW *wk) {
    pl1f_sp2_tbl__405[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl1f_sp20();
void pl1f_sp20(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 9);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp3);

void pl1f_sp30(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, 0xA);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp31);

M2C_UNK dm_cnt_calc(PLW *, PLW *);
void pl1f_sp32();
void pl1f_sp32(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x20);
        dm_cnt_calc(wk, temp_s0);
        return;
    }
    pl_char_move(wk);
}

void pl1f_sp33();
void pl1f_sp33(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1f_sp4_tbl__447[])();
void pl1f_sp4();
void pl1f_sp4(PLW *wk) {
    pl1f_sp4_tbl__447[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp40);

extern void (*pl1f_sp41_tbl__458[])();
void pl1f_sp41();
void pl1f_sp41(PLW *wk) {
    pl1f_sp41_tbl__458[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp410);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp411);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp412);

extern void (*pl1f_sp42_tbl__492[])();
void pl1f_sp42();
void pl1f_sp42(PLW *wk) {
    pl1f_sp42_tbl__492[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp420);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp421);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp422);

extern void (*pl1f_sp43_tbl__528[])();
void pl1f_sp43();
void pl1f_sp43(PLW *wk) {
    pl1f_sp43_tbl__528[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp430);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp431);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp432);

INCLUDE_ASM("asm/nonmatchings/pl1f", rekka1f_rate_set);

INCLUDE_ASM("asm/nonmatchings/pl1f", rekka1f_rate_set2);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp5);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp50);

void pl1f_sp51(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp52);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp54);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp56);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp57);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp6);

M2C_UNK combo_calc();
void pl1f_sp60();
void pl1f_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_01C[6] = wk->dir;
    combo_calc();
    pl_char_set(wk, 2, 0x27);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp61);

void pl1f_sp62();
void pl1f_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        pl_char_set(wk, 2, wk->unk_142 + 0x28);
        M2C_FIELD(wk, s16 *, 0x1C) = (s16) ((wk->unk_142 + 1) * 0x10);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp63);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp64);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp65);

void pl1f_sp66();
void pl1f_sp66(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp67);

extern void (*pl1f_sp7_tbl__746[])();
void pl1f_sp7();
void pl1f_sp7(PLW *wk) {
    pl1f_sp7_tbl__746[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp70);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp71);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp72);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp73);

M2C_UNK pl_rate_add_y();
void pl1f_sp74();
void pl1f_sp74(PLW *wk) {
    pl_rate_add_y();
    if (wk->unk_094 < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_sp75);

extern void (*pl1f_sp8_tbl__814[2])();
void pl1f_sp8();
void pl1f_sp8(PLW *wk) {
    pl1f_sp8_tbl__814[wk->step]();
}

void pl1f_sp80(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x44);
}

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_nage);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_nage0);

INCLUDE_ASM("asm/nonmatchings/pl1f", pl1f_nage1);
