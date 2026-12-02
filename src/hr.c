#include "common.h"
#include "plw.h"
#include "m2c.h"
extern union { s8 v_s8[0xB00 / 1]; u8 v_u8[0xB00 / 1]; } RankingWork;

extern s16 op_free;
void his_rank_init(void);
void his_rank_init(void) {
    s32 rank;

    if (M2C_FIELD(Sys, s16 *, 0xC) == 0) {
        rank = M2C_FIELD(Sys, s16 *, 0xA);
    } else if (M2C_FIELD(Sys, s16 *, 0xC) == 1) {
        rank = op_free + 3;
    } else if (M2C_FIELD(Sys, s16 *, 0xC) == 2) {
        rank = M2C_FIELD(Sys, s16 *, 0x10) + 6;
    }
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x16) = rank;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
}

static void hr_scr(void);
static void hr_work_set(void);
extern void (*rank_put_tbl_jmp__60[])();
void his_rank_move();
void his_rank_move(void) {
    if ((M2C_FIELD(Sys, s16 *, 0x12) == 0) && (M2C_FIELD(Sys, s16 *, 0xC) == 0)) {
        M2C_FIELD(Sys, s16 *, 0x12) = 1;
        hr_work_set();
    }
    hr_scr();
    rank_put_tbl_jmp__60[M2C_FIELD(Sys, s16 *, 0x16)]();
}

s32 op_swdata(void);
void cs_snd_cur(u32);
static void hr_scr(void) {
    s32 sw;

    sw = (u16)op_swdata();
    if (sw & 1) {
        if (M2C_FIELD(Sys, s16 *, 0x14) > 0) {
            cs_snd_cur(0);
            M2C_FIELD(Sys, s16 *, 0x14)--;
            return;
        }
    }
    if (sw & 2) {
        if (M2C_FIELD(Sys, s16 *, 0x14) < 5) {
            cs_snd_cur(0);
            M2C_FIELD(Sys, s16 *, 0x14)++;
        }
    }
}

static M2C_UNK hr_put_groove(M2C_UNK arg0, s32 arg1, s32 arg2);
static void hr_put_name(s32 arg0, s32 arg1, s32 arg2);
static M2C_UNK hr_put_rank(M2C_UNK arg0, s32 arg1, s32 arg2);
static M2C_UNK hr_put_gp00(M2C_UNK arg0, s32 arg1, s32 arg2);
static M2C_UNK hr_put_plname00(M2C_UNK arg0, s32 arg1, s32 arg2);
void hr_put00(void);
void hr_put00(void) {
    s32 temp_s0;
    s32 var_s1;
    s32 var_s2;
    s32 temp_s3;

    temp_s0 = M2C_FIELD(Sys, s16 *, 0x14);
    var_s1 = 0x70;
    var_s2 = 0;
    do {
        temp_s3 = temp_s0 + var_s2;
        hr_put_groove(0xF8, var_s1 + 0x24, temp_s3);
        hr_put_rank(0x1C, var_s1 + 0x14, temp_s3);
        hr_put_name(0x60, var_s1 + 0xB, temp_s3);
        hr_put_gp00(0xC8, var_s1 + 8, temp_s3);
        hr_put_plname00(0x1EC, var_s1, temp_s3);
        var_s2 += 1;
        var_s1 += 0x41;
    } while (var_s2 < 5);
}

static M2C_UNK hr_put_wins(M2C_UNK arg0, s32 arg1, s32 arg2);
void hr_put01(void);
void hr_put01(void) {
    s32 temp_s0;
    s32 var_s1;
    s32 var_s2;
    s32 temp_s3;

    temp_s0 = M2C_FIELD(Sys, s16 *, 0x14);
    var_s1 = 0x70;
    var_s2 = 0;
    do {
        temp_s3 = temp_s0 + var_s2;
        hr_put_groove(0x10C, var_s1 + 0x26, temp_s3);
        hr_put_rank(0x1C, var_s1 + 0x14, temp_s3);
        hr_put_name(0x70, var_s1 + 0xB, temp_s3);
        hr_put_wins(0x10C, var_s1 + 0xB, temp_s3);
        hr_put_plname00(0x1DC, var_s1, temp_s3);
        var_s2 += 1;
        var_s1 += 0x41;
    } while (var_s2 < 5);
}

