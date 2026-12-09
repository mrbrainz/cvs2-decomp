#include "common.h"
#include "plw.h"

typedef struct HashNode {
    u8 *rec;
    struct HashNode *next;
} HashNode;
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s32 unk_8;
    u8 *rec;
} SynOut;

void setkbuf(u8 *s, u8 *dst);
typedef struct {
    char *yomi;
    s16 len;
    u8 unk_06;
    u8 hinsi;
    u8 unk_08;
    u8 pad_09[3];
    u8 *kbuf;
} DicWord;
void upd_record(u8 *rec, s32 size, DicWord *wd, s8 rtime);
void upd_record(u8 *rec, s32 size, DicWord *wd, s8 rtime) {
    s32 len = (u16)(rec[0] + (rec[1] << 8));

    size += len;
    rec[0] = size % 256;
    rec[1] = size / 256;
    rec += len;
    rec[0] = wd->hinsi;
    rec[1] = rtime;
    rec += 2;
    if (wd->unk_08 != 0 || wd->hinsi >= 0x2D) {
        *rec++ = wd->unk_08;
    }
    setkbuf(wd->kbuf, rec);
}

s32 ask_strncmp(u8 *, u8 *, s32);
s32 tmpoffset(u8 *);
extern u8 temp_updated;
HashNode **srch_node(u8 *, s16, HashNode **);
HashNode *alloc_node(void);
u8 *alloc_record(s32);
s32 tmp_touroku(u8 *yomi, DicWord *wd, s32 rtime);
s32 tmp_touroku(u8 *yomi, DicWord *wd, s32 rtime) {
    HashNode *node;
    HashNode **link;
    HashNode *new_node;
    u8 *rec;
    s32 size;

    temp_updated = 1;
    link = srch_node(yomi, wd->len, &node);
    rec = node->rec;
    if (rec[2] == wd->len && ask_strncmp(yomi, rec + 3, wd->len) == 0) {
        rec[2] = 0;
        *link = node->next;
        clear_entid_tmp(tmpoffset(node->rec));
        free_node(node);
    }
    new_node = alloc_node();
    rec = alloc_record(size = newwdlen(wd));
    set_record(rec, size, wd, rtime);
    link = srch_node(yomi, wd->len, &node);
    new_node->rec = rec;
    new_node->next = node;
    *link = new_node;
    return 0;
}

s32 hashfunc(u8 *);
extern s32 (*api_func[63])(s32 *);
extern HashNode *hash_tab[];
s16 prefix(u8 *, u8 *, s16);
s32 tmp_snssyn(u8 *yomi, s32 len, SynOut *out);
s32 tmp_snssyn(u8 *yomi, s32 len, SynOut *out) {
    HashNode *node;
    u8 *rec;
    u8 *found;
    s16 maxlen;
    s16 foundlen;
    s32 reclen;
    s16 n;
    s32 cmp;

    out->unk_4 = out->unk_6 = 0;
    maxlen = foundlen = 0;
    for (node = hash_tab[hashfunc(yomi)]; node != 0; node = node->next) {
        rec = node->rec;
        reclen = (s16)rec[2];
        n = prefix(rec + 3, yomi, reclen);
        if (n >= maxlen) {
            maxlen = n + 1;
        }
        cmp = ask_strncmp(rec + 3, yomi, reclen);
        if (cmp == 0) {
            if (reclen == (s16)len) {
                return 2;
            }
            foundlen = reclen;
            found = rec;
        } else if (cmp > 0) {
            if (ask_strncmp(rec + 3, yomi, (s16)len) == 0) {
                return 2;
            }
            break;
        }
    }
    if (foundlen == 0) {
        out->unk_2 = -1;
        return 0;
    }
    out->unk_0 = 0;
    out->unk_2 = tmpoffset(found);
    out->unk_4 = foundlen;
    out->unk_6 = maxlen;
    out->rec = found;
    return 1;
}

extern HashNode *hash_tab[];
s32 tmp_getsyn(u8 *arg0, s32 arg1, SynOut *arg2);
s32 tmp_getsyn(u8 *arg0, s32 arg1, SynOut *arg2) {
    u8 *rec;
    HashNode *node;
    s16 len;
    s32 cmp;

    for (node = hash_tab[hashfunc(arg0)]; node != 0; node = node->next) {
        rec = node->rec;
        len = rec[2];
        cmp = ask_strncmp(rec + 3, arg0, len);
        if (cmp == 0) {
            if (len == (s16)arg1) {
                break;
            }
        } else if (cmp > 0) {
            arg2->unk_2 = -1;
            return 0;
        }
    }
    if (node == 0) {
        arg2->unk_2 = -1;
        return 0;
    }
    arg2->unk_0 = 0;
    arg2->unk_2 = tmpoffset(rec);
    arg2->rec = rec;
    return 1;
}

extern s32 temp_page;u8 *load_temp(s32);
char *strncpy(char *, char *, s16);
void shift_temp(s32 no);
void shift_temp(s32 no) {
    char yomi[0x5C];
    HashNode *node;
    s16 len;
    s32 size;
    u8 *rec;
    u8 *dst;
    u8 *top;

    if (temp_page == (s16)(no >> 12)) {
        return;
    }
    top = rec = load_temp(no);
    dst = alloc_record(size = (u16)(rec[0] + (rec[1] << 8)));
    if ((s16)(no >> 12) == temp_page) {
        return;
    }
    len = rec[2];
    strncpy(yomi, (char *)rec + 3, len);
    yomi[len] = 0;
    srch_node((u8 *)yomi, len, &node);
    if (node->rec == rec) {
        node->rec = dst;
        while (size--) {
            *dst++ = *rec++;
        }
        top[2] = 0;
        clear_entid_tmp(no);
    }
}

extern u8 temp_updated;
void update_nowtmp(void);
void update_nowtmp(void) {
    temp_updated = 1;
}

s32 iskanji(s32 arg0);
s32 iskanji(s32 arg0);
s32 setkbuflen(u8 *s);
s32 setkbuflen(u8 *s) {
    s32 len = 0;

    while (*s != 0) {
        if (iskanji(*s)) {
            s += 2;
        } else {
            s += 1;
        }
        len += 2;
    }
    return len;
}

void setkbuf(u8 *s, u8 *dst) {
    while (*s != 0) {
        if (iskanji(*s)) {
            *dst++ = *s++;
        } else {
            *dst++ = 0xFF;
        }
        *dst++ = *s++;
    }
}

s32 getkbuflen(u8 *p, u8 *end);
s32 getkbuflen(u8 *p, u8 *end) {
    s32 len = 0;

    while (p < end && *p >= 0x39) {
        if (*p == 0xFF) {
            len += 1;
        } else {
            len += 2;
        }
        p += 2;
    }
    return len;
}

void getkbuf(u8 *dst, u8 *p, u8 *end);
void getkbuf(u8 *dst, u8 *p, u8 *end) {
    while (p < end && *p >= 0x39) {
        if (*p == 0xFF) {
            p++;
        } else {
            *dst++ = *p++;
        }
        *dst++ = *p++;
    }
    *dst = 0;
}

s32 iskanji(s32 arg0) {
    s32 c = arg0 & 0xFF;
    if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        return 1;
    }
    return 0;
}

s32 api_funcent(s32 *arg);
s32 api_funcent(s32 *arg) {
    s32 no = *arg;

    if (no <= 0 || no > sizeof(api_func) / sizeof(api_func[0])) {
        return -1;
    }
    return api_func[no - 1](arg + 1);
}
