#include "common.h"
#include "plw.h"
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern f32 id0a_pos2__443[5][3];
extern f32 id0a_pos__442[5][3];
#include "m2c.h"
extern void (*dm08_id_jmp__254[])();
static void dm08_mv();
void dm08_id01_move();
void dm08_id00_move();
void dm08_id00_init();

typedef struct { f32 x, y, z; } V3;
extern u8 model_work[];
extern u8 RankingWork[];
extern u8 dm08_ang_tbl[];
extern u8 dm08_pos_tbl[];
extern u8 dm08_set_tbl[];
void Dm08_set(void);
void Dm08_set(void) {
    s32 i;
    s32 s1;
    s8 *t;
    u8 *rw;
    PLW *p;

    s1 = Sys->unk_000[0x26] & 1;
    if (s1 != 0) {
        rw = RankingWork + (Sys->unk_03B[0x1D] + 3) * 0x160;
    } else {
        rw = RankingWork + Sys->unk_03B[0x1D] * 0x160;
    }
    t = (s8 *)dm08_set_tbl;
    for (i = 0; i < 0x19; i++, t += 6) {
        p = (PLW *) (Pull_work(0, 5, 0));
        p->move = dm08_mv;
        p->disp_on = 1;
        p->step = *(u8 *)t;
        p->model_id = *(u16 *)t;
        p->model = model_work + 0x40;
        p->unk_020 = t[2];
        p->unk_021 = t[3];
        p->unk_023 = t[4];
        p->disp_flags |= 0xF;
        *(V3 *)((u8 *)p + 0x30) = *(V3 *)(dm08_pos_tbl + p->unk_020 * 0xC);
        *(V3 *)((u8 *)p + 0x7C) = *(V3 *)(dm08_ang_tbl + (u8)p->unk_021 * 0xC);
        M2C_FIELD(p, u8 **, 0x14) = rw;
        p->routine_2 = s1;
    }
    sel_item00_set();
}


extern s8 gp_buff[8];

s8 get_gp_pts(s8 arg0) {
    return gp_buff[arg0];
}

void rank_set_sub(s32 v, s8 n);
void rank_set_sub(s32 v, s8 n) {
#pragma divbyzerocheck on
    s32 i;
    s32 p;
    s32 started;
    u8 *buf;

    for (i = 0; i < n; i++) {
        gp_buff[i] = -1;
    }
    {u8 *buf2 = (u8 *)gp_buff; buf=buf2;}
    if (v == 0) {
        if (n == 7) {
            gp_buff[2] = -1;
            gp_buff[1] = -1;
            gp_buff[0] = -1;
            gp_buff[3] = 0;
            gp_buff[6] = 0;
            gp_buff[5] = 0;
            gp_buff[4] = 0;
        } else {
            gp_buff[2] = 0;
        }
    } else {
        p = 1;
        for (i = 0; i < n - 1; i++) {
            p *= 10;
        }
        started = 0;
        for (i = 0; i < n; i++) {
            if (v >= p) {
                buf[i] = v / p;
                started = 1;
            } else if (started) {
                buf[i] = 0;
            }
            v = v % p;
            p = p / 10;
        }
    }
}

extern void (*dm08_id00_jmp__259[2])();
extern void (*dm08_id01_jmp__272[2])();
extern void (*dm08_id02_jmp__287[2])();
extern void (*dm08_id03_jmp__319[2])();
extern u8 model_work[];
static void *rank_pull_sub(void *arg0, s32 arg1, s8 arg2, s32 arg3, s32 arg4);
static void *rank_pull_sub(void *arg0, s32 arg1, s8 arg2, s32 arg3, s32 arg4) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(arg1, 5, 2));
    M2C_FIELD(temp_v0, void (**)(), 0x10) = dm08_mv;
    M2C_FIELD(temp_v0, s8 *, 2) = 0;
    M2C_FIELD(temp_v0, s8 *, 7) = arg3;
    M2C_FIELD(temp_v0, s16 *, 0x88) = arg3;
    M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) M2C_FIELD(arg1, s8 *, 0x20);
    if (arg2 < 0) {
        M2C_FIELD(temp_v0, u8 *, 0x21) = 0xFF;
    } else {
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
    }
    M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) arg4;
    M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) ((u8 *)arg0 + 0xC0);
    M2C_FIELD(temp_v0, void **, 0x18) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x1000);
    M2C_FIELD(temp_v0, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    return temp_v0;
}