static M2C_UNK hr_put_gp01(M2C_UNK arg0, s32 arg1, s32 arg2);
static void hr_put_plname02(s32 arg0, s32 arg1, s32 arg2);
static M2C_UNK hr_put_time(M2C_UNK arg0, s32 arg1, s32 arg2);
void hr_put02(void);
void hr_put02(void) {
    s32 temp_s2;
    s32 temp_s3;
    s32 var_s0;
    s32 var_s1;

    var_s0 = 0x70;
    var_s1 = 0;
    temp_s2 = M2C_FIELD(Sys, s16 *, 0x14);
    do {
        temp_s3 = temp_s2;
        temp_s3 += var_s1;
        hr_put_groove(0xFC, var_s0 + 0x26, temp_s3);
        hr_put_rank(0x1C, var_s0 + 0x14, temp_s3);
        hr_put_name(0x68, var_s0 + 3, temp_s3);
        hr_put_gp01(0x1A0, var_s0 + 9, temp_s3);
        if (M2C_FIELD(Sys, s16 *, 0x16) == 7) {
            hr_put_wins(0xE4, var_s0 + 0xB, temp_s3);
        } else {
            hr_put_wins(0xFC, var_s0 + 0xB, temp_s3);
        }
        hr_put_time(0x1A0, var_s0 + 0x21, temp_s3);
        hr_put_plname02(0x68, var_s0 + 0x26, temp_s3);
        var_s1 += 1;
        var_s0 += 0x41;
    } while (var_s1 < 5);
}

s32 GTrPrint(s16, s16, s32, const char *, ...);
s32 sprintf(char *, const char *, ...);
extern char anon_131_003CC988[];
extern char anon_132_003CC990[];
extern char anon_133_003CC998[];
extern char anon_134_003CC9A0[];
static M2C_UNK hr_put_rank(M2C_UNK arg0, s32 arg1, s32 arg2) {
    char buf[8];

    if (arg2 < 3) {
        if (arg2 == 0) {
            strcpy(buf, anon_131_003CC988);
        } else if (arg2 == 1) {
            strcpy(buf, anon_132_003CC990);
        } else {
            strcpy(buf, anon_133_003CC998);
        }
    } else {
        sprintf(buf, anon_134_003CC9A0, arg2 + 1);
    }
    GTrPrint((s16) (arg0 - 0x10), (s16) arg1, 8, buf);
}

extern char anon_147_003CC9A8[];
extern char *score_name_conv_tbl[];
static void hr_put_name(s32 arg0, s32 arg1, s32 arg2) {
    s8 *p;
    s32 i;
    s32 y = arg1;
    s32 x = arg0;

    p = RankingWork.v_s8 + *(s16 *)((u8 *)Sys + 0x16) * 0x160;
    p += arg2 << 5;
    for (i = 0; i < 3; i++, x += 0x20) {
        GTrPrint(x, y, 0xE, anon_147_003CC9A8, score_name_conv_tbl[p[i + 8]]);
    }
}

extern char *groove_mes00_tbl[8];
extern s8 gr_font_tbl[8];
extern char anon_152_003CC9B0[];
static M2C_UNK hr_put_groove(M2C_UNK arg0, s32 arg1, s32 arg2) {
    char buf[16];
    s8 *p;

    p = RankingWork.v_s8 + *(s16 *)((u8 *)Sys + 0x16) * 0x160;
    p += arg2 << 5;
    strcpy(buf, groove_mes00_tbl[p[5]]);
    GTrPrint((s16)arg0, (s16)arg1, gr_font_tbl[p[5]], buf);
    strcpy(buf, anon_152_003CC9B0);
    GTrPrint((s16)(arg0 + 0x2C), (s16)arg1, gr_font_tbl[p[5]], buf);
}

extern char anon_170_003CC9B8[];
extern char anon_171_003CC9C0[];
extern char anon_172_003CC9C8[];
extern char anon_173_003CC9D0[];
static M2C_UNK hr_put_gp00(M2C_UNK arg0, s32 arg1, s32 arg2) {
    char buf[16];
    char buf2[16];
    s8 *p;
    s16 hi;
    s16 lo;
    s32 i;
    char *q;

    p = (arg2 << 5) + (RankingWork.v_s8 + *(s16 *)((u8 *)Sys + 0x16) * 0x160);
    lo = *(s32 *)(p + 0xC) % 1000;
    hi = *(s32 *)(p + 0xC) / 1000;
    sprintf(buf, anon_170_003CC9B8, hi);
    sprintf(buf2, anon_171_003CC9C0, lo);
    strcat(buf, anon_172_003CC9C8);
    strcat(buf, buf2);
    q = buf;
    for (i = 0; i < 16; i++, q++, arg0 += 0x18) {
        if (*q == 0) break;
        GTrPrint(arg0, arg1, 0xD, anon_173_003CC9D0, *q);
    }
}

