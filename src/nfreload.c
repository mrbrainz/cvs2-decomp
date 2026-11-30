#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { s8 a[0x1000]; s16 f0_s16; struct { s8 p2_s16[0x2]; s16 f2_s16; }; struct { s8 p5_s8[0x5]; s8 f5_s8; }; } load_w_W;
extern load_w_W load_w;
s8 LoadBusyCheck();
void nfReload_Init();

M2C_UNK ADXF_Close(s32);
s32 ADXF_GetStat(s32);
void LoadTask(void);
M2C_UNK flFlip(M2C_UNK);
extern s32 adxf;
static void FcloseForce();
static void FcloseForce(void) {
    if (adxf != 0) {
loop_1:
        if (ADXF_GetStat(adxf) == 2) {
            LoadTask();
            flFlip(0);
            goto loop_1;
        }
        ADXF_Close(adxf);
        adxf = 0;
    }
}

s32 ADXF_GetFsizeSct(s32);
s32 ADXF_Open(s32, M2C_UNK);
s32 ADXF_OpenAfs(s32, s32);
M2C_UNK ADXF_ReadNw(s32, s32, s32);
M2C_UNK ADXM_WaitVsync();
extern u8 RomData[];
s32 LoadBin(s32 arg0, M2C_UNK arg1);
s32 LoadBin(s32 arg0, M2C_UNK arg1) {
    s32 h;
    s32 size;
    s32 stat;
    s32 *p;
    s32 idx;
    s32 afs;

    afs = (arg0 >> 0x10) & 0xFFFF;
    idx = arg0 & 0xFFFF;
    if (afs == 0) {
        afs = 2;
    }
    p = (s32 *)(RomData + idx * 4);
    do {
retry:
        while (adxf_open_ck() == 0) {
            ADXM_WaitVsync();
        }
        if (afs == 0) {
            h = ADXF_Open(*p, 0);
        } else {
            h = ADXF_OpenAfs(afs, idx);
        }
        while (h == 0) {
            goto retry;
        }
        size = ADXF_GetFsizeSct(h);
        ADXF_ReadNw(h, size, arg1);
        do {
            ADXM_WaitVsync();
            stat = ADXF_GetStat(h);
        } while (stat == 2);
        ADXF_Close(h);
    } while (stat != 3);
    return size;
}

extern u8 LoadQArea[];
void LoadBinReq(s32 arg0, s32 arg1);
void LoadBinReq(s32 arg0, s32 arg1) {
    struct { s8 p[0x4]; s32 v; } *fa_temp_a2_4;
    void *temp_a2;

    temp_a2 = (u8 *)LoadQArea + (load_w.f2_s16 * 0x10);

    fa_temp_a2_4 = (void *)temp_a2;
    M2C_FIELD(temp_a2, s32 *, 0) = arg0;
    fa_temp_a2_4->v = arg1;
    load_w.f2_s16 += 1;
    load_w.f2_s16 = (s16) (load_w.f2_s16 & 0x1F);
    load_w.f5_s8 = 1;
}

s8 LoadBusyCheck(void) {
    return load_w.a[5];
}

s32 LoadBusyCheckOnce(s32 arg0);
s32 LoadBusyCheckOnce(s32 arg0) {
    s16 *w = (s16 *)load_w.a;
    s32 *p;
    s32 i;

    p = (s32 *)(LoadQArea + load_w.f0_s16 * 0x10);
    for (i = load_w.f0_s16; i <= load_w.f2_s16; i++) {
        if (*p == arg0) {
            return 1;
        }
        p = (s32 *)(LoadQArea + ((w[0] + i) & 0x1F) * 0x10);
    }
    return 0;
}

s32 LoadReqKill();
s32 LoadReqKill(void) {
    FcloseForce();
    return memset((s32) load_w.a, 0, 0x10);
}

