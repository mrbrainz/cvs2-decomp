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
M2C_UNK LoadBinReq(M2C_UNK, u8 *);
extern u8 *RAM_FREE_WORK_START;
s32 LoadBin(s32, u8 *, s32);
void load_req_win_message();

extern s8 stage_type;
void light_set_stage();
void light_set_stage(void) {
    s32 var_a0;
    s8 temp_v0;

    var_a0 = 0;
    if (stage_type == 2) {
        var_a0 = 2;
    }
    if (stage_type == 4) {
        temp_v0 = Sys->unk_03B[0xC6];
        if (temp_v0 == 0) {
            var_a0 = 3;
        }
        if (temp_v0 > 0) {
            var_a0 = 4;
        }
    }
    if ((stage_type == 7) && (Sys->unk_03B[0xC6] >= 2)) {
        var_a0 = 5;
    }
    light_set(var_a0);
}

M2C_UNK load_set(s32);
M2C_UNK load_sub();
void load();
void load(s32 arg0) {
    load_sub();
    load_set(arg0);
}

void load_tex_player(PLW *);
extern u8 em_tbl_tbl[];
extern u8 pl_hit_tbl[];
extern u8 pl_pak_tbl[];
extern u8 pl_table_bin[];
extern u8 pl_tbl_tbl[];
void load_player(PLW *wk);
void load_player(PLW *wk) {
    u8 *var_s0;
    s32 temp_a2;
    s32 temp_s1;
    PLW *base;

    base = wk;
    var_s0 = RAM_FREE_WORK_START + *(s8 *)((u8 *) base + 0x548) * 0x180000 + 0x200000;
    *(u8 **)((u8 *) base + 0x54C) = var_s0;
    temp_a2 = *(s8 *)((u8 *) base + 0x54A);
    *(s8 *)((u8 *) base + 1) = temp_a2;
    *(u8 *)((u8 *) base + 3) = 0xFF;
    temp_s1 = temp_a2 * 2;
    *(u8 **)((u8 *) base + 0xA0) = pl_table_bin + (*(s8 *)((u8 *) base + 0x548) << 6);
    *(s16 *)((u8 *) base + 0xA6) = *(s8 *)((u8 *) base + 0x548) ? 8 : 0;
    LoadBin(*(u16 *)(pl_pak_tbl + temp_s1), var_s0, 1);
    LoadBin(*(u16 *)(pl_tbl_tbl + temp_s1), var_s0 + 0x150000, 1);
    LoadBin(*(u16 *)(pl_hit_tbl + temp_s1), var_s0 + 0x15A000, 1);
    LoadBin(*(u16 *)(em_tbl_tbl + temp_s1), var_s0 + 0x167000, 1);
    load_tex_player(base);
}

