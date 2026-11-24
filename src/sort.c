#include "common.h"
#include "plw.h"
#include "m2c.h"
static s32 sv_rank_ck(void *arg0, void *arg1);

static s32 ex_option_ck();
typedef struct { f32 f[8]; } E32;
extern u8 RankingWork[];
void sort_score(PLW *arg0);
void sort_score(PLW *arg0) {
    s8 temp_v0;
    u8 *var_s0;
    s32 var_s1;
    u8 *var_s3;

    var_s1 = arg0->unk_550[1];
    temp_v0 = Sys->unk_03B[0x13];
    if (temp_v0 == 0) {
        var_s0 = &RankingWork[var_s1 << 5];
        var_s3 = var_s0;
    } else if ((s8) temp_v0 == 1) {
        var_s0 = &RankingWork[var_s1 << 5] + 0x160;
        var_s3 = var_s0;
    } else {
        var_s0 = &RankingWork[var_s1 << 5] + 0x2C0;
        var_s3 = var_s0;
    }
    var_s3 -= 0x20;
    if (ex_option_ck(arg0) == 0) {
loop_6:
        if (M2C_FIELD(var_s3, s32 *, 0xC) <= *(s32 *)(arg0->unk_558 + 28)) {
            var_s1 -= 1;
            *(E32 *)var_s0 = *(E32 *)var_s3;
            var_s0 = var_s3;
            var_s3 -= 0x20;
            if (var_s1 != 0) {
                goto loop_6;
            }
        }
        M2C_FIELD(var_s0, s32 *, 0xC) = *(s32 *)(arg0->unk_558 + 28);
        M2C_FIELD(var_s0, s8 *, 7) = (s8)arg0->unk_558[23];
        M2C_FIELD(var_s0, s8 *, 6) = (s8)arg0->unk_558[22];
        M2C_FIELD(var_s0, s8 *, 5) = (s8)arg0->unk_558[21];
        M2C_FIELD(var_s0, s8 *, 0) = (s8)arg0->unk_558[16];
        M2C_FIELD(var_s0, s8 *, 1) = (s8)arg0->unk_558[17];
        M2C_FIELD(var_s0, s8 *, 2) = (s8)arg0->unk_558[18];
        M2C_FIELD(var_s0, s8 *, 3) = (s8)arg0->unk_558[19];
        M2C_FIELD(var_s0, s8 *, 8) = 2;
        M2C_FIELD(var_s0, s8 *, 9) = 0;
        M2C_FIELD(var_s0, s8 *, 0xA) = 0xF;
        M2C_FIELD(var_s0, s8 *, 0xB) = 0x2A;
        M2C_FIELD(var_s0, s32 *, 0x14) = *(s32 *)(arg0->unk_558 + 36);
        arg0->unk_550[1] = var_s1;
        return;
    }
    arg0->unk_550[1] = var_s1;
}

void sort_win(PLW *arg0);
void sort_win(PLW *arg0) {
    s8 temp_v0;
    u8 *var_s0;
    s32 var_s1;
    u8 *var_s3;

    var_s1 = arg0->unk_550[2];
    temp_v0 = Sys->unk_03B[0x13];
    if (temp_v0 == 0) {
        var_s0 = &RankingWork[var_s1 << 5] + 0x420;
        var_s3 = var_s0;
    } else if ((s8) temp_v0 == 1) {
        var_s0 = &RankingWork[var_s1 << 5] + 0x580;
        var_s3 = var_s0;
    } else {
        var_s0 = &RankingWork[var_s1 << 5] + 0x6E0;
        var_s3 = var_s0;
    }
    var_s3 -= 0x20;
    if (ex_option_ck(arg0) == 0) {
loop_6:
        if (M2C_FIELD(var_s3, s8 *, 6) <= (s8)arg0->unk_558[22]) {
            var_s1 -= 1;
            *(E32 *)var_s0 = *(E32 *)var_s3;
            var_s0 = var_s3;
            var_s3 -= 0x20;
            if (var_s1 != 0) {
                goto loop_6;
            }
        }
        M2C_FIELD(var_s0, s32 *, 0xC) = (s32) *(s32 *)(arg0->unk_558 + 28);
        M2C_FIELD(var_s0, s8 *, 7) = 0;
        M2C_FIELD(var_s0, s8 *, 6) = (s8) (s8)arg0->unk_558[22];
        M2C_FIELD(var_s0, s8 *, 5) = (s8) (s8)arg0->unk_558[21];
        M2C_FIELD(var_s0, s8 *, 0) = (s8) (s8)arg0->unk_558[16];
        M2C_FIELD(var_s0, s8 *, 1) = (s8) (s8)arg0->unk_558[17];
        M2C_FIELD(var_s0, s8 *, 2) = (s8) (s8)arg0->unk_558[18];
        M2C_FIELD(var_s0, s8 *, 3) = (s8) (s8)arg0->unk_558[19];
        M2C_FIELD(var_s0, s8 *, 8) = 2;
        M2C_FIELD(var_s0, s8 *, 9) = 0xE;
        M2C_FIELD(var_s0, s8 *, 0xA) = 0xC;
        M2C_FIELD(var_s0, s8 *, 0xB) = 0x2A;
        M2C_FIELD(var_s0, s32 *, 0x14) = (s32) *(s32 *)(arg0->unk_558 + 36);
        arg0->unk_550[2] = var_s1;
        return;
    }
    arg0->unk_550[2] = var_s1;
}

