#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/apiask", unify_bsmem);

INCLUDE_ASM("asm/nonmatchings/apiask", bunsetu_len);

INCLUDE_ASM("asm/nonmatchings/apiask", save_fst_bslen);

INCLUDE_ASM("asm/nonmatchings/apiask", srch_pword);

INCLUDE_ASM("asm/nonmatchings/apiask", pword_list);

INCLUDE_ASM("asm/nonmatchings/apiask", not_bhead);

INCLUDE_ASM("asm/nonmatchings/apiask", is_kuten);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_19_Henkan);

extern void api_funcent(void *);
void apiask_20_PrevKouho(s32 arg0, s32 arg1);
void apiask_20_PrevKouho(s32 arg0, s32 arg1)
{
    s32 args[3];

    args[0] = 0x14;
    args[1] = arg0;
    args[2] = arg1;
    api_funcent(args);
}

void apiask_21_NextKouho(void *arg0, void *arg1);
void apiask_21_NextKouho(void *arg0, void *arg1)
{
    u32 api_args[3];

    api_args[0] = 0x15;
    api_args[1] = (u32)arg0;
    api_args[2] = (u32)arg1;
    api_funcent(api_args);
}

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_24_AllKakutei);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_25_FirstKakutei);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_28_OpenDic);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_33_LongerKouho);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_34_ShorterKouho);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_35_PrevBunsetu);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_36_NextBunsetu);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_37_FirstHenkanToKata);

INCLUDE_ASM("asm/nonmatchings/apiask", apiask_38_FirstHenkanToHira);

s32 kwin_length(void);
s32 kwin_length(void)
{
    return 0x48;
}

INCLUDE_ASM("asm/nonmatchings/apiask", nwin_length);

INCLUDE_ASM("asm/nonmatchings/apiask", init_roman);

INCLUDE_ASM("asm/nonmatchings/apiask", init_edit0);

INCLUDE_ASM("asm/nonmatchings/apiask", trans_roman);

INCLUDE_ASM("asm/nonmatchings/apiask", into_editing);

INCLUDE_ASM("asm/nonmatchings/apiask", roman_makedisp);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Open);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Close);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Read);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Write);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Seek);
