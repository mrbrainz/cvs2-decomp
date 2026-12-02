#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { s8 a[0x1000]; struct { s8 p3E_s8[0x3E]; s8 f3E_s8; }; struct { s8 p40_s16[0x40]; s16 f40_s16; }; struct { s8 p42_s16[0x42]; s16 f42_s16; }; struct { s8 p06_s16[0x6]; s16 f06_s16; }; } scroll_work_W;
extern scroll_work_W scroll_work;
void st07_0d_move();
void st07_00_move();

extern void (*st07_wk_jmp_tbl__38[])();
void st07_wk_move();
void st07_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st07_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st07_00_move(void) {

}

static void st07_01_check_sub();
static void st07_01_check_sub(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0x192) != 0) && (M2C_FIELD(arg1, s8 *, 0x157) == 0) && (M2C_FIELD(arg1, u8 *, 0x1E0) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x1E) = 0xA;
    }
}

extern f32 st07_s000_fad[];
extern u8 model_work[];
f32 flSin(f32);
void st07_01_move(PLW *wk);
void st07_01_move(PLW *wk) {
    f32 f;
    f32 b;
    s16 t;
    s8 v;

    f = 1.0f;
    wk->disp_flags = 0x400;
    v = wk->routine_1;
    if (v == 0) {
        wk->routine_1 = v + 1;
        M2C_FIELD(wk, f32 *, 0x100) = st07_s000_fad[wk->unk_022];
    }
    switch (Sys->unk_03B[0xC6]) {
    case 0:
    case 1:
        switch (wk->routine_0) {
        case 0:
            if (wk->unk_022 == 2) {
                if (scroll_work.a[0x3d] <= 0) {
                    break;
                }
            } else if (scroll_work.a[0x3d] < 2) {
                break;
            }
            wk->routine_0++;
            wk->timer = 0x3E8;
        case 1:
            t = wk->timer - 1;
            wk->timer = t;
            if (t < 0) {
                wk->timer = 0;
            }
            b = M2C_FIELD(wk, f32 *, 0x100);
            f = 1.0f - b;
            f = b + (f * (f32)wk->timer) / 1000.0f;
            if (scroll_work.a[0x3d] < 3) {
                break;
            }
            wk->routine_0 = wk->routine_0 + 1;
        case 2:
            f = M2C_FIELD(wk, f32 *, 0x100);
            break;
        }
        break;
    case 2:
        if (wk->unk_022 >= 3) {
            switch (wk->routine_2) {
            case 0:
                wk->routine_2 = wk->routine_2 + 1;
                if (wk->unk_022 == 3) {
                    wk->model_id = 0x16;
                    wk->model = model_work;
                }
                if (wk->unk_022 >= 4) {
                    wk->unk_023 = wk->unk_023 + 6;
                    wk->model_id = wk->unk_023;
                    wk->model = model_work;
                }
            case 1:
                f = 0.5f;
                if (scroll_work.f3E_s8 < 3) {
                    break;
                }
                wk->routine_2 = wk->routine_2 + 1;
            case 2:
                b = M2C_FIELD(wk, f32 *, 0x100);
                f = b + ((1.0f - b) * (f32)scroll_work.f42_s16) / 12.0f;
                if (scroll_work.f3E_s8 < 4) {
                    break;
                }
                wk->routine_2 = wk->routine_2 + 1;
                break;
            case 3:
                break;
            }
        } else {
            switch (wk->routine_2) {
            case 0:
                wk->routine_2 = wk->routine_2 + 1;
            case 1:
                f = M2C_FIELD(wk, f32 *, 0x100);
                if (scroll_work.f3E_s8 < 3) {
                    break;
                }
                wk->routine_2 = wk->routine_2 + 1;
            case 2:
                f = M2C_FIELD(wk, f32 *, 0x100) - 0.1f * ((f32)scroll_work.f42_s16 / 12.0f);
                if (scroll_work.f3E_s8 < 4) {
                    break;
                }
                wk->routine_2 = wk->routine_2 + 1;
            case 3:
                f = M2C_FIELD(wk, f32 *, 0x100) - 0.1f;
                break;
            }
        }
        break;
    default:
        if (wk->unk_022 < 3) {
            f = M2C_FIELD(wk, f32 *, 0x100) - 0.1f;
        }
        break;
    }
    wk->color_b = f;
    wk->color_g = f;
    wk->color_r = f;
    if (wk->unk_022 == 4) {
        if (scroll_work.f06_s16 < 0) {
            wk->pos3d_x = -wk->unk_054;
            wk->rot_z = -wk->unk_074;
            wk->model_id = wk->unk_023;
            wk->model = model_work;
        } else {
            wk->pos3d_x = wk->unk_054;
            wk->rot_z = wk->unk_074;
            wk->model_id = wk->unk_023 + 3;
            wk->model = model_work;
        }
        wk->disp_flags |= 1;
        if (wk->timer2 != 0) {
            wk->disp_flags |= 4;
            wk->timer2 = wk->timer2 - 1;
            wk->rot_y = wk->rot_z * flSin((3.1415927f * (9.0f * (f32)wk->timer2)) / 180.0f);
        } else {
            st07_01_check_sub(wk, &player_work[0]);
            st07_01_check_sub(wk, &player_work[1]);
        }
    }
}

