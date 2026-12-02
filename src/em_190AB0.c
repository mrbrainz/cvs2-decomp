#include "common.h"
#include "plw.h"
#include "m2c.h"
void fog_move();

s32 em_special_set(PLW *);
s32 em_jatck_ck(PLW *wk);
s32 em_jatck_ck(PLW *wk) {
    s16 a;
    s16 d;
    s32 m;

    if (*(u8 *)&wk->unk_4AF[1] != 0 && wk->pos_y + wk->ground_y < 0x20) {
        return 0;
    }
    if ((u16)wk->em_arg0 & 0x1800) {
        switch (*(u16 *)&wk->unk_49C[0] & 3) {
        case 0:
        case 1:
            if (wk->target_dist <= *(u16 *)&wk->unk_49C[2] && em_special_set(wk) != 0) {
                return 1;
            }
            break;
        case 2:
            wk->em_timer -= 1;
            if (wk->em_timer <= 0) {
                wk->em_timer = 0;
                if (em_special_set(wk) != 0) {
                    return 1;
                }
            }
            break;
        case 3:
            if (wk->target_dist <= (*(u16 *)&wk->unk_49C[2] >> 8)) {
                a = *(u16 *)&wk->unk_49C[2] & 0xFF;
                d = wk->pos_y - wk->opp->pos_y;
                d += a;
                a += a;
                m = abs(a);
                if (m >= abs(d) && em_special_set(wk) != 0) {
                    return 1;
                }
            }
            break;
        }
    } else {
        switch (*(u16 *)&wk->unk_49C[0] & 3) {
        case 0:
        case 1:
            if (wk->target_dist <= *(u16 *)&wk->unk_49C[2]) {
                pl_jatck_set(wk);
                return 1;
            }
            return 0;
        case 2:
            if (wk->em_timer == 0) {
                pl_jatck_set(wk);
                return 1;
            }
            wk->em_timer = wk->em_timer - 1;
            return 0;
        case 3:
            if (!(wk->target_dist <= (*(u16 *)&wk->unk_49C[2] >> 8))) {
                return 0;
            }
            a = *(u16 *)&wk->unk_49C[2] & 0xFF;
            d = wk->pos_y - wk->opp->pos_y;
            d += a;
            a += a;
            m = abs(a);
            if (m < abs(d)) {
                return 0;
            }
            pl_jatck_set(wk);
            return 1;
        }
    }
    return 0;
}

extern void *Hitck_chain_top;
s32 em_guard_sub(void *arg0);
s32 em_guard_ck(PLW *arg0) {
    u8 *temp_a2;
    u8 *var_a3;

    if (*(s8 *)((u8 *)arg0 + 0x1A2) != 0) {
        return 0;
    }
    if (*(s16 *)((u8 *)arg0 + 0x15A) != 0) {
        return 0;
    }
    if (Sys->unk_03B[arg0->slot + 0x12E - 0x3B] == 0xD) {
        return 0;
    }
    temp_a2 = *(u8 **)((u8 *)arg0 + 0x3B0);
    if (*(s8 *)((u8 *)arg0 + 0x157) == 0) {
        var_a3 = (u8 *)Hitck_chain_top;
        while (var_a3 != 0) {
            if (*(u8 **)(var_a3 + 0x18) == temp_a2 &&
                *(s8 *)(var_a3 + 0x2) != 0 &&
                *(s8 *)(var_a3 + 0x0) == 1 &&
                *(u8 *)(var_a3 + 0x14C) == 0 &&
                *(s8 *)(temp_a2 + 0xAF) == *(s8 *)(var_a3 + 0xAF) &&
                *(u8 *)(*(u8 **)(var_a3 + 0xB8) + 0x9) != 0) {
                return 1;
            }
            var_a3 = *(u8 **)(var_a3 + 0xC);
        }
    }
    return em_guard_sub(arg0);
}

