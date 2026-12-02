#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pit01_04(void *arg0);
static void pit01_mv02_00();
static void pit01_mv01();

static void pit01_mv00(s32 a0);
static void pit01_mv02(u8 *arg0);
extern float vec0[];
extern u8 model_work[];
void Pit01_set(PLW *arg0);
void Pit01_set(PLW *arg0) {
    typedef struct { f32 x, y, z; } V3;
    u8 *w;
    s32 i;
    s32 n;
    s8 t;

    for (i = 0; i < 4; i++) {
        w = (u8 *)Pull_work(0, 5, 1);
        if (w == 0) return;
        M2C_FIELD(w, void **, 0x10) = (void *)pit01_mv00;
        M2C_FIELD(w, PLW **, 0x14) = arg0;
        M2C_FIELD(w, s32 *, 0x28) |= 0x401;
        M2C_FIELD(w, s8 *, 0x23) = i;
        M2C_FIELD(w, s8 *, 0x20) = arg0->slot;
        M2C_FIELD(w, PLW **, 0x18) = arg0;
        *(V3 *)(w + 0x48) = *(V3 *)vec0;
    }
    for (i = 0; i < 2; i++) {
        w = (u8 *)Pull_work(0, 5, 1);
        if (w == 0) return;
        M2C_FIELD(w, void **, 0x10) = (void *)pit01_mv00;
        M2C_FIELD(w, PLW **, 0x14) = arg0;
        M2C_FIELD(w, s32 *, 0x28) |= 0x401;
        M2C_FIELD(w, s8 *, 0x23) = 4;
        M2C_FIELD(w, s8 *, 0x20) = arg0->slot;
        M2C_FIELD(w, s8 *, 0x21) = i;
        M2C_FIELD(w, PLW **, 0x18) = arg0;
        *(V3 *)(w + 0x48) = *(V3 *)vec0;
    }
    if (Sys->unk_03B[0x13] == 1) {
        n = 1;
    } else {
        n = arg0->unk_518[0x15] - arg0->unk_518[0x16];
    }
    for (i = 0; i < n; i++) {
        w = (u8 *)Pull_work(0, 5, 1);
        if (w == 0) return;
        M2C_FIELD(w, void **, 0x10) = (void *)pit01_mv01;
        M2C_FIELD(w, s32 *, 0x28) |= 1;
        M2C_FIELD(w, s8 *, 0x20) = arg0->slot;
        M2C_FIELD(w, s8 *, 0x23) = 0;
        M2C_FIELD(w, s8 *, 2) = 1;
        M2C_FIELD(w, s16 *, 0x88) = i * 2 + (arg0->slot * 6 + 0x32);
        M2C_FIELD(w, u8 **, 0x2C) = model_work + 0x40;
        w = (u8 *)Pull_work(0, 5, 1);
        if (w == 0) return;
        M2C_FIELD(w, void **, 0x10) = (void *)pit01_mv01;
        M2C_FIELD(w, s32 *, 0x28) |= 1;
        M2C_FIELD(w, s8 *, 0x20) = arg0->slot;
        M2C_FIELD(w, s8 *, 0x23) = 1;
        M2C_FIELD(w, s8 *, 2) = 1;
        M2C_FIELD(w, s16 *, 0x88) = i * 2 + (arg0->slot * 6 + 0x33);
        M2C_FIELD(w, u8 **, 0x2C) = model_work + 0x40;
    }
    w = (u8 *)Pull_work(0, 6, 1);
    if (w == 0) return;
    M2C_FIELD(w, void **, 0x10) = (void *)pit01_mv02;
    M2C_FIELD(w, PLW **, 0x14) = arg0;
    M2C_FIELD(w, s32 *, 0x28) |= 1;
    M2C_FIELD(w, s8 *, 0x23) = 0;
    t = arg0->slot;
    M2C_FIELD(w, s8 *, 0x20) = t;
    M2C_FIELD(w, s8 *, 0x21) = t;
    M2C_FIELD(w, s8 *, 1) = arg0->char_id;
    M2C_FIELD(w, s8 *, 7) = arg0->groove;
}

static void pit01_02();
static void pit01_03(void *arg0, void *arg1);
static void pit01_00(s32 arg0, s32 arg1);
static void pit01_01(s32 arg0, s32 arg1);
extern u8 model_work[]; void pit01_04();
static void pit01_mv00(s32 a0) {
    s32 v = M2C_FIELD(a0, s8 *, 0x23);

    if (v == 0) {
        pit01_00(a0, M2C_FIELD(a0, s32 *, 0x18));
        return;
    }
    if ((s8)v == 1) {
        pit01_01(a0, M2C_FIELD(a0, s32 *, 0x18));
        return;
    }
    if ((s8)v == 2) {
        pit01_02(a0, M2C_FIELD(a0, s32 *, 0x18));
        return;
    }
    if ((s8)v == 3) {
        pit01_03((void *) a0, (void *)(M2C_FIELD(a0, s32 *, 0x18)));
        return;
    }
    pit01_04(a0, M2C_FIELD(a0, s32 *, 0x18));
}

