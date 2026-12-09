#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 main_getsyn();
s32 set_num(s32 num, s32 len, s32 arg2, s32 mode);
s32 main_snssyn();
s32 getallwd(u8 *top, s32 hinsi, s32 arg2, s32 *num, s32 *size, u8 *buf, s32 flag);
s32 get1wd(u8 *top, s32 hinsi, s32 arg2, s32 *max, void *wds, s32 flag);

extern s32 dic_fd;
extern s32 dic_rw;
s32 dic_open(s8 *arg0);
s32 dic_open(s8 *arg0) {
    s32 temp_v0;
    s32 var_v0;
    s32 var_v0_2;

    if (dic_fd != -1) {
        return -4;
    }
    if (*arg0 == 0) {
        return -1;
    }
    set_dicname((s32) arg0);
    temp_v0 = open_dic();
    if (temp_v0 != 0) {
        if (temp_v0 == -1) {
            var_v0_2 = -7;
        } else {
            var_v0_2 = -8;
        }
        return var_v0_2;
    }
    if (read_head() == -1) {
        close_dic();
        return -2;
    }
    if (read_index() == -1) {
        close_dic();
        return -2;
    }
    init_page();
    init_temp();
    if (dic_rw == 0x8000) {
        var_v0 = -6;
    } else {
        var_v0 = 3;
    }
    return var_v0;
}

extern s32 dic_fd;
s32 dic_close(void);
s32 dic_close(void) {
    s32 var_v0;

    if (dic_fd == -1) {
        return -3;
    }
    flush_head();
    flush_temp();
    flush_pages();
    if (close_dic() == -1) {
        var_v0 = -2;
    } else {
        var_v0 = 3;
    }
    return var_v0;
}

char *strncpy(char *, char *, s16);
s32 set_synref(u8 *p, u8 *ref, s32 num, s32 *max);
typedef struct {
    s16 page;
    s16 ofs;
    s16 len;
    s16 unk_6;
    s32 unk_8;
    u8 *rec;
} SYN_WORK;
typedef struct {
    s16 len;
    u64 entid;
    s16 unk_10;
    s16 unk_12;
    s16 refnum;
    u8 ref[0xC0];
} DIC_SYN;
s32 dic_snssyn(char *yomi, s32 len, DIC_SYN *syn);
s32 dic_snssyn(char *yomi, s32 len, DIC_SYN *syn) {
    char buf[0x50];
    SYN_WORK work;
    SYN_WORK twork;
    s32 max;
    s32 ret;
    s32 tret;
    s16 n;

    if (dic_fd == -1) {
        return -3;
    }
    n = len;
    strncpy(buf, yomi, n);
    buf[(s16)len] = 0;
    if ((ret = main_snssyn(buf, len, &work)) == 2) {
        return 2;
    }
    strncpy(buf, yomi, n);
    buf[(s16)len] = 0;
    if ((tret = tmp_snssyn(buf, len, &twork)) == 2) {
        return 2;
    }
    if (ret == 0 && tret == 0) {
        return 0;
    }
    syn->unk_12 = 1;
    max = 0;
    syn->unk_10 = (work.unk_6 > twork.unk_6) ? work.unk_6 : twork.unk_6;
    if (work.len > twork.len) {
        syn->len = work.len;
        syn->refnum = set_synref(work.rec, syn->ref, 0, &max);
        twork.ofs = -1;
    } else if (work.len < twork.len) {
        syn->len = twork.len;
        syn->refnum = set_synref(twork.rec, syn->ref, 0, &max);
        work.ofs = -1;
    } else {
        syn->len = work.len;
        syn->refnum = set_synref(twork.rec, syn->ref, set_synref(work.rec, syn->ref, 0, &max), &max);
    }
    return !((syn->entid = set_entid_tab(work.page, work.ofs, twork.ofs, max)) == (u64)-1);
}

