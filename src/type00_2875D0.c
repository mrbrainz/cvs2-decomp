#include "common.h"
#include "plw.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_jmp_tbl__133[])();
void type00_move_002875D0();
void ef_char_set(void *, void *, s32);
#include "m2c.h"

void type00_move_002875D0(void *arg0) {
    type00_jmp_tbl__133[M2C_FIELD(arg0, s8 *, 4)]();
}

void type00_int_002875F0(PLW *arg0) {
    u8 *temp_a3;
    u8 *temp_a1;
    PLW *temp_s0;

    temp_s0 = arg0->owner;
    temp_a3 = temp_s0->cd->anim;
    temp_a1 = temp_a3 + M2C_FIELD(temp_a3, s32 *, 0xC);
    arg0->unk_004++;
    arg0->unk_002 = 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_022 = 0;
    ef_char_set(arg0, temp_a1, 0x1C);
    *(V3f *)((u8 *)arg0 + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x20E) + 0x58);
    arg0->unk_024 = temp_s0->unk_024;
    arg0->unk_08B = -1;
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s0, s16 *, 0xA6);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    M2C_FIELD(arg0, s8 *, 0xA9) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xA8) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xAB) = 0x20;
    M2C_FIELD(arg0, s8 *, 0xAA) = 0x20;
    arg0->unk_026 = 4;
    arg0->unk_027 = 1;
}

void type00_mov_002876D0();
void type00_mov_002876D0(void *arg0) {
    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    }
}

extern void (*type01_jmp_tbl__149[])();
void type01_move_00287710();
void type01_move_00287710(void *arg0) {
    type01_jmp_tbl__149[M2C_FIELD(arg0, s8 *, 4)]();
}

void type01_int_00287730(PLW *arg0) {
    u8 *temp_a3;
    u8 *temp_a1;
    PLW *temp_s0;

    temp_s0 = arg0->owner;
    temp_a3 = temp_s0->cd->anim;
    temp_a1 = temp_a3 + M2C_FIELD(temp_a3, s32 *, 0xC);
    arg0->unk_004++;
    arg0->unk_005 = 0;
    arg0->unk_002 = 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_022 = 0;
    ef_char_set(arg0, temp_a1, 0x1D);
    *(V3f *)((u8 *)arg0 + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
    arg0->unk_024 = temp_s0->unk_024;
    arg0->unk_08B = -1;
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s0, s16 *, 0xA6);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    M2C_FIELD(arg0, s8 *, 0xA9) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xA8) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xAB) = 0x20;
    M2C_FIELD(arg0, s8 *, 0xAA) = 0x20;
    arg0->unk_026 = 4;
    arg0->unk_027 = 1;
}

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type01_mov_00287800);
