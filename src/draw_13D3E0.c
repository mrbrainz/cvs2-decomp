#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK flSetRenderState(M2C_UNK, M2C_UNK);
void draw_ambience_set();

void draw_ambience_set(void) {
    flSetRenderState(0xE, 0);
}

s32 draw_bilinear_set(s32 arg0);
s32 draw_bilinear_set(s32 arg0) {
    return flSetRenderState(0x61, (arg0 != 0) ? 0 : 0x10000);
}

s32 cpSetTrnslMode(s32 arg0, s32 arg1);
s32 cpSetTrnslMode(s32 arg0, s32 arg1) {
    s32 var_a2;
    s32 var_s0;

    var_s0 = 1;
    var_a2 = 0;
    switch (arg0) {
    case 1:
        switch (arg1) {
        case 0:
            var_s0 = 0x32;
            break;
        case 1:
            var_s0 = 0x11;
            break;
        case 4:
            var_s0 = 0x21;
            break;
        }
        break;
    case 3:
        switch (arg1) {
        case 0:
            var_a2 = 0x400;
            var_s0 = 0x11;
            break;
        }
        break;
    case 4:
        switch (arg1) {
        case 1:
            var_s0 = 0x12;
            break;
        case 5:
            var_s0 = 0x32;
            break;
        }
        break;
    }
    flSetRenderState(0xD, var_a2);
    return flSetRenderState(0x5D, var_s0);
}

typedef struct { f32 m[16]; } M16;
void flmatInit(M16 *);

typedef struct { f32 x, y, z; } DwV3;
typedef struct { f32 x, y, z, pad[13]; } DwCam;
extern DwCam cam_w[];
f32 flArcTan(f32);
void flmatMakeScale(M16 *, f32, f32, f32);
void flmatMul(M16 *, M16 *, M16 *);
void flmatRotXYZ33(M16 *, f32, f32, f32);
void flmatRotX33(M16 *, f32);
void flmatRotY33(M16 *, f32);
void flmatSetTrans(M16 *, f32, f32, f32);
void flmatCopy(M16 *, M16 *);
static void draw_work_model_fade(void *arg0);
void draw_work_model_exec(void *, void *, M16 *);
void draw_work_model_sub(PLW *arg0, s32 arg1);
void draw_work_model_sub(PLW *arg0, s32 arg1);
void draw_work_model_sub(PLW *arg0, s32 arg1) {
    M16 sp30;
    M16 sp70;
    f32 v[3];

    s32 fl;
    s32 ci;
    f32 t14;
    f32 zz;

    flmatInit(&sp30);
    if (arg0->disp_flags & 0x10) {
        flmatMakeScale(&sp70, arg0->unk_048, arg0->unk_04C, arg0->unk_050);
        flmatMul(&sp30, &sp30, &sp70);
    }
    fl = arg0->disp_flags;
    if (fl & 0xE) {
        *(DwV3 *)v = *(DwV3 *)((u8 *)arg0 + 0x7C);
        if (!(fl & 8)) {
            v[2] = 0.0f;
        }
        if (!(fl & 4)) {
            v[1] = 0.0f;
        }
        if (!(fl & 2)) {
            v[0] = 0.0f;
        }
        flmatRotXYZ33(&sp30, 3.1415927f * v[0] / 180.0f, 3.1415927f * v[1] / 180.0f, 3.1415927f * v[2] / 180.0f);
    }
    if (arg0->disp_flags & 0x100) {
        ci = arg0->unk_08A[0];
        v[0] = cam_w[ci].x - arg0->unk_030;
        v[2] = cam_w[ci].z - arg0->unk_038;
        flmatRotY33(&sp30, flArcTan(v[0] / v[2]));
    }
    if (arg0->disp_flags & 0x80) {
        ci = arg0->unk_08A[0];
        v[1] = cam_w[ci].y - arg0->unk_034;
        v[2] = cam_w[ci].z - arg0->unk_038;
        flmatRotX33(&sp30, flArcTan(-v[1] / v[2]));
    }
    if (arg0->disp_flags & 0x800) {
        if (arg0->disp_flags & 1) {
            *(DwV3 *)v = *(DwV3 *)((u8 *)arg0 + 0x30);
        } else {
            v[2] = 0.0f;
            v[1] = 0.0f;
            v[0] = 0.0f;
        }
        t14 = arg0->unk_038;
        zz = 0.0f;
        v[0] += (t14 + zz) * cam_w[arg0->unk_08A[0]].x;
        flmatSetTrans(&sp30, arg0->unk_030, arg0->unk_034, t14);
    } else if (arg0->disp_flags & 1) {
        flmatSetTrans(&sp30, arg0->unk_030, arg0->unk_034, arg0->unk_038);
    }
    if (arg0->disp_flags & 0x1000) {
        flmatMul(&sp30, &sp30, M2C_FIELD(arg0, M16 **, 0xBC));
    }
    flmatCopy((M16 *)((u8 *)arg0 + 0xC0), &sp30);
    if ((arg1 & 0xFF) == 7) {
        flmatMakeScale(&sp70, 10.0f, 10.0f, 10.0f);
        flmatMul(&sp30, &sp30, &sp70);
    }
    draw_work_model_fade(arg0);
    if (arg0->disp_flags & 0x80000) {
        flSetRenderState(0x67, 7);
    }
    draw_work_model_exec(arg0, *(void **)(*(u8 **)(*(u8 **)((u8 *)arg0 + 0x2C) + 0x1C) + arg0->unk_088 * 4), &sp30);
    if (arg0->disp_flags & 0x80000) {
        flSetRenderState(0x67, 1);
    }
}

