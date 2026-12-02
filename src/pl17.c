#include "common.h"
#include "plw.h"
#include "m2c.h"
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

M2C_UNK efct17_set();
void pl17_init();
void pl17_init(PLW *wk) {
    efct17_set();
    wk->unk_196[0] = 1;
}

extern void (*pl17_win_tbl__42[])();
void pl17_win();
void pl17_win(PLW *wk) {
    pl17_win_tbl__42[wk->step]();
}

void pl17_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl17_win1();
void pl17_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl[];
void pl17_win2();
void pl17_win2(PLW *wk) {
    PLW *temp_s0;
    u8 temp_a0;

    temp_s0 = wk->opp;
    wk->step += 1;
    pl_at_mv_x(wk);
    if ((temp_s0->char_id == CHAR_YUR) && (Sys->unk_13B == 0) && (temp_s0->dm_kind != 0x22)) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x30);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl[wk->win_pose] + 0x2C);
    temp_a0 = win_chr_tbl[wk->win_pose];
    if ((temp_a0 == 2) || (temp_a0 == 5)) {
        if (Sys->unk_13B == 0) {
            wk->step = 6;
            pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl[wk->win_pose] + 0x2C);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SYS, 0x2C);
    }
}

extern u8 win_chr_tbl[];
void pl17_win3();
void pl17_win3(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->wait_timer = pl_speech(wk, wk->frm_03);
        wk->frm_03 = 0;
        if (*((u8 *)win_chr_tbl + wk->win_pose) == 1) {
            pls17_set(wk, 1);
        }
    }
    pl_char_move(wk);
}

void pl17_win4();
void pl17_win4(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

M2C_UNK pl_at_mv_x(PLW *);
void pl17_win5();
void pl17_win5(PLW *wk) {
    score_wait_wait(wk);
    pl_at_mv_x(wk);
}

M2C_UNK catch_hosei0(PLW *);
M2C_UNK ok_catch();
void pl17_win6();
void pl17_win6(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->frm_02 = 0;
        ok_catch();
        catch_hosei0(wk);
    }
    pl_char_move(wk);
}

void pl17_win7();
void pl17_win7(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->wait_timer = pl_speech(wk, wk->frm_03);
        wk->frm_03 = 0;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

void pl17_win8();
void pl17_win8(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

M2C_UNK catch_hosei0(PLW *);
void pl17_win9();
void pl17_win9(PLW *wk) {
    score_wait_wait(wk);
    pl_at_mv_x(wk);
    catch_hosei0(wk);
}

extern void (*pl17_appear_tbl__113[2])();
extern void (*vs02_appear_tbl__114[])();
extern void (*vs12_appear_tbl__115[])();
extern void (*vs24_appear_tbl__116[])();
void pl17_appear(PLW *wk);
void pl17_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 2) {
        vs02_appear_tbl__114[wk->step]();
    } else if (temp_v1 == 18) {
        vs12_appear_tbl__115[wk->step]();
    } else if (temp_v1 == 36) {
        vs24_appear_tbl__116[wk->step]();
    } else {
        pl17_appear_tbl__113[wk->step]();
    }
}

void pl17_appear0();
void pl17_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl17_appear1();
void pl17_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, ANIM_KIND_SYS, 0);
            return;
        }
        pl_char_move(wk);
    }
}

void vs02_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void vs02_appear1();
void vs02_appear1(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if ((Sys->unk_13F[3] == 0) && (temp_s1->timer2 != 0)) {
        wk->step += 1;
        wk->timer = 0x2B;
        pl_char_set(wk, ANIM_KIND_SP, 0);
    }
}

void vs02_appear2();
void vs02_appear2(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 3);
    }
}

void vs12_appear0_00210CA0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

M2C_UNK pls17_set(PLW *, M2C_UNK);
void vs12_appear1_00210CC0();
void vs12_appear1_00210CC0(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if (wk->frm_03 != 0) {
            wk->step += 1;
            wk->frm_03 = 0;
            pls17_set(wk, 5);
        }
    }
}

void vs12_appear2();
void vs12_appear2(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s8 temp_v0;

    fa_wk_1FC = (void *)wk;
    temp_v0 = wk->frm_03;
    if (temp_v0 != 0) {
        fa_wk_1FC->v = pl_speech(wk, (s8) (s8) temp_v0);
        wk->frm_03 = 0;
    }
    fa_wk_1FC->v = (s16) (fa_wk_1FC->v - 1);
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x53);
        fa_wk_1FC->v = (s16) (fa_wk_1FC->v + 0xA);
    }
}

void vs12_appear3();
void vs12_appear3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->wait_timer - 1;
    wk->wait_timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
    }
}

void vs12_appear4();
void vs12_appear4(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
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
void vs24_appear0();
void vs24_appear0(PLW *wk) {
    wk->step += 1;
    wk->timer = 0xA8;
    pl_char_set(wk, ANIM_KIND_SYS, 4);
}

void vs24_appear1();
void vs24_appear1(PLW *wk) {
    s16 temp_v1;

    if (Sys->unk_13F[3] == 0) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 <= 0) {
            wk->step += 1;
        }
    }
}

