#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 ask_jis2sjis(s32 arg0);
s32 is_jisknj();

typedef struct JirituNode {
    u8 flag;
    u8 str[15];
    struct JirituNode *next;
} JirituNode;
s32 sstrtom(s32 arg0, u8 *arg1, u16 arg2);
s32 jiritu_makedisp(JirituNode *arg0, s32 arg1);
s32 jiritu_makedisp(JirituNode *arg0, s32 arg1) {
    s32 var_s0 = 0;

    do {
        var_s0 += sstrtom(arg1 + (var_s0 * 2), arg0->str, 6);
        if (!(arg0->flag & 1)) {
            break;
        }
        arg0 = arg0->next;
    } while (1);
    return var_s0;
}

s32 kh_length(s32);
extern s32 kwin_len;
s32 inc_gun(s32 arg0);
s32 inc_gun(s32 arg0) {
    s32 var_s0;
    s32 var_s1;
    s32 temp_s2;
    s32 var_s3;

    if (arg0 == 0) {
        return 0;
    }
    var_s3 = arg0;
    var_s1 = 0;
    var_s0 = 0;
    temp_s2 = kwin_len - 0xA;
    while (var_s0 < 9 && var_s3 != 0) {
        var_s1 += kh_length(var_s3) + 4;
        if (var_s1 > temp_s2) {
            break;
        }
        var_s0 += 1;
        var_s3 = kh_followed(var_s3);
    }
    return var_s0 == 0 ? 1 : var_s0;
}

M2C_UNK disp_kouho();
s32 inc_gun(s32 arg0);
M2C_UNK init_kouho(M2C_UNK, M2C_UNK);
s32 take_kouho(s32, s32);
extern s32 gun_nkh;
extern s32 gun_num;
extern s32 top_kh;
s32 next_gun();
s32 next_gun(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_v0;

    temp_s0 = top_kh;
    top_kh = take_kouho(top_kh, gun_num);
    temp_v0 = inc_gun(top_kh);
    if (temp_v0 == 0) {
        if (arg1 == 0) {
            top_kh = temp_s0;
            return 0;
        }
        init_kouho(0, 0);
        goto block_6;
    }
    gun_num = temp_v0;
block_6:
    gun_nkh = 0;
    if (arg0 == 1) {
        disp_kouho();
    }
    return 1;
}

s32 back_gun(s32 arg0, s32 arg1);
s32 back_gun(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 temp_s1;

    var_s0 = top_kh;
    temp_s1 = gun_num;
    init_kouho(0, 0);
    if (var_s0 == top_kh) {
        if (arg1 == 0) {
            top_kh = var_s0;
            gun_num = temp_s1;
            gun_nkh = 0;
            return 0;
        }
        var_s0 = 0;
        goto loop_4;
    }
loop_4:
    {
        s32 ret = take_kouho(top_kh, gun_num);
        if (ret == var_s0) goto out;
    }
    next_gun(0, 1);
    goto loop_4;
out:
    if (arg0 == 1) {
        disp_kouho();
    }
    return 1;
}

s32 is_jis(u16 arg0);
s32 is_jis(u16 arg0) {
    u8 hi = ((u16)arg0 >> 8);
    u8 lo = arg0;
    s32 ret = 0;
    s32 cond = (hi >= 0x21);
    if (cond) cond = (hi < 0x7F);
    if (cond) {
        s32 cond2 = (lo >= 0x21);
        if (cond2) cond2 = (lo < 0x7F);
        if (cond2) ret = 1;
    }
    return ret;
}

s32 is_kanji(s32 arg0);
s32 is_kanji(s32 arg0) {
    s32 c = arg0 & 0xFF;
    if (c >= 0x81) {
        if (c < 0xFD) {
            if (c < 0xA0 || c >= 0xE0) {
                goto ok;
            }
        }
        goto ng;
    }
ng:
    return 0;
ok:
    return 1;
}

