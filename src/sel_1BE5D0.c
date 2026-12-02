#include "common.h"
#include "plw.h"
extern void (*sel_item10_jmp__51[])();
static void sel_item10();
#include "m2c.h"
/* D16: the handlers take the object work from Pull_work (sel_item10_set); arg0 field widths over every
 * a0-relative access in this TU's asm match PLW (s8 0x01-0x06/0x20-0x23, s16 timer 0x1C/0x1E, s32 0x28,
 * f32 0x30-0x84, s16 0x88). */
void sel_item05(PLW *wk);
void sel_item10_00(PLW *wk);
void sel_item10_01(PLW *wk);
void sel_item10_02(PLW *wk);
void sel_item10_03(PLW *wk);
void sel_item10_04(PLW *wk);
void sel_item10_05(PLW *wk);
void sel_item10_06(PLW *wk);
void sel_item10_07(PLW *wk);
void sel_item10_08(PLW *wk);
void sel_item10_09(PLW *wk);
void sel_item10_10(PLW *wk);
void sel_item10_11(PLW *wk);
void sel_item10_12(PLW *wk);
extern SELECT_WORK SelectWork;
/* f32 xyz rows: lwc1 at +0/+4/+8 after index * 12 (sel_item10_* asm); row counts from the symbol sizes */
extern f32 sel_item10_pos0[31][3]; /* 0x3CE710, size 0x174 */
extern f32 sel_item10_pos1[31][3]; /* 0x3CE890, size 0x174 */
extern f32 sel_item10_rot0[7][3];  /* size 0x54 */
extern f32 sel_item10_rot1[7][3];  /* size 0x54 */
extern f32 p_col_tbl[8][3];        /* 0x3CE520, size 0x60 */

