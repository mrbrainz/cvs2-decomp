#include "common.h"
#include "plw.h"
#include "m2c.h"
static void stage_vs_nando();
static void point_change();
static void nando_cut();
extern s16 nando_point;
static void nando_calc();

extern s16 nando_timer;
extern s8 nando_cont_cnt;
extern M2C_UNK nando_min_tbl;
void nando_init(void);
void nando_init(void) {
    s32 point;

    Sys->unk_03B[0xC7] = ((s8 *)&nando_min_tbl)[Sys->unk_03B[0x19]];
    point = Sys->unk_03B[0xC7];
    nando_timer = 0x780;
    nando_point = point * 8;
    nando_cont_cnt = 0;
}

static s32 training_nando_check();
static s32 training_nando_check() {
    s8 mode = Sys->unk_03B[0xb];
    PLW *p;
    if (mode == 3) {
        if (Sys->unk_03B[0xd5] != 0) {
            player_work[0].em_level = 0x10;
            player_work[1].em_level = 0x10;
            if (Sys->unk_000[0x2d] == 1) p = &player_work[1];
            else p = player_work;
            return p->is_cpu;
        }
    } else if (mode == 2 || mode == 7) {
        player_work[0].em_level = 0x10;
        player_work[1].em_level = 0x10;
        if (player_work[0].is_cpu != 0 || player_work[1].is_cpu != 0) return 1;
    } else if (Sys->unk_03B[0xd5] == 0) return 1;
    return 0;
}

static void nando_em_set();
static void nando_limit(void);

static void nando_set_sub(void) {
    nando_limit();
    nando_cut();
    point_change();
    nando_em_set();
}

static void nando_set_sub(void);
static s32 training_nando_check();
void stage_nando();
void stage_nando(void) {
    if (training_nando_check() != 0) {
        nando_set_sub();
        return;
    }
    stage_vs_nando();
}

extern s16 nando_timer;
void round_nando();
void round_nando(void) {
    nando_timer = 0x780;
    if (Sys->unk_03B[0xD5] != 0) {
        if (training_nando_check(0x780) != 0) {
            nando_set_sub();
            return;
        }
        stage_vs_nando();
        return;
    }
    if (player_work->is_cpu == 0) {
        player_work->em_level = 0x10;
        return;
    }
    player_work[1].em_level = 0x10;
}

static void stage_vs_nando(void) {
    player_work->em_level = 0x10;
    player_work[1].em_level = 0x10;
}

static void timer_nando();
static void em_level_set();
static void nando_em_set();
static s32 training_nando_check();

void nando_move(void) {
    if (training_nando_check() != 0) {
        em_level_set();
        timer_nando();
        nando_cut();
        point_change();
        nando_em_set();
    }
}

static void point_change(void) {
    s32 var_a0;

    var_a0 = (s16) nando_point >> 3;
    if (nando_point < 0) {
        var_a0 = (s32) (nando_point + 7) >> 3;
    }
    Sys->unk_03B[0xC7] = (s8) var_a0;
}

extern u8 clr_adj_tbl[];
extern u8 clr_nando_tbl[];
void clr_nando();
void clr_nando(void) {
    nando_point -= (((s16 *)clr_nando_tbl)[Sys->unk_03B[0x19]]);
    nando_point -= (((s16 *)clr_adj_tbl)[(Rnd() & 0x1F)]);
}

extern s16 nando_timer;
static void timer_nando();
static void timer_nando(void) {
    nando_timer -= 1;
    if (nando_timer <= 0) {
        nando_timer = 0x780;
        nando_calc(8);
    }
}

extern s16 stage_nando_tbl[][6];
static void nando_limit(void) {
    s8 tmp;

    if (nando_cont_cnt != 0) {
        nando_cont_cnt -= 1;
        return;
    }
    if (Sys->unk_03B[0xB] == 1) {
        tmp = Sys->unk_03B[0xC5] % 10;
        if (tmp < 6) {
            nando_point = stage_nando_tbl[Sys->unk_03B[0x19]][tmp] * 8;
        }
    } else {
        tmp = Sys->unk_03B[0xC5];
        if (tmp > 5) {
            tmp = 5;
        }
        nando_point = stage_nando_tbl[Sys->unk_03B[0x19]][tmp] * 8;
    }
}