extern char anon_193_003CC9D8[];
extern char anon_194_003CC9E8[];
extern char anon_195_003CC9F8[];
static M2C_UNK hr_put_gp01(M2C_UNK arg0, s32 arg1, s32 arg2) {
    char buf[16];
    char buf2[16];
    s8 *p;
    s32 a;
    s32 v;
    s32 hi;
    s32 lo;
    s32 t;

    p = (arg2 << 5) + (RankingWork.v_s8 + *(s16 *)((u8 *)Sys + 0x16) * 0x160);
    v = *(s32 *)(p + 0xC);
    a = v;
    if (v < 0) {
        a = -v;
    }
    hi = (s16)(a / 1000);
    lo = (s16)(a % 1000);
    if (hi > 9999) {
        hi = 9999;
    }
    if (v < 0) {
        if ((s16)hi > 999) {
            hi = 999;
        }
        t = (s16)-hi;
        if (t == 0 && lo != 0) {
            sprintf(buf2, anon_193_003CC9D8, (s16)lo);
        } else {
            sprintf(buf2, anon_194_003CC9E8, (s16)t, (s16)lo);
        }
    } else {
        sprintf(buf2, anon_194_003CC9E8, (s16)hi, (s16)lo);
    }
    sprintf(buf, anon_195_003CC9F8);
    strcat(buf, buf2);
    GTrPrint(arg0, arg1, 8, buf);
}

extern char anon_243_003CCA00[];
extern char anon_244_003CCA10[];
extern char anon_245_003CCA18[];
extern char anon_246_003CCA20[];
extern char anon_247_003CCA28[];
static M2C_UNK hr_put_wins(M2C_UNK arg0, s32 arg1, s32 arg2) {
    char buf[16];
    s8 *p;
    s16 m;
    s32 i;
    char *q;
    s32 n;
    s32 x;

    m = *(s16 *)((u8 *)Sys + 0x16);
    p = RankingWork.v_s8 + m * 0x160;
    if ((u32)(m - 6) < 2U) {
        n = *(s16 *)((s8 *)((arg2 << 5) + (s32)p) + 0x18);
        if (n >= 999) {
            n = 999;
        }
    } else {
        n = (p + (arg2 << 5))[6];
        if (n >= 99) {
            n = 99;
        }
    }
    if (m == 6 && n >= 0x30) {
        strcpy(buf, anon_243_003CCA00);
        x = arg0 - 0x28;
        for (i = 0, q = buf; i < 16; i++, q++, x += 0x16) {
            if (*q == 0) break;
            GTrPrint(x, arg1, 0xD, anon_173_003CC9D0, *q);
        }
    } else {
        if (m == 7) {
            sprintf(buf, anon_244_003CCA10, n);
            x = arg0 + 0x18;
        } else {
            sprintf(buf, anon_245_003CCA18, n);
            x = arg0;
        }
        q = buf;
        for (i = 0; i < 16; i++, q++, arg0 += 0x18) {
            if (*q == 0) break;
            GTrPrint(arg0, arg1, 0xD, anon_173_003CC9D0, *q);
        }
        if (n < 2) {
            GTrPrint(x + 0x40, arg1 + 8, 8, anon_246_003CCA20);
        } else {
            GTrPrint(x + 0x40, arg1 + 8, 8, anon_247_003CCA28);
        }
    }
}

