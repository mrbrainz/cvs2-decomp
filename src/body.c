#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 recover_hp_calc(void);
static s32 recover_hp_calc_s(PLW *wk);
void training_check(void);
s32 VersusResult();
void replay_save();
s32 ReplayResult();
void replay_resave();
static void easy_boss_sel();
static s32 pl_color_ck(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK HereDemoMain();
extern void (*game_main_jmp__41[])();
extern char draw_here[];
void GameMainMove(void);
void GameMainMove(void) {
    if (Sys->unk_03B[0xC9] != 0) {
        HereDemoMain();
    }
    game_main_jmp__41[Sys->unk_000[3]]();
    if (Sys->unk_03B[0xC9] != 0) {
        Work_move(8);
        GameTransSet((s32 *) draw_here);
    }
}

s32 Dm20_set();
void rival_demo();
void rival_demo(void) {
    if (Dm20_set() != 0) {
        Sys->unk_000[3] = 1;
    }
}

void round_work_init();
extern CS_TRAIN_WORK CS_Train_Work;
extern CS_OPTION_WORK CS_Option_Work;
void stage_init(void);
void stage_init(void) {
    s32 i;
    s8 v;
    s32 t;

    Sys->unk_000[3] += 1;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Replay_stop();
    Sys->unk_000[0x2E] = 1;
    Sys->unk_03B[0xCA] = Sys->unk_03B[0xC8];
    Sys->unk_03B[0xCB] = 0;
    Sys->unk_03B[0xD5] = 0;
    Sys->unk_03B[0xC6] = 0;
    Sys->unk_03B[0xD9] = 0;
    if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
        Sys->unk_03B[0x19] = Sys->unk_033[4];
    }
    M2C_FIELD(Sys, s8 *, 0x17F) = 0;
    Sys->unk_13F[0xA] = 0;
    Sys->unk_03B[0xDC] = 0;
    if (Sys->unk_03B[2] == 1) {
        Sys->unk_03B[0xDC] = 3;
    }
    if (Sys->unk_03B[2] == 2) {
        Sys->unk_03B[0xDC] = 5;
    }
    if (Sys->unk_03B[2] == 3) {
        Sys->unk_03B[0xDC] = 6;
    }
    if (Sys->unk_03B[2] == 4) {
        Sys->unk_03B[0xDC] = 7;
    }
    Sys->unk_03B[0xD6] = -1;
    round_work_init();
    i = 1;
    player_work[0].is_cpu = i;
    player_work[1].is_cpu = i;
    player_work[0].recover_hp = 0;
    player_work[1].recover_hp = 0;
    v = Sys->unk_03B[0xC8];
    if (v == 3 || Sys->unk_033[3] != 0) {
        Sys->unk_03B[0xD5] = 1;
    } else if (Sys->unk_03B[0xB] == 0) {
        i = (v == 1) ? 0 : i;
        Sys->unk_03B[0xC5] = player_work[i].unk_518[0x17];
        if (M2C_FIELD(Sys, s8 *, 0x15A) & 1) {
            Sys->unk_000[3] = 7;
            M2C_FIELD(Sys, s8 *, 0x15A) &= ~1;
        }
        if (player_work[i].unk_518[2] != 0) {
            M2C_FIELD(Sys, s8 *, 0x17F) = 1;
        }
    } else {
        i = (v == 1) ? 0 : i;
        Sys->unk_03B[0xC5] = player_work[i].unk_518[0x17];
    }
    if (Sys->unk_03B[0xB] == 2) {
        Sys->unk_03B[0xD5] = 1;
        Sys->unk_03B[0xC8] = Sys->unk_000[0x2C];
    }
    if (Sys->unk_03B[0xB] == 3) {
        Sys->unk_03B[0xD5] = 1;
        if (CS_Train_Work.unk_00[2] != 3) {
            player_work[0].is_cpu = 0;
            player_work[1].is_cpu = 0;
        } else {
            Sys->unk_03B[0xC8] = Sys->unk_000[0x2C];
        }
    }
    if (Sys->unk_03B[0xC8] & 1) {
        player_work[0].is_cpu = 0;
    }
    if (Sys->unk_03B[0xC8] & 2) {
        player_work[1].is_cpu = 0;
    }
    if (Sys->unk_03B[0xB] == 2) {
        if (CS_Option_Work.unk_40[2] != 0) {
            player_work[0].is_cpu = 1;
        }
        if (CS_Option_Work.unk_40[3] != 0) {
            player_work[1].is_cpu = 1;
        }
    }
    v = Sys->unk_03B[0xB];
    if ((v == 0 || v == 2) && Sys->unk_03B[0x13] == 1) {
        if (Sys->unk_03B[0xD5] == 0) {
            Sys->unk_126[4] = CS_Option_Work.unk_40[0] + 1;
        } else {
            Sys->unk_126[4] = CS_Option_Work.unk_40[1] + 1;
        }
    }
    t = player_work[0].gp_score - 50000;
    player_work[0].cont_gp_score = t;
    if (t < -999999) {
        player_work[0].cont_gp_score = -999999;
    }
    t = player_work[1].gp_score - 50000;
    player_work[1].cont_gp_score = t;
    if (t < -999999) {
        player_work[1].cont_gp_score = -999999;
    }
    player_work[0].clear_bonus_gp = 0;
    player_work[1].clear_bonus_gp = 0;
    stage_nando();
    bg_set(0);
    em_init_yu();
    if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
        Sys->unk_03B[0x19] = 7;
        nando_init();
    }
}

M2C_UNK com_load_set(M2C_UNK);
M2C_UNK match_IO_get();
s32 match_IO_read();
static void oder_select();
s32 screen_fade_ck();
extern u8 draw_dm00[];
void start_demo(void);
void start_demo(void) {
    s8 mode;
    PLW *p;

    mode = Sys->unk_03B[0xB];
    if (mode == 1) {
        SurvivalDemoMain();
        return;
    }
    if (Sys->unk_032 != 0 && Sys->unk_000[4] != 0) {
        return;
    }
    switch (Sys->unk_000[4]) {
    case 0:
        if (LoadBusyCheck() != 0) {
            return;
        }
        Palette_Init();
        Texture_Init();
        if (Sys->unk_03B[0xC8] == 3) {
            screen_fade_set(-1, 0x10, 5);
        } else if (Sys->unk_13F[9] == 0) {
            screen_fade_set(-1, 0x10, 5);
        } else if (Sys->unk_03B[0xE4] < 2) {
            screen_fade_set(0xFFFF0000, 0x10, 0);
        } else {
            screen_fade_set(0xFF000000, 0x10, 0);
        }
        Work_init_all();
        camera_init(0);
        bg_set(0);
        light_set(0);
        fog_init(0);
        sdStVoiceLoadN();
        if (Sys->unk_03B[0x1E] != 0) {
            load_set(6);
        } else {
            load(6);
        }
        load_set(7);
        Sys->unk_000[4] += 1;
        Dm03_set();
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0x16) = 0;
        Sys->unk_000[0x2E] = 0;
        CpSnd_na_vo_Req(0x7B, 8);
        if (Sys->unk_03B[0xC8] == 3 || Sys->unk_03B[0xB] == 2 || Sys->unk_03B[0xB] == 7 || Sys->unk_03B[0xB] == 5) {
            CpSnd_stream_play(0x11);
        } else if (Sys->unk_13F[9] == 0) {
            if (Sys->unk_03B[0xC8] == 1) {
                p = &player_work[0];
            } else {
                p = &player_work[1];
            }
            if (p->unk_518[0x17] < 5) {
                CpSnd_stream_play(0x11);
            } else {
                CpSnd_stream_play(0x1F);
            }
        } else {
            if (M2C_FIELD(Sys, s8 *, 0x181) == 0) {
                CpSnd_stream_play(0x1F);
            }
            Sys->unk_13F[9] = 0;
        }
        if (Sys->unk_03B[0xB] == 5) {
            com_load_set(0);
        }
        break;
    case 1:
        if (mode == 5) {
            switch (match_IO_read()) {
            case 1:
                match_IO_get();
                break;
            case 0:
                GameTransSet((s32 *)draw_dm00);
                return;
            case -1:
                ret_lobby_init(0);
                return;
            }
        }
        if (Sys->unk_03B[0xB] == 7) {
            if (Replay_demo_cut() != 0) {
                M2C_FIELD(Sys, s16 *, 0xE) = 0xAD;
                break;
            }
        } else if (Game_demo_cut() != 0) {
            M2C_FIELD(Sys, s16 *, 0xE) = 0xAD;
            break;
        }
        M2C_FIELD(Sys, s16 *, 0xE) += 1;
        if (M2C_FIELD(Sys, s16 *, 0xE) == 0xAE) {
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 0xE) += 1;
        }
        break;
    case 2:
        if (mode == 5) {
            switch (match_IO_read()) {
            case 1:
                match_IO_get();
                break;
            case 0:
                GameTransSet((s32 *)draw_dm00);
                return;
            case -1:
                ret_lobby_init(0);
                return;
            }
        }
        oder_select();
        break;
    case 3:
        if (mode == 5) {
            switch (match_IO_read()) {
            case 1:
                match_IO_get();
                break;
            case 0:
                GameTransSet((s32 *)draw_dm00);
                return;
            case -1:
                ret_lobby_init(0);
                return;
            }
        }
        M2C_FIELD(Sys, s16 *, 0xE) += 1;
        if (Sys->unk_03B[0xB] == 7) {
            if (Replay_demo_cut() != 0) {
                Sys->unk_000[4] += 1;
                break;
            }
        } else if (Game_demo_cut() != 0) {
            Sys->unk_000[4] += 1;
            break;
        }
        if (M2C_FIELD(Sys, s16 *, 0xE) == 0xF0) {
            CpSnd_st_vo_Req(0);
        }
        if (M2C_FIELD(Sys, s16 *, 0xE) == 0x150) {
            CpSnd_st_vo_Req(1);
        }
        if (M2C_FIELD(Sys, s16 *, 0xE) == 0x28A) {
            CpSnd_st_vo_Req(2);
        }
        if (M2C_FIELD(Sys, s16 *, 0xE) == 0x2DA) {
            Sys->unk_000[4] += 1;
        }
        break;
    case 4:
        screen_fade_set(0, 0x20, 6);
        sdStreamFadeOutN(0x3C);
        Sys->unk_000[4] += 1;
        break;
    case 5:
        if (screen_fade_ck() == 0) {
            player_work[0].chr_id = player_work[0].unk_518[4 + player_work[0].unk_518[0xC]];
            player_work[0].unk_558[0xC] = player_work[0].unk_518[8 + player_work[0].unk_518[0xC]];
            player_work[0].unk_558[0xD] = player_work[0].unk_518[0x10 + player_work[0].unk_518[0xC]];
            p = &player_work[1];
            p->chr_id = p->unk_518[4 + p->unk_518[0xC]];
            p->unk_558[0xC] = p->unk_518[8 + p->unk_518[0xC]];
            p->unk_558[0xD] = p->unk_518[0x10 + p->unk_518[0xC]];
            Work_init_all();
            Sys->unk_000[3] += 1;
            Sys->unk_000[4] = 0;
            Sys->unk_000[0x2E] = 1;
            sdStreamStopN();
        }
        break;
    }
    Work_move(5);
    GameTransSet((s32 *)draw_dm00);
}