void vs24_appear2();
void vs24_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 7);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl17_nk_tbl__215[2])();
extern void (*pl17_np_tbl__214[2])();
extern void (*pl17_sk_tbl__217[2])();
extern void (*pl17_sp_tbl__216[2])();
void pl17_atck();
void pl17_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl17_np_tbl__214[wk->step]();
            return;
        }
        pl17_nk_tbl__215[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl17_sp_tbl__216[wk->step]();
        return;
    }
    pl17_sk_tbl__217[wk->step]();
}

void pl17_nml_p00();
void pl17_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x20) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 2;
            } else {
                var_a1 = 3;
            }
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x3A) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl17_nml_k00();
void pl17_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v1;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl17_sit_p00();
void pl17_sit_p00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LP);
        break;
    case 1:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MP);
        break;
    case 2:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl17_sit_k00();
void pl17_sit_k00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LK);
        break;
    case 1:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MK);
        break;
    case 2:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl17_jatck_set(PLW *wk);
void pl17_jatck_set(PLW *wk) {
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_a1_4;

    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            temp_a1 = wk->strength;
            switch (temp_a1) {
            case 0:
                pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
                break;
            case 1:
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                break;
            case 2:
                pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
                break;
            }
        } else {
            temp_a1_2 = wk->strength;
            switch (temp_a1_2) {
            case 0:
                pl_atck_nml(wk, NML_ANIM_NJUMP_LK);
                break;
            case 1:
                pl_atck_nml(wk, NML_ANIM_NJUMP_MK);
                break;
            case 2:
                pl_atck_nml(wk, NML_ANIM_NJUMP_HK);
                break;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        temp_a1_3 = wk->strength;
        switch (temp_a1_3) {
        case 0:
            pl_atck_nml(wk, NML_ANIM_DJUMP_LP);
            break;
        case 1:
            pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
            break;
        case 2:
            pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
            break;
        }
    } else {
        temp_a1_4 = wk->strength;
        switch (temp_a1_4) {
        case 0:
            pl_atck_nml(wk, NML_ANIM_DJUMP_LK);
            break;
        case 1:
            pl_atck_nml(wk, NML_ANIM_DJUMP_MK);
            break;
        case 2:
            pl_atck_nml(wk, NML_ANIM_DJUMP_HK);
            break;
        }
    }
}

s32 cmd_gc17_ck();
static s32 com_sp_bomb_ck(s32 arg0);
static s32 com_sp_guillotine_ck(s32);
static s32 com_sp_kaesi_ck(s32 arg0);
static s32 com_sp_provoke_ck(s32);
static s32 com_sp_sabaki_ck(s32 arg0);
static s32 com_sp_sado_ck(s32 arg0);
static s32 com_sp_snake_ck(PLW *wk);
static s32 com_sp_suna_ck(s32 arg0);
static s32 com_sp_u_drill_ck(PLW *arg0);
static s32 com_sp_yaki_ck(s32 arg0);
void pl17_special_ck();
void pl17_special_ck(s32 arg0) {
    if ((com_sp_u_drill_ck((PLW *) arg0) == 0) && (com_sp_guillotine_ck(arg0) == 0) && (com_sp_bomb_ck(arg0) == 0) && (com_sp_yaki_ck(arg0) == 0) && (com_sp_sabaki_ck(arg0) == 0) && (com_sp_sado_ck(arg0) == 0) && (com_sp_suna_ck(arg0) == 0) && (com_sp_kaesi_ck(arg0) == 0) && (com_sp_snake_ck((PLW *) arg0) == 0) && (com_sp_provoke_ck(arg0) == 0)) {
        cmd_gc17_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc17_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                M2C_FIELD(arg0, s8 *, 0x142) = 1;
                pl_gc_set(arg0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 com_sp_bomb_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E8;
    if (cmd_632146p_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_sado_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    if (cmd_41236k_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_sabaki_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x3;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_sp_kaesi_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    if (cmd_236p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }

    }
    return 0;
}

static s32 com_sp_suna_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_214k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x4;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_sp_snake_ck(PLW *wk) {
    u8 *temp_s0;
    s32 temp_s1;

    temp_s1 = (s32)wk + 0x2C0;
    temp_s0 = wk->unk_3C0;
    if (cmd_214p_check(wk, temp_s1) == 1) {
        if (pl_sp_ok_ck(wk) == 1) {
            pl_special_set(wk);
            wk->sp_id = 0U;
            wk->dir = wk->opp_dir;
            wk->atck_flag = 1;
            pl_sp_punch(wk, temp_s1);
            return 1;
        }
        if ((wk->routine_0 == 1) && (wk->routine_1 == 0) && (wk->routine_2 == 7) && (*(u16 *)&wk->sp_id == SP_YAM_SAND_SCATTERING)) {
            u8 temp_s1_2 = wk->strength;
            pl_sp_punch(wk, temp_s1);
            temp_s0[2] = 1;
            temp_s0[3] = wk->strength;
            wk->strength = temp_s1_2;
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 com_sp_provoke_ck(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_yaki_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F8);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x7;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_sp_guillotine_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x308);
    if (cmd_236236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_u_drill_ck(PLW *arg0) {
    s8 *temp_s0;

    temp_s0 = (s8 *) arg0 + 0x310;
    if (cmd_632163214p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_YAM_DRILL;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 em_super_ck();
s32 em17_special_ck();
s32 em17_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 1:
    case 2:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return 1;
    case 10:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 9:
        return em_super_ck();
    default:
        return 0;
    }
}

void em17_special(PLW *wk) {
    em17_sp_tbl__486[(u16) wk->sp_id]();
}

extern void (*pl17_sp_tbl__491[])();
void pl17_special();
void pl17_special(PLW *wk) {
    pl17_sp_tbl__491[(u16) wk->sp_id]();
}

extern void (*pl17_sp0_tbl__496[])();
void pl17_sp0();
void pl17_sp0(PLW *wk) {
    pl17_sp0_tbl__496[wk->step]();
}

void pl17_sp00();
void pl17_sp00(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 1;
    wk->unk_1B4[1] = 1;
    wk->unk_196[2] = 1;
    wk->timer = 0x1E0;
    wk->timer2 = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl17_sp01(PLW *wk);
void pl17_sp01(PLW *wk) {
    s16 temp_v1_2;
    u16 temp_s0;
    u8 temp_v1;

    temp_s0 = wk->lever_act;
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        if (wk->lever_trg & 0x70) {
            if (wk->is_cpu == 0) {
                wk->step = 3;
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 4);
                return;
            }
        }
        wk->unk_1B4[1] = 0;
        wk->atck_flag = 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            if (!(temp_s0 & 0xFFFF & 0x100)) {
                wk->step = 2;
block_15:;
            }
            break;
        case 1:
            if (!(temp_s0 & 0xFFFF & 0x200)) {
                wk->step = 2;
                goto block_15;
            }
            break;
        case 2:
            if (!(temp_s0 & 0xFFFF & 0x400)) {
                wk->step = 2;
                goto block_15;
            }
            break;
        }
        temp_v1_2 = wk->timer - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 <= 0) {
            wk->step = 2;
        }
        wk->timer2 += 1;
        if (wk->timer2 == 0xC) {
            CpSnd_pl_vo_Req(wk, 0x19);
        }
        if (wk->timer2 == 0x78) {
            CpSnd_pl_vo_Req(wk, 0x1A);
        }
        if (wk->timer2 == 0xF0) {
            CpSnd_pl_vo_Req(wk, 0x1B);
        }
    }
}

void pl17_sp02();
void pl17_sp02(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 1);
    super_add(wk, 4);
    CpSnd_pl_vo_Req(wk, 0x2B);
}

extern void (*pl17_sp1_tbl__537[])();
void pl17_sp1();
void pl17_sp1(PLW *wk) {
    pl17_sp1_tbl__537[wk->step]();
}

void pl17_sp10(PLW *wk);
void pl17_sp10(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    if ((wk->lever_act & 4) || wk->is_cpu != 0) {
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, 7);
    } else {
        pl_char_set(wk, ANIM_KIND_SP, 8);
    }
}

void pl17_sp11();
void pl17_sp11(PLW *wk) {
    if ((Sys->unk_13E != 0) || (Sys->unk_13B != 0) || (Sys->unk_032 != 0) || !(wk->lever_act & 0x8000)) {
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
}

void pl17_sp12();
void pl17_sp12(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 9);
    }
}

