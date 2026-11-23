#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 fptosi(f32);
extern f32 cam_w[];
s32 get_2d_pan(void *arg0);
s32 get_2d_pan(void *arg0) {
    s32 var_v1;

    var_v1 = (s16) fptosi((f32) M2C_FIELD(arg0, s16 *, 0x3E) -
                          (((384.0f * cam_w[0]) / 640.0f) - 192.0f));
    if (var_v1 < 0) {
        var_v1 = 0;
    }
    if ((s16) var_v1 > 0x17F) {
        var_v1 = 0x17F;
    }
    return var_v1 & 0xFFFF;
}

s32 get_2d_pan2(void *arg0);
s32 get_2d_pan2(void *arg0) {
    s16 x;

    x = (s16) fptosi(M2C_FIELD(arg0, f32 *, 0x30) - (((384.0f * cam_w[0]) / 640.0f) - 192.0f));
    if (x < 0) {
        x = 0;
    }
    if (x > 0x17F) {
        x = 0x17F;
    }
    return (x / 24) & 0xF;
}

M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 draw_dm00[];
extern void (*rank_demo_jmp__38[])();
void Ranking_demo();
void Ranking_demo(void) {
    rank_demo_jmp__38[Sys->unk_000[2]]();
    Work_move(5);
    GameTransSet((void *)draw_dm00);
}

void play_demo_work_set();
void load_req_player(s32, s32, s32);
void load_req(s32);
void Palette_Init();
void load_set(s32);
void Dm08_set();
extern u8 RankingWork[];
static void rank_demo00(void);
static void rank_demo00(void) {
    s32 uninit_a0;
    s32 uninit_a1;
    s32 uninit_a2;
    u8 *var_a0;
    s32 var_v1;

    LoadReqKill();
    if (Sys->unk_000[0x26] & 1) {
        play_demo_work_set();
        load_req(0);
        load_req_player((s32) player_work, (s32) player_work->chr_id, 0);
        load_req_player((s32) &player_work[1], (s32) player_work[1].chr_id, 0);
        if (Sys->unk_03B[0x1A] == 1) {
            Sys->unk_03B[0x1A] = 2;
            load_req(2);
            load_req(0x23);
        }
    } else {
        load_req(0x22);
    }
    Palette_Init();
    Texture_Init();
    Work_init_all();
    camera_init(0);
    load_set(0xA);
    load_set(7);
    Sys->unk_000[2] += 1;
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0xB4;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0xA;
    M2C_FIELD(Sys, s16 *, 0x14) = 0xA;
    Dm08_set();
    {
        s32 i;
        u8 *p = RankingWork;
        for (i = 0; i < 8; i += 2) {
            *(s8 *)(p + 0x144) = 0;
            *(s8 *)(p + 0x2A4) = 0;
            p += 0x2C0;
        }
    }
    CpSnd_stream_play(0x19);
}

static s32 get_rankin();
static s32 get_rankin(void *arg0) {
    s32 var_v0;
    u8 *var_a0;

    var_a0 = arg0;
    var_v0 = 0xA;
loop_1:
    if (M2C_FIELD(var_a0, s8 *, 4) != 0) {
        return var_v0;
    }
    var_v0 -= 1;
    var_a0 -= 0x20;
    if (var_v0 <= 0) {
        return 0;
    }
    goto loop_1;
}

