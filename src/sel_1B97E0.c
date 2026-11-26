#include "common.h"
#include "plw.h"
#include "m2c.h"

void sel_item00(PLW *wk);
extern u8 model_work[];
s32 sel_item00_set(void);
s32 sel_item00_set(void) {
    s32 var_s0;
    void *temp_v0;

    var_s0 = 2;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, u8 **, 0x10) = (u8 *)sel_item00;
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
        M2C_FIELD(temp_v0, s16 *, 0x88) = var_s0;
        var_s0 -= 1;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x60);
        if (var_s0 >= 0) {
            goto loop_1;
        }
    }
    return (s32) temp_v0;
}

extern u8 model_work[];
void sel_item00(PLW *wk);
void net_item00_set();
void net_item00_set(void) {
    PLW *temp_v0;
    PLW *temp_v0_2;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))sel_item00;
        temp_v0->unk_020 = 0;
        temp_v0->unk_088 = 0;
        temp_v0->unk_02C = (void *) (model_work + 0x60);
        temp_v0_2 = (void *) (Pull_work(0, 5, 0));
        if (temp_v0_2 != 0) {
            temp_v0_2->move = (void (*)(PLW *))sel_item00;
            temp_v0_2->unk_020 = 3;
            temp_v0_2->unk_088 = 1;
            temp_v0_2->unk_02C = (void *) (model_work + 0x60);
        }
    }
}

void sel_item01(PLW *wk);
extern u8 sel_item01_data[];
void sel_item01_set(void);
void sel_item01_set(void) {
    s32 i;
    u8 *p;
    void *temp_v0;

    i = 0;
    p = sel_item01_data;
    while (i < 0x47) {
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sel_item01;
        i += 1;
        M2C_FIELD(temp_v0, u8 *, 0x22) = p[0];
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s8) M2C_FIELD(temp_v0, u8 *, 0x22);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, u8 *, 0x20) = p[1];
        M2C_FIELD(temp_v0, u8 *, 0x21) = p[2];
        M2C_FIELD(temp_v0, u8 *, 0x23) = p[3];
        M2C_FIELD(temp_v0, u8 *, 1) = p[4];
        M2C_FIELD(temp_v0, u8 *, 0x25) = p[5];
        p += 8;
    }
}

extern u8 model_work[];
void sel_item02(PLW *wk);
extern u8 sel_item02_data0[];
extern u8 sel_item02_data1[];

void sel_item02_set(void) {
    s32 i;
    s32 count;
    u8 *data;
    u8 *w;

    if (Sys->unk_137[2] == 0) {
        data = sel_item02_data0;
        count = 0xA;
    } else {
        data = sel_item02_data1;
        count = 0xC;
    }
    for (i = 0; i < count; i++) {
        w = (u8 *)Pull_work(0, 5, 1);
        if (w == 0) {
            break;
        }
        *(void **)(w + 0x10) = (void *)sel_item02;
        w[0x22] = data[0];
        *(s16 *)(w + 0x88) = (s16)(s8)w[0x22];
        *(u8 **)(w + 0x2C) = model_work + 0x40;
        w[0x20] = data[1];
        w[0x21] = data[2];
        w[1] = data[3];
        data += 4;
    }
}


void sel_item03(PLW *wk);
void sel_item03_set(void);
void sel_item03_set(void) {
    int var_s0;
    void *temp_v0;

    for (var_s0 = 0; var_s0 < 4; var_s0++) {
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sel_item03;
        if (var_s0 < 2) {
            M2C_FIELD(temp_v0, s16 *, 0x88) = 0x12;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
        } else {
            M2C_FIELD(temp_v0, s16 *, 0x88) = 0x67;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
        }
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
    }
}

void sel_item04(PLW *wk);
extern u8 sel_item04_data[];
void sel_item04_set(void);
void sel_item04_set(void) {
    s32 var_s0;
    u8 *var_s1;
    u8 temp_a0;
    void *temp_v0;

    var_s1 = sel_item04_data;
    for (var_s0 = 0; var_s0 < 6;) {
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sel_item04;
        var_s0 += 1;
        M2C_FIELD(temp_v0, u8 *, 0x22) = (u8) M2C_FIELD(var_s1, u8 *, 0);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) (s8) M2C_FIELD(temp_v0, u8 *, 0x22);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, u8 *, 0x20) = (u8) M2C_FIELD(var_s1, u8 *, 1);
        M2C_FIELD(temp_v0, u8 *, 0x21) = (u8) M2C_FIELD(var_s1, u8 *, 2);
        temp_a0 = M2C_FIELD(var_s1, u8 *, 3);
        var_s1 += 4;
        M2C_FIELD(temp_v0, u8 *, 1) = temp_a0;
    }
}

extern u8 sel_item14_data[];
void sel_item14_set(void);
void sel_item14_set(void) {
    s32 var_s0;
    u8 *var_s1;
    u8 temp_a0;
    void *temp_v0;

    var_s1 = sel_item14_data;
    for (var_s0 = 0; var_s0 < 4;) {
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sel_item04;
        var_s0 += 1;
        M2C_FIELD(temp_v0, u8 *, 0x22) = (u8) M2C_FIELD(var_s1, u8 *, 0);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) (s8) M2C_FIELD(temp_v0, u8 *, 0x22);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, u8 *, 0x20) = (u8) M2C_FIELD(var_s1, u8 *, 1);
        M2C_FIELD(temp_v0, u8 *, 0x21) = (u8) M2C_FIELD(var_s1, u8 *, 2);
        temp_a0 = M2C_FIELD(var_s1, u8 *, 3);
        var_s1 += 4;
        M2C_FIELD(temp_v0, u8 *, 1) = temp_a0;
    }
}

