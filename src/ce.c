#include "common.h"
#include "plw.h"
extern void (*ce_work_mov08_01_jmp__808[])();
void ce_work_mov08_01();
#include "m2c.h"
void omake_set00ini();
extern s8 color_edit_work[];
void omake_setxxini();
void omake_sub_messxx();
s32 nfInit(s32);
void mes_window_ini();
void ce_work_mov00();

INCLUDE_ASM("asm/nonmatchings/ce", ColorEditModeMain);

INCLUDE_ASM("asm/nonmatchings/ce", color_edit_mode_main);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_00_sub);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_00);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_01);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_02);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_03);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_04);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_05);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_06);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_07);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_xx);

INCLUDE_ASM("asm/nonmatchings/ce", ce_menu);

INCLUDE_ASM("asm/nonmatchings/ce", ce_name);

INCLUDE_ASM("asm/nonmatchings/ce", ce_name_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_name_01);

INCLUDE_ASM("asm/nonmatchings/ce", ce_name_02);

INCLUDE_ASM("asm/nonmatchings/ce", ce_pcng);

INCLUDE_ASM("asm/nonmatchings/ce", ce_pcng_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_pcng_01);

INCLUDE_ASM("asm/nonmatchings/ce", ce_dcol);

INCLUDE_ASM("asm/nonmatchings/ce", ce_reset_work);

INCLUDE_ASM("asm/nonmatchings/ce", ce_save);

INCLUDE_ASM("asm/nonmatchings/ce", ce_load);

INCLUDE_ASM("asm/nonmatchings/ce", ce_ccng);

INCLUDE_ASM("asm/nonmatchings/ce", ce_exit);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_init);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_save);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_editinit);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_kage);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_defcol);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_makage);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_backup);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_plt_undo);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_set);

extern void (*cedit_work_jmp__611[])();
void ce_work_move();
void ce_work_move(void *arg0) {
    cedit_work_jmp__611[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void ce_work_mov00(void) {

}

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov01);

extern void (*ce_work_mov02_jmp__633[2])();
void ce_work_mov02();
void ce_work_mov02(void *arg0) {
    ce_work_mov02_jmp__633[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov02_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov02_01);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov03);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov03_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov03_01);

extern void (*ce_work_mov04_jmp__712[2])();
void ce_work_mov04();
void ce_work_mov04(void *arg0) {
    ce_work_mov04_jmp__712[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov04_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov04_01);

extern void (*ce_work_mov05_jmp__733[2])();
void ce_work_mov05();
void ce_work_mov05(void *arg0) {
    ce_work_mov05_jmp__733[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov05_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov05_01);

extern void (*ce_work_mov06_jmp__755[2])();
void ce_work_mov06();
void ce_work_mov06(void *arg0) {
    ce_work_mov06_jmp__755[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov06_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov06_01);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov07);

extern void (*ce_work_mov08_jmp__796[2])();
void ce_work_mov08();
void ce_work_mov08(void *arg0) {
    ce_work_mov08_jmp__796[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov08_00);

void ce_work_mov08_01(void *arg0) {
    ce_work_mov08_01_jmp__808[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov08_01_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov08_01_01);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov08_01_02);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov09);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov09_00);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov09_01);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov0a);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov0b);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov0c);

INCLUDE_ASM("asm/nonmatchings/ce", ce_work_mov0d);

INCLUDE_ASM("asm/nonmatchings/ce", edit_player);

INCLUDE_ASM("asm/nonmatchings/ce", edit_sp_set_00);

INCLUDE_ASM("asm/nonmatchings/ce", edit_sp_set_01);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_init_name);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_loadinit_name);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_save_name);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_def_name);

INCLUDE_ASM("asm/nonmatchings/ce", cs_c_edit_draw_name);

INCLUDE_ASM("asm/nonmatchings/ce", set_col_flag);

INCLUDE_ASM("asm/nonmatchings/ce", ck_col_flag);

INCLUDE_ASM("asm/nonmatchings/ce", mes_window);

INCLUDE_ASM("asm/nonmatchings/ce", mes_yesno_put);

INCLUDE_ASM("asm/nonmatchings/ce", mes_window_sub);

void mes_window_ini(void) {
    nfInit(0);
}

INCLUDE_ASM("asm/nonmatchings/ce", omake_init);

INCLUDE_ASM("asm/nonmatchings/ce", omake_select);

INCLUDE_ASM("asm/nonmatchings/ce", omake_exit_set);

INCLUDE_ASM("asm/nonmatchings/ce", omake_menu_ini);

void omake_set00ini(void) {
    color_edit_work[15] = (s8) color_edit_work[13];
}

INCLUDE_ASM("asm/nonmatchings/ce", omake_set05ini);

void omake_setxxini(void) {
    color_edit_work[15] = 0;
}

INCLUDE_ASM("asm/nonmatchings/ce", omake_set);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set00);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set01);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set02);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set03);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set04);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set05);

INCLUDE_ASM("asm/nonmatchings/ce", omake_setxx);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set07);

INCLUDE_ASM("asm/nonmatchings/ce", omake_set04_sub);

INCLUDE_ASM("asm/nonmatchings/ce", omakeram_set);

INCLUDE_ASM("asm/nonmatchings/ce", omake_window);

INCLUDE_ASM("asm/nonmatchings/ce", omake_sub_mess);

INCLUDE_ASM("asm/nonmatchings/ce", omake_sub_mess00);

INCLUDE_ASM("asm/nonmatchings/ce", omake_sub_mess02);

INCLUDE_ASM("asm/nonmatchings/ce", omake_sub_mess04);

INCLUDE_ASM("asm/nonmatchings/ce", omake_sub_mess05);

void omake_sub_messxx(void) {

}
