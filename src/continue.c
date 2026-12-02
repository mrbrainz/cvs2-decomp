#include "common.h"
#include "plw.h"
extern void (*cont_move_jp__150[])();
static void cont_set_move();
#include "m2c.h"
static void fade_screen();

s32 GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern void (*continue_main_jmp__38[])();
extern u8 draw_dm00[];
s32 ContinueMainMove();
s32 ContinueMainMove(void) {
    continue_main_jmp__38[Sys->unk_000[3]]();
    Work_move(5);
    return GameTransSet((void *)draw_dm00);
}

static M2C_UNK continue_set00(s8 arg0);
void continue_init(void);
void continue_init(void) {
    s8 temp_a0;

    if (LoadBusyCheck() == 0) {
        if (Sys->unk_03B[0xD5] == 0) {
            Sys->unk_000[3] = Sys->unk_000[3] + 1;
        } else {
            Sys->unk_000[3] = 2;
        }
        Sys->unk_000[0x2E] = 0;
        temp_a0 = Sys->unk_000[3];
        if (temp_a0 != 2) {
            continue_set00(temp_a0);
        }
    }
}

extern s32 RAM_FREE_WORK_START;
M2C_UNK sdContVoiceLoadN();
void continue_load(void);
void continue_load(void) {
    s8 temp_a0;
    u8 *base;

    if (LoadBusyCheck() == 0) {
        if (Sys->unk_03B[0xD5] == 0) {
            Sys->unk_000[3] = 1;
        } else {
            Sys->unk_000[3] = 2;
        }
        Sys->unk_000[0x2E] = 0;
        Palette_Init();
        Texture_Init();
        Work_init_all();
        LoadReqKill();
        camera_init(0);
        bg_set(0);
        fog_init(0);
        light_set(0);
        if (Sys->unk_03B[0x1E] != 0) {
            base = (u8 *)RAM_FREE_WORK_START;
            memcpy(base + 0x360000, base + 0x60000, 0x12B000);
            load_set(8);
            load_set(7);
            load_set(0x16);
            if (Sys->unk_126[3] != 0) {
                load_req(6);
            }
        } else {
            load(8);
            load(7);
            load(0x16);
        }
        sdContVoiceLoadN();
        temp_a0 = Sys->unk_000[3];
        if (temp_a0 != 2) {
            continue_set00(temp_a0);
        }
    }
}

extern s16 cont_cnt;
void continue_move(void);
void continue_move(void) {
    s32 saved_reg_s0;
    s32 var_s0;
    s32 temp_a0;
    s8 temp_v1;
    s8 temp_v1_2;

    var_s0 = saved_reg_s0;
    temp_v1 = Sys->unk_03B[0xD0];
    if (temp_v1 == 0) {
        Sys->unk_000[3] += 1;
        cont_cnt = 0x50;
        Sys->unk_03B[0xD7] = 1;
        Sys->unk_000[0x2E] = 1;
    } else {
        temp_a0 = (s8) temp_v1;
        if (temp_a0 == 3) {
            if (player_work[0].cont_timer > player_work[1].cont_timer) {
                var_s0 = 0;
            } else {
                var_s0 = 1;
            }
        } else {
            var_s0 = temp_a0 - 1;
        }
    }
    if (Sys->unk_03B[0xC9] != 0) {
        Sys->unk_000[3] = 3;
        cont_cnt = 0x50;
        Sys->unk_000[0x2E] = 1;
        CpSnd_sl_vo_Req(7, 8, 0);
        sdStreamStopN();
    }
    if (Sys->unk_03B[0xD0] != 0) {
        temp_v1_2 = *(&player_work->cont_timer + 0 + var_s0 * 0x2E8) - 1;
        Sys->unk_03B[0xA] = temp_v1_2;
        if ((s8) temp_v1_2 <= 0) {
            Sys->unk_03B[0xA] = 0;
        }
    }
}

extern s16 cont_cnt;
void continue_exit();
void continue_exit(void) {
    cont_cnt -= 1;
    if (cont_cnt <= 0) {
        Sys->unk_000[2] = 5;
        Sys->unk_000[3] = 1;
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[0x2E] = 1;
        Sys->unk_03B[0xD7] = 1;
    }
}

