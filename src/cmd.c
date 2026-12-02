#include "common.h"
#include "plw.h"
#include "m2c.h"
static s32 round_check(void *arg0, void *arg1, void *arg2);
s32 command_st_check(void *arg0, void *arg1, void *arg2);
static s32 shotchg_check(void *arg0, void *arg1, void *arg2);
static s32 charge_check(void *arg0, void *arg1, void *arg2);
static s32 button1_check(void *arg0, void *arg1, void *arg2);
static s32 rapid_check(void *arg0, void *arg1, void *arg2);
static s32 command_check(void *arg0, void *arg1, void *arg2);
extern u8 rapid_p_tbl[];
s32 rapid_p_check();
extern u8 rapid_k_tbl[];
s32 rapid_k_check();
extern u8 cmd_641236p_tbl[];
s32 cmd_641236p_check();
extern u8 cmd_63214p_tbl[];
s32 cmd_63214p_check();
extern u8 cmd_63214k_tbl[];
s32 cmd_63214k_check();
extern u8 cmd_632146p_tbl[];
s32 cmd_632146p_check();
extern u8 cmd_632146k_tbl[];
s32 cmd_632146k_check();
extern u8 cmd_41236p_tbl[];
s32 cmd_41236p_check();
extern u8 cmd_41236k_tbl[];
s32 cmd_41236k_check();
extern u8 cmd_2363214p_tbl[];
s32 cmd_2363214p_check();
extern u8 cmd_2363214k_tbl[];
s32 cmd_2363214k_check();
extern u8 cmd_23623p_tbl[];
s32 cmd_23623p_check();
extern u8 cmd_23623k_tbl[];
s32 cmd_23623k_check();
extern u8 cmd_236236s_tbl[];
s32 cmd_236236s_check();
extern u8 cmd_236236k_tbl[];
s32 cmd_236236k_check();
extern u8 cmd_22p_tbl[];
s32 cmd_22p_check();
extern u8 cmd_22k_tbl[];
s32 cmd_22k_check();
extern u8 cmd_214214p_tbl[];
s32 cmd_214214p_check();
extern u8 cmd_214214k_tbl[];
s32 cmd_214214k_check();
extern u8 cmd_21416p_tbl[];
s32 cmd_21416p_check();
extern u8 cmd_21416k_tbl[];
s32 cmd_21416k_check();
extern u8 cmd_2141236p_tbl[];
s32 cmd_2141236p_check();
extern u8 cmd_2141236k_tbl[];
s32 cmd_2141236k_check();
extern u8 cmd_1632143p_tbl[];
s32 cmd_1632143p_check();
extern u8 cmd_1239p_tbl[];
s32 cmd_1239p_check();
extern u8 chg_4646p_tbl[];
s32 chg_4646p_check();
extern u8 chg_4646k_tbl[];
s32 chg_4646k_check();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
extern M2C_UNK chg_16k_tbl;
s32 chg_16k_check();
extern u8 chg_1318p_tbl[];
s32 chg_1318p_check();
extern u8 chg_1318k_tbl[];
s32 chg_1318k_check();
extern u8 btn_aa6cd_tbl[];
s32 btn_aa6cd_check();
s32 cmd_632163214p_check();
s32 cmd_6321463214p_check();
s32 cmd_632163214k_check();
s32 cmd_6321463214k_check();
static s32 check_until();
static void check_reset();
static M2C_UNK check_ok(void *, s32);

static s32 dash_check(void *arg0, void *arg1, void *arg2);
s32 fdash_check();
s32 fdash_check(s32 a0) {
    return dash_check((void *) a0, (void *)(a0 + 0x258), (void *) 4);
}

static s32 dash_check(void *arg0, void *arg1, void *arg2);
s32 bdash_check();
s32 bdash_check(s32 a0) {
    return dash_check((void *) a0, (void *)(a0 + 0x260), (void *) 8);
}

static s32 button0_check(PLW *arg0, u8 *arg1, s32 arg2);
extern M2C_UNK btn_28_tbl;
s32 sjump_check();
s32 sjump_check(s32 a0) {
    return button0_check((PLW *) a0, (u8 *)(a0 + 0x268), (s32) &btn_28_tbl);
}

s32 btn_aa6cd_check(void *a0, void *a1) {
    return button1_check(a0, a1, (void *)btn_aa6cd_tbl);
}

