#include "common.h"
#include "plw.h"
void pl26_win0();
void pl26_sp50();
void pl26_sp40();
void pl26_sp31();
void pl26_jnage0();
extern void (*pl26_appear_tbl__66[])();
void pl26_appear();
void pl26_win3();
void pl26_sit_p01();
void pl26_sit_k01();
void pl26_nml_p01();
s32 pl_atck_move();
void pl26_nml_k01();
void em26_special();

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_init);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_win);

void pl26_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_win1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_win2);

void pl26_win3(PLW *wk) {
    score_wait_wait(wk);
}

void pl26_appear(PLW *wk) {
    pl26_appear_tbl__66[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_appear0);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_appear1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_appear2);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_atck);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_p00);

void pl26_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_k00);

void pl26_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sit_p00);

void pl26_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sit_k00);

void pl26_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sp_bit_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sp_arrow_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sp_shoot_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sword_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_teleport_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_reflect_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_ball_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_through_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_arrow_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_provoke_ck_00244860);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_gc26_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", em26_special_ck);

void em26_special(PLW *wk) {
    pl26_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_special);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp0);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp00);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp01);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp10);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp11);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp12);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp13);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp14);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp2);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp20);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp21);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp22);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp23);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp24);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp3);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp30);

void pl26_sp31(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp32);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp33);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp4);

void pl26_sp40(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x3A);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp41);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp42);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp43);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp5);

void pl26_sp50(PLW *wk) {
    wk->step += 1;
    wk->unk_240[5] = 1;
    pl_char_set(wk, 2, 0x37);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp51);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp52);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp6);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp60);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp61);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp62);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp63);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp64);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp65);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp7);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp70);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp71);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp72);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp73);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp74);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp75);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp8);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp80);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp81);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp82);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp83);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp84);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp85);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp9);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp90);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa0);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa2);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa3);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa4);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nage);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nage0);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nage1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nage2);

void pl26_jnage0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    pl_char_set(wk, 2, 3);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jnage3);
