#include "common.h"
#include "plw.h"
extern void (*op_mode_move_jp__326[])();
void op_mode_move();
#include "m2c.h"
extern CS_OPTION_WORK CS_Option_Work;

extern void (*cs_option_main_jmp__38[])();
extern s32 draw_dm23[];
void OptionModeMain();
void OptionModeMain(void) {
    cs_option_main_jmp__38[Sys->unk_000[3]]();
    Work_move(5);
    Work_move(3);
    GameTransSet(draw_dm23);
}

M2C_UNK LoadReqKill();
M2C_UNK Palette_Init();
M2C_UNK Texture_Init();
M2C_UNK camera_init(M2C_UNK);
M2C_UNK fog_init(M2C_UNK);
M2C_UNK light_set(M2C_UNK);
void cs_option_init_sub();
void cs_option_init_sub(void) {
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(3);
    bg_set(0);
    fog_init(0);
    light_set(0);
    nfInit(0);
}

void op_buff_set(void);
void cs_option_00();
void cs_option_00(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[3] += 1;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        op_buff_set();
    }
}

s32 shot_ok_ck();
void cs_snd_can();
s32 shot_ng_ck_no_snd(void);
u16 op_swdata(void);
void cs_snd_cur();
void cs_snd_can();
void option_set_common();
static s32 op_change_ck(void);
static void op_menu_set00(void);
void cs_option_01(void);
void cs_option_01(void) {
    u16 temp_s0;

    switch (Sys->unk_000[4]) {
    case 0:
        Sys->unk_000[4] += 1;
        M2C_FIELD(Sys, s16 *, 0x16) = 0;
        cs_option_init_sub();
        load(0x29);
        load(7);
        break;
    case 1:
        if (LoadBusyCheck() == 0) {
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x14;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            option_set_common();
            op_menu_set00();
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        }
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] += 1;
        }
        break;
    case 3:
        if (shot_ok_ck() != 0) {
            if (Sys->unk_000[5] == 7) {
                if (op_change_ck() != 0) {
                    AutoSaveInit();
                    Sys->unk_000[3] = 3;
                } else {
                    M2C_FIELD(Sys, s16 *, 8) = 0x3C;
                    Sys->unk_000[3] = 4;
                }
            } else {
                Sys->unk_000[4] += 1;
            }
        } else if (M2C_FIELD(Sys, s16 *, 8) == 0) {
            if (shot_ng_ck_no_snd() != 0) {
                if (Sys->unk_000[5] != 7) {
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    Sys->unk_000[5] = 7;
                    cs_snd_can(0);
                }
            } else {
                temp_s0 = op_swdata();
                if (temp_s0 & 3) {
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    cs_snd_cur(0);
                    if (temp_s0 & 1) {
                        Sys->unk_000[5] -= 1;
                        if ((Sys->unk_000[5] == 6) && (CS_Option_Work.unk_40[0xE] == 0)) {
                            Sys->unk_000[5] -= 1;
                        }
                    }
                    if (temp_s0 & 2) {
                        Sys->unk_000[5] += 1;
                        if ((Sys->unk_000[5] == 6) && (CS_Option_Work.unk_40[0xE] == 0)) {
                            Sys->unk_000[5] += 1;
                        }
                    }
                    Sys->unk_000[5] = (Sys->unk_000[5] + 8) % 8;
                }
            }
        } else {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
        }
        break;
    case 4:
        Sys->unk_000[4] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x15;
        screen_fade_set(-1, 0x14, 1);
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[3] = 2;
            Sys->unk_000[6] = 0;
        }
        break;
    }
}

extern void (*cs_option_02_jp__110[])();
void cs_option_02();
void cs_option_02(void) {
    cs_option_02_jp__110[Sys->unk_000[5]]();
}

void option_menu_return();
void option_menu_return(void) {
    M2C_FIELD(Sys, s16 *, 0xE) = 1;
    Sys->unk_000[3] = 1;
    Sys->unk_000[4] = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
}