u8 *load_page(s32 page);
s32 main_snssyn(char *yomi, s32 len, SYN_WORK *work) {
    s16 pulen;
    u8 *top;
    s16 foundlen;
    s16 maxlen;
    s32 first;
    u8 *p;
    s32 reclen;
    u8 *found;
    s32 page;
    s32 cmp;
    s16 n;

    work->len = work->unk_6 = 0;
    first = 1;
    page = srch_page(yomi);
    if (page_fix(page, yomi) == 0) {
        return 2;
    }
    maxlen = 0;
    while (1) {
        p = top = load_page(page);
        pulen = calc_pulen(page, yomi);
        foundlen = 0;
        while ((u16)(p[0] + (p[1] << 8)) != 0) {
            reclen = (s16)p[2];
            n = prefix(p + 3, yomi, reclen);
            if (n >= maxlen) {
                maxlen = n + 1;
            }
            cmp = ask_strncmp(p + 3, yomi, reclen);
            if (cmp == 0) {
                if (reclen == (s16)len) {
                    if (first != 0) {
                        return 2;
                    }
                }
                foundlen = reclen;
                found = p;
            } else if (cmp > 0) {
                if (ask_strncmp(p + 3, yomi, (s16)len) == 0) {
                    if (first != 0) {
                        return 2;
                    }
                }
                break;
            }
            p += (u16)(p[0] + (p[1] << 8));
        }
        if (foundlen > 0) {
            break;
        }
        if (pulen < 2) {
            work->ofs = -1;
            return 0;
        }
        len = (s16)(pulen - 1);
        yomi[len] = 0;
        page = srch_page(yomi);
        first = 0;
    }
    work->page = page;
    work->ofs = found - top;
    work->len = foundlen;
    work->unk_6 = maxlen;
    work->rec = found;
    return 1;
}

s32 exist_synref(u8 *p, u8 *ref);
u8 *next_wd(u8 *p, u8 *end);
u8 *next_wd(u8 *p, u8 *end);
s32 set_synref(u8 *p, u8 *ref, s32 num, s32 *max) {
    u8 *top = ref;
    u8 *end = p + (u16)(p[0] + (p[1] << 8));

    p = p + p[2] + 3;
    ref += num * 6;
    while (p < end) {
        ref[0] = *p++;
        if ((*(u16 *)(ref + 4) = *p++) > *max) {
            *max = *(u16 *)(ref + 4);
        }
        if (*p < 0xC) {
            ref[1] = *p++;
        } else {
            ref[1] = 0;
        }
        ref[2] = 0;
        if (exist_synref(top, ref) == 0) {
            num++;
            ref += 6;
            if (num >= 0x20) {
                break;
            }
        }
        p = next_wd(p, end);
    }
    return num;
}

s32 exist_synref(u8 *p, u8 *ref) {
    while (p < ref) {
        if (p[0] == ref[0] && p[1] == ref[1]) {
            if (*(u16 *)(p + 4) < *(u16 *)(ref + 4)) {
                *(u16 *)(p + 4) = *(u16 *)(ref + 4);
            }
            return 1;
        }
        p += 6;
    }
    return 0;
}

u8 *next_wd(u8 *p, u8 *end) {
    for (; p < end; p += 2) {
        if (*p <= 0x38) {
            break;
        }
    }
    return p;
}

s32 dic_getsyn(char *yomi, s32 len, DIC_SYN *syn);
s32 dic_getsyn(char *yomi, s32 len, DIC_SYN *syn) {
    char buf[0x50];
    SYN_WORK work;
    SYN_WORK twork;
    s32 max;
    s32 ret;
    s32 tret;

    if (dic_fd == -1) {
        return -3;
    }
    strncpy(buf, yomi, len);
    buf[(s16)len] = 0;
    ret = main_getsyn(buf, len, &work);
    tret = tmp_getsyn(buf, len, &twork);
    if (ret == 0 && tret == 0) {
        return 0;
    }
    syn->len = len;
    syn->unk_10 = len;
    syn->unk_12 = 1;
    syn->refnum = 0;
    max = 0;
    if (ret == 1) {
        syn->refnum = set_synref(work.rec, syn->ref, 0, &max);
    }
    if (tret == 1) {
        syn->refnum = set_synref(twork.rec, syn->ref, syn->refnum, &max);
    }
    if ((syn->entid = set_entid_tab(work.page, work.ofs, twork.ofs, max)) == (u64)-1) {
        return 0;
    }
    return 1;
}

