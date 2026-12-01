#include "common.h"
#include "plw.h"
extern void (*dc13_jmp_tbl__338[])();
static void dc13_mv();
#include "m2c.h"
void dc13_mv00();

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Lock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Unlock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_CallErr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_CallErr1);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_CallErr2);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ItoA);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ItoA2);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbSvr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_DelCbSvr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbSvrId);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbBdr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_GotoSvrBorder);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbErr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbLock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbUnlock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrFunc);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrFuncId);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVint);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrUsrVsync);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVsync);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVsync0);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVsync1);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrUhigh);

M2C_UNK SVM_ExecSvrFunc(M2C_UNK);
asm void SVM_ExecSvrMain(void);
asm void SVM_ExecSvrMain(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal SVM_ExecSvrFunc
    addiu a0, zero, 0x4
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
    nop
}

asm void SVM_ExecSvrMwIdle(void);
asm void SVM_ExecSvrMwIdle(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal SVM_ExecSvrFunc
    addiu a0, zero, 0x5
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
    nop
}

asm void SVM_ExecSvrUsrIdle(void);
asm void SVM_ExecSvrUsrIdle(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal SVM_ExecSvrFunc
    addiu a0, zero, 0x6
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
    nop
}

INCLUDE_ASM("asm/nonmatchings/svm", SVM_GetExecCount);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Init);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Finish);

void Dc13_model_set(void);
void CpSnd_na_vo_Req(s32, s32);
void CpSnd_stream_play(s32);
void GameTransSet(void *);
s32 Game_demo_cut(void);
s32 LoadBusyCheck(void);
void Palette_Init(void);
void Texture_Init(void);
void Work_init_all(void);
void Work_move(s32);
void bg_set(s32);
void camera_init(s32);
void fog_init(s32);
void light_set(s32);
void load(s32);
void load_player_face(s32);
void load_req(s32);
void load_req_player(PLW *, s32, s32);
void load_set(s32);
s32 screen_fade_ck(void);
void screen_fade_set(s32, s32, s32);
void sdStVoiceLoadN(void);
void sdStreamStopN(void);
extern u8 draw_dm00[];
void SurvivalDemoMain(void);
void SurvivalDemoMain(void) {
    PLW *var_a0_2;
    s16 temp_v0_2;
    s8 temp_v1;

    switch (Sys->unk_000[4]) {
    case 0:
        if (LoadBusyCheck() != 0) {
            return;
        }
        screen_fade_set(-1, 0x10, 5);
        Palette_Init();
        Texture_Init();
        Work_init_all();
        camera_init(0);
        bg_set(0);
        light_set(0);
        fog_init(0);
        if (Sys->unk_03B[0x1E] != 0) {
            load_player_face(3 - Sys->unk_000[0x2D]);
            load_set(0x31);
            load_set(7);
            load_req(0);
            if (Sys->unk_000[0x2D] & 1) {
                load_req_player(&player_work[1], player_work[1].unk_518[4], 0);
                if (player_work[0].unk_546 == 0) {
                    load_req_player(&player_work[0], player_work[0].unk_518[4], 0);
                }
            }
            if (Sys->unk_000[0x2D] & 2) {
                load_req_player(&player_work[0], player_work[0].unk_518[4], 0);
                if (player_work[1].unk_546 == 0) {
                    load_req_player(&player_work[1], player_work[1].unk_518[4], 0);
                }
            }
        } else {
            load(0x31);
            load_set(7);
        }
        sdStVoiceLoadN();
        Sys->unk_000[4]++;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0x16) = 0;
        if (Sys->unk_03B[0x13] != 0) {
            if (Sys->unk_03B[0xC8] == 1) {
                var_a0_2 = &player_work[0];
            } else {
                var_a0_2 = &player_work[1];
            }
            temp_v1 = var_a0_2->unk_54B[0];
            if (temp_v1 & 8) {
                if ((var_a0_2->unk_518[0x17] % 10) == 0) {
                    M2C_FIELD(Sys, s16 *, 0x16) = 1;
                }
            } else {
                var_a0_2->unk_54B[0] = temp_v1 | 8;
            }
        }
        CpSnd_na_vo_Req(0x7B, 8);
        CpSnd_stream_play(0x11);
        Dc13_model_set();
        break;
    case 1:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[4]++;
            M2C_FIELD(Sys, s16 *, 0xE) = 0x258;
        case 2:
            if ((Game_demo_cut() != 0) && (LoadBusyCheck() == 0)) {
                Sys->unk_000[4] = 3;
            }
            temp_v0_2 = M2C_FIELD(Sys, s16 *, 0xE) - 1;
            M2C_FIELD(Sys, s16 *, 0xE) = temp_v0_2;
            if (temp_v0_2 < 0) {
                Sys->unk_000[4] = 3;
            }
        }
        break;
    case 3:
        screen_fade_set(0, 0x20, 6);
        Sys->unk_000[4]++;
        break;
    case 4:
        if (screen_fade_ck() == 0) {
            PLW *p2;
            player_work[0].chr_id = player_work[0].unk_518[4 + player_work[0].unk_518[0xC]];
            player_work[0].unk_558[0xC] = player_work[0].unk_518[8 + player_work[0].unk_518[0xC]];
            player_work[0].unk_558[0xD] = player_work[0].unk_518[0x10 + player_work[0].unk_518[0xC]];
            p2 = &player_work[1];
            p2->chr_id = p2->unk_518[4 + p2->unk_518[0xC]];
            p2->unk_558[0xC] = p2->unk_518[8 + p2->unk_518[0xC]];
            p2->unk_558[0xD] = p2->unk_518[0x10 + p2->unk_518[0xC]];
            Work_init_all();
            Sys->unk_000[3]++;
            Sys->unk_000[4] = 0;
            sdStreamStopN();
        }
        break;
    case 6:
        break;
    }
    Work_move(5);
    GameTransSet(draw_dm00);
}

