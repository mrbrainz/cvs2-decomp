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

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_win1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_win2);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_win3);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_win4);

void pl1c_win5(PLW *wk) {
    score_wait_wait(wk);
}

void pl1c_appear(PLW *wk) {
    pl1c_appear_tbl__81[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_appear0);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_appear1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_appear2);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_appear3);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_appear4);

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

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp01);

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

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp21);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp22);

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

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp60);

extern void (*pl1c_sp7_tbl__712[])();
void pl1c_sp7();
void pl1c_sp7(PLW *wk) {
    pl1c_sp7_tbl__712[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp70);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp71);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp72);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp73);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp74);

extern void (*pl1c_sp8_tbl__745[])();
void pl1c_sp8();
void pl1c_sp8(PLW *wk) {
    pl1c_sp8_tbl__745[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp80);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp81);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp82);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp83);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp84);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp85);

extern void (*pl1c_sp9_tbl__805[])();
void pl1c_sp9();
void pl1c_sp9(PLW *wk) {
    pl1c_sp9_tbl__805[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp90);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp91);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp92);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp93);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp94);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp95);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp96);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp97);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp98);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp99);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_sp9a);

extern void (*pl1c_spa_tbl__913[])();
void pl1c_spa();
void pl1c_spa(PLW *wk) {
    pl1c_spa_tbl__913[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_spa0);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_spa1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_spa2);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_spa3);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage0);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage3);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage4);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage5);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_nage6);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage3);

INCLUDE_ASM("asm/nonmatchings/pl1c", pl1c_jnage4);
