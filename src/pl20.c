#include "common.h"
#include "plw.h"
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

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_win1);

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

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp61);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp62);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp63);

extern void (*pl20_sp7_tbl__560[])();
void pl20_sp7();
void pl20_sp7(PLW *wk) {
    pl20_sp7_tbl__560[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp70);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp71);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp72);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp73);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp74);

extern void (*pl20_sp8_tbl__593[])();
void pl20_sp8();
void pl20_sp8(PLW *wk) {
    pl20_sp8_tbl__593[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp80);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp81);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp82);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp83);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp84);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_sp85);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_ratex_sub);

void smoke_sub(PLW *wk) {

}

extern void (*pl20_spc_tbl__669[])();
void pl20_spc();
void pl20_spc(PLW *wk) {
    pl20_spc_tbl__669[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_spc0);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_spc1);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_spc2);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_spc3);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nage);

void pl20_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 1);
}

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nage1);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nage10);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_nage11);

INCLUDE_ASM("asm/nonmatchings/pl20", pl20_command_clr);
