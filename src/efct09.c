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
        temp_v0->move = (void (*)(PLW *))efct09_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_move);

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_int);

void efct09_mov(PLW *wk);
void efct09_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->unk_001 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    efct09_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct09_die(PLW *wk) {
    wk->unk_004 += 1;
    efct09_ers(wk);
}

void efct09_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_char_set);