extern void (*pl17_sp2_tbl__567[])();
void pl17_sp2();
void pl17_sp2(PLW *wk) {
    pl17_sp2_tbl__567[wk->step]();
}

void pl17_sp20();
void pl17_sp20(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    wk->wait_timer = (s16) (wk->strength + 3);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
}

void pl17_sp21();
void pl17_sp21(PLW *wk) {
    s16 temp_v0;

    if ((s8) wk->frm_flags < 0) {
        temp_v0 = wk->wait_timer - 1;
        wk->wait_timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
        }
    }
    pl_char_move(wk);
}

void pl17_sp23(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x10);
}

void pl17_sp24();
void pl17_sp24(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if ((s8) wk->frm_flags < 0) {
        if (wk->hit_flag == 1) {
            temp_a1->juggle_cnt = 0;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

M2C_UNK ef_pgcancel_set(PLW *, M2C_UNK, M2C_UNK);
void pl17_sado_set();
void pl17_sado_set(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_special_set(wk);
    wk->step = 3;
    wk->sp_id = SP_YAM_TAUNT_COUNTER;
    wk->atck_flag = 1;
    wk->hitstop2 = 0x10;
    temp_s0->hitstop2 = 0x20;
    ef_pgcancel_set(wk, -0x48, 0x50);
}

extern void (*pl17_sp3_tbl__601[2])();
void pl17_sp3();
void pl17_sp3(PLW *wk) {
    pl17_sp3_tbl__601[wk->step]();
}

void pl17_sp30(PLW *wk);
void pl17_sp30(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->vel_x = (wk->dir != 0) ? 0x38000 : -0x38000;
    wk->acc_x = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x13);
    ef_smoke_dash_set(wk, (u8) wk->dir);
}

void pl17_sp31();
void pl17_sp31(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_x();
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl17_sp4_tbl__622[2])();
void pl17_sp4();
void pl17_sp4(PLW *wk) {
    pl17_sp4_tbl__622[wk->step]();
}

void pl17_sp40();
void pl17_sp40(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->unk_3C2[0] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
}

void pl17_sp41(PLW *arg0);
void pl17_sp41(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    if ((s8)arg0->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
    if (arg0->frm_03 != 0) {
        arg0->frm_03 = 0;
        pls17_set(arg0, 0);
        CpSnd_pl_vo_Req(arg0, 0x2A);
    }
    if ((arg0->frm_02 != 0) && (arg0->hit_flag != 0) && (M2C_FIELD(temp_s0, u8 *, 2) != 0)) {
        pl_special_set(arg0);
        arg0->sp_id = SP_YAM_SERPENT_SLASH_UPPER;
        arg0->dir = (s8) arg0->opp_dir;
        arg0->atck_flag = 1;
        arg0->strength = M2C_FIELD(temp_s0, u8 *, 3);
    }
}

extern void (*pl17_sp5_tbl__644[])();
void pl17_sp5();
void pl17_sp5(PLW *wk) {
    pl17_sp5_tbl__644[wk->step](wk);
    catch_hosei0(wk);
}

void pl17_sp50();
void pl17_sp50(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
}

s32 catch_check(PLW *, s32);
void pl17_sp51();
void pl17_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step = 4;
        if (catch_check(wk, wk->strength + 0x15) == 1) {
            ok_catch(wk);
            wk->step = 2;
            pl_catch_sd(wk);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
            CpSnd_cm_vo_Req(wk, 0x2B);
        }
    }
}

void pl17_sp52();
void pl17_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = 5;
        wk->timer2 = 1;
        catch_out(wk, wk->strength + 0x8C);
        CpSnd_cm_vo_Req(wk, 6);
        ef_bomb_set(wk, -0x3B, 0x4D);
        cam_shake_set(1U);
    }
}

