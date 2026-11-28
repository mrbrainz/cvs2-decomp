/* P166: host bodies for the 2D draw functions of the title path that are still INCLUDE_ASM:
     FontPut        0x13FC80 (src/fog.c)          system-font strings (memory-card warning, menus)
     nfDisp_Sprite  0x13CC00 (src/nfreload.c)     Shift-JIS strings through the glyph cache
     ExpandFont     0x19A800 (src/check_19A440.c) 2-bit glyph -> 32x32 CT16 cell, on a cache miss of nfDisp_Sprite
   Each body is the matching queue's best draft (try/matching/matching.db, best_diff 38, 54 and 6). Scored in its
   TU with tools/tucmp.py on 2026-11-28, every remaining difference is a register name or the order of two
   independent instructions: the same loads, stores, float operations and calls in the same order as the asm.
   Not matched C. Weak: the matched definition wins once it exists.

   nfDisp_Sprite takes its string in $a1 and x, y, z in $f12-$f14; the matched nfDisp (check_19A440) forwards
   them without naming the floats, so tools/wasm_fix.py gives nfDisp the three float parameters on the host.
   The parameters here are in the order the callers pass them (same registers as the PS2's). */
#include "common.h"
#include "plw.h"
#include "m2c.h"

void flmatInit(void *m);
int flSetRenderState(s32 state, u32 value);
void flvecrRotTransPers(f32 *d, f32 *v);
int flReloadTexture(s32 n, void *handles);
int flps0F00(void *sprite);
f32 flRoundOff(f32 x);
s32 draw_bilinear_set(s32 on);
void camera_set_on_cockpit2_grid(void);
void FontPutSys(void);
void nfDisp(u8 *str, f32 x, f32 y, f32 z);
void nfSetScale(f32 sx, f32 sy);
s32 nfCheck(s16 code, s32 kind, s32 color);
s32 nfSearch(void);
void nfReload_Texture(s32 cell, void *nf);
s32 SJisToJisindex(s32 code);
s32 check_code(s32 c);
s32 check_ascii(s32 c);
u32 strlen(u8 *s);

/* flps0F00's sprite: two corners (x, y, z, w = 1.0f bits), colour, then u0, v0, u1, v1 (port_gfx.h FLPSSprT). */
typedef struct {
    f32 x, y, z; s32 w;
    f32 x2, y2, z2; s32 w2;
    s32 col;
    f32 u0, v0, u1, v1;
} D2Spr;

/* ---------------------------------------------------------------- FontPut */

typedef struct { s8 col; s8 pad[3]; f32 w; f32 adv; s32 flag; } FAtrb;
typedef struct { s16 x; s16 y; s32 n; u8 str[1]; } FNode;
extern s32 SysFont;
extern s32 atrb_col_tbl[];
extern FAtrb font_atrb_tbl[];