void sel_spark_set(PLW *wk);
void sel_item05(PLW *wk) {
    s16 t;
    s16 n;
    f32 f;

    switch (wk->routine_0) {
    case 0:
        switch (wk->unk_020) {
        case 0:
            if ((s32)SelectWork.unk_0A >= 0x14) {
                wk->routine_0 += 1;
                wk->disp_on = 1;
                wk->timer = 0x28;
                wk->pos3d_x = 0.0f;
                wk->pos3d_y = 0.0f;
                wk->pos3d_z = -8.925f;
                wk->disp_flags |= 1;
            }
            break;
        default:
            if ((s32)SelectWork.unk_0A >= 0) {
                wk->routine_0 += 1;
                wk->disp_flags |= 0x4400;
                *(s32 *)((u8 *)wk + 0x100) = 0;
                *(f32 *)((u8 *)wk + 0x104) = 0.0f;
                wk->color_r = 1.0f;
                wk->color_g = 1.0f;
                wk->color_b = 1.0f;
                wk->disp_on = 1;
                if (wk->unk_020 == 2) {
                    wk->timer = 10;
                } else {
                    wk->timer = 20;
                }
                n = wk->timer;
                f = 0.5f / (s16)(n + n * (n - 1) / 2);
                wk->unk_070 = f;
                wk->unk_054 = f * wk->timer;
                wk->unk_070 = -wk->unk_070;
                wk->pos3d_x = 0.1965f;
                wk->pos3d_y = 0.2817f;
                wk->pos3d_z = -10.989f;
                wk->disp_flags |= 1;
            }
            break;
        }
        break;
    case 1:
        switch (wk->unk_020) {
        case 0:
            switch (wk->routine_1) {
            case 0:
                t = wk->timer - 1;
                wk->timer = t;
                if (t <= 0) {
                    wk->timer = 10;
                    wk->alpha = 1.0f;
                    wk->disp_flags |= 0x20;
                    wk->unk_054 = 1.0f / wk->timer;
                    wk->routine_1 += 1;
                }
                break;
            case 1:
                t = wk->timer - 1;
                wk->timer = t;
                if (t <= 0) {
                    wk->routine_0 += 1;
                    wk->disp_on = 0;
                } else {
                    wk->alpha -= wk->unk_054;
                }
                break;
            }
            break;
        default:
            if (!(SelectWork.unk_0A & 3)) {
                sel_spark_set(wk);
            }
            switch (wk->routine_1) {
            case 0:
                t = wk->timer - 1;
                wk->timer = t;
                if (t <= 0) {
                    wk->timer = 20;
                    wk->unk_054 = 1.0f / wk->timer;
                    wk->routine_1 += 1;
                } else {
                    *(f32 *)((u8 *)wk + 0x104) = *(f32 *)((u8 *)wk + 0x104) - wk->unk_054;
                    wk->unk_054 = wk->unk_054 + wk->unk_070;
                }
                break;
            case 1:
                t = wk->timer - 1;
                wk->timer = t;
                if (t <= 0) {
                    wk->routine_0 += 1;
                    wk->disp_on = 0;
                } else {
                    wk->color_r -= wk->unk_054;
                    wk->color_g -= wk->unk_054;
                    wk->color_b -= wk->unk_054;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        break;
    }
}

extern u8 model_work[];
extern u8 sel_item10_data[];
void sel_item10_set(void);
void sel_item10_set(void) {
    s32 i;
    u8 *d;
    u8 *p;

    d = sel_item10_data;
    i = 0;
    do {
        p = (u8 *) Pull_work(0, 5, 1);
        if (p == 0) {
            return;
        }
        *(void (**)())(p + 0x10) = sel_item10;
        p[0x22] = d[0];
        i += 1;
        *(s16 *)(p + 0x88) = (s16) (s8) p[0x22];
        *(u8 **)(p + 0x2C) = model_work + 0x40;
        p[0x20] = d[1];
        p[0x21] = d[2];
        p[0x23] = d[3];
        p[1] = d[4];
        *(s32 *)(p + 0x90) = d[5];
        *(s32 *)(p + 0x94) = d[6];
        {
            u8 t = d[7];
            d += 8;
            *(s32 *)(p + 0x98) = t;
        }
    } while (i < 0x2F);
}

static void sel_item10(void *arg0) {
    sel_item10_jmp__51[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void Push_work(PLW *wk);
void sel_item10_00(PLW *wk) {
    s16 t;
    s32 f;

    switch (wk->routine_0) {
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x46) {
            if (wk->acc_x != 0 && Sys->unk_126[5] == 0) {
                wk->disp_on = 0;
                Push_work(wk);
                break;
            }
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->rot_x = sel_item10_rot0[wk->unk_023][0];
            wk->rot_y = sel_item10_rot0[wk->unk_023][1];
            wk->rot_z = sel_item10_rot0[wk->unk_023][2];
            wk->scale_x = 0.0f;
            wk->scale_y = 0.0f;
            wk->scale_z = 0.0f;
            wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 30.0f;
            wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 30.0f;
            wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 30.0f;
            wk->unk_070 = (sel_item10_rot1[wk->unk_023][0] - wk->rot_x) / 30.0f;
            wk->unk_074 = (sel_item10_rot1[wk->unk_023][1] - wk->rot_y) / 30.0f;
            wk->unk_078 = (sel_item10_rot1[wk->unk_023][2] - wk->rot_z) / 30.0f;
            wk->disp_flags |= 0xF;
            wk->timer = 0x1E;
            switch ((u8) wk->unk_021) {
            case 1:
                if ((*(s32 *)((u8 *)Sys + 0x164) & 0x8000) && wk->acc_x == 0) {
                    wk->model_id = 0x2A;
                    wk->model = model_work + 0x40;
                }
                break;
            case 2:
                f = *(s32 *)((u8 *)Sys + 0x168);
                if ((f & 0x2000) && (f & 0x4000)) {
                    wk->model_id = 0x2E;
                    wk->model = model_work + 0x40;
                } else if (f & 0x2000) {
                    wk->model_id = 0x2C;
                    wk->model = model_work + 0x40;
                } else if (f & 0x4000) {
                    wk->model_id = 0x2D;
                    wk->model = model_work + 0x40;
                }
                break;
            case 3:
                if ((*(s32 *)((u8 *)Sys + 0x164) & 0x80000000) && wk->acc_x == 0) {
                    wk->model_id = 0x2B;
                    wk->model = model_work + 0x40;
                }
                break;
            }
            wk->disp_on = 1;
            wk->routine_0 += 1;
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos1[wk->unk_023][2];
                wk->rot_x = sel_item10_rot1[wk->unk_023][0];
                wk->rot_y = sel_item10_rot1[wk->unk_023][1];
                wk->rot_z = sel_item10_rot1[wk->unk_023][2];
                wk->scale_x = 1.0f;
                wk->scale_y = 1.0f;
                wk->scale_z = 1.0f;
                wk->disp_flags &= ~0x10;
                wk->routine_1 += 1;
            } else {
                wk->pos3d_x += wk->unk_054;
                wk->pos3d_y += wk->unk_058;
                wk->pos3d_z += wk->unk_05C;
                wk->rot_x += wk->unk_070;
                wk->rot_y += wk->unk_074;
                wk->rot_z += wk->unk_078;
                wk->scale_x += 0.033333335f;
                wk->scale_y += 0.033333335f;
                wk->scale_z += 0.033333335f;
            }
            break;
        }
        break;
    }
}

void sel_item10_01(PLW *wk) {
    s16 t;
    s32 i;

    switch (wk->routine_0) {
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x4B) {
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            i = wk->unk_023;
            if (i >= 0x1D) {
                i -= 0x18;
            }
            wk->rot_x = sel_item10_rot0[i][0];
            wk->rot_y = sel_item10_rot0[i][1];
            wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 25.0f;
            wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 25.0f;
            wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 25.0f;
            wk->disp_flags |= 0x401;
            wk->timer = 0x19;
            switch ((u8) wk->unk_021) {
            case 0:
                wk->color_r = 1.0f;
                wk->color_g = 0.168f;
                wk->color_b = 0.0f;
                break;
            case 1:
                wk->color_r = 0.078f;
                wk->color_g = 0.294f;
                wk->color_b = 1.0f;
                wk->disp_flags |= 6;
                break;
            case 2:
                wk->color_r = 1.0f;
                wk->color_g = 1.0f;
                wk->color_b = 1.0f;
                break;
            case 3:
                wk->color_r = 1.0f;
                wk->color_g = 1.0f;
                wk->color_b = 1.0f;
                wk->disp_flags |= 6;
                break;
            }
            wk->disp_on = 1;
            wk->routine_0 += 1;
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos1[wk->unk_023][2];
                wk->routine_1 += 1;
            } else {
                wk->pos3d_x += wk->unk_054;
                wk->pos3d_y += wk->unk_058;
                wk->pos3d_z += wk->unk_05C;
            }
            break;
        }
        break;
    }
}

extern SYS SystemWork;
void sel_item10_02(PLW *wk) {
    s16 t;

    switch (wk->routine_0) {
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x4B) {
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 25.0f;
            wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 25.0f;
            wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 25.0f;
            wk->disp_flags |= 1;
            wk->timer = 0x19;
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->char_id))) {
                wk->disp_on = 0;
                Push_work(wk);
            } else {
                wk->disp_on = 1;
                wk->routine_0 += 1;
            }
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos1[wk->unk_023][2];
                wk->routine_1 += 1;
            } else {
                wk->pos3d_x += wk->unk_054;
                wk->pos3d_y += wk->unk_058;
                wk->pos3d_z += wk->unk_05C;
            }
            break;
        }
        break;
    }
}

