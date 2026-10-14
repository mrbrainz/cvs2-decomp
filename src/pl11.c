#include "common.h"
#include "plw.h"
extern void (*pl11_sp0_tbl__509[])();
void pl11_sp0();
void vs10_appear0_001FEDF0();
void pl11_sp51();
void pl11_sp30();
void pl11_win3();
s32 efct11_set();
void pl11_init();
void em11_special();

void pl11_init(PLW *wk) {
    wk->unk_195[1] = 1;
    efct11_set();
}

extern void (*pl11_win_tbl__42[])();
void pl11_win();
void pl11_win(PLW *wk) {
    pl11_win_tbl__42[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_win0);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_win1);

extern void (*pl11_win2_tbl__57[])();
void pl11_win2();
void pl11_win2(PLW *wk) {
    pl11_win2_tbl__57[(u8) wk->unk_3C2[1]]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_win20);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_win21);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_win22);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_win23);

void pl11_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_appear);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_appear0);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_appear1);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_appear2);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_appear3);

void vs10_appear0_001FEDF0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl11", vs10_appear1_001FEE10);

INCLUDE_ASM("asm/nonmatchings/pl11", vs10_appear2);

INCLUDE_ASM("asm/nonmatchings/pl11", vs10_appear3);

INCLUDE_ASM("asm/nonmatchings/pl11", vs10_appear4);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear0);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear1);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear2);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear3);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear4);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear5);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear6);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear7);

INCLUDE_ASM("asm/nonmatchings/pl11", vs0a_appear8);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_atck);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_gc11_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_yaotome_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_yasakazuki_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_kuzukaze_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_kototuki_ck_001FFD10);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_oniyaki_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_yamibarai_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_aoihana_ck);

INCLUDE_ASM("asm/nonmatchings/pl11", cmd_provoke_ck_001FFFF0);

INCLUDE_ASM("asm/nonmatchings/pl11", em11_special_ck);

void em11_special(PLW *wk) {
    pl11_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_special);

void pl11_sp0(PLW *wk) {
    pl11_sp0_tbl__509[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp00);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp01);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp02);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp03);

extern void (*pl11_sp1_tbl__549[])();
void pl11_sp1();
void pl11_sp1(PLW *wk) {
    pl11_sp1_tbl__549[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp10);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp11);

extern void (*pl11_sp2_tbl__564[])();
void pl11_sp2();
void pl11_sp2(PLW *wk) {
    pl11_sp2_tbl__564[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp20);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp21);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp22);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp3);

void pl11_sp30(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, 0xA);
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp31);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp32);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp33);

extern void (*pl11_sp4_tbl__621[])();
void pl11_sp4();
void pl11_sp4(PLW *wk) {
    pl11_sp4_tbl__621[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp40);

extern void (*pl11_sp41_tbl__632[])();
void pl11_sp41();
void pl11_sp41(PLW *wk) {
    pl11_sp41_tbl__632[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp410);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp411);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp412);

extern void (*pl11_sp42_tbl__666[])();
void pl11_sp42();
void pl11_sp42(PLW *wk) {
    pl11_sp42_tbl__666[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp420);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp421);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp422);

extern void (*pl11_sp43_tbl__700[])();
void pl11_sp43();
void pl11_sp43(PLW *wk) {
    pl11_sp43_tbl__700[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp430);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp431);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp432);

INCLUDE_ASM("asm/nonmatchings/pl11", rekka11_rate_set);

INCLUDE_ASM("asm/nonmatchings/pl11", rekka11_rate_set2);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp5);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp50);

void pl11_sp51(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp52);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp54);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp56);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp57);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp6);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp60);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp61);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp62);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp63);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp64);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp65);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp66);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp67);

extern void (*pl11_sp7_tbl__918[])();
void pl11_sp7();
void pl11_sp7(PLW *wk) {
    pl11_sp7_tbl__918[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp70);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp71);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp72);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp73);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp74);

extern void (*pl11_sp8_tbl__965[])();
void pl11_sp8();
void pl11_sp8(PLW *wk) {
    pl11_sp8_tbl__965[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp80);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp81);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp82);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_sp83);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_nage);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_nage0);

INCLUDE_ASM("asm/nonmatchings/pl11", pl11_nage1);
