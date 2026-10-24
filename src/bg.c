#include "common.h"
#include "plw.h"

extern s32 bg_type;
extern u8 bg_color_tbl[];
s32 bg_set();
s32 bg_set(s32 arg0) {
    bg_type = arg0;
    return flSetRenderState(0x14, *(s32 *)(bg_color_tbl + (arg0 * 4)));
}