typedef struct { f32 x, y, z; } SelV3;
extern u8 sel_item10_obj3[];
void sel_item10_03(PLW *wk) {
    s16 t;
    s32 m;
    s8 v;
    s32 c;

    switch (wk->routine_0) {
    case 0:
        if ((s32)SelectWork.unk_0A >= 0x4B) {
            if ((SystemWork.unk_03B[0xC8] & (1 << wk->char_id)) && player_work[wk->char_id].unk_518[0x15] > (u8)wk->unk_021) {
                if (wk->char_id == 0) {
                    *(SelV3 *)&wk->pos3d_x = *(SelV3 *)sel_item10_pos0[9];
                    wk->unk_054 = (sel_item10_pos1[9][0] - wk->pos3d_x) / 25.0f;
                    wk->unk_058 = (sel_item10_pos1[9][1] - wk->pos3d_y) / 25.0f;
                    wk->unk_05C = (sel_item10_pos1[9][2] - wk->pos3d_z) / 25.0f;
                } else {
                    *(SelV3 *)&wk->pos3d_x = *(SelV3 *)sel_item10_pos0[12];
                    wk->unk_054 = (sel_item10_pos1[12][0] - wk->pos3d_x) / 25.0f;
                    wk->unk_058 = (sel_item10_pos1[12][1] - wk->pos3d_y) / 25.0f;
                    wk->unk_05C = (sel_item10_pos1[12][2] - wk->pos3d_z) / 25.0f;
                }
            } else {
                *(SelV3 *)&wk->pos3d_x = *(SelV3 *)sel_item10_pos0[wk->unk_023];
                wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 25.0f;
                wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 25.0f;
                wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 25.0f;
            }
            wk->disp_flags |= 1;
            wk->timer = 0x19;
            c = (u8)wk->unk_021;
            if (c == 0) {
                m = 1 << wk->char_id;
                if (SystemWork.unk_03B[0xC8] & m) {
                    wk->model_id = (sel_item10_obj3 + c)[wk->char_id * 4];
                    wk->model = model_work + 0x40;
                } else if (!(SystemWork.unk_03B[0xC9] & m)) {
                    wk->model_id = (sel_item10_obj3 + 3)[wk->char_id * 4];
                    wk->model = model_work + 0x40;
                } else {
                    wk->model_id = (sel_item10_obj3 + c)[wk->char_id * 4];
                    wk->model = model_work + 0x40;
                }
            } else {
                m = 1 << wk->char_id;
                if (SystemWork.unk_03B[0xC8] & m) {
                    if (c < player_work[wk->char_id].unk_518[0x15]) {
                        wk->model_id = (sel_item10_obj3 + c)[wk->char_id * 4];
                        wk->model = model_work + 0x40;
                    } else {
                        wk->model_id = (sel_item10_obj3 + 3)[wk->char_id * 4];
                        wk->model = model_work + 0x40;
                    }
                } else if (!(SystemWork.unk_03B[0xC9] & m)) {
                    wk->model_id = (sel_item10_obj3 + 3)[wk->char_id * 4];
                    wk->model = model_work + 0x40;
                }
            }
            wk->disp_on = 1;
            wk->routine_0 += 1;
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                if ((SystemWork.unk_03B[0xC8] & (1 << wk->char_id)) && player_work[wk->char_id].unk_518[0x15] > (u8)wk->unk_021) {
                    if (wk->char_id == 0) {
                        *(SelV3 *)&wk->pos3d_x = *(SelV3 *)sel_item10_pos1[9];
                    } else {
                        *(SelV3 *)&wk->pos3d_x = *(SelV3 *)sel_item10_pos1[12];
                    }
                } else {
                    *(SelV3 *)&wk->pos3d_x = *(SelV3 *)sel_item10_pos1[wk->unk_023];
                }
                wk->routine_1 += 1;
                if ((u8)wk->unk_021 != 0) {
                    m = 1 << wk->char_id;
                    if (!(SystemWork.unk_03B[0xC8] & m) && (m & (SystemWork.unk_03B[0xC8] | SystemWork.unk_03B[0xC9]))) {
                        break;
                    }
                }
                wk->routine_1 += 2;
            } else {
                wk->pos3d_x += wk->unk_054;
                wk->pos3d_y += wk->unk_058;
                wk->pos3d_z += wk->unk_05C;
            }
            break;
        case 1:
            c = (u8)wk->unk_021;
            if (c == SelectWork.unk_06[wk->char_id] && SelectWork.unk_14[wk->char_id] == 2 && !(SelectWork.unk_09 & (1 << wk->char_id))) {
                if (player_work[wk->char_id].char_id == 0x31 || player_work[wk->char_id].char_id == 0x33) {
                    wk->model_id = wk->char_id + 0x1B;
                    wk->model = model_work + 0x40;
                    wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                    wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                } else {
                    wk->model_id = (sel_item10_obj3 + c)[wk->char_id * 4];
                    wk->model = model_work + 0x40;
                    wk->pos3d_x = 0.0f;
                    wk->pos3d_y = 0.0f;
                }
                wk->routine_1 += 1;
            }
            break;
        case 2:
            if (wk->unk_022 != (v = player_work[wk->char_id].unk_518[(u8)wk->unk_021 + 4])) {
                wk->unk_022 = v;
                c = (u8)wk->unk_021;
                if (c == SelectWork.unk_06[wk->char_id]) {
                    if (player_work[wk->char_id].char_id == 0x31 || player_work[wk->char_id].char_id == 0x33) {
                        wk->model_id = wk->char_id + 0x1B;
                        wk->model = model_work + 0x40;
                        wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                        wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                    } else {
                        wk->model_id = (sel_item10_obj3 + c)[wk->char_id * 4];
                        wk->model = model_work + 0x40;
                        wk->pos3d_x = 0.0f;
                        wk->pos3d_y = 0.0f;
                    }
                }
            }
            if ((u8)wk->unk_021 != SelectWork.unk_06[wk->char_id]) {
                wk->routine_1 += 1;
            }
            break;
        }
        break;
    }
}