M2C_UNK SetGroove(void *, s32);
M2C_UNK Set_rank_name(s16);
static void rank_demo01(void);
static void rank_demo01(void) {
    u8 *p;
    u8 *s0;
    s32 idx;
    s32 s1;
    s32 i;
    s8 r;
    s16 t;

    if (!(Sys->unk_000[0x26] & 1)) {
        idx = M2C_FIELD(Sys, s8 *, 0x58);
        p = RankingWork + idx * 0x160;
        s0 = p + 0x140;
    } else {
        idx = M2C_FIELD(Sys, s8 *, 0x58) + 3;
        p = RankingWork + idx * 0x160;
        s0 = p + 0x140;
    }
    if (Sys->unk_000[5] == 0) {
        M2C_FIELD(Sys, s16 *, 0xE) = M2C_FIELD(Sys, s16 *, 0xE) - 1;
        if (M2C_FIELD(Sys, s16 *, 0xE) == 0xF) {
            M2C_FIELD(Sys, s16 *, 0x14) = M2C_FIELD(Sys, s16 *, 0x14) - 1;
        }
        if (M2C_FIELD(Sys, s16 *, 0xE) <= 0) {
            M2C_FIELD(Sys, s16 *, 0xE) = 0x20;
            if (M2C_FIELD(Sys, s16 *, 0x12) > 0) {
                Set_rank_name(M2C_FIELD(Sys, s16 *, 0x12));
            }
            M2C_FIELD(Sys, s16 *, 0x12) = M2C_FIELD(Sys, s16 *, 0x12) - 1;
            r = get_rankin(s0);
            t = M2C_FIELD(Sys, s16 *, 0x12);
            s1 = (r / 5) * 5;
            if (t == s1 - 3) {
                Sys->unk_000[5] = 1;
                M2C_FIELD(Sys, s16 *, 0x10) = 0x78;
                SetGroove(s0, s1);
                s0 = s0 - ((0xA - s1) << 5);
                i = 0;
                do {
                    i += 1;
                    M2C_FIELD(s0, s8 *, 4) = 0;
                    s0 += 0x20;
                } while (i < 5);
            }
            if (M2C_FIELD(Sys, s16 *, 0x12) == -3) {
                Sys->unk_000[5] = -1;
            }
        }
    } else {
        t = M2C_FIELD(Sys, s16 *, 0x10) - 1;
        M2C_FIELD(Sys, s16 *, 0x10) = t;
        if (t < 0) {
            if (Sys->unk_000[5] >= 0) {
                Sys->unk_000[5] = 0;
            } else {
                Sys->unk_000[2] += 1;
                M2C_FIELD(Sys, s16 *, 8) = 0x30C;
            }
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
        }
    }
}

static void rank_demo02();
static void rank_demo02(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[2] += 1;
    }
    if (M2C_FIELD(Sys, s16 *, 8) == 0x3C) {
        sdStreamFadeOutN(0x1E);
    }
}


extern u8 rank_type_tbl__131[4];

static void rank_demo03(void) {
    sdStreamStopN();
    Work_init_all();
    Sys->unk_000[1] += 1;
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[2] = 0;
    Sys->unk_000[0x26] += 1;
    if (!(Sys->unk_000[0x26] & 1)) {
        Sys->unk_03B[0x1F] += 1;
        if (Sys->unk_03B[0x1F] > 2) {
            Sys->unk_03B[0x1F] = 0;
        }
        Sys->unk_03B[0x1D] = (s8) rank_type_tbl__131[Sys->unk_03B[0x1F]];
    }
}

extern u8 ranking_init_tbl[];
void Rank_work_init(void);
void Rank_work_init(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        memcpy(RankingWork + i * 0x160, ranking_init_tbl + i * 0x160, 0x160);
    }
}

extern s8 option_init_tbl[];
void rank_data_set(void *arg0);
void rank_data_set(void *arg0) {
    s8 temp_v1;
    u8 *p = (u8 *)arg0;

    *(s32 *)(p + 0x574) = *(s32 *)(p + 0x530);
    *(s8 *)(p + 0x56F) = 0;
    if (Sys->unk_03B[0xCD] != 0) {
        *(s32 *)(p + 0x574) = *(s32 *)(p + 0x530);
        temp_v1 = Sys->unk_03B[0xCE];
        if (temp_v1 != 0) {
            *(s8 *)(p + 0x56F) = (s8) (((s32) ((s8) temp_v1 - 1) >> 1) + 1);
        }
        if (Sys->unk_03B[0xCF] == 0) {
            *(s8 *)(p + 0x56F) = (s8) (*(s8 *)(p + 0x56F) | ~0x7F);
        }
    }
    *(s32 *)(p + 0x57C) = 0;
    if (Sys->unk_033[4] == option_init_tbl[0]) {
        if ((Sys->unk_033[6] != option_init_tbl[1]) || (Sys->unk_03A != option_init_tbl[2])) {
            goto block_9;
        }
    } else {
block_9:
        *(s32 *)(p + 0x57C) = 1;
    }
}