extern void (*game_body_jmp__259[])();
void game_body();
void game_body(void) {
    game_body_jmp__259[Sys->unk_000[4]]();
}

M2C_UNK edit_player_set(PLW *);
M2C_UNK fog_set_stage();
extern s32 pl_mt[];
M2C_UNK Replay_play_start();
M2C_UNK Replay_record();
M2C_UNK flMeltTransInitialize(void *);
M2C_UNK load_player(PLW *);
M2C_UNK load_tex_player(PLW *);
M2C_UNK sdPlVoiceLoadN();
extern s32 MeltTnum;
void body_load(void);
void body_load(void) {
    s32 var_s0;
    PLW *var_s1;
    s8 temp_v1;

    if (LoadBusyCheck() == 0) {
        Sys->unk_000[4] += 1;
        Sys->unk_000[0x2E] = 1;
        Sys->unk_13E = 1;
        edit_player_set(player_work);
        edit_player_set(&player_work[1]);
        Palette_Init();
        Texture_Init();
        Work_init_all();
        camera_init(0);
        bg_set(0);
        if (Sys->unk_03B[0x1E] != 0) {
            load_set(1);
            load_set(2);
            load_set(0xB);
        } else {
            load(1);
            load(2);
            load(0xB);
        }
        fog_set_stage();
        light_set_stage();
        if (Sys->unk_03B[0x1E] != 0) {
            load_set(0);
        } else {
            load(0);
        }
        if (Sys->unk_03B[0xB] == 3) {
            load(0x41);
        }
        nfInit(1);
        MeltTnum = 0x10;
        var_s1 = player_work;
        var_s0 = 0;
        do {
            Player_work_init(var_s0);
            var_s1->unk_518[0x16] = 0;
            var_s1->unk_518[0x24] = 0;
            if (Sys->unk_03B[0xB] != 1) {
                M2C_FIELD(var_s1, s16 *, 0x534) = 0;
            }
            if (Sys->unk_03B[0x1E] != 0) {
                load_tex_player(var_s1);
            } else {
                load_player(var_s1);
            }
            flMeltTransInitialize(pl_mt + (var_s1->slot * 5));
            var_s0 += 1;
            var_s1 += 1;
        } while (var_s0 < 2);
        sdPlVoiceLoadN();
        temp_v1 = Sys->unk_03B[0xB];
        if ((temp_v1 == 2) || (temp_v1 == 5)) {
            Replay_record();
        } else if (temp_v1 == 7) {
            Replay_play_start();
        }
        screen_fade_set(-1, 0x10, 5);
        if (Sys->unk_03B[0xC6] == 0) {
            if (Sys->unk_03B[0x13] == 1) {
                if ((player_work->unk_518[0x24] + player_work[1].unk_518[0x24]) == ((Sys->unk_126[4] * 2) - 2)) {
                    Sys->unk_03B[0xD9] = 1;
                    goto block_31;
                }
            } else if ((player_work->unk_518[0x16] == (player_work->unk_518[0x15] - 1)) && (player_work[1].unk_518[0x16] == (player_work[1].unk_518[0x15] - 1))) {
                Sys->unk_03B[0xD9] = 1;
block_31:;
            }
        }
        stage_set_init();
    }
}

extern s8 stage_type;
M2C_UNK CS_PauseInit();
M2C_UNK Pit00_set();
M2C_UNK Pit01_set(PLW *);
M2C_UNK Pit02_set();
M2C_UNK PullSign();
M2C_UNK ScrollInit();
M2C_UNK SerifuInit();
static void round_timer_type_set(void);
static void round_timer_set(void);
void body_init();
void body_init(void) {
    Sys->unk_000[4] += 1;
    Sys->unk_000[0x2E] = 1;
    Sys->unk_13E = 1;
    Sys->unk_13F[1] = 0;
    edit_player_set(player_work);
    edit_player_set(&player_work[1]);
    round_work_init();
    plt_init();
    CS_PauseInit();
    round_timer_type_set();
    round_timer_set();
    if (Sys->unk_033[6] < 2) {
        M2C_FIELD(Sys, s16 *, 0x10E) = 0;
    }
    Work_chain_init(0);
    Work_chain_init(1);
    Work_chain_init(2);
    Work_chain_init(3);
    Work_chain_init(4);
    Work_chain_init(5);
    Work_chain_init(6);
    Work_chain_init(8);
    Hitck_init();
    Player_work_init(0);
    Player_work_init(1);
    WorkStackClear();
    SerifuInit();
    camera_init(1);
    bg_set(stage_type + 8);
    fog_set_stage();
    light_set_stage();
    ScrollInit();
    Pit01_set(player_work);
    Pit01_set(&player_work[1]);
    Pit00_set();
    Pit02_set();
    PullSign();
    round_nando();
}

void body_sync();
void body_sync(void) {
    s8 temp_a0;

    Sys->unk_000[4] += 1;
    Sys->unk_000[5] = 0;
    Sys->unk_000[0x2E] = 0;
    M2C_FIELD(Sys, s32 *, 0x1C) = 0;
    M2C_FIELD(Sys, s8 *, 0x1E0) = 0;
    if (Sys->unk_03B[0xB] == 5) {
        com_load_set(0);
    }
    temp_a0 = Sys->unk_03B[0xB];
    if (temp_a0 == 3) {
        Sys->unk_13C[1] = 1;
        TrainingWorkSet();
    }
}

static void game_move_sub();
static s32 game_sort_sub();
extern u8 draw_game[];
extern union { s32 w[0x3980 / 4]; u8 v_u8[0x3980 / 1]; } ReplayWork;
M2C_UNK Replay_play_main();
M2C_UNK Replay_record_net();
static void pl_hp_recover(void);
void body_round(void);
void body_round(void) {
    s16 temp_v0_2;
    s16 temp_v0_3;
    s32 temp_v0;
    s8 *temp_a1;
    s8 temp_a0;
    s8 temp_v1;

    temp_v1 = Sys->unk_03B[0xB];
    if (temp_v1 == 5) {
        temp_v0 = match_IO_read();
        switch (temp_v0) {                          /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            match_IO_get();
            Replay_record_net();
            break;
        case 0:                                     /* switch 1 */
            patch_version_disp();
            GameTransSet((s32 *) draw_game);
            return;
        case -1:                                    /* switch 1 */
            ret_lobby_init(0);
            return;
        }
    } else if ((temp_v1 == 7) && (ReplayWork.v_u8[8] & 0x10)) {
        Replay_play_main();
    }
        patch_version_disp();
        if (Sys->unk_032 == 0) {
            temp_a0 = Sys->unk_000[5];
            temp_a1 = &Sys->unk_000[5];
            switch (temp_a0) {                      /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                Sys->unk_000[5] += 1;
                player_work->disp_on = 1;
                player_work[1].disp_on = 1;
                sdRequestEnableN();
                if ((stage_type == 8) && (Sys->unk_03B[0xC6] == 0)) {
                    CpSnd_stream_play(8);
                }
                break;
            case 1:                                 /* switch 2 */
                Sys->unk_000[5] += 1;
                break;
            case 2:                                 /* switch 2 */
                if (((u8) player_work->unk_1B4[0] == 0) && ((u8) player_work[1].unk_1B4[0] == 0)) {
                    Sys->unk_000[5] += 1;
                    M2C_FIELD(Sys, s16 *, 0xE) = 0x78;
                    if (((player_work->is_cpu == 0) || ((player_work->char_id != CHAR_SGK) && (player_work->char_id != CHAR_GOD))) && ((player_work[1].is_cpu == 0) || ((player_work[1].char_id != CHAR_SGK) && (player_work[1].char_id != CHAR_GOD)))) {
                        dm09_round_set();
                        M2C_FIELD(Sys, s16 *, 0xE) = 0x78;
                    } else if (Sys->unk_03B[0xC6] == 0) {
                        if (Sys->unk_03B[0xB] != 1) {
                            M2C_FIELD(Sys, s16 *, 0xE) = 1;
                        } else {
                            goto block_37;
                        }
                    } else {
block_37:
                        M2C_FIELD(Sys, s16 *, 0xE) = 0x78;
                    }
                }
                break;
            case 3:                                 /* switch 2 */
                pl_hp_recover();
                temp_v0_2 = M2C_FIELD(Sys, s16 *, 0xE) - 1;
                M2C_FIELD(Sys, s16 *, 0xE) = temp_v0_2;
                if ((s16) temp_v0_2 == 0) {
                    Sys->unk_000[5] += 1;
                    M2C_FIELD(Sys, s16 *, 0xE) = 0x1E;
                    dm09_fight_set();
                case 4:                             /* switch 2 */
                    pl_hp_recover();
                    temp_v0_3 = M2C_FIELD(Sys, s16 *, 0xE) - 1;
                    M2C_FIELD(Sys, s16 *, 0xE) = temp_v0_3;
                    if (((s16) temp_v0_3 == 0) && ((Sys->unk_000[4] += 1, Sys->unk_000[5] = 0, Sys->unk_13E = 0, (Sys->unk_03B[0xC6] == 0)) || (sdStreamErrorCk() != 0)) && (stage_type != 8)) {
                        if (stage_type == 9) {
                            if ((player_work->char_id == CHAR_SGK) || (player_work[1].char_id == CHAR_SGK)) {
                                CpSnd_stream_play(9);
                            } else if ((player_work->char_id == CHAR_GOD) || (player_work[1].char_id == CHAR_GOD)) {
                                CpSnd_stream_play(0xA);
                            } else {
                                CpSnd_stream_play((u8)((Rnd() & 1) + 9));
                            }
                        } else if (stage_type == 0xA) {
                            CpSnd_stream_play(0xB);
                        } else {
                            CpSnd_stream_play((u8)stage_type);
                        }
                    }
                }
                break;
            }
            training_check();
            game_move_sub();
            game_sort_sub();
        }
    GameTransSet((s32 *) draw_game);
}