s32 cmd_PP_check();
s32 cmd_PP_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u16 temp_a1;
    u8 temp_a1_2;
    u8 temp_v0;
    void *temp_a2;

    temp_a1 = M2C_FIELD(arg0, u16 *, 0x4FE);
    temp_a2 = (u8 *)arg0 + 0x280;
    fa_temp_a2_5 = (void *)temp_a2;
    if ((temp_a1 & BTN_LP_MP) == BTN_LP_MP) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & BTN_LP_HP) == BTN_LP_HP) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & BTN_MP_HP) == BTN_MP_HP) {
        fa_temp_a2_5->v = 2U;
block_7:;
    }
    temp_a1_2 = fa_temp_a2_5->v;
    if (temp_a1_2 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1_2 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_KK_check();
s32 cmd_KK_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u16 temp_a1;
    u8 temp_a1_2;
    u8 temp_v0;
    void *temp_a2;

    temp_a1 = M2C_FIELD(arg0, u16 *, 0x4FE);
    temp_a2 = (u8 *)arg0 + 0x288;
    fa_temp_a2_5 = (void *)temp_a2;
    if ((temp_a1 & 0x30) == 0x30) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & 0x50) == 0x50) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & 0x60) == 0x60) {
        fa_temp_a2_5->v = 2U;
block_7:;
    }
    temp_a1_2 = fa_temp_a2_5->v;
    if (temp_a1_2 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1_2 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_PPP_check();
s32 cmd_PPP_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u16 temp_a1;
    u8 temp_a1_2;
    u8 temp_v0;
    void *temp_a2;

    temp_a1 = M2C_FIELD(arg0, u16 *, 0x4FE);
    temp_a2 = (u8 *)arg0 + 0x290;
    fa_temp_a2_5 = (void *)temp_a2;
    if ((temp_a1 & BTN_LP_MP) == BTN_LP_MP) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & BTN_LP_HP) == BTN_LP_HP) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & BTN_MP_HP) == BTN_MP_HP) {
        fa_temp_a2_5->v = 2U;
block_7:;
    }
    temp_a1_2 = fa_temp_a2_5->v;
    if (temp_a1_2 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1_2 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_KKK_check();
s32 cmd_KKK_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u16 temp_a1;
    u8 temp_a1_2;
    u8 temp_v0;
    void *temp_a2;

    temp_a1 = M2C_FIELD(arg0, u16 *, 0x4FE);
    temp_a2 = (u8 *)arg0 + 0x298;
    fa_temp_a2_5 = (void *)temp_a2;
    if ((temp_a1 & 0x30) == 0x30) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & 0x50) == 0x50) {
        fa_temp_a2_5->v = 2U;
        goto block_7;
    }
    if ((temp_a1 & 0x60) == 0x60) {
        fa_temp_a2_5->v = 2U;
block_7:;
    }
    temp_a1_2 = fa_temp_a2_5->v;
    if (temp_a1_2 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1_2 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_LL_check();
s32 cmd_LL_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u8 temp_a1;
    u8 temp_v0;
    void *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x2A0;

    fa_temp_a2_5 = (void *)temp_a2;
    if (((M2C_FIELD(arg0, u16 *, 0x4F8) | M2C_FIELD(arg0, u16 *, 0x4FA)) & 0x110) == 0x110) {
        fa_temp_a2_5->v = 2U;
    }
    temp_a1 = fa_temp_a2_5->v;
    if (temp_a1 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_MM_check();
s32 cmd_MM_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u8 temp_a1;
    u8 temp_v0;
    void *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x2A8;

    fa_temp_a2_5 = (void *)temp_a2;
    if (((M2C_FIELD(arg0, u16 *, 0x4F8) | M2C_FIELD(arg0, u16 *, 0x4FA)) & 0x220) == 0x220) {
        fa_temp_a2_5->v = 2U;
    }
    temp_a1 = fa_temp_a2_5->v;
    if (temp_a1 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_HH_check();
s32 cmd_HH_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u8 temp_a1;
    u8 temp_v0;
    void *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x2B0;

    fa_temp_a2_5 = (void *)temp_a2;
    if (((M2C_FIELD(arg0, u16 *, 0x4F8) | M2C_FIELD(arg0, u16 *, 0x4FA)) & 0x440) == 0x440) {
        fa_temp_a2_5->v = 2U;
    }
    temp_a1 = fa_temp_a2_5->v;
    if (temp_a1 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_gc_check(PLW *wk);
s32 cmd_gc_check(PLW *wk) {
    s8 temp_v0;

    temp_v0 = Sys->unk_12E[wk->slot];
    switch (temp_v0) {
    case 9:
        wk->gc_rnd_cnt = (s8)(wk->gc_rnd_cnt + 1);
        if ((wk->gc_rnd_cnt == 2) && (Rnd() & 1)) {
            return 1;
        }
        break;
    case 8:
        return 1;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }

    if (wk->is_cpu == 0) {
        if (((wk->lever2 & LEVER_DIR_MASK) == LEVER_FWD) &&
            (((wk->lever_trg | wk->lever_trg_old) & BTN_MM) == BTN_MM)) {
            return 1;
        }
    }
    return 0;
}

s32 cmd_gc_r_check(PLW *wk);
s32 cmd_gc_r_check(PLW *wk) {
    s8 temp_v0;

    temp_v0 = Sys->unk_12E[wk->slot];
    switch (temp_v0) {
    case 12:
        wk->gc_rnd_cnt = (s8) (wk->gc_rnd_cnt + 1);
        if ((wk->gc_rnd_cnt == 2) && (Rnd() & 1)) {
            return 1;
        }
        break;
    case 10:
    case 11:
        return 1;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 13:
        break;
    }
    if (wk->is_cpu == 0) {
        if (((wk->lever_trg | wk->lever_trg_old) & BTN_LL) == BTN_LL) {
            return ((wk->lever & LEVER_VERT_MASK) != 0) ^ 1;
        }
    }
    return 0;
}

extern M2C_UNK cmd_16k_tbl;
s32 cmd_16k_check();
s32 cmd_16k_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_16k_tbl);
}

extern M2C_UNK cmd_28k_tbl;
s32 cmd_28k_check();
s32 cmd_28k_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_28k_tbl);
}

s32 cmd_22p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_22p_tbl);
}

s32 cmd_22k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_22k_tbl);
}

extern M2C_UNK cmd_646p_tbl;
s32 cmd_646p_check();
s32 cmd_646p_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_646p_tbl);
}

extern M2C_UNK cmd_236p_tbl;
s32 cmd_236p_check();
s32 cmd_236p_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_236p_tbl);
}

extern M2C_UNK cmd_236k_tbl;
s32 cmd_236k_check();
s32 cmd_236k_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_236k_tbl);
}

s32 cmd_63214k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_63214k_tbl);
}

s32 cmd_632146p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_632146p_tbl);
}

s32 cmd_632146k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_632146k_tbl);
}

s32 cmd_1632143p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_1632143p_tbl);
}

s32 cmd_2363214p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_2363214p_tbl);
}

s32 cmd_2363214k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_2363214k_tbl);
}

s32 cmd_2141236p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_2141236p_tbl);
}

s32 cmd_21416p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_21416p_tbl);
}

s32 cmd_2141236k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_2141236k_tbl);
}

s32 cmd_41236p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_41236p_tbl);
}

s32 cmd_41236k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_41236k_tbl);
}

s32 cmd_641236p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_641236p_tbl);
}

s32 cmd_1239p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_1239p_tbl);
}

s32 cmd_63214p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_63214p_tbl);
}

extern M2C_UNK cmd_623p_tbl;
s32 cmd_623p_check();
s32 cmd_623p_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_623p_tbl);
}

extern M2C_UNK cmd_623k_tbl;
s32 cmd_623k_check();
s32 cmd_623k_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_623k_tbl);
}

extern M2C_UNK cmd_421p_tbl;
s32 cmd_421p_check();
s32 cmd_421p_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_421p_tbl);
}

extern M2C_UNK cmd_421k_tbl;
s32 cmd_421k_check();
s32 cmd_421k_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_421k_tbl);
}

extern M2C_UNK cmd_214p_tbl;
s32 cmd_214p_check();
s32 cmd_214p_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_214p_tbl);
}

extern M2C_UNK cmd_214k_tbl;
s32 cmd_214k_check();
s32 cmd_214k_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_214k_tbl);
}

extern M2C_UNK cmd_412p_tbl;
s32 cmd_412p_check();
s32 cmd_412p_check(void *a0, void *a1) {
    return command_check(a0, a1, &cmd_412p_tbl);
}

s32 cmd_214214p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_214214p_tbl);
}

s32 cmd_214214k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_214214k_tbl);
}

s32 cmd_21416k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_21416k_tbl);
}

s32 cmd_23623k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_23623k_tbl);
}

extern u8 cmd_236236p_tbl[];
s32 cmd_236236p_check(PLW *wk, s8 *cmd);
s32 cmd_236236p_check(PLW *wk, s8 *cmd) {
    return command_check(wk, cmd, (void *)cmd_236236p_tbl);
}

s32 cmd_236236k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_236236k_tbl);
}

s32 cmd_23623p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_23623p_tbl);
}

s32 cmd_6321463214p_check(void) {
    return cmd_632163214p_check();
}

s32 cmd_6321463214k_check(void) {
    return cmd_632163214k_check();
}

extern u8 cmd_632163214p_tbl[];
s32 cmd_632163214p_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_632163214p_tbl);
}