typedef struct {
    s8 unk_00[4];
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
    s8 unk_07;
    s8 name[3];
    s8 unk_0B;
    s32 unk_0C;
    s8 unk_10[0x10];
} RANK_REC;
typedef struct {
    RANK_REC rec[11];
} RANK_GRP;
extern s8 name_uv_tbl[];
void Set_rank_name(s32 n);
void Set_rank_name(s32 n) {
    RANK_REC *rec;
    PLW *p;
    PLW *first;
    PLW *w;
    s32 i;
    s32 flag;

    flag = Sys->unk_000[0x26] & 1;
    if (flag != 0) {
        rec = (RANK_REC *)((n - 1) * 0x20 + (s32)&((RANK_GRP *)RankingWork)[Sys->unk_03B[0x1D] + 3]);
    } else {
        rec = (RANK_REC *)((n - 1) * 0x20 + (s32)&((RANK_GRP *)RankingWork)[Sys->unk_03B[0x1D]]);
    }
    p = (PLW *)Pull_work(0, 5, 0);
    p->move = dm08_mv;
    p->disp_on = 0;
    p->step = 0x27;
    p->model_id = p->step;
    p->model = model_work + 0x40;
    p->unk_020 = n;
    p->unk_021 = name_uv_tbl[rec->name[0]];
    p->unk_023 = 4;
    p->disp_flags |= 3;
    p->link = (PLW *)rec;
    first = p;
    for (i = 1; i < 3; i++) {
        p = (PLW *)Pull_work((s32)p, 5, 2);
        p->move = dm08_mv;
        p->disp_on = 0;
        p->step = i + 0x27;
        p->model_id = p->step;
        p->model = model_work + 0x40;
        p->unk_020 = n;
        p->unk_021 = name_uv_tbl[rec->name[i]];
        p->unk_023 = 5;
        *(s8 **)p->unk_0BC = &first->unk_0BC[4];
        p->owner = first;
        p->disp_flags |= 0x1000;
        p->link = first->link;
    }
    if (flag == 0) {
        rank_set_sub(rec->unk_0C, 7);
        w = rank_pull_sub(first, (s32)p, gp_buff[0], 0x2A, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[1], 0x2B, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[2], 0x2C, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[3], 0x2D, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[4], 0x2F, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[5], 0x30, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[6], 0x31, 6);
        w = rank_pull_sub(first, (s32)w, 0, 0x2E, 7);
        if (rec->unk_04 != 0) {
            for (i = 0; i < 3; i++) {
                w = rank_pull_sub(first, (s32)w, name_uv_tbl[rec->name[i]], (u16)(i + 0x32), 0xB);
            }
            w = rank_pull_sub(first, (s32)w, gp_buff[0], 0x35, 0xC);
            w = rank_pull_sub(first, (s32)w, gp_buff[1], 0x36, 0xC);
            w = rank_pull_sub(first, (s32)w, gp_buff[2], 0x37, 0xC);
            w = rank_pull_sub(first, (s32)w, gp_buff[3], 0x38, 0xC);
            w = rank_pull_sub(first, (s32)w, gp_buff[4], 0x3A, 0xC);
            w = rank_pull_sub(first, (s32)w, gp_buff[5], 0x3B, 0xC);
            w = rank_pull_sub(first, (s32)w, gp_buff[6], 0x3C, 0xC);
            rank_pull_sub(first, (s32)w, 0, 0x39, 0xD);
        }
    } else {
        rank_set_sub(rec->unk_06, 3);
        w = rank_pull_sub(first, (s32)p, gp_buff[0], 0x2A, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[1], 0x2B, 6);
        w = rank_pull_sub(first, (s32)w, gp_buff[2], 0x2C, 6);
        if (rec->unk_06 > 1) {
            w = rank_pull_sub(first, (s32)w, 0, 0x50, 7);
        } else {
            w = rank_pull_sub(first, (s32)w, 0, 0x3D, 7);
        }
        if (rec->unk_04 != 0) {
            for (i = 0; i < 3; i++) {
                w = rank_pull_sub(first, (s32)w, name_uv_tbl[rec->name[i]], (u16)(i + 0x32), 0xB);
            }
            for (i = 0; i < 3; i++) {
                w = rank_pull_sub(first, (s32)w, gp_buff[i], (u16)(i + 0x35), 0xC);
            }
            if (rec->unk_06 > 1) {
                rank_pull_sub(first, (s32)w, 0, 0x51, 0xD);
            } else {
                rank_pull_sub(first, (s32)w, 0, 0x3E, 0xD);
            }
        }
    }
}