extern u8 sel_item10_face_no[];
void sel_item10_04(PLW *wk) {
    s16 t;
    u8 n;

    switch (wk->routine_0) {
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x50) {
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 20.0f;
            wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 20.0f;
            wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 20.0f;
            wk->disp_flags |= 1;
            wk->timer = 0x14;
            wk->unk_08F = 0;
            wk->disp_on = 1;
            wk->routine_0 += 1;
            wk->pos_fx_x = SelectWork.unk_06[wk->char_id];
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->char_id))) {
                wk->disp_on = 0;
                Push_work(wk);
            }
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos1[wk->unk_023][2];
                wk->routine_1 += 1;
            } else {
                wk->pos3d_x += wk->unk_054;
                wk->pos3d_y += wk->unk_058;
                wk->pos3d_z += wk->unk_05C;
            }
            break;
        default:
        if (wk->pos_fx_x != SelectWork.unk_06[wk->char_id] && SelectWork.unk_14[wk->char_id] == 2 && !(SelectWork.unk_09 & (1 << wk->char_id))) {
            wk->pos_fx_x = SelectWork.unk_06[wk->char_id];
            if (SelectWork.unk_06[wk->char_id] < 3) {
                wk->model_id = sel_item10_face_no[wk->char_id * 3 + wk->pos_fx_x];
                wk->model = model_work + 0x40;
            }
        }
        if (player_work[wk->char_id].char_id == 0x31 || player_work[wk->char_id].char_id == 0x33) {
            wk->disp_on = 0;
        } else {
            wk->disp_on = 1;
        }
        n = wk->unk_08F;
        if (n == 0) {
            if (SelectWork.unk_14[wk->char_id] == 1) {
                wk->unk_08F = 0x20;
            }
        } else {
            n--;
            wk->unk_08F = n;
            if (!(n & 4)) {
                wk->disp_on = 0;
            } else {
                wk->disp_on = 1;
            }
        }
        break;
        }
        break;
    }
}

