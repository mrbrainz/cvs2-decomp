#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct_ers_001806E0();
void efct_die_001806D0();

void efct_move_001804D0();
void efct0e_set();
void efct0e_set(PLW *wk) {
    PLW *temp_s0;
    void *temp_v0;

    temp_s0 = wk->owner;
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = efct_move_001804D0;
        M2C_FIELD(temp_v0, PLW **, 0x18) = temp_s0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) temp_s0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) temp_s0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x14) = wk;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_move_001804D0);

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_int_00180580);

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_mov_00180620);

void efct_die_001806D0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_001806E0(wk);
}

void efct_ers_001806E0(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_char_set_001806F0);