void st07_02_move(PLW *arg0);
void st07_02_move(PLW *arg0) {
    s16 temp_v1;
    s8 temp_a1;

    if (Sys->unk_03B[0xC6] < 2) {
        temp_a1 = arg0->routine_0;
        switch (temp_a1) {                          /* irregular */
        case 0:
            if (scroll_work.a[0x3d] >= 2) {
                arg0->routine_0 = (s8) (temp_a1 + 1);
                arg0->disp_flags = 0x20;
                arg0->timer = 0x3E8;
            case 1:
                temp_v1 = arg0->timer - 1;
                arg0->timer = temp_v1;
                if ((s16) temp_v1 < 0) {
                    arg0->timer = 0;
                }
                arg0->alpha = (f32) (0.3f + ((0.7f * (f32) arg0->timer) / 1000.0f));
                if (scroll_work.a[0x3d] >= 3) {
                    arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                case 2:
                    arg0->alpha = 0.3f;
                    return;
                }
            }
            break;
        }
    } else {
        arg0->disp_on = 0;
        Push_work(arg0);
    }
}

extern scroll_work_W scroll_work;
void st07_03_move(void *arg0, s8 arg1);
void st07_03_move(void *arg0, s8 arg1) {
    s8 var_a1;

    var_a1 = arg1;
    if (M2C_FIELD(arg0, s8 *, 0x22) != 0) {
        if ((Sys->unk_03B[0xC6] >= 2) || (var_a1 = scroll_work.a[0x3d], (var_a1 == 3))) {
            M2C_FIELD(arg0, s8 *, 2) = 0;
            Push_work();
            return;
        }
        goto block_7;
    }
    if ((Sys->unk_03B[0xC6] < 2) && (scroll_work.a[0x3d] != 3)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
block_7:
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C) - 1);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((f32) M2C_FIELD(arg0, s16 *, 0x1C) / 10.0f);
}

extern u8 model_work[];
extern s8 st07_s032_chr[][4];
void st07_04_move(PLW *wk);
void st07_04_move(PLW *wk) {
    s8 *e;
    s16 c;

    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->unk_08F = Sys->unk_03B[0xC6];
        wk->timer2 = 8;
        if (Sys->unk_03B[0xD9] != 0) {
            wk->model_id = 0x52;
            wk->model = model_work;
        } else {
            wk->model_id = Sys->unk_03B[0xC6] + 0x4E;
            wk->model = model_work;
        }
    case 1:
        if (++wk->timer < 0x78) {
            break;
        }
        wk->routine_0++;
        wk->timer = 0;
        wk->model_id = 0x53;
        wk->model = model_work;
    case 2:
        if (++wk->timer < 6) {
            break;
        }
        wk->routine_0++;
        wk->timer = 0;
        wk->model_id = 0x54;
        wk->model = model_work;
    case 3:
        if (++wk->timer < 6) {
            break;
        }
        wk->routine_0++;
        wk->timer = 0;
        wk->timer2 = 8;
        wk->model_id = 0x55;
        wk->model = model_work;
    case 4:
        if (++wk->timer < 0x78) {
            break;
        }
        wk->routine_0++;
        wk->timer = 0xC;
        wk->model_id = 0x20;
        wk->model = model_work;
    case 5:
        if (--wk->timer != 0) {
            break;
        }
        if (++wk->step >= 0x10) {
            wk->step = 0;
        }
        e = st07_s032_chr[wk->step];
        c = e[0];
        if (c == 0x4E) {
            if (Sys->unk_03B[0xD9] != 0) {
                c = 0x52;
            } else {
                c = c + Sys->unk_03B[0xC6];
            }
        }
        wk->model_id = c;
        wk->model = model_work;
        wk->timer = e[1] * e[3];
        wk->timer2 = e[2];
        break;
    }
    if (Sys->unk_03B[0xC6] != (u8)wk->unk_08F) {
        wk->routine_0 = 0;
        wk->timer = 0;
    }
    if (wk->timer2 != 0) {
        wk->pos3d_y = wk->unk_058 + 10.0f * (f32)(((s16)wk->timer2 & 1) * 2 - 1);
        wk->timer2--;
    } else {
        wk->pos3d_y = wk->unk_058;
    }
}