extern u8 cursor_pos[];
extern u8 cursor_id_003CED50[][16];
f32 flSin(f32);
f32 flCos(f32);
void sel_item10_05(PLW *wk) {
    s16 t;
    f32 a;
    u8 c;

    switch (wk->routine_0) {
    case 0:
        if ((s32)SelectWork.unk_0A >= 0x6E) {
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->char_id))) {
                wk->disp_on = 0;
                Push_work(wk);
                break;
            }
            wk->acc_x = (s8)SelectWork.unk_0E[wk->char_id][0];
            wk->acc_y = (s8)SelectWork.unk_0E[wk->char_id][1];
            wk->unk_023 = cursor_id_003CED50[wk->acc_y][wk->acc_x];
            wk->pos3d_x = ((f32 *)cursor_pos)[wk->unk_023 * 3];
            wk->pos3d_y = ((f32 *)(cursor_pos + 4))[wk->unk_023 * 3];
            wk->pos3d_z = ((f32 *)(cursor_pos + 8))[wk->unk_023 * 3];
            wk->unk_070 = ((f32 *)cursor_pos)[wk->unk_023 * 3];
            wk->unk_074 = ((f32 *)(cursor_pos + 4))[wk->unk_023 * 3];
            if (wk->char_id == 1) {
                wk->pos3d_z = -13.185f;
            }
            if ((u8)wk->unk_021 == 0) {
                wk->disp_flags |= 0x21;
                wk->unk_078 = 0.0f;
                if (wk->char_id == 0) {
                    a = wk->unk_078;
                    wk->alpha = flSin(3.1415927f * a / 180.0f);
                } else {
                    a = wk->unk_078;
                    wk->alpha = flCos(3.1415927f * a / 180.0f);
                }
            } else {
                wk->disp_flags |= 0x401;
                if (wk->char_id == 0) {
                    wk->unk_078 = 0.0f;
                    a = wk->unk_078;
                    wk->color_r = flSin(3.1415927f * a / 180.0f);
                    a = wk->unk_078;
                    wk->color_g = 0.168f * flSin(3.1415927f * a / 180.0f);
                    a = wk->unk_078;
                    wk->color_b = 0.0f * flSin(3.1415927f * a / 180.0f);
                    wk->routine_2 = 0;
                } else {
                    wk->unk_078 = 90.0f;
                    a = wk->unk_078;
                    wk->color_r = 0.0f * flCos(3.1415927f * a / 180.0f);
                    a = wk->unk_078;
                    wk->color_g = 0.0f * flCos(3.1415927f * a / 180.0f);
                    a = wk->unk_078;
                    wk->color_b = 0.862f * flCos(3.1415927f * a / 180.0f);
                    wk->routine_2 = 1;
                    wk->timer = 5;
                }
                wk->pos3d_z -= 0.001f;
            }
            wk->routine_0 += 1;
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            if (wk->acc_x != (s8)SelectWork.unk_0E[wk->char_id][0] || wk->acc_y != (s8)SelectWork.unk_0E[wk->char_id][1]) {
                wk->acc_x = (s8)SelectWork.unk_0E[wk->char_id][0];
                wk->acc_y = (s8)SelectWork.unk_0E[wk->char_id][1];
                wk->unk_023 = cursor_id_003CED50[wk->acc_y][wk->acc_x];
                wk->unk_070 = ((f32 *)cursor_pos)[wk->unk_023 * 3];
                wk->unk_074 = ((f32 *)(cursor_pos + 4))[wk->unk_023 * 3];
                wk->unk_054 = wk->pos3d_x;
                wk->unk_058 = wk->pos3d_y;
                wk->timer2 = 1;
                wk->routine_1 += 1;
            }
            if (SelectWork.unk_14[wk->char_id] == 1) {
                wk->unk_08F = 0;
                wk->routine_1 = 2;
                wk->pos3d_x = wk->unk_070;
                wk->pos3d_y = wk->unk_074;
                wk->timer2 = 0;
            }
            break;
        case 1:
            if (wk->acc_x != (s8)SelectWork.unk_0E[wk->char_id][0] || wk->acc_y != (s8)SelectWork.unk_0E[wk->char_id][1]) {
                wk->pos3d_x = ((f32 *)cursor_pos)[wk->unk_023 * 3];
                wk->pos3d_y = ((f32 *)(cursor_pos + 4))[wk->unk_023 * 3];
                wk->acc_x = (s8)SelectWork.unk_0E[wk->char_id][0];
                wk->acc_y = (s8)SelectWork.unk_0E[wk->char_id][1];
                wk->unk_023 = cursor_id_003CED50[wk->acc_y][wk->acc_x];
                wk->unk_070 = ((f32 *)cursor_pos)[wk->unk_023 * 3];
                wk->unk_074 = ((f32 *)(cursor_pos + 4))[wk->unk_023 * 3];
                wk->unk_054 = wk->pos3d_x;
                wk->unk_058 = wk->pos3d_y;
                wk->timer2 = 1;
            } else if (wk->timer2 != 0) {
                t = wk->timer2 - 1;
                wk->timer2 = t;
                if (t <= 0) {
                    wk->routine_1 = 0;
                    wk->pos3d_x = wk->unk_070;
                    wk->pos3d_y = wk->unk_074;
                    wk->timer2 = 0;
                } else {
                    wk->pos3d_x += (f32)(2 << (1 - wk->timer2)) / 4.0f * (wk->unk_070 - wk->unk_054);
                    wk->pos3d_y += (f32)(2 << (1 - wk->timer2)) / 4.0f * (wk->unk_074 - wk->unk_058);
                }
            }
            if (SelectWork.unk_14[wk->char_id] == 1) {
                wk->unk_08F = 0;
                wk->routine_1 = 2;
                wk->pos3d_x = wk->unk_070;
                wk->pos3d_y = wk->unk_074;
                wk->timer2 = 0;
            }
            break;
        case 2:
            if (++(*(u8 *)&wk->unk_08F) > 0x20) {
                wk->routine_1 = 0;
                wk->disp_on = 1;
            } else if (!((u8)wk->unk_08F & 4)) {
                wk->disp_on = 0;
            } else {
                wk->disp_on = 1;
            }
            break;
        }
        switch (wk->routine_2) {
        case 0:
            if (wk->unk_078 >= 90.0f) {
                wk->timer = 10;
                wk->routine_2 += 1;
                wk->unk_078 = 90.0f;
            } else {
                wk->unk_078 += 18.0f;
            }
            break;
        case 1:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                wk->routine_2 += 1;
            }
            break;
        default:
            if (wk->unk_078 >= 180.0f) {
                wk->routine_2 = 0;
                wk->unk_078 = 0.0f;
            } else {
                wk->unk_078 += 18.0f;
            }
            break;
        }
        wk->alpha = flSin(3.1415927f * wk->unk_078 / 180.0f);
        if (wk->char_id == 0) {
            a = wk->unk_078;
            wk->color_r = flSin(3.1415927f * a / 180.0f);
            a = wk->unk_078;
            wk->color_g = 0.168f * flSin(3.1415927f * a / 180.0f);
            a = wk->unk_078;
            wk->color_b = 0.0f * flSin(3.1415927f * a / 180.0f);
        } else {
            a = wk->unk_078;
            wk->color_r = 0.0f * flSin(3.1415927f * a / 180.0f);
            a = wk->unk_078;
            wk->color_g = 0.0f * flSin(3.1415927f * a / 180.0f);
            a = wk->unk_078;
            wk->color_b = 0.862f * flSin(3.1415927f * a / 180.0f);
        }
        c = SelectWork.unk_14[wk->char_id];
        if (c == 0xFF) {
            wk->disp_on = 0;
        } else if (c == 0) {
            wk->disp_on = 1;
        }
        break;
    }
}