s32 adxf_open_ck();extern u8 RomData[];
extern s32 load_err;
extern s32 rsct;
void LoadTask(void) {
    s32 v;
    s32 a0;
    s32 a1;
    s32 st;
    s8 *w = load_w.a;
    s32 *q;

    q = (s32 *)(LoadQArea + (load_w.f0_s16 * 0x10));
    switch (load_w.a[4]) {
    case 0:
        if (w[5] == 0) {
            break;
        }
        FcloseForce();
        load_err = 0;
        w[4] = w[4] + 1;
    case 1:
        if (adxf_open_ck() == 0) {
            break;
        }
        v = q[0];
        a0 = (v >> 0x10) & 0xFFFF;
        a1 = v & 0xFFFF;
        if (a0 == 0) {
            a0 = 2;
        }
        if (a0 == 0) {
            adxf = ADXF_Open(*(s32 *)(RomData + (a1 * 4)), 0);
        } else {
            adxf = ADXF_OpenAfs(a0, a1);
        }
        if (adxf == 0) {
            break;
        }
        q[2] = ADXF_GetFsizeSct(adxf);
        q[3] = 0;
        w[4] = w[4] + 1;
        break;
    case 2:
        rsct = q[2];
        ADXF_ReadNw(adxf, rsct, q[1] + (q[3] << 0xB));
        w[4] = w[4] + 1;
        break;
    case 3:
        st = ADXF_GetStat(adxf);
        w[6] = st;
        if (st == 2) {
            break;
        }
        if (st == 4) {
            ADXF_Close(adxf);
            adxf = 0;
            w[4] = 1;
            break;
        }
        w[4] = w[4] + 1;
        break;
    case 4:
        ADXF_Close(adxf);
        adxf = 0;
        w[4] = 0;
        *(s16 *)&w[0] = *(s16 *)&w[0] + 1;
        *(s16 *)&w[0] = *(s16 *)&w[0] & 0x1F;
        if (*(s16 *)&w[0] == *(s16 *)&w[2]) {
            w[5] = 0;
        }
        break;
    }
}

typedef struct { s32 a; s32 b; s32 p; s32 c; s32 d[4]; } NfTex;
extern s32 RAM_FREE_WORK_START;
M2C_UNK AR_load_texture_once_memory(s32, M2C_UNK *);
extern NfTex anon_310;
void nfInit_Texture(s32 arg0);
void nfInit_Texture(s32 arg0) {
    NfTex sp30;
    u16 *var_a3;
    s32 var_s0;
    s32 var_s1;
    s32 var_t0;

    var_t0 = 0;
    sp30 = anon_310;
    var_a3 = (u16 *)RAM_FREE_WORK_START;
    sp30.p = (s32)var_a3;
    do {
        var_a3[0] = 0xFFFF;
        var_t0 += 2;
        var_a3[1] = 0xFFFF;
        var_a3 += 2;
    } while (var_t0 < 0x10000);
    var_s1 = arg0 >> 6;
    if (arg0 < 0) {
        var_s1 = (s32) (arg0 + 0x3F) >> 6;
    }
    var_s0 = 0;
    if (0 < var_s1) {
        do {
            AR_load_texture_once_memory(var_s0 + 0x930, (M2C_UNK *)&sp30);
            var_s0 += 1;
        } while (var_s0 < var_s1);
    }
    var_s0 = 0;
    if (0 < var_s1) {
        do {
            AR_load_texture_once_memory(var_s0 + 0x935, (M2C_UNK *)&sp30);
            var_s0 += 1;
        } while (var_s0 < var_s1);
    }
}

void nfReload_Init(void) {

}

