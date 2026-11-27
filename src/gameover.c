#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 draw_dm00[];
extern void (*gameover_main_jmp__38[])();
s32 GameoverMainMove();
s32 GameoverMainMove(void) {
    gameover_main_jmp__38[Sys->unk_000[3]]();
    Work_move(5);
    return GameTransSet((void *)draw_dm00);
}

extern s32 RAM_FREE_WORK_START;
M2C_UNK sdContVoiceLoadN();
extern s32 gover_gp;
extern s8 gover_id;
void gameover_load(void);
void gameover_load(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[3] = 2;
        Sys->unk_000[0x2E] = 1;
        Sys->unk_03B[0xD7] = 1;
        Palette_Init(2);
        Texture_Init();
        Work_init_all();
        LoadReqKill();
        camera_init(0);
        bg_set(0);
        fog_init(0);
        light_set(0);
        screen_init();
        if (Sys->unk_03B[0x1E] != 0) {
            u8 *base = (u8 *)RAM_FREE_WORK_START;
            memcpy(base + 0x360000, base + 0x60000, 0x12B000);
            load_set(7);
            load_set(8);
            load_set(0x16);
        } else {
            load_set(7);
            load(8);
            load(0x16);
        }
        sdContVoiceLoadN();
        if (Sys->unk_03B[0xCD] == 0) {
            if (Sys->unk_000[0x2C] & 1) {
                gover_id = 0;
            } else {
                gover_id = 1;
            }
        } else {
            gover_id = Sys->unk_13F[0];
        }
        gover_gp = *(s32 *)((u8 *)&player_work->unk_558[0x1C] + gover_id * 0x5D0);
    }
}

extern s32 gover_gp;
extern s8 gover_id;
void gameover_init(void);
void gameover_init(void) {
    s32 temp_a0;

    Sys->unk_000[3] += 1;
    Sys->unk_000[0x2E] = 1;
    Sys->unk_03B[0xD7] = 1;
    if (Sys->unk_03B[0xCD] == 0) {
        if (Sys->unk_000[0x2C] & 1) {
            gover_id = 0;
        } else {
            gover_id = 1;
        }
    } else {
        gover_id = Sys->unk_13F[0];
    }
    temp_a0 = gover_id * 0x174;
    gover_gp = ((s32 *)&player_work->unk_558[0x1C])[temp_a0];
    if ((M2C_FIELD(Sys, s8 *, 0x17F) != 0) || (Sys->unk_03B[3] == 0)) {
        continue_fade();
    }
}

static void sand_storm_set();
static void name_entry_set(void);
static M2C_UNK gemeover_set00(void);
static M2C_UNK gemeover_set01(void);
void gameover_move(void);
void gameover_move(void) {
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s8 *var_a1;
    s8 temp_v1;

    temp_v1 = Sys->unk_000[4];
    var_a1 = &Sys->unk_000[4];
    switch (temp_v1) {
    case 0:
        Sys->unk_000[4] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x1E;
        break;
    case 1:
        temp_v1_2 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v1_2;
        if ((s16) temp_v1_2 <= 0) {
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x78;
            if (((Sys->unk_000[0x2C] != 0) || (M2C_FIELD(Sys, s8 *, 0x178) != 0)) && (Sys->unk_033[3] == 0)) {
                if (M2C_FIELD(Sys, s8 *, 0x178) != 0) {
                    Sys->unk_000[4] += 1;
                    M2C_FIELD(Sys, s16 *, 8) = 0x78;
                    name_entry_set();
                    CpSnd_stream_play(0x17);
                    break;
                }
                Sys->unk_03B[0xD7] = 0;
                sand_storm_set();
                CpSnd_stream_play(0x18);
                break;
            }
            sand_storm_set();
            CpSnd_stream_play(0x18);
            break;
        }
    default:
        break;
    case 2:
        temp_v1_3 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v1_3;
        if ((s16) temp_v1_3 <= 0) {
            var_a1 = (s8 *)6;
            Sys->unk_000[4] = 6;
            M2C_FIELD(Sys, s16 *, 8) = 0xF0;
        }
        temp_a0 = M2C_FIELD(Sys, s16 *, 8);
        if (temp_a0 == 0x3C) {
            gemeover_set00();
            gemeover_set01();
            break;
        }
        break;
    case 3:
        temp_v1_4 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v1_4;
        if ((s16) temp_v1_4 <= 0) {
            Sys->unk_000[4] += 1;
            Sys->unk_03B[0xD7] = 0;
            break;
        }
        break;
    case 4:
        if (M2C_FIELD(Sys, s8 *, 0x178) == 0) {
            M2C_FIELD(Sys, s16 *, 8) = 0x78;
            Sys->unk_000[4] += 1;
            sand_storm_set();
            CpSnd_stream_play(0x18);
            break;
        }
        break;
    case 5:
        temp_v1_5 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v1_5;
        if ((s16) temp_v1_5 <= 0) {
            var_a1 = Sys->unk_000;
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0xF0;
        }
        temp_a0_2 = M2C_FIELD(Sys, s16 *, 8);
        if (temp_a0_2 == 0x3C) {
            gemeover_set00();
            gemeover_set01();
            break;
        }
        break;
    case 6:
        temp_v1_6 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v1_6;
        if ((s16) temp_v1_6 <= 0) {
            Work_init_all();
            Sys->unk_000[3] += 1;
            Sys->unk_000[4] = 0;
            Sys->unk_000[6] = 0;
            Sys->unk_000[7] = 0;
            AutoSaveInit();
        }
        break;
    }
}