s32 Clear_demo_cut(void);
void Dc13_result_set(void);
extern CS_OPTION_WORK CS_Option_Work;
extern u8 draw_dm23[];
extern s8 req_flag;
void SurvivalClearDemo(void);
void SurvivalClearDemo(void) {
    PLW *var_a2;
    s16 temp_v0_2;
    s16 temp_v0_3;

    if (Sys->unk_000[0x2C] == 1) {
        var_a2 = player_work;
    } else {
        var_a2 = &player_work[1];
    }
    switch (Sys->unk_000[4]) {
    case 0:
        if (LoadBusyCheck() != 0) {
            return;
        }
        req_flag = 0;
        if ((Sys->unk_03B[0xC8] != 0) && (Sys->unk_03B[0xCD] == 0)) {
            Work_init_all();
            Sys->unk_000[3] = 0;
            Sys->unk_000[4] = 0;
            Sys->unk_000[5] = 0;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
            M2C_FIELD(Sys, s16 *, 0x12) = 0;
            Sys->unk_000[0x2E] = 1;
            sdStreamStopN();
        } else {
            Sys->unk_000[4]++;
            Sys->unk_03B[0xD7] = 1;
            Sys->unk_000[0x2E] = 1;
            screen_fade_set(-1, 0x10, 5);
            Palette_Init();
            Texture_Init();
            Work_init_all();
            camera_init(0);
            bg_set(0);
            light_set(0);
            fog_init(0);
            sdStVoiceLoadN();
            if (Sys->unk_03B[0x1E] != 0) {
                load_set(0x31);
                load_set(7);
                load_req(8);
                load_req(0x16);
            } else {
                load(0x31);
                load_set(7);
            }
            Dc13_result_set();
            CpSnd_stream_play(0x25);
            if ((Sys->unk_03B[0x13] != 1) && (Sys->unk_03B[0xCD] != 0) && (CS_Option_Work.unk_40[0xF] == 0)) {
                if (CS_Option_Work.unk_00[0xD] != 0) {
                    M2C_FIELD(Sys, s8 *, 0x176) |= 0x10;
                } else {
                    CS_Option_Work.unk_40[0xF] = 1;
                    M2C_FIELD(Sys, s8 *, 0x176) &= ~0x10;
                }
            }
        }
        break;
    case 1:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[4]++;
            M2C_FIELD(Sys, s16 *, 0xE) = 0x258;
        case 2:
            if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
                Sys->unk_000[4]++;
                M2C_FIELD(Sys, s16 *, 0x16) = 0x10;
            }
        }
        break;
    case 3:
        temp_v0_2 = M2C_FIELD(Sys, s16 *, 0x16) - 1;
        M2C_FIELD(Sys, s16 *, 0x16) = temp_v0_2;
        if (temp_v0_2 < 0) {
            M2C_FIELD(Sys, s16 *, 0x14) = 2;
            Sys->unk_000[4]++;
            M2C_FIELD(Sys, s16 *, 0xC) = 0x78;
            Sys->unk_000[4] = 6;
            if (Sys->unk_03B[0xCD] == 0 && (Sys->unk_03B[0x13] == 0 || var_a2->unk_546 <= 0x63)) {
                break;
            }
            req_flag = 1;
            M2C_FIELD(Sys, s16 *, 0xC) = 0x12C;
            Sys->unk_000[4] = 6;
        }
        break;
    case 4:
        M2C_FIELD(Sys, s16 *, 0xC)--;
        if ((Clear_demo_cut() != 0) || (M2C_FIELD(Sys, s16 *, 0xC) < 0)) {
            M2C_FIELD(Sys, s16 *, 0xC) = 0;
            if (LoadBusyCheck() == 0) {
                Sys->unk_000[4]++;
            }
        }
        break;
    case 5:
        Work_init_all();
        Sys->unk_000[2] = 5;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        break;
    case 6:
        temp_v0_3 = M2C_FIELD(Sys, s16 *, 0xC) - 1;
        M2C_FIELD(Sys, s16 *, 0xC) = temp_v0_3;
        if (temp_v0_3 < 0) {
            M2C_FIELD(Sys, s16 *, 0xC) = 0x12C;
            Sys->unk_000[4] = 4;
        }
        break;
    }
    Work_move(5);
    Work_move(6);
    GameTransSet(draw_dm23);
}

