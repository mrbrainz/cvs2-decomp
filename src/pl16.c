#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*app_move_tbl__87[])();
void pl16_app_mov();
void pl16_win0();
void pl16_sp90();
void pl16_sp80();
void pl16_win3();
s32 efct16_set();
void pl16_init();
void em16_special();

void pl16_init(PLW *wk) {
    efct16_set();
}

extern void (*pl16_win_tbl__42[])();
void pl16_win();
void pl16_win(PLW *wk) {
    pl16_win_tbl__42[wk->step]();
}

void pl16_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl16_win1();
void pl16_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038ECA0[];
void pl16_win2();
void pl16_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, *((u8 *)win_chr_tbl__57_0038ECA0 + wk->unk_1D9) + 0x2C);
}

void pl16_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl16_appear_tbl__66[2])();
void pl16_appear();
void pl16_appear(PLW *wk) {
    pl16_appear_tbl__66[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_app_int);

void pl16_app_mov(PLW *wk) {
    app_move_tbl__87[wk->unk_01C[4]]();
}

extern void (*type00_app_tbl__92[])();
void type00_app_0020DE30();
void type00_app_0020DE30(PLW *wk) {
    type00_app_tbl__92[(u8) wk->unk_3C4]();
}

void ty00_app00_0020DE50();
void ty00_app00_0020DE50(PLW *wk) {
    wk->unk_3C4 += 1;
    pl_char_set(wk, 0, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl16", ty00_app01_0020DE70);

INCLUDE_ASM("asm/nonmatchings/pl16", ty00_app02_0020DEF0);

extern void (*type01_app_tbl__121[])();
void type01_app_0020DF70();
void type01_app_0020DF70(PLW *wk) {
    type01_app_tbl__121[(u8) wk->unk_3C4]();
}

void ty01_app00_0020DF90();
void ty01_app00_0020DF90(PLW *wk) {
    wk->unk_3C4 += 1;
    wk->unk_3C2[0] = 0;
    M2C_FIELD(wk, s16 *, 0x1E) = 0;
}

INCLUDE_ASM("asm/nonmatchings/pl16", ty01_app01_0020DFB0);

INCLUDE_ASM("asm/nonmatchings/pl16", ty01_app02_0020E000);

void ty01_app03_0020E110();
void ty01_app03_0020E110(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        pl_chou1_vc(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*type02_app_tbl__158[2])();
void type02_app_0020E170();
void type02_app_0020E170(PLW *wk) {
    type02_app_tbl__158[(u8) wk->unk_3C4]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", ty02_app00_0020E190);

extern void (*type03_app_tbl__169[])();
void type03_app_0020E1E0();
void type03_app_0020E1E0(PLW *wk) {
    type03_app_tbl__169[(u8) wk->unk_3C4]();
}

void ty03_app00();
void ty03_app00(PLW *wk) {
    wk->unk_3C4 += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl16", ty03_app01);

extern void (*type04_app_tbl__184[2])();
void type04_app_0020E250();
void type04_app_0020E250(PLW *wk) {
    type04_app_tbl__184[(u8) wk->unk_3C4]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", ty04_app00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_atck);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_k00);

void pl16_nml_k02();
void pl16_nml_k02(PLW *wk) {
    s8 temp_v1;

    if (wk->frm_03 & 1) {
        pl_rate_dir_x(wk);
        if (wk->unk_090 < 0) {
            pl_rate_clr(wk);
        }
    }
    temp_v1 = wk->frm_03;
    if (temp_v1 & 2) {
        wk->frm_03 = temp_v1 & ~2;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
    pl_atck_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_jatck_set);

M2C_UNK cmd_gc16_ck(s32);
s32 com_atemi(s32);
s32 com_dead(s32);
s32 com_dead_sw(s32);
s32 com_jyaei(s32);
s32 com_provoke_0020EFE0(s32);
s32 com_raising();
s32 com_reppuu(s32);
s32 com_sippuu(s32);
void pl16_special_ck();
void pl16_special_ck(s32 arg0) {
    if ((com_raising() == 0) && (com_dead(arg0) == 0) && (com_dead_sw(arg0) == 0) && (com_reppuu(arg0) == 0) && (com_sippuu(arg0) == 0) && (com_atemi(arg0) == 0) && (com_jyaei(arg0) == 0) && (com_provoke_0020EFE0(arg0) == 0)) {
        cmd_gc16_ck(arg0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl16", cmd_gc16_ck);

INCLUDE_ASM("asm/nonmatchings/pl16", com_raising);

INCLUDE_ASM("asm/nonmatchings/pl16", com_dead);

INCLUDE_ASM("asm/nonmatchings/pl16", com_dead_sw);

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
s32 lk_sp_ck();
s32 lk_sp_ck(void *arg0) {
    return (M2C_FIELD(arg0, u16 *, 0x4FE) & 0x10) != 0;
}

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
s32 hp_sp_ck();
s32 hp_sp_ck(void *arg0) {
    return (M2C_FIELD(arg0, u16 *, 0x4FE) & 0x400) != 0;
}

INCLUDE_ASM("asm/nonmatchings/pl16", com_atemi);

INCLUDE_ASM("asm/nonmatchings/pl16", com_reppuu);

INCLUDE_ASM("asm/nonmatchings/pl16", com_sippuu);

INCLUDE_ASM("asm/nonmatchings/pl16", com_jyaei);

INCLUDE_ASM("asm/nonmatchings/pl16", com_provoke_0020EFE0);

INCLUDE_ASM("asm/nonmatchings/pl16", em16_special_ck);

void em16_special(PLW *wk) {
    pl16_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_special);

extern void (*pl16_sp0_tbl__496[2])();
void pl16_sp0();
void pl16_sp0(PLW *wk) {
    pl16_sp0_tbl__496[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp01);

extern void (*pl16_sp1_tbl__519[])();
void pl16_sp1();
void pl16_sp1(PLW *wk) {
    pl16_sp1_tbl__519[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp10);

void pl16_sp11();
void pl16_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
    }
}

M2C_UNK catch_hosei0(PLW *);
void pl16_sp13();
void pl16_sp13(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, wk->unk_142 + 6);
    catch_hosei0(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp14);

void pl16_sp15();
void pl16_sp15(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_142 == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal(wk);
    }
}

M2C_UNK catch_hosei0(PLW *);
void pl16_sp16();
void pl16_sp16(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step = 4;
        catch_hosei0(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_atemi_set);

extern void (*pl16_sp2_tbl__578[])();
void pl16_sp2();
void pl16_sp2(PLW *wk) {
    pl16_sp2_tbl__578[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp20);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp21);

void pl16_sp22();
void pl16_sp22(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->unk_157 = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_char_set(wk, 2, 0x2F);
    }
}

extern void (*pl16_sp3_tbl__601[])();
void pl16_sp3();
void pl16_sp3(PLW *wk) {
    pl16_sp3_tbl__601[wk->step]();
}

M2C_UNK combo_calc(PLW *);
void pl16_sp30();
void pl16_sp30(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0;
    pl_char_set(wk, 2, wk->unk_142 + 0xC);
    combo_calc(wk);
}

M2C_UNK pl_spcom_ef(PLW *, M2C_UNK, M2C_UNK);
void pl16_sp31();
void pl16_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 1, 0x7E);
    }
}

M2C_UNK super_time_set(PLW *);
void pl16_sp32();
void pl16_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        wk->unk_1FB = 1;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp33);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp34);

extern void (*pl16_sp4_tbl__636[])();
void pl16_sp4();
void pl16_sp4(PLW *wk) {
    pl16_sp4_tbl__636[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp40);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp41);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp42);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp43);

extern void (*pl16_sp5_tbl__671[2])();
void pl16_sp5();
void pl16_sp5(PLW *wk) {
    pl16_sp5_tbl__671[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp50);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp51);

extern void (*pl16_sp6_tbl__696[2])();
void pl16_sp6();
void pl16_sp6(PLW *wk) {
    pl16_sp6_tbl__696[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl16_sp60();
void pl16_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0x1B);
}

void pl16_sp61();
void pl16_sp61(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (Rnd() & 1) {
            pl_chou1_vc(wk);
        } else {
            pl_chou2_vc(wk);
        }
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl16_sp7_tbl__716[])();
void pl16_sp7();
void pl16_sp7(PLW *wk) {
    pl16_sp7_tbl__716[wk->step]();
}

void pl16_sp70();
void pl16_sp70(PLW *wk) {
    wk->step += 1;
    pl_rate_clr();
    pl_char_set(wk, 2, 0x1D);
    wk->unk_142 = 2;
    combo_calc(wk);
    wk->unk_3C0[1] = 0;
    wk->unk_3C2[1] = 0;
}

void pl16_sp71();
void pl16_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 7, 0x50);
    }
}