static void set_groove_sub(s32 arg0, s8 arg1, s8 arg2, u8 arg3);
void SetGroove(s32 arg0, s32 arg1);
void SetGroove(s32 arg0, s32 arg1) {
    s32 i;
    s32 v;
    s32 lo;
    s32 t;
    s32 j;
    PLW *p;
    s8 *q;
    s8 *base;

    base = (s8 *)arg0;
    base -= (0xA - arg1) << 5;
    i = 0;
    q = base;
    do {
        p = (PLW *) (Pull_work(0, 5, 1));
        p->move = dm08_mv;
        p->disp_on = 0;
        p->unk_023 = 8;
        p->unk_020 = q[5];
        p->unk_021 = i;
        i++;
        q += 0x20;
        p->model_id = p->unk_020 + 0x1C;
        p->model = model_work + 0x40;
        p->disp_flags |= 0x11;
    } while (i < 5);
    if (!(Sys->unk_000[0x26] & 1)) {
        j = 0;
        do {
            t = base[7];
            if (t != 0) {
                v = (s8)t;
                lo = v & 0x7F;
                if (lo != 0) {
                    set_groove_sub((s32)base, 9, lo, j);
                    set_groove_sub((s32)base, 0xA, lo, j);
                }
                if (v & 0x80) {
                    set_groove_sub((s32)base, 9, v, j);
                    set_groove_sub((s32)base, 0xA, v, j);
                }
            }
            j++;
            base += 0x20;
        } while (j < 5);
    }
}

static void set_groove_sub(s32 arg0, s8 arg1, s8 arg2, u8 arg3) {
    PLW *temp_v0;

    temp_v0 = (PLW *) (Pull_work(0, 5, 1));
    M2C_FIELD(temp_v0, void (**)(), 0x10) = dm08_mv;
    temp_v0->disp_on = 0;
    temp_v0->unk_023 = arg1;
    temp_v0->unk_021 = arg3;
    arg2 = arg2 ^ 3;
    temp_v0->disp_flags = (s32) (temp_v0->disp_flags | 0x11);
    if (arg2 & 0x80) {
        temp_v0->unk_022 = 0;
        if ((arg2 & 0x7F) != 3) {
            temp_v0->unk_022 = 1;
        }
        arg2 = 4;
    }
    temp_v0->unk_020 = arg2;
    if (arg1 == 9) {
        if (arg2 == 4) {
            temp_v0->model_id = 0x52;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
        } else {
            temp_v0->model_id = arg2 + 0x23;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
        }
    } else if (arg2 == 4) {
        temp_v0->model_id = 0x53;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
    } else {
        temp_v0->model_id = 0x26;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
    }
}

static void dm08_mv(PLW *wk) {
    dm08_id_jmp__254[wk->unk_023]();
}

void dm08_id00();
void dm08_id00(PLW *wk) {
    dm08_id00_jmp__259[wk->routine_0]();
}

