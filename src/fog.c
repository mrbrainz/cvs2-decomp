#include "common.h"
#include "plw.h"
#include "m2c.h"
void FontPutSysExit();
void FontPutSys();

typedef struct { s32 unk0; s32 count; s32 unk8; f32 unkC; f32 tbl[0x81]; } FogW;
extern FogW fog_w;
void fog_table_set(void);
void fog_table_set(void) {
    s32 i;
    u8 *p = (u8 *)&fog_w;

    for (i = 0; i < fog_w.count; i++) {
        *(f32 *)(p + 0x10) = 1.0f - (f32)i / (f32)fog_w.count;
        p += 4;
    }
    for (; i < 0x81; i++) {
        fog_w.tbl[i] = 0.0f;
    }
}

typedef union { f32 f[2]; struct { s32 a, b; } i; } FogSp;
f32 flPow(f32, f32);
void fog_enable_set(void);
void fog_enable_set(void) {
    FogSp sp;
    s32 col;
    if ((s8)fog_w.unk0 != 0) {
        f32 two = 2.0f;
        sp.f[0] = fog_w.unkC / (((f32)((fog_w.count & 0xF) + 0x10) * flPow(two, (f32)(fog_w.count >> 4))) / 16.0f);
        sp.f[1] = fog_w.unkC;
        col = fog_w.unk8 | (((fog_w.count * 2) & 0xFF) << 0x18);
        flSetRenderState(0xF, col);
        flSetRenderState(0x10, *(s32 *)&sp.i.a);
        flSetRenderState(0x11, *(s32 *)&sp.i.b);
        return;
    }
    sp.f[0] = 1e7f;
    sp.f[1] = 1e7f;
    flSetRenderState(0xF, 0);
    flSetRenderState(0x10, *(s32 *)&sp.i.a);
    flSetRenderState(0x11, *(s32 *)&sp.i.b);
}

void FontPutSys(void) {

}

M2C_UNK camera_set_on_cockpit_grid();
M2C_UNK cpSetTrnslMode(M2C_UNK, M2C_UNK);
M2C_UNK draw_bilinear_set(M2C_UNK);
M2C_UNK flClear(M2C_UNK, M2C_UNK);
void FontPutSysStart();
void FontPutSysStart(void) {
    camera_set_on_cockpit_grid();
    draw_bilinear_set(0);
    cpSetTrnslMode(4, 5);
    flClear(0, 0);
}

void FontPutSysExit(void) {

}

