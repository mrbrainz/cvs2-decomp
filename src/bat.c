#include "common.h"
#include "plw.h"
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern s16 bat_10_pos[64];
extern s32 bat_10_rate[8];
extern s32 bat_80_data[48];
#include "m2c.h"
extern void (*bat_400_jp__163[])();
void bat_400();
void pl0e_bat_die();
s32 Push_work();
void pl0e_bat_erase();

void pl0e_bat_main(PLW *wk);
void pl0e_bat_set(void *arg0, s8 arg1);
void pl0e_bat_set(void *arg0, s8 arg1) {
    u8 *temp_a0;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pl0e_bat_main;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0xF0) = 8;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 3;
        M2C_FIELD(temp_v0, void **, 0xA0) = (void *) M2C_FIELD(arg0, void **, 0xA0);
        M2C_FIELD(temp_v0, s8 *, 0xA5) = 1;
        M2C_FIELD(temp_v0, s16 *, 0xA6) = (s16) M2C_FIELD(arg0, s16 *, 0xA6);
        M2C_FIELD(temp_v0, s8 *, 0x26) = 4;
        M2C_FIELD(temp_v0, s8 *, 0x27) = 5;
        temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xA0), void **, 0x14);
        M2C_FIELD(temp_v0, void **, 0xDC) = (void *) (temp_a0 + M2C_FIELD(temp_a0, s32 *, 0xC));
    }
}

static void rate_add_nm();
static void rate_add_nm(PLW *wk) {
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->vel_x += wk->acc_x;
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    wk->vel_y += wk->acc_y;
}

s32 fptosi(f32);
static void rate_add_sub(PLW *wk, void *arg1);
static void rate_add_sub(PLW *wk, void *arg1) {
    f32 x;
    wk->acc_x -= M2C_FIELD(arg1, s32 *, 0x14);
    x = (f32)(wk->vel_x + wk->acc_x);
    wk->pos_fx_x += fptosi(x * wk->scale_x);
    wk->acc_y -= M2C_FIELD(arg1, s32 *, 0x18);
    wk->pos_fx_y += fptosi(wk->scale_y * (f32)(wk->acc_y + wk->vel_y));
}

typedef struct { f32 x, y, z; } BatV3f;
typedef struct { f32 x, y, z, w; } BatV4f;
extern void (*bat_kind_tbl[])(PLW *);
void pl0e_bat_main(PLW *wk) {
    s8 id;
    u8 *p;
    PLW *owner;
    PLW *opp;

    owner = wk->owner;
    id = wk->char_id;
    opp = owner->opp;
    p = (u8 *)wk + 0xC0;
    if (id != owner->char_id) {
        Push_work();
        return;
    }
    if (p[1] != owner->frame->unk_0B[1]) {
        p[1] = owner->frame->unk_0B[1];
        if (p[1] > 13) {
            p[1] = 0;
        }
        wk->routine_0 = 0;
    }
    wk->disp_flags = owner->disp_flags;
    *(BatV4f *)&wk->alpha = *(BatV4f *)&owner->alpha;
    *(BatV3f *)&wk->scale_x = *(BatV3f *)&owner->scale_x;
    if (*((u8 *)opp + 0x1A4) == 0 && Sys->unk_13F[3] == 0) {
        bat_kind_tbl[p[1]](wk);
    }
}

static void bat_prio_set();
static void bat_prio_set(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->owner;
    wk->obj_prio = temp_a2->obj_prio;
    if (wk->unk_0BC[0x34] == 4) {
        wk->sort_prio = temp_a2->sort_prio - 1;
    } else {
        wk->sort_prio = temp_a2->sort_prio + 1;
    }
}

void bat_000();
void bat_000(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_on = 0;
        break;
    case 1:
        bat_prio_set(wk);
        break;
    case 2:
        pl0e_bat_die();
        break;
    case 3:
        pl0e_bat_erase();
        break;
    }
}

extern void (*bat_100_jp__84[])();
void bat_100();
void bat_100(PLW *wk) {
    if ((wk->unk_020 > 3) && (wk->routine_0 < 2)) {
        wk->routine_0 = 2;
    }
    bat_100_jp__84[wk->routine_0]();
}