INCLUDE_ASM("asm/nonmatchings/svm", suv_stage_set);

void dc13_mv();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} Dc13SetData;
extern Dc13SetData set_data_tbl[];
extern Dc13SetData set_data_tbl2[];

void Dc13_model_set(void) {
    s32 var_s0;
    s32 var_s1;
    Dc13SetData *var_s2;
    PLW *temp_v0;

    sel_item00_set();
    if (Sys->unk_03B[0x13] == 0) {
        var_s2 = set_data_tbl;
        var_s1 = 0x40;
    } else {
        var_s2 = set_data_tbl2;
        var_s1 = 0x26;
    }
    for (var_s0 = 0; var_s0 < var_s1; var_s0++, var_s2++) {
        temp_v0 = (void *) (Pull_work(0, 5, 0));
        if (temp_v0 == 0) {
            break;
        }
        temp_v0->move = (void (*)(PLW *)) dc13_mv;
        temp_v0->unk_002 = 1;
        temp_v0->step = var_s2->u0;
        temp_v0->unk_088 = temp_v0->step;
        temp_v0->unk_02C = model_work + 0x40;
        temp_v0->unk_023 = var_s2->u1;
        temp_v0->unk_020 = var_s2->u2;
        temp_v0->unk_021 = var_s2->u3;
        M2C_FIELD(temp_v0, s32 *, 0x90) = var_s2->u4;
        M2C_FIELD(temp_v0, s32 *, 0x94) = var_s2->u5;
        M2C_FIELD(temp_v0, s32 *, 0x98) = var_s2->u6;
        temp_v0->link = (Sys->unk_03B[0xC8] == 1) ? player_work : &player_work[1];
    }
}

INCLUDE_ASM("asm/nonmatchings/svm", Dc13_result_set);