void sel_item10_06(PLW *wk) {
    s16 temp_v1;
    s32 temp_a2;
    s8 temp_a1;
    s8 temp_a3;
    s8 temp_a3_2;

    temp_a1 = wk->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x6E) {
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 15.0f;
            wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 15.0f;
            wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 15.0f;
            wk->disp_flags |= 1;
            wk->timer = 0xF;
            temp_a3 = wk->char_id;
            temp_a2 = 1 << temp_a3;
            if (!(SystemWork.unk_03B[0xC9] & temp_a2)) {
                wk->disp_on = 0;
                Push_work(wk);
                break;
            }
            wk->pos_fx_x = (s32) player_work[temp_a3].char_id;
            wk->disp_on = 1;
            wk->routine_0 += 1;
            break;
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            temp_v1 = wk->timer - 1;
            wk->timer = temp_v1;
            if ((s16) temp_v1 <= 0) {
                wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos1[wk->unk_023][2];
                wk->routine_1 += 1;
            } else {
                wk->pos3d_x += wk->unk_054;
                wk->pos3d_y += wk->unk_058;
                wk->pos3d_z += wk->unk_05C;
            }
            break;
        }
        temp_a3_2 = wk->char_id;
        if ((SelectWork.unk_14[temp_a3_2] == 0) && !(SelectWork.unk_08 & (1 << temp_a3_2))) {
            if (wk->pos_fx_x != player_work[temp_a3_2].char_id) {
                wk->pos_fx_x = player_work[temp_a3_2].char_id;
                wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
                wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 8.0f;
                wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 8.0f;
                wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 8.0f;
                wk->timer = 8;
                wk->routine_1 = 0;
            }
        }
        if (wk->pos_fx_x >= 0x30) {
            wk->disp_on = 0;
            break;
        }
        wk->disp_on = 1;
        break;
    }
}

extern f32 name_uv_tbl_003CEDD0[][2];
void sel_item10_07(PLW *wk) {
    s16 temp_v1;
    s8 temp_a3;
    s8 temp_a3_2;

    switch (wk->routine_0) {
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x6E) {
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 15.0f;
            wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 15.0f;
            wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 15.0f;
            wk->disp_flags |= 0x4001;
            wk->timer = 0xF;
            temp_a3 = wk->char_id;
            if (!(SystemWork.unk_03B[0xC9] & (1 << temp_a3))) {
                wk->disp_on = 0;
                Push_work(wk);
                break;
            }
            wk->pos_fx_x = (s32) player_work[temp_a3].char_id;
            *(f32 *)((u8 *)wk + 0x100) = name_uv_tbl_003CEDD0[wk->pos_fx_x][0];
            *(f32 *)((u8 *)wk + 0x104) = name_uv_tbl_003CEDD0[wk->pos_fx_x][1];
            wk->disp_on = 1;
            wk->routine_0 += 1;
            break;
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            temp_v1 = wk->timer - 1;
            wk->timer = temp_v1;
            if ((s16) temp_v1 <= 0) {
                wk->pos3d_x = sel_item10_pos1[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos1[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos1[wk->unk_023][2];
                wk->routine_1 += 1;
            } else {
                wk->pos3d_x += wk->unk_054;
                wk->pos3d_y += wk->unk_058;
                wk->pos3d_z += wk->unk_05C;
            }
            break;
        }
        temp_a3_2 = wk->char_id;
        if ((SelectWork.unk_14[temp_a3_2] == 0) && !(SelectWork.unk_08 & (1 << temp_a3_2))) {
            if (wk->pos_fx_x != player_work[temp_a3_2].char_id) {
                wk->pos_fx_x = player_work[temp_a3_2].char_id;
                *(f32 *)((u8 *)wk + 0x100) = name_uv_tbl_003CEDD0[wk->pos_fx_x][0];
                *(f32 *)((u8 *)wk + 0x104) = name_uv_tbl_003CEDD0[wk->pos_fx_x][1];
                wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
                wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
                wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
                wk->unk_054 = (sel_item10_pos1[wk->unk_023][0] - wk->pos3d_x) / 8.0f;
                wk->unk_058 = (sel_item10_pos1[wk->unk_023][1] - wk->pos3d_y) / 8.0f;
                wk->unk_05C = (sel_item10_pos1[wk->unk_023][2] - wk->pos3d_z) / 8.0f;
                wk->timer = 8;
                wk->routine_1 = 0;
            }
        }
        if (wk->pos_fx_x >= 0x30) {
            wk->disp_on = 0;
            break;
        }
        wk->disp_on = 1;
        break;
    }
}

void sel_item10_08(PLW *wk) {
    s32 s;
    s32 c;
    s32 m;
    f32 a;

    switch (wk->routine_0) {
    case 0:
        if ((s32)SelectWork.unk_0A >= 0x6E) {
            s = wk->char_id;
            c = (u8)wk->unk_021;
            if (c < SelectWork.unk_06[s]) {
                m = 1 << s;
                if ((SelectWork.unk_08 & m) || SelectWork.unk_14[s] == 0) {
                    if (!(m & (Sys->unk_03B[0xC8] | Sys->unk_03B[0xC9]))) {
                        wk->disp_on = 0;
                        Push_work(wk);
                        break;
                    }
                    wk->unk_023 = player_work[s].unk_518[(u8)c + 4];
                    wk->pos3d_x = ((f32 *)cursor_pos)[wk->unk_023 * 3];
                    wk->pos3d_y = ((f32 *)(cursor_pos + 4))[wk->unk_023 * 3];
                    if (wk->char_id == 0) {
                        wk->pos3d_z_bits = 0xC1532F1B;
                    } else {
                        wk->pos3d_z_bits = 0xC1533333;
                    }
                    wk->disp_flags |= 0x21;
                    wk->unk_070 = 0.0f;
                    if (wk->char_id == 0) {
                        a = wk->unk_070;
                        wk->alpha = flSin(3.1415927f * a / 180.0f);
                    } else {
                        a = wk->unk_070;
                        wk->alpha = flCos(3.1415927f * a / 180.0f);
                    }
                    wk->disp_on = 1;
                    wk->routine_0 += 1;
                }
            }
        }
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            wk->unk_070 += 4.0f;
            if (!(wk->unk_070 < 360.0f)) {
                wk->unk_070 -= 360.0f;
            }
            if (wk->char_id == 0) {
                a = wk->unk_070;
                wk->alpha = flSin(3.1415927f * a / 180.0f);
            } else {
                a = wk->unk_070;
                wk->alpha = flCos(3.1415927f * a / 180.0f);
            }
            break;
        }
        break;
    }
}