s32 is_shift(u16 arg0);
s32 is_shift(u16 arg0) {
    u8 c = arg0 & 0xFF;

    if (is_kanji((arg0 >> 8) & 0xFF) == 0) {
        return 0;
    }
    if (c >= 0x40) {
        if (c < 0xFD) {
            if (c != 0x7F) {
                goto ok;
            }
        }
    }
    return 0;
ok:
    return 1;
}

s32 shiftlen(u16 arg0);
s32 shiftlen(u16 arg0);
s32 setmean(s32 arg0, u16 arg1, u16 arg2);
s32 setmean(s32 arg0, u16 arg1, u16 arg2) {
    u16 k = arg2 << 12;

    if (is_shift(arg1)) {
        if (shiftlen(arg1) == 1) {
            k |= 0x300;
        } else {
            k |= 0x700;
        }
    } else if (is_jis(arg1)) {
        k |= 0x500;
        if ((u16)arg1 == 0x2474) {
            arg1 = 0x2574;
        }
    } else {
        ((s16 *)arg0)[0] = (s16)k | ((s16)arg1 & 0xFF);
        return 1;
    }
    ((s16 *)arg0)[0] = k | ((u16)arg1 >> 8);
    ((s16 *)arg0)[1] = (k + 0x100) | (u8)arg1;
    return 2;
}

void change_kind(s16 *p, s32 n, u16 kind);
void change_kind(s16 *p, s32 n, u16 kind) {
u16 k = kind << 12;
while (n--) { *p = (*p & 0xfff) | k; p++; }
}

s32 shiftlen(u16 arg0) {
    s32 temp_a0;
    s32 temp_v1;

    temp_a0 = arg0 & 0xFFFF;
    temp_v1 = temp_a0 & 0xFF00;
    switch (temp_v1) {                              /* irregular */
    case 0x8000:
        /* fallthrough */
    case 0x8500:
        return 1;
    case 0x8600:
        if ((temp_a0 & 0xFF) < 0x9E) {
            return 1;
        }
    default:
        return 2;
    }
}

s32 setmean(s32 arg0, u16 arg1, u16 arg2);
s32 sstrtom(s32 arg0, u8 *arg1, u16 arg2) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_v0;
    u8 c;

    var_s0 = arg0;
    while ((c = *arg1) != 0) {
        temp_v1 = c & 0xFF;
        if (temp_v1 < 0x80 || (temp_v1 >= 0xA0 && temp_v1 < 0xE0)) {
            var_s0 += setmean(var_s0, *arg1++, arg2) * 2;
        } else {
            var_s0 += setmean(var_s0, (temp_v1 << 8) | arg1[1], arg2) * 2;
            arg1 += 2;
        }
    }
    temp_v1_2 = var_s0 - arg0;
    var_v0 = temp_v1_2 >> 1;
    if (temp_v1_2 < 0) {
        var_v0 = (temp_v1_2 + 1) >> 1;
    }
    return var_v0;
}

s32 srch_ucode(s32);
s32 to_ucode(s32 arg0);
s32 to_ucode(s32 arg0) {
    s32 temp_a1;
    s32 temp_v1;

    temp_a1 = arg0 & 0xFFFF;
    if (temp_a1 > 0x20) {
        if (temp_a1 < 0x7F) {
            return 0;
        }
        goto block_4;
    }
block_4:
    temp_v1 = temp_a1 & 0xFF00;
    switch (temp_v1) {                              /* irregular */
    case 0x2300:
        return temp_a1 & 0x7F;
    case 0x2400:
        return ((temp_a1 & 0x7F) | 0x80) & 0xFF;
    case 0x2500:
        return 0;
    default:
        return srch_ucode(arg0);
    }
}

