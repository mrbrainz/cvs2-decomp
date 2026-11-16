#include "common.h"
#include "plw.h"
#include "m2c.h"
extern union { u8 v_u8[0x200 / 1]; u16 v_u16[0x200 / 2]; } asc2jis;


u16 to_zenkaku(s32 arg0);
u16 to_zenkaku(s32 arg0) {
    u16 var_v0;
    u32 temp;

    var_v0 = (((s16 *)asc2jis.v_u8)[(arg0 & 0xFF)]);
    temp = (u16)arg0;
    if (((var_v0 & 0xFF00) == 0x2500) && !(temp & 0x100)) {
        var_v0 = ((var_v0 & 0xFF) | 0x2400) & 0xFFFF;
    }
    return var_v0;
}

extern u8 spec_key__13[];
extern u16 spec_tran__14[];
u16 to_zenkaku_spec(s32 arg0);
u16 to_zenkaku_spec(s32 arg0) {
    u8 *p;
    u16 *q;
    u8 k = arg0 & 0xFF;
    p = spec_key__13;
    q = spec_tran__14;
    while (*p != 0) {
        if ((*p & 0xFF) == k) {
            u16 v = *q;
            if (((v & 0xFF00) == 0x2500) && !((u16)arg0 & 0x100)) {
                return ((v & 0xFF) | 0x2400) & 0xFFFF;
            }
            return v;
        }
        p++;
        q++;
    }
    return 0;
}

s32 ext_jis(s32 arg0, s16 arg1);
s32 ext_jis(s32 arg0, s16 arg1) {
    return ((arg0 & 0xFF) | ((arg1 & 0x100) + 0x2400)) & 0xFFFF;
}

s32 to_ucode(s32);
s32 to_hankaku(u8 *arg0, s32 arg1);
s32 to_hankaku(u8 *arg0, s32 arg1) {
    s32 var_a1;
    u16 temp_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    u16 temp_v1_3;

    var_a1 = arg1;
    temp_a0 = var_a1 & 0xFFFF;
    temp_v1 = temp_a0 & 0xFF00;
    switch (temp_v1) {
    case 0x2300:
    case 0x0:
        *arg0 = temp_a0;
        return 1;
    case 0x2500:
        var_a1 = (u16)(var_a1 & 0x24FF);
    case 0x2400:
    case 0x2100:
        temp_v1_2 = to_ucode(var_a1) & 0xFF;
        if (temp_v1_2 < 0x98 || temp_v1_2 >= 0xF7) {
            *arg0 = temp_v1_2;
            return 1;
        }
        temp_v1_3 = asc2jis.v_u16[0x78 + temp_v1_2];
        *arg0 = temp_v1_3;
        if (temp_v1_3 & 0x8000) {
            arg0[1] = 0xDE;
            return 2;
        }
        if (temp_v1_3 & 0x4000) {
            arg0[1] = 0xDF;
            return 2;
        }
        return 1;
    default:
        *arg0 = 0x20;
        return 1;
    }
}