extern char anon_255_003CCA30[];
extern char anon_256_003CCA38[];
extern char anon_257_003CCA40[];
extern char anon_258_003CCA48[];
static M2C_UNK hr_put_time(M2C_UNK arg0, s32 arg1, s32 arg2) {
    char buf[16];
    char buf2[16];
    s8 *p;
    s32 v;
    s32 m;
    s32 s;
    s32 c;
    s32 r;

    p = (arg2 << 5) + (RankingWork.v_s8 + *(s16 *)((u8 *)Sys + 0x16) * 0x160);
    v = *(s32 *)(p + 0x10);
    m = v / 3600;
    r = v - m * 3600;
    s = r / 60;
    c = 100.0f * ((f32)(r - s * 60) / 60.0f);
    if (m > 99) {
        m = 99;
        s = 59;
        c = 99;
    }
    sprintf(buf, anon_255_003CCA30);
    sprintf(buf2, anon_256_003CCA38, m);
    strcat(buf, buf2);
    sprintf(buf2, anon_257_003CCA40, s);
    strcat(buf, buf2);
    sprintf(buf2, anon_258_003CCA48, c);
    strcat(buf, buf2);
    GTrPrint(arg0, arg1, 8, buf);
}

void no2code(void *, void *);
extern u8 player_name_init_tbl[];
void no2code(void *, void *);
static M2C_UNK hr_put_plname00(M2C_UNK arg0, s32 arg1, s32 arg2) {
    char buf[32];
    s16 temp_a3;
    s16 i;
    s8 *p;

    temp_a3 = *(s16 *)((u8 *)Sys + 0x16);
    p = RankingWork.v_s8 + temp_a3 * 0x160;
    p += arg2 << 5;
    for (i = 0; i < 4; i++) {
        if (p[i] == 0x30) {
            break;
        }
    }
    switch (i) {
    case 1:
        no2code(&player_name_init_tbl[p[0] * 8], buf);
        GTrPrint((s16)arg0, (s16)(arg1 + 0x15), 8, buf);
        break;
    case 2:
        no2code(&player_name_init_tbl[p[0] * 8], buf);
        GTrPrint((s16)arg0, (s16)(arg1 + 8), 8, buf);
        no2code(&player_name_init_tbl[p[1] * 8], buf);
        GTrPrint((s16)arg0, (s16)(arg1 + 0x20), 8, buf);
        break;
    case 3:
        no2code(&player_name_init_tbl[p[0] * 8], buf);
        GTrPrint((s16)arg0, (s16)(arg1 + 1), 8, buf);
        no2code(&player_name_init_tbl[p[1] * 8], buf);
        GTrPrint((s16)arg0, (s16)(arg1 + 0x15), 8, buf);
        no2code(&player_name_init_tbl[p[2] * 8], buf);
        GTrPrint((s16)arg0, (s16)(arg1 + 0x29), 8, buf);
        break;
    }
}


extern u8 player_name_init_tbl[];
static void hr_put_plname02(s32 arg0, s32 arg1, s32 arg2) {
    char buf[32];
    s16 temp_a3;
    s8 *p;

    temp_a3 = *(s16 *)((u8 *)Sys + 0x16);
    p = RankingWork.v_s8 + temp_a3 * 0x160;
    p += arg2 << 5;
    no2code(&player_name_init_tbl[*p * 8], buf);
    GTrPrint((s16)arg0, (s16)arg1, 8, buf);
}

static void hr_work_move();
void hr_work_mov00();
static void hr_work_mov01(void *arg0);
void hr_work_mov02(PLW *arg0);
void hr_work_mov03(PLW *wk);
extern u8 model_work[];
extern s8 coin_boss_mdl;
extern s16 coin_boss_x;
extern s16 coin_boss_y[];
static void hr_work_set(void) {
    s32 i;
    s32 j;
    s16 *y;
    s32 half;
    s16 *x = &coin_boss_x;
    s8 *mdl = &coin_boss_mdl;
    void *temp_v0;

    for (i = 0; i < 4; i++, x++, mdl++) {
        y = coin_boss_y;
        j = 0;
        half = i / 2;
        for (; j < 5; j++) {
            temp_v0 = (void *)Pull_work(0, 3, 0);
            if (temp_v0 == 0) {
                return;
            }
            M2C_FIELD(temp_v0, void (**)(), 0x10) = hr_work_move;
            M2C_FIELD(temp_v0, s8 *, 0x23) = i;
            M2C_FIELD(temp_v0, s32 *, 0x98) = j;
            M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
            M2C_FIELD(temp_v0, f32 *, 0x30) = (f32)*x;
            M2C_FIELD(temp_v0, f32 *, 0x34) = (f32)*y;
            if (half == 0) {
                M2C_FIELD(temp_v0, s32 *, 0x38) = 0xC4684000;
            } else {
                M2C_FIELD(temp_v0, s32 *, 0x38) = 0xC4683F5C;
            }
            M2C_FIELD(temp_v0, s8 *, 0x21) = *mdl;
            y++;
            M2C_FIELD(temp_v0, s16 *, 0x88) = (u8)M2C_FIELD(temp_v0, s8 *, 0x21);
            M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
            M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x9C) = 0;
            M2C_FIELD(temp_v0, s8 *, 2) = 0;
        }
    }
}