void st07_05_move(PLW *arg0);
void st07_05_move(PLW *arg0) {
    s16 temp_v1;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        if (Sys->unk_03B[0xC6] < 2) {
            arg0->disp_on = 0;
            return;
        }
        arg0->routine_0 = (s8) (temp_a1 + 1);
    case 1:
        arg0->disp_on = 0;
        if (scroll_work.f3E_s8 >= 3) {
            temp_v1 = arg0->timer - 1;
            arg0->timer = temp_v1;
            if ((s16) temp_v1 == 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->disp_flags = 3;
                arg0->rot_x_bits = 0x43200000;
                if (arg0->unk_022 != 0) {
                    arg0->disp_flags = 0;
                }
            case 2:
                if ((scroll_work.f3E_s8 >= 4) && (arg0->unk_022 != 0)) {
                    arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                }
            }
        }
    case 3:
        break;
    }
}

extern u8 model_work[];
void st07_06_move(void *arg0);
void st07_06_move(void *arg0) {
    PLW *wk = arg0;
    f32 temp_f0;
    s16 temp_v1;
    s8 temp_a1;

    if (Sys->unk_03B[0xC6] < 2) {
        temp_a1 = wk->routine_0;
        switch (temp_a1) {                          /* irregular */
        case 0:
            wk->routine_0 = (s8) (temp_a1 + 1);
            wk->timer = 0x3E8;
            M2C_FIELD(arg0, s16 *, 0x88) = (s16) (M2C_FIELD(arg0, s8 *, 0x23) - 0xA);
            M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
            /* fallthrough */
        case 1:
            if (scroll_work.a[0x3d] >= 2) {
                temp_v1 = wk->timer - 1;
                wk->timer = temp_v1;
                if ((s16) temp_v1 < 0) {
                    wk->timer = 0;
                }
                wk->disp_flags = 0x400;
                temp_f0 = 0.5f + ((0.5f * (f32) wk->timer) / 1000.0f);
                M2C_FIELD(arg0, f32 *, 0x6C) = temp_f0;
                M2C_FIELD(arg0, f32 *, 0x68) = temp_f0;
                M2C_FIELD(arg0, f32 *, 0x64) = temp_f0;
                if (scroll_work.a[0x3d] >= 3) {
                    wk->routine_0 = (s8) (wk->routine_0 + 1);
                    wk->disp_flags = 0;
                    M2C_FIELD(arg0, s16 *, 0x88) = (s16) M2C_FIELD(arg0, s8 *, 0x23);
                    M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
                }
            }
            break;
        case 2:
            break;
        }
    } else {
        wk->disp_flags = 0;
        M2C_FIELD(arg0, s16 *, 0x88) = (s16) M2C_FIELD(arg0, s8 *, 0x23);
        M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
    }
}

void CpSnd_sw_vo_Req(s32, s32);
void st07_07_move(void *arg0);
void st07_07_move(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x30]; f32 v; } *fa_arg0_30;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    s8 temp_v1;

    fa_arg0_5 = (void *)arg0;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    if (fa_arg0_4->v == 0) {
        if (Sys->unk_03B[0xC6] < 2) {
            fa_arg0_2->v = 0;
            return;
        }
        temp_v1 = fa_arg0_5->v;
        if (temp_v1 == 0) {
            fa_arg0_5->v = (s8) (temp_v1 + 1);
            CpSnd_sw_vo_Req((s32) arg0, 8);
        }
        fa_arg0_28->v = 1;
        if (scroll_work.f3E_s8 < 2) {
            fa_arg0_30->v = (f32) (M2C_FIELD(arg0, f32 *, 0x54) + (f32) ((0x32 - scroll_work.f40_s16) * ((((M2C_FIELD(arg0, s8 *, 0x22) & 1) * 2) - 1) * 2)));
            return;
        }
        CpSnd_sw_vo_Req((s32) arg0, 9);
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
        fa_arg0_30->v = (f32) M2C_FIELD(arg0, f32 *, 0x54);
        fa_arg0_28->v = 0;
    }
}

