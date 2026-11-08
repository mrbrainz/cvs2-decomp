#include "common.h"
#include "plw.h"
#include "m2c.h"
extern union { f32 v_f32[0xAC / 4]; s16 h[0xAC / 2]; } scroll_work;
void st03_00_move();

extern void (*st03_wk_jmp_tbl__38[])();
void st03_wk_move();
void st03_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st03_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st03_00_move(void) {

}


void st03_01_move();
void st03_01_move(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) + (0.1f * scroll_work.v_f32[0x12]));
}

INCLUDE_ASM("asm/nonmatchings/st03", st03_02_move);

void st03_03_move();
void st03_03_move(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x28) = 0xD;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (-0.016666668f * scroll_work.v_f32[0x12]);
}

extern u8 model_work[];
void st03_04_move(PLW *wk);
void st03_04_move(PLW *wk) {
    s32 limit = 14 - scroll_work.h[0x21];
    s16 t = ++wk->timer;
    if (t >= limit) {
        s16 frame;
        wk->timer = 0;
        frame = ++wk->timer2;
        if (frame >= wk->unk_022) {
            wk->timer2 = 0;
        }
        wk->unk_088 = wk->unk_023 + wk->timer2;
        wk->unk_02C = model_work;
    }
}

extern s8 st03_s010_chr[];
void st03_05_move(PLW *wk);
void st03_05_move(PLW *wk) {
    s32 limit = 14 - scroll_work.h[0x21];
    s16 t = ++wk->timer;
    if (t >= limit) {
        s16 frame;
        wk->timer = 0;
        frame = ++wk->timer2;
        if (frame >= 6) {
            wk->timer2 = 0;
        }
        wk->unk_088 = wk->unk_023 + st03_s010_chr[wk->timer2];
        wk->unk_02C = model_work;
    }
}

INCLUDE_ASM("asm/nonmatchings/st03", st03_06_move);
