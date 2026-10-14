#include "common.h"
#include "plw.h"

extern u8 hs_timer_tbl[];

extern u8 atemi_ok_flag;
extern s8 keep_p1[6];
extern s8 keep_p2[6];
void damage_set(PLW *atk, PLW *def);
void calc_main(PLW *atk, PLW *def);
void hs_timer_set(PLW *atk, PLW *def);
void shl_slow_ck(PLW *atk, PLW *def);
void shock_set(PLW *atk, PLW *def);
void hit_mark_set(PLW *def);
void hit_flag_set(PLW *atk, PLW *def);
void score_set(PLW *def);
void sp_point_set(PLW *def);
void gp_at_checker(PLW *atk, PLW *def, s8 *keep);

void dm_data_set(PLW *atk, PLW *def);
extern s16 vital_buff0[2];
extern u8 dm_calc_flag;
extern s16 dm_buff;
extern u8 atck_level_tbl[];
void atck_calc(PLW *wk);
void def_calc(PLW *wk);
void kezuri_calc(PLW *wk, ATKBOX *ab);
void total_calc(PLW *wk, ATKBOX *ab);
void calc_die_set(PLW *atk, PLW *def);

INCLUDE_ASM("asm/nonmatchings/dm", check);

INCLUDE_ASM("asm/nonmatchings/dm", na_check);

INCLUDE_ASM("asm/nonmatchings/dm", pl_na_check);

INCLUDE_ASM("asm/nonmatchings/dm", player_check);

