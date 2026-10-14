#include "common.h"
#include "plw.h"

void init_exit();
void init_exit(void) {
    Sys->unk_030 = 0x40;
    Sys->unk_000[0] = 1;
    Sys->unk_000[1] = 0;
    Sys->unk_000[2] = 0;
}