static void draw_work_model_atrb(void *, s32);
void flExecuteClay(s32, s32);

void draw_work_model_exec(void *arg0, void *arg1, M16 *arg2) {
    M16 spA0;
    u8 *s0;
    u8 *e;
    s32 base;
    u32 i;
    s32 first;
    u8 *p;
    u8 *node;
    M16 *m;
    s32 idx;

    s0 = *(u8 **)((u8 *)arg0 + 0x2C);
    node = arg1;
    m = arg2;
    first = 0;
    base = *(s32 *)(s0 + 4);
    while (1) {
        if (first == 0) {
            first = 1;
            flmatCopy(&spA0, m);
        } else {
            flmatMul(&spA0, &((struct { u8 pad[0x60]; M16 mtx; } *)node)->mtx, m);
        }
        flSetRenderState(0x19, (s32)&spA0);
        idx = *(s16 *)(node + 0x18);
        if (idx != -1) {
            e = *(u8 **)(s0 + 0x14) + idx * 0x90;
            if (*(s32 *)e != -1) {

                for (i = 0, p = e; i < *(u32 *)(e + 0xC); i++) {
                    flSetRenderState(i + 0x39, base + *(s32 *)(p + 0x10) * 0x4C);
                    p += 4;
                }
                draw_work_model_atrb(arg0, *(s32 *)(e + 4));
                flExecuteClay(*(s32 *)e, 0);
            }
        }
        if (*(u8 **)(node + 0x14) != 0) {
            m = &spA0;
            node = *(u8 **)(node + 0x14);
            continue;
        }
        node = *(u8 **)(node + 0x10);
        if (node == 0) {
            break;
        }
        m = arg2;
    }
}

s32 fptoui(f32);
static void draw_work_model_fade(void *arg0) {
    f32 f;
    u8 a;
    u8 r, g;
    u8 b;
    s32 fl;

    b = 0xFF;
    g = 0xFF;
    r = 0xFF;
    a = 0xFF;
    fl = M2C_FIELD(arg0, s32 *, 0x28);
    if (fl & 0x400) {
        f = M2C_FIELD(arg0, f32 *, 0x64);
        if (f > 1.0f) { f = 1.0f; } else if (f < 0.0f) { f = 0.0f; }
        r = fptoui(255.0f * f) & 0xFF;
        f = M2C_FIELD(arg0, f32 *, 0x68);
        if (f > 1.0f) { f = 1.0f; } else if (f < 0.0f) { f = 0.0f; }
        g = fptoui(255.0f * f) & 0xFF;
        f = M2C_FIELD(arg0, f32 *, 0x6C);
        if (f > 1.0f) { f = 1.0f; } else if (f < 0.0f) { f = 0.0f; }
        b = fptoui(255.0f * f) & 0xFF;
    }
    if (fl & 0x20) {
        f = M2C_FIELD(arg0, f32 *, 0x60);
        if (f > 1.0f) { f = 1.0f; } else if (f < 0.0f) { f = 0.0f; }
        a = fptoui(255.0f * f) & 0xFF;
    }
    flSetRenderState(0x65, (b & 0xFF) | (((g & 0xFF) << 8) | (((a & 0xFF) << 0x18) | ((r & 0xFF) << 0x10))));
}

