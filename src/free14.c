#include "common.h"
#include "plw.h"
#include "m2c.h"
void free14_ers();
void free14_die();

void free14_move();
s32 efct14_set();
s32 efct14_set(void *arg0) {
    PLW *temp_v0;
    PLW *temp_v0_2;

    temp_v0_2 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0_2 != 0) {
        M2C_FIELD(temp_v0_2, void (**)(PLW *), 0x10) = free14_move;
        temp_v0_2->owner = arg0;
        temp_v0_2->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0_2->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0_2->unk_08E = 0;
        temp_v0_2->unk_020 = 0;
        temp_v0_2->unk_000 = 1;
    }
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = free14_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = 1;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

void free14_ps_move();
void free14_ps_set();
void free14_ps_set(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v0;

    temp_s0 = wk->owner;
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = free14_ps_move;
        temp_v0->owner = temp_s0;
        temp_v0->link = wk;
        temp_v0->unk_001 = (s8) temp_s0->unk_001;
        temp_v0->unk_08C = (s8) temp_s0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/free14", free14_move);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_move);

INCLUDE_ASM("asm/nonmatchings/free14", free14_int);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_int);

INCLUDE_ASM("asm/nonmatchings/free14", free14_mov);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_mov);

void free14_die(PLW *wk) {
    wk->unk_004 += 1;
    free14_ers(wk);
}

void free14_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/free14", free14_char_set);

INCLUDE_ASM("asm/nonmatchings/free14", efct14_char_set);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_char_set);
