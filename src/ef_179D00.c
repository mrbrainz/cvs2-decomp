#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void ef_piyo_die();
extern void (*ef_piyo_jmp_tbl__54[])();
void ef_piyo_move();
#include "m2c.h"
s32 Push_work();
void ef_piyo_ers();

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_set);

void ef_piyo_move(void *arg0) {
    ef_piyo_jmp_tbl__54[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_int);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_mov);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", pos_set);

void ef_piyo_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

void ef_piyo_ers(void) {
    Push_work();
}
