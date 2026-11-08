#include "common.h"
#include "plw.h"

void st01_01_move();
#include "m2c.h"
extern union { f32 v_f32[0xAC / 4]; s16 h[0xAC / 2]; } scroll_work;
void st01_00_move();

extern void (*st01_wk_jmp_tbl__38[])();
void st01_wk_move();
void st01_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st01_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st01_00_move(void) {

}

void st01_01_move(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x28) = 4;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) scroll_work.v_f32[18];
}

void st01_02_move();
void st01_02_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x80]; f32 v; } *fa_arg0_80;
    s16 temp_v1;

    fa_arg0_80 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    fa_arg0_28->v = 5;
    temp_v1 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v1;
    if ((s16) temp_v1 >= 0xE10) {
        fa_arg0_1C->v = 0;
    }
    fa_arg0_80->v = (f32) (0.1f * (f32) (fa_arg0_1C->v * M2C_FIELD(arg0, s8 *, 0x22)));
}

INCLUDE_ASM("asm/nonmatchings/st01", st01_03_move);

extern u8 model_work[];
void st01_04_move(PLW *wk);
void st01_04_move(PLW *wk) {
    s16 time;
    wk->disp_flags = 5;
    M2C_FIELD(wk, f32 *, 0x80) = scroll_work.v_f32[18];
    time = ++wk->timer;
    if (time >= 0x30) {
        wk->timer = 0;
    }
    wk->unk_088 = wk->unk_023 + wk->timer / 8;
    wk->unk_02C = model_work;
}

extern f32 st01_05_limit_tbl[2];
void st01_05_move(void *arg0);
void st01_05_move(void *arg0) {
    f32 x = (f32)scroll_work.h[3];
    f32 y = (f32)scroll_work.h[27];
    f32 factor = st01_05_limit_tbl[M2C_FIELD(arg0, s8 *, 0x22)];
    M2C_FIELD(arg0, f32 *, 0x30) = M2C_FIELD(arg0, f32 *, 0x54) + factor * (x / y);
}
