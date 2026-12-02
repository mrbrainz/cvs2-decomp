#include "common.h"
#include "plw.h"
#include "m2c.h"
static void taiki_reset(void *arg0);
static void yoke_reset(PLW *wk);
static void em_read(PLW *wk);
static void a0_work_calc(s32 n);
static void sw_end_seek();
static void sw_case_seek();
void em_read61();
extern void (*em_read_tbl__1649[])();
static void em_move();
static void em_move_exit();
static void em_yoke_set();
void em_eye_set();
static void param3_read();
void param2_read();
void param1_read();
void no_read();
void if_reada2();
void em_reset0();
void em_reada3();
void em_reada2();
void em_reada19();
void em_reada18();
void em_read93();
void em_read92();
void em_read6_dm();
void em_read627();
void em_read619();
void em_read618();
void em_move05();
extern u16 a0_cnt;
extern u16 a0_cnt2;
extern s16 a0_rem;
static void a0_work_clear();

extern void (*enemy_read_tbl__38[])();
void enemy_read();
void enemy_read(void *arg0) {
    struct { s8 p[0x494]; u8 v; } *fa_arg0_494;
    struct { s8 p[0x4aa]; s16 v; } *fa_arg0_4AA;
    fa_arg0_4AA = (void *)arg0;
    fa_arg0_494 = (void *)arg0;
    if (Sys->unk_13E == 0) {
        if (fa_arg0_4AA->v >= 0x100) {
            fa_arg0_4AA->v = 0xFF;
        }
        if (fa_arg0_4AA->v < 0) {
            fa_arg0_4AA->v = 0;
        }
        fa_arg0_494->v &= 3;
        enemy_read_tbl__38[fa_arg0_494->v]();
    }
}

void em_taiki(PLW *wk) {
    u8 temp_a0;
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_3D7[0xB9];
    switch (temp_a1) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        wk->unk_3D7[0xB9] = temp_a1 + 1;
        taiki_reset(wk);
        /* fallthrough */
    case 1:                                         /* switch 1 */
        temp_a0 = (u8) wk->unk_3D7[0xBA];
        switch (temp_a0) {                          /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            wk->unk_3D7[0xBA] = temp_a0 + 1;
            wk->em_pc = (s32) wk->em_taiki_ptr;
            em_read(wk);
            /* fallthrough */
        case 1:                                     /* switch 2 */
            em_move(wk);
        }
        break;
    }
}


extern s32 a0;
static u16 a0_read(s16 n);
static void taiki_reset(void *arg0);
static void taiki_reset(void *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    M2C_FIELD(arg0, s8 *, 0x4AD) = 0;
    M2C_FIELD(arg0, s8 *, 0x4B1) = 0;
    temp_v1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xA0), s32 *, 0x20);
    a0 = temp_v1 + *(s32 *)(temp_v1 + (M2C_FIELD(arg0, u8 *, 0x495) * 4));
    a0_work_clear();
    M2C_FIELD(arg0, s16 *, 0x496) = a0_read(2);
    a0_work_calc(2);
    temp_v0 = a0_adrs_ret();
    M2C_FIELD(arg0, s32 *, 0x4B4) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x4C8) = temp_v0;
    M2C_FIELD(arg0, s8 *, 0x4A5) = 0;
    M2C_FIELD(arg0, s8 *, 0x4B2) = 0;
}

void em_atack(PLW *wk) {
    u8 temp_a0;
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_3D7[0xB9];
    switch (temp_a1) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        wk->unk_3D7[0xB9] = temp_a1 + 1;
        atck_reset(wk);
        /* fallthrough */
    case 1:                                         /* switch 1 */
        temp_a0 = (u8) wk->unk_3D7[0xBA];
        switch (temp_a0) {                          /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            wk->unk_3D7[0xBA] = temp_a0 + 1;
            wk->em_pc = (s32) wk->em_atack_ptr;
            em_read(wk);
            /* fallthrough */
        case 1:                                     /* switch 2 */
            em_move(wk);
        }
        break;
    }
}


s32 atck_reset(arg0)
    void *arg0;
{
    u8 *base = (u8 *)arg0;
    u8 *cd;
    u8 *idx;
    u8 *tab;
    u8 *s1;
    s32 *a0p;
    s32 *entries;
    s32 random;
    s32 r;

    *(u8 *)(base + 0x4B1) = 0;
    cd = *(u8 **)(base + 0xA0);
    tab = *(u8 **)(cd + 0x24);
    idx = tab;
    if (*(s8 *)(base + 1) == 0x16) {
        idx = *(u8 **)(cd + 0x38);
    }
    s1 = tab + *(s32 *)(idx + (*(u8 *)(base + 0x495) << 2));
    random = Rnd() & 0x1F;
    entries = (s32 *)(s1 + 0x60);
    *(u8 *)(base + 0x4AD) = *(u8 *)(s1 + *(u8 *)(base + 0x4A3) + random);
    a0p = &entries[*(u8 *)(base + 0x4AD)];
    a0 = (s32)(*(u8 **)(*(u8 **)(base + 0xA0) + 0x24) + *a0p);
    a0_work_clear();
    *(s16 *)(base + 0x496) = a0_read(2);
    a0_work_calc(2);
    r = a0_adrs_ret();
    *(s32 *)(base + 0x4B8) = r;
    *(u8 *)(base + 0x4A5) = 0;
    *(u8 *)(base + 0x4B2) = 0;
    return r;
}


extern s8 em_dmm;

void em_yoke(PLW *wk) {
    u8 temp_a0;
    u8 temp_a0_2;

    if ((wk->routine_0 == 1) && (wk->routine_1 == 0) && (wk->routine_2 == 7)) {
        if ((u16) wk->sp_id == 0) {
            em_dmm = 1;
        }
    } else {
        em_dmm = 0;
    }
    temp_a0 = (u8) wk->unk_3D7[0xB9];
    switch (temp_a0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        wk->unk_3D7[0xB9] = temp_a0 + 1;
        yoke_reset(wk);
        /* fallthrough */
    case 1:                                         /* switch 1 */
        temp_a0_2 = (u8) wk->unk_3D7[0xBA];
        switch (temp_a0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            wk->unk_3D7[0xBA] = temp_a0_2 + 1;
            wk->em_pc = (s32) wk->em_yoke_ptr;
            em_read(wk);
            /* fallthrough */
        case 1:                                     /* switch 2 */
            em_move(wk);
        }
        break;
    }
}


static u16 a0_read(s16 n);
static u16 a0_read(s16 n);
static u16 a0_read(s16 n);
static u16 a0_read(s16 n);
static s32 a0_adrs_ret();
static void yoke_reset(PLW *wk);
static void yoke_reset(PLW *wk) {
    u8 *base = (u8 *)wk;
    u8 *cd = *(u8 **)(base + 0x3B0);
    u8 *tab;
    u8 *s1;
    s32 *a0p;
    s32 *entries;
    u8 *ptr;
    s32 random;

    *(u8 *)(base + 0x4B1) = 0;
    ptr = *(u8 **)(cd + 0x3A4);
    tab = *(u8 **)(*(u8 **)(base + 0xA0) + 0x28);
    s1 = tab + *(s32 *)(tab + (((s8)ptr[3]) << 2));
    random = Rnd() & 0x1F;
    entries = (s32 *)(s1 + 0x60);
    *(s8 *)(base + 0x4AD) = *(s8 *)(s1 + *(u8 *)(base + 0x4A3) + random);
    a0p = &entries[*(u8 *)(base + 0x4AD)];
    a0 = (s32)(*(u8 **)(*(u8 **)(base + 0xA0) + 0x28) + *a0p);
    a0_work_clear(a0p);
    *(s16 *)(base + 0x496) = a0_read(2);
    a0_work_calc(2);
    *(s32 *)(base + 0x4BC) = a0_adrs_ret();
    *(u8 *)(base + 0x4A5) = 0;
    *(u8 *)(base + 0x4B2) = 0;
}

static void em_read(PLW *wk);
static void eye_reset(PLW *wk);
void em_eye(PLW *wk);
void em_eye(PLW *wk) {
    u8 temp_a0;
    u8 temp_a0_2;

    if ((wk->routine_0 == 1) && (wk->routine_1 == 0) && (wk->routine_2 == 7)) {
        if ((u16) wk->sp_id == 0) {
            em_dmm = 1;
        }
    } else {
        em_dmm = 0;
    }
    temp_a0 = (u8) wk->unk_3D7[0xB9];
    switch (temp_a0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        wk->unk_3D7[0xB9] = temp_a0 + 1;
        eye_reset(wk);
        /* fallthrough */
    case 1:                                         /* switch 1 */
        temp_a0_2 = (u8) wk->unk_3D7[0xBA];
        switch (temp_a0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            wk->unk_3D7[0xBA] = temp_a0_2 + 1;
            wk->em_pc = (s32) wk->em_eye_ptr;
            em_read(wk);
            /* fallthrough */
        case 1:                                     /* switch 2 */
            em_move(wk);
        }
        break;
    }
}

extern s32 a0;

static void eye_reset(PLW *wk) {
    s32 *temp_a0;
    u8 *temp_a1;

    wk->em_yoke_disable = 0;
    temp_a1 = wk->cd->unk_20[3];
    wk->em_script_id = wk->em_eye_kind;
    temp_a0 = (s32 *) (temp_a1 + ((u8) wk->em_script_id * 4));
    a0 = (s32)&wk->cd->unk_20[3][*temp_a0];
    a0_work_clear();
    M2C_FIELD(wk, s16 *, 0x496) = a0_read(2);
    a0_work_calc(2);
    wk->em_eye_ptr = a0_adrs_ret();
    wk->em_if_depth = 0;
    wk->em_sw_depth = 0;
}


static s32 eye_routine_ck(void *arg0);
extern void (*next_read_tbl__303[])();
extern void (*em_read_tbl__334[])();
extern void (*em_read0_tbl__342[])();
extern void (*em_read1_tbl__493[])();
extern void (*em_read2_tbl__601[])();
extern void (*em_read3_tbl__636[])();
extern void (*em_read5_tbl__680[2])();
extern void (*em_read6_tbl__706[])();
extern void (*em_read60_tbl[])();
extern void (*em_if_read_tbl__1039[])();
extern void (*em_if_read0_tbl__1047[])();
extern void (*em_if_read1_tbl__1055[])();
extern void (*em_if_read6_tbl__1071[])();
extern void (*es_read60_tbl[])();
extern void (*em_if_read9_tbl__1102[])();
extern void (*em_if_reada_tbl__1110[])();
extern void (*em_read7_tbl__1135[2])();
extern void (*em_read9_tbl__1161[])();
extern void (*em_reada_tbl__1189[])();
extern void (*em_reada1_tbl__1201[])();
extern void (*sw_read_tbl__1483[])();
extern void (*sw_read0_tbl__1495[])();
extern void (*sw_read1_tbl__1503[])();
extern void (*sw_read9_tbl__1536[])();
extern void (*es_read_tbl__1571[])();
extern void (*es_read0_tbl__1583[])();
extern void (*es_read1_tbl__1591[])();
extern void (*es_read9_tbl__1624[])(PLW *);
extern void (*em_read_tbl__1654[])();
extern void (*em_move1_tbl__1790[])();
extern void (*em_move3_tbl__1975[])();
extern void (*em_read_tbl__2169[])();
extern s32 (*em_sp_ck_jmp[])();
static s32 eye_mekuri_ck(void *arg0);
s32 em_eye_ck(PLW *arg0);
s32 em_eye_ck(PLW *arg0) {
    s32 temp_a1;
    void *temp_s0;

    temp_a1 = (u8) arg0->unk_49C[0xB];
    temp_s0 = M2C_FIELD(arg0, void **, 0x3B0);
    if (temp_a1 == 0) {
        return 0;
    }
    if ((u8) arg0->em_mode == 3) {
        return 0;
    }
    if (((u8)temp_a1 & 1) && (eye_dist_ck(arg0) != 0)) {
        arg0->em_eye_kind = 0;
        return 1;
    }
    if (((u8) arg0->unk_49C[0xB] & 2) && ((u8) arg0->reversal_timer == 1)) {
        (*(&arg0->reversal_flag + (0))) = 1;
        if ((arg0->target_dist < 0x40) && (M2C_FIELD(M2C_FIELD(temp_s0, void **, 0xB8), u8 *, 8) != 0)) {
            M2C_FIELD(arg0, s8 *, 0x183) = 0;
            M2C_FIELD(arg0, s8 *, 0x184) = 0;
            M2C_FIELD(arg0, s8 *, 0x140) = 0;
            M2C_FIELD(arg0, s8 *, 0x190) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            arg0->em_eye_kind = 1;
            return 1;
        }
    }
    if (((u8) arg0->unk_49C[0xB] & 4) && (arg0->target_dist < 0x60) && (eye_mekuri_ck(arg0) != 0)) {
        arg0->em_eye_kind = 2;
        return 1;
    }
    if ((u8) arg0->unk_49C[0xB] & 8) {
        if ((eye_routine_ck(arg0) != 0) && (M2C_FIELD(temp_s0, s8 *, 4) == 1) && (M2C_FIELD(temp_s0, s8 *, 5) == 1) && (M2C_FIELD(temp_s0, u8 *, 0x186) == 6)) {
            arg0->em_eye_kind = 3;
            return 1;
        }
    }
    return 0;
}



