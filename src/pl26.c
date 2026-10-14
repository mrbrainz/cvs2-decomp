#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl26_win0();
void pl26_sp50();
void pl26_sp40();
void pl26_sp31();
void pl26_jnage0();
extern void (*pl26_appear_tbl__66[])();
void pl26_appear();
void pl26_win3();
void pl26_sit_p01();
void pl26_sit_k01();
void pl26_nml_p01();
s32 pl_atck_move();
void pl26_nml_k01();
void em26_special();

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
M2C_UNK efct26_set();
void pl26_init();
void pl26_init(PLW *wk) {
    M2C_FIELD(wk, s32 *, 0x3C0) = 0;
    M2C_FIELD(wk, s32 *, 0x3C4) = 0;
    efct26_set();
}

extern void (*pl26_win_tbl__42[])();
void pl26_win();
void pl26_win(PLW *wk) {
    pl26_win_tbl__42[wk->step]();
}

void pl26_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl26_win1();
void pl26_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_00390BA0[];
void pl26_win2();
void pl26_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, *((u8 *)win_chr_tbl__57_00390BA0 + wk->unk_1D9) + 0x2C);
}

void pl26_win3(PLW *wk) {
    score_wait_wait(wk);
}

void pl26_appear(PLW *wk) {
    pl26_appear_tbl__66[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_appear0);

void pl26_appear1();
void pl26_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_appear2);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_atck);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_p00);

void pl26_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_k00);

void pl26_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sit_p00);

void pl26_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sit_k00);

void pl26_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jatck00);

void pl26_jatck01();
void pl26_jatck01(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    pl_jump_sub(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 3;
        wk->step = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sp_bit_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sp_arrow_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sp_shoot_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_sword_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_teleport_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_reflect_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_ball_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_through_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_arrow_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_provoke_ck_00244860);

INCLUDE_ASM("asm/nonmatchings/pl26", cmd_gc26_ck);

INCLUDE_ASM("asm/nonmatchings/pl26", em26_special_ck);

void em26_special(PLW *wk) {
    pl26_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_special);

extern void (*pl26_sp0_tbl__444[])();
void pl26_sp0();
void pl26_sp0(PLW *wk) {
    pl26_sp0_tbl__444[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp00);

M2C_UNK pls26_set(PLW *, M2C_UNK, M2C_UNK);
M2C_UNK pshl26_set(PLW *, M2C_UNK);
void pl26_sp01();
void pl26_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pshl26_set(wk, 0);
        pls26_set(wk, 0xB, 0);
    }
}

extern void (*pl26_sp1_tbl__459[])();
void pl26_sp1();
void pl26_sp1(PLW *wk) {
    pl26_sp1_tbl__459[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp10);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp11);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp12);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp13);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp14);

extern void (*pl26_sp2_tbl__534[])();
void pl26_sp2();
void pl26_sp2(PLW *wk) {
    pl26_sp2_tbl__534[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp20);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp21);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp22);

void pl26_sp23();
void pl26_sp23(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->frm_03 = 0;
        pls26_set(wk, 0, 0);
        pls26_set(wk, 2, 0);
        pshl26_set(wk, 1);
    }
}

void pl26_sp24();
void pl26_sp24(PLW *wk) {
    pl_char_move(wk);
    if (M2C_FIELD(wk, s32 *, 0x14) == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0x3F);
    }
}

extern void (*pl26_sp3_tbl__579[])();
void pl26_sp3();
void pl26_sp3(PLW *wk) {
    pl26_sp3_tbl__579[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp30);

void pl26_sp31(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp32);

void pl26_sp33();
void pl26_sp33(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl26_sp4_tbl__623[])();
void pl26_sp4();
void pl26_sp4(PLW *wk) {
    pl26_sp4_tbl__623[wk->step]();
}

void pl26_sp40(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x3A);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp41);

void pl26_sp42();
void pl26_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x2C);
    }
    catch_hosei0(wk);
}

void pl26_sp43();
void pl26_sp43(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        temp_s0->unk_183 = 0;
        pl_to_normal(wk);
    }
}

extern void (*pl26_sp5_tbl__654[])();
void pl26_sp5();
void pl26_sp5(PLW *wk) {
    pl26_sp5_tbl__654[wk->step]();
}

void pl26_sp50(PLW *wk) {
    wk->step += 1;
    wk->unk_240[5] = 1;
    pl_char_set(wk, 2, 0x37);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp51);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp52);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp6);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp60);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp61);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp62);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp63);

void pl26_sp64();
void pl26_sp64(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_090 = 0;
        wk->unk_098 = 0;
        wk->unk_094 = 0;
        wk->unk_09C = -0x6000;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp65);

extern void (*pl26_sp7_tbl__778[])();
void pl26_sp7();
void pl26_sp7(PLW *wk) {
    pl26_sp7_tbl__778[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp70);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp71);

void pl26_sp72();
void pl26_sp72(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_090 = 0;
        wk->unk_098 = 0;
        wk->unk_094 = 0;
        wk->unk_09C = -0x6000;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp73);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp74);

void pl26_sp75();
void pl26_sp75(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl26_sp8_tbl__867[])();
void pl26_sp8();
void pl26_sp8(PLW *wk) {
    pl26_sp8_tbl__867[wk->step]();
}

M2C_UNK combo_calc();
void pl26_sp80();
void pl26_sp80(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, 0x2D);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp81);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp82);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp83);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_sp84);

void pl26_sp85();
void pl26_sp85(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl26_sp9_tbl__930[2])();
void pl26_sp9();
void pl26_sp9(PLW *wk) {
    pl26_sp9_tbl__930[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl26_sp90();
void pl26_sp90(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0);
}

extern void (*pl26_spa_tbl__939[])();
void pl26_spa();
void pl26_spa(PLW *wk) {
    pl26_spa_tbl__939[wk->step]();
}

void pl26_spa0();
void pl26_spa0(PLW *wk) {
    wk->step += 1;
    wk->unk_090 = -0x40000;
    wk->unk_094 = 0x50000;
    M2C_FIELD(wk, s16 *, 0x1C) = 3;
    wk->unk_098 = 0x8000;
    wk->unk_09C = -0x6000;
    if (wk->dir != 0) {
        wk->unk_090 = -wk->unk_090;
        wk->unk_098 = -wk->unk_098;
    }
    pl_char_set(wk, 2, 0x3C);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa2);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa3);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_spa4);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nage);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nage0);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_nage1);

void pl26_nage2();
void pl26_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl26_jnage0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    pl_char_set(wk, 2, 3);
}

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl26", pl26_jnage2);

void pl26_jnage3();
void pl26_jnage3(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}
