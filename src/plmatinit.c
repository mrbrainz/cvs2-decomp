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

typedef f32 PLMATROW[4];
void plmatMul(PLMATROW *out, PLMATROW *a, PLMATROW *b);
void plmatMul(PLMATROW *out, PLMATROW *a, PLMATROW *b);
void plmatMul(PLMATROW *out, PLMATROW *a, PLMATROW *b) {
    out[0][0] = a[0][1] * b[1][0] + a[0][0] * b[0][0] + a[0][2] * b[2][0] + a[0][3] * b[3][0];
    out[0][1] = a[0][0] * b[0][1] + a[0][1] * b[1][1] + a[0][2] * b[2][1] + a[0][3] * b[3][1];
    out[0][2] = a[0][0] * b[0][2] + a[0][1] * b[1][2] + a[0][2] * b[2][2] + a[0][3] * b[3][2];
    out[0][3] = a[0][0] * b[0][3] + a[0][1] * b[1][3] + a[0][2] * b[2][3] + a[0][3] * b[3][3];
    out[1][0] = a[1][0] * b[0][0] + a[1][1] * b[1][0] + a[1][2] * b[2][0] + a[1][3] * b[3][0];
    out[1][1] = a[1][0] * b[0][1] + a[1][1] * b[1][1] + a[1][2] * b[2][1] + a[1][3] * b[3][1];
    out[1][2] = a[1][0] * b[0][2] + a[1][1] * b[1][2] + a[1][2] * b[2][2] + a[1][3] * b[3][2];
    out[1][3] = a[1][0] * b[0][3] + a[1][1] * b[1][3] + a[1][2] * b[2][3] + a[1][3] * b[3][3];
    out[2][0] = a[2][0] * b[0][0] + a[2][1] * b[1][0] + a[2][2] * b[2][0] + a[2][3] * b[3][0];
    out[2][1] = a[2][0] * b[0][1] + a[2][1] * b[1][1] + a[2][2] * b[2][1] + a[2][3] * b[3][1];
    out[2][2] = a[2][0] * b[0][2] + a[2][1] * b[1][2] + a[2][2] * b[2][2] + a[2][3] * b[3][2];
    out[2][3] = a[2][0] * b[0][3] + a[2][1] * b[1][3] + a[2][2] * b[2][3] + a[2][3] * b[3][3];
    out[3][0] = a[3][0] * b[0][0] + a[3][1] * b[1][0] + a[3][2] * b[2][0] + a[3][3] * b[3][0];
    out[3][1] = a[3][0] * b[0][1] + a[3][1] * b[1][1] + a[3][2] * b[2][1] + a[3][3] * b[3][1];
    out[3][2] = a[3][0] * b[0][2] + a[3][1] * b[1][2] + a[3][2] * b[2][2] + a[3][3] * b[3][2];
    out[3][3] = a[3][0] * b[0][3] + a[3][1] * b[1][3] + a[3][2] * b[2][3] + a[3][3] * b[3][3];
}

typedef f32 PLMATROW[4];
double sqrt(double);
void plmatInvert(PLMATROW *out, PLMATROW *in);
void plmatInvert(PLMATROW *out, PLMATROW *in);
void plmatInvert(PLMATROW *out, PLMATROW *in) {
    f32 mat[4][4];
    f32 sx;
    f32 sy;
    f32 sz;
    f32 x;
    f32 y;
    f32 z;

    x = in[0][0];
    y = in[0][1];
    z = in[0][2];
    sx = sqrt(x * x + y * y + z * z);
    x = in[1][0];
    y = in[1][1];
    z = in[1][2];
    sy = sqrt(x * x + y * y + z * z);
    x = in[2][0];
    y = in[2][1];
    z = in[2][2];
    sz = sqrt(x * x + y * y + z * z);
    plmatInit((u8 *)mat);
    mat[0][0] = in[0][0] / sx;
    mat[0][1] = in[1][0] / sy;
    mat[0][2] = in[2][0] / sz;
    mat[1][0] = in[0][1] / sx;
    mat[1][1] = in[1][1] / sy;
    mat[1][2] = in[2][1] / sz;
    mat[2][0] = in[0][2] / sx;
    mat[2][1] = in[1][2] / sy;
    mat[2][2] = in[2][2] / sz;
    x = -in[3][0];
    y = -in[3][1];
    z = -in[3][2];
    mat[3][0] = mat[0][0] * x + mat[1][0] * y + mat[2][0] * z;
    mat[3][1] = mat[0][1] * x + mat[1][1] * y + mat[2][1] * z;
    mat[3][2] = mat[0][2] * x + mat[1][2] * y + mat[2][2] * z;
    out[0][0] = mat[0][0] / sx;
    out[0][1] = mat[0][1] / sy;
    out[0][2] = mat[0][2] / sz;
    out[0][3] = mat[0][3];
    out[1][0] = mat[1][0] / sx;
    out[1][1] = mat[1][1] / sy;
    out[1][2] = mat[1][2] / sz;
    out[1][3] = mat[1][3];
    out[2][0] = mat[2][0] / sx;
    out[2][1] = mat[2][1] / sy;
    out[2][2] = mat[2][2] / sz;
    out[2][3] = mat[2][3];
    out[3][0] = mat[3][0] / sx;
    out[3][1] = mat[3][1] / sy;
    out[3][2] = mat[3][2] / sz;
    out[3][3] = mat[3][3];
}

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

