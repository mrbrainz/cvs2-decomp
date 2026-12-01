#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Sjis2Jis();
void nfLoad(PLW *arg0, s32 arg1, s32 arg2);
s32 nfDisp_Sprite(s32, PLW *);
extern s32 np;
void nfDisp();

extern s8 FontON;
extern s32 RAM_NEC_FONT_START;
void nfStartUp(PLW *wk);
void nfStartUp(PLW *wk) {
    np = (s32) ((u8 *)RAM_NEC_FONT_START + 0xEE000);
    memset(np, 0, 0x14D0);
    nfLoad((PLW *)RAM_NEC_FONT_START, 1, 0);
    M2C_FIELD(np, s32 *, 0x148C) = (s32) M2C_FIELD(np, s32 *, 0x1488);
    M2C_FIELD(np, s32 *, 0x1494) = (s32) M2C_FIELD(np, s32 *, 0x1490);
    M2C_FIELD(np, s32 *, 0x149C) = (s32) M2C_FIELD(np, s32 *, 0x1498);
    M2C_FIELD(np, s32 *, 0x14A4) = (s32) M2C_FIELD(np, s32 *, 0x14A0);
    FontON = 0;
}

M2C_UNK LoadBin(M2C_UNK, s32, M2C_UNK, void *);
extern s8 font_height_tbl[4];
extern s8 font_width_tbl[4];
void nfLoad(PLW *arg0, s32 arg1, s32 arg2) {
    s32 temp_t0;
    void *temp_a3;

    temp_t0 = arg2;
    temp_t0 = temp_t0 * 4;
    M2C_FIELD((temp_t0 + np), s32 *, 0x1488) = font_height_tbl[arg1];
    M2C_FIELD((temp_t0 + np), s32 *, 0x1490) = font_width_tbl[arg1];
    temp_a3 = (void *) (temp_t0 + np);
    M2C_FIELD(temp_a3, s32 *, 0x1498) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x1488) * M2C_FIELD(temp_a3, s32 *, 0x1490));
    M2C_FIELD((temp_t0 + np), PLW **, 0x14A0) = arg0;
    LoadBin(3, (s32)arg0, 1, temp_a3);
}

extern s32 cd;
extern u8 *RAM_FREE_WORK_START;
M2C_UNK nfInit_Texture(s32, void *);
void nfInit(s32 arg0);
void nfInit(s32 arg0) {

    FontON = 1;
    switch (arg0) {
    case 0:
        M2C_FIELD(np, f32 *, 0x14B4) = 0.9f;
        M2C_FIELD(np, s32 *, 0x14C8) = 0x140;
        M2C_FIELD(np, f32 *, 0x14CC) = 1.0f;
        break;
    case 1:
        M2C_FIELD(np, f32 *, 0x14B4) = 0.9f;
        M2C_FIELD(np, s32 *, 0x14C8) = 0x40;
        M2C_FIELD(np, f32 *, 0x14CC) = 1.0f;
        break;
    case 2:
        M2C_FIELD(np, f32 *, 0x14B4) = 11.91f;
        M2C_FIELD(np, s32 *, 0x14C8) = 0x140;
        M2C_FIELD(np, f32 *, 0x14CC) = 1.2f;
        FontON = 2;
        break;
    case 3:
        break;
    }
    memset(np, 0, 0x1480);
    memset(RAM_NEC_FONT_START + 0xED800, 0, 0x800);
    if (arg0 != 3) {
        nfInit_Texture(M2C_FIELD(np, s32 *, 0x14C8), (u8 *)RAM_NEC_FONT_START + 0xED800);
    }
    memset(np + 0x800, 0, 0x500);
    memset(np + 0xD00, 0, 0x280);
    M2C_FIELD(np, s32 *, 0x14A8) = 0;
    M2C_FIELD(np, s32 *, 0x14AC) = 0;
    M2C_FIELD(np, s32 *, 0x14B0) = 0;
    M2C_FIELD(np, f32 *, 0x14B8) = M2C_FIELD(np, f32 *, 0x14CC);
    M2C_FIELD(np, f32 *, 0x14BC) = M2C_FIELD(np, f32 *, 0x14CC);
    M2C_FIELD(np, f32 *, 0x14C0) = 1.0f;
    M2C_FIELD(np, s32 *, 0x14C4) = 0;
    cd = (s32)(RAM_FREE_WORK_START + 0x530000);
}