void flmatMakeTrans(M16 *, f32, f32, f32);
void flmatSetXYZ33(M16 *, f32, f32, f32);
static void draw_work_model_atrb(void *arg0, s32 arg1);
static void draw_work_model_atrb(void *arg0, s32 arg1) {
    M16 sp30;
    s32 temp_v1;

    temp_v1 = arg1 & 0xE0;
    switch (temp_v1) {
    case 0x20:
        cpSetTrnslMode(1, 0);
        break;
    case 0x40:
        cpSetTrnslMode(1, 1);
        break;
    case 0x60:
        cpSetTrnslMode(1, 4);
        break;
    case 0x80:
        cpSetTrnslMode(4, 1);
        break;
    case 0x0:
    default:
        cpSetTrnslMode(4, 5);
        break;
    }
    if (arg1 & 2) {
        if (M2C_FIELD(arg0, s32 *, 0x28) & 0x4000) {
            flmatMakeTrans(&sp30, M2C_FIELD(arg0, f32 *, 0x100), M2C_FIELD(arg0, f32 *, 0x104), 0.0f);
            flmatSetXYZ33(&sp30, 0.0f, 0.0f, 0.0f);
        } else {
            flmatInit(&sp30);
        }
        flSetRenderState(0x1A, (s32) &sp30);
    }
}

typedef struct { f32 x, y, z, w; } V4;
s32 fptosi(f32);
extern f32 sys_obj_prio[];
static void cptrans_pos_calc(PLW *arg0, s16 arg1, s16 arg2, V4 *arg3);
static void cptrans_sub(void *arg0, s32 arg1, void *arg2, void *arg3);
void cptrans_shd(void *arg0, s32 arg1, void *arg2, void *arg3, s32 arg4);
void cptrans_player(PLW *wk);
void cptrans_player(PLW *wk) {
    V4 sp20;
    V4 sp30;
    f32 *temp_v1;

    if ((wk->unk_002 != 0) && (wk->frm_sprite != -1)) {
        cptrans_pos_calc(wk, (s16)(wk->pos_x + wk->unk_20C), wk->pos_y, &sp20);
        if (M2C_FIELD(wk, u8 *, 0x8E) == 0) {
            sp30.x = 2.0f * wk->unk_048;
            sp30.y = 2.0f * wk->unk_04C;
        } else {
            sp30.x = wk->unk_048;
            sp30.y = 2.0f * wk->unk_04C;
        }
        sp30.z = 1.0f;
        cpSetTrnslMode(4, 5);
        cptrans_sub(wk, wk->unk_548, &sp20, &sp30);
        cptrans_shd(wk, wk->unk_548, &sp20, &sp30, wk->ground_y);
        M2C_FIELD(Sys, s32 *, 0x28) = (s32) (M2C_FIELD(Sys, s32 *, 0x28) + 1);
        temp_v1 = &sys_obj_prio[wk->unk_024];
        *temp_v1 += -0.00390625f;
    }
}

void flvecrRotTransPers(V4 *, V4 *);
void cptrans_bdogef(PLW *wk);
void cptrans_bdogef(PLW *wk) {
    V4 sp20;
    V4 sp30;
    f32 *temp_v1;

    if ((wk->unk_002 != 0) && (wk->frm_sprite != -1)) {
        cptrans_pos_calc(wk, wk->pos_x, wk->pos_y, &sp20);
        if (M2C_FIELD(wk, u8 *, 0x8E) == 0) {
            sp30.x = 2.0f * wk->unk_048;
            sp30.y = 2.0f * wk->unk_04C;
        } else {
            sp30.x = wk->unk_048;
            sp30.y = 2.0f * wk->unk_04C;
        }
        sp30.z = 1.0f;
        cpSetTrnslMode(wk->unk_026, wk->unk_027);
        cptrans_sub(wk, wk->unk_08C, &sp20, &sp30);
        cpSetTrnslMode(4, 5);
        M2C_FIELD(Sys, s32 *, 0x28) = (s32) (M2C_FIELD(Sys, s32 *, 0x28) + 1);
        temp_v1 = &sys_obj_prio[wk->unk_024];
        *temp_v1 += -0.00390625f;
    }
}

