/* P164: host body for AR_texture_work_start 0x143900 (INCLUDE_ASM in src/ar.c), transcribed from
   asm/nonmatchings/ar/AR_texture_work_start.s, so the native slice's texture work tables start as the PS2's:
   TexWork[0x80] = -1, PalWork[0x40] = {-1, 0}, TexWorkPtr = PalWorkPtr = 0, TexCtrlWork[0xC00] = 0xFF
   (the tail call memset keeps $a1 = -1 from the loops). Weak: the matched C definition wins once it exists. */
#include <stdint.h>
#include <string.h>

extern int32_t TexWork[0x80];
extern int32_t PalWork[0x40][2];
extern unsigned char TexCtrlWork[0xC00];
extern int32_t TexWorkPtr, PalWorkPtr;

__attribute__((weak)) void AR_texture_work_start(void) {
    int i;
    for (i = 0; i < 0x80; i++) TexWork[i] = -1;
    for (i = 0; i < 0x40; i++) { PalWork[i][0] = -1; PalWork[i][1] = 0; }
    TexWorkPtr = 0;
    PalWorkPtr = 0;
    memset(TexCtrlWork, -1, 0xC00);
}
