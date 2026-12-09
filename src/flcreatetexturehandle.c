#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 flPS2GetTextureInfoFromContext(s32 *arg0, s32 arg1, s32 arg2);
s32 flPS2CreateTextureHandle(s32 arg0, s32 arg1);
s32 flPS2GetTextureHandle(void);
s32 flPS2GetPaletteInfoFromContext(s32 *arg0, s32 arg1, s32 arg2);
s32 flPS2CreatePaletteHandle(s32 arg0, s32 arg1);

extern u8 flTexture[];
typedef struct {
    s32 len;
    s32 shift;
    s32 mask;
} FLPixelField;
typedef struct {
    s32 desc;
    s32 w;
    s32 h;
    s32 pitch;
    void *ptr;
    s32 bytes;
    FLPixelField r;
    FLPixelField g;
    FLPixelField b;
    FLPixelField a;
} FLContext;
typedef struct FLPalTex FLPalTex;
M2C_UNK flPS2ConvertTextureFromContext(s32 *arg0, FLPalTex *tex, M2C_UNK clut);
M2C_UNK flPS2GetVramFreeArea(s32 *, M2C_UNK);
s32 flCreateTextureHandle(s32 *arg0, s32 arg1);
s32 flCreateTextureHandle(s32 *arg0, s32 arg1) {
    s32 sp4C;
    void *temp_s2;

    sp4C = flPS2GetTextureHandle();
    temp_s2 = flTexture + (((sp4C & 0xFFFF) - 1) << 6);
    flPS2GetTextureInfoFromContext(arg0, sp4C, arg1);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        flPS2GetVramFreeArea(&sp4C, 1);
        M2C_FIELD(temp_s2, s32 *, 0x28) = flPS2GetSystemMemoryHandle(M2C_FIELD(temp_s2, s32 *, 8), 2);
    } else {
        flPS2ConvertTextureFromContext(arg0, temp_s2, 0);
        flPS2CreateTextureHandle(sp4C, arg1);
    }
    return sp4C;
}

M2C_UNK flLogOut(M2C_UNK *, ...);
s32 flPS2GetTextureBuffWidth(s16 arg0);
s32 flPS2GetTextureBuffWidth(s16 arg0);
s32 flPS2GetTextureSize(void *tex);
static s16 flPS2GetTextureVramBlock(void *tex);
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 size;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
    s16 w;
    s16 h;
    s32 fmt;
    s32 unk_20;
    s16 unk_24;
    s16 unk_26;
    s32 mem;
    s16 unk_2C;
    s16 unk_2E;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
} FLTexWork;
extern u8 anon_52[];
extern u8 anon_53[];
s32 flPS2GetTextureInfoFromContext(s32 *arg0, s32 arg1, s32 arg2) {
    FLTexWork *tex;

    tex = (FLTexWork *)(flTexture + (((arg1 & 0xFFFF) - 1) << 6));
    tex->unk_2C = 1;
    tex->unk_00 = arg2;
    tex->unk_04 = arg0[0];
    tex->w = arg0[1];
    tex->h = arg0[2];
    tex->unk_20 = 0;
    tex->mem = 0;
    tex->unk_30 = 0;
    tex->unk_34 = 0;
    switch (arg0[5]) {
    case 0:
        tex->fmt = 0x14;
        tex->unk_0C = 0;
        break;
    case 1:
        tex->fmt = 0x13;
        tex->unk_0C = 1;
        break;
    case 2:
        tex->fmt = 2;
        tex->unk_0C = 2;
        break;
    case 3:
        tex->fmt = 1;
        tex->unk_0C = 3;
        break;
    case 4:
        tex->fmt = 0;
        tex->unk_0C = 4;
        break;
    }
    switch (arg0[1]) {
    default:
        flLogOut((void *)anon_52, arg0[1]);
        return 0;
    case 0x400:
    case 0x200:
    case 0x100:
    case 0x80:
    case 0x40:
    case 0x20:
        break;
    }
    tex->unk_14 = flPS2GetTextureBuffWidth(tex->w);
    switch (arg0[2]) {
    default:
        flLogOut((void *)anon_53, arg0[2]);
        return 0;
    case 0x400:
    case 0x200:
    case 0x100:
    case 0x80:
    case 0x40:
    case 0x20:
        break;
    }
    tex->unk_16 = flPS2GetTextureBuffWidth(tex->h);
    tex->unk_10 = flPS2GetTextureVramBlock(tex);
    tex->size = flPS2GetTextureSize(tex);
    return 1;
}

void *flPS2GetSystemBuffAdrs(s32);
u32 flPS2VIF1CalcLoadImageSize(u32);
u32 flPS2GetSystemTmpBuff(s32, s32);
void flPS2VIF1MakeLoadImage(u32, s32, void *, s32, s16, s16, s16, s32, s32, s32, s32);
void flPS2DmaAddQueue(u32, void *);
extern u8 flPs2VIF1Control[];
s32 flPS2CreateTextureHandle(s32 arg0, s32 arg1) {
    FLTexWork *tex;
    void *src;
    u32 buf;

    tex = (FLTexWork *)(flTexture + (((arg0 & 0xFFFF) - 1) << 6));
    switch (arg1) {
    case 1:
    case 4:
        break;
    default:
    case 5:
    case 2:
    case 3:
        flPS2GetVramFreeArea(&arg0, 1);
        src = flPS2GetSystemBuffAdrs(tex->mem);
        buf = flPS2GetSystemTmpBuff(flPS2VIF1CalcLoadImageSize(tex->size), 0x10);
        if (tex->unk_20 == 0) {
            flPS2VIF1MakeLoadImage(buf, 1, src, tex->size, tex->unk_12, tex->w / 64, tex->fmt, 0, 0, tex->w, tex->h);
        } else {
            flPS2VIF1MakeLoadImage(buf, 1, src, tex->size, tex->unk_12, tex->unk_24 / 64, 0, 0, 0, tex->unk_24, tex->unk_26);
        }
        flPS2DmaAddQueue((buf & 0x0FFFFFFF) | 0x10000000, flPs2VIF1Control);
        break;
    }
    return 1;
}

