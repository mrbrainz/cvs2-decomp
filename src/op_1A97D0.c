#include "common.h"
#include "plw.h"
extern void (*op_sound_move_jp__342[])();
void op_sound_move();
#include "m2c.h"
void op_sound_005();

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", sound_option_move);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_add);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_enable_sub);

void op_sound_move(void *arg0) {
    op_sound_move_jp__342[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_000);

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