void st07_08_move(void *arg0);
void st07_08_move(void *arg0) {
    PLW *wk = arg0;
    f32 s;

    if (wk->routine_0 == 0) {
        if (Sys->unk_03B[0xC6] < 2) {
            wk->disp_on = 0;
            return;
        }
        wk->disp_flags = 0x401;
        s = 0.5f;
        if (scroll_work.f3E_s8 < 2) {
            wk->pos3d_x = wk->unk_054 + (f32)((0x32 - scroll_work.f40_s16) * ((((wk->unk_022 & 1) * 2) - 1) * 2));
        } else {
            wk->routine_0++;
            wk->pos3d_x = wk->unk_054;
            wk->disp_flags = 0x400;
        }
    } else {
        switch (wk->routine_1) {
        case 0:
            s = 0.5f;
            if (scroll_work.f3E_s8 < 3) {
                break;
            }
            wk->routine_1++;
        case 1:
            s = 0.5f + (0.5f * (f32)scroll_work.f42_s16) / 12.0f;
            if (scroll_work.f3E_s8 < 4) {
                break;
            }
            wk->routine_1++;
        case 2:
            s = 1.0f;
            wk->disp_flags = 0;
            break;
        }
    }
    wk->color_b = s;
    wk->color_g = s;
    wk->color_r = s;
}

extern s8 st07_s005_chr[];
void st07_09_move(void *arg0);
void st07_09_move(void *arg0);
void st07_09_move(void *arg0) {
    #pragma divbyzerocheck on
    PLW *wk = arg0;
    PLW *pl;
    s32 st;
    s32 n;
    s32 m;
    s32 chr;
    s32 vit;
    s32 max;
    s32 r;

    if (wk->routine_0 == 0) {
        if (Sys->unk_03B[0xC6] < 2) {
            wk->disp_on = 0;
        } else if (scroll_work.f3E_s8 < 2) {
            wk->pos3d_x = wk->unk_054 + (f32)((0x32 - scroll_work.f40_s16) * ((((wk->unk_022 & 1) * 2) - 1) * 2));
        } else {
            wk->routine_0++;
            wk->pos3d_x = wk->unk_054;
        }
    } else {
    n = wk->timer / 6;
    m = (wk->timer / 2) % 3;
    pl = &player_work[n];
    st = 0;
    if (++wk->timer2 >= 360) {
        wk->timer2 = 0;
    }
    if (wk->timer2 > 180) {
        st = 1;
    }
    max = pl->vital_max;
    vit = pl->vital;
    if (vit < max / 4) {
        st = 2;
    }
    if (pl->opp->combo_cnt >= 2) {
        st = 3;
    }
    if (Sys->unk_03B[0xCC] != 0 && Sys->unk_03B[0xD6] == pl->slot) {
        st = 4;
    }
    if (wk->timer & 1) {
        chr = 12;
        if (vit >= 0) {
            r = (vit - 1) * 9 / max;
            if (r <= 0) {
                r = 0;
            }
            if (r >= (3 - m) * 3 - 2) {
                chr = 13;
            } else if (r >= (2 - m) * 3) {
                chr = 14;
            }
        }
        if (st == 4) {
            wk->disp_on = 0;
        }
    } else {
        chr = *(st07_s005_chr + m + n * 15 + st * 3);
    }
    wk->model_id = chr;
    wk->model = model_work;
    }
}