static void restore_game_option();
void cs_snd_ok();
s32 shot_ok_ck_no_snd(void);
void cs_snd_cur2();
void cs_snd_ok();
extern s8 game_option_buff[];
extern s8 option_init_tbl[];
extern s8 game_option_max[];
static void option_set00(void);
void game_option_move(void);
void game_option_move(void) {
#pragma divbyzerocheck on
    u16 sw;

    switch (Sys->unk_000[6]) {
    case 0:
        Sys->unk_000[6] += 1;
        cs_option_init_sub();
        load(0x24);
        load(7);
        game_option_buff[0] = CS_Option_Work.unk_00[0x0];
        game_option_buff[1] = CS_Option_Work.unk_00[0x1];
        game_option_buff[2] = CS_Option_Work.unk_40[0x0];
        game_option_buff[3] = CS_Option_Work.unk_40[0x1];
        game_option_buff[4] = CS_Option_Work.unk_00[0x2];
        game_option_buff[5] = CS_Option_Work.unk_00[0x3];
        game_option_buff[6] = CS_Option_Work.unk_00[0x8];
        game_option_buff[7] = CS_Option_Work.unk_00[0x9];
        game_option_buff[8] = CS_Option_Work.unk_40[0x2];
        game_option_buff[9] = CS_Option_Work.unk_40[0x3];
        game_option_buff[10] = CS_Option_Work.unk_00[0xA];
        break;
    case 1:
        if (LoadBusyCheck() == 0) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            option_set_common();
            option_set00();
            M2C_FIELD(Sys, s16 *, 8) = 0x14;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        }
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 0xC) = 0;
            M2C_FIELD(Sys, s16 *, 8) = 0;
        }
        break;
    case 3:
        if (shot_ok_ck_no_snd() != 0) {
            if (M2C_FIELD(Sys, s16 *, 0xC) == 0xC) {
                cs_snd_ok(0);
                restore_game_option();
                Sys->unk_000[6] = 4;
                break;
            }
            if (M2C_FIELD(Sys, s16 *, 0xC) == 0xB) {
                cs_snd_ok(0);
                game_option_buff[0] = option_init_tbl[0x0];
                game_option_buff[1] = option_init_tbl[0x1];
                game_option_buff[2] = option_init_tbl[0x40];
                game_option_buff[3] = option_init_tbl[0x41];
                game_option_buff[4] = option_init_tbl[0x2];
                game_option_buff[5] = option_init_tbl[0x3];
                game_option_buff[6] = option_init_tbl[0x8];
                game_option_buff[7] = option_init_tbl[0x9];
                game_option_buff[8] = option_init_tbl[0x42];
                game_option_buff[9] = option_init_tbl[0x43];
                game_option_buff[10] = option_init_tbl[0xA];
                restore_game_option();
                break;
            }
        }
        if (M2C_FIELD(Sys, s16 *, 8) == 0) {
            if (shot_ng_ck_no_snd() != 0) {
                if (M2C_FIELD(Sys, s16 *, 0xC) != 0xC) {
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    M2C_FIELD(Sys, s16 *, 0xC) = 0xC;
                    cs_snd_can(0);
                }
            } else {
                sw = op_swdata();
                if (sw & 3) {
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    cs_snd_cur(0);
                    if (sw & 1) {
                        M2C_FIELD(Sys, s16 *, 0xC) -= 1;
                        if ((M2C_FIELD(Sys, s16 *, 0xC) == 0xA) && (CS_Option_Work.unk_00[0xD] == 0)) {
                            M2C_FIELD(Sys, s16 *, 0xC) -= 1;
                        }
                    } else if (sw & 2) {
                        M2C_FIELD(Sys, s16 *, 0xC) += 1;
                        if ((M2C_FIELD(Sys, s16 *, 0xC) == 0xA) && (CS_Option_Work.unk_00[0xD] == 0)) {
                            M2C_FIELD(Sys, s16 *, 0xC) += 1;
                        }
                    }
                    M2C_FIELD(Sys, s16 *, 0xC) = (M2C_FIELD(Sys, s16 *, 0xC) + 0xD) % 0xD;
                } else if (sw & 0xC) {
                    if (M2C_FIELD(Sys, s16 *, 0xC) <= 10) {
                        cs_snd_cur2(0);
                    }
                    if (sw & 4) {
                        game_option_buff[M2C_FIELD(Sys, s16 *, 0xC)] -= 1;
                    }
                    if (sw & 8) {
                        game_option_buff[M2C_FIELD(Sys, s16 *, 0xC)] += 1;
                    }
                    game_option_buff[M2C_FIELD(Sys, s16 *, 0xC)] = (game_option_buff[M2C_FIELD(Sys, s16 *, 0xC)] + game_option_max[M2C_FIELD(Sys, s16 *, 0xC)]) % game_option_max[M2C_FIELD(Sys, s16 *, 0xC)];
                    restore_game_option();
                }
            }
        } else {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
        }
        break;
    case 4:
        Sys->unk_000[6] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x15;
        screen_fade_set(-1, 0x14, 1);
        restore_game_option();
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            option_menu_return();
        }
        break;
    }
}
#pragma divbyzerocheck off


extern s8 game_option_buff[];
static void restore_game_option(void) {
    CS_Option_Work.unk_00[0x0] = game_option_buff[0];
    CS_Option_Work.unk_00[0x1] = (s8) game_option_buff[1];
    CS_Option_Work.unk_40[0x0] = (s8) game_option_buff[2];
    CS_Option_Work.unk_40[0x1] = (s8) game_option_buff[3];
    CS_Option_Work.unk_00[0x2] = (s8) game_option_buff[4];
    CS_Option_Work.unk_00[0x3] = (s8) game_option_buff[5];
    CS_Option_Work.unk_00[0x8] = (s8) game_option_buff[6];
    CS_Option_Work.unk_00[0x9] = (s8) game_option_buff[7];
    CS_Option_Work.unk_40[0x2] = (s8) game_option_buff[8];
    CS_Option_Work.unk_40[0x3] = (s8) game_option_buff[9];
    CS_Option_Work.unk_00[0xA] = (s8) game_option_buff[10];
}

