#include "common.h"
#include "plw.h"
#include "m2c.h"

extern void (*st04_wk_jmp_tbl__38[])();
void st04_wk_move();
void st04_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st04_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st04_00_move();
void st04_00_move(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_28->v = 0x2000;
    temp_a1 = fa_arg0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_4->v = (s8) (temp_a1 + 1);
        /* fallthrough */
    case 1:
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/st04", st04_01_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st04", st04_01_move);

INCLUDE_ASM("asm/nonmatchings/st04", st04_02_move);

void st04_03_move();
void st04_03_move(void *arg0) {
    if (Sys->unk_03B[0xC6] == 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0x2000;
}

INCLUDE_ASM("asm/nonmatchings/st04", st04_04_move);

void st04_05_move();
void st04_05_move(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (4.0f * (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s16 *, 0x1C));
}

void st04_06_move();
void st04_06_move(void *arg0) {
    if (Sys->unk_03B[0xC6] == 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0x2000;
}

void st04_07_move();
void st04_07_move(void *arg0) {
    if (Sys->unk_03B[0xC6] != 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        Push_work();
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0x2000;
}

void stage_wk_move();
extern u8 model_work[];
extern s32 bus_wp;
void st04_08_pull_sub2(s32 arg0);
void st04_08_pull_sub2(s32 arg0) {
    u8 i;
    void *temp_v0;

    for (i = 0; i < 4; i++) {
        temp_v0 = (void *) (Pull_work(arg0, 7, 2));
        if (temp_v0 == 0) {
            break;
        }
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) (((s8) i) + 5);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) i;
        M2C_FIELD(temp_v0, s8 *, 0x22) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x2021;
        M2C_FIELD(temp_v0, s32 *, 0x60) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x18) = (s32) bus_wp;
    }
}

INCLUDE_ASM("asm/nonmatchings/st04", st04_08_move);

INCLUDE_ASM("asm/nonmatchings/st04", st04_09_move);
