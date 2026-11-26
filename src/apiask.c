#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 hchar[];
void unify_bsmem(s32 arg0, s32 arg1);
void unify_bsmem(s32 arg0, s32 arg1) {
    void **var_s1;
    u8 *temp_v1;
    u8 *var_a0;

    temp_v1 = hchar + (arg0 * 0x1C);
    var_a0 = M2C_FIELD(temp_v1, void **, 8);
    var_s1 = (void *) (temp_v1 + 8);
    if (var_a0 != 0) {
        do {
            if (M2C_FIELD(var_a0, s16 *, 0) == arg1) {
                var_s1 = (void *) (var_a0 + 0xC);
            } else {
                *var_s1 = M2C_FIELD(var_a0, void **, 0xC);
                free_mem((s32) var_a0);
            }
            var_a0 = *var_s1;
        } while (var_a0 != 0);
    }
}

extern s32 kana_len;
extern u8 hchar[];
extern s32 im_state;
s32 bunsetu_len(s32 arg0);
s32 bunsetu_len(s32 arg0) {
    void *temp_a0;

    if (arg0 >= kana_len) {
        return 0;
    }
    temp_a0 = hchar + (arg0 * 0x1C);
    if ((im_state == 2) && (M2C_FIELD(temp_a0, s8 *, 0x14) == 0)) {
        return 0;
    }
    return (s32) M2C_FIELD(temp_a0, s8 *, 0x15);
}

extern u8 hchar[];
void save_fst_bslen(s32 arg0);
void save_fst_bslen(s32 arg0) {
    struct { s8 p[0x16]; s8 v; } *fa_temp_a0_16;
    void *temp_a0;

    temp_a0 = hchar + (arg0 * 0x1C);

    fa_temp_a0_16 = (void *)temp_a0;
    if ((fa_temp_a0_16->v == 0) && (M2C_FIELD(temp_a0, s8 *, 0x14) != 0)) {
        fa_temp_a0_16->v = (s8) M2C_FIELD(temp_a0, s8 *, 0x15);
    }
}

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

void apiask_28_OpenDic(void);
void apiask_28_OpenDic(void) {
    s32 sp1C;

    sp1C = 0x1C;
    api_funcent(&sp1C);
}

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

s32 nwin_length(void);
s32 nwin_length(void) {
    return 0x48;
}

INCLUDE_ASM("asm/nonmatchings/apiask", init_roman);

M2C_UNK free_hchar(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK init_roman();
void init_edit0(void);
void init_edit0(void) {
    init_roman();
    free_hchar(0, 0x50, 0);
    clear_prevwd();
}

INCLUDE_ASM("asm/nonmatchings/apiask", trans_roman);

INCLUDE_ASM("asm/nonmatchings/apiask", into_editing);

INCLUDE_ASM("asm/nonmatchings/apiask", roman_makedisp);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Open);

s32 FAskRom_Close(void);
s32 FAskRom_Close(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Read);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Write);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Seek);
