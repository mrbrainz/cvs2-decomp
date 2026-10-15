#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct09_ers();
void efct09_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct09_move[];
s32 efct09_set();
s32 efct09_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct09_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_move);

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_int);

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_mov);

void efct09_die(PLW *wk) {
    wk->unk_004 += 1;
    efct09_ers(wk);
}

void efct09_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_char_set);