void dm08_id00_init(PLW *wk) {

}

void dm08_id00_move(PLW *wk) {

}

void dm08_id01();
void dm08_id01(PLW *wk) {
    dm08_id01_jmp__272[wk->routine_0]();
}

extern u8 model_work[];
void dm08_id01_init();
void dm08_id01_init(PLW *wk) {
    wk->routine_0 += 1;
    if (wk->routine_2 != 0) {
        wk->step = 0x4F;
    }
    wk->model_id = (s16) wk->step;
    wk->model = (void *) (model_work + 0x40);
}

void dm08_id01_move(PLW *wk) {

}

void dm08_id02();
void dm08_id02(PLW *wk) {
    dm08_id02_jmp__287[wk->routine_0]();
}

void dm08_id02_init();
void dm08_id02_init(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_flags = (s32) (wk->disp_flags & ~0xE);
    wk->disp_flags = (s32) (wk->disp_flags | 0x4000);
    wk->unk_054_bits = 0x3B800000;
    wk->unk_058_bits = 0x3B800000;
}

f32 flCos(f32);
f32 flSin(f32);
void dm08_id02_move(PLW *wk);
void dm08_id02_move(PLW *wk) {
    s32 temp_a1;
    u8 temp_a2;

    temp_a2 = (u8) wk->unk_021;
    temp_a1 = M2C_FIELD(Sys, s16 *, 0x14) + 3 + temp_a2;
    if ((temp_a1 < 0x1F) && (temp_a1 > 0) && (Sys->unk_000[5] != 0)) {
        M2C_FIELD(wk, f32 *, 0x100) = (f32) (0.125f * (f32) ((temp_a1 - 1) % 8));
        M2C_FIELD(wk, f32 *, 0x104) = (f32) (0.125f * (f32) ((temp_a1 - 1) / 8));
        wk->model_id = (u8) wk->unk_021 + 8;
        wk->model = model_work + 0x40;
        return;
    }
    wk->model_id = temp_a2 + 3;
    wk->model = model_work + 0x40;
    wk->timer += 0x200;
    M2C_FIELD(wk, f32 *, 0x100) = (f32) (wk->unk_054 * (16.0f * flSin((3.1415927f * (f32) wk->timer) / 180.0f)));
    M2C_FIELD(wk, f32 *, 0x104) = (f32) (wk->unk_058 * (16.0f * flCos((3.1415927f * (f32) wk->timer) / 180.0f)));
}

void dm08_id03();
void dm08_id03(PLW *wk) {
    dm08_id03_jmp__319[wk->routine_0]();
}

static void pl_face_uv(void *arg0, s8 arg1);
static void pl_face_uv(void *arg0, s8 arg1) {
    s32 var_v1;
    s32 temp_a2;

    temp_a2 = arg1;
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (0.125f * (f32) (temp_a2 % 8));
    var_v1 = temp_a2 / 8;
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) ((f32) var_v1 * 0.125f);
}

void dm08_id03_move();
void dm08_id03_init(void *arg0);
void dm08_id03_init(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4)++;
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = 3;
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) & ~0xE);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x4000);
    pl_face_uv(arg0, 0);
    dm08_id03_move();
}

void dm08_id03_move(wk)
PLW *wk;
{
    u8 a1;
    s32 a2;
    s16 t;

    a1 = (u8) wk->unk_021;
    a2 = M2C_FIELD(Sys, s16 *, 0x14) + 3 + a1;
    if (Sys->unk_000[5] == 0) {
        wk->model_id = wk->step + 0x33;
        wk->model = model_work + 0x40;
        wk->vel_x = wk->vel_x + 0x200;
        M2C_FIELD(wk, f32 *, 0x100) = 0.00390625f * (16.0f * flSin((3.1415927f * (f32) wk->vel_x) / 180.0f));
        M2C_FIELD(wk, f32 *, 0x104) = 0.00390625f * (16.0f * flCos((3.1415927f * (f32) wk->vel_x) / 180.0f));
        return;
    }
    wk->model_id = wk->step;
    wk->model = model_work + 0x40;
    if (a2 < 0x1F && a2 > 0) {
        pl_face_uv(wk, (*(s8 **)((u8 *)wk + 0x14) + (a2 - 1) * 32)[M2C_FIELD(wk, s8 *, 0x20)]);
        return;
    }
    t = wk->timer2 - 1;
    wk->timer2 = t;
    if (t < 0) {
        wk->timer2 = 3;
        wk->timer += 1;
        if (wk->timer > 0x2F) {
            wk->timer = 0;
        }
    }
    pl_face_uv(wk, (s8) wk->timer);
}