extern s32 flCTNum;
s32 flPS2GetTextureHandle(void) {
    s32 i;
    u8 *p;

    p = flTexture;
    for (i = 0; i < 0x100; i++) {
        if (M2C_FIELD(p, s16 *, 0x2C) == 0) {
            break;
        }
        p += 0x40;
    }
    flCTNum += 1;
    return i + 1;
}

s32 flPS2GetPaletteHandle(void);
extern u8 flPalette[];
u32 flCreatePaletteHandle(s32 *arg0, s32 arg1);
u32 flCreatePaletteHandle(s32 *arg0, s32 arg1) {
    s32 sp4C;
    void *temp_s2;

    sp4C = flPS2GetPaletteHandle();
    temp_s2 = flPalette + ((((u32) (sp4C & 0xFFFF0000) >> 0x10) - 1) << 6);
    flPS2GetPaletteInfoFromContext(arg0, sp4C, arg1);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        flPS2GetVramFreeArea(&sp4C, 1);
        M2C_FIELD(temp_s2, s32 *, 0x28) = flPS2GetSystemMemoryHandle(M2C_FIELD(temp_s2, s32 *, 8), 2);
    } else {
        if (M2C_FIELD(arg0, s32 *, 4) == 0x100) {
            flPS2ConvertTextureFromContext(arg0, temp_s2, 1);
        } else {
            flPS2ConvertTextureFromContext(arg0, temp_s2, 0);
        }
        flPS2CreatePaletteHandle(sp4C, arg1);
    }
    return (u32) sp4C >> 0x10;
}

static s16 flPS2GetPaletteVramBlock(void *tex);
static s16 flPS2GetPaletteVramBlock(void *tex);
extern u8 anon_115[];
extern u8 anon_116[];
s32 flPS2GetPaletteInfoFromContext(s32 *arg0, s32 arg1, s32 arg2) {
    void *tex;

    tex = flPalette + ((((u32) (arg1 & 0xFFFF0000) >> 0x10) - 1) << 6);
    if (arg0[2] != 1) {
        flLogOut((void *)anon_115);
        return 0;
    }
    switch (arg0[5]) {
    default:
        flLogOut((void *)anon_116);
        return 0;
    case 2:
        M2C_FIELD(tex, s32 *, 0x1C) = 2;
        M2C_FIELD(tex, s32 *, 0xC) = 2;
        break;
    case 3:
        M2C_FIELD(tex, s32 *, 0x1C) = 1;
        M2C_FIELD(tex, s32 *, 0xC) = 3;
        break;
    case 4:
        M2C_FIELD(tex, s32 *, 0x1C) = 0;
        M2C_FIELD(tex, s32 *, 0xC) = 4;
        break;
    }
    if (arg0[1] == 0x100) {
        M2C_FIELD(tex, s16 *, 0x18) = 0x10;
        M2C_FIELD(tex, s16 *, 0x1A) = 0x10;
    } else {
        M2C_FIELD(tex, s16 *, 0x18) = 8;
        M2C_FIELD(tex, s16 *, 0x1A) = 2;
    }
    M2C_FIELD(tex, s32 *, 4) = arg0[0];
    M2C_FIELD(tex, s32 *, 0) = arg2;
    M2C_FIELD(tex, s16 *, 0x2C) = 1;
    M2C_FIELD(tex, s16 *, 0x14) = flPS2GetTextureBuffWidth(M2C_FIELD(tex, s16 *, 0x18));
    M2C_FIELD(tex, s16 *, 0x16) = flPS2GetTextureBuffWidth(M2C_FIELD(tex, s16 *, 0x1A));
    M2C_FIELD(tex, s16 *, 0x10) = flPS2GetPaletteVramBlock(tex);
    M2C_FIELD(tex, s32 *, 8) = flPS2GetTextureSize(tex);
    M2C_FIELD(tex, s32 *, 0x20) = 0;
    M2C_FIELD(tex, s32 *, 0x28) = 0;
    M2C_FIELD(tex, s32 *, 0x30) = 0;
    M2C_FIELD(tex, s32 *, 0x34) = 0;
    return 1;
}

struct FLPalTex {
    s32 unk_00;
    s32 unk_04;
    s32 size;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
    s16 w;
    s16 h;
    s32 fmt;
    s32 unk_20;
    s32 unk_24;
    s32 mem;
    s16 unk_2C;
    s16 unk_2E;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
};
extern u8 flPs2VIF1Control[];
s32 flPS2CreatePaletteHandle(s32 arg0, s32 arg1) {
    FLPalTex *tex;
    void *src;
    u32 buf;

    tex = (FLPalTex *)(flPalette + ((((u32) (arg0 & 0xFFFF0000) >> 0x10) - 1) << 6));
    switch (arg1) {
    case 1:
    case 4:
        break;
    default:
    case 5:
    case 2:
    case 3:
        flPS2GetVramFreeArea(&arg0, 1);
        src = flPS2GetSystemBuffAdrs(tex->mem);
        buf = flPS2GetSystemTmpBuff(flPS2VIF1CalcLoadImageSize(tex->size), 0x10);
        flPS2VIF1MakeLoadImage(buf, 1, src, tex->size, tex->unk_12, tex->w / 64, tex->fmt, 0, 0, tex->w, tex->h);
        flPS2DmaAddQueue((buf & 0x0FFFFFFF) | 0x10000000, flPs2VIF1Control);
        break;
    }
    return 1;
}