extern s8 option_init_tbl[];
static s32 ex_option_ck(void *arg0) {
    if (Sys->unk_132[0] == option_init_tbl[68]) {
        if ((Sys->unk_12E[0] == option_init_tbl[70]) && (Sys->unk_130[0] == option_init_tbl[72]) && (Sys->unk_158[0] == option_init_tbl[74]) && (Sys->unk_132[1] == option_init_tbl[69]) && (Sys->unk_12E[1] == option_init_tbl[71]) && (Sys->unk_130[1] == option_init_tbl[73]) && (Sys->unk_158[1] == option_init_tbl[75])) {
            return 0;
        }
        goto block_10;
    }
block_10:
    M2C_FIELD(arg0, s32 *, 0x57C) = 1;
    return 1;
}

void sort_survival(PLW *arg0);
void sort_survival(PLW *arg0) {
    s8 temp_v0;
    u8 *var_s0;
    s32 var_s1;
    u8 *var_s3;

    if (Sys->unk_03B[0xB] == 1) {
        temp_v0 = Sys->unk_03B[0x13];
        var_s1 = arg0->unk_550[0];
        if (temp_v0 == 0) {
            var_s0 = &RankingWork[var_s1 << 5] + 0x840;
            var_s3 = var_s0;
        } else if ((s8) temp_v0 == 1) {
            var_s0 = &RankingWork[var_s1 << 5] + 0x9A0;
            var_s3 = var_s0;
        }
        var_s3 -= 0x20;
        if (sv_rank_ck(arg0, var_s3) != 0 && ex_option_ck(arg0) == 0) {
            do {
                if (sv_rank_ck(arg0, var_s3) == 0) {
                    break;
                }
                var_s1 -= 1;
                *(E32 *)var_s0 = *(E32 *)var_s3;
                var_s0 = var_s3;
                var_s3 -= 0x20;
            } while (var_s1 != 0);
            M2C_FIELD(var_s0, s32 *, 0xC) = *(s32 *)(arg0->unk_558 + 28);
            M2C_FIELD(var_s0, s8 *, 7) = (s8)arg0->unk_558[23];
            M2C_FIELD(var_s0, s8 *, 6) = (s8)arg0->unk_558[22];
            M2C_FIELD(var_s0, s8 *, 5) = (s8)arg0->unk_558[21];
            M2C_FIELD(var_s0, s8 *, 0) = (s8)arg0->unk_558[16];
            M2C_FIELD(var_s0, s8 *, 1) = (s8)arg0->unk_558[17];
            M2C_FIELD(var_s0, s8 *, 2) = (s8)arg0->unk_558[18];
            M2C_FIELD(var_s0, s8 *, 3) = (s8)arg0->unk_558[19];
            M2C_FIELD(var_s0, s32 *, 0x10) = *(s32 *)(arg0->unk_558 + 32);
            M2C_FIELD(var_s0, s32 *, 0x14) = *(s32 *)(arg0->unk_558 + 36);
            M2C_FIELD(var_s0, s16 *, 0x18) = *(s16 *)(arg0->unk_558 + 40);
            M2C_FIELD(var_s0, s8 *, 8) = 2;
            M2C_FIELD(var_s0, s8 *, 9) = 0;
            M2C_FIELD(var_s0, s8 *, 0xA) = 0xF;
            M2C_FIELD(var_s0, s8 *, 0xB) = 0x2A;
            arg0->unk_550[0] = var_s1;
            return;
        }
        arg0->unk_550[0] = var_s1;
    }
}

static s32 sv_rank_ck(void *arg0, void *arg1) {
    s16 a;
    s16 b;

    a = *(s16 *)((u8 *)arg0 + 0x580);
    b = *(s16 *)((u8 *)arg1 + 0x18);
    if (a > b || (a >= b && (*(s32 *)((u8 *)arg0 + 0x578) < *(s32 *)((u8 *)arg1 + 0x10)
                             || (*(s32 *)((u8 *)arg0 + 0x578) <= *(s32 *)((u8 *)arg1 + 0x10)
                                 && *(s32 *)((u8 *)arg0 + 0x574) > *(s32 *)((u8 *)arg1 + 0xC))))) {
        return 1;
    }
    return 0;
}