extern u8 cmd_632163214k_tbl[];
s32 cmd_632163214k_check(void *a0, void *a1) {
    return command_check(a0, a1, (void *)cmd_632163214k_tbl);
}

extern M2C_UNK round1_p_tbl;
s32 round1_p_check();
s32 round1_p_check(void *a0, void *a1) {
    return round_check(a0, a1, &round1_p_tbl);
}

extern M2C_UNK round2_p_tbl;
s32 round2_p_check();
s32 round2_p_check(void *a0, void *a1) {
    return round_check(a0, a1, &round2_p_tbl);
}

extern M2C_UNK round2_k_tbl;
s32 round2_k_check();
s32 round2_k_check(void *a0, void *a1) {
    return round_check(a0, a1, &round2_k_tbl);
}

extern M2C_UNK round1_k_tbl;
s32 round1_k_check();
s32 round1_k_check(void *a0, void *a1) {
    return round_check(a0, a1, &round1_k_tbl);
}

extern M2C_UNK chg_46p_tbl;
s32 chg_46p_check();
s32 chg_46p_check(void *a0, void *a1) {
    return charge_check(a0, a1, &chg_46p_tbl);
}

extern M2C_UNK chg_43p_tbl;
s32 chg_43p_check();
s32 chg_43p_check(void *a0, void *a1) {
    return charge_check(a0, a1, &chg_43p_tbl);
}

extern M2C_UNK chg_46k_tbl;
s32 chg_46k_check();
s32 chg_46k_check(void *a0, void *a1) {
    return charge_check(a0, a1, &chg_46k_tbl);
}

s32 chg_16k_check(void *a0, void *a1) {
    return charge_check(a0, a1, &chg_16k_tbl);
}

extern M2C_UNK chg_43k_tbl;
s32 chg_43k_check();
s32 chg_43k_check(void *a0, void *a1) {
    return charge_check(a0, a1, &chg_43k_tbl);
}

extern M2C_UNK chg_28p_tbl;
s32 chg_28p_check();
s32 chg_28p_check(void *a0, void *a1) {
    return charge_check(a0, a1, &chg_28p_tbl);
}

extern M2C_UNK chg_28k_tbl;
s32 chg_28k_check();
s32 chg_28k_check(void *a0, void *a1) {
    return charge_check(a0, a1, &chg_28k_tbl);
}

s32 chg_4646p_check(void *a0, void *a1) {
    return charge_check(a0, a1, (void *)chg_4646p_tbl);
}

s32 chg_4646k_check(void *a0, void *a1) {
    return charge_check(a0, a1, (void *)chg_4646k_tbl);
}

s32 chg_1318k_check(void *a0, void *a1) {
    return charge_check(a0, a1, (void *)chg_1318k_tbl);
}

s32 chg_1318p_check(void *a0, void *a1) {
    return charge_check(a0, a1, (void *)chg_1318p_tbl);
}

s32 rapid_p_check(void *a0, void *a1) {
    return rapid_check(a0, a1, (void *)rapid_p_tbl);
}

s32 rapid_k_check(void *a0, void *a1) {
    return rapid_check(a0, a1, (void *)rapid_k_tbl);
}

extern M2C_UNK schg_LMP_tbl;
s32 schg_LMP_check();
s32 schg_LMP_check(void *a0, void *a1) {
    return shotchg_check(a0, a1, &schg_LMP_tbl);
}

extern M2C_UNK schg_LHP_tbl;
s32 schg_LHP_check();
s32 schg_LHP_check(void *a0, void *a1) {
    return shotchg_check(a0, a1, &schg_LHP_tbl);
}

extern M2C_UNK schg_MHP_tbl;
s32 schg_MHP_check();
s32 schg_MHP_check(void *a0, void *a1) {
    return shotchg_check(a0, a1, &schg_MHP_tbl);
}

extern M2C_UNK schg_LMK_tbl;
s32 schg_LMK_check();
s32 schg_LMK_check(void *a0, void *a1) {
    return shotchg_check(a0, a1, &schg_LMK_tbl);
}

extern M2C_UNK schg_LHK_tbl;
s32 schg_LHK_check();
s32 schg_LHK_check(void *a0, void *a1) {
    return shotchg_check(a0, a1, &schg_LHK_tbl);
}

extern M2C_UNK schg_MHK_tbl;
s32 schg_MHK_check();
s32 schg_MHK_check(void *a0, void *a1) {
    return shotchg_check(a0, a1, &schg_MHK_tbl);
}

