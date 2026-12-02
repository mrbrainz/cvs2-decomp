#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { u8 a[0x1000]; struct { s8 f0_s8; }; struct { s8 p1_s8[0x1]; s8 f1_s8; }; struct { s8 p2_s8[0x2]; s8 f2_s8; }; struct { s8 p3_s8[0x3]; s8 f3_s8; }; struct { s8 p4_s32[0x4]; s32 f4_s32; }; struct { s8 p8_s32[0x8]; s32 f8_s32; }; struct { s8 pC_s32[0xC]; s32 fC_s32; }; struct { s8 p34_s16[0x34]; s16 f34_s16; }; struct { s8 p36_s16[0x36]; s16 f36_s16; }; struct { s8 p38_s16[0x38]; s16 f38_s16; }; struct { s8 p3A_s16[0x3A]; s16 f3A_s16; }; } scroll_work_W;
void scr_exit();

extern scroll_work_W scroll_work;
extern void (*scr_main_jmp__38[])(void *);
void ScrollMainMove(void) {
    scr_main_jmp__38[scroll_work.a[0]](scroll_work.a);
}

void ScrollInit(void);
void ScrollInit(void) {
    scroll_work.f4_s32 = 0;
    scroll_work.f8_s32 = 0;
    scroll_work.fC_s32 = 0;
    scroll_work.f34_s16 = -0xC0;
    scroll_work.f36_s16 = 0xC0;
    scroll_work.f38_s16 = 0x20;
    scroll_work.f3A_s16 = 0;
    scroll_work.f0_s8 = 0;
    scroll_work.f1_s8 = 0;
    scroll_work.f2_s8 = 0;
    scroll_work.f3_s8 = 0;
}

void scr_init();
void scr_init(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0) += 1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s16 *, 0x34) = -0xC0;
    M2C_FIELD(arg0, s16 *, 0x36) = 0xC0;
    M2C_FIELD(arg0, s16 *, 0x38) = 0x20;
    M2C_FIELD(arg0, s16 *, 0x3A) = 0;
}

void scr_main(void *arg0);
void scr_main(void *arg0) {
    u8 *w = arg0;
    s16 x1, x2, y1, y2;
    s16 nx, ny, d;
    u8 f;

    if ((u8)player_work[0].unk_1B1[1] != 0 || (u8)player_work[1].unk_1B1[1] != 0) {
        return;
    }
    if (player_work[0].catch_state == 0 || player_work[1].catch_state == 0) {
        x1 = player_work[0].pos_x;
        x2 = player_work[1].pos_x;
    } else if (player_work[0].catch_state == 1) {
        x1 = player_work[0].pos_x;
        x2 = x1;
    } else {
        x1 = player_work[1].pos_x;
        x2 = x1;
    }
    if (player_work[0].air_flag != 0 || player_work[1].air_flag != 0) {
        y1 = player_work[0].pos_y;
        y2 = player_work[1].pos_y;
    } else {
        y1 = player_work[0].ground_y;
        y2 = player_work[1].ground_y;
    }
    f = 0;
    if (x1 < *(s16 *)(w + 6) - 0x60) {
        f |= 1;
    }
    if (*(s16 *)(w + 6) + 0x60 < x1) {
        f |= 2;
    }
    if (x2 < *(s16 *)(w + 6) - 0x60) {
        f |= 4;
    }
    if (*(s16 *)(w + 6) + 0x60 < x2) {
        f |= 8;
    }
    if (x1 < x2) {
        d = ((x2 - x1) < 0) ? -(x2 - x1) : (x2 - x1);
    } else {
        d = ((x1 - x2) < 0) ? -(x1 - x2) : (x1 - x2);
    }
    nx = *(s16 *)(w + 6);
    if (d <= 0xC0) {
        switch (f) {
        case 0:
            break;
        case 1:
            nx = x1 + 0x60;
            if (*(s16 *)(w + 0x34) >= nx) nx = -0xC0;
            break;
        case 2:
            *(s16 *)(w + 4) = 0;
            nx = x1 - 0x60;
            if (*(s16 *)(w + 0x36) <= nx) nx = 0xC0;
            break;
        case 4:
            nx = x2 + 0x60;
            if (*(s16 *)(w + 0x34) >= nx) nx = -0xC0;
            break;
        case 8:
            nx = x2 - 0x60;
            if (*(s16 *)(w + 0x36) <= nx) nx = 0xC0;
            break;
        case 5:
            if (x1 <= x2) {
                nx = x1 + 0x60;
            } else {
                nx = x2 + 0x60;
            }
            if (*(s16 *)(w + 0x34) >= nx) nx = -0xC0;
            break;
        case 6:
        case 9:
            nx = (x1 + x2) / 2;
            if (nx < -0xC0) {
                nx = -0xC0;
            } else if (nx > 0xC0) {
                nx = 0xC0;
            }
            break;
        case 10:
            if (x1 >= x2) {
                nx = x1 - 0x60;
            } else {
                nx = x2 - 0x60;
            }
            if (*(s16 *)(w + 0x36) <= nx) nx = 0xC0;
            break;
        default:
            while (1) {
            }
        }
    } else {
        switch (f) {
        case 0:
            while (1) {
            }
        case 1:
        case 2:
        case 4:
        case 6:
        case 8:
        case 9:
            nx = (x1 + x2) / 2;
            if (nx < -0xC0) {
                nx = -0xC0;
            } else if (nx > 0xC0) {
                nx = 0xC0;
            }
            break;
        case 10:
        default:
            while (1) {
            }
        }
    }
    if (y1 > y2) ny = y1; else ny = y2;
    if (ny <= 0x58) {
        ny = 0;
    } else {
        ny -= 0x58;
    }
    if (ny < *(s16 *)(w + 0x3A)) {
        ny = *(s16 *)(w + 0x3A);
    }
    if (ny > *(s16 *)(w + 0x38)) {
        ny = *(s16 *)(w + 0x38);
    }
    *(s16 *)(w + 0x12) = nx - *(s16 *)(w + 6);
    *(s16 *)(w + 0x10) = 0;
    if (*(s16 *)(w + 0x12) > 1) {
        *(s32 *)(w + 0x10) = *(s32 *)(w + 0x10) / 4;
    }
    *(s16 *)(w + 0x16) = ny - *(s16 *)(w + 0xA);
    if (*(s16 *)(w + 0x12) > 0) {
        if (*(s16 *)(w + 0x12) > 8) {
            *(s16 *)(w + 0x12) = 8;
            *(s16 *)(w + 0x10) = 0;
        }
    } else if (*(s16 *)(w + 0x12) < -8) {
        *(s16 *)(w + 0x12) = -8;
        *(s16 *)(w + 0x10) = 0;
    }
    if (*(s16 *)(w + 0x16) <= 0) {
        *(s16 *)(w + 0x16) = ny - *(s16 *)(w + 0xA);
        *(s16 *)(w + 0x14) = 0;
    } else if (*(s16 *)(w + 0x16) > 8) {
        *(s16 *)(w + 0x16) = 8;
        *(s16 *)(w + 0x14) = 0;
    }
    *(s32 *)(w + 4) += *(s32 *)(w + 0x10);
    *(s32 *)(w + 8) += *(s32 *)(w + 0x14);
    *(s16 *)(w + 0x4E) = *(s16 *)(w + 6) - 0xC0;
    *(s16 *)(w + 0x50) = *(s16 *)(w + 6) + 0xC0;
}

void scr_exit(void) {

}