static void pit01_00(s32 arg0, s32 arg1) {
    PLW *pl;
    PLW *wk;
    typedef struct { s8 p[0x100]; f32 f100; f32 f104; } PIT_W;
    f32 r;
    f32 t;

    wk = (PLW *)arg0;
    pl = (PLW *)arg1;

    r = (f32)pl->vital / (f32)pl->vital_max;
    ((PIT_W *)arg0)->f104 = 0.0f;
    t = 1.0f - r;
    ((PIT_W *)arg0)->f100 = 0.5f * t;
    switch (wk->routine_0) {
    case 0:
        wk->model_id = wk->unk_020 * 4;
        wk->model = model_work + 0x40;
        wk->disp_on = 1;
        wk->routine_0 = wk->routine_0 + 1;
        wk->disp_flags = 0x4000;
        ((PIT_W *)wk)->f104 = 0.0f;
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_08F = 0;
        return;
    case 1:
        if (r <= 0.75) {
            ((PIT_W *)wk)->f104 = -0.005f;
        }
        if (r <= 0.5) {
            ((PIT_W *)wk)->f104 = -0.01f;
        }
        if (r <= 0.25) {
            ((PIT_W *)wk)->f104 = -0.015f;
        }
        if (pl->groove != 3) {
            return;
        }
        if (pl->vital > pl->vital_low) {
            return;
        }
        wk->routine_0 = wk->routine_0 + 1;
    case 2:
        if (pl->vital > pl->vital_low) {
            if (r <= 0.75) {
                ((PIT_W *)wk)->f104 = -0.005f;
            }
            if (r <= 0.5) {
                ((PIT_W *)wk)->f104 = -0.01f;
            }
            if (r <= 0.25) {
                ((PIT_W *)wk)->f104 = -0.015f;
            }
            wk->routine_0 = 1;
            return;
        }
        if (wk->timer2 & 1) {
            if (--wk->timer < 0) {
                wk->timer = 0;
                wk->timer2 ^= 1;
            }
        } else {
            if (++wk->timer > 6) {
                wk->timer = 6;
                wk->timer2 ^= 1;
            }
        }
        ((PIT_W *)wk)->f104 = 0.006f - 0.003f * (f32)wk->timer;
        break;
    }
}

extern u16 frame_mdl__142[4];
static void pit01_04(void *arg0) {
    PLW *wk;
    s16 t;
    s8 st;

    wk = (PLW *)arg0;
    st = wk->routine_0;
    switch (st) {
    case 0:
        wk->model_id = frame_mdl__142[(wk->unk_020 << 1) + (u8)wk->unk_021];
        wk->model = model_work + 0x40;
        wk->disp_on = 1;
        wk->routine_0 = wk->routine_0 + 1;
        M2C_FIELD(wk, s32 *, 0x100) = 0;
        M2C_FIELD(wk, s32 *, 0x104) = 0;
        wk->timer = 0;
        wk->timer2 = 0;
        wk->color_r_bits = 0x3F800000;
        wk->color_g_bits = 0x3F800000;
        wk->color_b_bits = 0x3F800000;
        break;
    case 1:
        break;
    case 2:
        wk->routine_0 = st + 1;
        wk->timer = 3;
        if (!(wk->timer2 & 1)) {
            wk->color_r_bits = 0x3F800000;
            wk->color_g_bits = 0x3E400000;
            wk->color_b_bits = 0;
        } else {
            wk->color_r_bits = 0x3F800000;
            wk->color_g_bits = 0x3F800000;
            wk->color_b_bits = 0x3F800000;
        }
    case 3:
        t = wk->timer - 1;
        wk->timer = t;
        if (t < 0) {
            wk->routine_0 = 2;
            wk->timer2 ^= 1;
        }
        break;
    }
}

static void pit01_01(s32 arg0, s32 arg1) {
    struct { s8 p[0x100]; f32 v; } *fa_arg0_100;
    struct { s8 p[0x104]; s32 v; } *fa_arg0_104;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x144]; s16 min; s16 cur; s16 max; } *g;
    s32 cur;
    s32 v;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_88 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_104 = (void *)arg0;
    fa_arg0_100 = (void *)arg0;
    g = (void *)arg1;
    if (fa_arg0_4->v == 0) {
        fa_arg0_88->v = (s16) ((M2C_FIELD(arg0, s8 *, 0x20) * 4) + 1);
        M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x40);
        fa_arg0_2->v = 1;
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
        fa_arg0_28->v = 0x4000;
        fa_arg0_104->v = 0;
    }
    fa_arg0_100->v = (f32) (0.5f * (1.0f - ((f32) g->cur / (f32) g->max)));
    cur = g->cur;
    v = g->min;
    if (cur <= v) {
        g->cur = v;
    } else {
        g->cur = cur - 0x32;
    }
}

