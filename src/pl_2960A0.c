#include "common.h"
#include "plw.h"
extern void (*rate_run_tbl__1309[])();
void rate_run();
void cancel_time_set();
void pl_rate_clr_y();
void pl_rate_clr_x();
void em_super3_ck();

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check3);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check4);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_ck0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", dm_catch_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", dm_catch_check1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_ck_0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_ck_1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", nage_range_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_nage_range_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", ok_catch);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_out);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_out2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_dm_calc);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_dm_calc2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_dm_calc3);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_furi_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_nige_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_hosei0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_hosei1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super3_ck);

void em_super3_ck(PLW *wk) {
    super3_ck(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", gc_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", em_super_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", oricom_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", max_start_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_ok_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck3);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_btn_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_btn_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck_1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck_2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_oricom_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_max_start_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_punch);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_kick);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_punch);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_kick);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_last_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_calc);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", gc_calc);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_time_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", shl_super_time_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_atck_nml);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_atck_move);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_at_mv_x);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_touroku);

void cancel_time_set(PLW *wk) {
    if (wk->unk_1AE == 0) {
        wk->unk_1B9[0x14] = 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rensya);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pshl_tbl_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pshl_tbl_set2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pshl_hit_stop_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash3);

void rate_run(PLW *wk) {
    rate_run_tbl__1309[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_run0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_run1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_run2);

extern void (*rate_escape_tbl__1380[2])();
void rate_escape();
void rate_escape(PLW *wk) {
    rate_escape_tbl__1380[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_escape0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_escape1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", special_req_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl0f_auto_atck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", auto_atck_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", auto_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", land_pos_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", land_pos_ck2);

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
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
void land_pos_set();
void land_pos_set(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) M2C_FIELD(arg0, s16 *, 0x20E);
    M2C_FIELD(arg0, s16 *, 0x40) = 0;
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_clr);

void pl_rate_clr_x(PLW *wk) {
    wk->unk_090 = 0;
    wk->unk_098 = 0;
}

void pl_rate_clr_y(PLW *wk) {
    wk->unk_094 = 0;
    wk->unk_09C = 0;
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_x_dir);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_add);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_add_x);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_add_y);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_dir);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_dir_x);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_suki_move);
