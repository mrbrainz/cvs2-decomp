#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct2e_ers();
void efct2e_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct2e_move[];
void efct2e_set();
void efct2e_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct2e_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        temp_v0->unk_000 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_move);

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_int);

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_mov);

void efct2e_die(PLW *wk) {
    wk->unk_004 += 1;
    efct2e_ers(wk);
}

void efct2e_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_char_set);