static void nando_em_set_sub();
static void nando_em_set();
static void nando_em_set(void) {
    nando_em_set_sub(player_work);
    nando_em_set_sub(&player_work[1]);
}

static void nando_em_set_sub(void *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 0x549) != 0) && (M2C_FIELD(arg0, s8 *, 0) != 0)) {
        M2C_FIELD(arg0, s8 *, 0x1DD) = (s8) Sys->unk_03B[0xC7];
    }
}

static void nando_calc(s32 arg0) {
    nando_point += arg0;
    nando_cut();
}

static void nando_cut(void) {
    if (nando_point < 0) {
        nando_point = 0;
        return;
    }
    if (nando_point >= 0x100) {
        nando_point = 0xFF;
    }
}

extern u8 cont_adj_tbl[];
extern s8 nando_cont_cnt;
void cont_nando();
void cont_nando(void *arg0) {

    if (Sys->unk_000[0x2F] == 0) {
        stage_nando();
        nando_cont_cnt = 1;
    }
    if (Rnd() & 1) {
        nando_point = nando_point - (M2C_FIELD(arg0, s8 *, 0x4D9) * 0x30);
    } else {
        nando_point = nando_point - (M2C_FIELD(arg0, s8 *, 0x4D9) << 6);
    }
    nando_calc((((s16 *)cont_adj_tbl)[(Rnd() & 0x1F)]));
    nando_cut();
}

void round_end_nando(void);
void round_end_nando(void) {
    s32 var_a0;
    s8 prev;
    s32 var_a0_2;
    s32 var_a0_3;
    s16 temp_v0;
    s16 temp_v1;
    s8 temp_a1;
    PLW *em;

    if (training_nando_check() != 0) {
        temp_v1 = M2C_FIELD(Sys, s16 *, 0x10C);
        var_a0 = 0x10;
        if (temp_v1 < 0x50) {
            var_a0 = prev = 6;
            if (temp_v1 < 0x3C) {
                var_a0 = 4;
                if (temp_v1 < 0x28) {
                    var_a0 = prev;
                    if (temp_v1 < 0x14) {
                        var_a0 = 0xA;
                    }
                }
            }
        }
        nando_calc(var_a0);
        temp_a1 = Sys->unk_03B[0xD6];
        if (player_work[temp_a1].is_cpu == 0) {
            em = &player_work[(temp_a1 ^ 1) & 1];
            temp_v0 = em->vital;
            var_a0_2 = 0x10;
            if (temp_v0 < 0x2BC0) {
                var_a0_2 = 0xA;
                if (temp_v0 < 0x1F40) {
                    var_a0_2 = 8;
                    if (temp_v0 < 0x12C0) {
                        var_a0_2 = 0;
                        if (temp_v0 < 0x640) {
                            var_a0_2 = -8;
                        }
                    }
                }
            }
            nando_calc(var_a0_2);
        }
        if (Sys->unk_13B != 0) {
            var_a0_3 = 2;
            if (player_work[Sys->unk_03B[0xD6]].is_cpu != 0) {
                var_a0_3 = -8;
            }
            nando_calc(var_a0_3);
        }
        clr_nando();
        nando_cut();
        point_change();
    }
}

static s32 nando_check_ck();
static s32 nando_check_ck(arg0)
PLW *arg0;
{
    if (training_nando_check() == 0) return 1;
    if (Sys->unk_03B[0xD5] != 0) return 1;
    return arg0->is_cpu != 0;
}

static s32 nando_check_ck();
void nage_nando();
void nage_nando(void) {
    if (nando_check_ck() == 0) {
        nando_calc(1);
    }
}