extern u8 check_tbl__362[];
extern u8 init_pos__361[];
void dm08_id04(PLW *wk);
void dm08_id04(PLW *wk) {
    s8 st = wk->routine_0;
    s8 t;
    s16 tm;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        *(V3 *)((u8 *)wk + 0x30) = *(V3 *)init_pos__361;
        wk->rot_x_bits = 0xC1853333;
        wk->unk_054_bits = 0x3E31999A;
        wk->timer = 0x20;
        wk->timer2 = 0;
        if ((u8) wk->unk_021 & 0x80) {
            wk->disp_on = 0;
        }
        M2C_FIELD(wk, f32 *, 0x100) = 0.109375f * (f32) ((u8) wk->unk_021 % 9);
        M2C_FIELD(wk, f32 *, 0x104) = 0.109375f * (f32) ((u8) wk->unk_021 / 9);
        wk->disp_flags |= 0x4400;
        wk->color_r_bits = 0x3F800000;
        wk->color_g_bits = 0x3F48B439;
        wk->color_b_bits = 0;
    case 1:
        t = Sys->unk_000[5];
        if (t <= 0 && (t >= 0 || wk->unk_020 >= 6)) {
            wk->rot_x += wk->unk_054;
            tm = wk->timer - 1;
            wk->timer = tm;
            if (tm <= 0) {
                wk->timer = 0x20;
                wk->rot_x = *(f32 *)(check_tbl__362 + wk->timer2 * 4);
                wk->timer2 += 1;
                if (wk->timer2 > 8) {
                    wk->routine_0 = 2;
                }
            }
        }
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

struct dm08_float4 { f32 a, b, c, d; };
void dm08_id05(PLW *wk);
void dm08_id05(PLW *wk) {
    PLW *temp_t0;
    s8 temp_a1;

    temp_t0 = wk->owner;
    if ((u8) wk->unk_021 & 0x80) {
        wk->disp_on = 0;
    } else {
        wk->disp_on = 1;
    }
    wk->disp_flags |= 0x4400;
    *(struct dm08_float4 *)((u8 *)wk + 0x60) = *(struct dm08_float4 *)((u8 *)temp_t0 + 0x60);
    M2C_FIELD(wk, f32 *, 0x100) = 0.109375f * (f32) ((u8) wk->unk_021 % 9);
    M2C_FIELD(wk, f32 *, 0x104) = 0.109375f * (f32) ((u8) wk->unk_021 / 9);
    temp_a1 = temp_t0->routine_0;
    if (temp_a1 == 2) {
        Push_work(wk);
    }
}

extern u8 num_uv_tbl[];
void dm08_id06(PLW *wk);
void dm08_id06(PLW *wk) {
    PLW *hp_owner = wk->owner;

    if ((u8) wk->unk_021 == 0xFF) {
        Push_work(wk);
        return;
    }
    wk->disp_on = 1;
    wk->disp_flags |= 0x4000;
    {
        u8 *t0 = num_uv_tbl;
        u8 *t1 = num_uv_tbl + 4;
        M2C_FIELD(wk, f32 *, 0x100) = *(f32 *)(t0 + (u8) wk->unk_021 * 8);
        M2C_FIELD(wk, f32 *, 0x104) = *(f32 *)(t1 + (u8) wk->unk_021 * 8);
    }
    if (hp_owner->routine_0 == 2) {
        Push_work(wk);
    }
}

void dm08_id07(PLW *wk);
void dm08_id07(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    wk->disp_on = 1;
    temp_a1 = temp_a2->routine_0;
    if (temp_a1 == 2) {
        Push_work(wk);
    }
}

extern u8 id08_pos__411[];
void dm08_id08(PLW *wk);
void dm08_id08(PLW *wk) {
    s16 temp_v1;
    s8 temp_a1;
    void *temp_a2_2;

    temp_a1 = Sys->unk_000[5];
    if (temp_a1 == 0) {
        Push_work();
    } else {
        switch (wk->routine_0) {
        case 0:
            wk->routine_0++;
            wk->disp_on = 1;
            wk->scale_y = 0.0f;
            wk->scale_x = 1.0f;
            wk->scale_z_bits = 0x3F800000;
            temp_a2_2 = (u8 *)id08_pos__411 + ((u8) wk->unk_021 * 0xC);
            { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)wk + 0x30) = *(struct vec3 *)((char *)temp_a2_2 + 0); }
            wk->unk_058_bits = 0x3E000000;
            wk->timer = 8;
            /* fallthrough */
        case 1:
            wk->scale_y += wk->unk_058;
            temp_v1 = wk->timer - 1;
            wk->timer = temp_v1;
            if ((s16) temp_v1 < 0) {
                wk->routine_0 += 1;
                wk->scale_y = 1.0f;
            }
            break;
        case 2:
            if (temp_a1 == 0) {
                Push_work();
            }
            break;
        }
    }
}