s8 Pl_color_set(s32, s32);
M2C_UNK next_stage_set(PLW *);
void continue_cont(void);
void continue_cont(void) {
    s32 var_a0;
    s32 temp_v1;
    s32 temp_s0;
    s32 var_s3;
    s8 temp_a0;

    cont_cnt -= 1;
    if (cont_cnt <= 0) {
        if (Sys->unk_126[3] == 0) {
            Sys->unk_000[2] = 0;
            Sys->unk_000[3] = 0;
            Sys->unk_000[4] = 0;
            Sys->unk_000[3] = 0;
            Sys->unk_000[5] = 0;
            Sys->unk_000[6] = 0;
            Sys->unk_000[7] = 0;
            Sys->unk_03B[0xD7] = 0;
            return;
        }
        if (!(Sys->unk_03B[0xCA] & Sys->unk_03B[0xC9])) {
            Sys->unk_000[2] = 0;
            Sys->unk_000[3] = 0;
            Sys->unk_000[4] = 0;
            Sys->unk_000[3] = 0;
            Sys->unk_000[5] = 0;
            Sys->unk_000[6] = 0;
            Sys->unk_000[7] = 0;
            Sys->unk_03B[0xD7] = 0;
            return;
        }
        Sys->unk_000[2] = 2;
        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[7] = 0;
        Sys->unk_03B[0xD7] = 0;
        Sys->unk_03B[0xE9] = 0;
        M2C_FIELD(Sys, s16 *, 0x11C) = 0;
        Sys->unk_032 = 0;
        Sys->unk_033[0] = 0;
        M2C_FIELD(Sys, s32 *, 0x15C) = 0;
        Sys->unk_03B[0xE3] = 0;
        M2C_FIELD(Sys, s8 *, 0x17F) = 0;
        player_work->unk_518[0xC] = 0;
        player_work->unk_518[0xD] = 1;
        player_work->unk_518[0xE] = 2;
        player_work[1].unk_518[0xC] = 0;
        player_work[1].unk_518[0xD] = 1;
        player_work[1].unk_518[0xE] = 2;
        player_work->unk_518[0x16] = 0;
        player_work[1].unk_518[0x16] = 0;
        Sys->unk_03B[0xC8] |= Sys->unk_03B[0xC9];
        Sys->unk_03B[0xC9] = 0;
        Sys->unk_032 = 0;
        if (Sys->unk_03B[0xB] == 0) {
            Sys->unk_03B[0x19] = Sys->unk_033[4];
        }
        temp_a0 = Sys->unk_03B[0xC8];
        if (temp_a0 != 3) {
            temp_s0 = !(temp_a0 & 1) ? 0 : 1;
            temp_v1 = 1 - temp_s0;
            next_stage_set(&player_work[temp_v1]);
            for (var_a0 = 0; var_a0 < 3; var_a0++) {
                player_work[temp_s0].unk_518[8 + var_a0] = -1;
            }
            for (var_s3 = 0; var_s3 < 3; var_s3++) {
                player_work[temp_s0].unk_518[8 + var_s3] = Pl_color_set(temp_s0, var_s3);
            }
            if ((Sys->unk_03B[0xE3] != 0) || (player_work[temp_v1].unk_518[0x17] >= 5)) {
                load_req_player_face(3 - Sys->unk_03B[0xC8]);
            }
        }
    }
}

static void cont_set_move(void *arg0) {
    cont_move_jp__150[M2C_FIELD(arg0, s8 *, 0x23)]();
}

static s8 cont_player_id_return(void *arg0);
static s8 cont_player_id_return(void *arg0) {
    s32 id;
    u8 res;

    id = Sys->unk_03B[0xD0];
    if (id == 0) {
        return M2C_FIELD(arg0, s8 *, 1);
    }
    if ((s8)id == 3) {
        if (player_work[0].cont_timer > player_work[1].cont_timer) {
            res = 0;
        } else {
            res = 1;
        }
    } else {
        res = (s8)id - 1;
    }
    return res;
}

