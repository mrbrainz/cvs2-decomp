#include "common.h"
#include "plw.h"
#include "m2c.h"
void ratio_sub_end();

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_select);

extern struct {
    u8 pad[4];
    u8 state[6];
    u16 timer;
    u16 cnt;  /* names UNVERIFIED; offsets from ratio_ratio_adjust */
    u8 pad2[8];
    s8 sel[3];
    u8 hold[3];
} SelectWork;
extern void (*ratio_sel_sub_jp__69[])();
static void ratio_sel_sub(void *arg0);
static void ratio_sel_sub(void *arg0) {
    s8 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s8 *, 0x548);
    ratio_sel_sub_jp__69[SelectWork.state[temp_a1]](arg0);
}

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sub_init);

void ratio_sub_wait(void *arg0);
void ratio_sub_wait(void *arg0) {
    if (SelectWork.timer > 0x78) {
        SelectWork.state[M2C_FIELD(arg0, s8 *, 0x548)]++;
    }
}

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sub_sel);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sub_dec);

void ratio_sub_end(void) {

}

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_ratio_adjust);

s32 ratio_sel_pl_check(void *arg0);
s32 ratio_sel_pl_check(void *arg0) {
    s32 player_bit = 1 << M2C_FIELD(arg0, s8 *, 0x548);
    return (M2C_FIELD(Sys, s8 *, 0x104) & player_bit) != 0;
}

s32 ratio_sel_team_check(void *arg0);
s32 ratio_sel_team_check(void *arg0) {
    return (M2C_FIELD(arg0, s8 *, 0x52D) == 1) ^ 1;
}