void pl17_sp53(PLW *wk);
void pl17_sp53(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;
    s32 temp_a0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;

    pl_char_move(wk);
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->timer2 = 1;
        temp_a0 = Rnd() & 3;
        switch (temp_a0) {                          /* irregular */
        case 0:
            temp_s1 = (s16) ((Rnd() & 0xF) - 0x3B);
            ef_bomb_set(wk, temp_s1, (s16) ((Rnd() & 0xF) + 0x4D));
            break;
        case 1:
            temp_s1_2 = (s16) ((Rnd() & 0xF) - 0x3B);
            ef_bomb_set(wk, temp_s1_2, (s16) (0x4D - (Rnd() & 0xF)));
            break;
        case 2:
            temp_s1_3 = (s16) (-0x3B - (Rnd() & 0xF));
            ef_bomb_set(wk, temp_s1_3, (s16) ((Rnd() & 0xF) + 0x4D));
            break;
        case 3:
            temp_s1_4 = (s16) (-0x3B - (Rnd() & 0xF));
            ef_bomb_set(wk, temp_s1_4, (s16) (0x4D - (Rnd() & 0xF)));
            break;
        }
        temp_v1_2 = wk->timer - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 <= 0) {
            wk->step += 1;
        }
    }
}

extern void (*pl17_sp6_tbl__680[])();
void pl17_sp6();
void pl17_sp6(PLW *wk) {
    pl17_sp6_tbl__680[wk->step]();
}

void pl17_sp60();
void pl17_sp60(PLW *wk) {
    wk->unk_3C0[1] = 0;
    wk->step += 1;
    wk->crouch = 0;
    wk->timer = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
}

void pl17_sp61(PLW *arg0);
void pl17_sp61(PLW *arg0) {
    s16 temp_v1;
    s8 temp_v0;
    struct { u8 f0; u8 f1; } *temp_s1;

    temp_s1 = (void *)arg0->unk_3C0;
    pl_char_move(arg0);
    if (temp_s1->f1 != 0) {
        temp_v1 = arg0->timer;
        if (temp_v1 == 0) {
            arg0->timer = temp_v1 + 1;
            CpSnd_cm_vo_Req(arg0, 0x2A);
        }
    }
    if (arg0->frm_03 == 1) {
        if (temp_s1->f1 != 0) {
            if (arg0->strength != 0) {
                arg0->step += 1;
                arg0->atck_flag = 1;
                pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x22);
                return;
            }
            arg0->step = 3;
            temp_v0 = arg0->groove;
            switch (temp_v0) {
            case -1:
                break;
            case 0:
                super_calc(arg0, 0xB);
                break;
            case 1:
                super_calc(arg0, 0xA);
                break;
            case 2:
                super_calc(arg0, 0xD);
                break;
            case 3:
                super_calc(arg0, 7);
                break;
            case 4:
                super_calc(arg0, 0xE);
                break;
            case 5:
                super_calc(arg0, 5);
                break;
            }
            sp_gauge_up_sub(arg0);
        }
    } else if ((s8) arg0->frm_flags < 0) {
        pl_to_normal(arg0);
    }
}

M2C_UNK pshl17_00_set(PLW *, u8);
void pl17_sp62(PLW *wk);
void pl17_sp62(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl17_00_set(wk, wk->strength);
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
}

void pl17_kaesi_set();
void pl17_kaesi_set(PLW *wk, PLW *atk) {
    wk->unk_3C0[1] = 1;
    if (atk->unk_14F[1] == 0) {
        if (atk->unk_17C[0] != 0) {
            goto block_3;
        }
    } else {
block_3:
        atk->vital = -1;
        atk->routine_0 = 2;
        atk->routine_1 = 0;
        atk->unk_14F[1] = 0;
        atk->unk_17C[0] = 0;
    }
}