static void suv_disp_timer(void);
static void game_round_end_ck();
static void turbo_check();
M2C_UNK nando_move();
extern CS_PAUSE_WORK CS_Pause_Work;
extern s32 SystemSleep;
M2C_UNK CS_PauseCheck();
M2C_UNK CS_PauseMove();
M2C_UNK akebono_pull();
M2C_UNK game_round_next(void);
void body_main(void);
void body_main(void) {
    PLW *temp_v1_3;
    s32 temp_v0;
    s8 temp_v1;
    s8 temp_v1_2;
    u32 temp_v0_2;

    if (Sys->unk_032 == 0) {
        if (Sys->unk_03B[0xCC] == 0) {
            CS_PauseCheck();
        }
        if (CS_Pause_Work.unk_00 != 0) {
            CS_PauseMove();
            if (CS_Pause_Work.unk_00 == 0) {
                return;
            }
            if (SystemSleep != 0) {
                return;
            }
            if (Sys->unk_03B[0xB] == 1) {
                suv_disp_timer();
            }
            if ((CS_Pause_Work.unk_00 != 0) || (Sys->unk_000[4] == 0)) {
                GameTransSet((s32 *) draw_game);
                return;
            }
        }
        temp_v1 = Sys->unk_03B[0xB];
        if (temp_v1 == 5) {
            temp_v0 = match_IO_read();
            switch (temp_v0) {
            case 1:
                match_IO_get();
                Replay_record_net();
                break;
            case 0:
                GameTransSet((s32 *) draw_game);
                return;
            case -1:
                ret_lobby_init(0);
                return;
            }
        } else if ((temp_v1 == 7) && (ReplayWork.v_u8[0x8] & 0x10)) {
            Replay_play_main();
        }
        M2C_FIELD(Sys, s32 *, 0x1C) = (s32) (M2C_FIELD(Sys, s32 *, 0x1C) + 1);
        temp_v0_2 = M2C_FIELD(Sys, u32 *, 0x120) + 1;
        M2C_FIELD(Sys, u32 *, 0x120) = temp_v0_2;
        if (temp_v0_2 > -0x10U) {
            M2C_FIELD(Sys, u32 *, 0x120) = -0x10U;
        }
        turbo_check();
        while (1) {
            training_check();
            game_round_end_ck();
            if (Sys->unk_03B[0xCC] != 0) {
                Sys->unk_000[4] += 1;
                Sys->unk_000[5] = 0;
                Sys->unk_000[6] = 0;
                Sys->unk_000[7] = 0;
                M2C_FIELD(Sys, s16 *, 0x10) = 0x12C;
                M2C_FIELD(Sys, s16 *, 0x12) = 0x708;
                Sys->unk_000[0x2E] = 1;
                Sys->unk_13E = 1;
                Sys->unk_13F[5] = 0;
                game_round_next();
                dm09_result_set(Sys->unk_13F[4]);
                temp_v1_2 = Sys->unk_03B[0xCB];
                if (temp_v1_2 != 3) {
                    s8 idx = (temp_v1_2 & 1) ? 0 : 1;
                    temp_v1_3 = player_work[idx].opp;
                    Sys->unk_13F[8] = temp_v1_3->unk_518[4 + temp_v1_3->unk_518[0xC + temp_v1_3->unk_518[0x16]]];
                }
            }
            nando_move();
            game_move_sub();
            if ((Sys->unk_03B[0xDD] != 0) && (Sys->unk_03B[0xCC] == 0)) {
                Sys->unk_03B[0xDD] = 0;
                Sys->unk_03B[0xDB] = 1;
                continue;
            }
            break;
        }
        game_sort_sub();
        akebono_pull();
    }
    GameTransSet((s32 *) draw_game);
}

M2C_UNK ClearBonusCalc(s8);
static void next_demo_ck(void);
s32 next_score_ck();
void body_wait(void);
void body_wait(void) {
    s32 temp_v0;
    s8 temp_v0_2;
    s8 temp_v1;

    temp_v1 = Sys->unk_03B[0xB];
    if (temp_v1 == 5) {
        temp_v0 = match_IO_read();
        switch (temp_v0) {
        case 1:
            match_IO_get();
            Replay_record_net();
            break;
        case 0:
            GameTransSet((s32 *) draw_here);
            GameTransSet((s32 *) draw_game);
            return;
        case -1:
            ret_lobby_init(0);
            return;
        }
    } else if ((temp_v1 == 7) && (ReplayWork.v_u8[8] & 0x10)) {
        Replay_play_main();
    }
    if (akebono_move() == 0) {
        if (Sys->unk_03B[0xE9] == 0) {
            if (M2C_FIELD(Sys, s16 *, 0x10) != 0) {
                M2C_FIELD(Sys, s16 *, 0x10) -= 1;
            }
            if (M2C_FIELD(Sys, s16 *, 0x12) != 0) {
                M2C_FIELD(Sys, s16 *, 0x12) -= 1;
            }
            if ((Sys->unk_125 == 0) && (Sys->unk_13F[5] == 0)) {
                Sys->unk_13F[5] = 1;
                temp_v0_2 = Sys->unk_03B[0xE0];
                if (temp_v0_2 != 0) {
                    if (temp_v0_2 == 1) {
                        CpSnd_na_vo_Req(0x8B, 8);
                    } else {
                        CpSnd_na_vo_Req(0x8A, 8);
                    }
                }
            }
        }
        if ((next_score_ck() != 0) || (M2C_FIELD(Sys, s16 *, 0x12) == 0)) {
            Sys->unk_000[4] += 1;
            Sys->unk_000[5] = 0;
            M2C_FIELD(Sys, s16 *, 0x16) = 1;
            if (Sys->unk_03B[0xCB] == 0) {
                M2C_FIELD(Sys, s16 *, 0x10) = 0xA0;
            } else {
                M2C_FIELD(Sys, s16 *, 0x10) = 0x12C;
            }
            M2C_FIELD(Sys, s16 *, 0x14) = 0x10;
            M2C_FIELD(Sys, s16 *, 0x10) += M2C_FIELD(Sys, s16 *, 0x14);
            ClearBonusCalc(Sys->unk_03B[0xD6]);
            next_demo_ck();
            easy_boss_sel();
        }
    }
    game_move_sub();
    game_sort_sub();
    GameTransSet((s32 *) draw_game);
}

static s32 body_score_sub(void);
void SignBoardSet(s8 arg0, s32 arg1);
void SignBoardErase(s8 arg0);
void body_score(void);
void body_score(void) {
    s32 temp_v0;
    s8 temp_v1;
    s8 *p5;
    s16 t;
    s32 i;
    s8 m;

    temp_v1 = Sys->unk_03B[0xB];
    if (temp_v1 == 5) {
        temp_v0 = match_IO_read();
        switch (temp_v0) {
        case 1:
            match_IO_get();
            Replay_record_net();
            break;
        case 0:
            GameTransSet((s32 *) draw_game);
            return;
        case -1:
            ret_lobby_init(0);
            return;
        }
    } else if ((temp_v1 == 7) && (ReplayWork.v_u8[8] & 0x10)) {
        Replay_play_main();
    }
    p5 = &Sys->unk_000[5];
    switch (Sys->unk_000[5]) {
    case 0:
        *p5 += 1;
        M2C_FIELD(Sys, s16 *, 0x12) = 0xB4;
        SignBoardSet(Sys->unk_03B[0xD6], 0);
        if (Sys->unk_03B[0xB] == 1) {
            for (i = 0; i < 2; i++) {
                *(s16 *)&player_work[i].unk_518[0x1C] = player_work[i].sp_gauge;
                if (Sys->unk_03B[0xD6] == i) {
                    player_work[i].unk_54B[0] |= 0x10;
                    *(s16 *)&player_work[i].unk_518[0x26] = recover_hp_calc_s(&player_work[i]);
                    *(s16 *)&player_work[i].unk_518[0x1E] = player_work[i].vital + *(s16 *)&player_work[i].unk_518[0x26];
                    if (*(s16 *)&player_work[i].unk_518[0x1E] > player_work[i].vital_max) {
                        *(s16 *)&player_work[i].unk_518[0x26] = player_work[i].vital_max - player_work[i].vital;
                        *(s16 *)&player_work[i].unk_518[0x1E] = player_work[i].vital_max;
                    }
                } else {
                    player_work[i].unk_54B[0] &= ~0x10;
                    *(s16 *)&player_work[i].unk_518[0x1E] = player_work[i].vital_max;
                    *(s16 *)&player_work[i].unk_518[0x26] = 0;
                    *(s16 *)&player_work[i].unk_518[0x1C] = 0;
                }
            }
        }
        easy_boss_sel();
        break;
    case 1:
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        t = M2C_FIELD(Sys, s16 *, 0x14) - 1;
        M2C_FIELD(Sys, s16 *, 0x14) = t;
        if (t <= 0) {
            Sys->unk_000[5] += 1;
        }
        easy_boss_sel();
        break;
    case 2:
        if (body_score_sub() != 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0x97;
        }
        t = M2C_FIELD(Sys, s16 *, 0x10) - 1;
        M2C_FIELD(Sys, s16 *, 0x10) = t;
        if (t == 0x96) {
            Sys->unk_000[5] += 1;
            SignBoardSet(Sys->unk_03B[0xD6], 1);
        }
        easy_boss_sel();
        break;
    case 3:
        if (M2C_FIELD(Sys, s16 *, 0x10) == 0x8C) {
            *p5 += 1;
        }
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        easy_boss_sel();
        break;
    case 4:
        if (body_score_sub() != 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0x3C;
            SignBoardErase(Sys->unk_03B[0xD6]);
        }
        if (M2C_FIELD(Sys, s16 *, 0x10) == 0x3C) {
            Sys->unk_000[5] += 1;
        }
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        easy_boss_sel();
        break;
    case 5:
        if (Sys->unk_03B[0xB] == 1) {
            pl_hp_recover();
        }
        M2C_FIELD(Sys, s16 *, 0x12) -= 1;
        if (Sys->unk_13F[1] == 3 || M2C_FIELD(Sys, s16 *, 0x12) < 0) {
            Sys->unk_000[5] += 1;
            if (Sys->unk_03B[0xB] == 5) {
                com_load_set(1);
            }
        }
        easy_boss_sel();
        break;
    case 6:
        if (Sys->unk_03B[0xB] == 1) {
            pl_hp_recover();
        }
        t = M2C_FIELD(Sys, s16 *, 0x10) - 1;
        M2C_FIELD(Sys, s16 *, 0x10) = t;
        if (t < 0) {
            Sys->unk_000[5] += 1;
            M2C_FIELD(Sys, s16 *, 0x10) = 0x2A;
            if (Sys->unk_03B[0xC8] != 0 || Sys->unk_03B[0xCB] == 0 || Sys->unk_03B[0xD6] != -1 || Sys->unk_03B[0xB] == 1) {
                if (Sys->unk_03B[0xCD] == 0 && Sys->unk_13F[9] == 0) {
                    screen_fade_set(0, 0x20, 6);
                } else if (Sys->unk_03B[0xCD] != 0) {
                    if (Sys->unk_03B[0xCE] == 3) {
                        screen_fade_set(0xFF000000, 0x10, 1);
                    } else if (Sys->unk_03B[0xCE] == 4) {
                        screen_fade_set(0xFFFF0000, 0x10, 1);
                    } else {
                        screen_fade_set(-1, 0x10, 1);
                    }
                } else {
                    screen_fade_set(-1, 0x10, 1);
                }
            } else if (Sys->unk_03B[0xB] != 0) {
                screen_fade_set(0, 0x20, 6);
            }
            if (Sys->unk_03B[0xCB] != 0) {
                sdStreamFadeOutN(0x20);
            }
            sdAllSeOffN();
        }
        break;
    case 7:
        if (Sys->unk_03B[0xB] == 1) {
            pl_hp_recover();
        }
        t = M2C_FIELD(Sys, s16 *, 0x10) - 1;
        M2C_FIELD(Sys, s16 *, 0x10) = t;
        if (t >= 0) {
            GameTransSet((s32 *) draw_game);
            return;
        }
        m = Sys->unk_03B[0xB];
        if (m == 2 || m == 5) {
            Replay_record_pause();
        } else if (m == 7) {
            Replay_play_pause();
        }
        Sys->unk_000[4] += 1;
        return;
    }
    game_move_sub();
    game_sort_sub();
    GameTransSet((s32 *) draw_game);
}