static s32 cont_fade_move(PLW *wk);
static void continue_set01(void *arg0);
extern u8 model_work[];
void cont_set_0000(PLW *arg0) {
    s8 temp_a1;
    s16 v;

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 = (s8) (arg0->routine_0 + 1);
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        arg0->char_id = cont_player_id_return(arg0);
        if ((&player_work[arg0->char_id].cont_timer)[1] == 0x78) {
            switch (player_work[arg0->char_id].cont_timer) {
            case 0:
                CpSnd_sl_vo_Req(4, 8, 0);
                break;
            case 2:
                CpSnd_sl_vo_Req(3, 8, 0);
                break;
            case 3:
                CpSnd_sl_vo_Req(2, 8, 0);
                break;
            case 6:
                CpSnd_sl_vo_Req(1, 8, 0);
                break;
            }
        }
        temp_a1 = Sys->unk_000[3];
        if (temp_a1 >= 2) {
            if (temp_a1 == 2) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            } else if (M2C_FIELD(Sys, s8 *, 0x104) - 1 == arg0->char_id) {
                arg0->routine_0 = 4;
                arg0->timer = 0xA;
                continue_set01(arg0);
            } else {
                arg0->routine_0 = 2;
            }
        }
        v = player_work[arg0->char_id].cont_timer;
        if (v <= 0) {
            arg0->vel_y = arg0->vel_x;
        } else {
            arg0->vel_y = arg0->vel_x + (v - 1);
        }
        arg0->model_id = *(s16 *)&arg0->vel_y;
        arg0->model = model_work + 0xA0;
        break;
    case 2:
        if (cont_fade_move(arg0) != 0) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->disp_on = 0;
            break;
        }
        break;
    case 3:
        Push_work(arg0);
    case 4:
        break;
    }
}


static void cont_num_move();
static s32 cont_fade_move(PLW *wk);
static void continue_set02(s32 arg0);
void cont_set_0001(PLW *arg0);
void cont_set_0001(PLW *arg0) {
    s8 temp_a1;
    s32 temp_a1_3;

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 = (s8) (arg0->routine_0 + 1);
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        arg0->char_id = cont_player_id_return(arg0);
        temp_a1 = Sys->unk_000[3];
        if (temp_a1 >= 2) {
            if (temp_a1 == 2) {
                arg0->routine_0 = 2;
                break;
            }
            temp_a1_3 = M2C_FIELD(Sys, s8 *, 0x104) - 1;
            if (temp_a1_3 == arg0->char_id) {
                arg0->routine_0 = 4;
                arg0->timer = 0x50;
                continue_set02((s32) arg0);
                break;
            }
            arg0->routine_0 = 2;
            break;
        }
        cont_num_move(arg0);
        break;
    case 2:
        if (cont_fade_move(arg0) != 0) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->disp_on = 0;
            break;
        }
        break;
    case 3:
        Push_work(arg0);
    case 4:
        break;
    }
}

static void cont_set_0002_sub(void *arg0);
static void continue_set01(void *);
static void continue_set01(void *arg0);
extern u8 model_work[];
void cont_set_0002(PLW *arg0);
void cont_set_0002(PLW *arg0) {
    s8 temp_a1;
    s32 temp_a1_3;

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 = (s8) (arg0->routine_0 + 1);
        arg0->disp_on = 1;
        arg0->timer = 0;
        arg0->timer2 = 0;
        /* fallthrough */
    case 1:
        arg0->char_id = cont_player_id_return(arg0);
        temp_a1 = Sys->unk_000[3];
        if (temp_a1 >= 2) {
            if (temp_a1 == 2) {
                arg0->routine_0 = 2;
                arg0->model_id = *(s16 *)&arg0->vel_x;
                arg0->model = model_work + 0xA0;
                break;
            }
            temp_a1_3 = M2C_FIELD(Sys, s8 *, 0x104) - 1;
            if (temp_a1_3 == arg0->char_id) {
                arg0->routine_0 = 4;
                arg0->timer = 0x50;
                continue_set01(arg0);
                break;
            }
            arg0->routine_0 = 2;
            arg0->model_id = *(s16 *)&arg0->vel_x;
            arg0->model = model_work + 0xA0;
            break;
        }
        cont_set_0002_sub(arg0);
        break;
    case 2:
        if (cont_fade_move(arg0) != 0) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->disp_on = 0;
            break;
        }
        break;
    case 3:
        Push_work(arg0);
    case 4:
        break;
    }
}

