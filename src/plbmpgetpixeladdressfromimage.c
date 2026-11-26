#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s8 anon_73_003C21C0[];
s32 plBMPGetPixelAddressFromImage(s32 arg0);
s32 plBMPGetPixelAddressFromImage(s32 arg0) {
    if (M2C_FIELD(arg0, u16 *, 0) != 0x4D42) {
        plReport(anon_73_003C21C0);
        return 0;
    }
    return arg0 + (M2C_FIELD(arg0, u16 *, 0xA) | (M2C_FIELD(arg0, u16 *, 0xC) << 0x10));
}
