#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct_ers_002873B0();
void efct_die_002873A0();

void efct24_set();
void efct24_set(PLW *arg0) {
    free_set_00286F20(arg0);
    efct_set_00286F90(arg0);
}

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_set_00286F20);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_set_00286F90);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_move_00287000);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_move_00287090);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_int_00287120);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_int_002871D0);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_mov_00287280);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_mov_00287310);

void efct_die_002873A0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_002873B0(wk);
}

void efct_ers_002873B0(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_char_set_002873C0);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_char_set_00287440);

void pls24_move();
s32 pls24_set();
s32 pls24_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls24_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", pls24_move);
