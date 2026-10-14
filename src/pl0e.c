#include "common.h"
#include "plw.h"
extern void (*pl0e_appear_tbl__92[])();
void pl0e_appear();
void pl0e_win0();
void pl0e_sp040();
void pl0e_nage10();
void pl0e_nage00();
void pl0e_appear1();
s32 cmd_thoron_ck();
s32 cmd_shell_ck();
void rate0e_run4();
void pl0e_win_char_move();
void em0e_special();

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_init);

extern void (*pl0e_win_tbl__47[])();
void pl0e_win();
void pl0e_win(PLW *wk) {
    pl0e_win_tbl__47[wk->step]();
}

void pl0e_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_win1);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_win2);

void pl0e_win_char_move(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_win3);

void pl0e_appear(PLW *wk) {
    pl0e_appear_tbl__92[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_appear0);

void pl0e_appear1(PLW *wk) {
    wk->step += 1;
    wk->unk_002[0] = 1;
    pl0e_appear2(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_appear2);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_atck);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jatck02);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jatck03);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_gc0e_ck);

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_esfist_ck);

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_esblade_ck);

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_vector_ck);

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_val_ck);

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_blade_ck);

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_fist_ck);

s32 cmd_thoron_ck(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_dark_ck);

s32 cmd_shell_ck(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/pl0e", cmd_provoke_ck_001F35D0);

INCLUDE_ASM("asm/nonmatchings/pl0e", em0e_special_ck);

extern void (*pl0e_sp_tbl__483[])();
void pl0e_special();
void pl0e_special(PLW *wk) {
    pl0e_sp_tbl__483[(u16) wk->unk_200]();
}

void em0e_special(PLW *wk) {
    pl0e_special(wk);
}

extern void (*pl0e_sp0_tbl__498[])();
void pl0e_sp00();
void pl0e_sp00(PLW *wk) {
    pl0e_sp0_tbl__498[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp000);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp001);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp002);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp003);

extern void (*pl0e_sp09_tbl__527[])();
void pl0e_sp09();
void pl0e_sp09(PLW *wk) {
    pl0e_sp09_tbl__527[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp090);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp091);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp092);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp093);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp094);

extern void (*pl0e_sp0_tbl__573[])();
void pl0e_sp01();
void pl0e_sp01(PLW *wk) {
    pl0e_sp0_tbl__573[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp010);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp011);

extern void (*pl0e_sp020_tbl__590[])();
void pl0e_sp02();
void pl0e_sp02(PLW *wk) {
    pl0e_sp020_tbl__590[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp020);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp021);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp022);

extern void (*pl0e_sp03_tbl__624[])();
void pl0e_sp03();
void pl0e_sp03(PLW *wk) {
    pl0e_sp03_tbl__624[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp030);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp031);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp032);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp033);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp034);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp035);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp04);

void pl0e_sp040(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    pl_char_set(wk, 0, 0x36);
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp041);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp042);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp04c);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp043);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp044);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp045);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp046);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp047);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp048);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp049);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp04a);

extern void (*pl0e_sp050_tbl__777[])();
void pl0e_sp05();
void pl0e_sp05(PLW *wk) {
    pl0e_sp050_tbl__777[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp050);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp051);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp052);

extern void (*pl0e_sp060_tbl__816[])();
void pl0e_sp06();
void pl0e_sp06(PLW *wk) {
    pl0e_sp060_tbl__816[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp060);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp061);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp06105);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp062);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp063);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp064);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp065);

extern void (*pl0e_sp070_tbl__897[])();
void pl0e_sp07();
void pl0e_sp07(PLW *wk) {
    pl0e_sp070_tbl__897[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp070);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp07005);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp07006);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp071);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp072);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp073);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp074);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp075);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp076);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp077);

extern void (*pl0e_sp0a0_tbl__1005[])();
void pl0e_sp0a();
void pl0e_sp0a(PLW *wk) {
    pl0e_sp0a0_tbl__1005[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0a0);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0a1);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0a2);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0a3);

extern void (*pl0e_sp0c0_tbl__1033[])();
void pl0e_sp0c();
void pl0e_sp0c(PLW *wk) {
    pl0e_sp0c0_tbl__1033[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0c5);

extern void (*pl0e_sp03_tbl__1056[])();
void pl0e_sp0d();
void pl0e_sp0d(PLW *wk) {
    pl0e_sp03_tbl__1056[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0d0);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0d1);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0d2);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0d3);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0d4);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0d5);

extern void (*pl0e_sp0e_tbl__1107[])();
void pl0e_sp0e();
void pl0e_sp0e(PLW *wk) {
    pl0e_sp0e_tbl__1107[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0e0);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0e1);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0e2);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0e3);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0e4);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_sp0e5);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_land_sub);

extern void (*rate_run_tbl__1171[])();
void rate0e_run();
void rate0e_run(PLW *wk) {
    rate_run_tbl__1171[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_run0);

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_run1);

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_run2);

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_run3);

void rate0e_run4(PLW *wk) {
    rate0e_run3(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_run5);

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_plus_fall_set);

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_fall_set);

INCLUDE_ASM("asm/nonmatchings/pl0e", rate0e_land_set);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nage);

void pl0e_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nage01);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nage02);

void pl0e_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 1);
}

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nage11);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nage12);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nage13);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_nage14);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jnage4);

INCLUDE_ASM("asm/nonmatchings/pl0e", pl0e_jnage5);
