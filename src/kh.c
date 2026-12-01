#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK free_mem(s32);
void free_kouholists(PLW *arg0);
void free_kouholists(PLW *arg0) {
    void *var_s0;

    var_s0 = arg0;
    if (var_s0 != 0) {
        do {
            free_mem(M2C_FIELD(var_s0, s32 *, 8));
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
}

void *alloc_mem();
void *null_kouho(s32 arg0);
void *null_kouho(s32 arg0) {
    void *temp_v0;

    temp_v0 = alloc_mem();
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, u8 *, 0) = 0x80;
        M2C_FIELD(temp_v0, s8 *, 1) = 0;
        M2C_FIELD(temp_v0, s8 *, 6) = (s8)arg0;
        M2C_FIELD(temp_v0, s8 *, 7) = 0;
        M2C_FIELD(temp_v0, s32 *, 8) = 0;
        M2C_FIELD(temp_v0, u16 *, 0xC) = 0xFFFF;
        M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    }
    return temp_v0;
}

s32 kstrncpy(u8 *arg0, u8 *arg1, s32 arg2);
M2C_UNK free_khmemlist(s32);
s32 create_kouho(M2C_UNK *arg0, M2C_UNK arg1, s32 arg2, M2C_UNK *arg3, M2C_UNK *arg4);
s32 create_kouho(M2C_UNK *arg0, M2C_UNK arg1, s32 arg2, M2C_UNK *arg3, M2C_UNK *arg4) {
    u8 *src;
    s32 len;
    s32 n;
    u8 *node;
    u8 *next;
    void *p;

    src = (u8 *)arg0 + 5;
    len = strlen(src);
    p = alloc_mem();
    node = p;
    if (p == 0) {
        return 0;
    }
    M2C_FIELD(node, s8 *, 0) = 0;
    n = kstrncpy(node + 1, src, 4);
    M2C_FIELD(node, s8 *, 6) = arg2;
    src += n;
    len -= n;
    M2C_FIELD(node, u8 *, 7) = M2C_FIELD(arg0, u8 *, 4);
    M2C_FIELD(node, s32 *, 8) = arg1;
    M2C_FIELD(node, u16 *, 0xC) = M2C_FIELD(arg0, u16 *, 0);
    M2C_FIELD(node, u16 *, 0xE) = M2C_FIELD(arg0, u16 *, 2);
    M2C_FIELD(node, s32 *, 0x10) = 0;
    *arg3 = (s32)node;
    while (len > 0) {
        p = alloc_mem();
        next = p;
        if (p == 0) {
            free_khmemlist(*arg3);
            return 0;
        }
        M2C_FIELD(node, u8 *, 0) |= 1;
        M2C_FIELD(next, s8 *, 0) = 2;
        n = kstrncpy(next + 1, src, 0xE);
        M2C_FIELD(next, s32 *, 0x10) = 0;
        M2C_FIELD(node, u8 **, 0x10) = next;
        len -= n;
        src += n;
        node = next;
    }
    *arg4 = (s32)node;
    return *arg3;
}

s32 kstrncpy(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 len;

    len = arg2;
    while (*arg1 != 0 && arg2 > 0) {
        if (is_kanji(*arg1) != 0) {
            if (!(arg2 > 1)) {
                break;
            }
            arg2--;
            *arg0 = *arg1;
            arg1++;
            arg0++;
        }
        arg2--;
        *arg0 = *arg1;
        arg1++;
        arg0++;
    }
    *arg0 = 0;
    return len - arg2;
}

