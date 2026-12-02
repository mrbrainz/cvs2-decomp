#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl26_special();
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
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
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
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_00390BA0 + wk->win_pose) + 0x2C);
}

void pl26_win3(PLW *wk) {
    score_wait_wait(wk);
}

void pl26_appear(PLW *wk) {
    pl26_appear_tbl__66[wk->step]();
}

void pl26_appear0();
void pl26_appear0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if ((wk->slot == Sys->unk_03B[0xD6]) && (temp_a1->char_id != CHAR_SAK)) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    if (temp_a1->char_id == CHAR_SAK) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl26_appear1();
void pl26_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void pl26_appear2();
void pl26_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
    } else {
        pl_char_move(wk);
    }
    if (wk->frm_02 == 1) {
        wk->frm_02 = 0;
        pls26_set(wk, 0xA, 0x3C);
    }
    if (wk->frm_02 == 2) {
        wk->frm_02 = 0;
        pls26_set(wk, 0xA, 0x3D);
    }
}

extern void (*pl26_jatck_tbl__102[2])();
extern void (*pl26_nk_tbl__99[])();
extern void (*pl26_np_tbl__98[])();
extern void (*pl26_sk_tbl__101[2])();
extern void (*pl26_sp_tbl__100[2])();
void pl26_atck();
void pl26_atck(PLW *wk) {
    u8 temp_v1;

    temp_v1 = (u8) wk->unk_1F8[0];
    if (temp_v1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl26_np_tbl__98[wk->step]();
            return;
        }
        pl26_nk_tbl__99[wk->step]();
        return;
    }
    if (temp_v1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->is_kick == 0) {
            pl26_sp_tbl__100[wk->step]();
            return;
        }
        pl26_sk_tbl__101[wk->step]();
        return;
    }
    wk->crouch = 0;
    pl26_jatck_tbl__102[wk->step]();
}

void pl26_nml_p00(void *arg0);
void pl26_nml_p00(void *arg0) {
    M2C_UNK var_a1;
    u8 temp_v0;

    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x20) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2C) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            var_a1 = 2;
        } else {
            var_a1 = 3;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x36) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl26_nml_p01(PLW *wk) {
    pl_atck_move();
}

void pl26_nml_p02(PLW *wk);
void pl26_nml_p02(PLW *wk) {
    u16 temp_v1;
    u16 var_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    } else {
        if ((wk->is_cpu == 0) && (wk->hit_flag != 0)) {
            temp_v1 = wk->atck_btn;
            if (temp_v1 != 0) {
                var_v1 = temp_v1 & 0xFFFF;
                wk->atck_btn = 0;
            } else {
                var_v1 = wk->lever_trg;
            }
            if ((var_v1 & 0xFFFF & 0x20) && (wk->frm_02 != 0) && (((wk->lever & 0xF) == 4))) {
                wk->step = 2;
                wk->hit_flag = 0;
                wk->is_kick = 1;
                pl_char_set(wk, ANIM_KIND_NML, 0x1E);
                return;
            }
        }
        return;
    }
}

void pl26_nml_k00();
void pl26_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_a2;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_a2 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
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

void pl26_nml_k01(PLW *wk) {
    pl_atck_move();
}

extern u8 pl26_k02_tbl__184[];
void pl26_nml_k02();
void pl26_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl26_k02_tbl__184)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl26_sit_p00();
void pl26_sit_p00(PLW *wk) {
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

void pl26_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl26_sit_k00();
void pl26_sit_k00(PLW *wk) {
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

void pl26_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl26_jatck00();
void pl26_jatck00(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->step = 1;
        wk->timer = 8;
        wk->unk_022 = -1;
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
        wk->vel_y = 0x80000;
        pl_char_set(wk, ANIM_KIND_NML, 0x20);
        return;
    }
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl26_jatck01();
void pl26_jatck01(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    pl_jump_sub(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 3;
        wk->step = 1;
    }
}

void pl26_jatck_set(PLW *wk);
void pl26_jatck_set(PLW *wk) {
    u8 temp_t0;

    wk->step = 3;
    temp_t0 = (u8) wk->is_kick;
    if ((temp_t0 != 0) && (wk->unk_022 > 0) && (wk->strength == 1) && ((wk->lever_act & 2) == 2) && ((wk->ground_y + 0x20) < wk->pos_y)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        pl_atck_nml(wk, 0x1F);
        return;
    }
    if (wk->unk_022 == 0) {
        if (temp_t0 == 0) {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LP); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MP); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HP); break;
            }
        } else {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LK); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MK); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HK); break;
            }
        }
    } else if (temp_t0 == 0) {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LP); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MP); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HP); break;
        }
    } else {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LK); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MK); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HK); break;
        }
    }
}