s32 AutoSave();
void gameover_save();
void gameover_save(void) {
    if (AutoSave() == 0) {
        Sys->unk_000[3] += 1;
    }
}

void gameover_exit(void);
void gameover_exit(void) {
    sdStreamStopN();
    Sys->unk_000[2] = 6;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    if (Sys->unk_000[0x26] == 0) {
        Sys->unk_000[0x27] = 1;
    } else {
        Sys->unk_000[0x27] = 3;
    }
}

extern void (*gover_move_jp__136[2])();
static void gover_set_move();
static void gover_set_move(void *arg0) {
    gover_move_jp__136[M2C_FIELD(arg0, s8 *, 0x23)]();
}

extern u8 gover_pos[];
extern u8 gover_ang[];
extern u8 gover_scl[];
void gover_set_0000(void *arg0);
void gover_set_0000(void *arg0) {
    struct gov_tbl { f32 v[9]; };
    u8 *w = (u8 *)arg0;
    s8 st;

    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        w[2] = 1;
        *(s16 *)(w + 0x1C) = 0x3C;
        *(f32 *)(w + 0x54) = (((struct gov_tbl *)(gover_pos + 12))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x30)) / (f32)*(s16 *)(w + 0x1C);
        *(f32 *)(w + 0x58) = (((struct gov_tbl *)(gover_pos + 16))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x34)) / (f32)*(s16 *)(w + 0x1C);
        *(f32 *)(w + 0x5C) = (((struct gov_tbl *)(gover_pos + 20))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x38)) / (f32)*(s16 *)(w + 0x1C);
        *(f32 *)(w + 0x74) = (((struct gov_tbl *)(gover_ang + 16))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x80)) / (f32)*(s16 *)(w + 0x1C);
    case 1:
        *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) - 1;
        if (*(s16 *)(w + 0x1C) < 0) {
            w[4] = w[4] + 1;
            *(s16 *)(w + 0x1C) = 0x3C;
            break;
        }
        *(f32 *)(w + 0x30) = *(f32 *)(w + 0x30) + *(f32 *)(w + 0x54);
        *(f32 *)(w + 0x34) = *(f32 *)(w + 0x34) + *(f32 *)(w + 0x58);
        *(f32 *)(w + 0x38) = *(f32 *)(w + 0x38) + *(f32 *)(w + 0x5C);
        *(f32 *)(w + 0x80) = *(f32 *)(w + 0x80) + *(f32 *)(w + 0x74);
        break;
    case 2:
        *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) - 1;
        if (*(s16 *)(w + 0x1C) <= 0) {
            w[4] = w[4] + 1;
            *(s16 *)(w + 0x1C) = 0x3C;
            *(f32 *)(w + 0x54) = (((struct gov_tbl *)(gover_pos + 24))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x30)) / (f32)*(s16 *)(w + 0x1C);
            *(f32 *)(w + 0x58) = (((struct gov_tbl *)(gover_pos + 28))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x34)) / (f32)*(s16 *)(w + 0x1C);
            *(f32 *)(w + 0x5C) = (((struct gov_tbl *)(gover_pos + 32))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x38)) / (f32)*(s16 *)(w + 0x1C);
            *(f32 *)(w + 0x70) = (((struct gov_tbl *)(gover_scl + 24))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x48)) / (f32)*(s16 *)(w + 0x1C);
            *(f32 *)(w + 0x74) = (((struct gov_tbl *)(gover_scl + 28))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x4C)) / (f32)*(s16 *)(w + 0x1C);
            *(f32 *)(w + 0x78) = (((struct gov_tbl *)(gover_scl + 32))[((s8 *)w)[0x20]].v[0] - *(f32 *)(w + 0x50)) / (f32)*(s16 *)(w + 0x1C);
        }
        break;
    case 3:
        *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) - 1;
        if (*(s16 *)(w + 0x1C) < 0) {
            w[4] = w[4] + 1;
            w[2] = 0;
            break;
        }
        *(f32 *)(w + 0x30) = *(f32 *)(w + 0x30) + *(f32 *)(w + 0x54);
        *(f32 *)(w + 0x34) = *(f32 *)(w + 0x34) + *(f32 *)(w + 0x58);
        *(f32 *)(w + 0x38) = *(f32 *)(w + 0x38) + *(f32 *)(w + 0x5C);
        *(f32 *)(w + 0x48) = *(f32 *)(w + 0x48) + *(f32 *)(w + 0x70);
        *(f32 *)(w + 0x4C) = *(f32 *)(w + 0x4C) + *(f32 *)(w + 0x74);
        *(f32 *)(w + 0x50) = *(f32 *)(w + 0x50) + *(f32 *)(w + 0x78);
        break;
    case 4:
        Push_work();
        break;
    }
}