extern u8 sel_item05_data[];
extern u8 sel_item05[];
void sel_item05_set(void);
void sel_item05_set(void) {
    s32 var_s0;
    u8 *var_s1;
    u8 temp_a0;
    void *temp_v0;

    var_s1 = sel_item05_data;
    for (var_s0 = 0; var_s0 < 3;) {
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sel_item05;
        var_s0 += 1;
        M2C_FIELD(temp_v0, u8 *, 0x22) = (u8) M2C_FIELD(var_s1, u8 *, 0);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) (s8) M2C_FIELD(temp_v0, u8 *, 0x22);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, u8 *, 0x20) = (u8) M2C_FIELD(var_s1, u8 *, 1);
        M2C_FIELD(temp_v0, u8 *, 0x21) = (u8) M2C_FIELD(var_s1, u8 *, 2);
        temp_a0 = M2C_FIELD(var_s1, u8 *, 3);
        var_s1 += 4;
        M2C_FIELD(temp_v0, u8 *, 1) = temp_a0;
    }
}

extern u8 sel_item00_obj[];
extern s8 sel_fade_tbl__144[];extern f32 flSin(f32);
void sel_item00(PLW *wk)
{
    u8 n;
    switch (wk->unk_004) {
    case 0:
        wk->unk_004++;
        wk->unk_002 = 1;
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_08F = 0;
        wk->unk_023 = 0;
        wk->acc_y = 0;

        switch (wk->unk_020) {
        case 1:
            wk->disp_flags = 0x20;
            wk->alpha = 1.0f;
            wk->timer2 = 1;
            break;
        case 2:
            wk->disp_flags = 0x20;
            wk->alpha = 0.5f;
            wk->timer = 4;
            wk->unk_038 -= 0.05f;
            break;
        }

        wk->disp_flags |= 0x400;
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_z = 1.0f;

        if (wk->unk_020 == 0) {
            wk->disp_flags |= 1;
            wk->unk_030 = -4.963f;
            wk->unk_034 = -14.49f;
            wk->unk_038 = -1000.0f;
        } else if (wk->unk_020 < 8) {
            wk->disp_flags |= 1;
            wk->unk_030 = -4.963f;
            wk->unk_034 = -446.16f;
            wk->unk_038 = -999.0f;
        }
        break;

    case 1:
        switch (wk->unk_020) {
        case 1:
        case 2:
            if (++wk->timer >= 7) {
                wk->timer = 0;
                if (++wk->timer2 >= 60) {
                    wk->timer2 = 0;
                }
                wk->unk_023 =
                    sel_item00_obj[wk->unk_020] +
                    wk->timer2 % 6;
                wk->unk_088 = wk->unk_023;
                wk->unk_02C = model_work + 0x60;
            }
            break;
        case 3:
            if (++wk->timer >= 8) {
                wk->timer = 0;
                if (++wk->timer2 >= 60) {
                    wk->timer2 = 0;
                }
                wk->unk_023 =
                    sel_item00_obj[wk->unk_020] +
                    wk->timer2 % 6;
                wk->unk_088 = wk->unk_023;
                wk->unk_02C = model_work + 0x60;
            }
            break;
        }

        wk->acc_y += sel_fade_tbl__144[(u8)wk->unk_08F];
        if (wk->acc_y >= 90) {
            n = ((u8 *)wk)[0x8F];
            n++;
            wk->unk_08F = n;
            if (n >= 15) {
                wk->unk_08F = 0;
            }
            wk->acc_y = 0;
        }
        wk->scale_y =
            wk->scale_x =
                0.9f + 0.1f * flSin(3.1415927f *
                    (4.0f * (f32)wk->acc_y) / 180.0f);
        wk->scale_z = wk->scale_x;
        break;

    case 2:
        break;
    }
}