typedef struct {
    s32 pad[4];
    u8 *ptr;
    s32 pad2[15];
} LockInfo;
M2C_UNK flLockTexture(M2C_UNK, s32, M2C_UNK *, M2C_UNK);
M2C_UNK flUnlockTexture(s32);
extern u8 TexCtrlWork[];
extern u8 TexWork[];
void nfReload_Texture(s32 arg0, void *arg1);
void nfReload_Texture(s32 arg0, void *arg1) {
    LockInfo sp40;
    s32 temp_s0;
    s32 i;
    s32 j;
    u16 *dst;
    u16 *src;
    s8 *ctrl;

    src = arg1;
    ctrl = (s8 *)(TexCtrlWork + 0x930);
    temp_s0 = *(s32 *)(TexWork + (ctrl[arg0 / 64] * 4));
    flLockTexture(0, temp_s0, (M2C_UNK *)&sp40, 2);
    dst = (u16 *)(sp40.ptr + ((arg0 & 7) << 6) + (((arg0 & 0x3F) / 8) << 0xE));
    for (i = 0; i < 0x20; i++) {
        for (j = 0; j < 0x20; j += 2) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        }
        dst += 0xE0;
    }
    flUnlockTexture(temp_s0);
}

M2C_UNK flReloadTexture(s32, void *);
typedef struct {
    u8 pad0[0x800];
    u16 code[2][0x140];
    u8 flag[2][0x140];
    u8 kind[2][0x140];
    u8 col[2][0x140];
    u8 pad1480[0xC];
    s32 h;
    u8 pad1490[4];
    s32 w;
    u8 pad1498[0x18];
    s32 bank;
    u8 pad14B4[4];
    f32 sx;
    f32 sy;
    f32 alpha;
    s32 color;
} NFW;
M2C_UNK ExpandFont(s16, void *, u8, u8);
s32 SJisToJisindex(s32);
M2C_UNK flmatInit(void *);
void flps0F00(void *);
M2C_UNK flvecrRotTransPers(f32 *, f32 *);
s32 nfCheck(s16, s32, s32);
s32 nfSearch(void);
s32 check_code(s32);
s32 check_ascii(s32);
void nfDisp_Sprite(NFW *nf, f32 x, f32 y, f32 z, u8 *str);
void nfDisp_Sprite(NFW *nf, f32 x, f32 y, f32 z, u8 *str) {
    struct {
        f32 x0, y0, z0; s32 w0;
        f32 x1, y1, z1; s32 w1;
        s32 c;
        f32 u0, v0, u1, v1;
    } v;
    s32 mat[16];
    f32 rt[4];
    struct { f32 x, y, z; } in;
    M2C_UNK flReloadTexture(s32, s32 *);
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
    f32 k;
    f32 two;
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
    *(f32 *)&v.y0 = y;
    v.y1 = v.y0 + nf->sy * (f32)nf->h;
    v.z0 = v.z1 = rt[2];
    v.w1 = 0x3F800000;
    v.w0 = 0x3F800000;
    v.c = -1;
    v.c = (((u32)(255.0f * nf->alpha) & 0xFF) << 0x18) + 0xFFFFFF;
    if (nf->sx == 1.0f && nf->sy == 1.0f) {
        draw_bilinear_set(0);
    } else {
        draw_bilinear_set(1);
    }
    len = strlen((s32 *)str);
    for (i = 0; i < len; i++) {
        ch = *str++;
        if (check_code(ch) != 0) {
            hi = 0;
            lo = check_ascii(ch);
            dbl = 0;
            v.u1 = 1.0f + (f32)(nf->w * 4) / 2.0f;
        } else {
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
                return;
            }
            nf->code[nf->bank][idx] = code;
            nf->flag[nf->bank][idx] |= 2;
            nf->flag[nf->bank][idx] &= 0xFB;
            nf->kind[nf->bank][idx] = 1;
            nf->col[nf->bank][idx] = *(u8 *)&nf->color;
            jis = SJisToJisindex(nf->code[nf->bank][idx]);
            ExpandFont(jis, nf,
                       nf->kind[nf->bank][idx], nf->col[nf->bank][idx]);
            nfReload_Texture(idx + nf->bank * 0x140, nf);
        }
        v.u0 = (f32)(((idx & 7) << 5) + 1);
        v.v0 = (f32)((((idx & 0x3F) / 8) << 5) + 1);
        v.u1 += v.u0;
        v.v1 += v.v0;
        v.u0 /= (k = 256.0f);
        v.v0 /= k;
        v.u1 /= k;
        v.v1 /= k;
        nf->flag[nf->bank][idx] |= 1;
        hh = 4.0f * (f32)nf->w;
        v.x0 = x;
        if (dbl == 0) {
            v.x1 = x + nf->sx * hh / (two = 2.0f);
            x += nf->sx * hh / two;
        } else {
            v.x1 = x + nf->sx * hh;
            x += nf->sx * hh;
        }
        tex = ((s32 *)TexWork)[((s8 *)TexCtrlWork)[(idx + nf->bank * 0x140) / 64 + 0x930]];
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        flps0F00(&v);
    }
}

