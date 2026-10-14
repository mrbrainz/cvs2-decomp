#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/main", System_Init);

M2C_UNK cpsprsyc();
s32 main_loop_sub();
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

s32 Vib_execute();
M2C_UNK screen_move();
extern s32 SystemSleep;
extern void (*main_loop_jmp__50[])();
s32 main_loop_sub(void) {
    GameTransReset();
    if (SystemSleep == 0) {
        main_loop_jmp__50[Sys->unk_000[0]]();
        screen_move();
    }
    return Vib_execute();
}
