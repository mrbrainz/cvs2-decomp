#include "common.h"
#include "plw.h"
extern void (*pl09_sp0_tbl__377[])();
void pl09_sp0();
void pl09_win0();
void pl09_nage00();
s32 efct09_set();
void pl09_init();
void em09_special();

void pl09_init(PLW *wk) {
    efct09_set();
}

extern void (*pl09_win_tbl__42[])();
void pl09_win();
void pl09_win(PLW *wk) {
    pl09_win_tbl__42[wk->step]();
}

void pl09_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_win1);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_win2);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_win3);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_win4);

extern void (*pl09_appear_tbl__78[2])();
void pl09_appear();
void pl09_appear(PLW *wk) {
    pl09_appear_tbl__78[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_appear0);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_appear1);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_atck);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_gc09_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_canon_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_raid_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_geno_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_gcanon_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_upper_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_knee_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_shot_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_gshot_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_provoke_ck_001E0190);

INCLUDE_ASM("asm/nonmatchings/pl09", em09_special_ck);

extern void (*pl09_sp_tbl__361[])();
void pl09_special();
void pl09_special(PLW *wk) {
    pl09_sp_tbl__361[(u16) wk->unk_200]();
}

void em09_special(PLW *wk) {
    pl09_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_jump_sub);

void pl09_sp0(PLW *wk) {
    pl09_sp0_tbl__377[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp01);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp02);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp03);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp04);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp05);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp1);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp10);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp11);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp12);

extern void (*pl09_sp3_tbl__464[])();
void pl09_sp3();
void pl09_sp3(PLW *wk) {
    pl09_sp3_tbl__464[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp30);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp31);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp32);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp33);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp34);

extern void (*pl09_sp4_tbl__513[2])();
void pl09_sp4();
void pl09_sp4(PLW *wk) {
    pl09_sp4_tbl__513[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp40);

extern void (*pl09_sp5_tbl__522[])();
void pl09_sp5();
void pl09_sp5(PLW *wk) {
    pl09_sp5_tbl__522[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp50);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp51);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp52);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp53);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp54);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp55);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp56);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp57);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp58);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp59);

extern void (*pl09_sp6_tbl__601[])();
void pl09_sp6();
void pl09_sp6(PLW *wk) {
    pl09_sp6_tbl__601[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp60);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp61);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp62);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp63);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp64);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp65);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp66);

extern void (*pl09_sp7_tbl__652[])();
void pl09_sp7();
void pl09_sp7(PLW *wk) {
    pl09_sp7_tbl__652[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp70);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp71);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp72);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp73);

extern void (*pl09_sp9_tbl__691[])();
void pl09_sp9();
void pl09_sp9(PLW *wk) {
    pl09_sp9_tbl__691[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp90);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp91);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp92);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp93);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp94);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp95);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage);

void pl09_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x28);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage01);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage10);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage11);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage12);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage13);
