#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK strcpy(M2C_UNK *, s32);
extern u8 mydicname[];
void set_dicname();
s32 FAskRom_Write();
s32 d_write();
s32 FAskRom_Seek();
s32 d_seek();
s32 FAskRom_Read();
s32 d_read();
s32 FAskRom_Open();
s32 d_open();
s32 FAskRom_Close();
s32 d_close();

s32 set_num(s32, s32, s32, s32);
extern s32 dic_fd;
extern s32 suji_mode;
s32 dic_getallnum(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
s32 dic_getallnum(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 v;
    s32 i;

    if (dic_fd == -1) {
        return -3;
    }
    *arg3 = 0;
    v = set_num(arg0, arg1, arg2, suji_mode);
    i = 0;
    if (v != 0) {
        arg2 = v;
        *arg3 += 1;
    }
    for (i = 0; i < 4; i++) {
        if (i != suji_mode) {
            v = set_num(arg0, arg1, arg2, i);
            if (v != 0) {
                arg2 = v;
                *arg3 += 1;
            }
        }
    }
    return 1;
}

s32 ask_strncmp(s8 *arg0, u8 *arg1, s32 arg2);
s32 ask_strncmp(s8 *arg0, u8 *arg1, s32 arg2) {
    s32 temp_v0;
    s8 temp_a3;
    u32 n = arg2;

    while (n-- != 0) {
        temp_a3 = *arg0;
        temp_v0 = (temp_a3 & 0xFF) - *arg1;
        if (temp_v0 != 0) {
            return temp_v0;
        }
        if ((s8) temp_a3 == 0) {
            return 0;
        }
        arg0 += 1;
        arg1 += 1;
    }
    return 0;
}

s32 d_open() {
    return FAskRom_Open();
}

s32 d_read() {
    return FAskRom_Read();
}

s32 d_write() {
    return FAskRom_Write();
}

s32 d_close() {
    return FAskRom_Close();
}

s32 d_seek() {
    return FAskRom_Seek();
}

void set_dicname(s32 arg0) {
    strcpy((void *)mydicname, arg0);
}

extern s32 dic_fd;
extern s32 dic_rw;
s32 open_dic(void);
s32 open_dic(void) {
    s32 fd;

    fd = d_open(mydicname, dic_rw);
    if (fd == -1) {
        dic_fd = -1;
        return -1;
    }
    dic_fd = fd;
    return 0;
}

s32 close_dic(void);
s32 close_dic(void) {
    if (d_close(dic_fd) == -1) {
        dic_fd = -1;
        return -1;
    }
    dic_fd = -1;
    return 0;
}

s32 seek_dic(s64 arg0);
s32 seek_dic(s64 arg0) {
    if (d_seek(dic_fd, arg0, 0) == -1) {
        if (open_dic() != 0) {
            return -1;
        }
        if (d_seek(dic_fd, arg0, 0) == -1) {
            return -1;
        }
    }
    return 0;
}

void init_entid_tab(void);
void init_page_tab(void);
void init_page();
void init_page(void) {
    init_page_tab();
    init_entid_tab();
}

s32 seek_dic(s64 arg0);
extern s32 entry2upd;
extern u8 header[];
extern s32 mainlower;
extern s32 mainupper;
extern s32 old_suji;
extern s32 old_temp;
extern s32 suji_mode;
extern s32 temp_page;
extern s32 title[];
s32 read_head(void);
s32 read_head(void) {
    s32 n;
    u8 *h;

    if (seek_dic(0) == -1) {
        return -1;
    }
    n = d_read(dic_fd, (void *)header, 0x400);
    if (n != 0x400) {
        return -1;
    }
    h = header;
    if (ask_strncmp((void *)h, (u8 *)title, strlen((u8 *)title)) != 0) {
        return -1;
    }
    mainlower = 0;
    mainupper = h[0x2E] + (h[0x2F] << 8);
    old_temp = temp_page = h[0x30] + (h[0x31] << 8);
    old_suji = suji_mode = h[0x34] + (h[0x35] << 8);
    entry2upd = 0;
    return 0;
}

extern s32 entry2upd;
extern s32 gaku_mode;
extern u8 header[];
extern s32 old_suji;
extern s32 old_temp;
extern s32 suji_mode;
extern s32 temp_page;
s32 flush_head(void);
s32 flush_head(void) {
    u8 *p = header + 0x30;

    if (temp_page == old_temp && suji_mode == old_suji && entry2upd == 0) {
        return 0;
    }
    p[0] = temp_page % 256;
    p[1] = temp_page / 256;
    p[2] = gaku_mode % 256;
    p[3] = gaku_mode / 256;
    p[4] = suji_mode % 256;
    p[5] = suji_mode / 256;
    if (seek_dic(0) == -1) {
        return -1;
    }
    if (d_write(dic_fd, header, 0x400) != 0x400) {
        return -1;
    }
    return 0;
}

extern u8 mainindex[];
s32 read_index(void);
s32 read_index(void) {
    if (seek_dic(0x400) == -1) {
        return -1;
    }
    if (d_read(dic_fd, mainindex, 0x1000) != 0x1000) {
        return -1;
    }
    return 0;
}

extern s32 entry2code;
s32 chk_entry2(u8 *arg0, s16 arg1);
s32 chk_entry2(u8 *arg0, s16 arg1) {
    s32 hi;
    s32 lo;
    s32 c = arg0[0];

    if (c < 0xA1) {
        return 0;
    }
    hi = c - 0xA1;
    if (arg1 == 1) {
        lo = 0;
    } else {
        lo = arg0[1];
        if (lo < 0xA1) {
            return 0;
        }
        lo -= 0xA0;
    }
    if ((1 << (lo & 7)) & *(u8 *)(entry2code + ((lo >> 3) + hi * 0xB))) {
        return 0;
    }
    return 1;
}

extern s32 entry2code;
extern s32 entry2upd;
void set_entry2(void *arg0, s16 arg1);
void set_entry2(void *arg0, s16 arg1) {
    s32 var_v1;
    u8 *temp_a0_2;
    s32 temp_t0;
    u8 temp_a0;
    u8 temp_a2;

    temp_a2 = M2C_FIELD(arg0, u8 *, 0);
    if ((s32) temp_a2 >= 0xA1) {
        temp_t0 = temp_a2 - 0xA1;
        if (arg1 == 1) {
            var_v1 = 0;
            goto block_5;
        }
        temp_a0 = M2C_FIELD(arg0, u8 *, 1);
        if ((s32) temp_a0 >= 0xA1) {
            var_v1 = temp_a0 - 0xA0;
block_5:
            temp_a0_2 = (u8 *) (entry2code + ((var_v1 >> 3) + (temp_t0 * 0xB)));
            *temp_a0_2 |= (u8) ((1 << (var_v1 & 7)) & 0xFF);
            entry2upd = 1;
        }
    }
}

extern s32 mainlower;
extern s32 mainupper;
s32 srch_page(s32 arg0);
s32 srch_page(s32 arg0) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    s32 var_s3;

    var_s1 = mainlower;
    var_s0 = mainupper;
    if ((var_s1 + 1) < var_s0) {
        do {
            var_s3 = (var_s0 + var_s1) / 2;
            temp_v0 = ask_strncmp((s8 *) arg0, mainindex + (var_s3 * 4), 4);
            if (temp_v0 == 0) {
                return var_s3;
            }
            if (temp_v0 > 0) {
                var_s1 = var_s3;
            } else {
                var_s0 = var_s3;
            }
        } while ((var_s1 + 1) < var_s0);
    }
    temp_v0 = ask_strncmp((s8 *) arg0, mainindex + (var_s1 * 4), 4);
    var_s1 = temp_v0 < 0 ? var_s1 - 1 : var_s1;
    return var_s1;
}