void bat_100_move(PLW *wk);
void bat_100_init(PLW *wk);
void bat_100_init(PLW *wk) {
    PLW *owner;
    s16 *p;
    s16 i;
    s16 r;

    owner = wk->owner;
    p = (s16 *)((u8 *)wk + 0xC0);
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->dir = owner->dir;
    wk->acc_x = 0;
    wk->vel_x = 0;
    i = Rnd() & 3;
    wk->vel_y = bat_10_rate[i * 2];
    wk->acc_y = bat_10_rate[i * 2 + 1];
    *(BatV3f *)&wk->pos_fx_x = *(BatV3f *)&owner->pos_fx_x;
    r = Rnd();
    if (r & 1) {
        *((s8 *)p + 0x30) = 8;
        ef_char_set(wk, *(u8 **)((u8 *)p + 0x1C), 3);
    } else {
        *((s8 *)p + 0x30) = 4;
        ef_char_set(wk, *(u8 **)((u8 *)p + 0x1C), 2);
    }
    wk->timer = (r & 0x1F) + 0x50;
    i = Rnd() & 0x1F;
    p[1] = bat_10_pos[i * 2];
    p[2] = bat_10_pos[i * 2 + 1] - 0x10;
    if (wk->dir != 0) {
        p[1] = -p[1];
    }
    wk->pos_x = wk->pos_x + (s32)((f32)p[1] * wk->scale_x);
    wk->pos_y = wk->pos_y + (s32)((f32)p[2] * wk->scale_y);
    bat_100_move(wk);
}

void bat_100_move(PLW *wk) {
    PLW *temp_s1;
    s16 *p;
    s16 t;

    p = (s16 *)((u8 *)wk + 0xC0);
    t = wk->timer - 1;
    temp_s1 = wk->owner;
    wk->timer = t;
    if (wk->timer <= 0) {
        wk->routine_0 = 0;
    }
    wk->pos_x = temp_s1->pos_x + fptosi((f32) p[1] * wk->scale_x);
    rate_add_nm(wk);
    ef_char_move(wk);
    bat_prio_set(wk);
}

extern void (*bat_200_jp__112[])();
void bat_200();
void bat_200(PLW *wk) {
    if ((wk->unk_020 > 3) && (wk->routine_0 < 2)) {
        wk->routine_0 = 2;
    }
    bat_200_jp__112[wk->routine_0]();
}

typedef struct { s32 a, b; u16 c, pad0; s32 d; s8 e, pad1; s16 f; } BAT20E;
void bat_200_move(PLW *wk);
extern BAT20E bat_20_data[];
void bat_200_init(PLW *arg0);
void bat_200_init(PLW *arg0) {
    PLW *temp_s0;
    u8 *temp_s1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    temp_s1 = (u8 *)arg0 + 0xC0;
    if (arg0->unk_020 >= 4) {
        arg0->disp_on = 0;
        return;
    }
    arg0->disp_on = 1;
    *(s8 *)(temp_s1 + 0x30) = 8;
    arg0->dir = temp_s0->dir;
    arg0->pos_fx_x = temp_s0->pos_fx_x + (s32)(arg0->scale_x * (f32) bat_20_data[arg0->unk_020].a);
    arg0->pos_fx_y = temp_s0->pos_fx_y + (s32)(arg0->scale_y * (f32) bat_20_data[arg0->unk_020].b);
    *(s16 *)(temp_s1 + 6) = bat_20_data[arg0->unk_020].a / 0x10000;
    *(s16 *)(temp_s1 + 8) = bat_20_data[arg0->unk_020].b / 0x10000;
    *(u16 *)(temp_s1 + 0xA) = bat_20_data[arg0->unk_020].c;
    *(s32 *)(temp_s1 + 0xC) = bat_20_data[arg0->unk_020].d;
    *(s8 *)(temp_s1 + 0x10) = bat_20_data[arg0->unk_020].e;
    *(s16 *)(temp_s1 + 0x12) = bat_20_data[arg0->unk_020].f;
    ef_char_set(arg0, *(u8 **)(temp_s1 + 0x1C), 1);
    bat_200_move(arg0);
}