static s32 cmd_arrow_ck(s32 arg0);
static s32 cmd_ball_ck(s32 arg0);
s32 cmd_gc26_ck();
s32 cmd_provoke_ck_00244860(s32);
static s32 cmd_reflect_ck(s32 arg0);
static s32 cmd_sp_arrow_ck(s32 arg0);
static s32 cmd_sp_bit_ck(PLW *arg0);
static s32 cmd_sp_shoot_ck(s32 arg0);
static s32 cmd_sword_ck(s32 arg0);
static s32 cmd_teleport_ck(s32 arg0);
static s32 cmd_through_ck(s32 arg0);
void pl26_special_ck();
void pl26_special_ck(s32 arg0) {
    if ((cmd_sp_bit_ck((PLW *) arg0) == 0) && (cmd_sp_arrow_ck(arg0) == 0) && (cmd_sp_shoot_ck(arg0) == 0) && (cmd_sword_ck(arg0) == 0) && (cmd_teleport_ck(arg0) == 0) && (cmd_reflect_ck(arg0) == 0) && (cmd_ball_ck(arg0) == 0) && (cmd_through_ck(arg0) == 0) && (cmd_arrow_ck(arg0) == 0) && (cmd_provoke_ck_00244860(arg0) == 0)) {
        cmd_gc26_ck(arg0);
    }
}