extern u8 flPalette[];
extern u8 anon_148[];
extern s32 flCTNum;
s32 flPS2GetPaletteHandle(void) {
    s32 var_v1;
    u8 *var_a0;

    var_a0 = flPalette;
    var_v1 = 0;
loop_1:
    if (M2C_FIELD(var_a0, s16 *, 0x2C) != 0) {
        var_v1 += 1;
        var_a0 += 0x40;
        if (var_v1 >= 0x100) {

        } else {
            goto loop_1;
        }
    }
    if (var_v1 == 0x100) {
        flLogOut((void *)anon_148);
        return 0;
    }
    flCTNum += 1;
    return (var_v1 + 1) << 0x10;
}

void flPS2DmaTerminate(void);
void flPS2DeleteVramList(void *);
void flPS2ReleaseSystemMemory(s32);
void plMemset(void *, s32, s32);
s32 flReleaseTextureHandle(u32 arg0);
s32 flReleaseTextureHandle(u32 arg0) {
    u8 *p;

    p = flTexture + ((arg0 - 1) << 6);
    if (arg0 == 0) {
        return 0;
    }
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(p);
    if (*(s32 *)(p + 0x28) != 0) {
        flPS2ReleaseSystemMemory(*(s32 *)(p + 0x28));
    }
    plMemset(p, 0, 0x40);
    flCTNum -= 1;
    return 1;
}

s32 flReleasePaletteHandle(u32 arg0);
s32 flReleasePaletteHandle(u32 arg0) {
    u8 *p;

    p = flPalette + ((arg0 - 1) << 6);
    if (arg0 == 0) {
        return 0;
    }
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(p);
    if (*(s32 *)(p + 0x28) != 0) {
        flPS2ReleaseSystemMemory(*(s32 *)(p + 0x28));
    }
    plMemset(p, 0, 0x40);
    flCTNum -= 1;
    return 1;
}