s32 cmd_start_check();
s32 cmd_start_check(void *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_a2_5;
    u8 temp_a1;
    u8 temp_v0;
    void *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x2B8;

    fa_temp_a2_5 = (void *)temp_a2;
    if ((M2C_FIELD(arg0, u16 *, 0x504) & 0x8000) && (M2C_FIELD(arg0, u16 *, 0x500) & BTN_LK)) {
        fa_temp_a2_5->v = 2U;
    }
    temp_a1 = fa_temp_a2_5->v;
    if (temp_a1 != 0) {
        if (M2C_FIELD(arg0, s8 *, 6) != 0xD) {
            temp_v0 = temp_a1 - 1;
            fa_temp_a2_5->v = temp_v0;
            if (temp_v0 & 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_236236s_check(void *a0, void *a1) {
    return command_st_check(a0, a1, (void *)cmd_236236s_tbl);
}

extern M2C_UNK cmd_236s_tbl;
s32 cmd_236s_check();
s32 cmd_236s_check(void *a0, void *a1) {
    return command_st_check(a0, a1, &cmd_236s_tbl);
}

extern M2C_UNK cmd_214s_tbl;
s32 cmd_214s_check();
s32 cmd_214s_check(void *a0, void *a1) {
    return command_st_check(a0, a1, &cmd_214s_tbl);
}

extern s32 (*cmd_check_tbl__616[])();
static s32 command_check(void *arg0, void *arg1, void *arg2) {
    struct { s8 mode; s8 pad[4]; u8 count; } *cmd = arg1;
    u8 temp_a0;
    u8 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0x254) != 0) {
        pl_com_clr(arg1);
    }
    temp_a0 = cmd->count;
    if ((temp_a0 != 0) && (M2C_FIELD(arg0, s8 *, 6) != 0xD)) {
        temp_v0 = temp_a0 - 1;
        cmd->count = temp_v0;
        if (temp_v0 & 0xFF) {
            return 1;
        }
    }
    return cmd_check_tbl__616[cmd->mode](arg0, arg1, arg2);
}

static void cmd_check_next();
void cmd_ck_shot(void *arg0, void *arg1, s32 arg2);
void cmd_ck_init(void *arg0, void *arg1, u16 *arg2);
void cmd_ck_init(void *arg0, void *arg1, u16 *arg2) {
    u16 temp_a0;
    u16 var_a1;
    s8 temp_v1;

    M2C_FIELD(arg1, s8 *, 1) = 0;
    var_a1 = M2C_FIELD(arg0, s16 *, 0x500) & LEVER_DIR_MASK;
    temp_a0 = *arg2;
    if ((M2C_FIELD(arg1, s8 *, 4) != 0) && ((M2C_FIELD(arg0, s8 *, 4) != 1) || (temp_v1 = M2C_FIELD(arg0, s8 *, 6), (temp_v1 == 7)) || (temp_v1 == 8))) {
        var_a1 = M2C_FIELD(arg0, s16 *, 0x4F4) & LEVER_DIR_MASK;
    }
    if ((temp_a0 & 0xF) != (var_a1 & 0xFFFF)) {
        check_reset(arg1);
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    if (!(temp_a0 & CMD_STEP_LAST)) {
        cmd_check_next(arg1);
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    cmd_check_next(arg1);
    cmd_ck_shot(arg0, arg1, (s32) arg2);
}

void cmd_ck_move(void *arg0, void *arg1, s32 arg2);
void cmd_ck_move(void *arg0, void *arg1, s32 arg2) {
    u16 temp_a0;
    u16 var_a1;
    s8 temp_v0;
    s8 temp_v1;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    temp_a0 = *(u16 *)(arg2 + (M2C_FIELD(arg1, s8 *, 1) * 2));
    var_a1 = M2C_FIELD(arg0, s16 *, 0x500) & LEVER_DIR_MASK;
    if ((M2C_FIELD(arg1, s8 *, 4) != 0) && ((M2C_FIELD(arg0, s8 *, 4) != 1) || (temp_v1 = M2C_FIELD(arg0, s8 *, 6), (temp_v1 == 7)) || (temp_v1 == 8))) {
        var_a1 = M2C_FIELD(arg0, s16 *, 0x4F4) & LEVER_DIR_MASK;
    }
    if ((temp_a0 & 0xF) != (var_a1 & 0xF)) {
        check_until(arg1);
        return;
    }
    if (!(temp_a0 & CMD_STEP_LAST)) {
        cmd_check_next(arg1);
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    cmd_check_next(arg1);
    cmd_ck_shot(arg0, arg1, arg2);
}

extern s32 (*chg_check_tbl__715[])(void *, void *, void *);
extern s32 (*rnd_check_tbl__866[])();
extern s32 (*rapid_check_tbl__1081[2])();
extern s32 (*button0_check_tbl__1125[2])();
static M2C_UNK check_ok(void *, s32);
static M2C_UNK check_ok(void *, s32);
void cmd_ck_shot(void *arg0, void *arg1, s32 arg2) {
    s32 lev;
    s32 cmd;
    s32 t;
    u16 c;
    u16 var_v0;
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    c = *(u16 *)(arg2 + (M2C_FIELD(arg1, s8 *, 1) * 2));
    if (M2C_FIELD(arg0, s16 *, 0x15A) == 0) {
        var_v0 = (u16) (M2C_FIELD(arg0, u16 *, 0x50A) & BTN_ALL);
    } else {
        var_v0 = (u16) (M2C_FIELD(arg0, u16 *, 0x504) & BTN_ALL);
    }
    lev = var_v0;
    cmd = c & 0xFFFF;
    if (cmd & 0x4000) {
        t = (u16)lev;
        if (((t & BTN_KICK) >> 3) & t & BTN_PUNCH) {
            check_ok(arg1, lev);
        } else {
            check_until(arg1);
        }
        return;
    }
    if (cmd & 0x8000) {
        t = (u16)lev;
        if (cmd & t) {
            if (((cmd & BTN_PUNCH) == BTN_PUNCH) && ((t & BTN_PUNCH) == BTN_PUNCH)) {
                check_ok(arg1, lev);
                return;
            }
            if (((cmd & BTN_KICK) == BTN_KICK) && ((t & BTN_KICK) == BTN_KICK)) {
                check_ok(arg1, lev);
                return;
            }
        }
        check_until(arg1);
        return;
    }
    if (cmd & (u16)lev) {
        check_ok(arg1, lev);
    } else {
        check_until(arg1);
    }
}

static s32 charge_check(void *arg0, void *arg1, void *arg2) {
    s8 temp_v1;
    u8 *p = (u8 *)arg1;

    if ((p[5] != 0) && (*(s8 *)((u8 *)arg0 + 6) != 0xD)) {
        if (--p[5] != 0) {
            return 1;
        }
    }
    if (*(s8 *)((u8 *)arg0 + 5) == 0) {
        temp_v1 = *(s8 *)((u8 *)arg0 + 6);
        if (temp_v1 == 0xD || temp_v1 == 0x12) {
            *(s8 *)((u8 *)arg1 + 3) = *(s8 *)((u8 *)arg1 + 3) + 1;
        }
    }
    return chg_check_tbl__715[*(s8 *)arg1](arg0, arg1, arg2);
}

void chg_ck_move();
void chg_ck_init();
void chg_ck_init(void *arg0, void *arg1, u8 *arg2) {
    u8 var_v0;

    M2C_FIELD(arg1, s8 *, 1) = 0;
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    if (M2C_FIELD(arg0, s16 *, 0x15A) == 0) {
        var_v0 = *arg2;
        M2C_FIELD(arg1, u8 *, 3) = var_v0;
    } else {
        var_v0 = 1;
        M2C_FIELD(arg1, u8 *, 3) = var_v0;
    }
    chg_ck_move();
}

void chg_ck_move(arg0, arg1, arg2)
void *arg0;
void *arg1;
void *arg2;
{
    u32 temp_a0;
    s8 temp_v0;
    u16 temp_v1;

    temp_a0 = M2C_FIELD(arg0, s16 *, 0x500) & LEVER_DIR_MASK;
    temp_v1 = M2C_FIELD(arg2, u16 *, 2);
    if (!(temp_v1 & CMD_STEP_ANY)) {
        if ((temp_v1 & 0xF) != ((u16)temp_a0 & 0xF)) {
            check_reset(arg1);
            return;
        }
        goto block_6;
    }
    if (!(temp_v1 & (u16)temp_a0)) {
        check_reset(arg1);
        return;
    }
block_6:
    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
        M2C_FIELD(arg1, s8 *, 1) = (s8) (M2C_FIELD(arg1, s8 *, 1) + 1);
    }
    check_until(arg1);
}

void chg_ck_levr(void *arg0, void *arg1, s32 arg2);
void chg_ck_wait(void *arg0, s8 *arg1, void *arg2);
void chg_ck_wait(void *arg0, s8 *arg1, void *arg2) {
    u16 temp_a0;
    u16 temp_v1;

    temp_v1 = M2C_FIELD(arg2, u16 *, 2);
    temp_a0 = M2C_FIELD(arg0, s16 *, 0x500) & LEVER_DIR_MASK;
    if (!(temp_v1 & CMD_STEP_ANY)) {
        if ((temp_v1 & 0xF) == (temp_a0 & 0xF)) {
            check_until(arg1);
            return;
        }
        goto block_5;
    }
    if (temp_v1 & temp_a0) {
        check_until(arg1);
        return;
    }
block_5:
    *arg1 += 1;
    cmd_check_next(arg1);
    chg_ck_levr(arg0, arg1, (s32) arg2);
}

s32 chg_ck_shot(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void chg_ck_levr(void *arg0, void *arg1, s32 arg2) {
    s8 *p = (s8 *)arg1;
    s32 temp_v1;
    u16 temp_a3;
    u16 masked;
    s8 cnt;

    cnt = p[3] - 1;
    p[3] = cnt;
    if (cnt == 0) {
        check_reset(arg1);
        return;
    }
    temp_v1 = *(s16 *)((u8 *)arg0 + 0x500) & 0xF;
    temp_a3 = *(u16 *)(arg2 + (p[1] * 2));
    if (!(temp_a3 & CMD_STEP_ANY)) {
        masked = temp_v1;
        if ((temp_a3 & 0xF) != (masked & 0xF)) {
            check_until(arg1);
            return;
        }
    } else {
        if (!(temp_a3 & (u16)temp_v1)) {
            check_until(arg1);
            return;
        }
    }
    if ((temp_a3 & CMD_STEP_LAST) == 0) {
        cmd_check_next(arg1);
        return;
    }
    p[0] = p[0] + 1;
    p[1] = p[1] + 1;
    p[3] = 0xC;
    chg_ck_shot((s32) arg0, (s32) arg1, arg2, (s32) temp_a3);
}

extern void (*cmd_st_check_tbl__960[])();
extern void (*button1_check_tbl__1193[2])();
extern void (*schg_check_tbl__1227[])();
s32 chg_ck_shot(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 c;
    s32 lev;
    u16 var_v0;
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    c = *(u16 *)(arg2 + (M2C_FIELD(arg1, s8 *, 1) * 2));
    if (M2C_FIELD(arg0, s16 *, 0x15A) == 0) {
        var_v0 = (u16) (M2C_FIELD(arg0, u16 *, 0x50A) & BTN_ALL);
    } else {
        var_v0 = (u16) (M2C_FIELD(arg0, u16 *, 0x504) & BTN_ALL);
    }
    lev = var_v0;
    if (c & (u16)lev) {
        if (lev & BTN_ALL) {
            return check_ok((void *)arg1, lev);
        }
        return 0;
    }
    return check_until(arg1);
}

static s32 round_check(void *arg0, void *arg1, void *arg2) {
    struct { s8 mode; s8 pad[4]; u8 count; } *cmd = arg1;
    u8 temp_a0;
    u8 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0x254) != 0) {
        pl_com_clr(arg1);
    }
    temp_a0 = cmd->count;
    if ((temp_a0 != 0) && (M2C_FIELD(arg0, s8 *, 6) != 0xD)) {
        temp_v0 = temp_a0 - 1;
        cmd->count = temp_v0;
        if (temp_v0 & 0xFF) {
            return 1;
        }
    }
    return rnd_check_tbl__866[cmd->mode](arg0, arg1, arg2);
}

static void rnd_check_next();
void rnd_ck_init(void *arg0, void *arg1, u16 *arg2);
void rnd_ck_init(void *arg0, void *arg1, u16 *arg2) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, u16 *, 0x50C) & LEVER_DIR_MASK;
    if (temp_a0 == 0) {
        check_reset(arg1);
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    M2C_FIELD(arg1, u16 *, 6) = (u16) *arg2;
    if (temp_a0 == 1) {
        M2C_FIELD(arg1, s8 *, 1) = 0;
    } else if (temp_a0 == 4) {
        M2C_FIELD(arg1, s8 *, 1) = 1;
    } else if (temp_a0 == 2) {
        M2C_FIELD(arg1, s8 *, 1) = 2;
    } else if (temp_a0 == 8) {
        M2C_FIELD(arg1, s8 *, 1) = 3;
    } else {
        check_reset(arg1);
        return;
    }
    rnd_check_next(arg1);
}

typedef struct RC { s8 f0; s8 f1; s8 f2; s8 f3; s16 f4; s16 f6; } RC;
extern u16 rnd_check_tbl[4];
void rnd_ck_lev0(void *arg0, RC *arg1, s32 arg2);
void rnd_ck_lev0(void *arg0, RC *arg1, s32 arg2) {
    s8 c;
    s8 i;
    s32 m;

    c = arg1->f3 - 1;
    arg1->f3 = c;
    if (c == 0) {
        check_reset(arg1);
        return;
    }
    m = M2C_FIELD(arg0, s16 *, 0x50C) & LEVER_DIR_MASK;
    if (m != 0) {
        i = arg1->f1;
        arg2 = m & 0xFFFF;
        if (arg2 == rnd_check_tbl[(i + 1) & 3]) {
            arg1->f0 = arg1->f0 + 1;
            arg1->f6 = arg1->f6 - 1;
            arg1->f2 = 1;
            arg1->f1 = arg1->f1 + 1;
            arg1->f1 = arg1->f1 & 3;
            arg1->f3 = 0xC;
        } else if (arg2 == rnd_check_tbl[(i - 1) & 3]) {
            arg1->f0 = arg1->f0 + 1;
            arg1->f6 = arg1->f6 - 1;
            arg1->f2 = -1;
            arg1->f1 = arg1->f1 - 1;
            arg1->f1 = arg1->f1 & 3;
            arg1->f3 = 0xC;
        }
    }
    check_until(arg1);
}

extern u16 rnd_check_tbl[4];
void rnd_ck_lev1(PLW *arg0, s8 *arg1);
void rnd_ck_lev1(PLW *arg0, s8 *arg1) {
    s16 temp_v0_3;
    s32 temp_v0_2;
    s16 temp_a2;
    s8 temp_v0;

    temp_v0 = arg1[3] - 1;
    arg1[3] = temp_v0;
    if (temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    temp_v0_2 = *(s16 *)((u8 *)arg0 + 0x50C) & 0xF;
    if (temp_v0_2 == 0) {
        check_until(arg1);
        return;
    }
    temp_a2 = (arg1[1] + arg1[2]) & 3;
    if ((u16)temp_v0_2 == rnd_check_tbl[temp_a2]) {
        temp_v0_3 = *(s16 *)(arg1 + 6) - 1;
        *(s16 *)(arg1 + 6) = temp_v0_3;
        if (temp_v0_3 == 0) {
            arg1[0]++;
        }
        arg1[1] = temp_a2;
        rnd_check_next(arg1);
        return;
    }
    check_until(arg1);
}

void rnd_ck_shot(void *arg0, void *arg1, void *arg2);
extern u16 rnd_check_tbl[4];
void rnd_ck_lev2(void *arg0, void *arg1, void *arg2);
void rnd_ck_lev2(void *arg0, void *arg1, void *arg2) {
    s32 temp_v0_2;
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, s16 *, 0x50C) & LEVER_DIR_MASK;
    if (temp_v0_2 == 0) {
        check_until(arg1);
        return;
    }
    if ((temp_v0_2 & 0xFFFF) == rnd_check_tbl[(s16) ((M2C_FIELD(arg1, s8 *, 1) + M2C_FIELD(arg1, s8 *, 2)) & 3)]) {
        M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
        rnd_check_next(arg1);
        rnd_ck_shot(arg0, arg1, arg2);
        return;
    }
    check_until(arg1);
}

void rnd_ck_shot(void *arg0, void *arg1, void *arg2) {
    s32 temp_v1;
    u16 var_v0;
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    if (M2C_FIELD(arg0, s16 *, 0x15A) == 0) {
        var_v0 = (u16) (M2C_FIELD(arg0, u16 *, 0x50A) & BTN_ALL);
    } else {
        var_v0 = (u16) (M2C_FIELD(arg0, u16 *, 0x504) & BTN_ALL);
    }
    temp_v1 = var_v0 & 0xFFFF;
    if (!(temp_v1 & (u16) (M2C_FIELD(arg2, u16 *, 2) & BTN_ALL))) {
        check_until(arg1);
        return;
    }
    check_ok(arg1, temp_v1);
}

s32 command_st_check(void *arg0, void *arg1, void *arg2) {
    struct { s8 mode; s8 pad[4]; u8 count; } *cmd = arg1;
    u8 temp_a0;
    u8 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0x254) != 0) {
        pl_com_clr(arg1);
    }
    temp_a0 = cmd->count;
    if ((temp_a0 != 0) && (M2C_FIELD(arg0, s8 *, 6) != 0xD)) {
        temp_v0 = temp_a0 - 1;
        cmd->count = temp_v0;
        if (temp_v0 & 0xFF) {
            return 1;
        }
    }
    return ((s32 (*)(void *, void *, void *))cmd_st_check_tbl__960[cmd->mode])(arg0, arg1, arg2);
}