/* Attacker wk's current attack box vs defender em's head/body/foot hurtboxes. */
void pl_ck_sub(PLW *wk, PLW *em) {
    ATKBOX *ab;
    s16 d;

    ab = &wk->atk_tbl[wk->frame->atk_idx];
    wk->hit_parts = 0;
    if (em->unk_157 && !em->unk_1CE && ab->unk_1F < em->unk_183 && !wk->unk_15A) return;
    if (wk->unk_000 != 1) return;
    if (wk->unk_14C) return;
    if (wk->unk_15E) return;
    if (vs_no_hit_ck(em) != 1) return;
    if (!wk->unk_15D && em->frame->unk_0D == -1) return;
    if (wk->frame->atk_idx) {
        if (at_shl_ck(wk) == 1 || em->unk_19D != ab->unk_0E) {
            if (em->hurt_idx[0]) {
                if (hit_range_ck(wk, em, &ab->box, &em->hurt_tbl[0][em->hurt_idx[0]]) == 1) {
                    wk->hit_parts += 1;
                    em->hit_pos[0].x_other = em->hit_x_other;
                    em->hit_pos[0].x_self = em->hit_x_self;
                    d = em->hit_x_other - em->hit_x_self;
                    if (d < 0) d = -d;
                    em->hit_dist[0] = d;
                    em->hit_pos[0].y_other = em->hit_y_other;
                    em->hit_pos[0].y_self = em->hit_y_self;
                    d = em->hit_y_other - em->hit_y_self;
                    if (d < 0) d = -d;
                    em->hit_dist[0] += d;
                }
            }
            if (em->hurt_idx[1]) {
                if (hit_range_ck(wk, em, &ab->box, &em->hurt_tbl[1][em->hurt_idx[1]]) == 1) {
                    wk->hit_parts += 2;
                    em->hit_pos[1].x_other = em->hit_x_other;
                    em->hit_pos[1].x_self = em->hit_x_self;
                    d = em->hit_x_other - em->hit_x_self;
                    if (d < 0) d = -d;
                    em->hit_dist[1] = d;
                    em->hit_pos[1].y_other = em->hit_y_other;
                    em->hit_pos[1].y_self = em->hit_y_self;
                    d = em->hit_y_other - em->hit_y_self;
                    if (d < 0) d = -d;
                    em->hit_dist[1] += d;
                }
            }
            if (em->hurt_idx[2]) {
                if (hit_range_ck(wk, em, &ab->box, &em->hurt_tbl[2][em->hurt_idx[2]]) == 1) {
                    wk->hit_parts += 4;
                    em->hit_pos[2].x_other = em->hit_x_other;
                    em->hit_pos[2].x_self = em->hit_x_self;
                    d = em->hit_x_other - em->hit_x_self;
                    if (d < 0) d = -d;
                    em->hit_dist[2] = d;
                    em->hit_pos[2].y_other = em->hit_y_other;
                    em->hit_pos[2].y_self = em->hit_y_self;
                    d = em->hit_y_other - em->hit_y_self;
                    if (d < 0) d = -d;
                    em->hit_dist[2] += d;
                }
            }
            if (wk->hit_parts) {
                em->hit_atk = ab;
                em->hit_from = wk;
            }
        }
    }
    if (_isdip(0, 6)) {
        wk->hit_parts += 1;
        em->unk_144 = 0;
        em->hit_atk = wk->atk_tbl + 1;
        em->hit_from = wk;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm", dist_init);

INCLUDE_ASM("asm/nonmatchings/dm", vs_no_hit_ck);

void hit_check_sub(PLW *p1, PLW *p2) {
    if (p1->unk_005 != 1 && p1->unk_005 != 3) {
        keep_p1[0] = p1->unk_005;
        keep_p1[1] = p1->unk_006;
        keep_p1[2] = p1->step;
        keep_p1[3] = p1->unk_142;
        keep_p1[4] = p1->frame->atk_idx;
    }
    if (p2->unk_005 != 1 && p2->unk_005 != 3) {
        keep_p2[0] = p2->unk_005;
        keep_p2[1] = p2->unk_006;
        keep_p2[2] = p2->step;
        keep_p2[3] = p2->unk_142;
        keep_p2[4] = p2->frame->atk_idx;
    }
}

void hit_checker(PLW *p1, PLW *p2) {
    hit_check_sub(p1, p2);
    if (p1->unk_000 == 1 && p2->unk_000 == 1) {
        if (p1->hit_atk) {
            if (p2->hit_atk) {
                dm_data_set(p1, p2);
                dm_data_set(p2, p1);
                gp_at_checker(p1, p2, keep_p2);
                gp_at_checker(p2, p1, keep_p1);
            } else {
                dm_data_set(p2, p1);
                gp_at_checker(p2, p1, keep_p1);
            }
        } else if (p2->hit_atk) {
            dm_data_set(p1, p2);
            gp_at_checker(p1, p2, keep_p2);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/dm", gp_at_checker);

INCLUDE_ASM("asm/nonmatchings/dm", gp_at_sub);

INCLUDE_ASM("asm/nonmatchings/dm", gp_dm_sub);

INCLUDE_ASM("asm/nonmatchings/dm", gp_fko_sub);

INCLUDE_ASM("asm/nonmatchings/dm", gp_at_calc);

INCLUDE_ASM("asm/nonmatchings/dm", gp_dm_calc);

INCLUDE_ASM("asm/nonmatchings/dm", gp_fko_calc);

INCLUDE_ASM("asm/nonmatchings/dm", judge_mark_add);

INCLUDE_ASM("asm/nonmatchings/dm", fko_mark_add);

void dm_data_set(PLW *atk, PLW *def) {
    atemi_ok_flag = 0;
    damage_set(atk, def);
    if (!atemi_ok_flag) {
        calc_main(atk, def);
        hs_timer_set(atk, def);
        shl_slow_ck(atk, def);
        shock_set(atk, def);
        hit_mark_set(def);
        hit_flag_set(atk, def);
        score_set(def);
    }
    sp_point_set(def);
}

INCLUDE_ASM("asm/nonmatchings/dm", score_set);

INCLUDE_ASM("asm/nonmatchings/dm", hit_mark_set);

void hit_mark_head(PLW *wk) {
    wk->hit_x_other = wk->hit_pos[0].x_other;
    wk->hit_x_self = wk->hit_pos[0].x_self;
    wk->hit_y_other = wk->hit_pos[0].y_other;
    wk->hit_y_self = wk->hit_pos[0].y_self;
    hit_mark_sub(wk);
}

void hit_mark_body(PLW *wk) {
    wk->hit_x_other = wk->hit_pos[1].x_other;
    wk->hit_x_self = wk->hit_pos[1].x_self;
    wk->hit_y_other = wk->hit_pos[1].y_other;
    wk->hit_y_self = wk->hit_pos[1].y_self;
    hit_mark_sub(wk);
}

void hit_mark_foot(PLW *wk) {
    wk->hit_x_other = wk->hit_pos[2].x_other;
    wk->hit_x_self = wk->hit_pos[2].x_self;
    wk->hit_y_other = wk->hit_pos[2].y_other;
    wk->hit_y_self = wk->hit_pos[2].y_self;
    hit_mark_sub(wk);
}

INCLUDE_ASM("asm/nonmatchings/dm", hit_mark_sub);

INCLUDE_ASM("asm/nonmatchings/dm", shl_slow_ck);

INCLUDE_ASM("asm/nonmatchings/dm", hit_flag_set);

INCLUDE_ASM("asm/nonmatchings/dm", no_guard_sub);

/* Hitstop (freeze frames) for both players from the attack entry. */
void hs_timer_set(PLW *atk, PLW *def) {
    s8 lv = def->hit_atk->hitstop_lv;
    u8 *t;
    u8 a, d;

    if (lv >= 0) {
        if (def->unk_187 != -1) {
            t = &hs_timer_tbl[lv * 4];
        } else {
            t = &hs_timer_tbl[lv * 4 + 2];
        }
        a = t[0];
        d = t[1];
        if (!def->unk_1A1) {
            atk->hitstop = a;
            def->hitstop = d;
        } else {
            if (a < 16) a = 16;
            if (d < 16) d = 16;
            atk->hitstop = a;
            def->hitstop = d;
        }
    } else {
        atk->hitstop = 0;
        def->hitstop = 0;
    }
    if (atk->unk_15A) {
        atk->hitstop /= 2;
        def->hitstop /= 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm", no_guard_set);

INCLUDE_ASM("asm/nonmatchings/dm", dm_calc_die);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_nml);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_head0);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_head1);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_head2);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_body0);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_body1);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_body2);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_sit0);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_sit1);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_sit2);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_tobi);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_down);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_vec);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_ashi);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_hbokki);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_seiou);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_bbokki);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_kihon);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_poison);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_guru);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_dkihon);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_fdown);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_pdown);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_edown);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_poidown);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_die);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_sleep);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_ne);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_kuzure);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_ranbu);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_land);