void bat_200_move(PLW *wk) {
    PLW *owner;
    u8 *p;
    s16 *d;

    owner = wk->owner;
    p = (u8 *)wk + 0xC0;
    if (wk->unk_020 < 4) {
        d = *(s16 **)(p + 0xC) + *(u16 *)(p + 0xA);
        *(s32 *)(p + 0x20) = *(s16 *)(p + 6) << 16;
        *(s32 *)(p + 0x24) = *(s16 *)(p + 8) << 16;
        *(s32 *)(p + 0x28) = d[0] << 16;
        *(s32 *)(p + 0x2C) = d[1] << 16;
        if (*(s32 *)(p + 0x2C) == 0) {
            if (100.0f * wk->scale_y <= (f32)wk->pos_y) {
                *(s8 *)(p + 0x11) = 1;
            }
            if (!(56.0f * wk->scale_y < (f32)wk->pos_y)) {
                *(s8 *)(p + 0x11) = 0;
            }
        }
        if (*(s8 *)(p + 0x11) != 0) {
            *(s32 *)(p + 0x2C) = -*(s32 *)(p + 0x2C);
        }
        if (wk->dir != 0) {
            *(s32 *)(p + 0x20) = -*(s32 *)(p + 0x20);
            *(s32 *)(p + 0x28) = -*(s32 *)(p + 0x28);
        }
        *(s32 *)(p + 0x20) += owner->pos_fx_x;
        *(s32 *)(p + 0x20) += *(s32 *)(p + 0x28);
        *(s32 *)(p + 0x24) += owner->pos_fx_y;
        *(s32 *)(p + 0x24) += *(s32 *)(p + 0x2C);
        if (wk->unk_020 >= 2) {
            *(s32 *)(p + 0x24) = wk->pos_fx_y;
            *(s32 *)(p + 0x24) += *(s32 *)(p + 0x2C);
        }
        wk->pos_fx_x = (s32)((f32)*(s32 *)(p + 0x20) * wk->scale_x);
        wk->pos_fx_y = (s32)((f32)*(s32 *)(p + 0x24) * wk->scale_y);
        *(s8 *)(p + 0x30) = *(s8 *)((u8 *)d + 4);
        if (*(s8 *)(p + 0x10) != 0) {
            *(u16 *)(p + 0xA) -= 4;
        } else {
            *(u16 *)(p + 0xA) += 4;
        }
        *(u16 *)(p + 0xA) &= (u32)*(u16 *)(p + 0x12);
        ef_char_move(wk);
    }
    bat_prio_set(wk);
}

extern void (*bat_300_jp__148[])();
void bat_300();
void bat_300(PLW *wk) {
    if ((wk->unk_020 > 3) && (wk->routine_0 < 2)) {
        wk->routine_0 = 2;
    }
    bat_300_jp__148[wk->routine_0]();
}

void bat_300_init(PLW *arg0);
void bat_300_init(PLW *arg0) {
    struct copy3 { f32 x, y, z; };
    PLW *temp_s0;
    u8 *temp_s1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    temp_s1 = (u8 *)arg0 + 0xC0;
    if (arg0->unk_020 >= 4) {
        arg0->disp_on = 0;
        return;
    }
    arg0->disp_on = 1;
    *(s8 *)(temp_s1 + 0x30) = 8;
    arg0->dir = temp_s0->dir;
    *(struct copy3 *)((u8 *)arg0 + 0x3C) = *(struct copy3 *)((u8 *)temp_s0 + 0x3C);
    arg0->pos_fx_x = temp_s0->pos_fx_x + (s32)(arg0->scale_x * (f32) bat_20_data[arg0->unk_020].a);
    arg0->pos_fx_y = temp_s0->pos_fx_y + (s32)(arg0->scale_y * (f32) bat_20_data[arg0->unk_020].b);
    *(s16 *)(temp_s1 + 6) = bat_20_data[arg0->unk_020].a / 0x10000;
    *(s16 *)(temp_s1 + 8) = bat_20_data[arg0->unk_020].b / 0x10000;
    *(u16 *)(temp_s1 + 0xA) = bat_20_data[arg0->unk_020].c;
    *(s32 *)(temp_s1 + 0xC) = bat_20_data[arg0->unk_020].d;
    *(s8 *)(temp_s1 + 0x10) = bat_20_data[arg0->unk_020].e;
    *(s16 *)(temp_s1 + 0x12) = bat_20_data[arg0->unk_020].f;
    *(s16 *)(temp_s1 + 0x12) = *(s16 *)(temp_s1 + 0x12) ^ 1;
    ef_char_set(arg0, *(u8 **)(temp_s1 + 0x1C), 1);
    bat_200_move(arg0);
}

void bat_400(PLW *wk) {
    bat_400_jp__163[wk->routine_0]();
}

M2C_UNK bat_400_move(PLW *wk);
void bat_400_init(PLW *arg0);
void bat_400_init(PLW *arg0) {
    PLW *owner;
    u8 *temp_a3;

    owner = arg0->owner;
    arg0->routine_0 += 1;
    temp_a3 = (u8 *)arg0 + 0xC0;
    if (arg0->unk_020 >= 4) {
        arg0->disp_on = 0;
        return;
    }
    arg0->disp_on = 1;
    *(s8 *)(temp_a3 + 0x30) = 8;
    arg0->dir = owner->dir;
    ef_char_set(arg0, *(u8 **)(temp_a3 + 0x1C), 1);
    bat_400_move(arg0);
}