static void hr_work_move(void *arg0) {
    static void (*jp[])() = { hr_work_mov00, hr_work_mov01, hr_work_mov02, hr_work_mov03 };
    if (Sys->unk_000[6] < 6) {
        Push_work();
        return;
    }
    jp[M2C_FIELD(arg0, s8 *, 0x23)]();
}

static void hr_boss_check(void *arg0);
extern u8 model_work[];
void hr_work_mov00();
void hr_work_mov00(void *arg0) {
    hr_boss_check(arg0);
    M2C_FIELD(arg0, s16 *, 0x88) = (s16) (M2C_FIELD(arg0, u8 *, 0x21) + M2C_FIELD(arg0, s16 *, 0x9C));
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x40);
}

static void hr_work_mov01(void *arg0);
static void hr_work_mov01(void *arg0) {
    s8 *p;
    s32 row = M2C_FIELD(Sys, s16 *, 0x16);
    s32 col = M2C_FIELD(Sys, s16 *, 0x14);
    p = (s8 *)RankingWork.v_u8 + row * 0x160;
    p += (col + M2C_FIELD(arg0, s32 *, 0x98)) << 5;
    if (p[7] & 0x80) {
        M2C_FIELD(arg0, s8 *, 2) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
}

typedef struct { f32 v[2][3]; } HrMov02Tbl;
extern HrMov02Tbl anon_337_0038AFA0;
void hr_work_mov02(PLW *arg0);
void hr_work_mov02(PLW *arg0) {
    HrMov02Tbl tbl;
    f32 r;
    f32 s;
    s32 n;
    s8 st;

    tbl = anon_337_0038AFA0;
    hr_boss_check(arg0);
    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x410;
        arg0->timer = 0;
        arg0->scale_z = 1.0f;
        break;
    default:
        arg0->timer = (arg0->timer + 1) % 64;
        n = arg0->timer;
        if (n > 0x20) {
            n = 0x40 - n;
        }
        r = (f32)n / 32.0f;
        arg0->color_r = r * tbl.v[arg0->acc_y][0];
        arg0->color_g = r * tbl.v[arg0->acc_y][1];
        arg0->color_b = r * tbl.v[arg0->acc_y][2];
        if (arg0->acc_y != 0) {
            r = 0.2f * r;
            s = 1.0f + r;
            arg0->scale_y = s;
            arg0->scale_x = s;
        } else {
            arg0->scale_y = 1.0f;
            arg0->scale_x = 1.0f;
        }
        break;
    }
}

void hr_work_mov03(PLW *wk) {
    s16 t;

    switch (wk->routine_0) {
    case 0:
        t = wk->timer - 1;
        wk->timer = t;
        if (t <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->timer2 = 4;
        }
        break;
    case 1:
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t <= 0) {
            wk->routine_0 = wk->routine_0 - 1;
            wk->timer = 0x40;
            wk->disp_on = 0;
        }
        if (wk->timer2 % 2) {
            wk->disp_on = 1;
            hr_work_mov01(wk);
        } else {
            wk->disp_on = 0;
        }
        break;
    }
}

static void hr_boss_check(void *arg0) {
    s8 *p;
    s16 n;
    s32 row = M2C_FIELD(Sys, s16 *, 0x16);
    s32 col = M2C_FIELD(Sys, s16 *, 0x14);
    p = (s8 *)RankingWork.v_u8 + row * 0x160;
    p += (col + M2C_FIELD(arg0, s32 *, 0x98)) << 5;
    if (n = p[7] & 0x7F) {
        M2C_FIELD(arg0, s32 *, 0x9C) = n - 1;
        M2C_FIELD(arg0, s8 *, 2) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
}

s32 hr_scr_ok_check(s32 arg0) {
    if (arg0 != 0) {
        return (M2C_FIELD(Sys, s16 *, 0x14) ^ 5) != 0;
    }
    return M2C_FIELD(Sys, s16 *, 0x14) != 0;
}