extern u8 id09_pos__429[];
void dm08_id09(PLW *wk);
void dm08_id09(PLW *wk) {
    struct { s8 p[0x30]; f32 v; } *fa_wk_30;
    struct { s8 p[0x34]; s64 v; } *fa_wk_34;
    struct { s8 p[0x50]; s32 v; } *fa_wk_50;
    void *temp_v1;

    fa_wk_50 = (void *)wk;
    fa_wk_34 = (void *)wk;
    fa_wk_30 = (void *)wk;
    if (Sys->unk_000[5] == 0) {
        Push_work();
        return;
    }
    if (wk->routine_0 == 0) {
        wk->disp_on = 1;
        wk->scale_y = 1.0f;
        wk->scale_x = 1.0f;
        fa_wk_50->v = 0x3F800000;
        temp_v1 = (u8 *)id09_pos__429 + ((u8) wk->unk_021 * 0xC);
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)wk + 0x30) = *(struct vec3 *)((char *)temp_v1 + 0); }
        if (wk->unk_022 != 0) {
            fa_wk_30->v += -4.0f;
        }
    }
}

void dm08_id0a(PLW *wk);
void dm08_id0a(PLW *wk) {
    s8 r;
    s8 k;

    if (Sys->unk_000[5] == 0) {
        Push_work();
        return;
    }
    r = wk->routine_0;
    switch (r) {
    case 0:
        wk->routine_0 = r + 1;
        wk->disp_on = 1;
        wk->scale_y = 1.0f;
        wk->scale_x = 1.0f;
        wk->scale_z = 1.0f;
        *(V3 *)&wk->pos3d_x = *(V3 *)id0a_pos__442[(u8)wk->unk_021];
        wk->timer = 0x10;
        wk->disp_flags |= 0x400;
        if (wk->unk_020 == 4) {
            *(V3 *)&wk->pos3d_x = *(V3 *)id0a_pos2__443[(u8)wk->unk_021];
        }
        if (wk->unk_022 != 0) {
            wk->pos3d_x += -4.0f;
        }
        k = wk->unk_020;
        if (k == 1) {
            wk->color_r = 1.0f;
            wk->unk_070 = 1.0f;
            wk->color_g = 0.168f;
            wk->unk_074 = 0.168f;
            wk->color_b = 0.0f;
            wk->unk_078 = 0.0f;
            wk->rot_x = 0.025f;
        } else if (k == 2) {
            wk->color_r = 0.0f;
            wk->unk_070 = 0.0f;
            wk->color_g = 0.235f;
            wk->unk_074 = 0.235f;
            wk->color_b = 1.0f;
            wk->unk_078 = 1.0f;
            wk->rot_x = 0.0125f;
        } else if (k == 4) {
            wk->routine_0 = 3;
            wk->color_r = 1.0f;
            wk->unk_070 = 1.0f;
            wk->color_g = 1.0f;
            wk->unk_074 = 1.0f;
            wk->color_b = 1.0f;
            wk->unk_078 = 1.0f;
            wk->timer = 4;
        }
        wk->unk_054 = wk->unk_070 / 16.0f;
        wk->unk_058 = wk->unk_074 / 16.0f;
        wk->unk_05C = wk->unk_078 / 16.0f;
    case 1:
        wk->scale_x += wk->rot_x;
        wk->scale_y += wk->rot_x;
        wk->scale_z += wk->rot_x;
        wk->color_r += wk->unk_054;
        wk->color_g += wk->unk_058;
        wk->color_b += wk->unk_05C;
        if (--wk->timer < 0) {
            wk->timer = 0x10;
            wk->rot_x = -wk->rot_x;
            wk->unk_054 = -wk->unk_054;
            wk->unk_058 = -wk->unk_058;
            wk->unk_05C = -wk->unk_05C;
        }
        break;
    case 2:
        break;
    case 3:
        if (wk->timer & 2) {
            wk->disp_on = 0;
        } else {
            wk->disp_on = 1;
        }
        if (--wk->timer < 0) {
            wk->routine_0 = 4;
            wk->timer = 0x40;
            wk->disp_on = 0;
        }
        break;
    case 4:
        if (--wk->timer < 0) {
            wk->routine_0 = 3;
            wk->timer = 4;
        }
        break;
    }
}

