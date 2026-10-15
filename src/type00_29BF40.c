#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl02_ers();
extern void (*type00_move_jmp_tbl__52[])();
void type00_move_0029C060();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/type00_29BF40", pshl02_set);

extern void (*pshl02_move_jmp_tbl__44[2])();
void pshl02_move();
void pshl02_move(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_hitck();
        return;
    }
    pshl02_move_jmp_tbl__44[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void type00_move_0029C060(void *arg0) {
    type00_move_jmp_tbl__52[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type00_29BF40", type00_int_0029C080);

INCLUDE_ASM("asm/nonmatchings/type00_29BF40", type00_mov_0029C230);

extern void (*pshl02_00_die_tbl__76[2])();
void type00_die();
void type00_die(void *arg0) {
    pshl02_00_die_tbl__76[M2C_FIELD(arg0, s8 *, 5)]();
}

INCLUDE_ASM("asm/nonmatchings/type00_29BF40", type00_die_int);

M2C_UNK shell_char_move();
void type00_die_mov();
void type00_die_mov(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
    shell_char_move();
}

extern void (*type01_move_jmp_tbl__100[])();
void type01_move_0029C3B0();
void type01_move_0029C3B0(void *arg0) {
    type01_move_jmp_tbl__100[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type00_29BF40", type01_int_0029C3D0);

INCLUDE_ASM("asm/nonmatchings/type00_29BF40", type01_mov_0029C4C0);

void pshl02_die();
void pshl02_die(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(arg0, s8 *, 4) += 1;
    M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

void pshl02_ers(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    Push_hitck();
}
