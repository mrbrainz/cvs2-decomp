#include "common.h"
#include "plw.h"
#include "m2c.h"

void plmatInit(u8 *arg0);
void plmatInit(u8 *arg0) {
    plMemset(arg0, 0, 0x40);
    M2C_FIELD(arg0, s32 *, 0) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x14) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0x3F800000;
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} PLVEC;
void plvecRotX(PLVEC *vec, f32 rad);
void plmatRotX33(f32 *mat, f32 rad);
void plmatRotX33(f32 *mat, f32 rad) {
    PLVEC v;

    v.x = mat[0];
    v.y = mat[1];
    v.z = mat[2];
    plvecRotX(&v, rad);
    mat[0] = v.x;
    mat[1] = v.y;
    mat[2] = v.z;
    v.x = mat[4];
    v.y = mat[5];
    v.z = mat[6];
    plvecRotX(&v, rad);
    mat[4] = v.x;
    mat[5] = v.y;
    mat[6] = v.z;
    v.x = mat[8];
    v.y = mat[9];
    v.z = mat[10];
    plvecRotX(&v, rad);
    mat[8] = v.x;
    mat[9] = v.y;
    mat[10] = v.z;
}

void plvecRotY(PLVEC *vec, f32 rad);
void plmatRotY33(f32 *mat, f32 rad);
void plmatRotY33(f32 *mat, f32 rad) {
    PLVEC v;

    v.x = mat[0];
    v.y = mat[1];
    v.z = mat[2];
    plvecRotY(&v, rad);
    mat[0] = v.x;
    mat[1] = v.y;
    mat[2] = v.z;
    v.x = mat[4];
    v.y = mat[5];
    v.z = mat[6];
    plvecRotY(&v, rad);
    mat[4] = v.x;
    mat[5] = v.y;
    mat[6] = v.z;
    v.x = mat[8];
    v.y = mat[9];
    v.z = mat[10];
    plvecRotY(&v, rad);
    mat[8] = v.x;
    mat[9] = v.y;
    mat[10] = v.z;
}

void plvecRotZ(PLVEC *vec, f32 rad);
void plmatRotZ33(f32 *mat, f32 rad);
void plmatRotZ33(f32 *mat, f32 rad) {
    PLVEC v;

    v.x = mat[0];
    v.y = mat[1];
    v.z = mat[2];
    plvecRotZ(&v, rad);
    mat[0] = v.x;
    mat[1] = v.y;
    mat[2] = v.z;
    v.x = mat[4];
    v.y = mat[5];
    v.z = mat[6];
    plvecRotZ(&v, rad);
    mat[4] = v.x;
    mat[5] = v.y;
    mat[6] = v.z;
    v.x = mat[8];
    v.y = mat[9];
    v.z = mat[10];
    plvecRotZ(&v, rad);
    mat[8] = v.x;
    mat[9] = v.y;
    mat[10] = v.z;
}

void plmatRotX33(f32 *mat, f32 rad);
void plmatRotY33(f32 *mat, f32 rad);
void plmatRotZ33(f32 *mat, f32 rad);
void plmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz);
void plmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz) {
    plmatRotX33(mat, rx);
    plmatRotY33(mat, ry);
    plmatRotZ33(mat, rz);
}

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatMul);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatInvert);

double cos(double);
double sin(double);
void plvecRotX(PLVEC *vec, f32 rad) {
    PLVEC v;

    v = *vec;
    vec->y = v.y * cos(rad) - v.z * sin(rad);
    vec->z = v.y * sin(rad) + v.z * cos(rad);
}

void plvecRotY(PLVEC *vec, f32 rad) {
    PLVEC v;

    v = *vec;
    vec->x = v.x * cos(rad) + v.z * sin(rad);
    vec->z = v.x * -sin(rad) + v.z * cos(rad);
}

void plvecRotZ(PLVEC *vec, f32 rad) {
    PLVEC v;

    v = *vec;
    vec->x = v.x * cos(rad) - v.y * sin(rad);
    vec->y = v.x * sin(rad) + v.y * cos(rad);
}

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICSetContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICGetPixelAddressFromImage);

