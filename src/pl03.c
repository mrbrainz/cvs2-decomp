#include "common.h"
#include "plw.h"
void pl03_win3();
void pl03_sp34();
s32 efct03_set();
void pl03_init();
void em03_special();

void pl03_init(PLW *wk) {
    efct03_set();
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_win);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_win0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_win1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_win2);

void pl03_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear190);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear191);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_atck);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k05);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k06);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", em03_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", cmd_gc03_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_sss_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_cfb_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_sp_sonic_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_ssk_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_snc_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_prv_ck);

void em03_special(PLW *wk) {
    pl03_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_special);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp01);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp02);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp03);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp10);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp11);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp20);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp21);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp22);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp23);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp24);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp25);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp26);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp27);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp28);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp29);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp2_rate);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp3);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp30);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp31);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp32);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp33);

void pl03_sp34(PLW *wk) {
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp4);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp40);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp5);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp50);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp51);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp52);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp53);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp54);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp6);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp60);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage3);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage4);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage5);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnagek1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnagek2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnagek3);
