#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct13_die();
s32 Push_work();
void efct13_ers();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct13_main[];
s32 efct13_set();
s32 efct13_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct13_main;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_main);

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_int);

extern void (*efct13_mov_jp__56[2])();
void efct13_mov();
void efct13_mov(PLW *wk) {
    if (wk->unk_001 != wk->owner->unk_001) {
        Push_work();
        return;
    }
    efct13_mov_jp__56[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/efct13", type_0000_001815E0);

void efct13_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void efct13_ers(PLW *wk) {
    Push_work();
}
