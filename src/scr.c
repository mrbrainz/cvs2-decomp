#include "common.h"
#include "plw.h"
void scr_exit();

INCLUDE_ASM("asm/nonmatchings/scr", ScrollMainMove);

INCLUDE_ASM("asm/nonmatchings/scr", ScrollInit);

INCLUDE_ASM("asm/nonmatchings/scr", scr_init);

INCLUDE_ASM("asm/nonmatchings/scr", scr_main);

void scr_exit(void) {

}
