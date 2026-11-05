#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 _dpfge();
s32 dpcmp();
s32 _dpflt();

s32 __floatdidf(s64);
M2C_UNK dpadd(s32, s32);
void _d_ulltod(s64 arg0);
void _d_ulltod(s64 arg0) {
    s32 temp_v0;

    if (arg0 > 0) {
        __floatdidf(arg0);
        return;
    }
    temp_v0 = __floatdidf(((u64) arg0 >> 1) | (arg0 & 1));
    dpadd(temp_v0, temp_v0);
}

void _d_utod(u32 arg0);
void _d_utod(u32 arg0) { _d_ulltod(arg0); }

s32 _dpflt(void) {
    return dpcmp() < 0;
}

s32 _dpfle();
s32 _dpfle(void) {
    return dpcmp() <= 0;
}

s32 _dpfge(void) {
    return dpcmp() >= 0;
}