void cmd_st_ck_shot();
void cmd_st_ck_move(void *arg0, void *arg1, s32 arg2);
void cmd_st_ck_move(void *arg0, void *arg1, s32 arg2) {
    u16 temp_a0;
    u16 var_a1;
    s8 temp_v0;
    s8 temp_v1;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    temp_a0 = *(u16 *)(arg2 + (M2C_FIELD(arg1, s8 *, 1) * 2));
    var_a1 = M2C_FIELD(arg0, s16 *, 0x500) & LEVER_DIR_MASK;
    if ((M2C_FIELD(arg1, s8 *, 4) != 0) && ((M2C_FIELD(arg0, s8 *, 4) != 1) || (temp_v1 = M2C_FIELD(arg0, s8 *, 6), (temp_v1 == 7)) || (temp_v1 == 8))) {
        var_a1 = M2C_FIELD(arg0, s16 *, 0x4F4) & LEVER_DIR_MASK;
    }
    if ((temp_a0 & 0xF) != (var_a1 & 0xF)) {
        check_until(arg1);
        return;
    }
    if (!(temp_a0 & CMD_STEP_LAST)) {
        cmd_check_next(arg1);
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    cmd_check_next(arg1);
    cmd_st_ck_shot(arg0, arg1, arg2);
}

void cmd_st_ck_shot(void *arg0, void *arg1) {
    s32 temp_v1;
    s8 temp_v0;
    u16 var_v0;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    if (M2C_FIELD(arg0, s16 *, 0x15A) == 0) {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x4FE);
    } else {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x4F8);
    }
    temp_v1 = var_v0 & 0xFFFF;
    if ((temp_v1 & 0x8000) && (M2C_FIELD(arg0, u16 *, 0x4F4) & 0x10)) {
        check_ok(arg1, temp_v1);
        return;
    }
    check_until(arg1);
}

