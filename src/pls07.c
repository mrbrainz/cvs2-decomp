#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls07_ers();
void pls07_die();

void free_set_00276950(void *arg0, s8 arg1);
void pls07_set();
void pls07_set(PLW *arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        free_set_00276950((void *)((s32) arg0), 0x4E);
        break;
    case 1:
        free_set_00276950((void *)((s32) arg0), 0x48);
        break;
    case 2:
        free_set_00276950((void *)((s32) arg0), 0x49);
        break;
    case 3:
        free_set_00276950((void *)((s32) arg0), 0x4A);
        break;
    }
}


extern u8 pls07_move[];

void free_set_00276950(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 **, 0x10) = (void *)pls07_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_move);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_int);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_mov);

void pls07_die(PLW *wk) {
    wk->unk_004 += 1;
    pls07_ers(wk);
}

void pls07_ers(PLW *wk) {
    Push_work();
}
