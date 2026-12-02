#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl16_special();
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
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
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
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038ECA0 + wk->win_pose) + 0x2C);
}

void pl16_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl16_appear_tbl__66[2])();
void pl16_appear();
void pl16_appear(PLW *wk) {
    pl16_appear_tbl__66[wk->step]();
}

void pl16_app_int(PLW *wk);
void pl16_app_int(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    wk->unk_3C4 = 0;
    temp_v1 = temp_a1->char_id;
    if (temp_v1 == 10) {
        wk->unk_020 = 1;
        pl16_app_mov();
        return;
    }
    if (temp_v1 == 18) {
        wk->unk_020 = 2;
        pl16_app_mov();
        return;
    }
    if (temp_v1 == 41) {
        wk->unk_020 = 4;
        pl16_app_mov();
        return;
    }
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    if (wk->is_cpu != 0) {
        wk->unk_020 = 3;
    } else {
        wk->unk_020 = 0;
    }
    pl16_app_mov();
}

void pl16_app_mov(PLW *wk) {
    app_move_tbl__87[wk->unk_020]();
}

extern void (*type00_app_tbl__92[])();
void type00_app_0020DE30();
void type00_app_0020DE30(PLW *wk) {
    type00_app_tbl__92[(u8) wk->unk_3C4]();
}

void ty00_app00_0020DE50();
void ty00_app00_0020DE50(PLW *wk) {
    wk->unk_3C4 += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void ty00_app01_0020DE70();
void ty00_app01_0020DE70(PLW *wk) {

    if (Sys->unk_13F[3] == 0) {
        wk->unk_3C4 += 1;
        if (Rnd() & 1) {
            pl_speech(wk, 0);
            wk->timer = 0x84;
        } else {
            pl_speech(wk, 1);
            wk->timer = 0x8A;
        }
    }
}

void ty00_app02_0020DEF0();
void ty00_app02_0020DEF0(PLW *wk) {
    s16 temp_v1;
    s8 temp_a0;

    temp_v1 = wk->timer;
    if (temp_v1 != 0) {
        wk->timer = temp_v1 - 1;
    } else {
        pl_char_move(wk);
    }
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        pls16_set(wk, 4, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*type01_app_tbl__121[])();
void type01_app_0020DF70();
void type01_app_0020DF70(PLW *wk) {
    type01_app_tbl__121[(u8) wk->unk_3C4]();
}

void ty01_app00_0020DF90();
void ty01_app00_0020DF90(PLW *wk) {
    wk->unk_3C4 += 1;
    wk->unk_3C2[0] = 0;
    wk->timer2 = 0;
}

void ty01_app01_0020DFB0();
void ty01_app01_0020DFB0(PLW *wk) {
    pl_char_move(wk);
    if (Sys->unk_13F[3] == 0) {
        wk->unk_3C4 += 1;
        pl_char_set(wk, ANIM_KIND_SP, 2);
    }
}

M2C_UNK pls16_set(PLW *, M2C_UNK, M2C_UNK);
M2C_UNK pshl16_set(PLW *, M2C_UNK, M2C_UNK);
void ty01_app02_0020E000();
void ty01_app02_0020E000(PLW *wk) {
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_a0_4;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        pshl16_set(wk, 1, 1);
        wk->unk_3C2[0] = 1;
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 2) {
        wk->frm_03 = temp_a0_2 & ~2;
        wk->strength = 1;
        pshl16_set(wk, 2, 1);
    }
    temp_a0_3 = wk->frm_03;
    if (temp_a0_3 & 4) {
        wk->frm_03 = temp_a0_3 & ~4;
        pls16_set(wk, 1, 0);
    }
    temp_a0_4 = wk->frm_03;
    if (temp_a0_4 & 8) {
        wk->frm_03 = temp_a0_4 & ~8;
        pls16_set(wk, 1, 1);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_3C4 += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
    }
}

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

void ty02_app00_0020E190();
void ty02_app00_0020E190(PLW *wk) {
    pl_char_move(wk);
    if (Sys->unk_13F[3] == 0) {
        wk->unk_3C4 += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
    }
}

extern void (*type03_app_tbl__169[])();
void type03_app_0020E1E0();
void type03_app_0020E1E0(PLW *wk) {
    type03_app_tbl__169[(u8) wk->unk_3C4]();
}

void ty03_app00();
void ty03_app00(PLW *wk) {
    wk->unk_3C4 += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void ty03_app01();
void ty03_app01(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->unk_3C4 += 1;
        wk->timer = 0x8A;
    }
}

extern void (*type04_app_tbl__184[2])();
void type04_app_0020E250();
void type04_app_0020E250(PLW *wk) {
    type04_app_tbl__184[(u8) wk->unk_3C4]();
}

void ty04_app00();
void ty04_app00(PLW *wk) {
    pl_char_move(wk);
    if (Sys->unk_13F[3] == 0) {
        wk->unk_3C4 += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
    }
}

extern void (*pl16_nk_tbl__196[])();
extern void (*pl16_np_tbl__195[])();
extern void (*pl16_sk_tbl__198[2])();
extern void (*pl16_sp_tbl__197[2])();
void pl16_atck();
void pl16_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl16_np_tbl__195[wk->step]();
            return;
        }
        pl16_nk_tbl__196[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl16_sp_tbl__197[wk->step]();
        return;
    }
    pl16_sk_tbl__198[wk->step]();
}