s32 main_getsyn(char *yomi, s32 len, SYN_WORK *work) {
    s32 page;
    u8 *top;
    u8 *p;
    s32 ret;
    s16 n;

    if ((s16)len < 3 && chk_entry2(yomi, len) != 0) {
        work->ofs = -1;
        return 0;
    }
    page = srch_page(yomi);
    p = top = load_page(page);
    while ((u16)(p[0] + (p[1] << 8)) != 0) {
        n = p[2];
        ret = ask_strncmp(p + 3, yomi, n);
        if (ret == 0) {
            if (n == (s16)len) {
                break;
            }
        } else if (ret > 0) {
            work->ofs = -1;
            return 0;
        }
        p += (u16)(p[0] + (p[1] << 8));
    }
    if ((u16)(p[0] + (p[1] << 8)) == 0) {
        work->ofs = -1;
        return 0;
    }
    work->page = page;
    work->ofs = p - top;
    work->rec = p;
    return 1;
}

u8 *load_temp(s32 no);
s32 dic_get1wd(u64 entid, s32 arg1, s32 arg2, void *arg3);
s32 dic_get1wd(u64 entid, s32 arg1, s32 arg2, void *arg3) {
    s32 ofs;
    s32 tmp;
    s32 rtime;
    s32 max;
    s32 page;

    if (dic_fd == -1) {
        return -3;
    }
    page = get_entid_tab(entid, &ofs, &tmp, &rtime);
    if (page == -1) {
        return 0;
    }
    max = -1;
    if (ofs != -1) {
        get1wd(load_page(page) + ofs, arg1 & 0xFF, arg2 & 0xFF, &max, arg3, 0);
    }
    if (tmp != -1) {
        get1wd(load_temp(tmp), arg1 & 0xFF, arg2 & 0xFF, &max, arg3, 0x8000);
    }
    if (max == -1) {
        return 0;
    }
    return 1;
}

void set_wds(void *arg0, u8 *arg1, void *arg2, s32 arg3);
s32 get1wd(u8 *top, s32 hinsi, s32 arg2, s32 *max, void *wds, s32 flag) {
    u8 *end = top + (u16)(top[0] + (top[1] << 8));
    s32 old = *max;
    u8 *p = top + top[2] + 3;
    u8 *q;
    u8 *hit;
    s32 rtime;
    s32 c;

    while (p < end) {
        q = p;
        rtime = p[1];
        p += 2;
        c = *p;
        if (c < 0xC) {
            p++;
        } else {
            c = 0;
        }
        if (hinsi == *q && arg2 == c && *max < rtime) {
            *max = rtime;
            hit = q;
        }
        p = next_wd(p, end);
    }
    if (old < *max) {
        set_wds(wds, hit, end, flag | (hit - top));
    }
}

void getkbuf(void *, void *);
void set_wds(void *arg0, u8 *arg1, void *arg2, s32 arg3) {
    M2C_FIELD(arg0, s16 *, 0) = arg3;
    M2C_FIELD(arg0, s16 *, 2) = arg1[1];
    arg1 += 2;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    if (arg1[0] < 0xC) {
        arg1 += 1;
    }
    getkbuf((u8 *)arg0 + 5, arg1);
}

s32 dic_getallwd(u64 entid, s32 arg1, s32 arg2, void *arg3, s32 *num);
s32 dic_getallwd(u64 entid, s32 arg1, s32 arg2, void *arg3, s32 *num) {
    s32 ofs;
    s32 tmp;
    s32 cnt;
    s32 size;
    s32 page;

    if (dic_fd == -1) {
        return -3;
    }
    page = get_entid_tab(entid, &ofs, &tmp, &cnt);
    if (page == -1) {
        return 0;
    }
    cnt = 0;
    size = 0;
    if (ofs != -1) {
        getallwd(load_page(page) + ofs, arg1 & 0xFF, arg2 & 0xFF, &cnt, &size, arg3, 0);
    }
    if (tmp != -1) {
        getallwd(load_temp(tmp), arg1 & 0xFF, arg2 & 0xFF, &cnt, &size, arg3, 0x8000);
    }
    if ((*num = cnt) == 0) {
        return 0;
    }
    return 1;
}

u8 *ins_wds(u8 *p, s32 rtime, s32 size, s32 len);
s32 getallwd(u8 *top, s32 hinsi, s32 arg2, s32 *num, s32 *size, u8 *buf, s32 flag) {
    u8 *p;
    u8 *end;
    u8 *q;
    s32 rtime;
    s32 len;
    s32 c;

    end = top + (u16)(top[0] + (top[1] << 8));
    p = top + top[2] + 3;
    while (p < end) {
        q = p;
        rtime = p[1];
        p += 2;
        c = *p;
        if (c < 0xC) {
            p++;
        } else {
            c = 0;
        }
        if (hinsi == *q && arg2 == c) {
            len = getkbuflen(p, end) + 6;
            if (len & 1) {
                len++;
            }
            set_wds(ins_wds(buf, rtime, len, *size), q, end, flag | (q - top));
            *size += len;
            *num += 1;
        }
        p = next_wd(p, end);
    }
}

