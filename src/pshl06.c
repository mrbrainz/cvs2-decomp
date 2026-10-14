#include "common.h"
#include "plw.h"
extern void (*type00_mov_jp__62[])();
void type00_mov_0029E860();
void pshl06_die();
void move_damg();
s32 Push_hitck();
void pshl06_ers();

INCLUDE_ASM("asm/nonmatchings/pshl06", pshl06_set);

extern void (*pshl06_move_jmp_tbl__44[2])();
void pshl06_move();
void pshl06_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl06_move_jmp_tbl__44[wk->unk_01C[4]]();
}

extern void (*type00_move_jmp_tbl__52_00394500[])();
void type00_move_0029E750();
void type00_move_0029E750(PLW *wk) {
    type00_move_jmp_tbl__52_00394500[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl06", type00_int_0029E770);

void type00_mov_0029E860(PLW *wk) {
    type00_mov_jp__62[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl06", move_free);

void move_damg(PLW *wk) {
    wk->unk_000 = 1;
    wk->unk_144 = 0xFF;
    wk->unk_005 = 0;
}

void pshl06_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pshl06_ers(PLW *wk) {
    Push_hitck();
}