typedef struct { f32 x, y, z; } st07_vec3;
extern st07_vec3 st07_s036_pos[12];
extern st07_vec3 st07_s036_ang[4];
extern s8 st07_s036_control[6][4];
void st07_0a_move(void *arg0);
void st07_0a_move(void *arg0) {
    PLW *wk = arg0;
    s8 *ctl = st07_s036_control[wk->unk_022];
    s32 t;

    if (scroll_work.f06_s16 > ctl[0]) {
        wk->obj_prio = 1;
        *(st07_vec3 *)&wk->unk_054 = st07_s036_pos[wk->unk_022];
        *(st07_vec3 *)&wk->pos3d_x = *(st07_vec3 *)&wk->unk_054;
        *(st07_vec3 *)&wk->unk_070 = st07_s036_ang[ctl[1]];
        *(st07_vec3 *)&wk->rot_x = *(st07_vec3 *)&wk->unk_070;
    } else {
        wk->obj_prio = -1;
        *(st07_vec3 *)&wk->unk_054 = st07_s036_pos[wk->unk_022 + 6];
        *(st07_vec3 *)&wk->pos3d_x = *(st07_vec3 *)&wk->unk_054;
        *(st07_vec3 *)&wk->unk_070 = st07_s036_ang[ctl[2]];
        *(st07_vec3 *)&wk->rot_x = *(st07_vec3 *)&wk->unk_070;
    }
    if (wk->routine_0 == 0) {
        if (Sys->unk_03B[0xC6] < 2) {
            wk->disp_on = 0;
            return;
        }
        wk->disp_flags = 0xF;
        if (scroll_work.f3E_s8 < 2) {
            wk->pos3d_x = wk->unk_054 + (f32)((0x32 - scroll_work.f40_s16) * (wk->obj_prio * 2));
            return;
        }
        wk->routine_0++;
        wk->disp_flags |= 0x10;
        wk->scale_x = wk->scale_y = wk->scale_z = 1.0f;
        wk->step = (u8)wk->unk_021 % 8;
        return;
    }
    if (++wk->timer >= 0x20) {
        wk->timer = 0;
        wk->timer2 = 8;
        if (++wk->step >= 8) {
            wk->step = 0;
        }
    }
    t = wk->timer2;
    if (t != 0) {
        if (!((s16)t & 4)) {
            wk->scale_y = 0.85f + 0.15f * (f32)((s16)t & 1);
        }
        wk->timer2--;
    } else {
        wk->pos3d_y = wk->unk_058;
    }
    wk->model_id = wk->unk_023 + wk->step;
    M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
}

void st07_0b_move(void *arg0);
void st07_0b_move(void *arg0) {
    PLW *wk = arg0;

    if (wk->routine_0 == 0) {
        if (Sys->unk_03B[0xC6] < 2) {
            wk->disp_on = 0;
            return;
        }
        if (scroll_work.f3E_s8 < 2) {
            wk->pos3d_x = wk->unk_054 + (f32)((0x32 - scroll_work.f40_s16) * (((wk->unk_022 / 3) * 2 - 1) * 2));
        } else {
            wk->routine_0++;
            wk->pos3d_x = wk->unk_054;
        }
    }
    if (wk->routine_1 == 0) {
        if (wk->unk_022 % 3 < player_work[1 - wk->unk_022 / 3].unk_518[0x16] || (Sys->unk_03B[0xCB] & (1 << (wk->unk_022 / 3)))) {
            wk->routine_1++;
            wk->model_id = wk->unk_023 + 1;
            M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
        }
    }
}

void stage_wk_move();
extern u8 model_work[];
extern s8 st07_0c_pull_type_tbl[8];
static void st07_0c_pull_sub(s32 arg0, s32 arg1);
static void st07_0c_pull_sub(s32 arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        temp_a1 = arg1 * 2;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) st07_0c_pull_type_tbl[temp_a1];
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) st07_0c_pull_type_tbl[1 + temp_a1];
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x1000;
        M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) (arg0 + 0xC0);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    }
}