s32 SJisToJisindex(PLW *arg0);
s32 SJisToJisindex(PLW *arg0) {
    s16 jis;
    s16 hi;
    s16 lo;

    jis = Sjis2Jis((s32)arg0);
    hi = (u8)(jis >> 8);
    lo = (u8)jis;
    return (u16)((hi - 0x21) * 0x5E + (lo - 0x21));
}

s32 Sjis2Jis(s32 arg0) {
    u16 temp_v1;
    s32 var_a0;
    s32 var_v0;
    s32 var_v1;
    s32 temp_s16;

    temp_v1 = ((s32)(u16)arg0 >> 8) & 0xFF;
    var_a0 = arg0 & 0xFF;
    if (temp_v1 < 0xA0) {
        var_v0 = 0x71;
    } else {
        var_a0 = arg0 & 0xFF;
        var_v0 = 0xB1;
    }
    temp_v1 -= (u16)var_v0;
    var_v1 = (u16)((s16)temp_v1 * 2 + 1);
    if ((u16)var_a0 > 0x7F) {
        var_a0 = (u16)(var_a0 - 1);
    }
    if ((u16)var_a0 >= 0x9E) {
        var_a0 = (u16)(var_a0 - 0x7D);
        var_v1 = (u16)(var_v1 + 1);
    } else {
        var_a0 = (u16)(var_a0 - 0x1F);
    }
    return (u16)((((s16)var_v1) << 8) | ((s16)var_a0));
}