void pl16_nml_p00(void *arg0, M2C_UNK arg1);
void pl16_nml_p00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8)(M2C_FIELD(arg0, s8 *, 7) + 1);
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2E) {
            var_a1 = 2;
        } else {
            var_a1 = 3;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 3;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x3A) {
                var_a1 = 4;
                ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            } else var_a1 = 5;
        }
        break;
    }

    pl_atck_nml(arg0, var_a1);
}

void pl16_nml_p02();
void pl16_nml_p02(PLW *wk) {

    pl_atck_move();
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - 0x10;
        } else {
            wk->pos_x = wk->pos_x + 0x10;
        }
    }
}

void pl16_nml_p03();
void pl16_nml_p03(PLW *wk) {
    s8 temp_a0;
    s8 temp_a0_2;

    pl_atck_move();
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - 0x20;
        } else {
            wk->pos_x = wk->pos_x + 0x20;
        }
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 2) {
        wk->frm_03 = temp_a0_2 & ~2;
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - 0x10;
        } else {
            wk->pos_x = wk->pos_x + 0x10;
        }
    }
}

void pl16_nml_k00();
void pl16_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_a2;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_a2 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
            var_a1 = 0xA;
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x60000;
            var_a1 = 0xB;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = -0x2000;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl16_nml_k02();
