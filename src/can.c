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

INCLUDE_ASM("asm/nonmatchings/can", goku_connect);

INCLUDE_ASM("asm/nonmatchings/can", setu_end);