typedef struct {
    s16 x;
    s16 y;
    s8 dir;
    s8 pad5;
    s8 unk6;
    s8 pad7;
} Bat40Data;
extern Bat40Data bat_40_data[][4];
M2C_UNK bat_400_move(PLW *wk) {
    PLW *owner = wk->owner;
    u8 *p = (u8 *)wk + 0xC0;

    if (wk->unk_020 < 4) {
        Bat40Data *d = &bat_40_data[owner->frame->eff_no][wk->unk_020];
        s16 x = d->x;

        if (wk->dir != 0) {
            wk->pos_x = owner->pos_x + (s32)((f32)x * wk->scale_x);
        } else {
            wk->pos_x = owner->pos_x - (s32)((f32)x * wk->scale_x);
        }
        wk->pos_y = owner->pos_y + (s32)((f32)d->y * wk->scale_y);
        wk->dir = owner->dir;
        { s32 e = d->dir; wk->dir ^= e; }
        *(s8 *)(p + 0x30) = d->unk6;
        ef_char_move(wk);
    }
    bat_prio_set(wk);
}

extern void (*bat_500_jp__185[])();
void bat_500();
void bat_500(PLW *wk) {
    if ((wk->unk_020 > 3) && (wk->routine_0 < 2)) {
        wk->routine_0 = 2;
    }
    bat_500_jp__185[wk->routine_0]();
}

void bat_500_move(PLW *wk);
extern u8 bat_50_data[];
void bat_500_init(PLW *arg0);
void bat_500_init(PLW *arg0) {
    struct copy3 { f32 x, y, z; };
    PLW *temp_a2;
    u8 *temp_s0;

    temp_a2 = arg0->owner;
    arg0->routine_0 += 1;
    temp_s0 = (u8 *)((u8 *)arg0 + 0xC0);
    if (arg0->unk_020 >= 3) {
        arg0->disp_on = 0;
        return;
    }
    arg0->disp_on = 1;
    *(s8 *)(temp_s0 + 0x30) = 8;
    arg0->dir = temp_a2->dir;
    *(struct copy3 *)((u8 *)arg0 + 0x3C) = *(struct copy3 *)((u8 *)temp_a2 + 0x3C);
    *(s16 *)(temp_s0 + 2) = *(s16 *)(bat_50_data + (arg0->unk_020 * 6));
    if (arg0->dir == 0) {
        *(s16 *)(temp_s0 + 2) = -*(s16 *)(temp_s0 + 2);
    }
    arg0->pos_x = arg0->pos_x + (s32)((f32) *(s16 *)(temp_s0 + 2) * arg0->scale_x);
    { f32 t = (f32) *((s16 *)&bat_50_data[2] + (arg0->unk_020 * 3)); arg0->pos_y = arg0->pos_y + (s32)(t * arg0->scale_y); }
    *(s8 *)(temp_s0 + 0x30) = *((s8 *)&bat_50_data[4] + (arg0->unk_020 * 6));
    ef_char_set(arg0, *(u8 **)(temp_s0 + 0x1C), 1);
    bat_500_move(arg0);
}

void bat_500_move(PLW *wk) {
    PLW *temp_s0;
    s16 *p;

    p = (s16 *)((u8 *)wk + 0xC0);
    temp_s0 = wk->owner;
    if (wk->unk_020 < 3) {
        wk->pos_x = temp_s0->pos_x + (s32)((f32) p[1] * wk->scale_x);
        ef_char_move(wk);
    }
    bat_prio_set(wk);
}

extern void (*bat_700_jp__208[])();
void bat_700();
void bat_700(PLW *wk) {
    bat_700_jp__208[wk->routine_0]();
}

void bat_700_move(PLW *wk);
struct copy3 { f32 x,y,z; };
extern u8 bat_70_data[];
void bat_700_init(PLW *arg0);
void bat_700_init(PLW *arg0) {
    PLW *temp_a3;
    s16 *temp_v0;

    temp_a3 = arg0->owner;
    temp_v0 = (s16 *)((u8 *)arg0 + 0xC0);
    arg0->routine_0 += 1;
    arg0->disp_on = 1;
    arg0->dir = temp_a3->dir;
    *(struct copy3 *)((u8 *)arg0 + 0x3C) = *(struct copy3 *)((u8 *)temp_a3 + 0x3C);
    M2C_FIELD(arg0, s16 *, 0xC2) = *(s16 *)(bat_70_data + (arg0->unk_020 * 6));
    if (arg0->dir == 0) {
        temp_v0[1] = -temp_v0[1];
    }
    temp_v0[2] = *((s16 *)&bat_70_data[2] + (arg0->unk_020 * 3));
    M2C_FIELD(temp_v0, s8 *, 0x30) = *((s8 *)&bat_70_data[4] + (arg0->unk_020 * 6));
    ef_char_set(arg0, M2C_FIELD(temp_v0, u8 **, 0x1C), 1);
    bat_700_move(arg0);
}

