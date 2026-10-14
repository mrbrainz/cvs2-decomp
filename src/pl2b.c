#include "common.h"
#include "plw.h"
s32 efct2b_set();
void pl2b_init();
void em2b_special();

void pl2b_init(PLW *wk) {
    wk->unk_195[1] = 1;
    efct2b_set();
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win0);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win1);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win2);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win3);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win4);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear3);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear4);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear10);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear11);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear12);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_atck);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sit_k02);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_sp_senpu_ck_00253ED0);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_sp_hadou_ck_00253F60);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_syoryu_ck_00254000);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_hadou_ck_00254090);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_retu_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_nise_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_provoke_ck_00254260);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_gc2b_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", em2b_special_ck);

void em2b_special(PLW *wk) {
    pl2b_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_special);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp0);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp01);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp02);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp03);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp1);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp10);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp11);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp2);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp20);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp21);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp22);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp3);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp30);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp4);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp40);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp41);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp42);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp43);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp44);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp45);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp46);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp5);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp50);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp51);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp52);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp53);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp54);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp6);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp60);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp7);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp70);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp71);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp72);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp73);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nage);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nage0);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nage1);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nage2);
