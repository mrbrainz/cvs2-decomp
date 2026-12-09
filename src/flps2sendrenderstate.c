#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct {
    s32 unk_000[224];
    s32 unk_380;
    s32 unk_384[20];
    s32 unk_3D4;
    s32 unk_3D8[6];
    u64 unk_3F0[2];
    s32 unk_400[2][4];
} FLPS2STATE_RS;
extern FLPS2STATE_RS flPs2State;
s32 flBeginRender(void);
s32 flBeginRender(void) {
    flPs2State.unk_3D4 = 1;
    return 1;
}

extern FLPS2STATE_RS flPs2State;
s32 flEndRender(void);
s32 flEndRender(void) {
    flPs2State.unk_3D4 = 2;
    return 1;
}

void flInitPhaseFinished(void);
void flInitPhaseStarted(void);
s32 flPS2SendRenderState_ALPHA(s32 mode, s32 ctx);
s32 flPS2SendRenderState_SCISSOR(s32 x, s32 y, s32 w, s32 h, s32 ctx);
extern s32 flHeight;
extern s32 flSystemRenderOperation;
extern s32 flSystemRenderState;
extern s32 flWidth;
s32 flPS2InitRenderState(void);
s32 flPS2InitRenderState(void) {
    flSystemRenderState = 0x102;
    flSystemRenderOperation = 0x32;
    flInitPhaseStarted();
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
    flSetRenderState(0x67, 1);
    flSetRenderState(0x61, 0);
    flPS2SendRenderState_SCISSOR(0, 0, flWidth, flHeight, 2);
    flInitPhaseFinished();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flSetRenderState);

s32 flPS2GetClearColor(void);
typedef struct { f32 m[4][4]; } FLMAT;
typedef struct {
    u8 unk_00[0x4C];
} FLMATERIALDATA;
extern s32 flTextureStage[2];
extern FLMAT flMATRIX[];
extern FLMAT flACRVIEWPORT;
extern FLMATERIALDATA flMATERIAL[];
s32 flGetRenderState(s32 kind);
s32 flGetRenderState(s32 kind);
s32 flGetRenderState(s32 kind) {
    s32 ret;

    ret = 0;
    switch (kind) {
    case 0:
        break;
    case 1:
        switch (flSystemRenderState & 0x380) {
        case 0x100:
            ret = 1;
            break;
        case 0x80:
            ret = 2;
            break;
        case 0:
        default:
            ret = 0;
            break;
        }
        break;
    case 0x15:
        ret = flSystemRenderState & 3;
        if (ret == 0) {
            ret = 1;
        } else if (ret == 2) {
            ret = 2;
        }
        break;
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
        ret = flTextureStage[kind - 4];
        break;
    case 0x14:
        ret = flPS2GetClearColor();
        break;
    case 0x16:
        ret = (s32) &flMATRIX[33];
        break;
    case 0x17:
        ret = (s32) &flMATRIX[32];
        break;
    case 0x18:
        ret = (s32) &flACRVIEWPORT;
        break;
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
        ret = (s32) &flMATRIX[kind - 0x19];
        break;
    case 0x39:
    case 0x3a:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
        ret = (s32) &flMATERIAL[kind - 0x39];
        break;
    case 0x59:
    case 0x5a:
    case 0x5b:
        break;
    }
    return ret;
}

extern FLPS2STATE_RS flPs2State;
void flPS2SetClearColor(s32 arg0);
void flPS2SetClearColor(s32 arg0) {
    flPs2State.unk_380 = arg0;
}

extern FLPS2STATE_RS flPs2State;
s32 flPS2GetClearColor(void) {
    return flPs2State.unk_380;
}