extern SELECT_WORK SelectWork;
extern SYS SystemWork;
void Push_work(PLW *wk);
u32 Rnd(void);
extern f32 sel_item01_pos0[][3];
extern f32 sel_item01_pos1[][3];
extern f32 sel_item01_rot[][3];
extern u8 sel_item01_wtime[];
extern f32 sel_item01_uv[];
extern f32 noise_uv_tbl[][2];
extern u8 *sel_mode_kind_tbl[];
extern s8 CS_net_Tomodachi[][20];
void sel_item01(PLW *wk) {
    struct vec3 { f32 x, y, z; };
    u8 n;

    switch (wk->unk_004) {
    case 0:
        wk->unk_030 = sel_item01_pos0[(u8)wk->unk_021][0];
        wk->unk_034 = sel_item01_pos0[(u8)wk->unk_021][1];
        wk->unk_038 = sel_item01_pos0[(u8)wk->unk_021][2];
        switch (wk->unk_020) {
        case 0:
            if (SelectWork.unk_0A < 0x46) {
                return;
            }
            wk->unk_054 = (sel_item01_pos1[(u8)wk->unk_021][0] - sel_item01_pos0[(u8)wk->unk_021][0]) / 30.0f;
            wk->unk_058 = (sel_item01_pos1[(u8)wk->unk_021][1] - sel_item01_pos0[(u8)wk->unk_021][1]) / 30.0f;
            wk->unk_05C = (sel_item01_pos1[(u8)wk->unk_021][2] - sel_item01_pos0[(u8)wk->unk_021][2]) / 30.0f;
            wk->unk_07C = sel_item01_rot[(u8)wk->unk_021][0];
            if (wk->unk_07C != 0.0f) {
                wk->disp_flags |= 2;
            }
            wk->unk_080 = sel_item01_rot[(u8)wk->unk_021][1];
            if (wk->unk_080 != 0.0f) {
                wk->disp_flags |= 4;
            }
            wk->unk_084 = sel_item01_rot[(u8)wk->unk_021][2];
            if (wk->unk_084 != 0.0f) {
                wk->disp_flags |= 8;
            }
            wk->disp_flags |= 1;
            wk->disp_flags |= 0x400;
            wk->scale_x = 0.0f;
            wk->scale_y = 0.0f;
            wk->scale_z = 0.0f;
            wk->timer = 0x1E;
            wk->unk_002 = 1;
            break;
        case 1:
            if (SelectWork.unk_0A < 0x46) {
                return;
            }
            wk->unk_054 = (sel_item01_pos1[(u8)wk->unk_021][0] - sel_item01_pos0[(u8)wk->unk_021][0]) / 30.0f;
            wk->unk_058 = (sel_item01_pos1[(u8)wk->unk_021][1] - sel_item01_pos0[(u8)wk->unk_021][1]) / 30.0f;
            wk->unk_05C = (sel_item01_pos1[(u8)wk->unk_021][2] - sel_item01_pos0[(u8)wk->unk_021][2]) / 30.0f;
            wk->disp_flags |= 1;
            wk->disp_flags |= 0x10;
            wk->unk_048 = 1.0f;
            wk->unk_04C = 0.0f;
            wk->unk_050 = 1.0f;
            wk->acc_y = 0x12;
            wk->acc_x = player_work[wk->unk_001].unk_518[0x14];
            wk->unk_088 = 0x5D;
            wk->unk_02C = model_work + 0x40;
            wk->disp_flags |= 0x4000;
            M2C_FIELD(wk, f32 *, 0x100) = 0.0f;
            M2C_FIELD(wk, f32 *, 0x104) = 0.0f;
            wk->timer2 = sel_item01_wtime[wk->unk_023];
            wk->timer = 0x1E;
            wk->vel_y = (Rnd() & 0x78) + 0x1E;
            wk->unk_08F = 0;
            wk->unk_002 = 1;
            break;
        case 2:
            if (SelectWork.unk_0A < 0x78) {
                return;
            }
            wk->disp_flags |= 1;
            wk->disp_flags |= 0x10;
            wk->unk_048 = 1.0f;
            wk->unk_04C = 0.0f;
            wk->unk_050 = 1.0f;
            wk->timer = 0x45;
            wk->unk_002 = 1;
            break;
        case 3:
            if (SelectWork.unk_0A < 0x78) {
                return;
            }
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->unk_001))) {
                wk->unk_002 = 0;
                Push_work(wk);
                return;
            }
            wk->disp_flags |= 1;
            wk->disp_flags |= 0x10;
            wk->unk_048 = 1.0f;
            wk->unk_04C = 0.0f;
            wk->unk_050 = 1.0f;
            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
            wk->timer = sel_item01_wtime[wk->unk_023];
            if (wk->unk_023 == 6 || wk->unk_023 == 7) {
                switch (wk->unk_025) {
                case 0:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                    break;
                case 1:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                    break;
                case 2:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                    break;
                case 3:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                    break;
                case 4:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                    break;
                case 5:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                    break;
                case 6:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                    break;
                case 7:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                    break;
                case 8:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                    break;
                case 9:
                    wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                    break;
                }
            } else {
                wk->unk_002 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
            }
            break;
        case 4:
            if (SelectWork.unk_0A < 0x82) {
                return;
            }
            wk->disp_flags |= 0x4000;
            M2C_FIELD(wk, f32 *, 0x100) = 0.0f;
            M2C_FIELD(wk, f32 *, 0x104) = 0.0f;
            if (wk->unk_022 == 0x14) {
                wk->unk_001 = 0;
            } else {
                wk->unk_001 = 1;
            }
            wk->timer2 = 0;
            wk->unk_054 = (sel_item01_pos1[(u8)wk->unk_021][0] - sel_item01_pos0[(u8)wk->unk_021][0]) / 10.0f;
            wk->unk_058 = (sel_item01_pos1[(u8)wk->unk_021][1] - sel_item01_pos0[(u8)wk->unk_021][1]) / 10.0f;
            wk->unk_05C = (sel_item01_pos1[(u8)wk->unk_021][2] - sel_item01_pos0[(u8)wk->unk_021][2]) / 10.0f;
            wk->disp_flags |= 1;
            wk->timer = 10;
            wk->unk_002 = 1;
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->unk_001))) {
                wk->unk_002 = 0;
                Push_work(wk);
                return;
            }
            break;
        case 5:
            if (SelectWork.unk_0A < 0x82) {
                return;
            }
            wk->unk_054 = (sel_item01_pos1[(u8)wk->unk_021][0] - sel_item01_pos0[(u8)wk->unk_021][0]) / 10.0f;
            wk->unk_058 = (sel_item01_pos1[(u8)wk->unk_021][1] - sel_item01_pos0[(u8)wk->unk_021][1]) / 10.0f;
            wk->unk_05C = (sel_item01_pos1[(u8)wk->unk_021][2] - sel_item01_pos0[(u8)wk->unk_021][2]) / 10.0f;
            wk->disp_flags |= 1;
            wk->timer = 10;
            wk->unk_002 = 1;
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->unk_001))) {
                wk->unk_002 = 0;
                Push_work(wk);
                return;
            }
            break;
        case 6:
            if (wk->unk_001 != 0) {
                wk->disp_flags |= 9;
                wk->unk_084 = 180.0f;
            }
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->unk_001))) {
                wk->unk_002 = 0;
                Push_work(wk);
                return;
            }
            break;
        }
        wk->unk_004++;
        break;
    case 1:
        switch (wk->unk_020) {
        case 0:
        case 1:
            switch (wk->unk_005) {
            case 0x0:
                if (--wk->timer <= 0) {
                    wk->unk_005++;
                    wk->unk_030 = sel_item01_pos1[(u8)wk->unk_021][0];
                    wk->unk_034 = sel_item01_pos1[(u8)wk->unk_021][1];
                    wk->unk_038 = sel_item01_pos1[(u8)wk->unk_021][2];
                    wk->disp_flags &= ~0x10;
                    if (wk->unk_020 == 1) {
                        wk->unk_005 = 0x62;
                    }
                    if (!(SystemWork.unk_03B[0xC9] & (1 << wk->unk_001))) {
                        wk->unk_005 = 0x63;
                    }
                } else {
                    wk->unk_030 += wk->unk_054;
                    wk->unk_034 += wk->unk_058;
                    wk->unk_038 += wk->unk_05C;
                    if (wk->disp_flags & 0x10) {
                        if (wk->timer2 <= 0) {
                            wk->unk_04C += 0.25f;
                            if (wk->unk_04C >= 1.0f) {
                                wk->unk_04C = 1.0f;
                                wk->disp_flags &= ~0x10;
                            }
                        } else {
                            wk->timer2--;
                        }
                    }
                }
                break;
            case 0x1:
                if (SelectWork.unk_08 & (1 << wk->unk_001)) {
                    wk->unk_005++;
                    wk->timer = 8;
                    wk->scale_x = 1.0f;
                    wk->scale_y = 1.0f;
                    wk->scale_z = 1.0f;
                }
                break;
            case 0x2:
                if (--wk->timer <= 0) {
                    wk->unk_005++;
                    wk->timer = 0x14;
                }
                break;
            case 0x3:
                if (--wk->timer <= 0) {
                    wk->unk_005++;
                    wk->scale_x = 0.0f;
                    wk->scale_y = 0.0f;
                    wk->scale_z = 0.0f;
                } else {
                    wk->scale_x -= 0.05f;
                    wk->scale_y -= 0.05f;
                    wk->scale_z -= 0.05f;
                }
                break;
            case 0x62:
                if (wk->acc_x != player_work[wk->unk_001].unk_518[0x14]) {
                    wk->acc_x = player_work[wk->unk_001].unk_518[0x14];
                    wk->acc_y = 8;
                    wk->disp_flags |= 0x4000;
                    wk->unk_088 = 0x5D;
                    wk->unk_02C = model_work + 0x40;
                } else {
                    n = ((u8 *)wk)[0x8F];
                    n++;
                    wk->unk_08F = n;
                    if (n > wk->vel_y) {
                        if (wk->unk_025 == 0) {
                            wk->vel_y = (Rnd() & 0x87) + 0x50;
                            wk->unk_08F = 0;
                            wk->acc_y = 8;
                            wk->disp_flags |= 0x4000;
                            wk->unk_088 = 0x5D;
                            wk->unk_02C = model_work + 0x40;
                        }
                    }
                }
                break;
            }
            if (wk->unk_020 == 1) {
                if (wk->acc_y != 0) {
                    if (--wk->acc_y <= 0) {
                        wk->acc_y = 0;
                        wk->unk_088 = wk->unk_022;
                        wk->unk_02C = model_work + 0x40;
                        wk->disp_flags &= ~0x4000;
                        M2C_FIELD(wk, f32 *, 0x100) = 0.0f;
                        M2C_FIELD(wk, f32 *, 0x104) = 0.0f;
                    } else {
                        M2C_FIELD(wk, f32 *, 0x100) = noise_uv_tbl[SelectWork.unk_0A & 3][0];
                        M2C_FIELD(wk, f32 *, 0x104) = noise_uv_tbl[SelectWork.unk_0A & 3][1];
                    }
                }
            }
            break;
        case 2:
            switch (wk->unk_005) {
            case 0:
                wk->unk_04C += 0.125f;
                if (wk->unk_04C >= 1.0f) {
                    wk->unk_04C = 1.0f;
                    wk->unk_005++;
                    wk->disp_flags &= ~0x10;
                    if (wk->unk_020 == 3) {
                        wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                        if (wk->unk_023 == 6 || wk->unk_023 == 7) {
                            switch (wk->unk_025) {
                            case 0:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                                break;
                            case 1:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                                break;
                            case 2:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                                break;
                            case 3:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                                break;
                            case 4:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                                break;
                            case 5:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                                break;
                            case 6:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                                break;
                            case 7:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                                break;
                            case 8:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                                break;
                            case 9:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                                break;
                            }
                        } else {
                            wk->unk_002 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        }
                    }
                }
                break;
            default:
                if (wk->unk_020 == 3) {
                    if (wk->unk_023 != player_work[wk->unk_001].unk_518[0x14]) {
                        wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                        if (wk->unk_023 == 6 || wk->unk_023 == 7) {
                            switch (wk->unk_025) {
                            case 0:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                                break;
                            case 1:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                                break;
                            case 2:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                                break;
                            case 3:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                                break;
                            case 4:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                                break;
                            case 5:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                                break;
                            case 6:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                                break;
                            case 7:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                                break;
                            case 8:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                                break;
                            case 9:
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                                break;
                            }
                        } else {
                            wk->unk_002 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        }
                    }
                }
                break;
            }
            break;
        case 3:
            switch (wk->unk_005) {
            case 0:
                wk->unk_04C += 0.125f;
                if (wk->unk_04C >= 1.0f) {
                    wk->unk_04C = 1.0f;
                    wk->unk_005++;
                    wk->disp_flags &= ~0x10;
                    wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                    if (wk->unk_023 == 6 || wk->unk_023 == 7) {
                        switch (wk->unk_025) {
                        case 0:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            break;
                        case 1:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            break;
                        case 2:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            break;
                        case 3:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            break;
                        case 4:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            break;
                        case 5:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            break;
                        case 6:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            break;
                        case 7:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            break;
                        case 8:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            break;
                        case 9:
                            wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            break;
                        }
                    } else {
                        wk->unk_002 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                    }
                }
                break;
            default:
                if (wk->unk_023 != player_work[wk->unk_001].unk_518[0x14]) {
                    if ((wk->unk_023 == 6 && player_work[wk->unk_001].unk_518[0x14] == 7) || (wk->unk_023 == 7 && player_work[wk->unk_001].unk_518[0x14] == 6)) {
                        switch (wk->unk_025) {
                        case 0:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            break;
                        case 1:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            break;
                        case 2:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            break;
                        case 3:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            break;
                        case 4:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            break;
                        case 5:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            break;
                        case 6:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            break;
                        case 7:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            break;
                        case 8:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            break;
                        case 9:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            break;
                        }
                    } else if ((wk->unk_023 == 6 && player_work[wk->unk_001].unk_518[0x14] != 7) || (wk->unk_023 == 7 && player_work[wk->unk_001].unk_518[0x14] != 6)) {
                        switch (wk->unk_025) {
                        case 0:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            break;
                        case 1:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            break;
                        case 2:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            break;
                        case 3:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            break;
                        case 4:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            break;
                        case 5:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            break;
                        case 6:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            break;
                        case 7:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            break;
                        case 8:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            break;
                        case 9:
                            wk->unk_04C = wk->unk_074 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            wk->acc_y = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            break;
                        }
                        wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                        wk->unk_058 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        wk->acc_y |= sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                    } else if ((wk->unk_023 == 0 && player_work[wk->unk_001].unk_518[0x14] == 7) || (wk->unk_023 == 5 && player_work[wk->unk_001].unk_518[0x14] == 6)) {
                        wk->unk_04C = wk->unk_074 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        wk->acc_y = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                        switch (wk->unk_025) {
                        case 0:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                            break;
                        case 1:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                            break;
                        case 2:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                            break;
                        case 3:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                            break;
                        case 4:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                            break;
                        case 5:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                            break;
                        case 6:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                            break;
                        case 7:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                            break;
                        case 8:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                            break;
                        case 9:
                            wk->unk_058 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            wk->acc_y |= CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                            break;
                        }
                    } else {
                        wk->unk_04C = wk->unk_074 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        wk->acc_y = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        wk->unk_023 = player_work[wk->unk_001].unk_518[0x14];
                        wk->unk_058 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        wk->acc_y |= sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                    }
                    wk->unk_002 = wk->acc_y;
                    if (wk->unk_002 != 0) {
                        wk->unk_006++;
                        wk->disp_flags |= 0x10;
                        wk->timer2 = 8;
                    } else {
                        wk->disp_flags &= ~0x10;
                    }
                }
                if (wk->timer2 != 0) {
                    if (--wk->timer2 <= 0) {
                        if (wk->unk_023 == 6 || wk->unk_023 == 7) {
                            switch (wk->unk_025) {
                            case 0:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xB];
                                break;
                            case 1:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xF];
                                break;
                            case 2:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x12];
                                break;
                            case 3:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xA];
                                break;
                            case 4:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x11];
                                break;
                            case 5:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xC];
                                break;
                            case 6:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x13];
                                break;
                            case 7:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0x10];
                                break;
                            case 8:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xE];
                                break;
                            case 9:
                                wk->unk_04C = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                                wk->unk_002 = CS_net_Tomodachi[wk->unk_023 + 0x4A][0xD];
                                break;
                            }
                        } else {
                            wk->unk_04C = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                            wk->unk_002 = sel_mode_kind_tbl[wk->unk_025][wk->unk_023];
                        }
                        wk->disp_flags &= ~0x10;
                        wk->unk_006 = 0;
                    } else {
                        wk->unk_04C += (wk->unk_058 - wk->unk_074) / 8.0f;
                    }
                }
                break;
            }
            break;
        case 4:
        case 5:
            switch (wk->unk_005) {
            case 0:
                if (--wk->timer <= 0) {
                    wk->unk_005++;
                    wk->unk_030 = sel_item01_pos1[(u8)wk->unk_021][0];
                    wk->unk_034 = sel_item01_pos1[(u8)wk->unk_021][1];
                    wk->unk_038 = sel_item01_pos1[(u8)wk->unk_021][2];
                } else {
                    wk->unk_030 += wk->unk_054;
                    wk->unk_034 += wk->unk_058;
                    wk->unk_038 += wk->unk_05C;
                }
                break;
            }
            if (wk->timer2 != player_work[wk->unk_001].unk_518[0x14]) {
                wk->timer2 = player_work[wk->unk_001].unk_518[0x14];
                if (wk->unk_020 == 4) {
                    M2C_FIELD(wk, f32 *, 0x104) = sel_item01_uv[wk->timer2];
                }
                *(struct vec3 *)&wk->unk_030 = *(struct vec3 *)sel_item01_pos0[(u8)wk->unk_021];
                wk->unk_054 = (sel_item01_pos1[(u8)wk->unk_021][0] - sel_item01_pos0[(u8)wk->unk_021][0]) / 8.0f;
                wk->unk_058 = (sel_item01_pos1[(u8)wk->unk_021][1] - sel_item01_pos0[(u8)wk->unk_021][1]) / 8.0f;
                wk->unk_05C = (sel_item01_pos1[(u8)wk->unk_021][2] - sel_item01_pos0[(u8)wk->unk_021][2]) / 8.0f;
                wk->timer = 8;
                wk->unk_005 = 0;
            }
            break;
        case 6:
            switch (wk->unk_005) {
            case 0:
                if (SelectWork.unk_08 & (1 << wk->unk_001)) {
                    wk->unk_005++;
                    wk->unk_002 = 1;
                    wk->timer = 10;
                }
                break;
            case 1:
                if (--wk->timer <= 0) {
                    wk->unk_005++;
                    wk->unk_002 = 0;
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


extern SELECT_WORK SelectWork;
extern SYS SystemWork;
void Push_work(PLW *wk);
extern f32 sel_item02_col[][3];
extern f32 d104_y_pos0[];
extern f32 d104_y_pos1[];
extern u8 sel_item02_wtime[];
void sel_item02(PLW *wk) {
    typedef struct { f32 x, y, z; } SelItem02Pos;
    extern SelItem02Pos sel_item02_pos0[];
    extern SelItem02Pos sel_item02_pos1[];
    extern SelItem02Pos sel_item02_pos2[];
    extern SelItem02Pos sel_item02_pos3[];

    switch (wk->unk_004) {
    case 0:
        switch (wk->unk_020) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (SelectWork.unk_0A < 0x7D) {
                return;
            }
            wk->disp_flags = 0x400;
            wk->scale_x = 0.55f;
            wk->scale_y = 0.55f;
            wk->scale_z = 0.55f;
            if (Sys->unk_137[2] == 0) {
                *(SelItem02Pos *)&wk->unk_030 = sel_item02_pos0[wk->unk_020];
            } else {
                *(SelItem02Pos *)&wk->unk_030 = sel_item02_pos1[wk->unk_020];
            }
            wk->disp_flags |= 1;
            break;
        case 8:
            if (SelectWork.unk_0A < 0x7D) {
                return;
            }
            wk->unk_022 = player_work[wk->unk_001].unk_518[0x14];
            wk->disp_flags |= 0x400;
            wk->scale_x = sel_item02_col[wk->unk_022][0];
            wk->scale_y = sel_item02_col[wk->unk_022][1];
            wk->scale_z = sel_item02_col[wk->unk_022][2];
            if (Sys->unk_137[2] == 0) {
                *(SelItem02Pos *)&wk->unk_030 = sel_item02_pos2[wk->unk_022];
            } else {
                *(SelItem02Pos *)&wk->unk_030 = sel_item02_pos3[wk->unk_022];
            }
            wk->disp_flags |= 1;
            wk->disp_flags |= 0x20;
            wk->alpha = 1.0f;
            wk->acc_y = 8;
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->unk_001))) {
                wk->unk_002 = 0;
                Push_work(wk);
                return;
            }
            break;
        case 9:
            if (SelectWork.unk_0A < 0x7D) {
                return;
            }
            wk->unk_022 = player_work[wk->unk_001].unk_518[0x14];
            if (Sys->unk_137[2] == 0) {
                wk->unk_034 = d104_y_pos0[wk->unk_022];
            } else {
                wk->unk_034 = d104_y_pos1[wk->unk_022];
            }
            if (wk->unk_001 == 0) {
                wk->scale_x = 1.0f;
                wk->scale_y = 0.05f;
                wk->scale_z = 0.05f;
            } else {
                wk->scale_x = 0.0f;
                wk->scale_y = 0.45f;
                wk->scale_z = 1.0f;
            }
            wk->disp_flags |= 0x421;
            wk->alpha = 1.0f;
            wk->acc_y = 8;
            if (!(SystemWork.unk_03B[0xC9] & (1 << wk->unk_001))) {
                wk->unk_002 = 0;
                Push_work(wk);
                return;
            }
            wk->unk_08F = 0;
            *(f32 *)&wk->unk_0BC[0x44] = 0.0f;
            *(s32 *)&wk->unk_0BC[0x48] = 0;
            wk->disp_flags |= 0x4000;
            wk->disp_flags |= 1;
            wk->unk_038 = -12.75f;
            wk->unk_048 = 1.0f;
            wk->unk_04C = 0.85f;
            wk->unk_050 = 1.0f;
            wk->disp_flags |= 0x10;
            break;
        }
        wk->timer = sel_item02_wtime[wk->unk_020];
        wk->unk_004++;
        wk->unk_002 = 1;
        break;
    case 1:
        switch (wk->unk_020) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            switch (wk->unk_005) {
            case 0:
                if ((player_work[0].unk_518[0x14] == wk->unk_020 && (Sys->unk_03B[0xC9] & (1 << player_work[0].unk_548))) ||
                    (player_work[1].unk_518[0x14] == wk->unk_020 && (Sys->unk_03B[0xC9] & (1 << player_work[1].unk_548)))) {
                    wk->scale_x = 1.0f;
                    wk->scale_y = 1.0f;
                    wk->scale_z = 1.0f;
                } else {
                    wk->scale_x = 0.55f;
                    wk->scale_y = 0.55f;
                    wk->scale_z = 0.55f;
                }
                break;
            }
            break;
        case 8:
            switch (wk->unk_005) {
            case 0:
                if (wk->unk_022 != player_work[wk->unk_001].unk_518[0x14]) {
                    wk->unk_022 = player_work[wk->unk_001].unk_518[0x14];
                    wk->scale_x = sel_item02_col[wk->unk_022][0];
                    wk->scale_y = sel_item02_col[wk->unk_022][1];
                    wk->scale_z = sel_item02_col[wk->unk_022][2];
                    if (Sys->unk_137[2] == 0) {
                        *(SelItem02Pos *)&wk->unk_030 = sel_item02_pos2[wk->unk_022];
                    } else {
                        *(SelItem02Pos *)&wk->unk_030 = sel_item02_pos3[wk->unk_022];
                    }
                    break;
                }
                if (SelectWork.unk_08 & (1 << wk->unk_001)) {
                    wk->unk_005++;
                    wk->timer = 4;
                    wk->timer2 = 8;
                    wk->alpha = 1.0f;
                    wk->disp_flags &= ~0x20;
                    break;
                }
                switch (wk->unk_006) {
                case 0:
                    wk->alpha -= 0.05f;
                    if (wk->alpha <= 0.0f) {
                        wk->alpha = 0.0f;
                        wk->unk_006++;
                    }
                    break;
                case 1:
                    wk->alpha += 0.05f;
                    if (wk->alpha >= 1.0f) {
                        wk->alpha = 1.0f;
                        wk->unk_006 = 0;
                    }
                    break;
                }
                break;
            case 1:
                if (--wk->timer <= 0) {
                    if (--wk->timer2 <= 0) {
                        wk->unk_005++;
                        wk->unk_002 = 1;
                    } else {
                        wk->timer = 4;
                        wk->unk_002 ^= 1;
                    }
                }
                break;
            }
            break;
        case 9:
            switch (wk->unk_005) {
            case 0:
                if (wk->unk_022 != player_work[wk->unk_001].unk_518[0x14]) {
                    wk->unk_022 = player_work[wk->unk_001].unk_518[0x14];
                    if (Sys->unk_137[2] == 0) {
                        wk->unk_034 = d104_y_pos0[wk->unk_022];
                    } else {
                        wk->unk_034 = d104_y_pos1[wk->unk_022];
                    }
                }
                if (SelectWork.unk_08 & (1 << wk->unk_001)) {
                    wk->unk_005++;
                    wk->timer = 4;
                    wk->timer2 = 8;
                    wk->alpha = 1.0f;
                    wk->disp_flags &= ~0x20;
                }
                break;
            case 1:
                if (--wk->timer <= 0) {
                    if (--wk->timer2 <= 0) {
                        wk->unk_005++;
                        wk->unk_002 = 1;
                    } else {
                        wk->timer = 4;
                        wk->unk_002 ^= 1;
                    }
                }
                break;
            }
            *(u8 *)&wk->unk_08F += 2;
            if (*(u8 *)&wk->unk_08F >= 0xCE) {
                *(u8 *)&wk->unk_08F = 0;
            }
            *(f32 *)&wk->unk_0BC[0x44] = (f32)(u32)*(u8 *)&wk->unk_08F / 256.0f;
            break;
        }
        break;
    case 2:
        break;
    }
}


