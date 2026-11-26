#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 GameoverMainMove();
void game_over_main();
s32 GameMainMove();
void game_main();
s32 EndingMainMove();
void ending_main();
s32 ContinueMainMove();
void continue_main();

extern CS_PAUSE_WORK CS_Pause_Work;
M2C_UNK PlOverMove();
M2C_UNK sw_set();
extern void (*main_game_jmp__38[2])();
void MainGame();
void MainGame(void) {
    PlOverMove();
    if (CS_Pause_Work.unk_00 == 0) {
        sw_set();
    }
    if (CS_SoftResetCheck(1) == 0) {
        main_game_jmp__38[Sys->unk_000[1]]();
    }
}

static void make_enemy_tbl();
extern s32 CS_ResetStop;
extern SYS SystemWork;
void CS_GameConfigSet();
void sdStreamStopN();
void Player_work_init(s32);
void to_game_init(s32);
void game_root_init(void);
void game_root_init(void) {
    PLW *var_s1;
    SYS *var_a0;
    s32 var_s0;

    CS_ResetStop = 0;
    Sys->unk_000[1] += 1;
    Sys->unk_000[0x2E] = 1;
    Sys->unk_03B[0x1A] = 0;
    LoadReqKill();
    memset((s32) &SystemWork.unk_03B[0xC5], 0, 0x100);
    Work_init_all();
    Sys->unk_03B[0xD8] = 8;
    if (Sys->unk_031[0] == 1) {
        Sys->unk_03B[0xD8] = 0x14;
    }
    Sys->unk_03B[0xC9] = Sys->unk_000[0x2C];
    Sys->unk_000[0x26] = 0;
    Sys->unk_03B[0x1D] = 0;
    Sys->unk_03B[0x1F] = 0;
    CS_GameConfigSet();
    Palette_Init();
    Texture_Init();
    bg_set(0);
    sdStreamStopN();
    sdAllSoundOffN();
    Player_work_init(0);
    Player_work_init(1);
    if (Sys->unk_000[0x2C] & 1) {
        BossModeCk(player_work);
    }
    if (Sys->unk_000[0x2C] & 2) {
        BossModeCk(&player_work[1]);
    }
    var_a0 = Sys;
    if (var_a0->unk_03B[0xB] == 3) {
        var_a0->unk_136 = 1;
    }
    var_s1 = player_work;
    var_s0 = 0;
    do {
        var_s1->unk_518[0x20] = Rnd() & 7;
        var_s1->unk_518[0x21] = Rnd() & 7;
        var_s1->unk_518[0x22] = Rnd() & 7;
        if (Sys->unk_000[0x2C] & (1 << var_s0)) {
            var_a0 = (SYS *) var_s1;
            to_game_init((s32) var_a0);
        }
        var_s0 += 1;
        var_s1 += 1;
    } while (var_s0 < 2);
    make_enemy_tbl();
    nando_init();
    if (Sys->unk_03B[0xB] != 0) {
        Sys->unk_126[2] = 1;
    }
}

extern void (*gm_root_m_jmp__76[])();
void game_root_main();
void game_root_main(void) {
    gm_root_m_jmp__76[Sys->unk_000[2]]();
}

extern s8 stage_type;
M2C_UNK Replay_play_set();
M2C_UNK load_player_face();
void initialize(void);
void initialize(void) {
    Sys->unk_000[2] = 1;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Sys->unk_000[0x2E] = 1;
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
    player_work->unk_518[0xF] = -1;
    player_work[1].unk_518[0xC] = 0;
    player_work[1].unk_518[0xD] = 1;
    player_work[1].unk_518[0xE] = 2;
    player_work[1].unk_518[0xF] = -1;
    stage_type = 0;
    Work_init_all();
    Palette_Init();
    Texture_Init();
    Sys->unk_134[1] = 0;
    if (Sys->unk_03B[0xB] == 5) {
        Sys->unk_134[1] = 1;
    }
    CS_PauseInit();
    if (Sys->unk_03B[0xB] == 3) {
        stage_type = 0xA;
    }
    if (Sys->unk_03B[0xB] == 7) {
        Sys->unk_000[2] = 2;
        Replay_play_set();
        Sys->unk_000[0x2E] = 1;
        player_work->unk_548 = 0;
        player_work->unk_4C8[0x10] = 1;
        player_work[1].unk_548 = 1;
        player_work[1].unk_4C8[0x10] = 2;
        Sys->unk_03B[0xC9] = 0;
        load_sub(0);
        load_sub(2);
        load_sub(1);
        load_sub(0xB);
        load_sub(6);
        load_player_face(3);
    }
    if (Sys->unk_03B[0xB] == 0) {
        Sys->unk_03B[0x19] = Sys->unk_033[4];
    }
    nando_init();
    bg_set(0);
}

M2C_UNK EasySelectMainMove();
M2C_UNK SelectMainMove();
void select_main();
void select_main(void) {
    if (Sys->unk_126[2] != 0) {
        EasySelectMainMove();
        return;
    }
    SelectMainMove();
}