static s32 cmd_sp_bit_ck(PLW *arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) ((u8 *)arg0 + 0x2F0);
    if (cmd_6321463214p_check(arg0, temp_s1) == 1) {
        if (super_ck(arg0) == 1) {
            if (arg0->air_flag == 0) {
                if (super_ok_ck(arg0) == 1) {
                    pl_super_set(arg0);
                    arg0->sp_id = SP_ATH_SHINING_CRYSTAL_BIT;
                    arg0->dir = (s8) arg0->opp_dir;
                    arg0->atck_flag = 1;
                    combo_punch(arg0, temp_s1);
                    pl_com_clr(&arg0->unk_2DC[0x1C]);
                    return 1;
                }
            } else {
                if (super_ok_ck2(arg0) == 1) {
                    pl_super_set(arg0);
                    arg0->sp_id = SP_ATH_SHINING_CRYSTAL_BIT;
                    arg0->atck_flag = 1;
                    combo_punch(arg0, temp_s1);
                    pl_com_clr(&arg0->unk_2DC[0x1C]);
                    return 1;
                }
            }
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_sp_arrow_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x300;
    if (cmd_236236k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck2(arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sp_shoot_ck(s32 arg0) {
    u16 temp_v1;
    void *command = (void *) (arg0 + 0x2F8);

    if (M2C_FIELD(arg0, s8 *, 4) == 1) {
        if (M2C_FIELD(arg0, s8 *, 5) == 0) {
            if ((M2C_FIELD(arg0, s8 *, 6) == 8) &&
                (M2C_FIELD(arg0, s16 *, 0x1FC) == 1) &&
                (M2C_FIELD(arg0, u16 *, 0x200) == 6) &&
                (M2C_FIELD(arg0, s8 *, 7) == 3)) {
                if (cmd_214p_check((PLW *) arg0, command, 1) == 1) {
                    pl_super_set((PLW *) arg0);
                    ((u16 *) (arg0 + 0x1FC))[2] = 7U;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    temp_v1 = M2C_FIELD(arg0, u16 *, 0x4FE);
                    if (temp_v1 & 0x400) {
                        M2C_FIELD(arg0, s16 *, 0x1E) = 2;
                    } else if (temp_v1 & 0x200) {
                        M2C_FIELD(arg0, s16 *, 0x1E) = 1;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x1E) = 0;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cmd_623p_check();
static s32 cmd_sword_ck(s32 arg0) {
    s32 temp_v0;
    s32 temp_s1;

    temp_s1 = arg0 + 0x2C8;
    temp_v0 = cmd_623p_check(arg0, temp_s1);
    if (temp_v0 == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            if (pl_sp_ok_ck(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 1;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_punch(arg0, temp_s1);
                return 1;
            }
            goto block_7;
        }
        if (pl_sp_ok_ck2(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s1);
            return 1;
        }
block_7:
        /* Duplicate return node #8. Try simplifying control flow for better match */
        goto failure;
    }
failure:
    return 0;
}

static s32 cmd_teleport_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E8);
    if (cmd_236k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x5;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_reflect_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x2;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_ball_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C0);
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_through_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_41236p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x4;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_arrow_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D8;
    if (cmd_214k_check(arg0, temp_s0) == 1 && pl_sp_ok_ck2(arg0) == 1) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 3;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick(arg0, temp_s0);
        return 1;
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00244860(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc26_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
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

s32 em26_special_ck();
s32 em26_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 5:
    case 9:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 1:
    case 2:
    case 4:
        return 1;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        break;
    case 0:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 6:
        return em_super_ck();
    case 8:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return em_super_ck();
        }
        break;
    }
    return 0;
}

void em26_special(PLW *wk) {
    pl26_special(wk);
}

extern void (*pl26_sp_tbl__439[])();
void pl26_special(PLW *wk) {
    pl26_sp_tbl__439[(u16) wk->sp_id]();
}

extern void (*pl26_sp0_tbl__444[])();
void pl26_sp0();
void pl26_sp0(PLW *wk) {
    pl26_sp0_tbl__444[wk->step]();
}

void pl26_sp00();
void pl26_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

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

void pl26_sp10();
void pl26_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    if (wk->air_flag == 0) {
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
        if (wk->frm_02 != 0) {
            wk->frm_02 = 0;
            if (wk->strength == 1) {
                if (wk->dir != 0) {
                    wk->pos_x += 4;
                    return;
                }
                wk->pos_x -= 4;
                return;
            }
            if (wk->dir != 0) {
                wk->pos_x += 6;
                return;
            }
            wk->pos_x -= 6;
        }
    } else {
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x42);
    }
}

void pl26_sp11();
void pl26_sp11(PLW *wk) {
    u8 temp_a0;

    if (wk->frm_03 == 0) {
        wk->step += 1;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = -0x40000;
            wk->vel_y = 0x50000;
            wk->timer = 2;
            break;
        case 1:
            wk->vel_x = -0x40000;
            wk->vel_y = 0x60000;
            wk->timer = 5;
block_11:
            break;
        case 2:
            wk->vel_x = -0x40000;
            wk->vel_y = 0x70000;
            wk->timer = 7;
            goto block_11;
        }
        wk->acc_x = 0x8000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        if (wk->air_flag == 0) {
            wk->air_flag = 1;
            pl_jump_sd(wk);
        }
    }
    pl_char_move(wk);
    if ((wk->frm_02 != 0) && (wk->air_flag == 0)) {
        wk->frm_02 = 0;
        if (wk->strength == 1) {
            if (wk->dir != 0) {
                wk->pos_x = wk->pos_x + 4;
            } else {
                wk->pos_x = wk->pos_x - 4;
            }
        } else if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 6;
        } else {
            wk->pos_x = wk->pos_x - 6;
        }
    }
}

void pl26_sp12();
void pl26_sp12(PLW *wk) {
    s16 temp_v0;

    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->shl_hit = 1;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    pl_char_move(wk);
}

void pl26_sp13();
void pl26_sp13(PLW *wk) {
    s16 temp_v1;

    pl_rate_add_y();
    pl_char_move(wk);
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->shl_hit = 1;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        pls26_set(wk, 7, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
    }
}

void pl26_sp14();
void pl26_sp14(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
    }
    pl_char_move(wk);
}

extern void (*pl26_sp2_tbl__534[])();
void pl26_sp2();
void pl26_sp2(PLW *wk) {
    pl26_sp2_tbl__534[wk->step]();
}

void pl26_sp20();
void pl26_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
}