void pl16_nml_k02(PLW *wk) {
    s8 temp_v1;

    if (wk->frm_03 & 1) {
        pl_rate_dir_x(wk);
        if (wk->vel_x < 0) {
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

void pl16_sit_p00();
void pl16_sit_p00(PLW *wk) {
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

void pl16_sit_k00();
void pl16_sit_k00(PLW *wk) {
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

void pl16_jatck_set(PLW *wk);
void pl16_jatck_set(PLW *wk) {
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

s32 cmd_gc16_ck();
static s32 com_atemi(s32 arg0);
static s32 com_dead(s32 arg0);
static s32 com_dead_sw(PLW *wk);
static s32 com_jyaei(s32 arg0);
s32 com_provoke_0020EFE0(s32);
static s32 com_raising(PLW *arg0);
static s32 com_reppuu(s32 arg0);
static s32 com_sippuu(s32 arg0);
void pl16_special_ck();
void pl16_special_ck(s32 arg0) {
    if ((com_raising((PLW *) arg0) == 0) && (com_dead(arg0) == 0) && (com_dead_sw((PLW *) arg0) == 0) && (com_reppuu(arg0) == 0) && (com_sippuu(arg0) == 0) && (com_atemi(arg0) == 0) && (com_jyaei(arg0) == 0) && (com_provoke_0020EFE0(arg0) == 0)) {
        cmd_gc16_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc16_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 9;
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

static s32 com_raising(PLW *arg0) {
    s32 uninit_v0;
    s8 *temp_s1;

    temp_s1 = (void *) ((u8 *)arg0 + 0x2D8);
    if (cmd_1632143p_check(arg0, temp_s1) == 1) {
        if (arg0->shell_cnt != 0) {
            return 0;
        }
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_GEE_RAISING_STORM;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s1);
            return 1;
        }
block_7:
        /* Duplicate return node #8. Try simplifying control flow for better match */
        goto end;
    }
end:
    return 0;
}

static s32 lk_sp_ck();
s32 super3_ck(s32);
static s32 com_dead(s32 arg0) {
    s32 temp_s1;
    u8 temp_a1;

    temp_s1 = arg0 + 0x2F8;
    if (cmd_632146k_check(arg0, temp_s1) == 1) {
        if ((lk_sp_ck((PLW *) arg0, (PLW *) temp_s1) != 0) && (super3_ck(arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            pl_com_all_clr(arg0);
            return 1;
        }
    }
    return 0;
}

static s32 hp_sp_ck();
extern u8 dead_sw_t[];
static s32 com_dead_sw(PLW *wk) {
    s8 *temp_s0;
    u16 temp_v1;

    temp_s0 = (s8 *)wk + 0x300;
    if ((wk->routine_0 != 1) || (wk->routine_1 != 0) || (wk->routine_2 != 8) || (*(u16 *)&wk->sp_id != SP_GEE_DEADLY_RAVE)) {
        return 0;
    }
    if (wk->frm_02 != 0) {
        temp_v1 = ((s16 *)dead_sw_t)[wk->unk_3C0[1]];
        if (temp_v1 != 0) {
            if (wk->lever_trg == (temp_v1 & 0xFFFF)) {
                wk->unk_3C2[1] = 1;
                return 1;
            }
        } else if ((cmd_214p_check(wk, temp_s0) == 1) && (hp_sp_ck(wk, temp_s0) != 0)) {
            pl_super_set(wk);
            *(u16 *)&wk->sp_id = 8U;
            wk->dir = wk->opp_dir;
            wk->atck_flag = 1;
            combo_punch(wk, temp_s0);
            return 1;
        }
    }
    return 0;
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
static s32 lk_sp_ck(void *arg0) {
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
static s32 hp_sp_ck(void *arg0) {
    return (M2C_FIELD(arg0, u16 *, 0x4FE) & 0x400) != 0;
}

static s32 com_atemi(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if (cmd_63214p_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_reppuu(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_236p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }

    }
    return 0;
}

static s32 com_sippuu(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    if (cmd_214p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck2(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_jyaei(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1 &&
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

s32 cmd_start_check();
s32 com_provoke_0020EFE0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

extern s32 em_super_ck();
extern s32 em_super3_ck();
s32 em16_special_ck(PLW *wk);
s32 em16_special_ck(PLW *wk) {
    switch ((u16) wk->sp_id) {
    case SP_GEE_UPPER_BODY_BLOW:
    case SP_GEE_PROVOKE:
        wk->atck_flag = 0;
        /* fallthrough */
    case SP_GEE_EVIL_SHADOW_SMASHER:
        return 1;
    case SP_GEE_WIND_SLICE:
        if (wk->shell_cnt == 0) {
            return 1;
        }
        break;
    case SP_GEE_GALE_SLASH:
        if (wk->air_flag != 0 && wk->shell_cnt == 0) {
            return 1;
        }
        break;
    case SP_GEE_RAISING_STORM:
        return em_super_ck();
    case SP_GEE_DEADLY_RAVE:
    case SP_GEE_DEADLY_RAVE_SW:
        return em_super3_ck();
    }
    return 0;
}

void em16_special(PLW *wk) {
    pl16_special(wk);
}

extern void (*pl16_sp_tbl__491[])();
void pl16_special(PLW *wk) {
    pl16_sp_tbl__491[(u16) wk->sp_id]();
}

extern void (*pl16_sp0_tbl__496[2])();
void pl16_sp0();
void pl16_sp0(PLW *wk) {
    pl16_sp0_tbl__496[wk->step]();
}

void pl16_sp00();
void pl16_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
    wk->unk_3C2[0] = 0;
}

M2C_UNK pls16_set(PLW *, M2C_UNK, M2C_UNK);
M2C_UNK pshl16_set(PLW *, M2C_UNK, M2C_UNK);
void pl16_sp01();
void pl16_sp01(PLW *wk) {
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_a0_4;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        pshl16_set(wk, 1, 0);
        wk->unk_3C2[0] = 1;
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 2) {
        wk->frm_03 = temp_a0_2 & ~2;
        pshl16_set(wk, 2, 0);
    }
    temp_a0_3 = wk->frm_03;
    if (temp_a0_3 & 4) {
        wk->frm_03 = temp_a0_3 & ~4;
        pls16_set(wk, 1, 0);
    }
    temp_a0_4 = wk->frm_03;
    if (temp_a0_4 & 8) {
        wk->frm_03 = temp_a0_4 & ~8;
        pls16_set(wk, 1, 1);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl16_sp1_tbl__519[])();
void pl16_sp1();
void pl16_sp1(PLW *wk) {
    pl16_sp1_tbl__519[wk->step]();
}

void pl16_sp10();
void pl16_sp10(PLW *wk) {
    s32 temp_v1;
    u8 var_v0;

    wk->step += 1;
    wk->atck_flag = 0;
    super_add(wk, 4);
    if (wk->is_cpu != 0) {
        var_v0 = 2;
        temp_v1 = (u16) wk->em_arg0 & 0xF;
        if (temp_v1 != 2) {
            var_v0 = 1;
            switch (temp_v1) {                      /* irregular */
            case 0:
                wk->strength = 0;
                break;
            case 1:
                wk->strength = var_v0;
                goto block_7;
            }
        } else {
            wk->strength = var_v0;
block_7:;
        }
    }
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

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
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
    catch_hosei0(wk);
}

void pl16_sp14();
void pl16_sp14(PLW *wk) {
    s8 temp_v1;
    s8 temp_v1_3;
    u8 temp_v1_2;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 & 2) {
        wk->frm_03 = temp_v1 & ~2;
        temp_v1_2 = wk->strength;
        switch (temp_v1_2) {                        /* irregular */
        case 0:
            cam_shake_set(0U);
            catch_dm_calc(wk, 0x32);
            ef_sp_gr_hit_set(wk, 0x40, 0);
            pl_down3_sd(wk);
            break;
        case 1:
            cam_shake_set(0U);
            catch_dm_calc(wk, 0x33);
            ef_sp_gr_hit_set(wk, -0x40, 0);
            pl_down3_sd(wk);
            break;
        }
    }
    temp_v1_3 = wk->frm_03;
    if (temp_v1_3 & 1) {
        wk->frm_03 = temp_v1_3 & ~1;
        wk->step += 1;
        catch_out(wk, wk->strength + 0x17);
    }
    catch_hosei0(wk);
}

void pl16_sp15();
void pl16_sp15(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if (wk->strength == 0) {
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

void pl16_atemi_set();
void pl16_atemi_set(PLW *wk) {
    PLW *temp_s1;
    u8 temp_a0;

    temp_s1 = wk->opp;
    pl_special_set(wk);
    wk->step = 6;
    wk->sp_id = SP_GEE_UPPER_BODY_BLOW;
    wk->atck_flag = 1;
    wk->hitstop2 = 8;
    temp_s1->hitstop2 = 0x10;
    pl_guard_sd(temp_s1);
    pl_catch_sd(wk);
    ok_catch(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        ef_pgcancel_set(wk, -0x23, 0x63);
        break;
    case 1:
        ef_pgcancel_set(wk, -0x1A, 0x49);
        break;
    case 2:
        ef_pgcancel_set(wk, -0x1F, 0x22);
        break;
    }
}

extern void (*pl16_sp2_tbl__578[])();
void pl16_sp2();
void pl16_sp2(PLW *wk) {
    pl16_sp2_tbl__578[wk->step]();
}

void pl16_sp20();
void pl16_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp21_rate_t[];
void pl16_sp21();
void pl16_sp21(PLW *wk) {
    s32 temp_a1;
    s32 temp_a2;
    s8 temp_a0;
    s8 temp_a0_2;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 2) {
        wk->frm_03 = temp_a0 & ~2;
        pls16_set(wk, 0, 0);
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 1) {
        wk->frm_03 = temp_a0_2 & ~1;
        wk->step += 1;
        pshl16_set(wk, 0, 0);
        wk->vel_x = sp21_rate_t[wk->strength].f0;
        temp_a2 = wk->strength * 0x10;
        wk->acc_x = sp21_rate_t[wk->strength].f1;
        temp_a1 = wk->strength * 0x10;
        wk->vel_y = sp21_rate_t[wk->strength].f2;
        wk->acc_y = sp21_rate_t[wk->strength].f3;
        rate_x_dir(wk, temp_a1, temp_a2);
    }
}

void pl16_sp22();
void pl16_sp22(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x2F);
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
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
    combo_calc(wk);
}

M2C_UNK pl_spcom_ef(PLW *, M2C_UNK, M2C_UNK);
void pl16_sp31();
void pl16_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 1, 0x7E);
    }
}

M2C_UNK super_time_set(PLW *);
void pl16_sp32();
void pl16_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->no_atemi = 1;
        super_time_set(wk);
    }
}


extern u8 sp33_tamacnt_t[4];

void pl16_sp33(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pls16_set(wk, 3, 0);
        pls16_set(wk, 3, 1);
        pshl16_set(wk, 3, 0);
        wk->unk_3C5[0] = (s8) sp33_tamacnt_t[wk->strength];
        wk->timer2 = 0;
    }
}

void pl16_sp34(PLW *wk);
void pl16_sp34(PLW *wk) {
    s32 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = ((u8 *) wk->unk_3C5)[0] - 1;
        wk->unk_3C5[0] = temp_v1;
        if ((temp_v1 & 0xFF) <= 0) {
            wk->step += 1;
            wk->unk_3C0[0] = 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2C);
        }
    }
}

extern void (*pl16_sp4_tbl__636[])();
void pl16_sp4();
void pl16_sp4(PLW *wk) {
    pl16_sp4_tbl__636[wk->step]();
}

void pl16_sp40();
void pl16_sp40(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
}

extern u8 sp41_rate_t[];
extern M2C_UNK sp41_time_t;
void pl16_sp41(PLW *wk);
void pl16_sp41(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->vel_x = (((s32 *)sp41_rate_t)[wk->strength]);
        wk->acc_x = 0;
        rate_x_dir(wk);
        wk->timer = ((s16 *)&sp41_time_t)[wk->strength];
        CpSnd_cm_vo_Req(wk, 0x52);
    }
}

void pl16_sp42();
void pl16_sp42(PLW *wk) {
    s16 temp_a0;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->target_dist < 0x38) {
        wk->step += 1;
        wk->vel_x = wk->vel_x / 2;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
        return;
    }
    temp_a0 = wk->timer;
    wk->timer = temp_a0 - 1;
    if (temp_a0 == 0) {
        wk->frm_03 = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
        pl_land_sd(wk);
        wk->step = 4;
    }
}

void pl16_sp43(PLW *wk);
void pl16_sp43(PLW *wk) {
    s16 var_a0;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_rate_clr(wk);
        if (wk->dir == 0) {
            var_a0 = -0x10;
        } else {
            var_a0 = 0x10;
        }
        wk->pos_x += var_a0;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_rate_clr(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x30);
        wk->step += 1;
    }
}

extern void (*pl16_sp5_tbl__671[2])();
void pl16_sp5();
void pl16_sp5(PLW *wk) {
    pl16_sp5_tbl__671[wk->step]();
}

void pl16_sp50();
void pl16_sp50(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
}

void pl16_sp51();
void pl16_sp51(PLW *wk) {
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_a0_4;
    s8 temp_a0_5;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        pshl16_set(wk, 3, 0);
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 2) {
        wk->frm_03 = temp_a0_2 & ~2;
        wk->unk_190[3] = 1;
        pshl16_set(wk, 3, 1);
    }
    temp_a0_3 = wk->frm_03;
    if (temp_a0_3 & 0x10) {
        wk->frm_03 = temp_a0_3 & ~0x10;
        wk->unk_190[3] = 0;
        pshl16_set(wk, 3, 2);
    }
    temp_a0_4 = wk->frm_03;
    if (temp_a0_4 & 4) {
        wk->frm_03 = temp_a0_4 & ~4;
        pls16_set(wk, 2, 0);
    }
    temp_a0_5 = wk->frm_03;
    if (temp_a0_5 & 8) {
        wk->frm_03 = temp_a0_5 & ~8;
        pls16_set(wk, 2, 1);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl16_sp6_tbl__696[2])();
void pl16_sp6();
void pl16_sp6(PLW *wk) {
    pl16_sp6_tbl__696[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl16_sp60();
void pl16_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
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
    pl_char_set(wk, ANIM_KIND_SP, 0x1D);
    wk->strength = 2;
    combo_calc(wk);
    wk->unk_3C0[1] = 0;
    wk->unk_3C2[1] = 0;
}

void pl16_sp71();
void pl16_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 7, 0x50);
    }
}