void gover_set_0001();
void gover_set_0001(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x54]; f32 v; } *fa_arg0_54;
    struct { s8 p[0x60]; f32 v; } *fa_arg0_60;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_60 = (void *)arg0;
    fa_arg0_54 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_a1 = fa_arg0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_4->v = (s8) (temp_a1 + 1);
        fa_arg0_28->v = (s32) (fa_arg0_28->v | 0x20);
        fa_arg0_60->v = 0.0f;
        fa_arg0_2->v = 1;
        fa_arg0_1C->v = 0x3C;
        fa_arg0_54->v = (f32) (1.0f / (f32) fa_arg0_1C->v);
        /* fallthrough */
    case 1:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v <= 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_1C->v = 0x3C;
            fa_arg0_60->v = 1.0f;
            break;
        }
        fa_arg0_60->v = (f32) (fa_arg0_60->v + fa_arg0_54->v);
        break;
    case 2:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v < 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_1C->v = 0x5A;
            fa_arg0_54->v = (f32) (1.0f / (f32) fa_arg0_1C->v);
            break;
        }
        break;
    case 3:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v <= 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 0;
            break;
        }
        fa_arg0_60->v = (f32) (fa_arg0_60->v - fa_arg0_54->v);
        break;
    case 4:
        Push_work();
        break;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 model_work[];
extern u8 gover_ang[];
extern u8 gover_pos[];
extern u8 gover_scl[];
static M2C_UNK gemeover_set00(void) {
    struct gov_v3 { f32 x, y, z; };
    PLW *p;
    s32 i;
    struct gov_v3 *pos;
    struct gov_v3 *ang;
    struct gov_v3 *scl;

    pos = (struct gov_v3 *)gover_pos;
    ang = (struct gov_v3 *)gover_ang;
    scl = (struct gov_v3 *)gover_scl;
    for (i = 0; ((i << 0x18) >> 0x18) < 2; i = ((i + 1) << 0x18) >> 0x18) {
        if ((p = (PLW *)Pull_work(0, 5, 0)) == 0) {
            return;
        }
        p->move = (void (*)(PLW *))gover_set_move;
        p->unk_002 = 0;
        p->unk_023 = 0;
        p->unk_020 = (s8)i;
        *(struct gov_v3 *)&p->unk_030 = *pos;
        *(struct gov_v3 *)&p->unk_07C = *ang;
        *(struct gov_v3 *)&p->unk_048 = *scl;
        p->vel_x = ((i << 0x18) >> 0x18) + 0xF8;
        p->unk_088 = p->vel_x;
        M2C_FIELD(p, u8 **, 0x2C) = model_work + 0xA0;
        p->timer = 0;
        p->timer2 = 0;
        p->disp_flags = 0x15;
        pos += 3;
        ang += 3;
        scl += 3;
    }
}

