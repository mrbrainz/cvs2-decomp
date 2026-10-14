#include "common.h"
#include "plw.h"
s32 Dcon_Work_Init();
void net_vs_room_obj_init();

void net_vs_room_obj_init(void) {
    Dcon_Work_Init();
}

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj01_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj02_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj03_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj04_mv);

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj05_mv);
