#include "common.h"
#include "plw.h"
extern void (*type00_move_jmp_tbl__52_003948E0[])();
void type00_move_002A6A60();
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl16_ers();

INCLUDE_ASM("asm/nonmatchings/type01", pshl16_set);

INCLUDE_ASM("asm/nonmatchings/type01", pshl16_move);

void type00_move_002A6A60(void *arg0) {
    type00_move_jmp_tbl__52_003948E0[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type01", type00_int_002A6A80);

INCLUDE_ASM("asm/nonmatchings/type01", type00_mov_002A6C60);

INCLUDE_ASM("asm/nonmatchings/type01", type01_move_002A6D10);

INCLUDE_ASM("asm/nonmatchings/type01", type01_int_002A6D30);

INCLUDE_ASM("asm/nonmatchings/type01", type01_mov_002A6ED0);

INCLUDE_ASM("asm/nonmatchings/type01", type01_die_002A7000);

INCLUDE_ASM("asm/nonmatchings/type01", type01_die0);

INCLUDE_ASM("asm/nonmatchings/type01", type01_die1);

INCLUDE_ASM("asm/nonmatchings/type01", type02_move_002A7120);

INCLUDE_ASM("asm/nonmatchings/type01", type02_int_002A7140);

INCLUDE_ASM("asm/nonmatchings/type01", type02_mov_002A72A0);

INCLUDE_ASM("asm/nonmatchings/type01", type03_move_002A7390);

INCLUDE_ASM("asm/nonmatchings/type01", type03_int_002A73B0);

INCLUDE_ASM("asm/nonmatchings/type01", type03_mov_002A7520);

INCLUDE_ASM("asm/nonmatchings/type01", type04_move_002A7650);

INCLUDE_ASM("asm/nonmatchings/type01", type04_int_002A7670);

INCLUDE_ASM("asm/nonmatchings/type01", type04_mov_002A7800);

INCLUDE_ASM("asm/nonmatchings/type01", pshl16_die);

void pshl16_ers(void) {
    Push_hitck();
}