void game_main(void) {
    GameMainMove();
}

void continue_main(void) {
    ContinueMainMove();
}

void game_over_main(void) {
    GameoverMainMove();
}

void ending_main(void) {
    EndingMainMove();
}

void game_exit();
void game_exit(void) {
    Sys->unk_030 = 0x40;
    Sys->unk_000[0] = 1;
    Sys->unk_000[1] = 0;
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    Sys->unk_03B[0x1A] = 0;
    Work_init_all(0x40);
    bg_set(0);
}

static M2C_UNK make_enemy_tbl_sub(PLW *wk);
static void make_enemy_tbl(void) {
    make_enemy_tbl_sub(player_work);
    make_enemy_tbl_sub(&player_work[1]);
}

static s32 same_em_check(s32 em, s8 pl, s32 kind);
extern s8 Enemy_seq_work[][15];
extern s8 Enemy_seq_work2[][15];
extern s8 enemy_seq_tbl[];
extern s8 em_id_tbl__128[];
extern s8 Groove_seq_work[][5];
extern s8 Groove_seq_work2[][5];
static M2C_UNK make_enemy_tbl_sub(PLW *wk) {
    s32 k;
    s8 *p;
    s32 j;
    s32 i;
    s32 v;
    s8 id;
    s32 m;

    for (i = 0; i < 15; i++) {
        Enemy_seq_work[wk->unk_548][i] = enemy_seq_tbl[i + (u8)wk->unk_518[0x22] * 15];
        Enemy_seq_work2[wk->unk_548][i] = enemy_seq_tbl[i + (u8)wk->unk_518[0x22] * 15];
    }
    if (Sys->unk_03B[0x13] == 2) {
        for (i = 0; i < 15; i++) {
            Enemy_seq_work2[wk->unk_548][i] = 0x40;
        }
        p = (s8 *)Enemy_seq_work2;
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 3; k++) {
                if ((p + wk->unk_548 * 15)[k] != -1) {
                    if (k == 2) {
                        if (j == 4) {
                            v = ((u8)wk->unk_518[0x22] & 1) ? 0x2D : 0x2E;
                        } else {
                            v = em_id_tbl__128[0x28 + Rnd() % 6U];
                        }
                    } else {
                        v = em_id_tbl__128[Rnd() % 40U];
                    }
                    (p + wk->unk_548 * 15)[k] = v;
                }
            }
            p += 3;
        }
    } else {
        for (i = 0; i < 15; i++) {
            if (i % 3 != 0) {
                Enemy_seq_work2[wk->unk_548][i] = -1;
            } else {
                Enemy_seq_work2[wk->unk_548][i] = 0x40;
            }
        }
        Enemy_seq_work2[wk->unk_548][12] = ((u8)wk->unk_518[0x22] & 1) ? 0x2E : 0x2D;
        for (i = 0; i < 12; i++) {
            if (Enemy_seq_work2[wk->unk_548][i] != -1) {
                do {
                    id = same_em_check(em_id_tbl__128[0x28 + Rnd() % 6U], wk->unk_548, 1);
                } while (id < 0);
                Enemy_seq_work2[wk->unk_548][i] = id;
            }
        }
    }
    m = Sys->unk_03B[0x13];
    if (m == 0) {
        for (i = 0; i < 15; i++) {
            if (Enemy_seq_work[wk->unk_548][i] != -1) {
                Enemy_seq_work[wk->unk_548][i] = 0x40;
            }
        }
    } else if ((s8)m == 1) {
        for (i = 0; i < 15; i++) {
            if (i % 3 != 0) {
                Enemy_seq_work[wk->unk_548][i] = -1;
            } else {
                Enemy_seq_work[wk->unk_548][i] = 0x40;
            }
        }
    } else {
        for (i = 0; i < 15; i++) {
            Enemy_seq_work[wk->unk_548][i] = 0x40;
        }
    }
    for (i = 0; i < 15; i++) {
        if (Enemy_seq_work[wk->unk_548][i] != -1) {
            do {
                id = same_em_check(em_id_tbl__128[Rnd() % 40U], wk->unk_548, 0);
            } while (id < 0);
            Enemy_seq_work[wk->unk_548][i] = id;
        }
    }
    for (i = 0; i < 5; i++) {
        Groove_seq_work[wk->unk_548][i] = Rnd() % 6U;
    }
    for (i = 0; i < 5; i++) {
        Groove_seq_work2[wk->unk_548][i] = Rnd() % 6U;
    }
}

extern s8 Enemy_seq_work[][15];
extern s8 Enemy_seq_work2[][15];
static s32 same_em_check(s32 em, s8 pl, s32 kind) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if (kind == 0) {
            if ((s8)em == Enemy_seq_work[pl][i]) {
                return -1;
            }
        } else {
            if ((s8)em == Enemy_seq_work2[pl][i]) {
                return -1;
            }
        }
    }
    return em;
}