static s32 eye_dist_ck(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x3B0);
    if (eye_routine_ck(arg0) == 0) {
        return 0;
    }
    if (M2C_FIELD(arg0, s16 *, 0x202) >= 0x30) {
        return 0;
    }
    if (M2C_FIELD(temp_s0, u8 *, 0x1AF) == 0) {
        return 0;
    }
    if ((M2C_FIELD(temp_s0, s8 *, 4) == 1) && (M2C_FIELD(temp_s0, s8 *, 5) == 0) && (M2C_FIELD(M2C_FIELD(temp_s0, void **, 0xB8), u8 *, 8) != 0)) {
        return 1;
    }
    return 0;
}

static s32 eye_routine_ck(void *arg0) {
    s8 v;

    if (M2C_FIELD(arg0, s8 *, 4) == 1) {
        if (M2C_FIELD(arg0, s8 *, 5) != 0) {
            goto block_3;
        }
    } else {
block_3:
        return 0;
    }
    v = M2C_FIELD(arg0, s8 *, 6);
    if (v == 3) return 0;
    if (v == 9) return 0;
    if (v == 16) return 0;
    if (v == 10) return 0;
    if (v == 14) return 0;
    if (v == 11) return 0;
    if (v == 5) return 0;
    if (v == 7) return 0;
    if (v == 12) return 0;
    if (v == 8) return 0;
    if (v == 19) return 0;
    if (v == 13) return 0;
    if (v == 15) return 0;
    if (v == 17) return 0;
    return !(v == 0x12);
}

static s32 eye_mekuri_ck(void *arg0) {
    s8 *p;
    u8 *q;

    p = *(s8 **)((u8 *)arg0 + 0x3B0);
    if (eye_routine_ck(arg0) == 0) {
        return 0;
    }
    if (p[4] != 1 || p[5] != 1 || p[6] != 1 || p[7] != 1) {
        return 0;
    }
    q = (u8 *)p;
    if (q[0x186] != 2) {
        return 0;
    }
    return q[0x1D2] != 0;
}

void em_eye_set(PLW *wk) {
    wk->em_mode = 3;
    wk->em_mode_step = 0;
    wk->em_read_step = 0;
    wk->em_act_group = 0;
    wk->em_act_sub = 0;
    enemy_read(wk);
}

static u16 a0_read(s16 n) {
    u16 v;
    switch (n) {
    case 1:
        v = *(u16 *)(a0 + a0_cnt2 * 2);
        if ((u16) a0_rem == 0) {
            v = (u16)v >> 8;
        }
        v &= 0xFF;
        break;
    case 2:
        v = *(u16 *)(a0 + a0_cnt2 * 2);
        break;
    }
    return v;
}


#include "common.h"
#include "plw.h"
void em_reada1(PLW *wk);
static void em_read_sub(PLW *wk);
extern s32 a0;
extern u16 a0_cnt2;

static s32 a0_adrs_ret(void) {
    return a0 + (a0_cnt2 * 2);
}

static void a0_work_calc(s32 n) {
    a0_cnt += n;
    a0_cnt2 = a0_cnt / 2;
    a0_rem = a0_cnt % 2;
}

static void a0_work_clear() {
    a0_rem = 0;
    a0_cnt2 = 0;
    a0_cnt = 0;
}

static void next_read_sub();
extern s32 a0;

static void em_read(PLW *wk) {
    struct { s8 p[0x498]; s16 v; } *fa_wk_498;
    struct { s8 p[0x4b4]; s32 v; } *fa_wk_4B4;
    struct { s8 p[0x4b8]; s32 v; } *fa_wk_4B8;
    struct { s8 p[0x4bc]; s32 v; } *fa_wk_4BC;
    struct { s8 p[0x4c0]; s32 v; } *fa_wk_4C0;
    struct { s8 p[0x4c4]; s32 v; } *fa_wk_4C4;
    u8 temp_a0;

    fa_wk_4C4 = (void *)wk;
    fa_wk_4C0 = (void *)wk;
    fa_wk_4BC = (void *)wk;
    fa_wk_4B8 = (void *)wk;
    fa_wk_4B4 = (void *)wk;
    fa_wk_498 = (void *)wk;
    a0 = fa_wk_4C4->v;
    a0_work_clear();
    fa_wk_498->v = a0_read(2);
    a0_work_calc(2);
    if ((0xFF00 & (u16) fa_wk_498->v) == 0xFF00) {
        next_read_sub(wk);
    }
    em_read_sub(wk);
    a0 = a0_adrs_ret();
    a0_work_clear();
    fa_wk_4C4->v = (s32) a0;
    temp_a0 = (u8) wk->em_mode;
    switch (temp_a0) {                              /* irregular */
    case 0:
        fa_wk_4B4->v = (s32) a0;
        break;
    case 1:
        fa_wk_4B8->v = (s32) a0;
        break;
    case 2:
        fa_wk_4BC->v = (s32) a0;
        break;
    case 3:
        fa_wk_4C0->v = (s32) a0;
        break;
    }
}

static void next_read_sub();
static void next_read();
static void next_read(PLW *wk) {
    struct { s8 p[0x498]; s16 v; } *fa_wk_498;
    struct { s8 p[0x4c4]; s32 v; } *fa_wk_4C4;
    fa_wk_4C4 = (void *)wk;
    fa_wk_498 = (void *)wk;
    fa_wk_498->v = a0_read(2);
    a0_work_calc(2);
    fa_wk_4C4->v = a0_adrs_ret();
    if ((0xFF00 & (u16) fa_wk_498->v) != 0xFF00) {
        em_read_sub(wk);
        return;
    }
    next_read_sub(wk);
    em_read_sub(wk);
}

static void next_read_sub();
static void next_read_sub(PLW *wk) {
    next_read_tbl__303[(u8) wk->unk_495[3]]();
}


extern s32 a0;

void next_read0(PLW *wk) {
    s32 temp_v0;

    if ((u8) wk->em_mode == 0) {
        taiki_reset(wk);
    }
    wk->em_mode = 1;
    atck_reset(wk);
    temp_v0 = wk->em_atack_ptr;
    wk->em_pc = temp_v0;
    a0 = temp_v0;
    a0_work_clear();
    M2C_FIELD(wk, s16 *, 0x498) = a0_read(2);
    a0_work_calc(2);
}

struct wk498 { s8 p[0x496]; u16 f496; u16 f498; s8 q[0xE]; u16 f4A8; s8 r[0xA]; s32 f4B4; s8 s[0xC]; s32 f4C4; };
void next_read1(PLW *wk);
void next_read1(PLW *wk) {
    struct wk498 *w = (struct wk498 *)wk;
    s32 temp_v0;
    s32 temp_v0_2;

    if ((u8) wk->unk_3D7[0xBD] == 0) {
        wk->unk_3D7[0xBD] = 0;
        taiki_reset(wk);
        temp_v0 = w->f4B4;
        w->f4C4 = temp_v0;
        a0 = temp_v0;
        a0_work_clear();
        w->f498 = a0_read(2);
        a0_work_calc(2);
        if ((0xFF00 & w->f498) == 0xFF00) {
            next_read_sub(wk);
        }
    } else {
        wk->unk_3D7[0xBD] = 0;
        w->f496 = w->f4A8;
        temp_v0_2 = w->f4B4;
        w->f4C4 = temp_v0_2;
        a0 = temp_v0_2;
        a0_work_clear();
        w->f498 = a0_read(2);
        a0_work_calc(2);
        if ((0xFF00 & w->f498) == 0xFF00) {
            taiki_reset(wk);
            next_read_sub(wk);
        }
    }
}

extern u8 taiki_ritu_tbl[];
void next_read2(PLW *wk);
void next_read2(PLW *wk) {
    if (kakuritu_sub(wk, (void *)taiki_ritu_tbl) != 0) {
        next_read1(wk);
        return;
    }
    next_read0(wk);
}

static void error_to_taiki(void *arg0, s8 arg1);
static void error_to_taiki(void *arg0, s8 arg1);
static void error_to_taiki(void *arg0, s8 arg1);
extern u8 em_err_w2[4];
static void em_read_sub(PLW *wk) {
    u16 temp_s0;

    temp_s0 = (s32) M2C_FIELD(wk, u16 *, 0x498) >> 8;
    if (temp_s0 >= 0xD) {
        error_to_taiki(wk, 1);
        *(u16 *)(em_err_w2 + (wk->slot * 2)) = temp_s0;
        return;
    }
    em_read_tbl__334[(temp_s0 & 0xFFFF)]();
}

extern u8 em_err_w2[4];
void em_read0(void *arg0);
void em_read0(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 *, 0x498);
    if ((s32) temp_s0 >= 0x13) {
        error_to_taiki((void *)arg0, 2);
        *(s16 *)&em_err_w2[(M2C_FIELD(arg0, s8 *, 0x548) * 2)] = temp_s0;
        return;
    }
    em_read0_tbl__342[(temp_s0 & 0xFFFF)]();
}

static void em_read0_sub();
static void em_read0_sub(PLW *wk) {
    if (wk->routine_0 == 1) {
        if ((wk->routine_1 != 0) || (wk->routine_2 != 0)) {
            goto block_4;
        }
    } else {
block_4:
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
    }
}

void read00(PLW *wk) {
    wk->em_act_group = 0;
    wk->em_act_sub = 0;
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    em_read0_sub(wk);
}

void read01();
void read01(PLW *wk) {
    if (wk->crouch != 0) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 1;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 1;
    wk->step = 0;
}

void read02();
void read02(PLW *wk) {
    if (wk->crouch == 0) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 2;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 1;
    wk->step = 2;
}

void read03(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->opp->air_flag;
    if (temp_a1 != 1) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 3;
    em_read0_sub(wk);
}