void load_req_player(PLW *wk, s32 arg1, s32 arg2);
void load_req_player(PLW *wk, s32 arg1, s32 arg2) {
    u8 *base;
    u8 *var_s0;

    base = (u8 *)wk;
    var_s0 = RAM_FREE_WORK_START + *(s8 *)(base + 0x548) * 0x180000 + 0x200000;
    *(u8 **)(base + 0x54C) = var_s0;
    if (arg2 == 1) {
        var_s0 = RAM_FREE_WORK_START;
    }
    *(u8 *)(base + 3) = 0xFF;
    *(u8 **)(base + 0xA0) = pl_table_bin + (*(s8 *)(base + 0x548) << 6);
    *(s16 *)(base + 0xA6) = *(s8 *)(base + 0x548) ? 8 : 0;
    LoadBinReq(((u16 *)pl_pak_tbl)[arg1], var_s0);
    LoadBinReq(((u16 *)pl_tbl_tbl)[arg1], var_s0 + 0x150000);
    LoadBinReq(((u16 *)pl_hit_tbl)[arg1], var_s0 + 0x15A000);
    LoadBinReq(((u16 *)em_tbl_tbl)[arg1], var_s0 + 0x167000);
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
M2C_UNK memcpy(s32, u8 *, M2C_UNK);
void load_cpy_player();
void load_cpy_player(PLW *arg0) {
    memcpy(M2C_FIELD(arg0, s32 *, 0x54C), RAM_FREE_WORK_START, 0x180000);
}

s32 load_feplib(void) {
    return LoadBin(2, RAM_FREE_WORK_START + 0x470000, 1);
}

void load_win_message(void) {
    LoadBin(7, RAM_FREE_WORK_START + 0x300000, 1);
}

void load_req_win_message(void) {
    LoadBinReq(7, RAM_FREE_WORK_START);
}

s32 load_demo_message(void) {
    return LoadBin(6, RAM_FREE_WORK_START + 0x4A9000, 1);
}

void load_player_edit(void) {
    LoadBin(M2C_FIELD(Sys, s8 *, 0x162) + 0x7D, RAM_FREE_WORK_START + 0x5A0000, 1);
}

s32 demo_face_lr_check(s32 arg0, s32 arg1, s32 arg2);
s32 demo_face_lr_check(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_v0 = arg0;
    if (arg2 > 0) {
        var_v0 += 0x30;
    }
    if (arg1 != 0) {
        if (arg2 < 0) {
            if (arg0 == 8) var_v0 = 0x30;
            if (arg0 == 9) var_v0 = 0x31;
            if (arg0 == 0x12) var_v0 = 0x32;
            if (arg0 == 0x19) var_v0 = 0x33;
            if (arg0 == 0x23) var_v0 = 0x34;
            if (arg0 == 0x2F) var_v0 = 0x35;
        } else {
            if (arg0 == 8) var_v0 = arg2 + 0x60;
            if (arg0 == 9) var_v0 = arg2 + 0x62;
            if (arg0 == 0x12) var_v0 = arg2 + 0x64;
            if (arg0 == 0x19) var_v0 = arg2 + 0x66;
            if (arg0 == 0x23) var_v0 = arg2 + 0x68;
            if (arg0 == 0x2F) var_v0 = arg2 + 0x6A;
        }
    }
    return var_v0;
}

s32 demo_face_lr_check(s32 arg0, s32 arg1, s32 arg2);
typedef struct { s32 face; u8 *adrs; } FaceEnt;
static s32 sort_player_face(s32 arg0, void *arg);
static s32 sort_player_face(s32 arg0, void *arg) {
    FaceEnt *q;
    s32 i;
    s32 n;
    PLW *p;
    FaceEnt *e;
    s32 j;
    FaceEnt tmp;

    n = 0;
    if (arg0 & 1) {
        p = player_work;
        for (i = 0, e = ((FaceEnt *)arg); i < p->unk_518[0x15]; i++) {
            e->face = demo_face_lr_check(p->unk_518[4 + i], 0, p->unk_518[0x25]);
            n++;
            e->adrs = RAM_FREE_WORK_START + i * 0x15000 + 0x758000;
            e++;
        }
    }
    if (arg0 & 2) {
        p = &player_work[1];
        q = ((FaceEnt *)arg) + n;
        for (i = 0; i < p->unk_518[0x15]; i++) {
            q->face = demo_face_lr_check(p->unk_518[4 + i], 1, p->unk_518[0x25]);
            n++;
            q->adrs = RAM_FREE_WORK_START + (i + 3) * 0x15000 + 0x758000;
            q++;
        }
    }
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (((FaceEnt *)arg)[i].face > ((FaceEnt *)arg)[j].face) {
                tmp = ((FaceEnt *)arg)[i];
                ((FaceEnt *)arg)[i] = ((FaceEnt *)arg)[j];
                ((FaceEnt *)arg)[j] = tmp;
            }
        }
    }
    return n;
}

static s32 sort_player_face(s32 arg0, void *arg);
void load_player_face(s32 arg0);
void load_player_face(s32 arg0)
{
  struct 
  {
    s32 a;
    s32 b;
  } sp40[6];
  void *var_s2;
  s32 i;
  s32 count;
  s32 *new_var;
  var_s2 = sp40;
  count = sort_player_face(arg0, var_s2);
  i = 0;
  do
  {
  }
  while (i);
  if (i < count)
  {
    i = i;
    do
    {
      LoadBin((*(new_var = (s32 *) var_s2)) - (-0x11), (u8 *)(*(((s32 *) var_s2) + 1)), 1);
      i++;
      var_s2 = ((char *) var_s2) + 8;
    }
    while (i < count);
  }
}

void load_req_player_face(s32 arg0);
void load_req_player_face(s32 arg0) {
    s32 i;
    s32 count;
    struct face_req {
        s32 a;
        u8 *b;
    } *p;
    struct face_req buf[6];

    p = buf;
    count = sort_player_face(arg0, p);
    for (i = 0; i < count; i++) {
        LoadBinReq(p->a + 0x11, p->b);
        p++;
    }
}

void load_req_player_face_once(PLW *arg0, s32 arg1);
void load_req_player_face_once(PLW *arg0, s32 arg1) {
    PLW *base;
    s32 temp_s0;
    s32 face;
    s32 slot;
    s32 flag;

    base = arg0;
    temp_s0 = *(s8 *)((u8 *) base + 0x548);
    flag = *(s8 *)((u8 *) base + 0x53D);
    face = demo_face_lr_check(*(s8 *)((u8 *)((s32)arg1 + (s32)base) + 0x51C), temp_s0, flag);
    slot = arg1 + temp_s0 * 3;
    LoadBinReq(face + 0x11, RAM_FREE_WORK_START + slot * 0x15000 + 0x758000);
}