extern u8 model_work[];
static void pit01_02(void *arg0, void *arg1) {
    struct { s8 p[0x100]; f32 v; } *fa_arg0_100;
    struct { s8 p[0x104]; s32 v; } *fa_arg0_104;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 var_v1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_88 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_104 = (void *)arg0;
    fa_arg0_100 = (void *)arg0;
    if (fa_arg0_4->v == 0) {
        fa_arg0_88->v = (s16) ((M2C_FIELD(arg0, s8 *, 0x20) * 4) + 0xA);
        M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x40);
        fa_arg0_2->v = 1;
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
        fa_arg0_28->v = 0x4000;
        fa_arg0_104->v = 0;
    }
    var_v1 = M2C_FIELD(arg1, s8 *, 0x1A9);
    if (var_v1 < 0) {
        var_v1 = 0;
    }
    fa_arg0_100->v = (f32) (0.5f * (1.0f - ((f32) var_v1 / (f32) M2C_FIELD(arg1, s8 *, 0x1A8))));
}

extern float vec0[];
extern float vec1[];
static void pit01_03(void *arg0, void *arg1) {
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_88 = (void *)arg0;
    if (fa_arg0_4->v == 0) {
        fa_arg0_88->v = (s16) ((M2C_FIELD(arg0, s8 *, 0x20) * 4) + 0xB);
        M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_arg0_2->v = 0;
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
        *(u32 *)((u8 *)arg0 + 0x64) = 0x3F800000;
        *(u32 *)((u8 *)arg0 + 0x68) = 0x3F800000;
        *(u32 *)((u8 *)arg0 + 0x6C) = 0x3F800000;
    }
    if (M2C_FIELD(arg1, s8 *, 0x1A9) < 0x11) {
        fa_arg0_2->v = 1;
        if (!(M2C_FIELD(Sys, s32 *, 0x18) & 4)) {
            *(float *)((u8 *)arg0 + 0x64) = vec0[0];
            *(float *)((u8 *)arg0 + 0x6C) = vec0[1];
            *(float *)((u8 *)arg0 + 0x68) = vec0[2];
            return;
        }
        *(float *)((u8 *)arg0 + 0x64) = vec1[0];
        *(float *)((u8 *)arg0 + 0x6C) = vec1[1];
        *(float *)((u8 *)arg0 + 0x68) = vec1[2];
        return;
    }
    fa_arg0_2->v = 0;
}

static void pit01_mv01(void) {

}

struct r170_vec3 { f32 x, y, z; };
extern u8 pull_size_tbl[4];
extern u8 *pull_tbl_tbl[];
extern s32 work_prog_adrs[];
static void gauge_pull(u8 *arg0, s32 arg1);
static void gauge_pull(u8 *arg0, s32 arg1) {
    u8 *p;
    s32 i;
    s32 n;
    u8 *w;
    n = pull_size_tbl[arg1];
    p = pull_tbl_tbl[arg1];
    for (i = 0; i < n; ) {
        w = (u8 *)Pull_work(0, 6, 1);
        if (w == 0) return;
        i += 1;
        M2C_FIELD(w, s32 *, 0x10) = work_prog_adrs[p[0]];
        M2C_FIELD(w, u8 *, 0x20) = p[1];
        M2C_FIELD(w, u8 *, 0x21) = arg0[0x21];
        M2C_FIELD(w, s8 *, 1) = ((s8 *)arg0)[1];
        M2C_FIELD(w, s8 *, 7) = ((s8 *)arg0)[7];
        M2C_FIELD(w, s32 *, 0x14) = *(s32 *)(arg0 + 0x14);
        M2C_FIELD(w, s32 *, 0x28) = *(u16 *)(p + 2);
        p += 4;
        *(struct r170_vec3 *)(w + 72) = *(struct r170_vec3 *)vec0;
    }
}

extern u16 groove_gauge_mdl[];
void pit01_mv03(PLW *wk);
static void pit01_mv02(u8 *arg0) {
    s32 i;
    u16 *p;
    u8 *s;
    struct { s8 p[0x1E9]; s8 v; } *g;
    u8 *w;
    u8 *w2;
    s8 t;

    s = *(u8 **)(arg0 + 0x14);
    g = (void *)s;
    t = ((s8 *)arg0)[4];
    switch (t) {
    case 0:
    if (g->v == -1) return;
    arg0[4] = t + 1;
    arg0[2] = 0;
    w = (u8 *)Pull_work(0, 6, 1);
    if (w == 0) return;
    *(u8 **)(w + 0x10) = (u8 *)pit01_mv03;
    *(u8 **)(w + 0x14) = s;
    p = groove_gauge_mdl + (((s8 *)s)[0x548] * 4 + g->v * 8);
    for (i = 0; i < 4; i++, p++) {
        if (*p != 0) {
            w2 = (u8 *)Pull_work(0, 6, 1);
            if (w2 == 0) return;
            *(void **)(w2 + 0x10) = pit01_mv02_00;
            w2[2] = 1;
            w2[0x21] = arg0[0x21];
            ((s8 *)w2)[1] = ((s8 *)arg0)[1];
            ((s8 *)w2)[7] = ((s8 *)arg0)[7];
            *(s32 *)(w2 + 0x14) = *(s32 *)(arg0 + 0x14);
            *(u16 *)(w2 + 0x88) = *p;
            *(u8 **)(w2 + 0x2C) = model_work + 0x40;
            if (*p == 0x99) {
                *(s32 *)(w2 + 0x28) |= 0x10;
                *(s32 *)(w2 + 0x48) = 0x3F8147AE;
                *(s32 *)(w2 + 0x4C) = 0x3F800000;
                *(s32 *)(w2 + 0x50) = 0x3F800000;
            }
        }
    }
    gauge_pull(arg0, g->v);
    break;
    }
}

