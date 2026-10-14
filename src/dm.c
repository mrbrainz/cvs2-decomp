#include "common.h"
#include "plw.h"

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

INCLUDE_ASM("asm/nonmatchings/dm", hit_check_sub);

INCLUDE_ASM("asm/nonmatchings/dm", hit_checker);

INCLUDE_ASM("asm/nonmatchings/dm", gp_at_checker);

INCLUDE_ASM("asm/nonmatchings/dm", gp_at_sub);

INCLUDE_ASM("asm/nonmatchings/dm", gp_dm_sub);

INCLUDE_ASM("asm/nonmatchings/dm", gp_fko_sub);

INCLUDE_ASM("asm/nonmatchings/dm", gp_at_calc);

INCLUDE_ASM("asm/nonmatchings/dm", gp_dm_calc);

INCLUDE_ASM("asm/nonmatchings/dm", gp_fko_calc);

INCLUDE_ASM("asm/nonmatchings/dm", judge_mark_add);

INCLUDE_ASM("asm/nonmatchings/dm", fko_mark_add);

INCLUDE_ASM("asm/nonmatchings/dm", dm_data_set);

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

INCLUDE_ASM("asm/nonmatchings/dm", hs_timer_set);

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

INCLUDE_ASM("asm/nonmatchings/dm", calc_main);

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
