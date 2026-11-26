#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK flPS2IopModuleLoad(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 anon_17_003D72A0[];
extern u8 anon_18_003D72C0[];
extern u8 anon_19[];
extern u8 anon_20[];
extern u8 anon_21[];
s32 ps2TamsndModuleInit(void);
s32 ps2TamsndModuleInit(void) {
    flPS2IopModuleLoad((void *)anon_17_003D72A0, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_18_003D72C0, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_19, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_20, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_21, 0, 0, 0);
    return 1;
}