static void pit01_mv02_00(void) {

}

void pit01_mv02_c0(void *arg0);
void pit01_mv02_c0(void *arg0) {
    struct {
        u8 p0[2];
        s8 f2;
        u8 p3[0x11];
        PLW *f14;
        u8 p18[8];
        s8 f20;
        u8 f21;
        u8 p22[0xA];
        u8 *f2C;
        u8 p30[0x58];
        s16 f88;
    } *wk = arg0;
    PLW *p14 = wk->f14;
    s32 n;
    s32 t;

    if (wk->f20 == 0) {
        if (p14->sp_gauge >= 0x38) {
            wk->f2 = 1;
            wk->f88 = ((wk->f21 != 0) ? 0xA : 0) + 0x50;
            wk->f2C = model_work + 0x40;
            return;
        }
        wk->f2 = 0;
        return;
    }
    n = p14->sp_gauge / 56;
    if (n == 0) {
        wk->f2 = 0;
        return;
    }
    wk->f2 = 1;
    n += (wk->f21 != 0) ? 0xA : 0;
    wk->f88 = n + 0x50;
    wk->f2C = model_work + 0x40;
}

extern f32 gauge_bar_pos__272[];
extern u16 gauge_tbl__273[4];
void pit01_mv02_c1(void *arg0);
void pit01_mv02_c1(void *arg0) {
    f32 temp_f0;
    s16 temp_v1_2;
    s32 var_t1;
    s32 temp_a3;
    void *temp_v1;
    struct { s8 p[4]; s8 v; } *f4 = arg0;
    struct { s8 p[0x20]; s8 v; } *f20 = arg0;
    struct { s8 p[0x21]; u8 v; } *f21 = arg0;
    struct { s8 p[0x48]; f32 v; } *f48 = arg0;
    struct { s8 p[0x30]; f32 v; } *f30 = arg0;
    struct { s8 p[0x1C]; s16 v; } *f1c = arg0;
    struct { s8 p[5]; s8 v; } *f5 = arg0;
    struct { s8 p[0x1E2]; s16 v; } *f1e2;

    temp_v1 = M2C_FIELD(arg0, void **, 0x14);
    f1e2 = temp_v1;
    if (f4->v == 0) {
        M2C_FIELD(arg0, s8 *, 2) = 1;
        f4->v = 1;
        f5->v = 0;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x4000);
    }
    if (f21->v != 0) {
        var_t1 = f20->v + 0x56;
    } else {
        var_t1 = f20->v + 0x4C;
    }
    temp_f0 = (f32) (f1e2->v - gauge_tbl__273[f20->v]) / 56.0f;
    f48->v = temp_f0;
    if (!(temp_f0 < 1.0f)) {
        f48->v = 1.0f;
    } else if (temp_f0 < 0.0f) {
        f48->v = 0.0f;
    }
    M2C_FIELD(arg0, s16 *, 0x88) = var_t1;
    M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    f30->v = gauge_bar_pos__272[f20->v];
    if (f21->v != 0) {
        f30->v = -f30->v;
    }
    temp_a3 = f5->v;
    switch (temp_a3) {
    case 0:
        if ((f1e2->v - (gauge_tbl__273[f20->v] + 0x38)) >= 0) {
            f5->v = (s8) (temp_a3 + 1);
            f1c->v = 0;
            M2C_FIELD(arg0, f32 *, 0x100) = 0.0f;
            M2C_FIELD(arg0, s32 *, 0x104) = 0;
            break;
        }
        break;
    case 1:
        if ((f1e2->v - (gauge_tbl__273[f20->v] + 0x38)) < 0) {
            f5->v = 0;
            M2C_FIELD(arg0, f32 *, 0x100) = 0.0f;
            return;
        }
        M2C_FIELD(arg0, f32 *, 0x100) = (f32) (0.025f * (f32) f1c->v);
        temp_v1_2 = f1c->v + 1;
        f1c->v = temp_v1_2;
        if ((s16) temp_v1_2 >= 0x28) {
            f1c->v = 0;
        }
        break;
    }
}

void pit01_mv02_a0(void *arg0);
void pit01_mv02_a0(void *arg0) {
    void *owner = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(arg0, s8 *, 0x20) == 0) {
        if (M2C_FIELD(owner, s16 *, 0x1E2) >= 0x90) {
            M2C_FIELD(arg0, s8 *, 2) = 1;
            M2C_FIELD(arg0, s16 *, 0x88) = (s16) (((M2C_FIELD(arg0, u8 *, 0x21) != 0) ? 7 : 0) + 0x64);
            M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            return;
        }
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
}

