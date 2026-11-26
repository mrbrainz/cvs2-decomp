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

u8 *getrda1(u8 *arg0, u8 *arg1);
extern s32 roman_japan;
extern u8 rmtab[];
u8 *getrda2(u8 *arg0, u8 *arg1);
u16 to_zenkaku(s32 arg0);
u16 to_zenkaku_spec(s32 arg0);
s32 ext_jis(s32 arg0, u16 arg1);
s32 to_roman(u16 *s, s32 len, u16 *out, s32 *outn);
s32 to_roman(u16 *s, s32 len, u16 *out, s32 *outn) {
    u8 c;
    u16 *p;
    u8 *rd;
    u16 k;
    s32 cnt;
    u8 type;

    cnt = 1;
    type = (s8)rmtype[*(u8 *)s] & 0xF;
    *outn = 1;
    if (type < 10) {
        if (type < 6) {
            rd = rmtab + 1;
            p = s;
            goto found;
        }
        if (type <= 8 || roman_japan == 0) {
            *out = to_zenkaku(s[0]);
        } else {
            *out = to_zenkaku_spec(s[0]);
        }
        return 1;
    }
    k = 0;
    if (type < 13) {
        if (type == 12) {
            *out = ext_jis(0x73, s[0]);
            k = 1;
        } else {
            *out = to_zenkaku(s[0]);
            if (type == 10) {
                k = 2;
            } else {
                k = 3;
            }
        }
    }
    if (len == 1) {
        if (k != 0) {
            return -1;
        }
        return 0;
    }
    c = (s8)s[1];
    p = s + 1;
    if (*(u8 *)s == c) {
        if (type == 12) {
            return 2;
        }
        if (type >= 13) {
            *out = ext_jis(0x43, s[1]);
            return 1;
        }
    }
    if (k == 1 && c == 0x27) {
        return 2;
    }
    type = (s8)rmtype[c] & 0xF;
    if (type == 7 && k == 3) {
        *out += 2;
        return 2;
    }
    if (type == 6 && k >= 2) {
        *out += 1;
        if (*(u8 *)s == 0xB3) {
            *out = ext_jis(0x74, *p);
        }
        return 2;
    }
    if (k > 1 || (type > 5 && type < 15 && k == 1)) {
        return 1;
    }
    cnt = 2;
    do {
        if (type < 6) {
            if ((rd = getrda2((u8 *)s, (u8 *)(p + 1))) == 0) {
                if ((rd = getrda1((u8 *)s, (u8 *)p)) == 0) {
                    return -2;
                }
found:
                rd += (type - 1) * 2;
            }
            *out = ext_jis(*rd++, *p);
            if (*rd != 0) {
                out[1] = ext_jis(*rd, *p);
                *outn = 2;
            }
            return cnt;
        }
        if (len <= cnt++) {
            goto end;
        }
        p++;
        type = (s8)rmtype[*(u8 *)p] & 0xF;
    } while ((type < 6 || type > 12) && cnt <= 4);
    return -2;
end:
    return 0;
}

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

extern u8 rmspec[];
u8 *getrda2(u8 *arg0, u8 *arg1) {
    s32 n = arg1 - arg0;
    s32 ch;
    u8 *p;
    s32 len = n / 2;
    u8 *s;
    s32 i;
    u8 c;
    s32 a;

    p = rmspec;
    while ((c = *p) != 0) {
        p++;
        if (len == c) {
            s = arg0;
            i = len;
            while (i > 0) {
                a = *s;
                ch = *p;
                s += 2;
                if (ch != (ToUpper(a) & 0xFF)) {
                    break;
                }
                i--;
                p++;
            }
            if (i == 0) {
                return p;
            }
            p += i;
        } else {
            p += c;
        }
        while (*p++ != 0) {
        }
    }
    return 0;
}

extern u8 prmtab[];
extern u8 rmtab[];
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