void ToSelect();
void next_stage_set(PLW *wk);
static void ending_set(void);
extern s8 reload_flag;
void body_exit(void) {
    PLW *p1;
    PLW *p2;
    s32 i;
    PLW *w;
    s8 m;
    s32 f;
    s32 c;

    if (LoadBusyCheck() == 0) {
    m = Sys->unk_03B[0xB];
    if (m == 2 || m == 5) {
        Replay_record_continue();
    } else if (m == 7) {
        Replay_play_continue();
    }
    p1 = &player_work[0];
    p2 = &player_work[1];
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    M2C_FIELD(Sys, s16 *, 0x16) = 0;
    Sys->unk_13F[1] = 0;
    f = Sys->unk_03B[0xCB];
    if (f != 0) {
        switch (Sys->unk_03B[0xB]) {
        case 3:
            ToSelect();
            break;
        case 1:
            if (Sys->unk_03B[0xCD] != 0 || (s8)f == 3) {
                Sys->unk_000[3] += 1;
                Sys->unk_000[4] = 0;
                Sys->unk_03B[0xD6] = (Sys->unk_03B[0xCB] & 1) ? 0 : 1;
                goto end;
            }
            break;
        case 2:
            Sys->unk_000[3] = 5;
            Sys->unk_000[4] = 0;
            M2C_FIELD(Sys, s8 *, 0x163) += 1;
            if (M2C_FIELD(Sys, s8 *, 0x163) > 99) {
                M2C_FIELD(Sys, s8 *, 0x163) = 99;
            }
            if (Sys->unk_03B[0xCB] != 3) {
                Sys->unk_03B[0xD6] = (Sys->unk_03B[0xCB] & 1) ? 0 : 1;
            }
            Replay_record_stop();
            goto end;
        case 5:
            Sys->unk_152[1] = ReBattle_Rule_Check();
            if (Sys->unk_03B[0xCB] != 3) {
                Sys->unk_03B[0xD6] = (Sys->unk_03B[0xCB] & 1) ? 0 : 1;
            }
            if (Sys->unk_03B[0xD6] != -1) {
                Sys->unk_000[3] += 1;
                Sys->unk_000[4] = 0;
            } else {
                Sys->unk_000[3] = 6;
                Sys->unk_000[4] = 0;
                if (Sys->unk_152[1] != 0) {
                    ToSelect();
                }
            }
            Replay_record_stop();
            goto end;
        case 7:
            Sys->unk_000[3] = 8;
            Sys->unk_000[4] = 0;
            if (Sys->unk_03B[0xCB] != 3) {
                Sys->unk_03B[0xD6] = (Sys->unk_03B[0xCB] & 1) ? 0 : 1;
            }
            Replay_stop();
            goto end;
        case 0:
        case 4:
        case 6:
        case 8:
            break;
        }
        if (Sys->unk_03B[0xCD] != 0) {
            ending_set();
            Sys->unk_000[2] = 4;
            Sys->unk_000[4] = 0;
            Sys->unk_000[3] = 0;
            Sys->unk_03B[0xD6] = (Sys->unk_03B[0xCB] & 1) ? 0 : 1;
            goto end;
        }
        if (Sys->unk_03B[0xCB] == 3 || Sys->unk_033[3] != 0) {
            if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
                Sys->unk_000[2] = 5;
                Sys->unk_000[3] = 0;
            } else {
                Sys->unk_000[2] = 3;
                Sys->unk_000[3] = 4;
            }
            Sys->unk_000[4] = 0;
            Sys->unk_13F[6] = 0;
            goto end;
        }
        Sys->unk_000[3] += 1;
        Sys->unk_000[4] = 0;
        Sys->unk_03B[0xD6] = (Sys->unk_03B[0xCB] & 1) ? 0 : 1;
        if (Sys->unk_03B[0xE3] != 0) {
            if (Sys->unk_03B[0xD5] == 0) {
                if (Sys->unk_03B[0xD6] == 0) {
                    p1->unk_54B[0] |= 0x20;
                } else {
                    p2->unk_54B[0] |= 0x20;
                }
                c = Sys->unk_03B[0xC8];
                if (c != 0) {
                    if ((s8)c == 1) {
                        player_work[0].unk_54B[0] |= 0x40;
                    } else {
                        player_work[1].unk_54B[0] |= 0x40;
                    }
                }
            }
        } else if (Sys->unk_03B[0xD5] == 0) {
            if (Sys->unk_03B[0xD6] == 0) {
                p1->unk_518[0x17] += 1;
            } else {
                p2->unk_518[0x17] += 1;
            }
        }
        if (Sys->unk_03B[0xD5] != 0 || player_work[Sys->unk_03B[0xD6]].is_cpu != 0 || Sys->unk_13F[7] == 0) {
            Sys->unk_13F[6] = 0;
        }
        Sys->unk_03B[0xE3] = 0;
        next_stage_set(&player_work[Sys->unk_03B[0xD6]]);
        if (Sys->unk_03B[0xC8] != 0 && Sys->unk_03B[0x1E] == 0) {
            load_player_face(1 << (1 - Sys->unk_03B[0xD6]));
        }
        if (Sys->unk_13F[9] != 0) {
            Sys->unk_000[3] = 4;
            Sys->unk_000[4] = 0;
        }
        goto end;
    }
    Sys->unk_000[4] = 1;
    Sys->unk_03B[0xC6] += 1;
    if (Sys->unk_03B[0x13] == 1) {
        if ((p1->unk_518[0x24] + p2->unk_518[0x24]) == ((Sys->unk_126[4] * 2) - 2)) {
            Sys->unk_03B[0xD9] = 1;
            goto block_31;
        }
    } else if ((p1->unk_518[0x16] == (p1->unk_518[0x15] - 1)) && (p2->unk_518[0x16] == (p2->unk_518[0x15] - 1))) {
        Sys->unk_03B[0xD9] = 1;
block_31:;
    }
    w = player_work;
    for (i = 0; i < 2; i++) {
        if (Sys->unk_03B[0xB] != 1) {
            *(s16 *)&w->unk_518[0x1C] = w->sp_gauge;
            if (Sys->unk_03B[0xD6] == i) {
                *(s16 *)&w->unk_518[0x1E] = w->vital;
                *(s16 *)&w->unk_518[0x26] = recover_hp_calc();
            } else {
                *(s16 *)&w->unk_518[0x1E] = w->vital_max;
                *(s16 *)&w->unk_518[0x26] = 0;
            }
        }
        Player_work_init(i);
        w++;
    }
    flCompact();
    if (Sys->unk_03B[0xD6] == -1) {
        load_cpy_player(&player_work[0]);
        load_tex_player(&player_work[0]);
        load_player(&player_work[1]);
    } else if (Sys->unk_03B[0xD6] == 0) {
        load_cpy_player(&player_work[1]);
        load_tex_player(&player_work[1]);
    } else {
        load_cpy_player(&player_work[0]);
        load_tex_player(&player_work[0]);
    }
    sdPlVoiceLoadN();
    round_end_nando();
    reload_flag = 8;
    screen_fade_set(0, 0x20, 5);
    }
end:;
}


M2C_UNK SurvivalClearDemo();
M2C_UNK WinDemo();
void clear_demo();
void clear_demo(void) {
    if (Sys->unk_03B[0xB] == 1) {
        SurvivalClearDemo();
        return;
    }
    WinDemo();
}

void boss_demo(void);
void boss_demo(void) {
    PLW *temp_a0;
    s8 *temp_a3;
    s8 temp_a1;
    s8 temp_a2;

    temp_a1 = Sys->unk_000[4];
    temp_a3 = &Sys->unk_000[4];
    switch (temp_a1) {
    case 0x0:
        if (Dm20_01_set(0x63, temp_a1, Sys, temp_a3) != 0) {
            Sys->unk_000[4] += 1;
            return;
        }
        break;
    case 0x1:
        if (Dm22_set(0x63, temp_a1, Sys, temp_a3) != 0) {
            Sys->unk_000[4] += 1;
            return;
        }
        break;
    case 0x2:
        if (Sys->unk_03B[0xE4] > 1) {
            Sys->unk_000[4] += 1;
            return;
        }
        Sys->unk_000[4] = 0x63;
        return;
    case 0x3:
        if (Dm23_set(0x63, temp_a1, Sys, temp_a3) != 0) {
            Sys->unk_000[4] += 1;
        case 0x4:
            if (Sys->unk_03B[0xE4] == 2) {
                if (Dm24_set() == 0) {
                    break;
                }
                goto block_20;
            } else if (Dm25_set() != 0) {
            case 0x63:
block_20:
                temp_a2 = Sys->unk_03B[0xD6];
                temp_a0 = &player_work[temp_a2];
                temp_a0->unk_518[0xC] = 0;
                temp_a0->unk_518[0xD] = 1;
                temp_a0->unk_518[0xE] = 2;
                Work_init_all(temp_a0, temp_a2 * 0x5D0, temp_a2 * 0x1F);
                Sys->unk_000[3] = 0;
                Sys->unk_000[4] = 0;
                Sys->unk_000[5] = 0;
                M2C_FIELD(Sys, s16 *, 0xE) = 0;
                M2C_FIELD(Sys, s16 *, 0x10) = 0;
                M2C_FIELD(Sys, s16 *, 0x12) = 0;
                Sys->unk_000[0x2E] = 1;
            }
        }
        break;
    }
}

void replay_save(void) {
    VersusResult();
}

void replay_resave(void) {
    ReplayResult();
}

