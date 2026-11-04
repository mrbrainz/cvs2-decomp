#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/dm15", count_byte_kana_buf);

INCLUDE_ASM("asm/nonmatchings/dm15", TitleLogoDispInit);

INCLUDE_ASM("asm/nonmatchings/dm15", TitleLogoCamMove);

void dm15_00_00();
extern u8 model_work[];
extern u8 dm15_00_data[];
void dm15_00_set(PLW *wk);
void dm15_00_set(PLW *wk) {
    s32 var_s0;
    u8 *var_s1;
    void *var_v0;

    var_s1 = dm15_00_data;
    var_s0 = 0;
loop_1:
    if (var_s1[7] == 0) {
        var_v0 = (void *) (Pull_work(0, 1, 1));
        if (var_v0 == 0) {
            return;
        }
    } else {
        var_v0 = (void *) (Pull_work(0, 0, 1));
        if (var_v0 == 0) {
            return;
        }
    }
    M2C_FIELD(var_v0, void (**)(PLW *), 0x10) = dm15_00_00;
    var_s0 += 1;
    M2C_FIELD(var_v0, u8 *, 0x22) = var_s1[0];
    M2C_FIELD(var_v0, s16 *, 0x88) = (s16) (s8) M2C_FIELD(var_v0, u8 *, 0x22);
    M2C_FIELD(var_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    M2C_FIELD(var_v0, u8 *, 0x20) = var_s1[1];
    M2C_FIELD(var_v0, u8 *, 0x21) = var_s1[2];
    M2C_FIELD(var_v0, u8 *, 0x23) = var_s1[3];
    M2C_FIELD(var_v0, u8 *, 1) = var_s1[4];
    M2C_FIELD(var_v0, s32 *, 0x90) = (s32) var_s1[5];
    M2C_FIELD(var_v0, s32 *, 0x94) = (s32) var_s1[6];
    M2C_FIELD(var_v0, s32 *, 0x98) = (s32) var_s1[7];
    var_s1 += 8;
    if (var_s0 < 8) {
        goto loop_1;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm15", dm15_00_00);