void pl26_sp21(PLW *wk);
void pl26_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pls26_set(wk, 1, 0);
    }
    if (wk->strength == 0) {
        wk->step = 3;
        return;
    }
    if (wk->frm_02 == 3) {
        wk->step += 1;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x8000;
        wk->acc_x = 0;
        wk->air_flag = 1;
        if (wk->strength == 1) {
            wk->vel_x = 0x18000;
        } else {
            wk->vel_x = 0x30000;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl26_sp22();
void pl26_sp22(PLW *wk) {
    if (wk->frm_02 != 4) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_move(wk);
    }
}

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
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3F);
    }
}

extern void (*pl26_sp3_tbl__579[])();
void pl26_sp3();
void pl26_sp3(PLW *wk) {
    pl26_sp3_tbl__579[wk->step]();
}

void pl26_sp30();
void pl26_sp30(PLW *wk) {
    u8 temp_a0;

    wk->step += 1;
    super_add(wk, 4);
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->vel_x = -0x30000;
        wk->vel_y = -0x50000;
        wk->timer = 2;
        break;
    case 1:
        wk->vel_x = -0x50000;
        wk->vel_y = -0x50000;
        wk->timer = 3;
block_10:;
        break;
    case 2:
        wk->vel_x = -0x70000;
        wk->vel_y = -0x50000;
        wk->timer = 3;
        goto block_10;
    }
    wk->acc_x = 0;
    wk->acc_y = 0;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pls26_set(wk, 6, 0);
    pls26_set(wk, 6, 1);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

void pl26_sp31(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl26_sp32();
void pl26_sp32(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->vel_x = 0x10000;
        wk->acc_x = -0x1000;
        land_pos_set(wk);
        wk->no_atk_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        if (wk->strength == 2) {
            wk->dir = (s8) wk->opp_dir;
        }
    } else {
        if (wk->hit_flag != 0) {
            temp_v0 = fa_wk_1C->v;
            if (temp_v0 == 0) {
                wk->no_atk_flag = 1;
            } else {
                fa_wk_1C->v = (s16) (temp_v0 - 1);
                wk->hit_flag = 0;
            }
        }
        pl_char_move(wk);
    }
}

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
    pl_char_set(wk, ANIM_KIND_SP, 0x3A);
}

