#include "common.h"
#include "plw.h"
void ngp_check();
void demo_pal();
void demo_flush();
void demo_acc();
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

extern void (*demo_play_jmp__77[2])();
void demo_play();
void demo_play(void) {
    demo_play_jmp__77[Sys->unk_000[2]]();
}

INCLUDE_ASM("asm/nonmatchings/demo", demo_play00);

INCLUDE_ASM("asm/nonmatchings/demo", demo_play01);

INCLUDE_ASM("asm/nonmatchings/demo", demo_rank);

void demo_auto(void) {
    auto_load();
}

void ngp_check(void) {
    Sys->unk_000[1] = 7;
    Sys->unk_000[2] = 0;
}

void demo_flush(void) {
    Sys->unk_000[1] = 8;
    Sys->unk_000[2] = 0;
}

void demo_acc(void) {
    Sys->unk_000[1] = 9;
    Sys->unk_000[2] = 0;
}

extern void (*demo_adx_jmp__124[2])();
void demo_adx();
void demo_adx(void) {
    demo_adx_jmp__124[Sys->unk_000[2]]();
}

INCLUDE_ASM("asm/nonmatchings/demo", demo_adx00);

INCLUDE_ASM("asm/nonmatchings/demo", demo_adx01);

void demo_pal(void) {
    Sys->unk_000[1] = 6;
    Sys->unk_000[2] = 0;
}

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