void bat_700_move(PLW *wk) {
    PLW *temp_s1;
    s16 *p;

    temp_s1 = wk->owner;
    p = (s16 *)((u8 *)wk + 0xC0);
    wk->dir = temp_s1->dir;
    wk->pos_x = temp_s1->pos_x + fptosi((f32) p[1] * wk->scale_x);
    wk->pos_y = temp_s1->pos_y + fptosi((f32) p[2] * wk->scale_y);
    ef_char_move(wk);
    bat_prio_set(wk);
}

extern void (*bat_800_jp__223[])();
void bat_800();
void bat_800(PLW *wk) {
    bat_800_jp__223[wk->routine_0]();
}

void bat_800_move(PLW *wk);
void bat_800_init(PLW *arg0);
void bat_800_init(PLW *arg0) {
    PLW *temp_t0;
    u8 *p;
    s32 temp_s2;

    temp_t0 = arg0->owner;
    p = (u8 *)arg0 + 0xC0;
    arg0->routine_0 += 1;
    arg0->disp_on = 1;
    arg0->unk_0BC[0x34] = 8;
    arg0->dir = temp_t0->dir;
    *(struct copy3 *)((u8 *)arg0 + 0x3C) = *(struct copy3 *)((u8 *)temp_t0 + 0x3C);
    temp_s2 = temp_t0->pos_y;
    arg0->pos_y = temp_s2 + (s32)(56.0f * arg0->scale_y);
    arg0->vel_y = bat_80_data[arg0->unk_020 * 6 + 1];
    arg0->acc_y = bat_80_data[arg0->unk_020 * 6 + 4];
    *(s32 *)(p + 0x18) = bat_80_data[arg0->unk_020 * 6 + 5];
    if (arg0->dir != 0) {
        arg0->vel_x = bat_80_data[arg0->unk_020 * 6 + 0];
        arg0->acc_x = bat_80_data[arg0->unk_020 * 6 + 2];
        *(s32 *)(p + 0x14) = bat_80_data[arg0->unk_020 * 6 + 3];
    } else {
        arg0->vel_x = -bat_80_data[arg0->unk_020 * 6 + 0];
        arg0->acc_x = -bat_80_data[arg0->unk_020 * 6 + 2];
        *(s32 *)(p + 0x14) = -bat_80_data[arg0->unk_020 * 6 + 3];
    }
    arg0->timer = 0x3C;
    ef_char_set(arg0, *(u8 **)(p + 0x1C), 1);
    bat_800_move(arg0);
}

void bat_800_move(PLW *wk) {
    u8 *p = (u8 *)wk + 0xC0;
    s32 temp_a3;

    wk->timer -= 1;
    if (wk->timer <= 0) {
        wk->routine_0 += 1;
        *(s32 *)(p + 0x28) = (s32) wk->pos_fx_x;
        temp_a3 = wk->pos_fx_y;
        *(s32 *)(p + 0x2C) = temp_a3;
        wk->vel_x = 0x10000;
        wk->acc_x = -0x1000;
        wk->vel_y = 0xC000;
        wk->acc_y = -0x800;
        if (wk->unk_020 & 2) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        if (wk->unk_020 & 1) {
            wk->vel_y = -wk->vel_y;
            wk->acc_y = -wk->acc_y;
        }
        ef_char_move(wk);
    } else {
        rate_add_sub(wk, p);
        ef_char_move(wk);
    }
    bat_prio_set(wk);
}

void bat_800_die(PLW *wk);
void bat_800_die(PLW *wk) {
    u8 *p = (u8 *)wk + 0xC0;

    if (wk->vel_y < 0 && wk->pos_fx_y <= *(s32 *)(p + 0x2C)) {
        if (wk->pos_fx_y == *(s32 *)(p + 0x2C)) {
            goto block_y_end;
        }
        if (wk->acc_y < 0) {
            wk->acc_y = -wk->acc_y;
        }
    }
    if (wk->pos_fx_y > *(s32 *)(p + 0x2C)) {
        if (wk->acc_y >= 0) {
            wk->acc_y = -wk->acc_y;
        }
    }
block_y_end:
    if (wk->vel_x < 0 && wk->pos_fx_x <= *(s32 *)(p + 0x28)) {
        if (wk->pos_fx_x == *(s32 *)(p + 0x28)) {
            goto block_x_end;
        }
        if (wk->acc_x < 0) {
            wk->acc_x = -wk->acc_x;
        }
    }
    if (wk->pos_fx_x > *(s32 *)(p + 0x28)) {
        if (wk->acc_x >= 0) {
            wk->acc_x = -wk->acc_x;
        }
    }
block_x_end:
    rate_add_nm(wk);
    ef_char_move();
    bat_prio_set(wk);
}