extern void (*pl17_sp7_tbl__730[2])();
void pl17_sp7();
void pl17_sp7(PLW *wk) {
    pl17_sp7_tbl__730[wk->step]();
}

void pl17_sp70();
void pl17_sp70(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x25);
}

void pl17_sp71();
void pl17_sp71(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        CpSnd_pl_vo_Req(wk, 0xD);
        CpSnd_pl_vo_Req(wk, 0x2A);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pls17_set(wk, 2);
        cam_shake_set(1U);
    }
}

extern void (*pl17_sp8_tbl__750[])();
void pl17_sp8();
void pl17_sp8(PLW *wk) {
    pl17_sp8_tbl__750[wk->step](wk);
    catch_hosei0(wk);
}

void pl17_sp80(PLW *wk);
void pl17_sp80(PLW *wk) {
    s32 var_v0;

    wk->step += 1;
    wk->crouch = 0;
    wk->timer = 0;
    wk->vel_x = (wk->dir != 0) ? 0x70000 : -0x70000;
    wk->acc_x = 0x60000;
    wk->acc_x = wk->acc_x / 480;
    if (wk->dir != 0) {
        var_v0 = wk->acc_x;
    } else {
        var_v0 = -wk->acc_x;
    }
    wk->acc_x = var_v0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x26);
}

void pl17_sp81();
void pl17_sp81(PLW *wk) {
    s16 temp_v1;
    u16 temp_s0;
    u8 temp_a0;

    temp_s0 = wk->lever_act;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->vel_x += wk->acc_x;
        temp_v1 = wk->timer + 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 >= 0x1E0) {
            wk->step = 2;
            CpSnd_cm_vo_Req(wk, 0x50);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2F);
            ef_smoke_dash_set(wk, (u8) wk->dir);
            return;
        }
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            if (!(temp_s0 & 0xFFFF & 0x100)) {
                wk->step += 1;
                CpSnd_cm_vo_Req(wk, 0x50);
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2F);
                ef_smoke_dash_set(wk, (u8) wk->dir);
                return;
            }
            break;
        case 1:
            if (!(temp_s0 & 0xFFFF & 0x400)) {
                wk->step += 1;
                CpSnd_cm_vo_Req(wk, 0x50);
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2F);
                ef_smoke_dash_set(wk, (u8) wk->dir);
            }
            break;
        }
    }
}

void pl17_sp82(PLW *wk);
void pl17_sp82(PLW *wk) {
    PLW *temp_s0;
    s32 temp_a1;
    s8 temp_v1;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        temp_a1 = wk->pos_fx_x;
        wk->pos_fx_x = temp_a1 + wk->vel_x;
        temp_v1 = wk->hit_flag;
        if (temp_v1 == 1) {
            ok_catch(wk);
            wk->step = 3;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
            pls17_set(wk, 3);
            CpSnd_pl_vo_Req(wk, 0x80);
            pl_punch1_sd(temp_s0);
        } else if (temp_v1 < 0) {
            wk->step = 4;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2A);
            pls17_set(wk, 4);
            ef_pguard_sp_set(wk, -0x48, 0x49);
        }
    } else {
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2A);
        pls17_set(wk, 4);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK catch_out(PLW *, M2C_UNK);
void pl17_sp83();
void pl17_sp83(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x60);
    }
}

extern void (*pl17_sp9_tbl__803[])();
void pl17_sp9();
void pl17_sp9(PLW *wk) {
    pl17_sp9_tbl__803[wk->step](wk);
    catch_hosei0(wk);
}

void pl17_sp90(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
}

void pl17_sp91();
void pl17_sp91(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->crouch = 0;
        combo_calc();
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x13, 0x31);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set();
void pl17_sp92(PLW *wk);
void pl17_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->frm_03 = 0;
        wk->vel_x = (wk->dir != 0) ? 0x58000 : -0x58000;
        wk->acc_x = 0;
        wk->vel_y = 0x55555;
        wk->acc_y = -0x4BDA;
        ef_jmp_set(wk);
    }
}

s32 dm_catch_check1(PLW *, M2C_UNK);
void pl17_sp93();
void pl17_sp94(PLW *wk);
void pl17_sp93(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_rate_add();
    if ((wk->frm_03 != 0) && (wk->hit_flag == 1) && (dm_catch_check1(wk, 0x88) == 1)) {
        wk->step += 1;
        ok_catch(wk);
        wk->unk_1B1[1] = 0;
        temp_s0->down_flag = 0;
        temp_s0->crouch = 0;
        wk->invuln_flag = 1;
        pl_catch_sd(wk);
        temp_s0->air_flag = 0;
        pl17_sp94(wk);
        return;
    }
    if ((s8) wk->frm_flags >= 0) {
        if (land_pos_ck((s32) wk) == 1) {
            goto block_7;
        }
    } else {
block_7:
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->step = 0xB;
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        ef_gr_set(wk, 0, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
    }
    pl_char_move(wk);
}

extern s16 pl17_sp94_tbl0__842[3];
void pl17_sp94(PLW *wk) {
    struct { s32 vx; s32 ax; } spd[3] = {
        { 0x34000, 0 },
        { 0x34000, 0 },
        { 0x34000, 0 },
    };

    pl_char_move(wk);
    pl_rate_add(wk);
    if (((s8)wk->frm_flags < 0) || (land_pos_ck((s32)wk) == 1)) {
        if (wk->strength == 2) {
            wk->step = 7;
        } else {
            wk->step = 5;
        }
        wk->timer = pl17_sp94_tbl0__842[wk->strength];
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2C);
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->vel_x = (wk->dir != 0) ? spd[wk->strength].vx : -spd[wk->strength].vx;
        wk->acc_x = (wk->dir != 0) ? spd[wk->strength].ax : -spd[wk->strength].ax;
        CpSnd_pl_vo_Req(wk, 0x25);
        CpSnd_cm_vo_Req(wk, 0x34);
    }
}