void pl26_sp41();
void pl26_sp41(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((wk->frm_03 != 0) && (catch_check(wk, 0x2C) == 1)) {
        wk->step += 1;
        super_add(wk, 4);
        pls26_set(wk, 8, 0x37);
        pl_char_set(wk, ANIM_KIND_SP, 0x3B);
        ok_catch(wk);
        pl_all_stop(temp_s0);
        pl_shell_hit_sd(temp_s0);
        catch_hosei0(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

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
        temp_s0->juggle_cnt = 0;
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
    pl_char_set(wk, ANIM_KIND_SP, 0x37);
}

void pl26_sp51();
void pl26_sp51(PLW *wk) {

    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = 0xA0000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->unk_14F[0] = 0x7F;
        switch (wk->strength) {
        case 0:
            wk->timer = 0xC;
            break;
        case 1:
            wk->timer = 0x18;
            break;
        case 2:
            wk->timer = 0x24;
            break;
        }
        pls26_set(wk, 3, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x38);
    }
    pl_char_move(wk);
}

void pl26_sp52();
void pl26_sp52(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1_2;
    u8 temp_v1;

    temp_s0 = wk->opp;
    pl_rate_add_x();
    pl_char_move(wk);
    if (!(wk->timer & 7)) {
        pls26_set(wk, 9, 0x38);
    }
    temp_v1 = (u8) wk->wall_edge;
    if ((temp_v1 != 0) && ((temp_v1 & 0xFF) == (wk->dir + 1))) {
        wk->step += 1;
        wk->unk_19B[1] = 1;
        wk->unk_14F[0] = 0;
        if (wk->dir != 0) {
            temp_s0->pos_x = temp_s0->pos_x - 1;
        } else {
            temp_s0->pos_x = temp_s0->pos_x + 1;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
        return;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 == 0) {
        wk->step += 1;
        wk->unk_19B[1] = 1;
        wk->unk_14F[0] = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
    }
}

extern void (*pl26_sp6_tbl__691[])();
void pl26_sp6(PLW *wk);
void pl26_sp6(PLW *wk) {
    void **p = (void **)((u8 *)wk + 0x3C0);
    void *temp_v1;
    void *temp_v1_2;

    temp_v1 = p[0];
    if (((temp_v1 == 0) || (M2C_FIELD(temp_v1, s8 *, 0x14E) == 0)) &&
        ((temp_v1_2 = p[1], temp_v1_2 == 0) ||
         (M2C_FIELD(temp_v1_2, s8 *, 0x14E) == 0))) {
        pl26_sp6_tbl__691[wk->step](wk);
    }
}

void pl26_sp60();
void pl26_sp60(PLW *wk) {
    s16 temp_v1;

    wk->step += 1;
    wk->wait_timer = 0;
    combo_calc();
    if (wk->air_flag == 0) {
        if (wk->strength != 2) {
            pl_char_set(wk, ANIM_KIND_SP, 0x1B);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
        return;
    }
    temp_v1 = wk->ground_y;
    if (wk->pos_y < temp_v1) {
        wk->pos_y = temp_v1;
        wk->pos_y_frac = 0;
    }
    if (wk->strength != 2) {
        pl_char_set(wk, ANIM_KIND_SP, 0x23);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x28);
}

void pl26_sp61();
void pl26_sp61(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        if (wk->air_flag == 0) {
            pl_spcom_ef(wk, 0, 0x50);
        } else {
            pl_spcom_ef(wk, 4, 0x58);
        }
    }
    pl_char_move(wk);
}

void pl26_sp62();
void pl26_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->timer = (s16) ((wk->strength + 4) << 5);
        wk->wait_timer = 1;
        super_time_set(wk);
        wk->unk_022 = 0;
        wk->timer2 = 0;
        if (wk->strength == 2) {
            pls26_set(wk, 4, 0);
        }
        pshl26_set(wk, 2);
        pshl26_set(wk, 3);
    }
}

void pl26_sp63();
void pl26_sp63(PLW *wk) {
    s16 temp_v0;
    u16 temp_a0;

    if (wk->strength != 0) {
        temp_a0 = wk->lever_trg;
        if ((temp_a0 & 0x300) != 0x300) {
            if (((temp_a0 & 0x600) == 0x600) || ((temp_a0 & 0x500) == 0x500)) {
                goto block_5;
            }
        } else {
block_5:
            wk->timer = 1;
        }
    }
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        if (wk->air_flag == 0) {
            wk->step = 6;
            if (wk->strength != 2) {
                pl_char_set(wk, ANIM_KIND_SP, 0x1D);
            } else {
                pl_char_set(wk, ANIM_KIND_SP, 0x21);
            }
        } else {
            wk->step += 1;
            if (wk->strength != 2) {
                pl_char_set(wk, ANIM_KIND_SP, 0x25);
            } else {
                pl_char_set(wk, ANIM_KIND_SP, 0x2A);
            }
        }
        CpSnd_pl_vo_Req(wk, 0x35);
        return;
    }
    if (wk->timer < 0x20) {
        wk->wait_timer = 0;
    }
    wk->timer2 += 0x800;
    pl_char_move(wk);
}

