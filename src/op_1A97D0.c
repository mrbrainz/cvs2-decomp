#include "common.h"
#include "plw.h"
extern void (*op_sound_move_jp__342[])();
static void op_sound_move();
#include "m2c.h"
static void op_sound_set00(void);
void op_sound_005();

static void op_sound_enable_sub(s8 arg0);
static void sound_window_set(void);
extern s8 op_sound_buff[3];
extern CS_OPTION_WORK CS_Option_Work;
extern s8 option_init_tbl[];
extern s8 op_sound_f;
extern u8 op_sound_no[];
u16 op_swdata(void);
void sound_option_move(void);
void sound_option_move(void) {
    s32 sw;

    switch (Sys->unk_000[6]) {
    case 0:
        Sys->unk_000[6] += 1;
        cs_option_init_sub();
        load(0x27);
        load(7);
        return;
    case 1:
        if (LoadBusyCheck() == 0) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x14;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            option_set_common();
            op_sound_set00();
            op_sound_buff[0] = CS_Option_Work.unk_00[5] ^ 1;
            op_sound_buff[1] = CS_Option_Work.unk_00[0xB] ^ 1;
            op_sound_buff[2] = CS_Option_Work.unk_00[0xC] ^ 1;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        }
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[6] += 1;
        }
        break;
    case 3:
        if (shot_ok_ck_no_snd() != 0) {
            if (M2C_FIELD(Sys, s16 *, 0xC) == 5) {
                if (op_sound_buff[2] == 0) {
                    CpSnd_cm_sd_Req2(0x92, 8);
                }
                Sys->unk_000[6] = 7;
                return;
            }
            switch (M2C_FIELD(Sys, s16 *, 0xC)) {
            case 3:
                if (CS_Option_Work.unk_00[0xB] != 0) {
                    if (op_sound_buff[2] == 0) {
                        CpSnd_cm_sd_Req2(0x92, 8);
                    }
                    Sys->unk_000[6] = 4;
                    sound_window_set();
                    M2C_FIELD(Sys, s16 *, 8) = 0x1E;
                    sdStreamFadeOutN(0x1E);
                } else if (op_sound_buff[2] == 0) {
                    CpSnd_cm_sd_Req2(0x94, 8);
                }
                break;
            case 4:
                if (op_sound_buff[2] == 0) {
                    CpSnd_cm_sd_Req2(0x92, 8);
                }
                op_sound_buff[0] = option_init_tbl[5] ^ 1;
                CS_Option_Work.unk_00[0xC] = 1;
                CS_Option_Work.unk_00[0xB] = 1;
                break;
            }
        }
        if (M2C_FIELD(Sys, s16 *, 8) == 0) {
            if (shot_ng_ck_no_snd() != 0) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                if (M2C_FIELD(Sys, s16 *, 0xC) != 5) {
                    if (op_sound_buff[2] == 0) {
                        CpSnd_cm_sd_Req2(0x93, 8);
                    }
                    M2C_FIELD(Sys, s16 *, 0xC) = 5;
                    return;
                }
            }
            sw = op_swdata();
            if (sw & 3) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                if (op_sound_buff[2] == 0) {
                    CpSnd_cm_sd_Req2(0x90, 8);
                }
                if (sw & 1) {
                    M2C_FIELD(Sys, s16 *, 0xC) -= 1;
                }
                if (sw & 2) {
                    M2C_FIELD(Sys, s16 *, 0xC) += 1;
                }
                M2C_FIELD(Sys, s16 *, 0xC) = (M2C_FIELD(Sys, s16 *, 0xC) + 6) % 6;
                return;
            }
            if (sw & 0xC) {
                switch (M2C_FIELD(Sys, s16 *, 0xC)) {
                case 0:
                    if (op_sound_buff[2] == 0) {
                        CpSnd_cm_sd_Req2(0x91, 8);
                    }
                    if (sw & 4) {
                        op_sound_buff[0] -= 1;
                    }
                    if (sw & 8) {
                        op_sound_buff[0] += 1;
                    }
                    op_sound_buff[0] &= 1;
                    return;
                case 1:
                    if (op_sound_buff[2] == 0) {
                        CpSnd_cm_sd_Req2(0x91, 8);
                    }
                    if (sw & 4) {
                        CS_Option_Work.unk_00[0xB] -= 1;
                    }
                    if (sw & 8) {
                        CS_Option_Work.unk_00[0xB] += 1;
                    }
                    CS_Option_Work.unk_00[0xB] &= 1;
                    return;
                case 2:
                    if (op_sound_buff[2] == 0) {
                        CpSnd_cm_sd_Req2(0x91, 8);
                    }
                    if (sw & 4) {
                        CS_Option_Work.unk_00[0xC] -= 1;
                    }
                    if (sw & 8) {
                        CS_Option_Work.unk_00[0xC] += 1;
                    }
                    CS_Option_Work.unk_00[0xC] &= 1;
                    return;
                }
            }
        } else {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
        }
        break;
    case 4:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) > 0) {
            break;
        }
        Sys->unk_000[6] = 5;
        op_sound_f = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0x1E;
    case 5:
        if (M2C_FIELD(Sys, s16 *, 8) > 0) {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
            break;
        }
        if (shot_ng_ck_no_snd() != 0) {
            if (op_sound_buff[2] == 0) {
                CpSnd_cm_sd_Req2(0x93, 8);
            }
            Sys->unk_000[6] = 6;
            M2C_FIELD(Sys, s16 *, 8) = 0x1E;
            if (op_sound_buff[1] == 0) {
                CpSnd_stream_play(0x1D);
                sdStreamFadeInN(0x1E);
            } else {
                sdStreamStopN();
            }
            break;
        }
        if (shot_ok_ck_no_snd() != 0) {
            if (op_sound_f != 0) {
                op_sound_f = 0;
                sdStreamStopN();
                M2C_FIELD(Sys, s16 *, 8) = 0x1E;
            } else {
                op_sound_f = 1;
                sdStreamStartN(op_sound_no[M2C_FIELD(Sys, s16 *, 0xA)]);
            }
            break;
        }
        sw = op_swdata();
        if (sw & 0xC) {
            if (op_sound_buff[2] == 0) {
                CpSnd_cm_sd_Req2(0x90, 8);
            }
            if (sw & 4) {
                op_sound_enable_sub(-1);
            }
            if (sw & 8) {
                op_sound_enable_sub(1);
            }
            if (op_sound_f != 0) {
                op_sound_f = 0;
                sdStreamStopN();
                M2C_FIELD(Sys, s16 *, 8) = 0x1E;
            }
        }
        break;
    case 6:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[6] = 3;
        }
        break;
    case 7:
        Sys->unk_000[6] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x15;
        if (CS_Option_Work.unk_00[0xB] != (op_sound_buff[1] ^ 1)) {
            if (CS_Option_Work.unk_00[0xB] != 0) {
                CpSnd_stream_play(0x1D);
            } else {
                sdStreamStopN();
            }
        }
        if (CS_Option_Work.unk_00[5] != (op_sound_buff[0] ^ 1)) {
            CS_Option_Work.unk_00[5] = op_sound_buff[0] ^ 1;
            CS_SoundDefault();
        }
        screen_fade_set(-1, 0x14, 1);
        break;
    case 8:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            option_menu_return();
        }
        break;
    }
}

