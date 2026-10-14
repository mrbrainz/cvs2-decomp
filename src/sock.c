#include "common.h"

INCLUDE_ASM("asm/nonmatchings/sock", gethostbyname_ps2_0);

INCLUDE_ASM("asm/nonmatchings/sock", gethostbyname_ps2_1);

INCLUDE_ASM("asm/nonmatchings/sock", connect_ps2);

INCLUDE_ASM("asm/nonmatchings/sock", select_ps2);

INCLUDE_ASM("asm/nonmatchings/sock", sock_close);

INCLUDE_ASM("asm/nonmatchings/sock", sock_read);

INCLUDE_ASM("asm/nonmatchings/sock", sock_write);

INCLUDE_ASM("asm/nonmatchings/sock", AT_init);

INCLUDE_ASM("asm/nonmatchings/sock", AT_disp);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppInitialize);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppTerminate);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppSetDns);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppGetDns);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppOpen);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppClose);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppGetStatus);