void ToSelect();
void draw_net_mode();
extern s8 COM_R_No_5;
s32 rebattle_check(void);
extern u8 CCType;
void net_wait(void);
void net_wait(void) {
    switch (rebattle_check()) {
    case 0:
        break;
    case 1:
        COM_R_No_5 = 0;
        ToSelect();
        break;
    case 3:
        return;
    case 4:
        if (CCType != 0) {
            COM_R_No_5 = 0;
            Sys->unk_000[2] = 5;
            Sys->unk_000[3] = 0;
            Sys->unk_000[4] = 0;
            Sys->unk_000[5] = 0;
            Sys->unk_000[6] = 0;
            Sys->unk_000[7] = 0;
            if (Sys->unk_03B[0x1E] != 0) {
                load_req(0x16);
            }
        } else {
            Sys->unk_030 = -0x80;
            Sys->unk_000[0] = 3;
            Sys->unk_000[1] = 7;
            Sys->unk_000[3] = 2;
            Sys->unk_000[4] = 2;
            Sys->unk_000[5] = 0;
            Sys->unk_000[6] = 0;
            Sys->unk_000[7] = 0;
            M2C_FIELD(Sys, s16 *, 8) = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            M2C_FIELD(Sys, s16 *, 0xC) = 0;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
        }
        break;
    }
    Work_move(5);
    Work_move(3);
    GameTransSet((s32 *) draw_net_mode);
}

void turbo_init();
void round_work_init(void) {
    M2C_FIELD(Sys, s16 *, 0x11C) = 0;
    Sys->unk_03B[0xE0] = 0;
    Sys->unk_03B[0xE9] = 0;
    Sys->unk_125 = 0;
    Sys->unk_126[0] = 0;
    Sys->unk_126[1] = 0;
    Sys->unk_03B[0xDA] = 0;
    Sys->unk_03B[0xCC] = 0;
    Sys->unk_13B = 0;
    Sys->unk_13C[0] = 0;
    Sys->unk_13C[1] = 0;
    M2C_FIELD(Sys, s32 *, 0x120) = 0;
    round_timer_set();
    round_timer_type_set();
    if (Sys->unk_033[6] < 2) {
        M2C_FIELD(Sys, s16 *, 0x10E) = 0;
    }
    turbo_init();
    player_work->disp_on = 0;
    player_work->unk_17C[4] = 0;
    player_work[1].disp_on = 0;
    player_work[1].unk_17C[4] = 0;
}

static s32 body_score_sub(void) {
    s32 var_s0;

    var_s0 = 0;
    if (Sys->unk_03B[0xB] == 1) {
        pl_hp_recover();
    } else {
        if (Game_demo_cut() != 0) {
            var_s0 = 1;
        }
    }
    return var_s0;
}

extern M2C_UNK round_timer_tbl;

static void round_timer_set(void) {
    M2C_FIELD(Sys, s16 *, 0x10E) = *(s16 *)((u8 *)&round_timer_tbl + Sys->unk_033[5] * 2);
}

extern M2C_UNK round_timer_type_tbl;

static void round_timer_type_set(void) {
    M2C_FIELD(Sys, s16 *, 0x10C) = *(s16 *)((u8 *)&round_timer_type_tbl + Sys->unk_033[6] * 2);
}

s16 round_timer_calc(void);
s16 round_timer_calc(void) {
#pragma divbyzerocheck on
    s32 n;
    s32 i;
    n = M2C_FIELD(Sys, s16 *, 0x10E) * 10 - 1;
    i = M2C_FIELD(Sys, s8 *, 0x38);
    return (n / ((s16 *)&round_timer_tbl)[i]) % 10;
}
#pragma divbyzerocheck off

M2C_UNK Hitck_move(M2C_UNK);
M2C_UNK ScrollMainMove();
void camera_move(s32 type);
M2C_UNK check();
M2C_UNK oshi_move();
M2C_UNK player_move();
M2C_UNK plt_move();
M2C_UNK stage_set_move();
static void game_move_sub(void) {
    s8 temp_v0;

    Sys->unk_03B[0xE9] = 0;
    if (Sys->unk_125 != 0) {
        temp_v0 = Sys->unk_126[0] - 1;
        Sys->unk_126[0] = temp_v0;
        if ((s8) temp_v0 == 0) {
            Sys->unk_125 -= 1;
            Sys->unk_126[0] = Sys->unk_126[1];
        } else {
            Sys->unk_03B[0xE9] = 1;
        }
    }
    player_move();
    if (Sys->unk_03B[0xE9] == 0) {
        oshi_move();
        check();
        plt_move();
        ScrollMainMove();
        camera_move(1);
        fog_move();
        if (((u8) player_work->super_freeze | (u8) player_work[1].super_freeze) == 0) {
            stage_set_move();
            Hitck_move(0x80);
            Work_move(1);
            Work_move(4);
            Work_move(7);
        }
        Work_move(0);
        Work_move(3);
    }
    Work_move(2);
    Work_move(5);
    Work_move(6);
    suv_disp_timer();
    SerifuMove();
}

M2C_UNK Hitck_trans(M2C_UNK);
M2C_UNK Player_trans();
s32 WorkStackSort();
M2C_UNK Work_trans(M2C_UNK);
static s32 game_sort_sub(void) {
    WorkStackClear();
    Player_trans();
    Hitck_trans(0x80);
    Work_trans(0);
    Work_trans(1);
    Work_trans(2);
    Work_trans(3);
    Work_trans(4);
    return WorkStackSort();
}

static void game_round_end_ck(void) {
    s16 temp_v1;
    s16 temp_v1_2;

    if ((Sys->unk_033[6] != 3) && (M2C_FIELD(Sys, s16 *, 0x11C) == 0) && (((u8) player_work->super_freeze | (u8) player_work[1].super_freeze) == 0)) {
        temp_v1 = M2C_FIELD(Sys, s16 *, 0x10E) - 1;
        M2C_FIELD(Sys, s16 *, 0x10E) = temp_v1;
        if ((s16) temp_v1 < 0) {
            round_timer_set();
            temp_v1_2 = M2C_FIELD(Sys, s16 *, 0x10C) - 1;
            M2C_FIELD(Sys, s16 *, 0x10C) = temp_v1_2;
            if ((s16) temp_v1_2 < 0) {
                Sys->unk_03B[0xCC] = 1;
                Sys->unk_13B = 1;
                M2C_FIELD(Sys, s16 *, 0x10C) = 0;
                M2C_FIELD(Sys, s16 *, 0x10E) = 0;
            }
        }
    }
    M2C_FIELD(Sys, s32 *, 0x15C) = (s32) (M2C_FIELD(Sys, s32 *, 0x15C) + 1);
    if (M2C_FIELD(Sys, s32 *, 0x15C) < 0) {
        M2C_FIELD(Sys, s32 *, 0x15C) = 0x7FFFFFFF;
    }
    if ((player_work->vital < 0) || (player_work[1].vital < 0)) {
        Sys->unk_03B[0xCC] = 1;
        Sys->unk_13E = 1;
    }
}

static void stage_clr_check(PLW *arg0, void *arg1);
static void round_win_cnt_up(void *arg0);
M2C_UNK game_round_next(void) {
#pragma divbyzerocheck on
    PLW *p1;
    PLW *p2;
    s32 r1;
    s32 r2;
    s16 v2;

    p1 = &player_work[0];
    p2 = &player_work[1];
    r1 = player_work[0].vital * 100 / player_work[0].vital_max;
    v2 = p2->vital;
    r2 = v2 * 100 / p2->vital_max;
    if (player_work[0].vital < 0) {
        r1 = -1;
    }
    if (v2 < 0) {
        r2 = -1;
    }
    if (p1->vital < 0 && v2 < 0) {
        p1->unk_17C[4] = -1;
        p2->unk_17C[4] = -1;
        Sys->unk_03B[0xD6] = -1;
        Sys->unk_13F[4] = 1;
    } else if (r1 == r2) {
        p1->unk_17C[4] = -1;
        p2->unk_17C[4] = -1;
        Sys->unk_03B[0xD6] = -1;
        Sys->unk_13F[4] = 2;
    } else {
        if (r2 < r1) {
            p1->unk_17C[4] = 1;
            p2->unk_17C[4] = 2;
            Sys->unk_03B[0xD6] = 0;
        } else {
            p1->unk_17C[4] = 2;
            p2->unk_17C[4] = 1;
            Sys->unk_03B[0xD6] = 1;
        }
        if (Sys->unk_13B != 0) {
            Sys->unk_13F[4] = 3;
        } else {
            Sys->unk_13F[4] = 0;
        }
    }
    Sys->unk_13F[7] = 0;
    if (Sys->unk_03B[0xD6] != 0) {
        round_win_cnt_up(p2);
        stage_clr_check(p1, p2);
    }
    if (Sys->unk_03B[0xD6] != 1) {
        round_win_cnt_up(p1);
        stage_clr_check(p2, p1);
    }
    switch (Sys->unk_03B[0xB]) {
    case 0:
        if (Sys->unk_03B[0xD5] != 0) {
            if (Sys->unk_03B[0xC8] == 1) {
                player_work[0].unk_4D2[9]++;
                if (player_work[0].unk_4D2[9] > 99) {
                    player_work[0].unk_4D2[9] = 99;
                }
            } else if (Sys->unk_03B[0xC8] == 2) {
                player_work[1].unk_4D2[9]++;
                if (player_work[1].unk_4D2[9] > 99) {
                    player_work[1].unk_4D2[9] = 99;
                }
            }
        }
        break;
    case 2:
        if (M2C_FIELD(Sys, s8 *, 0x163) > 0x62) {
            break;
        }
    case 5:
        if (Sys->unk_03B[0xC8] == 1) {
            player_work[0].unk_4D2[9]++;
            if (player_work[0].unk_4D2[9] > 99) {
                player_work[0].unk_4D2[9] = 99;
            }
        } else if (Sys->unk_03B[0xC8] == 2) {
            player_work[1].unk_4D2[9]++;
            if (player_work[1].unk_4D2[9] > 99) {
                player_work[1].unk_4D2[9] = 99;
            }
        }
        break;
    case 1:
        if (Sys->unk_03B[0xC8] == 1) {
            player_work[0].surv_wins++;
            if (player_work[0].surv_wins > 999) {
                player_work[0].surv_wins = 999;
            }
        } else if (Sys->unk_03B[0xC8] == 2) {
            player_work[1].surv_wins++;
            if (player_work[1].surv_wins > 999) {
                player_work[1].surv_wins = 999;
            }
        }
        break;
    }
    if (Sys->unk_03B[0xD6] != -1) {
        round_end_nando();
    }
    if (Sys->unk_03B[0xCB] == 0) {
        if (Sys->unk_03B[0xD6] == 0) {
            load_req_player(p2, p2->chr_id, 1);
        } else {
            load_req_player(p1, p1->chr_id, 1);
        }
    } else if (Sys->unk_03B[0x1E] != 0) {
        switch (Sys->unk_03B[0xB]) {
        case 0:
        case 5:
            load_req(8);
            load_req(0x16);
            load_req_win_message();
            break;
        case 1:
            load_req(0x31);
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
            break;
        }
    }
}
#pragma divbyzerocheck off