s32 em_guard_sub(void *arg0);
s32 em_guard_sub(void *arg0) {
    s8 temp_v1;
    u8 temp_v0;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x3B0);
    if ((M2C_FIELD(arg0, s8 *, 0x157) != 0) && (M2C_FIELD(temp_a1, s8 *, 0x157) == 0)) {
        return 0;
    }
    if (M2C_FIELD(temp_a1, u8 *, 0x197) != 0) {
        return 1;
    }
    temp_v1 = M2C_FIELD(M2C_FIELD(temp_a1, void **, 0x3A4), s8 *, 3);
    if (temp_v1 < 0) {
        return 0;
    }
    temp_v0 = M2C_FIELD(temp_a1, u8 *, 0x1AF);
    if ((temp_v0 != 0) && (temp_v0 & 0xFF) && (temp_v1 >= 0)) {
        return (M2C_FIELD(temp_a1, u8 *, 0x1B5) != 0) ^ 1;
    }
    return 0;
}

void em_guard_set();
void em_guard_set(PLW *wk) {
    PLW *temp_v1;
    s32 var_a1;

    temp_v1 = wk->opp;
    var_a1 = 0;
    if (temp_v1->air_flag == 0) {
        if ((u8) temp_v1->unk_196[2] != 0) {
            var_a1 = 1;
            goto block_4;
        }
        if (temp_v1->crouch != 0) {
            var_a1 = 1;
block_4:;
        }
    }
    if (var_a1 != 0) {
        wk->crouch = 1;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 6;
        wk->step = 2;
        pl_char_set(wk, 0, 0x18);
        return;
    }
    wk->crouch = 0;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 6;
    wk->step = 0;
    pl_char_set(wk, 0, 0x15);
}

extern u8 pl_delta_tbl[];
s32 em_delta_ck(void *arg0);
s32 em_delta_ck(void *arg0) {
    s32 temp_v1;
    u8 temp_a1;
    s32 ypos, threshold, ground;

    if (M2C_FIELD(arg0, u16 *, 0x49C) & 0x80) {
        if (*((u8 *)pl_delta_tbl + M2C_FIELD(arg0, s8 *, 1)) == 1) {
            ground = M2C_FIELD(arg0, s16 *, 0x20E);
            ypos = M2C_FIELD(arg0, s16 *, 0x42);
            threshold = ground + 0x20;
            if (ypos > threshold && M2C_FIELD(arg0, s8 *, 0x22) != 0) {
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1E0);
            if (temp_a1 != 0) {
                temp_v1 = M2C_FIELD(arg0, s32 *, 0x90);
                if (temp_v1 > 0) {
                    if (temp_a1 == 2) {
                        return 1;
                    }
                } else if (temp_v1 < 0) {
                    if (temp_a1 == 1) {
                        return 1;
                    }
                }
            }
            }
        }
    }
    return 0;
}

extern struct { s8 f0; s8 f1; s8 pad[2]; s32 f4; s32 f8; f32 fC; } fog_w;
s32 fog_enable_set();
void fog_table_set();
extern struct { u8 r, g, b; } fog_color_init_tbl[];
extern f32 fog_fdensity_init_tbl[];
extern s8 fog_fogi_init_tbl[];
extern s8 fog_tbl[];
s32 fog_init(s32 arg0);
s32 fog_init(s32 arg0) {
    s8 var_a0;

    var_a0 = fog_tbl[arg0];
    fog_w.f1 = var_a0;
    if (var_a0 != -1) {
        fog_w.f0 = 1;
        fog_w.fC = fog_fdensity_init_tbl[var_a0];
        fog_w.f4 = fog_fogi_init_tbl[var_a0];
        fog_w.f8 = (fog_color_init_tbl[var_a0].r << 16) | (fog_color_init_tbl[var_a0].g << 8) | fog_color_init_tbl[var_a0].b;
    } else {
        fog_w.f0 = 0;
    }
    fog_table_set();
    return fog_enable_set();
}

void fog_move(PLW *wk) {

}

extern s8 stage_type;
s32 fog_set_stage(void);
s32 fog_set_stage(void) {
    s32 var_v1;

    var_v1 = stage_type;
    if (var_v1 == 4) {
        if (Sys->unk_03B[0xC6] > 0) {
            var_v1 = 0xB;
        }
    }
    return fog_init(var_v1 + 8);
}