static void dc13_mv(void *arg0) {
    dc13_jmp_tbl__338[M2C_FIELD(arg0, s8 *, 0x23)]();
}

void dc13_mv00(void) {

}

typedef struct {
    f32 x, y, z;
} Vec3f_dc13;
extern Vec3f_dc13 dc13_pos00[];

typedef struct {
    f32 x, y, z;
} Vec3f_dc13_01;
extern Vec3f_dc13_01 dc13_scl00[];
extern s8 survival_em_tbl[];
extern s16 wait_time_tbl__347[];
void dc13_mv01(PLW *arg0);
void dc13_mv01(PLW *arg0) {
    f32 temp_f2;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_a2_3;
    s32 var_a1;
    s8 temp_a1_2;
    s8 temp_a1_3;
    s8 temp_a1_4;
    PLW *temp_v1;

    temp_v1 = arg0->link;
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004++;
        *(Vec3f_dc13_01 *)&arg0->unk_030 = ((Vec3f_dc13_01 *)&dc13_pos00)[arg0->vel_x];
        *(Vec3f_dc13_01 *)&arg0->unk_048 = dc13_scl00[arg0->acc_x];
        if (arg0->unk_020 < 4) {
            temp_f2 = arg0->unk_034;
            arg0->unk_058 = ((temp_f2 - 10.0f) - temp_f2) / 60.0f;
        } else {
            temp_f2 = arg0->unk_034;
            arg0->unk_058 = ((10.0f + temp_f2) - temp_f2) / 60.0f;
        }
        arg0->timer = 0x3C;
        arg0->timer2 = wait_time_tbl__347[arg0->unk_020];
        arg0->disp_flags |= 0x411;
        if (arg0->vel_x >= temp_v1->unk_518[0x17]) {
            arg0->scale_z_bits = 0x3F800000;
            arg0->scale_y_bits = 0x3F800000;
            arg0->scale_x_bits = 0x3F800000;
        } else {
            arg0->scale_z_bits = 0x3F19999A;
            arg0->scale_y_bits = 0x3F19999A;
            arg0->scale_x_bits = 0x3F19999A;
        }
        if (arg0->acc_x != 0) {
            temp_a2_3 = arg0->vel_x;
            if (temp_a2_3 == 0x2E && temp_v1->unk_518[0x17] < 0x2E) {
                arg0->step = 0x4C;
                arg0->unk_088 = arg0->step;
                arg0->unk_02C = model_work + 0x40;
                return;
            }
            if (temp_a2_3 == 0x2F && temp_v1->unk_518[0x17] < 0x2F) {
                arg0->step = 0x4C;
                arg0->unk_088 = arg0->step;
                arg0->unk_02C = model_work + 0x40;
                return;
            }
            arg0->disp_flags |= 0x4000;
            temp_a1_2 = *((survival_em_tbl + arg0->vel_x) + ((u8)temp_v1->unk_518[0x22] & 3) * 0x30);
            M2C_FIELD(arg0, f32 *, 0x100) = 0.25f * (f32)((temp_a1_2 % 16) % 4);
            temp_a1_3 = *((survival_em_tbl + arg0->vel_x) + ((u8)temp_v1->unk_518[0x22] & 3) * 0x30);
            M2C_FIELD(arg0, f32 *, 0x104) = 0.25f * (f32)((temp_a1_3 % 16) / 4);
            temp_a1_4 = *((survival_em_tbl + arg0->vel_x) + ((u8)temp_v1->unk_518[0x22] & 3) * 0x30);
            arg0->step = (temp_a1_4 / 16) + 6;
            arg0->unk_088 = arg0->step;
            arg0->unk_02C = model_work + 0x40;
            return;
        }
        break;
    case 1:
        temp_v1_2 = arg0->timer2 - 1;
        arg0->timer2 = temp_v1_2;
        if (temp_v1_2 < 0) {
            arg0->unk_004++;
        }
        break;
    case 2:
        arg0->unk_034 += arg0->unk_058;
        temp_v1_3 = arg0->timer - 1;
        arg0->timer = temp_v1_3;
        if (temp_v1_3 <= 0) {
            arg0->unk_004++;
        }
        break;
    case 3:
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv02);

