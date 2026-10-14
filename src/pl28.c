#include "common.h"
#include "plw.h"
void pl28_sit_p01();
void pl28_sit_k01();
void pl28_nml_p01();
s32 pl_atck_move();
void pl28_nml_k01();
s32 efct28_set();
void pl28_init();
void em28_special();

void pl28_init(PLW *wk) {
    efct28_set();
}

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_win);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_win0);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_win1);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_win2);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_win3);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_win4);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_appear);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_appear0);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_appear1);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_appear2);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_appear3);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_atck);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nml_p00);

void pl28_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nml_k00);

void pl28_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sit_p00);

void pl28_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sit_p02);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sit_k00);

void pl28_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl28", cmd_sp_ate_ck);

INCLUDE_ASM("asm/nonmatchings/pl28", cmd_sp_singan_ck);

INCLUDE_ASM("asm/nonmatchings/pl28", cms_nml_ate_ck);

INCLUDE_ASM("asm/nonmatchings/pl28", cmd_vsa_ate_ck);

INCLUDE_ASM("asm/nonmatchings/pl28", cmd_yoroke_ck);

INCLUDE_ASM("asm/nonmatchings/pl28", cmd_provoke_ck_0024A500);

INCLUDE_ASM("asm/nonmatchings/pl28", cmd_gc28_ck);

INCLUDE_ASM("asm/nonmatchings/pl28", em28_special_ck);

void em28_special(PLW *wk) {
    pl28_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_special);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp0);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp00);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp01);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp1);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp10);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp11);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp2);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp20);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp21);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp22);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp23);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp3);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp30);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp31);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp32);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp4);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp40);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp41);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp42);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp43);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp5);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp50);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp51);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp52);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp53);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp54);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp55);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp56);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp6);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp60);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp7);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_sp70);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nage);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nage0);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nage1);

INCLUDE_ASM("asm/nonmatchings/pl28", pl28_nage2);