s32 AutoSave();
void cs_option_03();
void cs_option_03(void) {
    if (AutoSave() == 0) {
        M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        Sys->unk_000[3] += 1;
    }
}

void cs_option_04();
void cs_option_04(void) {
    if (M2C_FIELD(Sys, s16 *, 8) == 0x1F) {
        screen_fade_set(-1, 0x1E, 1);
        Sys->unk_000[3] += 1;
    }
    M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
}

M2C_UNK Work_chain_init(M2C_UNK);
M2C_UNK demo_exit_sub();
void cs_option_05();
void cs_option_05(void) {
    M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
    if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
        Sys->unk_000[1] = 0;
        Work_chain_init(5);
        Work_chain_init(3);
        demo_exit_sub();
    }
}

s32 joy_ok_ck_each(M2C_UNK);
s32 shot_ok_ck(void) {
    s32 var_s0;
    s32 var_v0;

    var_s0 = 0;
    if ((Sys->unk_000[0x2D] & 1) && (joy_ok_ck_each(0) != 0)) {
        cs_snd_ok(0);
        var_s0 = 1;
    }
    var_v0 = var_s0;
    if (Sys->unk_000[0x2D] & 2) {
        if (joy_ok_ck_each(1) != 0) {
            cs_snd_ok(0);
            var_s0 = 1;
        }
        var_v0 = var_s0;
    }
    return var_v0;
}

s32 shot_ok_ck_no_snd(void) {
    s32 var_s0;
    s32 var_v0;

    var_s0 = 0;
    if (Sys->unk_000[0x2D] & 1) {
        if (joy_ok_ck_each(0) != 0) {
            var_s0 = 1;
        }
    }
    var_v0 = var_s0;
    if (Sys->unk_000[0x2D] & 2) {
        if (joy_ok_ck_each(1) != 0) {
            var_s0 = 1;
        }
        var_v0 = var_s0;
    }
    return var_v0;
}

s32 joy_cancel_ck_each(M2C_UNK);
s32 shot_ng_ck();
s32 shot_ng_ck(void) {
    s32 var_s0;
    s32 var_v0;

    var_s0 = 0;
    if ((Sys->unk_000[0x2D] & 1) && (joy_cancel_ck_each(0) != 0)) {
        cs_snd_can(0);
        var_s0 = 1;
    }
    var_v0 = var_s0;
    if (Sys->unk_000[0x2D] & 2) {
        if (joy_cancel_ck_each(1) != 0) {
            cs_snd_can(0);
            var_s0 = 1;
        }
        var_v0 = var_s0;
    }
    return var_v0;
}

s32 shot_ng_ck_no_snd(void) {
    s32 var_s0 = 0;

    if ((Sys->unk_000[0x2D] & 1) && joy_cancel_ck_each(0)) {
        var_s0 = 1;
    }
    if (Sys->unk_000[0x2D] & 2) {
        if (joy_cancel_ck_each(1)) {
            var_s0 = 1;
        }
    }
    return var_s0;
}

extern s16 Psw[];
u16 op_swdata(void) {
    u16 ret;
    s8 f = Sys->unk_000[0x2D];
    ret = 0;
    if (f & 1) {
        ret |= (u16)(Psw[8] | Psw[2]);
    }
    if (f & 2) {
        ret |= (u16)(Psw[18] | Psw[12]);
    }
    return ret;
}

M2C_UNK CpSnd_cm_sd_Req(M2C_UNK, M2C_UNK);
void cs_snd_cur(s32 arg0) {
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x95, 8);
        return;
    }
    CpSnd_cm_sd_Req(0x90, 8);
}

void cs_snd_cur2(s32 arg0) {
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x96, 8);
        return;
    }
    CpSnd_cm_sd_Req(0x91, 8);
}

void cs_snd_cur3();
void cs_snd_cur3(s32 arg0) {
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x95, 0xE);
        return;
    }
    CpSnd_cm_sd_Req(0x90, 1);
}

void cs_snd_cur4();
void cs_snd_cur4(s32 arg0) {
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x96, 0xE);
        return;
    }
    CpSnd_cm_sd_Req(0x91, 1);
}

void cs_snd_ok(s32 arg0) {
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x97, 8);
        return;
    }
    CpSnd_cm_sd_Req(0x92, 8);
}

void cs_snd_ok2();
void cs_snd_ok2(s32 arg0) {
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x97, 0xE);
        return;
    }
    CpSnd_cm_sd_Req(0x92, 1);
}

M2C_UNK CpSnd_cm_sd_Req(M2C_UNK, M2C_UNK);
void cs_snd_can(s32 arg0) {
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x98, 8);
        return;
    }
    CpSnd_cm_sd_Req(0x93, 8);
}

void op_mode_move(void *arg0) {
    op_mode_move_jp__326[M2C_FIELD(arg0, s8 *, 0x23)]();
}

