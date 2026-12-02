#ifndef PLW_H
#define PLW_H
#include "common.h"
#include "groove.h"
#include "input.h"
#include "states.h"
#include "anim.h"
#include "chars.h"
#include "sp_ids.h"

/* Collision box, 8 bytes: centre offset from PLW.pos and half-extents.
 * Evidence: hit_range_ck (0x14D510) overlap test |dx| <= w1+w2, |dy| <= h1+h2. Names UNVERIFIED. */
typedef struct HITBOX {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 w;
    /* 0x6 */ s16 h;
} HITBOX;

/* Contact positions saved per hurtbox part (copies of PLW.hit_x_other etc.). */
typedef struct HITPOS {
    /* 0x0 */ u16 x_other;
    /* 0x2 */ u16 y_other;
    /* 0x4 */ u16 x_self;
    /* 0x6 */ u16 y_self;
} HITPOS;

/* Attack box entry, 32 bytes (PLW.atk_tbl[frame->atk_idx]). PARTIAL. */
typedef struct ATKBOX {
    /* 0x00 */ HITBOX box;     /* passed to hit_range_ck as the attacker's box (pl_ck_sub) */
    /* 0x08 */ u8 level;       /* calc_main: & 0x7F = row of atck_level_tbl (32 bytes per row) */
    /* 0x09 */ s8 unk_09;      /* damage_set: copied to defender +0x188 */
    /* 0x0A */ s8 unk_0A;      /* damage_set: copied to defender +0x18B */
    /* 0x0B */ u8 unk_0B[2];
    /* 0x0D */ s8 dm_kind;     /* dm_set_kihon etc.: copied to defender +0x187 (reaction type); dm_set_nml: 0/1/2 head/body variant */
    /* 0x0E */ u8 unk_0E;      /* pl_ck_sub: compared with defender PLW+0x19D (skip if equal, unless at_shl_ck) */
    /* 0x0F */ s8 unk_0F;      /* damage_set: != -1 => pl_hit_tbl_sd(def, unk_0F) (sound?) */
    /* 0x10 */ s8 hitstop_lv;  /* hs_timer_set: row of hs_timer_tbl; < 0 = no hitstop */
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ s8 unk_12;      /* kezuri_calc: 0 = no chip damage; else chip = damage / 8 (min 100) */
    /* 0x13 */ s8 kind;        /* calc_main: 0/1/2; 2 = no combo scaling (+ K-groove 110%); UNVERIFIED meaning */
    /* 0x14 */ s8 unk_14;      /* hit_mark_sub: >= 0 => hit/guard spark effect */
    /* 0x15 */ s8 unk_15;      /* damage_set: bit 0 selects between counter variants */
    /* 0x16 */ u8 unk_16[2];
    /* 0x18 */ s8 unk_18;      /* grd_enable_ck: non-zero => auto-guard / frame-attr 0,3 guard impossible */
    /* 0x19 */ s8 unk_19;      /* damage_set: copied to defender +0x1CE */
    /* 0x1A */ s8 grd_at;      /* damage_set: guard-crush value; 0 = use level & 0x7F, < 0 = none */
    /* 0x1B */ s8 shake;       /* hit_mark_sub: >= 0 => cam_shake_set(shake) */
    /* 0x1C */ s8 unk_1C;      /* damage_set: copied to defender +0x1B0 */
    /* 0x1D */ u8 unk_1D[2];
    /* 0x1F */ s8 unk_1F;      /* pl_ck_sub: compared with defender PLW+0x183 */
} ATKBOX;

/* Per-frame animation data pointed to by PLW.frame. PARTIAL. */
typedef struct PL_FRAME {
    /* 0x00 */ s8 time;        /* frames to show (char_set3 -> PLW+0xB2, pl_char_move counts down) */
    /* 0x01 */ u8 flags;       /* -> PLW+0xB3. 0x80: next record is a jump (u32 offset from anim base); 0x40: terminal frame (held) */
    /* 0x02 */ s8 unk_02;      /* -> PLW+0xB1 */
    /* 0x03 */ s8 unk_03;      /* -> PLW+0xB0 */
    /* 0x04 */ s16 sprite;     /* -> PLW+0xB4; sequential per animation (UNVERIFIED: sprite/cell id) */
    /* 0x06 */ s16 sound;      /* != -1 => pl_chr_tbl_sd (char_set3) */
    /* 0x08 */ u8 hurt_set;    /* PLW.hurt_idx = hurt_sets + hurt_set * 8 (char_set3) */
    /* 0x09 */ u8 atk_idx;     /* index into PLW.atk_tbl; 0 = no active attack box (pl_ck_sub) */
    /* 0x0A */ u8 unk_0A;      /* PLW+0x3A4 = PLW+0x3A8 + unk_0A * 4 (char_set3) */
    /* 0x0B */ u8 unk_0B[2];
    /* 0x0D */ s8 unk_0D;      /* guard/defense attribute: -1 not hittable, 0..3 guard rules (grd_enable_ck), 4..18 counters (damage_set) */
    /* 0x0E */ u8 unk_0E;      /* -> PLW+0xB6 */
    /* 0x0F */ u8 unk_0F[3];
    /* 0x12 */ u8 eff_no;      /* != 0 => attached effect animation: efctNN/free*_char_set call ef_char_set(ef, anim + hdr[3], eff_no) */
    /* 0x13 */ u8 unk_13;
} PL_FRAME;                    /* 20 bytes: pl_char_move advances PLW.frame by 0x14 */

/* Per-player-slot character data descriptor (pl_table_bin 0x481700, 64 bytes per slot; PLW.cd).
 * Filled by load_tex_player (0x1407B0) from the files load_player (0x199140) reads. PARTIAL. */
typedef struct CHAR_DATA {
    /* 0x00 */ u8 *unk_00[4];  /* texture/palette pack pointers (load_tex_player) */
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 *anim;       /* animation file (pl_tbl_tbl[char]) loaded at slot base + 0x150000 */
    /* 0x18 */ u8 *hit;        /* hitbox file (pl_hit_tbl[char]) at slot base + 0x15A000 */
    /* 0x1C */ u8 *em;         /* CPU AI file (em_tbl_tbl[char]) at slot base + 0x167000 */
    /* 0x20 */ u8 *unk_20[4];  /* copied to PLW+0x4B4..0x4C0 (pl_type_set) */
    /* 0x30 */ u8 unk_30[0x10];
} CHAR_DATA;

/* Player work struct. Layout is PARTIAL; see NOTES.md "PLW evidence log".
 * Unknown regions are padding; field names marked UNVERIFIED are guesses. */
