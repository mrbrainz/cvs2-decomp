#include "common.h"
#include "plw.h"
extern void (*type00_move_jmp_tbl__52_003952C0[])();
void type00_move_002B77D0();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl29_ers();

INCLUDE_ASM("asm/nonmatchings/pshl29", pshl29_set);

extern void (*pshl29_move_jmp_tbl__44[])();
void pshl29_move();
void pshl29_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl29_move_jmp_tbl__44[wk->unk_01C[4]]();
}

void type00_move_002B77D0(PLW *wk) {
    type00_move_jmp_tbl__52_003952C0[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type00_int_002B77F0);

INCLUDE_ASM("asm/nonmatchings/pshl29", type00_mov_002B79A0);

extern void (*type01_move_jmp_tbl__81[])();
void type01_move_002B7A00();
void type01_move_002B7A00(PLW *wk) {
    type01_move_jmp_tbl__81[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type01_int_002B7A20);

INCLUDE_ASM("asm/nonmatchings/pshl29", type01_mov_002B7B70);

extern void (*type02_move_jmp_tbl__106[])();
void type02_move_002B7C10();
void type02_move_002B7C10(PLW *wk) {
    type02_move_jmp_tbl__106[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type02_int_002B7C30);

INCLUDE_ASM("asm/nonmatchings/pshl29", type02_mov_002B7DB0);

extern void (*type03_move_jmp_tbl__136[])();
void type03_move_002B7E90();
void type03_move_002B7E90(PLW *wk) {
    type03_move_jmp_tbl__136[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type03_int_002B7EB0);

INCLUDE_ASM("asm/nonmatchings/pshl29", type03_mov_002B8010);

INCLUDE_ASM("asm/nonmatchings/pshl29", pshl29_die);

void pshl29_ers(PLW *wk) {
    wk->unk_002[0] = 0;
    Push_hitck();
}