extern s32 gp_model_no[];
extern f32 gpnum_pos[];
extern u8 gpnum_scl[];
extern f32 gpresult_pos[];
static M2C_UNK gemeover_set01(void) {
#pragma divbyzerocheck on
    struct gov_v3 { f32 x, y, z; };
    s32 d;
    PLW *p;
    s32 div;
    s32 i;
    f32 *pos;
    s32 gp;
    s32 *mdl;
    f32 *pos2;
    struct gov_v3 *scl;

    if (Sys->unk_033[3] == 0 && Sys->unk_03B[0xD5] == 0 && Sys->unk_03B[0xB] != 1) {
    pos = gpresult_pos;
    mdl = gp_model_no;
    for (i = 0; i < 8; i++) {
        if ((p = (PLW *)Pull_work(0, 5, 0)) == 0) {
            return;
        }
        p->move = (void (*)(PLW *))gover_set_move;
        p->unk_002 = 0;
        p->unk_023 = 1;
        p->unk_030 = *pos;
        p->unk_034 = -3.66f;
        p->unk_038 = -9.9f;
        *(struct gov_v3 *)&p->unk_07C = *(struct gov_v3 *)(gover_ang + 0x3C);
        p->unk_048 = 0.63f;
        p->unk_04C = 0.63f;
        p->unk_050 = 0.63f;
        p->vel_x = *mdl;
        p->unk_088 = p->vel_x;
        M2C_FIELD(p, u8 **, 0x2C) = model_work + 0xA0;
        p->scale_x = 1.0f;
        p->scale_y = 1.0f;
        p->scale_z = 0.0f;
        p->disp_flags = 0x411;
        pos++;
        mdl++;
    }
    gp = gover_gp;
    if (gp < 0) {
        if ((p = (PLW *)Pull_work(0, 5, 0)) == 0) {
            return;
        }
        p->move = (void (*)(PLW *))gover_set_move;
        p->unk_002 = 0;
        p->unk_023 = 1;
        p->unk_030 = -3.024f;
        p->unk_034 = -5.0f;
        p->unk_038 = -9.9f;
        *(struct gov_v3 *)&p->unk_07C = *(struct gov_v3 *)(gover_ang + 0x3C);
        *(struct gov_v3 *)&p->unk_048 = *(struct gov_v3 *)gpnum_scl;
        gp = -gp;
        p->disp_flags = 0x411;
        p->scale_x = 1.0f;
        p->scale_y = 1.0f;
        p->scale_z = 1.0f;
        p->vel_x = 0x9D;
        p->unk_088 = p->vel_x;
        M2C_FIELD(p, u8 **, 0x2C) = model_work + 0xA0;
    }
    div = 1000000;
    pos2 = gpnum_pos;
    scl = (struct gov_v3 *)gpnum_scl;
    for (i = 0; i < 7; i++) {
        if ((p = (PLW *)Pull_work(0, 5, 0)) == 0) {
            return;
        }
        p->move = (void (*)(PLW *))gover_set_move;
        p->unk_002 = 0;
        p->unk_023 = 1;
        p->unk_030 = *pos2;
        p->unk_034 = -5.0f;
        p->unk_038 = -9.9f;
        *(struct gov_v3 *)&p->unk_07C = *(struct gov_v3 *)(gover_ang + 0x3C);
        *(struct gov_v3 *)&p->unk_048 = *scl;
        p->disp_flags = 0x411;
        p->scale_x = 1.0f;
        p->scale_y = 1.0f;
        p->scale_z = 1.0f;
        d = gp / div;
        d = d % 10;
        gp -= d * div;
        div /= 10;
        p->vel_x = d + 0x6E;
        p->unk_088 = p->vel_x;
        M2C_FIELD(p, u8 **, 0x2C) = model_work + 0xA0;
        pos2++;
        scl++;
    }
    if ((p = (PLW *)Pull_work(0, 5, 0)) == 0) {
        return;
    }
    p->move = (void (*)(PLW *))gover_set_move;
    p->unk_002 = 0;
    p->unk_023 = 1;
    p->unk_030 = 3.496f;
    p->unk_034 = -5.0f;
    p->unk_038 = -9.9f;
    *(struct gov_v3 *)&p->unk_07C = *(struct gov_v3 *)(gover_ang + 0x3C);
    *(struct gov_v3 *)&p->unk_048 = *(struct gov_v3 *)gpnum_scl;
    p->disp_flags = 0x411;
    p->scale_x = 1.0f;
    p->scale_y = 1.0f;
    p->scale_z = 1.0f;
    p->vel_x = 0x9E;
    p->unk_088 = p->vel_x;
    M2C_FIELD(p, u8 **, 0x2C) = model_work + 0xA0;
    }
}
#pragma divbyzerocheck off