extern u16 font_color_tbl[];
void ExpandFont(s16 arg0, u16 *arg1, s32 arg2, s32 arg3);
void ExpandFont(s16 arg0, u16 *arg1, s32 arg2, s32 arg3) {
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
    row = arg1;
    row = row + 0x21;
    i4 = arg2 * 4;
    { s32 a = arg0; u8 *q = (u8 *)i4 + np; src = (u8 *)(*(s32 *)(q + 0x14A0) + *(s32 *)(q + 0x1498) * a); }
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

void nfReload(void);
void nfReload(void) {
    s32 var_v1;
    u8 *base;
    u8 *temp_a0;
    u8 *temp_a1;
    u8 *temp_a1_2;

    nfReload_Init();
    var_v1 = 0;
    goto cond;
body:
    base = (u8 *) (np + (M2C_FIELD(np, s32 *, 0x14B0) * 0x140));
    temp_a0 = base + var_v1;
    if (M2C_FIELD(temp_a0, u8 *, 0xD00) & 2) {
        M2C_FIELD(temp_a0, u8 *, 0xD00) |= 4;
        base = (u8 *) (np + (M2C_FIELD(np, s32 *, 0x14B0) * 0x140));
        temp_a1 = base + var_v1;
        M2C_FIELD(temp_a1, u8 *, 0xD00) &= 0xFD;
    }
    base = (u8 *) (np + (M2C_FIELD(np, s32 *, 0x14B0) * 0x140));
    temp_a1_2 = base + var_v1;
    var_v1 += 1;
    M2C_FIELD(temp_a1_2, u8 *, 0xD00) &= 0xFE;
cond:
    if (var_v1 < M2C_FIELD(np, s32 *, 0x14C8)) {
        goto body;
    }
    M2C_FIELD(np, s32 *, 0x14B0) = (s32) (M2C_FIELD(np, s32 *, 0x14B0) ^ 1);
}

s32 nfCheck(s16 arg0, s32 arg1, s32 arg2);
s32 nfCheck(s16 arg0, s32 arg1, s32 arg2) {
    s32 var_a3;
    s32 var_v0;
    u8 *b = (u8 *)np;

    var_v0 = 0;
    var_a3 = 0;
    while (var_v0 < M2C_FIELD(np, s32 *, 0x14C8)) {
        s32 temp_a0 = *(s32 *)(b + 0x14B0);
        u8 *q = b + temp_a0 * 0x280 + var_a3;
        if (*(s16 *)(q + 0x800) == arg0) {
            u8 *p = b + temp_a0 * 0x140 + var_v0;
            if ((p[0xF80] == arg1) && (p[0x1200] == arg2)) {
                return var_v0;
            }
        }
        var_a3 += 2;
        var_v0++;
    }
    return -1;
}

s32 nfSearch(void);
s32 nfSearch(void) {
    #pragma divbyzerocheck on
    s32 i;
    s32 idx;
    s32 off;
    s32 sel;
    u8 f;
    u8 *b = (u8 *)np;

    for (i = 0; i < *(s32 *)(b + 0x14C8); i++) {
        sel = *(s32 *)(b + 0x14B0);
        off = *(s32 *)(b + sel * 4 + 0x14A8);
        idx = (off + i) % (s32)*(u32 *)(b + 0x14C8);
        if (*(s16 *)(b + sel * 0x280 + idx * 2 + 0x800) == 0) {
            goto found;
        }
        f = *(u8 *)(b + sel * 0x140 + idx + 0xD00);
        if (f & 1) {
            continue;
        }
        if (f & 4) {
found:
            sel = *(s32 *)(np + 0x14B0) * 4; *(s32 *)(sel + np + 0x14A8) += 1;
            sel = *(s32 *)(np + 0x14B0) * 4; ((s32 *)(sel + np))[0x14A8 / 4] %= *(s32 *)(np + 0x14C8);
            return idx;
        }
    }
    return -1;
}

s32 check_code(s32 arg0);
s32 check_code(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFF;
    if (temp_v1 >= 0x80) {
        if (temp_v1 < 0xA0) {
            return 0;
        }
    }
    if (temp_v1 >= 0xE0) {
        if (temp_v1 < 0x100) {
            return 0;
        }
    }
    return 1;
}

s32 check_ascii();
s32 check_ascii(s32 arg0) {
    s32 temp_v1;
    s32 var_v0;

    temp_v1 = arg0 & 0xFF;
    if (temp_v1 < 0x60) {
        var_v0 = temp_v1 + 0x7FFF + 0x520;
        return var_v0 & 0xFFFF;
    }
    if (temp_v1 < 0x80) {
        var_v0 = temp_v1 + 0x7FFF + 0x521;
        return var_v0 & 0xFFFF;
    }
    if (temp_v1 == 0xA5) {
        return 0x85A3;
    }
    var_v0 = temp_v1 + 0x7FFF + 0x4FF;
    return var_v0 & 0xFFFF;
}

void nfSetColor();
void nfSetColor(PLW *wk) {
    M2C_FIELD(np, PLW **, 0x14C4) = wk;
}

void nfSetSize(f32 arg0);
void nfSetSize(f32 arg0) {
    M2C_FIELD(np, f32 *, 0x14B8) = (f32) (arg0 * M2C_FIELD(np, f32 *, 0x14CC));
    M2C_FIELD(np, f32 *, 0x14BC) = (f32) (arg0 * M2C_FIELD(np, f32 *, 0x14CC));
}

void nfSetScale(f32 arg0, f32 arg1);
void nfSetScale(f32 arg0, f32 arg1) {
    M2C_FIELD(np, f32 *, 0x14B8) = (f32) (arg0 * M2C_FIELD(np, f32 *, 0x14CC));
    M2C_FIELD(np, f32 *, 0x14BC) = (f32) (arg1 * M2C_FIELD(np, f32 *, 0x14CC));
}

void nfSetTrnsl(f32 arg0);
void nfSetTrnsl(f32 arg0) {
    M2C_FIELD(np, f32 *, 0x14C0) = arg0;
}

void nfDisp(PLW *wk) {
    nfDisp_Sprite(np, wk);
}

extern u8 *zen_tbl;
void han2zen(u8 *src, u8 *dst);
void han2zen(u8 *src, u8 *dst) {
    s32 c;
    u8 *t;

    while ((c = *src) != 0) {
        if (((c >= 0x80) && (c <= 0x9F)) || ((c >= 0xE0) && (c < 0x100))) {
            dst[0] = c;
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } else {
            src += 1;
            t = zen_tbl + (c * 2);
            dst[0] = t[0];
            dst[1] = t[1];
            dst += 2;
        }
    }
    *dst = 0;
}