void cont_set_0003();
void cont_set_0003(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x54]; f32 v; } *fa_arg0_54;
    struct { s8 p[0x60]; f32 v; } *fa_arg0_60;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a2;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_60 = (void *)arg0;
    fa_arg0_54 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_a2 = fa_arg0_4->v;
    switch (temp_a2) {                              /* irregular */
    case 0:
        fa_arg0_4->v = (s8) (temp_a2 + 1);
        fa_arg0_2->v = 1;
        fa_arg0_1C->v = 0xA;
        break;
    case 1:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v <= 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_28->v = (s32) (fa_arg0_28->v | 0x20);
            fa_arg0_60->v = 1.0f;
            fa_arg0_1C->v = 0x14;
            fa_arg0_54->v = (f32) (1.0f / (f32) fa_arg0_1C->v);
            break;
        }
        break;
    case 2:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v < 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 0;
            break;
        }
        fa_arg0_60->v = (f32) (fa_arg0_60->v - fa_arg0_54->v);
        break;
    case 3:
        Push_work();
        break;
    }
}

extern f32 continue_ang[];
extern f32 continue_pos[];
static void cont_num_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x30]; f32 v; } *fa_arg0_30;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    struct { s8 p[0x38]; f32 v; } *fa_arg0_38;
    struct { s8 p[0x54]; f32 v; } *fa_arg0_54;
    struct { s8 p[0x58]; f32 v; } *fa_arg0_58;
    struct { s8 p[0x5c]; f32 v; } *fa_arg0_5C;
    struct { s8 p[0x74]; f32 v; } *fa_arg0_74;
    struct { s8 p[0x80]; f32 v; } *fa_arg0_80;
    struct { s8 p[0x7]; s8 v; } *fa_arg0_7;
    s8 temp_a1;

    fa_arg0_7 = (void *)arg0;
    fa_arg0_80 = (void *)arg0;
    fa_arg0_74 = (void *)arg0;
    fa_arg0_5C = (void *)arg0;
    fa_arg0_58 = (void *)arg0;
    fa_arg0_54 = (void *)arg0;
    fa_arg0_38 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_a1 = fa_arg0_7->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_7->v = (s8) (temp_a1 + 1);
        fa_arg0_1C->v = 0x190;
        fa_arg0_54->v = (f32) ((continue_pos[3] - fa_arg0_30->v) / (f32) fa_arg0_1C->v);
        fa_arg0_58->v = (f32) ((continue_pos[4] - fa_arg0_34->v) / (f32) fa_arg0_1C->v);
        fa_arg0_5C->v = (f32) ((continue_pos[5] - fa_arg0_38->v) / (f32) fa_arg0_1C->v);
        fa_arg0_74->v = (f32) ((continue_ang[4] - fa_arg0_80->v) / (f32) fa_arg0_1C->v);
        /* fallthrough */
    case 1:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v < 0) {
            fa_arg0_7->v = (s8) (fa_arg0_7->v + 1);
            break;
        }
        fa_arg0_30->v = (f32) (fa_arg0_30->v + fa_arg0_54->v);
        fa_arg0_34->v = (f32) (fa_arg0_34->v + fa_arg0_58->v);
        fa_arg0_38->v = (f32) (fa_arg0_38->v + fa_arg0_5C->v);
        fa_arg0_80->v = (f32) (fa_arg0_80->v + fa_arg0_74->v);
    case 2:
        break;
    }
}

