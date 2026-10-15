#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct0b_die();
s32 Push_work();
void efct0b_ers();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct0b_move[];
s32 efct0b_set();
s32 efct0b_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct0b_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 1;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_move);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_int);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_mov);

void efct0b_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void efct0b_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_char_set);

extern u8 efct0b_move2[];
void efct0b_set2();
void efct0b_set2(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct0b_move2;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 1;
        temp_v0->unk_000 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_move2);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_int2);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_mov2);
