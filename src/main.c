#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s8 stage_type;
extern s8 FontON;
extern s32 SystemSleep;
M2C_UNK Rank_work_init();
M2C_UNK softdip_init();
extern s8 Debug_in;
extern s8 Debug_type;
extern u8 PATCH_AREA[];
extern s8 Pal_flag;
extern s8 Pal_timer;
extern s8 Pal_turbo;
extern SYS SystemWork;
extern s8 fog_type;
extern s8 reload_flag;
void System_Init();
void System_Init(void) {
    Sys = &SystemWork;
    memset((s32) &SystemWork, 0, 0x100);
    Sys->unk_030 = 0x20;
    Sys->unk_000[0x25] = 0;
    Sys->unk_031[0] = 1;
    Sys->unk_000[0x27] = 0;
    Sys->unk_03B[0x1E] = 1;
    memset((s32) (void *)PATCH_AREA, 0, 0x800);
    Pal_timer = 6;
    Pal_flag = 0;
    Pal_turbo = 0;
    Debug_type = 0;
    Debug_in = 0;
    stage_type = 0;
    fog_type = 0;
    reload_flag = 0;
    FontON = 0;
    SystemSleep = 3;
    Sys->unk_03B[0x20] = 0;
    Sys->unk_000[0x23] = 0;
    camera_init(0);
    bg_set(0);
    light_set(0);
    fog_init(0);
    softdip_init();
    Sys->unk_000[0x20] = 0;
    Rank_work_init();
    Work_init_all_all();
}

M2C_UNK cpsprsyc();
static s32 main_loop_sub();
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
static s32 main_loop_sub(void) {
    GameTransReset();
    if (SystemSleep == 0) {
        main_loop_jmp__50[Sys->unk_000[0]]();
        screen_move();
    }
    return Vib_execute();
}