extern void *dash_check_tbl__1012[];
static s32 dash_check(void *arg0, void *arg1, void *arg2) {
    u8 *p = (u8 *)arg1;
    u8 temp_a3;

    temp_a3 = p[5];
    if ((temp_a3 != 0) && (*(s8 *)((u8 *)arg0 + 6) != 0xD)) {
        temp_a3 -= 1;
        p[5] = temp_a3;
        if (temp_a3 != 0) {
            return 1;
        }
    }
    return ((s32 (*)(void *, void *, void *))dash_check_tbl__1012[*(s8 *)arg1])(arg0, arg1, (void *)(u16)(u32)arg2);
}

static void dash_check_next();
void dash_ck_init();
void dash_ck_init(void *arg0, M2C_UNK arg1) {
    if (!(M2C_FIELD(arg0, u16 *, 0x500) & LEVER_DIR_MASK)) {
        dash_check_next(arg1);
        return;
    }
    check_reset(arg1);
}

void dash_ck_move();
void dash_ck_move(void *arg0, M2C_UNK arg1, s32 arg2) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u16 *, 0x500) & LEVER_DIR_MASK;
    if (temp_v1 != 0) {
        if (temp_v1 == (arg2 & 0xFFFF)) {
            dash_check_next(arg1);
        } else {
            check_reset(arg1);
        }
        return;
    }
    check_until(arg1);
}

void dash_ck_move2();
void dash_ck_move2(void *arg0, void *arg1) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x500) & LEVER_DIR_MASK)) {
        dash_check_next(arg1);
        return;
    }
    check_until(arg1);
}

void dash_ck_exit();
void dash_ck_exit(void *arg0, void *arg1, s32 arg2) {
    s32 temp_v1;
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    temp_v1 = M2C_FIELD(arg0, u16 *, 0x500) & LEVER_DIR_MASK;
    if (temp_v1 != 0) {
        if (temp_v1 == (arg2 & 0xFFFF)) {
            check_ok(arg1, arg2);
        } else {
            check_reset(arg1);
        }
        return;
    }
    check_until(arg1);
}

static s32 rapid_check(void *arg0, void *arg1, void *arg2) {
    struct { s8 mode; s8 pad[4]; u8 count; } *cmd = arg1;
    u8 temp_a0;
    u8 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0x254) != 0) {
        pl_com_clr(arg1);
    }
    temp_a0 = cmd->count;
    if ((temp_a0 != 0) && (M2C_FIELD(arg0, s8 *, 6) != 0xD)) {
        temp_v0 = temp_a0 - 1;
        cmd->count = temp_v0;
        if (temp_v0 & 0xFF) {
            return 1;
        }
    }
    return rapid_check_tbl__1081[cmd->mode](arg0, arg1, arg2);
}

s32 rapid_ck_move(PLW *wk, s8 *arg1, u16 *arg2);
void rapid_ck_init(void *arg0, signed char *arg1, u16 *arg2);
void rapid_ck_init(void *arg0, signed char *arg1, u16 *arg2) {
    arg1[0]++;
    arg1[1] = 1;
    arg1[2] = 0;
    arg1[3] = 1;
    arg1[4] = 0;
    rapid_ck_move(arg0, arg1, arg2);
}