s32 op_dead_check(s32 arg0);
s32 op_dead_check(s32 arg0) {
    if (M2C_FIELD(Sys, s16 *, 0xE) != 0) {
        M2C_FIELD(arg0, s8 *, 4) = 0x63;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return 1;
    }
    return 0;
}

s32 op_dead_check(s32 arg0);
void op_model_000();
void op_model_000(s32 a0) {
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

extern u8 model_work[];
s16 stg_mdlmove_calc(s16 *, s32, s32, s32);
extern s16 op_model_001_chr[];
void op_model_001(PLW *arg0);
void op_model_001(PLW *arg0) {
    s16 temp;

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->timer2 = (u8)arg0->unk_021 * arg0->unk_020;
        arg0->timer = 0;
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if (++arg0->timer >= arg0->timer2) {
                arg0->timer = 0;
            }
            temp = stg_mdlmove_calc(op_model_001_chr, arg0->timer2, arg0->timer, arg0->unk_020);
            temp += M2C_FIELD(arg0, s16 *, 0x90);
            if (arg0->unk_022 != 0) {
                arg0->model_id = temp;
                arg0->model = model_work + 0x60;
            } else {
                arg0->model_id = temp;
                arg0->model = model_work + 0x40;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

s32 dpmul(s64, s32);
f32 dptofp(s32);
s32 litodp(s16);
void op_model_002(PLW *arg0, s32 arg1);
void op_model_002(PLW *arg0, s32 arg1) {
    s8 temp_a2;

    temp_a2 = arg0->routine_0;
    switch (temp_a2) {
    case 0:
        arg0->routine_0 = (s8) (temp_a2 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = Sys->unk_000[0xC];
        arg0->pos3d_y = dptofp(dpmul(0xC0542000LL << 0x20, litodp(M2C_FIELD(Sys, s16 *, 0xC))));
        /* fallthrough */
    case 1:
        if ((op_dead_check((s32)arg0) == 0) && (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC))) {
            arg0->routine_0 += 1;
            arg0->timer = 6;
            arg0->unk_020 = Sys->unk_000[0xC];
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->pos3d_y = dptofp(dpmul(0xC0542000LL << 0x20, litodp(M2C_FIELD(Sys, s16 *, 0xC))));
            }
        }
        break;
    case 0x63:
        Push_work(arg0, arg1);
        break;
    }
}

extern f32 op_model_003_pos[];
void op_model_003(PLW *wk);
void op_model_003(PLW *wk) {
    s8 st = wk->routine_0;
    f32 f;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 6;
        wk->rot_x = 360.0f;
        wk->rot_y = 360.0f;
        wk->timer = 10;
        f = wk->rot_x;
        wk->unk_070 = f / (f32)wk->timer;
        f = wk->rot_y;
        wk->unk_074 = f / (f32)wk->timer;
        wk->pos3d_x = 50.0f;
        wk->pos3d_y = 30.0f;
        wk->pos3d_z = 150.0f;
        wk->unk_054 = -750.0f;
        wk->unk_058 = 426.0f;
        wk->unk_05C = -880.0f;
        wk->unk_054 = (wk->unk_054 - wk->pos3d_x) / (f32)wk->timer;
        wk->unk_058 = (wk->unk_058 - wk->pos3d_y) / (f32)wk->timer;
        wk->unk_05C = (wk->unk_05C - wk->pos3d_z) / (f32)wk->timer;
    case 1:
        if (op_dead_check((s32)wk) == 0) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->routine_0++;
                wk->rot_y = 0.0f;
                wk->rot_x = 0.0f;
                wk->timer2 = 0;
                wk->pos3d_x = -750.0f;
                wk->pos3d_z = -880.0f;
            } else {
                wk->rot_x = wk->rot_x - wk->unk_070;
                wk->rot_y = wk->rot_y - wk->unk_074;
                wk->pos3d_x = wk->pos3d_x + wk->unk_054;
                wk->pos3d_y = wk->pos3d_y + wk->unk_058;
                wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)wk) == 0) {
            wk->timer2 += 4;
            if (wk->timer2 > 0x168) {
                wk->timer2 = 0;
            }
            wk->rot_x = wk->timer2 * 2;
            wk->rot_y = wk->timer2;
            wk->pos3d_y = op_model_003_pos[*(s16 *)((u8 *)Sys + 0xC)];
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

struct op_argb_t { f32 r, g, b, a; };
extern struct op_argb_t op_argb_tbl[];
static void op_model_004_sub(void *arg0);
static void op_model_004_sub(void *arg0) {
    if (*(s8 *)((u8 *)arg0 + 0x22) == M2C_FIELD(Sys, s16 *, 0xC)) {
        *(struct op_argb_t *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
    } else {
        *(struct op_argb_t *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
    }
}

void op_model_004(PLW *arg0);
void op_model_004(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
        op_model_004_sub(arg0);
        /* fallthrough */
    case 1:
        if ((op_dead_check((s32)arg0) == 0) && (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC))) {
            arg0->routine_0 += 1;
            arg0->timer = 6;
            arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                op_model_004_sub(arg0);
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void op_item_flash_sub(PLW *arg0);
static M2C_UNK op_model_005_sub(void *arg0);
static M2C_UNK op_model_005_sub(void *arg0) {
    PLW *wk = arg0;
    s16 n;

    n = M2C_FIELD(Sys, s16 *, 0xC);
    if (wk->unk_022 == n) {
        if (wk->unk_020 == game_option_buff[n]) {
            op_item_flash_sub(wk);
        } else {
            *(struct op_argb_t *)((u8 *)wk + 0x60) = op_argb_tbl[7];
        }
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
    } else {
        if (wk->unk_020 == game_option_buff[wk->unk_022]) {
            *(struct op_argb_t *)((u8 *)wk + 0x60) = op_argb_tbl[8];
        } else {
            *(struct op_argb_t *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        }
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
    }
}

static M2C_UNK op_model_005_sub(void *arg0);
void op_model_005(PLW *arg0);
void op_model_005(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->unk_021 = Sys->unk_000[0xC];
        arg0->routine_1 = 0;
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if ((u8)arg0->unk_021 != (u8)Sys->unk_000[0xC]) {
                arg0->routine_0 += 1;
                arg0->timer = 6;
                arg0->unk_021 = Sys->unk_000[0xC];
            } else {
                op_model_005_sub(arg0);
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->routine_1 = 0;
                op_model_005_sub(arg0);
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

static void op_model_006_sub(void *arg0);
static void op_model_006_sub(void *arg0) {
    if (*(s8 *)((u8 *)arg0 + 0x22) == Sys->unk_000[5]) {
        *(struct op_argb_t *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
    } else {
        *(struct op_argb_t *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
    }
}

void op_model_006(PLW *arg0);
void op_model_006(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->unk_020 = Sys->unk_000[5];
        op_model_006_sub(arg0);
        /* fallthrough */
    case 1:
        if ((op_dead_check((s32)arg0) == 0) && (arg0->unk_020 != Sys->unk_000[5])) {
            arg0->routine_0 += 1;
            arg0->timer = 6;
            arg0->unk_020 = Sys->unk_000[5];
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                op_model_006_sub(arg0);
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void op_model_007(PLW *arg0);
void op_model_007(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->unk_020 = Sys->unk_000[5];
        arg0->pos3d_y = Sys->unk_000[5] * -0x7A;
        /* fallthrough */
    case 1:
        if ((op_dead_check((s32)arg0) == 0) && (arg0->unk_020 != Sys->unk_000[5])) {
            arg0->routine_0 += 1;
            arg0->timer = 6;
            arg0->unk_020 = Sys->unk_000[5];
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->pos3d_y = Sys->unk_000[5] * -0x7A;
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern f32 op_model_008_pos[][2];
void op_model_008(PLW *wk);
void op_model_008(PLW *wk) {
    s8 st = wk->routine_0;
    f32 f;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 6;
        wk->rot_x = 360.0f;
        wk->rot_y = 360.0f;
        wk->timer = 10;
        f = wk->rot_x;
        wk->unk_070 = f / (f32)wk->timer;
        f = wk->rot_y;
        wk->unk_074 = f / (f32)wk->timer;
        wk->pos3d_x = 50.0f;
        wk->pos3d_y = 30.0f;
        wk->pos3d_z = 150.0f;
        wk->unk_054 = op_model_008_pos[*(s8 *)((u8 *)Sys + 5)][0];
        wk->unk_058 = op_model_008_pos[*(s8 *)((u8 *)Sys + 5)][1];
        wk->unk_05C = -880.0f;
        wk->unk_054 = (wk->unk_054 - wk->pos3d_x) / (f32)wk->timer;
        wk->unk_058 = (wk->unk_058 - wk->pos3d_y) / (f32)wk->timer;
        wk->unk_05C = (wk->unk_05C - wk->pos3d_z) / (f32)wk->timer;
    case 1:
        if (op_dead_check((s32)wk) == 0) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->routine_0++;
                wk->rot_y = 0.0f;
                wk->rot_x = 0.0f;
                wk->timer2 = 0;
                wk->pos3d_z = -880.0f;
            } else {
                wk->rot_x = wk->rot_x - wk->unk_070;
                wk->rot_y = wk->rot_y - wk->unk_074;
                wk->pos3d_x = wk->pos3d_x + wk->unk_054;
                wk->pos3d_y = wk->pos3d_y + wk->unk_058;
                wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)wk) == 0) {
            wk->timer2 += 4;
            if (wk->timer2 > 0x168) {
                wk->timer2 = 0;
            }
            wk->rot_x = wk->timer2 * 2;
            wk->rot_y = wk->timer2;
            wk->pos3d_x = op_model_008_pos[*(s8 *)((u8 *)Sys + 5)][0];
            wk->pos3d_y = op_model_008_pos[*(s8 *)((u8 *)Sys + 5)][1];
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

M2C_UNK option_set_common_sub();
M2C_UNK sel_item00_set();
void option_set_common(void) {
    option_set_common_sub();
    sel_item00_set();
}

M2C_UNK option_set_common_sub() {
    typedef struct { f32 x, y, z; } OPPos3;
    typedef struct { s32 v; s8 argb; u8 pad[3]; } OPCommonEnt;
    extern u8 model_work[];
    extern OPPos3 op_p3_tbl[];
    extern OPCommonEnt option_set_common_tbl[];
    PLW *wk;
    s32 i;
    OPCommonEnt *p;
    f32 one;

    p = option_set_common_tbl;
    for (i = 0; (u32)i < 3; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_mode_move;
        wk->disp_flags = 1;
        wk->disp_on = 0;
        wk->vel_x = p->v;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 0;
        *(OPPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(OPPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(struct op_argb_t *)&wk->alpha = op_argb_tbl[p->argb];
        if ((one = 1.0f) != wk->color_r || one != wk->color_g || one != wk->color_b) {
            wk->disp_flags |= 0x400;
        }
        if (wk->alpha != 1.0f) {
            wk->disp_flags |= 0x20;
        }
        wk->timer = 0;
        wk->timer2 = 0;
        p++;
        wk->unk_022 = 0;
    }
}

typedef struct { f32 x, y, z; } OPPos3;
extern u8 model_work[];
extern OPPos3 op_p3_tbl[];
void option_bg_set(s32 arg0);
void option_bg_set(s32 arg0) {
    PLW *wk;

    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk != 0) {
        wk->move = (void (*)(PLW *))op_mode_move;
        wk->disp_flags = 0x421;
        wk->disp_on = 0;
        wk->vel_x = arg0;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 0;
        *(OPPos3 *)&wk->pos3d_x = op_p3_tbl[2];
        *(OPPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(struct op_argb_t *)&wk->alpha = op_argb_tbl[3];
        wk->timer = 0;
        wk->timer2 = 0;
    }
}

typedef struct { s32 a; s8 b; s8 c; s8 pad[2]; } OPSet00Ent;
extern OPSet00Ent option_set00_tbl[2];
extern OPSet00Ent option_set00_tbl2[19];
extern OPSet00Ent option_set00_tbl3[37];
static void option_set00(void) {
    PLW *wk;
    f32 one;
    s32 i;
    OPSet00Ent *t;
    s32 n;

    t = option_set00_tbl;
    for (i = 0; (u32)i < 2; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_mode_move;
        wk->disp_flags = 1;
        wk->disp_on = 0;
        wk->vel_x = t->a;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = t->b;
        *(OPPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(OPPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(struct op_argb_t *)&wk->alpha = op_argb_tbl[t->c];
        if ((one = 1.0f) != wk->color_r || one != wk->color_g || one != wk->color_b) {
            wk->disp_flags |= 0x400;
        }
        if (!(1.0f == wk->alpha)) {
            wk->disp_flags |= 0x20;
        }
        wk->timer = 0;
        wk->timer2 = 0;
        t++;
        wk->unk_022 = 0;
    }
    n = 0x13;
    if (CS_Option_Work.unk_00[0xD] == 0) {
        n -= 1;
    }
    for (i = 0; i < n; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = option_set00_tbl2[i].a;
        wk->unk_022 = option_set00_tbl2[i].b;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 4;
        *(OPPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(OPPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        if (wk->unk_022 == 0) {
            *(struct op_argb_t *)&wk->alpha = op_argb_tbl[7];
        } else {
            *(struct op_argb_t *)&wk->alpha = op_argb_tbl[5];
        }
        wk->timer = 0;
        wk->timer2 = 0;
    }
    n = 0x25;
    if (CS_Option_Work.unk_00[0xD] == 0) {
        n -= 2;
    }
    for (i = 0; i < n; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = option_set00_tbl3[i].a;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_020 = option_set00_tbl3[i].b;
        wk->unk_022 = option_set00_tbl3[i].c;
        wk->unk_023 = 5;
        *(OPPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(OPPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        if (wk->unk_022 == 0) {
            *(struct op_argb_t *)&wk->alpha = op_argb_tbl[7];
        } else {
            *(struct op_argb_t *)&wk->alpha = op_argb_tbl[5];
        }
        wk->timer = 0;
        wk->timer2 = 0;
    }
    option_bg_set(0x3D);
}

typedef struct { s32 a; s8 b; s8 c; s8 pad[2]; } OPMenuSet00Ent;
extern OPMenuSet00Ent menu_set00_tbl1_0038B3F0[];
extern OPMenuSet00Ent menu_set00_tbl2_0038B400[];
static void op_menu_set00(void) {
    PLW *wk;
    s32 i;
    OPMenuSet00Ent *t;
    s32 n;

    t = menu_set00_tbl1_0038B3F0;
    for (i = 0; (u32)i < 2; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_mode_move;
        wk->disp_on = 0;
        wk->vel_x = t->a;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = t->b;
        *(OPPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(OPPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(struct op_argb_t *)&wk->alpha = op_argb_tbl[t->c];
        t++;
        wk->disp_flags |= 0x401;
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_022 = 0;
    }
    n = 8;
    if (CS_Option_Work.unk_40[0xE] == 0) {
        n -= 1;
    }
    for (i = 0; i < n; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))op_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = menu_set00_tbl2_0038B400[i].a;
        wk->unk_022 = menu_set00_tbl2_0038B400[i].b;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 6;
        *(OPPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        if (wk->vel_x == 6) {
            wk->pos3d_y = -2.0f;
        }
        *(OPPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        if (wk->unk_022 == Sys->unk_000[5]) {
            *(struct op_argb_t *)&wk->alpha = op_argb_tbl[7];
        } else {
            *(struct op_argb_t *)&wk->alpha = op_argb_tbl[5];
        }
        wk->timer = 0;
        wk->timer2 = 0;
    }
    option_bg_set(0xD);
}

extern s8 op_his_clear;
extern CS_OPTION_WORK op_buff[1];
static s32 op_change_ck(void) {
    if (op_buff[0].unk_00[0] != CS_Option_Work.unk_00[0]) {
        return 1;
    }
    if (op_buff[0].unk_00[1] != CS_Option_Work.unk_00[1]) {
        return 1;
    }
    if (op_buff[0].unk_00[2] != CS_Option_Work.unk_00[2]) {
        return 1;
    }
    if (op_buff[0].unk_00[3] != CS_Option_Work.unk_00[3]) {
        return 1;
    }
    if (op_buff[0].unk_00[4] != CS_Option_Work.unk_00[4]) {
        return 1;
    }
    if (op_buff[0].unk_00[5] != CS_Option_Work.unk_00[5]) {
        return 1;
    }
    if (op_buff[0].unk_00[6] != CS_Option_Work.unk_00[6]) {
        return 1;
    }
    if (op_buff[0].unk_00[7] != CS_Option_Work.unk_00[7]) {
        return 1;
    }
    if (op_buff[0].unk_00[8] != CS_Option_Work.unk_00[8]) {
        return 1;
    }
    if (op_buff[0].unk_00[9] != CS_Option_Work.unk_00[9]) {
        return 1;
    }
    if (op_buff[0].unk_00[10] != CS_Option_Work.unk_00[10]) {
        return 1;
    }
    if (op_buff[0].unk_00[11] != CS_Option_Work.unk_00[11]) {
        return 1;
    }
    if (op_buff[0].unk_00[12] != CS_Option_Work.unk_00[12]) {
        return 1;
    }
    if (op_buff[0].unk_10 != CS_Option_Work.unk_10) {
        return 1;
    }
    if (op_buff[0].unk_14 != CS_Option_Work.unk_14) {
        return 1;
    }
    if (op_buff[0].unk_40[0] != CS_Option_Work.unk_40[0]) {
        return 1;
    }
    if (op_buff[0].unk_40[1] != CS_Option_Work.unk_40[1]) {
        return 1;
    }
    if (op_buff[0].unk_40[2] != CS_Option_Work.unk_40[2]) {
        return 1;
    }
    if (op_buff[0].unk_40[3] != CS_Option_Work.unk_40[3]) {
        return 1;
    }
    if (op_buff[0].unk_40[4] != CS_Option_Work.unk_40[4]) {
        return 1;
    }
    if (op_buff[0].unk_40[5] != CS_Option_Work.unk_40[5]) {
        return 1;
    }
    if (op_buff[0].unk_40[6] != CS_Option_Work.unk_40[6]) {
        return 1;
    }
    if (op_buff[0].unk_40[7] != CS_Option_Work.unk_40[7]) {
        return 1;
    }
    if (op_buff[0].unk_40[8] != CS_Option_Work.unk_40[8]) {
        return 1;
    }
    if (op_buff[0].unk_40[9] != CS_Option_Work.unk_40[9]) {
        return 1;
    }
    if (op_buff[0].unk_40[10] != CS_Option_Work.unk_40[10]) {
        return 1;
    }
    if (op_buff[0].unk_40[11] != CS_Option_Work.unk_40[11]) {
        return 1;
    }
    if (op_buff[0].unk_40[12] != CS_Option_Work.unk_40[12]) {
        return 1;
    }
    if (op_buff[0].unk_40[13] != CS_Option_Work.unk_40[13]) {
        return 1;
    }
    if (op_his_clear != 0) {
        return 1;
    }
    if (op_buff[0].unk_20[0] != CS_Option_Work.unk_20[0]) {
        return 1;
    }
    if (op_buff[0].unk_20[1] != CS_Option_Work.unk_20[1]) {
        return 1;
    }
    if (op_buff[0].unk_20[2] != CS_Option_Work.unk_20[2]) {
        return 1;
    }
    if (op_buff[0].unk_20[3] != CS_Option_Work.unk_20[3]) {
        return 1;
    }
    if (op_buff[0].unk_20[4] != CS_Option_Work.unk_20[4]) {
        return 1;
    }
    if (op_buff[0].unk_20[5] != CS_Option_Work.unk_20[5]) {
        return 1;
    }
    if (op_buff[0].unk_20[6] != CS_Option_Work.unk_20[6]) {
        return 1;
    }
    if (op_buff[0].unk_20[7] != CS_Option_Work.unk_20[7]) {
        return 1;
    }
    if (op_buff[0].unk_20[8] != CS_Option_Work.unk_20[8]) {
        return 1;
    }
    if (op_buff[0].unk_20[9] != CS_Option_Work.unk_20[9]) {
        return 1;
    }
    if (op_buff[0].unk_20[10] != CS_Option_Work.unk_20[10]) {
        return 1;
    }
    if (op_buff[0].unk_20[11] != CS_Option_Work.unk_20[11]) {
        return 1;
    }
    if (op_buff[0].unk_20[12] != CS_Option_Work.unk_20[12]) {
        return 1;
    }
    if (op_buff[0].unk_20[13] != CS_Option_Work.unk_20[13]) {
        return 1;
    }
    if (op_buff[0].unk_20[14] != CS_Option_Work.unk_20[14]) {
        return 1;
    }
    return op_buff[0].unk_20[15] != CS_Option_Work.unk_20[15];
}

void yes_no_disp_yu(s32 flag, s32 y) {
    s32 col[2] = {0x11, 0x11};
    s32 fptosi(f32);
    s32 GTrPrint(s32, s32, s32, const char *, ...);
    extern char *mes_yn_tbl0;
    extern char *mes_yn_tbl1;
    extern char anon_750_003CCA98[];
    f32 x;
    f32 z;

    if (flag != 0) {
        col[0] = 0x14;
    } else {
        col[1] = 0x14;
    }
    GTrPrint(fptosi((x = 320.0f) - 5.0f), y, 0x10, anon_750_003CCA98);
    x = (z = 320.0f) - 60.0f;
    GTrPrint(fptosi(10.0f + x), y, col[0], mes_yn_tbl0);
    GTrPrint(fptosi(10.0f + (60.0f + x)), y, col[1], mes_yn_tbl1);
}


void yes_no_disp_yu2(s32 arg0, s32 arg1, s32 arg2);
void yes_no_disp_yu2(s32 arg0, s32 arg1, s32 arg2) {
    s32 col[2] = { 17, 17 };
    s32 GTrPrint(s32, s32, s32, const char *, ...);
    extern char *mes_yn_tbl0;
    extern char *mes_yn_tbl1;
    extern char anon_750_003CCA98[];

    if (arg0 != 0) {
        col[0] = 0x14;
    } else {
        col[1] = 0x14;
    }
    GTrPrint(arg1, arg2, col[0], mes_yn_tbl0);
    GTrPrint((s16)((s16)arg1 + 0x28), arg2, 0x10, anon_750_003CCA98);
    GTrPrint((s16)((s16)arg1 + 0x3C), arg2, col[1], mes_yn_tbl1);
}

typedef int qword_t __attribute__((mode(TI)));
extern s8 op_his_clear;
extern CS_OPTION_WORK op_buff[1];
void op_buff_set(void) {
    struct buf128 { qword_t a[8]; };
    *(struct buf128 *)op_buff = *(struct buf128 *)&CS_Option_Work;
    op_his_clear = 0;
}

void nfSetColor(s32);
void nfDisp(f32, f32, f32, void *);
void gfDisp_yu(f32 x, s32 col, f32 y, void *str);
void gfDisp_yu(f32 x, s32 col, f32 y, void *str) {
    nfSetColor(col);
    nfDisp(x, y, 11.91f, str);
}

f32 flSin(f32);
void op_item_flash_sub(PLW *arg0) {
    s8 temp_a0;

    temp_a0 = arg0->routine_1;
    switch (temp_a0) {
    case 0:
        arg0->routine_1 = (s8) (temp_a0 + 1);
        *(struct op_argb_t *)((u8 *)arg0 + 0x60) = op_argb_tbl[6];
        arg0->timer2 = 0;
        /* fallthrough */
    case 1:
        arg0->timer2 = (s16) (arg0->timer2 + 1);
        if (arg0->timer2 >= 0x1E) {
            arg0->timer2 = 0;
        }
        *(f32 *)((u8 *)arg0 + 0x64) = op_argb_tbl[6].g * flSin((3.1415927f * (6.0f * (f32) arg0->timer2)) / 180.0f);
        *(f32 *)((u8 *)arg0 + 0x68) = op_argb_tbl[6].b * flSin((3.1415927f * (6.0f * (f32) arg0->timer2)) / 180.0f);
        *(f32 *)((u8 *)arg0 + 0x6C) = op_argb_tbl[6].a * flSin((3.1415927f * (6.0f * (f32) arg0->timer2)) / 180.0f);
        break;
    }
}