s32 is_kata();
s32 is_kata(arg0, arg1)
u16 arg0;
s32 arg1;
{
    s32 var_v0;
    u16 var_v0_2;

    var_v0_2 = arg0;
    if (arg1 != 0) {
        if ((arg0 & 0xFFFF) == 0x213C) {
            return 1;
        }
    }
    if ((var_v0_2 & 0xFF00) == 0x2500) {
        var_v0 = 1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}

s32 is_jisknj(s32 arg0) {
    return (arg0 & 0xFFFF) >= 0x3020;
}

s32 is_kata(M2C_UNK, M2C_UNK);
s32 is_jiskig(s32 arg0);
s32 is_jiskig(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 >= 0x2120) {
        if (temp_v1 < 0x3020) {
            return (is_kata(arg0, 0) != 0) ^ 1;
        }
    }
    return 0;
}

s32 meantosjis(u16 *arg0, u8 *arg1, s32 arg2);
s32 meantosjis(u16 *arg0, u8 *arg1, s32 arg2) {
    s32 n = 0;
    u8 *out = arg1;
    u16 c;
    u16 hi;
    u16 c2;
    u16 w;
    s32 t;
    if (0 < arg2) {
        do {
            c = *arg0;
            t = (c >> 8) & 0xF;
            hi = t;
            if (t == 0) {
                *out = c;
                arg0 += 1;
                out += 1;
                n += 1;
            } else if (hi & 1) {
                s32 a = (c << 8) & 0xFFFF;
                arg0 += 1;
                c2 = *arg0;
                n += 1;
                if (((c2 >> 8) & 0xF) == hi + 1) {
                    w = a | (c2 & 0xFF);
                    arg0 += 1;
                    n += 1;
                    if (is_jis((s32)w) != 0) {
                        w = ask_jis2sjis(w);
                    }
                    out[0] = w >> 8;
                    out[1] = w;
                    out += 2;
                }
            }
        } while (n < arg2);
    }
    *out = 0;
    return out - arg1;
}

s32 ask_sjis2jis(s32 arg0);
s32 ask_sjis2jis(s32 arg0) {
    u16 code = arg0;
    u8 hi = code >> 8;
    u8 lo = arg0;

    if (lo < 0x40 || lo > 0xFC || lo == 0x7F) {
        return 0;
    }
    if (hi >= 0xE0) {
        hi -= 0x40;
    }
    hi = ((s8)hi - 0x81) * 2 + 0x21;
    if (lo >= 0x9F) {
        hi++;
        lo -= 0x7E;
    } else if (lo >= 0x80) {
        lo -= 0x20;
    } else {
        lo -= 0x1F;
    }
    return (u16)((hi << 8) | lo);
}

s32 ask_jis2sjis(s32 arg0) {
    u16 code = arg0;
    u32 hi = (code >> 8) & 0xFF;
    u8 lo = arg0;
    u8 h;

    if (code < 0x2121 || code > 0x7E7E) {
        return 0;
    }
    if (lo < 0x21 || lo >= 0x7F) {
        return 0;
    }
    lo += 0x1F;
    if ((u8)hi & 1) { h = hi >> 1; } else { code = hi >> 1; h = code; h--; lo += 0x5E; }
    if (lo >= 0x7F) {
        lo++;
    }
    if (h < 0x2F) {
        h += 0x71;
    } else {
        h += 0xB1;
    }
    return (u16)((h << 8) | lo);
}

extern s32 first_init__4;
extern void **free_univ;
extern u8 mem[];
extern s32 mem_count;

void init_univmem(void) {
    u8 *new_var;
    u8 *var_a1;

    if ((first_init__4 != 0) || (mem_count != 0x7D0)) {
        free_univ = (void **) mem;
        var_a1 = mem;
        if ((u32) mem < (u32) (mem + 0xBB68)) {
            new_var = mem + 0xBB68;
            do {
                *((u32 *) var_a1) = (u32) (var_a1 + 0x18);
                var_a1 = var_a1 + 0x18;
            } while ((u32) var_a1 < (u32) new_var);
        }
        *((u32 *) var_a1) = 0;
        first_init__4 = 0;
        mem_count = 0x7D0;
    }
}
