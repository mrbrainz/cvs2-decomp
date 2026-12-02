#include "common.h"
#include "plw.h"
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"

typedef struct {
    s32 unk0;
    s32 count;
} KanaBufEntry;
extern KanaBufEntry kana_buf[];
s32 count_byte_kana_buf(s32 idx, s32 n);
s32 count_byte_kana_buf(s32 idx, s32 n) {
    s32 sum;
    KanaBufEntry *entry;

    sum = 0;
    entry = &kana_buf[idx];
    while (n > 0) {
        sum += entry->count;
        n--;
        entry++;
    }
    return sum;
}

void dm15_00_set();
f32 flTan(f32);
f32 flArcTan(f32);
void TitleLogoDispInit(void);
void TitleLogoDispInit(void) {
    typedef struct { f32 x, y, z; } TlV3;
    typedef struct { TlV3 eye; TlV3 tgt; f32 pad18[6]; f32 fov; s32 u34; s16 u38; s16 u3A; s16 u3C; s16 u3E; } TlCam;
    extern TlCam cam_w[4];
    extern TlV3 demo_wait_pos_tar[4];

    screen_init();
    bg_set(1);
    Palette_Init();
    Texture_Init();
    Work_init_all();
    fog_init(0);
    load_set(0x11);
    dm15_00_set();
    cam_w[0].eye = demo_wait_pos_tar[0];
    cam_w[0].tgt = demo_wait_pos_tar[1];
    cam_w[0].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
    cam_w[0].u34 = 0;
    cam_w[0].u38 = 0;
    cam_w[0].eye.x *= 10.0f;
    cam_w[0].eye.y *= 10.0f;
    cam_w[0].eye.z *= 10.0f;
    cam_w[0].tgt.x *= 10.0f;
    cam_w[0].tgt.y *= 10.0f;
    cam_w[0].tgt.z *= 10.0f;
    cam_w[1].eye = demo_wait_pos_tar[2];
    cam_w[1].tgt = demo_wait_pos_tar[3];
    cam_w[1].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.785398185f))) / 3.1415927f);
    cam_w[1].u34 = 0;
    cam_w[1].u38 = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    cam_w[1].u3C = 0;
}

f32 flCos(f32);
extern f32 cam_w[];
void TitleLogoCamMove(void);
void TitleLogoCamMove(void) {
    cam_w[6] += 0.6f;
    if (cam_w[6] >= 360.0f) {
        cam_w[6] -= 360.0f;
    }
    cam_w[1] = 860.0f + 250.0f * flCos((cam_w[6] * 3.1415927f) / 180.0f);
    cam_w[1] *= 10.0f;
}