static void cpChangePaletteFromMemory(s32 arg0);
extern s32 pl_mt[];
s32 flUpdateSSPalette(s32, s32, s32 *);
void cpSetPaletteData(s32 arg0, s32 arg1);
void cpSetPaletteData(s32 arg0, s32 arg1) {
    s32 buf[18];
    s32 *var_a2;
    s32 var_v1;

    if (arg0 < 8) {
        var_a2 = pl_mt;
        var_v1 = arg0;
    } else {
        var_a2 = pl_mt + 5;
        var_v1 = arg0 - 8;
    }

    buf[0] = 0;
    buf[1] = 0x10;
    buf[2] = 1;
    buf[3] = 0x20;
    buf[5] = 2;
    buf[4] = arg1;
    buf[6] = 5;
    buf[7] = 0xA;
    buf[8] = 0x1F;
    buf[9] = 5;
    buf[10] = 5;
    buf[11] = 0x1F;
    buf[12] = 5;
    buf[13] = 0;
    buf[14] = 0x1F;
    buf[15] = 1;
    buf[16] = 0xF;
    buf[17] = 1;

    if (flUpdateSSPalette(M2C_FIELD(var_a2, s32 *, 0x10), var_v1, buf) == 0) {
        cpChangePaletteFromMemory(arg0);
    }
}

typedef struct { s32 id; s32 tag; } PalEnt;
typedef struct { s32 w[20]; } Lk;
extern u8 ColorRam[];
M2C_UNK PaletteConvertRECtoNATIVE(void *, s32, void *);
static M2C_UNK cpConvertPaletteNative(void *arg0, void *arg1);
M2C_UNK flLockPalette(s32, u32, void *, s32);
M2C_UNK flUnlockPalette(u32);
extern u8 ColorRam1[];
extern PalEnt PalWork[];
extern s32 PalWorkPtr;
static void cpChangePaletteFromMemory(s32 arg0) {
    Lk sp60;
    s32 temp_a0;
    s32 var_s0;
    PalEnt *var_s1;
    void *temp_s2;

    var_s1 = PalWork;
    temp_s2 = ColorRam1 + (arg0 << 5);
    for (var_s0 = 0; var_s0 < PalWorkPtr; var_s1++, var_s0++) {
        if (arg0 == var_s1->tag) {
            temp_a0 = var_s1->id;
            if (temp_a0 != -1) {
                flLockPalette(0, (u32)(temp_a0 & 0xFFFF0000) >> 0x10, &sp60, 3);
                cpConvertPaletteNative(ColorRam + (arg0 * 0x30) + 0x10, temp_s2);
                PaletteConvertRECtoNATIVE(temp_s2, sp60.w[4], &sp60);
                flUnlockPalette((u32)(var_s1->id & 0xFFFF0000) >> 0x10);
                flReloadTexture(1, var_s1);
            }
        }
    }
}

static M2C_UNK cpConvertPaletteNative(void *arg0, void *arg1) {
    u16 *var_a0 = arg0;
    s16 *var_a1 = arg1;
    u16 temp_a3;
    u32 var_t0;

    var_t0 = 0;
    goto check;
body:
    temp_a3 = *var_a0;
    var_t0 += 1;
    *var_a1 = ((temp_a3 & 0x1F) << 0xA) | ((temp_a3 & 0x3E0) | ((temp_a3 & 0x8000) | ((u32)(temp_a3 & 0x7C00) >> 0xA)));
    var_a0++;
    var_a1++;
check:
    if (var_t0 < 0x10U) goto body;
}
