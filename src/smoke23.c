#include "common.h"
#include "plw.h"
#include "m2c.h"

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 smoke23_move[];
void efct23_smoke_set();
void efct23_smoke_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)smoke23_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/smoke23", smoke23_move);

INCLUDE_ASM("asm/nonmatchings/smoke23", smoke23_int);

INCLUDE_ASM("asm/nonmatchings/smoke23", smoke23_mov);