void Push_work(PLW *wk);
extern SELECT_WORK SelectWork;
extern SYS SystemWork;
extern f32 sel_item03_pos0[][3];
extern f32 sel_item03_pos10[][3];
extern f32 sel_item03_pos11[][3];
extern f32 sel_item03_ypos0[];
extern f32 sel_item03_ypos1[];
extern f32 sel_item03_col[][3];
void sel_item03(PLW *wk) {
    u8 n;

    switch (wk->unk_004) {
    case 0:
        if (SelectWork.unk_0A >= 0x8C) {
            wk->unk_022 = player_work[wk->unk_020 & 1].unk_518[0x14];
            wk->unk_030 = sel_item03_pos0[wk->unk_020][0];
            wk->unk_038 = sel_item03_pos0[wk->unk_020][2];
            if (Sys->unk_137[2] == 0) {
                wk->unk_034 = sel_item03_ypos0[wk->unk_022];
                wk->unk_054 = (sel_item03_pos10[wk->unk_020][0] - sel_item03_pos0[wk->unk_020][0]) / 10.0f;
                wk->unk_058 = (sel_item03_ypos0[wk->unk_022] - sel_item03_ypos0[wk->unk_022]) / 10.0f;
                wk->unk_05C = (sel_item03_pos10[wk->unk_020][2] - sel_item03_pos0[wk->unk_020][2]) / 10.0f;
            } else {
                wk->unk_034 = sel_item03_ypos1[wk->unk_022];
                wk->unk_054 = (sel_item03_pos11[wk->unk_020][0] - sel_item03_pos0[wk->unk_020][0]) / 10.0f;
                wk->unk_058 = (sel_item03_ypos1[wk->unk_022] - sel_item03_ypos1[wk->unk_022]) / 10.0f;
                wk->unk_05C = (sel_item03_pos11[wk->unk_020][2] - sel_item03_pos0[wk->unk_020][2]) / 10.0f;
            }
            wk->disp_flags |= 0x407;
            wk->unk_004++;
            wk->scale_x = sel_item03_col[wk->unk_020][0];
            wk->scale_y = sel_item03_col[wk->unk_020][1];
            wk->scale_z = sel_item03_col[wk->unk_020][2];
            wk->timer2 = 0;
            wk->unk_07C = 0.0f;
            wk->unk_080 = 0.0f;
            wk->timer = 10;
            wk->unk_002 = 1;
            if (wk->unk_020 >= 2) {
                wk->unk_08F = 0;
                wk->unk_048 = 1.0f;
                wk->unk_04C = 1.0f;
                wk->unk_050 = 1.0f;
                wk->disp_flags |= 0x10;
            }
            if (!(SystemWork.unk_03B[0xC9] & (1 << (wk->unk_020 & 1)))) {
                wk->unk_002 = 0;
                Push_work(wk);
            }
        }
        break;
    case 1:
        switch (wk->unk_005) {
        case 0:
            if (--wk->timer <= 0) {
                if (Sys->unk_137[2] == 0) {
                    wk->unk_030 = sel_item03_pos10[wk->unk_020][0];
                    wk->unk_034 = sel_item03_ypos0[wk->unk_022];
                    wk->unk_038 = sel_item03_pos10[wk->unk_020][2];
                } else {
                    wk->unk_030 = sel_item03_pos11[wk->unk_020][0];
                    wk->unk_034 = sel_item03_ypos1[wk->unk_022];
                    wk->unk_038 = sel_item03_pos11[wk->unk_020][2];
                }
                wk->timer = 0;
                wk->unk_005++;
            } else {
                wk->unk_030 += wk->unk_054;
                wk->unk_034 += wk->unk_058;
                wk->unk_038 += wk->unk_05C;
            }
            break;
        case 1:
            if (wk->unk_022 != player_work[wk->unk_020 & 1].unk_518[0x14]) {
                if (Sys->unk_137[2] == 0) {
                    wk->unk_034 = sel_item03_ypos0[wk->unk_022];
                } else {
                    wk->unk_034 = sel_item03_ypos1[wk->unk_022];
                }
                wk->unk_022 = player_work[wk->unk_020 & 1].unk_518[0x14];
                if (Sys->unk_137[2] == 0) {
                    wk->unk_074 = sel_item03_ypos0[wk->unk_022];
                } else {
                    wk->unk_074 = sel_item03_ypos1[wk->unk_022];
                }
                wk->unk_058 = wk->unk_034;
                wk->timer = 8;
            }
            if (wk->timer != 0) {
                if (--wk->timer <= 0) {
                    wk->unk_034 = wk->unk_074;
                    wk->timer = 0;
                } else {
                    wk->unk_034 += ((f32)(2 << (8 - wk->timer)) / 512.0f) * (wk->unk_074 - wk->unk_058);
                }
            }
            break;
        }
        wk->timer2 += 4;
        if (wk->timer2 > 0x168) {
            wk->timer2 = 0;
        }
        wk->unk_07C = wk->timer2 * 2;
        wk->unk_080 = wk->timer2;
        if (wk->unk_020 >= 2) {
            n = ((u8 *)wk)[0x8F];
            n++;
            wk->unk_08F = n;
            if (n >= 8) {
                wk->unk_08F = 0;
                wk->unk_048 = 1.0f;
                wk->unk_04C = 1.0f;
                wk->unk_050 = 1.0f;
                wk->scale_x = sel_item03_col[wk->unk_020][0];
                wk->scale_y = sel_item03_col[wk->unk_020][1];
                wk->scale_z = sel_item03_col[wk->unk_020][2];
            } else {
                wk->unk_048 += 0.0625f;
                wk->unk_04C += 0.0625f;
                wk->unk_050 += 0.0625f;
                wk->scale_x -= sel_item03_col[wk->unk_020][0] / 8.0f;
                wk->scale_y -= sel_item03_col[wk->unk_020][1] / 8.0f;
                wk->scale_z -= sel_item03_col[wk->unk_020][2] / 8.0f;
            }
        }
        break;
    case 2:
        break;
    }
}

