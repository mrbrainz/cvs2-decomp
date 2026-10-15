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

void pshl16_move();
s32 pshl16_set();
s32 pshl16_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl16_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        arg0->unk_1D6 += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl16_move_jmp_tbl__44[])();
void pshl16_move();
void pshl16_move(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_hitck();
        return;
    }
    pshl16_move_jmp_tbl__44[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void type00_move_002A6A60(void *arg0) {
    type00_move_jmp_tbl__52_003948E0[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type01", type00_int_002A6A80);

INCLUDE_ASM("asm/nonmatchings/type01", type00_mov_002A6C60);

extern void (*type01_move_jmp_tbl__78[])();
void type01_move_002A6D10();
void type01_move_002A6D10(void *arg0) {
    type01_move_jmp_tbl__78[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type01", type01_int_002A6D30);

INCLUDE_ASM("asm/nonmatchings/type01", type01_mov_002A6ED0);

extern void (*type01_die_tbl__113[2])();
void type01_die_002A7000();
void type01_die_002A7000(void *arg0) {
    type01_die_tbl__113[M2C_FIELD(arg0, s8 *, 5)]();
}

INCLUDE_ASM("asm/nonmatchings/type01", type01_die0);

M2C_UNK shell_char_move();
void type01_die1();
void type01_die1(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
    }
    shell_char_move();
}

extern void (*type02_move_jmp_tbl__139[])();
void type02_move_002A7120();
void type02_move_002A7120(void *arg0) {
    type02_move_jmp_tbl__139[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type01", type02_int_002A7140);

void type02_mov_002A72A0();
void type02_mov_002A72A0(void *arg0) {
    u8 temp_v1;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x18);
    if (pshl_hit_stop_ck() == 0) {
        shell_char_move(arg0);
        if (M2C_FIELD(temp_s1, u8 *, 0x3C2) != 0) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(arg0, s8 *, 2) = 0;
            M2C_FIELD(arg0, s8 *, 0) = 2;
            return;
        }
        temp_v1 = M2C_FIELD(arg0, u8 *, 0x21);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if ((M2C_FIELD(temp_s1, s8 *, 4) != 1) || (M2C_FIELD(temp_s1, s8 *, 5) != 0) || (M2C_FIELD(temp_s1, s8 *, 6) != 7)) {
                M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
                M2C_FIELD(arg0, s8 *, 0) = 2;
                return;
            }
            break;
        case 1:
            if ((M2C_FIELD(temp_s1, s8 *, 4) != 1) || (M2C_FIELD(temp_s1, s8 *, 5) != 7)) {
                M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            }
            break;
        }
    }
}

extern void (*type03_move_jmp_tbl__170[])();
void type03_move_002A7390();
void type03_move_002A7390(void *arg0) {
    type03_move_jmp_tbl__170[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type01", type03_int_002A73B0);

INCLUDE_ASM("asm/nonmatchings/type01", type03_mov_002A7520);

extern void (*type04_move_jmp_tbl__202[])();
void type04_move_002A7650();
void type04_move_002A7650(void *arg0) {
    type04_move_jmp_tbl__202[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type01", type04_int_002A7670);

INCLUDE_ASM("asm/nonmatchings/type01", type04_mov_002A7800);

INCLUDE_ASM("asm/nonmatchings/type01", pshl16_die);

void pshl16_ers(void) {
    Push_hitck();
}