extern void (*bat_900_jp__284[])();
void bat_900();
void bat_900(PLW *wk) {
    if ((wk->unk_020 > 3) && (wk->routine_0 < 2)) {
        wk->routine_0 = 2;
    }
    bat_900_jp__284[wk->routine_0]();
}

void bat_900_init(PLW *wk);
void bat_900_init(PLW *wk) {
    PLW *owner;
    s16 *p;
    s16 i;
    s16 r;

    owner = wk->owner;
    p = (s16 *)((u8 *)wk + 0xC0);
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->dir = owner->dir;
    wk->acc_x = 0;
    wk->vel_x = 0;
    i = Rnd() & 3;
    wk->vel_y = bat_10_rate[i * 2];
    wk->acc_y = bat_10_rate[i * 2 + 1];
    *(BatV3f *)&wk->pos_fx_x = *(BatV3f *)&owner->pos_fx_x;
    r = Rnd();
    if (r & 1) {
        *((s8 *)p + 0x30) = 8;
    } else {
        *((s8 *)p + 0x30) = 4;
    }
    ef_char_set(wk, *(u8 **)((u8 *)p + 0x1C), 3);
    wk->timer = (r & 0x1F) + 0x50;
    i = Rnd() & 0x1F;
    p[1] = bat_10_pos[i * 2];
    p[2] = bat_10_pos[i * 2 + 1] - 0x10;
    if (wk->dir != 0) {
        p[1] = -p[1];
    }
    wk->pos_x = wk->pos_x + (s32)((f32)p[1] * wk->scale_x);
    wk->pos_y = wk->pos_y + (s32)((f32)p[2] * wk->scale_y);
    bat_100_move(wk);
}

extern void (*bat_a00_jp__306[])();
void bat_a00();
void bat_a00(PLW *wk) {
    bat_a00_jp__306[wk->routine_0]();
}

void bat_a00_move();
struct a0d { s16 x, y; };
struct bv3 { f32 x, y, z; };
extern struct a0d bat_a0_data[];
void bat_a00_init(PLW *arg0);
void bat_a00_init(PLW *arg0) {
    PLW *temp_a3;
    s32 var_v1;
    u8 *temp_s0;

    temp_a3 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->disp_on = 1;
    arg0->dir = temp_a3->dir;
    arg0->unk_0BC[0x34] = 4;
    *(struct bv3 *)((u8 *)arg0 + 0x3C) = *(struct bv3 *)((u8 *)temp_a3 + 0x3C);
    temp_s0 = (u8 *)arg0 + 0xC0;
    if (arg0->unk_020 < 6) {
        temp_s0[0x30] = 8;
    }
    var_v1 = bat_a0_data[arg0->unk_020].x;
    if (arg0->dir == 0) {
        var_v1 = (s16) -var_v1;
    }
    arg0->pos_x = arg0->pos_x + (s32)((f32) var_v1 * arg0->scale_x);
    var_v1 = bat_a0_data[arg0->unk_020].y;
    arg0->pos_y = arg0->pos_y + (s32)((f32) var_v1 * arg0->scale_y);
    ef_char_set(arg0, *(u8 **)(temp_s0 + 0x1C), 1);
    bat_a00_move(arg0);
}

void bat_a00_move(PLW *wk) {
    ef_char_move();
    bat_prio_set(wk);
}

extern void (*PRIO_BAT_FR00_jp__323[])();
void bat_b00();
void bat_b00(PLW *wk) {
    PRIO_BAT_FR00_jp__323[wk->routine_0]();
}

void bat_b00_move(void *arg0);
extern u8 BAT_b00_data[];
void bat_b00_init(PLW *arg0);
void bat_b00_init(PLW *arg0) {
    struct copy3 { f32 x, y, z; };
    PLW *temp_a2;
    u8 *temp_v0;

    temp_a2 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->unk_0BC[0x34] = 8;
    arg0->dir = temp_a2->dir;
    *(struct copy3 *)((u8 *)arg0 + 0x3C) = *(struct copy3 *)((u8 *)temp_a2 + 0x3C);
    temp_v0 = (u8 *)arg0 + 0xC0;
    if (arg0->unk_020 >= 5) {
        *(s8 *)(temp_v0 + 0x30) = 8;
    }
    arg0->vel_x = *((s32 *)&BAT_b00_data[0] + (arg0->unk_020 * 6));
    arg0->acc_x = *((s32 *)&BAT_b00_data[8] + (arg0->unk_020 * 6));
    *(s32 *)(temp_v0 + 0x28) = *((s32 *)&BAT_b00_data[0xC] + (arg0->unk_020 * 6));
    arg0->vel_y = *((s32 *)&BAT_b00_data[4] + (arg0->unk_020 * 6));
    arg0->acc_y = *((s32 *)&BAT_b00_data[0x10] + (arg0->unk_020 * 6));
    *(s32 *)(temp_v0 + 0x2C) = *((s32 *)&BAT_b00_data[0x14] + (arg0->unk_020 * 6));
    if (arg0->dir == 0) {
        arg0->vel_x = -arg0->vel_x;
        arg0->acc_x = -arg0->acc_x;
        *(s32 *)(temp_v0 + 0x28) = -*(s32 *)(temp_v0 + 0x28);
    }
    arg0->timer = 0x1E;
    ef_char_set(arg0, *(u8 **)(temp_v0 + 0x1C), 1);
    bat_b00_move(arg0);
}