void pit01_mv02_a1(u8 *w);
void pit01_mv02_a1(u8 *w) {
    s32 t0;
    s32 st;
    s32 pw;
    s32 tmp;
    u8 *p;
    s16 cv;

    tmp = w[0x21];
    p = *(u8 **)(w + 0x14);
    t0 = (tmp != 0) ? 7 : 0;
    st = (s8)w[4];
    switch (st) {
    case 0:
    {
        w[2] = 1;
        w[4] = (s8)w[4] + 1;
        *(s32 *)(w + 0x28) = *(s32 *)(w + 0x28) | 0x4000;
        *(f32 *)(w + 0x100) = 0.5f;
        *(f32 *)(w + 0x104) = 0.0f;
        *(s16 *)(w + 0x88) = t0 + 0x60;
        *(u8 **)(w + 0x2C) = model_work + 0x40;
        break;
    }
    case 1:
    {
        s16 v = *(s16 *)(p + 0x1E2);
        if (v >= 0x90) {
            w[4] = st + 1;
            *(f32 *)(w + 0x100) = 0.0f;
            *(s16 *)(w + 0x1C) = 0;
        } else {
            *(f32 *)(w + 0x100) = 0.5f * (1.0f - ((f32)v / 144.0f));
        }
        break;
    }
    case 2:
    {
        if (*(s16 *)(p + 0x1E2) < 0x90) {
            *(s16 *)(w + 0x88) = t0 + 0x60;
            *(u8 **)(w + 0x2C) = model_work + 0x40;
            w[4] = 1;
            *(f32 *)(w + 0x100) = 0.5f;
            *(f32 *)(w + 0x104) = 0.0f;
        } else {
            *(f32 *)(w + 0x104) = 0.004f * (f32)((*(s16 *)(w + 0x1C) / 5) & 1);
            cv = *(s16 *)(w + 0x1C) + 1;
            *(s16 *)(w + 0x1C) = cv;
            if (cv >= 0x28) {
                *(s16 *)(w + 0x1C) = 0;
            }
        }
        break;
    }
    }
}

