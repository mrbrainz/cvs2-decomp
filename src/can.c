#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 ask_sjis2jis(s32);
s32 is_shift();
s32 to_hankaku(u8 *, s32);
extern u8 rmtype[];
s32 can_daku(s32 arg0);
s32 can_daku(s32 arg0) {
    u32 sp2C;
    s32 var_s0;

    var_s0 = arg0;
    if (is_shift() != 0) {
        var_s0 = ask_sjis2jis(var_s0) & 0xFFFF;
    }
    if (to_hankaku((u8 *)&sp2C, var_s0) != 1) {
        return 0;
    }
    return (rmtype[(u8)sp2C] & 0xF) == 0xA;
}

extern u8 rmtype[];
s32 can_handaku(s32 arg0);
s32 can_handaku(s32 arg0) {
    u32 sp2C;
    s32 var_s0;

    var_s0 = arg0;
    if (is_shift() != 0) {
        var_s0 = ask_sjis2jis(var_s0) & 0xFFFF;
    }
    if (to_hankaku((u8 *)&sp2C, var_s0) != 1) {
        return 0;
    }
    return (rmtype[(u8)sp2C] & 0xF) == 0xB;
}

typedef struct {
    u16 code;
    u8 val;
    u8 pad;
} BToU;
extern BToU btoudata[];
extern BToU D_003BC614[];
u8 srch_ucode(s32 arg0);
u8 srch_ucode(s32 arg0) {
    BToU *p = btoudata;
    s32 code = arg0 & 0xFFFF;

    do {
        if (p->code == code) {
            return p->val;
        } else if (p->code > code) {
            break;
        }
        p++;
    } while (p < D_003BC614);
    return 0;
}

extern u8 bitpool[];
extern u8 power[8];
static s32 getbit(s16 arg0);
static s32 getbit(s16 arg0) {
    return bitpool[arg0 >> 3] & power[arg0 & 7];
}

static s32 g2jodo(u8);
static s32 g2jodo(u8 arg0) {
    s32 temp_v0;

    temp_v0 = arg0 & 0xFF;
    if ((temp_v0 > 0) && (temp_v0 < 0xE)) {
        return (temp_v0 + 0x7F) & 0xFF;
    }
    return 0;
}

extern s16 cntab[][2];
extern u8 offsetmap[];
s32 goku_connect(u8 arg0, s32 arg1, s32 arg2);
s32 goku_connect(u8 arg0, s32 arg1, s32 arg2) {
    s64 off;
    s32 c;
    s16 *t;
    c = arg2 & 0xFF;
    if (c < 0x80) {
        return 0;
    }
    if (arg0 < 0x2D && arg1 != 0) {
        arg0 = g2jodo(arg0);
        if (arg0 == 0) {
            return 0;
        }
    }
    off = (s16)offsetmap[arg0];
    if (off == 0xFF) {
        return 0;
    }
    if (c >= 0xC0) {
        t = cntab[c - 0xC0];
    } else {
        t = cntab[c - 0x41];
    }
    if (arg0 < 0x80 || arg0 >= 0xC0) {
        return getbit(t[0] + (s16)off);
    }
    return getbit((arg1 & 0xFF) + (t[1] + (s16)off) - 1);
}

INCLUDE_ASM("asm/nonmatchings/can", setu_end);