static void op_sound_add(s8 arg0);
static void op_sound_add(s8 arg0) {
    M2C_FIELD(Sys, s16 *, 0xA) += arg0;
    M2C_FIELD(Sys, s16 *, 0xA) = (s16) ((s32) (M2C_FIELD(Sys, s16 *, 0xA) + 0x23) % 35);
}

extern CS_OPTION_WORK CS_Option_Work;
extern u8 op_sound_no[];
extern u8 snd_ng_tbl[6];
extern u8 snd_ng_tbl2[4];
static void op_sound_enable_sub(s8 arg0) {
    s8 i;
    s8 n;

    switch (CS_Option_Work.unk_1F) {
    default:
        while (1) {
            n = 0;
            op_sound_add(arg0);
            for (i = 0; i < 6; i++) {
                if (snd_ng_tbl[i] != op_sound_no[((s16 *)Sys)[5]]) {
                    n++;
                }
            }
            if (n == 6) break;
            }
        break;
    case 1:
        if (CS_Option_Work.unk_40[0x10] != 0) {
            while (1) {
                n = 0;
                op_sound_add(arg0);
                for (i = 1; i < 3; i++) {
                    if (snd_ng_tbl[i] != op_sound_no[((s16 *)Sys)[5]]) {
                        n++;
                    }
                }
                if (n == 2) break;
            }
        } else {
            while (1) {
                n = 0;
                op_sound_add(arg0);
                for (i = 1; i < 6; i++) {
                    if (snd_ng_tbl[i] != op_sound_no[((s16 *)Sys)[5]]) {
                        n++;
                    }
                }
                if (n == 5) break;
            }
        }
        break;
    case 2:
        if (CS_Option_Work.unk_40[0x10] != 0) {
            while (1) {
                n = 0;
                op_sound_add(arg0);
                for (i = 0; i < 1; i++) {
                    if (snd_ng_tbl2[i] != op_sound_no[((s16 *)Sys)[5]]) {
                        n++;
                    }
                }
                if (n == 1) break;
            }
        } else {
            while (1) {
                n = 0;
                op_sound_add(arg0);
                for (i = 0; i < 4; i++) {
                    if (snd_ng_tbl2[i] != op_sound_no[((s16 *)Sys)[5]]) {
                        n++;
                    }
                }
                if (n == 4) break;
            }
        }
        break;
    case 3:
        if (CS_Option_Work.unk_40[0x10] != 0) {
            op_sound_add(arg0);
        } else {
            while (1) {
                n = 0;
                op_sound_add(arg0);
                for (i = 3; i < 6; i++) {
                    if (snd_ng_tbl[i] != op_sound_no[((s16 *)Sys)[5]]) {
                        n++;
                    }
                }
                if (n == 3) break;
            }
        }
        break;
    }
}

