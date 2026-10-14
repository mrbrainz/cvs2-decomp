#include "common.h"
#include "plw.h"
void demo_spr_work_move();
s32 AdDemoMain();
void demo_demo();
void demo_credit_disp();
s32 auto_load();
void demo_auto();
void battle_type_disp();

INCLUDE_ASM("asm/nonmatchings/demo", MainDemo);

INCLUDE_ASM("asm/nonmatchings/demo", demo_init);

void demo_demo(void) {
    AdDemoMain();
}

INCLUDE_ASM("asm/nonmatchings/demo", demo_play);

INCLUDE_ASM("asm/nonmatchings/demo", demo_play00);

INCLUDE_ASM("asm/nonmatchings/demo", demo_play01);

INCLUDE_ASM("asm/nonmatchings/demo", demo_rank);

void demo_auto(void) {
    auto_load();
}

INCLUDE_ASM("asm/nonmatchings/demo", ngp_check);

INCLUDE_ASM("asm/nonmatchings/demo", demo_flush);

INCLUDE_ASM("asm/nonmatchings/demo", demo_acc);

INCLUDE_ASM("asm/nonmatchings/demo", demo_adx);

INCLUDE_ASM("asm/nonmatchings/demo", demo_adx00);

INCLUDE_ASM("asm/nonmatchings/demo", demo_adx01);

INCLUDE_ASM("asm/nonmatchings/demo", demo_pal);

INCLUDE_ASM("asm/nonmatchings/demo", demo_wait);

INCLUDE_ASM("asm/nonmatchings/demo", demo_wait00);

INCLUDE_ASM("asm/nonmatchings/demo", demo_wait01);

INCLUDE_ASM("asm/nonmatchings/demo", demo_wait02);

INCLUDE_ASM("asm/nonmatchings/demo", demo_spr_work_pull);

void demo_spr_work_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/demo", copyright_disp);

void battle_type_disp(void) {

}

INCLUDE_ASM("asm/nonmatchings/demo", GameEntrance);

INCLUDE_ASM("asm/nonmatchings/demo", patch_version_disp);

void demo_credit_disp(void) {

}

INCLUDE_ASM("asm/nonmatchings/demo", demo_insert_disp);

INCLUDE_ASM("asm/nonmatchings/demo", play_demo_work_set);
