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

void st03_06_move(PLW *wk);
void st03_06_move(PLW *wk) {
    s32 var_a0;
    s32 limit;
    s16 t;

    wk->pos_x = (s32)(wk->unk_054 + ((f32)scroll_work.h[3] - (f32)scroll_work.h[0x1A]) / 20.0f);
    wk->unk_002 = 0;
    if (M2C_FIELD(Sys, s16 *, 0x11C) != 0) {
        return;
    }
    var_a0 = 0;
    if (M2C_FIELD(Sys, s8 *, 0x11B) != 0) {
        if ((u8)player_work[0].unk_1A4 != 0) {
            if (player_work[0].unk_518[0x25] != 0) {
                return;
            }
            var_a0 = 1;
        }
        if ((u8)player_work[1].unk_1A4 != 0) {
            if (player_work[1].unk_518[0x25] != 0) {
                return;
            }
            var_a0 = 1;
        }
    }
    wk->unk_002 = 1;
    wk->disp_flags = 1;
    if (var_a0 != 0) {
        wk->disp_flags |= 0x400;
        wk->scale_x_bits = 0x3F800000;
        wk->scale_y_bits = 0;
        wk->scale_z_bits = 0x3F800000;
        return;
    }
    limit = 14 - scroll_work.h[0x21];
    t = ++wk->timer;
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
