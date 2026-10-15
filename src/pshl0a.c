#include "common.h"
#include "plw.h"
#include "m2c.h"
void pshl0a_die();
s32 Push_hitck();
void pshl0a_ers();

void pshl0a_move();
s32 pshl0a_set();
s32 pshl0a_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl0a_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_000 = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0a_move_jmp_tbl__44[])();
void pshl0a_move();
void pshl0a_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0a_move_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_int);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_mov);

void pshl0a_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pshl0a_ers(PLW *wk) {
    Push_hitck();
}