s32 create_kouho(M2C_UNK *arg0, M2C_UNK arg1, s32 arg2, M2C_UNK *arg3, M2C_UNK *arg4);
M2C_UNK trans_roman(void *, s32, s32, s32);
extern u8 wdsbuf[];
s32 raw_kouho(s32 arg0, s32 arg1, s32 arg2);
s32 raw_kouho(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK sp38;
    M2C_UNK sp3C;
    void *buf = wdsbuf;

    M2C_FIELD(buf, u16 *, 0) = 0xFFFF;
    M2C_FIELD(buf, s16 *, 2) = 0;
    M2C_FIELD(buf, s8 *, 4) = 0;
    trans_roman((u8 *)buf + 5, arg0, arg1, arg2);
    return create_kouho((void *)buf, 0, arg1, &sp38, &sp3C);
}

s32 raw_kouho(s32 arg0, s32 arg1, s32 arg2);
extern s32 cur_len;
extern s32 cur_pos;
extern u8 hchar[];
void khmem_raw();
void khmem_raw(s32 arg0) {
    struct { s8 p[0xc]; s32 v; } *fa_temp_s0_C;
    void *temp_s0;

    temp_s0 = hchar + (cur_pos * 0x1C);

    fa_temp_s0_C = (void *)temp_s0;
    free_khmemlist(fa_temp_s0_C->v);
    fa_temp_s0_C->v = raw_kouho(cur_pos, cur_len, arg0);
}

void *kh_endof();
static void kh_append(s32 arg0, s32 *arg1, void **arg2, s32 arg3);
M2C_UNK kh_append_init(s32 arg0, s32 arg1);
static s32 kh_merge_getone(M2C_UNK arg0);
void kh_mergesort(s32 arg0, M2C_UNK arg1);
void kh_mergesort(s32 arg0, M2C_UNK arg1) {
    struct { s8 p[0xc]; s32 v; } *fa_temp_s2_C;
    s32 sp48;
    void *sp4C;
    void *temp_v0;
    s32 var_v0;
    void *temp_s2;

    temp_s2 = hchar + (arg0 * 0x1C);

    fa_temp_s2_C = (void *)temp_s2;
    sp48 = fa_temp_s2_C->v;
    sp4C = (void *) (kh_endof(sp48));
    kh_append_init(arg0, sp48);
    var_v0 = kh_merge_getone(arg1);
    if (var_v0 != 0) {
        do {
            kh_append(arg0, &sp48, &sp4C, var_v0);
            var_v0 = kh_merge_getone(arg1);
        } while (var_v0 != 0);
    }
    if ((temp_v0 = null_kouho(cur_len)) != 0) {
        kh_append(arg0, &sp48, &sp4C, (s32)temp_v0);
    }
    fa_temp_s2_C->v = sp48;
}

void *kh_skip(void *arg0);
typedef struct KhList {
    s32 unk0;
    u16 prio;
    u16 pad6;
    void *items;
    struct KhList *next;
} KhList;
s32 kh_priority(s32, u16);
static s32 kh_merge_getone(M2C_UNK arg0) {
    KhList *var_s0;
    void *temp_s1;
    KhList *var_a0;
    u16 var_a1;
    void *temp_v0;
    u16 var_v0;

    var_a0 = (KhList *)arg0;
    var_s0 = 0;
    if (var_a0 != 0) {
        do {
            if ((var_a0->items != 0) && ((var_s0 == 0) || (var_a0->prio > var_a1))) {
                var_a1 = var_a0->prio;
                var_s0 = var_a0;
            }
            var_a0 = var_a0->next;
        } while (var_a0 != 0);
    }
    if (var_s0 == 0) {
        return 0;
    }
    temp_s1 = var_s0->items;
    var_s0->items = kh_skip(temp_s1);
    temp_v0 = var_s0->items;
    if (temp_v0 == 0) {
        var_v0 = 0;
    } else {
        var_v0 = kh_priority(var_s0->unk0, M2C_FIELD(temp_v0, u16 *, 0xE));
    }
    var_s0->prio = var_v0;
    return (s32)temp_s1;
}

