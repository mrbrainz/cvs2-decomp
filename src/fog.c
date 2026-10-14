#include "common.h"
#include "plw.h"
void FontPutSysExit();
void FontPutSys();

INCLUDE_ASM("asm/nonmatchings/fog", fog_table_set);

INCLUDE_ASM("asm/nonmatchings/fog", fog_enable_set);

void FontPutSys(void) {

}

INCLUDE_ASM("asm/nonmatchings/fog", FontPutSysStart);

void FontPutSysExit(void) {

}

INCLUDE_ASM("asm/nonmatchings/fog", FontPut);
