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

extern s16 st03_s051_chk[][4];
extern f32 st03_s051_rgb[][3];
f32 flSin(f32);
void st03_02_move(PLW *wk);
void st03_02_move(PLW *wk) {
    f32 *c;
    s16 *chk;
    f32 r;
    f32 g;
    f32 b;
    s16 t;
    s8 no;

    wk->disp_flags = 0x40F;
    *(f32 *)&wk->unk_0BC[0x44] = 0.1f * scroll_work.v_f32[0x12];
    wk->unk_07C = wk->unk_070 + *(f32 *)&wk->unk_0BC[0x44];
    no = wk->unk_022;
    chk = st03_s051_chk[no % 4];
    t = ((s16)*(f32 *)&wk->unk_0BC[0x44] - chk[0] + 360) % 360;
    c = st03_s051_rgb[no / 4];
    r = c[0];
    g = c[1];
    b = c[2];
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    if (t > 0 && t <= chk[1] - chk[0]) {
        wk->scale_x = 1.0f - (1.0f - r) * flSin((3.1415927f * (90.0f * ((f32)t / (f32)(chk[1] - chk[0])))) / 180.0f);
        wk->scale_y = 1.0f - (1.0f - g) * flSin((3.1415927f * (90.0f * ((f32)t / (f32)(chk[1] - chk[0])))) / 180.0f);
        wk->scale_z = 1.0f - (1.0f - b) * flSin((3.1415927f * (90.0f * ((f32)t / (f32)(chk[1] - chk[0])))) / 180.0f);
    }
    if (chk[1] - chk[0] < t && t <= chk[2] - chk[0]) {
        wk->scale_x = r;
        wk->scale_y = g;
        wk->scale_z = b;
    }
    if (chk[2] - chk[0] < t && t <= chk[3] - chk[0]) {
        wk->scale_x = r + (1.0f - r) * flSin((3.1415927f * (90.0f * ((f32)(t - (chk[2] - chk[0])) / (f32)(chk[3] - chk[2])))) / 180.0f);
        wk->scale_y = g + (1.0f - g) * flSin((3.1415927f * (90.0f * ((f32)(t - (chk[2] - chk[0])) / (f32)(chk[3] - chk[2])))) / 180.0f);
        wk->scale_z = b + (1.0f - b) * flSin((3.1415927f * (90.0f * ((f32)(t - (chk[2] - chk[0])) / (f32)(chk[3] - chk[2])))) / 180.0f);
    }
}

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
        if ((u8)player_work[0].super_freeze != 0) {
            if (player_work[0].unk_518[0x25] != 0) {
                return;
            }
            var_a0 = 1;
        }
        if ((u8)player_work[1].super_freeze != 0) {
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