s32 prefix(void *, M2C_UNK, M2C_UNK);
extern u8 mainindex[];
s32 page_fix(s32 arg0, s32 arg1);
s32 page_fix(s32 arg0, s32 arg1) {
    return (*(u8 *)(arg1 + prefix((u8 *)mainindex + ((arg0 + 1) * 4), arg1, 4)) == 0) ^ 1;
}

extern u8 mainindex[];
s32 calc_pulen(s32 arg0, s32 arg1);
s32 calc_pulen(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = prefix(mainindex + (arg0 * 4), arg1, 4);
    if (temp_v0 >= 4) {
        return temp_v0;
    }
    if (*(u8 *)(arg1 + temp_v0) == 0) {
        return temp_v0;
    }
    return temp_v0 + 1;
}

s32 prefix(void *a0, M2C_UNK a1, M2C_UNK a2) {
    u8 *arg0 = a0;
    u8 *arg1 = (u8 *)a1;
    s32 arg2 = (s32)a2;
    s32 n = 0;
    if (0 < arg2) {
        do {
            if (*arg0 != *arg1) {
                break;
            }
            if (*arg0 == 0) {
                break;
            }
            n++;
            arg0++;
            arg1++;
        } while (n < arg2);
    }
    return n;
}

struct Entry { s32 no; s32 dirty; struct Entry *next; u8 data[0x400]; };
struct LPage;
extern struct LPage *page_top;
extern struct Entry page_tab[];
void init_page_tab(void) {
struct Entry *p; page_top = (struct LPage *)page_tab; p = page_tab;
do { p->no = -1; p->dirty = 0; p->next = p + 1; p++; } while (p < page_tab + 9);
p->no = -1; p->dirty = 0; p->next = 0;
}