void dm15_00_00(PLW *wk);
extern u8 model_work[];
extern u8 dm15_00_data[];
void dm15_00_set(PLW *wk) {
    s32 var_s0;
    u8 *var_s1;
    void *var_v0;

    var_s1 = dm15_00_data;
    var_s0 = 0;
loop_1:
    if (var_s1[7] == 0) {
        var_v0 = (void *) (Pull_work(0, 1, 1));
        if (var_v0 == 0) {
            return;
        }
    } else {
        var_v0 = (void *) (Pull_work(0, 0, 1));
        if (var_v0 == 0) {
            return;
        }
    }
    M2C_FIELD(var_v0, void (**)(PLW *), 0x10) = dm15_00_00;
    var_s0 += 1;
    M2C_FIELD(var_v0, u8 *, 0x22) = var_s1[0];
    M2C_FIELD(var_v0, s16 *, 0x88) = (s16) (s8) M2C_FIELD(var_v0, u8 *, 0x22);
    M2C_FIELD(var_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    M2C_FIELD(var_v0, u8 *, 0x20) = var_s1[1];
    M2C_FIELD(var_v0, u8 *, 0x21) = var_s1[2];
    M2C_FIELD(var_v0, u8 *, 0x23) = var_s1[3];
    M2C_FIELD(var_v0, u8 *, 1) = var_s1[4];
    M2C_FIELD(var_v0, s32 *, 0x90) = (s32) var_s1[5];
    M2C_FIELD(var_v0, s32 *, 0x94) = (s32) var_s1[6];
    M2C_FIELD(var_v0, s32 *, 0x98) = (s32) var_s1[7];
    var_s1 += 8;
    if (var_s0 < 8) {
        goto loop_1;
    }
}

typedef struct { s32 frame; f32 x, y, z; } DM15Key3;
typedef struct { s32 frame; f32 a; } DM15Key1;
typedef struct { f32 x, y, z; } DM15Pos;
extern DM15Key3 dm15_00_maguma00[];
extern DM15Key1 dm15_00_maguma01[];
extern DM15Pos dm15_00_pos[];
void dm15_00_00(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        switch (wk->unk_020) {
        case 1:
            *(DM15Pos *)&wk->pos3d_x = dm15_00_pos[wk->unk_020];
            wk->color_r = dm15_00_maguma00[0].x;
            wk->color_g = dm15_00_maguma00[0].y;
            wk->color_b = dm15_00_maguma00[0].z;
            wk->disp_flags |= 0x401;
            wk->timer = 0;
            *(f32 *)&wk->unk_0BC[0x44] = 0.0f;
            *(s32 *)&wk->unk_0BC[0x48] = 0;
            wk->disp_flags |= 0x4000;
            wk->scale_x = 10.0f;
            wk->scale_y = 10.0f;
            wk->scale_z = 10.0f;
            wk->disp_flags |= 0x10;
            wk->pos3d_x *= 10.0f;
            wk->pos3d_y *= 10.0f;
            wk->pos3d_z *= 10.0f;
            CpSnd_sl_vo_Req(4, 8, 0);
            CpSnd_sl_vo_Req(1, 8, 0);
            break;
        case 2:
            *(DM15Pos *)&wk->pos3d_x = dm15_00_pos[wk->unk_020];
            wk->disp_flags |= 1;
            wk->disp_flags |= 0x20;
            wk->alpha = dm15_00_maguma01[0].a;
            wk->timer = 0;
            wk->scale_x = 10.0f;
            wk->scale_y = 10.0f;
            wk->scale_z = 10.0f;
            wk->disp_flags |= 0x10;
            wk->pos3d_x *= 10.0f;
            wk->pos3d_y *= 10.0f;
            wk->pos3d_z *= 10.0f;
            break;
        case 4:
            *(DM15Pos *)&wk->pos3d_x = dm15_00_pos[wk->unk_020];
            if (Sys->unk_000[0x2F] != 0) {
                wk->pos3d_x = 34.0f;
                wk->pos3d_y = -74.25f;
            }
            wk->disp_flags |= 1;
            if (wk->acc_x != 0) {
                wk->scale_x = 10.0f;
                wk->scale_y = 10.0f;
                wk->scale_z = 10.0f;
                wk->disp_flags |= 0x10;
                wk->pos3d_x *= 10.0f;
                wk->pos3d_y *= 10.0f;
                wk->pos3d_z *= 10.0f;
            }
            if (wk->model_id == 6 && Sys->unk_000[0x2F] != 0) {
                wk->model_id = 7;
                wk->model = model_work + 0x40;
            }
            break;
        case 6:
            *(DM15Pos *)&wk->pos3d_x = dm15_00_pos[wk->unk_020];
            wk->disp_flags |= 1;
            if (wk->acc_x != 0) {
                wk->scale_x = 10.0f;
                wk->scale_y = 10.0f;
                wk->scale_z = 10.0f;
                wk->disp_flags |= 0x10;
                wk->pos3d_x *= 10.0f;
                wk->pos3d_y *= 10.0f;
                wk->pos3d_z *= 10.0f;
            }
            if (wk->model_id == 4) {
                if (Sys->unk_000[0x2F] != 0) {
                    wk->model_id = 3;
                    wk->model = model_work + 0x40;
                }
            }
            wk->blend_src = 1;
            wk->blend_dst = 1;
            wk->color_r = 0.99f;
            wk->color_g = 0.99f;
            wk->color_b = 0.99f;
            wk->disp_flags |= 0x440;
            wk->timer = 0x30;
            break;
        case 7:
            *(DM15Pos *)&wk->pos3d_x = dm15_00_pos[wk->unk_020];
            wk->disp_flags |= 1;
            if (wk->acc_x != 0) {
                wk->scale_x = 10.0f;
                wk->scale_y = 10.0f;
                wk->scale_z = 10.0f;
                wk->disp_flags |= 0x10;
                wk->pos3d_x *= 10.0f;
                wk->pos3d_y *= 10.0f;
                wk->pos3d_z *= 10.0f;
            }
            wk->blend_src = 1;
            wk->blend_dst = 1;
            wk->color_r = 0.99f;
            wk->color_g = 0.99f;
            wk->color_b = 0.99f;
            wk->disp_flags |= 0x440;
            break;
        case 5:
            if (Sys->unk_000[0x2F] != 0) {
                wk->disp_on = 0;
                Push_work(wk);
                return;
            }
        case 0:
        case 3:
        default:
            *(DM15Pos *)&wk->pos3d_x = dm15_00_pos[wk->unk_020];
            wk->disp_flags |= 1;
            if (wk->acc_x != 0) {
                wk->scale_x = 10.0f;
                wk->scale_y = 10.0f;
                wk->scale_z = 10.0f;
                wk->disp_flags |= 0x10;
                wk->pos3d_x *= 10.0f;
                wk->pos3d_y *= 10.0f;
                wk->pos3d_z *= 10.0f;
            }
            break;
        }
        if (wk->acc_x != 0) {
            wk->rot_y = 360.0f;
            wk->disp_flags |= 4;
        }
        wk->routine_0++;
        wk->disp_on = 1;
        break;
    case 1:
        switch (wk->unk_020) {
        case 1:
            if (++wk->timer >= dm15_00_maguma00[wk->step].frame) {
                wk->step++;
                if (dm15_00_maguma00[wk->step].frame == 9999) {
                    wk->step = 1;
                    wk->timer = 1;
                }
            }
            wk->color_r = dm15_00_maguma00[wk->step - 1].x + (f32)(wk->timer - dm15_00_maguma00[wk->step - 1].frame) *
                ((dm15_00_maguma00[wk->step].x - dm15_00_maguma00[wk->step - 1].x) /
                 (f32)(dm15_00_maguma00[wk->step].frame - dm15_00_maguma00[wk->step - 1].frame));
            wk->color_g = dm15_00_maguma00[wk->step - 1].y + (f32)(wk->timer - dm15_00_maguma00[wk->step - 1].frame) *
                ((dm15_00_maguma00[wk->step].y - dm15_00_maguma00[wk->step - 1].y) /
                 (f32)(dm15_00_maguma00[wk->step].frame - dm15_00_maguma00[wk->step - 1].frame));
            wk->color_b = dm15_00_maguma00[wk->step - 1].z + (f32)(wk->timer - dm15_00_maguma00[wk->step - 1].frame) *
                ((dm15_00_maguma00[wk->step].z - dm15_00_maguma00[wk->step - 1].z) /
                 (f32)(dm15_00_maguma00[wk->step].frame - dm15_00_maguma00[wk->step - 1].frame));
            if ((*(f32 *)&wk->unk_0BC[0x44] += 0.001953125f) >= 1.0f) {
                *(f32 *)&wk->unk_0BC[0x44] -= 1.0f;
            }
            break;
        case 2:
            if (++wk->timer >= dm15_00_maguma00[wk->step].frame) {
                wk->step++;
                if (dm15_00_maguma00[wk->step].frame == 9999) {
                    wk->step = 1;
                    wk->timer = 1;
                }
            }
            wk->alpha = dm15_00_maguma01[wk->step - 1].a + (f32)(wk->timer - dm15_00_maguma01[wk->step - 1].frame) *
                ((dm15_00_maguma01[wk->step].a - dm15_00_maguma01[wk->step - 1].a) /
                 (f32)(dm15_00_maguma01[wk->step].frame - dm15_00_maguma01[wk->step - 1].frame));
            break;
        case 6:
            switch (wk->routine_1) {
            case 0:
                if (--wk->timer <= 0) {
                    wk->timer = 0x30;
                    wk->routine_1++;
                    wk->color_r = 0.0f;
                } else {
                    wk->color_r -= 0.020833334f;
                }
                break;
            case 1:
                if (--wk->timer <= 0) {
                    wk->timer = 0x30;
                    wk->routine_1 = 0;
                    wk->color_r = 0.99f;
                } else {
                    wk->color_r += 0.020833334f;
                }
                break;
            }
            wk->color_g = wk->color_b = wk->color_r;
            break;
        }
        if (wk->acc_x != 0) {
            if ((wk->rot_y -= 0.6f) <= 360.0f) {
                wk->rot_y += 360.0f;
            }
        }
        break;
    }
}
