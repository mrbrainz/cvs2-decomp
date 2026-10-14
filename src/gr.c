#include "common.h"
#include "plw.h"
void gr_move0007();
void gr_move0004();
void cs_replay03();

INCLUDE_ASM("asm/nonmatchings/gr", ReplayModeMain);

INCLUDE_ASM("asm/nonmatchings/gr", cs_replay00_sub);

INCLUDE_ASM("asm/nonmatchings/gr", cs_replay00);

INCLUDE_ASM("asm/nonmatchings/gr", cs_replay01);

INCLUDE_ASM("asm/nonmatchings/gr", cs_replay02);

void cs_replay03(void) {

}

INCLUDE_ASM("asm/nonmatchings/gr", cs_replay04);

INCLUDE_ASM("asm/nonmatchings/gr", gr_load_func);

INCLUDE_ASM("asm/nonmatchings/gr", gr_vm_data_set);

INCLUDE_ASM("asm/nonmatchings/gr", vm_left_check);

INCLUDE_ASM("asm/nonmatchings/gr", left_check);

INCLUDE_ASM("asm/nonmatchings/gr", gr_data_sel);

INCLUDE_ASM("asm/nonmatchings/gr", gr_decision_sub);

INCLUDE_ASM("asm/nonmatchings/gr", yn_sub);

INCLUDE_ASM("asm/nonmatchings/gr", yn_disp);

INCLUDE_ASM("asm/nonmatchings/gr", replay_save_move);

INCLUDE_ASM("asm/nonmatchings/gr", replay_copy_move);

INCLUDE_ASM("asm/nonmatchings/gr", gr_save_func);

INCLUDE_ASM("asm/nonmatchings/gr", replay_work_move);

INCLUDE_ASM("asm/nonmatchings/gr", gr_dead_check);

INCLUDE_ASM("asm/nonmatchings/gr", gr_move0000);

INCLUDE_ASM("asm/nonmatchings/gr", gr_move0001);

INCLUDE_ASM("asm/nonmatchings/gr", gr_move0002);

INCLUDE_ASM("asm/nonmatchings/gr", gr_move0003);

INCLUDE_ASM("asm/nonmatchings/gr", gr_col_set3);

INCLUDE_ASM("asm/nonmatchings/gr", gr_col_set33);

INCLUDE_ASM("asm/nonmatchings/gr", gr_col_set33_init);

INCLUDE_ASM("asm/nonmatchings/gr", gr_col_set33_init2);

INCLUDE_ASM("asm/nonmatchings/gr", num_char_col_chk);

void gr_move0004(void) {

}

INCLUDE_ASM("asm/nonmatchings/gr", gr_move0005);

INCLUDE_ASM("asm/nonmatchings/gr", gr_move0006);

void gr_move0007(void) {

}

INCLUDE_ASM("asm/nonmatchings/gr", gr_move0008);

INCLUDE_ASM("asm/nonmatchings/gr", gr_face_rewrite);

INCLUDE_ASM("asm/nonmatchings/gr", gr_face_hide);

INCLUDE_ASM("asm/nonmatchings/gr", replay_set00);

INCLUDE_ASM("asm/nonmatchings/gr", replay_set01);

INCLUDE_ASM("asm/nonmatchings/gr", replay_set02);

INCLUDE_ASM("asm/nonmatchings/gr", gr_mes_disp);
