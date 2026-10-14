#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/main", System_Init);

M2C_UNK cpsprsyc();
M2C_UNK main_loop_sub();
M2C_UNK nfReload();
extern s8 FontON;
void Main_Loop();
void Main_Loop(void) {
    if (Sys->unk_000[0x24] == 0) {
        main_loop_sub();
    }
    Sys->unk_000[0x24] = 0;
    cpsprsyc();
    if (FontON != 0) {
        nfReload();
    }
}

INCLUDE_ASM("asm/nonmatchings/main", main_loop_sub);
