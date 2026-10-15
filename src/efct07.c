#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct07_ers();
void efct07_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct07_move[];
s32 efct07_set();
s32 efct07_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct07_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
        temp_v0->unk_021 = (s8) M2C_FIELD(arg0, s8 *, 0x548);
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_move);

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_int);

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_mov);

void efct07_die(PLW *wk) {
    wk->unk_004 += 1;
    efct07_ers(wk);
}

void efct07_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_char_set);
