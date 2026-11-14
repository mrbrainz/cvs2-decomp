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
static void ef_piyo_move();
#include "m2c.h"
s32 Push_work();
void ef_piyo_ers();

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_set);

static void ef_piyo_move(void *arg0) {
    ef_piyo_jmp_tbl__54[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_int);

void pos_set(s32);
void ef_piyo_mov(s32 a0);
void ef_piyo_mov(s32 a0) {
    s8 var_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    var_a1 = M2C_FIELD(a0, s8 *, 1);
    if (var_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        M2C_FIELD(a0, s8 *, 2) = 0;
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        return;
    }
    if ((M2C_FIELD(temp_a2, u8 *, 0x19A) == 0) && ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 1) || (M2C_FIELD(temp_a2, s8 *, 6) != 1) || (M2C_FIELD(temp_a2, u8 *, 0x186) != 6))) {
        M2C_FIELD(a0, s8 *, 2) = 0;
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        return;
    }
    pos_set(a0);
}

INCLUDE_ASM("asm/nonmatchings/ef_179D00", pos_set);

void ef_piyo_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

void ef_piyo_ers(void) {
    Push_work();
}