s32 flPS2LockTexture(s32 *arg0, void *arg1, s32 *arg2, s32 flag, s32 arg4);
s32 flLockTexture(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockTexture(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockTexture(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3) {
    u8 *p;

    p = flTexture + ((arg1 - 1) << 6);
    if (arg1 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) != 0) {
        return flPS2LockTexture(arg0, p, arg2, arg3, 0);
    }
    return 0;
}

s32 flLockPalette(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockPalette(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockPalette(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3) {
    u8 *p;

    p = flPalette + ((arg1 - 1) << 6);
    if (arg1 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) == 0) {
        return 0;
    }
    if (flPS2LockTexture(arg0, p, arg2, arg3, 1) == 0) {
        return 0;
    }
    if (*(s16 *)(p + 0x18) == 0x10 && *(s16 *)(p + 0x1A) == 0x10) {
        arg2[1] = 0x100;
        arg2[2] = 1;
    } else {
        arg2[1] = 0x10;
        arg2[2] = 1;
    }
    return 1;
}

void *mflTemporaryUse(s32);
void plMemcpy(void *, void *, s32);
s32 plConvertContext(FLContext *, FLContext *);
void flPS2StoreImage(void *buf, s32 size, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
s32 flPS2LockTexture(s32 *arg0, void *arg1, s32 *arg2, s32 flag, s32 arg4) {
    FLContext src;
    u8 *ptr;
    u8 *buf;
    FLContext *ctx;
    FLTexWork *tex;

    tex = arg1;
    ctx = (FLContext *)arg2;
    tex->unk_34 = flag;
    ctx->desc = tex->unk_04;
    ctx->w = tex->w;
    ctx->h = tex->h;
    switch (flag & 3) {
    case 0:
        if (tex->mem == 0) {
            buf = mflTemporaryUse(tex->size * 2);
            ptr = buf + tex->size;
            flPS2StoreImage(buf, tex->size, tex->unk_12, tex->w / 64, tex->fmt, 0, 0, tex->w, tex->h);
        } else {
            ptr = mflTemporaryUse(tex->size);
            buf = flPS2GetSystemBuffAdrs(tex->mem);
        }
        tex->unk_30 = (s32)ptr;
        ctx->ptr = ptr;
        src.desc = ctx->desc;
        src.w = ctx->w;
        src.h = ctx->h;
        src.ptr = buf;
        switch (tex->fmt) {
        case 0x14:
            ctx->bytes = 0;
            ctx->pitch = ctx->w / 2;
            plMemcpy(ptr, buf, tex->size);
            break;
        case 0x13:
            ctx->bytes = 1;
            ctx->pitch = ctx->w * ctx->bytes;
            plMemcpy(ptr, buf, tex->size);
            break;
        case 2:
            ctx->bytes = 2;
            ctx->r.len = 5;
            ctx->r.shift = 0xA;
            ctx->r.mask = 0x1F;
            ctx->g.len = 5;
            ctx->g.shift = 5;
            ctx->g.mask = 0x1F;
            ctx->b.len = 5;
            ctx->b.shift = 0;
            ctx->b.mask = 0x1F;
            ctx->a.len = 1;
            ctx->a.shift = 0xF;
            ctx->a.mask = 1;
            ctx->pitch = ctx->w * ctx->bytes;
            src.bytes = 2;
            src.r.len = 5;
            src.r.shift = 0xA;
            src.r.mask = 0x1F;
            src.g.len = 5;
            src.g.shift = 5;
            src.g.mask = 0x1F;
            src.b.len = 5;
            src.b.shift = 0;
            src.b.mask = 0x1F;
            src.a.len = 1;
            src.a.shift = 0xF;
            src.a.mask = 1;
            src.r.shift = 0;
            src.b.shift = 10;
            src.g.len = 5;
            src.g.mask = 0x1F;
            src.pitch = src.w * src.bytes;
            plConvertContext(ctx, &src);
            break;
        case 1:
            ctx->bytes = 3;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 0;
            ctx->a.shift = 0;
            ctx->a.mask = 0;
            ctx->pitch = ctx->w * ctx->bytes;
            src.bytes = 3;
            src.r.len = 8;
            src.r.shift = 0x10;
            src.r.mask = 0xFF;
            src.g.len = 8;
            src.g.shift = 8;
            src.g.mask = 0xFF;
            src.b.len = 8;
            src.b.shift = 0;
            src.b.mask = 0xFF;
            src.a.len = 0;
            src.a.shift = 0;
            src.a.mask = 0;
            src.r.shift = 0;
            src.b.shift = 16;
            src.pitch = src.w * src.bytes;
            plConvertContext(ctx, &src);
            break;
        case 0:
            ctx->bytes = 4;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 8;
            ctx->a.shift = 0x18;
            ctx->a.mask = 0xFF;
            ctx->pitch = ctx->w * ctx->bytes;
            src.bytes = 4;
            src.r.len = 8;
            src.r.shift = 0x10;
            src.r.mask = 0xFF;
            src.g.len = 8;
            src.g.shift = 8;
            src.g.mask = 0xFF;
            src.b.len = 8;
            src.b.shift = 0;
            src.b.mask = 0xFF;
            src.a.len = 8;
            src.a.shift = 0x18;
            src.a.mask = 0xFF;
            src.r.shift = 0;
            src.b.shift = 16;
            src.pitch = src.w * src.bytes;
            plConvertContext(ctx, &src);
            break;
        }
        break;
    case 1:
        ptr = mflTemporaryUse(tex->size);
        if (tex->mem == 0) {
            flPS2StoreImage(ptr, tex->size, tex->unk_12, tex->w / 64, tex->fmt, 0, 0, tex->w, tex->h);
        } else {
            plMemcpy(ptr, flPS2GetSystemBuffAdrs(tex->mem), tex->size);
        }
        tex->unk_30 = (s32)ptr;
        ctx->ptr = ptr;
        switch (tex->fmt) {
        case 0x14:
            ctx->bytes = 0;
            ctx->pitch = ctx->w / 2;
            break;
        case 0x13:
            ctx->bytes = 1;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 2:
            ctx->bytes = 2;
            ctx->r.len = 5;
            ctx->r.shift = 0xA;
            ctx->r.mask = 0x1F;
            ctx->g.len = 5;
            ctx->g.shift = 5;
            ctx->g.mask = 0x1F;
            ctx->b.len = 5;
            ctx->b.shift = 0;
            ctx->b.mask = 0x1F;
            ctx->a.len = 1;
            ctx->a.shift = 0xF;
            ctx->a.mask = 1;
            ctx->r.shift = 0;
            ctx->b.shift = 10;
            ctx->g.len = 5;
            ctx->g.mask = 0x1F;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 1:
            ctx->bytes = 3;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 0;
            ctx->a.shift = 0;
            ctx->a.mask = 0;
            ctx->r.shift = 0;
            ctx->b.shift = 16;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 0:
            ctx->bytes = 4;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 8;
            ctx->a.shift = 0x18;
            ctx->a.mask = 0xFF;
            ctx->r.shift = 0;
            ctx->b.shift = 16;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        }
        break;
    case 2:
        if (tex->mem == 0) {
            ptr = mflTemporaryUse(tex->size);
        } else {
            ptr = flPS2GetSystemBuffAdrs(tex->mem);
        }
        tex->unk_30 = (s32)ptr;
        ctx->ptr = ptr;
        switch (tex->fmt) {
        case 0x14:
            ctx->bytes = 0;
            ctx->pitch = ctx->w / 2;
            break;
        case 0x13:
            ctx->bytes = 1;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 2:
            ctx->bytes = 2;
            ctx->r.len = 5;
            ctx->r.shift = 0xA;
            ctx->r.mask = 0x1F;
            ctx->g.len = 5;
            ctx->g.shift = 5;
            ctx->g.mask = 0x1F;
            ctx->b.len = 5;
            ctx->b.shift = 0;
            ctx->b.mask = 0x1F;
            ctx->a.len = 1;
            ctx->a.shift = 0xF;
            ctx->a.mask = 1;
            ctx->r.shift = 0;
            ctx->b.shift = 10;
            ctx->g.len = 5;
            ctx->g.mask = 0x1F;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 1:
            ctx->bytes = 3;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 0;
            ctx->a.shift = 0;
            ctx->a.mask = 0;
            ctx->r.shift = 0;
            ctx->b.shift = 16;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 0:
            ctx->bytes = 4;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 8;
            ctx->a.shift = 0x18;
            ctx->a.mask = 0xFF;
            ctx->r.shift = 0;
            ctx->b.shift = 16;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        }
        break;
    case 3:
        if (tex->mem == 0) {
            ptr = mflTemporaryUse(tex->size);
        } else {
            ptr = flPS2GetSystemBuffAdrs(tex->mem);
        }
        tex->unk_30 = (s32)ptr;
        ctx->ptr = ptr;
        switch (tex->fmt) {
        case 0x14:
            ctx->bytes = 0;
            ctx->pitch = ctx->w / 2;
            break;
        case 0x13:
            ctx->bytes = 1;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 2:
            ctx->bytes = 2;
            ctx->r.len = 5;
            ctx->r.shift = 0xA;
            ctx->r.mask = 0x1F;
            ctx->g.len = 5;
            ctx->g.shift = 5;
            ctx->g.mask = 0x1F;
            ctx->b.len = 5;
            ctx->b.shift = 0;
            ctx->b.mask = 0x1F;
            ctx->a.len = 1;
            ctx->a.shift = 0xF;
            ctx->a.mask = 1;
            ctx->r.shift = 0;
            ctx->b.shift = 10;
            ctx->g.len = 5;
            ctx->g.mask = 0x1F;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 1:
            ctx->bytes = 3;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 0;
            ctx->a.shift = 0;
            ctx->a.mask = 0;
            ctx->r.shift = 0;
            ctx->b.shift = 16;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        case 0:
            ctx->bytes = 4;
            ctx->r.len = 8;
            ctx->r.shift = 0x10;
            ctx->r.mask = 0xFF;
            ctx->g.len = 8;
            ctx->g.shift = 8;
            ctx->g.mask = 0xFF;
            ctx->b.len = 8;
            ctx->b.shift = 0;
            ctx->b.mask = 0xFF;
            ctx->a.len = 8;
            ctx->a.shift = 0x18;
            ctx->a.mask = 0xFF;
            ctx->r.shift = 0;
            ctx->b.shift = 16;
            ctx->pitch = ctx->w * ctx->bytes;
            break;
        }
        break;
    }
    ctx->desc |= 2;
    return 1;
}

s32 flPS2UnlockTexture(void *arg0);
s32 flUnlockTexture(u32 arg0);
s32 flUnlockTexture(u32 arg0);
s32 flUnlockTexture(u32 arg0) {
    u8 *p;

    p = flTexture + ((arg0 - 1) << 6);
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) != 0) {
        return flPS2UnlockTexture(p);
    }
    return 0;
}

s32 flUnlockPalette(u32 arg0);
s32 flUnlockPalette(u32 arg0);
s32 flUnlockPalette(u32 arg0) {
    u8 *p;

    p = flPalette + ((arg0 - 1) << 6);
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) != 0) {
        return flPS2UnlockTexture(p);
    }
    return 0;
}

