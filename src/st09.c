#include "common.h"
#include "plw.h"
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

INCLUDE_ASM("asm/nonmatchings/st09", flMeltTransInitialize);

INCLUDE_ASM("asm/nonmatchings/st09", flMeltTransChangeData);

INCLUDE_ASM("asm/nonmatchings/st09", flMeltTransTerminate);

void flMeltTransUpdate(void) {
    flUpdateSSSystem();
}

INCLUDE_ASM("asm/nonmatchings/st09", flMeltTrans);

INCLUDE_ASM("asm/nonmatchings/st09", st09_wk_move);

void st09_00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/st09", st09_01_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_02_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_03_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_04_move);

INCLUDE_ASM("asm/nonmatchings/st09", st09_05_move);
