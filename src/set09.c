#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/set09", ef_explosion_set);

INCLUDE_ASM("asm/nonmatchings/set09", ef_work_comn);

INCLUDE_ASM("asm/nonmatchings/set09", set09_mv);

extern u8 model_work[];
static void set09_char_set();
static void set09_char_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0xB8) = arg1;
    M2C_FIELD(arg0, s8 *, 0x90) = (s8) M2C_FIELD(arg1, s8 *, 0);
    M2C_FIELD(arg0, s8 *, 0x91) = (s8) M2C_FIELD(arg1, s8 *, 1);
    M2C_FIELD(arg0, s16 *, 0x92) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x88) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x20);
}

static s32 set09_char_move(void *arg0);
static s32 set09_char_move(void *arg0) {
    s8 *p = M2C_FIELD(arg0, s8 **, 0xB8);
    s32 r = 0;

    if ((s8)--M2C_FIELD(arg0, s8 *, 0x90) == 0 && (r = (s8)(M2C_FIELD(arg0, s8 *, 0x91) & 0x80)) == 0) {
        set09_char_set(arg0, p + 4);
    }
    return r;
}
