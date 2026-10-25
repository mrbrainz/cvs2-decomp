#include "common.h"
#include "plw.h"
extern void (*op_sound_move_jp__342[])();
void op_sound_move();
#include "m2c.h"
void op_sound_005();

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", sound_option_move);

void op_sound_add(s8 arg0);
void op_sound_add(s8 arg0) {
    M2C_FIELD(Sys, s16 *, 0xA) += arg0;
    M2C_FIELD(Sys, s16 *, 0xA) = (s16) ((s32) (M2C_FIELD(Sys, s16 *, 0xA) + 0x23) % 35);
}

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_enable_sub);

void op_sound_move(void *arg0) {
    op_sound_move_jp__342[M2C_FIELD(arg0, s8 *, 0x23)]();
}

void op_dead_check(s32);
void op_sound_000();
void op_sound_000(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_001);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_002);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_003);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_004_sub);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_004);

void op_sound_005(void) {

}

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_006);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_set00);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", sound_window_set);
