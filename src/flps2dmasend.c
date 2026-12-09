#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct FLPS2VIF1CONTROL {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04[2];
    /* 0x0C */ s32 unk_0C[2];
    /* 0x14 */ s32 unk_14[2];
    /* 0x1C */ s32 unk_1C[2];
    /* 0x24 */ s32 unk_24[2];
    /* 0x2C */ u32 unk_2C;
} FLPS2VIF1CONTROL;
typedef struct {
    u32 DIR : 1;
    u32 p0 : 1;
    u32 MOD : 2;
    u32 ASP : 2;
    u32 TTE : 1;
    u32 TIE : 1;
    u32 STR : 1;
    u32 p1 : 7;
    u32 TAG : 16;
} tD_CHCR;
typedef struct {
    tD_CHCR chcr;
} sceDmaChan;
extern FLPS2VIF1CONTROL flPs2GIFControl;
extern FLPS2VIF1CONTROL flPs2VIF1Control;
void sceDmaSend(sceDmaChan *, void *);
void FlushCache(s32);
void flPS2SetMaterialDmaData(u32, u32, u32);
u32 *flPS2GetSystemBuffAdrs(s32);
extern s32 flPs2State[];
void flPS2DmaSend(void);
void flPS2DmaSend(void) {
    u32 *data;
    FLPS2VIF1CONTROL *ctrl;
    s32 bank;
    u32 tag;
    sceDmaChan *chan;

    ctrl = &flPs2VIF1Control;
    bank = flPs2State[246] ^ 1;
    if (flPs2VIF1Control.unk_14[bank] != 0) {
        chan = ((sceDmaChan **)&flPs2State[231])[ctrl->unk_00];
        tag = flPS2GetSystemBuffAdrs(ctrl->unk_0C[bank])[ctrl->unk_24[bank]];
        ctrl->unk_2C = tag;
        switch ((tag & 0xF0000000) >> 28) {
        case 0:
            chan->chcr.TTE = 1;
            chan->chcr.TIE = 1;
            FlushCache(0);
            sceDmaSend(chan, (void *)(tag & 0x0FFFFFFF));
            break;
        case 1:
            chan->chcr.TTE = 1;
            chan->chcr.TIE = 1;
            FlushCache(0);
            sceDmaSend(chan, (void *)(tag & 0x0FFFFFFF));
            break;
        case 2:
            data = (u32 *)(tag & 0x0FFFFFFF);
            if (data[2] != 0) {
                flPS2SetMaterialDmaData(data[2], data[1], data[3]);
            }
            chan->chcr.TTE = 1;
            chan->chcr.TIE = 1;
            FlushCache(0);
            sceDmaSend(chan, (void *)data[0]);
            break;
        case 3:
            chan->chcr.TTE = 1;
            chan->chcr.TIE = 1;
            FlushCache(0);
            sceDmaSend(chan, (void *)(tag & 0x0FFFFFFF));
            break;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2DmaWait);

s32 flPS2DmaWait(void);
void flPS2SystemTmpBuffFlush(void);
s32 flPS2DmaTerminate(void);
s32 flPS2DmaTerminate(void) {
    s32 bank;

    bank = flPs2State[246] ^ 1;
    if (flPs2GIFControl.unk_14[bank] == 0 && flPs2VIF1Control.unk_14[bank] == 0) {
        return 0;
    }
    flPS2DmaWait();
    bank ^= 1;
    if (flPs2GIFControl.unk_14[bank] == 0 && flPs2VIF1Control.unk_14[bank] == 0) {
        return 0;
    }
    flPs2GIFControl.unk_14[bank] = 0;
    flPs2GIFControl.unk_1C[bank] = 0;
    flPs2GIFControl.unk_24[bank] = 0;
    flPs2VIF1Control.unk_14[bank] = 0;
    flPs2VIF1Control.unk_1C[bank] = 0;
    flPs2VIF1Control.unk_24[bank] = 0;
    flPS2SystemTmpBuffFlush();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2IopModuleLoad);

s32 sceOpen(const char *, s32, ...);
s32 sceWrite(s32, void *, s32);
s32 sceClose(s32);
char *strupr(char *);
extern char anon_57[];
extern char anon_58[];
s32 flFileWrite(char *name, void *buf, s32 size);
s32 flFileWrite(char *name, void *buf, s32 size) {
    char path[0x800];
    char *p;
    s32 fd;

    strcpy(path, anon_57);
    p = &path[strlen(path)];
    strcat(path, name);
    strupr(p);
    strcat(path, anon_58);
    if ((fd = sceOpen(path, 0x602)) < 0) {
        return 0;
    }
    sceWrite(fd, buf, size);
    sceClose(fd);
    return 1;
}

s32 sceLseek(s32, s32, s32);
extern char anon_57[];
extern char anon_58[];
s32 flFileAppend(char *name, void *buf, s32 size);
s32 flFileAppend(char *name, void *buf, s32 size) {
    char path[0x800];
    char *p;
    s32 fd;

    strcpy(path, anon_57);
    p = &path[strlen(path)];
    strcat(path, name);
    strupr(p);
    strcat(path, anon_58);
    if ((fd = sceOpen(path, 0x100)) < 0) {
        return 0;
    }
    sceLseek(fd, 0, 2);
    sceWrite(fd, buf, size);
    sceClose(fd);
    return 1;
}

void flMemset(s8 *dst, s8 val, s32 n);
void flMemset(s8 *dst, s8 val, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        *dst++ = val;
    }
}

void flMemcpy(void *dst, void *src, s32 n);
void flMemcpy(void *dst, void *src, s32 n) {
    s32 i;
    s8 *tmp[2];

    tmp[0] = dst;
    tmp[1] = src;
    for (i = 0; i < n; i++) {
        *tmp[0]++ = *tmp[1]++;
    }
}

M2C_UNK fmsAllocMemory(M2C_UNK *, s32, M2C_UNK);
extern u8 flFMS[];
s32 flAllocMemory(s32 arg0);
s32 flAllocMemory(s32 arg0) {
    return fmsAllocMemory((void *)flFMS, arg0, 0);
}

M2C_UNK fmsGetFrame(M2C_UNK *, M2C_UNK, void *);
void flGetFrame(void *arg0);
void flGetFrame(void *arg0) {
    fmsGetFrame((void *)flFMS, 0, arg0);
}

M2C_UNK fmsReleaseFrame(M2C_UNK *, void *);
extern u8 flFMS[];
void flReleaseFrame(void *arg0);
void flReleaseFrame(void *arg0) {
    fmsReleaseFrame((void *)flFMS, arg0);
}

void flAllocMemoryS(s32 arg0);
void flAllocMemoryS(s32 arg0) {
    fmsAllocMemory((void *)flFMS, arg0, 1);
}

s32 mflRegister(s32);
void flCompact(void);
void __assert(char *, s32, char *);
extern char anon_149[];
extern char anon_150[];
s32 flPS2GetSystemMemoryHandle(s32 arg0, s32 arg1);
s32 flPS2GetSystemMemoryHandle(s32 arg0, s32 arg1) {
    s32 handle;

    handle = mflRegister(arg0);
    if (handle == 0) {
        flCompact();
        handle = mflRegister(arg0);
        if (handle == 0) {
            __assert(anon_149, 0x167, anon_150);
        }
    }
    return handle;
}
