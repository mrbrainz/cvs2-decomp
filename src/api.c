#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 get_kouholist(void *arg0);
s32 init_kouho(s32 arg0, s32 arg1);
extern struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; s32 f5; s32 f6; } hchar[];

extern u8 wdsbuf[];
extern u8 mem[];
u16 ask_jis2sjis(u16);
s32 to_roman(u16 *, s32, u16 *, s32 *);
s32 api_Rstrconv(void *arg0);
s32 api_Rstrconv(void *arg0) {
    u8 *dst;
    u16 *q;
    s32 n;
    u16 *p;
    u16 out[2];
    s32 cnt;
    u8 *src;
    u16 *w;
    u16 mask;
    u16 c;
    u8 ch;
    s32 r;

    src = M2C_FIELD(arg0, u8 **, 0);
    dst = M2C_FIELD(arg0, u8 **, 4);
    if (M2C_FIELD(arg0, s32 *, -4) == 0xF) {
        mask = 0x4100;
    } else {
        mask = 0x4000;
    }
    w = (u16 *)wdsbuf;
    n = 0;
    while (*src && w < (u16 *)mem) {
        ch = *src++;
        *w++ = ch | mask;
        n++;
    }
    p = (u16 *)wdsbuf;
    while (n > 0) {
        r = to_roman(p, n, out, &cnt);
        if (r <= 0) {
            if (r != -1) {
                return (p - (u16 *)wdsbuf) + 1;
            }
            r = 1;
        }
        p += r;
        n -= r;
        q = out;
        while (cnt-- != 0) {
            c = ask_jis2sjis(*q++);
            if (c == 0x82F2) {
                c = 0x8394;
            }
            dst[0] = c >> 8;
            dst[1] = c;
            dst += 2;
        }
    }
    *dst = 0;
    return 0;
}

void get_kouhostr(s8 *arg0, s8 *arg1);
M2C_UNK init_edit0();
M2C_UNK henkan(s32, s32, M2C_UNK, s32);
extern s32 func_mode;
extern s32 kana_len;
extern s32 cur_pos;
extern s32 cur_len;
s32 api_henkan(void *arg0);
s32 api_henkan(void *arg0) {
    s32 temp_s0;
    s8 *temp_s1;
    s8 *temp_s2;

    if (func_mode == 0) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s8 **, 4);
    temp_s2 = M2C_FIELD(arg0, s8 **, 8);
    if (temp_s0 != 0) {
        if (func_mode >= 2) {
            init_edit0();
        }
        if (add_kana_buf((u8 *) temp_s0) < 0) {
            return -1;
        }
    }
    if (kana_len <= 0) {
        *temp_s1 = 0;
        *temp_s2 = 0;
        return 0;
    }
    henkan(0, kana_len, 0, -1);
    cur_pos = 0;
    cur_len = bunsetu_len(0);
    init_kouho(0, 1);
    get_kouhostr(temp_s1, temp_s2);
    func_mode = 3;
    return kh_count(hchar[0].f3);
}

extern s32 cur_pos;
extern s32 cur_len;
extern s32 kana_len;
void get_kouhostr(s8 *arg0, s8 *arg1) {
    strcpy(arg0, select_subtostr(cur_pos, cur_len));
    strcpy(arg1, select_subtostr(cur_pos + cur_len, (kana_len - cur_pos) - cur_len));
}

