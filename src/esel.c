#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void esel_work_mov00();
extern void (*esel_work_jmp__1531[])();
void esel_work_move();
#include "m2c.h"
s32 Push_work();
void esel_work_die();

INCLUDE_ASM("asm/nonmatchings/esel", flCreateTextureFromTIM2_2);

INCLUDE_ASM("asm/nonmatchings/esel", flCreateTextureFromBMP_2);

INCLUDE_ASM("asm/nonmatchings/esel", flCreateTextureFromPIC_2);

INCLUDE_ASM("asm/nonmatchings/esel", EasySelectMainMove);

extern u8 SelectWork[];
extern void (*easy_sel_main_jmp__66[])();
void esel_sub_main();
void esel_sub_main(void) {
    easy_sel_main_jmp__66[SelectWork[0]]();
}

INCLUDE_ASM("asm/nonmatchings/esel", esel_init);

INCLUDE_ASM("asm/nonmatchings/esel", esel_wait);

INCLUDE_ASM("asm/nonmatchings/esel", esel_main);

INCLUDE_ASM("asm/nonmatchings/esel", esel_exit);

INCLUDE_ASM("asm/nonmatchings/esel", esel_ewait);

INCLUDE_ASM("asm/nonmatchings/esel", esel_init_sub);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sanka_ini);

INCLUDE_ASM("asm/nonmatchings/esel", esel_crsini_set);

INCLUDE_ASM("asm/nonmatchings/esel", esel_crs_seek);

INCLUDE_ASM("asm/nonmatchings/esel", esel_crsini_sub);

INCLUDE_ASM("asm/nonmatchings/esel", esel_pl_main);

INCLUDE_ASM("asm/nonmatchings/esel", esel_gr);

INCLUDE_ASM("asm/nonmatchings/esel", esel_char);

INCLUDE_ASM("asm/nonmatchings/esel", esel_ratio);

INCLUDE_ASM("asm/nonmatchings/esel", esel_tr_ratio);

INCLUDE_ASM("asm/nonmatchings/esel", esel_stg);

INCLUDE_ASM("asm/nonmatchings/esel", esel_netstg);

INCLUDE_ASM("asm/nonmatchings/esel", esel_handi);

INCLUDE_ASM("asm/nonmatchings/esel", esel_cng);

INCLUDE_ASM("asm/nonmatchings/esel", esel_end);

INCLUDE_ASM("asm/nonmatchings/esel", esel_char_exit_ck);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_crs);

INCLUDE_ASM("asm/nonmatchings/esel", setbit_sel_ok_player);

INCLUDE_ASM("asm/nonmatchings/esel", esel_char_rnd);

INCLUDE_ASM("asm/nonmatchings/esel", esel_rnd_same_char_ck);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_col);

INCLUDE_ASM("asm/nonmatchings/esel", esel_color_set);

INCLUDE_ASM("asm/nonmatchings/esel", esel_same_char_ck);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_gv);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_gv_sub0);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_gv_inick);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_ratio);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_handi);

INCLUDE_ASM("asm/nonmatchings/esel", esel_sel_stg);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_set);

void esel_work_die(void) {
    Push_work();
}

void esel_work_move(void *arg0) {
    esel_work_jmp__1531[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void esel_work_mov00(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
}

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov01);

extern void (*esel_work_mov02_jmp__1558[2])();
void esel_work_mov02();
void esel_work_mov02(void *arg0) {
    esel_work_mov02_jmp__1558[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov02_00);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov02_01);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov03);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov04);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov05);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov05_sub0);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov06);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov06_00);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov06_01);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov07);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov08);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov09);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov09_00);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov09_01);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov09_02);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0a);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0b);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0c);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0d);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0e);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0f);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0f_00);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0f_01);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov0f_02);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov10);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov11);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov12);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov13);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov13_00);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov13_01);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov13_02);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov14);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov14_00);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov14_01);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov15);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov16);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov17);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov17_posset);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov18);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov19);

INCLUDE_ASM("asm/nonmatchings/esel", esel_work_mov19_00);

INCLUDE_ASM("asm/nonmatchings/esel", esel_cur_blink_ini);

INCLUDE_ASM("asm/nonmatchings/esel", esel_cur_blink_mov);

INCLUDE_ASM("asm/nonmatchings/esel", esel_com_blink00_ini);

INCLUDE_ASM("asm/nonmatchings/esel", esel_com_blink00_mov);

M2C_UNK CpSnd_cm_sd_Req(M2C_UNK, s32);
void cs_snd_chrcur();
void cs_snd_chrcur(s32 arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 + 1;
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x95, temp_a1);
        return;
    }
    CpSnd_cm_sd_Req(0x90, temp_a1);
}