typedef struct PLW {
    /* @fields PLW size=0x5D0 */
    /* 0x000 */ s8 work_status; /* work lifecycle status: 0 inactive, 1 active (pl_type_set, pl_ck_sub, hit_checker, pshl_*_check), 2 hit/dying (pshl_damage, pshl_pl_hit) */
    /* 0x001 */ s8 char_id; /* character id (= chr_id, load_player); index into pl_piyo_ctr_tbl (damage_set) */
    /* 0x002 */ s8 disp_on; /* display/visibility enable: non-zero enables Player/Work/Hitck_trans, draw_work_model, cptrans_*, plt_move, pshl_pl_check */
    /* 0x003 */ u8 chain_id; /* work/hitck chain index set by Pull_work/Pull_hitck, unlinked by Push_work/Push_hitck; 0xFF on players (at_shl_ck, draw_work_stack) */
    /* 0x004 */ s8 routine_0; /* top-level routine index (0 init, 1 active/move, 2 die, 3 erase across players, shells, effects, UI) */
    /* 0x005 */ s8 routine_1; /* level-1 routine index; players dispatch pl_move_tbl[routine_1] (0 free, 1 damage/guard, 2 throw, 4/5 win, 6 sleep) */
    /* 0x006 */ s8 routine_2; /* level-2 routine/action index; players dispatch pl_move0_tbl[routine_2] (0 stand, 1 sit, 2 walk, 3 air, 4 turn, 5 atck, 7 sp, 8 super) */
    /* 0x007 */ s8 step; /* sub-state index, pl22_win switches on it */
    /* 0x008 */ s8 unk_008[0x8];
    /* 0x010 */ void (*move)(struct PLW *); /* move routine: *_set spawners store the per-frame routine (efct*_move, pls*_move, pshl*_move) right after Pull_work; UNVERIFIED */
    /* 0x014 */ struct PLW *link; /* link to a partner work: efct/free14 spawners store the parent wk in the child; pl05 sp12/sp22/sp84 wait for it to clear (== 0); UNVERIFIED */
    /* 0x018 */ struct PLW *owner; /* calc_main: damage source when at_shl_ck(wk) (projectile's owner) */
    /* 0x01C */ s16 timer; /* generic countdown (402 uses: x = timer - 1; timer = x; if x == 0) in pl, pls and dm files; dm03/dm06 compare with Sys+0xE; UNVERIFIED */
    /* 0x01E */ s16 timer2; /* second countdown (set 0x1E/0x30, decremented like timer); UNVERIFIED */
    /* 0x020 */ s8 unk_020; /* overloaded per-work/state param0: spawn type/anim arg (pls*, efct*, bat, fx), intro/win/throw variant (pl*), u1 (ad_*) */
    /* 0x021 */ s8 unk_021; /* overloaded per-work/state param1: spawn arg2 (pshl*, pls*, fx), sub-state/flag (pl17/22/24/2f), slot (efct07), time tbl idx (ad_*) */
    /* 0x022 */ s8 unk_022; /* overloaded per-work/state scratch: walk/jump dir (pl_266FC0), cached frame->eff_no (efct*), countdown (efct08), model id (ad_*) */
    /* 0x023 */ s8 unk_023; /* overloaded per-work/state param3: hit part (fx_holes), slot (efct13), rot/pos/scale tbl idx (ad_*) */
    /* 0x024 */ s8 obj_prio; /* transfer stack priority bucket (0..7): indexes Trans_stk_ptr (push_stack) and sys_obj_prio Z-depth (cptrans_*) */
    /* 0x025 */ s8 pal_id; /* player palette/color id: 0..7 standard (cd+pal*0xC0), >7 custom edit color/name (plt_chg, plt_sub_reset, draw_playe_name); reused on non-player works */
    /* 0x026 */ s8 blend_src; /* source translucent blend mode passed to cpSetTrnslMode(blend_src, blend_dst) in cptrans_bdogef (e.g. 1 ONE, 4 SRCALPHA) */
    /* 0x027 */ s8 blend_dst; /* destination translucent blend mode passed to cpSetTrnslMode(blend_src, blend_dst) in cptrans_bdogef (e.g. 0 ZERO, 1 ONE, 5 INVSRCALPHA) */
    /* 0x028 */ s32 disp_flags; /* display flag word: continue.c sets 0x40421 on the fade_screen work; dm03/06/08 clear 0xE, set 0x4000; pls05/08 set 0x20; UNVERIFIED */
    /* 0x02C */ void *model; /* 3D model_work entry pointer drawn by draw_work_model_sub/exec and cptrans_effect */
    /* 0x030 */ union {
        f32 pos3d_x; /* 3D/screen float X position: draw_work_model_sub (0x13D500) flmatSetTrans/billboard, draw_work_sprite_sub (0x13EFC0) */
        struct {
            /* 0x030 */ s32 pos3d_x_bits; /* raw-word view of pos3d_x (s32 stores of float bits) */
        };
    };
    /* 0x034 */ union {
        f32 pos3d_y; /* 3D/screen float Y position: draw_work_model_sub (0x13D500) flmatSetTrans/billboard, draw_work_sprite_sub (0x13EFC0) */
        struct {
            /* 0x034 */ s32 pos3d_y_bits; /* raw-word view of pos3d_y (s32 stores of float bits) */
        };
    };
    /* 0x038 */ union {
        f32 pos3d_z; /* 3D/screen float Z position: draw_work_model_sub (0x13D500), draw_work_sprite_sub/board_sub*, Z-sort key in draw_work_model (0x178E60) */
        struct {
            /* 0x038 */ s32 pos3d_z_bits; /* raw-word view of pos3d_z (s32 stores of float bits) */
        };
    };
    /* 0x03C */ union {
        s32 pos_fx_x; /* 16.16 fixed-point x: movers do pos_fx_x += vel_x each frame (27x), dm/pls snapshot it into acc_x; UNVERIFIED */
        struct {
            /* 0x03C */ s16 pos_x_frac; /* low half of pos_fx_x (cleared to 0 on spawn) */
            /* 0x03E */ s16 pos_x; /* hit_range_ck adds box x offset */
        };
    };
    /* 0x040 */ union {
        s32 pos_fx_y; /* 16.16 fixed-point y: pos_fx_y += vel_y (10x), += 0x2000; UNVERIFIED */
        struct {
            /* 0x040 */ s16 pos_y_frac; /* low half of pos_fx_y */
            /* 0x042 */ s16 pos_y; /* hit_range_ck adds box y offset */
        };
    };
    /* 0x044 */ s8 unk_044[0x2];
    /* 0x046 */ s16 unk_046; /* high s16 of 3rd word in 12-byte pos_fx copy (0x3C..0x47, twin of pos_x/pos_y); 7 efct/pls spawners do -= 4, unread on PS2 */
    /* 0x048 */ union {
        f32 scale_x; /* X scale factor: draw_work_model_sub (0x13D500) flmatMakeScale (disp_flags & 0x10), cptrans_player/bdogef/effect, draw_work_sprite_sub */
        struct {
            /* 0x048 */ s32 scale_x_bits; /* raw-word view of scale_x (s32 stores of float bits) */
        };
    };
    /* 0x04C */ union {
        f32 scale_y; /* Y scale factor: draw_work_model_sub (0x13D500) flmatMakeScale (disp_flags & 0x10), cptrans_player/bdogef/effect, draw_work_sprite_sub */
        struct {
            /* 0x04C */ s32 scale_y_bits; /* raw-word view of scale_y (s32 stores of float bits) */
        };
    };
    /* 0x050 */ union {
        f32 scale_z; /* Z scale factor: draw_work_model_sub (0x13D500) flmatMakeScale (disp_flags & 0x10) */
        struct {
            /* 0x050 */ s32 scale_z_bits; /* raw-word view of scale_z (s32 stores of float bits) */
        };
    };
    /* 0x054 */ union {
        f32 unk_054; /* float X velocity / per-frame delta for pos3d_x (dm09_pos_add 0x16D910, dm02/adj/ge/sel/st05); sometimes reused as scratch/delta */
        struct {
            /* 0x054 */ s32 unk_054_bits; /* raw-word view: integer stores of float bit patterns (0x3F800000 = 1.0f) compile as sw, keep them here */
        };
    };
    /* 0x058 */ union {
        f32 unk_058; /* float Y velocity / per-frame delta for pos3d_y (dm09_pos_add 0x16D910, dm02/adj/ge/sel/st05); sometimes reused as scratch/delta */
        struct {
            /* 0x058 */ s32 unk_058_bits; /* raw-word view: integer stores of float bit patterns (0x3F800000 = 1.0f) compile as sw, keep them here */
        };
    };
    /* 0x05C */ union {
        f32 unk_05C; /* float Z velocity / per-frame delta for pos3d_z (dm09_pos_add 0x16D910, dm02/adj/ge/sel/st05); sometimes reused as scratch/delta */
        struct {
            /* 0x05C */ s32 unk_05C_bits; /* raw-word view of unk_05C (s32 stores of float bits) */
        };
    };
    /* 0x060 */ union {
        f32 alpha; /* fade value: pls05/08/0a subtract 1/30, 1/16, 0.1 per frame next to timer; pls1b = 0.4 * parent; UNVERIFIED */
        struct {
            /* 0x060 */ s32 alpha_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x064 */ union {
        f32 color_r; /* RGB red float 0.0-1.0 (disp_flags & 0x400): draw_work_model_fade (0x13DA20), cptrans_sub (0x13DF90), draw_work_board_sub* (0x13F5C0) */
        struct {
            /* 0x064 */ s32 color_r_bits; /* raw-word view of color_r (s32 stores of float bits) */
        };
    };
    /* 0x068 */ union {
        f32 color_g; /* RGB green float 0.0-1.0 (disp_flags & 0x400): draw_work_model_fade (0x13DA20), cptrans_sub (0x13DF90), draw_work_board_sub* (0x13F5C0) */
        struct {
            /* 0x068 */ s32 color_g_bits; /* raw-word view of color_g (s32 stores of float bits) */
        };
    };
    /* 0x06C */ union {
        f32 color_b; /* RGB blue float 0.0-1.0 (disp_flags & 0x400): draw_work_model_fade (0x13DA20), cptrans_sub (0x13DF90), draw_work_board_sub* (0x13F5C0) */
        struct {
            /* 0x06C */ s32 color_b_bits; /* raw-word view of color_b (s32 stores of float bits) */
        };
    };
    /* 0x070 */ union {
        f32 unk_070; /* multi-role f32[3] work vector [0]: float accel (dm09_pos_add 0x16D910), rot_x vel (sel/adj/st05), base/target pos, or alpha step */
        struct {
            /* 0x070 */ s32 unk_070_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x074 */ union {
        f32 unk_074; /* multi-role f32[3] work vector [1]: float accel (dm09_pos_add 0x16D910), rot_y vel (sel/adj/st05), base/target pos, or RGB G */
        struct {
            /* 0x074 */ s32 unk_074_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x078 */ union {
        f32 unk_078; /* multi-role f32[3] work vector [2]: float accel (dm09_pos_add 0x16D910), rot_z vel (sel/st05/tk), base/target pos, or RGB B */
        struct {
            /* 0x078 */ s32 unk_078_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x07C */ union {
        f32 rot_x; /* 3D X rotation in degrees: draw_work_model_sub (0x13D500) flmatRotXYZ33 & cptrans_effect (0x13E2D0) flmatRotX33 (disp_flags & 2) */
        struct {
            /* 0x07C */ s32 rot_x_bits; /* raw-word view of rot_x (s32 stores of float bits) */
        };
    };
    /* 0x080 */ union {
        f32 rot_y; /* 3D Y rotation in degrees: draw_work_model_sub (0x13D500) flmatRotXYZ33 & cptrans_effect (0x13E2D0) flmatRotY33 (disp_flags & 4) */
        struct {
            /* 0x080 */ s32 rot_y_bits; /* raw-word view of rot_y (s32 stores of float bits) */
        };
    };
    /* 0x084 */ union {
        f32 rot_z; /* 3D Z rotation in degrees: draw_work_model_sub (0x13D500) flmatRotXYZ33 (disp_flags & 8), sel_item*_rot, st02_car_ang */
        struct {
            /* 0x084 */ s32 rot_z_bits; /* raw-word view of rot_z (s32 stores of float bits) */
        };
    };
    /* 0x088 */ s16 model_id; /* model index into model+0x1C table (draw_work_model_sub, cptrans_effect) or Sprite_trans_tbl (draw_work_sprite_sub) */
    /* 0x08A */ s8 unk_08A[0x1];
    /* 0x08B */ s8 sort_prio; /* render-stack sort key in WorkStackSort (0x2D8990): descending s8, lower draws in front */
    /* 0x08C */ s8 pl_slot; /* owner player slot 0/1 (copied from slot in pl_type_set, selects pl_mt bank in cptrans_bdogef; reused as menu/dialog id in tk_306FE0) */
    /* 0x08D */ s8 unk_08D[0x1];
    /* 0x08E */ s8 is_square; /* hi-res/square sprite X-scale flag from pl_square_tbl (pl_type_set): 0 => 2x X scale, non-zero => 1x X scale (cptrans_player/bdogef) */
    /* 0x08F */ s8 unk_08F; /* generic per-work scratch byte (countdown in pshl/dm03/dm09, radius in pshl26, panel idx in ge, flag in pl24) */
    /* 0x090 */ s32 vel_x; /* x velocity, 16.16 (pos_fx_x += vel_x); dm_rate_set: dm_vector_tbl[.][0], negated when unk_185 == 0; UNVERIFIED */
    /* 0x094 */ s32 vel_y; /* y velocity, 16.16 (pos_fx_y += vel_y; launches 0x40000-0x70000); dm_rate_set: dm_vector_tbl[.][2]; UNVERIFIED */
    /* 0x098 */ s32 acc_x; /* x acceleration, 16.16 (vel_x += acc_x); dm_rate_set: dm_vector_tbl[.][1], negated with vel_x; UNVERIFIED */
    /* 0x09C */ s32 acc_y; /* y acceleration, 16.16 (vel_y += acc_y; gravity -0x4000..-0x8000); dm_rate_set: dm_vector_tbl[.][3]; UNVERIFIED */
    /* 0x0A0 */ CHAR_DATA *cd; /* &pl_table_bin[slot] (load_player, pl_local_work_init) */
    /* 0x0A4 */ s8 dir; /* non-zero mirrors box x offset (hit_range_ck); set from opp_dir (pl22_win0) */
    /* 0x0A5 */ s8 unk_0A5[0x1];
    /* 0x0A6 */ s16 disp_prio; /* pls0f/10/11 shells copy it from the parent PLW next to dir (draw priority/layer?); UNVERIFIED */
    /* 0x0A8 */ s8 unk_0A8[0x4];
    /* 0x0AC */ s16 ang_z; /* 16-bit Z rotation angle (65536 = 360 deg) passed to flmatRotZ33 in cptrans_sub/cptrans_effect */
    /* 0x0AE */ s8 unk_0AE[0x1];
    /* 0x0AF */ s8 side; /* combat/collision side 0=P1 1=P2 (from slot in pl_type_set, inherited/reflected by shells; indexes hit_keeper/auto_grd_timer/vit_rcv_timer) */
    /* 0x0B0 */ s8 frm_03; /* char_set3: frame->unk_03 */
    /* 0x0B1 */ s8 frm_02; /* char_set3: frame->unk_02 */
    /* 0x0B2 */ s8 frm_time; /* char_set3: frame->time; pl_char_move decrements, advances on 0 */
    /* 0x0B3 */ u8 frm_flags; /* char_set3: frame->flags; 0xFF when the animation ended (pl_char_move) */
    /* 0x0B4 */ s16 frm_sprite; /* char_set3: frame->sprite */
    /* 0x0B6 */ u8 frm_0E; /* char_set3: frame->unk_0E */
    /* 0x0B7 */ s8 unk_0B7[0x1];
    /* 0x0B8 */ PL_FRAME *frame; /* current animation frame data */
    /* 0x0BC */ s8 unk_0BC[0x84];
    /* 0x140 */ s8 invuln_flag; /* invulnerability flag (non-zero blocks hits in vs_no_hit_ck 0x146780 and throws in catch_check 0x296290; cleared manually) */
    /* 0x141 */ s8 invuln_timer; /* invulnerability countdown timer (blocks hits/throws while != 0; decremented in timer_dec_sub 0x268130; sp6_muteki_tbl in pl2f) */
    /* 0x142 */ u8 strength; /* hit_check_sub: snapshotted into keep_p[3] */
    /* 0x143 */ u8 hit_parts; /* pl_ck_sub (attacker): +1 head, +2 body, +4 foot hurtbox touched */
    /* 0x144 */ s16 vital; /* pl_ck_sub: cleared on defender in the _isdip(0,6) debug hit; calc_main: < 0 => KO (vital? UNVERIFIED) */
    /* 0x146 */ s16 unk_146; /* set equal to vital at init (pl_266FC0) and -1 in calc_die_set (0x14BCE0); write-only on players; hit counter in pshl26_04_mov (0x2B3520) */
    /* 0x148 */ s16 vital_max; /* def_calc: max of unk_144 (vital max? guts thresholds 15%/30%) */
    /* 0x14A */ s8 unk_14A[0x1];
    /* 0x14B */ s8 poison_flag; /* set to 1 by dm_set_poison (0x148040), cleared on recovery; pshl11_02 disables hits while opponent has it set */
    /* 0x14C */ u8 no_atk_flag; /* disables attacker hit detection when non-zero (pl_ck_sub 0x1463A0, pshl_pl_check 0x14CFB0; set by pshl_damage/pshl_pl_hit and multi-hit moves) */
    /* 0x14D */ s8 hitstop; /* hs_timer_set: freeze frames from hs_timer_tbl (both players) */
    /* 0x14E */ s8 hitstop2; /* secondary hitstop/freeze timer paired with hitstop 0x14D (pl_move0 0x268620 hs_char_move2; parry, JD, guard cancel, counters) */
    /* 0x14F */ s8 unk_14F[0x4];
    /* 0x153 */ s8 hit_flag; /* attacker contact result: 0 none, 1 hit (damage_set 0x148620), -1 guard/JD (hit_flag_set 0x147620), -2 parry/clash, -3 persistent clash */
    /* 0x154 */ s8 unk_154[0x1];
    /* 0x155 */ s8 shl_kaesi_ok; /* shell flag: 1 = reflectable by Athena pl17_kaesi_set (damage_set 0x148620 case 6) */
    /* 0x156 */ s8 shl_golf_ok; /* shell flag: 1 = reflectable by Yamazaki pl23_golf_set (damage_set 0x148620 case 11) */
    /* 0x157 */ s8 air_flag; /* airborne flag: 0 grounded, 1 airborne (jump/dash/air move), -1 airborne hit/launch state (pl_ck_sub 0x1463A0, grd_enable_ck 0x149570) */
    /* 0x158 */ s8 unk_158[0x1];
    /* 0x159 */ s8 jump_type; /* jump type: -1 small jump (pl_mv030 0x269A90; blocks air guard/parry/JD), 0 normal, 1 super/running jump (sjump_check, rate_run1) */
    /* 0x15A */ s16 oricom_timer; /* A-groove custom combo (oricom) timer (pl_mv0F2 0x26C7A0 copies sp_gauge; timer_dec_sub 0x268130 drains 1/3f; copied to shells) */
    /* 0x15C */ u8 ratio; /* character ratio 0..3 = Ratio 1..4 (vital_max in pl_type_set 0x272A10, damage in atck_calc 0x14B5A0, ratio_bonus in sign.c) */
    /* 0x15D */ s8 ignore_def_attr; /* attacker flag: non-zero bypasses defender frame->unk_0D == -1 check in pl_ck_sub (0x1463A0); used by post-catch followups */
    /* 0x15E */ s8 catch_state; /* throw/catch state: 0 none, 1 thrower, -1 thrown (catch_set/catch_out; gates pl_ck_sub 0x1463A0, oshi_check, player_move_main 0x2672B0) */
    /* 0x15F */ s8 counter_hit; /* calc_main: defender non-zero => damage x120/100 (counter hit?) */
    /* 0x160 */ HITBOX *hurt_tbl[3]; /* hurtbox tables: [0] head, [1] body, [2] foot (pl_ck_sub, hit_mark_*) */
    /* 0x16C */ HITBOX *box_tbl3; /* pl_type_set: 4th box table of the hit file (meaning unknown; hurt set byte 3?) */
    /* 0x170 */ ATKBOX *atk_tbl; /* attack box table, 32-byte entries, indexed by frame->atk_idx */
    /* 0x174 */ u8 *hurt_sets; /* pl_type_set: hit file 8-byte hurt sets; hurt_idx = hurt_sets + frame->hurt_set * 8 */
    /* 0x178 */ u8 *hurt_idx; /* current frame's index into hurt_tbl[0..2]; 0 = part absent */
    /* 0x17C */ s8 unk_17C[0x7];
    /* 0x183 */ u8 juggle_cnt; /* juggle hit count: incremented in dm_down*, gated vs ab->unk_1F in pl_ck_sub, cleared on getup/reset */
    /* 0x184 */ u8 combo_cnt; /* calc_main: defender combo scaling input (hit count?) */
    /* 0x185 */ u8 hit_dir; /* hit/knockback direction (shock_set): 0 negates pushback/launch/shake x in hit_back_sub/dm_rate_set/pl_dm_init1 */
    /* 0x186 */ s8 unk_186[0x1];
    /* 0x187 */ s8 dm_kind; /* defender damage reaction kind: -1 = guarded, 0..0x31 = damage_tbl anim index (from ATKBOX.dm_kind) */
    /* 0x188 */ s8 hb_kind; /* hitstun/blockstun pushback kind (= ATKBOX+0x09, adjusted in dm_set_h_back): indexes hit_back_kind in hit_back_sub */
    /* 0x189 */ s8 unk_189[0x2];
    /* 0x18B */ s8 bound_kind; /* launch/bounce vector kind (= ATKBOX+0x0A): indexes dm_bound_tbl (dm_rate_set) and dm_down0_tbl (dm_down0) */
    /* 0x18C */ s8 unk_18C[0x2];
    /* 0x18E */ s8 guard_flag; /* guard flag: 1 on guarded hit (damage_set), 0 on hit/guard-crush/throw; checked in calc_die_set/dm_calc_die/pshl_pl_hit */
    /* 0x18F */ s8 unk_18F; /* set to 1 in catch_out/catch_out2, cleared on hit/exit/pl0b_nage03; no readers found (thrown flag?) */
    /* 0x190 */ s8 unk_190[0x4];
    /* 0x194 */ s8 shl_hit; /* projectile/shell contact state: owner +1/+2 hit or -1/-2 guard (cancel gates), def -1/-2 (suppresses corner pushback in pl_range_ck) */
    /* 0x195 */ s8 elem_kind; /* elemental hit visual kind: 0 none, 1 fire, 2 psycho, 3 elec, 4 poison (fire_set..poison_set, read by ef_fire_mov) */
    /* 0x196 */ s8 unk_196[0x4];
    /* 0x19A */ u8 dizzy_flag; /* dizzy pending flag: set to 1 by piyo_calc, forces knockdown/blocks recovery and triggers dizzy state (pl_dm45/ef_piyo_set) */
    /* 0x19B */ s8 unk_19B[0x2];
    /* 0x19D */ u8 hit_id; /* last non-shell ATKBOX+0x0E hit id (damage_set): prevents same-attack re-hit in pl_ck_sub, cleared by hit_type_clr */
    /* 0x19E */ s8 unk_19E[0x3];
    /* 0x1A1 */ u8 guard_crush; /* guard crush active flag: set to 1 when guard_bar < 0 (damage_set); triggers ef_gcrush_set, >=16f hitstop, sign_control bonus */
    /* 0x1A2 */ s8 gcrush_timer; /* guard crush stagger timer: set to 60 in dm_grd_piyo/pl_dm24, decremented in timer_dec_sub (clears guard_crush at 0) */
    /* 0x1A3 */ s8 unk_1A3[0x1];
    /* 0x1A4 */ s8 super_freeze; /* super freeze flag per docs/mechanics.md (sp_gauge_sub 0x271D60 skips on own/opp 0x1A4; player_move 0x193DF8 clears it for both players); 267 src uses e.g. game_move_sub (0x193D90), pl00_sp41 (0x1C4870); read as u8 in drafts; UNVERIFIED name */
    /* 0x1A5 */ s8 reversal_flag; /* reversal triggered flag: set to 1 when special/super/escape fires during reversal_timer (pl_sp_ok/pl_escape_set); sign_control REVERSAL bonus */
    /* 0x1A6 */ s8 reversal_timer; /* reversal window timer: set to 1 in move1_exit_set/pl_move1_exit, decremented in timer_dec_sub; enables reversal special/super/escape */
    /* 0x1A7 */ s8 guard_delay; /* damage_set: set to 120 on hit ; timer_dec_sub: guard bar regen delay (0x1A9 regen only at 0) */
    /* 0x1A8 */ s8 unk_1A8[0x1];
    /* 0x1A9 */ s8 guard_bar; /* damage_set: guard bar? reduced by guard-crush value; < 0 => crush ; guard bar current; max 0x1A8 = 48 (P 38, K 43, gc_init 0x267990); +1 per 0x1AA tick (gc_ctr_set) */
    /* 0x1AA */ s8 unk_1AA[0x4];
    /* 0x1AE */ u8 chain_flag; /* chain-combo cancel active flag (set on pl_touroku in pl_mv033/pl_mv05): blocks dizzy, halves guard damage, skips cancel_time_set */
    /* 0x1AF */ u8 atck_flag; /* attack-active flag: set on normal/special/super/GC start, cleared on recovery; checked with frame_attr[3]>=0 for counter_hit and proximity guard */
    /* 0x1B0 */ s8 down_timer; /* knockdown ground-lie timer (= ATKBOX+0x1C, +8 in pl_dm43/pl_dm71, +15 tactical recovery): counted down in pl_dm44 before getup */
    /* 0x1B1 */ s8 unk_1B1[0x2];
    /* 0x1B3 */ s8 hb_step; /* hit_back_sub: index into the hit_back_tbl list (stun frame counter) */
    /* 0x1B4 */ s8 unk_1B4[0x2];
    /* 0x1B6 */ u8 opp_dir; /* dm guard checks: dir == opp_dir means facing the opponent; pl_lever_set swaps lever2 L/R when != 0; direction toward opponent, UNVERIFIED */
    /* 0x1B7 */ u8 crouch; /* crouching state flag: 0 standing, 1 crouching (hit/guard anims, ef_blocking_set, pl_sit_set/pl_stand_set) */
    /* 0x1B8 */ u8 unk_1B8; /* incremented per hit_mark_set call, cleared in pl_type_set; no readers found */
    /* 0x1B9 */ s8 unk_1B9[0x15];
    /* 0x1CE */ s8 juggle_timer; /* free-juggle countdown timer: damage_set copies ATKBOX+0x19, timer_dec_sub decrements, nonzero bypasses pl_ck_sub airborne juggle gate (juggle_cnt) */
    /* 0x1CF */ s8 prev_routine_1; /* snapshot of routine_1 taken at start of damage_set; read by no_guard_set/grd_enable_ck/blocking_ok_ck/jd_ok_ck */
    /* 0x1D0 */ s8 prev_routine_2; /* snapshot of routine_2 taken at start of damage_set; read by no_guard_set/grd_enable_ck/blocking_ok_ck/jd_ok_ck */
    /* 0x1D1 */ s8 prev_step; /* snapshot of step taken at start of damage_set; read by grd_enable_ck/blocking_ok_ck/jd_ok_ck */
    /* 0x1D2 */ u8 down_flag; /* knockdown active flag: set to 1 by dm_set_down/vec/ashi/dkihon/pdown and throw finishers, cleared on getup/recovery; checked by no_guard_set and AI */
    /* 0x1D3 */ u8 hb_active; /* pushback active flag: hit_back_sub sets 1 while pushback runs, 0 on exit/pl_dm_to_clr (write-only) */
    /* 0x1D4 */ s8 unk_1D4[0x2];
    /* 0x1D6 */ u8 shell_cnt; /* active projectile/shell count: incremented on spawn, decremented on pshl*_die, swapped on reflection (pshl_pshl_check), must be 0 in cmd_*_ck */
    /* 0x1D7 */ s8 unk_1D7[0x2];
    /* 0x1D9 */ u8 win_pose; /* win pose index (0..5): randomized in pl_win_set, indexes win_chr_tbl in character plXX_win2 */
    /* 0x1DA */ s8 unk_1DA[0x3];
    /* 0x1DD */ u8 em_level; /* calc_main: column of atck_level_tbl (0..31) */
    /* 0x1DE */ s8 unk_1DE[0x2];
    /* 0x1E0 */ s8 wall_edge; /* screen-edge contact flag (pl_range_ck/catch_range): 0 none, 1 left edge, 2 right edge; read by oshi_move and wall-jump/corner checks */
    /* 0x1E1 */ s8 unk_1E1[0x1];
    /* 0x1E2 */ s16 sp_gauge; /* calc_main: gauge-like (56/112/168 thresholds) in group 0 ; = super meter (super_calc caps C168/A144/P192/S100/N216/K72, docs/mechanics.md Groove system) */
    /* 0x1E4 */ s8 unk_1E4[0x5];
    /* 0x1E9 */ s8 groove; /* calc_main: switch -1..5 (groove? UNVERIFIED) ; groove id 0 C 1 A 2 P 3 S 4 N 5 K (super_calc table index 0x1E9+1) ; super_ck/super3_ck/combo_calc super costs (docs/mechanics.md) */
    /* 0x1EA */ s8 unk_1EA[0x3];
    /* 0x1ED */ s8 can_air_guard; /* groove air-guard ability flag (pl_ism_set: C-groove / custom bit 0x1000); gates airborne guard in grd_enable_ck */
    /* 0x1EE */ s8 unk_1EE[0x3];
    /* 0x1F1 */ s8 can_gc_atck; /* groove guard-cancel attack flag (pl_ism_set: C/A/S/N / custom bit 0x400); gates cmd_gc*_ck */
    /* 0x1F2 */ s8 unk_1F2[0x5];
    /* 0x1F7 */ u8 ko_state; /* KO state machine: 0 alive, 1 pl_die1/2_sd, 2 gp_at_checker, 3 pl_move_2 slow-mo, 4 KO voice played */
    /* 0x1F8 */ s8 unk_1F8[0x1];
    /* 0x1F9 */ s8 is_kick; /* normal attack button type (pl_atck_sub): 0 punch, 1 kick; read by character plXX_atck/jatck_set */
    /* 0x1FA */ u8 hb_skip; /* pushback skip frames: set to 0x7F on Just Defend (jd_set), decremented in hit_back_sub to suppress horizontal pushback */
    /* 0x1FB */ u8 no_atemi; /* uncounterable attack flag: attacker nonzero skips the defender counter/atemi switch in damage_set */
    /* 0x1FC */ s16 wait_timer; /* countdown (= 0xB4 = 180, 8, or pl_speech(wk, frm_03)); pl11/pl1f set it from unk_49A & 0xF; UNVERIFIED */
    /* 0x1FE */ u16 draw_prio; /* per-frame draw order score (pl_yusen_set); player_move compares P1 vs P2 to set foreground/background obj_prio (3 vs 4) */
    /* 0x200 */ s16 sp_id; /* cmd_sp_upper_ck: set to 3 */
    /* 0x202 */ s16 target_dist; /* m2c s16 accesses (5) */
    /* 0x204 */ u16 atck_btn; /* latched attack buttons: pl_atck_ck stores lever_trg when lever_trg & 0x770; pl_touroku ORs lever_trg in; cleared on landing/jatck; UNVERIFIED */
    /* 0x206 */ u16 lever_act; /* pl_lever_set: copy of lever (facing-adjusted hold), zeroed when pl_win_ck == 1; & 1 allows guard with unk_159; UNVERIFIED */
    /* 0x208 */ s16 max_timer; /* calc_main: groove-mode flag (max/rage?) for groups 3-5 ; MAX/rage timer: S MAX flag (drains meter 1 per 10f), K rage 1080f, N MAX countdown */
    /* 0x20A */ s16 piyo_reset_timer; /* dizzy gauge reset timer: set to 180 in damage_set (0x148620), decremented in timer_dec_sub (0x268130) to clear unk_19E[0] at 0 */
    /* 0x20C */ s16 shake_x; /* horizontal hitstop/shake display offset (pl_yure_tbl 0x3C70B0 in pl_dm_init1/2, added to pos_x in cptrans_player 0x13DD50 and efct08) */
    /* 0x20E */ s16 ground_y; /* floor height: pl06/pl26/pl2a compare pos_y with it (landing, +8/+0x28 margins), pl2a sets pos_y = ground_y; UNVERIFIED */
    /* 0x210 */ s16 anim_kind; /* pl_char_set: kind (index into anim_kinds) */
    /* 0x212 */ s8 unk_212[0x2];
    /* 0x214 */ s16 hit_x_other; /* hit_range_ck: world x of the other box (written on the 2nd PLW arg) */
    /* 0x216 */ s16 hit_x_self;
    /* 0x218 */ s16 hit_y_other;
    /* 0x21A */ s16 hit_y_self;
    /* 0x21C */ HITPOS hit_pos[3]; /* per hurtbox part, saved by pl_ck_sub, restored by hit_mark_head/body/foot */
    /* 0x234 */ s16 hit_dist[3]; /* |dx|+|dy| per part (lh in pl_ck_sub); hit_mark_set compares with lhu, picks the smallest */
    /* 0x23A */ s16 cc_drain_timer; /* A-groove custom combo 3-frame drain sub-timer: set to 3 in pl_mv0F2 (0x26C7A0), ticks down in timer_dec_sub (0x268130) */
    /* 0x23C */ s32 anim_no; /* pl_char_set: animation number within kind */
    /* 0x240 */ s8 unk_240[0x6];
    /* 0x246 */ s16 vital_low; /* 30% low-life threshold (vital_max * 30 / 100 in pl_type_set 0x272A10): S-groove supers/charge/HUD, training cap, clear bonus */
    /* 0x248 */ s8 unk_248[0x4];
    /* 0x24C */ s16 hit_mark_x; /* hit_mark_sub: spark x = midpoint of hit_x_self/hit_x_other */
    /* 0x24E */ s16 hit_mark_y; /* hit_mark_sub: spark y = midpoint of hit_y_self/hit_y_other */
    /* 0x250 */ s8 atemi_flag; /* per-tick counter/parry/JD flag (cleared in check 0x1460A0, set with atemi_ok_flag in damage_set/blocking_set/jd_set; skips gp_at_checker) */
    /* 0x251 */ s8 atemi_sign; /* pending counter/reflect bonus sign for sign_control (0x2C89C0): +1 strike counter (5000 pts), -1 projectile reflect (3000 pts) */
    /* 0x252 */ s8 unk_252[0x5];
    /* 0x257 */ s8 gc_rnd_cnt; /* training dummy random guard-cancel frame counter: cleared on guard/hit check, triggers 50% roll on == 2 in cmd_gc_check/cmd_gc_r_check */
    /* 0x258 */ s8 unk_258[0x80];
    /* 0x2D8 */ s8 unk_2D8[4]; /* slot 3 of 24x8-byte per-char command-checker work array (0x2C0..0x37F, pl_command_clr 0x267B60); keep [4] since pl18/20/26 index unk_2DC */
    /* 0x2DC */ s8 unk_2DC[0xa8];
    /* 0x384 */ void *rate_tbl; /* velocity table: pl24 loads vel_x/vel_y/acc_x/acc_y from +0x10/+0x14/+0x18/+0x1C (s32, like dm_vector_tbl); UNVERIFIED */
    /* 0x388 */ void *walk_rate; /* pointer to char walk speed table (walk_rate_tbl[char_id], pl_type_set 0x272A10): 2x s32 16.16 fwd/back vel_x (pl_walk_rate 0x2723B0) */
    /* 0x38C */ void *dash_rate; /* pointer to char dash velocity/accel table (dash_rate_tbl[char_id], pl_type_set 0x272A10): 8x s32 16.16 fwd/back (rate_dash1 0x2993D0) */
    /* 0x390 */ void *escape_rate; /* pointer to char roll/escape speed table (escape_rate_tbl[char_id], pl_type_set 0x272A10): 2x s32 16.16 vel_x (rate_escape0 0x299A60) */
    /* 0x394 */ s32 *run_rate; /* pointer to char run speed entry (run_rate_tbl[char_id], pl_type_set 0x272A10): s32 16.16 vel_x (rate_run0 0x299670, rate0e_run0 0x1F5EA0) */
    /* 0x398 */ ATKBOX *hit_atk; /* defender: attack entry that hit (pl_ck_sub); hit_checker -> dm_data_set if set */
    /* 0x39C */ struct PLW *hit_from; /* defender: attacking PLW (pl_ck_sub) */
    /* 0x3A0 */ u32 *anim_kinds; /* pl_type_set: anim file + u32[0]; offsets of per-kind frame-offset lists */
    /* 0x3A4 */ u8 *frame_attr; /* current frame 4-byte attribute record (frame_attr_tbl + frame->unk_0A * 4, char_set3 0x1A33C0): [1] hitstop-move bits, [3] s8 counter/guard/AI-evade attr */
    /* 0x3A8 */ u8 *frame_attr_tbl; /* hit file 4-byte frame-attribute table base (hit + u32[0], pl_type_set 0x272A10); indexed by frame->unk_0A * 4 in char_set3 (0x1A33C0) */
    /* 0x3AC */ struct PLW *shell; /* pshl27_set (and other *_set): = Pull_hitck(...) result, the spawned shell's work; pl*: == 0 => no shell out */
    /* 0x3B0 */ struct PLW *opp; /* damage_set: counters need def->opp == attacker; pl_ukemi_set uses it as the other player */
    /* 0x3B4 */ s8 unk_3B4[0xc];
    /* 0x3C0 */ u8 unk_3C0[2]; /* atck_calc: opp->unk_3C0[1] == 0 enables the char-8 modifiers */
    /* 0x3C2 */ s8 unk_3C2[0x2];
    /* 0x3C4 */ u8 unk_3C4; /* pl16 type0x_app tables index (lbu, ty03_app00); pl1e sets 1 */
    /* 0x3C5 */ s8 unk_3C5[0x2];
    /* 0x3C7 */ u8 unk_3C7; /* pl08 type3_win/type00_app/nage_* table index (lbu) */
    /* 0x3C8 */ s8 unk_3C8[0x1];
    /* 0x3C9 */ u8 unk_3C9; /* pl0a type0x_app/nage_dead table index (lbu) */
    /* 0x3CA */ s8 unk_3CA[0xa];
    /* 0x3D4 */ s16 unk_3D4; /* pl2f: s16 countdown (-1, x1.5); pl1e stores s32 0 over 0x3D4..0x3D7 (per-char scratch, left as M2C_FIELD) */
    /* 0x3D6 */ s8 unk_3D6; /* pl2f: s8 countdown next to unk_3D4 */
    /* 0x3D7 */ s8 unk_3D7[0xb9];
    /* 0x490 */ s8 em_mode_step; /* CPU AI outer mode step: 0 runs mode *_reset then sets 1 (em_taiki/em_atack/em_yoke/em_eye); overlaid by OderWork in oder_sel_sub */
    /* 0x491 */ s8 em_read_step; /* CPU AI inner step: 0 fetches next opcode via em_read then sets 1, 1 runs em_move; cleared by em_move_exit */
    /* 0x492 */ s8 em_act_group; /* CPU AI active action group (0..7), dispatched by em_move via em_read_tbl__1649 */
    /* 0x493 */ s8 em_act_sub; /* CPU AI active action sub-index, dispatched by em_move0/em_move1/em_move3 */
    /* 0x494 */ s8 em_mode; /* CPU AI mode (0=taiki, 1=atack, 2=yoke, 3=eye), dispatched by enemy_read via enemy_read_tbl__38 */
    /* 0x495 */ s8 unk_495[0x5];
    /* 0x49A */ s16 em_arg0; /* CPU AI script operand word 0 (distance/height/attack word/cond/lib id from a0_read); read by em_move*, em_jatck_ck, and pl* CPU specials */
    /* 0x49C */ s8 unk_49C[0x9];
    /* 0x4A5 */ u8 em_if_depth; /* CPU AI script IF/ELSE/ENDIF (0x06xx) nesting depth (em_read60/61/62, if_read60/61/62) */
    /* 0x4A6 */ s8 unk_4A6[0x2];
    /* 0x4A8 */ u16 em_saved_reset; /* CPU AI saved taiki script reset-mode word (0x496): saved by em_read70, restored by next_read1/em_reset1 */
    /* 0x4AA */ s16 em_timer; /* CPU AI action/wait/reaction frame timer (clamped 0..255 in enemy_read, set by hansya_set or script operand, decremented by em_move* and em_jatck_ck) */
    /* 0x4AC */ s8 em_eye_kind; /* CPU AI reaction (eye) script kind 0..3 set by em_eye_ck, copied to em_script_id in eye_reset */
    /* 0x4AD */ s8 em_script_id; /* CPU AI selected script index in current mode table (rolled in atck_reset/yoke_reset, copied from em_eye_kind in eye_reset) */
    /* 0x4AE */ s8 unk_4AE; /* CPU AI flag set by read31 (attack_c) and cleared in em_move31 cancel window and read05/06/011/em_move06; no other reader */
    /* 0x4AF */ s8 unk_4AF[0x2];
    /* 0x4B1 */ s8 em_yoke_disable; /* CPU AI evade (yoke) disable flag: non-zero blocks em_yoke_ck; cleared by *_reset/em_read92, set by em_read93 */
    /* 0x4B2 */ u8 em_sw_depth; /* CPU AI script SWITCH (0x0Axx) nesting depth (em_reada0/a4, sw_reada, es_reada, sw_case_seek, sw_end_seek) */
    /* 0x4B3 */ s8 unk_4B3[0x1];
    /* 0x4B4 */ s32 em_taiki_ptr; /* CPU AI mode 0 (taiki/wait) script pointer (taiki_reset, em_taiki, em_read, em_read70, next_read1, em_reset1) */
    /* 0x4B8 */ s32 em_atack_ptr; /* CPU AI mode 1 (atack/attack) script pointer (atck_reset, em_atack, em_read, next_read0) */
    /* 0x4BC */ s32 em_yoke_ptr; /* CPU AI mode 2 (yoke/evade) script pointer (yoke_reset, em_yoke, em_read) */
    /* 0x4C0 */ s32 em_eye_ptr; /* CPU AI mode 3 (eye/reaction) script pointer (eye_reset, em_eye, em_read) */
    /* 0x4C4 */ s32 em_pc; /* CPU AI active script read pointer (PC): loaded into a0 by em_read/em_supercom_ck, updated by em_read/next_read/em_readc */
    /* 0x4C8 */ s8 unk_4C8[0x8];
    /* 0x4D0 */ s16 cont_timer; /* continue countdown 9..0 (pl_continue 0x19E120, continue.c); reused as name-entry/game-over timer in pl_entry/pl_over */
    /* 0x4D2 */ s8 unk_4D2[0x12];
    /* 0x4E4 */ s32 clear_bonus_gp; /* total round/stage clear bonus GP (ClearBonusCalc 0x2C8500, added to gp_score in win.c boss check; cleared in stage_init/to_game_init) */
    /* 0x4E8 */ s32 cont_gp_score; /* GP score snapshot for continue (stage_init 0x191220: max(gp_score - 50000, -999999); restored in to_continue_init 0x19F690) */
    /* 0x4EC */ u16 *psw_src; /* pointer to raw Psw/NetPsw u16 input block (sw_set 0x19F7D0, match_IO_get 0x19C740, esel.c, traininginit.c); parallel to lever_src */
    /* 0x4F0 */ u16 *lever_src; /* pl_lever_set: pointer to the u16 source input word read each frame; UNVERIFIED */
    /* 0x4F4 */ u16 lever; /* pl_lever_set: held input relative to own facing (L/R 0xC swapped when dir != 0); bits 1 U 2 D 4 fwd 8 back, 0x70 kicks, 0x700 punches (cmd_*_tbl, docs/mechanics.md Input words); cmd_ck_init/move use it instead of lever2 for flagged checks when unk_004 != 1 or unk_006 is 7/8 (special/super running); raw pad: bit 4 = left, bit 8 = right (inferred: pl_type_set opp_dir = unk_548 ^ 1, 1P slot 0 starts left with dir 1); UNVERIFIED */
    /* 0x4F6 */ u16 lever_old; /* pl_lever_set: previous lever; UNVERIFIED */
    /* 0x4F8 */ u16 lever_trg; /* pl_lever_set: newly pressed (raw new & ~old at 0x510), dir-adjusted; old copy at 0x4FA, release at 0x4FC; UNVERIFIED */
    /* 0x4FA */ u16 lever_trg_old; /* pl_lever_set: previous lever_trg; UNVERIFIED */
    /* 0x4FC */ u16 lever_rel; /* pl_lever_set: released bits (old & ~new), dir-adjusted; UNVERIFIED */
    /* 0x4FE */ u16 lever_chg; /* pl_lever_set: lever ^ old lever (0x4F6); UNVERIFIED */
    /* 0x500 */ u16 lever2; /* pl_lever_set: held input relative to the opponent side (L/R swapped when opp_dir != 0): 4 = toward, 8 = away (guard); read by motion checks cmd_ck_init/cmd_ck_move, dash/charge/button checks; grd_enable_ck bit 3; old 0x502, release 0x508, change 0x50A; UNVERIFIED */
    /* 0x502 */ u16 lever2_old; /* pl_lever_set: previous lever2; UNVERIFIED */
    /* 0x504 */ u16 lever2_trg; /* pl_lever_set: second set newly pressed (opp_dir-adjusted); old copy 0x506; UNVERIFIED */
    /* 0x506 */ u16 lever2_trg_old; /* pl_lever_set: previous lever2_trg; UNVERIFIED */
    /* 0x508 */ u16 lever2_rel; /* pl_lever_set: lever2 released bits; UNVERIFIED */
    /* 0x50A */ u16 lever2_chg; /* pl_lever_set: lever2 ^ lever2_old; UNVERIFIED */
    /* 0x50C */ u16 raw_lever; /* pl_lever_set: raw source word, no L/R swap; UNVERIFIED */
    /* 0x50E */ u16 raw_lever_old; /* pl_lever_set: previous raw_lever; UNVERIFIED */
    /* 0x510 */ u16 raw_lever_trg; /* pl_lever_set: raw new & ~old; UNVERIFIED */
    /* 0x512 */ u16 raw_lever_trg_old; /* pl_lever_set: previous raw_lever_trg; UNVERIFIED */
    /* 0x514 */ u16 raw_lever_rel; /* pl_lever_set: raw released bits; UNVERIFIED */
    /* 0x516 */ u16 raw_lever_chg; /* pl_lever_set: raw_lever ^ raw_lever_old; UNVERIFIED */
    /* 0x518 */ union {
        s8 unk_518[0x28]; /* team/match filler block: [4] chr[4], [8] col[4], [C] order[4], [10] ratio[4], [14] groove, [15] team_cnt, [16] team_idx, [17] stage, [18] gp_score, [24] round_wins, [26] recover_hp */
        struct {
            /* 0x518 */ s8 pad_518[0x18]; /* overlay padding */
            /* 0x530 */ s32 gp_score; /* Groove Point (GP) score: init 100000 (to_game_init), updated by pl_gp_calc (0x1B3A40) clamped [-999999, 9999999] */
            /* 0x534 */ s8 unk_534[0xa];
            /* 0x53E */ s16 recover_hp; /* pending between-round HP recovery (recover_hp_calc/_s, drained by 100/f in body.c; cleared in stage_init) */
        };
    };
    /* 0x540 */ s16 serifu_timer; /* net-play quick-chat (serifu) display countdown in frames (180 = 0xB4 in SerifuInit 0x3426B0 / serifu_move_sub 0x3428D0) */
    /* 0x542 */ s8 serifu_id; /* net-play quick-chat (serifu) message id 1..6, 0=none (serifu_move_sub 0x3428D0, SerifuDraw 0x342760) */
    /* 0x543 */ s8 unk_543[0x3];
    /* 0x546 */ s16 surv_wins; /* Survival mode win count 0..999 (body.c mode==1, pit02_mv04 0x1B4600, svm.c; cleared in to_game_init/to_continue_init) */
    /* 0x548 */ s8 slot; /* calc_main: index into vital_buff0 (player slot?); pl_type_set 0x272A10: unk_08C = unk_0AF = unk_548, opp_dir = dir = unk_548 ^ 1 at round init */
    /* 0x549 */ s8 is_cpu; /* atck_calc: chars 0x2D/0x2E with this set => x150% */
    /* 0x54A */ s8 chr_id; /* load_player: character 0..47 (copied to unk_001; indexes pl_*_tbl) */
    /* 0x54B */ s8 unk_54B[0x1];
    /* 0x54C */ u8 *data_base; /* load_player: RAM_FREE_WORK_START + slot * 0x180000 + 0x200000 */
    /* 0x550 */ s8 unk_550[0x6];
    /* 0x556 */ s16 gauge_delay; /* pl_266FC0: cleared with unk_1E2/unk_208 when unk_1E9 == 3 (groove gauge state?); UNVERIFIED */
    /* 0x558 */ s8 unk_558[0x78];
    /* @end PLW */
} PLW;

/* Layout checks: a wrong padding size makes an array of size -1 and fails the build. */
#define PLW_OFFSETOF(t, f) ((unsigned)&((t *)0)->f)
#define PLW_CHECK(t, f, off) typedef char check_##t##_##f[(PLW_OFFSETOF(t, f) == (off)) ? 1 : -1]
/* @checks PLW */
PLW_CHECK(PLW, work_status, 0x0);
PLW_CHECK(PLW, char_id, 0x1);
PLW_CHECK(PLW, disp_on, 0x2);
PLW_CHECK(PLW, chain_id, 0x3);
PLW_CHECK(PLW, routine_0, 0x4);
PLW_CHECK(PLW, routine_1, 0x5);
PLW_CHECK(PLW, routine_2, 0x6);
PLW_CHECK(PLW, step, 0x7);
PLW_CHECK(PLW, move, 0x10);
PLW_CHECK(PLW, link, 0x14);
PLW_CHECK(PLW, owner, 0x18);
PLW_CHECK(PLW, timer, 0x1c);
PLW_CHECK(PLW, timer2, 0x1e);
PLW_CHECK(PLW, unk_020, 0x20);
PLW_CHECK(PLW, unk_021, 0x21);
PLW_CHECK(PLW, unk_022, 0x22);
PLW_CHECK(PLW, unk_023, 0x23);
PLW_CHECK(PLW, obj_prio, 0x24);
PLW_CHECK(PLW, pal_id, 0x25);
PLW_CHECK(PLW, blend_src, 0x26);
PLW_CHECK(PLW, blend_dst, 0x27);
PLW_CHECK(PLW, disp_flags, 0x28);
PLW_CHECK(PLW, model, 0x2c);
PLW_CHECK(PLW, pos3d_x, 0x30);
PLW_CHECK(PLW, pos3d_x_bits, 0x30);
PLW_CHECK(PLW, pos3d_y, 0x34);
PLW_CHECK(PLW, pos3d_y_bits, 0x34);
PLW_CHECK(PLW, pos3d_z, 0x38);
PLW_CHECK(PLW, pos3d_z_bits, 0x38);
PLW_CHECK(PLW, pos_fx_x, 0x3c);
PLW_CHECK(PLW, pos_x_frac, 0x3c);
PLW_CHECK(PLW, pos_x, 0x3e);
PLW_CHECK(PLW, pos_fx_y, 0x40);
PLW_CHECK(PLW, pos_y_frac, 0x40);
PLW_CHECK(PLW, pos_y, 0x42);
PLW_CHECK(PLW, unk_046, 0x46);
PLW_CHECK(PLW, scale_x, 0x48);
PLW_CHECK(PLW, scale_x_bits, 0x48);
PLW_CHECK(PLW, scale_y, 0x4c);
PLW_CHECK(PLW, scale_y_bits, 0x4c);
PLW_CHECK(PLW, scale_z, 0x50);
PLW_CHECK(PLW, scale_z_bits, 0x50);
PLW_CHECK(PLW, unk_054, 0x54);
PLW_CHECK(PLW, unk_054_bits, 0x54);
PLW_CHECK(PLW, unk_058, 0x58);
PLW_CHECK(PLW, unk_058_bits, 0x58);
PLW_CHECK(PLW, unk_05C, 0x5c);
PLW_CHECK(PLW, unk_05C_bits, 0x5c);
PLW_CHECK(PLW, alpha, 0x60);
PLW_CHECK(PLW, alpha_bits, 0x60);
PLW_CHECK(PLW, color_r, 0x64);
PLW_CHECK(PLW, color_r_bits, 0x64);
PLW_CHECK(PLW, color_g, 0x68);
PLW_CHECK(PLW, color_g_bits, 0x68);
PLW_CHECK(PLW, color_b, 0x6c);
PLW_CHECK(PLW, color_b_bits, 0x6c);
PLW_CHECK(PLW, unk_070, 0x70);
PLW_CHECK(PLW, unk_070_bits, 0x70);
PLW_CHECK(PLW, unk_074, 0x74);
PLW_CHECK(PLW, unk_074_bits, 0x74);
PLW_CHECK(PLW, unk_078, 0x78);
PLW_CHECK(PLW, unk_078_bits, 0x78);
PLW_CHECK(PLW, rot_x, 0x7c);
PLW_CHECK(PLW, rot_x_bits, 0x7c);
PLW_CHECK(PLW, rot_y, 0x80);
PLW_CHECK(PLW, rot_y_bits, 0x80);
PLW_CHECK(PLW, rot_z, 0x84);
PLW_CHECK(PLW, rot_z_bits, 0x84);
PLW_CHECK(PLW, model_id, 0x88);
PLW_CHECK(PLW, sort_prio, 0x8b);
PLW_CHECK(PLW, pl_slot, 0x8c);
PLW_CHECK(PLW, is_square, 0x8e);
PLW_CHECK(PLW, unk_08F, 0x8f);
PLW_CHECK(PLW, vel_x, 0x90);
PLW_CHECK(PLW, vel_y, 0x94);
PLW_CHECK(PLW, acc_x, 0x98);
PLW_CHECK(PLW, acc_y, 0x9c);
PLW_CHECK(PLW, cd, 0xa0);
PLW_CHECK(PLW, dir, 0xa4);
PLW_CHECK(PLW, disp_prio, 0xa6);
PLW_CHECK(PLW, ang_z, 0xac);
PLW_CHECK(PLW, side, 0xaf);
PLW_CHECK(PLW, frm_03, 0xb0);
PLW_CHECK(PLW, frm_02, 0xb1);
PLW_CHECK(PLW, frm_time, 0xb2);
PLW_CHECK(PLW, frm_flags, 0xb3);
PLW_CHECK(PLW, frm_sprite, 0xb4);
PLW_CHECK(PLW, frm_0E, 0xb6);
PLW_CHECK(PLW, frame, 0xb8);
PLW_CHECK(PLW, invuln_flag, 0x140);
PLW_CHECK(PLW, invuln_timer, 0x141);
PLW_CHECK(PLW, strength, 0x142);
PLW_CHECK(PLW, hit_parts, 0x143);
PLW_CHECK(PLW, vital, 0x144);
PLW_CHECK(PLW, unk_146, 0x146);
PLW_CHECK(PLW, vital_max, 0x148);
PLW_CHECK(PLW, poison_flag, 0x14b);
PLW_CHECK(PLW, no_atk_flag, 0x14c);
PLW_CHECK(PLW, hitstop, 0x14d);
PLW_CHECK(PLW, hitstop2, 0x14e);
PLW_CHECK(PLW, hit_flag, 0x153);
PLW_CHECK(PLW, shl_kaesi_ok, 0x155);
PLW_CHECK(PLW, shl_golf_ok, 0x156);
PLW_CHECK(PLW, air_flag, 0x157);
PLW_CHECK(PLW, jump_type, 0x159);
PLW_CHECK(PLW, oricom_timer, 0x15a);
PLW_CHECK(PLW, ratio, 0x15c);
PLW_CHECK(PLW, ignore_def_attr, 0x15d);
PLW_CHECK(PLW, catch_state, 0x15e);
PLW_CHECK(PLW, counter_hit, 0x15f);
PLW_CHECK(PLW, hurt_tbl, 0x160);
PLW_CHECK(PLW, box_tbl3, 0x16c);
PLW_CHECK(PLW, atk_tbl, 0x170);
PLW_CHECK(PLW, hurt_sets, 0x174);
PLW_CHECK(PLW, hurt_idx, 0x178);
PLW_CHECK(PLW, juggle_cnt, 0x183);
PLW_CHECK(PLW, combo_cnt, 0x184);
PLW_CHECK(PLW, hit_dir, 0x185);
PLW_CHECK(PLW, dm_kind, 0x187);
PLW_CHECK(PLW, hb_kind, 0x188);
PLW_CHECK(PLW, bound_kind, 0x18b);
PLW_CHECK(PLW, guard_flag, 0x18e);
PLW_CHECK(PLW, unk_18F, 0x18f);
PLW_CHECK(PLW, shl_hit, 0x194);
PLW_CHECK(PLW, elem_kind, 0x195);
PLW_CHECK(PLW, dizzy_flag, 0x19a);
PLW_CHECK(PLW, hit_id, 0x19d);
PLW_CHECK(PLW, guard_crush, 0x1a1);
PLW_CHECK(PLW, gcrush_timer, 0x1a2);
PLW_CHECK(PLW, super_freeze, 0x1a4);
PLW_CHECK(PLW, reversal_flag, 0x1a5);
PLW_CHECK(PLW, reversal_timer, 0x1a6);
PLW_CHECK(PLW, guard_delay, 0x1a7);
PLW_CHECK(PLW, guard_bar, 0x1a9);
PLW_CHECK(PLW, chain_flag, 0x1ae);
PLW_CHECK(PLW, atck_flag, 0x1af);
PLW_CHECK(PLW, down_timer, 0x1b0);
PLW_CHECK(PLW, hb_step, 0x1b3);
PLW_CHECK(PLW, opp_dir, 0x1b6);
PLW_CHECK(PLW, crouch, 0x1b7);
PLW_CHECK(PLW, unk_1B8, 0x1b8);
PLW_CHECK(PLW, juggle_timer, 0x1ce);
PLW_CHECK(PLW, prev_routine_1, 0x1cf);
PLW_CHECK(PLW, prev_routine_2, 0x1d0);
PLW_CHECK(PLW, prev_step, 0x1d1);
PLW_CHECK(PLW, down_flag, 0x1d2);
PLW_CHECK(PLW, hb_active, 0x1d3);
PLW_CHECK(PLW, shell_cnt, 0x1d6);
PLW_CHECK(PLW, win_pose, 0x1d9);
PLW_CHECK(PLW, em_level, 0x1dd);
PLW_CHECK(PLW, wall_edge, 0x1e0);
PLW_CHECK(PLW, sp_gauge, 0x1e2);
PLW_CHECK(PLW, groove, 0x1e9);
PLW_CHECK(PLW, can_air_guard, 0x1ed);
PLW_CHECK(PLW, can_gc_atck, 0x1f1);
PLW_CHECK(PLW, ko_state, 0x1f7);
PLW_CHECK(PLW, is_kick, 0x1f9);
PLW_CHECK(PLW, hb_skip, 0x1fa);
PLW_CHECK(PLW, no_atemi, 0x1fb);
PLW_CHECK(PLW, wait_timer, 0x1fc);
PLW_CHECK(PLW, draw_prio, 0x1fe);
PLW_CHECK(PLW, sp_id, 0x200);
PLW_CHECK(PLW, target_dist, 0x202);
PLW_CHECK(PLW, atck_btn, 0x204);
PLW_CHECK(PLW, lever_act, 0x206);
PLW_CHECK(PLW, max_timer, 0x208);
PLW_CHECK(PLW, piyo_reset_timer, 0x20a);
PLW_CHECK(PLW, shake_x, 0x20c);
PLW_CHECK(PLW, ground_y, 0x20e);
PLW_CHECK(PLW, anim_kind, 0x210);
PLW_CHECK(PLW, hit_x_other, 0x214);
PLW_CHECK(PLW, hit_x_self, 0x216);
PLW_CHECK(PLW, hit_y_other, 0x218);
PLW_CHECK(PLW, hit_y_self, 0x21a);
PLW_CHECK(PLW, hit_pos, 0x21c);
PLW_CHECK(PLW, hit_dist, 0x234);
PLW_CHECK(PLW, cc_drain_timer, 0x23a);
PLW_CHECK(PLW, anim_no, 0x23c);
PLW_CHECK(PLW, vital_low, 0x246);
PLW_CHECK(PLW, hit_mark_x, 0x24c);
PLW_CHECK(PLW, hit_mark_y, 0x24e);
PLW_CHECK(PLW, atemi_flag, 0x250);
PLW_CHECK(PLW, atemi_sign, 0x251);
PLW_CHECK(PLW, gc_rnd_cnt, 0x257);
PLW_CHECK(PLW, unk_2D8, 0x2d8);
PLW_CHECK(PLW, rate_tbl, 0x384);
PLW_CHECK(PLW, walk_rate, 0x388);
PLW_CHECK(PLW, dash_rate, 0x38c);
PLW_CHECK(PLW, escape_rate, 0x390);
PLW_CHECK(PLW, run_rate, 0x394);
PLW_CHECK(PLW, hit_atk, 0x398);
PLW_CHECK(PLW, hit_from, 0x39c);
PLW_CHECK(PLW, anim_kinds, 0x3a0);
PLW_CHECK(PLW, frame_attr, 0x3a4);
PLW_CHECK(PLW, frame_attr_tbl, 0x3a8);
PLW_CHECK(PLW, shell, 0x3ac);
PLW_CHECK(PLW, opp, 0x3b0);
PLW_CHECK(PLW, unk_3C0, 0x3c0);
PLW_CHECK(PLW, unk_3C4, 0x3c4);
PLW_CHECK(PLW, unk_3C7, 0x3c7);
PLW_CHECK(PLW, unk_3C9, 0x3c9);
PLW_CHECK(PLW, unk_3D4, 0x3d4);
PLW_CHECK(PLW, unk_3D6, 0x3d6);
PLW_CHECK(PLW, em_mode_step, 0x490);
PLW_CHECK(PLW, em_read_step, 0x491);
PLW_CHECK(PLW, em_act_group, 0x492);
PLW_CHECK(PLW, em_act_sub, 0x493);
PLW_CHECK(PLW, em_mode, 0x494);
PLW_CHECK(PLW, em_arg0, 0x49a);
PLW_CHECK(PLW, em_if_depth, 0x4a5);
PLW_CHECK(PLW, em_saved_reset, 0x4a8);
PLW_CHECK(PLW, em_timer, 0x4aa);
PLW_CHECK(PLW, em_eye_kind, 0x4ac);
PLW_CHECK(PLW, em_script_id, 0x4ad);
PLW_CHECK(PLW, unk_4AE, 0x4ae);
PLW_CHECK(PLW, em_yoke_disable, 0x4b1);
PLW_CHECK(PLW, em_sw_depth, 0x4b2);
PLW_CHECK(PLW, em_taiki_ptr, 0x4b4);
PLW_CHECK(PLW, em_atack_ptr, 0x4b8);
PLW_CHECK(PLW, em_yoke_ptr, 0x4bc);
PLW_CHECK(PLW, em_eye_ptr, 0x4c0);
PLW_CHECK(PLW, em_pc, 0x4c4);
PLW_CHECK(PLW, cont_timer, 0x4d0);
PLW_CHECK(PLW, clear_bonus_gp, 0x4e4);
PLW_CHECK(PLW, cont_gp_score, 0x4e8);
PLW_CHECK(PLW, psw_src, 0x4ec);
PLW_CHECK(PLW, lever_src, 0x4f0);
PLW_CHECK(PLW, lever, 0x4f4);
PLW_CHECK(PLW, lever_old, 0x4f6);
PLW_CHECK(PLW, lever_trg, 0x4f8);
PLW_CHECK(PLW, lever_trg_old, 0x4fa);
PLW_CHECK(PLW, lever_rel, 0x4fc);
PLW_CHECK(PLW, lever_chg, 0x4fe);
PLW_CHECK(PLW, lever2, 0x500);
PLW_CHECK(PLW, lever2_old, 0x502);
PLW_CHECK(PLW, lever2_trg, 0x504);
PLW_CHECK(PLW, lever2_trg_old, 0x506);
PLW_CHECK(PLW, lever2_rel, 0x508);
PLW_CHECK(PLW, lever2_chg, 0x50a);
PLW_CHECK(PLW, raw_lever, 0x50c);
PLW_CHECK(PLW, raw_lever_old, 0x50e);
PLW_CHECK(PLW, raw_lever_trg, 0x510);
PLW_CHECK(PLW, raw_lever_trg_old, 0x512);
PLW_CHECK(PLW, raw_lever_rel, 0x514);
PLW_CHECK(PLW, raw_lever_chg, 0x516);
PLW_CHECK(PLW, unk_518, 0x518);
PLW_CHECK(PLW, pad_518, 0x518);
PLW_CHECK(PLW, gp_score, 0x530);
PLW_CHECK(PLW, recover_hp, 0x53e);
PLW_CHECK(PLW, serifu_timer, 0x540);
PLW_CHECK(PLW, serifu_id, 0x542);
PLW_CHECK(PLW, surv_wins, 0x546);
PLW_CHECK(PLW, slot, 0x548);
PLW_CHECK(PLW, is_cpu, 0x549);
PLW_CHECK(PLW, chr_id, 0x54a);
PLW_CHECK(PLW, data_base, 0x54c);
PLW_CHECK(PLW, gauge_delay, 0x556);
/* @endchecks PLW */
PLW_CHECK(ATKBOX, unk_1F, 0x1F);
PLW_CHECK(PL_FRAME, atk_idx, 0x9);

/* System work. PARTIAL. */
typedef struct SYS {
    /* @fields SYS */
    /* 0x000 */ s8 unk_000[0x30];
    /* 0x030 */ s8 unk_030; /* total_calc: == 0x40 => no vital loss (mode? UNVERIFIED) */
    /* 0x031 */ s8 unk_031[0x1];
    /* 0x032 */ s8 unk_032; /* calc_main: non-zero => no damage */
    /* 0x033 */ s8 unk_033[0x7];
    /* 0x03A */ s8 unk_03A; /* atck_calc: 0..3 => damage x80/80/120/140% (difficulty/damage setting? UNVERIFIED) */
    /* 0x03B */ s8 unk_03B[0xea];
    /* 0x125 */ s8 unk_125; /* non-zero blocks pl22_win1 step advance */
    /* 0x126 */ s8 unk_126[0x8];
    /* 0x12E */ s8 unk_12E[2]; /* grd_enable_ck: per player slot; 13 => cannot guard; 3 = auto-guard 50%, 8..12 = auto-guard (CPU/training guard setting? UNVERIFIED) */
    /* 0x130 */ s8 unk_130[0x2];
    /* 0x132 */ s8 unk_132[2]; /* total_calc: per player slot; 3 => no vital loss; 0..3 clamp vital >= 0 */
    /* 0x134 */ s8 unk_134[0x2];
    /* 0x136 */ s8 unk_136; /* total_calc: non-zero => vital clamped to 0 (no KO) */
    /* 0x137 */ s8 unk_137[0x4];
    /* 0x13B */ s8 unk_13B; /* calc_main: non-zero => no damage */
    /* 0x13C */ s8 unk_13C[0x2];
    /* 0x13E */ s8 unk_13E; /* calc_main: non-zero => no damage */
    /* 0x13F */ s8 unk_13F[0x11];
    /* 0x150 */ s16 unk_150; /* total_calc: set to 300 once vital loss > max/4 (voice timer?) */
    /* 0x152 */ s8 unk_152[0x6];
    /* 0x158 */ s8 unk_158[2]; /* damage_set: per player slot; == 2 => guard-crush value 0 */
    /* @end SYS */
} SYS;

/* @checks SYS */
PLW_CHECK(SYS, unk_030, 0x30);
PLW_CHECK(SYS, unk_032, 0x32);
PLW_CHECK(SYS, unk_03A, 0x3a);
PLW_CHECK(SYS, unk_125, 0x125);
PLW_CHECK(SYS, unk_12E, 0x12e);
PLW_CHECK(SYS, unk_132, 0x132);
PLW_CHECK(SYS, unk_136, 0x136);
PLW_CHECK(SYS, unk_13B, 0x13b);
PLW_CHECK(SYS, unk_13E, 0x13e);
PLW_CHECK(SYS, unk_150, 0x150);
PLW_CHECK(SYS, unk_158, 0x158);
/* @endchecks SYS */

/* Character-select work, global SelectWork at 0x470230, size 0x20 (D16, 2026-11-25).
 * Field widths from every %lo(SelectWork + off) load/store in esel, pl_1B4C80, ratio, dm02, sel_1B97E0 and
 * sel_1BE5D0 plus the matched indexed accesses; [2] arrays are indexed by PLW.unk_548 (player slot).
 * Not declared here: several TUs still use their own byte-array views. Meanings UNVERIFIED. */
typedef struct SELECT_WORK {
    /* 0x00 */ u8 unk_00;       /* step: index into easy_sel_main_jmp__66 (EasySelectMainMove) and sel_main_main__157 */
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[2];    /* per slot: compared pairwise in esel_end / esel_main */
    /* 0x06 */ u8 unk_06[2];    /* per slot: esel_crsini_sub stores the cursor id */
    /* 0x08 */ u8 unk_08;       /* lbu in sel_1B97E0, sel_1BE5D0 */
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;      /* timer: dm02 compares against PLW.timer, esel counts it down */
    /* 0x0C */ u16 unk_0C;      /* lhu in dm02/pl_1B4C80, one lh in ratio_select */
    /* 0x0E */ s8 unk_0E[2][2]; /* per slot pair, esel_crsini_sub [slot][0] = j, [slot][1] = i */
    /* 0x12 */ u8 unk_12[2];    /* per slot: pl_1B4C80 (SelectWork.a + 0x12)[slot], esel_gr clears it */
    /* 0x14 */ u8 unk_14[2];    /* per slot flag */
    /* 0x16 */ s8 unk_16[2];    /* per slot, read signed (dm02, esel_sel_gv_sub0) */
    /* 0x18 */ s8 unk_18;       /* lb everywhere it is read */
    /* 0x19 */ u8 unk_19[2];    /* per slot */
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u8 unk_1C;       /* player bits, compared with Sys byte 0x104 */
    /* 0x1D */ u8 unk_1D[2];    /* per slot character id (esel_char_rnd) */
    /* 0x1F */ u8 unk_1F;       /* select mode from esel_mode_tbl */
} SELECT_WORK;
PLW_CHECK(SELECT_WORK, unk_0A, 0xA);
PLW_CHECK(SELECT_WORK, unk_16, 0x16);
PLW_CHECK(SELECT_WORK, unk_1F, 0x1F);
typedef char check_SELECT_WORK_size[(sizeof(SELECT_WORK) == 0x20) ? 1 : -1];

/* Pause-menu work, global CS_Pause_Work at 0x517AD0, size 0x40 (D16, 2026-11-25).
 * Field widths from every %lo(CS_Pause_Work + off) load/store and base-register access in
 * asm/nonmatchings (cs_2DACE0, body, game, serifu, vib, pl_19DC50): CS_PauseInit 0x2DB3E0 stores
 * sb 0x00-0x07/0x0C-0x0F/0x18-0x1B, sh 0x08/0x0A, sw 0x10/0x14/0x1C. Meanings UNVERIFIED. */
typedef struct CS_PAUSE_WORK {
    /* 0x00 */ s8 unk_00;       /* lb everywhere; nonzero = paused (body_main, game, vib), bit 4 tested in CS_PauseMove */
    /* 0x01 */ s8 unk_01;       /* CS_PauseInit, Vib_req */
    /* 0x02 */ u8 unk_02;       /* lbu in CS_PauseDraw00 0x2DBE84 */
    /* 0x03 */ s8 unk_03;       /* CS_PauseMove clears it */
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ s8 unk_06;
    /* 0x07 */ s8 unk_07;
    /* 0x08 */ s16 unk_08;      /* screen-saver countdown, CS_PauseDrawSaver reloads 0x4650 on input */
    /* 0x0A */ s16 unk_0A;      /* screen-saver fade step 0..10, CS_PauseDrawSaver */
    /* 0x0C */ s8 unk_0C;       /* CS_PauseMove switch index */
    /* 0x0D */ s8 unk_0D;
    /* 0x0E */ s8 unk_0E;
    /* 0x0F */ s8 unk_0F;       /* menu cursor: indexes p09_psy in CS_PauseDraw09 */
    /* 0x10 */ s32 unk_10;      /* sw in CS_PauseInit */
    /* 0x14 */ s32 unk_14;      /* sw in CS_PauseInit */
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ s8 unk_19;
    /* 0x1A */ s8 unk_1A;
    /* 0x1B */ s8 unk_1B;       /* lb in CS_PauseDraw04 */
    /* 0x1C */ s32 unk_1C;      /* sw in CS_PauseInit */
    /* 0x20 */ s16 unk_20[16];  /* lh 0x20(wk + idx*2) in draw_cursor 0x2DBD3C; sh 0x20/0x22 in CS_PauseMove010; extent UNVERIFIED */
} CS_PAUSE_WORK;
PLW_CHECK(CS_PAUSE_WORK, unk_08, 0x8);
PLW_CHECK(CS_PAUSE_WORK, unk_0C, 0xC);
PLW_CHECK(CS_PAUSE_WORK, unk_10, 0x10);
PLW_CHECK(CS_PAUSE_WORK, unk_1C, 0x1C);
PLW_CHECK(CS_PAUSE_WORK, unk_20, 0x20);
typedef char check_CS_PAUSE_WORK_size[(sizeof(CS_PAUSE_WORK) == 0x40) ? 1 : -1];

/* Training-menu work, global CS_Train_Work at 0x517B10, size 0x40 (D16, 2026-11-25).
 * Widths from every CS_Train_Work access in asm/nonmatchings (traininginit, cs_2DACE0, esel, body):
 * every byte is read with lb; sh at 0x1C-0x2E (TrainingInit, TrainingWorkSet); CS_TrainInit 0x2DEE60
 * memcpy fills 0x00/0x08/0x10 in 8-byte blocks from train_def_tbl, and CS_PauseDraw09 indexes
 * (wk + 0x10)[i] for i < 7, hence the three s8[8] option rows. Meanings UNVERIFIED. */
typedef struct CS_TRAIN_WORK {
    /* 0x00 */ s8 unk_00[8];    /* [2] read by stage_init, CS_PauseMove010 */
    /* 0x08 */ s8 unk_08[8];
    /* 0x10 */ s8 unk_10[8];    /* [4] indexes turbo_tbl (TrainingTurboSet) */
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ s8 unk_19;
    /* 0x1A */ s8 unk_1A;
    /* 0x1B */ s8 unk_1B;       /* esel_init_sub clears it, esel toggles bit 0 */
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20[8];   /* TrainingInit/TrainingWorkSet clear each */
    /* 0x30 */ s8 unk_30;
    /* 0x31 */ s8 unk_31;
    /* 0x32 */ s8 unk_32;
    /* 0x33 */ s8 unk_33;
    /* 0x34 */ s8 unk_34;
    /* 0x35 */ u8 unk_35[0xB];  /* no access seen; CS_TrainInit memsets all 0x40 */
} CS_TRAIN_WORK;
PLW_CHECK(CS_TRAIN_WORK, unk_18, 0x18);
PLW_CHECK(CS_TRAIN_WORK, unk_1C, 0x1C);
PLW_CHECK(CS_TRAIN_WORK, unk_20, 0x20);
PLW_CHECK(CS_TRAIN_WORK, unk_30, 0x30);
typedef char check_CS_TRAIN_WORK_size[(sizeof(CS_TRAIN_WORK) == 0x40) ? 1 : -1];

/* Option work, global CS_Option_Work at 0x517B50, size 0x80 (D16, 2026-11-25); the memory-card option save.
 * Widths from every CS_Option_Work access in asm/nonmatchings (16 TUs): bytes 0x00-0x0F, 0x1F and 0x40-0x50 are lb/sb
 * only; lwc1 at 0x10/0x14 (CS_ConfDefault sets CS_Adjust_X/Y from them, adj.c stores display_adjust_buff);
 * lhu/sh at 0x20-0x3E (bt.c copies button_config_buff halves); lq/sq 0x00/0x10 copy the block (CS_ConfDefault,
 * op_buff_set). Matched functions without an asm file were checked through their C. No access past 0x50.
 * Meanings UNVERIFIED unless noted. */
typedef struct CS_OPTION_WORK {
    /* 0x00 */ s8 unk_00[0x10]; /* game/sound options; [6] auto save (mc), [7] vibration bits per player (Vib_req) */
    /* 0x10 */ f32 unk_10;      /* display adjust X (CS_Adjust_X) */
    /* 0x14 */ f32 unk_14;      /* display adjust Y (CS_Adjust_Y) */
    /* 0x18 */ s8 unk_18[7];    /* [5] (0x1D) read with lb by CS_ConfigSet (net_1A1A30, matched; no asm file) */
    /* 0x1F */ s8 unk_1F;       /* bit flags: mc auto_save00 sets bits 0 and 1, net_1A1A30 reads it */
    /* 0x20 */ u16 unk_20[0x10]; /* button config (bt.c button_config_buff, net_1A1A30 copies 4 qwords to the net packet) */
    /* 0x40 */ s8 unk_40[0x40]; /* more game options (op_1A4C40 game_option_buff[2/3/8/9] -> [0..3]); mc sets [0x0E]-[0x10] */
} CS_OPTION_WORK;
PLW_CHECK(CS_OPTION_WORK, unk_10, 0x10);
PLW_CHECK(CS_OPTION_WORK, unk_1F, 0x1F);
PLW_CHECK(CS_OPTION_WORK, unk_20, 0x20);
PLW_CHECK(CS_OPTION_WORK, unk_40, 0x40);
typedef char check_CS_OPTION_WORK_size[(sizeof(CS_OPTION_WORK) == 0x80) ? 1 : -1];

extern SYS *Sys; /* 0x3F2570, gp-relative */
extern PLW player_work[2]; /* 0x481780, size 0xBA0 => sizeof(PLW) == 0x5D0 */

s32 pl_char_move(PLW *wk);
void hit_mark_sub(PLW *wk);
/* dm TU (hit detection). Signatures UNVERIFIED beyond what the matched callers show. */
s32 vs_no_hit_ck(PLW *wk);
s32 at_shl_ck(PLW *wk);
s32 hit_range_ck(PLW *wk1, PLW *wk2, HITBOX *b1, HITBOX *b2);
s32 _isdip(s32 a0, s32 a1); /* debug DIP switch query (st00) */
s32 cmd_236236p_check(PLW *wk, s8 *cmd); /* UNVERIFIED signatures below */
s32 super_ck(PLW *wk);
s32 super_ok_ck(PLW *wk);
void pl_super_set(PLW *wk);
void combo_punch(PLW *wk, s8 *cmd);
void pl_char_set(PLW *wk, s32 a1, s32 a2); /* UNVERIFIED arg types */

#endif