void pl16_sp72();
void pl16_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl16_sp73();
void pl16_sp73(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->vel_x = 0x70000;
        wk->acc_x = 0;
        rate_x_dir(wk);
        wk->timer = 0x28;
        CpSnd_cm_vo_Req(wk, 0x52);
    }
}

void pl16_sp74();
void pl16_sp74(PLW *wk) {
    s16 temp_a0_2;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->hit_flag != 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
        wk->vel_x = wk->vel_x / 4;
        return;
    }
    temp_a0_2 = wk->timer;
    wk->timer = temp_a0_2 - 1;
    if (temp_a0_2 == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x1E);
        pl_land_sd(wk);
        wk->step = 6;
    }
}

extern u8 dead_chr_t[8];
void pl16_sp75(PLW *wk);
void pl16_sp75(PLW *wk) {
    pl_rate_add_x();
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->is_cpu != 0) && (wk->frm_02 == 2)) {
        if (((u16 *)dead_sw_t)[wk->unk_3C0[1]] != 0) {
            wk->unk_3C2[1] = 1;
        } else {
            wk->step = 0;
            wk->sp_id = SP_GEE_DEADLY_RAVE_SW;
            return;
        }
    }
    {
        u8 *p = wk->unk_3C0;
        u8 *q = p + 3;
        if ((u8) wk->unk_3C2[1] != 0) {
            u8 *r;
            *q = 0;
            r = p + 1;
            pl_char_set(wk, ANIM_KIND_SP, dead_chr_t[wk->unk_3C0[1]]);
            *r = *r + 1U;
        }
    }
}

