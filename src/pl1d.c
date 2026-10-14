#include "common.h"
#include "plw.h"
void pl1d_win0();
void pl1d_spb0();
extern void (*pl1d_sp0_tbl__397[])();
void pl1d_sp0();
void pl1d_sliding1();
s32 pl_suki_move();
void pl1d_sp_exit();
s32 efct1d_set();
void pl1d_init();
void em1d_special();

void pl1d_init(PLW *wk) {
    efct1d_set();
}

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_win);

void pl1d_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_win1);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_win2);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_win3);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_win4);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_appear);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_appear0);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_appear1);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_atck);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sliding0);

void pl1d_sliding1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sliding2);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sliding3);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", cmd_gc1d_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_wstrike_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_dance_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_tr_kick_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_rose_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_flash_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_trap_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_strike_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_mousyuu_ck);

INCLUDE_ASM("asm/nonmatchings/pl1d", com_sp_provoke_ck_00227FF0);

INCLUDE_ASM("asm/nonmatchings/pl1d", em1d_special_ck);

void em1d_special(PLW *wk) {
    pl1d_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_special);

void pl1d_sp0(PLW *wk) {
    pl1d_sp0_tbl__397[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp00);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp01);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp02);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp1);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp10);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp11);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp12);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp13);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp14);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp2);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp20);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp21);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp22);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp23);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp25);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp3);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp30);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp31);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp4);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp40);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp41);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp42);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp5);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp50);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp51);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp52);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp53);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp6);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp60);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp61);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp62);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp63);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp65);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp66);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp7);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp70);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp71);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp72);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp73);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp74);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp8);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp80);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp81);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp82);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp83);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp84);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp85);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp86);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp87);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp9);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp90);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp91);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp92);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp93);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp94);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_sp95);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_spa);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_spa0);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_spb);

void pl1d_spb0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x4E);
}

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_spb1);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_spb2);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_spb3);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_spb5);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_nage);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_nage0);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_nage1);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_nage2);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl1d", pl1d_jnage1);

void pl1d_sp_exit(PLW *wk) {
    pl_suki_move();
}