M2C_UNK catch_dm_calc(PLW *, s32);
void pl17_sp95();
void pl17_sp95(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, wk->strength + 0x39);
        ef_phit_sup_set(wk, -0x2B, 0);
    }
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2F);
    }
}

void pl17_sp96();
void pl17_sp96(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step = 0xA;
        catch_out(wk, wk->strength + 0x75);
    }
}

void pl17_sp97(PLW *wk);
void pl17_sp97(PLW *wk) {
#pragma divbyzerocheck on
    s16 t1;
    s32 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, wk->strength + 0x39);
        ef_phit_sup_set(wk, -0x2B, 0);
    }
    pl_rate_add_x(wk);
    t1 = wk->timer - 1;
    wk->timer = t1;
    if (t1 <= 0) {
        wk->step += 1;
        wk->timer = 5;
        if (wk->dir != 0) {
            temp_v1 = -(wk->vel_x / wk->timer);
        } else {
            temp_v1 = wk->vel_x / wk->timer;
        }
        wk->acc_x = temp_v1;
    }
}
#pragma divbyzerocheck off

void pl17_sp98();
void pl17_sp98(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    pl_rate_add_x(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        wk->invuln_flag = 1;
        wk->ignore_def_attr = 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x30);
        catch_hosei0(wk);
        catch_out(wk, 0x70);
    }
}

void pl17_sp99();
void pl17_sp99(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x33);
    }
}

void pl17_sp9b();
void pl17_sp9b(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step = 0xA;
    }
}

extern void (*em17_spa_tbl__916[])();
void em17_spa();
void em17_spa(PLW *wk) {
    em17_spa_tbl__916[wk->step](wk);
    catch_hosei0(wk);
}

void em17_spa4();
void em17_spa4(PLW *wk) {
    s32 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x5E);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x38);
        CpSnd_pl_vo_Req(wk, 0x27);
        temp_a0 = Rnd() & 3;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->unk_020 = 0;
            wk->timer2 = 0x64;
            wk->step = 8;
            return;
        case 1:
            wk->unk_020 = 1;
            wk->timer2 = 0x32;
block_13:
            break;
        case 2:
            wk->unk_020 = 2;
            wk->timer2 = 0x21;
            goto block_13;
        case 3:
            wk->unk_020 = 3;
            wk->timer2 = 0x19;
            goto block_13;
        }
    }
}

void em17_spa5();
void em17_spa5(PLW *wk) {
    s16 temp_v1;
    s16 var_v1;
    s8 temp_a0;

    pl_char_move(wk);
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
        temp_a0 = wk->unk_020;
        var_v1 = 0x19;
        if (temp_a0 != 3) {
            var_v1 = 0x21;
            switch (temp_a0) {                      /* irregular */
            case 0:
                /* fallthrough */
            case 1:
                wk->step = 8;
                var_v1 = 0x32;
                wk->timer2 = var_v1;
                goto block_11;
            case 2:
                wk->timer2 = var_v1;
                goto block_11;
            }
        } else {
            wk->timer2 = var_v1;
block_11:;
        }
    }
}

void em17_spa6(PLW *wk);
void em17_spa6(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        switch (wk->unk_020) {
        case 0:
        case 1:
        case 2:
            wk->step = 8;
            wk->timer2 = 0x21;
            break;
        case 3:
            wk->timer2 = 0x19;
            break;
        }
    }
}

void em17_spa7(PLW *wk);
void em17_spa7(PLW *wk) {
    s16 temp_v1;
    s8 temp_a0;

    pl_char_move(wk);
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3B);
        temp_a0 = wk->unk_020;
        switch (temp_a0) {                          /* irregular */
        case 0:
        case 1:
        case 2:
        case 3:
            wk->timer2 = 0x19;
            break;
        }
    }
}

extern void (*pl17_spa_tbl__967[])();
void pl17_spa();
void pl17_spa(PLW *wk) {
    pl17_spa_tbl__967[wk->step](wk);
    catch_hosei0(wk);
}

void pl17_spa0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x36);
}

void pl17_spa1();
void pl17_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->crouch = 0;
        combo_calc(wk);
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x36, 0x6D);
    }
}

M2C_UNK super_time_set(PLW *);
void pl17_spa2();
void pl17_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->step = 0xC;
    }
}

void pl17_spac();
void pl17_spac(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        if (catch_check(wk, 0x5D) == 1) {
            ok_catch(wk);
            wk->step = 3;
            temp_s0->air_flag = 0;
            temp_s0->down_flag = 0;
            temp_s0->crouch = 0;
            wk->invuln_flag = 1;
            return;
        }
        wk->step = 0xB;
        CpSnd_pl_vo_Req(wk, 0xE);
        pl_char_set(wk, ANIM_KIND_SP, 0x37);
    }
}