void flmatRotZ33(M16 *, f32);
extern s32 pl_mt[];
void flMeltTrans(void *, s16, s32, u32);
void flmatScaleFactor33(M16 *, f32, f32, f32);
static void cptrans_sub(void *arg0, s32 arg1, void *arg2, void *arg3) {
    M16 m;
    s32 fl;
    u32 a;
    u32 r;
    u32 g;
    u32 b;
    s16 k;
    u16 ang;

    flmatMakeTrans(&m, ((V4 *)arg2)->x, ((V4 *)arg2)->y, ((V4 *)arg2)->z);
    if (((PLW *)arg0)->dir != 0) {
        flmatRotY33(&m, 3.1415927f);
    }
    ang = ((PLW *)arg0)->unk_0AC;
    if (ang != 0) {
        flmatRotZ33(&m, 6.2831855f * (f32)(s32)(u16)(-(s32)(u16)ang) / 65536.0f);
    }
    flmatScaleFactor33(&m, ((V4 *)arg3)->x, ((V4 *)arg3)->y, ((V4 *)arg3)->z);
    flSetRenderState(0x19, (s32)&m);
    fl = ((PLW *)arg0)->disp_flags;
    if (fl & 0x20) {
        a = fptoui(255.0f * ((PLW *)arg0)->alpha);
        if (a > 0xFF) {
            a = 0xFF;
        }
    } else {
        a = 0xFF;
    }
    if (fl & 0x400) {
        r = fptoui(255.0f * ((PLW *)arg0)->scale_x);
        g = fptoui(255.0f * ((PLW *)arg0)->scale_y);
        b = fptoui(255.0f * ((PLW *)arg0)->scale_z);
        if (r > 0xFF) {
            r = 0xFF;
        }
        if (g > 0xFF) {
            g = 0xFF;
        }
        if (b > 0xFF) {
            b = 0xFF;
        }
    } else {
        r = 0xFF;
        g = r;
        b = r;
    }
    k = ((PLW *)arg0)->disp_prio;
    if (k >= 8) {
        k -= 8;
    }
    flMeltTrans(pl_mt + (s8)arg1 * 5, ((PLW *)arg0)->frm_sprite, k, (b & 0xFF) | (((g & 0xFF) << 8) | (((a & 0xFF) << 0x18) | ((r & 0xFF) << 0x10))));
}

static void cptrans_pos_calc(PLW *arg0, s16 arg1, s16 arg2, V4 *arg3) {
    M16 m;
    V4 out;
    V4 in;

    flmatInit(&m);
    flSetRenderState(0x19, (s32)&m);
    in.x = 1.625f * (f32)arg1;
    in.y = 2.0f * (f32)arg2;
    in.z = 58.0f;
    flvecrRotTransPers(&out, &in);
    arg3->x = out.x;
    arg3->y = out.y;
    arg3->z = sys_obj_prio[arg0->unk_024];
    arg3->x = (f32)fptosi(arg3->x);
    arg3->y = (f32)fptosi(arg3->y);
}

static void draw_work_efct_model_exec(void *arg0, void *arg1, M16 *arg2);
void cptrans_effect(PLW *wk);
void cptrans_effect(PLW *wk) {
    M16 sp20;
    V4 sp60;
    f32 *temp_v1;
    u16 ang;
    f32 sx, sy, rv;

    if (wk->unk_002 != 0) {
        cptrans_pos_calc(wk, wk->pos_x, wk->pos_y, &sp60);
        sx = wk->unk_048;
        sy = wk->unk_04C;
        sx *= 3.8f;
        sy *= 3.8f;
        flmatMakeScale(&sp20, sx, sy, 1.0f);
        ang = M2C_FIELD(wk, u16 *, 0xAC);
        if (ang != 0) {
            if (wk->dir != 0) {
                flmatRotZ33(&sp20, 6.2831855f * (f32)(s32)(u16)(0x8000 - (s32)(u16)ang) / 65536.0f);
            } else {
                flmatRotZ33(&sp20, 6.2831855f * (f32)(s32)(u16)(-(s32)(u16)ang) / 65536.0f);
            }
        } else if (wk->dir != 0) {
            flmatRotZ33(&sp20, 3.1415927f);
        }
        if (wk->disp_flags & 4) {
            rv = wk->unk_080;
            flmatRotY33(&sp20, 3.1415927f * rv / 180.0f);
        }
        if (wk->disp_flags & 2) {
            rv = wk->unk_07C;
            flmatRotX33(&sp20, 3.1415927f * rv / 180.0f);
        }
        flmatSetTrans(&sp20, sp60.x, sp60.y, sp60.z);
        draw_work_model_fade(wk);
        draw_work_efct_model_exec(wk, *(void **)(*(u8 **)(*(u8 **)((u8 *)wk + 0x2C) + 0x1C) + wk->unk_088 * 4), &sp20);
        M2C_FIELD(Sys, s32 *, 0x28) = (s32) (M2C_FIELD(Sys, s32 *, 0x28) + 1);
        temp_v1 = &sys_obj_prio[wk->unk_024];
        *temp_v1 += -0.00390625f;
    }
}