void dc13_mv03(PLW *arg0);
void dc13_mv03(PLW *arg0) {
    PLW *temp_t0;
    s8 temp_a2;
    f32 temp_f0;

    temp_a2 = arg0->unk_004;
    temp_t0 = arg0->link;
    switch (temp_a2) {
    case 0:
        arg0->unk_004 = temp_a2 + 1;
        arg0->unk_002 = 0;
        arg0->disp_flags |= 0x11;
        arg0->timer2 = 0x8A;
        arg0->timer = 0x1E;
        arg0->unk_054 = 1.0f / 30.0f;
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x68) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x64) = 0.0f;
        break;
    case 1:
        if (--arg0->timer2 < 0) {
            arg0->unk_004 += 1;
            arg0->unk_002 = 1;
            if (Sys->unk_03B[0x13] == 0) {
                *(Vec3f_dc13 *)&arg0->unk_030 = dc13_pos00[M2C_FIELD(temp_t0, s8 *, 0x52F)];
                *(Vec3f_dc13_01 *)&arg0->unk_048 = dc13_scl00[1];
                if (M2C_FIELD(temp_t0, s8 *, 0x52F) / 24 != 0) {
                    arg0->unk_034 += 10.0f;
                } else {
                    arg0->unk_034 -= 10.0f;
                }
            } else {
                *(Vec3f_dc13 *)&arg0->unk_030 = dc13_pos00[0x3B + (M2C_FIELD(temp_t0, s8 *, 0x52F) % 10)];
                *(Vec3f_dc13_01 *)&arg0->unk_048 = dc13_scl00[0];
                arg0->unk_034 -= 13.0f;
            }
            if (arg0->unk_020 != 0) {
                arg0->disp_flags |= 0x400;
                arg0->unk_038 = -8.955f;
            } else {
                arg0->unk_038 = -8.95f;
            }
        }
        break;
    case 2:
        if (--arg0->timer < 0) {
            arg0->timer = 0x1E;
            arg0->unk_054 = -arg0->unk_054;
        } else {
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x64) + arg0->unk_054;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x6C) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x68) = temp_f0;
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv04);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv08_mdl);

typedef struct {
    f32 x, y, z;
} Vec3f_dc13_08;
extern Vec3f_dc13_08 init_pos__515;
INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv08);

extern f32 pos_z_tbl__560[];

void dc13_mv09(PLW *arg0);
void dc13_mv09(PLW *arg0) {
    s8 temp_a2;
    f32 temp_f2;

    temp_a2 = arg0->unk_004;
    switch (temp_a2) {
    case 0:
        arg0->unk_004 = temp_a2 + 1;
        arg0->disp_flags |= 1;
        if (arg0->unk_020 == 1) {
            arg0->unk_030 = -1.868f;
        }
        if (arg0->unk_020 == 2) {
            arg0->unk_030 = -3.736f;
        }
        arg0->unk_038 = pos_z_tbl__560[arg0->unk_020];
        arg0->timer = 0x14;
        temp_f2 = arg0->unk_034;
        arg0->unk_058 = ((temp_f2 - 3.5f) - temp_f2) / 20.0f;
        break;
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            arg0->unk_004 = temp_a2 + 1;
    case 2:
            arg0->unk_034 += arg0->unk_058;
            if (--arg0->timer <= 0) {
                arg0->unk_004 += 1;
            }
        }
        break;
    case 3:
        break;
    }

    switch (arg0->unk_020) {
    case 0:
        arg0->unk_088 = (M2C_FIELD(Sys, s16 *, 0x12) % 10) + 0x29;
        arg0->unk_02C = model_work + 0x40;
        break;
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0x12) < 10) {
            arg0->unk_002 = 0;
        } else {
            arg0->unk_002 = 1;
        }
        arg0->unk_088 = ((M2C_FIELD(Sys, s16 *, 0x12) % 100) / 10) + 0x29;
        arg0->unk_02C = model_work + 0x40;
        break;
    case 2:
        if (M2C_FIELD(Sys, s16 *, 0x12) < 100) {
            arg0->unk_002 = 0;
        } else {
            arg0->unk_002 = 1;
        }
        arg0->unk_088 = (M2C_FIELD(Sys, s16 *, 0x12) / 100) + 0x29;
        arg0->unk_02C = model_work + 0x40;
        break;
    case 4:
        if (M2C_FIELD(Sys, s16 *, 0x12) < 2) {
            arg0->unk_002 = 0;
        } else {
            arg0->unk_002 = 1;
        }
        break;
    }
}