void pl17_spa3(PLW *wk) {
    wk->step += 1;
    pl_char_move(wk);
}

void pl17_spa4(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x5E);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 0;
        wk->timer2 = 0x64;
        wk->unk_020 = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x38);
        CpSnd_pl_vo_Req(wk, 0x27);
        return;
    }
}


void pl17_spa5();
void pl17_spa5(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    if (wk->lever_chg & 0x770) {
        wk->timer = (s16) (wk->timer + 1);
    }
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step = 8;
        return;
    }
    if (wk->timer >= 0xA) {
        wk->step += 1;
        wk->unk_020 = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
    }
}

void pl17_spa6();
void pl17_spa6(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    if (wk->lever_chg & 0x770) {
        wk->timer = (s16) (wk->timer + 1);
    }
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step = 8;
        return;
    }
    if (wk->timer >= 0x14) {
        wk->step += 1;
        wk->unk_020 = 2;
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
    }
}

void pl17_spa7();
void pl17_spa7(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    if (wk->lever_chg & 0x770) {
        wk->timer = (s16) (wk->timer + 1);
    }
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step = 8;
        return;
    }
    if (wk->timer >= 0x23) {
        wk->step += 1;
        wk->unk_020 = 3;
        pl_char_set(wk, ANIM_KIND_SP, 0x3B);
    }
}

extern u8 udara_tbl[];
void pl17_spa8(PLW *wk);
void pl17_spa8(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step = 9;
        wk->timer = 0;
        wk->unk_021 = 0;
        wk->ignore_def_attr = 1;
        if (*(u32 *)((wk->unk_020 * 4) + (udara_tbl + (wk->strength * 0x10))) != 0) {
            CpSnd_pl_vo_Req(wk, 0x12);
        }
    }
}

extern void (*pl17_spa9_tbl__1047[])();
void pl17_spa9();
void pl17_spa9(PLW *wk) {
    pl17_spa9_tbl__1047[wk->strength]();
}

extern void (*pl17_spa_L1_tbl__1052[2])();
void pl17_spa_L1();
void pl17_spa_L1(PLW *wk) {
    pl17_spa_L1_tbl__1052[(u8) wk->unk_021]();
}

void pl17_spaa();
extern u8 dancing_tbl[];
void pl17_spa_L10(PLW *wk);
void pl17_spa_L10(PLW *wk) {
    s32 temp_s1;

    temp_s1 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    if ((s8) wk->frm_flags < 0) {
        if (temp_s1 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s1);
        if (temp_s1 == 0x43) {
            wk->unk_021 = 1;
            ok_catch(wk);
            pl_catch_sd(wk);
        }
        goto block_7;
    }
block_7:
    pl_char_move(wk);
}

extern u8 dancing_tbl[];
void pl17_spa_L11(PLW *wk);
void pl17_spa_L11(PLW *wk) {
    s32 temp_s1;

    temp_s1 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        CpSnd_cm_vo_Req(wk, 6);
        ef_phit_sup_set(wk, -0x3B, 0x50);
        cam_shake_set(1U);
        catch_dm_calc(wk, 0x44);
    }
    if ((s8) wk->frm_flags < 0) {
        if (temp_s1 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s1);
        if (temp_s1 != 0x44) {
            wk->unk_021 = 0;
            catch_out(wk, 0x61);
            return;
        }
        goto block_8;
    }
block_8:
    catch_hosei0(wk);
}

extern void (*pl17_spa_L2_tbl__1079[])();
void pl17_spa_L2();
void pl17_spa_L2(PLW *wk) {
    pl17_spa_L2_tbl__1079[(u8) wk->unk_021]();
}

void pl17_spa_L20(PLW *wk);
void pl17_spa_L20(PLW *wk) {
    s32 temp_s0;
    s8 temp_a1_2;

    temp_s0 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    if ((s8) wk->frm_flags < 0) {
        if (temp_s0 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s0);
        if (temp_s0 == 0x4F) {
            wk->unk_021 = 1;
            wk->air_flag = 1;
            temp_a1_2 = wk->dir;
            wk->vel_x = (temp_a1_2 != 0) ? 0x48000 : -0x48000;
            wk->acc_x = 0;
            wk->vel_y = 0x50000;
            wk->acc_y = -0x4800;
            ef_jmp_set(wk, temp_a1_2);
        }
        if (temp_s0 == 0x51) {
            wk->unk_021 = 2;
            ok_catch(wk);
            pl_catch_sd(wk);
        }
        goto block_9;
    }
block_9:
    pl_char_move(wk);
}

void pl17_spa_L21(PLW *wk);
void pl17_spa_L21(PLW *wk) {
    s32 temp_s1;

    temp_s1 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
    }
    if ((s8) wk->frm_flags < 0) {
        if (temp_s1 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->unk_021 = 0;
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s1);
    }
}

