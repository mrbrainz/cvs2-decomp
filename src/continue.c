#include "common.h"
#include "plw.h"
extern void (*cont_move_jp__150[])();
void cont_set_move();
#include "m2c.h"
void fade_screen();

s32 GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern void (*continue_main_jmp__38[])();
extern u8 draw_dm00[];
s32 ContinueMainMove();
s32 ContinueMainMove(void) {
    continue_main_jmp__38[Sys->unk_000[3]]();
    Work_move(5);
    return GameTransSet((void *)draw_dm00);
}

INCLUDE_ASM("asm/nonmatchings/continue", continue_init);

INCLUDE_ASM("asm/nonmatchings/continue", continue_load);

INCLUDE_ASM("asm/nonmatchings/continue", continue_move);

extern s16 cont_cnt;
void continue_exit();
void continue_exit(void) {
    cont_cnt -= 1;
    if (cont_cnt <= 0) {
        Sys->unk_000[2] = 5;
        Sys->unk_000[3] = 1;
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[0x2E] = 1;
        Sys->unk_03B[0xD7] = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/continue", continue_cont);

void cont_set_move(void *arg0) {
    cont_move_jp__150[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/continue", cont_player_id_return);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0000);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0001);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0002);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0003);

INCLUDE_ASM("asm/nonmatchings/continue", cont_num_move);

INCLUDE_ASM("asm/nonmatchings/continue", cont_fade_move);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0002_sub);

void fade_screen(void) {

}

INCLUDE_ASM("asm/nonmatchings/continue", continue_set00);

INCLUDE_ASM("asm/nonmatchings/continue", continue_set01);

INCLUDE_ASM("asm/nonmatchings/continue", continue_set02);

void continue_fade();
void continue_fade(void) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 1));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = fade_screen;
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x40421;
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0xC1400000;
        M2C_FIELD(temp_v0, s32 *, 0x60) = 0x3F000000;
        M2C_FIELD(temp_v0, s32 *, 0x64) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x68) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x6C) = 0;
    }
}
