#include "common.h"
#include "plw.h"
void pl14_win3();
s32 efct14_set();
void pl14_init();
void em14_special();

void pl14_init(PLW *wk) {
    efct14_set();
}

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_win);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_win0);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_win1);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_win2);

void pl14_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_appear);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_appear0);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_appear1);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_appear020);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_appear021);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_appear220);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_appear221);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_atck);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sit_k02);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_gc14_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_kacyou_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_ryuuen_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_jmusasa_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_musasa_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_shinobi_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_kagerou_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_mizudori_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_spshinobi_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_benisuzaku_ck);

INCLUDE_ASM("asm/nonmatchings/pl14", cmd_provoke_ck_002089E0);

INCLUDE_ASM("asm/nonmatchings/pl14", em14_special_ck);

void em14_special(PLW *wk) {
    pl14_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_special);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp0);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp00);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp01);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp1);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp10);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp2);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp20);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp21);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp3);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp30);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp31);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp32);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp33);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp4);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp40);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp41);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp42);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp5);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp50);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp51);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp52);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp53);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp54);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp6);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp60);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp61);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp62);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp63);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp7);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp70);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp71);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp8);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp80);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp81);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp82);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp84);

INCLUDE_ASM("asm/nonmatchings/pl14", kabe_jmp_set_R_00209CB0);

INCLUDE_ASM("asm/nonmatchings/pl14", kabe_jmp_set_L_00209CD0);

INCLUDE_ASM("asm/nonmatchings/pl14", kabe_jmp_set_00209CF0);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp9);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp90);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp91);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp92);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp93);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_sp94);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_spa);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_spa0);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_spa1);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_nage);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_nage0);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_nage1);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_nage2);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl14", pl14_jnage3);
