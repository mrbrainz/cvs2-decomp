#include "common.h"
#include "plw.h"
extern void (*pl06_sp0_tbl__360[])();
void pl06_sp0();
void pl06_win2();
void pl06_win0();
void pl06_sp70();
void pl06_sp50();
void pl06_sp13();
void pl06_win3();
s32 efct06_set();
void pl06_init();
void em06_special();

void pl06_init(PLW *wk) {
    efct06_set();
}

extern void (*pl06_win_tbl__42[])();
void pl06_win();
void pl06_win(PLW *wk) {
    pl06_win_tbl__42[wk->step]();
}

void pl06_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_win1);

void pl06_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

void pl06_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl06_appear_tbl__65[2])();
void pl06_appear();
void pl06_appear(PLW *wk) {
    pl06_appear_tbl__65[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_app_int);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_app_mov);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_atck);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl06", cmd_gc06_ck);

INCLUDE_ASM("asm/nonmatchings/pl06", com_f_icyou);

INCLUDE_ASM("asm/nonmatchings/pl06", com_o_musou);

INCLUDE_ASM("asm/nonmatchings/pl06", com_o_icyou);

INCLUDE_ASM("asm/nonmatchings/pl06", com_f_zutuki);

INCLUDE_ASM("asm/nonmatchings/pl06", com_s_hyaku);

INCLUDE_ASM("asm/nonmatchings/pl06", com_s_harite);

INCLUDE_ASM("asm/nonmatchings/pl06", com_cyouhatu);

INCLUDE_ASM("asm/nonmatchings/pl06", em06_special_ck);

void em06_special(PLW *wk) {
    pl06_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_special);

void pl06_sp0(PLW *wk) {
    pl06_sp0_tbl__360[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp00);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp01);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp02);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp03);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp04);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp05);

extern void (*pl06_sp1_tbl__420[])();
void pl06_sp1();
void pl06_sp1(PLW *wk) {
    pl06_sp1_tbl__420[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp10);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp11);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp12);

void pl06_sp13(PLW *wk) {
    if (wk->frm_03 >= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp14);

extern void (*pl06_sp2_tbl__458[])();
void pl06_sp2();
void pl06_sp2(PLW *wk) {
    pl06_sp2_tbl__458[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp20);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp21);

extern void (*pl06_sp3_tbl__476[])();
void pl06_sp3();
void pl06_sp3(PLW *wk) {
    pl06_sp3_tbl__476[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp30);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp31);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp32);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp33);

extern void (*pl06_sp4_tbl__551[])();
void pl06_sp4();
void pl06_sp4(PLW *wk) {
    pl06_sp4_tbl__551[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp40);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp41);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp42);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp43);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp44);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp45);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp46);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp47);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp48);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp49);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp4a);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp4b);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp4c);

extern void (*pl06_sp5_tbl__697[])();
void pl06_sp5();
void pl06_sp5(PLW *wk) {
    pl06_sp5_tbl__697[wk->step]();
}

void pl06_sp50(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 3);
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp51);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp53);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp54);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp55);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp56);

extern void (*pl06_sp6_tbl__753[])();
void pl06_sp6();
void pl06_sp6(PLW *wk) {
    pl06_sp6_tbl__753[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp60);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp61);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp62);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp63);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp65);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp66);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp67);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp68);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp69);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_sp6a);

extern void (*pl06_sp7_tbl__851[2])();
void pl06_sp7();
void pl06_sp7(PLW *wk) {
    pl06_sp7_tbl__851[wk->step]();
}

void pl06_sp70(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x1F);
}

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_nage);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_nage_int);

INCLUDE_ASM("asm/nonmatchings/pl06", pl06_nage_mov);
