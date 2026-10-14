#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/hr", his_rank_init);

INCLUDE_ASM("asm/nonmatchings/hr", his_rank_move);

INCLUDE_ASM("asm/nonmatchings/hr", hr_scr);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put00);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put01);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put02);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_rank);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_name);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_groove);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_gp00);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_gp01);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_wins);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_time);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_plname00);

INCLUDE_ASM("asm/nonmatchings/hr", hr_put_plname02);

INCLUDE_ASM("asm/nonmatchings/hr", hr_work_set);

extern void (*hr_work_move_jp__318[])();
void hr_work_move();
void hr_work_move(void *arg0) {
    if (Sys->unk_000[6] < 6) {
        Push_work();
        return;
    }
    hr_work_move_jp__318[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/hr", hr_work_mov00);

INCLUDE_ASM("asm/nonmatchings/hr", hr_work_mov01);

INCLUDE_ASM("asm/nonmatchings/hr", hr_work_mov02);

INCLUDE_ASM("asm/nonmatchings/hr", hr_work_mov03);

INCLUDE_ASM("asm/nonmatchings/hr", hr_boss_check);

INCLUDE_ASM("asm/nonmatchings/hr", hr_scr_ok_check);