void read04(PLW *wk);
void read04(PLW *wk) {
    PLW *opp = wk->opp;
    f32 h;

    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    if (opp->air_flag != 1) {
        next_read(wk);
        return;
    }
    h = (f32)(u32)(u16)wk->em_arg0;
    h += (f32)opp->ground_y;
    if ((f32)opp->pos_y <= h) {
        if (opp->vel_y < 0) {
            next_read(wk);
            return;
        }
        wk->em_act_group = 0;
        wk->em_act_sub = 4;
        em_read0_sub(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 4;
    em_read0_sub(wk);
}

s32 auto_atck_set();
void read05();
void read05(PLW *wk) {
    if (auto_atck_set() == 0) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 3;
    wk->em_act_sub = 0;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 5;
    wk->step = 0;
    cancel_time_set(wk);
    wk->atck_flag = 1;
    wk->unk_4AE = 0;
    wk->dir = (s8) wk->opp_dir;
}


void read06(PLW *wk) {
    wk->em_act_group = 0;
    wk->em_act_sub = 6;
    em_read0_sub(wk);
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    if (auto_atck_set(wk) != 0) {
        wk->em_act_group = 3;
        wk->em_act_sub = 0;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        cancel_time_set(wk);
        wk->atck_flag = 1;
        wk->unk_4AE = 0;
        wk->dir = (s8) wk->opp_dir;
    }
}

static s16 atck_dist_calc(PLW *wk, PLW *em);
void read07(PLW *wk);
void read07(PLW *wk) {
    PLW *o;
    PLW *sh;
    s16 d;

    o = wk->opp;
    sh = o->shell;
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    if ((o->shell_cnt == 0) || (sh == 0) || (sh->routine_0 != 1)) {
        next_read(wk);
        return;
    }
    d = atck_dist_calc(wk, sh);
    if ((u16)wk->em_arg0 < d) {
        wk->em_act_group = 0;
        wk->em_act_sub = 7;
        em_read0_sub(wk);
        return;
    }
    next_read(wk);
}

static void hansya_set();
void read0b();
void read08(PLW *wk) {
    if ((u8) wk->unk_3D7[0xBD] != 0) {
        hansya_set(wk);
        if (wk->em_timer <= 0) {
            next_read(wk);
            return;
        }
        wk->unk_3D7[0xBB] = 0;
        wk->unk_3D7[0xBC] = 8;
        em_read0_sub(wk);
        return;
    }
    read0b(wk);
}

void read09(PLW *wk) {
    if ((wk->shell_cnt == 0) || (wk->shell == 0)) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 9;
    em_read0_sub(wk);
}

void read0a(PLW *wk) {
    if (em_catch_ck() != 0) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 0xA;
    em_read0_sub(wk);
}

void read0b(PLW *wk) {
    hansya_set(wk);
    if (wk->em_timer <= 0) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 0;
    em_read0_sub(wk);
}

void read0c(PLW *wk) {
    wk->em_timer = 1;
    wk->em_act_group = 0;
    wk->em_act_sub = 8;
    em_read0_sub(wk);
}

void read0d(PLW *wk) {
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    wk->em_act_group = 0;
    wk->em_act_sub = 8;
    em_read0_sub(wk);
}

void read0e(PLW *wk) {
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    if ((s32) (u16) wk->em_arg0 >= wk->target_dist) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 0xB;
    em_read0_sub(wk);
}

void read0f(PLW *wk) {
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    if ((s32) (u16) wk->em_arg0 < wk->target_dist) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 0xC;
    em_read0_sub(wk);
}

void read010(PLW *wk) {
    if (em_catch_ck2() != 0) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 0;
    wk->em_act_sub = 0xD;
    em_read0_sub(wk);
}

s32 pl0f_auto_atck();
void read011();
void read011(PLW *wk) {
    if (pl0f_auto_atck() == 0) {
        next_read(wk);
        return;
    }
    wk->em_act_group = 3;
    wk->em_act_sub = 0;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 5;
    wk->step = 0;
    cancel_time_set(wk);
    wk->atck_flag = 1;
    wk->unk_4AE = 0;
    wk->dir = (s8) wk->opp_dir;
}

void read012(PLW *wk) {
    wk->hit_flag = 0;
    wk->unk_3D7[0xBB] = 0;
    wk->unk_3D7[0xBC] = 5;
    em_read0_sub(wk);
}

void em_read1(void *arg0);
void em_read1(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 *, 0x498);
    if ((s32) temp_s0 >= 0xD) {
        error_to_taiki((void *)arg0, 3);
        *(s16 *)&em_err_w2[(M2C_FIELD(arg0, s8 *, 0x548) * 2)] = temp_s0;
        return;
    }
    em_read1_tbl__493[(temp_s0 & 0xFFFF)]();
}

void read10(PLW *wk);
void read10(PLW *wk) {
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    if ((s32) (u16) wk->em_arg0 >= wk->target_dist) {
        next_read(wk);
        return;
    }
    wk->unk_3D7[0xBB] = 1;
    wk->unk_3D7[0xBC] = 0;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    wk->unk_022 = 0;
    wk->unk_49C[5] = 0;
}

void read11(PLW *wk);
void read11(PLW *wk) {
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    if ((s32) (u16) wk->em_arg0 < wk->target_dist) {
        next_read(wk);
        return;
    }
    wk->unk_3D7[0xBB] = 1;
    wk->unk_3D7[0xBC] = 1;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    wk->unk_022 = 1;
    wk->unk_49C[5] = 1;
}

void read12(PLW *wk);
void read12(PLW *wk) {
    s16 d;

    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    d = wk->em_arg0 - wk->target_dist;
    if (d < 0) {
        d = -d;
    }
    d += 3;
    if (d < 6) {
        next_read(wk);
        return;
    }
    wk->unk_3D7[0xBB] = 1;
    wk->unk_3D7[0xBC] = 2;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    if (wk->target_dist > (u16)wk->em_arg0) {
        wk->unk_022 = 0;
        wk->unk_49C[5] = 0;
        return;
    }
    wk->unk_022 = 1;
    wk->unk_49C[5] = 1;
}

void read13(PLW *wk);
void read13(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA = (void *)wk;
    fa_wk_4AA->v = a0_read(2);
    a0_work_calc(2);
    wk->em_act_group = 1;
    wk->em_act_sub = 3;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    wk->unk_022 = 0;
    M2C_FIELD(wk, s8 *, 0x4A1) = 0;
}

void read14(PLW *wk);
void read14(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA = (void *)wk;
    fa_wk_4AA->v = a0_read(2);
    a0_work_calc(2);
    wk->em_act_group = 1;
    wk->em_act_sub = 4;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    wk->unk_022 = 1;
    M2C_FIELD(wk, s8 *, 0x4A1) = 1;
}

void read15(PLW *wk);
void read15(PLW *wk) {
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    if ((s32) (u16) wk->em_arg0 >= wk->target_dist) {
        next_read(wk);
        return;
    }
    wk->unk_3D7[0xBB] = 1;
    wk->unk_3D7[0xBC] = 5;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    wk->unk_022 = 0;
    wk->unk_49C[5] = 0;
}

void read16(PLW *wk);
void read16(PLW *wk) {
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    if ((s32) (u16) wk->em_arg0 < wk->target_dist) {
        next_read(wk);
        return;
    }
    wk->unk_3D7[0xBB] = 1;
    wk->unk_3D7[0xBC] = 6;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    wk->unk_022 = 1;
    wk->unk_49C[5] = 1;
}

void read17(PLW *wk);
void read17(PLW *wk) {
    s16 d;

    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    wk->em_timer = a0_read(2);
    a0_work_calc(2);
    d = wk->em_arg0 - wk->target_dist;
    if (d < 0) {
        d = -d;
    }
    d += 3;
    if (d < 6) {
        next_read(wk);
        return;
    }
    wk->unk_3D7[0xBB] = 1;
    wk->unk_3D7[0xBC] = 7;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 2;
    wk->step = 0;
    if (wk->target_dist > (u16)wk->em_arg0) {
        wk->unk_022 = 0;
        wk->unk_49C[5] = 0;
        return;
    }
    wk->unk_022 = 1;
    wk->unk_49C[5] = 1;
}

M2C_UNK pl_escape_set();
void read18();
void read18(PLW *wk) {
    if (wk->unk_1E4[4] != 0) {
        wk->em_act_group = 1;
        wk->em_act_sub = 8;
        pl_escape_set();
        return;
    }
    next_read(wk);
}

void read19();
void read19(PLW *wk) {
    if (wk->unk_1E4[1] == 1) {
        wk->em_act_group = 1;
        wk->em_act_sub = 8;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 9;
        wk->step = 0;
        wk->crouch = 0;
        ef_smoke_dash_set(wk, (u8) wk->dir);
        wk->unk_022 = 1;
        pl_char_set(wk, 0, 0x20);
        wk->unk_49C[5] = 1;
        return;
    }
    next_read(wk);
}

void read1a(PLW *wk);
void read1a(PLW *wk) {
    if (wk->unk_1E4[1] != 0) {
        wk->unk_3D7[0xBB] = 1;
        wk->unk_3D7[0xBC] = 8;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 9;
        wk->step = 0;
        wk->crouch = 0;
        ef_smoke_dash_set(wk, (u8) wk->dir);
        wk->unk_022 = -1;
        pl_char_set(wk, 0, 0x21);
        *(u8 *)&wk->unk_49C[5] = 255;
        return;
    }
    next_read(wk);
}


void read1b(PLW *wk) {
    if (wk->unk_1E4[1] == -1) {
        wk->em_timer = a0_read(2);
        a0_work_calc(2);
        wk->em_act_group = 1;
        wk->em_act_sub = 9;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0x10;
        wk->step = 0;
        wk->crouch = 0;
        ef_smoke_dash_set(wk, (u8) wk->dir);
        wk->unk_022 = 1;
        wk->unk_49C[5] = 1;
        pl_char_set(wk, 0, 0x25);
        M2C_FIELD(wk, s16 *, 0x206) = 4;
        return;
    }
    a0_work_calc(2);
    next_read(wk);
}

void read1c();
void read1c(PLW *wk) {
    if (wk->unk_1E4[1] == -1) {
        wk->em_arg0 = a0_read(2);
        a0_work_calc(2);
        if ((s32) (u16) wk->em_arg0 >= wk->target_dist) {
            next_read(wk);
            return;
        }
        wk->em_act_group = 1;
        wk->em_act_sub = 0xA;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0x10;
        wk->step = 0;
        ef_smoke_dash_set(wk, (u8) wk->dir);
        wk->unk_022 = 1;
        wk->unk_49C[5] = 1;
        pl_char_set(wk, 0, 0x25);
        wk->lever_act = 4;
        return;
    }
    a0_work_calc(2);
    next_read(wk);
}

void em_read2(void *arg0);
void em_read2(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 *, 0x498);
    if ((s32) temp_s0 >= 4) {
        error_to_taiki((void *)arg0, 4);
        *(s16 *)&em_err_w2[(M2C_FIELD(arg0, s8 *, 0x548) * 2)] = temp_s0;
        return;
    }
    em_read2_tbl__601[(temp_s0 & 0xFFFF)]();
}

static void em_atck_read(PLW *arg0, u32 arg1);
void read20(PLW *wk);
void read20(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa_49C;
    struct { s8 p[0x49e]; u16 v; } *fa_49E;
    s32 temp_a0;

    fa_49C = (void *)wk;
    fa_49E = (void *)wk;
    wk->em_act_group = 2;
    wk->em_act_sub = 0;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 3;
    if (Rnd() & 3) {
        wk->step = 7;
    } else {
        wk->step = 0xA;
    }
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    fa_49C->v = a0_read(2);
    a0_work_calc(2);
    fa_49E->v = a0_read(2);
    a0_work_calc(2);
    em_atck_read(wk, (u16) wk->em_arg0);
    wk->unk_49C[5] = (s32) fa_49C->v >> 8;
    wk->unk_49C[4] = wk->unk_49C[0] & 0x7F;
    temp_a0 = fa_49C->v & 0x7F;
    switch (temp_a0) {
    case 0:
    case 1:
    case 3:
        break;
    case 2:
        wk->em_timer = fa_49E->v;
        break;
    default:
        error_to_taiki(wk, 5);
        break;
    }
}

void read22(PLW *wk);
void read22(PLW *wk) {
    a0_work_calc(2);
    a0_work_calc(2);
    a0_work_calc(2);
    M2C_FIELD(wk, u16 *, 0x49C) &= 0xFF00;
    next_read(wk);
}

void read23(PLW *wk);
void read23(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa_49C = (void *)wk;
    struct { s8 p[0x49e]; u16 v; } *fa_49E = (void *)wk;

    wk->em_act_group = 2;
    wk->em_act_sub = 0;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 3;
    wk->step = 7;
    wk->unk_4AF[1] = 1;
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    fa_49C->v = a0_read(2);
    a0_work_calc(2);
    fa_49E->v = a0_read(2);
    a0_work_calc(2);
    wk->unk_1DA[2] = (u16)wk->em_arg0 >> 8;
    wk->unk_1F8[0] = *(u8 *)&wk->em_arg0;
    wk->unk_49C[5] = fa_49C->v >> 8;
    wk->unk_49C[4] = *(s8 *)&fa_49C->v & 0x7F;
    switch (fa_49C->v & 0xF) {
    case 0:
    case 1:
    case 3:
        break;
    case 2:
        wk->em_timer = fa_49E->v;
        break;
    default:
        error_to_taiki(wk, 6);
        break;
    }
}

void em_read3(void *arg0);
void em_read3(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 *, 0x498);
    if ((s32) temp_s0 >= 4) {
        error_to_taiki((void *)arg0, 7);
        *(s16 *)&em_err_w2[(M2C_FIELD(arg0, s8 *, 0x548) * 2)] = temp_s0;
        return;
    }
    em_read3_tbl__636[(temp_s0 & 0xFFFF)]();
}

void read30();
void read30(void *arg0) {
    struct { s8 p[0x153]; s8 v; } *fa_arg0_153;
    struct { s8 p[0x1af]; s8 v; } *fa_arg0_1AF;
    struct { s8 p[0x492]; s8 v; } *fa_arg0_492;
    struct { s8 p[0x493]; s8 v; } *fa_arg0_493;
    struct { s8 p[0x49a]; s16 v; } *fa_arg0_49A;
    struct { s8 p[0xa4]; u8 v; } *fa_arg0_A4;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    struct { s8 p[0x6]; s8 v; } *fa_arg0_6;
    struct { s8 p[0x7]; s8 v; } *fa_arg0_7;
    fa_arg0_7 = (void *)arg0;
    fa_arg0_6 = (void *)arg0;
    fa_arg0_5 = (void *)arg0;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_A4 = (void *)arg0;
    fa_arg0_49A = (void *)arg0;
    fa_arg0_493 = (void *)arg0;
    fa_arg0_492 = (void *)arg0;
    fa_arg0_1AF = (void *)arg0;
    fa_arg0_153 = (void *)arg0;
    fa_arg0_492->v = 3;
    fa_arg0_493->v = 0;
    fa_arg0_4->v = 1;
    fa_arg0_5->v = 0;
    fa_arg0_6->v = 5;
    fa_arg0_7->v = 0;
    cancel_time_set();
    fa_arg0_1AF->v = 1;
    fa_arg0_A4->v = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
    fa_arg0_153->v = 0;
    fa_arg0_49A->v = a0_read(2);
    a0_work_calc(2);
    em_atck_read(arg0, (u16) fa_arg0_49A->v);
}