typedef struct {
    s32 total_size;
    s32 clut_size;
    s32 image_size;
    u16 header_size;
    u16 clut_colors;
    u8 pict_format;
    u8 mip_map_textures;
    u8 clut_type;
    u8 image_type;
    u16 image_width;
    u16 image_height;
} TIM2_PICTUREHEADER;
s32 CheckTIM2FileHeader(s32 arg0);
static TIM2_PICTUREHEADER *GetTim2PictureHead(s32 arg0, s32 arg1);
typedef struct {
    s32 desc;
    s32 width;
    s32 height;
    s32 pitch;
    s32 unk10;
    s32 bytes;
    s32 rBits;
    s32 rShift;
    s32 rMask;
    s32 gBits;
    s32 gShift;
    s32 gMask;
    s32 bBits;
    s32 bShift;
    s32 bMask;
    s32 aBits;
    s32 aShift;
    s32 aMask;
} PL_TIM2_CTX;
s32 plTIM2SetContextFromImage(PL_TIM2_CTX *ctx, s32 arg1);
s32 plTIM2SetContextFromImage(PL_TIM2_CTX *ctx, s32 arg1) {
    TIM2_PICTUREHEADER *pic;

    if (CheckTIM2FileHeader(arg1) == 0) {
        return 0;
    }
    pic = GetTim2PictureHead(arg1, 0);
    ctx->desc = 0;
    ctx->width = pic->image_width;
    ctx->height = pic->image_height;
    switch (pic->image_type) {
    case 4:
        ctx->desc |= 4;
        ctx->bytes = 0;
        ctx->pitch = ctx->width >> 1;
        ctx->rShift = 0;
        ctx->rBits = 0;
        ctx->rMask = 0;
        ctx->gShift = 0;
        ctx->gBits = 0;
        ctx->gMask = 0;
        ctx->bShift = 0;
        ctx->bBits = 0;
        ctx->bMask = 0;
        ctx->aShift = 0;
        ctx->aBits = 0;
        ctx->aMask = 0;
        break;
    case 5:
        ctx->desc |= 4;
        ctx->bytes = 1;
        ctx->pitch = ctx->bytes * ctx->width;
        ctx->rShift = 0;
        ctx->rBits = 0;
        ctx->rMask = 0;
        ctx->gShift = 0;
        ctx->gBits = 0;
        ctx->gMask = 0;
        ctx->bShift = 0;
        ctx->bBits = 0;
        ctx->bMask = 0;
        ctx->aShift = 0;
        ctx->aBits = 0;
        ctx->aMask = 0;
        break;
    case 1:
        ctx->bytes = 2;
        ctx->pitch = ctx->bytes * ctx->width;
        ctx->rBits = 5;
        ctx->rShift = 0xA;
        ctx->rMask = 0x1F;
        ctx->gBits = 5;
        ctx->gShift = 5;
        ctx->gMask = 0x1F;
        ctx->bBits = 5;
        ctx->bShift = 0;
        ctx->bMask = 0x1F;
        ctx->aBits = 1;
        ctx->aShift = 0xF;
        ctx->aMask = 1;
        ctx->rShift = 0;
        ctx->bShift = 0xA;
        break;
    case 2:
        ctx->bytes = 3;
        ctx->pitch = ctx->bytes * ctx->width;
        ctx->rBits = 8;
        ctx->rShift = 0x10;
        ctx->rMask = 0xFF;
        ctx->gBits = 8;
        ctx->gShift = 8;
        ctx->gMask = 0xFF;
        ctx->bBits = 8;
        ctx->bShift = 0;
        ctx->bMask = 0xFF;
        ctx->aBits = 0;
        ctx->aShift = 0;
        ctx->aMask = 0;
        ctx->rShift = 0;
        ctx->bShift = 0x10;
        break;
    case 3:
        ctx->bytes = 4;
        ctx->pitch = ctx->bytes * ctx->width;
        ctx->rBits = 8;
        ctx->rShift = 0x10;
        ctx->rMask = 0xFF;
        ctx->gBits = 8;
        ctx->gShift = 8;
        ctx->gMask = 0xFF;
        ctx->bBits = 8;
        ctx->bShift = 0;
        ctx->bMask = 0xFF;
        ctx->aBits = 8;
        ctx->aShift = 0x18;
        ctx->aMask = 0xFF;
        ctx->rShift = 0;
        ctx->bShift = 0x10;
        break;
    }
    return 1;
}