void BossBattleCheck(void);
static void next_demo_ck(void) {
    s32 idx;
    s8 *q;
    PLW **o;
    PLW *op;
    s8 t;

    if (Sys->unk_03B[0xCB] == 0) return;
    if (Sys->unk_03B[0xB] == 1) {
        if ((Sys->unk_03B[0xC5] > 0x2E) && (Sys->unk_03B[0x13] == 0) && (Sys->unk_03B[0xC8] != 0)) {
            Sys->unk_03B[0xCD] = 1;
        }
        return;
    }
    BossBattleCheck();
    if (Sys->unk_13F[9] != 0) return;
    if (Sys->unk_03B[0xE3] != 0) return;
    if ((Sys->unk_03B[0xD5] == 0) && (Sys->unk_03B[0xC8] != 0) && (Sys->unk_03B[0xC5] > 3)) {
        Sys->unk_03B[0xCD] = 1;
    }
    Sys->unk_13F[0] = Sys->unk_03B[0xD6];
    Sys->unk_03B[0xCE] = 0;
    idx = Sys->unk_03B[0xD6] * 0x5D0;
    q = (s8 *)&player_work->unk_54B + idx;
    o = (PLW **)((u8 *)&player_work->opp + idx);
    op = *o;
    if (*q & 2) {
        t = op->unk_518[4];
        switch (t) {
        case 0xD: Sys->unk_03B[0xCE] = 1; break;
        case 0x19: Sys->unk_03B[0xCE] = 2; break;
        case 0x2D: Sys->unk_03B[0xCE] = 3; break;
        case 0x2E: Sys->unk_03B[0xCE] = 4; break;
        }
    }
}

static void pl_hp_recover(void) {
    s32 i;
    s32 max;
    PLW *wk;
    s8 mode;

    wk = player_work;
    for (i = 0; i < 2; i++, wk++) {
        mode = Sys->unk_03B[0xB];
        if (mode == 1 && wk->is_cpu != 0) {
            continue;
        }
        if (mode == 2 || mode == 7) {
            max = *(s16 *)&wk->unk_518[0];
        } else {
            max = wk->vital_max;
        }
        if (*(s16 *)&wk->unk_518[0x26] != 0) {
            if (wk->vital != max) {
                wk->vital += 100;
                *(s16 *)&wk->unk_518[0x26] -= 100;
                if (Sys->unk_03B[0xB] != 5 && *(s16 *)&wk->unk_518[0x26] < 0) {
                    *(s16 *)&wk->unk_518[0x26] = 0;
                }
                if (max < wk->vital) {
                    wk->vital = max;
                    *(s16 *)&wk->unk_518[0x26] = 0;
                }
            } else {
                *(s16 *)&wk->unk_518[0x26] = 0;
            }
        }
    }
}

s32 recover_hp_calc(void) {
#pragma divbyzerocheck on
    SYS *s = Sys;
    s32 t;
    s32 r;
    if (s->unk_033[6] == 3) {
        return 1600;
    }
    if (*(s16 *)((u8 *)s + 0x10C) >= 0) { t = (s16)((*(s16 *)((u8 *)s + 0x10C) + 1) * 300 / (*(s16 *)((u8 *)&round_timer_type_tbl + s->unk_033[6] * 2) + 1) / 10); } else { t = 0; }
    r = t * 4;
    r += t;
    return (s16)((r + r * 4) * 4);
}
#pragma divbyzerocheck off

extern s16 bonus_pts_tbl__1051[4];
static s32 recover_hp_calc_s(PLW *wk) {
    SYS *s = Sys;
    s32 t;
    s32 m;
    s32 pts;
    s32 c;
    s32 n;
    s32 a;

    if (s->unk_033[6] == 3) {
        return 0;
    }
    if (*(s16 *)((u8 *)s + 0x10C) >= 0) {
        t = (s32)(10.0f * ((2.0f * (f32)*(s16 *)((u8 *)s + 0x10C)) / (f32)*(s16 *)((u8 *)&round_timer_type_tbl + s->unk_033[6] * 2)));
    } else {
        t = 0;
    }
    t = (s16)t;
    c = wk->unk_518[0x17];
    m = c * 5;
    m = (s16)(100 - m);
    if (m < 10) {
        m = 10;
    }
    pts = t * 100;
    a = m * 100;
    a = pts + a;
    pts = (s16)((s16)a + bonus_pts_tbl__1051[*((s8 *)s + 0x1E0) & 3]);
    if (s->unk_03B[0x13] == 1) {
        n = c + 1;
        if (n % 50 == 0) {
            pts = (s16)(pts + (s16)((s16)pts / 2));
        } else if (n % 10 == 0) {
            pts = (s16)(pts + (s16)((s16)pts / 5));
        }
    }
    return pts;
}

static void complete_check();
static void stage_clr_check(PLW *arg0, void *arg1) {
    s32 temp_a2;
    s32 temp_a2_3;
    s8 temp_a2_2;

    if (Sys->unk_03B[0xB] == 1) {
        Sys->unk_03B[0xCB] |= M2C_FIELD(arg1, s8 *, 0x4D8);
        Sys->unk_03B[0xC8] &= ~M2C_FIELD(arg0, s8 *, 0x4D8);
        return;
    }
    if (Sys->unk_03B[0x13] == 1) {
        if (M2C_FIELD(arg1, s8 *, 0x53C) == Sys->unk_126[4]) {
            Sys->unk_03B[0xCB] |= M2C_FIELD(arg1, s8 *, 0x4D8);
            temp_a2 = ~M2C_FIELD(arg0, s8 *, 0x4D8);
            Sys->unk_03B[0xC8] &= temp_a2;
            complete_check(arg1);
        }
    } else {
        temp_a2_2 = arg0->unk_518[0x16];
        if (temp_a2_2 == (M2C_FIELD(arg0, s8 *, 0x52D) - 1)) {
            Sys->unk_03B[0xCB] |= M2C_FIELD(arg1, s8 *, 0x4D8);
            temp_a2_3 = ~M2C_FIELD(arg0, s8 *, 0x4D8);
            Sys->unk_03B[0xC8] &= temp_a2_3;
            complete_check(arg1);
            return;
        }
        arg0->unk_518[0x16] = (s8) (temp_a2_2 + 1);
        arg0->chr_id = arg0->unk_518[0x51C-0x518 + arg0->unk_518[0xC + arg0->unk_518[0x16]]];
        M2C_FIELD(arg0, s8 *, 0x564) = arg0->unk_518[0x520-0x518 + arg0->unk_518[0xC + arg0->unk_518[0x16]]];
        M2C_FIELD(arg0, s8 *, 0x565) = arg0->unk_518[0x528-0x518 + arg0->unk_518[0xC + arg0->unk_518[0x16]]];
    }
}

static void round_win_cnt_up(void *arg0) {
    struct { s8 p[0x53c]; s8 v; } *fa_arg0_53C;

    fa_arg0_53C = (void *)arg0;
    if (Sys->unk_03B[0x13] == 1) {
        fa_arg0_53C->v++;
        if (fa_arg0_53C->v > Sys->unk_126[4]) {
            fa_arg0_53C->v = Sys->unk_126[4] + 1;
        }
    }
}

static void complete_check(void *arg0) {

    if (Sys->unk_03B[0x13] != 1) {
        if (M2C_FIELD(arg0, s8 *, 0x52E) == 0) {
            Sys->unk_13F[7] = 1;
            Sys->unk_13F[6] = Sys->unk_13F[6] + 1;
            goto block_5;
        }
    } else if (Sys->unk_03B[0xC6] == (Sys->unk_126[4] - 1)) {
        Sys->unk_13F[7] = 1;
        Sys->unk_13F[6] = Sys->unk_13F[6] + 1;
block_5:;
    }
}

void ToSelect(void) {
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Sys->unk_03B[0xC8] = 0;
    Sys->unk_000[0x2C] = 3;
    Sys->unk_03B[0xC9] = 3;
}

extern s8 result_flag;
void ToFileSelect();
void ToFileSelect(void) {
    result_flag = 0;
    Sys->unk_030 = -0x80;
    Sys->unk_000[0] = 3;
    Sys->unk_000[1] = 7;
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
}

void ToFileSelect2();
void ToFileSelect2(void) {
    result_flag = 1;
    Sys->unk_030 = -0x80;
    Sys->unk_000[0] = 3;
    Sys->unk_000[1] = 7;
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
}

void ToReplayResult();
void ToReplayResult(void) {
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    M2C_FIELD(Sys, s16 *, 0x16) = 0;
    Sys->unk_13F[1] = 0;
    Replay_stop();
    Sys->unk_000[3] = 8;
    Sys->unk_000[4] = 0;
}

void turbo_init();
void turbo_init(void) {
    s8 temp_a0;

    Sys->unk_03B[0xDD] = 0;
    Sys->unk_03B[0xDB] = 1;
    Sys->unk_03B[0xDF] = 0;
    temp_a0 = Sys->unk_03B[0xDC];
    if (temp_a0 != 0) {
        Sys->unk_03B[0xDF] = 9 - temp_a0;
    }
    Sys->unk_03B[0xDE] = Sys->unk_03B[0xDF];
}

static void turbo_check(void) {
    s8 temp_v1;

    Sys->unk_03B[0xDD] = 0;
    Sys->unk_03B[0xDB] = 1;
    if (Sys->unk_03B[0xDC] != 0) {
        temp_v1 = Sys->unk_03B[0xDE] - 1;
        Sys->unk_03B[0xDE] = temp_v1;
        if ((s8) temp_v1 == 0) {
            Sys->unk_03B[0xDE] = Sys->unk_03B[0xDF];
            Sys->unk_03B[0xDD] = 1;
            Sys->unk_03B[0xDB] = 0;
        }
    }
}