static void sand_storm(PLW *wk);
static void sand_storm_set(void) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 5, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))sand_storm;
        M2C_FIELD(Sys, s16 *, 0xE) = -1;
    }
}

f32 flSin(f32);
f32 flCos(f32);
extern u8 model_work[];
static void sand_storm(PLW *wk);
static void sand_storm(PLW *wk) {
    s8 st = wk->unk_004;
    switch (st) {
    case 0:
        wk->unk_004 = st + 1;
        wk->timer2 = 0;
        wk->disp_flags |= 0x4001;
        wk->unk_002 = 1;
        wk->unk_054_bits = 0x3B800000;
        wk->unk_058_bits = 0x3B800000;
        wk->unk_038 = -10.0f;
        wk->unk_088 = 0x41;
        wk->unk_02C = &model_work[0x40];
        break;
    case 1:
        M2C_FIELD(wk, f32 *, 0x100) = wk->unk_054 * (16.0f * flSin(3.1415927f * wk->timer2 / 180.0f));
        M2C_FIELD(wk, f32 *, 0x104) = wk->unk_058 * (16.0f * flCos(3.1415927f * wk->timer2 / 180.0f));
        wk->timer2 += 0x200;
        break;
    }
}

static void name_entry_set2(void);
static void name_entry_move(s32 a0);
static void name_entry_set(void) {
    PLW *var_s0;
    int var_s1;
    int var_s1_2;
    int var_s1_3;
    int var_s2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;

    if (M2C_FIELD(Sys, s8 *, 0x178) & 1) {
        var_s0 = player_work;
    } else {
        var_s0 = &player_work[1];
    }
    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, u8 **, 0x10) = (void *)name_entry_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x14) = var_s0;
        temp_v0_2 = (void *) (Pull_work(0, 5, 0));
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0_2, u8 **, 0x10) = (void *)name_entry_move;
            M2C_FIELD(temp_v0_2, s8 *, 0x23) = 0;
            M2C_FIELD(temp_v0_2, s8 *, 0x20) = 1;
            var_s1 = 0;
            M2C_FIELD(temp_v0_2, s8 *, 0x21) = (s8) var_s0->unk_558[0x15];
            M2C_FIELD(temp_v0_2, PLW **, 0x14) = var_s0;