u32 flPS2VIF1CalcEndLoadImageSize(u32);
void flPS2VIF1MakeEndLoadImage(u32, s32);
s32 flPS2UnlockTexture(void *arg0) {
    FLContext src;
    FLContext dst;
    u32 dma;
    void *buf;
    FLTexWork *tex;
    void *sp;
    void *dp;

    tex = arg0;
    buf = 0;
    switch (tex->unk_34 & 3) {
    case 0:
        if (tex->mem != 0) {
            dp = flPS2GetSystemBuffAdrs(tex->mem);
            sp = (void *)tex->unk_30;
            buf = dp;
        } else {
            dp = mflTemporaryUse(tex->size);
            sp = (void *)tex->unk_30;
            buf = dp;
        }
        src.desc = tex->unk_04;
        src.w = tex->w;
        src.h = tex->h;
        src.ptr = sp;
        dst.desc = tex->unk_04;
        dst.w = tex->w;
        dst.h = tex->h;
        dst.ptr = dp;
        switch (tex->fmt) {
        case 0x14:
        case 0x13:
            plMemcpy(dp, sp, tex->size);
            break;
        case 2:
            src.bytes = 2;
            src.r.len = 5;
            src.r.shift = 10;
            src.r.mask = 0x1F;
            src.g.len = 5;
            src.g.shift = 5;
            src.g.mask = 0x1F;
            src.b.len = 5;
            src.b.shift = 0;
            src.b.mask = 0x1F;
            src.a.len = 1;
            src.a.shift = 15;
            src.a.mask = 1;
            src.pitch = src.w * src.bytes;
            dst.bytes = 2;
            dst.r.len = 5;
            dst.r.shift = 10;
            dst.r.mask = 0x1F;
            dst.g.len = 5;
            dst.g.shift = 5;
            dst.g.mask = 0x1F;
            dst.b.len = 5;
            dst.b.shift = 0;
            dst.b.mask = 0x1F;
            dst.a.len = 1;
            dst.a.shift = 15;
            dst.a.mask = 1;
            dst.r.shift = 0;
            dst.b.shift = 10;
            dst.g.len = 5;
            dst.g.mask = 0x1F;
            dst.pitch = dst.w * dst.bytes;
            plConvertContext(&dst, &src);
            break;
        case 1:
            src.bytes = 3;
            src.r.len = 8;
            src.r.shift = 16;
            src.r.mask = 0xFF;
            src.g.len = 8;
            src.g.shift = 8;
            src.g.mask = 0xFF;
            src.b.len = 8;
            src.b.shift = 0;
            src.b.mask = 0xFF;
            src.a.len = 0;
            src.a.shift = 0;
            src.a.mask = 0;
            src.pitch = src.w * src.bytes;
            dst.bytes = 3;
            dst.r.len = 8;
            dst.r.shift = 16;
            dst.r.mask = 0xFF;
            dst.g.len = 8;
            dst.g.shift = 8;
            dst.g.mask = 0xFF;
            dst.b.len = 8;
            dst.b.shift = 0;
            dst.b.mask = 0xFF;
            dst.a.len = 0;
            dst.a.shift = 0;
            dst.a.mask = 0;
            dst.r.shift = 0;
            dst.b.shift = 16;
            dst.pitch = dst.w * dst.bytes;
            plConvertContext(&dst, &src);
            break;
        case 0:
            src.bytes = 4;
            src.r.len = 8;
            src.r.shift = 16;
            src.r.mask = 0xFF;
            src.g.len = 8;
            src.g.shift = 8;
            src.g.mask = 0xFF;
            src.b.len = 8;
            src.b.shift = 0;
            src.b.mask = 0xFF;
            src.a.len = 8;
            src.a.shift = 24;
            src.a.mask = 0xFF;
            src.pitch = src.w * src.bytes;
            dst.bytes = 4;
            dst.r.len = 8;
            dst.r.shift = 16;
            dst.r.mask = 0xFF;
            dst.g.len = 8;
            dst.g.shift = 8;
            dst.g.mask = 0xFF;
            dst.b.len = 8;
            dst.b.shift = 0;
            dst.b.mask = 0xFF;
            dst.a.len = 8;
            dst.a.shift = 24;
            dst.a.mask = 0xFF;
            dst.r.shift = 0;
            dst.b.shift = 16;
            dst.pitch = dst.w * dst.bytes;
            plConvertContext(&dst, &src);
            break;
        }
        break;
    case 1:
        if (tex->mem != 0) {
            buf = flPS2GetSystemBuffAdrs(tex->mem);
            plMemcpy(buf, (void *)tex->unk_30, tex->size);
        } else {
            buf = (void *)tex->unk_30;
        }
        break;
    case 2:
        buf = (void *)tex->unk_30;
        break;
    case 3:
        buf = (void *)tex->unk_30;
        break;
    }
    tex->unk_04 &= ~2;
    if (buf != 0) {
        if (tex->unk_00 == 1 || tex->unk_00 == 4) {
            flPS2DeleteVramList(tex);
            return 1;
        }
        dma = flPS2GetSystemTmpBuff(flPS2VIF1CalcLoadImageSize(tex->size), 0x10);
        if (tex->unk_20 == 0) {
            flPS2VIF1MakeLoadImage(dma, 1, buf, tex->size, tex->unk_12, tex->w / 64, tex->fmt, 0, 0, tex->w, tex->h);
        } else {
            flPS2VIF1MakeLoadImage(dma, 1, buf, tex->size, tex->unk_12, tex->unk_24 / 64, 0, 0, 0, tex->unk_24, tex->unk_26);
        }
        flPS2DmaAddQueue((dma & 0x0FFFFFFF) | 0x10000000, flPs2VIF1Control);
        dma = flPS2GetSystemTmpBuff(flPS2VIF1CalcEndLoadImageSize(tex->size), 0x10);
        flPS2VIF1MakeEndLoadImage(dma, 1);
        flPS2DmaAddQueue(dma & 0x0FFFFFFF, flPs2VIF1Control);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flReloadTexture);

s32 flPS2GetTextureSize(void *tex) {
    s32 size;

    switch (M2C_FIELD(tex, s32 *, 0x1C)) {
    case 0:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A) * 4;
        break;
    case 1:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A) * 3;
        break;
    case 2:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A) * 2;
        break;
    case 0x13:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A);
        break;
    case 0x14:
        size = (M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A)) >> 1;
        break;
    }
    return size;
}