static s32 rapid_ck_sub(void *arg0);
typedef struct {
    u16 sw;
    u16 mask;
    u16 reset;
    u16 max;
    s8 *timer;
    s8 *count;
} RapidSub;
typedef struct {
    RapidSub p;
    RapidSub k;
} RapidW;
extern RapidW rapid_w[];
s32 rapid_ck_move(PLW *wk, s8 *arg1, u16 *arg2) {
    s32 chg = wk->lever_chg;

    rapid_w[wk->slot].p.sw = wk->lever_trg;
    rapid_w[wk->slot].p.mask = arg2[0];
    rapid_w[wk->slot].p.reset = arg2[3];
    rapid_w[wk->slot].p.max = arg2[4];
    rapid_w[wk->slot].p.timer = arg1 + 3;
    rapid_w[wk->slot].p.count = arg1 + 4;
    if (arg2[0] & BTN_HH) {
        if (rapid_ck_sub(&rapid_w[wk->slot].p) == 1) {
            return check_ok(arg1, chg);
        }
    }
    rapid_w[wk->slot].k.sw = wk->lever_trg;
    rapid_w[wk->slot].k.mask = arg2[0];
    rapid_w[wk->slot].k.reset = arg2[1];
    rapid_w[wk->slot].k.max = arg2[2];
    rapid_w[wk->slot].k.timer = arg1 + 1;
    rapid_w[wk->slot].k.count = arg1 + 2;
    if (arg2[0] & BTN_LL) {
        if (rapid_ck_sub(&rapid_w[wk->slot].k) == 1) {
            return check_ok(arg1, chg);
        }
    }
    return 0;
}

static s32 rapid_ck_sub(void *arg0) {
    struct {
        u16 sw;
        u16 mask;
        u8 reset;
        u8 pad;
        u16 max;
        s8 *timer;
        s8 *count;
    } *r = arg0;

    if (r->sw & r->mask) {
        *r->timer = r->reset;
        *r->count += 1;
        if (*r->count > r->max) {
            *r->count = r->max;
            return 1;
        }
        return 0;
    }
    *r->timer -= 1;
    if (*r->timer == 0) {
        *r->timer = r->reset;
        *r->count = 0;
        return 0;
    }
    return 0;
}

static s32 button0_check(PLW *arg0, u8 *arg1, s32 arg2) {
    u8 temp_a3;
    u8 temp_v0;

    temp_a3 = arg1[5];
    if ((temp_a3 != 0) && (arg0->routine_2 != 0xD)) {
        temp_v0 = temp_a3 - 1;
        arg1[5] = temp_v0;
        if (temp_v0 != 0) {
            return 1;
        }
    }
    return button0_check_tbl__1125[(s8)arg1[0]](arg0, arg1, arg2);
}

static void btn_ck_ok_ck(void *arg0, u16 arg1);
void button0_ck_init(void *arg0, void *arg1, u16 *arg2);
void button0_ck_init(void *arg0, void *arg1, u16 *arg2) {
    u16 temp_a2;

    M2C_FIELD(arg1, s8 *, 1) = 0;
    temp_a2 = *arg2;
    if (!(M2C_FIELD(arg0, u16 *, 0x504) & BTN_DIR_BTN_MASK & temp_a2)) {
        check_reset(arg1);
        return;
    }
    if (temp_a2 & CMD_STEP_ANY) {
        M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
        btn_ck_ok_ck(arg1, temp_a2);
        return;
    }
    if ((M2C_FIELD(arg0, u16 *, 0x500) & BTN_DIR_BTN_MASK) != (temp_a2 & BTN_DIR_BTN_MASK)) {
        check_reset(arg1);
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    btn_ck_ok_ck(arg1, temp_a2);
}

static void btn_check_next();
static s32 btn_check_ok();

static void btn_ck_ok_ck(void *arg0, u16 arg1) {
    if (arg1 & 0xFFFF & CMD_STEP_LAST) {
        btn_check_ok();
        return;
    }
    btn_check_next();
}

void button0_ck_move(void *arg0, void *arg1, s32 arg2);
void button0_ck_move(void *arg0, void *arg1, s32 arg2) {
    u16 temp_a3;
    s32 temp_v1;
    s8 temp_v0;
    u16 temp_a2;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    temp_a2 = *(u16 *)(arg2 + (M2C_FIELD(arg1, s8 *, 1) * 2));
    temp_v1 = M2C_FIELD(arg0, u16 *, 0x50A) & BTN_DIR_BTN_MASK;
    temp_a3 = temp_a2;
    if (temp_v1 == 0) {
        check_until(arg1);
        return;
    }
    if (temp_a3 & CMD_STEP_ANY) {
        if (!(temp_v1 & temp_a3)) {
            check_until(arg1);
        } else {
            btn_ck_ok_ck(arg1, temp_a2);
        }
        return;
    }
    if (!(temp_v1 & temp_a3)) {
        check_reset(arg1);
        return;
    }
    if ((M2C_FIELD(arg0, u16 *, 0x500) & BTN_DIR_BTN_MASK) != (temp_a3 & BTN_DIR_BTN_MASK)) {
        check_reset(arg1);
        return;
    }
    btn_ck_ok_ck(arg1, temp_a2);
}

static s32 button1_check(void *arg0, void *arg1, void *arg2) {
    struct { s8 mode; s8 pad[4]; u8 count; } *cmd = arg1;
    u8 temp_a0;
    u8 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0x254) != 0) {
        pl_com_clr(arg1);
    }
    temp_a0 = cmd->count;
    if ((temp_a0 != 0) && (M2C_FIELD(arg0, s8 *, 6) != 0xD)) {
        temp_v0 = temp_a0 - 1;
        cmd->count = temp_v0;
        if (temp_v0 & 0xFF) {
            return 1;
        }
    }
    return ((s32 (*)(void *, void *, void *))button1_check_tbl__1193[cmd->mode])(arg0, arg1, arg2);
}

void button1_ck_init();
void button1_ck_init(void *arg0, void *arg1, s32 arg2) {
    u16 temp_v1;

    M2C_FIELD(arg1, s8 *, 1) = 0;
    temp_v1 = *(u16 *)(arg2 + (M2C_FIELD(arg1, s8 *, 1) * 2));
    if (!(M2C_FIELD(arg0, u16 *, 0x504) & BTN_DIR_BTN_MASK & temp_v1)) {
        check_reset(arg1);
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    btn_ck_ok_ck(arg1, temp_v1);
}

void button1_ck_move(void *arg0, void *arg1, s32 arg2);
void button1_ck_move(void *arg0, void *arg1, s32 arg2) {
    s8 temp_v0;
    u16 temp_a2;

    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        check_reset(arg1);
        return;
    }
    temp_a2 = *(u16 *)(arg2 + (M2C_FIELD(arg1, s8 *, 1) * 2));
    if ((M2C_FIELD(arg0, u16 *, 0x504) & BTN_DIR_BTN_MASK) == (temp_a2 & BTN_DIR_BTN_MASK)) {
        btn_ck_ok_ck(arg1, temp_a2);
        return;
    }
    check_until(arg1);
}