s32 player_face_type_check(s32 arg0, u32 arg1);
s32 Pl_color_set(s32 arg0, s32 arg1);
extern s8 stage_seq_tbl[];
extern s8 Groove_seq_work[][5];
extern s8 Groove_seq_work2[][5];
extern s8 Enemy_seq_work[][5][3];
extern s8 Enemy_seq_work2[][5][3];
extern s8 level_rnd_tbl__1155[];
void next_stage_set(PLW *wk);
void next_stage_set(PLW *wk) {
    PLW *em;
    s32 cnt;
    u32 r;
    s32 lv;
    s32 i;
    s8 *p;
    s32 j;
    s8 m;
    s8 f;

    m = Sys->unk_03B[0xB];
    if (m == 1) {
        suv_stage_set(wk);
        return;
    }
    if (m == 3) {
        stage_type = 0xA;
        return;
    }
    if ((Sys->unk_000[1] != 1 || Sys->unk_000[2] != 1) && wk->is_cpu != 0) {
        return;
    }
    em = wk->opp;
    cnt = 0;
    r = Rnd() % 3U;
    lv = wk->unk_518[0x17];
    CpuHereCheck(wk);
    if (Sys->unk_03B[0xE3] != 0) {
        return;
    }
    if (lv < 5) {
    stage_type = stage_seq_tbl[lv + (u8)wk->unk_518[0x20] * 5];
    if (wk->unk_518[2] == 0) {
        em->unk_518[0x14] = Groove_seq_work[wk->slot][lv];
    } else {
        em->unk_518[0x14] = Groove_seq_work2[wk->slot][lv];
    }
    em->unk_518[0x25] = player_face_type_check(em->slot, em->unk_518[0x14]);
    for (i = 0; i < 3; i++) {
        if (wk->unk_518[2] == 0) {
            em->unk_518[4 + i] = Enemy_seq_work[wk->slot][lv][i];
        } else {
            em->unk_518[4 + i] = Enemy_seq_work2[wk->slot][lv][i];
        }
        em->unk_518[0xC + i] = i;
        em->unk_518[8 + i] = 0;
        if (em->unk_518[4 + i] != -1) {
            cnt++;
        }
    }
    p = &level_rnd_tbl__1155[r * 3];
    em->unk_518[0x15] = cnt;
    for (j = 0; j < 3; j++) {
        switch (cnt) {
        case 3:
            em->unk_518[0x10 + j] = p[0];
            break;
        case 2:
            em->unk_518[0x10 + j] = p[9];
            break;
        default:
        case 1:
            if (j == 0) {
                em->unk_518[0x10 + j] = 3;
            } else {
                em->unk_518[0x10 + j] = -1;
            }
            break;
        }
        if (Sys->unk_03B[0x13] != 0) {
            em->unk_518[0x10 + j] = 1;
        }
        em->unk_518[8 + j] = Pl_color_set(em->slot, j);
        p++;
    }
    if (wk->unk_518[2] == 0) {
        if (lv == 4) {
            f = wk->unk_54B[0];
            if (!(f & 4)) {
                if (f & 1) {
                    if (f & 0x40) {
                        wk->unk_54B[0] = f | 4;
                        M2C_FIELD(Sys, s8 *, 0x15A) = 1;
                    }
                } else {
                    wk->unk_54B[0] = f | 4;
                    M2C_FIELD(Sys, s8 *, 0x15A) = 1;
                }
            }
        }
    } else if (Sys->unk_03B[0x13] == 2) {
        if (lv == 4) {
            stage_type = 9;
        } else {
            stage_type = 8;
        }
    } else if (em->unk_518[4] == 0x2D || em->unk_518[4] == 0x2E) {
        stage_type = 9;
    } else {
        stage_type = 8;
    }
    } else {
        BossBattleSet(wk);
    }
}

static void easy_boss_sel(void) {
    Sys->unk_13F[0xA] = 0;
}

s32 player_face_type_check(s32 arg0, u32 arg1) {
    s8 temp_v1;
    s32 p;
    s32 idx;

    switch (arg1) {
    case 0:
    case 1:
    case 2:
        return 0;
    case 3:
    case 4:
    case 5:
        return 1;
    case 6:
    case 7:
        p = (s32)Sys;
        p = p;
        idx = arg0 * 2;
        temp_v1 = *(s8 *)(arg1 + (idx + p) + 0x1D6);
        if ((temp_v1 >= 3) && (temp_v1 < 6)) {
            return 1;
        }
        break;
    default:
        break;
    }
    return 0;
}

/* order-select state at PLW+0x490 (oder_sel_sub 0x195370) */
typedef struct {
    s8 step;
    s8 wait;
    s8 sel[4];
    s8 ord[4];
    s8 n;
    s8 max;
    s16 time;
} OderWork;
void oder_sel_sub(PLW *);
static void oder_select(void) {
    s32 uninit_a1;
    s16 temp_v1;
    s8 temp_a0;

    M2C_FIELD(Sys, s16 *, 0x16) = 0;
    temp_a0 = Sys->unk_000[5];
    switch (temp_a0) {                              /* irregular */
    case 0:
        oder_sel_sub(player_work);
        oder_sel_sub(&player_work[1]);
        if (Sys->unk_000[6] == 3) {
            M2C_FIELD(Sys, s16 *, 0x12) = 0x3C;
            Sys->unk_000[5] += 1;
            break;
        }
        break;
    case 1:
        temp_v1 = M2C_FIELD(Sys, s16 *, 0x12) - 1;
        M2C_FIELD(Sys, s16 *, 0x12) = temp_v1;
        if ((s16) temp_v1 < 0) {
            Sys->unk_000[4] += 1;
        }
        break;
    }
}

void oder_sel_sub(PLW *wk) {
    s8 r;
    s8 i;
    s8 j;
    s32 bit;
    s8 st;

    st = ((OderWork *)&wk->em_mode_step)->step;
    switch (st) {
    case 0:
        if (Sys->unk_03B[0xB] == 7) {
            if (Sys->unk_03B[0x1E] != 0) {
                load_req_player(wk, wk->unk_518[4 + wk->unk_518[0xC]], 0);
            }
            Sys->unk_000[6] |= 1 << wk->slot;
            ((OderWork *)&wk->em_mode_step)->step = 3;
            goto finish;
        }
        ((OderWork *)&wk->em_mode_step)->step = st + 1;
        ((OderWork *)&wk->em_mode_step)->time = 0xB4;
        wk->unk_518[0xC] = 0;
        ((OderWork *)&wk->em_mode_step)->sel[0] = 0;
        wk->unk_518[0xD] = 1;
        ((OderWork *)&wk->em_mode_step)->sel[1] = 1;
        wk->unk_518[0xE] = 2;
        ((OderWork *)&wk->em_mode_step)->sel[2] = 2;
        ((OderWork *)&wk->em_mode_step)->n = 0;
        ((OderWork *)&wk->em_mode_step)->max = wk->unk_518[0x15];
        if ((Sys->unk_03B[0xB] == 0 && Sys->unk_03B[0x13] == 1) || (Sys->unk_03B[0xB] == 2 && Sys->unk_03B[0x13] == 1) || Sys->unk_03B[0xB] == 3) {
            if (Sys->unk_03B[0x1E] != 0) {
                load_req_player(wk, wk->unk_518[4], 0);
            }
            goto finish;
        }
        bit = 1 << wk->slot;
        if ((Sys->unk_03B[0xC8] & bit) && wk->unk_518[0x15] != 1) {
            if (Sys->unk_03B[0xB] != 2) {
                break;
            }
            if (wk->is_cpu == 0) {
                break;
            }
        }
        M2C_FIELD(Sys, s16 *, 0x16) |= bit;
        Dm03_set10(wk);
        CpSnd_cm_sd_Req((u8)(wk->slot + 0x78), 8);
        if (Sys->unk_03B[0x1E] != 0) {
            load_req_player(wk, wk->unk_518[4], 0);
        }
        goto finish;
    case 1:
        if (wk->psw_src[2] & 0x8000) {
            M2C_FIELD(Sys, s16 *, 0x16) |= 1 << wk->slot;
            Dm03_set10(wk);
            CpSnd_cm_sd_Req((u8)(wk->slot + 0x78), 8);
            if (Sys->unk_03B[0x1E] != 0 && ((OderWork *)&wk->em_mode_step)->n == 0) {
                load_req_player(wk, wk->unk_518[4], 0);
            }
            goto finish;
        }
        if (--((OderWork *)&wk->em_mode_step)->time >= 0 && ((OderWork *)&wk->em_mode_step)->n != ((OderWork *)&wk->em_mode_step)->max) {
            r = oder_shot_ck(wk);
            if (r < 0) {
                break;
            }
            if (((OderWork *)&wk->em_mode_step)->sel[(s8)r] < 0) {
                break;
            }
            CpSnd_cm_sd_Req((u8)(wk->slot + 0x78), 8);
            Dm03_set10(wk);
            ((OderWork *)&wk->em_mode_step)->step++;
            ((OderWork *)&wk->em_mode_step)->wait = 0x10;
            M2C_FIELD(Sys, s16 *, 0x16) |= 1 << wk->slot;
            if (Sys->unk_03B[0x1E] != 0 && ((OderWork *)&wk->em_mode_step)->n == 0) {
                load_req_player(wk, wk->unk_518[4 + (s8)r], 0);
            }
            ((OderWork *)&wk->em_mode_step)->ord[((OderWork *)&wk->em_mode_step)->n] = r;
            ((OderWork *)&wk->em_mode_step)->sel[(s8)r] = -1;
            ((OderWork *)&wk->em_mode_step)->n++;
            if (((OderWork *)&wk->em_mode_step)->n + 1 != ((OderWork *)&wk->em_mode_step)->max) {
                break;
            }
            for (j = 0, i = 0; i < ((OderWork *)&wk->em_mode_step)->max; i++) {
                if (((OderWork *)&wk->em_mode_step)->sel[i] >= 0) {
                    ((OderWork *)&wk->em_mode_step)->ord[((OderWork *)&wk->em_mode_step)->n + j] = ((OderWork *)&wk->em_mode_step)->sel[i];
                    j++;
                }
            }
            for (i = 0; i < ((OderWork *)&wk->em_mode_step)->max; i++) {
                wk->unk_518[0xC + i] = ((OderWork *)&wk->em_mode_step)->ord[i];
            }
            Sys->unk_000[6] |= 1 << wk->slot;
            ((OderWork *)&wk->em_mode_step)->step = 3;
            break;
        }
        if (Sys->unk_03B[0x1E] != 0 && ((OderWork *)&wk->em_mode_step)->time < 0 && ((OderWork *)&wk->em_mode_step)->n == 0) {
            load_req_player(wk, wk->unk_518[4], 0);
        }
    finish:
        for (j = 0, i = 0; i < ((OderWork *)&wk->em_mode_step)->max; i++) {
            if (((OderWork *)&wk->em_mode_step)->sel[i] >= 0) {
                ((OderWork *)&wk->em_mode_step)->ord[((OderWork *)&wk->em_mode_step)->n + j] = ((OderWork *)&wk->em_mode_step)->sel[i];
                j++;
            }
        }
        for (i = 0; i < ((OderWork *)&wk->em_mode_step)->max; i++) {
            wk->unk_518[0xC + i] = ((OderWork *)&wk->em_mode_step)->ord[i];
        }
        Sys->unk_000[6] |= 1 << wk->slot;
        ((OderWork *)&wk->em_mode_step)->step = 3;
        if (Sys->unk_03B[0xB] == 5) {
            com_load_set(1);
        }
        break;
    case 2:
        if (--((OderWork *)&wk->em_mode_step)->wait < 0) {
            ((OderWork *)&wk->em_mode_step)->step = 1;
            ((OderWork *)&wk->em_mode_step)->wait = 0;
        }
        break;
    case 3:
        break;
    }
}

