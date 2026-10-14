#include "common.h"
#include "plw.h"
extern void (*pl15_sp_tbl__381[])();
void em15_special();
void pl15_win0();
void pl15_spb0();
void pl15_nage10();
void pl15_win3();
void pl15_init();

void pl15_init(PLW *wk) {

}

extern void (*pl15_win_tbl__42[])();
void pl15_win();
void pl15_win(PLW *wk) {
    pl15_win_tbl__42[wk->step]();
}

void pl15_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_win1);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_win2);

void pl15_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl15_appear_tbl__66[2])();
void pl15_appear();
void pl15_appear(PLW *wk) {
    pl15_appear_tbl__66[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_appear0);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_appear1);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_atck);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_gc15_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", em15_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_tenbu_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_hiten_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_houou_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_kuusa_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_hisyo_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_hangetu_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_hien_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_ryusei_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_haki_ck);

INCLUDE_ASM("asm/nonmatchings/pl15", cmd_provoke_ck_0020B570);

void em15_special(PLW *wk) {
    pl15_sp_tbl__381[(u16) wk->unk_200]();
}

extern void (*pl15_sp_tbl__386[])();
void pl15_special();
void pl15_special(PLW *wk) {
    pl15_sp_tbl__386[(u16) wk->unk_200]();
}

extern void (*pl15_sp0_tbl__391[])();
void pl15_sp0();
void pl15_sp0(PLW *wk) {
    pl15_sp0_tbl__391[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp00);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp01);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp02);

extern void (*pl15_sp0_tbl__445[])();
void pl15_sp0_em();
void pl15_sp0_em(PLW *wk) {
    pl15_sp0_tbl__445[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp00_em);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp01_em);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp02_em);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp03_em);

extern void (*pl15_sp1_tbl__501[])();
void pl15_sp1();
void pl15_sp1(PLW *wk) {
    pl15_sp1_tbl__501[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp10);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp11);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp12);

extern void (*pl15_sp2_tbl__526[])();
void pl15_sp2();
void pl15_sp2(PLW *wk) {
    pl15_sp2_tbl__526[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp20);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp21);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp2_sub);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp22);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp23);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp24);

extern void (*pl15_sp3_tbl__588[2])();
void pl15_sp3();
void pl15_sp3(PLW *wk) {
    pl15_sp3_tbl__588[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp30);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp31);

extern void (*pl15_sp4_tbl__626[])();
void pl15_sp4();
void pl15_sp4(PLW *wk) {
    pl15_sp4_tbl__626[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp40);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp41);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp42);

extern void (*pl15_sp5_tbl__655[2])();
void pl15_sp5();
void pl15_sp5(PLW *wk) {
    pl15_sp5_tbl__655[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp50);

extern void (*pl15_sp6_tbl__664[])();
void pl15_sp6();
void pl15_sp6(PLW *wk) {
    pl15_sp6_tbl__664[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp60);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp61);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp62);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp7);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp70);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp71);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp72);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp73);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp74);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp75);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp76);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp77);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp78);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp79);

extern void (*pl15_sp6_tbl__774[])();
void pl15_sp8();
void pl15_sp8(PLW *wk) {
    pl15_sp6_tbl__774[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp80);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp81);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp82);

INCLUDE_ASM("asm/nonmatchings/pl15", sp8_rate_sub);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp83);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp832);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp84);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp85);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_sp8_g);

extern void (*pl15_spa_tbl__853[])();
void pl15_spa();
void pl15_spa(PLW *wk) {
    pl15_spa_tbl__853[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spa0);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spa1);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spa2);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spa3);

extern void (*pl15_spb_tbl__890[])();
void pl15_spb();
void pl15_spb(PLW *wk) {
    pl15_spb_tbl__890[wk->step]();
}

void pl15_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[0] = 0;
    wk->unk_142 = 0;
    pl_char_set(wk, 2, 0x41);
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spb1);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spb2);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_to_ura);

extern void (*pl15_spc_tbl__915[])();
void pl15_spc();
void pl15_spc(PLW *wk) {
    pl15_spc_tbl__915[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spc0);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spc1);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spc2);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spc3);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spc4);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_spc5);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nage);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nage00);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nage01);

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nage02);

void pl15_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x19);
}

INCLUDE_ASM("asm/nonmatchings/pl15", pl15_nage11);