s32 plTIM2SetPaletteContextFromImage(PL_TIM2_CTX *ctx, s32 arg1);
s32 plTIM2SetPaletteContextFromImage(PL_TIM2_CTX *ctx, s32 arg1) {
    TIM2_PICTUREHEADER *pic;

    if (CheckTIM2FileHeader(arg1) == 0) {
        return 0;
    }
    pic = GetTim2PictureHead(arg1, 0);
    ctx->desc = 0;
    switch (pic->clut_type) {
    case 1:
        ctx->bytes = 2;
        ctx->rBits = 5;
        ctx->rShift = 0xA;
        ctx->rMask = 0x1F;
        ctx->gBits = 5;
        ctx->gShift = 5;
        ctx->gMask = 0x1F;
        ctx->bBits = 5;
        ctx->bShift = 0;
        ctx->bMask = 0x1F;
        ctx->aBits = 1;
        ctx->aShift = 0xF;
        ctx->aMask = 1;
        ctx->rShift = 0;
        ctx->bShift = 0xA;
        break;
    case 2:
        ctx->bytes = 3;
        ctx->rBits = 8;
        ctx->rShift = 0x10;
        ctx->rMask = 0xFF;
        ctx->gBits = 8;
        ctx->gShift = 8;
        ctx->gMask = 0xFF;
        ctx->bBits = 8;
        ctx->bShift = 0;
        ctx->bMask = 0xFF;
        ctx->aBits = 0;
        ctx->aShift = 0;
        ctx->aMask = 0;
        ctx->rShift = 0;
        ctx->bShift = 0x10;
        break;
    case 3:
        ctx->bytes = 4;
        ctx->rBits = 8;
        ctx->rShift = 0x10;
        ctx->rMask = 0xFF;
        ctx->gBits = 8;
        ctx->gShift = 8;
        ctx->gMask = 0xFF;
        ctx->bBits = 8;
        ctx->bShift = 0;
        ctx->bMask = 0xFF;
        ctx->aBits = 8;
        ctx->aShift = 0x18;
        ctx->aMask = 0xFF;
        ctx->rShift = 0;
        ctx->bShift = 0x10;
        break;
    default:
        return 0;
    }
    switch (pic->image_type) {
    case 4:
        if (pic->clut_colors != 0x10) {
            return 0;
        }
        ctx->width = 0x10;
        ctx->height = 1;
        break;
    case 5:
        if (pic->clut_colors != 0x100) {
            return 0;
        }
        ctx->width = 0x100;
        ctx->height = 1;
        break;
    default:
        return 0;
    }
    ctx->pitch = ctx->bytes * ctx->width;
    return 1;
}

s32 GetTim2PictureData(s32 arg0, s32 arg1, s32 arg2);
s32 plTIM2GetPixelAddressFromImage(s32 arg0);
s32 plTIM2GetPixelAddressFromImage(s32 arg0) {
    if (CheckTIM2FileHeader(arg0) == 0) {
        return 0;
    }
    return GetTim2PictureData(arg0, 0, 0);
}

s32 GetTim2ClutData(s32 arg0, s32 arg1);
s32 plTIM2GetPaletteAddressFromImage(s32 arg0);
s32 plTIM2GetPaletteAddressFromImage(s32 arg0) {
    if (CheckTIM2FileHeader(arg0) == 0) {
        return 0;
    }
    return GetTim2ClutData(arg0, 0);
}

