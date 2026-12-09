#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s32 flpad_io_map[];
void padconf_setup_depth(u8 *depth, u8 value, s32 sw);
void padconf_setup_depth(u8 *depth, u8 value, s32 sw) {
    s32 i;
    s32 *map;

    map = flpad_io_map;
    for (i = 0; i < 0x10; i++, map++) {
        if (sw & *map) {
            if (depth[i] < value) {
                depth[i] = value;
            }
            sw ^= *map;
            if (sw == 0) {
                break;
            }
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s32 unk_4;
    f32 dir;
} FLPAD_STICK;
double atan2(double, double);
void flupdate_pad_stick_dir(FLPAD_STICK *stick);
void flupdate_pad_stick_dir(FLPAD_STICK *stick) {
    f32 dir;

    if (stick->y + stick->x == 0) {
        dir = 0.0f;
    } else {
        dir = atan2(stick->y, stick->x);
        if (dir < 0.0f) {
            dir += 6.2831855f;
        }
    }
    stick->dir = dir;
}

void flupdate_pad_button_data(s32 arg0, s32 arg1);
void flupdate_pad_button_data(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_a1_2;

    M2C_FIELD(arg0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    temp_a1 = M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (temp_a1 & (M2C_FIELD(arg0, s32 *, 0xC) ^ temp_a1));
    temp_a1_2 = M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (temp_a1_2 & (temp_a1_2 ^ M2C_FIELD(arg0, s32 *, 8)));
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) | M2C_FIELD(arg0, s32 *, 0x14));
}

typedef union {
    u8 cnt;
    s16 work;
} FLPAD_ON;
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 sw;
    u8 unk_C[0x3C];
    FLPAD_ON on[0x18];
} FLPAD_WORK;
extern s32 flpad_io_map[];
void flupdate_pad_on_cnt(FLPAD_WORK *pad);
void flupdate_pad_on_cnt(FLPAD_WORK *pad) {
    s16 i;

    for (i = 0; i < 0x18; i++) {
        if (pad->sw & flpad_io_map[i]) {
            if (pad->on[i].cnt != 0xFF) {
                pad->on[i].cnt++;
            }
        } else {
            pad->on[i].work = 0;
        }
    }
}

M2C_UNK tarPADFixedAnalogSelectSwitch();
void mlPADFixedAnalogSelectSwitch(void);
void mlPADFixedAnalogSelectSwitch(void) {
    tarPADFixedAnalogSelectSwitch();
}

M2C_UNK flPS2IopModuleLoad(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 anon_17[];
extern u8 anon_18[];
s32 ps2McModuleInit(void);
s32 ps2McModuleInit(void) {
    flPS2IopModuleLoad((void *)anon_17, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_18, 0, 0, 0);
    return 1;
}

extern s32 Ps2_card_work[];
extern u8 Ps2_slot_work[];
M2C_UNK flMemset(s32 *, M2C_UNK, M2C_UNK);
s32 sceMcInit();
s32 ps2McInit(void);
s32 ps2McInit(void) {
    s32 var_s0;
    u8 *var_s1;

    do {

    } while (sceMcInit() == -0x65);
    flMemset(Ps2_card_work, 0, 0x64);
    var_s1 = Ps2_slot_work;
    var_s0 = 0;
    do {
        flMemset((s32 *) var_s1, 0, 0xC);
        var_s0 += 1;
        var_s1 += 0xC;
    } while (var_s0 < 2);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flupdate", ps2McSync);