void read31();
void read31(void *arg0) {
    struct { s8 p[0x153]; s8 v; } *fa_arg0_153;
    struct { s8 p[0x1af]; s8 v; } *fa_arg0_1AF;
    struct { s8 p[0x492]; s8 v; } *fa_arg0_492;
    struct { s8 p[0x493]; s8 v; } *fa_arg0_493;
    struct { s8 p[0x49a]; s16 v; } *fa_arg0_49A;
    struct { s8 p[0x4ae]; s8 v; } *fa_arg0_4AE;
    struct { s8 p[0xa4]; u8 v; } *fa_arg0_A4;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    struct { s8 p[0x6]; s8 v; } *fa_arg0_6;
    struct { s8 p[0x7]; s8 v; } *fa_arg0_7;
    fa_arg0_7 = (void *)arg0;
    fa_arg0_6 = (void *)arg0;
    fa_arg0_5 = (void *)arg0;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_A4 = (void *)arg0;
    fa_arg0_4AE = (void *)arg0;
    fa_arg0_49A = (void *)arg0;
    fa_arg0_493 = (void *)arg0;
    fa_arg0_492 = (void *)arg0;
    fa_arg0_1AF = (void *)arg0;
    fa_arg0_153 = (void *)arg0;
    fa_arg0_492->v = 3;
    fa_arg0_493->v = 1;
    fa_arg0_4->v = 1;
    fa_arg0_5->v = 0;
    fa_arg0_6->v = 5;
    fa_arg0_7->v = 0;
    cancel_time_set();
    fa_arg0_1AF->v = 1;
    fa_arg0_4AE->v = 1;
    fa_arg0_A4->v = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
    fa_arg0_153->v = 0;
    fa_arg0_49A->v = a0_read(2);
    a0_work_calc(2);
    em_atck_read(arg0, (u16) fa_arg0_49A->v);
}

void sp_gauge_up_set(s32);
void read32();
void read32(void *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 0x1E9) == 3) && (M2C_FIELD(arg0, s16 *, 0x208) == 0)) {
        M2C_FIELD(arg0, s8 *, 0x492) = 3;
        M2C_FIELD(arg0, s8 *, 0x493) = 2;
        sp_gauge_up_set((s32) arg0);
        M2C_FIELD(arg0, s8 *, 0x153) = 0;
        M2C_FIELD(arg0, s16 *, 0x4AA) = a0_read(2);
        a0_work_calc(2);
        return;
    }
    a0_work_calc(2);
    next_read((PLW *)arg0);
}

s32 max_start_ok_ck(PLW *);
void read33();
void read33(PLW *wk) {
    a0_work_calc(2);
    if (wk->groove == 4) {
        if ((wk->max_timer == 0) && (wk->sp_gauge >= 0x48) && (max_start_ok_ck(wk) == 1)) {
            wk->em_act_group = 3;
            wk->em_act_sub = 3;
            max_start_set(wk);
            wk->hit_flag = 0;
            return;
        }
        goto block_6;
    }
block_6:
    next_read(wk);
}

static s32 em_special_ck();
void em_read4(PLW *arg0);
void em_read4(PLW *arg0) {
    s32 uninit_v0;
    arg0->em_arg0 = a0_read(2);
    a0_work_calc(2);
    em_atck_read(arg0, (u16) arg0->em_arg0);
    if (em_special_ck(arg0) == 0) {
        next_read(arg0);
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x1A6) == 1) {
        arg0->reversal_flag = 1;
    }
    arg0->em_act_group = 4;
    arg0->em_act_sub = 0;
    arg0->routine_0 = 1;
    arg0->routine_1 = 0;
    arg0->routine_2 = 7;
    arg0->step = 0;
    arg0->atck_flag = 1;
    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) arg0->opp_dir;
    arg0->hit_flag = 0;
    arg0->crouch = 0;
}

void em_read5(void *arg0);
void em_read5(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s16 *, 0x498) & 0xF;
    if (temp_s0 >= 2) {
        error_to_taiki((void *)arg0, 8);
        *(s16 *)&em_err_w2[(M2C_FIELD(arg0, s8 *, 0x548) * 2)] = temp_s0;
        return;
    }
    em_read5_tbl__680[(temp_s0 & 0xFFFF)]();
}

void em_read50(PLW *arg0);
void em_read50(PLW *arg0) {
    s32 uninit_v0;
    arg0->em_arg0 = a0_read(2);
    a0_work_calc(2);
    em_atck_read(arg0, (u16) arg0->em_arg0);
    if (em_special_ck(arg0) == 0) {
        next_read(arg0);
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x1A6) == 1) {
        arg0->reversal_flag = 1;
    }
    arg0->em_act_group = 5;
    arg0->em_act_sub = 0;
    arg0->routine_0 = 1;
    arg0->routine_1 = 0;
    arg0->routine_2 = 8;
    arg0->step = 0;
    arg0->atck_flag = 1;
    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) arg0->opp_dir;
    arg0->hit_flag = 0;
    arg0->crouch = 0;
}

s32 oricom_ok_ck(void *);
void em_read51();
void em_read51(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x49A) = a0_read(2);
    a0_work_calc(2);
    if (M2C_FIELD(arg0, s8 *, 0x1E9) == 1) {
        if ((M2C_FIELD(arg0, s16 *, 0x1E2) >= 0x48) && (oricom_ok_ck(arg0) == 1)) {
            M2C_FIELD(arg0, s8 *, 0x492) = 5;
            M2C_FIELD(arg0, s8 *, 0x493) = 1;
            M2C_FIELD(arg0, s8 *, 4) = 1;
            M2C_FIELD(arg0, s8 *, 5) = 0;
            M2C_FIELD(arg0, s8 *, 6) = 8;
            M2C_FIELD(arg0, s8 *, 7) = 0;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x1A5) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x153) = 0;
            return;
        }
        goto block_5;
    }
block_5:
    next_read((PLW *)arg0);
}

extern u8 em_err_w2[4];
void em_read6(s32 a0);
void em_read6(s32 a0) {
    s32 temp_a2;

    temp_a2 = M2C_FIELD(a0, s16 *, 0x498) & 0xF;
    if (temp_a2 >= 3) {
        *(s16 *)&em_err_w2[(M2C_FIELD(a0, s8 *, 0x548) * 2)] = temp_a2;
        error_to_taiki((void *)a0, 9);
        return;
    }
    em_read6_tbl__706[(temp_a2 & 0xFFFF)]();
}

void em_read60(PLW *wk);
void em_read60(PLW *wk) {
    u16 temp_a2;

    wk->em_if_depth += 1;
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    temp_a2 = (u8)wk->em_arg0;
    if ((s32)temp_a2 >= 0x2C) {
        ((u16 *)em_err_w2)[wk->slot] = temp_a2;
        error_to_taiki(wk, 0xA);
        return;
    }
    em_read60_tbl[temp_a2](wk);
}

