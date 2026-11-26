#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/here", HereDemoMain);

INCLUDE_ASM("asm/nonmatchings/here", here_demo00);

void here_demo01(void);
void here_demo01(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] += 1;
        M2C_FIELD(Sys, s16 *, 0x48) = 0x3E;
        bg_set(0);
        Work_chain_init(0);
        Work_chain_init(1);
        Work_chain_init(2);
        Work_chain_init(3);
        Work_chain_init(4);
        Work_chain_init(5);
        Work_chain_init(6);
        Work_chain_init(7);
        Hitck_init();
        Player_work_init(0);
        Player_work_init(1);
        WorkStackClear();
    }
}

void here_demo02(void);
void here_demo02(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] += 1;
        M2C_FIELD(Sys, s16 *, 0x48) = 0xA;
    }
}

void here_demo03(void);
void here_demo03(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] = 4;
        M2C_FIELD(Sys, s16 *, 0x48) = 0xB4;
    }
}

void here_demo05(void);
void here_demo05(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[2] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[7] = 0;
        Sys->unk_033[0] = 0;
        Sys->unk_032 = 0;
        Sys->unk_03B[0xE9] = 0;
        Sys->unk_000[0x2E] = 1;
        screen_init();
    }
}

extern s8 reload_flag;
extern char draw_here[];
extern void (*here_demo_jmp__71[])();
s32 CpuHereMain(void);
s32 CpuHereMain(void) {
    reload_flag = 0;
    here_demo_jmp__71[Sys->unk_033[0]]();
    Work_move(8);
    return GameTransSet((s32 *) draw_here);
}

INCLUDE_ASM("asm/nonmatchings/here", cpu_here00);

void cpu_here05(void);
void cpu_here05(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[4] = 4;
        Sys->unk_033[0] = 0;
        Sys->unk_032 = 0;
        Sys->unk_03B[0xE9] = 0;
        Sys->unk_000[0x2E] = 1;
        Work_init_all(4);
        screen_init();
    }
}

extern void (*here_work_move_jp__86[])();
static void here_work_move(void *item);
static void here_work_move(void *item) {
    here_work_move_jp__86[*(signed char *)((char *)item + 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/here", here_work_0000);

INCLUDE_ASM("asm/nonmatchings/here", here_work_0001);

INCLUDE_ASM("asm/nonmatchings/here", here_col_chg);

INCLUDE_ASM("asm/nonmatchings/here", here_work_0002);

INCLUDE_ASM("asm/nonmatchings/here", here_display_control_set);

INCLUDE_ASM("asm/nonmatchings/here", here_come_set);

INCLUDE_ASM("asm/nonmatchings/here", here_flash_set);