__attribute__((weak)) void FontPut(f32 z, FNode *nd) {
    D2Spr v;
    s32 mat[16];
    f32 pos[4];
    u8 buf[0x40];
    f32 src[3];
    D2Spr *p;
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
        if (c == 0x5E) {            /* '^' escape: the next byte + 0x3C, 'Z' -> 0x5C, 'Y' -> 0x5E */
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
        if (sel < 0x90) {           /* a 16x16 cell of SysFont from ' ' */
            c -= 0x20;
uv:
            vv = (f32)(c & 0xF) / 16.0f;
            p->u0 = vv;
            p->u1 = 0.0625f + vv;
            vv = (f32)(c >> 4) / 16.0f;
            if (at->flag == 1) {
                vv = 0.4375f + vv;
            }
            p->v0 = vv;
            p->v1 = 0.0625f + vv;
            draw_bilinear_set(0);
            flps0F00(p);
            p->x = p->x + at->adv;
            p->x2 = p->x2 + at->adv;
        } else if (sel >= 0xFE) {   /* 0xFE / 0xFF: the following bytes go through nfDisp (Shift-JIS) */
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
        } else {                    /* 0x90..0xEF: a 24x24 button icon, mirrored by bits 0x20 / 0x40 */
            s32 k = sel & 0xF;
            f32 f1, f3, f2, f0;
            f2 = (f32)((k % 6) * 0x18 + 1) / 256.0f;
            f1 = (f32)((k % 6) * 0x18 + 0x17) / 256.0f;
            f3 = (f32)((k / 6) * 0x18 + 0xD1) / 256.0f;
            f0 = (f32)((k / 6) * 0x18 + 0xE7) / 256.0f;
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
            p->y -= 8.0f;
            p->y2 = p->y + flRoundOff(32.0f);
            if ((u32)(sel - 0x99) < 2U) {
                p->col = ct[at->col + 4];
            }
            draw_bilinear_set(1);
            flps0F00(p);
            p->x += 32.0f;
            p->y += 8.0f;
            p->x2 = p->x + flRoundOff(at->w);
            p->y2 = p->y + flRoundOff(at->w);
            p->col = ct[at->col];
        }
        s++;
    }
}

/* ---------------------------------------------------------------- nfDisp_Sprite, ExpandFont */

/* *np (np 0x3F20B4): 32x32 CT16 glyph buffer, then two banks of 0x140 cache cells; offsets from nfSetScale /
   nfSetTrnsl (check_19A440) and the asm's loads. */
typedef struct {
    u16 glyph[0x400];
    u16 code[2][0x140];
    u8 flag[2][0x140];
    u8 kind[2][0x140];
    u8 col[2][0x140];
    u8 pad1480[0xC];
    s32 h;                  /* 0x148C (kind 1) */
    u8 pad1490[4];
    s32 w;                  /* 0x1494 (kind 1), in bytes of 4 pixels */
    u8 pad1498[0x18];
    s32 bank;               /* 0x14B0 */
    u8 pad14B4[4];
    f32 sx;                 /* 0x14B8 */
    f32 sy;                 /* 0x14BC */
    f32 alpha;              /* 0x14C0 */
    s32 color;              /* 0x14C4 */
} NFW;
extern u8 TexCtrlWork[];
extern u8 TexWork[];
extern s32 np;
extern u16 font_color_tbl[];

__attribute__((weak)) void ExpandFont(s16 arg0, u16 *arg1, s32 arg2, s32 arg3) {
    s32 y;
    u16 c0, c1, c2, c3;
    u16 *dst;
    u16 *row;
    u8 *src;
    s32 x, k, mask, sh, v;
    s32 off = arg3 * 8;
    s32 i4;

    c0 = *(u16 *)((u8 *)&font_color_tbl[0] + off);
    c1 = *(u16 *)((u8 *)&font_color_tbl[1] + off);
    c2 = *(u16 *)((u8 *)&font_color_tbl[2] + off);
    c3 = *(u16 *)((u8 *)&font_color_tbl[3] + off);
    dst = arg1;
    for (k = 0; k < 0x400; k += 2) {
        dst[0] = c0;
        dst[1] = c0;
        dst += 2;
    }
    row = arg1 + 0x21;
    i4 = arg2 * 4;
    {
        u8 *q = (u8 *)i4 + np;
        src = (u8 *)(*(s32 *)(q + 0x14A0) + *(s32 *)(q + 0x1498) * arg0);
    }
    for (y = 0; y < *(s32 *)((u8 *)i4 + np + 0x1488); y++) {
        dst = row;
        for (x = 0; x < *(s32 *)((u8 *)i4 + np + 0x1490); x++) {
            u8 b = *src++;
            mask = 0xC0;
            sh = 6;
            for (k = 0; k < 4; k++) {
                v = (b & mask) >> sh;
                if (v-- == 0) {
                    *dst = c0;
                } else if (v-- == 0) {
                    *dst = c1;
                } else if (v == 0) {
                    *dst = c2;
                } else {
                    *dst = c3;
                }
                dst++;
                sh -= 2;
                mask >>= 2;
            }
        }
        row += 0x20;
    }
}

