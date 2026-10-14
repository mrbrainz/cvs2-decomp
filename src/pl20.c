#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl20_win0();
extern void (*pl20_sp0_tbl__412[])();
void pl20_sp0();
void pl20_nage0();
void smoke_sub();
void pl20_init();
void em20_special();

void pl20_init(PLW *wk) {

}

extern void (*pl20_win_tbl__42[])();
void pl20_win();
void pl20_win(PLW *wk) {
    pl20_win_tbl__42[wk->step]();
}

void pl20_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl20_win1();
void pl20_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_win2);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_win3);

extern void (*pl20_appear_tbl__75[2])();
void pl20_appear();
void pl20_appear(PLW *wk) {
    pl20_appear_tbl__75[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_appear0);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_appear1);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_atck);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_gc20_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", com_ex_turn_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_crzyb_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_dshs_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_dshu_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_gdss_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_gdsu_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_head_ck);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_trnp_lmp);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_trnp_lhp);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_trnp_mhp);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_trnp_lmk);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_trnp_lhk);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_trnp_mhk);

INCLUDE_ASM("asm/nonmatchings/pl20", cmd_provoke_hk);

INCLUDE_ASM("asm/nonmatchings/pl20", em20_special_ck);

extern void (*pl20_sp_tbl__403[])();
void pl20_special();
void pl20_special(PLW *wk) {
    pl20_sp_tbl__403[(u16) wk->unk_200]();
}

void em20_special(PLW *wk) {
    pl20_special(wk);
}

void pl20_sp0(PLW *wk) {
    pl20_sp0_tbl__412[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp00);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp01);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp02);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp03);

extern void (*pl20_sp4_tbl__472[])();
void pl20_sp4();
void pl20_sp4(PLW *wk) {
    pl20_sp4_tbl__472[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp40);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp41);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp42);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp43);

extern void (*pl20_sp5_tbl__507[])();
void pl20_sp5();
void pl20_sp5(PLW *wk) {
    pl20_sp5_tbl__507[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp50);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp51);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp52);

extern void (*pl20_sp6_tbl__530[])();
void pl20_sp6();
void pl20_sp6(PLW *wk) {
    pl20_sp6_tbl__530[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp60);

void pl20_sp61();
void pl20_sp61(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x33);
    }
    pl_char_move(wk);
}

void pl20_sp62();
void pl20_sp62(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x34);
    }
    pl_char_move(wk);
}

void pl20_sp63();
void pl20_sp63(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x37);
    }
    pl_char_move(wk);
}

extern void (*pl20_sp7_tbl__560[])();
void pl20_sp7();
void pl20_sp7(PLW *wk) {
    pl20_sp7_tbl__560[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp70);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp71);

M2C_UNK super_time_set(PLW *);
void pl20_sp72();
void pl20_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp73);

void pl20_sp74();
void pl20_sp74(PLW *wk) {
    pl20_ratex_sub(wk);
    if (wk->unk_090 < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern void (*pl20_sp8_tbl__593[])();
void pl20_sp8();
void pl20_sp8(PLW *wk) {
    pl20_sp8_tbl__593[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp80);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp81);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp82);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp83);

void pl20_sp84();
void pl20_sp84(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp85);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_ratex_sub);

void smoke_sub(PLW *wk) {

}

extern void (*pl20_spc_tbl__669[])();
void pl20_spc();
void pl20_spc(PLW *wk) {
    pl20_spc_tbl__669[wk->step]();
}

void pl20_spc0();
void pl20_spc0(PLW *wk) {
    wk->step += 1;
    wk->unk_195[3] = 1;
    wk->unk_090 = 0x68000;
    wk->unk_098 = -0x5800;
    wk->unk_094 = 0xC0000;
    wk->unk_09C = -0x12000;
    pl_char_set(wk, 2, 7);
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_spc1);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_spc2);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_spc3);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nage);

void pl20_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 1);
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nage1);

void pl20_nage10();
void pl20_nage10(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->unk_1B6 = ((s8) wk->unk_1B6 + 1) & 1;
    pl_char_set(wk, 2, 5);
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nage11);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_command_clr);
