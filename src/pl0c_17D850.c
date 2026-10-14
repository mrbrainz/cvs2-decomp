#include "common.h"
#include "plw.h"
s32 Push_work();
void pl0c_eff_erase();

INCLUDE_ASM("asm/nonmatchings/pl0c_17D850", type_0000);

INCLUDE_ASM("asm/nonmatchings/pl0c_17D850", pl0c_eff_die);

void pl0c_eff_erase(PLW *wk) {
    Push_work();
}
