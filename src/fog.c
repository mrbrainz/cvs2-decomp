#include "common.h"
#include "plw.h"
#include "m2c.h"
void FontPutSysExit();
void FontPutSys();

typedef struct { s32 unk0; s32 count; s32 unk8; s32 unkC; f32 tbl[0x81]; } FogW;
extern FogW fog_w;
void fog_table_set(void);
void fog_table_set(void) {
    s32 i;
    u8 *p = (u8 *)&fog_w;

    for (i = 0; i < fog_w.count; i++) {
        *(f32 *)(p + 0x10) = 1.0f - (f32)i / (f32)fog_w.count;
        p += 4;
    }
    for (; i < 0x81; i++) {
        fog_w.tbl[i] = 0.0f;
    }
}

INCLUDE_ASM("asm/nonmatchings/fog", fog_enable_set);

void FontPutSys(void) {

}

M2C_UNK camera_set_on_cockpit_grid();
M2C_UNK cpSetTrnslMode(M2C_UNK, M2C_UNK);
M2C_UNK draw_bilinear_set(M2C_UNK);
M2C_UNK flClear(M2C_UNK, M2C_UNK);
void FontPutSysStart();
void FontPutSysStart(void) {
    camera_set_on_cockpit_grid();
    draw_bilinear_set(0);
    cpSetTrnslMode(4, 5);
    flClear(0, 0);
}

void FontPutSysExit(void) {

}

INCLUDE_ASM("asm/nonmatchings/fog", FontPut);
