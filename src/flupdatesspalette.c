#include "common.h"
#include "plw.h"
#include "m2c.h"

u32 *flPS2GetSystemBuffAdrs(s32);
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 mem;
} SeqSpHandleWork;
extern SeqSpHandleWork SeqSpHandle[16];
s32 flLockPalette(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flUnlockPalette(u32 arg0);
u32 plGetColor(s32 arg0, s32 arg1, void *arg2);
void plDrawPixel_3(void *arg0, s32 arg1, s32 arg2, u32 arg3);
s32 flUpdateSSPalette(u32 handle, s32 no, void *src);
s32 flUpdateSSPalette(u32 handle, s32 no, void *src);
s32 flUpdateSSPalette(u32 handle, s32 no, void *src) {
    s32 lock[0x14];
    s32 i;
    u32 *pal;
    SeqSpHandleWork *work;

    if (--handle >= 0x10) {
        return 0;
    }
    work = &SeqSpHandle[handle];
    if (work->unk_00 == 0) {
        return 0;
    }
    if (no < 0 || no >= 0x10) {
        return 0;
    }
    pal = flPS2GetSystemBuffAdrs(work->mem) + no;
    flLockPalette(0, *pal, lock, 3);
    for (i = 0; i < 0x10; i++) {
        plDrawPixel_3(lock, i, 0, plGetColor(i, 0, src));
    }
    flUnlockPalette(*pal);
    return 1;
}

typedef unsigned __int128 u128;
void *flPS2DmaAddCntTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddCntTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddCntTag(void *tag, s32 qwc, s32 irq, s32 spr) {
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x10000000;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

void *flPS2DmaAddNextTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddNextTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddNextTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4) {
    u32 phys;
    u32 spr;

    phys = adr & 0x0FFFFFFF;
    spr = 0;
    if ((adr & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x20000000;
    ((u32 *)tag)[1] = phys | spr;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

void *flPS2DmaAddRefTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddRefTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddRefTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4) {
    u32 phys;
    u32 spr;

    phys = adr & 0x0FFFFFFF;
    spr = 0;
    if ((adr & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x30000000;
    ((u32 *)tag)[1] = phys | spr;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr) {
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x70000000;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

void *flPS2VIF1CodeAddMscalf(void *arg0, s32 arg1);
void *flPS2VIF1CodeAddMscalf(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) (arg1 | 0x15000000);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddMscnt(void *arg0);
void *flPS2VIF1CodeAddMscnt(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0x17000000;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddUnpack(void *arg0, s32 arg1, s32 arg2);
void *flPS2VIF1CodeAddUnpack(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0x01000404;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg2 | (arg1 << 0x10) | 0x6C000000);
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddUnpackr(void *arg0, s32 arg1, s32 arg2);
void *flPS2VIF1CodeAddUnpackr(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0x01000404;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg2 | 0x8000 | (arg1 << 0x10) | 0x6C000000);
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddDirectHL(void *arg0, s32 arg1);
void *flPS2VIF1CodeAddDirectHL(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg1 | 0x51000000);
    return (u8 *)arg0 + 0x10;
}

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2GIFSetDma);

u32 flPS2VIF1CalcLoadImageSize(u32 arg0);
u32 flPS2VIF1CalcLoadImageSize(u32 arg0) {
    u32 count;

    count = arg0 / 0x70000;
    if ((arg0 % 0x70000) != 0) {
        count++;
    }
    return count << 7;
}

s32 flPS2VIF1CalcEndLoadImageSize(void);
s32 flPS2VIF1CalcEndLoadImageSize(void) {
    return 0x40;
}

void flPS2VIF1MakeLoadImage(u32 buf, u32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 dpsm, s16 dsax, s16 dsay, s16 w, s16 h);
void flPS2VIF1MakeLoadImage(u32 buf, u32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 dpsm, s16 dsax, s16 dsay, s16 w, s16 h);
void flPS2VIF1MakeLoadImage(u32 buf, u32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 dpsm, s16 dsax, s16 dsay, s16 w, s16 h) {
#pragma divbyzerocheck on
    u32 i;
    u32 count;
    s16 line;
    u64 *tag;

    count = size / 0x70000;
    if ((size % 0x70000) != 0) {
        count++;
    }
    if (count == 1) {
        line = h;
    } else {
        switch (dpsm) {
        case 0:
        case 1:
            line = 0x70000 / (w * 4);
            break;
        case 2:
            line = 0x70000 / (w * 2);
            break;
        case 0x13:
            line = 0x70000 / w;
            break;
        case 0x14:
            line = 0x70000 / (w >> 1);
            break;
        }
    }
    if (dbw == 0) {
        dbw = 1;
    }
    tag = (u64 *)buf;
    for (i = 0; i < count; i++) {
        flPS2DmaAddCntTag(tag, 6, 0, 0);
        ((u32 *)tag)[2] = 0x13000000;
        ((u32 *)tag)[3] = 0x51000006;
        tag[2] = 0x1000000000000004UL;
        tag[3] = 0xE;
        tag[4] = ((s64)dbp << 32) | ((s64)dbw << 48) | ((s64)dpsm << 56);
        tag[5] = 0x50;
        tag[6] = ((s64)dsax << 32) | ((s64)dsay << 48);
        tag[7] = 0x51;
        tag[8] = (s64)w | ((s64)line << 32);
        tag[9] = 0x52;
        tag[10] = 0;
        tag[11] = 0x53;
        if (i >= count - 1) {
            tag[12] = (size >> 4) | 0x0800000000008000UL;
            tag[13] = 0;
            flPS2DmaAddRefTag(tag + 14, size >> 4, src, irq, 0);
            ((u32 *)tag)[30] = 0;
            ((u32 *)tag)[31] = (size >> 4) | 0x51000000;
        } else {
            tag[12] = 0x0800000000007000UL;
            tag[13] = 0;
            flPS2DmaAddRefTag(tag + 14, 0x7000, src, 0, 0);
            ((u32 *)tag)[30] = 0;
            ((u32 *)tag)[31] = 0x51007000;
            tag += 16;
            src += 0x70000;
            dsay += line;
            if (dsay + line > h) {
                line = h - dsay;
            }
            size -= 0x70000;
        }
    }
}
#pragma divbyzerocheck off

void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr);
void flPS2VIF1MakeEndLoadImage(u64 *arg0, s32 arg1);
void flPS2VIF1MakeEndLoadImage(u64 *arg0, s32 arg1) {
    flPS2DmaAddEndTag(arg0, 3, arg1, 0);
    flPS2VIF1CodeAddDirectHL((u8 *)arg0 + 0x10, 2);
    arg0[4] = 0x1000000000008001UL;
    arg0[5] = 0xE;
    arg0[6] = 0;
    arg0[7] = 0x3F;
}

void flPS2DmaWait(void);
void FlushCache(s32);
s32 sceGsSyncPath(s32, u16);
s32 sceGsSetDefStoreImage(void *, s16, s16, s16, s16, s16, s16, s16);
s32 sceGsExecStoreImage(void *, void *);
void flPS2StoreImage(void *buf, s32 size, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
void flPS2StoreImage(void *buf, s32 size, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
void flPS2StoreImage(void *buf, s32 size, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h) {
    u64 image[14];

    flPS2DmaWait();
    sceGsSyncPath(0, 0);
    sceGsSetDefStoreImage(image, sbp, sbw, spsm, x, y, w, h);
    FlushCache(0);
    sceGsExecStoreImage(image, buf);
    sceGsSyncPath(0, 0);
}

s32 AddDmacHandler(s32, M2C_UNK, M2C_UNK);
M2C_UNK EnableDmac(s32);
void flPS2DmaInitControl(void *arg0, s32 arg1, M2C_UNK arg2);
void flPS2DmaInitControl(void *arg0, s32 arg1, M2C_UNK arg2) {
    s32 var_s0;
    u8 *var_s1;

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    var_s0 = 0;
    var_s1 = arg0;
    do {
        M2C_FIELD(var_s1, s32 *, 0xC) = flPS2GetSystemMemoryHandle(arg1 * 4, 1);
        M2C_FIELD(var_s1, s32 *, 0x14) = 0;
        var_s0 += 1;
        M2C_FIELD(var_s1, s32 *, 0x1C) = 0;
        M2C_FIELD(var_s1, s32 *, 0x24) = 0;
        var_s1 += 4;
    } while (var_s0 < 2);
    M2C_FIELD(arg0, s32 *, 8) = AddDmacHandler(M2C_FIELD(arg0, s32 *, 0), arg2, 0);
    EnableDmac(M2C_FIELD(arg0, s32 *, 0));
}

typedef struct FLPS2VIF1CONTROL {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04[2];
    /* 0x0C */ s32 unk_0C[2];
    /* 0x14 */ s32 unk_14[2];
    /* 0x1C */ s32 unk_1C[2];
    /* 0x24 */ s32 unk_24[2];
    /* 0x2C */ u32 unk_2C;
} FLPS2VIF1CONTROL;
extern s32 flPs2State[];
s32 flPS2DmaAddQueue(u32 tag, FLPS2VIF1CONTROL *ctrl);
s32 flPS2DmaAddQueue(u32 tag, FLPS2VIF1CONTROL *ctrl);
s32 flPS2DmaAddQueue(u32 tag, FLPS2VIF1CONTROL *ctrl) {
    s32 ret;
    s32 bank;
    u32 *buf;

    ret = -1;
    DIntr();
    bank = flPs2State[246];
    if ((u32)ctrl->unk_14[bank] <= ctrl->unk_04[0] - 1) {
        ret = 0;
        buf = flPS2GetSystemBuffAdrs(ctrl->unk_0C[bank]);
        ctrl->unk_14[bank]++;
        buf[ctrl->unk_1C[bank]++] = tag;
        if (ctrl->unk_1C[bank] == ctrl->unk_04[0]) {
            ctrl->unk_1C[bank] = 0;
        }
    }
    EIntr();
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaInterrupt);