u8 *ins_wds(u8 *p, s32 rtime, s32 size, s32 len) {
    u8 *end = p + len;
    u8 *q;

    while (p < end) {
        if (*(u16 *)(p + 2) < rtime) {
            break;
        }
        p += 5;
        while (*p++ != 0) {
        }
        if ((u32)p & 1) {
            p++;
        }
    }
    if (p < end) {
        q = end - 1;
        while (q >= p) {
            *(q + size) = *q;
            q--;
        }
    }
    return p;
}

void clear_allrtime(u64 *entid, s32 num);
extern s32 gaku_mode;extern s32 suji_mode;void clear_allrtime(u64 *entid, s32 num);
s32 dic_learn(u64 id, u16 pos, u64 *entid, s32 num);
s32 dic_learn(u64 id, u16 pos, u64 *entid, s32 num) {
    s32 ofs;
    s32 tmp;
    s32 rtime;
    s32 page;
    u8 *p;
    u8 now;

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    if (id == (u64)-1) {
        s32 mode = pos;
        if (mode >= 0 && mode < 4) {
            suji_mode = mode;
            clear_allrtime(entid, num);
            update_entid_rtime(entid, num, 0);
            return 3;
        }
    }
    page = get_entid_tab(id, &ofs, &tmp, &rtime);
    if (page == -1) {
        return 0;
    }
    if (pos & 0x8000) {
        if (tmp == -1) {
            return 0;
        }
        p = load_temp(tmp);
    } else {
        if (ofs == -1) {
            return 0;
        }
        p = load_page(page) + ofs;
    }
    rtime = get_maxtime(entid, num);
    p = p + (pos & ~0x8000) + 1;
    if ((now = *p) != 0 && now == rtime) {
        if (pos & 0x8000) {
            shift_temp(tmp);
            update_nowtmp();
        }
        return 3;
    }
    if (++rtime == 0xFF) {
        clear_allrtime(entid, num);
        rtime = 1;
    }
    *p = rtime;
    if (pos & 0x8000) {
        shift_temp(tmp);
        update_nowtmp();
    } else {
        update_nowpage();
    }
    update_entid_rtime(entid, num, rtime);
    return 3;
}

void clear_rtime(u8 *p);
void clear_rtime(u8 *p) {
    u8 *end = p + (u16)(p[0] + (p[1] << 8));

    p = p + p[2] + 3;
    while (p < end) {
        p[1] = 0;
        p += 2;
        if (*p < 0xC) {
            p++;
        }
        p = next_wd(p, end);
    }
}

void clear_rtime(u8 *p);
void clear_allrtime(u64 *entid, s32 num) {
    s32 ofs;
    s32 tmp;
    s32 rtime;
    s32 page;
    s32 i;

    for (i = 0; i < num; i++) {
        if ((page = get_entid_tab(entid[i], &ofs, &tmp, &rtime)) == -1) {
            continue;
        }
        if (ofs != -1) {
            clear_rtime(load_page(page) + ofs);
            update_nowpage();
        }
        if (tmp != -1) {
            clear_rtime(load_temp(tmp));
            update_nowtmp();
        }
    }
}

s32 max_rtime(u8 *p);
s32 max_rtime(u8 *p) {
    u8 *end = p + (u16)(p[0] + (p[1] << 8));
    s32 max = 0;

    p = p + p[2] + 3;
    while (p < end) {
        if (p[1] > max) {
            max = p[1];
        }
        p += 2;
        if (*p < 0xC) {
            p++;
        }
        p = next_wd(p, end);
    }
    return max;
}