void em_read600(PLW *wk);
void em_read600(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa_wk_49C = (void *)wk;
    fa_wk_49C->v = a0_read(2);
    a0_work_calc(2);
    if (fa_wk_49C->v >= wk->target_dist) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read601(PLW *wk);
void em_read601(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa_wk_49C = (void *)wk;
    fa_wk_49C->v = a0_read(2);
    a0_work_calc(2);
    if (fa_wk_49C->v <= wk->target_dist) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read602();
void em_read602(PLW *wk) {
    if (Rnd() & 1) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

s32 super3_ck(PLW *);
void em_read603(PLW *arg0);
void em_read603(PLW *arg0) {
    s16 temp_v1;

    temp_v1 = (s16)a0_read(2);
    a0_work_calc(2);
    switch (temp_v1) {
    case 0x30:
    case 0x60:
        if (super_ck(arg0) != 0) {
            next_read(arg0);
            return;
        }
        em_read61(arg0);
        return;
    case 0x90:
        if (super3_ck(arg0) != 0) {
            next_read(arg0);
            return;
        }
        em_read61(arg0);
        return;
    default:
        em_read61(arg0);
        return;
    }
}

void em_read604();
void em_read604(PLW *wk) {
    if (wk->opp->air_flag != 0) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read605();
void em_read605(PLW *wk) {
    if (wk->opp->crouch != 0) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read606();
void em_read606(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if ((temp_a1->down_flag != 0) || (temp_a1->air_flag == -1) || ((temp_a1->routine_0 == 1) && (temp_a1->routine_1 == 1) && (temp_a1->routine_2 == 1) && ((u8) temp_a1->unk_186[0] == 4) && (temp_a1->step < 3))) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read607();
void em_read607(PLW *wk) {
    PLW *temp_v0;
    void *temp_v1;

    temp_v0 = wk->opp;
    temp_v1 = temp_v0->shell;
    if (temp_v0->shell_cnt == 0) {
        em_read61(wk);
        return;
    }
    if (temp_v1 == 0) {
        em_read61(wk);
        return;
    }
    if (M2C_FIELD(temp_v1, s8 *, 4) != 1) {
        em_read61(wk);
        return;
    }
    next_read(wk);
}

void em_read608(PLW *wk);
void em_read608(PLW *wk) {
    struct { char p[0x49C]; u16 v; } *a = (void *)wk;
    PLW *o;
    PLW *sh;
    s16 d;
    o = wk->opp;
    sh = o->shell;
    a->v = a0_read(2);
    a0_work_calc(2);
    if (o->shell_cnt == 0) {
        em_read61(wk);
        return;
    }
    if (sh == 0) {
        em_read61(wk);
        return;
    }
    if (sh->routine_0 == 0) {
        em_read61(wk);
        return;
    }
    d = atck_dist_calc(wk, sh);
    if (a->v < d) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read609(PLW *wk);
void em_read609(PLW *wk) {
    struct { char p[0x49C]; u16 v; } *a = (void *)wk;
    PLW *o;
    PLW *sh;
    s16 d;
    o = wk->opp;
    sh = o->shell;
    a->v = a0_read(2);
    a0_work_calc(2);
    if (o->shell_cnt == 0) {
        next_read(wk);
        return;
    }
    if (sh == 0) {
        next_read(wk);
        return;
    }
    if (sh->routine_0 == 0) {
        next_read(wk);
        return;
    }
    d = atck_dist_calc(wk, sh);
    if (d <= a->v) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

s32 em_guard_ck();
void em_read60a();
void em_read60a(PLW *wk) {
    if (em_guard_ck() != 0) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read60b();
void em_read60b(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if (temp_a1->air_flag != 1) {
        em_read61(wk);
        return;
    }
    if (temp_a1->unk_022 != 1) {
        em_read61(wk);
        return;
    }
    next_read(wk);
}

void em_read60c();
void em_read60c(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if (temp_a1->air_flag != 1) {
        em_read61(wk);
        return;
    }
    if (temp_a1->unk_022 != 0) {
        em_read61(wk);
        return;
    }
    next_read(wk);
}

void em_read60d();
void em_read60d(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if (temp_a1->air_flag != 1) {
        em_read61(wk);
        return;
    }
    if (temp_a1->unk_022 != -1) {
        em_read61(wk);
        return;
    }
    next_read(wk);
}

static s32 em_catch_ck();
void em_read60e();
void em_read60e(s32 arg0) {
    if (em_catch_ck() != 0) {
        next_read((PLW *)arg0);
        return;
    }
    em_read61(arg0);
}

void em_read60f(PLW *wk);
void em_read60f(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa_wk_49C = (void *)wk;
    fa_wk_49C->v = a0_read(2);
    a0_work_calc(2);
    if ((fa_wk_49C->v & 0x1F) >= wk->em_level) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read610(PLW *wk);
void em_read610(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa = (void *)wk;
    fa->v = a0_read(2);
    a0_work_calc(2);
    if ((fa->v & 0x1F) <= wk->em_level) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read611();
void em_read611(PLW *wk) {
    if (wk->shell_cnt != 0) {
        em_read61(wk);
        return;
    }
    if (wk->shell != 0) {
        em_read61(wk);
        return;
    }
    next_read(wk);
}

void em_read612(PLW *wk);
void em_read612(PLW *wk) {
    PLW *opp = wk->opp;
    s16 value = (s16)a0_read(2);
    a0_work_calc(2);
    if (opp->vital < value) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read613();
void em_read613(PLW *wk) {
    if (wk->opp->vital < wk->vital) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read614();
void em_read614(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if (temp_a1->air_flag != 1) {
        em_read61(wk);
        return;
    }
    if (temp_a1->vel_y < 0) {
        em_read61(wk);
        return;
    }
    next_read(wk);
}

void em_read615();
void em_read615(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if (temp_a1->air_flag != 1) {
        em_read61(wk);
        return;
    }
    if (temp_a1->vel_y >= 0) {
        em_read61(wk);
        return;
    }
    next_read(wk);
}

void em_read616(PLW *wk);
void em_read616(PLW *wk) {
    s16 value;
    PLW *opp = wk->opp;

    value = a0_read(2);
    a0_work_calc(2);
    value += opp->ground_y;
    if (opp->pos_y <= value) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read617(PLW *wk);
void em_read617(PLW *wk) {
    s16 value;
    PLW *opp = wk->opp;

    value = a0_read(2);
    a0_work_calc(2);
    value += opp->ground_y;
    if (opp->pos_y >= value) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read618(PLW *wk) {
    em_read61(wk);
}

void em_read619(PLW *wk) {
    em_read61(wk);
}

void em_read61a(PLW *wk);
void em_read61a(PLW *wk) {
    u16 v;
    v = a0_read(2);
    a0_work_calc(2);
    if (wk->vital < v) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read61b();
void em_read61b(PLW *wk) {
    if (!(Rnd() & 3)) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read61c(PLW *wk);
void em_read61c(PLW *wk) {
    u8 v;
    v = a0_read(2);
    a0_work_calc(2);
    if (M2C_FIELD(M2C_FIELD(wk, void **, 0x3B0), s8 *, 1) == v) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read61d(PLW *wk);
void em_read61d(PLW *wk) {
    u8 v;
    v = a0_read(2);
    a0_work_calc(2);
    if (wk->char_id == v) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read61e();
void em_read61e(PLW *wk) {
    if (wk->hit_flag != 0) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read626();
void em_read626(PLW *wk) {
    if (wk->oricom_timer != 0) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read627(PLW *wk) {
    em_read61(wk);
}

void em_read628(PLW *wk);
void em_read628(PLW *wk) {
    u8 v;
    v = a0_read(2);
    a0_work_calc(2);
    if (M2C_FIELD(wk, u8 *, 0x1D7) == v) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

void em_read629(PLW *arg0);
void em_read629(PLW *arg0) {
    u8 temp_s0;

    temp_s0 = a0_read(2);
    a0_work_calc(2);
    if (temp_s0 >= (u32) (Rnd() & 0x1F)) {
        next_read(arg0);
        return;
    }
    em_read61(arg0);
}

void em_read62a();
void em_read62a(PLW *wk) {
    if (wk->max_timer != 0) {
        next_read(wk);
        return;
    }
    em_read61(wk);
}

s32 kakuritu_sub(PLW *arg0, void *arg1);
extern u8 atck_ritu_tbl[];
void em_read62b(PLW *arg0);
void em_read62b(PLW *arg0) {
    if (kakuritu_sub(arg0, atck_ritu_tbl) != 0) {
        next_read(arg0);
        return;
    }
    em_read61(arg0);
}

void em_read6_dm(PLW *wk) {
    em_read61(wk);
}

static void if_read_sub(PLW *wk);
extern u8 d6_w;
void em_read61(void *arg0) {
    d6_w = M2C_FIELD(arg0, u8 *, 0x4A5);
    if_read_sub((PLW *)arg0);
    next_read((PLW *)arg0);
}

void em_read62();
void em_read62(PLW *wk) {
    wk->em_if_depth -= 1;
    next_read(wk);
}

static void if_read_sub(PLW *wk) {
    u16 uninit_a2;
    s32 temp_v1;

    uninit_a2 = a0_read(1);
    a0_work_calc(1);
    temp_v1 = uninit_a2 & 0xFFFF;
    if (temp_v1 >= 0xD) {
        ((u16 *)em_err_w2)[wk->slot] = uninit_a2;
        error_to_taiki(wk, 0xB);
        return;
    }
    em_if_read_tbl__1039[temp_v1](wk);
}

void if_read0(PLW *wk);
void if_read0(PLW *wk) {
    u16 uninit_a2;
    s32 temp_v1;

    uninit_a2 = a0_read(1);
    a0_work_calc(1);
    temp_v1 = uninit_a2 & 0xFFFF;
    if (temp_v1 >= 0x13) {
        ((u16 *)em_err_w2)[wk->slot] = uninit_a2;
        error_to_taiki(wk, 0xC);
        return;
    }
    em_if_read0_tbl__1047[temp_v1](wk);
    if_read_sub(wk);
}

void if_read1(PLW *wk);
void if_read1(PLW *wk) {
    u16 r;
    s32 temp_v1;

    r = a0_read(1);
    a0_work_calc(1);
    temp_v1 = r & 0xFFFF;
    if (temp_v1 >= 0xD) {
        ((u16 *)em_err_w2)[wk->slot] = r;
        error_to_taiki(wk, 0xD);
        return;
    }
    em_if_read1_tbl__1055[temp_v1](wk);
    if_read_sub(wk);
}

void if_read2();
void if_read2(PLW *wk) {
    a0_work_calc(1);
    param3_read(wk);
    if_read_sub(wk);
}

void if_read3();
void if_read3(PLW *wk) {
    a0_work_calc(1);
    param1_read(wk);
    if_read_sub(wk);
}

void if_read6(PLW *wk);
void if_read6(PLW *wk) {
    u16 value;
    s32 index;
    value = a0_read(1);
    a0_work_calc(1);
    index = value & 0xFFFF;
    if (index >= 3) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 14);
        return;
    }
    em_if_read6_tbl__1071[index](wk);
}

void if_read60(PLW *wk);
void if_read60(PLW *wk) {
    u16 r;
    s32 temp_v1;

    wk->em_if_depth += 1;
    r = a0_read(2);
    a0_work_calc(2);
    temp_v1 = r & 0xFFFF;
    if (temp_v1 >= 0x2C) {
        ((u16 *)em_err_w2)[wk->slot] = r;
        error_to_taiki(wk, 0xF);
        return;
    }
    es_read60_tbl[temp_v1](wk);
    if_read_sub(wk);
}

extern u8 d6_w;
void if_read61();
void if_read61(PLW *wk) {
    if ((u8) wk->em_if_depth != d6_w) {
        if_read_sub(wk);
    }
}

extern u8 d5_w;
void if_read62();
void if_read62(PLW *wk) {
    wk->em_if_depth -= 1;
    d5_w = d6_w;
    d5_w = (s8) d5_w - (s8) wk->em_if_depth;
    if ((s8) d5_w != 1) {
        if_read_sub(wk);
    }
}

void if_read7(PLW *wk) {
    a0_work_calc(1);
    if_read_sub(wk);
}

void if_read9(PLW *wk);
void if_read9(PLW *wk) {
    u16 value;
    s32 temp_v1;

    value = a0_read(1);
    a0_work_calc(1);
    temp_v1 = value & 0xFFFF;
    if (temp_v1 >= 4) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 0x10);
        return;
    }
    em_if_read9_tbl__1102[temp_v1](wk);
    if_read_sub(wk);
}

void if_reada(PLW *wk);
void if_reada(PLW *wk) {
    u16 value;
    s32 index;
    value = a0_read(1);
    a0_work_calc(1);
    index = value & 0xFFFF;
    if (index >= 5) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 17);
        return;
    }
    em_if_reada_tbl__1110[index](wk);
}

void if_reada0(PLW *wk);
void if_reada0(PLW *wk) {
    u16 temp_a2;
    u16 temp_v1;

    temp_a2 = a0_read(2);
    a0_work_calc(2);
    temp_v1 = temp_a2;
    if (temp_v1 >= 0x2C) {
        ((u16 *)em_err_w2)[wk->slot] = temp_a2;
        error_to_taiki(wk, 0x12);
        return;
    }
    es_read60_tbl[temp_v1](wk);
    if_read_sub(wk);
}

void if_reada2(PLW *wk) {
    if_read_sub(wk);
}

void if_readc(PLW *wk) {
    s32 v;
    v = a0_read(1);
    a0_work_calc(1);
    if (v == 0) {
        param1_read(wk);
    }
    if_read_sub(wk);
}

void em_read7(PLW *wk);
void em_read7(PLW *wk) {
    u16 temp_a2;

    temp_a2 = (u8) wk->unk_3D7[0xC1];
    if ((s32) temp_a2 >= 2) {
        *(s16 *)(em_err_w2 + (wk->slot * 2)) = (s16) temp_a2;
        error_to_taiki(wk, 0x13);
        return;
    }
    em_read7_tbl__1135[(temp_a2 & 0xFFFF)]();
}

M2C_UNK atck_reset();
void em_read70();
void em_read70(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x4A8) = (u16) M2C_FIELD(arg0, u16 *, 0x496);
    M2C_FIELD(arg0, s8 *, 0x494) = 1;
    M2C_FIELD(arg0, s32 *, 0x4B4) = a0_adrs_ret();
    atck_reset();
    next_read((PLW *)arg0);
}

void em_read71(PLW *arg0);
void em_read71(PLW *arg0) {
    if (kakuritu_sub(arg0, atck_ritu_tbl) != 0) {
        em_read70(arg0);
        return;
    }
    next_read(arg0);
}

void em_read8();
void em_read8(PLW *wk) {
    if (em_guard_ck() != 0) {
        wk->em_act_group = 6;
        wk->em_act_sub = 0;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 6;
        wk->step = 4;
        return;
    }
    next_read(wk);
}

void em_read9(PLW *wk);
void em_read9(PLW *wk) {
    u16 temp_a2;

    temp_a2 = (u8) wk->unk_3D7[0xC1];
    if ((s32) temp_a2 >= 4) {
        *(s16 *)(em_err_w2 + (wk->slot * 2)) = (s16) temp_a2;
        error_to_taiki(wk, 0x14);
        return;
    }
    em_read9_tbl__1161[(temp_a2 & 0xFFFF)]();
}

void em_read90(PLW *wk);
void em_read90(PLW *wk) {
    struct { s8 p[0x4A7]; u8 v; } *fa = (void *)wk;
    u16 first, mask;
    first = a0_read(2);
    a0_work_calc(2);
    mask = a0_read(2);
    a0_work_calc(2);
    if (wk->em_level > (first & 0xFFFF)) {
        fa->v |= mask;
    }
    next_read(wk);
}

void em_read91(PLW *wk);
void em_read91(PLW *wk) {
    u32 first, mask;
    first = a0_read(2);
    a0_work_calc(2);
    mask = a0_read(2);
    a0_work_calc(2);
    if (wk->em_level > (u16)first) {
        *(u8 *)((u8 *)wk + 0x4A7) &= (mask ^ 0xFFFF);
    }
    next_read(wk);
}

void em_read92(PLW *wk) {
    wk->em_yoke_disable = 0;
    next_read(wk);
}

void em_read93(PLW *wk) {
    wk->em_yoke_disable = 1;
    next_read(wk);
}

void em_reada(PLW *wk);
void em_reada(PLW *wk) {
    u16 temp_a2;

    temp_a2 = (u8) wk->unk_3D7[0xC1];
    if ((s32) temp_a2 >= 5) {
        *(s16 *)(em_err_w2 + (wk->slot * 2)) = (s16) temp_a2;
        error_to_taiki(wk, 0x15);
        return;
    }
    em_reada_tbl__1189[(temp_a2 & 0xFFFF)]();
}

void em_reada0();
void em_reada0(PLW *wk) {
    wk->em_sw_depth += 1;
    em_reada1(wk);
}

void em_reada1(PLW *wk) {
    u16 value;
    s32 index;
    value = a0_read(2);
    a0_work_calc(2);
    index = value & 0xFFFF;
    if (index >= 31) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 22);
        return;
    }
    em_reada1_tbl__1201[index](wk);
}

void em_reada00(PLW *wk);
void em_reada00(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa_wk_49C = (void *)wk;
    fa_wk_49C->v = a0_read(2);
    a0_work_calc(2);
    if (fa_wk_49C->v >= wk->target_dist) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada01(PLW *wk);
void em_reada01(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa = (void *)wk;
    fa->v = a0_read(2);
    a0_work_calc(2);
    if (fa->v <= wk->target_dist) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada02();
void em_reada02(PLW *wk) {
    if (Rnd() & 1) {
        sw_case_seek(wk);
        return;
    }
    next_read(wk);
}

void em_reada03(PLW *arg0);
void em_reada03(PLW *arg0) {
    s16 temp_v1;

    temp_v1 = (s16)a0_read(2);
    a0_work_calc(2);
    switch (temp_v1) {                              /* irregular */
    case 0x30:
        /* fallthrough */
    case 0x60:
        if (super_ck(arg0) != 0) {
            next_read(arg0);
            return;
        }
        sw_case_seek(arg0);
        return;
    case 0x90:
        if (super3_ck(arg0) != 0) {
            next_read(arg0);
            return;
        }
        sw_case_seek(arg0);
        return;
    default:
        sw_case_seek(arg0);
        return;
    }
}

void em_reada04();
void em_reada04(PLW *wk) {
    if (wk->opp->air_flag != 0) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada05();
void em_reada05(PLW *wk) {
    if (wk->opp->crouch != 0) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada06();
void em_reada06(PLW *wk) {
    if (wk->opp->down_flag != 0) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada07();
void em_reada07(PLW *wk) {
    PLW *temp_v0;
    void *temp_v1;

    temp_v0 = wk->opp;
    temp_v1 = temp_v0->shell;
    if ((temp_v0->shell_cnt == 0) || (temp_v1 == 0) || (M2C_FIELD(temp_v1, s8 *, 4) != 1)) {
        sw_case_seek(wk);
        return;
    }
    next_read(wk);
}

void em_reada08(PLW *wk);
void em_reada08(PLW *wk) {
    struct { char p[0x49C]; u16 v; } *a = (void *)wk;
    PLW *o;
    PLW *sh;
    s16 d;
    o = wk->opp;
    sh = o->shell;
    a->v = a0_read(2);
    a0_work_calc(2);
    if (o->shell_cnt != 0 && sh != 0 && sh->routine_0 != 0) {
        d = atck_dist_calc(wk, sh);
        if (d <= a->v) {
            next_read(wk);
            return;
        }
    }
    sw_case_seek(wk);
}

void em_reada09(PLW *wk);
void em_reada09(PLW *wk) {
    struct { char p[0x49C]; u16 v; } *a = (void *)wk;
    PLW *o;
    PLW *sh;
    s16 d;
    o = wk->opp;
    sh = o->shell;
    a->v = a0_read(2);
    a0_work_calc(2);
    if (o->shell_cnt != 0 && sh != 0 && sh->routine_0 != 0) {
        d = atck_dist_calc(wk, sh);
        if (d >= a->v) {
            sw_case_seek(wk);
            return;
        }
    }
    next_read(wk);
}

void em_reada0a();
void em_reada0a(PLW *wk) {
    if (em_guard_ck() != 0) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada0b();
void em_reada0b(PLW *wk) {
    if ((wk->opp->air_flag == 1) && (wk->unk_022 == 1)) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada0c();
void em_reada0c(PLW *wk) {
    if ((wk->opp->air_flag == 1) && (wk->unk_022 == 0)) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada0d();
void em_reada0d(PLW *wk) {
    if ((wk->opp->air_flag == 1) && (wk->unk_022 == -1)) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada0e();
void em_reada0e(s32 arg0) {
    if (em_catch_ck() != 0) {
        next_read((PLW *)arg0);
        return;
    }
    sw_case_seek(arg0);
}

void em_reada0f(PLW *wk);
void em_reada0f(PLW *wk) {
    struct { char p[0x49C]; u16 v; } *a = (void *)wk;
    u16 value;
    a->v = a0_read(2);
    a0_work_calc(2);
    a->v &= 0x1F;
    value = a->v;
    if (value >= wk->em_level) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada10(PLW *wk);
void em_reada10(PLW *wk) {
    struct { s8 p[0x49c]; u16 v; } *fa = (void *)wk;
    fa->v = a0_read(2);
    a0_work_calc(2);
    fa->v &= 0x1F;
    if (fa->v <= wk->em_level) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada11();
void em_reada11(PLW *wk) {
    if ((wk->shell_cnt == 0) && (wk->shell == 0)) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada12(PLW *wk);
void em_reada12(PLW *wk) {
    PLW *opp = wk->opp;
    s16 value = (s16)a0_read(2);
    a0_work_calc(2);
    if (opp->vital < value) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada13();
void em_reada13(PLW *wk) {
    if (wk->opp->vital < wk->vital) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada14();
void em_reada14(PLW *wk) {
    if ((wk->opp->air_flag != 0) && (wk->vel_y >= 0)) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada15();
void em_reada15(PLW *wk) {
    if ((wk->opp->air_flag != 0) && (wk->vel_y < 0)) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada16(PLW *wk);
void em_reada16(PLW *wk) {
    PLW *opp = wk->opp;
    s16 value;

    value = a0_read(2);
    a0_work_calc(2);
    value += wk->ground_y;
    if (opp->pos_y <= value) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada17(PLW *wk);
void em_reada17(PLW *wk) {
    PLW *opp = wk->opp;
    s16 value;

    value = a0_read(2);
    a0_work_calc(2);
    value += wk->ground_y;
    if (opp->pos_y >= value) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada18(PLW *wk) {
    sw_case_seek(wk);
}

void em_reada19(PLW *wk) {
    sw_case_seek(wk);
}

void em_reada1a(PLW *wk);
void em_reada1a(PLW *wk) {
    s16 v;
    v = a0_read(2);
    a0_work_calc(2);
    if (wk->vital < v) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada1b();
void em_reada1b(PLW *wk) {
    if (Rnd() & 3) {
        sw_case_seek(wk);
        return;
    }
    next_read(wk);
}

void em_reada1c(PLW *wk);
void em_reada1c(PLW *wk) {
    s16 v;
    void *p = M2C_FIELD(wk, void **, 0x3B0);
    v = a0_read(2);
    a0_work_calc(2);
    if (M2C_FIELD(p, s8 *, 1) == v) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada1d(PLW *wk);
void em_reada1d(PLW *wk) {
    s16 value = (s16)a0_read(2);
    a0_work_calc(2);
    if (wk->char_id == value) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada1e();
void em_reada1e(PLW *wk) {
    if (wk->hit_flag != 0) {
        next_read(wk);
        return;
    }
    sw_case_seek(wk);
}

void em_reada2(PLW *wk) {
    next_read(wk);
}

void em_reada3(PLW *wk) {
    sw_end_seek(wk);
}

void em_reada4();
void em_reada4(PLW *wk) {
    wk->em_sw_depth -= 1;
    next_read(wk);
}

s32 pl_nage_on(PLW *);
M2C_UNK pl_nage_set(PLW *);
void em_readb(PLW *wk);
void em_readb(PLW *wk) {
    u16 temp_a2;

    temp_a2 = M2C_FIELD(wk, u16 *, 0x498);
    if ((temp_a2 & 0xFF) > 0) {
        *(u16 *)(em_err_w2 + (wk->slot * 2)) = temp_a2;
        error_to_taiki(wk, 0x17);
        return;
    }
    wk->em_arg0 = a0_read(2);
    a0_work_calc(2);
    wk->unk_1DA[2] = (s8) ((s32) (u16) wk->em_arg0 >> 8);
    wk->unk_1F8[0] = *(u8 *)&wk->em_arg0;
    if (pl_nage_on(wk) != 0) {
        wk->unk_3D7[0xBB] = 7;
        wk->unk_3D7[0xBC] = 0;
        pl_nage_set(wk);
        return;
    }
    wk->unk_3D7[0xBB] = 3;
    wk->unk_3D7[0xBC] = 0;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 5;
    wk->step = 0;
    cancel_time_set(wk);
    wk->atck_flag = 1;
    wk->dir = (s8) wk->opp_dir;
    wk->hit_flag = 0;
    wk->lever_act = 8;
    wk->unk_49C[5] = 1;
    wk->strength = 1;
    wk->unk_1F8[1] = (s8) ((s32) (u16) wk->em_arg0 >> 8);
    wk->unk_1F8[0] = *(u8 *)&wk->em_arg0;
}

extern u8 emlib_limit_tbl[];
extern s32 lib_ptr[2];
void em_readc(PLW *wk);
void em_readc(PLW *wk) {
    s32 temp_v0;
    s32 temp_a2;
    s32 temp_v1;
    u16 temp_a0;

    temp_a2 = M2C_FIELD(wk, u16 *, 0x498) & 0xF;
    switch (temp_a2) {
    case 0:
        wk->em_arg0 = a0_read(2);
        a0_work_calc(2);
        temp_a0 = (u16)wk->em_arg0;
        if ((s32)temp_a0 >= (s32)emlib_limit_tbl[wk->char_id]) {
            next_read(wk);
            break;
        }
        lib_ptr[wk->slot] = a0_adrs_ret();
        temp_v1 = M2C_FIELD(wk->cd, s32 *, 0x34);
        a0 = temp_v1 + *(s32 *)(temp_v1 + ((u16)wk->em_arg0 * 4));
        a0_work_clear();
        next_read(wk);
        break;
    case 1:
        temp_v0 = lib_ptr[wk->slot];
        wk->em_pc = temp_v0;
        a0 = temp_v0;
        a0_work_clear();
        next_read(wk);
        break;
    }
}

static void sw_read_sub(PLW *wk);
static void sw_case_seek(void *arg0) {
    d6_w = M2C_FIELD(arg0, u8 *, 0x4B2);
    sw_read_sub((PLW *)arg0);
    next_read((PLW *)arg0);
}

static void es_read_sub(PLW *wk);
static void sw_end_seek(void *arg0) {
    d6_w = M2C_FIELD(arg0, u8 *, 0x4B2);
    es_read_sub((PLW *)arg0);
    next_read((PLW *)arg0);
}

static void sw_read_sub(PLW *wk) {
    s16 value;
    value = a0_read(1);
    a0_work_calc(1);
    if (value < 0) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 24);
        return;
    }
    if (value >= 11) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 24);
        return;
    }
    sw_read_tbl__1483[value](wk);
}

void sw_read0(PLW *wk);
void sw_read0(PLW *wk) {
    u16 value;
    s32 temp_v1;

    value = (s16)a0_read(1);
    a0_work_calc(1);
    temp_v1 = value & 0xFFFF;
    if (temp_v1 >= 0x13) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 0x19);
        return;
    }
    sw_read0_tbl__1495[temp_v1](wk);
    sw_read_sub(wk);
}

void sw_read1(PLW *wk);
void sw_read1(PLW *wk) {
    u16 uninit_a2;
    s32 temp_v1;

    uninit_a2 = (s16)a0_read(1);
    a0_work_calc(1);
    temp_v1 = uninit_a2 & 0xFFFF;
    if (temp_v1 >= 0xD) {
        ((u16 *)em_err_w2)[wk->slot] = uninit_a2;
        error_to_taiki(wk, 0x1A);
        return;
    }
    sw_read1_tbl__1503[temp_v1](wk);
    sw_read_sub(wk);
}

void sw_read2();
void sw_read2(PLW *wk) {
    a0_work_calc(1);
    param3_read(wk);
    sw_read_sub(wk);
}

void sw_read3();
void sw_read3(PLW *wk) {
    a0_work_calc(1);
    param1_read(wk);
    sw_read_sub(wk);
}

void sw_read6(PLW *wk);
void sw_read6(PLW *wk) {
    u16 first;
    u16 second;
    s32 index;
    first = (s16)a0_read(1);
    a0_work_calc(1);
    index = first & 0xFFFF;
    switch (index) {
    case 0:
        second = a0_read(2);
        a0_work_calc(2);
        index = second;
        if (index >= 0x2C) {
            ((u16 *)em_err_w2)[wk->slot] = second;
            error_to_taiki(wk, 27);
            return;
        }
        es_read60_tbl[index](wk);
        sw_read_sub(wk);
        return;
    case 1:
    case 2:
        sw_read_sub(wk);
        return;
    default:
        ((u16 *)em_err_w2)[wk->slot] = first;
        error_to_taiki(wk, 28);
        return;
    }
}

void sw_read7(PLW *wk) {
    a0_work_calc(1);
    sw_read_sub(wk);
}

void sw_read9(PLW *wk);
void sw_read9(PLW *wk) {
    u16 value;
    s32 temp_v1;

    value = (s16)a0_read(1);
    a0_work_calc(1);
    temp_v1 = value & 0xFFFF;
    if (temp_v1 >= 4) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 0x1D);
        return;
    }
    sw_read9_tbl__1536[temp_v1](wk);
    sw_read_sub(wk);
}

void sw_reada(PLW *wk);
void sw_reada(PLW *wk) {
    u16 first;
    s16 second;

    first = (s16)a0_read(1);
    a0_work_calc(1);
    switch (first & 0xFFFF) {
    case 0:
        wk->em_sw_depth += 1;
        second = (s16)a0_read(2);
        a0_work_calc(2);
        if (second >= 0x2C) {
            ((u16 *)em_err_w2)[wk->slot] = first;
            error_to_taiki(wk, 0x1E);
            break;
        }
        es_read60_tbl[second](wk);
        sw_read_sub(wk);
        break;
    case 1:
        if (wk->em_sw_depth == d6_w) {
            a0_work_calc(-2);
            break;
        }
        second = (s16)a0_read(2);
        a0_work_calc(2);
        if (second >= 0x2C) {
            ((u16 *)em_err_w2)[wk->slot] = first;
            error_to_taiki(wk, 0x1F);
            break;
        }
        es_read60_tbl[second](wk);
        sw_read_sub(wk);
        break;
    case 2:
        if (wk->em_sw_depth != d6_w) {
            sw_read_sub(wk);
            break;
        }
        a0_work_calc(-2);
        break;
    case 3:
        sw_read_sub(wk);
        break;
    case 4:
        wk->em_sw_depth -= 1;
        d5_w = d6_w;
        d5_w = (s8)d5_w - (s8)wk->em_sw_depth;
        if ((s8)d5_w != 1) {
            sw_read_sub(wk);
        }
        break;
    }
}

static void es_read_sub(PLW *wk) {
    s16 value;
    value = a0_read(1);
    a0_work_calc(1);
    if (value < 0) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 32);
        return;
    }
    if (value >= 11) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 32);
        return;
    }
    es_read_tbl__1571[value](wk);
}

void es_read0(PLW *wk);
void es_read0(PLW *wk) {
    u16 value;
    s32 temp_v1;

    value = (s16)a0_read(1);
    a0_work_calc(1);
    temp_v1 = value & 0xFFFF;
    if (temp_v1 >= 0x13) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 0x21);
        return;
    }
    es_read0_tbl__1583[temp_v1](wk);
    es_read_sub(wk);
}

void es_read1(PLW *wk);
void es_read1(PLW *wk) {
    u16 value;
    s32 temp_v1;

    value = (s16)a0_read(1);
    a0_work_calc(1);
    temp_v1 = value & 0xFFFF;
    if (temp_v1 >= 0xD) {
        ((u16 *)em_err_w2)[wk->slot] = value;
        error_to_taiki(wk, 0x22);
        return;
    }
    es_read1_tbl__1591[temp_v1](wk);
    es_read_sub(wk);
}

void es_read2();
void es_read2(PLW *wk) {
    a0_work_calc(1);
    param3_read(wk);
    es_read_sub(wk);
}

void es_read3();
void es_read3(PLW *wk) {
    a0_work_calc(1);
    param1_read(wk);
    es_read_sub(wk);
}

void es_read6(PLW *wk);
void es_read6(PLW *wk) {
    u16 first;
    s16 second;
    s32 index;
    first = (s16)a0_read(1);
    a0_work_calc(1);
    index = first & 0xFFFF;
    switch (index) {
    case 0:
        second = a0_read(2);
        a0_work_calc(2);
        index = second;
        if (index >= 0x2C) {
            ((u16 *)em_err_w2)[wk->slot] = first;
            error_to_taiki(wk, 35);
            return;
        }
        es_read60_tbl[index](wk);
        es_read_sub(wk);
        return;
    case 1:
    case 2:
        es_read_sub(wk);
        return;
    default:
        ((u16 *)em_err_w2)[wk->slot] = first;
        error_to_taiki(wk, 36);
        return;
    }
}

void es_read7(PLW *wk) {
    a0_work_calc(1);
    es_read_sub(wk);
}

void es_read9(PLW *wk);
void es_read9(PLW *wk) {
    u16 temp_v1;

    temp_v1 = (s16)a0_read(1);
    a0_work_calc(1);

    if (temp_v1 >= 4) {
        ((u16 *)em_err_w2)[wk->slot] = temp_v1;
        error_to_taiki(wk, 0x25);
        return;
    }

    es_read9_tbl__1624[temp_v1](wk);
    es_read_sub(wk);
}

void es_reada(PLW *wk);
void es_reada(PLW *wk) {
    u16 first;
    s16 second;

    first = (s16)a0_read(1);
    a0_work_calc(1);
    switch (first & 0xFFFF) {
    case 0:
        wk->em_sw_depth += 1;
        /* fallthrough */
    case 1:
        second = (s16)a0_read(2);
        a0_work_calc(2);
        if (second >= 0x2C) {
            ((u16 *)em_err_w2)[wk->slot] = first;
            error_to_taiki(wk, 0x26);
            return;
        }
        es_read60_tbl[second](wk);
        es_read_sub(wk);
        break;
    case 2:
    case 3:
        es_read_sub(wk);
        break;
    case 4:
        wk->em_sw_depth -= 1;
        d5_w = d6_w;
        d5_w = (s8)d5_w - (s8)wk->em_sw_depth;
        if ((s8)d5_w != 1) {
            es_read_sub(wk);
        }
        break;
    default:
        ((u16 *)em_err_w2)[wk->slot] = first;
        error_to_taiki(wk, 0x27);
        break;
    }
}

static void em_move(PLW *wk) {
    em_read_tbl__1649[(u8) wk->em_act_group]();
}

void em_move0();
void em_move0(PLW *wk) {
    em_read_tbl__1654[(u8) wk->em_act_sub]();
}

void em_move00();
void em_move00(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    fa_wk_4AA = (void *)wk;
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    fa_wk_4AA->v = (s16) (fa_wk_4AA->v - 1);
    if (fa_wk_4AA->v <= 0) {
        fa_wk_4AA->v = 0;
        em_move_exit(wk);
    }
}

static s32 em_yoke_ck();
void em_move01();
void em_move01(PLW *arg0) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(arg0);
        return;
    }
    if (arg0->routine_2 != 0) {
        if (arg0->crouch != 0) {
            goto block_5;
        }
    } else {
block_5:
        em_move_exit(arg0);
    }
}

void em_move02();
void em_move02(PLW *arg0) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(arg0);
        return;
    }
    if (arg0->routine_2 != 0) {
        if (arg0->crouch == 0) {
            goto block_5;
        }
    } else {
block_5:
        em_move_exit(arg0);
    }
}

void em_move03();
void em_move03(PLW *arg0) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(arg0);
        return;
    }
    if (M2C_FIELD(arg0->opp, s8 *, 0x157) != 1) {
        em_move_exit(arg0);
    }
}

void em_move04(PLW *wk);
void em_move04(PLW *wk) {
    PLW *temp_s1;
    PLW *self;
    s16 temp_a1;
    s32 sum;

    self = wk;
    temp_s1 = self->opp;
    if (em_yoke_ck(self) != 0) {
        em_yoke_set(self);
        return;
    }
    if (temp_s1->air_flag != 1) {
        em_move_exit(self);
        return;
    }
    sum = (u16)self->em_arg0 + temp_s1->ground_y;
    temp_a1 = temp_s1->pos_y;
    if (temp_a1 > sum) return;
    if (temp_s1->vel_y < 0) em_move_exit(self);
}

void em_move05(PLW *wk) {
    em_move_exit(wk);
}

void em_move06();
void em_move06(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    fa_wk_4AA = (void *)wk;
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    fa_wk_4AA->v = (s16) (fa_wk_4AA->v - 1);
    if (fa_wk_4AA->v <= 0) {
        fa_wk_4AA->v = 0;
        em_move_exit(wk);
        return;
    }
    if (auto_atck_set(wk) != 0) {
        wk->em_act_group = 3;
        wk->em_act_sub = 0;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        cancel_time_set(wk);
        wk->atck_flag = 1;
        wk->unk_4AE = 0;
        wk->dir = (s8) wk->opp_dir;
    }
}

void em_move07(PLW *wk);
void em_move07(PLW *wk) {
    PLW *o;
    PLW *sh;
    s16 d;

    o = wk->opp;
    sh = o->shell;
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if ((o->shell_cnt == 0) || (sh == 0) || (sh->routine_0 == 0)) {
        em_move_exit(wk);
        return;
    }
    d = atck_dist_calc(wk, sh);
    if (d <= (u16)wk->em_arg0) {
        em_move_exit(wk);
    }
}

void em_move08();
void em_move08(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    fa_wk_4AA = (void *)wk;
    fa_wk_4AA->v = (s16) (fa_wk_4AA->v - 1);
    if (fa_wk_4AA->v <= 0) {
        fa_wk_4AA->v = 0;
        em_move_exit();
    }
}

void em_move09();
void em_move09(PLW *wk) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if (wk->shell_cnt == 0) {
        em_move_exit(wk);
        return;
    }
    if (wk->shell == 0) {
        em_move_exit(wk);
    }
}

void em_move0a();
void em_move0a(s32 arg0) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(arg0);
        return;
    }
    if (em_catch_ck(arg0) != 0) {
        em_move_exit(arg0);
    }
}

void em_move0b(PLW *wk);
void em_move0b(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    fa_wk_4AA = (void *)wk;
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    fa_wk_4AA->v = (s16)(fa_wk_4AA->v - 1);
    if (fa_wk_4AA->v > 0) {
        if (wk->target_dist > (s32)(u16)wk->em_arg0) {
            return;
        }
    }
    fa_wk_4AA->v = 0;
    em_move_exit(wk);
}

void em_move0c(PLW *wk);
void em_move0c(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    fa_wk_4AA = (void *)wk;
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    fa_wk_4AA->v = (s16) (fa_wk_4AA->v - 1);
    if (fa_wk_4AA->v > 0) {
        if (wk->target_dist > (s32) (u16) wk->em_arg0) {
            goto block_5;
        }
    } else {
block_5:
        fa_wk_4AA->v = 0;
        em_move_exit(wk);
    }
}

void em_move0d();
void em_move0d(s32 arg0) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(arg0);
        return;
    }
    if (em_catch_ck2(arg0) != 0) {
        em_move_exit(arg0);
    }
}

void em_move1();
void em_move1(PLW *wk) {
    em_move1_tbl__1790[(u8) wk->em_act_sub]();
}

static s32 walk_stop_check(PLW *wk) {
    s8 d = wk->dir;
    if ((d == 0 && wk->unk_022 == 0 && (u8) wk->wall_edge == 1) ||
        (d != 0 && wk->unk_022 == 0 && (u8) wk->wall_edge == 2) ||
        (d == 0 && wk->unk_022 != 0 && (u8) wk->wall_edge == 2) ||
        (d != 0 && wk->unk_022 != 0 && (u8) wk->wall_edge == 1)) {
        return 1;
    }
    return 0;
}

void em_move10(PLW *wk);
void em_move10(PLW *wk) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        return;
    }
    if (wk->target_dist <= (s32)(u16)wk->em_arg0) {
        em_move_exit(wk);
        return;
    }
    if (walk_stop_check(wk) != 0) {
        em_move_exit();
    }
}

void em_move11(PLW *wk);
void em_move11(PLW *wk) {
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        return;
    }
    if (wk->target_dist > (s32) (u16) wk->em_arg0) {
        em_move_exit(wk);
        return;
    }
    if (walk_stop_check(wk) != 0) {
        em_move_exit();
    }
}

void em_move12(PLW *wk) {
    s16 temp_a0;
    s16 var_v0;
    u16 temp_v1;

    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        return;
    }
    if ((u8) wk->unk_1DE[2] != 0) {
        em_move_exit(wk);
        return;
    }
    temp_v1 = (u16) wk->em_arg0;
    temp_a0 = wk->target_dist;
    var_v0 = (s16) (temp_v1 - temp_a0);
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    var_v0 = var_v0 + 3;
    if (var_v0 < 6) {
        em_move_exit(wk);
        return;
    }
    if ((s32) temp_a0 > temp_v1) {
        wk->unk_49C[5] = 0;
    } else {
        wk->unk_49C[5] = 1;
    }
    if (walk_stop_check(wk) != 0) {
        em_move_exit();
    }
}


void em_move13();
void em_move13(void *arg0) {
    struct { s8 p[0x4aa]; s16 v; } *fa_arg0_4AA;
    fa_arg0_4AA = (void *)arg0;
    if (em_yoke_ck() != 0) {
        em_yoke_set(arg0);
        return;
    }
    if (M2C_FIELD(arg0, s8 *, 6) == 0) {
        em_move_exit(arg0);
        return;
    }
    fa_arg0_4AA->v = (s16) (fa_arg0_4AA->v - 1);
    if (fa_arg0_4AA->v <= 0) {
        fa_arg0_4AA->v = 0;
        em_move_exit(arg0);
        return;
    }
    if ((M2C_FIELD(arg0, s8 *, 0x22) != 0) && (walk_stop_check(arg0) != 0)) {
        em_move_exit();
    }
}

void em_move15(PLW *wk);
void em_move15(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    fa_wk_4AA = (void *)wk;
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        return;
    }
    fa_wk_4AA->v = (s16) (fa_wk_4AA->v - 1);
    if (fa_wk_4AA->v <= 0) {
        fa_wk_4AA->v = 0;
        em_move_exit(wk);
        return;
    }
    if (wk->target_dist <= (s32) (u16) wk->em_arg0) {
        em_move_exit(wk);
        return;
    }
    if (walk_stop_check(wk) != 0) {
        em_move_exit();
    }
}

void em_move16(PLW *wk);
void em_move16(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    fa_wk_4AA = (void *)wk;
    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        return;
    }
    fa_wk_4AA->v = (s16) (fa_wk_4AA->v - 1);
    if (fa_wk_4AA->v <= 0) {
        fa_wk_4AA->v = 0;
        em_move_exit(wk);
        return;
    }
    if (wk->target_dist > (s32) (u16) wk->em_arg0) {
        em_move_exit(wk);
        return;
    }
    if (walk_stop_check(wk) != 0) {
        em_move_exit();
    }
}

void em_move17(PLW *wk);
void em_move17(PLW *wk) {
    s16 d;
    u16 x;
    s16 y;

    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        return;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        return;
    }
    wk->em_timer = wk->em_timer - 1;
    if (wk->em_timer <= 0) {
        wk->em_timer = 0;
        em_move_exit(wk);
        return;
    }
    if (((u8)wk->wall_edge - wk->dir) == 1) {
        em_move_exit(wk);
        return;
    }
    x = (u16)wk->em_arg0;
    y = wk->target_dist;
    d = x - y;
    if (d < 0) {
        d = -d;
    }
    d += 3;
    if (d < 6) {
        em_move_exit(wk);
        return;
    }
    if (y > (s32)x) {
        wk->unk_49C[5] = 0;
    } else {
        wk->unk_49C[5] = 1;
    }
    if (walk_stop_check(wk) != 0) {
        em_move_exit();
    }
}

void em_move18();
void em_move18(PLW *wk) {
    if (wk->routine_2 == 0) {
        em_move_exit();
    }
}

void em_move19(PLW *wk) {
    s16 temp_v1;
    s8 temp_a1;

    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        wk->lever_act = 0;
        goto block_13;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        wk->lever_act = 0;
        goto block_13;
    }
    temp_v1 = wk->em_timer;
    if (temp_v1 <= 0) {
        em_move_exit(wk);
        wk->lever_act = 0;
        goto block_13;
    }
    wk->em_timer = (s16) (temp_v1 - 1);
    temp_a1 = wk->unk_022;
    if (temp_a1 == 0) {
        if ((u8) wk->unk_1DE[2] != 2) {
            goto block_9;
        }
        goto block_12;
    }
block_9:
    if ((temp_a1 == 1) && ((u8) wk->unk_1DE[2] == 1)) {
block_12:
        em_move_exit(wk, temp_a1);
        wk->lever_act = 0;
block_13:;
    }
}

void em_move1a(PLW *wk);
void em_move1a(PLW *wk) {
    s8 temp_a1;

    if (em_yoke_ck() != 0) {
        em_yoke_set(wk);
        wk->lever_act = 0;
        goto block_13;
    }
    if (wk->routine_2 == 0) {
        em_move_exit(wk);
        wk->lever_act = 0;
        goto block_13;
    }
    if (wk->target_dist <= (s32)(u16)wk->em_arg0) {
        em_move_exit(wk);
        wk->lever_act = 0;
        goto block_13;
    }
    temp_a1 = wk->unk_022;
    if (temp_a1 == 0) {
        if ((u8)wk->unk_1DE[2] != 2) {
            goto block_9;
        }
        goto block_12;
    }
block_9:
    if ((temp_a1 == 1) && ((u8)wk->unk_1DE[2] == 1)) {
block_12:
        em_move_exit(wk, temp_a1);
        wk->lever_act = 0;
block_13:;
    }
}

void em_move2();
void em_move2(PLW *wk) {
    if (wk->routine_2 == 0) {
        em_move_exit();
    }
}

void em_move3();
void em_move3(PLW *wk) {
    em_move3_tbl__1975[(u8) wk->em_act_sub]();
}

void em_move30();
void em_move30(PLW *wk) {
    if (wk->routine_2 == 0) {
        em_move_exit();
    }
}

static s32 em_supercom_ck(void *arg0);
void em_move31();
void em_move31(void *arg0) {
    struct { s8 p[0x4ae]; u8 v; } *fa_arg0_4AE;
    fa_arg0_4AE = (void *)arg0;
    if (M2C_FIELD(arg0, s8 *, 6) == 0) {
        em_move_exit();
        return;
    }
    if ((M2C_FIELD(arg0, s8 *, 0x153) != 0) && (M2C_FIELD(arg0, s8 *, 0x1AB) != 0)) {
        if (fa_arg0_4AE->v != 0) {
            fa_arg0_4AE->v = 0U;
        }
        if (em_supercom_ck(arg0) != 0) {
            em_move_exit(arg0);
        }
    }
}

void em_move32();
void em_move32(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA;
    struct { s8 p[0x4f4]; u16 v; } *fa_wk_4F4;
    fa_wk_4F4 = (void *)wk;
    fa_wk_4AA = (void *)wk;
    if (wk->routine_2 == 0) {
        fa_wk_4AA->v = 0;
        em_move_exit();
        pl_vc_stop(wk);
        pl_kiai_off_sd(wk);
        pl_char_set(wk, 0, 0x28);
        return;
    }
    if (fa_wk_4AA->v <= 0) {
        fa_wk_4AA->v = 0;
        em_move_exit();
        pl_vc_stop(wk);
        pl_kiai_off_sd(wk);
        pl_char_set(wk, 0, 0x28);
        return;
    }
    fa_wk_4F4->v |= 0x440;
    fa_wk_4AA->v -= 1;
}

void em_move33();
void em_move33(PLW *wk) {
    if (wk->routine_2 == 0) {
        em_move_exit();
    }
}

void em_move4();
void em_move4(PLW *wk) {
    if (wk->routine_2 == 0) {
        em_move_exit();
    }
}

void em_move5();
void em_move5(PLW *wk) {
    if (wk->routine_2 == 0) {
        em_move_exit();
    }
}

void em_move6();
void em_move6(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->routine_0;
    if ((temp_a1 == 1) && (wk->routine_1 == 0) && (wk->routine_2 == 0)) {
        em_move_exit();
    }
}

void em_move7();
void em_move7(PLW *wk) {
    if (wk->routine_2 == 0) {
        em_move_exit();
    }
}

static s32 em_supercom_ck(void *arg0) {
    PLW *wk = arg0;
    u16 v;

    if (wk->opp->vital < 0) {
        return 0;
    }
    a0 = wk->em_pc;
    a0_work_clear();
    v = *(u16 *)a0;
    switch ((u16)((u32)v >> 8)) {
    case 3:
        return 1;
    case 4:
        if (wk->shell_cnt != 0) {
            return 0;
        }
        if (wk->shell != 0) {
            return 0;
        }
        return 1;
    case 5:
        return super_ck(arg0);
    }
    return 0;
}

static void em_move_exit(PLW *wk) {
    wk->em_read_step = 0;
    wk->em_act_group = 0;
    wk->em_act_sub = 0;
}

static s32 em_yoke_ck(PLW *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x3B0);
    if (M2C_FIELD(arg0, u8 *, 0x4B1) != 0) {
        return 0;
    }
    if ((M2C_FIELD(temp_v1, u8 *, 0x1D6) == 0) && (M2C_FIELD(temp_v1, u8 *, 0x1AF) == 0)) {
        return 0;
    }
    if (M2C_FIELD(M2C_FIELD(temp_v1, void **, 0x3A4), s8 *, 3) < 0) {
        return 0;
    }
    if (eye_routine_ck(arg0) != 0) {
        return kakuritu_sub(arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0xA0), void **, 0x30));
    }
    return 0;
}

