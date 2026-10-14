#include "common.h"
#include "plw.h"
void vs23_appear0();
void vs15_appear0();
void pl27_win0();
void pl27_sp20();
extern void (*pl27_sp0_tbl__474[])();
void pl27_sp0();
void pl27_win3();
void pl27_sit_p01();
void pl27_sit_k01();
void pl27_nml_p01();
s32 pl_atck_move();
void pl27_nml_k01();
void em27_special();

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_init);

extern void (*pl27_win_tbl__42[])();
void pl27_win();
void pl27_win(PLW *wk) {
    pl27_win_tbl__42[wk->step]();
}

void pl27_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_win1);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_win2);

void pl27_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear0);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear1);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear2);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear3);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear4);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear5);

void vs15_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl27", vs15_appear1);

INCLUDE_ASM("asm/nonmatchings/pl27", vs15_appear2);

void vs23_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x53);
}

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear1);

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear2);

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear3);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_atck);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_p00);

void pl27_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_k00);

void pl27_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_p00);

void pl27_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_p02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_k00);

void pl27_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sp_sinku_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sp_bousou_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_kaiten_ck_00247CE0);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_funsai_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_hakai_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sippu_ck_00247E90);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_hisyo_ck_00247F40);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_kuretu_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_provoke_ck_00248090);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_gc27_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", em27_special_ck);

void em27_special(PLW *wk) {
    pl27_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_special);

void pl27_sp0(PLW *wk) {
    pl27_sp0_tbl__474[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp00);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp01);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp02);

extern void (*pl27_sp1_tbl__507[2])();
void pl27_sp1();
void pl27_sp1(PLW *wk) {
    pl27_sp1_tbl__507[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp10);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp11);

extern void (*pl27_sp2_tbl__530[])();
void pl27_sp2();
void pl27_sp2(PLW *wk) {
    pl27_sp2_tbl__530[wk->step]();
}

void pl27_sp20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0xB);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp21);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp22);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp23);

extern void (*pl27_sp3_tbl__568[2])();
void pl27_sp3();
void pl27_sp3(PLW *wk) {
    pl27_sp3_tbl__568[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp30);

extern void (*pl27_sp4_tbl__577[2])();
void pl27_sp4();
void pl27_sp4(PLW *wk) {
    pl27_sp4_tbl__577[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp40);

extern void (*pl27_sp5_tbl__586[2])();
void pl27_sp5();
void pl27_sp5(PLW *wk) {
    pl27_sp5_tbl__586[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp50);

extern void (*pl27_sp6_tbl__595[])();
void pl27_sp6();
void pl27_sp6(PLW *wk) {
    pl27_sp6_tbl__595[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp60);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp61);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp62);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp63);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp64);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp65);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp66);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp67);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp68);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp69);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6a);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6b);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6c);

extern void (*pl27_sp7_tbl__719[])();
void pl27_sp7();
void pl27_sp7(PLW *wk) {
    pl27_sp7_tbl__719[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp70);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp71);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp72);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp73);

extern void (*pl27_sp8_tbl__746[2])();
void pl27_sp8();
void pl27_sp8(PLW *wk) {
    pl27_sp8_tbl__746[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp80);

extern void (*pl27_sp9_tbl__755[2])();
void pl27_sp9();
void pl27_sp9(PLW *wk) {
    pl27_sp9_tbl__755[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp90);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp91);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage0);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage1);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage2);