void dm08_id0b(PLW *wk);
void dm08_id0b(PLW *wk) {
    PLW *temp_v1;
    s16 temp_a1_2;
    s8 temp_a1;
    f32 *f = (f32 *)wk;
    f32 t;

    temp_v1 = wk->owner;
    if ((u8) wk->unk_021 == 0xFF) {
        wk->disp_on = 0;
    } else {
        wk->disp_on = 1;
    }
    temp_a1 = wk->routine_0;
    if (temp_a1 == 0) {
        wk->routine_0 = temp_a1 + 1;
        wk->disp_flags |= 0x4400;
        wk->timer = 0x10;
        M2C_FIELD(wk, f32 *, 0x54) = -0.0625f;
        M2C_FIELD(wk, f32 *, 0x6C) = 1.0f;
        M2C_FIELD(wk, f32 *, 0x68) = 1.0f;
        M2C_FIELD(wk, f32 *, 0x64) = 1.0f;
    }
    M2C_FIELD(wk, f32 *, 0x64) = M2C_FIELD(wk, f32 *, 0x64) + M2C_FIELD(wk, f32 *, 0x54);
    t = M2C_FIELD(wk, f32 *, 0x54);
    M2C_FIELD(wk, f32 *, 0x68) = M2C_FIELD(wk, f32 *, 0x68) + t;
    t = M2C_FIELD(wk, f32 *, 0x54);
    M2C_FIELD(wk, f32 *, 0x6C) += t;
    temp_a1_2 = wk->timer - 1;
    wk->timer = temp_a1_2;
    if ((s16) temp_a1_2 < 0) {
        wk->timer = 0x10;
        f[0x15] = -f[0x15];
    }
    M2C_FIELD(wk, f32 *, 0x100) = 0.109375f * (f32) ((u8) wk->unk_021 % 9);
    M2C_FIELD(wk, f32 *, 0x104) = 0.109375f * (f32) ((u8) wk->unk_021 / 9);
    if (temp_v1->routine_0 == 2) {
        Push_work();
    }
}

