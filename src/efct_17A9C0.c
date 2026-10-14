#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct_ers_0017AC80();
void efct_die_0017AC70();
void efct16_set();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct_move_0017AAB0[];
s32 efct02_set();
s32 efct02_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_0017AAB0;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    return (s32) temp_v0;
}

s32 efct06_set();
s32 efct06_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_0017AAB0;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    return (s32) temp_v0;
}

void efct16_set(PLW *wk) {
    efct06_set(wk);
}

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_move_0017AAB0);

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_int_0017AB60);

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_mov_0017AC00);

void efct_die_0017AC70(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0017AC80(wk);
}

void efct_ers_0017AC80(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_char_set_0017AC90);
