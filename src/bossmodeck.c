#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/bossmodeck", BossModeCk);

extern void (*MainInitJmpTbl__38[2])();
void MainInit();
void MainInit(void) {
    MainInitJmpTbl__38[Sys->unk_000[1]]();
}
