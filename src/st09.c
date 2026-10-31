#include "common.h"
#include "plw.h"
#include "m2c.h"
void st09_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK flUpdateSSSystem();
void flMeltTransUpdate();

s32 flCreateSSHandle(s32, M2C_UNK);
void flMeltTransInitialize(void *arg0);
void flMeltTransInitialize(void *arg0) {
    struct { s8 p[0x10]; s32 v; } *fa_arg0_10;
    fa_arg0_10 = (void *)arg0;
    if (fa_arg0_10->v == 0) {
        fa_arg0_10->v = flCreateSSHandle(*(s32 *)fa_arg0_10, 1);
    }
}

void flMeltTransChangeData();
void flMeltTransChangeData(void *arg0) {
    struct { s8 p[0x10]; s32 v; } *fa_arg0_10;
    s32 temp_a0;

    fa_arg0_10 = (void *)arg0;
    temp_a0 = fa_arg0_10->v;
    if (temp_a0 != 0) {
        flReleaseSSHandle(temp_a0);
        fa_arg0_10->v = 0;
    }
    fa_arg0_10->v = flCreateSSHandle(M2C_FIELD(arg0, s32 *, 0), 1);
}

M2C_UNK flReleaseSSHandle(s32);
extern s32 pl_mt[];
void flMeltTransTerminate();
void flMeltTransTerminate(void) {
    flReleaseSSHandle(pl_mt[4]);
    flReleaseSSHandle(pl_mt[9]);
    pl_mt[4] = 0;
    pl_mt[9] = 0;
}

void flMeltTransUpdate(void) {
    flUpdateSSSystem();
}

INCLUDE_ASM("asm/nonmatchings/st09", flMeltTrans);

extern void (*st09_wk_jmp_tbl__38[])();
void st09_wk_move();
void st09_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st09_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st09_00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/st09", st09_01_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_02_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_03_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_04_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_05_move);
