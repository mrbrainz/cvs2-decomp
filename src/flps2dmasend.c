#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2DmaSend);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2DmaWait);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2DmaTerminate);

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

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flMemcpy);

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
