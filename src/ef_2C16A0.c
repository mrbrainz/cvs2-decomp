#include "common.h"
#include "plw.h"

void ef_just_dif_public(s32, s32, s32, s32);
void ef_just_dif_set();
void ef_just_dif_set(s32 arg0, s32 arg1, s32 arg2) {
    ef_just_dif_public(arg0, arg1, arg2, 0);
    ef_just_dif_public(arg0, arg1, arg2, 1);
    ef_just_dif_public(arg0, arg1, arg2, 2);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C16A0", ef_just_dif_public);

INCLUDE_ASM("asm/nonmatchings/ef_2C16A0", ef_just_dif_move);
