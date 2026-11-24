#include "common.h"
#include "plw.h"
#include "m2c.h"

u16 kh_priority(void *arg0, s32 arg1);
u16 kh_priority(void *arg0, s32 arg1) {
    u16 temp_v0;

    temp_v0 = (u16)arg1;
    if (temp_v0 != 0) {
        return (temp_v0 + 0x3E8) & 0xFFFF;
    }
    return M2C_FIELD(arg0, u16 *, 8);
}

extern u8 rmtype[];
s32 is_alphanum();
s32 is_alphanum(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0xC0;
}

s32 is_num();
s32 is_num(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0x80;
}

extern u8 rmtype[];
s32 is_alpha();
s32 is_alpha(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0x40;
}

s32 is_paren();
s32 is_paren(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0x20;
}

INCLUDE_ASM("asm/nonmatchings/is_357AE0", to_roman);

s32 ToUpper();
s32 ToUpper(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFF;
    if (temp_v1 >= 0x61) {
        if (temp_v1 < 0x7B) {
            return (temp_v1 - 0x20) & 0xFF;
        }
    }
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/is_357AE0", getrda2);

extern u8 prmtab[];
extern u8 rmtab[];
u8 *getrda1(u8 *arg0, u8 *arg1);
u8 *getrda1(u8 *arg0, u8 *arg1) {
    s32 n = arg1 - arg0;
    s32 len = n / 2;
    s32 c;
    u8 **tp;
    u8 *s0;
    u8 *s1;
    s32 ch;
    if (len == 0) {
        return rmtab + 1;
    }
    if ((u32)(len - 1) < 2U) {
        c = arg0[0];
        if (c >= 0x61 && c < 0x7B) {
            c -= 0x61;
        } else if (c >= 0x41 && c < 0x5B) {
            c -= 0x41;
        } else {
            return 0;
        }
        tp = (u8 **)(prmtab + c * 4);
        s0 = *tp;
        if (len == 1) {
            return s0 + 1;
        }
        do {
            tp++;
            s1 = *tp;
        } while (s1 == 0);
        ch = ToUpper(arg0[2]) & 0xFF;
        for (s0 += 0xB; s0 < s1; s0 += 0xB) {
            if (*s0 == ch) {
                return s0 + 1;
            }
        }
    }
    return 0;
}

static u32 bytesin_kana_buf(u32 arg0, u32 arg1);
s32 ask_sjis2jis(s32);
s32 is_kanji(u8);
s8 to_ucode(s32);
extern s8 *e_ustr;
extern void *ekana_buf;
extern u8 kana_buf[];
extern s32 kana_len;
extern s8 *p_ustr;
extern void *pkana_buf;
s32 add_kana_buf(u8 *arg0);
s32 add_kana_buf(u8 *arg0) {
    u8 *buf;
    s8 *us = p_ustr;
    s32 len = kana_len;
    s32 cnt;
    s64 prev;
    u8 *p = arg0;
    u8 c;
    s32 j;
    prev = 0;
    buf = pkana_buf;
    cnt = bytesin_kana_buf((u32)kana_buf, (u32)pkana_buf);
    while ((c = *p) != 0) {
        if (prev != 0) {
            j = ask_sjis2jis((((s16)prev << 8) | c) & 0xFFFF) & 0xFFFF;
            if (j != 0) {
                if (len >= 0x24 || cnt >= 0x4E) return -1;
                *(s16 *)buf = j;
                *(s32 *)(buf + 4) = 2;
                buf += 8;
                *us = to_ucode(j);
                us++;
                len++;
                cnt += 2;
            }
            prev = 0;
        } else if (is_kanji(c)) {
            prev = *p;
        } else {
            u8 d = *p;
            if ((d >= 0x20 && d < 0x7F) || (d >= 0xA0 && d < 0xE0)) {
                if (len >= 0x24 || cnt >= 0x4F) return -1;
                *(s16 *)buf = d;
                *(s32 *)(buf + 4) = 1;
                *us = 0;
                buf += 8;
                us++;
                len++;
                cnt++;
                prev = 0;
            }
        }
        p++;
    }
    pkana_buf = buf;
    ekana_buf = buf;
    p_ustr = us;
    e_ustr = us;
    kana_len = len;
    return len;
}

static u32 bytesin_kana_buf(u32 arg0, u32 arg1) {
    u32 var_a0;
    u32 var_v0;

    var_v0 = 0;
    var_a0 = arg0;
    if (var_a0 < arg1) {
        do {
            if (*(u16*)var_a0 & 0xFF00) {
                var_v0 += 2;
            } else {
                var_v0 += 1;
            }
            var_a0 += 8;
        } while (var_a0 < arg1);
    }
    return var_v0;
}
