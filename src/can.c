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

s32 setu_end(u8 c, u8 n);
s32 setu_end(u8 c, u8 n) {
    if (c >= 0xC0) {
        return 1;
    }
    if (c < 0x80) {
        if (c < 0x2D && n != 0) {
            c = g2jodo(c);
            if (c == 0) {
                return 0;
            }
        } else {
            if (c == 0xD || (c >= 0x13 && c <= 0x34) || c == 0x38) {
                return 1;
            }
            return 0;
        }
    }
    switch (c) {
    case 0x8B:
    case 0x8D:
    case 0x93:
    case 0x96:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9E:
    case 0xA1:
    case 0xA2:
    case 0xA7:
    case 0xA8:
    case 0xB1:
        if ((n >= 5 && n <= 8) || n >= 10) {
            return 1;
        }
        break;
    case 0x97:
        if (n == 8) {
            return 0;
        }
    case 0x8E:
    case 0x92:
    case 0x94:
    case 0x95:
    case 0x98:
    case 0xA0:
        if (n >= 5) {
            return 1;
        }
        break;
    default:
        if (n == 4 || (u32)(n - 7) <= 1 || n >= 10) {
            return 1;
        }
        break;
    }
    return 0;
}
