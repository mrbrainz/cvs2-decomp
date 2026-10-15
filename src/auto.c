#include "common.h"
#include "plw.h"
#include "m2c.h"
void auto_load0f();
void auto_load0e();

INCLUDE_ASM("asm/nonmatchings/auto", auto_load);

INCLUDE_ASM("asm/nonmatchings/auto", next_auto_load);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load_window);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load_disp);

INCLUDE_ASM("asm/nonmatchings/auto", yes_no_check);

M2C_UNK next_auto_load(M2C_UNK);
extern s32 msg_no_003F2860;
void auto_load00();
void auto_load00(void) {
    Sys->unk_03B[0x11] = 0;
    Sys->unk_03B[0x10] = 0;
    Sys->unk_03B[7] = 1;
    msg_no_003F2860 = 0;
    nfInit(0);
    next_auto_load(0x14);
    M2C_FIELD(Sys, s16 *, 0xC) = 0x3C;
}

INCLUDE_ASM("asm/nonmatchings/auto", auto_load01);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load02);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load03);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load04);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load05);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load06);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load07);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load08);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load09);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load0a);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load0b);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load0c);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load0d);

void auto_load0e(void) {

}

void auto_load0f(void) {

}

INCLUDE_ASM("asm/nonmatchings/auto", auto_load10);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load11);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load12);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load13);

void auto_load14();
void auto_load14(void) {
    if (M2C_FIELD(Sys, s16 *, 0xC) > 0) {
        M2C_FIELD(Sys, s16 *, 0xC) -= 1;
        return;
    }
    next_auto_load(1);
}