loop_6:
            temp_v0_3 = (void *) (Pull_work(0, 5, 0));
            if (temp_v0_3 != 0) {
                M2C_FIELD(temp_v0_3, u8 **, 0x10) = (void *)name_entry_move;
                M2C_FIELD(temp_v0_3, s8 *, 0x23) = 1;
                M2C_FIELD(temp_v0_3, s8 *, 0x20) = var_s1;
                M2C_FIELD(temp_v0_3, s8 *, 0x21) = 0;
                var_s1 += 1;
                M2C_FIELD(temp_v0_3, PLW **, 0x14) = var_s0;
                if (var_s1 >= 3) {
                    var_s1_2 = 0;
loop_9:
                    temp_v0_4 = (void *) (Pull_work(0, 5, 0));
                    if (temp_v0_4 != 0) {
                        M2C_FIELD(temp_v0_4, u8 **, 0x10) = (void *)name_entry_move;
                        M2C_FIELD(temp_v0_4, s8 *, 0x23) = 2;
                        M2C_FIELD(temp_v0_4, s8 *, 0x20) = var_s1_2;
                        M2C_FIELD(temp_v0_4, s8 *, 0x21) = 0;
                        var_s1_2 += 1;
                        M2C_FIELD(temp_v0_4, PLW **, 0x14) = var_s0;
                        if (var_s1_2 >= 4) {
                            var_s1_3 = 1;
                            do {
                                var_s2 = 0;
                                do {
                                    temp_v0_5 = (void *) (Pull_work(0, 5, 0));
                                    if (temp_v0_5 == 0) return;
                                    M2C_FIELD(temp_v0_5, u8 **, 0x10) = (void *)name_entry_move;
                                    M2C_FIELD(temp_v0_5, s8 *, 0x23) = 2;
                                    M2C_FIELD(temp_v0_5, s8 *, 0x20) = var_s2;
                                    M2C_FIELD(temp_v0_5, s8 *, 0x21) = var_s1_3;
                                    var_s2 += 1;
                                    M2C_FIELD(temp_v0_5, PLW **, 0x14) = var_s0;
                                } while (var_s2 < 3);
                                var_s1_3 += 1;
                            } while (var_s1_3 < 8);
                            name_entry_set2();
                        } else {
                            goto loop_9;
                        }
                    }
                } else {
                    goto loop_6;
                }
            }
        }
    }
}

static void name_entry_move(s32 a0);
static void name_entry_set2(void) {
    PLW *var_s0;
    s32 var_s1;
    s8 var_s2;
    void *temp_v0;

    if (M2C_FIELD(Sys, s8 *, 0x178) & 1) {
        var_s0 = player_work;
        var_s2 = 1;
    } else {
        var_s0 = &player_work[1];
        var_s2 = 2;
    }
    var_s1 = 0;
loop_4:
    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)name_entry_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 3;
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s1;
        var_s1 += 1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x14) = var_s0;
        M2C_FIELD(temp_v0, s8 *, 1) = var_s2;
        if (var_s1 < 3) {
            goto loop_4;
        }
    }
}

static void mdl_pos_set();
static void mdl_pos_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((M2C_FIELD(arg1, f32 *, 0xC) - M2C_FIELD(arg1, f32 *, 0)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((M2C_FIELD(arg1, f32 *, 0x10) - M2C_FIELD(arg1, f32 *, 4)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) ((M2C_FIELD(arg1, f32 *, 0x14) - M2C_FIELD(arg1, f32 *, 8)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
}

static void mdl_rot_set();
static void mdl_rot_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) ((M2C_FIELD(arg1, f32 *, 0x10) - M2C_FIELD(arg1, f32 *, 4)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) ((M2C_FIELD(arg1, f32 *, 0x14) - M2C_FIELD(arg1, f32 *, 8)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
}

static void rate_add();
static void rate_add(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(arg0, f32 *, 0x30) + M2C_FIELD(arg0, f32 *, 0x54));
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) + M2C_FIELD(arg0, f32 *, 0x58));
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) + M2C_FIELD(arg0, f32 *, 0x5C));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x74));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x78));
}

static void entry_mv00(s32 arg0, s32 unused);
static void entry_mv02(s32 arg0, s32 unused);
static void entry_mv03(s32 arg0, s32 unused);
static void name_entry_move(s32 a0) {
 s8 x = M2C_FIELD(a0, s8 *, 0x23);
switch(x) { case 0: case 1: entry_mv00(a0,x); break; case 2: entry_mv02(a0,x); break; case 3: entry_mv03(a0,x); break; }
}

