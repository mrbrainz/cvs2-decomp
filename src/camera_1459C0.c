#include "common.h"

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

INCLUDE_ASM("asm/nonmatchings/camera_1459C0", camera_init);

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