void dc13_mv0a(PLW *arg0);
void dc13_mv0a(PLW *arg0) {
    f32 var_f0;
    s16 temp_v1_2;
    s8 temp_a2;
    s8 temp_v1;
    PLW *temp_a1;

    temp_a2 = Sys->unk_03B[0x13];
    temp_a1 = arg0->link;
    if (((temp_a2 == 0) && (Sys->unk_03B[0xCD] == 0)) || ((temp_a2 != 0) && (M2C_FIELD(temp_a1, s16 *, 0x546) < 0x64))) {
        Push_work();
        return;
    }
    temp_v1 = arg0->unk_004;
    switch (temp_v1) {
    case 0:
        arg0->unk_004 = temp_v1 + 1;
        arg0->unk_002 = 0;
        arg0->disp_flags |= 1;
        arg0->timer = 0xA;
        if (arg0->unk_020 != 0) {
            var_f0 = -8.0f;
        } else {
            var_f0 = 8.0f;
        }
        arg0->unk_034 = var_f0;
        arg0->unk_038 = -8.85f;
        arg0->unk_058 = -8.0f / (f32) arg0->timer;
        if (arg0->unk_020 != 0) {
            arg0->unk_058 = -arg0->unk_058;
        }
        break;
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0x14) == 2) {
            arg0->unk_002 = 1;
            arg0->unk_034 += arg0->unk_058;
            temp_v1_2 = arg0->timer - 1;
            arg0->timer = temp_v1_2;
            if (temp_v1_2 <= 0) {
                arg0->unk_004 += 1;
            }
        }
        break;
    case 2:
        break;
    }
}