static s32 cont_fade_move(PLW *wk) {
    s32 ret;
    s8 r;

    ret = 0;
    r = wk->routine_2;
    switch (r) {
    case 0:
        wk->routine_2 = r + 1;
        wk->timer = 0x50;
        wk->disp_flags |= 0x20;
        wk->alpha = 1.0f;
        wk->unk_058 = (continue_ang[7] - wk->rot_y) / (f32)wk->timer;
        wk->unk_070 = 1.0f / (f32)wk->timer;
        /* fallthrough */
    case 1:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_2++;
            ret = 1;
            wk->alpha = 0.0f;
            break;
        }
        wk->rot_y = wk->rot_y + wk->unk_058;
        wk->alpha = wk->alpha - wk->unk_070;
        break;
    case 2:
        ret = 1;
        break;
    }
    return ret;
}

static void cont_set_0002_sub(void *arg0) {
    PLW *wk = arg0;
    s16 n;

    wk->char_id = cont_player_id_return(arg0);
    n = (s16)((&player_work[wk->char_id].cont_timer)[1] / wk->unk_070);
    wk->vel_y = (s16)(n % 10) + wk->vel_x;
    wk->model_id = wk->vel_y;
    wk->model = model_work + 0xA0;
}

static void fade_screen(void) {

}

void continue_fade();
extern f32 cont_mul_tbl[];
extern s32 continue_model_no[];
static M2C_UNK continue_set00(s8 arg0) {
    struct pos3 { f32 x, y, z; };
    s8 i;
    s32 t;
    u8 *w;
    u8 *w0;

    CpSnd_sl_vo_Req(0, 8, 0);
    if ((w0 = (u8 *) Pull_work(0, 5, 1)) == 0) {
        return;
    }
    M2C_FIELD(w0, void (**)(), 0x10) = cont_set_move;
    w0[2] = 0;
    w0[0x23] = 1;
    w0[0x20] = 0;
    w0[6] = 0;
    w0[7] = 0;
    *(struct pos3 *)(w0 + 0x30) = *(struct pos3 *)&continue_pos[0];
    *(struct pos3 *)(w0 + 0x7C) = *(struct pos3 *)&continue_ang[0];
    M2C_FIELD(w0, s32 *, 0x90) = 0;
    M2C_FIELD(w0, s32 *, 0x94) = 0;
    M2C_FIELD(w0, s16 *, 0x88) = M2C_FIELD(w0, s16 *, 0x90);
    M2C_FIELD(w0, u8 **, 0x2C) = model_work + 0xA0;
    M2C_FIELD(w0, s16 *, 0x1C) = 0;
    M2C_FIELD(w0, s16 *, 0x1E) = 0;
    M2C_FIELD(w0, s32 *, 0x28) = 0xF;
    w = (u8 *) Pull_work(0, 5, 1);
    if (w == 0) {
        return;
    }
    M2C_FIELD(w, void (**)(), 0x10) = cont_set_move;
    w[2] = 0;
    w[0x23] = 0;
    w[0x20] = 0;
    w[6] = 0;
    w[7] = 0;
    *(struct pos3 *)(w + 0x30) = *(struct pos3 *)&continue_pos[9];
    *(struct pos3 *)(w + 0x7C) = *(struct pos3 *)&continue_ang[9];
    M2C_FIELD(w, s32 *, 0x90) = 1;
    M2C_FIELD(w, s32 *, 0x94) = 1;
    M2C_FIELD(w, s16 *, 0x88) = M2C_FIELD(w, s16 *, 0x90);
    M2C_FIELD(w, u8 **, 0x2C) = model_work + 0xA0;
    M2C_FIELD(w, s16 *, 0x1C) = 0;
    M2C_FIELD(w, s16 *, 0x1E) = 0;
    M2C_FIELD(w, s32 *, 0x28) = 0x100F;
    M2C_FIELD(w, u8 **, 0xBC) = w0 + 0xC0;
    M2C_FIELD(w, u8 **, 0x18) = w0;
    for (i = 0; i < 3; i++) {
        w = (u8 *) Pull_work(0, 5, 1);
        if (w == 0) {
            return;
        }
        M2C_FIELD(w, void (**)(), 0x10) = cont_set_move;
        w[2] = 0;
        w[0x23] = 2;
        w[0x20] = i;
        M2C_FIELD(w, f32 *, 0x70) = cont_mul_tbl[i];
        w[6] = 0;
        w[7] = 0;
        *(struct pos3 *)(w + 0x30) = *(struct pos3 *)&continue_pos[9];
        *(struct pos3 *)(w + 0x7C) = *(struct pos3 *)&continue_ang[9];
        t = continue_model_no[i];
        M2C_FIELD(w, s32 *, 0x90) = t;
        M2C_FIELD(w, s32 *, 0x94) = t;
        M2C_FIELD(w, s16 *, 0x88) = M2C_FIELD(w, s16 *, 0x90);
        M2C_FIELD(w, u8 **, 0x2C) = model_work + 0xA0;
        M2C_FIELD(w, s32 *, 0x28) = 0x100F;
        M2C_FIELD(w, s16 *, 0x1C) = 0;
        M2C_FIELD(w, s16 *, 0x1E) = 0;
        M2C_FIELD(w, u8 **, 0xBC) = w0 + 0xC0;
        M2C_FIELD(w, u8 **, 0x18) = w0;
    }
    continue_fade();
    CpSnd_stream_play(0x16);
}