void dm08_id0c(PLW *wk);
void dm08_id0c(PLW *wk) {
    PLW *own = wk->owner;
    s16 t;
    s8 st;
    f32 *f = (f32 *)wk;
    f32 u;

    if ((u8) wk->unk_021 == 0xFF) {
        Push_work(wk);
        return;
    }
    if ((u8) wk->unk_021 == 0xFF) {
        wk->disp_on = 0;
    } else {
        wk->disp_on = 1;
    }
    st = wk->routine_0;
    if (st == 0) {
        wk->routine_0 = st + 1;
        wk->disp_flags |= 0x4400;
        wk->timer = 0x10;
        M2C_FIELD(wk, f32 *, 0x54) = -0.0625f;
        M2C_FIELD(wk, f32 *, 0x6C) = 1.0f;
        M2C_FIELD(wk, f32 *, 0x68) = 1.0f;
        M2C_FIELD(wk, f32 *, 0x64) = 1.0f;
    }
    M2C_FIELD(wk, f32 *, 0x64) = M2C_FIELD(wk, f32 *, 0x64) + M2C_FIELD(wk, f32 *, 0x54);
    u = M2C_FIELD(wk, f32 *, 0x54);
    M2C_FIELD(wk, f32 *, 0x68) = M2C_FIELD(wk, f32 *, 0x68) + u;
    u = M2C_FIELD(wk, f32 *, 0x54);
    M2C_FIELD(wk, f32 *, 0x6C) += u;
    t = wk->timer - 1;
    wk->timer = t;
    if (t < 0) {
        wk->timer = 0x10;
        f[0x15] = -f[0x15];
    }
    {
        u8 *t0 = num_uv_tbl;
        u8 *t1 = num_uv_tbl + 4;
        M2C_FIELD(wk, f32 *, 0x100) = *(f32 *)(t0 + (u8) wk->unk_021 * 8);
        M2C_FIELD(wk, f32 *, 0x104) = *(f32 *)(t1 + (u8) wk->unk_021 * 8);
    }
    if (own->routine_0 == 2) {
        Push_work(wk);
    }
}

void dm08_id0d(PLW *wk);
void dm08_id0d(PLW *wk) {
    struct {
        s8 p0[0x54];
        f32 d;
        s8 p58[0xC];
        f32 c0, c1, c2;
    } *w = (void *)wk;
    PLW *sp;
    s16 temp_v1_2;
    s8 temp_v1;

    sp = wk->owner;
    wk->disp_on = 1;
    temp_v1 = wk->routine_0;
    if (temp_v1 == 0) {
        wk->routine_0 = temp_v1 + 1;
        wk->disp_flags |= 0x400;
        wk->timer = 0x10;
        w->d = -0.0625f;
        w->c2 = 1.0f;
        w->c1 = 1.0f;
        w->c0 = 1.0f;
    }
    w->c0 += w->d;
    w->c1 += w->d;
    w->c2 += w->d;
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if (temp_v1_2 < 0) {
        wk->timer = 0x10;
        w->d = -w->d;
    }
    if (sp->routine_0 == 2) {
        Push_work(wk);
    }
}

typedef struct { f32 x, y, z; } V3f;
extern u8 mdl_tbl__523[3];
extern u8 pos_tbl__524[];
void dm08_id0e(PLW *wk);
void dm08_id0e(PLW *wk) {
    void *temp_a2;

    if (wk->routine_0 == 0) {
        wk->disp_flags &= ~0xE;
        wk->routine_0 += 1;
        if ((u8) wk->unk_021 == 0) {
            wk->disp_flags |= 0x400;
            wk->color_r_bits = 0x3F800000;
            wk->color_g_bits = 0x3E28F5C3;
            wk->color_b_bits = 0;
            return;
        }
        temp_a2 = (u8 *)pos_tbl__524 + (Sys->unk_03B[0x1D] * 0xC);
        *(V3f *)((u8 *)wk + 0x30) = *(V3f *)temp_a2;
        wk->model_id = mdl_tbl__523[Sys->unk_03B[0x1D]];
        wk->model = model_work + 0x40;
    }
}