typedef struct {
    f32 r, g, b;
} RecolTbl;
extern RecolTbl recol_tbl__622[];
extern RecolTbl recol_tbl2__623[];
void dc13_mv0b(PLW *arg0);
void dc13_mv0b(PLW *arg0) {
    f32 var_f0;
    f32 var_f0_2;
    s16 temp_v1;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s8 temp_a2;
    s8 temp_a3;
    s8 temp_v1_2;
    PLW *temp_a1;

    temp_a2 = Sys->unk_03B[0x13];
    temp_a1 = arg0->link;
    if (((temp_a2 == 0) && (Sys->unk_03B[0xCD] == 0)) || ((temp_a2 != 0) && (M2C_FIELD(temp_a1, s16 *, 0x546) < 0x64))) {
        Push_work(arg0);
        return;
    }
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004++;
        arg0->unk_002 = 0;
        arg0->disp_flags |= 0x11;
        arg0->disp_flags |= 0x400;
        arg0->scale_z = 1.0f;
        arg0->scale_y = 1.0f;
        arg0->scale_x = 1.0f;
        arg0->unk_022 = 0;
        arg0->timer = 0x20;
        arg0->timer2 = (arg0->unk_020 != 0) ? 0x34 : 0x14;
        if (arg0->unk_020 != 0) {
            var_f0 = -8.79f;
        } else {
            var_f0 = 0.0f;
        }
        arg0->unk_038 = var_f0;
        arg0->unk_05C = -8.8f / (f32)arg0->timer;
        arg0->unk_078 = -1.0f / (f32)arg0->timer;
        arg0->unk_050 = 1.0f;
        arg0->unk_04C_bits = 0x3F800000;
        arg0->unk_048_bits = 0x3F800000;
        break;
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0x14) == 2) {
            temp_v1 = arg0->timer2 - 1;
            arg0->timer2 = temp_v1;
            if (temp_v1 <= 0) {
                arg0->unk_004 = arg0->unk_004 + 1;
                arg0->unk_002 = 1;
            }
        }
        break;
    case 2:
        temp_v1_2 = arg0->unk_020;
        if (temp_v1_2 == 0) {
            arg0->unk_038 += arg0->unk_05C;
        } else if ((s8)temp_v1_2 == 1) {
            arg0->unk_050 += arg0->unk_078;
        }
        temp_v1_3 = arg0->timer - 1;
        arg0->timer = temp_v1_3;
        if (temp_v1_3 <= 0) {
            arg0->unk_004 = arg0->unk_004 + 1;
            if (arg0->unk_020 == 1) {
                Push_work(arg0);
            }
        }
        break;
    case 3:
        if (arg0->unk_020 == 0) {
            arg0->timer = 0x14;
            arg0->unk_054 = (recol_tbl__622[arg0->unk_022].r - arg0->scale_x) / (f32)arg0->timer;
            arg0->unk_058 = (recol_tbl__622[arg0->unk_022].g - arg0->scale_y) / (f32)arg0->timer;
            arg0->unk_05C = (recol_tbl__622[arg0->unk_022].b - arg0->scale_z) / (f32)arg0->timer;
        } else {
            arg0->timer = 0x14;
            arg0->unk_070 = (recol_tbl2__623[arg0->unk_022 & 1].r - arg0->scale_x) / (f32)arg0->timer;
            arg0->unk_074 = (recol_tbl2__623[arg0->unk_022 & 1].g - arg0->scale_y) / (f32)arg0->timer;
            arg0->unk_078 = (recol_tbl2__623[arg0->unk_022 & 1].b - arg0->scale_z) / (f32)arg0->timer;
        }
        arg0->unk_004 = arg0->unk_004 + 1;
        /* fallthrough */
    case 4:
        if (arg0->unk_020 == 0) {
            arg0->scale_x += arg0->unk_054;
            arg0->scale_y += arg0->unk_058;
            arg0->scale_z += arg0->unk_05C;
        } else {
            arg0->scale_x += arg0->unk_070;
            arg0->scale_y += arg0->unk_074;
            arg0->scale_z += arg0->unk_078;
        }
        temp_v1_4 = arg0->timer - 1;
        arg0->timer = temp_v1_4;
        if (temp_v1_4 <= 0) {
            arg0->unk_004 = 3;
            arg0->unk_022 = (arg0->unk_022 + 1) % 6;
        }
        break;
    }
}


void dc13_mv0c(PLW *arg0);
void dc13_mv0c(PLW *arg0) {
    if (arg0->unk_004 == 0) {
        arg0->unk_004 += 1;
        arg0->disp_flags |= 1;
        *(Vec3f_dc13 *)&arg0->unk_030 = dc13_pos00[M2C_FIELD(arg0, s32 *, 0x90)];
    }
}

extern s8 req_flag;
void dc13_mv0d();
void dc13_mv0d(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x38]; s32 v; } *fa_arg0_38;
    struct { s8 p[0x60]; s32 v; } *fa_arg0_60;
    struct { s8 p[0x64]; s32 v; } *fa_arg0_64;
    struct { s8 p[0x68]; s32 v; } *fa_arg0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_arg0_6C;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_6C = (void *)arg0;
    fa_arg0_68 = (void *)arg0;
    fa_arg0_64 = (void *)arg0;
    fa_arg0_60 = (void *)arg0;
    fa_arg0_38 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    if (fa_arg0_4->v == 0) {
        fa_arg0_2->v = 0;
        if (req_flag != 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 1;
            fa_arg0_28->v = 0x40421;
            fa_arg0_38->v = 0xC10E6666;
            fa_arg0_60->v = 0x3F000000;
            fa_arg0_64->v = 0;
            fa_arg0_68->v = 0;
            fa_arg0_6C->v = 0;
        }
    }
}