s32 CheckTIM2FileHeader(s32 arg0) {
    u8 *head;
    u8 format;

    head = (u8 *)arg0;
    if (head[0] != 'T' || head[1] != 'I' || head[2] != 'M' || head[3] != '2') {
        if (head[0] == 'C' && head[1] == 'L' && head[2] == 'T' && head[3] == '2') {
            return 0;
        }
        return 0;
    }
    format = head[5];
    if (head[4] != 3 && (head[4] != 4 || (format != 0 && format != 1))) {
        return 0;
    }
    if (*(u16 *)(head + 6) != 1) {
        return 0;
    }
    return 1;
}

static u32 InputTim2AlignRegulation(u8 *arg0, u32 arg1);
static u32 InputTim2AlignRegulation(u8 *arg0, u32 arg1) {
#pragma divbyzerocheck on
    u32 n;

    n = arg0[5] == 0 ? 0x10 : 0x80;
    if (arg1 % n != 0) {
        arg1 = arg1 + (n - (arg1 - (arg1 / n) * n) % n);
    }
    return arg1;
}
#pragma divbyzerocheck off

static TIM2_PICTUREHEADER *GetTim2PictureHead(s32 arg0, s32 arg1) {
    s32 i;
    u8 *head;
    TIM2_PICTUREHEADER *pic;

    head = (u8 *)arg0;
    arg0 += InputTim2AlignRegulation(head, 0x10);
    pic = (TIM2_PICTUREHEADER *)arg0;
    for (i = 0; i < arg1; i++) {
        if (i >= *(u16 *)(head + 6)) {
            break;
        }
        arg0 += InputTim2AlignRegulation(head, 0x30);
        arg0 += pic->total_size;
        pic = (TIM2_PICTUREHEADER *)arg0;
    }
    return pic;
}

typedef struct {
    u32 miptbp1[2];
    u32 miptbp2[2];
    s32 image_size[1];
} TIM2_MIPMAPHEADER;
s32 GetTim2PictureData(s32 arg0, s32 arg1, s32 arg2) {
    s32 *mip[7];
    s32 p;
    s32 size;
    TIM2_PICTUREHEADER *pic;
    s32 n;
    s32 i;
    s32 offset;

    p = (s32)GetTim2PictureHead(arg0, 0);
    pic = (TIM2_PICTUREHEADER *)p;
    size = InputTim2AlignRegulation((u8 *)arg0, 0x30);
    p += size;
    if (pic->mip_map_textures > 1) {
        for (i = 0; i < pic->mip_map_textures; i++) {
            mip[i] = (s32 *)(p + i * sizeof(u32) + 0x10);
        }
        n = InputTim2AlignRegulation((u8 *)arg0, pic->mip_map_textures < 5 ? 0x20 : 0x30);
        p += n;
        size += n;
    }
    if (size < pic->header_size) {
        p += InputTim2AlignRegulation((u8 *)arg0, 0x10);
    }
    if (pic->mip_map_textures > 1) {
        offset = 0;
        for (i = 0; i < arg2; i++) {
            offset += *mip[i];
        }
        p += offset;
    }
    return p;
}

s32 GetTim2ClutData(s32 arg0, s32 arg1) {
    s32 *mip[7];
    s32 size;
    s32 p;
    TIM2_PICTUREHEADER *pic;
    s32 n;
    s32 i;

    p = (s32)GetTim2PictureHead(arg0, 0);
    pic = (TIM2_PICTUREHEADER *)p;
    size = InputTim2AlignRegulation((u8 *)arg0, 0x30);
    p += size;
    if (pic->mip_map_textures > 1) {
        for (i = 0; i < pic->mip_map_textures; i++) {
            mip[i] = &((TIM2_MIPMAPHEADER *)p)->image_size[i];
        }
        n = InputTim2AlignRegulation((u8 *)arg0, pic->mip_map_textures < 5 ? 0x20 : 0x30);
        p += n;
        size += n;
    }
    if (size < pic->header_size) {
        p += InputTim2AlignRegulation((u8 *)arg0, 0x10);
    }
    if (pic->clut_size != 0) {
        return p + pic->image_size;
    }
    return 0;
}
