/* Host bodies for the palette holes of src/set_29A050.c that are still INCLUDE_ASM (session 66p).
   Weak: once the matching session matches one of these, the game C definition wins.
   Transcribed from asm/nonmatchings/set_29A050/<name>.s; not matched C.
   set_col_00..06 (0x29A9D0..) and calc_col_01..03 stay holes: tests install doubles in
   set_col_tbl / calc_col_tbl. */
#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct { u16 col; s8 set_type; s8 calc_type; } PORT_STATUS_COL;
extern PORT_STATUS_COL status_col_tbl[14];
extern u16 (*set_col_tbl[7])(u16 c, u16 arg);
extern u8 ColorRam[];

/* 0x29A640: return status_col_tbl[st].col (lhu of tbl + st*4). */
__attribute__((weak)) u16 calc_col_00(PLW *wk, s32 st) {
    return status_col_tbl[st].col;
}

/* 0x29A900: d = ColorRam + idx*0x30; d[8] = 1; u16 at d+0x10 = 0; for i = 1..15:
   d16[i] = set_col_tbl[type](src[i], arg), then |= 0x8000 (sh, lhu, ori, sh). */
__attribute__((weak)) void fade_col_set(u16 *src, s32 idx, s32 type, u16 arg) {
    u8 *p = ColorRam + idx * 0x30;
    u16 *d = (u16 *)(p + 0x10);
    u16 (*fn)(u16, u16) = set_col_tbl[type];
    u32 i;

    p[8] = 1;
    d[0] = 0;
    for (i = 1; i < 0x10; i++) {
        d[i] = fn(src[i], arg);
        d[i] |= 0x8000;
    }
}
