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

s32 is_kuten(u8 arg0);
s32 is_kuten(u8 arg0) {
    if (arg0 >= 0xA0) {
        return 0;
    }
    switch (arg0) {
    case 0x20:
    case 0x21:
    case 0x2C:
    case 0x2E:
    case 0x3A:
    case 0x3B:
    case 0x3F:
    case 0x98:
    case 0x9B:
    case 0x9C:
        return 1;
    default:
        return 0;
    }
    return 0;
}

extern s32 api_funcent(void *);
s32 apiask_19_Henkan(s32 arg0, s32 arg1, s32 arg2);
s32 apiask_19_Henkan(s32 arg0, s32 arg1, s32 arg2) {
    s32 args[4];

    args[0] = 0x13;
    args[1] = arg0;
    args[2] = arg1;
    args[3] = arg2;
    return api_funcent(args);
}

s32 apiask_20_PrevKouho(s32 arg0, s32 arg1);
s32 apiask_20_PrevKouho(s32 arg0, s32 arg1)
{
    s32 args[3];

    args[0] = 0x14;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_21_NextKouho(void *arg0, void *arg1);
s32 apiask_21_NextKouho(void *arg0, void *arg1)
{
    u32 api_args[3];

    api_args[0] = 0x15;
    api_args[1] = (u32)arg0;
    api_args[2] = (u32)arg1;
    return api_funcent(api_args);
}

s32 apiask_24_AllKakutei(s32 arg0);
s32 apiask_24_AllKakutei(s32 arg0) {
    s32 args[2];

    args[0] = 0x18;
    args[1] = arg0;
    return api_funcent(args);
}

s32 apiask_25_FirstKakutei(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 apiask_25_FirstKakutei(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 args[6];

    args[0] = 0x19;
    args[1] = arg0;
    args[2] = arg1;
    args[3] = arg2;
    args[4] = arg3;
    args[5] = arg4;
    return api_funcent(args);
}

s32 apiask_28_OpenDic(void);
s32 apiask_28_OpenDic(void) {
    s32 sp1C;

    sp1C = 0x1C;
    return api_funcent(&sp1C);
}

s32 apiask_33_LongerKouho(s32 arg0, s32 arg1);
s32 apiask_33_LongerKouho(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x21;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_34_ShorterKouho(s32 arg0, s32 arg1);
s32 apiask_34_ShorterKouho(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x22;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_35_PrevBunsetu(s32 arg0, s32 arg1);
s32 apiask_35_PrevBunsetu(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x23;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_36_NextBunsetu(s32 arg0, s32 arg1);
s32 apiask_36_NextBunsetu(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x24;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_37_FirstHenkanToKata(s32 arg0, s32 arg1);
s32 apiask_37_FirstHenkanToKata(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x25;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_38_FirstHenkanToHira(s32 arg0, s32 arg1);
s32 apiask_38_FirstHenkanToHira(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x26;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 kwin_length(void);
s32 kwin_length(void)
{
    return 0x48;
}

s32 nwin_length(void);
s32 nwin_length(void) {
    return 0x48;
}

extern void *ekana_buf;
extern u8 kana_buf[];
extern void *pkana_buf;
extern void *e_ustr;
extern u8 kana_ustr[];
extern void *p_ustr;
extern void *cinpc_buf;
extern void *einpc_buf;
extern u8 inpc_buf[];
extern void *pinpc_buf;
extern void *qinpc_buf;
void init_roman(void);
void init_roman(void) {
    pinpc_buf = qinpc_buf = cinpc_buf = einpc_buf = inpc_buf;
    pkana_buf = ekana_buf = kana_buf;
    kana_len = 0;
    p_ustr = e_ustr = kana_ustr;
}

M2C_UNK free_hchar(M2C_UNK, M2C_UNK, M2C_UNK);
void init_roman(void);
void init_edit0(void);
void init_edit0(void) {
    init_roman();
    free_hchar(0, 0x50, 0);
    clear_prevwd();
}

INCLUDE_ASM("asm/nonmatchings/apiask", trans_roman);

extern s32 kana_buf_size;
extern s32 learn_on;
s32 dic_getgaku(void);
void init_univmem(void);
void init_hchar(void);
void into_editing(s32 arg0);
void into_editing(s32 arg0) {
    learn_on = dic_getgaku();
    init_univmem();
    init_hchar();
    init_edit0();
    if (arg0 == 1) {
        kana_buf_size = (nwin_length() - 1) / 2;
        im_state = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/apiask", roman_makedisp);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Open);

s32 FAskRom_Close(void);
s32 FAskRom_Close(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Read);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Write);

INCLUDE_ASM("asm/nonmatchings/apiask", FAskRom_Seek);