extern u8 name_pos_tbl0[];
extern u8 name_rot_tbl0[];
extern u16 name_mdl_tbl0[];
static void entry_mv00(s32 arg0, s32 unused) {
    u8 *w = (u8 *)arg0;
    u8 *t0;
    u16 id;
    s8 st;
    s8 n;
    s16 c;

    st = w[4];
    t0 = *(u8 **)(w + 0x14);
    switch (st) {
    case 0:
        w[4] = st + 1;
        w[2] = 1;
        *(s16 *)(w + 0x1C) = 0x78;
        *(s32 *)(w + 0x28) |= 0x2D;
        *(f32 *)(w + 0x60) = 1.0f;
        mdl_pos_set(w, name_pos_tbl0);
        mdl_rot_set(w, name_rot_tbl0);
        if (((s8 *)w)[0x23] == 0) {
            id = name_mdl_tbl0[((s8 *)w)[0x20] + w[0x21]];
        } else {
            switch (((s8 *)w)[0x20]) {
            case 0:
                n = t0[0x550];
                if (n < 9) {
                    w[2] = 0;
                } else {
                    id = (n + 1) / 10 + 0x5A;
                }
                break;
            case 1:
                id = ((((s8 *)t0)[0x550] + 1) % 10) + 100;
                break;
            case 2:
                n = t0[0x550];
                if (n < 3) {
                    id = n + 0xFA;
                } else {
                    id = 0xFD;
                }
                break;
            }
        }
        *(s16 *)(w + 0x88) = id;
        *(u8 **)(w + 0x2C) = model_work + 0xA0;
        break;
    case 1:
        rate_add(w);
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c <= 0) {
            w[4] = w[4] + 1;
            Sys->unk_03B[0xD7] = 0;
        }
        break;
    case 2:
        if (((s8 *)t0)[0x4CE] == 5) {
            w[4] = st + 1;
            *(s16 *)(w + 0x1C) = 0x14;
        }
        break;
    case 3:
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c <= 0) {
            st = w[4] + 1;
            w[4] = st;
            *(s16 *)(w + 0x1C) = 100;
            *(f32 *)(w + 0x70) = -1.0f / (f32)*(s16 *)(w + 0x1C);
            mdl_pos_set(w, name_pos_tbl0 + 0xC);
            mdl_rot_set(w, name_rot_tbl0 + 0xC);
        }
        break;
    case 4:
        rate_add(w);
        *(f32 *)(w + 0x60) += *(f32 *)(w + 0x70);
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c <= 0) {
            Push_work();
        }
        break;
    }
}

extern u8 name_pos_tbl2[];
extern u8 name_rot_tbl2[];
extern f32 add_y_tbl__400[];
extern f32 add_x_tbl__401[];
extern s8 name_add_tbl__402[];
extern u8 name_cnv_tbl[];
static void entry_mv02(s32 arg0, s32 unused) {
    u8 *w = (u8 *)arg0;
    s8 *t0;
    u16 id;
    s8 st;
    s8 n;
    s16 c;
    s32 k;
    u8 a;

    st = w[4];
    t0 = *(s8 **)(w + 0x14);
    switch (st) {
    case 0:
        w[4] = st + 1;
        w[2] = 1;
        *(s16 *)(w + 0x1C) = 0x78;
        *(s32 *)(w + 0x28) |= 0x43D;
        *(f32 *)(w + 0x60) = 1.0f;
        mdl_pos_set(w, name_pos_tbl2 + ((s8 *)w)[0x20] * 0x24);
        mdl_rot_set(w, name_rot_tbl2);
        *(f32 *)(w + 0x34) += add_y_tbl__400[w[0x21]];
        if (w[0x21] == 0) {
            *(f32 *)(w + 0x48) = 1.0f;
            *(f32 *)(w + 0x4C) = 1.0f;
            *(f32 *)(w + 0x50) = 1.0f;
            *(f32 *)(w + 0x68) = 1.0f;
            *(f32 *)(w + 0x64) = 1.0f;
            *(f32 *)(w + 0x6C) = 0.0f;
        } else {
            *(f32 *)(w + 0x48) = 0.7f;
            *(f32 *)(w + 0x4C) = 0.7f;
            *(f32 *)(w + 0x50) = 0.7f;
            *(f32 *)(w + 0x6C) = 0.5f;
            *(f32 *)(w + 0x68) = 0.5f;
            *(f32 *)(w + 0x64) = 0.5f;
            *(f32 *)(w + 0x30) += add_x_tbl__401[w[0x21]];
            *(f32 *)(w + 0x38) -= 0.1f;
        }
        break;
    case 1:
        rate_add(w);
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c <= 0) {
            w[4] = w[4] + 1;
        }
        break;
    case 2:
        if (t0[0x4CE] == 5) {
            w[4] = st + 1;
            *(s16 *)(w + 0x1C) = 0x14;
        }
        break;
    case 3:
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c <= 0) {
            w[4] = w[4] + 1;
            *(s16 *)(w + 0x1C) = 100;
            *(f32 *)(w + 0x70) = -1.0f / (f32)*(s16 *)(w + 0x1C);
            mdl_pos_set(w, name_pos_tbl2 + (((s8 *)w)[0x20] * 3 + 1) * 0xC);
            mdl_rot_set(w, name_rot_tbl2 + 0xC);
            *(f32 *)(w + 0x34) += add_y_tbl__400[w[0x21]];
            a = w[0x21];
            if (a != 0) {
                *(f32 *)(w + 0x30) += add_x_tbl__401[a];
                *(f32 *)(w + 0x38) -= 0.1f;
            }
        }
        break;
    case 4:
        rate_add(w);
        *(f32 *)(w + 0x60) += *(f32 *)(w + 0x70);
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c <= 0) {
            Push_work();
            return;
        }
        break;
    }
    w[2] = 1;
    a = w[0x21];
    switch (a) {
    case 0:
        id = name_cnv_tbl[t0[((s8 *)w)[0x20] + 0x570]];
        break;
    default:
        k = t0[((s8 *)w)[0x20] + 0x570];
        k += name_add_tbl__402[a];
        if (k < 0) {
            k += 50;
        }
        if (k > 49) {
            k -= 50;
        }
        id = name_cnv_tbl[k];
        break;
    }
    if (id == 0xFF) {
        w[2] = 0;
    }
    if (w[0x21] == 0) {
        n = t0[0x4CE];
        if (n != 5 && n == ((s8 *)w)[0x20] && t0[0x4CF] == 0) {
            id = 0x3C;
            w[2] = 1;
        }
    }
    *(s16 *)(w + 0x88) = (s16)id + 0x6E;
    *(u8 **)(w + 0x2C) = model_work + 0xA0;
}