INCLUDE_ASM("asm/nonmatchings/dm", dm_set_h_back);

INCLUDE_ASM("asm/nonmatchings/dm", slow_time_set);

INCLUDE_ASM("asm/nonmatchings/dm", piyo_calc);

INCLUDE_ASM("asm/nonmatchings/dm", dm_cnt_calc);

INCLUDE_ASM("asm/nonmatchings/dm", damage_set);

INCLUDE_ASM("asm/nonmatchings/dm", grd_special);

INCLUDE_ASM("asm/nonmatchings/dm", auto_grd_time_set);

INCLUDE_ASM("asm/nonmatchings/dm", grd_enable_ck);

INCLUDE_ASM("asm/nonmatchings/dm", blocking_ok_ck);

INCLUDE_ASM("asm/nonmatchings/dm", blocking_set);

INCLUDE_ASM("asm/nonmatchings/dm", jd_ok_ck);

INCLUDE_ASM("asm/nonmatchings/dm", jd_set);

INCLUDE_ASM("asm/nonmatchings/dm", shock_set);

/* Damage formula: base from atck_level_tbl, combo scaling, groove/mode modifiers. */
void calc_main(PLW *atk, PLW *def) {
    PLW *src;
    ATKBOX *ab;

    ab = def->hit_atk;
    src = atk;
    if (!Sys->unk_13B && !Sys->unk_13E && !Sys->unk_032 && def->unk_144 >= 0) {
    vital_buff0[def->unk_548] = 0;
    dm_calc_flag = 1;
    dm_buff = 0;
    if (at_shl_ck(atk) == 1) src = atk->owner;
    {
        s16 lv = ab->level & 0x7F;
        s16 idx = (s16)(lv << 5) + src->unk_1DD;
        dm_buff = (s16)(u16)atck_level_tbl[idx] * 100;
    }
    if (ab->kind != 2 && dm_buff) {
        if (atk->unk_15A) {
            if (ab->kind == 0) {
                dm_buff = dm_buff * (10 - def->unk_184) / 10;
                if (dm_buff <= 100) dm_buff = 100;
            } else {
                dm_buff = dm_buff * (10 - def->unk_184) / 10;
                if (dm_buff <= 100) dm_buff = 100;
            }
        } else if (def->unk_184 > 5) {
            dm_buff = dm_buff * (24 - (def->unk_184 - 5)) / 24;
            if (dm_buff <= 100) dm_buff = 100;
        }
    }
    if (def->unk_15F) dm_buff = dm_buff * 120 / 100;
    switch (src->unk_1E9) {
    case -1:
    case 1:
    case 2:
        break;
    case 0:
        if (src->unk_1E2 >= 56) {
            if (src->unk_1E2 >= 112) {
                if (src->unk_1E2 == 168) {
                    dm_buff = dm_buff * 105 / 100;
                } else {
                    dm_buff = dm_buff * 102 / 100;
                }
            } else {
                dm_buff = dm_buff * 101 / 100;
            }
        }
        break;
    case 3:
        if (src->unk_208) dm_buff = dm_buff * 115 / 100;
        break;
    case 4:
        if (src->unk_208) dm_buff = dm_buff * 120 / 100;
        break;
    case 5:
        if (src->unk_208) {
            switch (ab->kind) {
            case 0:
                dm_buff = dm_buff * 135 / 100;
                break;
            case 1:
                dm_buff = dm_buff * 130 / 100;
                break;
            case 2:
                break;
            }
        }
        if (ab->kind == 2) dm_buff = dm_buff * 110 / 100;
        break;
    }
    if (dm_buff) {
        if (def->unk_1E9 == 5 && def->unk_208) {
            dm_buff -= (s16)(dm_buff / 8);
            if (dm_buff <= 100) dm_buff = 100;
        }
        atck_calc(src);
        def_calc(def);
        if (def->unk_187 == -1) kezuri_calc(src, ab);
    }
    vital_buff0[def->unk_548] = dm_buff;
    total_calc(def, ab);
    if (def->unk_144 < 0 && !def->unk_15E) calc_die_set(src, def);
    }
}

