#include "common.h"
#include "plw.h"
#include "m2c.h"
static s32 reader_pl_type(PLW *wk);
extern void (*dm02_id_jmp__38[])();
static void dm02_move();

static void dm02_move(PLW *wk) {
    dm02_id_jmp__38[wk->unk_023]();
}

extern u16 SelectWork[];
void dm02_move_000();
void dm02_move_000(PLW *wk) {
    s8 temp_a3;

    temp_a3 = wk->unk_004;
    switch (temp_a3) {                              /* irregular */
    case 0:
        if ((s32) SelectWork[0x5] >= wk->timer) {
            wk->unk_004 = temp_a3 + 1;
            wk->unk_002 = 1;
        }
        /* fallthrough */
    case 1:
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_001);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_002);

s32 ratio_sel_pl_check();
extern u8 model_work[];
void dm02_move_003(PLW *wk);
void dm02_move_003(PLW *wk) {
    s8 t;
    s32 v;
    s32 old;
    u8 idx;

    t = wk->unk_004;
    switch (t) {
    case 0:
        if (ratio_sel_pl_check(&player_work[(u8) wk->unk_021], t) == 0 || ratio_sel_team_check(&player_work[(u8) wk->unk_021]) == 0) {
            wk->unk_004 = 3;
        } else {
            wk->unk_004 += 1;
        }
    case 1:
        if ((s32) SelectWork[5] < wk->timer) {
            return;
        }
        wk->unk_004 += 1;
        wk->unk_002 = 1;
    case 2:
        idx = wk->unk_021;
        old = wk->vel_x;
        v = old;
        switch (player_work[idx].unk_518[0x15]) {
        case 2:
            if (((s8 *)(SelectWork + 0xB))[idx] != 0) {
                v = 0x10;
            } else {
                v = 0xD;
            }
            break;
        case 3:
            v = 0x10;
            break;
        }
        if (v != old) {
            wk->vel_x = v;
            wk->unk_088 = (s16) wk->vel_x;
            wk->unk_02C = model_work + 0x40;
        }
        break;
    case 3:
        Push_work();
        break;
    }
}

static void dm0204_uv_set(void *arg0, s8 arg1);
void dm02_move_004(PLW *wk);
void dm02_move_004(PLW *wk) {
    s8 t;
    s8 r;

    t = wk->unk_004;
    switch (t) {
    case 0:
        if (ratio_sel_pl_check(&player_work[(u8) wk->unk_021], t) == 0 || ratio_sel_team_check(&player_work[(u8) wk->unk_021]) == 0) {
            wk->unk_004 = 3;
        } else {
            wk->unk_004 += 1;
            wk->disp_flags |= 0x4000;
            wk->unk_001 = reader_pl_type(wk);
            dm0204_uv_set(wk, wk->unk_001);
        }
    case 1:
        if ((s32) SelectWork[5] < wk->timer) {
            return;
        }
        wk->unk_004 += 1;
    case 2:
        r = reader_pl_type(wk);
        if (wk->unk_001 != r) {
            wk->unk_001 = r;
            dm0204_uv_set(wk, wk->unk_001);
        }
        if (player_work[(u8) wk->unk_021].unk_518[0x15] == 2) {
            if (((s8 *)(SelectWork + 0xB))[(u8) wk->unk_021] == 0) {
                wk->unk_002 = 0;
                return;
            }
        }
        wk->unk_002 = 1;
        break;
    case 3:
        Push_work();
        break;
    }
}

static s32 reader_pl_type(PLW *wk) {
    PLW *p;

    p = &player_work[(u8) wk->unk_021];
    switch (p->unk_518[0x15]) {
    case 2:
        switch (((s8 *)(SelectWork + 0xB))[p->unk_548]) {
        case 0:
            return wk->unk_001;
        case 1:
            return p->unk_518[4];
        case 2:
            return p->unk_518[5];
        }
        break;
    case 3:
        return p->unk_518[4 + ((s8 *)(SelectWork + 0xB))[p->unk_548]];
    }
    return p->unk_518[4];
}

extern u8 dm02_pl_type_uv[];
static void dm0204_uv_set(void *arg0, s8 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 * 2;
    M2C_FIELD(arg0, f32 *, 0x100) = ((f32 *)dm02_pl_type_uv)[temp_a1];
    M2C_FIELD(arg0, f32 *, 0x104) = ((f32 *)(dm02_pl_type_uv + 4))[temp_a1];
}

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_005);

