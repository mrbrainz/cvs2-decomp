#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK SdrSendReq();
s32 ps2TamsndControll(void);
s32 ps2TamsndControll(void) {
    SdrSendReq();
    return 1;
}

M2C_UNK flPS2IopModuleLoad(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 anon_17_003D7340[];
s32 ps2CriadxModuleInit(void);
s32 ps2CriadxModuleInit(void) {
    flPS2IopModuleLoad((void *)anon_17_003D7340, 0, 0, 0);
    return 1;
}
