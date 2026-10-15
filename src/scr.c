#include "common.h"
#include "plw.h"
#include "m2c.h"
void scr_exit();

INCLUDE_ASM("asm/nonmatchings/scr", ScrollMainMove);

INCLUDE_ASM("asm/nonmatchings/scr", ScrollInit);

void scr_init();
void scr_init(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0) += 1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s16 *, 0x34) = -0xC0;
    M2C_FIELD(arg0, s16 *, 0x36) = 0xC0;
    M2C_FIELD(arg0, s16 *, 0x38) = 0x20;
    M2C_FIELD(arg0, s16 *, 0x3A) = 0;
}

INCLUDE_ASM("asm/nonmatchings/scr", scr_main);

void scr_exit(void) {

}
