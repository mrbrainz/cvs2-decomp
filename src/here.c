#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/here", HereDemoMain);

INCLUDE_ASM("asm/nonmatchings/here", here_demo00);

INCLUDE_ASM("asm/nonmatchings/here", here_demo01);

INCLUDE_ASM("asm/nonmatchings/here", here_demo02);

INCLUDE_ASM("asm/nonmatchings/here", here_demo03);

INCLUDE_ASM("asm/nonmatchings/here", here_demo05);

INCLUDE_ASM("asm/nonmatchings/here", CpuHereMain);

INCLUDE_ASM("asm/nonmatchings/here", cpu_here00);

INCLUDE_ASM("asm/nonmatchings/here", cpu_here05);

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