extern u8 dancing_tbl[];
void pl17_spa_L22(PLW *wk);
void pl17_spa_L22(PLW *wk) {
    PLW *temp_s1_2;
    s32 temp_s1;

    temp_s1 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        CpSnd_cm_vo_Req(wk, 0x51);
        ef_bomb_set(wk, -0x3B, 0);
        cam_shake_set(1U);
        catch_dm_calc(wk, 0x7E);
    }
    if ((s8) wk->frm_flags < 0) {
        if (temp_s1 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s1);
        if (temp_s1 != 0x52) {
            temp_s1_2 = wk->opp;
            wk->unk_021 = 0;
            catch_out(wk, 0x80);
            land_pos_set(temp_s1_2);
            temp_s1_2->dir = wk->dir ^ 1;
            return;
        }
        goto block_8;
    }
block_8:
    catch_hosei0(wk);
}

extern void (*pl17_spa_L3_tbl__1121[])();
void pl17_spa_L3();
void pl17_spa_L3(PLW *wk) {
    pl17_spa_L3_tbl__1121[(u8) wk->unk_021]();
}

void pl17_spa_L30(PLW *wk);
void pl17_spa_L30(PLW *wk) {
    s32 temp_s0;
    s8 temp_a1_2;

    temp_s0 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    if ((s8) wk->frm_flags < 0) {
        if (temp_s0 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s0);
        if (temp_s0 == 0x56) {
            wk->unk_021 = 1;
            wk->air_flag = 1;
            temp_a1_2 = wk->dir;
            wk->vel_x = (temp_a1_2 != 0) ? 0x48000 : -0x48000;
            wk->acc_x = 0;
            wk->vel_y = 0x30000;
            wk->acc_y = -0x4800;
            ef_jmp_set(wk, temp_a1_2);
        }
        if (temp_s0 == 0x5A) {
            wk->unk_021 = 2;
            ok_catch(wk);
            pl_catch_sd(wk);
        }
        if (wk->timer == 1) {
            if (temp_s0 == 0x5D) {
                ok_catch(wk);
                catch_hosei0(wk);
                catch_out(wk, 0x83);
            }
        }
        goto block_9;
    }
block_9:
    pl_char_move(wk);
}

void pl17_spa_L31(PLW *wk);
void pl17_spa_L31(PLW *wk) {
    s32 temp_s1;

    temp_s1 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        if (temp_s1 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
        wk->unk_021 = 0;
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s1);
    }
}

void pl17_spa_L32(PLW *wk);
void pl17_spa_L32(PLW *wk) {
    s32 temp_s1;

    temp_s1 = *(s32 *)((wk->timer * 4) + ((wk->unk_020 * 0x34) + (dancing_tbl + (wk->strength * 0xD0))));
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        CpSnd_cm_vo_Req(wk, 6);
        CpSnd_cm_vo_Req(wk, 0x51);
        ef_bomb_set(wk, -0x3B, 0x4D);
        cam_shake_set(1U);
        catch_dm_calc(wk, 0x7D);
    }
    if ((s8) wk->frm_flags < 0) {
        if (temp_s1 == 0) {
            wk->step += 1;
            pl17_spaa(wk);
            return;
        }
        wk->timer += 1;
        pl_char_set(wk, ANIM_KIND_SP, temp_s1);
        if (temp_s1 != 0x5B) {
            wk->unk_021 = 0;
            catch_out(wk, 0x61);
            return;
        }
        goto block_8;
    }
block_8:
    catch_hosei0(wk);
}

void pl17_spaa(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x65);
    }
}

extern void (*pl17_spb_tbl__1173[2])();
void pl17_spb();
void pl17_spb(PLW *wk) {
    pl17_spb_tbl__1173[wk->step]();
}

void pl17_spb0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x6B);
}

void pl17_spb1();
void pl17_spb1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pls17_set(wk, 0);
        CpSnd_pl_vo_Req(wk, 0x2A);
    }
}

extern void (*pl17_Knage_tbl__1196[])();
extern void (*pl17_jnage_tbl__1197[2])();
extern void (*pl17_nage_tbl__1195[])();
void pl17_nage();
void pl17_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        if (wk->unk_1DA[2] == 0) {
            pl17_jnage_tbl__1197[wk->step](wk);
        }
    } else if (wk->unk_1DA[2] == 0) {
        pl17_nage_tbl__1195[wk->step](wk);
    } else {
        pl17_Knage_tbl__1196[wk->step](wk);
    }
    catch_hosei0(wk);
}

void pl17_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x68);
}

void pl17_nage1();
void pl17_nage1(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->frm_03;
    if (temp_v1 == 1) {
        wk->step += 1;
        catch_out(wk, 0x5B);
        ef_sp_gr_hit_set(wk, -0x50, 0);
        cam_shake_set(1U);
    } else if (temp_v1 == 2) {
        wk->frm_03 = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x69);
    }
    pl_char_move(wk);
}

void pl17_nage2(PLW *wk) {
    pl_suki_move();
}

void pl17_Knage0();
void pl17_Knage0(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x6A);
}

void pl17_Knage1();
void pl17_Knage1(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        CpSnd_pl_vo_Req(wk, 8);
    }
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->unk_1F2[3] = -1;
        catch_out(wk, 0x5C);
    }
    pl_char_move(wk);
}

void pl17_Knage2();
void pl17_Knage2(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        CpSnd_cm_vo_Req(wk, 6);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl17_jnage0();
void pl17_jnage0(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 4);
    }
    pl_char_move(wk);
}

void pl17_jnage1();
void pl17_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
