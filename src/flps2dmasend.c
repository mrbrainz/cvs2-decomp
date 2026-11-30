#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2DmaSend);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2DmaWait);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2DmaTerminate);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flPS2IopModuleLoad);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flFileWrite);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flFileAppend);

INCLUDE_ASM("asm/nonmatchings/flps2dmasend", flMemset);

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