static void cpExecuteClay(u32 arg0, M16 *arg1);
static void draw_work_efct_model_exec(void *arg0, void *arg1, M16 *arg2) {
    M16 spA0;
    u8 *s0;
    u8 *e;
    s32 base;
    u32 i;
    s32 first;
    u8 *p;
    u8 *node;
    M16 *m;
    s32 idx;
    u32 clay;

    s0 = *(u8 **)((u8 *)arg0 + 0x2C);
    node = arg1;
    m = arg2;
    first = 0;
    base = *(s32 *)(s0 + 4);
    while (1) {
        if (first == 0) {
            first = 1;
            flmatCopy(&spA0, m);
        } else {
            flmatMul(&spA0, &((struct { u8 pad[0x60]; M16 mtx; } *)node)->mtx, m);
        }
        flSetRenderState(0x19, (s32)&spA0);
        idx = *(s16 *)(node + 0x18);
        if (idx != -1) {
            e = *(u8 **)(s0 + 0x14) + idx * 0x90;
            if (*(s32 *)e != -1) {

                for (i = 0, p = e; i < *(u32 *)(e + 0xC); i++) {
                    flSetRenderState(i + 0x39, base + *(s32 *)(p + 0x10) * 0x4C);
                    p += 4;
                }
                draw_work_model_atrb(arg0, *(s32 *)(e + 4));
                clay = *(u32 *)e;
                if (clay < 0x400) {
                    flExecuteClay(clay, 0);
                } else {
                    cpExecuteClay(clay, &spA0);
                }
            }
        }
        if (*(u8 **)(node + 0x14) != 0) {
            m = &spA0;
            node = *(u8 **)(node + 0x14);
            continue;
        }
        node = *(u8 **)(node + 0x10);
        if (node == 0) {
            break;
        }
        m = arg2;
    }
}