static s32 oder_shot_ck();
static s32 oder_shot_ck(void *arg0) {
    s32 var_v0;
    u16 temp_a2;

    var_v0 = -1;
    if (M2C_FIELD(arg0, s8 *, 0x549) != 0) {
        return -1;
    }
    temp_a2 = *M2C_FIELD(arg0, u16 **, 0x4EC);
    if ((temp_a2 & BTN_LL) == BTN_LL) {
        return 0;
    }
    if ((temp_a2 & BTN_MM) == BTN_MM) {
        return 1;
    }
    if (((temp_a2 & BTN_HH) == BTN_HH) && (M2C_FIELD(arg0, s8 *, 0x52D) == 3)) {
        var_v0 = 2;
    }
    return var_v0;
}

static s32 pl_color_ck(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Pl_color_set(s32 arg0, s32 arg1) {
    s32 col;
    s32 n;

    col = player_work[arg0].unk_518[arg1 + 4];
    if (col == -1) {
        return 0;
    }
    n = 0;
    if (pl_color_ck(arg0, arg1, col, 0) != 0) {
        do {
            n++;
            if (Sys->unk_03B[0xC8] & (1 << arg0)) {
                n %= 9;
            } else {
                n &= 7;
            }
        } while (pl_color_ck(arg0, arg1, col, n) != 0);
    }
    return n & 0xFF;
}

static s32 pl_color_ck(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 side = arg0 ^ 1;
    s32 i = 0;
    u8 *p;

    if (0 < arg1) {
        p = (u8 *)&player_work[arg0];
        do {
            if (arg2 == *(s8 *)(p + 0x51c) && arg3 == *(s8 *)(p + 0x520)) {
                return 0xFF;
            }
            i++;
            p++;
        } while (i < arg1);
    }
    p = (u8 *)&player_work[side];
    arg0 = 0;
    do {
        if (arg2 == *(s8 *)(p + 0x51c) && arg3 == *(s8 *)(p + 0x520)) {
            return 0xFF;
        }
        arg0++;
        p++;
    } while (arg0 < 3);
    return 0;
}

extern u8 draw_game[];
void PlDemoMove();
void PlDemoMove(void) {
    nando_move();
    game_move_sub();
    game_sort_sub();
    GameTransSet((void *)draw_game);
}

extern CS_OPTION_WORK CS_Option_Work;
static void ending_set(void);
static void ending_set(void) {
    s32 i;
    PLW *opp;

    if (Sys->unk_03B[0xB] == 1) {
        Sys->unk_000[2] = 2;
        Sys->unk_000[3] = 3;
        Sys->unk_000[4] = 0;
        Sys->unk_03B[0xD6] = !(Sys->unk_03B[0xCB] & 1) ? 1 : 0;
        return;
    }
    Sys->unk_000[2] = 4;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_03B[0xD6] = !(Sys->unk_03B[0xCB] & 1) ? 1 : 0;
    Sys->unk_03B[0xCE] = 0;
    Sys->unk_13F[0] = Sys->unk_03B[0xD6];
    i = Sys->unk_03B[0xD6];
    opp = player_work[i].opp;
    if (!(player_work[i].unk_54B[0] & 2)) {
        return;
    }
    switch (opp->unk_518[4]) {
    case 13:
        Sys->unk_03B[0xCE] = 1;
        if (CS_Option_Work.unk_00[0xD] == 0) {
            M2C_FIELD(Sys, s8 *, 0x176) |= 1;
            if (CS_Option_Work.unk_40[0xF] != 0) {
                M2C_FIELD(Sys, s8 *, 0x176) |= 0x10;
            }
        }
        break;
    case 25:
        Sys->unk_03B[0xCE] = 2;
        if (CS_Option_Work.unk_00[0xD] == 0) {
            M2C_FIELD(Sys, s8 *, 0x176) |= 1;
            if (CS_Option_Work.unk_40[0xF] != 0) {
                M2C_FIELD(Sys, s8 *, 0x176) |= 0x10;
            }
        }
        break;
    case 45:
        Sys->unk_03B[0xCE] = 3;
        if (!(M2C_FIELD(Sys, s32 *, 0x168) & 0x2000)) {
            M2C_FIELD(Sys, s8 *, 0x176) |= 2;
        }
        if (CS_Option_Work.unk_40[0x10] == 0 && (M2C_FIELD(Sys, s32 *, 0x168) & 0x4000)) {
            M2C_FIELD(Sys, s8 *, 0x176) |= 4;
        }
        Sys->unk_13F[8] = 0x2D;
        break;
    case 46:
        Sys->unk_03B[0xCE] = 4;
        if (!(M2C_FIELD(Sys, s32 *, 0x168) & 0x4000)) {
            M2C_FIELD(Sys, s8 *, 0x176) |= 2;
        }
        if (CS_Option_Work.unk_40[0x10] == 0 && (M2C_FIELD(Sys, s32 *, 0x168) & 0x2000)) {
            M2C_FIELD(Sys, s8 *, 0x176) |= 4;
        }
        Sys->unk_13F[8] = 0x2E;
        break;
    }
}

extern s32 sprintf(char *, const char *, ...);
void GTrPrint(s16 x, s16 y, s32 col, char *fmt, ...);
extern char anon_1513_003CC0C0[];
extern char anon_1514[];
static void suv_disp_timer(void) {
    char buf[16];
    s32 frac;
    s32 rem;
    s32 t;
    s32 min;
    s32 sec;

    if (Sys->unk_03B[0xB] != 1 || screen_fade_ck() != 0 || Sys->unk_000[4] == 7 ||
        (Sys->unk_000[4] == 6 && Sys->unk_000[5] == 7)) {
        return;
    }
    t = *(s32 *)((u8 *)Sys + 0x15C);
    min = t / 3600;
    rem = t - min * 3600;
    sec = rem / 60;
    frac = (s32)(100.0f * ((f32)(rem - sec * 60) / 60.0f));
    if (min > 99) {
        min = 99;
        sec = 59;
        frac = 99;
    }
    sprintf(buf, anon_1513_003CC0C0, min, sec, frac);
    if (Sys->unk_000[0x2C] == 1) {
        GTrPrint(0x1B8, 0x194, 9, anon_1514, buf);
    } else {
        GTrPrint(0x40, 0x194, 9, anon_1514, buf);
    }
}

extern u8 EditColor[];
extern u8 PlayerName[];
M2C_UNK edit_player_set(PLW *wk) {
    u8 *name;
    u8 *col;
    s32 n;
    s32 c;
    s32 idx;

    n = wk->unk_518[0xC + wk->unk_518[0x16]];
    c = wk->unk_518[4 + n];
    if (wk->pal_id > 7) {
        switch (Sys->unk_03B[0xB]) {
        case 4:
        case 6:
        case 8:
            return;
        case 0:
        case 1:
        case 2:
        case 3:
            col = EditColor + (c << 5);
            name = PlayerName + (c * 8);
            break;
        case 7:
            idx = n + wk->slot * 3;
            col = ReplayWork.v_u8 + (idx << 5) + 0x32;
            name = ReplayWork.v_u8 + (idx * 8) + 0xF2;
            break;
        }
        memcpy((u8 *)Sys + (wk->slot << 5) + 0x184, col, 0x20);
        memcpy((u8 *)Sys + (wk->slot * 8) + 0x1C4, name, 8);
    }
}


M2C_UNK super_calc(PLW *, M2C_UNK);
static void pl_gauge_recover();
static void pl_gauge_recover(s32 arg0) {
    struct { s8 p[0x556]; s16 v; } *fa_temp_s0_556;
    PLW *temp_s0;
    s16 temp_v1;

    temp_s0 = &player_work[arg0];

    fa_temp_s0_556 = (void *)temp_s0;
    temp_v1 = fa_temp_s0_556->v;
    if (temp_v1 != 0) {
        fa_temp_s0_556->v = (s16) (temp_v1 - 1);
        return;
    }
    super_calc(temp_s0, 1);
    if (temp_s0->max_timer == 0) {
        sp_gauge_up(temp_s0);
    }
}

void training_check(void) {
    s32 i;
    PLW *var_s1;
    s8 temp_a2;
    s8 temp_v1;

    var_s1 = player_work;
    for (i = 0; i < 2; i++, var_s1++) {
        temp_a2 = M2C_FIELD(&Sys->unk_000[i], s8 *, 0x130);
        if (temp_a2 == 2) {
            if ((M2C_FIELD(Sys, s16 *, 0x11C) == 0) && (((u8) player_work->super_freeze | (u8) player_work[1].super_freeze) == 0)) {
                pl_gauge_recover(i);
            } else {
                goto block_6;
            }
        } else {
block_6:
            if (temp_a2 == 3) {
                temp_v1 = var_s1->groove;
                switch (temp_v1) {
                case GROOVE_NONE:
                    break;
                case GROOVE_C:
                    super_calc(var_s1, GROOVE_C_MAX);
                    break;
                case GROOVE_A:
                    if (var_s1->routine_1 == 0) {
                        if (var_s1->routine_2 != 8) {
                            goto block_13;
                        }
                    } else {
block_13:
                        super_calc(var_s1, GROOVE_A_MAX);
                        if (var_s1->oricom_timer > 1) {
                            var_s1->oricom_timer = var_s1->sp_gauge;
                            var_s1->cc_drain_timer = 3;
                        }
                    }
                    break;
                case GROOVE_P:
                    super_calc(var_s1, GROOVE_P_MAX);
                    break;
                case GROOVE_S:
                    if ((var_s1->vital >= 0) && (var_s1->sp_gauge != GROOVE_S_MAX)) {
                        super_calc(var_s1, GROOVE_S_MAX);
                        sp_gauge_up(var_s1);
                    }
                    break;
                case GROOVE_N:
                    if (var_s1->max_timer == 0) {
                        super_calc(var_s1, GROOVE_N_MAX);
                    } else if (var_s1->sp_gauge < GROOVE_N_MAX) {
                        var_s1->sp_gauge = GROOVE_N_MAX;
                        pl_gauge_max_sd((s32) var_s1);
                        pl_n_stock_sd(var_s1);
                    }
                    break;
                case GROOVE_K:
                    if ((var_s1->vital >= 0) && (var_s1->sp_gauge != GROOVE_K_MAX)) {
                        super_calc(var_s1, GROOVE_K_MAX);
                        sp_gauge_up(var_s1);
                    }
                    break;
                }
                var_s1->gauge_delay = 0;
            } else {
                var_s1->gauge_delay = 0;
            }
        }
    }
}