s32 kouho_makedisp(s32 arg0, s32 arg1, void *arg2, u8 *arg3);
s32 meantosjis(u8 *arg0, void *arg1, s32 arg2);
s32 kh_followed(s32 arg0);
s32 kh_followed(s32 arg0);
extern u32 e_khstr;
extern u8 meanbuf[];
M2C_UNK kh_append_init(s32 arg0, s32 arg1) {
    s32 n;

    e_khstr = (u32)wdsbuf;
    while (arg1 != 0) {
        n = kouho_makedisp(arg0, cur_len, (void *)arg1, meanbuf);
        n = meantosjis(meanbuf, (u8 *)e_khstr + 1, n);
        *(u8 *)e_khstr = n;
        e_khstr += 1;
        e_khstr += n;
        arg1 = kh_followed(arg1);
    }
}

static s32 exist_kouho(s32 arg0, s32 arg1);
extern u32 e_khstr;
extern u8 meanbuf[];
extern u8 mem[];
extern u8 outbuf[];
static void kh_append(s32 arg0, s32 *arg1, void **arg2, s32 arg3) {
    s32 len;
    s32 n;

    n = kouho_makedisp(arg0, cur_len, (void *)arg3, meanbuf);
    len = meantosjis(meanbuf, outbuf, n);
    if (exist_kouho((s32)outbuf, len) != 0) {
        free_khmemlist(arg3);
        return;
    }
    if (e_khstr + len + 1 <= (u32)mem) {
        *(u8 *)e_khstr = len;
        e_khstr += 1;
        strncpy((void *)e_khstr, outbuf, len);
        e_khstr += len;
    }
    if (*arg1 == 0) {
        *arg2 = (void *)arg3;
        *arg1 = arg3;
    } else {
        M2C_FIELD(*arg2, s32 *, 0x10) = arg3;
    }
    *arg2 = kh_endof(arg3);
}

s32 ask_strncmp(void *, s32, s32);
extern u32 e_khstr;
static s32 exist_kouho(s32 arg0, s32 arg1) {
    u8 *var_s0;
    s32 temp_s1;

    var_s0 = wdsbuf;
    while ((u32) var_s0 < (u32) e_khstr) {
        temp_s1 = *var_s0++;
        if (temp_s1 == arg1) {
            if (ask_strncmp(var_s0, arg0, temp_s1) == 0) {
                return 1;
            }
        }
        var_s0 += temp_s1;
    }
    return 0;
}

void *kh_skip(void *arg0) {
    void *temp_v0;
    void *var_a0;

    var_a0 = arg0;
    while (M2C_FIELD(var_a0, u8 *, 0) & 1) {
        var_a0 = M2C_FIELD(var_a0, void **, 0x10);
    }
    temp_v0 = M2C_FIELD(var_a0, void **, 0x10);
    M2C_FIELD(var_a0, void **, 0x10) = 0;
    return temp_v0;
}

s32 kh_followed(s32 arg0) {
    while (M2C_FIELD(arg0, u8 *, 0) & 1) {
        arg0 = M2C_FIELD(arg0, s32 *, 0x10);
    }
    return M2C_FIELD(arg0, s32 *, 0x10);
}

void *kh_endof(void *arg0) {
    void *temp_v0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        return 0;
    }
loop_2:
    temp_v0 = M2C_FIELD(var_a0, void **, 0x10);
    if (temp_v0 != 0) {
        var_a0 = temp_v0;
        goto loop_2;
    }
    return var_a0;
}

s32 kh_count();
s32 kh_count(s32 arg0) {
    s32 var_a0;
    s32 var_s0;

    var_a0 = arg0;
    var_s0 = 0;
    if (var_a0 != 0) {
        do {
            var_a0 = kh_followed(var_a0);
            var_s0 += 1;
        } while (var_a0 != 0);
    }
    return var_s0;
}

