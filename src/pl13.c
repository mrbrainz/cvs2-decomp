#include "common.h"
#include "plw.h"
extern void (*pl13_sp0_tbl__405[])();
void pl13_sp0();
void pl13_win0();
void pl13_win3();
void pl13_spa2();
void pl13_spa1();
s32 pl_to_normal();
void pl13_spa0();
s32 efct13_set();
void pl13_init();
void em13_special();

void pl13_init(PLW *wk) {
    efct13_set();
}

extern void (*pl13_win_tbl__42[])();
void pl13_win();
void pl13_win(PLW *wk) {
    pl13_win_tbl__42[wk->step]();
}

void pl13_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_win1);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_win2);

void pl13_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_appear);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_appear0);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_appear1);

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear0_002048B0);

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear1_002048F0);

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear2_00204950);

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear3_002049E0);

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear4_00204AA0);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_atck);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl13", em13_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", cmd_gc13_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_sp_haou_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_sp_ryuko_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_sp_tenchi_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_kyoku_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_raijin_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_kohou_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_zanretu_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_hien_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_koou_ck2);

INCLUDE_ASM("asm/nonmatchings/pl13", com_provoke_ck);

extern void (*pl13_sp_tbl__396[])();
void pl13_special();
void pl13_special(PLW *wk) {
    pl13_sp_tbl__396[(u16) wk->unk_200]();
}

void em13_special(PLW *wk) {
    pl13_special(wk);
}

void pl13_sp0(PLW *wk) {
    pl13_sp0_tbl__405[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp01);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp02);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp03);

extern void (*pl13_sp1_tbl__433[])();
void pl13_sp1();
void pl13_sp1(PLW *wk) {
    pl13_sp1_tbl__433[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp10);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp11);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp13);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp14);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp15);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp2);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp20);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp21);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp23);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp24);

extern void (*pl13_sp3_tbl__505[])();
void pl13_sp3();
void pl13_sp3(PLW *wk) {
    pl13_sp3_tbl__505[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp30);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp31);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp32);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp33);

extern void (*pl13_sp4_tbl__536[])();
void pl13_sp4();
void pl13_sp4(PLW *wk) {
    pl13_sp4_tbl__536[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp40);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp41);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp42);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp43);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp44);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp45);

extern void (*pl13_sp5_tbl__587[])();
void pl13_sp5();
void pl13_sp5(PLW *wk) {
    pl13_sp5_tbl__587[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp50);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp51);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp52);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp53);

extern void (*pl13_sp6_tbl__625[2])();
void pl13_sp6();
void pl13_sp6(PLW *wk) {
    pl13_sp6_tbl__625[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp60);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp61);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp70);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp71);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp72);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp73);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp74);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp75);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp76);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp77);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp78);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp79);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7a);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7b);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7c);

extern void (*pl13_sp8_jp__753[])();
void pl13_sp8();
void pl13_sp8(PLW *wk) {
    pl13_sp8_jp__753[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp80);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp81);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp82);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp83);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp84);

extern void (*pl13_sp9_jp__798[])();
void pl13_sp9();
void pl13_sp9(PLW *wk) {
    pl13_sp9_jp__798[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp90);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp91);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp92);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp93);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp94);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp95);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp96);

extern void (*pl13_spa_tbl__863[])();
void pl13_spa();
void pl13_spa(PLW *wk) {
    pl13_spa_tbl__863[wk->step]();
}

void pl13_spa0(PLW *wk) {
    pl_to_normal();
}

void pl13_spa1(PLW *wk) {
    pl_to_normal();
}

void pl13_spa2(PLW *wk) {
    pl_to_normal();
}

extern void (*pl13_spb_tbl__880[])();
void pl13_spb();
void pl13_spb(PLW *wk) {
    pl13_spb_tbl__880[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_spb0);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_spb1);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_spb2);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_spb3);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nage);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nage0);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nage1);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nage2);