static void op_sound_move(void *arg0) {
    op_sound_move_jp__342[M2C_FIELD(arg0, s8 *, 0x23)]();
}

s32 op_dead_check(s32);
void op_sound_000();
void op_sound_000(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern u8 op_sound_001_pos[];
void op_sound_001(PLW *arg0);
void op_sound_001(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = (s8) Sys->unk_000[0xC];
        arg0->pos3d_y = *(f32 *)((u8 *)op_sound_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
        /* fallthrough */
    case 0x1:
        if ((op_dead_check((s32) arg0) == 0) && (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC))) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->timer = 6;
            arg0->unk_020 = (s8) Sys->unk_000[0xC];
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->pos3d_y = *(f32 *)((u8 *)op_sound_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 op_sound_002_pos[];
void op_sound_002(PLW *arg0);
void op_sound_002(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;
    f32 num;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->disp_flags = (s32) (arg0->disp_flags | 6);
        arg0->rot_x = 360.0f;
        arg0->rot_y = 360.0f;
        arg0->timer = 0xA;
        num = arg0->rot_x;
        arg0->unk_070 = num / (f32)arg0->timer;
        num = arg0->rot_y;
        arg0->unk_074 = num / (f32)arg0->timer;
        arg0->pos3d_x = -10.0f;
        arg0->pos3d_y = 30.0f;
        arg0->pos3d_z = 550.0f;
        arg0->unk_054 = -730.0f;
        arg0->unk_058 = 365.0f;
        arg0->unk_05C = -880.0f;
        arg0->unk_054 = (f32) ((arg0->unk_054 - arg0->pos3d_x) / (f32) arg0->timer);
        arg0->unk_058 = (f32) ((arg0->unk_058 - arg0->pos3d_y) / (f32) arg0->timer);
        arg0->unk_05C = (f32) ((arg0->unk_05C - arg0->pos3d_z) / (f32) arg0->timer);
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->rot_y = 0.0f;
                arg0->rot_x = 0.0f;
                arg0->timer2 = 0;
                arg0->pos3d_x = -730.0f;
                arg0->pos3d_z = -880.0f;
                break;
            }
            arg0->rot_x = (f32) (arg0->rot_x - arg0->unk_070);
            arg0->rot_y = (f32) (arg0->rot_y - arg0->unk_074);
            arg0->pos3d_x = (f32) (arg0->pos3d_x + arg0->unk_054);
            arg0->pos3d_y = (f32) (arg0->pos3d_y + arg0->unk_058);
            arg0->pos3d_z = (f32) (arg0->pos3d_z + arg0->unk_05C);
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer2 = (s16) (arg0->timer2 + 4);
            if ((s16)(arg0->timer2 + 0) > 0x168) {
                arg0->timer2 = 0;
            }
            arg0->rot_x = (f32) (arg0->timer2 * 2);
            arg0->rot_y = (f32) arg0->timer2;
            arg0->pos3d_y = *(f32 *)((u8 *)op_sound_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
            break;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

typedef struct {
    f32 f[4];
} Color4f;
extern Color4f op_argb_tbl[];
void op_sound_003(PLW *arg0);
void op_sound_003(PLW *arg0) {
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = (s8) Sys->unk_000[0xC];
        if (arg0->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
            *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
        } else {
            *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
        }
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            if (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC)) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_020 = (s8) Sys->unk_000[0xC];
                break;
            }
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                if (arg0->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
                    *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
                } else {
                    *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
                }
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern s8 op_sound_buff[3];
extern CS_OPTION_WORK CS_Option_Work;
void op_item_flash_sub(PLW *arg0);
static void op_sound_004_sub(PLW *arg0);
static void op_sound_004_sub(PLW *arg0) {
    s8 n;

    switch (arg0->unk_022) {
    case 0:
        n = op_sound_buff[0];
        break;
    case 1:
        n = CS_Option_Work.unk_00[0xB] ^ 1;
        break;
    case 2:
        n = CS_Option_Work.unk_00[0xC] ^ 1;
        break;
    }
    if (arg0->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
        if (arg0->unk_020 == n) {
            op_item_flash_sub(arg0);
            return;
        }
        *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
    } else if (arg0->unk_020 == n) {
        *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[8];
    } else {
        *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
    }
}

void op_sound_004(PLW *arg0);
void op_sound_004(PLW *arg0) {
    s8 temp_a2;

    temp_a2 = arg0->routine_0;
    switch (temp_a2) {
    case 0x0:
        arg0->routine_0 = (s8) (temp_a2 + 1);
        arg0->disp_on = 1;
        if (arg0->unk_022 == 2) {
            arg0->pos3d_y = -160.0f;
        }
        arg0->unk_021 = (s8) Sys->unk_000[0xC];
        arg0->routine_1 = 0;
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            if ((u8)arg0->unk_021 != (u8)Sys->unk_000[0xC]) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_021 = (s8) Sys->unk_000[0xC];
                break;
            }
            op_sound_004_sub(arg0);
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->routine_1 = 0;
                op_sound_004_sub(arg0);
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void op_sound_005(void) {

}

extern u8 snd_mes_tbl[];
void nfSetColor(s32);
void nfDisp(char *, f32, f32, f32);
char *strcpy(char *, const char *);
u32 strlen(const char *);
void op_sound_006(void *arg0);
void op_sound_006(void *arg0) {
    char buf[0x50];
    u8 *w = (u8 *)arg0;
    s8 st = *(s8 *)(w + 4);
    s8 col;
    u32 x;
    char **s0;
    f32 z;
    switch (st) {
    case 0:
        *(s8 *)(w + 4) = st + 1;
        *(s8 *)(w + 2) = 1;
    case 1:
        col = Sys->unk_000[6];
        if (col != 5 && col != 4) {
            *(s8 *)(w + 4) = 0x63;
            *(s8 *)(w + 2) = 0;
            return;
        }
        nfSetColor(0);
        z = 11.91f;
        s0 = *(char ***)(snd_mes_tbl + *(s16 *)((u8 *)Sys + 0xA) * 4);
        strcpy(buf, s0[0]);
        x = 0x1CE - (strlen(buf) >> 1) * 10;
        nfDisp(buf, (f32)x, 310.0f, z);
        strcpy(buf, s0[1]);
        x = 0x1CE - (strlen(buf) >> 1) * 10;
        nfDisp(buf, (f32)x, 338.0f, z);
        if (*(s16 *)((u8 *)Sys + 0xA) == 0x17 || *(s16 *)((u8 *)Sys + 0xA) == 0x18) {
            strcpy(buf, s0[2]);
            x = 0x1CE - (strlen(buf) >> 1) * 10;
            nfDisp(buf, (f32)x, 366.0f, z);
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

typedef struct { s32 id; s8 b4; s8 b5; s8 pad[2]; } SndSet00;
typedef struct { f32 x, y, z; } SndV3;
extern u8 model_work[];
extern u8 op_p3_tbl[];
void option_bg_set(s32 arg0);
extern SndSet00 sound_set00_tbl[2];
extern SndSet00 sound_set00_tbl3[6];
static void op_sound_set00(void) {
    PLW *wk;
    s32 i;
    SndSet00 *t;
    s32 k;
    f32 one;

    t = sound_set00_tbl;
    for (i = 0; (u32)i < 2; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_sound_move;
        wk->disp_flags = 1;
        wk->disp_on = 0;
        wk->vel_x = t->id;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = t->b4;
        *(SndV3 *)((u8 *)wk + 0x30) = *(SndV3 *)op_p3_tbl;
        *(SndV3 *)((u8 *)wk + 0x7C) = *(SndV3 *)(op_p3_tbl + 0xC);
        *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[t->b5];
        if ((one = 1.0f) != wk->color_r || one != wk->color_g || one != wk->color_b) {
            wk->disp_flags |= 0x400;
        }
        if (wk->alpha != 1.0f) {
            wk->disp_flags |= 0x20;
        }
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_022 = 0;
        t++;
    }
    for (k = 0; k < 6; k++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_sound_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = k + 5;
        wk->unk_022 = k;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 3;
        *(SndV3 *)((u8 *)wk + 0x30) = *(SndV3 *)op_p3_tbl;
        *(SndV3 *)((u8 *)wk + 0x7C) = *(SndV3 *)(op_p3_tbl + 0xC);
        if (wk->unk_022 == 0) {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[7];
        } else {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        }
        wk->timer = 0;
        wk->timer2 = 0;
    }
    t = sound_set00_tbl3;
    for (i = 0; (u32)i < 6; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_sound_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = t->id;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_020 = t->b4;
        wk->unk_022 = t->b5;
        wk->unk_023 = 4;
        *(SndV3 *)((u8 *)wk + 0x30) = *(SndV3 *)op_p3_tbl;
        *(SndV3 *)((u8 *)wk + 0x7C) = *(SndV3 *)(op_p3_tbl + 0xC);
        if (wk->unk_022 == 0) {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[7];
        } else {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        }
        wk->timer = 0;
        wk->timer2 = 0;
        t++;
    }
    option_bg_set(0x1E);
}

struct batch_v3 { f32 x,y,z; };
extern u8 model_work[];
extern u8 op_p3_tbl[];
static void sound_window_set(void) {
    void *temp_v0;
    f32 *tbl;
    f32 *tbl2;

    temp_v0 = (void *) (Pull_work(0, 3, 1));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = op_sound_move;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x90) = 0x1F;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, s8 *, 0x23) = 6;
        tbl = (f32 *) op_p3_tbl;
        *(struct batch_v3 *)((u8 *)temp_v0 + 0x30) = *(struct batch_v3 *)tbl;
        tbl2 = (f32 *) (op_p3_tbl + 0xC);
        *(struct batch_v3 *)((u8 *)temp_v0 + 0x7C) = *(struct batch_v3 *)tbl2;
    }
}