u32 flPS2GetSystemTmpBuff(s32, s32);
void flPS2DmaAddQueue(u32, void *);
extern u8 flPs2VIF1Control[];
s32 flPS2SendRenderState_SCISSOR(s32 x, s32 y, s32 w, s32 h, s32 ctx) {
    u64 *p;
    s32 x1;
    s32 y1;
    u32 qwc;

    if (x < 0) {
        x = 0;
    }
    if (x + w > flWidth) {
        w = flWidth - x;
    }
    x1 = x + w - 1;
    if (y < 0) {
        y = 0;
    }
    if (y + h > flHeight) {
        h = flHeight - y;
    }
    y1 = y + h - 1;
    if (ctx != 2) {
        p = (u64 *) flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (u64 *) flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    p[0] = (u32) ((qwc + 0x70000000) | 0x80000000);
    ((u32 *) p)[2] = 0x13000000;
    ((u32 *) p)[3] = qwc | 0x50000000;
    p[2] = (qwc - 1) | 0x1000000000008000UL;
    p[3] = 0xE;
    switch (ctx) {
    case 0:
        flPs2State.unk_400[0][0] = x;
        flPs2State.unk_400[0][1] = y;
        flPs2State.unk_400[0][2] = x1;
        flPs2State.unk_400[0][3] = y1;
        p[4] = (s64) x | ((s64) x1 << 16) | ((s64) y << 32) | ((s64) y1 << 48);
        p[5] = 0x40;
        break;
    case 1:
        flPs2State.unk_400[1][0] = x;
        flPs2State.unk_400[1][1] = y;
        flPs2State.unk_400[1][2] = x1;
        flPs2State.unk_400[1][3] = y1;
        p[4] = (s64) x | ((s64) x1 << 16) | ((s64) y << 32) | ((s64) y1 << 48);
        p[5] = 0x40 + 1;
        break;
    case 2:
        flPs2State.unk_400[0][0] = x;
        flPs2State.unk_400[0][1] = y;
        flPs2State.unk_400[0][2] = x1;
        flPs2State.unk_400[0][3] = y1;
        flPs2State.unk_400[1][0] = x;
        flPs2State.unk_400[1][1] = y;
        flPs2State.unk_400[1][2] = x1;
        flPs2State.unk_400[1][3] = y1;
        p[4] = (s64) x | ((s64) x1 << 16) | ((s64) y << 32) | ((s64) y1 << 48);
        p[5] = 0x40;
        p[6] = (s64) x | ((s64) x1 << 16) | ((s64) y << 32) | ((s64) y1 << 48);
        p[7] = 0x40 + 1;
        break;
    }
    flPS2DmaAddQueue((u32) p & 0x0FFFFFFF, flPs2VIF1Control);
    return 1;
}

extern u64 test_reg_tbl__286[];
s32 flPS2SendRenderState_TEST(s32 func, s32 ctx);
s32 flPS2SendRenderState_TEST(s32 func, s32 ctx);
s32 flPS2SendRenderState_TEST(s32 func, s32 ctx) {
    u64 *p;
    u64 test;
    u32 qwc;

    switch (func) {
    case 1:
        test = test_reg_tbl__286[1];
        break;
    case 3:
        test = test_reg_tbl__286[0];
        break;
    case 0:
        test = test_reg_tbl__286[3];
        break;
    case 7:
        test = test_reg_tbl__286[2];
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        return 0;
    }
    if (ctx != 2) {
        p = (u64 *) flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (u64 *) flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    p[0] = (u32) ((qwc + 0x70000000) | 0x80000000);
    ((u32 *) p)[2] = 0x13000000;
    ((u32 *) p)[3] = qwc | 0x50000000;
    p[2] = (qwc - 1) | 0x1000000000008000UL;
    p[3] = 0xE;
    switch (ctx) {
    case 0:
        flPs2State.unk_3F0[0] = test;
        p[4] = test;
        p[5] = 0x47;
        break;
    case 1:
        flPs2State.unk_3F0[1] = test;
        p[4] = test;
        p[5] = 0x47 + 1;
        break;
    case 2:
        flPs2State.unk_3F0[0] = test;
        flPs2State.unk_3F0[1] = test;
        p[4] = test;
        p[5] = 0x47;
        p[6] = test;
        p[7] = 0x47 + 1;
        break;
    }
    flPS2DmaAddQueue((u32) p & 0x0FFFFFFF, flPs2VIF1Control);
    return 1;
}

extern u8 flPs2VIF1Control[];
s32 flPS2SendRenderState_ALPHA(s32 mode, s32 ctx) {
    u64 *p;
    u64 alpha;
    u32 qwc;

    if (ctx != 2) {
        p = (u64 *) flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (u64 *) flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    p[0] = (u32) ((qwc + 0x70000000) | 0x80000000);
    ((u32 *) p)[2] = 0x13000000;
    ((u32 *) p)[3] = qwc | 0x50000000;
    p[2] = (qwc - 1) | 0x1000000000008000UL;
    p[3] = 0xE;
    switch (mode & 0xF) {
    case 1:
        switch (mode & 0xF0) {
        case 0x10:
            switch (mode & 0xC00) {
            case 0:
                alpha = 0x8000000029UL;
                break;
            case 0x400:
                alpha = 0x80000000A4UL;
                break;
            case 0x800:
                break;
            }
            break;
        case 0:
            alpha = 0x80000000A8UL;
            break;
        case 0x20:
            alpha = 0x9;
            break;
        case 0x30:
            alpha = 0x6;
            break;
        case 0x40:
            alpha = 0x19;
            break;
        case 0x50:
            alpha = 0x16;
            break;
        default:
            return 0;
        }
        break;
    case 0:
        switch (mode & 0xF0) {
        case 0x10:
            alpha = 0x800000006AUL;
            break;
        case 0:
            alpha = 0x80000000AAUL;
            break;
        case 0x20:
            alpha = 0x89;
            break;
        case 0x30:
            alpha = 0x46;
            break;
        case 0x40:
            alpha = 0x99;
            break;
        case 0x50:
            alpha = 0x56;
            break;
        default:
            return 0;
        }
        break;
    case 2:
        switch (mode & 0xF0) {
        case 0x10:
            alpha = 0x48;
            break;
        case 0:
            alpha = 0x88;
            break;
        case 0x30:
            alpha = 0x44;
            break;
        default:
            return 0;
        }
        break;
    case 3:
        switch (mode & 0xF0) {
        case 0:
            alpha = 0x2;
            break;
        case 0x20:
            alpha = 0x1;
            break;
        default:
            return 0;
        }
        break;
    case 4:
        switch (mode & 0xF0) {
        case 0x10:
            alpha = 0x58;
            break;
        case 0:
            alpha = 0x98;
            break;
        case 0x50:
            alpha = 0x54;
            break;
        default:
            return 0;
        }
        break;
    case 5:
        switch (mode & 0xF0) {
        case 0:
            alpha = 0x12;
            break;
        case 0x40:
            alpha = 0x11;
            break;
        default:
            return 0;
        }
        break;
    }
    switch (ctx) {
    case 0:
        p[4] = alpha;
        p[5] = 0x42;
        break;
    case 1:
        p[4] = alpha;
        p[5] = 0x42 + 1;
        break;
    case 2:
        p[4] = alpha;
        p[5] = 0x42;
        p[6] = alpha;
        p[7] = 0x42 + 1;
        break;
    }
    flPS2DmaAddQueue((u32) p & 0x0FFFFFFF, flPs2VIF1Control);
    return 1;
}

s32 flPS2SendRenderState_FOGCOL(u32 color);
s32 flPS2SendRenderState_FOGCOL(u32 color);
s32 flPS2SendRenderState_FOGCOL(u32 color) {
    u64 *p;

    p = (u64 *) flPS2GetSystemTmpBuff(0x30, 0x10);
    p[0] = 0xF0000002UL;
    ((u32 *) p)[2] = 0x13000000;
    ((u32 *) p)[3] = 0x51000002;
    p[2] = 0x1000000000008001UL;
    p[3] = 0xE;
    p[4] = (u64) ((color >> 16) & 0xFF) | ((u64) ((color >> 8) & 0xFF) << 8) | ((u64) (color & 0xFF) << 16);
    p[5] = 0x3D;
    flPS2DmaAddQueue((u32) p & 0x0FFFFFFF, flPs2VIF1Control);
    return 1;
}

s32 flPS2SendRenderState_TEX1(s32 arg0, s32 arg1);
s32 flPS2SendRenderState_TEX1(s32 arg0, s32 arg1);
s32 flPS2SendRenderState_TEX1(s32 arg0, s32 arg1) {
    u64 *p;

    p = (u64 *) flPS2GetSystemTmpBuff(0x30, 0x10);
    p[0] = 0xF0000002UL;
    ((u32 *) p)[2] = 0x13000000;
    ((u32 *) p)[3] = 0x50000002;
    p[2] = 0x1000000000008001UL;
    p[3] = 0xE;
    if ((arg0 & 0x10000) == 0x10000) {
        p[4] = 0;
    } else {
        p[4] = 0x60;
    }
    if (arg1 == 0) {
        p[5] = 0x14;
    } else {
        p[5] = 0x15;
    }
    flPS2DmaAddQueue((u32) p & 0x0FFFFFFF, flPs2VIF1Control);
    return 1;
}