s32 flPS2GetTextureBuffWidth(s16 arg0) {
    s32 i;

    for (i = 1; i <= 10; i++) {
        if ((1 << i) >= arg0) {
            return i;
        }
    }
    return 1;
}

static s16 flPS2GetTextureVramBlock(void *tex) {
#pragma divbyzerocheck on
    s16 bw;
    s16 bh;

    switch (M2C_FIELD(tex, s32 *, 0x1C)) {
    case 0:
    case 1:
        bw = 0x40;
        bh = 0x20;
        break;
    case 2:
        bw = 0x40;
        bh = 0x40;
        break;
    case 0x13:
        bw = 0x80;
        bh = 0x40;
        break;
    case 0x14:
        bw = 0x80;
        bh = 0x80;
        break;
    }
    return (((M2C_FIELD(tex, s16 *, 0x18) + bw - 1) / bw) * ((M2C_FIELD(tex, s16 *, 0x1A) + bh - 1) / bh)) << 5;
}
#pragma divbyzerocheck off

static s16 flPS2GetPaletteVramBlock(void *tex) {
    s16 n;

    if (M2C_FIELD(tex, s16 *, 0x1A) == 1) {
        return 2;
    }
    switch (M2C_FIELD(tex, s32 *, 0x1C)) {
    case 0:
    case 1:
        n = 4;
        break;
    case 2:
        n = 4;
        break;
    }
    return n;
}

