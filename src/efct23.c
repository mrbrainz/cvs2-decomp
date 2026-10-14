#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct23_ers();
void efct23_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct23_move[];
s32 efct23_set();
s32 efct23_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct23_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_move);

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_int);

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_mov);

void efct23_die(PLW *wk) {
    wk->unk_004 += 1;
    efct23_ers(wk);
}

void efct23_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_char_set);