typedef struct { s8 col; s8 pad[3]; f32 w; f32 adv; s32 flag; } FAtrb;
typedef struct { f32 x, y, z; s32 w; f32 x2, y2, z2; s32 w2; s32 col; f32 u0, v0, u1, v1; } FVtx;
typedef struct { s16 x; s16 y; s32 n; u8 str[1]; } FNode;
M2C_UNK flReloadTexture(s32, s32 *);
f32 flRoundOff(f32);
M2C_UNK flmatInit(void *);
M2C_UNK flps0F00(FVtx *);
M2C_UNK flvecrRotTransPers(f32 *, f32 *);
void nfDisp(u8 *, f32, f32, f32);
void nfSetScale(f32, f32);
u32 strlen(u8 *);
extern s32 SysFont;
extern s32 atrb_col_tbl[];
extern FAtrb font_atrb_tbl[];
void FontPut(f32 z, FNode *nd);
void FontPut(f32 z, FNode *nd) {
    FVtx v;
    s32 mat[16];
    f32 pos[4];
    u8 buf[0x40];
    f32 src[3];
    FVtx *p;
    FAtrb *at;
    u8 *s;
    s32 *ct;
    s32 sel;
    u8 c;
    s32 t;
    s32 xo;
    s32 yo;
    s32 wd;
    f32 fz;
    f32 fx;
    f32 vv;
    u8 *d;
    f32 q;
    f32 q2;
    f32 q3;

    if (nd->n == 0) {
        FontPutSys();
        return;
    }
    flmatInit(mat);
    flSetRenderState(0x19, (s32)mat);
    src[0] = 0;
    src[1] = 0;
    src[2] = -z;
    flvecrRotTransPers(pos, src);
    fz = pos[2];
    flReloadTexture(1, &SysFont);
    flSetRenderState(4, SysFont);
    at = &font_atrb_tbl[nd->n];
    ct = atrb_col_tbl;
    s = nd->str;
    p = &v;
    v.x = (f32)nd->x;
    v.y = (f32)nd->y;
    v.y -= 16.0f;
    v.z = fz;
    v.w = 0x3F800000;
    v.x2 = v.x + flRoundOff(at->w);
    v.y2 = v.y + flRoundOff(at->w);
    v.z2 = fz;
    v.w2 = 0x3F800000;
    v.col = atrb_col_tbl[at->col];
    while ((c = *s) != 0) {
        if (c == 0x5E) {
            s++;
            t = *(s8 *)s;
            c = t + 0x3C;
            if (t == 0x5A) {
                c = 0x5C;
            }
            if (t == 0x59) {
                c = 0x5E;
            }
        }
        sel = c;
        if (sel < 0x90) {
            c -= 0x20;
uv:
            p->u0 = (f32)(c & 0xF) / (q = 16.0f);
            p->u1 = (q2 = 0.0625f) + p->u0;
            vv = (f32)(c >> 4) / q;
            if (at->flag == 1) {
                vv = 0.4375f + vv;
            }
            p->v0 = vv;
            p->v1 = q2 + vv;
            draw_bilinear_set(0);
            flps0F00(p);
            p->x = p->x + at->adv;
            p->x2 = p->x2 + at->adv;
        } else if (sel >= 0xFE) {
            s++;
            d = buf;
            for (;;) {
                *d = *(s8 *)s;
                if (*d == 0 || *d >= 0xFE) {
                    break;
                }
                d++;
                s++;
            }
            *d = 0;
            if (sel == 0xFF) {
                xo = 4;
                yo = -3;
                wd = 20;
            } else {
                nfSetScale(0.8f, 0.8f);
                xo = 1;
                wd = 10;
                yo = 1;
            }
            fx = (f32)(s32)(p->x + (f32)xo);
            nfDisp(buf, fx, (f32)(s32)(p->y + (f32)(yo + 0x12)), 0.9f);
            if (sel == 0xFE) {
                nfSetScale(1.0f, 1.0f);
            }
            flReloadTexture(1, &SysFont);
            flSetRenderState(4, SysFont);
            p->x += (f32)(wd * strlen(buf) / 2 + 4);
            p->x2 += (f32)(wd * strlen(buf) / 2 + 4);
        } else if (sel >= 0xF0) {
            c = sel - 0x64;
            goto uv;
        } else {
            s32 a1;
            s32 b;
            f32 f2, f1, f3, f0;
            s32 k = sel & 0xF;
            f2 = (f32)((k % 6) * 0x18 + 1) / (q = 256.0f);
            f1 = (f32)((k % 6) * 0x18 + 0x17) / q;
            f3 = (f32)((k / 6) * 0x18 + 0xD1) / q;
            f0 = (f32)((k / 6) * 0x18 + 0xE7) / q;
            if (sel & 0x20) {
                p->u0 = f1;
                p->u1 = f2;
            } else {
                p->u0 = f2;
                p->u1 = f1;
            }
            if (sel & 0x40) {
                p->v0 = f0;
                p->v1 = f3;
            } else {
                p->v0 = f3;
                p->v1 = f0;
            }
            p->x2 = p->x + flRoundOff(32.0f);
            p->y -= (q3 = 8.0f);
            p->y2 = p->y + flRoundOff(32.0f);
            if ((u32)(sel - 0x99) < 2U) {
                p->col = ct[at->col + 4];
            }
            draw_bilinear_set(1);
            flps0F00(p);
            p->x += 32.0f;
            p->y += q3;
            p->x2 = p->x + flRoundOff(at->w);
            p->y2 = p->y + flRoundOff(at->w);
            p->col = ct[at->col];
        }
        s++;
    }
}