typedef struct { f32 x, y, z; } Vec3;
extern u8 model_work[];
static void continue_set01(void *arg0) {
    s32 temp_s0;
    u8 *w;
    s32 temp_a2;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x18);
    w = (u8 *) Pull_work(0, 5, 1);
    if (w != 0) {
        M2C_FIELD(w, void (**)(), 0x10) = cont_set_move;
        w[2] = 0;
        w[0x23] = 3;
        *(Vec3 *)(w + 0x30) = *(Vec3 *)(continue_pos + 9);
        *(Vec3 *)(w + 0x7C) = *(Vec3 *)(continue_ang + 9);
        temp_a2 = M2C_FIELD(arg0, s32 *, 0x94) + 0x28;
        M2C_FIELD(w, s32 *, 0x90) = temp_a2;
        M2C_FIELD(w, s32 *, 0x94) = temp_a2;
        M2C_FIELD(w, s16 *, 0x88) = M2C_FIELD(w, s16 *, 0x90);
        M2C_FIELD(w, u8 **, 0x2C) = model_work + 0xA0;
        M2C_FIELD(w, s32 *, 0x28) = 0x100F;
        M2C_FIELD(w, s16 *, 0x1C) = 0;
        M2C_FIELD(w, s16 *, 0x1E) = 0;
        M2C_FIELD(w, s32 *, 0xBC) = temp_s0 + 0xC0;
        M2C_FIELD(w, s32 *, 0x18) = temp_s0;
    }
}

extern u8 model_work[];
static void continue_set02(s32 arg0) {
    struct pos3 { f32 x, y, z; };
    void *temp_v0;

    temp_v0 = (void *) Pull_work(0, 5, 1);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = cont_set_move;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 3;
        *(struct pos3 *)((u8 *)temp_v0 + 0x30) = *(struct pos3 *)&continue_pos[9];
        *(struct pos3 *)((u8 *)temp_v0 + 0x7C) = *(struct pos3 *)&continue_ang[9];
        M2C_FIELD(temp_v0, s32 *, 0x90) = 0xFE;
        M2C_FIELD(temp_v0, s32 *, 0x94) = 0xFE;
        M2C_FIELD(temp_v0, s16 *, 0x88) = M2C_FIELD(temp_v0, s16 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0xA0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x100F;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = 0;
        M2C_FIELD(temp_v0, s32 *, 0xBC) = arg0 + 0xC0;
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    }
}

void continue_fade(void) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 1));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))fade_screen;
        temp_v0->disp_on = 1;
        temp_v0->disp_flags = 0x40421;
        temp_v0->pos3d_z_bits = 0xC1400000;
        temp_v0->alpha_bits = 0x3F000000;
        temp_v0->color_r_bits = 0;
        temp_v0->color_g_bits = 0;
        temp_v0->color_b_bits = 0;
    }
}