void flReloadTexture(s32, s32 *);
void flGetFrame(void *);
void flReleaseFrame(void *);
void *flAllocMemory(s32);
void flmatrLoad(void *, s32);
void flvecApplyMat(void *, void *, void *);
void *flGetRenderState(s32);
void flps0600(void *);extern u32 flFadeColor;
static void cpExecuteClay(u32 arg0, M16 *arg1) {
    typedef struct { f32 u, v; } CUV;
    typedef struct { V4 p; u32 c; CUV uv; } CVTX;
    typedef struct { V4 p[3]; u32 col; CUV uv[3]; } CTRI;
    V4 in;
    V4 out;
    M16 mat;
    CTRI tri;
    u8 frame[8];
    u8 *c;
    s32 k;
    s32 i;
    u16 *p;
    f32 *src;
    CVTX *v;
    s32 n;
    s32 j;
    CVTX *vtx;
    u32 col;
    CVTX *dst;
    f32 *rs;
    f32 fr;
    f32 fg;
    f32 fb;
    f32 fa;

    c = (u8 *)arg0;
    if (arg0 != 0) {
        flGetFrame(frame);
        vtx = flAllocMemory(*(s32 *)(c + 0x14) * 0x1C);
        flmatrLoad(&mat, 1);
        src = *(f32 **)(c + 0x10);
        dst = vtx;
        for (k = 0; k < *(s32 *)(c + 0x14); k++) {
            in.x = src[0];
            in.y = -src[1];
            in.z = src[2];
            in.w = 1.0f;
            flvecApplyMat(dst, &in, arg1);
            dst->p.z = arg1->m[14];
            in.x = src[7];
            in.y = src[8];
            in.z = 0.0f;
            in.w = 1.0f;
            flvecApplyMat(&out, &in, &mat);
            src += 9;
            dst->uv.u = out.x;
            dst->uv.v = out.y;
            dst++;
        }
        fr = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
        fg = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
        fb = (f32)(flFadeColor & 0xFF) / 255.0f;
        fa = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
        rs = flGetRenderState(0x39);
        col = fptoui(255.0f * (rs[3] * fb)) | ((fptoui(255.0f * (rs[2] * fg)) << 8) | ((fptoui(255.0f * (rs[4] * fa)) << 24) | (fptoui(255.0f * (rs[1] * fr)) << 16)));
        flSetRenderState(4, *(s32 *)&rs[0x11]);
        flReloadTexture(1, (s32 *)&rs[0x11]);
        p = *(u16 **)(c + 8);
        for (j = 0; j < *(s32 *)(c + 4); j++) {
            n = *p++ & 0x3FFF;
            if (*(s32 *)c & 0x400000) {
                rs = flGetRenderState(*p++ + 0x39);
                col = fptoui(255.0f * (rs[3] * fb)) | ((fptoui(255.0f * (rs[2] * fg)) << 8) | ((fptoui(255.0f * (rs[4] * fa)) << 24) | (fptoui(255.0f * (rs[1] * fr)) << 16)));
                flSetRenderState(4, *(s32 *)&rs[0x11]);
                flReloadTexture(1, (s32 *)&rs[0x11]);
            }
            for (i = 2; i < n; i++) {
                f32 lo;
                v = &vtx[p[i - 2]];
                tri.p[0] = v->p;
                tri.uv[0] = v->uv;
                v = &vtx[p[i - 1]];
                tri.p[1] = v->p;
                tri.uv[1] = v->uv;
                v = &vtx[p[i]];
                tri.p[2] = v->p;
                tri.uv[2] = v->uv;
                tri.col = col;
                if ((tri.p[0].x > (lo = -200.0f) && tri.p[0].x < 840.0f && tri.p[0].y > lo && tri.p[0].y < 680.0f) ||
                    (tri.p[1].x > lo && tri.p[1].x < 840.0f && tri.p[1].y > lo && tri.p[1].y < 680.0f) ||
                    (tri.p[2].x > lo && tri.p[2].x < 840.0f && tri.p[2].y > lo && tri.p[2].y < 680.0f)) {
                    flps0600(&tri);
                }
            }
            p += n;
        }
        flReleaseFrame(frame);
    }
}

static f32 calc_2d_zpos(f32 arg0);
void flps0D00(void *);
void draw_reverse_screen(void);
void draw_reverse_screen(void) {
    struct {
        f32 x0, y0, z0, w0;
        f32 x1, y1, z1, w1;
        s32 color;
    } r;
    f32 z;

    z = calc_2d_zpos(-110.0f);
    r.x0 = 0;
    r.y0 = 0;
    r.z0 = z;
    r.x1 = 640.0f;
    r.y1 = 448.0f;
    r.z1 = z;
    r.color = -1;
    cpSetTrnslMode(3, 0);
    flps0D00(&r);
    cpSetTrnslMode(4, 5);
}

void cptrans_shd(void *arg0, s32 arg1, void *arg2, void *arg3, s32 arg4) {
    M16 m;
    V4 pos;
    V4 sc;
    s16 gy;
    u32 r;
    u32 g;
    u32 b;
    u32 a;

    gy = arg4;
    cptrans_pos_calc((PLW *)arg0, ((PLW *)arg0)->pos_x, (s16)(gy - (((PLW *)arg0)->pos_y - gy) / 3), &pos);
    pos.x = ((V4 *)arg2)->x;
    *(DwV3 *)&sc = *(DwV3 *)arg3;
    sc.y = 0.7f;
    flmatMakeTrans(&m, pos.x, pos.y, pos.z);
    if (((PLW *)arg0)->dir == 0) {
        flmatRotY33(&m, 3.1415927f);
    }
    flmatRotZ33(&m, 3.1415927f);
    flmatScaleFactor33(&m, sc.x, sc.y, sc.z);
    flSetRenderState(0x19, (s32)&m);
    r = g = b = 0;
    a = 0x40;
    flMeltTrans(pl_mt + (s8)arg1 * 5, ((PLW *)arg0)->frm_sprite, ((PLW *)arg0)->disp_prio, (u8)b | (((u8)g << 8) | (((a & 0xFF) << 0x18) | ((u8)r << 0x10))));
}