__attribute__((weak)) s32 nfDisp_Sprite(NFW *nf, u8 *str, f32 x, f32 y, f32 z) {
    D2Spr v;
    s32 mat[16];
    f32 rt[4];
    struct { f32 x, y, z; } in;
    s32 tex;
    s32 len;
    s32 i;
    s32 dbl;
    s32 idx;
    s16 hi;
    s16 lo;
    s16 code;
    u8 ch;
    f32 hh;
    s16 jis;

    camera_set_on_cockpit2_grid();
    flmatInit(mat);
    flSetRenderState(0x19, (s32)mat);
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = -z;
    flvecrRotTransPers(rt, &in.x);
    if (Sys->unk_03B[0xB] != 5) {
        y -= 1.0f;
    } else {
        y += 1.0f;
    }
    y += -16.0f;
    v.y = y;
    v.y2 = v.y + nf->sy * (f32)nf->h;
    v.z = v.z2 = rt[2];
    v.w2 = 0x3F800000;
    v.w = 0x3F800000;
    v.col = -1;
    v.col = (((u32)(255.0f * nf->alpha) & 0xFF) << 0x18) + 0xFFFFFF;
    if (nf->sx == 1.0f && nf->sy == 1.0f) {
        draw_bilinear_set(0);
    } else {
        draw_bilinear_set(1);
    }
    len = strlen(str);
    for (i = 0; i < len; i++) {
        ch = *str++;
        if (check_code(ch) != 0) {  /* single byte: half width */
            hi = 0;
            lo = check_ascii(ch);
            dbl = 0;
            v.u1 = 1.0f + (f32)(nf->w * 4) / 2.0f;
        } else {                    /* Shift-JIS pair */
            dbl = 1;
            i++;
            hi = (s16)((ch & 0xFF) << 8);
            lo = *str;
            v.u1 = (f32)(nf->w * 4);
            str++;
        }
        code = hi | lo;
        v.v1 = (f32)nf->h;
        idx = nfCheck(code, 1, nf->color);
        if (idx < 0) {
            idx = nfSearch();
            if (idx < 0) {
                return 0;
            }
            nf->code[nf->bank][idx] = code;
            nf->flag[nf->bank][idx] |= 2;
            nf->flag[nf->bank][idx] &= 0xFB;
            nf->kind[nf->bank][idx] = 1;
            nf->col[nf->bank][idx] = *(u8 *)&nf->color;
            jis = SJisToJisindex(nf->code[nf->bank][idx]);
            ExpandFont(jis, (u16 *)nf, nf->kind[nf->bank][idx], nf->col[nf->bank][idx]);
            nfReload_Texture(idx + nf->bank * 0x140, nf);
        }
        v.u0 = (f32)(((idx & 7) << 5) + 1);
        v.v0 = (f32)((((idx & 0x3F) / 8) << 5) + 1);
        v.u1 += v.u0;
        v.v1 += v.v0;
        v.u0 /= 256.0f;
        v.v0 /= 256.0f;
        v.u1 /= 256.0f;
        v.v1 /= 256.0f;
        nf->flag[nf->bank][idx] |= 1;
        hh = 4.0f * (f32)nf->w;
        v.x = x;
        if (dbl == 0) {
            v.x2 = x + nf->sx * hh / 2.0f;
            x += nf->sx * hh / 2.0f;
        } else {
            v.x2 = x + nf->sx * hh;
            x += nf->sx * hh;
        }
        tex = ((s32 *)TexWork)[((s8 *)TexCtrlWork)[(idx + nf->bank * 0x140) / 64 + 0x930]];
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        flps0F00(&v);
    }
    return 0;
}
