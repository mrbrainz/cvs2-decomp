#include "common.h"
#include "plw.h"
extern void (*app_move_tbl__100[])();
void pl02_app_mov();
void pl02_win0();
void pl02_sp60();
void pl02_win3();
s32 pl_suki_move();
void pl02_sit_k03();
s32 efct02_set();
void pl02_init();
void em02_special();

void pl02_init(PLW *wk) {
    efct02_set();
}

extern void (*pl02_win_tbl__42[])();
void pl02_win();
void pl02_win(PLW *wk) {
    pl02_win_tbl__42[wk->step]();
}

void pl02_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_win1);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_win2);

void pl02_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl02_appear_tbl__69[2])();
void pl02_appear();
void pl02_appear(PLW *wk) {
    pl02_appear_tbl__69[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_app_int);

void pl02_app_mov(PLW *wk) {
    app_move_tbl__100[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", type00_app);

INCLUDE_ASM("asm/nonmatchings/pl02", type01_app);

extern void (*type02_app_tbl__143[])();
void type02_app();
void type02_app(PLW *wk) {
    type02_app_tbl__143[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", ty02_app00);

INCLUDE_ASM("asm/nonmatchings/pl02", ty02_app01);

INCLUDE_ASM("asm/nonmatchings/pl02", ty02_app02);

INCLUDE_ASM("asm/nonmatchings/pl02", ty02_app03);

INCLUDE_ASM("asm/nonmatchings/pl02", ty02_app04);

INCLUDE_ASM("asm/nonmatchings/pl02", ty02_app05);

INCLUDE_ASM("asm/nonmatchings/pl02", type03_app);

INCLUDE_ASM("asm/nonmatchings/pl02", type04_app);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_atck);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nml_k04);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nml_k05);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sit_k02);

void pl02_sit_k03(PLW *wk) {
    wk->unk_1B7 = 0;
    pl_suki_move();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_jatck02);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl02", cmd_gc02_ck);

INCLUDE_ASM("asm/nonmatchings/pl02", com_houyoku);

INCLUDE_ASM("asm/nonmatchings/pl02", com_kikous);

INCLUDE_ASM("asm/nonmatchings/pl02", com_spin_k);

INCLUDE_ASM("asm/nonmatchings/pl02", com_kikou);

INCLUDE_ASM("asm/nonmatchings/pl02", com_hyaku);

INCLUDE_ASM("asm/nonmatchings/pl02", com_provoke);

INCLUDE_ASM("asm/nonmatchings/pl02", em02_special_ck);

void em02_special(PLW *wk) {
    pl02_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_special);

extern void (*pl02_sp0_tbl__565[])();
void pl02_sp0();
void pl02_sp0(PLW *wk) {
    pl02_sp0_tbl__565[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp00);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp01);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp02);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp03);

extern void (*pl02_sp1_tbl__597[2])();
void pl02_sp1();
void pl02_sp1(PLW *wk) {
    pl02_sp1_tbl__597[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp10);

extern void (*pl02_sp2_tbl__606[])();
void pl02_sp2();
void pl02_sp2(PLW *wk) {
    pl02_sp2_tbl__606[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp20);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp21);

extern void (*pl02_sp3_tbl__621[])();
void pl02_sp3();
void pl02_sp3(PLW *wk) {
    pl02_sp3_tbl__621[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp30);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp31);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp32);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp33);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp34);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp35);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp36);

extern void (*pl02_sp4_tbl__671[])();
void pl02_sp4();
void pl02_sp4(PLW *wk) {
    pl02_sp4_tbl__671[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp40);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp41);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp42);

extern void (*pl02_sp5_tbl__736[])();
void pl02_sp5();
void pl02_sp5(PLW *wk) {
    pl02_sp5_tbl__736[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp50);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp51);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp52);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp53);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp54);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_sp55);

extern void (*pl02_sp6_tbl__781[2])();
void pl02_sp6();
void pl02_sp6(PLW *wk) {
    pl02_sp6_tbl__781[wk->step]();
}

void pl02_sp60(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x25);
}

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nage);

INCLUDE_ASM("asm/nonmatchings/pl02", pl02_nage_int);

extern void (*pl02_nage_mov_tbl__811[])();
void pl02_nage_mov();
void pl02_nage_mov(PLW *wk) {
    pl02_nage_mov_tbl__811[wk->unk_01C[4]]();
}

extern void (*nage_koshu_tbl__816[2])();
void nage_koshu();
void nage_koshu(PLW *wk) {
    nage_koshu_tbl__816[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", koshu_mv00);

extern void (*nage_ryusei_tbl__835[2])();
void nage_ryusei();
void nage_ryusei(PLW *wk) {
    nage_ryusei_tbl__835[(u8) wk->unk_3C2[0]]();
}

INCLUDE_ASM("asm/nonmatchings/pl02", ryusei_mv00);

INCLUDE_ASM("asm/nonmatchings/pl02", ryusei_mv01);

INCLUDE_ASM("asm/nonmatchings/pl02", nage_gyaku);

INCLUDE_ASM("asm/nonmatchings/pl02", gyaku_mv00);