void draw_fade_screen(s32 arg0);
void draw_fade_screen(s32 arg0) {
    struct {
        f32 x0, y0, z0, w0;
        f32 x1, y1, z1, w1;
        s32 color;
    } r;
    f32 z;

    z = calc_2d_zpos(-0.1f);
    r.x0 = 0;
    r.x1 = 640.0f;
    r.y0 = 0;
    r.y1 = 448.0f;
    r.z1 = z;
    r.z0 = z;
    r.w1 = 1.0f;
    r.w0 = 1.0f;
    r.color = arg0;
    flps0D00((s32 *)&r);
}

void cpSprPut(s32 arg0, void *arg1);
typedef struct {
    u16 tex;
    u16 attr;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 dw;
    u16 dh;
    s16 ox;
    s16 oy;
} SprCell;
typedef struct {
    u16 num;
    u16 pad;
    s16 ox;
    s16 oy;
    SprCell *cell;
} SprTrans;
extern SprTrans Sprite_trans_tbl[];
void draw_work_sprite_sub(PLW *wk);
void draw_work_sprite_sub(PLW *wk) {
    struct {
        f32 x, y, z, u, v;
        s32 col;
    } r[2];
    SprTrans *t;
    u32 n;
    SprCell *c;
    f32 bx;
    f32 by;
    f32 div;
    f32 z;
    f32 y;
    f32 x;
    f32 x2;
    f32 y2;

    t = &Sprite_trans_tbl[wk->unk_088];
    div = 256.0f;
    c = t->cell;
    n = t->num;
    bx = (f32)t->ox + wk->unk_030;
    by = (f32)t->oy + wk->unk_034;
    if ((c->attr & 0xC000) == 0x8000) {
        div = 128.0f;
    }
    draw_bilinear_set(1);
    if (n != 0) {
    do {
        r[0].u = (f32)(u32)c->u / div;
        r[0].v = (f32)(u32)c->v / div;
        r[1].u = ((f32)(u32)c->u + (f32)(u32)c->w) / div;
        r[1].v = ((f32)(u32)c->v + (f32)(u32)c->h) / div;
        if (wk->disp_flags & 0x10) {
            y = (f32)c->oy * wk->unk_04C;
            x = bx + (f32)c->ox * wk->unk_048;
            r[0].x = x;
            r[1].x = x + wk->unk_048 * ((f32)(u32)c->w * ((f32)(u32)c->dw / (f32)(u32)c->w));
            y = by + y;
            r[0].y = y;
            r[1].y = y + wk->unk_04C * ((f32)(u32)c->h * ((f32)(u32)c->dh / (f32)(u32)c->h));
        } else {
            y2 = (f32)c->oy;
            x2 = bx + (f32)c->ox;
            r[0].x = x2;
            r[1].x = x2 + (f32)(u32)c->w * ((f32)(u32)c->dw / (f32)(u32)c->w);
            y2 = by + y2;
            r[0].y = y2;
            r[1].y = y2 + (f32)(u32)c->h * ((f32)(u32)c->dh / (f32)(u32)c->h);
        }
        z = wk->unk_038 + (f32)(c->attr & 0x7FFF);
        r[1].z = z;
        r[0].z = z;
        r[1].col = -1;
        r[0].col = -1;
        cpSprPut(c->tex, r);
        n = (u16)(n - 1);
        c++;
    } while (n != 0);
    }
}

void draw_work_board_sub(PLW *wk);
void draw_work_board_sub(PLW *wk) {
    struct {
        f32 x0, y0, z0, w0;
        f32 x1, y1, z1, w1;
        s32 color;
    } r;
    f32 z;
    f32 a;
    s32 flags;
    u32 col;

    z = calc_2d_zpos(-wk->unk_038);
    flags = wk->disp_flags;
    col = 0x80000000;
    if (flags & 0x20) {
        a = wk->alpha;
        if (a < 1.0) {
            col = (fptoui(127.0f * a) & 0xFF) << 24;
        }
    }
    if (flags & 0x400) {
        col |= (fptoui(255.0f * wk->scale_x) & 0xFF) << 16;
        col |= (fptoui(255.0f * wk->scale_y) & 0xFF) << 8;
        col |= (fptoui(255.0f * wk->scale_z) & 0xFF);
    }
    r.x0 = 0;
    r.x1 = 640.0f;
    r.y0 = 0;
    r.y1 = 448.0f;
    r.z1 = z;
    r.z0 = z;
    r.w1 = 1.0f;
    r.w0 = 1.0f;
    r.color = col;
    flps0D00((s32 *)&r);
}