void pl26_sp64();
void pl26_sp64(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x6000;
    }
    pl_char_move(wk);
}

void pl26_sp65();
void pl26_sp65(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        if (wk->strength != 2) {
            pl_char_set(wk, ANIM_KIND_SP, 0x27);
        } else {
            pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        }
    }
    pl_char_move(wk);
}

extern void (*pl26_sp7_tbl__778[])();
void pl26_sp7();
void pl26_sp7(PLW *wk) {
    pl26_sp7_tbl__778[wk->step]();
}

void pl26_sp70();
void pl26_sp70(PLW *wk) {
    wk->unk_022 = 1;
    wk->wait_timer = 0x5A;
    if (wk->air_flag == 0) {
        wk->step = 4;
        if (wk->strength != 2) {
            pl_char_set(wk, ANIM_KIND_SP, 0x1C);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x20);
        return;
    }
    wk->step += 1;
    if (wk->strength != 2) {
        pl_char_set(wk, ANIM_KIND_SP, 0x24);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x29);
}

void pl26_sp71(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0x77;
        pshl26_set(wk, 4);
        wk->timer = 0x32;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef2(wk, 4, 0x6E);
    }
    if ((u8) wk->unk_1A3[1] == 1) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->unk_1A3[1] = 0;
        }
    } else if (wk->is_cpu == 0) {
        if ((((s8) wk->frm_flags < 0) && !(wk->lever & 0x700)) || (temp_v1_2 = wk->wait_timer - 1, wk->wait_timer = temp_v1_2, ((s16) temp_v1_2 == 0))) {
            wk->step += 1;
            if (wk->strength != 2) {
                pl_char_set(wk, ANIM_KIND_SP, 0x26);
                return;
            }
            pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        }
    } else if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->strength != 2) {
            pl_char_set(wk, ANIM_KIND_SP, 0x26);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        return;
    }
}


void pl26_sp72();
void pl26_sp72(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x6000;
    }
}

void pl26_sp73();
void pl26_sp73(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 5;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        if (wk->strength != 2) {
            pl_char_set(wk, ANIM_KIND_SP, 0x27);
        } else {
            pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        }
    }
    pl_char_move(wk);
}

void pl26_sp74(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0x77;
        pshl26_set(wk, 4);
        wk->timer = 0x32;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef2(wk, -4, 0x6E);
    }
    if ((u8) wk->unk_1A3[1] == 1) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->unk_1A3[1] = 0;
        }
    } else if (wk->is_cpu == 0) {
        if ((((s8) wk->frm_flags < 0) && !(wk->lever & 0x700)) || (temp_v1_2 = wk->wait_timer - 1, wk->wait_timer = temp_v1_2, ((s16) temp_v1_2 == 0))) {
            wk->step += 1;
            if (wk->strength != 2) {
                pl_char_set(wk, ANIM_KIND_SP, 0x1E);
                return;
            }
            pl_char_set(wk, ANIM_KIND_SP, 0x22);
        }
    } else if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->strength != 2) {
            pl_char_set(wk, ANIM_KIND_SP, 0x1E);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x22);
        return;
    }
}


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
    pl_char_set(wk, ANIM_KIND_SP, 0x2D);
}

void pl26_sp81();
void pl26_sp81(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x10, 0x40);
    }
    pl_char_move(wk);
}

void pl26_sp82();
void pl26_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->unk_1B1[1] = 1;
        super_time_set(wk);
        wk->timer = (s16) (wk->strength + 3);
        wk->timer2 = 6;
        wk->hit_flag = 0;
        wk->vel_x = -0x80000;
        wk->vel_y = -0x40000;
        wk->acc_x = wk->pos_fx_x;
        wk->acc_y = wk->pos_fx_y;
        pls26_set(wk, 6, 0);
        pls26_set(wk, 6, 1);
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
    }
}