s32 write_page(void *arg0);
s32 write_page(void *arg0) {
    s32 var_v0;

    if (seek_dic((s64)*(s32 *)arg0 * 0x400 + 0x3400) == -1) {
        return -1;
    }
    var_v0 = d_write(dic_fd, (u8 *)arg0 + 0xC, 0x400);
    if (var_v0 != 0x400) {
        return -1;
    }
    return 0;
}

extern s32 dic_fd;
s32 read_page(s32 *arg0);
s32 read_page(s32 *arg0) {
    if (seek_dic(((s64)*arg0 << 0xA) + 0x3400) == -1) {
        return -1;
    }
    d_read(dic_fd, (char *)arg0 + 0xC, 0x400);
    return 0;
}

s32 write_page(void *arg0);
typedef struct LPage {
    s32 no;
    s32 dirty;
    struct LPage *next;
} LPage;
extern LPage *page_top;
void *load_page(s32 arg0);
void *load_page(s32 arg0) {
    LPage *p;
    LPage *prev;

    p = page_top;
    prev = 0;
    while (1) {
        if (p->no == arg0) {
            if (prev != 0) {
                prev->next = p->next;
                p->next = page_top;
                page_top = p;
            }
            return (u8 *) p + 0xC;
        }
        if (p->next == 0) {
            break;
        }
        prev = p;
        p = p->next;
    }
    prev->next = 0;
    p->next = page_top;
    page_top = p;
    if (p->dirty == 1) {
        write_page(p);
    }
    p->no = arg0;
    p->dirty = 0;
    read_page((s32 *) p);
    return (u8 *) p + 0xC;
}

#define M2C_MACROS_H
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
extern struct LPage *page_top;
void update_nowpage();
void update_nowpage(void) {
    M2C_FIELD(page_top, s32 *, 4) = 1;
}

void flush_pages();
void flush_pages(void) {
    void *var_s0;

    var_s0 = page_top;
    if (var_s0 != 0) {
        do {
            if (M2C_FIELD(var_s0, s32 *, 4) == 1) {
                write_page(var_s0);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 8);
        } while (var_s0 != 0);
    }
}

typedef struct { s8 f; s8 pad[7]; } EntId;
extern u8 entid_tab[];
void init_entid_tab(void) {
    EntId *p = (EntId *)entid_tab;
    s32 i;
    for (i = 0; i < 0x80; i++) {
        p[i].f = 0;
    }
}