void draw_work_board_sub2(PLW *wk);
void draw_work_board_sub2(PLW *wk) {
    struct {
        f32 x0, y0, z0, w0;
        f32 x1, y1, z1, w1;
        s32 color;
    } r;
    f32 z;
    f32 a;
    s32 flags;
    u32 col;

    z = calc_2d_zpos(wk->unk_038);
    flags = wk->disp_flags;
    col = 0x80000000;
    if (flags & 0x20) {
        a = wk->alpha;
        if (a < 1.0) {
            col = (fptoui(127.0f * a) & 0xFF) << 24;
        }
    }
    if (flags & 0x400) {
        col |= (fptoui(255.0f * wk->scale_x) & 0xFF) << 16;
        col |= (fptoui(255.0f * wk->scale_y) & 0xFF) << 8;
        col |= (fptoui(255.0f * wk->scale_z) & 0xFF);
    }
    r.x0 = 0;
    r.x1 = 640.0f;
    r.y0 = 0;
    r.y1 = 448.0f;
    r.z1 = z;
    r.z0 = z;
    r.w1 = 1.0f;
    r.w0 = 1.0f;
    r.color = col;
    flps0D00((s32 *)&r);
}

extern s8 TexCtrlWork[];
extern s32 TexWork[];
void flps0F00(void *);
void cpSprPut(s32 arg0, void *arg1) {
    struct {
        f32 x0, y0, z0, w0;
        f32 x1, y1, z1, w1;
        s32 c;
        f32 u0, v0, u1, v1;
    } r;
    s32 tex;
    f32 z;

    z = calc_2d_zpos(-M2C_FIELD(arg1, f32 *, 8));
    flSetRenderState(0x61, 0x10000);
    tex = TexWork[TexCtrlWork[arg0]];
    if (tex != -1) {
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        r.x0 = M2C_FIELD(arg1, f32 *, 0);
        r.x1 = M2C_FIELD(arg1, f32 *, 0x18);
        r.y0 = M2C_FIELD(arg1, f32 *, 4);
        r.y1 = M2C_FIELD(arg1, f32 *, 0x1C);
        r.y0 -= 16.0f;
        r.y1 -= 16.0f;
        r.z1 = z;
        r.z0 = z;
        r.w1 = 1.0f;
        r.w0 = 1.0f;
        r.c = M2C_FIELD(arg1, s32 *, 0x14);
        r.u0 = M2C_FIELD(arg1, f32 *, 0xC);
        r.v0 = M2C_FIELD(arg1, f32 *, 0x10);
        r.u1 = M2C_FIELD(arg1, f32 *, 0x24);
        r.v1 = M2C_FIELD(arg1, f32 *, 0x28);
        flps0F00(&r);
        flSetRenderState(0x61, 0);
    }
}

void cpBeta(void *arg0);
void cpBeta(void *arg0) {
    struct {
        f32 x0, y0, z0, w0;
        f32 x1, y1, z1, w1;
        s32 color;
    } r;
    f32 z;

    z = calc_2d_zpos(-M2C_FIELD(arg0, f32 *, 8));
    r.x0 = M2C_FIELD(arg0, f32 *, 0);
    r.x1 = M2C_FIELD(arg0, f32 *, 0x18);
    r.y0 = M2C_FIELD(arg0, f32 *, 4);
    r.y1 = M2C_FIELD(arg0, f32 *, 0x1C);
    r.y0 -= 16.0f;
    r.y1 -= 16.0f;
    r.z1 = z;
    r.z0 = z;
    r.w1 = 1.0f;
    r.w0 = 1.0f;
    r.color = M2C_FIELD(arg0, s32 *, 0x14);
    flps0D00((s32 *)&r);
}

static f32 calc_2d_zpos(f32 arg0) {
    M16 m;
    V4 out;
    V4 in;

    flmatInit(&m);
    flSetRenderState(0x19, (s32)&m);
    in.x = 0;
    in.y = 0;
    in.z = arg0;
    flvecrRotTransPers(&out, &in);
    return out.z;
}
