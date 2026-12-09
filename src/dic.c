#include "common.h"
#include "plw.h"
#include "m2c.h"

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

INCLUDE_ASM("asm/nonmatchings/dic", dic_snssyn);

INCLUDE_ASM("asm/nonmatchings/dic", main_snssyn);

INCLUDE_ASM("asm/nonmatchings/dic", set_synref);

s32 exist_synref(u8 *p, u8 *ref);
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

u8 *next_wd(u8 *p, u8 *end);
u8 *next_wd(u8 *p, u8 *end) {
    for (; p < end; p += 2) {
        if (*p <= 0x38) {
            break;
        }
    }
    return p;
}

INCLUDE_ASM("asm/nonmatchings/dic", dic_getsyn);

INCLUDE_ASM("asm/nonmatchings/dic", main_getsyn);

u8 *load_page(s32 page);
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

INCLUDE_ASM("asm/nonmatchings/dic", get1wd);

void getkbuf(void *, void *);
void set_wds(void *arg0, u8 *arg1, void *arg2, s16 arg3);
void set_wds(void *arg0, u8 *arg1, void *arg2, s16 arg3) {
    M2C_FIELD(arg0, s16 *, 0) = arg3;
    M2C_FIELD(arg0, s16 *, 2) = arg1[1];
    arg1 += 2;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    if (arg1[0] < 0xC) {
        arg1 += 1;
    }
    getkbuf((u8 *)arg0 + 5, arg1);
}

INCLUDE_ASM("asm/nonmatchings/dic", dic_getallwd);

INCLUDE_ASM("asm/nonmatchings/dic", getallwd);

u8 *ins_wds(u8 *p, s32 rtime, s32 size, s32 len);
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

u8 *next_wd(u8 *p, u8 *end);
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

INCLUDE_ASM("asm/nonmatchings/dic", dic_touroku);

u8 *end_page(u8 *arg0);
u8 *end_page(u8 *arg0) {
    s32 len;

    while ((len = (u16)(arg0[0] + (arg0[1] << 8))) != 0) {
        arg0 += len;
    }
    return arg0;
}

void shiftpage(u8 *top, u8 *end, s32 n);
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

INCLUDE_ASM("asm/nonmatchings/dic", dic_delete);

INCLUDE_ASM("asm/nonmatchings/dic", delwd);

char *strncpy(char *, char *, s16);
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

INCLUDE_ASM("asm/nonmatchings/dic", set_num);
