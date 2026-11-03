#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { u8 a[0x1000]; struct { s8 f0_s8; }; struct { s8 p1_s8[0x1]; s8 f1_s8; }; struct { s8 p2_s8[0x2]; s8 f2_s8; }; struct { s8 p3_s8[0x3]; s8 f3_s8; }; struct { s8 p4_s32[0x4]; s32 f4_s32; }; struct { s8 p8_s32[0x8]; s32 f8_s32; }; struct { s8 pC_s32[0xC]; s32 fC_s32; }; struct { s8 p34_s16[0x34]; s16 f34_s16; }; struct { s8 p36_s16[0x36]; s16 f36_s16; }; struct { s8 p38_s16[0x38]; s16 f38_s16; }; struct { s8 p3A_s16[0x3A]; s16 f3A_s16; }; } scroll_work_W;
void scr_exit();

extern scroll_work_W scroll_work;
extern void (*scr_main_jmp__38[])(void *);
void ScrollMainMove(void) {
    scr_main_jmp__38[scroll_work.a[0]](scroll_work.a);
}

void ScrollInit(void);
void ScrollInit(void) {
    scroll_work.f4_s32 = 0;
    scroll_work.f8_s32 = 0;
    scroll_work.fC_s32 = 0;
    scroll_work.f34_s16 = -0xC0;
    scroll_work.f36_s16 = 0xC0;
    scroll_work.f38_s16 = 0x20;
    scroll_work.f3A_s16 = 0;
    scroll_work.f0_s8 = 0;
    scroll_work.f1_s8 = 0;
    scroll_work.f2_s8 = 0;
    scroll_work.f3_s8 = 0;
}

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
