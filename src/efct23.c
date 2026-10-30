#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct23_ers();
void efct23_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct23_move[];
s32 efct23_set();
s32 efct23_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->unk_000 = 1;
        temp_v0->move = (void (*)(PLW *))efct23_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_move);

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_int);

void efct23_mov(PLW *wk);
void efct23_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->unk_001 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    efct23_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct23_die(PLW *wk) {
    wk->unk_004 += 1;
    efct23_ers(wk);
}

void efct23_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_char_set);
