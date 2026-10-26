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

INCLUDE_ASM("asm/nonmatchings/camera_1459C0", camera_move);

void cam_shake_set(u8 lv) {
    s8 t;

    scroll_work.shake_lv = lv;
    scroll_work.shake_idx = 0;
    t = shake_time_tbl[lv];
    scroll_work.shake_timer = t;
    scroll_work.shake_time = t;
}

INCLUDE_ASM("asm/nonmatchings/camera_1459C0", cam_shake_move);
