#include "common.h"
#include "plw.h"
extern void (*pl2f_lose_jmp__155[])();
void pl2f_lost();
void pl2f_jlv_k1_set();
void pl2f_atck_clear();
s32 em2f_sp_move02();
s32 em2f_sp_move01();
void pl2f_win35();
void pl2f_win316();
void pl2f_lose36();
void em2f_special();
void em2f_sp_set04();
void em2f_sp_set02();

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_init);

extern void (*pl2f_win_tbl__42[])();
void pl2f_win();
void pl2f_win(PLW *wk) {
    pl2f_win_tbl__42[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win0);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win1);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win2);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win3);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win30);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win31);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win310);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win311);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win312);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win313);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win314);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_win315);

void pl2f_win316(PLW *wk) {
    pl_char_move(wk->opp);
}

void pl2f_win35(PLW *wk) {
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2f", em_rate_sub);

void pl2f_lost(PLW *wk) {
    pl2f_lose_jmp__155[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose1);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose2);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose3);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose30);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose32);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose33);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose34);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lose35);

void pl2f_lose36(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_appear);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_appear3);

INCLUDE_ASM("asm/nonmatchings/pl2f", vs2a_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2f", vs2a_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2f", vs2a_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2f", vs2a_appear3);

INCLUDE_ASM("asm/nonmatchings/pl2f", vs2a_appear4);

INCLUDE_ASM("asm/nonmatchings/pl2f", vs2a_appear5);

INCLUDE_ASM("asm/nonmatchings/pl2f", vs2a_appear6);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_atck);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sit_k02);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_prisoner_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_sweeper_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_steel_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_patriot_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_stinger_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_delta_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_delta_air_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_delta_esc_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_far_jump_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_feint2_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_provoke_ck_00262EB0);

INCLUDE_ASM("asm/nonmatchings/pl2f", cmd_gc2f_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_special_ck);

void em2f_special(PLW *wk) {
    pl2f_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_special);

extern void (*pl2f_sp0_tbl__642[])();
void pl2f_sp0();
void pl2f_sp0(PLW *wk) {
    pl2f_sp0_tbl__642[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp00);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp01);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp02);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp02_miss);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp03);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp000);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp001);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp002);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp003);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp004);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp005);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp006);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp007);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_rate_sub2);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_catch_rate);

extern void (*pl2f_sp1_tbl__773[])();
void pl2f_sp1();
void pl2f_sp1(PLW *wk) {
    pl2f_sp1_tbl__773[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp10);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp11);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp12);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_bomb_pull);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp2);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp20);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp21);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp22);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp2_rain_pull);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp3);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp30);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp31);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp32);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp33);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp34);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp3_cmd_check);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp3_exit);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp3_rate_set);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp3_rate_sub);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp3_se_set);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp4);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp40);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp41);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp42);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp43);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp44);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp45);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp45_land);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp4_shot_ck);

extern void (*pl2f_sp6_tbl__1027[])();
void pl2f_sp5();
void pl2f_sp5(PLW *wk) {
    pl2f_sp6_tbl__1027[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp50);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp51);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp52);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp53);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp53_e1);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp53_e3);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp54);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp54_e);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp54_miss);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp55);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp56);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp5_shot_ck);

extern void (*pl2f_sp6_tbl__1142[])();
void pl2f_sp6();
void pl2f_sp6(PLW *wk) {
    pl2f_sp6_tbl__1142[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp60);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp61);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp62);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp63);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp64);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp65);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp66);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp6_land);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_lever_sub);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp6_jatck_sub);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp6_shot_ck);

extern void (*pl2f_sp7_tbl__1267[])();
void pl2f_sp7();
void pl2f_sp7(PLW *wk) {
    pl2f_sp7_tbl__1267[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp70);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp71);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp72);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp73);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp7_atck_set);

INCLUDE_ASM("asm/nonmatchings/pl2f", sp7_shot_ck);

extern void (*pl2f_sp8_tbl__1321[])();
void pl2f_sp8();
void pl2f_sp8(PLW *wk) {
    pl2f_sp8_tbl__1321[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp80);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp81);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp82);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp83);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp84);

extern void (*pl2f_sp9_tbl__1385[])();
void pl2f_sp9();
void pl2f_sp9(PLW *wk) {
    pl2f_sp9_tbl__1385[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp90);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp91);

extern void (*pl2f_sp3_tbl__1404[2])();
void pl2f_spa();
void pl2f_spa(PLW *wk) {
    pl2f_sp3_tbl__1404[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spa0);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spa1);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spb);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spb0);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spb1);

extern void (*pl2f_spc_tbl__1450[])();
void pl2f_spc();
void pl2f_spc(PLW *wk) {
    pl2f_spc_tbl__1450[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spc0);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spc1);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spc2);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_spc3);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage00);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage01);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage02);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage10);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage11);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage12);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage13);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage14);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage15);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_nage16);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_sp_atck_sub);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_sp_move);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_sp_move00);

s32 em2f_sp_move01(void) {
    return 0;
}

s32 em2f_sp_move02(void) {
    return 1;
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
s32 em2f_sp_move03();
s32 em2f_sp_move03(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x94) < 0;
}

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_sp_move04);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_sp_move05);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_sp_set);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_sp_set00);

void em2f_sp_set02(PLW *wk) {
    wk->unk_3C2[0x14] = (s8) wk->unk_142;
    wk->unk_3C2[0x15] = 0;
}

void em2f_sp_set04(PLW *wk) {
    em2f_rnd_time(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_sp_set05);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_rnd_time);

INCLUDE_ASM("asm/nonmatchings/pl2f", em2f_rnd_atck);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_atck_sub_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", pl2f_jlv_k1_ck);

void pl2f_jlv_k1_set(PLW *wk) {
    wk->unk_090 = (s32) wk->unk_090 >> 1;
    pl_char_set(wk, 2, 0x39);
}

INCLUDE_ASM("asm/nonmatchings/pl2f", rolent_catch_ck);

INCLUDE_ASM("asm/nonmatchings/pl2f", hit_range_ck3);

INCLUDE_ASM("asm/nonmatchings/pl2f", catch_hosei4);

void pl2f_atck_clear(PLW *wk) {
    wk->unk_3C2[0x16] = 0;
    wk->unk_3C2[0x17] = 0;
    wk->unk_3C2[0x18] = 0;
    wk->unk_3C2[0x19] = 0;
}
