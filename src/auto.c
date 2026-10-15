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

s32 yes_no_check(M2C_UNK);
void auto_load06();
void auto_load06(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(8);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

s32 yes_no_check(M2C_UNK);
void auto_load07();
void auto_load07(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0xA);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0xA);
        break;
    case 2:
        next_auto_load(0x10);
        break;
    }
}

void auto_load08();
void auto_load08(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(5);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load09();
void auto_load09(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(6);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/auto", auto_load0a);

INCLUDE_ASM("asm/nonmatchings/auto", auto_load0b);

void auto_load0c();
void auto_load0c(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0xF);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load0d();
void auto_load0d(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0x1D);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load0e(void) {

}

void auto_load0f(void) {

}

INCLUDE_ASM("asm/nonmatchings/auto", auto_load10);

void auto_load11();
void auto_load11(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(7);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x12);
        break;
    case 2:
        next_auto_load(0x10);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/auto", auto_load12);

void auto_load13();
void auto_load13(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0x11);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load14();
void auto_load14(void) {
    if (M2C_FIELD(Sys, s16 *, 0xC) > 0) {
        M2C_FIELD(Sys, s16 *, 0xC) -= 1;
        return;
    }
    next_auto_load(1);
}