typedef struct {
    /* 0x00 */ s32 magic;
    /* 0x04 */ f32 version;
    /* 0x08 */ char comment[0x50];
    /* 0x58 */ s32 id;
    /* 0x5C */ u16 width;
    /* 0x5E */ u16 height;
    /* 0x60 */ f32 ratio;
    /* 0x64 */ u16 fields;
    /* 0x66 */ u16 pad;
} PL_PIC_HEADER;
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
} PL_PIC_CTX;
s32 plPICSetContextFromImage(PL_PIC_CTX *ctx, u8 *p);
s32 plPICSetContextFromImage(PL_PIC_CTX *ctx, u8 *p);
s32 plPICSetContextFromImage(PL_PIC_CTX *ctx, u8 *p) {
    PL_PIC_HEADER pic;
    s32 type;
    u8 *q;

    pic.magic = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
    pic.id = (p[88] << 24) | (p[89] << 16) | (p[90] << 8) | p[91];
    pic.width = (p[92] << 8) | p[93];
    pic.height = (p[94] << 8) | p[95];
    pic.fields = (p[100] << 8) | p[101];
    *(s32 *)&pic.version = (p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7];
    *(s32 *)&pic.ratio = (p[96] << 24) | (p[97] << 16) | (p[98] << 8) | p[99];
    if (pic.magic != 0x5380F634) {
        return 0;
    }
    if (pic.id != 0x50494354) {
        return 0;
    }
    if (pic.ratio != 1.0f) {
        return 0;
    }
    if (pic.fields != 3) {
        return 0;
    }
    q = p + 0x68;
    type = (q[0] << 24) | (q[1] << 16) | (q[2] << 8) | q[3];
    if (type != 0x802E0) {
        if (type != 0x10802E0) {
            return 0;
        }
        q += 4;
        if (((q[0] << 24) | (q[1] << 16) | (q[2] << 8) | q[3]) != 0x80210) {
            return 0;
        }
    }
    ctx->bytes = (type == 0x802E0) ? 3 : 4;
    ctx->width = pic.width;
    ctx->height = pic.height;
    ctx->pitch = ctx->bytes * ctx->width;
    ctx->desc = 0;
    ctx->rShift = 0x10;
    ctx->rBits = 8;
    ctx->rMask = 0xFF;
    ctx->gShift = 8;
    ctx->gBits = 8;
    ctx->gMask = 0xFF;
    ctx->bShift = 0;
    ctx->bBits = 8;
    ctx->bMask = 0xFF;
    if (type == 0x802E0) {
        ctx->aShift = 0;
        ctx->aBits = 0;
        ctx->aMask = 0;
    } else {
        ctx->aShift = 0x18;
        ctx->aBits = 8;
        ctx->aMask = 0xFF;
    }
    return 1;
}

s32 plPICGetPixelAddressFromImage(u8 *p);
s32 plPICGetPixelAddressFromImage(u8 *p);
s32 plPICGetPixelAddressFromImage(u8 *p) {
    PL_PIC_HEADER pic;
    s32 type;
    u8 *q;

    pic.magic = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
    pic.id = (p[88] << 24) | (p[89] << 16) | (p[90] << 8) | p[91];
    pic.width = (p[92] << 8) | p[93];
    pic.height = (p[94] << 8) | p[95];
    pic.fields = (p[100] << 8) | p[101];
    *(s32 *)&pic.version = (p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7];
    *(s32 *)&pic.ratio = (p[96] << 24) | (p[97] << 16) | (p[98] << 8) | p[99];
    if (pic.magic != 0x5380F634) {
        return 0;
    }
    if (pic.id != 0x50494354) {
        return 0;
    }
    if (pic.ratio != 1.0f) {
        return 0;
    }
    if (pic.fields != 3) {
        return 0;
    }
    q = p + 0x68;
    type = (q[0] << 24) | (q[1] << 16) | (q[2] << 8) | q[3];
    q += 4;
    if (type != 0x802E0) {
        if (type != 0x10802E0) {
            return 0;
        }
        type = (q[0] << 24) | (q[1] << 16) | (q[2] << 8) | q[3];
        q += 4;
        if (type != 0x80210) {
            return 0;
        }
    }
    return (s32)q;
}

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