void special_nando();
void special_nando(void) {
    if (nando_check_ck() == 0) {
        nando_calc(2);
    }
}

static s32 nando_check_ck();
void super_nando(void *arg0);
void super_nando(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x197) = 1;
    if (nando_check_ck(arg0) == 0) {
        nando_calc((s16) (M2C_FIELD(arg0, u8 *, 0x142) + 3));
    }
}

void atemi_nando();
void atemi_nando(void) {
    if (nando_check_ck() == 0) {
        nando_calc(4);
    }
}

void combo_nando(PLW *wk);
void combo_nando(PLW *wk) {
    PLW *em = wk->opp;

    if (nando_check_ck(wk) == 0 && wk->combo_cnt >= 2 && em->routine_0 == 1) {
        switch (em->routine_1) {
        default:
            return;
        case 0:
            if (em->routine_2 == 7 && em->routine_2 == 5) {
                nando_calc(2);
            }
            break;
        }
    }
}

void touroku_nando(PLW *arg0);
void touroku_nando(PLW *arg0) {
    if (nando_check_ck(arg0) == 0 && arg0->is_cpu != 0) {
        nando_calc(1);
    }
}

static void em_level_sub(PLW *arg0);
static void em_level_set();
static void em_level_set(void) {
    em_level_sub(player_work);
    em_level_sub(&player_work[1]);
}

static void em_level_sub(PLW *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    u8 var_a2;
    u8 var_a3;

    if (Sys->unk_030 == 0x40) {
        arg0->unk_3D7[0xBE] = 3;
        return;
    }
    temp_v1 = M2C_FIELD(Sys, s16 *, 0x10C);
    var_a2 = 0;
    if (temp_v1 < 0x50) {
        var_a2 = 1;
        if (temp_v1 < 0x3C) {
            var_a2 = 2;
            if (temp_v1 < 0x28) {
                var_a2 = 3;
            }
        }
    }
    temp_v1_2 = arg0->vital;
    var_a3 = 0;
    if (temp_v1_2 < 0x2BC0) {
        var_a3 = 1;
        if (temp_v1_2 < 0x1C20) {
            var_a3 = 2;
            if (temp_v1_2 < 0xC80) {
                var_a3 = 3;
            }
        }
    }
    if (var_a2 <= var_a3) {
        arg0->unk_3D7[0xBE] = var_a3;
        return;
    }
    arg0->unk_3D7[0xBE] = var_a2;
}

static void oni_country();
extern s8 em_oni_tbl[8][4][12];
void oni_tbl_set(void);
void oni_tbl_set(void) {
    s8 buf[32];
    s8 *p;
    s8 i;
    s8 j;
    s8 k;
    s32 n;

    if (Sys->unk_000[0x2F] != 0) {
        oni_country();
        return;
    }
    if (Sys->unk_030 == 0x40) {
        oni_country();
        return;
    }
    n = Sys->unk_03B[0xC5];
    if (n >= 5) {
        n = 5;
    }
    p = &em_oni_tbl[Sys->unk_03B[0x19]][Sys->unk_03B[0xC6] & 3][(s8)(n * 2)];
    for (i = 0; i < 32; i++) {
        buf[i] = 0x40;
    }
    j = 0;
    if (p[0] != 0) {
        for (k = p[0] - 1; k >= 0; k--, j++) {
            buf[j] = 0;
        }
    }
    if (p[1] != 0) {
        for (k = p[1] - 1; k >= 0; k--) {
            buf[j] = 0x20;
        }
    }
    if (player_work[0].is_cpu != 0) {
        player_work[0].unk_49C[7] = buf[Rnd() & 0x1F];
        return;
    }
    player_work[1].unk_49C[7] = buf[Rnd() & 0x1F];
}

static void oni_country(void) {
    if (player_work->is_cpu != 0) {
        player_work->unk_49C[7] = 0x40;
        return;
    }
    player_work[1].unk_49C[7] = 0x40;
}