void pl16_sp72();
void pl16_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

void pl16_sp73();
void pl16_sp73(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->unk_090 = 0x70000;
        wk->unk_098 = 0;
        rate_x_dir(wk);
        M2C_FIELD(wk, s16 *, 0x1C) = 0x28;
        CpSnd_cm_vo_Req(wk, 0x52);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp74);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp75);

extern void (*pl16_sp8_tbl__769[2])();
void pl16_sp8();
void pl16_sp8(PLW *wk) {
    pl16_sp8_tbl__769[wk->step]();
}

void pl16_sp80(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x28);
}

void pl16_sp81();
void pl16_sp81(PLW *wk) {
    pl_rate_add_x();
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 0xE) {
        wk->frm_03 = 0;
        pl_rate_clr(wk);
    }
}

extern void (*pl16_sp9_tbl__786[2])();
void pl16_sp9();
void pl16_sp9(PLW *wk) {
    pl16_sp9_tbl__786[wk->step]();
}

void pl16_sp90(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x2B);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nage);

void pl16_nage_int();
void pl16_nage_int(PLW *wk) {
    wk->step += 1;
    wk->unk_3C4 = 0;
    if (wk->unk_1DA[2] == 0) {
        wk->unk_01C[4] = 0;
        wk->dir ^= 1;
        wk->unk_1B6 ^= 1;
        pl_char_set(wk, 2, 0x29);
        return;
    }
    wk->dir ^= 1;
    wk->unk_1B6 ^= 1;
    wk->unk_01C[4] = 1;
    pl_char_set(wk, 2, 0x2A);
}

extern void (*pl16_nage_mov_tbl__811[2])();
void pl16_nage_mov();
void pl16_nage_mov(PLW *wk) {
    pl16_nage_mov_tbl__811[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", nage_sinku);

INCLUDE_ASM("asm/nonmatchings/pl16", nage_tataki);