INCLUDE_ASM("asm/nonmatchings/dm", kezuri_calc);

INCLUDE_ASM("asm/nonmatchings/dm", def_calc);

INCLUDE_ASM("asm/nonmatchings/dm", atck_calc);

INCLUDE_ASM("asm/nonmatchings/dm", total_calc);

INCLUDE_ASM("asm/nonmatchings/dm", calc_die_set);

INCLUDE_ASM("asm/nonmatchings/dm", sp_point_set);

INCLUDE_ASM("asm/nonmatchings/dm", damage_point_set);

INCLUDE_ASM("asm/nonmatchings/dm", provoke_gauge_up);

INCLUDE_ASM("asm/nonmatchings/dm", super_calc);

INCLUDE_ASM("asm/nonmatchings/dm", super_add);

INCLUDE_ASM("asm/nonmatchings/dm", oshi_move);

INCLUDE_ASM("asm/nonmatchings/dm", pshl_pshl_check);

INCLUDE_ASM("asm/nonmatchings/dm", pshl_vs_sub);

INCLUDE_ASM("asm/nonmatchings/dm", pshl_damage);

INCLUDE_ASM("asm/nonmatchings/dm", pshl_pl_check);

INCLUDE_ASM("asm/nonmatchings/dm", pshl_pl_hit);

INCLUDE_ASM("asm/nonmatchings/dm", oshi_check);

INCLUDE_ASM("asm/nonmatchings/dm", kabe_oshi_set);

INCLUDE_ASM("asm/nonmatchings/dm", oshi_set);

/* Box overlap test; also records both boxes' world positions on wk2 (hit_x_other etc.). */
s32 hit_range_ck(PLW *wk1, PLW *wk2, HITBOX *b1, HITBOX *b2) {
    s16 x1, x2, p1, p2, d;

    x1 = b1->x;
    if (wk1->dir) x1 = -x1;
    x2 = b2->x;
    if (wk2->dir) x2 = -x2;
    p1 = x1 + wk1->pos_x;
    p2 = x2 + wk2->pos_x;
    wk2->hit_x_other = p1;
    wk2->hit_x_self = p2;
    d = p2 - p1;
    if (d < 0) d = -d;
    if ((u16)(b1->w + b2->w) >= (u16)d) {
        p1 = b1->y + wk1->pos_y;
        p2 = b2->y + wk2->pos_y;
        wk2->hit_y_other = p1;
        wk2->hit_y_self = p2;
        d = p2 - p1;
        if (d < 0) d = -d;
        if ((u16)(b1->h + b2->h) >= (u16)d) return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/dm", hit_range_ck2);

s32 at_shl_ck(PLW *wk) {
    return wk->unk_003 != 0xFF;
}

INCLUDE_ASM("asm/nonmatchings/dm", dm_die_ck);
