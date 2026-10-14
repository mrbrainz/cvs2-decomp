#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct2d_ers();
void efct2d_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct2d_move[];
void efct2d_set();
void efct2d_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct2d_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_move);

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_int);

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_mov);

void efct2d_die(PLW *wk) {
    wk->unk_004 += 1;
    efct2d_ers(wk);
}

void efct2d_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_char_set);