u8 *end_page(u8 *arg0);
void shiftpage(u8 *top, u8 *end, s32 n);
typedef struct {
    char *yomi;
    s16 len;
    u8 unk_6;
    u8 hinsi;
    s32 unk_8;
    u8 *kanji;
} DIC_ENTRY;
s32 dic_touroku(DIC_ENTRY *wd);
s32 dic_touroku(DIC_ENTRY *wd) {
    char yomi[0x50];
    u8 *top;
    u8 *p;
    u8 *end;
    s32 isnew = 1;
    s32 ret;
    s32 size;
    s16 n;

    if (dic_fd == -1) {
        return -3;
    }
    if (dic_rw == 0x8000) {
        return -6;
    }
    strncpy(yomi, wd->yomi, wd->len);
    yomi[wd->len] = 0;
    top = load_page(srch_page(yomi));
    end = end_page(top);
    p = top;
    while (p < end) {
        n = p[2];
        ret = ask_strncmp(p + 3, yomi, n);
        if (ret == 0) {
            if (n == wd->len) {
                isnew = 0;
                break;
            }
        } else if (ret > 0) {
            break;
        }
        p += (u16)(p[0] + (p[1] << 8));
    }
    if (isnew) {
        size = newwdlen(wd);
    } else {
        size = updwdlen(wd);
    }
    if (end > top + 0x3FE - size) {
        return -5;
    }
    if (isnew) {
        shiftpage(p, end + 2, size);
        set_record(p, size, wd, 0);
        if (wd->len < 3) {
            set_entry2(yomi, wd->len);
        }
    } else {
        shiftpage(p + (u16)(p[0] + (p[1] << 8)), end + 2, size);
        upd_record(p, size, wd, max_rtime(p) + 1);
    }
    init_entid_tab();
    update_nowpage();
    return 3;
}

u8 *end_page(u8 *arg0) {
    s32 len;

    while ((len = (u16)(arg0[0] + (arg0[1] << 8))) != 0) {
        arg0 += len;
    }
    return arg0;
}

void shiftpage(u8 *top, u8 *end, s32 n) {
    if (n > 0) {
        end--;
        while (top <= end) {
            *(end + n) = *end;
            end--;
        }
    } else if (n < 0) {
        while (top < end) {
            *(top + n) = *top;
            top++;
        }
    }
}

s32 delwd(u8 *p, DIC_ENTRY *wd);
s32 dic_delete(DIC_ENTRY *wd);
s32 dic_delete(DIC_ENTRY *wd) {
    char yomi[0x50];
    u8 *p;
    u8 *end;
    s32 isnew = 1;
    s32 ret;
    s16 n;

    if (dic_fd == -1) {
        return -3;
    }
    if (dic_rw == 0x8000) {
        return -6;
    }
    strncpy(yomi, wd->yomi, wd->len);
    yomi[wd->len] = 0;
    p = load_page(srch_page(yomi));
    end = end_page(p);
    while (p < end) {
        n = p[2];
        ret = ask_strncmp(p + 3, yomi, n);
        if (ret == 0) {
            if (n == wd->len) {
                isnew = 0;
                break;
            }
        } else if (ret > 0) {
            break;
        }
        p += (u16)(p[0] + (p[1] << 8));
    }
    if (isnew) {
        return 0;
    }
    ret = delwd(p, wd);
    if (ret == 0) {
        return 0;
    }
    if (ret == -1) {
        ret = (u16)(p[0] + (p[1] << 8));
        shiftpage(p + ret, end + 2, -ret);
    } else {
        shiftpage(p + (u16)(p[0] + (p[1] << 8)) + ret, end + 2, -ret);
    }
    init_entid_tab();
    update_nowpage();
    return 3;
}

s32 delwd(u8 *p, DIC_ENTRY *wd) {
    u8 kbuf[0x80];
    u8 *top;
    u8 *end;
    u8 *k;
    s32 size;
    u8 *q;
    s32 klen;
    s32 len;
    s32 n;

    setkbuf(wd->kanji, kbuf);
    klen = setkbuflen(wd->kanji);
    kbuf[klen] = 0;
    top = p;
    len = (u16)(p[0] + (p[1] << 8));
    end = p + len;
    p = p + p[2] + 3;
    q = p;
    while (p < end) {
        p += 2;
        if (*p < 0xC) {
            p++;
        }
        k = p;
        p = next_wd(p, end);
        n = p - k;
        if (*q == wd->hinsi && n == klen && ask_strncmp(k, kbuf, n) == 0) {
            break;
        }
        q = p;
    }
    size = p - q;
    if (size > 0) {
        if (q == top + top[2] + 3 && p == end) {
            return -1;
        }
        shiftpage(p, end, -size);
        len -= size;
        top[0] = len % 256;
        top[1] = len / 256;
    }
    return size;
}

