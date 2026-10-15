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

void pshl02_move();
s32 pshl02_set();
s32 pshl02_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl02_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        arg0->unk_1D6 += 1;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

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