static void em_yoke_set(PLW *wk) {
    wk->em_mode = 2;
    wk->em_mode_step = 0;
    wk->em_read_step = 0;
    wk->em_act_group = 0;
    wk->em_act_sub = 0;
    enemy_read(wk);
}

s32 kakuritu_sub(PLW *arg0, void *arg1) {
    return !((((s32 *)arg1)[arg0->em_level]) & (1 << (Rnd() & 0x1F))) ? 0 : 1;
}

static s16 atck_dist_calc(PLW *wk, PLW *em) {
    ATKBOX *ab;
    s16 d;
    ab = em->atk_tbl;
    ab += em->frame->atk_idx;
    if (em->dir != 0) {
        d = ab->box.w - ab->box.x;
    } else {
        d = ab->box.x - ab->box.w;
    }
    d += em->pos_x;
    return abs((s16)(wk->pos_x - d));
}

extern s16 em_hansya__2098[];
extern s16 em_nando_adj__2097[];
static void hansya_set(PLW *wk);
static void hansya_set(PLW *wk) {
    struct { s8 p[0x4aa]; s16 v; } *fa_wk_4AA = (void *)wk;

    fa_wk_4AA->v = em_hansya__2098[wk->em_level];
    fa_wk_4AA->v += em_nando_adj__2097[Rnd() & 0x1F];
    if (fa_wk_4AA->v < 0) {
        fa_wk_4AA->v = 0;
    }
}

