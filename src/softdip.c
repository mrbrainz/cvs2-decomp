#include "common.h"

extern u8 SD[];
void softdip_init(void) {
    s32 i;
    u8 *p;
    p = SD;
    i = 0;
    do {
        i += 2;
        p[0] = 0;
        p[1] = 0;
        p += 2;
    } while (i < 0x38);
}
