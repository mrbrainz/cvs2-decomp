#include "common.h"
#include "plw.h"
s32 flMISCGetSerialID();
#include "m2c.h"
extern s32 acr_timer;
s32 flMISCGetMicroSecond();

s32 flMISCGetSerialID(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0x50;
    M2C_FIELD(arg0, s8 *, 1) = 0x32;
    M2C_FIELD(arg0, s8 *, 2) = 0;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/vib", flMISCGetDate);

s32 flMISCGetTimeOfDay();
s32 flMISCGetTimeOfDay(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = M2C_FIELD(arg0, s32 *, 4) = (s32) acr_timer;
    return 0;
}

s32 flMISCGetMicroSecond(void) {
    return acr_timer;
}

INCLUDE_ASM("asm/nonmatchings/vib", vib_connect_ck);

INCLUDE_ASM("asm/nonmatchings/vib", Vib_init);

INCLUDE_ASM("asm/nonmatchings/vib", Vib_req);

INCLUDE_ASM("asm/nonmatchings/vib", Vib_stop);

INCLUDE_ASM("asm/nonmatchings/vib", Vib_execute);