typedef struct {
    char *yomi;
    s16 len;
    u8 unk6;
    u8 hinsi;
} DIC_WORD;
s32 dic_tmptouroku(DIC_WORD *wd);
s32 dic_tmptouroku(DIC_WORD *wd) {
    char yomi[0x50];

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    strncpy(yomi, wd->yomi, wd->len);
    if (wd->hinsi == 0x28 || wd->hinsi == 0x29) {
        wd->hinsi = 0x27;
    }
    yomi[wd->len] = 0;
    tmp_touroku(yomi, wd, 1);
    return 3;
}

s32 isnum(u8 *s);
s32 dic_newlearn(DIC_WORD *wd, u64 *entid, s32 num);
s32 dic_newlearn(DIC_WORD *wd, u64 *entid, s32 num) {
    char yomi[0x50];
    s32 rtime;

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    strncpy(yomi, wd->yomi, wd->len);
    yomi[wd->len] = 0;
    if (isnum((u8 *)yomi)) {
        wd->hinsi = 0x1F;
    }
    rtime = get_maxtime(entid, num);
    rtime++;
    if (rtime == 0xFF) {
        clear_allrtime(entid, num);
        rtime = 1;
    }
    tmp_touroku(yomi, wd, rtime);
    update_entid_rtime(entid, num, rtime);
    return 3;
}

s32 isnum(u8 *s) {
    u8 c;

    while ((c = *s) != 0) {
        if (c < '0' || c > '9') {
            return 0;
        }
        s++;
    }
    return 1;
}

s32 dic_freeentid(s32 arg0, M2C_UNK arg1);
s32 dic_freeentid(s32 arg0, M2C_UNK arg1) {
    free_entid_tab(/* u64+0x0 */ arg0, /* u64+0x4 */ arg1);
    return 3;
}

extern s32 gaku_mode;
s32 dic_getgaku(void);
s32 dic_getgaku(void) {
    return gaku_mode;
}

extern s32 suji_mode;
s32 dic_get1num(s32 arg0, s32 arg1, s32 arg2);
s32 dic_get1num(s32 arg0, s32 arg1, s32 arg2) {
    if (dic_fd == -1) {
        return -3;
    }
    if (set_num(arg0, arg1, arg2, suji_mode) == 0) {
        set_num(arg0, arg1, arg2, 0);
    }
    return 1;
}

typedef struct {
    s16 mode;
    s16 unk_2;
    u8 unk_4;
    u8 str[1];
} DIC_NUM;
extern u8 *num_chars[3];
s32 set_num(s32 num, s32 len, s32 arg2, s32 mode) {
    u8 *s = (u8 *)num;
    DIC_NUM *out = (DIC_NUM *)arg2;
    u8 *p;
    u8 *top;
    s32 i;
    s32 keta;
    s32 c;
    s32 mod;
    s32 k;

    if (mode >= 2 && (s16)len > 13) {
        return 0;
    }
    out->mode = mode;
    out->unk_2 = 0;
    out->unk_4 = 0;
    p = out->str;
    top = p;
    for (i = 0; i < (s16)len; i++) {
        c = s[i] - '0';
        if (mode < 2) {
            p[0] = num_chars[mode][c * 2];
            p[1] = num_chars[mode][c * 2 + 1];
            p += 2;
        } else {
            keta = (s16)len - i - 1;
            mod = keta % 4;
            if (c != 0 && !(mode == 2 && c == 1 && (mod == 1 || mod == 2))) {
                k = (c > 0 && c <= 3) ? mode - 1 : 1;
                p[0] = num_chars[k][c * 2];
                p[1] = num_chars[k][c * 2 + 1];
                p += 2;
            }
            if (keta != 0 && (mod != 0 || top != p) && (mod == 0 || c != 0)) {
                if (mod == 0) {
                    k = keta / 4 + 6;
                } else if (mod == 1) {
                    k = mode == 2 ? 4 : 0;
                } else {
                    k = mod + 3;
                }
                p[0] = num_chars[2][k * 2];
                p[1] = num_chars[2][k * 2 + 1];
                p += 2;
                if (mod == 0) {
                    top = p;
                }
            }
        }
    }
    if (p == out->str) {
        return 0;
    }
    *p++ = 0;
    return (s32)p;
}