extern s32 gun_nkh;
extern s32 gun_num;
s32 api_movekh(void *arg0);
s32 api_movekh(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 n;

    if (func_mode != 3) {
        return 0;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    switch (M2C_FIELD(arg0, s32 *, -4)) {
    case 20:
        if (gun_nkh > 0) {
            gun_nkh -= 1;
        } else if (back_gun(0, 0) == 0) {
            init_kouho(0, 1);
            n = gun_num;
            while (next_gun(0, 0) != 0) {
                n += gun_num;
            }
            init_kouho(n - 1, 1);
        } else {
            gun_nkh = gun_num - 1;
        }
        break;
    case 21:
        if (gun_nkh < (gun_num - 1)) {
            gun_nkh += 1;
        } else if (next_gun(0, 0) == 0) {
            init_kouho(0, 1);
        }
        break;
    }
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return gun_nkh + 1;
}

extern s32 func_mode;
extern s32 gun_num;
s32 api_moveblk(void *arg0);
s32 api_moveblk(void *arg0) {
    s32 var_s0;
    s32 temp_s1;
    s32 temp_s2;

    var_s0 = 0;
    if (func_mode != 3) {
        return 0;
    }
    temp_s1 = M2C_FIELD(arg0, s32 *, 0);
    temp_s2 = M2C_FIELD(arg0, s32 *, 4);
    switch (M2C_FIELD(arg0, s32 *, -4)) {
    case 22:
        if (back_gun(0, 0) == 0) {
            var_s0 = 1;
        }
        break;
    case 23:
        if (next_gun(0, 0) == 0) {
            var_s0 = 1;
        }
        break;
    }
    get_kouhostr((s8 *) temp_s1, (s8 *) temp_s2);
    if (var_s0 != 0) {
        return 0;
    }
    return gun_num;
}

extern s32 func_mode;
extern s32 kana_len;
s32 api_allfix(s8 **arg0);
s32 api_allfix(s8 **arg0) {
    s8 *temp_s0;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = *arg0;
    wd_learn(0, kana_len);
    strcpy(temp_s0, select_tostr());
    init_edit0();
    func_mode = 1;
    return 0;
}

s32 api_select(void *arg0);
s32 api_select(void *arg0) {
    s8 *temp_s0;
    s8 *temp_s1;
    s16 *temp_s2;
    s8 *temp_s3;
    s32 ret;
    s32 n;

    if (func_mode != 3) {
        return -1;
    }
    n = M2C_FIELD(arg0, s32 *, 0);
    if (n <= 0 || n > gun_num) {
        return 0;
    }
    temp_s3 = M2C_FIELD(arg0, s8 **, 4);
    temp_s0 = M2C_FIELD(arg0, s8 **, 8);
    temp_s1 = M2C_FIELD(arg0, s8 **, 0xC);
    temp_s2 = M2C_FIELD(arg0, s16 **, 0x10);
    gun_nkh = n - 1;
    strcpy(temp_s3, select_subtostr(cur_pos, cur_len));
    unify_khmem(cur_pos, 1);
    ret = count_byte_kana_buf(cur_pos, cur_len);
    cur_pos += cur_len;
    if (cur_pos >= kana_len) {
        *temp_s0 = 0;
        *temp_s1 = 0;
        *temp_s2 = 0;
        return ret;
    }
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr(temp_s0, temp_s1);
    *temp_s2 = kh_count(hchar[cur_pos].f3);
    return ret;
}

extern s32 func_mode;
s32 dic_open(M2C_UNK *);
M2C_UNK into_editing(M2C_UNK);
extern u8 dic_name[];
extern s32 lock_mode;
s32 api_dicopen(void);
s32 api_dicopen(void) {
    if (lock_mode == 0) {
        return -1;
    }
    if (dic_open((void *)dic_name) == -7) {
        return 1;
    }
    into_editing(0);
    func_mode = 1;
    return 0;
}

extern s32 func_mode;
M2C_UNK dic_close();
extern s32 lock_mode;
s32 api_dicclose(void);
s32 api_dicclose(void) {
    if (lock_mode == 0) {
        return -1;
    }
    init_edit0();
    dic_close();
    func_mode = 0;
    return 0;
}

s32 syn_2to3(s32 arg0);
extern s32 im_state;
extern u8 yomi_buf[];
s32 api_touroku(void *arg0);
s32 api_touroku(void *arg0) {
    struct { u8 *yomi; s16 len; u8 unk6; u8 hinsi; u8 unk8; s32 word; } req;
    s32 cmd;
    s32 hinsi;
    u8 *str;
    s32 word;
    u8 *p;
    s32 n;
    u16 c;
    u8 u;
    u8 ch;
    s32 mode;
    s32 r;

    if (im_state >= 2 || func_mode >= 2) {
        return 4;
    }
    mode = M2C_FIELD(arg0, s32 *, 0);
    cmd = M2C_FIELD(arg0, s32 *, -4);
    if (mode != 1 && mode != 0) {
        return 1;
    }
    str = M2C_FIELD(arg0, u8 **, 4);
    word = M2C_FIELD(arg0, s32 *, 8);
    if ((hinsi = syn_2to3(M2C_FIELD(arg0, s32 *, 0xC))) < 0) {
        return 2;
    }
    p = yomi_buf;
    n = 0;
    while ((ch = *str) != 0) {
        c = (ch << 8) | str[1];
        if (is_shift(c) == 0) {
            return 3;
        }
        u = to_ucode(ask_sjis2jis(c) & 0xFFFF);
        if (u == 0) {
            return 3;
        }
        *p++ = u;
        n++;
        str += 2;
    }
    *p = 0;
    req.yomi = yomi_buf;
    req.len = n;
    req.unk6 = 0;
    req.hinsi = hinsi;
    req.unk8 = 0;
    req.word = word;
    if (cmd == 0x1E) {
        if (dic_touroku(&req) == 3) {
            return 0;
        }
    } else if (cmd == 0x1F) {
        r = dic_delete(&req);
        if (r == 3) {
            return 0;
        }
        if (r == 0) {
            return -1;
        }
    }
    return 4;
}

extern u8 tab_2to3[];
s32 syn_2to3(s32 arg0) {
    arg0 -= 1;
    if (arg0 < 0 || arg0 >= 0x1E) {
        return -1;
    }
    return tab_2to3[arg0];
}

s32 apis_dicname(s8 **arg0);
s32 apis_dicname(s8 **arg0) {
    strcpy((char *)dic_name, (char *)*arg0);
    return 0;
}

M2C_UNK free_hchar(s32, s32, M2C_UNK);
M2C_UNK save_fst_bslen(s32);
s32 api_khlong(void *arg0);
s32 api_khlong(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if ((cur_pos + cur_len) >= kana_len) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len += 1;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_khshort(void *arg0);
s32 api_khshort(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if (cur_len < 2) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len -= 1;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_backbunsetu(void *arg0);
s32 api_backbunsetu(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 pos;
    s32 len;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if (cur_pos == 0) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    for (pos = 0; pos < cur_pos; pos += len) {
        len = bunsetu_len(pos);
        if (pos + len >= cur_pos) {
            break;
        }
    }
    cur_pos = pos;
    cur_len = len;
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_nextbunsetu(void *arg0);
s32 api_nextbunsetu(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if ((cur_pos + cur_len) >= kana_len) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    cur_pos += cur_len;
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_khhenkan(void *arg0);
s32 api_khhenkan(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v1;
    s32 mode;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    temp_v1 = M2C_FIELD(arg0, s32 *, -4);
    switch (temp_v1) {
    case 37:
        mode = 2;
        break;
    case 38:
        mode = 1;
        break;
    case 39:
        mode = 3;
        break;
    case 40:
        mode = 4;
        break;
    }
    khmem_raw(mode);
    init_kouho(0, 1);
    get_kouhostr((s8 *)temp_s0, (s8 *)temp_s1);
    return 0;
}

s32 api_none(void);
s32 api_none(void)
{
    return -1;
}

extern u8 kana_ustr[];
extern u8 wdsbuf[];
s32 dic_get1num(u8 *, s32, u8 *);
s32 dic_get1wd(u64, u8, u8, u8 *);
void first_kouho(s32 pos, s32 len);
void first_kouho(s32 pos, s32 len) {
    struct hc { s32 f0; s32 f1; struct kh *f2; s32 f3; } *h;
    struct kh { s16 len; s16 unk2; struct wd *wd; s32 unk8; struct kh *next; } *kh;
    struct wd { s16 len; u8 unk2; u8 unk3; s32 unk4; u64 unk8; u16 unk10; } *wd;
    struct kh *best;
    u16 bestpri;
    u16 pri;
    s32 first;
    s32 last;
    s32 l;

    h = (struct hc *)&hchar[pos];
    best = 0;
    bestpri = 0;
    if (h->f3 != 0) {
        return;
    }
    kh = h->f2;
    if (kh == (struct kh *)-1) {
null:
        h->f3 = null_kouho(len);
        return;
    }
    for (; kh != 0; kh = kh->next) {
        if (kh->len == len) {
            if (kh->wd == 0) {
                pri = 0;
            } else {
                pri = kh_priority(kh, kh->wd->unk10);
            }
            if (pri > bestpri || best == 0) {
                bestpri = pri;
                best = kh;
            }
        }
    }
    if (best == 0) {
        goto null;
    }
    wd = best->wd;
    if (wd == 0 || (l = wd->len) == 0) {
        goto null;
    }
    if (wd->unk8 == 0xFFFFFFFFFFFFFFFF) {
        if (wd->unk2 == 0x1F && dic_get1num(kana_ustr + pos, l, wdsbuf) > 0) {
            goto ok;
        }
        goto null;
    }
    if (dic_get1wd(wd->unk8, wd->unk2, wd->unk3, wdsbuf) <= 0) {
        goto null;
    }
ok:
    h->f3 = create_kouho(wdsbuf, wd, wd->len, &first, &last);
}

void all_kouho(void);
extern s32 kwin_len;
extern s32 top_kh;
s32 init_kouho(s32 arg0, s32 arg1) {
    s32 kh;
    s32 num;

    if (arg1 == 1) {
        all_kouho();
    }
    kh = hchar[cur_pos].f3;
    if (func_mode > 0) {
        kwin_len = 0x50;
    } else {
        kwin_len = kwin_length();
    }
    num = inc_gun(kh);
    while (arg0 >= num) {
        arg0 -= num;
        while (num-- != 0) {
            kh = kh_followed(kh);
        }
        if ((num = inc_gun(kh)) == 0) {
            init_kouho(0, 0);
            goto end;
        }
    }
    top_kh = kh;
    gun_nkh = arg0;
    gun_num = num;
end:
    if (arg1 == 1 && func_mode == 0) {
        disp_kouho();
    }
}

void all_kouho(void) {
    struct kh { s16 len; s16 unk2; s32 unk4; s32 unk8; struct kh *next; } *kh;
    struct kl { struct kh *kh; u16 pri; u16 unk6; struct kli *list; struct kl *next; } *new, *head, *tail;
    struct kli { u8 pad[0xE]; u16 unkE; } *list;
    u16 pri;

    kh = *(struct kh **)((u8 *)&hchar[cur_pos] + 8);
    if (kh == (struct kh *)-1) {
        return;
    }
    head = 0;
    tail = 0;
    for (; kh != 0; kh = kh->next) {
        if (kh->len != cur_len) {
            continue;
        }
        if ((new = (struct kl *)alloc_mem()) == 0) {
            free_kouholists(head);
            break;
        }
        new->list = list = (void *)get_kouholist(kh);
        new->kh = kh;
        if (list == 0) {
            pri = 0;
        } else {
            pri = kh_priority(kh, list->unkE);
        }
        new->pri = pri;
        new->next = 0;
        if (head == 0) {
            tail = new;
            head = new;
        } else {
            tail->next = new;
            tail = new;
        }
    }
    kh_mergesort(cur_pos, head);
    free_klmemlist(head);
}

s32 dic_getallwd(u64, u8, u8, u8 *, s32 *);
s32 dic_getallnum(u8 *, s32, u8 *, s32 *);
s32 get_kouholist(void *arg0) {
    struct wd { s16 len; u8 unk2; u8 unk3; s32 unk4; u64 unk8; } *wd;
    struct kh { s16 len; s16 unk2; struct wd *wd; } *kh = arg0;
    struct km { u8 pad[0x10]; struct km *next; } *tail;
    u8 *p;
    struct km *head;
    s32 n;
    struct km *first;
    struct km *last;
    s32 len;

    wd = kh->wd;
    if (wd == 0 || (len = wd->len) == 0) {
null:
        return null_kouho(kh->len);
    }
    if (wd->unk8 == 0xFFFFFFFFFFFFFFFF) {
        if (wd->unk2 == 0x1F && dic_getallnum(kana_ustr + cur_pos, len, wdsbuf, &n) > 0) {
            goto ok;
        }
        goto null;
    }
    if (dic_getallwd(wd->unk8, wd->unk2, wd->unk3, wdsbuf, &n) <= 0) {
        goto null;
    }
ok:
    p = wdsbuf;
    tail = 0;
    head = 0;
    for (; n > 0; n--) {
        if (create_kouho(p, wd, wd->len, &first, &last) == 0) {
            free_khmemlist(head);
            return 0;
        }
        if (head == 0) {
            head = first;
            tail = last;
        } else {
            tail->next = first;
            tail = last;
        }
        p += 5;
        while (*p++ != 0) {
        }
        if ((s32)p & 1) {
            p++;
        }
    }
    return (s32)head;
}