static s32 em_catch_ck();
static s32 em_catch_ck2();
static s32 em_catch_ck2(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x3B0), u8 *, 0x190) != 0) {
        return 0;
    }
    return em_catch_ck();
}

static s32 em_catch_ck(arg0)
void *arg0;
{
    s8 temp_a1;
    s32 check;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x3B0);
    temp_a1 = M2C_FIELD(temp_a0, s8 *, 4);
    if (temp_a1 == 1) {
        if (M2C_FIELD(temp_a0, s8 *, 5) == 1) {
            check = M2C_FIELD(temp_a0, u8 *, 0x186) != 6;
            return check ^ 1;
        }
        goto block_4;
    }
block_4:
    if (temp_a1 == 1) {
        if (M2C_FIELD(temp_a0, s8 *, 5) == 0) {
            if (M2C_FIELD(temp_a0, s8 *, 0x141) != 0) {
                return 0;
            }
            if (M2C_FIELD(M2C_FIELD(temp_a0, void **, 0xB8), u8 *, 8) == 0) {
                return 0;
            }
            check = M2C_FIELD(temp_a0, s8 *, 0x157) != 0;
            return check ^ 1;
        }
    }
    return 0;
}

static s32 em_special_ck(PLW *wk) {
    return em_sp_ck_jmp[wk->char_id]();
}