typedef struct { f32 x, y, z; } SelItem04Pos;
extern SelItem04Pos sel_item04_pos[9];
extern SELECT_WORK SelectWork;
extern SYS SystemWork;
void sel_item04(PLW *wk) {
    s32 v;

    switch (wk->unk_004) {
    case 0:
        if (SelectWork.unk_0A >= 0x82) {
            *(SelItem04Pos *)&wk->unk_030 = sel_item04_pos[(u8)wk->unk_021];
            wk->unk_004++;
            wk->timer = 0x4C;
            wk->disp_flags |= 1;
            if (wk->unk_020 != 0) {
                wk->timer++;
            }
            switch (wk->unk_020) {
            case 1:
                wk->timer2 = (M2C_FIELD(Sys, s16 *, 0xE) % 60) / 6;
                wk->unk_088 = wk->timer2 + wk->unk_022;
                wk->unk_02C = model_work + 0x40;
                wk->scale_x = 1.0f;
                wk->scale_y = 0.25f;
                wk->scale_z = 0.25f;
                wk->unk_002 = 1;
                break;
            case 2:
                wk->timer2 = (M2C_FIELD(Sys, s16 *, 0xE) / 60) % 10;
                wk->unk_088 = wk->timer2 + wk->unk_022;
                wk->unk_02C = model_work + 0x40;
                wk->scale_x = 1.0f;
                wk->scale_y = 0.25f;
                wk->scale_z = 0.25f;
                wk->unk_002 = 1;
                break;
            case 3:
                wk->timer2 = M2C_FIELD(Sys, s16 *, 0xE) / 600;
                wk->unk_088 = wk->timer2 + wk->unk_022;
                wk->unk_02C = model_work + 0x40;
                wk->scale_x = 1.0f;
                wk->scale_y = 0.25f;
                wk->scale_z = 0.25f;
                wk->unk_002 = 1;
                break;
            case 4:
                if (SystemWork.unk_03B[0xC9] & (1 << wk->unk_001)) {
                    wk->unk_002 = 1;
                } else {
                    wk->unk_002 = 0;
                    Push_work(wk);
                }
                break;
            default:
                wk->unk_002 = 1;
                break;
            }
        }
        break;
    case 1:
        switch (wk->unk_020) {
        case 1:
            if (wk->timer2 != (v = (M2C_FIELD(Sys, s16 *, 0xE) % 60) / 6)) {
                wk->timer2 = v;
                wk->unk_088 = wk->timer2 + wk->unk_022;
                wk->unk_02C = model_work + 0x40;
            }
            break;
        case 2:
            if (wk->timer2 != (v = (M2C_FIELD(Sys, s16 *, 0xE) / 60) % 10)) {
                wk->timer2 = v;
                wk->unk_088 = wk->timer2 + wk->unk_022;
                wk->unk_02C = model_work + 0x40;
            }
            break;
        case 3:
            if (wk->timer2 != (v = M2C_FIELD(Sys, s16 *, 0xE) / 600)) {
                wk->timer2 = v;
                wk->unk_088 = wk->timer2 + wk->unk_022;
                wk->unk_02C = model_work + 0x40;
            }
            break;
        case 4:
            break;
        }
        if (wk->unk_020 > 0 && wk->unk_020 < 4 && M2C_FIELD(Sys, s16 *, 0xE) < 600) {
            wk->disp_flags |= 0x400;
        }
        break;
    case 2:
        break;
    }
}
