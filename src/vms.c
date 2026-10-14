#include "common.h"
#include "plw.h"
extern s32 current_drive;
extern s32 edit_grv_type;
extern s32 edit_pl_type;
extern s32 vms_busy_control;
extern s32 vms_busy_flag;
extern s32 vms_routine;
void Vms_init();
void bupCheckNetfile();
void bupCheckFreeReplay2();
void bupCheckFreeNetfile2();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK vms_file_exist_ck(M2C_UNK);
void bupCheckDatafile();

INCLUDE_ASM("asm/nonmatchings/vms", bupGetTimestamp2);

void bupCheckDatafile(void) {
    vms_file_exist_ck(0);
}

INCLUDE_ASM("asm/nonmatchings/vms", bupCheckDatafile2);

void bupCheckNetfile(void) {
    vms_file_exist_ck(1);
}

INCLUDE_ASM("asm/nonmatchings/vms", bupCheckNetfile2);

INCLUDE_ASM("asm/nonmatchings/vms", bupCheckFreeData);

INCLUDE_ASM("asm/nonmatchings/vms", bupCheckFreeData2);

void bupCheckFreeNetfile2(void *a0) {
    Vms_check_block2(a0, (void *)1);
}

void bupCheckFreeReplay2(void *a0) {
    Vms_check_block2(a0, (void *)0xC);
}

INCLUDE_ASM("asm/nonmatchings/vms", bupSaveData);

INCLUDE_ASM("asm/nonmatchings/vms", bupSaveNetfile);

INCLUDE_ASM("asm/nonmatchings/vms", bupSaveReplay);

INCLUDE_ASM("asm/nonmatchings/vms", bupSaveEditColor);

INCLUDE_ASM("asm/nonmatchings/vms", bupSaveEditGroove);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadData);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadNetfile);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadReplay);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadReplayInfo);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadEditColor);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadEditColorBuff);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadEditGroove);

INCLUDE_ASM("asm/nonmatchings/vms", bupLoadEditGrooveBuff);

void Vms_init(void) {
    vms_busy_flag = 0;
    vms_busy_control = 0;
    vms_routine = 0;
    edit_pl_type = 0;
    edit_grv_type = 0;
    current_drive = -1;
}

INCLUDE_ASM("asm/nonmatchings/vms", Vms_check_unit);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_drive_check_unit);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_drive_check_unit2);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_exist_check);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_check_block);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_check_block2);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_format);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_save_data);

INCLUDE_ASM("asm/nonmatchings/vms", Vms_load_data);

INCLUDE_ASM("asm/nonmatchings/vms", vms_file_exist_ck);

INCLUDE_ASM("asm/nonmatchings/vms", vms_file_exist_ck2);

INCLUDE_ASM("asm/nonmatchings/vms", anal_vms_image);

INCLUDE_ASM("asm/nonmatchings/vms", make_savedata);

INCLUDE_ASM("asm/nonmatchings/vms", check_sum);

INCLUDE_ASM("asm/nonmatchings/vms", check_sum2);

INCLUDE_ASM("asm/nonmatchings/vms", scramble_set);

INCLUDE_ASM("asm/nonmatchings/vms", scramble_reset);

INCLUDE_ASM("asm/nonmatchings/vms", icon_load_req);

INCLUDE_ASM("asm/nonmatchings/vms", icon_title_set);

INCLUDE_ASM("asm/nonmatchings/vms", dir_name_set);

INCLUDE_ASM("asm/nonmatchings/vms", file_name_set);

INCLUDE_ASM("asm/nonmatchings/vms", icon_name_set);

INCLUDE_ASM("asm/nonmatchings/vms", check_out_ck);