extern u8 entid_tab[];
s32 set_entid_tab(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 set_entid_tab(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *var_t2;
    s32 var_t3;
    s32 var_v0;
    u8 temp_t1;
    u8 *temp_t0;

    var_t2 = entid_tab;
    var_t3 = -1;
    var_v0 = 0;
loop_1:
    temp_t1 = *var_t2;
    if (temp_t1 == 0) {
        if (var_t3 == -1) {
            var_t3 = var_v0;
        }
        goto block_8;
    }
    if ((*(u16 *)(var_t2 + 2) == arg0) && (*(s16 *)(var_t2 + 4) == arg1) && (*(s16 *)(var_t2 + 6) == arg2)) {
        *var_t2 = (u8) (temp_t1 + 1);
        return var_v0;
    }
block_8:
    var_v0 += 1;
    var_t2 += 8;
    if (var_v0 >= 0x80) {
        if (var_t3 == -1) {
            return -1;
        }
        temp_t0 = entid_tab + (var_t3 * 8);
        *(s8 *)(temp_t0 + 0) = 1;
        *(s16 *)(temp_t0 + 2) = arg0;
        *(s16 *)(temp_t0 + 4) = arg1;
        *(s16 *)(temp_t0 + 6) = arg2;
        *(s8 *)(temp_t0 + 1) = arg3;
        return var_t3;
    }
    goto loop_1;
}

extern u8 entid_tab[];
s32 get_entid_tab(u64 arg0, s32 *arg1, s32 *arg2, s32 *arg3);
s32 get_entid_tab(u64 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    void *temp_v1;

    if (arg0 >= 0x80U) {
        return -1;
    }
    temp_v1 = (u8 *)entid_tab + ((s32)arg0 * 8);
    if (M2C_FIELD(temp_v1, u8 *, 0) == 0) {
        return -1;
    }
    *arg1 = (s32)M2C_FIELD(temp_v1, s16 *, 4);
    *arg2 = (s32)M2C_FIELD(temp_v1, s16 *, 6);
    *arg3 = (s32)M2C_FIELD(temp_v1, u8 *, 1);
    return M2C_FIELD(temp_v1, u16 *, 2);
}

s32 get_maxtime(s32 *arg0, s32 arg1);
s32 get_maxtime(s32 *arg0, s32 arg1) {
    s32 var_v0;
    s32 i;
    s32 temp_v1;
    u8 *temp_t0;

    var_v0 = 0;
    for (i = 0; i < arg1; i++, arg0 += 2) {
        temp_v1 = *arg0;
        if (temp_v1 >= 0 && temp_v1 < 0x80) {
            temp_t0 = entid_tab + (temp_v1 * 8);
            if (temp_t0[0] > 0) {
                u8 t = temp_t0[1];
                if (var_v0 < (s32) t) {
                    var_v0 = t;
                }
            }
        }
    }
    return var_v0;
}

s32 update_entid_rtime(s32 *arg0, s32 arg1, s8 arg2);
s32 update_entid_rtime(s32 *arg0, s32 arg1, s8 arg2) {
    s32 *var_a0;
    s32 temp_v0;
    s32 var_a3;
    void *temp_t0;

    var_a0 = arg0;
    var_a3 = 0;
    if (var_a3 < arg1) {
        do {
            temp_v0 = *var_a0;
            if ((temp_v0 >= 0) && (temp_v0 < 0x80)) {
                temp_t0 = (u8 *)entid_tab + (temp_v0 * 8);
                if ((s32) M2C_FIELD(temp_t0, u8 *, 0) > 0) {
                    M2C_FIELD(temp_t0, s8 *, 1) = arg2;
                }
            }
            var_a3 += 1;
            var_a0 += 2;
        } while (var_a3 < arg1);
    }
    return 0;
}

extern u8 entid_tab[];
s32 free_entid_tab(u64 arg0);
s32 free_entid_tab(u64 arg0) {
    u8 *temp_v1;
    u8 temp_v0;

    if (arg0 >= 0x80U) {
        return -1;
    }
    temp_v1 = (u8 *)entid_tab + ((s32)arg0 * 8);
    temp_v0 = *temp_v1;
    if (temp_v0 == 0) {
        return -1;
    }
    *temp_v1 = temp_v0 - 1;
    return 0;
}

typedef struct {
    u8 pad[6];
    s16 v;
} EntIdEntry;
void clear_entid_tmpall(s32 arg0);
void clear_entid_tmpall(s32 arg0) {
    s32 var_a2;
    EntIdEntry *p;

    var_a2 = 0;
    p = (EntIdEntry *)entid_tab;
    do {
        if (arg0 == (s16)(p->v >> 12)) {
            p->v = -1;
        }
        var_a2 += 1;
        p += 1;
    } while (var_a2 < 0x80);
}

void clear_entid_tmp(s32 arg0) {
    s32 i;
    u8 *p;
    p = entid_tab;
    i = 0;
    do {
        if (arg0 == *(s16 *)(p + 6)) {
            *(s16 *)(p + 6) = -1;
        }
        i += 1;
        p += 8;
    } while (i < 0x80);
}

extern u8 temp_updated;
void init_hash_tab(void);
void init_node_tab(void);
s32 read_temp(void);
void reset_temp(void);

void init_temp(void) {
    init_node_tab();
    init_hash_tab();
    if (read_temp() == -1) {
        reset_temp();
    }
    temp_updated = 0;
}

M2C_UNK write_temp(void);
extern u8 temp_updated;
void flush_temp();
void flush_temp(void) {
    if (temp_updated != 0) {
        write_temp();
    }
}

extern void *freelist;
extern u8 node_tab[];
void init_node_tab(void) {
    u8 *p = node_tab;
    do {
        *(u8 **)(p + 4) = p + 8;
        p += 8;
    } while (p < node_tab + 0xFF8);
    *(s32 *)(p + 4) = 0;
    freelist = node_tab;
}

extern s32 hash_tab[];
void init_hash_tab(void) {
    s32 i;
    s32 *p;
    p = hash_tab;
    i = 0;
    do {
        i += 2;
        p[0] = 0;
        p[1] = 0;
        p += 2;
    } while (i < 0x50);
}

typedef struct { u8 b0; u8 b1; u8 pad[0x3FE]; } TempPage;
extern void *temp_end;
extern u8 temp_pages[];
extern void *temp_top;
void reset_temp(void) {
    TempPage *p = (TempPage *)temp_pages;
    s32 i;
    for (i = 0; i < 8; i++) {
        p[i].b1 = 0;
        p[i].b0 = 0;
    }
    temp_top = temp_pages;
    temp_page = 0;
    temp_end = temp_pages + 0x400;
}

s32 hashfunc();
s32 hashfunc(u8 *arg0) {
    u8 temp_v1;

    temp_v1 = *arg0;
    if ((s32) temp_v1 >= 0xA0) {
        if ((s32) temp_v1 < 0xF0) {
            return temp_v1 - 0xA0;
        }
    }
    return 0;
}

extern void *freelist;
M2C_UNK page_gc(void);
void *alloc_node(void);
void *alloc_node(void) {
    void *node;

    if (freelist == 0) {
        page_gc();
    }
    node = freelist;
    freelist = M2C_FIELD(node, void **, 4);
    return node;
}

#define M2C_MACROS_H
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
extern void *freelist;
void free_node();
void free_node(void *arg0) {
    M2C_FIELD(arg0, void **, 4) = (void *) freelist;
    freelist = arg0;
}

void *alloc_record(s32 arg0);
void *alloc_record(s32 arg0) {
    u8 *p;

    if ((u8 *)temp_top > (u8 *)temp_end - arg0 - 2) {
        page_gc();
    }
    p = temp_top;
    temp_top = p + arg0;
    ((u8 *)temp_top)[0] = 0;
    ((u8 *)temp_top)[1] = 0;
    return p;
}

typedef struct SNode {
    u8 *ent;
    struct SNode *next;
} SNode;
SNode **srch_node(u8 *arg0, s16 arg1, SNode **arg2);
SNode **srch_node(u8 *arg0, s16 arg1, SNode **arg2) {
    SNode *prev;
    SNode *cur;
    s32 h;
    s32 r;
    s16 len;

    prev = 0;
    cur = (SNode *)hash_tab[h = hashfunc(arg0)];
    if (cur != 0) {
        for (;;) {
            len = cur->ent[2];
            r = ask_strncmp((s8 *)(cur->ent + 3), arg0, len);
            if (r == 0) {
                if (arg1 == len) {
                    break;
                }
            } else if (r > 0) {
                break;
            }
            prev = cur;
            cur = cur->next;
            if (cur == 0) {
                break;
            }
        }
    }
    *arg2 = cur;
    if (prev == 0) {
        return (SNode **)&hash_tab[h];
    }
    return &prev->next;
}

M2C_UNK page_gc(void) {
    extern char *strncpy(void *, void *, u32);
    u8 buf[0x5C];
    SNode *node;
    SNode **link;
    u8 *p;
    s16 len;

    *(u8 *)temp_top = 0;
    temp_top = (u8 *)temp_top + 1;
    *(u8 *)temp_top = 0;
    temp_page = (temp_page + 1) % 8;
    temp_top = temp_pages + (temp_page << 0xA);
    p = temp_top;
    temp_end = p + 0x400;
    while ((u16)(p[0] + (p[1] << 8)) != 0) {
        len = p[2];
        if (len != 0) {
            strncpy(buf, p + 3, len);
            buf[(s16)len] = 0;
            link = srch_node(buf, len, &node);
            if (node->ent == p) {
                *link = node->next;
                free_node(node);
            }
        }
        p += (u16)(p[0] + (p[1] << 8));
    }
    clear_entid_tmpall(temp_page);
}

extern u8 temp_pages[];
s32 tmpoffset(s32 arg0);
s32 tmpoffset(s32 arg0) {
    s32 temp_a0;
    s32 var_v0;

    temp_a0 = arg0 - (s32)temp_pages;
    var_v0 = temp_a0 >> 0xA;
    if (temp_a0 < 0) {
        var_v0 = (s32) (temp_a0 + 0x3FF) >> 0xA;
    }
    return (var_v0 << 0xC) | (temp_a0 % 1024);
}

void *load_temp(s32 arg0) {
    s16 page = arg0 >> 0xC;
    s16 off = arg0 & 0xFFF;
    return (void *)((s32)off + ((s32)temp_pages + (page << 0xA)));
}

s32 read_temp(void) {
    extern char *strncpy(void *, void *, u32);
    u8 buf[0x5C];
    SNode *node;
    SNode **link;
    SNode *n;
    u8 *p;
    s32 i;
    u8 *base;
    s16 len;

    if (seek_dic(0x1400) == -1) {
        return -1;
    }
    if (d_read(dic_fd, temp_pages, 0x2000) != 0x2000) {
        return -1;
    }
    base = temp_pages;
    for (i = 0; i < 8; i++) {
        p = base;
        while ((u16)(p[0] + (p[1] << 8)) != 0) {
            len = p[2];
            if (len != 0) {
                strncpy(buf, p + 3, len);
                buf[(s16)len] = 0;
                link = srch_node(buf, len, &node);
                n = alloc_node();
                n->ent = p;
                n->next = node;
                *link = n;
            }
            p += (u16)(p[0] + (p[1] << 8));
        }
        if (temp_page == i) {
            temp_top = p;
            temp_end = base + 0x400;
        }
        base += 0x400;
    }
    return 0;
}

M2C_UNK write_temp(void) {
    if (seek_dic(0x1400) == -1) {
        return -1;
    }
    if (d_write(dic_fd, temp_pages, 0x2000) != 0x2000) {
        return -1;
    }
    return 0;
}

s32 setkbuflen(s32);
s32 newwdlen(void *arg0);
s32 newwdlen(void *arg0) {
    s32 var_s0;

    if ((M2C_FIELD(arg0, u8 *, 8) != 0) || (var_s0 = 2, (((s32) M2C_FIELD(arg0, u8 *, 7) < 0x2D) == 0))) {
        var_s0 = 3;
    } else {
        var_s0 = 2;
    }
    return M2C_FIELD(arg0, s16 *, 4) + 3 + var_s0 + setkbuflen(M2C_FIELD(arg0, s32 *, 0xC));
}

s32 updwdlen(void *arg0);
s32 updwdlen(void *arg0) {
    s32 var_s0;

    if (M2C_FIELD(arg0, u8 *, 8) == 0 && M2C_FIELD(arg0, u8 *, 7) < 45) goto two;
    var_s0 = 3; goto done;
two:
    var_s0 = 2;
done:
    return var_s0 + setkbuflen(M2C_FIELD(arg0, s32 *, 0xC));
}

typedef struct {
    void *unk_00;
    s16 unk_04;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 pad9[3];
    s32 unk_0C;
} RecordInfo;
M2C_UNK setkbuf(s32, void *);
void set_record(u8 *arg0, s32 arg1, RecordInfo *arg2, s8 arg3);
void set_record(u8 *arg0, s32 arg1, RecordInfo *arg2, s8 arg3) {
    s32 var_v0;
    u8 temp_v1;

    arg0[0] = (s8)(arg1 % 256);
    var_v0 = arg1 >> 8;
    if (arg1 < 0) {
        var_v0 = (arg1 + 0xFF) >> 8;
    }
    arg0[1] = (s8)var_v0;
    arg0[2] = (s8)arg2->unk_04;
    arg0 += 3;
    strncpy((char *)arg0, (char *)arg2->unk_00, arg2->unk_04);
    arg0 += arg2->unk_04;
    arg0[0] = arg2->unk_07;
    arg0[1] = arg3;
    temp_v1 = arg2->unk_08;
    arg0 += 2;
    if ((temp_v1 != 0) || (arg2->unk_07 >= 0x2D)) {
        *arg0++ = temp_v1;
    }
    setkbuf(arg2->unk_0C, arg0);
}