s32 kh_length(void *arg0);
s32 kh_length(void *arg0) {
    s32 temp_v0;
    s32 var_s1;
    u8 *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0) == 0x80) {
        return cur_len * 2;
    }
    var_s1 = (cur_len - M2C_FIELD(var_s0, u8 *, 6)) * 2;
    while (M2C_FIELD(var_s0, u8 *, 0) & 1) {
        temp_v0 = strlen(var_s0 + 1);
        var_s0 = M2C_FIELD(var_s0, void **, 0x10);
        var_s1 += temp_v0;
    }
    return var_s1 + strlen(var_s0 + 1);
}

s32 take_kouho(s32 arg0, s32 arg1);
s32 take_kouho(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_s0;

    var_a0 = arg0;
    var_s0 = arg1;
    while (var_s0-- != 0) {
        var_a0 = kh_followed(var_a0);
    }
    return var_a0;
}

static void kouho_set_num(s32 arg0, void *arg1);
extern s32 top_kh;
extern s32 gun_nkh;
extern s32 gun_num;
extern s32 kwin_len;
extern u8 kouho_head[5];
extern u8 kouho_rest[11];
extern u8 anon_347_003E3788[];
extern u8 meanbuf[];
s32 sstrtom(u8 *arg0, u8 *arg1, s32 arg2);
void change_kind(s16 *p, s32 n, u16 kind);
void disp_kouho(void);
void disp_kouho(void) {
    s32 i;
    s32 kh;
    s32 len;
    s32 n;
    u8 *p;

    kouho_set_num(kh_count(top_kh) - gun_nkh - 1, &kouho_rest[5]);
    sstrtom(meanbuf, kouho_rest, 0);
    kh = top_kh;
    len = 10;
    for (i = 0; i < gun_num; i++) {
        kouho_head[2] = i + '1';
        len += sstrtom(meanbuf + len * 2, kouho_head, 0);
        p = meanbuf + len * 2;
        n = kouho_makedisp(cur_pos, cur_len, (void *)kh, p);
        if (i == gun_nkh) {
            change_kind((s16 *)p, n, 7);
        } else {
            change_kind((s16 *)p, n, 0);
        }
        len += n;
        if ((kh = kh_followed(kh)) == 0) {
            break;
        }
    }
    p = meanbuf + len * 2;
    for (; len < kwin_len; len++) {
        sstrtom(p, anon_347_003E3788, 0);
        p += 2;
    }
}

static void kouho_set_num(s32 arg0, void *arg1) {
    s32 temp_a3;
    s32 temp_v1;
    s32 var_a0;
    u8 *p;

    var_a0 = arg0;
    if (var_a0 < 0) {
        var_a0 = 0;
    }
    temp_v1 = var_a0 / 100;
    p = (u8 *) arg1;
    if (temp_v1 != 0) {
        *p++ = (u8) (temp_v1 + 0x30);
    } else {
        *p++ = 0x20;
    }
    var_a0 = var_a0 % 100;
    temp_a3 = var_a0 / 10;
    if (temp_a3 != 0 || p[-1] != 0x20) {
        *p++ = (u8) (temp_a3 + 0x30);
    } else {
        *p++ = 0x20;
    }
    var_a0 = var_a0 % 10;
    *p = (u8) (var_a0 + 0x30);
}

s32 jiritu_makedisp(void *, s32);
s32 roman_makedisp(s32, s32, s32, M2C_UNK);
s32 kouho_makedisp(s32 arg0, s32 arg1, void *arg2, u8 *arg3) {
    s32 temp_v0;
    u8 temp_v1;

    if ((arg2 == 0) || (M2C_FIELD(arg2, u8 *, 0) & 0x80)) {
        return roman_makedisp(arg0, arg1, (s32)arg3, 0);
    }
    temp_v0 = jiritu_makedisp(arg2, (s32)arg3);
    temp_v1 = M2C_FIELD(arg2, u8 *, 6);
    arg3 += temp_v0 * 2;
    temp_v0 += roman_makedisp(arg0 + temp_v1, arg1 - temp_v1, (s32)arg3, 0);
    return temp_v0;
}
