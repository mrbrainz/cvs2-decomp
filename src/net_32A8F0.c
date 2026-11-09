#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Dcon_Work_Init();
void net_vs_room_obj_init();

void net_vs_room_obj_init(void) {
    Dcon_Work_Init();
}

void tk_eff_dummy();
extern s32 net_vs_room_obj01_mv[];
extern s32 net_vs_room_obj02_mv[];
extern s32 net_vs_room_obj03_mv[];
extern s32 net_vs_room_obj04_mv[];
extern s32 net_vs_room_obj05_mv[];
void net_vs_room_obj(void);
void net_vs_room_obj(void) {
    s32 var_s0;

    tk_bg_set();
    tk_eff_set(1, 0x10, (void *)net_vs_room_obj03_mv);
    tk_eff_set(1, 0xA0, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0x1A, (void *)net_vs_room_obj01_mv);
    tk_eff_set(1, 0x38, (void *)net_vs_room_obj02_mv);
    tk_eff_set(1, 0x3D, (void *)net_vs_room_obj04_mv);
    var_s0 = 0;
    do {
        M2C_FIELD(tk_eff_set(1, 0x3C, (void *)net_vs_room_obj05_mv), s8 *, 0x8C) = var_s0;
        var_s0 += 1;
    } while (var_s0 < 5);
    net_time_disp();
}

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj01_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj02_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj03_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj04_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj05_mv);
