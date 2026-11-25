#include "common.h"
#include "plw.h"
#include "m2c.h"

extern CS_OPTION_WORK CS_Option_Work;
extern u16 Psw[];
void BossModeCk(void *arg0);
void BossModeCk(void *arg0) {
    if ((CS_Option_Work.unk_40[0x10] != 0) && ((*(Psw + (M2C_FIELD(arg0, s8 *, 0x548) * 0xA)) & 0x770) == 0x300)) {
        M2C_FIELD(arg0, s8 *, 0x51A) = 1;
    }
    if (Sys->unk_03B[0xB] != 0) {
        M2C_FIELD(arg0, s8 *, 0x51A) = 0;
    }
}

extern void (*MainInitJmpTbl__38[2])();
void MainInit();
void MainInit(void) {
    MainInitJmpTbl__38[Sys->unk_000[1]]();
}