void pit01_mv02_p0(void *arg0);
void pit01_mv02_p0(void *arg0) {
    s32 off;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s16 *, 0x1E2) >= 0xC0) {
        M2C_FIELD(arg0, s8 *, 2) = 1;
        off = (M2C_FIELD(arg0, u8 *, 0x21) != 0) ? 6 : 0;
        M2C_FIELD(arg0, s16 *, 0x88) = off + 0x71;
        M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

void pit01_mv02_p1(PLW *wk);
void pit01_mv02_p1(PLW *wk) {
    s16 temp_a1;
    s16 temp_v1;
    s8 temp_a2;
    PLW *temp_a3;

    temp_a2 = wk->routine_0;
    temp_a3 = wk->link;
    switch (temp_a2) {
    case 0:
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 0x4000;
        M2C_FIELD(wk, f32 *, 0x100) = 0.5f;
        M2C_FIELD(wk, s32 *, 0x104) = 0;
        wk->model_id = ((u8)wk->unk_021 != 0) ? 0x74 : 0x6E;
        wk->model = model_work + 0x40;
        break;
    case 1:
        temp_a1 = temp_a3->sp_gauge;
        if (temp_a1 >= 0xC0) {
            wk->routine_0 = temp_a2 + 1;
            M2C_FIELD(wk, f32 *, 0x100) = 0.0f;
            M2C_FIELD(wk, f32 *, 0x100) = -0.005f;
            wk->timer = 0;
            wk->model_id = (((u8)wk->unk_021 != 0) ? 0x74 : 0x6E) + 1;
            wk->model = model_work + 0x40;
            break;
        }
        M2C_FIELD(wk, f32 *, 0x100) = 0.5f * (1.0f - ((f32) temp_a1 / 192.0f));
        break;
    case 2:
        if (temp_a3->sp_gauge < 0xC0) {
            wk->routine_0 = 0;
            M2C_FIELD(wk, f32 *, 0x100) = 0.5f;
            M2C_FIELD(wk, s32 *, 0x104) = 0;
            break;
        }
        M2C_FIELD(wk, f32 *, 0x100) = 0.025f * (f32) wk->timer;
        temp_v1 = wk->timer + 1;
        wk->timer = temp_v1;
        if (temp_v1 >= 0x28) {
            wk->timer = 0;
        }
        break;
    }
}

void pit01_mv02_s0(PLW *wk);
void pit01_mv02_s0(PLW *wk) {
    s32 temp_t0;
    s8 temp_a1;
    PLW *temp_a3;

    temp_t0 = (*(u8 *)&wk->unk_021 != 0) ? 6 : 0;
    temp_a1 = wk->routine_0;
    temp_a3 = wk->link;
    switch (temp_a1) {
    case 0:
        wk->disp_on = 1;
    case 1:
        if (temp_a3->max_timer != 0) {
            wk->model_id = temp_t0 + 0x7D;
            wk->model = model_work + 0x40;
            wk->routine_0 = wk->routine_0 + 1;
            return;
        }
        wk->model_id = temp_t0 + 0x7C;
        wk->model = model_work + 0x40;
        return;
    case 2:
        if (temp_a3->max_timer == 0) {
            wk->routine_0 = 1;
        }
        break;
    }
}

typedef struct {
    u8 p0[2];
    s8 f2;
    u8 p3[0x11];
    PLW *f14;
    u8 p18[9];
    u8 f21;
    u8 p22[0xA];
    u8 *f2C;
    f32 f30;
    u8 p34[0x14];
    f32 f48;
    u8 p4C[0x3C];
    s16 f88;
} PitWk;
void pit01_mv02_s1(void *arg0);
void pit01_mv02_s1(void *arg0) {
    PitWk *wk = (PitWk *)arg0;
    PLW *p14 = wk->f14;
    f32 temp_f0;
    s32 temp_t0;
    wk->f2 = 1;
    temp_t0 = (wk->f21 != 0) ? 0x80 : 0x7A;
    temp_f0 = (f32) p14->sp_gauge / 100.0f;
    wk->f48 = temp_f0;
    if (!(temp_f0 < 1.0f)) {
        wk->f48 = 1.0f;
    } else if (temp_f0 < 0.0f) {
        wk->f48 = 0.0f;
    }
    wk->f88 = temp_t0;
    wk->f2C = model_work + 0x40;
    wk->f30 = -1.405f;
    if (wk->f21 != 0) {
        wk->f30 = -wk->f30;
    }
}

extern f32 mark_pos__412[];
extern f32 mark_pos2__413[];
void pit01_mv02_n0(u8 *w);
void pit01_mv02_n0(u8 *w);
void pit01_mv02_n0(u8 *w) {
    s32 n;
    s8 st;
    s32 t0;
    u8 *p;

    n = (s8)w[0x20];
    p = *(u8 **)(w + 0x14);
    if (n == 0) {
        w[2] = 1;
        t0 = (w[0x21] != 0) ? 0xA : 0;
        if (Sys->unk_03B[0xB] == 5) {
            if (*(s16 *)(p + 0x1E2) >= 0xD8) {
                *(s16 *)(w + 0x88) = t0 + 0x89;
                *(u8 **)(w + 0x2C) = model_work + 0x40;
                return;
            }
            *(s16 *)(w + 0x88) = t0 + 0x88;
            *(u8 **)(w + 0x2C) = model_work + 0x40;
            return;
        }
        if (*(s16 *)(p + 0x208) != 0) {
            *(s16 *)(w + 0x88) = t0 + 0x89;
            *(u8 **)(w + 0x2C) = model_work + 0x40;
            return;
        }
        *(s16 *)(w + 0x88) = t0 + 0x88;
        *(u8 **)(w + 0x2C) = model_work + 0x40;
        return;
    }
    st = w[4];
    if (st == 0) {
        if (*(s16 *)(p + 0x1E2) / 72 >= ((s8)n - 1) % 3 + 1) {
        w[4] = st + 1;
        w[5] = 0;
        *(s32 *)(w + 0x28) |= 1;
        w[2] = 1;
        if (((s8)w[0x20] - 1) / 3 == 0) {
            *(s32 *)(w + 0x28) |= 0x400;
            *(s16 *)(w + 0x88) = 0x8B;
            *(u8 **)(w + 0x2C) = model_work + 0x40;
            *(f32 *)(w + 0x30) = mark_pos__412[((s8)w[0x20] - 1) % 3 + w[0x21] * 3];
            *(f32 *)(w + 0x64) = 0.1875f;
            *(f32 *)(w + 0x68) = 0.0f;
            *(f32 *)(w + 0x6C) = 0.0f;
            *(f32 *)(w + 0x54) = 0.05078125f;
            *(f32 *)(w + 0x58) = 0.01171875f;
            *(s16 *)(w + 0x1C) = 0x10;
            return;
        }
        *(s16 *)(w + 0x88) = 0xEB;
        *(u8 **)(w + 0x2C) = model_work + 0x40;
        *(f32 *)(w + 0x30) = mark_pos2__413[((s8)w[0x20] - 1) % 3 + w[0x21] * 3];
        if (Sys->unk_031[0] != 0) {
            *(f32 *)(w + 0x34) = -6.2322998046875f;
        } else {
            *(f32 *)(w + 0x34) = -6.7322998046875f;
        }
        *(f32 *)(w + 0x48) = 0.0f;
        *(f32 *)(w + 0x4C) = 0.0f;
        *(f32 *)(w + 0x50) = 1.0f;
        *(s32 *)(w + 0x28) |= 0x410;
        *(f32 *)(w + 0x64) = 1.0f;
        *(f32 *)(w + 0x68) = 1.0f;
        *(f32 *)(w + 0x6C) = 1.0f;
        *(s16 *)(w + 0x1E) = 0xC;
        *(s16 *)(w + 0x1C) = 4;
        *(f32 *)(w + 0x54) = 1.0f / (f32)*(s16 *)(w + 0x1C);
            return;
        } else {
            w[2] = 0;
            return;
        }
    }
    if (((s8)n - 1) / 3 == 0) {
        if ((s8)w[5] == 0) {
            *(f32 *)(w + 0x64) += *(f32 *)(w + 0x54);
            *(f32 *)(w + 0x68) += *(f32 *)(w + 0x58);
            if (--*(s16 *)(w + 0x1C) < 0) {
                *(s16 *)(w + 0x1C) = 0x10;
                ((s8 *)w)[5] ^= 1;
                *(f32 *)(w + 0x64) = 1.0f;
                *(f32 *)(w + 0x68) = 0.1875f;
            }
        } else {
            *(f32 *)(w + 0x64) -= *(f32 *)(w + 0x54);
            *(f32 *)(w + 0x68) -= *(f32 *)(w + 0x58);
            if (--*(s16 *)(w + 0x1C) < 0) {
                *(s16 *)(w + 0x1C) = 0x10;
                ((s8 *)w)[5] ^= 1;
                *(f32 *)(w + 0x64) = 0.1875f;
                *(f32 *)(w + 0x68) = 0.0f;
            }
        }
    } else {
        switch ((s8)w[5]) {
        case 0:
            if (--*(s16 *)(w + 0x1E) <= 0) {
                ((s8 *)w)[5] += 1;
                *(s16 *)(w + 0x1C) = 4;
            }
            break;
        case 1:
            *(f32 *)(w + 0x48) += *(f32 *)(w + 0x54);
            *(f32 *)(w + 0x4C) += *(f32 *)(w + 0x54);
            if (--*(s16 *)(w + 0x1C) < 0) {
                *(s16 *)(w + 0x1C) = 0x10;
                ((s8 *)w)[5] += 1;
                *(f32 *)(w + 0x48) = 0.0f;
                *(f32 *)(w + 0x4C) = 0.0f;
            }
            break;
        case 2:
            if (--*(s16 *)(w + 0x1C) < 0) {
                w[5] = 0;
                *(s16 *)(w + 0x1C) = 4;
                *(s16 *)(w + 0x1E) = 0xC;
            }
            break;
        }
    }
    if (*(s16 *)(p + 0x1E2) / 72 < ((s8)w[0x20] - 1) % 3 + 1) {
        w[4] = 0;
        w[2] = 0;
    }
}

void pit01_mv02_n1(void *arg0);
void pit01_mv02_n1(void *arg0) {
    PitWk *wk = (PitWk *)arg0;
    struct { s8 p[0x4]; s8 v; } *w4 = arg0;
    s32 v = ((s8 *)wk)[0x20];
    PLW *p14 = wk->f14;
    f32 temp_f0;
    s32 temp_t0;

    if (v == 0) {
        wk->f2 = 1;
        temp_t0 = (wk->f21 != 0) ? 0x90 : 0x86;
        if (p14->sp_gauge == 0xD8) {
            wk->f48 = 1.0f;
        } else {
            temp_f0 = (f32)(p14->sp_gauge % 72) / 72.0f;
            wk->f48 = temp_f0;
            if (!(temp_f0 < 1.0f)) {
                wk->f48 = 1.0f;
            } else if (temp_f0 < 0.0f) {
                wk->f48 = 0.0f;
            }
        }
        wk->f88 = temp_t0;
        wk->f2C = model_work + 0x40;
        wk->f30 = -2.8491f;
        if (wk->f21 != 0) {
            wk->f30 = -wk->f30;
        }
    } else if ((s8)v == 1) {
        wk->f2 = 0;
        if (p14->max_timer != 0) {
            wk->f2 = 1;
            wk->f88 = (wk->f21 != 0) ? 0x96 : 0x8C;
            wk->f2C = model_work + 0x40;
        }
    } else if (w4->v == 0) {
        wk->f2 = 0;
        if (p14->max_timer != 0) {
            w4->v = w4->v + 1;
            *(s16 *)((u8 *)wk + 0x1C) = p14->max_timer;
            wk->f88 = ((wk->f21 != 0) ? 0x96 : 0x8C) + 1;
            wk->f2C = model_work + 0x40;
            wk->f2 = 1;
            wk->f30 = -1.135f;
            if (wk->f21 != 0) {
                wk->f30 = -wk->f30;
            }
        }
    } else if (p14->max_timer != 0) {
        wk->f2 = 1;
        wk->f48 = (f32)p14->max_timer / (f32)*(s16 *)((u8 *)wk + 0x1C);
    } else {
        w4->v = 0;
    }
}

void pit01_mv02_k0(PLW *wk);
void pit01_mv02_k0(PLW *wk) {
    PLW *p = wk->link;
    s32 off;

    if (wk->unk_020 == 0) {
        off = (*(u8 *)&wk->unk_021 != 0) ? 12 : 0;
        switch (wk->routine_0) {
        case 0:
            wk->disp_on = 1;
            wk->disp_flags |= 0x11;
            wk->pos3d_x = 0.0f;
            wk->pos3d_y = 0.0f;
            wk->model_id = off + 0x9C;
            wk->model = model_work + 0x40;
        case 1:
            if (p->max_timer == 0) {
                break;
            }
            wk->routine_0++;
            wk->model_id = off + 0x9D;
            wk->model = model_work + 0x40;
            wk->pos3d_x = -7.98f;
            if (Sys->unk_031[0] != 0) {
                wk->pos3d_y = -6.63f;
            } else {
                wk->pos3d_y = -7.13f;
            }
            if (*(u8 *)&wk->unk_021 != 0) {
                wk->pos3d_x = -wk->pos3d_x;
            }
            wk->timer = 8;
            wk->unk_054 = 0.15f / (f32)wk->timer;
            wk->scale_x = 0.85f;
            wk->scale_y = 0.85f;
        case 2:
            if (p->max_timer != 0) {
                if (wk->timer != 0) {
                    wk->timer--;
                    wk->scale_x += wk->unk_054;
                    wk->scale_y += wk->unk_054;
                    break;
                }
                wk->routine_0++;
                wk->scale_y = 1.0f;
                wk->scale_x = 1.0f;
                wk->timer = 60;
                wk->unk_054 = 0.15f / (f32)wk->timer;
                break;
            } else {
                wk->scale_y = 1.0f;
                wk->scale_x = 1.0f;
                wk->routine_0 = 1;
                wk->model_id = off + 0x9C;
                wk->model = model_work + 0x40;
                wk->pos3d_x = 0.0f;
                wk->pos3d_y = 0.0f;
                break;
            }
        case 3:
            if (p->max_timer != 0) {
                wk->scale_x += wk->unk_054;
                wk->scale_y += wk->unk_054;
                if (--wk->timer <= 0) {
                    wk->timer = 60;
                    wk->unk_054 = -wk->unk_054;
                }
                break;
            } else {
                wk->scale_y = 1.0f;
                wk->scale_x = 1.0f;
                wk->routine_0 = 1;
                wk->model_id = off + 0x9C;
                wk->model = model_work + 0x40;
                wk->pos3d_x = 0.0f;
                wk->pos3d_y = 0.0f;
                break;
            }
        }
    } else if (wk->routine_0 == 0) {
        wk->disp_on = 0;
        if (p->max_timer != 0) {
            wk->disp_on = 0;
            wk->routine_0++;
            wk->timer = 0;
            wk->timer2 = 0;
            wk->unk_08F = 8;
            wk->model_id = ((*(u8 *)&wk->unk_021 != 0) ? 12 : 0) + 0x9E;
            wk->model = model_work + 0x40;
            pl_k_stock_sd(p);
        }
    } else {
        if (p->max_timer == 0) {
            wk->routine_0 = 0;
            return;
        }
        if (*(u8 *)&wk->unk_08F == 0) {
            wk->disp_on = 1;
        } else {
            (*(u8 *)&wk->unk_08F)--;
        }
        wk->timer++;
        wk->timer &= 3;
        if (wk->timer == 0) {
            wk->timer2++;
            wk->timer2 %= 6;
            off = ((*(u8 *)&wk->unk_021 != 0) ? 12 : 0) + 0x9E;
            wk->model_id = off + wk->timer2;
            wk->model = model_work + 0x40;
        }
    }
}

void pit01_mv02_k1(void *arg0);
void pit01_mv02_k1(void *arg0) {
    PitWk *wk = (PitWk *)arg0;
    PLW *p14 = wk->f14;
    f32 temp_f0;
    s32 temp_t0;
    wk->f2 = 1;
    temp_t0 = (wk->f21 != 0) ? 0xA6 : 0x9A;
    if (p14->max_timer == 0) {
        wk->f48 = (f32) p14->sp_gauge / 72.0f;
    } else {
        wk->f48 = (f32) p14->max_timer / 1080.0f;
    }
    temp_f0 = wk->f48;
    if (!(temp_f0 < 1.0f)) {
        wk->f48 = 1.0f;
    } else if (temp_f0 < 0.0f) {
        wk->f48 = 0.0f;
    }
    wk->f88 = temp_t0;
    wk->f2C = model_work + 0x40;
    wk->f30 = -1.1955f;
    if (wk->f21 != 0) {
        wk->f30 = -wk->f30;
    }
}

extern u8 model_work[];
extern u16 mdl_tbl__608[];
extern f32 pos_x_tbl__609[];
void pit01_mv03(PLW *wk);
void pit01_mv03(PLW *wk) {
    PLW *p;
    s8 m;
    u8 k;
    s32 v;

    p = wk->link;
    if (wk->routine_0 == 0) {
        wk->routine_0++;
        wk->disp_on = 1;
        wk->disp_flags |= 1;
        m = p->groove;
        if (m == -1) {
            Push_work(wk);
            return;
        }
        k = (u8)p->unk_1D7[0];
        if (k == 6 || k == 7) {
            v = (k - 6) * 2;
            wk->pos3d_x = pos_x_tbl__609[v + p->slot];
            wk->model_id = (u8)p->unk_1D7[0] + 0x5B;
            wk->model = model_work + 0x40;
        } else {
            wk->model_id = mdl_tbl__608[(m << 1) + p->slot];
            wk->model = model_work + 0x40;
        }
    }
}