static s32 shotchg_check(void *arg0, void *arg1, void *arg2) {
    u8 *p = (u8 *)arg1;
    u8 temp_a3;

    temp_a3 = p[5];
    if ((temp_a3 != 0) && (*(s8 *)((u8 *)arg0 + 6) != 0xD)) {
        temp_a3 -= 1;
        p[5] = temp_a3;
        if (temp_a3 != 0) {
            return 1;
        }
    }
    return ((s32 (*)(void *, void *, void *))schg_check_tbl__1227[*(s8 *)arg1])(arg0, arg1, arg2);
}

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s8 pad4[2];
    s16 unk6;
} CmdWork;

s32 schg_ck_init(void *arg0, CmdWork *arg1, u16 *arg2);
s32 schg_ck_init(void *arg0, CmdWork *arg1, u16 *arg2) {
    u16 temp_v1;

    temp_v1 = *arg2;
    if (temp_v1 != (temp_v1 & (M2C_FIELD(arg0, u16 *, 0x500) & BTN_ALL))) {
        check_reset(arg1);
        return 0;
    }

    arg1->unk0 += 1;
    arg1->unk3 = 0x3C;
    if (M2C_FIELD(arg0, s16 *, 0x15A) != 0) {
        arg1->unk3 = arg1->unk3 / 2;
    }
    arg1->unk6 = 0;
    check_until(arg1);
    return 0;
}

s32 schg_ck_move(void *arg0, void *arg1, u16 *arg2);
s32 schg_ck_move(void *arg0, void *arg1, u16 *arg2) {
    s8 temp_v0;
    u16 temp_v1;

    temp_v1 = *arg2;
    if (temp_v1 != (temp_v1 & (M2C_FIELD(arg0, u16 *, 0x500) & BTN_ALL))) {
        check_reset(arg1);
        return 0;
    }

    M2C_FIELD(arg1, s16 *, 6) = (s16) (M2C_FIELD(arg1, s16 *, 6) + 1);
    temp_v0 = M2C_FIELD(arg1, s8 *, 3) - 1;
    M2C_FIELD(arg1, s8 *, 3) = temp_v0;
    if ((s8) temp_v0 == 0) {
        M2C_FIELD(arg1, s8 *, 0) = (s8) (M2C_FIELD(arg1, s8 *, 0) + 1);
    }
    check_until(arg1);
    return 0;
}


static s32 schg_check_ok(void *arg0, CmdWork *p);
s32 schg_ck_exit(void *arg0, CmdWork *arg1, u16 *arg2);
s32 schg_ck_exit(void *arg0, CmdWork *arg1, u16 *arg2) {
    u16 temp_v1;
    s32 val;

    temp_v1 = *arg2;
    if (temp_v1 != (temp_v1 & (M2C_FIELD(arg0, u16 *, 0x500) & BTN_ALL))) {
        return schg_check_ok(arg0, arg1);
    }
    val = arg1->unk6;
    if (val != 0x8000) {
        arg1->unk6 = val + 1;
    }
    check_until(arg1);
    return 0;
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
static void dash_check_next();
static void dash_check_next(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = (s8) (M2C_FIELD(arg0, s8 *, 0) + 1);
    M2C_FIELD(arg0, s8 *, 3) = 0xA;
    check_until();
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
static void cmd_check_next(void *arg0) {
    M2C_FIELD(arg0, s8 *, 1) = (s8) (M2C_FIELD(arg0, s8 *, 1) + 1);
    M2C_FIELD(arg0, s8 *, 3) = 0xC;
    check_until();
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
static void rnd_check_next(void *arg0) {
    M2C_FIELD(arg0, s8 *, 3) = 0xC;
    check_until();
}

static void btn_check_next();
static void btn_check_next(void *arg0) {
    M2C_FIELD(arg0, s8 *, 1) = (s8) (M2C_FIELD(arg0, s8 *, 1) + 1);
    M2C_FIELD(arg0, s8 *, 3) = 0xC;
    check_until();
}

static void check_reset(s8 *arg0) {
    *arg0 = 0;
    check_until();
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
static s32 check_until(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = 0;
    return 0;
}


#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
/*
 * This header contains macros emitted by m2c in "valid syntax" mode,
 * which can be enabled by passing `--valid-syntax` on the command line.
 *
 * In this mode, unhandled types and expressions are emitted as macros so
 * that the output is compilable without human intervention.
 */

#ifndef M2C_MACROS_H
#define M2C_MACROS_H

/* Unknown types */
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Unknown field access, like `*(type_ptr) &expr->unk_offset` */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

/* Bitwise (reinterpret) cast */
#define M2C_BITWISE(type, expr) ((type)(expr))

/* Unaligned reads */
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)

/* Unhandled instructions */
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

/* Carry/overflow bits from partially-implemented instructions */
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)

/* Memcpy patterns */
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy

/* Sh2 control register loads/stores */
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)

#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)

#endif

static s32 check_ok(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 5) = 2;
    M2C_FIELD(arg0, s16 *, 6) = arg1;
    return 1;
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
static s32 btn_check_ok();
static s32 btn_check_ok(void *arg0) {
    M2C_FIELD(arg0, s8 *, 5) = 2;
    return 1;
}

static s32 schg_check_ok(void *arg0, CmdWork *p) {
    s16 t;

    p->pad4[1] = 2;
    p->unk0 = 0;
    if (M2C_FIELD(arg0, s16 *, 0x15A) != 0) {
        t = p->unk6;
        if (t < 0x3D) {
            p->unk6 = 0;
            return 1;
        } else if (t < 0x79) {
            p->unk6 = 0;
            return 2;
        } else if (t < 0xF1) {
            p->unk6 = 0;
            return 3;
        } else if (t < 0x1E1) {
            p->unk6 = 0;
            return 4;
        } else if (t < 0x2D1) {
            p->unk6 = 0;
            return 5;
        } else if (t < 0x3C1) {
            p->unk6 = 0;
            return 6;
        } else if (t < 0x4B1) {
            p->unk6 = 0;
            return 7;
        } else if (t < 0x5A1) {
            p->unk6 = 0;
            return 8;
        } else if (t < 0x691) {
            p->unk6 = 0;
            return 9;
        }
        p->unk6 = 0;
        return 0xA;
    }
    t = p->unk6;
    if (t < 0x79) {
            p->unk6 = 0;
            return 1;
        } else if (t < 0xF1) {
            p->unk6 = 0;
            return 2;
        } else if (t < 0x1E1) {
            p->unk6 = 0;
            return 3;
        } else if (t < 0x3C1) {
            p->unk6 = 0;
            return 4;
        } else if (t < 0x5A1) {
            p->unk6 = 0;
            return 5;
        } else if (t < 0x781) {
            p->unk6 = 0;
            return 6;
        } else if (t < 0x961) {
            p->unk6 = 0;
            return 7;
        } else if (t < 0xB41) {
            p->unk6 = 0;
            return 8;
        } else if (t < 0xD21) {
            p->unk6 = 0;
            return 9;
        }
    p->unk6 = 0;
    return 0xA;
}