extern void (*pl16_sp8_tbl__769[2])();
void pl16_sp8();
void pl16_sp8(PLW *wk) {
    pl16_sp8_tbl__769[wk->step]();
}

void pl16_sp80(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x28);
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
    pl_char_set(wk, ANIM_KIND_SP, 0x2B);
}

extern void (*pl16_nage_tbl__799[2])();
void pl16_nage();
void pl16_nage(PLW *wk) {
    pl16_nage_tbl__799[wk->step](wk);
    catch_hosei0(wk);
}

void pl16_nage_int();
void pl16_nage_int(PLW *wk) {
    wk->step += 1;
    wk->unk_3C4 = 0;
    if (wk->unk_1DA[2] == 0) {
        wk->unk_020 = 0;
        wk->dir ^= 1;
        wk->opp_dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x29);
        return;
    }
    wk->dir ^= 1;
    wk->opp_dir ^= 1;
    wk->unk_020 = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x2A);
}

extern void (*pl16_nage_mov_tbl__811[2])();
void pl16_nage_mov();
void pl16_nage_mov(PLW *wk) {
    pl16_nage_mov_tbl__811[wk->unk_020]();
}

void nage_sinku(PLW *wk);
void nage_sinku(PLW *wk) {
    s8 temp_v1;
    u8 *base = (u8 *)(u8 *)wk + 0x3C0;
    u8 *state = base + 4;

    if (base[4] == 0) {
        temp_v1 = wk->frm_03;
        if (temp_v1 & 1) {
            wk->frm_03 = temp_v1 & ~1;
            *state += 1;
            catch_out(wk, 0x15);
        }
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
    if ((s8)wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

void nage_tataki(PLW *arg0);
void nage_tataki(PLW *arg0) {
    s8 temp_a0;
    s8 temp_a0_2;
    u8 *temp_v1;
    u8 *temp_s0;

    temp_v1 = (u8 *)arg0 + 0x3C0;
    temp_s0 = &((u8 *)((u16 *)temp_v1))[4];
    if (arg0->unk_3C4 == 0) {
        pl_char_move(arg0);
        temp_a0 = arg0->frm_03;
        if (temp_a0 & 1) {
            arg0->frm_03 = temp_a0 & ~1;
            *temp_s0 += 1;
            catch_out(arg0, 0x16);
        }
        temp_a0_2 = arg0->frm_03;
        if (temp_a0_2 & 2) {
            arg0->frm_03 = temp_a0_2 & ~2;
            catch_dm_calc(arg0, 0x2F);
            ef_sp_gr_hit_set(arg0, 0x40, 0);
            pl_down3_sd(arg0);
            cam_shake_set(0U);
        }
    } else {
        pl_char_move(arg0);
        if ((s8) arg0->frm_flags < 0) {
            arg0->dir ^= 1;
            pl_to_normal(arg0);
        }
    }
}
