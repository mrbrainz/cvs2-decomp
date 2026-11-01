#include "common.h"
#include "plw.h"
#include "m2c.h"
void st08_00_move();

extern void (*st08_wk_jmp_tbl__38[])();
void st08_wk_move();
void st08_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st08_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st08_00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/st08", st08_01_move_002D28A0);

extern s8 scroll_work[];
extern u8 model_work[];
void st08_02_move(u8 *arg0);
void st08_02_move(u8 *arg0) {
    s16 temp_v1;
    s32 var_a2;

    *(s32 *)(arg0 + 0x28) = 0;
    if (scroll_work[0x3D] != 0) {
        *(s32 *)(arg0 + 0x28) = 0x400;
        *(s32 *)(arg0 + 0x6C) = 0x3DCCCCCD;
        *(s32 *)(arg0 + 0x68) = 0x3DCCCCCD;
        *(s32 *)(arg0 + 0x64) = 0x3DCCCCCD;
    }

    temp_v1 = *(s16 *)(arg0 + 0x1C) + 1;
    *(s16 *)(arg0 + 0x1C) = temp_v1;
    if (temp_v1 >= 0x18) {
        *(s16 *)(arg0 + 0x1C) = 0;
    }

    var_a2 = *(s16 *)(arg0 + 0x1C) / 4;

    *(s16 *)(arg0 + 0x88) = *(s8 *)(arg0 + 0x23) + var_a2;
    *(u8 **)(arg0 + 0x2C) = model_work;
}

extern s8 scroll_work[];
void st08_03_move();
void st08_03_move(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x64]; s32 v; } *fa_arg0_64;
    struct { s8 p[0x68]; s32 v; } *fa_arg0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_arg0_6C;
    fa_arg0_6C = (void *)arg0;
    fa_arg0_68 = (void *)arg0;
    fa_arg0_64 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_28->v = 0;
    if (scroll_work[0x3d] != 0) {
        fa_arg0_28->v = 0x400;
        fa_arg0_6C->v = 0x3DCCCCCD;
        fa_arg0_68->v = 0x3DCCCCCD;
        fa_arg0_64->v = 0x3DCCCCCD;
    }
}

INCLUDE_ASM("asm/nonmatchings/st08", st08_04_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_05_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_06_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_07_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_08_move);