extern u8 model_work[];
void dm02_move_006(PLW *wk);
void dm02_move_006(PLW *wk) {
    struct dm02_v3 { f32 a, b, c; };
    s8 t;
    PLW *ow;
    s32 v;

    t = wk->unk_004;
    ow = wk->owner;
    switch (t) {
    case 0:
        if ((s32) SelectWork[0x5] < wk->timer) {
            break;
        }
        wk->unk_004 = t + 1;
        wk->unk_002 = 1;
    case 1:
        v = ow->vel_x - 0x11;
        v += 0x15;
        if (wk->vel_x != v) {
            wk->vel_x = v;
            wk->unk_088 = wk->vel_x;
            wk->unk_02C = model_work + 0x40;
        }
        *(struct dm02_v3 *)&wk->unk_030 = *(struct dm02_v3 *)&ow->unk_030;
        break;
    }
}

void dm02_move_007();
void dm02_move_007(PLW *wk) {
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    struct { s8 p[0x28]; s32 v; } *fa_wk_28;
    struct { s8 p[0x48]; s32 v; } *fa_wk_48;
    struct { s8 p[0x4c]; f32 v; } *fa_wk_4C;
    struct { s8 p[0x50]; s32 v; } *fa_wk_50;
    struct { s8 p[0x74]; f32 v; } *fa_wk_74;
    s8 temp_a1;

    fa_wk_74 = (void *)wk;
    fa_wk_50 = (void *)wk;
    fa_wk_4C = (void *)wk;
    fa_wk_48 = (void *)wk;
    fa_wk_28 = (void *)wk;
    fa_wk_1E = (void *)wk;
    temp_a1 = wk->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a1 + 1;
        fa_wk_28->v = (s32) (fa_wk_28->v | 0x10);
        fa_wk_50->v = 0x3F800000;
        fa_wk_48->v = 0x3F800000;
        fa_wk_4C->v = 0.0f;
        fa_wk_1E->v = (s16) (0x5F - wk->timer);
        fa_wk_74->v = (f32) (1.0f / (f32) fa_wk_1E->v);
        /* fallthrough */
    case 1:
        if ((s32) SelectWork[0x5] >= wk->timer) {
            wk->unk_004 += 1;
            wk->unk_002 = 1;
        case 2:
            fa_wk_1E->v = (s16) (fa_wk_1E->v - 1);
            if (fa_wk_1E->v <= 0) {
                wk->unk_004 += 1;
                fa_wk_4C->v = 1.0f;
                break;
            }
            fa_wk_4C->v = (f32) (fa_wk_4C->v + fa_wk_74->v);
            break;
        }
    case 3:
        break;
    case 4:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_008);

extern u8 uv009_tbl[];
void dm02_move_009(PLW *wk);
void dm02_move_009(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->unk_004;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if ((s32) SelectWork[5] >= wk->timer) {
            wk->unk_004 = temp_a2 + 1;
            wk->unk_002 = 1;
            wk->timer = 0x1E;
            if (ratio_sel_pl_check(&player_work[(u8) wk->unk_021], 1, temp_a2) == 0) {
                wk->unk_004 = 3;
                dm02_move_009_sub(wk);
                return;
            }
            wk->disp_flags |= 0x4000;
        case 1:
            {
                f32 *base0 = (f32 *)uv009_tbl;
                f32 *base1 = (f32 *)(uv009_tbl + 4);
                M2C_FIELD(wk, f32 *, 0x100) = *(f32 *)((u8 *)base0 + ((SelectWork[5] & 3) * 8));
                M2C_FIELD(wk, f32 *, 0x104) = *(f32 *)((u8 *)base1 + ((SelectWork[5] & 3) * 8));
            }
            wk->timer -= 1;
            if (wk->timer <= 0) {
                wk->unk_004 += 1;
                wk->disp_flags &= ~0x4000;
            case 2:
                dm02_move_009_sub(wk);
            }
        } else {
        case 3:
            break;
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_009_sub);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_010);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_011);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_012);

void dm02_move_013();
void dm02_move_013(PLW *wk) {
    PLW *temp_a3;
    s8 temp_a2;

    temp_a2 = wk->unk_004;
    temp_a3 = wk->owner;
    switch (temp_a2) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a2 + 1;
        wk->unk_002 = 1;
        /* fallthrough */
    case 1:
        if (temp_a3->timer == 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
        }
        wk->scale_x = (f32) temp_a3->scale_x;
        wk->scale_y = (f32) temp_a3->scale_y;
        wk->scale_z = (f32) temp_a3->scale_z;
        break;
    case 2:
        Push_work();
        break;
    }
}

void dm02_move_014(PLW *wk);
void dm02_move_014(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->unk_004;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if ((s32) SelectWork[0x5] >= 0x37) {
            wk->unk_004 = temp_a2 + 1;
            wk->timer = 0x32;
            wk->unk_002 = 1;
            CpSnd_sl_vo_Req((((u8) wk->unk_021 * 4) + 1) & 0xFF, 8, 0);
            break;
        }
        break;
    case 1:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            return;
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_015);