static void em_atck_read(PLW *arg0, u32 arg1) {
    u32 temp_a3;
    u32 temp_a2;
    u32 temp_v1;

    temp_a3 = (u16) arg1;
    arg0->lever_act = (s16) (temp_a3 & 0xF);
    temp_a2 = temp_a3 & 8;
    M2C_FIELD(arg0, s8 *, 0x4A1) = (s8) (temp_a2 ? 1 : 0);
    if (temp_a3 & 0x1800) {
        arg0->sp_id = (s16) ((s16) (arg1 >> 4) & 0x3F);
        arg0->is_kick = (s8) ((s8) (arg1 >> 10) & 1);
        arg0->strength = (s8) ((s8) (arg1 >> 13) & 7);
    } else {
        temp_v1 = temp_a3 & 0xF0;
        M2C_FIELD(arg0, s8 *, 0x4B0) = (s8) temp_v1;
        arg0->unk_1F8[0] = (s8) ((s8) (arg1 >> 8) & 3);
        arg0->is_kick = (s8) ((s8) (arg1 >> 10) & 1);
        arg0->strength = (s8) ((s8) (arg1 >> 13) & 7);
    }
}

static void param3_read(PLW *wk) {
    a0_work_calc(6);
}

void param2_read(PLW *wk) {
    a0_work_calc(4);
}

void param1_read(PLW *wk) {
    a0_work_calc(2);
}

void no_read(PLW *wk) {

}

void enemy_reset();
void enemy_reset(PLW *wk) {
    struct { s8 p[0x496]; u16 v; } *fa_wk_496;
    fa_wk_496 = (void *)wk;
    if ((s32) fa_wk_496->v >= 3) {
        fa_wk_496->v = 1U;
    }
    em_read_tbl__2169[fa_wk_496->v]();
}

void em_reset0(PLW *wk) {
    em_move_exit(wk);
}

extern s32 a0;
void em_reset1();
void em_reset1(PLW *wk) {
    struct { s8 p[0x496]; u16 v; } *fa_wk_496;
    struct { s8 p[0x498]; s16 v; } *fa_wk_498;
    struct { s8 p[0x4c4]; s32 v; } *fa_wk_4C4;
    s32 temp_v0;

    fa_wk_4C4 = (void *)wk;
    fa_wk_498 = (void *)wk;
    fa_wk_496 = (void *)wk;
    wk->em_mode = 0;
    wk->em_if_depth = 0;
    wk->em_sw_depth = 0;
    fa_wk_496->v = (u16) wk->em_saved_reset;
    wk->em_mode = 0;
    temp_v0 = wk->em_taiki_ptr;
    fa_wk_4C4->v = temp_v0;
    a0 = temp_v0;
    a0_work_clear(wk);
    fa_wk_498->v = a0_read(2);
    a0_work_calc(2);
    if ((0xFF00 & (u16) fa_wk_498->v) == 0xFF00) {
        taiki_reset(wk);
        next_read_sub(wk);
    }
}

extern u8 reset_ritu_tbl[];
void em_reset2(PLW *wk);
void em_reset2(PLW *wk) {
    if (kakuritu_sub(wk, (void *)reset_ritu_tbl) != 0) {
        em_reset0(wk);
        return;
    }
    em_reset1(wk);
}

s32 em_special_set(PLW *arg0);
s32 em_special_set(PLW *arg0) {

    if ((u16) arg0->em_arg0 & 0x1000) {
        if (super_ck(arg0) == 0) {
            return 0;
        }
        if (em_special_ck(arg0) == 0) {
            return 0;
        }
        arg0->unk_3D7[0xBB] = 5;
        arg0->routine_2 = 8;
        goto block_12;
    }
    if (em_special_ck(arg0) == 0) {
        return 0;
    }
    arg0->unk_3D7[0xBB] = 4;
    arg0->routine_2 = 7;
block_12:
    arg0->unk_3D7[0xBC] = 0;
    arg0->routine_0 = 1;
    arg0->routine_1 = 0;
    arg0->step = 0;
    arg0->atck_flag = 1;
    if (arg0->air_flag == 0) {
        arg0->dir = (s8) arg0->opp_dir;
    }
    arg0->hit_flag = 0;
    arg0->crouch = 0;
    return 1;
}

extern s8 em_err_w[8];
void em_init_yu();
void em_init_yu(PLW *wk) {
    em_err_w[0] = 0;
    em_err_w[1] = 0;
}

static void error_to_taiki(void *arg0, s8 arg1) {
    em_err_w[M2C_FIELD(arg0, s8 *, 0x548)] = arg1;
    taiki_reset(arg0);
    M2C_FIELD(arg0, s32 *, 0x4C4) = (s32) M2C_FIELD(arg0, s32 *, 0x4B4);
    em_read(arg0);
    em_move(arg0);
}
