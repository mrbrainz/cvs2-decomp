#include "common.h"
#include "plw.h"
#include "m2c.h"

extern char anon_239_003E0650[];
s32 plReport(char *fmt, ...);
s32 plVertexGetSize(s32 *arg0);
s32 plVertexGetSize(s32 *arg0) {
    s32 size;
    s32 flag;

    size = 0;
    flag = arg0[0];
    if (flag & 1) {
        size += 0xC;
    }
    if (flag & 4) {
        size += 0xC;
    }
    if (flag & 0x20) {
        size += 4;
    }
    if (flag & 0x10) {
        size += 8;
    }
    if (flag & 0x80) {
        size += 0x10;
    }
    switch (flag & 0xF00) {
    case 0x200:
    case 0x100:
        size += 4;
        break;
    }
    if (flag & 8) {
        plReport(anon_239_003E0650);
        return 0;
    }
    size *= arg0[2];
    return size;
}