extern u8 *sel_item_grv[];
void sel_item10_09(PLW *wk) {
    s8 s;
    u8 id;
    u8 cur;
    u8 st;
    s8 c;

    switch (wk->routine_0) {
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x6E) {
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->char_id))) {
                wk->disp_on = 0;
                Push_work(wk);
                break;
            }
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->disp_flags |= 1;
            s = wk->char_id;
            wk->model_id = sel_item_grv[s][player_work[s].unk_518[0x14]];
            wk->model = model_work + 0x40;
            wk->disp_on = 1;
            wk->routine_0 += 1;
        }
        break;
    case 1:
        s = wk->char_id;
        id = wk->unk_021;
        cur = SelectWork.unk_06[s];
        if (id == cur) {
            st = SelectWork.unk_14[s];
            if (st == 0 && !(SelectWork.unk_09 & (1 << s))) {
                if (id == cur) {
                    c = player_work[s].char_id;
                    if (c == 0x31 || c == 0x33) {
                        wk->disp_on = 1;
                        break;
                    }
                }
                wk->disp_on = 0;
            } else if (st == 2 && !(SelectWork.unk_09 & (1 << s))) {
                wk->disp_on = 0;
            } else if (cur >= 3) {
                wk->disp_on = 0;
            } else if (st == 1) {
                wk->disp_on = 0;
            } else {
                wk->disp_on = 1;
            }
        } else if (id < cur) {
            st = SelectWork.unk_14[s];
            if (st == 0 && !(SelectWork.unk_09 & (1 << s))) {
                if (id == cur) {
                    c = player_work[s].char_id;
                    if (c == 0x31 || c == 0x33) {
                        wk->disp_on = 1;
                        break;
                    }
                }
                wk->disp_on = 0;
            } else if (st == 2) {
                wk->disp_on = 0;
            } else if (cur >= 3) {
                wk->disp_on = 0;
            } else if (SelectWork.unk_09 & (1 << s)) {
                wk->disp_on = 0;
            } else if (SelectWork.unk_08 & (1 << s)) {
                wk->disp_on = 0;
            } else if (st == 3) {
                wk->disp_on = 0;
            } else if (st == 1) {
                wk->disp_on = 0;
            } else {
                wk->disp_on = 1;
            }
        } else {
            wk->disp_on = 1;
        }
        break;
    }
}

extern u8 sel_window_status[2];
extern u8 cursor_id_003CED50[][16];
void sel_item10_10(PLW *wk) {
    s16 t;
    s8 s;
    u8 id;

    switch (wk->routine_0) {
    case 0:
        if (!(SystemWork.unk_03B[0xC9] & (1 << wk->char_id))) {
            wk->disp_on = 0;
            Push_work(wk);
            break;
        }
        sel_window_status[wk->char_id] = 0;
        wk->routine_0 += 1;
        break;
    case 1:
        s = wk->char_id;
        id = cursor_id_003CED50[(s8)SelectWork.unk_0E[s][1]][(s8)SelectWork.unk_0E[s][0]];
        if (id == 0x31 || id == 0x33) {
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->scale_x = 1.0f;
            wk->scale_y = 0.0f;
            wk->scale_z = 1.0f;
            wk->disp_flags |= 0x11;
            wk->timer = 0xA;
            wk->disp_on = 1;
            wk->routine_0 += 1;
        }
        break;
    case 2:
        switch (wk->routine_1) {
        case 0:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                wk->routine_1 += 1;
                wk->scale_y = 1.0f;
                sel_window_status[wk->char_id] = 1;
            } else {
                wk->scale_y += 0.1f;
            }
            break;
        case 1:
            if (sel_window_status[wk->char_id] == 2) {
                wk->routine_1 += 1;
                wk->timer = 0xA;
            }
            break;
        case 2:
            t = wk->timer - 1;
            wk->timer = t;
            if (t <= 0) {
                wk->routine_1 += 1;
                wk->scale_y = 0.0f;
                sel_window_status[wk->char_id] = 0;
            } else {
                wk->scale_y -= 0.1f;
            }
            break;
        case 3:
            s = wk->char_id;
            id = cursor_id_003CED50[(s8)SelectWork.unk_0E[s][1]][(s8)SelectWork.unk_0E[s][0]];
            if ((id == 0x31 || id == 0x33) && !(SelectWork.unk_08 & (1 << s))) {
                wk->timer = 0xA;
                wk->routine_1 = 0;
            }
            break;
        }
        break;
    }
}