s32 flPS2ConvertContext(FLContext *src, FLContext *dst, s32 dir, s32 clut);
s32 flPS2ConvertContext(FLContext *src, FLContext *dst, s32 dir, s32 clut);
s32 flPS2Conv4_8_32(s32 w, s32 h, void *src, void *dst, s32 mode);
extern u8 anon_501[];
void flMemcpy(void *, s32 , u32 );
M2C_UNK flPS2ConvertTextureFromContext(s32 *arg0, FLPalTex *tex, M2C_UNK clut) {
    FLContext dst;
    void *buf;

    tex->mem = flPS2GetSystemMemoryHandle(tex->size, 2);
    dst.w = arg0[1];
    dst.h = arg0[2];
    dst.bytes = arg0[5];
    dst.desc = arg0[0];
    dst.pitch = dst.w * dst.bytes;
    switch (tex->fmt) {
    default:
        flLogOut((void *)anon_501);
        break;
    case 0x14:
        if (tex->unk_20 == 0) {
            dst.ptr = flPS2GetSystemBuffAdrs(tex->mem);
            flMemcpy(dst.ptr, arg0[4], tex->size);
        } else {
            buf = flPS2GetSystemBuffAdrs(tex->mem);
            dst.ptr = mflTemporaryUse(tex->size);
            flMemcpy(dst.ptr, arg0[4], tex->size);
            flPS2Conv4_8_32(tex->w, tex->h, dst.ptr, buf, 0);
        }
        break;
    case 0x13:
        if (tex->unk_20 == 0) {
            dst.ptr = flPS2GetSystemBuffAdrs(tex->mem);
            flMemcpy(dst.ptr, arg0[4], tex->size);
        } else {
            buf = flPS2GetSystemBuffAdrs(tex->mem);
            dst.ptr = mflTemporaryUse(tex->size);
            flMemcpy(dst.ptr, arg0[4], tex->size);
            flPS2Conv4_8_32(tex->w, tex->h, dst.ptr, buf, 1);
        }
        break;
    case 2:
        dst.ptr = flPS2GetSystemBuffAdrs(tex->mem);
        dst.r.len = 5;
        dst.r.shift = 10;
        dst.r.mask = 0x1F;
        dst.g.len = 5;
        dst.g.shift = 5;
        dst.g.mask = 0x1F;
        dst.b.len = 5;
        dst.b.shift = 0;
        dst.b.mask = 0x1F;
        dst.a.len = 1;
        dst.a.shift = 15;
        dst.a.mask = 1;
        dst.r.shift = 0;
        dst.b.shift = 10;
        dst.g.len = 5;
        dst.g.mask = 0x1F;
        flPS2ConvertContext((FLContext *)arg0, &dst, 0, clut);
        break;
    case 1:
        dst.ptr = flPS2GetSystemBuffAdrs(tex->mem);
        dst.r.len = 8;
        dst.r.shift = 16;
        dst.r.mask = 0xFF;
        dst.g.len = 8;
        dst.g.shift = 8;
        dst.g.mask = 0xFF;
        dst.b.len = 8;
        dst.b.shift = 0;
        dst.b.mask = 0xFF;
        dst.a.len = 0;
        dst.a.shift = 0;
        dst.a.mask = 0;
        dst.r.shift = 0;
        dst.b.shift = 16;
        flPS2ConvertContext((FLContext *)arg0, &dst, 0, clut);
        break;
    case 0:
        dst.ptr = flPS2GetSystemBuffAdrs(tex->mem);
        dst.r.len = 8;
        dst.r.shift = 16;
        dst.r.mask = 0xFF;
        dst.g.len = 8;
        dst.g.shift = 8;
        dst.g.mask = 0xFF;
        dst.b.len = 8;
        dst.b.shift = 0;
        dst.b.mask = 0xFF;
        dst.a.len = 8;
        dst.a.shift = 24;
        dst.a.mask = 0xFF;
        dst.r.shift = 0;
        dst.b.shift = 16;
        flPS2ConvertContext((FLContext *)arg0, &dst, 0, clut);
        break;
    }
    return 1;
}

extern u8 clut_tbl__505[0x20];
s32 flPS2ConvertContext(FLContext *src, FLContext *dst, s32 dir, s32 clut) {
    u32 col;
    s32 x;
    s32 y;
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    s32 n;
    s8 *sp;
    s8 *dp;
    s8 *q;
    s8 *p;

    sp = src->ptr;
    dp = dst->ptr;
    n = 0;
    for (y = 0; y < dst->h; y++) {
        for (x = 0; x < dst->w; x++) {
            if (clut == 1 && dir == 1) {
                q = sp + src->bytes * ((n & 0xE0) + clut_tbl__505[n & 0x1F]);
            } else {
                q = sp + src->pitch * y + src->bytes * x;
            }
            switch (src->bytes) {
            case 2:
                col = *(u16 *)q;
                break;
            case 3:
                col = q[2] | ((q[2] << 16) | (q[1] << 8));
                break;
            case 4:
                col = *(u32 *)q;
                break;
            }
            r = (src->r.mask & (col >> src->r.shift)) << (8 - src->r.len);
            g = (src->g.mask & (col >> src->g.shift)) << (8 - src->g.len);
            b = (src->b.mask & (col >> src->b.shift)) << (8 - src->b.len);
            a = (src->a.mask & (col >> src->a.shift)) << (8 - src->a.len);
            if (clut == 1 && dir == 0) {
                p = dp + dst->bytes * ((n & 0xE0) + clut_tbl__505[n & 0x1F]);
            } else {
                p = dp + dst->pitch * y + dst->bytes * x;
            }
            if (dir == 0) {
                if (a == 0xFF) {
                    a = 0x80;
                } else {
                    a >>= 1;
                }
            } else {
                if (a == 0x80) {
                    a = 0xFF;
                } else {
                    a <<= 1;
                }
            }
            col = ((dst->r.mask & (r >> (8 - dst->r.len))) << dst->r.shift) | ((dst->g.mask & (g >> (8 - dst->g.len))) << dst->g.shift) | ((dst->b.mask & (b >> (8 - dst->b.len))) << dst->b.shift) | ((dst->a.mask & (a >> (8 - dst->a.len))) << dst->a.shift);
            switch (src->bytes) {
            case 2:
                *(u16 *)p = col;
                break;
            case 3:
                p[0] = b;
                p[1] = g;
                p[2] = r;
                break;
            case 4:
                *(u32 *)p = col;
                break;
            }
            n++;
        }
    }
    return 1;
}