void dm02_move_016();
void dm02_move_016(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x30]; f32 v; } *fa_wk_30;
    struct { s8 p[0x34]; f32 v; } *fa_wk_34;
    struct { s8 p[0x58]; f32 v; } *fa_wk_58;
    s8 temp_a1;

    fa_wk_58 = (void *)wk;
    fa_wk_34 = (void *)wk;
    fa_wk_30 = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_a1 = wk->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a1 + 1;
        fa_wk_1C->v = 8;
        /* fallthrough */
    case 1:
        if (SelectWork[0x5] & 1) {
            wk->unk_002 = 1;
        } else {
            wk->unk_002 = 0;
        }
        fa_wk_1C->v = (s16) (fa_wk_1C->v - 1);
        if (fa_wk_1C->v < 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            break;
        }
        fa_wk_30->v = (f32) (fa_wk_30->v + wk->unk_054);
        fa_wk_34->v = (f32) (fa_wk_34->v + fa_wk_58->v);
        fa_wk_58->v = (f32) (fa_wk_58->v + wk->unk_074);
        break;
    case 2:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_017);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_00_set);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_00_set2_sub);

M2C_UNK dm02_00_set2_sub(s32, s32);

void dm02_00_set2(void) {
    s32 var_s2;
    s32 var_s0;
    PLW *var_s1;

    var_s0 = 0;
    var_s1 = player_work;
    while ((var_s0 & 0xFF) < 2) {
        for (var_s2 = 0; (s8)var_s2 < var_s1->unk_518[0x15];
             var_s2 = (s8)(var_s2 + 1)) {
            dm02_00_set2_sub(var_s0, var_s2);
        }
        var_s0 = (var_s0 + 1) & 0xFF;
        var_s1 = (PLW *)((u8 *)var_s1 + 0x5D0);
    }
}

typedef struct { f32 x, y, z; } Vec3;
extern u8 model_work[];
extern u8 dm02_ang_tbl[];
static void dm02_00_set3(PLW *wk);
static void dm02_00_set3(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x21]; u8 v; } *fa_temp_v0_21;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x30]; f32 v; } *fa_temp_v0_30;
    struct { s8 p[0x34]; s32 v; } *fa_temp_v0_34;
    struct { s8 p[0x38]; s32 v; } *fa_temp_v0_38;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work((s32) wk, 5, 2));
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_38 = (void *)temp_v0;
    fa_temp_v0_34 = (void *)temp_v0;
    fa_temp_v0_30 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_22 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm02_move;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_90->v = 0x5F;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_30->v = -16.914f;
        fa_temp_v0_34->v = 0x408E9FBE;
        fa_temp_v0_38->v = 0xC20C051F;
        if ((u8) wk->unk_021 != 0) {
            f32 d = 33.828f;
            fa_temp_v0_30->v = fa_temp_v0_30->v + d;
        }
        *(Vec3 *)((u8 *)temp_v0 + 0x7C) = *(Vec3 *)dm02_ang_tbl;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_23->v = 0xD;
        fa_temp_v0_21->v = *(u8 *)&wk->unk_021;
        fa_temp_v0_22->v = (s8) wk->unk_022;
        fa_temp_v0_28->v = 0x401;
        M2C_FIELD(temp_v0, PLW **, 0x18) = wk;
    }
}

void dm02_00_set4(PLW *wk);
void dm02_00_set4(PLW *wk) {
    struct set4_vec3 { f32 x, y, z; };
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x21]; s8 v; } *fa_temp_v0_21;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x30]; f32 v; } *fa_temp_v0_30;
    struct { s8 p[0x34]; s32 v; } *fa_temp_v0_34;
    struct { s8 p[0x38]; s32 v; } *fa_temp_v0_38;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 1));
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_38 = (void *)temp_v0;
    fa_temp_v0_34 = (void *)temp_v0;
    fa_temp_v0_30 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_22 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm02_move;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_90->v = 0x60;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_30->v = -16.914f;
        fa_temp_v0_34->v = 0x408E9FBE;
        fa_temp_v0_38->v = 0xC20BFCEE;
        if (wk->unk_548 != 0) {
            fa_temp_v0_30->v += 33.828f;
        }
        *(struct set4_vec3 *)((u8 *)temp_v0 + 0x7C) = *(struct set4_vec3 *)dm02_ang_tbl;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_23->v = 0xE;
        fa_temp_v0_21->v = (s8) wk->unk_548;
        fa_temp_v0_22->v = 0;
        fa_temp_v0_28->v = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm02", sel_spark_set);