extern u8 cursor_pos[];
void sel_item10_11(PLW *wk) {
    s16 t;
    s8 s;
    u8 id;

    switch (wk->routine_0) {
    case 0:
        if (!(SystemWork.unk_03B[0xC9] & (1 << wk->char_id))) {
            wk->disp_on = 0;
            Push_work(wk);
            break;
        }
        wk->routine_0 += 1;
        break;
    case 1:
        if (sel_window_status[wk->char_id] == 1) {
            wk->pos3d_x = sel_item10_pos0[wk->unk_023][0];
            wk->pos3d_y = sel_item10_pos0[wk->unk_023][1];
            wk->pos3d_z = sel_item10_pos0[wk->unk_023][2];
            wk->disp_flags |= 1;
            wk->model_id = (cursor_pos + 0x26E + (u8)wk->unk_021)[SelectWork.unk_06[wk->char_id] * 2];
            wk->model = model_work + 0x40;
            wk->disp_on = 1;
            wk->routine_0 += 1;
        }
        break;
    case 2:
        switch (wk->routine_1) {
        case 0:
            if (SelectWork.unk_08 & (1 << wk->char_id)) {
                wk->routine_1 += 1;
                wk->timer = 8;
                wk->timer2 = 4;
            }
            break;
        case 1:
            t = wk->timer2 - 1;
            wk->timer2 = t;
            if (t <= 0) {
                wk->disp_on ^= 1;
                t = wk->timer - 1;
                wk->timer = t;
                if (t <= 0) {
                    wk->routine_1 += 1;
                    wk->disp_on = 0;
                    sel_window_status[wk->char_id] = 2;
                }
                wk->timer2 = 4;
            }
            break;
        }
        s = wk->char_id;
        id = cursor_id_003CED50[(s8)SelectWork.unk_0E[s][1]][(s8)SelectWork.unk_0E[s][0]];
        if (id != 0x31 && id != 0x33) {
            wk->disp_on = 0;
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            sel_window_status[wk->char_id] = 2;
        }
        break;
    }
}

extern s32 cursor_point[][2];
void sel_item10_12(PLW *wk) {
    s16 t;

    switch (wk->routine_0) {
    case 0:
        if ((s32)SelectWork.unk_0A < 0x6E) {
            break;
        }
        if (!(SystemWork.unk_03B[0xC9] & (1 << wk->char_id))) {
            wk->disp_on = 0;
            Push_work(wk);
            break;
        }
        if (wk->char_id == 0) {
            wk->pos3d_z = -13.15f;
        } else {
            wk->pos3d_z = -13.18f;
        }
        wk->disp_flags |= 0x401;
        wk->routine_0 += 1;
        wk->color_r = p_col_tbl[wk->char_id * 4 + 0][0];
        wk->color_g = p_col_tbl[wk->char_id * 4 + 0][1];
        wk->color_b = p_col_tbl[wk->char_id * 4 + 0][2];
        wk->timer = 0;
        wk->routine_1 = 0;
        wk->disp_on = 1;
    case 1:
        wk->pos3d_x = (f32)(cursor_point[wk->char_id][0] * 3696875 - 1119700000) / 100000000.0f;
        wk->pos3d_y = (f32)(cursor_point[wk->char_id][1] * 3696875 - 1168700000) / 100000000.0f;
        switch (wk->routine_1) {
        case 0:
            t = wk->timer + 1;
            wk->timer = t;
            if (t >= 8) {
                wk->color_r = p_col_tbl[wk->char_id * 4 + 1][0];
                wk->color_g = p_col_tbl[wk->char_id * 4 + 1][1];
                wk->color_b = p_col_tbl[wk->char_id * 4 + 1][2];
                wk->routine_1 += 1;
                wk->timer = 0;
            } else {
                wk->color_r = p_col_tbl[wk->char_id * 4 + 0][0] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 1][0] - p_col_tbl[wk->char_id * 4 + 0][0]) / 8.0f);
                wk->color_g = p_col_tbl[wk->char_id * 4 + 0][1] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 1][1] - p_col_tbl[wk->char_id * 4 + 0][1]) / 8.0f);
                wk->color_b = p_col_tbl[wk->char_id * 4 + 0][2] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 1][2] - p_col_tbl[wk->char_id * 4 + 0][2]) / 8.0f);
            }
            break;
        case 1:
            t = wk->timer + 1;
            wk->timer = t;
            if (t >= 12) {
                wk->color_r = p_col_tbl[wk->char_id * 4 + 2][0];
                wk->color_g = p_col_tbl[wk->char_id * 4 + 2][1];
                wk->color_b = p_col_tbl[wk->char_id * 4 + 2][2];
                wk->routine_1 += 1;
                wk->timer = 0;
            } else {
                wk->color_r = p_col_tbl[wk->char_id * 4 + 1][0] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 2][0] - p_col_tbl[wk->char_id * 4 + 1][0]) / 12.0f);
                wk->color_g = p_col_tbl[wk->char_id * 4 + 1][1] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 2][1] - p_col_tbl[wk->char_id * 4 + 1][1]) / 12.0f);
                wk->color_b = p_col_tbl[wk->char_id * 4 + 1][2] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 2][2] - p_col_tbl[wk->char_id * 4 + 1][2]) / 12.0f);
            }
            break;
        case 2:
            t = wk->timer + 1;
            wk->timer = t;
            if (t >= 24) {
                wk->routine_1 += 1;
                wk->timer = 0;
            }
            break;
        case 3:
            t = wk->timer + 1;
            wk->timer = t;
            if (t >= 10) {
                wk->color_r = p_col_tbl[wk->char_id * 4 + 3][0];
                wk->color_g = p_col_tbl[wk->char_id * 4 + 3][1];
                wk->color_b = p_col_tbl[wk->char_id * 4 + 3][2];
                wk->routine_1 = 0;
                wk->timer = 0;
            } else {
                wk->color_r = p_col_tbl[wk->char_id * 4 + 2][0] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 3][0] - p_col_tbl[wk->char_id * 4 + 2][0]) / 10.0f);
                wk->color_g = p_col_tbl[wk->char_id * 4 + 2][1] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 3][1] - p_col_tbl[wk->char_id * 4 + 2][1]) / 10.0f);
                wk->color_b = p_col_tbl[wk->char_id * 4 + 2][2] + wk->timer * ((p_col_tbl[wk->char_id * 4 + 3][2] - p_col_tbl[wk->char_id * 4 + 2][2]) / 10.0f);
            }
            break;
        }
        break;
    }
}
