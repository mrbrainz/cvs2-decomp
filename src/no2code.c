#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 no2code(s32 arg0, u8 *arg1);
s32 no2code(s32 arg0, u8 *arg1) {
    u8 sp8[8];
    s32 var_a2;
    s8 var_a3;
    u8 *var_a1;
    u8 *var_t0;
    u8 *var_t1;

    var_a1 = arg1;
    var_t1 = sp8;
    var_a2 = 0;
    var_a3 = 0;
    for (var_t0 = var_t1; var_a3 < 8; var_a3++) {
        *var_t0 = *(s8 *)(arg0 + var_a3) + 0x20;
        var_t0 += 1;
    }
    for (var_a3 = 0; var_a3 < 8; var_a3++) {
        *var_a1 = *var_t1;
        if (*var_t1 == 0x5E) {
            var_a1 += 1;
            *var_a1 = 0x59;
        }
        if (*(s8 *)(arg0 + var_a3) == 0) {
            var_a2 += 1;
        } else {
            var_a2 = 0;
        }
        var_a1 += 1;
        var_t1 += 1;
    }
    *var_a1 = 0;
    return 8 - var_a2;
}

s32 no2code2(s32 arg0, u8 *arg1);
s32 no2code2(s32 arg0, u8 *arg1) {
    u8 sp8[8];
    s32 var_a2;
    s8 var_a3;
    u8 *var_a1;
    u8 *var_t0;
    u8 *var_t1;

    var_a1 = arg1;
    var_t1 = sp8;
    var_a2 = 0;
    var_a3 = 0;
    for (var_t0 = var_t1; var_a3 < 8; var_a3++) {
        *var_t0 = *(s8 *)(arg0 + var_a3) + 0x20;
        var_t0 += 1;
    }
    for (var_a3 = 0; var_a3 < 8; var_a3++) {
        *var_a1 = *var_t1;
        if (*(s8 *)(arg0 + var_a3) == 0) {
            var_a2 += 1;
        } else {
            var_a2 = 0;
        }
        var_a1 += 1;
        var_t1 += 1;
    }
    *var_a1 = 0;
    return 8 - var_a2;
}

void no2codeOne(s32 arg0, s8 *arg1);
void no2codeOne(s32 arg0, s8 *arg1) {
    s8 *var_a1;
    s32 temp_v1;

    var_a1 = arg1;
    temp_v1 = arg0 + 0x20;
    *var_a1 = temp_v1;
    if ((temp_v1 & 0xFF) == 0x5E) {
        var_a1 += 1;
        *var_a1 = 0x59;
    }
    M2C_FIELD(var_a1, s8 *, 1) = 0;
}

s8 SelCharcode(s32 arg0, s8 arg1);
s8 SelCharcode(s32 arg0, s8 arg1) {
    if (arg0 == 0) {
        arg1 = (arg1 + 1) % 91;
        if (arg1 == 60) {
            arg1++;
        }
    } else {
        arg1 = (arg1 + 90) % 91;
        if (arg1 == 60) {
            arg1--;
        }
    }
    return arg1;
}

extern u8 PlayerName[48][8];
extern u8 player_name_init_tbl[0x30][8];
void EndingNameSet(PLW *wk, s32 pl);
void EndingNameSet(PLW *wk, s32 pl) {
    s8 buf[32];
    s32 idx;
    s8 *name;
    s8 n;
    s8 i;
    s8 c;
    s8 k;
    s32 v;
    s32 d;
    s32 cnt;

    idx = wk->owner->unk_518[pl + 4];
    if (wk->owner->unk_518[pl + 8] > 7) {
        name = (s8 *)PlayerName[(s8)idx];
    } else {
        name = (s8 *)player_name_init_tbl[(s8)idx];
    }
    n = no2code((s32)name, (u8 *)buf);
    name = buf;
    if (n <= wk->unk_023) {
        wk->disp_on = 0;
        return;
    }
    wk->disp_on = 1;
    cnt = wk->unk_023;
    if (cnt != 0) {
        for (i = 0; i < (s8)cnt; i++) {
            if (*name == 0x5E) {
                name++;
            }
            name++;
        }
    }
    v = *name;
    if (v == 0x5E) {
        k = name[1];
        d = (s8)(k + 0x3C);
        if (k == 0x5A) {
            d = 0x5C;
        }
        if (k == 0x59) {
            d = 0x5E;
        }
        v = d;
    }
    v -= 0x20;
    M2C_FIELD(wk, f32 *, 0x100) = (f32)((s8)v & 0xF) / 16.0f;
    M2C_FIELD(wk, f32 *, 0x104) = (f32)((s8)v >> 4) / 16.0f;
}

extern char anon_201_003E2040[];
extern char *editname_slang_tbl[0x36];
extern u8 player_name_init_tbl[0x30][8];
void EditNameSlangCheck(s32 arg0, s8 arg1);
void EditNameSlangCheck(s32 arg0, s8 arg1) {
    char buf[0x20];
    s32 i;
    s32 n;
    char *p;
    u32 k;

    buf[no2code2(arg0, (u8 *)buf)] = 0;
    for (i = 0; buf[i] != 0; i++) {
        if (buf[i] == ' ') {
            for (n = i; buf[n] != 0; n++) {
                buf[n] = buf[n + 1];
            }
            i--;
        }
    }
    if (buf[0] == 0) {
        memcpy((void *)arg0, player_name_init_tbl[arg1], 8);
        return;
    }
    goto test;
body:
    for (; buf[n] != 0; n++) {
        buf[n] = buf[n + 1];
    }
test:
    n = strcspn(buf, anon_201_003E2040);
    if (n != strlen(buf)) goto body;
    if (buf[0] != 0) {
        p = buf;
        for (k = 0; k < strlen(buf); k++) {
            if (*p >= 0x61 && *p < 0x7B) {
                *p -= 0x20;
            }
            p++;
        }
        for (i = 0; i < 0x36; i++) {
            if (strcmp(buf, editname_slang_tbl[i]) == 0) {
                memcpy((void *)arg0, player_name_init_tbl[arg1], 8);
                return;
            }
        }
    }
}
