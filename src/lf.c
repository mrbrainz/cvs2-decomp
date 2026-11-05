#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/lf", _lf_bind);

INCLUDE_ASM("asm/nonmatchings/lf", _lf_version);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadFileReset);

INCLUDE_ASM("asm/nonmatchings/lf", _sceSifLoadModuleBuffer);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifStopModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifUnloadModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifSearchModuleByName);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifSearchModuleByAddress);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadModuleBuffer);

M2C_UNK _sceSifLoadModuleBuffer();
asm void sceSifLoadStartModuleBuffer(void);
asm void sceSifLoadStartModuleBuffer(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal _sceSifLoadModuleBuffer
    nop
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
    nop
}

INCLUDE_ASM("asm/nonmatchings/lf", _sceSifLoadModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadStartModule);

INCLUDE_ASM("asm/nonmatchings/lf", _sceSifLoadElfPart);

extern s32 a0;
void _sceSifLoadElfPart(s32, s32, s32, s32);
asm void sceSifLoadElfPart(s32 a0, s32 a1, s32 a2);
asm void sceSifLoadElfPart(s32 a0, s32 a1, s32 a2) {
    addiu sp, sp, -16
    sd ra, 0(sp)
    jal _sceSifLoadElfPart
    addiu a3, zero, 1
    ld ra, 0(sp)
    jr ra
    addiu sp, sp, 16
    nop
}

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadElf);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifGetIopAddr);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifSetIopAddr);