void pl26_sp83();
void pl26_sp83(PLW *wk) {
    s16 temp_a0;
    s16 temp_v1;

    temp_v1 = wk->timer2;
    if (temp_v1 == 0) {
        pl_char_move(wk);
    } else {
        wk->timer2 = temp_v1 - 1;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->no_atk_flag = 0;
        wk->timer2 = 5;
        temp_a0 = wk->timer;
        if (temp_a0 == (wk->strength + 3)) {
            CpSnd_pl_vo_Req(wk, 0x1F);
            return;
        }
        if ((temp_a0 - 1) == 0) {
            CpSnd_pl_vo_Req(wk, 0x20);
        }
    }
}

void pl26_sp84(PLW *wk);
void pl26_sp84(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;
    PLW *hp_opp = wk->opp;

    wk->pos_fx_x += wk->vel_x;
    wk->pos_fx_y += wk->vel_y;
    if (wk->hit_flag != 0) {
        wk->unk_18C[1] = 1;
        hp_opp->dir = wk->dir ^ 1;
        wk->hit_flag = 0;
        temp_v0 = wk->timer2 - 1;
        wk->timer2 = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    if (land_pos_ck((s32) wk) == 1) {
        temp_v0_2 = wk->timer - 1;
        wk->timer = temp_v0_2;
        if ((s16) temp_v0_2 == 0) {
            wk->step += 1;
            wk->air_flag = 0;
            wk->unk_1B1[1] = 0;
            wk->vel_x = 0x10000;
            wk->acc_x = -0x1000;
            land_pos_set(wk);
            wk->no_atk_flag = 0;
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
        } else {
            wk->step = 3;
            pls26_set(wk, 5, 0);
            wk->timer2 = wk->timer;
            wk->pos_fx_x = wk->acc_x;
            wk->pos_fx_y = wk->acc_y;
            if (wk->timer == 1) {
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x34);
            } else {
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
            }
            pls26_set(wk, 9, 0x3B);
        }
    }
    pl_char_move(wk);
}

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
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl26_spa_tbl__939[])();
void pl26_spa();
void pl26_spa(PLW *wk) {
    pl26_spa_tbl__939[wk->step]();
}

void pl26_spa0();
void pl26_spa0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = -0x40000;
    wk->vel_y = 0x50000;
    wk->timer = 3;
    wk->acc_x = 0x8000;
    wk->acc_y = -0x6000;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x3C);
}

void pl26_spa1();
void pl26_spa1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        if (wk->air_flag == 0) {
            wk->air_flag = 1;
            pl_jump_sd(wk);
        }
    }
    pl_char_move(wk);
}

void pl26_spa2();
void pl26_spa2(PLW *wk) {
    s16 temp_v0;

    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    pl_char_move(wk);
}

void pl26_spa3();
void pl26_spa3(PLW *wk) {
    s16 temp_v1;

    pl_rate_add_y();
    pl_char_move(wk);
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        pls26_set(wk, 7, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x3D);
    }
}

void pl26_spa4();
void pl26_spa4(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x3E);
    }
    pl_char_move(wk);
}

extern void (*pl26_jnage_tbl__989[])();
extern void (*pl26_nage_tbl__988[])();
void pl26_nage();
void pl26_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        pl26_nage_tbl__988[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl26_jnage_tbl__989[wk->step]();
    catch_hosei0(wk);
}

void pl26_nage0();
void pl26_nage0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    pls26_set(wk, 0xD, 0x36);
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl26_nage1();
void pl26_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1B1[1] = 0;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x20);
            return;
        }
        catch_out(wk, 0x21);
        return;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags == 1) {
        wk->frm_flags = 0;
        pls26_set(wk, 0xC, 0);
    }
}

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
    pl_char_set(wk, ANIM_KIND_SP, 3);
}

void pl26_jnage1();
void pl26_jnage1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1B1[1] = 0;
        catch_out(wk, 0x1F);
        wk->vel_x = -0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl26_jnage2();
void pl26_jnage2(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 4);
    }
}

void pl26_jnage3();
void pl26_jnage3(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}
