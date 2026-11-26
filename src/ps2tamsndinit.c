#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK SdrGetStateSend(M2C_UNK, M2C_UNK);
M2C_UNK SdrInit();
M2C_UNK SdrSendReq(M2C_UNK);
extern u8 tsb2[];
s32 ps2TamsndInit(void);
s32 ps2TamsndInit(void) {
    SdrInit();
    SdrGetStateSend(0x10, 0x800);
    SdrSendReq(0);
    memset((s32) (void *)tsb2, 0, 0x800);
    return 1;
}