void Conv4to32(s32 w, s32 h, void *src, void *dst);
void Conv8to32(s32 w, s32 h, void *src, void *dst);
s32 flPS2Conv4_8_32(s32 w, s32 h, void *src, void *dst, s32 mode) {
    switch (mode) {
    case 0:
        Conv4to32(w, h, src, dst);
        return 0;
    case 1:
        Conv8to32(w, h, src, dst);
        return 0;
    }
    return -1;
}

void PageConv4to32(u8 *src, u8 *dst, s32 bw);
void PageConv4to32(u8 *src, u8 *dst, s32 bw);
void Conv4to32(s32 w, s32 h, void *src, void *dst) {
    u8 page[0x2000];
    s32 i;
    s32 j;
    s32 k;
    u8 *s;
    u8 *d;
    s32 pw;
    s32 ph;

    pw = (w - 1) / 128 + 1;
    ph = (h - 1) / 128 + 1;
    for (i = 0; i < ph; i++) {
        for (j = 0; j < pw; j++) {
            d = page;
            s = (u8 *)src + pw * (i * 0x2000) + j * 0x40;
            for (k = 0; k < 0x80; k++) {
                memcpy(d, s, 0x40);
                s += pw * 0x40;
                d += 0x40;
            }
            PageConv4to32(page, (u8 *)dst + pw * (i * 0x2000) + j * 0x100, pw);
        }
    }
}

void BlockConv4to32(u8 *src, u8 *dst, s32 bw);
void BlockConv4to32(u8 *src, u8 *dst, s32 bw);
extern s32 block_table4[];
extern s32 idx32_h[];
extern s32 idx32_v[];
void PageConv4to32(u8 *src, u8 *dst, s32 bw) {
    s32 i;
    s32 j;
    s32 *tbl;
    s32 n;
    s32 y;

    tbl = block_table4;
    for (i = 0; i < 8; i++) {
        y = i * 16;
        for (j = 0; j < 4; j++) {
            n = *tbl++;
            BlockConv4to32(src + (y << 6) + (j << 4), dst + bw * (idx32_v[n] << 11) + (idx32_h[n] << 5), bw);
        }
    }
}

extern s32 *clm_tbl4_ptr[4];
void BlockConv4to32(u8 *src, u8 *dst, s32 bw) {
    s32 j;
    s32 k;
    s32 i;
    s32 **ptr;
    s32 *tbl;
    s32 n;
    u8 lo;
    u8 hi;

    ptr = clm_tbl4_ptr;
    for (i = 0; i < 4; i++) {
        tbl = *ptr++;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 0x20; k++) {
                n = *tbl++;
                if ((n & 1) == 0) {
                    lo = src[n / 2] & 0xF;
                } else {
                    lo = (src[n / 2] & 0xF0) >> 4;
                }
                n = *tbl++;
                if ((n & 1) == 0) {
                    hi = (src[n / 2] & 0xF) << 4;
                } else {
                    hi = src[n / 2] & 0xF0;
                }
                *dst++ = lo | hi;
            }
            dst += (bw << 8) - 0x20;
        }
        src += 0x100;
    }
}

void PageConv8to32(u8 *src, u8 *dst, s32 bw);
void PageConv8to32(u8 *src, u8 *dst, s32 bw);
void Conv8to32(s32 w, s32 h, void *src, void *dst) {
    u8 page[0x2000];
    s32 i;
    s32 j;
    s32 k;
    u8 *s;
    u8 *d;
    s32 pw;
    s32 ph;

    pw = (w - 1) / 128 + 1;
    ph = (h - 1) / 64 + 1;
    for (i = 0; i < ph; i++) {
        for (j = 0; j < pw; j++) {
            d = page;
            s = (u8 *)src + pw * (i * 0x2000) + j * 0x80;
            for (k = 0; k < 0x40; k++) {
                memcpy(d, s, 0x80);
                s += pw * 0x80;
                d += 0x80;
            }
            PageConv8to32(page, (u8 *)dst + pw * (i * 0x2000) + j * 0x100, pw);
        }
    }
}

void BlockConv8to32(u8 *src, u8 *dst, s32 bw);
void BlockConv8to32(u8 *src, u8 *dst, s32 bw);
extern s32 block_table8[];void BlockConv8to32(u8 *src, u8 *dst, s32 bw);
void PageConv8to32(u8 *src, u8 *dst, s32 bw) {
    s32 i;
    s32 j;
    s32 *tbl;
    s32 n;
    s32 y;

    tbl = block_table8;
    for (i = 0; i < 4; i++) {
        y = i * 16;
        for (j = 0; j < 8; j++) {
            n = *tbl++;
            BlockConv8to32(src + (y << 7) + (j << 4), dst + bw * (idx32_v[n] << 11) + (idx32_h[n] << 5), bw);
        }
    }
}

extern s32 *clm_tbl8_ptr[4];
void BlockConv8to32(u8 *src, u8 *dst, s32 bw) {
    s32 j;
    s32 k;
    s32 i;
    s32 **ptr;
    s32 *tbl;

    ptr = clm_tbl8_ptr;
    for (i = 0; i < 4; i++) {
        tbl = *ptr++;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 0x20; k++) {
                *dst++ = src[*tbl++];
            }
            dst += (bw << 8) - 0x20;
        }
        src += 0x200;
    }
}
