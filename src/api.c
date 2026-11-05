#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/api", api_Rstrconv);

INCLUDE_ASM("asm/nonmatchings/api", api_henkan);

INCLUDE_ASM("asm/nonmatchings/api", get_kouhostr);

INCLUDE_ASM("asm/nonmatchings/api", api_movekh);

INCLUDE_ASM("asm/nonmatchings/api", api_moveblk);

INCLUDE_ASM("asm/nonmatchings/api", api_allfix);

INCLUDE_ASM("asm/nonmatchings/api", api_select);

INCLUDE_ASM("asm/nonmatchings/api", api_dicopen);

INCLUDE_ASM("asm/nonmatchings/api", api_dicclose);

INCLUDE_ASM("asm/nonmatchings/api", api_touroku);

INCLUDE_ASM("asm/nonmatchings/api", syn_2to3);

INCLUDE_ASM("asm/nonmatchings/api", apis_dicname);

INCLUDE_ASM("asm/nonmatchings/api", api_khlong);

INCLUDE_ASM("asm/nonmatchings/api", api_khshort);

INCLUDE_ASM("asm/nonmatchings/api", api_backbunsetu);

INCLUDE_ASM("asm/nonmatchings/api", api_nextbunsetu);

INCLUDE_ASM("asm/nonmatchings/api", api_khhenkan);

s32 api_none(void);
s32 api_none(void)
{
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/api", first_kouho);

INCLUDE_ASM("asm/nonmatchings/api", init_kouho);

INCLUDE_ASM("asm/nonmatchings/api", all_kouho);

INCLUDE_ASM("asm/nonmatchings/api", get_kouholist);
