#include "common.h"
#include "plw.h"

/* scroll_work view for this TU: offsets from camera_move 0x145DDC (lh +0x06/+0x0A/+0x52/+0x54) and cam_shake_set/cam_shake_move (+0x4C/+0x4D/+0x58/+0x5A); shake_* names UNVERIFIED, from cam_shake_set writing lv / shake_time_tbl[lv] there */
typedef struct {
    s8 pad_00[6];
    s16 unk_06;
    s8 pad_08[2];
    s16 unk_0A;
    s8 pad_0C[0x40];
    u8 shake_lv;   /* 0x4C */
    s8 shake_idx;  /* 0x4D */
    s8 pad_4E[4];
    s16 unk_52;
    s16 unk_54;
    s8 pad_56[2];
    s16 shake_timer;  /* 0x58 */
    s16 shake_time;   /* 0x5A */
} ScrollWorkCam;
extern ScrollWorkCam scroll_work;
extern s8 shake_time_tbl[];

typedef struct {
    f32 x, y, z;
} CamVec;
typedef struct {
    CamVec pos;   /* 0x00 */
    CamVec tar;   /* 0x0C */
    CamVec unk_18;
    f32 tan_fov;  /* 0x24 */
    s32 unk_28;
    s32 unk_2C;
    f32 fov;      /* 0x30 */
    f32 unk_34;
    s16 unk_38;
    s8 unk_3A;
    s8 unk_3B;
    s16 unk_3C;
    s16 unk_3E;
} CamWork;
extern f32 cam_w[];
extern CamVec default_cam_pos;
extern CamVec default_cam_tar;
extern f32 stage_camera_tbl[];
extern s8 stage_type;
f32 flTan(f32);
f32 flArcTan(f32);
void camera_init(s32 type);
void camera_init(s32 type) {
    s32 i;
    CamWork *c;
    f32 h;
    f32 two;
    f32 pi;
    f32 dg;

    c = (CamWork *)cam_w;
    for (i = 0; i < 4; i++) {
        c->pos = default_cam_pos;
        c->tar = default_cam_tar;
        c->unk_18 = default_cam_pos;
        c->tan_fov = 0.0f;
        c->fov = 73.73977661f;
        h = c->fov;
        c->tan_fov = flTan(((pi = 3.1415927f) * (h / (two = 2.0f))) / (dg = 180.0f));
        c->unk_34 = 0.0f;
        c->unk_38 = 0;
        c->unk_3A = 0;
        c->unk_3B = 0;
        c->unk_3C = 0;
        c->unk_3E = 0;
        c++;
    }
    scroll_work.shake_lv = 0xFF;
    switch (type) {
    case 1:
        cam_w[12] = stage_camera_tbl[stage_type];
        h = cam_w[12];
        cam_w[9] = flTan((3.1415927f * (h / 2.0f)) / 180.0f);
        cam_w[1] = cam_w[4] = 95.0f;
        h = cam_w[12];
        cam_w[2] = 240.0f / flTan((3.1415927f * (h / 2.0f)) / 180.0f);
        cam_w[13] = -0.41f;
        break;
    case 2:
        cam_w[12] = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.6108652949f))) / 3.1415927f);
        h = cam_w[12];
        cam_w[9] = flTan((3.1415927f * (h / 2.0f)) / 180.0f);
        cam_w[0] = 0.0f;
        cam_w[1] = 267.94f;
        cam_w[2] = -44.73f;
        cam_w[3] = 0.0f;
        cam_w[4] = 306.37f;
        cam_w[5] = -177.61f;
        c = (CamWork *)&cam_w[16];
        c->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.4799655378f))) / 3.1415927f);
        h = c->fov;
        c->tan_fov = flTan((3.1415927f * (h / 2.0f)) / 180.0f);
        c->pos.x = 0.0f;
        c->pos.y = 0.0f;
        c->pos.z = 81.2f;
        c->tar.x = 0.0f;
        c->tar.y = 0.0f;
        c->tar.z = 0.0f;
        break;
    case 3:
        cam_w[4] = cam_w[1] = 60.0f;
        break;
    case 4:
        cam_w[4] = cam_w[1] = 4.0f;
        break;
    case 0:
        break;
    }
}

extern f32 cam_w[];
void cam_shake_move(void);

void camera_move(s32 type) {
    f32 x;
    f32 y;

    switch (type) {
    case 1:
        cam_shake_move();
        x = 1.625f * (f32)(scroll_work.unk_06 + scroll_work.unk_52);
        cam_w[3] = x;
        cam_w[0] = x;
        y = 95.0f + (f32)(scroll_work.unk_0A + scroll_work.unk_54);
        cam_w[4] = y;
        cam_w[1] = y;
        break;
    case 2:
        break;
    case 0:
        break;
    }
}

void cam_shake_set(u8 lv) {
    s8 t;

    scroll_work.shake_lv = lv;
    scroll_work.shake_idx = 0;
    t = shake_time_tbl[lv];
    scroll_work.shake_timer = t;
    scroll_work.shake_time = t;
}

extern s8 *shake_tbl_tbl[];

void cam_shake_move(void) {
    if (scroll_work.shake_lv == 0xFF) {
        return;
    }
    if (--scroll_work.shake_timer <= 0) {
        scroll_work.shake_timer = scroll_work.shake_time;
        scroll_work.shake_idx++;
        if (shake_tbl_tbl[scroll_work.shake_lv][scroll_work.shake_idx] == -1) {
            scroll_work.shake_lv = 0xFF;
            scroll_work.shake_idx = 0;
            scroll_work.unk_52 = 0;
            scroll_work.unk_54 = 0;
            return;
        }
    }
    switch (scroll_work.shake_lv) {
    case 0:
    case 1:
    case 4:
    case 5:
        if (scroll_work.unk_0A < 16) {
            scroll_work.unk_54 = shake_tbl_tbl[scroll_work.shake_lv][scroll_work.shake_idx] * 2;
        } else {
            scroll_work.unk_54 = -(shake_tbl_tbl[scroll_work.shake_lv][scroll_work.shake_idx] * 2);
        }
        break;
    case 2:
    case 3:
        if (scroll_work.unk_06 < 0) {
            scroll_work.unk_52 = shake_tbl_tbl[scroll_work.shake_lv][scroll_work.shake_idx];
        } else {
            scroll_work.unk_52 = -shake_tbl_tbl[scroll_work.shake_lv][scroll_work.shake_idx];
        }
        break;
    }
}
