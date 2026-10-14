#include "common.h"
#include "plw.h"
extern void (*pl05_sp0_tbl__514[])();
void pl05_sp0();
void pl05_win0();
void pl05_init();
void em05_special();

void pl05_init(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_win);

void pl05_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_win1);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_win2);

INCLUDE_ASM("asm/nonmatchings/pl05", type0_win);

INCLUDE_ASM("asm/nonmatchings/pl05", type1_win);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_appear);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_app_int);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_app_mov);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_atck);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sit_k02);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl05", cmd_gc05_ck);

INCLUDE_ASM("asm/nonmatchings/pl05", com_ground);

INCLUDE_ASM("asm/nonmatchings/pl05", com_tenpest);

INCLUDE_ASM("asm/nonmatchings/pl05", com_volkeino);

INCLUDE_ASM("asm/nonmatchings/pl05", com_terepo);

INCLUDE_ASM("asm/nonmatchings/pl05", com_terepo_f);

INCLUDE_ASM("asm/nonmatchings/pl05", com_terepo0);

INCLUDE_ASM("asm/nonmatchings/pl05", com_terepo0_f);

INCLUDE_ASM("asm/nonmatchings/pl05", com_flame);

INCLUDE_ASM("asm/nonmatchings/pl05", com_blast);

INCLUDE_ASM("asm/nonmatchings/pl05", com_fire);

INCLUDE_ASM("asm/nonmatchings/pl05", com_provoke_001D2B40);

INCLUDE_ASM("asm/nonmatchings/pl05", em05_special_ck);

void em05_special(PLW *wk) {
    pl05_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_special);

void pl05_sp0(PLW *wk) {
    pl05_sp0_tbl__514[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp00);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp01);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp1);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp10);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp11);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp12);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp2);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp20);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp21);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp22);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp3);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp30);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp31);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp32);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp33);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp4);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp40);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp5);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp50);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp51);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp6);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp60);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp61);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp62);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp63);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp64);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp7);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp70);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp71);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp8);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp80);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp81);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp82);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp83);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp84);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp9);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp90);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp91);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp92);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp93);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_sp94);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spa);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spa0);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spa1);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spa2);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spa3);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spa4);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spd);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spd0);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_spd1);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_nage);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_P_nage0);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_P_nage1);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_P_nage2);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_K_nage0);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_K_nage1);

INCLUDE_ASM("asm/nonmatchings/pl05", pl05_K_nage2);
