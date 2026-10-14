#include "common.h"
#include "plw.h"
extern void (*type00_move_jmp_tbl__52_00394460[])();
void type00_move_0029CFE0();
void pshl04_die();
s32 Push_hitck();
void pshl04_ers();

INCLUDE_ASM("asm/nonmatchings/pshl04", pshl04_set);

extern void (*pshl04_move_jmp_tbl__44[2])();
void pshl04_move();
void pshl04_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl04_move_jmp_tbl__44[wk->unk_01C[4]]();
}

void type00_move_0029CFE0(PLW *wk) {
    type00_move_jmp_tbl__52_00394460[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl04", type00_int_0029D000);

INCLUDE_ASM("asm/nonmatchings/pshl04", type00_mov_0029D0F0);

void pshl04_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pshl04_ers(PLW *wk) {
    Push_hitck();
}