void bat_b00_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x3c]; s32 v; } *fa_arg0_3C;
    struct { s8 p[0x40]; s32 v; } *fa_arg0_40;
    struct { s8 p[0x98]; s32 v; } *fa_arg0_98;
    struct { s8 p[0x9c]; s32 v; } *fa_arg0_9C;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    void *temp_s0;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_9C = (void *)arg0;
    fa_arg0_98 = (void *)arg0;
    fa_arg0_40 = (void *)arg0;
    fa_arg0_3C = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
    temp_s0 = (u8 *)arg0 + 0xC0;
    if (fa_arg0_1C->v <= 0) {
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
    }
    fa_arg0_98->v -= M2C_FIELD(temp_s0, s32 *, 0x28);
    fa_arg0_3C->v += fptosi(M2C_FIELD(arg0, f32 *, 0x48) * (f32) (fa_arg0_98->v + M2C_FIELD(arg0, s32 *, 0x90)));
    fa_arg0_9C->v -= M2C_FIELD(temp_s0, s32 *, 0x2C);
    fa_arg0_40->v += fptosi(M2C_FIELD(arg0, f32 *, 0x4C) * (f32) (fa_arg0_9C->v + M2C_FIELD(arg0, s32 *, 0x94)));
    ef_char_move(arg0);
    bat_prio_set(arg0);
}

void bat_b00_die();
void bat_b00_die(PLW *wk) {
    ef_char_move();
    bat_prio_set(wk);
}

extern void (*bat_c00_jp__346[])();
void bat_c00();
void bat_c00(PLW *wk) {
    bat_c00_jp__346[wk->routine_0]();
}

void bat_c00_move(PLW *wk);
typedef struct { s16 a, b; s32 c, d; s8 e; u8 pad[3]; } BATC0E;
extern BATC0E bat_c0_data[];
void bat_c00_init(PLW *arg0);
void bat_c00_init(PLW *arg0) {
    struct copy3 { f32 x, y, z; };
    PLW *temp_t0;
    u8 *temp_s0;

    temp_t0 = arg0->owner;
    arg0->routine_0 += 1;
    temp_s0 = (u8 *)arg0 + 0xC0;
    if (arg0->unk_020 >= 2) {
        arg0->disp_on = 0;
        return;
    }
    arg0->disp_on = 1;
    arg0->dir = temp_t0->dir;
    *(struct copy3 *)((u8 *)arg0 + 0x3C) = *(struct copy3 *)((u8 *)temp_t0 + 0x3C);
    *(s16 *)(temp_s0 + 2) = bat_c0_data[arg0->unk_020].a;
    *(s16 *)(temp_s0 + 4) = bat_c0_data[arg0->unk_020].b;
    arg0->vel_x = bat_c0_data[arg0->unk_020].c;
    arg0->vel_y = bat_c0_data[arg0->unk_020].d;
    if (arg0->dir == 0) {
        *(s16 *)(temp_s0 + 2) = -*(s16 *)(temp_s0 + 2);
        arg0->vel_x = -arg0->vel_x;
    }
    arg0->pos_x = arg0->pos_x + (s32)((f32) *(s16 *)(temp_s0 + 2) * arg0->scale_x);
    arg0->pos_y = arg0->pos_y + (s32)((f32) *(s16 *)(temp_s0 + 4) * arg0->scale_y);
    arg0->acc_y = 0;
    arg0->acc_x = 0;
    *(s8 *)(temp_s0 + 0x30) = bat_c0_data[arg0->unk_020].e;
    ef_char_set(arg0, *(u8 **)(temp_s0 + 0x1C), 1);
    bat_c00_move(arg0);
}

void bat_c00_move(PLW *wk) {
    s8 state = wk->unk_020;
    s32 limit = 2;
    if (limit > state) {
        rate_add_nm(wk);
        ef_char_move();
    }
    bat_prio_set(wk);
}

extern void (*bat_d00_jp__366[])();
void bat_d00();
void bat_d00(PLW *wk) {
    bat_d00_jp__366[wk->routine_0]();
}

