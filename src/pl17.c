#include "common.h"
#include "plw.h"
extern void (*em17_sp_tbl__486[])();
void em17_special();
void vs12_appear0_00210CA0();
void vs02_appear0();
void pl17_win0();
void pl17_spb0();
void pl17_spa0();
void pl17_sp90();
void pl17_sp23();
void pl17_nage0();
void pl17_spa3();
s32 pl_suki_move();
void pl17_nage2();

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_init);

extern void (*pl17_win_tbl__42[])();
void pl17_win();
void pl17_win(PLW *wk) {
    pl17_win_tbl__42[wk->step]();
}

void pl17_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win1);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win2);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win3);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win4);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win5);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win6);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win7);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win8);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_win9);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_appear);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_appear0);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_appear1);

void vs02_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl17", vs02_appear1);

INCLUDE_ASM("asm/nonmatchings/pl17", vs02_appear2);

void vs12_appear0_00210CA0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x51);
}

INCLUDE_ASM("asm/nonmatchings/pl17", vs12_appear1_00210CC0);

INCLUDE_ASM("asm/nonmatchings/pl17", vs12_appear2);

INCLUDE_ASM("asm/nonmatchings/pl17", vs12_appear3);

INCLUDE_ASM("asm/nonmatchings/pl17", vs12_appear4);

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
void vs24_appear0();
void vs24_appear0(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 0xA8;
    pl_char_set(wk, 0, 4);
}

INCLUDE_ASM("asm/nonmatchings/pl17", vs24_appear1);

INCLUDE_ASM("asm/nonmatchings/pl17", vs24_appear2);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_atck);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", cmd_gc17_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_bomb_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_sado_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_sabaki_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_kaesi_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_suna_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_snake_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_provoke_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_yaki_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_guillotine_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", com_sp_u_drill_ck);

INCLUDE_ASM("asm/nonmatchings/pl17", em17_special_ck);

void em17_special(PLW *wk) {
    em17_sp_tbl__486[(u16) wk->unk_200]();
}

extern void (*pl17_sp_tbl__491[])();
void pl17_special();
void pl17_special(PLW *wk) {
    pl17_sp_tbl__491[(u16) wk->unk_200]();
}

extern void (*pl17_sp0_tbl__496[])();
void pl17_sp0();
void pl17_sp0(PLW *wk) {
    pl17_sp0_tbl__496[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp00);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp01);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp02);

extern void (*pl17_sp1_tbl__537[])();
void pl17_sp1();
void pl17_sp1(PLW *wk) {
    pl17_sp1_tbl__537[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp10);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp11);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp12);

extern void (*pl17_sp2_tbl__567[])();
void pl17_sp2();
void pl17_sp2(PLW *wk) {
    pl17_sp2_tbl__567[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp20);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp21);

void pl17_sp23(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, wk->unk_142 + 0x10);
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp24);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sado_set);

extern void (*pl17_sp3_tbl__601[2])();
void pl17_sp3();
void pl17_sp3(PLW *wk) {
    pl17_sp3_tbl__601[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp30);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp31);

extern void (*pl17_sp4_tbl__622[2])();
void pl17_sp4();
void pl17_sp4(PLW *wk) {
    pl17_sp4_tbl__622[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp40);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp41);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp5);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp50);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp51);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp52);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp53);

extern void (*pl17_sp6_tbl__680[])();
void pl17_sp6();
void pl17_sp6(PLW *wk) {
    pl17_sp6_tbl__680[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp60);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp61);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp62);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_kaesi_set);

extern void (*pl17_sp7_tbl__730[2])();
void pl17_sp7();
void pl17_sp7(PLW *wk) {
    pl17_sp7_tbl__730[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp70);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp71);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp8);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp80);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp81);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp82);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp83);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp9);

void pl17_sp90(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, wk->unk_142 + 0x28);
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp91);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp92);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp93);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp94);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp95);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp96);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp97);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp98);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp99);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_sp9b);

INCLUDE_ASM("asm/nonmatchings/pl17", em17_spa);

INCLUDE_ASM("asm/nonmatchings/pl17", em17_spa4);

INCLUDE_ASM("asm/nonmatchings/pl17", em17_spa5);

INCLUDE_ASM("asm/nonmatchings/pl17", em17_spa6);

INCLUDE_ASM("asm/nonmatchings/pl17", em17_spa7);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa);

void pl17_spa0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 0x36);
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa1);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa2);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spac);

void pl17_spa3(PLW *wk) {
    wk->step += 1;
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa4);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa5);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa6);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa7);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa8);

extern void (*pl17_spa9_tbl__1047[])();
void pl17_spa9();
void pl17_spa9(PLW *wk) {
    pl17_spa9_tbl__1047[wk->unk_142]();
}

extern void (*pl17_spa_L1_tbl__1052[2])();
void pl17_spa_L1();
void pl17_spa_L1(PLW *wk) {
    pl17_spa_L1_tbl__1052[(u8) wk->unk_01C[5]]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L10);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L11);

extern void (*pl17_spa_L2_tbl__1079[])();
void pl17_spa_L2();
void pl17_spa_L2(PLW *wk) {
    pl17_spa_L2_tbl__1079[(u8) wk->unk_01C[5]]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L20);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L21);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L22);

extern void (*pl17_spa_L3_tbl__1121[])();
void pl17_spa_L3();
void pl17_spa_L3(PLW *wk) {
    pl17_spa_L3_tbl__1121[(u8) wk->unk_01C[5]]();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L30);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L31);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spa_L32);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spaa);

extern void (*pl17_spb_tbl__1173[2])();
void pl17_spb();
void pl17_spb(PLW *wk) {
    pl17_spb_tbl__1173[wk->step]();
}

void pl17_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, 0x6B);
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_spb1);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_nage);

void pl17_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x68);
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_nage1);

void pl17_nage2(PLW *wk) {
    pl_suki_move();
}

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_Knage0);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_Knage1);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_Knage2);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl17", pl17_jnage1);
