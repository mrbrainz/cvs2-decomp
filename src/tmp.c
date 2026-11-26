#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/tmp", upd_record);

INCLUDE_ASM("asm/nonmatchings/tmp", tmp_touroku);

INCLUDE_ASM("asm/nonmatchings/tmp", tmp_snssyn);

INCLUDE_ASM("asm/nonmatchings/tmp", tmp_getsyn);

INCLUDE_ASM("asm/nonmatchings/tmp", shift_temp);

extern u8 temp_updated;
void update_nowtmp(void);
void update_nowtmp(void) {
    temp_updated = 1;
}

INCLUDE_ASM("asm/nonmatchings/tmp", setkbuflen);

INCLUDE_ASM("asm/nonmatchings/tmp", setkbuf);

INCLUDE_ASM("asm/nonmatchings/tmp", getkbuflen);

INCLUDE_ASM("asm/nonmatchings/tmp", getkbuf);

INCLUDE_ASM("asm/nonmatchings/tmp", iskanji);

INCLUDE_ASM("asm/nonmatchings/tmp", api_funcent);
