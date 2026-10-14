#include "common.h"
#include "plw.h"
extern void (*pl16_csp_tbl__672[])();
void pl0c_csp();
void sp53_miss();
void pl0c_win0();
void pl0c_spa0();
void pl0c_nage10();
void pl0c_appear10();
void pl0c_win3();
void pl0c_init();
void em0c_special();

void pl0c_init(PLW *wk) {

}

extern void (*pl0c_win_tbl__42[])();
void pl0c_win();
void pl0c_win(PLW *wk) {
    pl0c_win_tbl__42[wk->step]();
}

void pl0c_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_win1);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_win2);

void pl0c_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear0);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear1);

void pl0c_appear10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear11);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear12);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear13);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_atck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_gc0c_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_rsb_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_cns_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_cns2_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_sds_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_csp_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_fgc_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_asn_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_alw_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_prv_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", em0c_special_ck);

extern void (*pl0c_sp_tbl__371[])();
void pl0c_special();
void pl0c_special(PLW *wk) {
    pl0c_sp_tbl__371[(u16) wk->unk_200]();
}

void em0c_special(PLW *wk) {
    pl0c_special(wk);
}

extern void (*pl0c_sp0_tbl__380[])();
void pl0c_sp0();
void pl0c_sp0(PLW *wk) {
    pl0c_sp0_tbl__380[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp01);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", spike_bound_set);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp03);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp04);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp05);

extern void (*pl0c_sp1_tbl__444[])();
void pl0c_sp1();
void pl0c_sp1(PLW *wk) {
    pl0c_sp1_tbl__444[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp10);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp11);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp12);

extern void (*pl0c_sp2_tbl__476[])();
void pl0c_sp2();
void pl0c_sp2(PLW *wk) {
    pl0c_sp2_tbl__476[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp20);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp21);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp22);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp23);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp24);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp25);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp26);

extern void (*pl0c_sp3_tbl__545[])();
void pl0c_sp3();
void pl0c_sp3(PLW *wk) {
    pl0c_sp3_tbl__545[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp30);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp31);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp32);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", sp5_pos_ck);

void sp53_miss(PLW *wk) {
    wk->step = 7;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 0x1B);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", sp5_catch_pos_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp33);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt0);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt1);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt2);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt3);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt4);

void pl0c_csp(PLW *wk) {
    pl16_csp_tbl__672[wk->unk_3C2[5]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp0);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp1);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp2);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp3);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp4);

extern void (*pl16_les_tbl__719[])();
void pl0c_les();
void pl0c_les(PLW *wk) {
    pl16_les_tbl__719[wk->unk_3C2[5]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_les0);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_les1);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_les2);

extern void (*pl16_miss_tbl__746[2])();
void pl0c_miss();
void pl0c_miss(PLW *wk) {
    pl16_miss_tbl__746[wk->unk_3C2[5]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_mis0);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_mis1);

extern void (*pl16_str_tbl__765[])();
void pl0c_strike();
void pl0c_strike(PLW *wk) {
    pl16_str_tbl__765[wk->unk_3C2[5]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_str00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_str01);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_str02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_str03);

extern void (*pl0c_sp4_tbl__800[2])();
void pl0c_sp4();
void pl0c_sp4(PLW *wk) {
    pl0c_sp4_tbl__800[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp40);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp41);

extern void (*pl0c_sp5_tbl__816[])();
void pl0c_sp5();
void pl0c_sp5(PLW *wk) {
    pl0c_sp5_tbl__816[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp50);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp51);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp52);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp53);

extern void (*pl0c_sp6_tbl__851[])();
void pl0c_sp6();
void pl0c_sp6(PLW *wk) {
    pl0c_sp6_tbl__851[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp60);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp61);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp62);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp63);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp64);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp65);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp66);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp67);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp68);

extern void (*pl0c_sp7_tbl__938[])();
void pl0c_sp7();
void pl0c_sp7(PLW *wk) {
    pl0c_sp7_tbl__938[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp70);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp71);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp72);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp73);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp74);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp75);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp76);

extern void (*pl0c_spa_tbl__1011[])();
void pl0c_spa();
void pl0c_spa(PLW *wk) {
    pl0c_spa_tbl__1011[wk->step]();
}

void pl0c_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x66);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa1);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", gc_bound_set);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa2);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa3);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa4);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage01);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage03);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage04);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage05);

void pl0c_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x1E);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage11);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage12);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage13);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage01);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage03);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage10);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage11);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage12);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage13);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage14);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_suki_sit);