typedef struct { s32 a[6]; } BATD0E;
typedef struct { s16 a, b; } BATD0P;
extern BATD0E bat_d0_data[];
extern BATD0P bat_d0_pos[];
void bat_d00_init(PLW *arg0);
void bat_d00_init(PLW *arg0) {
    struct copy3 { f32 x, y, z; };
    PLW *temp_t0;
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0xC0;
    temp_t0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->disp_on = 1;
    arg0->unk_0BC[0x34] = 4;
    arg0->dir = temp_t0->dir;
    *(struct copy3 *)((u8 *)arg0 + 0x3C) = *(struct copy3 *)((u8 *)temp_t0 + 0x3C);
    M2C_FIELD(arg0, s16 *, 0xC2) = bat_d0_pos[arg0->unk_020].a;
    M2C_FIELD(arg0, s16 *, 0xC4) = bat_d0_pos[arg0->unk_020].b;
    arg0->pos_y = arg0->pos_y + (s32)((f32) M2C_FIELD(arg0, s16 *, 0xC4) * arg0->scale_x);
    arg0->vel_x = bat_d0_data[arg0->unk_020].a[0];
    arg0->acc_x = bat_d0_data[arg0->unk_020].a[2];
    *(s32 *)(temp_s0 + 0x28) = bat_d0_data[arg0->unk_020].a[3];
    arg0->vel_y = bat_d0_data[arg0->unk_020].a[1];
    arg0->acc_y = bat_d0_data[arg0->unk_020].a[4];
    *(s32 *)(temp_s0 + 0x2C) = bat_d0_data[arg0->unk_020].a[5];
    if (arg0->dir == 0) {
        arg0->vel_x = -arg0->vel_x;
        arg0->acc_x = -arg0->acc_x;
        *(s32 *)(temp_s0 + 0x28) = -*(s32 *)(temp_s0 + 0x28);
    }
    arg0->timer = 0x3C;
    ef_char_set(arg0, *(u8 **)(temp_s0 + 0x1C), 1);
}

void bat_d00_move(PLW *wk) {
    u8 *p;
    s32 t;

    p = (u8 *)wk + 0xC0;
    wk->timer -= 1;
    if (wk->timer <= 0) {
        wk->routine_0 += 1;
        *(s32 *)(p + 0x28) = wk->pos_fx_x;
        *(s32 *)(p + 0x2C) = wk->pos_fx_y;
        wk->vel_x = 0x10000;
        wk->acc_x = -0x1000;
        wk->vel_y = 0xC000;
        wk->acc_y = -0x800;
        if (wk->unk_020 & 2) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        if (wk->unk_020 & 1) {
            wk->vel_y = -wk->vel_y;
            wk->acc_y = -wk->acc_y;
        }
        ef_char_move(wk);
    } else {
        wk->acc_x -= *(s32 *)(p + 0x28);
        wk->dir = 1;
        t = wk->vel_x + wk->acc_x;
        if (t >= 0) {
            wk->dir = 0;
        }
        wk->pos_fx_x += (s32)((f32)t * wk->scale_x);
        wk->acc_y -= *(s32 *)(p + 0x2C);
        wk->pos_fx_y += (s32)(wk->scale_y * (f32)(wk->acc_y + wk->vel_y));
        ef_char_move(wk);
    }
    bat_prio_set(wk);
}


void bat_d00_die(PLW *wk);
void bat_d00_die(PLW *wk) {
    u8 *p = (u8 *)wk + 0xC0;

    if (wk->vel_y < 0 && wk->pos_fx_y <= *(s32 *)(p + 0x2C)) {
        if (wk->pos_fx_y == *(s32 *)(p + 0x2C)) {
            goto block_y_end;
        }
        if (wk->acc_y < 0) {
            wk->acc_y = -wk->acc_y;
        }
    }
    if (wk->pos_fx_y > *(s32 *)(p + 0x2C)) {
        if (wk->acc_y >= 0) {
            wk->acc_y = -wk->acc_y;
        }
    }
block_y_end:
    if (wk->vel_x < 0 && wk->pos_fx_x <= *(s32 *)(p + 0x28)) {
        if (wk->pos_fx_x == *(s32 *)(p + 0x28)) {
            goto block_x_end;
        }
        if (wk->acc_x < 0) {
            wk->acc_x = -wk->acc_x;
        }
    }
    if (wk->pos_fx_x > *(s32 *)(p + 0x28)) {
        if (wk->acc_x >= 0) {
            wk->acc_x = -wk->acc_x;
        }
    }
block_x_end:
    rate_add_nm(wk);
    ef_char_move(wk);
    bat_prio_set(wk);
}

void pl0e_bat_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pl0e_bat_erase(PLW *wk) {
    Push_work();
}
