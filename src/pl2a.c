#include "common.h"
#include "plw.h"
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

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win1);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win2);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win3);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win4);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win5);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_win6);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_appear);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear3);

INCLUDE_ASM("asm/nonmatchings/pl2a", vs2f_appear4);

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

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp01);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp1);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp10);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp11);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp12);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp13);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp14);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp15);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp16);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp17);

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

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp31);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp32);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp33);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp34);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp35);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp4);

void pl2a_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_1EE[7] = -1;
    pl_char_set(wk, 2, 3);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp41);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp42);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp43);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp44);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp45);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp5);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp50);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp51);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp52);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp53);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp54);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp55);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp56);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp57);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp58);

extern void (*pl2a_sp6_tbl__908[])();
void pl2a_sp6();
void pl2a_sp6(PLW *wk) {
    pl2a_sp6_tbl__908[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp60);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp61);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp62);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp63);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp64);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp65);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp66);

extern void (*pl2a_sp7_tbl__969[])();
void pl2a_sp7();
void pl2a_sp7(PLW *wk) {
    pl2a_sp7_tbl__969[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp70);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp71);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp72);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp73);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp74);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp75);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp76);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp77);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp78);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp79);

void pl2a_sp7a(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x38);
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp7b);

extern void (*pl2a_sp8_tbl__1075[2])();
void pl2a_sp8();
void pl2a_sp8(PLW *wk) {
    pl2a_sp8_tbl__1075[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_sp80);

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

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nage0);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nage1);

INCLUDE_ASM("asm/nonmatchings/pl2a", pl2a_nage2);
