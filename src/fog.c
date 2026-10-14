#include "common.h"
#include "plw.h"
#include "m2c.h"
void FontPutSysExit();
void FontPutSys();

INCLUDE_ASM("asm/nonmatchings/fog", fog_table_set);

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