typedef struct { f32 x, y, z; } GoV3;
extern GoV3 flash_pos_tbl__449[3];
static void entry_mv03(s32 arg0, s32 unused) {
    u8 *w = (u8 *)arg0;
    s32 t0;
    s8 st;
    u16 id;
    s16 c;

    st = w[4];
    t0 = *(s32 *)(w + 0x14);
    switch (st) {
    case 0:
        if (!(M2C_FIELD(Sys, s8 *, 0x178) & ((s8 *)w)[1])) {
        w[4] = st + 1;
        w[2] = 1;
        *(s32 *)(w + 0x28) = 0x409;
        *(f32 *)(w + 0x84) = -20.0f;
        *(GoV3 *)(w + 0x30) = flash_pos_tbl__449[((s8 *)w)[0x20]];
        *(f32 *)(w + 0x6C) = 0.0f;
        *(f32 *)(w + 0x68) = 0.0f;
        *(f32 *)(w + 0x64) = 0.0f;
        *(s16 *)(w + 0x1C) = 10;
        *(f32 *)(w + 0x54) = 1.0f / (f32)*(s16 *)(w + 0x1C);
        id = name_cnv_tbl[M2C_FIELD(((s8 *)w)[0x20] + t0, s8 *, 0x570)];
        if (id == 0xFF) {
            w[2] = 0;
        }
        *(s16 *)(w + 0x88) = (s16)id + 0xB3;
        *(u8 **)(w + 0x2C) = model_work + 0xA0;
        } else {
            return;
        }
    case 1:
        *(f32 *)(w + 0x64) += *(f32 *)(w + 0x54);
        *(f32 *)(w + 0x68) += *(f32 *)(w + 0x54);
        *(f32 *)(w + 0x6C) += *(f32 *)(w + 0x54);
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c > 0) {
            break;
        }
        w[4] = w[4] + 1;
        *(s16 *)(w + 0x1C) = 10;
        *(f32 *)(w + 0x54) = -1.0f / (f32)*(s16 *)(w + 0x1C);
    case 2:
        c = *(s16 *)(w + 0x1C) - 1;
        *(s16 *)(w + 0x1C) = c;
        if (c <= 0) {
            Push_work();
        }
        break;
    }
}
