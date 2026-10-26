#include "common.h"
#include "plw.h"
#include "m2c.h"
void scr_exit();

extern u8 scroll_work[];
extern void (*scr_main_jmp__38[])(void *);
void ScrollMainMove(void) {
    scr_main_jmp__38[scroll_work[0]](scroll_work);
}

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
