#include "common.h"
#include "plw.h"
void vs16_appear0();
void pl29_win0();
void pl29_sp6_key_ck();
extern void (*pl29_sp0_tbl__552[])();
void pl29_sp0();
s32 lk_sp_ck_0024C520();
s32 hp_sp_ck_0024C540();
#include "m2c.h"
void pl29_sit_p01();
void pl29_sit_k01();
void pl29_nml_p01();
s32 pl_atck_move();
void pl29_nml_k01();
s32 efct29_set();
void pl29_init();
void em29_special();

void pl29_init(PLW *wk) {
    wk->unk_3C2[7] = 0;
    efct29_set();
}

extern void (*pl29_win_tbl__42[])();
void pl29_win();
void pl29_win(PLW *wk) {
    pl29_win_tbl__42[wk->step]();
}

void pl29_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_win1);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_win2);

extern void (*win_move_tbl__72[])();
void pl29_win3();
void pl29_win3(PLW *wk) {
    win_move_tbl__72[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_win_type0);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_win_type1);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_win_type2);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_win_type3);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_appear);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_appear0);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_appear1);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_appear2);

void vs16_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x51);
}

INCLUDE_ASM("asm/nonmatchings/pl29", vs16_appear1);

INCLUDE_ASM("asm/nonmatchings/pl29", vs16_appear2);

INCLUDE_ASM("asm/nonmatchings/pl29", vs16_appear3);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_atck);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_nml_p00);

void pl29_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_nml_k00);

void pl29_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sit_p00);

void pl29_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sit_p02);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sit_k00);

void pl29_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_sp_rage_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_sp_shine_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_sp_rave_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_sp_rave_ck2);

s32 lk_sp_ck_0024C520(void *arg0) {
    return !(M2C_FIELD(arg0, u16 *, 0x4FE) & 0x10) ? 0 : 1;
}

s32 hp_sp_ck_0024C540(void *arg0) {
    return !(M2C_FIELD(arg0, u16 *, 0x4FE) & 0x400) ? 0 : 1;
}

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_rage_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_reppu_ck_0024C5F0);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_tackle_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_hard_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_sinku_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_crack_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_provoke_ck_0024C920);

INCLUDE_ASM("asm/nonmatchings/pl29", cmd_gc29_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", em29_special_ck);

void em29_special(PLW *wk) {
    pl29_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_special);

void pl29_sp0(PLW *wk) {
    pl29_sp0_tbl__552[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp00);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp01);

extern void (*pl29_sp1_tbl__570[])();
void pl29_sp1();
void pl29_sp1(PLW *wk) {
    pl29_sp1_tbl__570[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp10);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp11);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp12);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp13);

extern void (*pl29_sp2_tbl__607[])();
void pl29_sp2();
void pl29_sp2(PLW *wk) {
    pl29_sp2_tbl__607[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp20);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp21);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp22);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp23);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp24);

extern void (*pl29_sp3_tbl__669[])();
void pl29_sp3();
void pl29_sp3(PLW *wk) {
    pl29_sp3_tbl__669[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp30);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp31);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp32);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp33);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp34);

extern void (*pl29_sp4_tbl__772[])();
void pl29_sp4();
void pl29_sp4(PLW *wk) {
    pl29_sp4_tbl__772[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp40);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp41);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp42);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp43);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp44);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp45);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp46);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp4_key_ck);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp4_key_ck2);

extern void (*pl29_sp5_tbl__896[])();
void pl29_sp5();
void pl29_sp5(PLW *wk) {
    pl29_sp5_tbl__896[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp50);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp51);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp52);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp53);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp54);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_crack_set);

extern void (*pl29_sp6_tbl__939[])();
void pl29_sp6();
void pl29_sp6(PLW *wk) {
    pl29_sp6_tbl__939[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp60);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp61);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp62);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp63);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp64);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp65);

void pl29_sp6_key_ck(PLW *wk) {
    if (!(M2C_FIELD(wk, u16 *, 0x206) & 0x700)) {
        M2C_FIELD(wk, s16 *, 0x1C) = 0;
    }
}

extern void (*pl29_sp7_tbl__1009[])();
void pl29_sp7();
void pl29_sp7(PLW *wk) {
    pl29_sp7_tbl__1009[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp70);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp71);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp72);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp73);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp74);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp75);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp76);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp77);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp78);

extern void (*pl29_sp8_tbl__1092[])();
void pl29_sp8();
void pl29_sp8(PLW *wk) {
    pl29_sp8_tbl__1092[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp80);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp81);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp82);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp83);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp84);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp85);

extern void (*pl29_sp9_tbl__1145[])();
void pl29_sp9();
void pl29_sp9(PLW *wk) {
    pl29_sp9_tbl__1145[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp90);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_sp91);

extern void (*pl29_spa_tbl__1163[2])();
void pl29_spa();
void pl29_spa(PLW *wk) {
    pl29_spa_tbl__1163[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_spa0);

extern void (*pl29_spb_tbl__1176[])();
void pl29_spb();
void pl29_spb(PLW *wk) {
    pl29_spb_tbl__1176[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_spb0);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_spb1);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_spb2);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_spb3);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_nage);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_nage0);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_nage1);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_nage2);

INCLUDE_ASM("asm/nonmatchings/pl29", pl29_suki_move);