f32 stg_tblmove_calc(void *, s32, s32, s32);
extern s32 st07_s030_pos_x[];
extern s32 st07_s030_pos_z[];
extern s32 st07_s030_ang_x[];
extern s32 st07_s030_ang_y[];
extern s32 st07_s028_pos_x[];
extern s32 st07_s028_pos_z[];
extern s32 st07_s028_ang_x[];
extern s32 st07_s028_ang_y[];
void st07_0c_move(void *arg0);
void st07_0c_move(void *arg0);
void st07_0c_move(void *arg0) {
    PLW *wk = arg0;
    s8 st;

    st = wk->routine_0;
    switch (st) {
    case 0:
        if (Sys->unk_03B[0xC6] < 2) {
            wk->disp_on = 0;
            break;
        }
        wk->routine_0 = st + 1;
        wk->disp_flags = 7;
        st07_0c_pull_sub((s32)wk, wk->unk_022 * 2);
        st07_0c_pull_sub((s32)wk, wk->unk_022 * 2 + 1);
        /* fallthrough */
    case 1:
        if (scroll_work.f3E_s8 < 2) {
            wk->pos3d_x = wk->unk_054 + (f32)((0x32 - scroll_work.f40_s16) * ((((wk->unk_022 & 1) * 2) - 1) * 2));
        } else {
            wk->routine_0++;
            wk->pos3d_x = wk->unk_054;
        }
        break;
    case 2:
        if (wk->unk_022 == 0) {
            if (player_work[0].pos_x > -160 || player_work[1].pos_x > -160) {
                if (wk->timer != 239) {
                    wk->timer++;
                }
            } else if (wk->timer != 0) {
                wk->timer--;
            }
            wk->pos3d_x = stg_tblmove_calc(st07_s030_pos_x, 360, wk->timer, 3);
            wk->pos3d_z = stg_tblmove_calc(st07_s030_pos_z, 360, wk->timer, 3);
            wk->rot_x = stg_tblmove_calc(st07_s030_ang_x, 360, wk->timer, 3);
            wk->rot_y = stg_tblmove_calc(st07_s030_ang_y, 360, wk->timer, 3);
        } else {
            if (player_work[0].pos_x < 160 || player_work[1].pos_x < 160) {
                if (wk->timer != 319) {
                    wk->timer++;
                }
            } else if (wk->timer != 0) {
                wk->timer--;
            }
            wk->pos3d_x = stg_tblmove_calc(st07_s028_pos_x, 480, wk->timer, 3);
            wk->pos3d_z = stg_tblmove_calc(st07_s028_pos_z, 480, wk->timer, 3);
            wk->rot_x = stg_tblmove_calc(st07_s028_ang_x, 480, wk->timer, 3);
            wk->rot_y = stg_tblmove_calc(st07_s028_ang_y, 480, wk->timer, 3);
        }
        break;
    }
}

void st07_0d_move(void) {

}

s16 stg_mdlmove_calc(void *, s32, s32, s32);
extern u8 st07_s044_chr[];
void st07_0e_move(void *arg0);
void st07_0e_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s32 temp_v0;
    s32 calc_res;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_v0 = (s16)(fa_arg0_1C->v + 1);
    fa_arg0_1C->v = temp_v0;
    if (temp_v0 >= 0x80) {
        fa_arg0_1C->v = 0;
    }
    calc_res = (s16)stg_mdlmove_calc(st07_s044_chr, 0x80, fa_arg0_1C->v, 0x10);
    fa_arg0_88->v = calc_res + *(s8 *)((u8 *)arg0 + 0x23);
    *(u8 **)((u8 *)arg0 + 0x2C) = model_work;
}

void st07_0f_move(PLW *arg0);
void st07_0f_move(PLW *arg0) {
    f32 var_f0;
    s16 temp_v1;
    s8 temp_a1;

    if (Sys->unk_03B[0xC6] < 2) {
        var_f0 = 0.5f;
        arg0->disp_flags = 0x400;
        temp_a1 = arg0->routine_0;
        switch (temp_a1) {                          /* irregular */
        case 0:
            if (scroll_work.a[0x3D] >= 2) {
                arg0->routine_0 = (s8) (temp_a1 + 1);
                arg0->timer = 0x3E8;
            case 1:
                temp_v1 = arg0->timer - 1;
                arg0->timer = temp_v1;
                if ((s16) temp_v1 < 0) {
                    arg0->timer = 0;
                }
                var_f0 = 1.0f - ((0.5f * (f32) arg0->timer) / 1000.0f);
                if (scroll_work.a[0x3D] >= 3) {
                    arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                case 2:
                    var_f0 = 1.0f;
                    arg0->disp_flags = 0;
                }
            }
            break;
        }
        arg0->disp_flags = (s32) (arg0->disp_flags | 1);
        arg0->color_b = var_f0;
        arg0->color_g = var_f0;
        arg0->color_r = var_f0;
    } else {
        arg0->disp_flags = 1;
    }
    arg0->disp_flags = (s32) (arg0->disp_flags | 2);
}
