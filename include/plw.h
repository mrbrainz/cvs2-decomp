#ifndef PLW_H
#define PLW_H
#include "common.h"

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
    /* 0x000 */ s8 unk_000; /* pl_ck_sub: must be 1 for attacker (active?) */
    /* 0x001 */ s8 char_id; /* character id (= chr_id, load_player); index into pl_piyo_ctr_tbl (damage_set) */
    /* 0x002 */ s8 unk_002; /* pls0f/10/11 shells set it to 1 after ef_char_set */
    /* 0x003 */ u8 unk_003; /* at_shl_ck: != 0xFF => true (shell/projectile owner?) */
    /* 0x004 */ s8 unk_004; /* damage_set: set to 1 on hit (with unk_005 = 1, unk_006 = 0, step = 0) */
    /* 0x005 */ s8 unk_005; /* hit_check_sub: 1 or 3 => do not snapshot (keep_p1/2). Action group when unk_004 == 1: 0 free/movement (pl_*_set below), 1 move1_exit_set, 4/5 win poses (pl_win_set), 6 sleep_param_set. UNVERIFIED names */
    /* 0x006 */ s8 unk_006; /* action within group 0 (unk_004 == 1, unk_005 == 0): 1 pl_sit_set/pl_stand_set, 2 pl_walk_set, 3 pl_delta_set/pl_to_ochi (air/fall), 4 pl_turn_set, 7 pl_special_set + pl_gc_set (guard cancel), 8 pl_super_set. cmd_ck_init/move (0x294320/0x294440) read own-facing lever instead of lever2 when the check flag byte 4 is set and (unk_004 != 1 or unk_006 is 7/8) */
    /* 0x007 */ s8 step; /* sub-state index, pl22_win switches on it */
    /* 0x008 */ s8 unk_008[0x8];
    /* 0x010 */ void (*move)(struct PLW *); /* move routine: *_set spawners store the per-frame routine (efct*_move, pls*_move, pshl*_move) right after Pull_work; UNVERIFIED */
    /* 0x014 */ struct PLW *link; /* link to a partner work: efct/free14 spawners store the parent wk in the child; pl05 sp12/sp22/sp84 wait for it to clear (== 0); UNVERIFIED */
    /* 0x018 */ struct PLW *owner; /* calc_main: damage source when at_shl_ck(wk) (projectile's owner) */
    /* 0x01C */ s16 timer; /* generic countdown (402 uses: x = timer - 1; timer = x; if x == 0) in pl, pls and dm files; dm03/dm06 compare with Sys+0xE; UNVERIFIED */
    /* 0x01E */ s16 timer2; /* second countdown (set 0x1E/0x30, decremented like timer); UNVERIFIED */
    /* 0x020 */ s8 unk_020; /* pls10/11: anim arg of ef_char_set (byte) */
    /* 0x021 */ s8 unk_021; /* byte; m2c s8 accesses */
    /* 0x022 */ s8 unk_022; /* pls10/11: anim arg of ef_char_set (byte) */
    /* 0x023 */ s8 unk_023; /* byte; m2c s8 accesses */
    /* 0x024 */ s8 unk_024; /* byte; m2c s8 accesses */
    /* 0x025 */ s8 unk_025; /* plt_chg (0x29A390), plt_sub_reset (0x29A540): byte on PLW wk; UNVERIFIED */
    /* 0x026 */ s8 unk_026; /* efct04_int (0x17B130), efct07_int (0x17B440), exp10_int (0x27AB00) and 23 more *_int: byte init; UNVERIFIED */
    /* 0x027 */ s8 unk_027; /* same *_int initialisers as unk_026 (efct04_int 0x17B130, efct07_int 0x17B440); UNVERIFIED */
    /* 0x028 */ s32 disp_flags; /* display flag word: continue.c sets 0x40421 on the fade_screen work; dm03/06/08 clear 0xE, set 0x4000; pls05/08 set 0x20; UNVERIFIED */
    /* 0x02C */ void *unk_02C; /* m2c void** accesses on PLW vars (4) */
    /* 0x030 */ union {
        f32 unk_030; /* dm06_id0f_move (0x16A3C0): unk_030 += unk_054 (f32); dm09_akebono_set2 (0x170120) stores 0 as a raw word; UNVERIFIED */
        struct {
            /* 0x030 */ s32 unk_030_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x034 */ union {
        f32 unk_034; /* dm09_akebono_set2 (0x170120) stores 0 as a raw word next to unk_030/unk_038; f32 by the 0x30/0x38 pattern; UNVERIFIED */
        struct {
            /* 0x034 */ s32 unk_034_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x038 */ union {
        f32 unk_038; /* dm09_akebono_set2 (0x170120) = 0x42DC0000 (110.0f bits), continue_fade (0x151D40) = 0xC1400000 (-12.0f bits): float stored as raw word; UNVERIFIED */
        struct {
            /* 0x038 */ s32 unk_038_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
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
    /* 0x046 */ s16 unk_046; /* M2C_FIELD on PLW *: s16 x14 in efct0b_int2 0x17d390, free_int_0028A7E0 0x28a7e0, efct_int_0028A8A0 0x28a8a0 +4 more; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x048 */ union {
        f32 unk_048; /* f32 (19 uses on wk): -= 0.1f, *= 0.8f next to unk_04C; one s32 store of 0x3F3D70A4 (0.74f bits) stays M2C_FIELD */
        struct {
            /* 0x048 */ s32 unk_048_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x04C */ union {
        f32 unk_04C; /* f32 (17 uses): -= 0.1f, *= 1.2f, -= parent unk_04C / 40 */
        struct {
            /* 0x04C */ s32 unk_04C_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x050 */ union {
        f32 unk_050; /* pls1b_move6 (0x281880): = parent unk_050 (f32); pshl26_04_int (0x2B3300) = 0x3F800000 (1.0f bits); UNVERIFIED */
        struct {
            /* 0x050 */ s32 unk_050_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x054 */ union {
        f32 unk_054; /* f32: 56 f32 M2C_FIELD accesses on PLW * (D10 survey 2026-11-23); s32 stores of 0 and 0x3B800000 (1/256f bits) paired with unk_058; maybe f32 written as bits */
        struct {
            /* 0x054 */ s32 unk_054_bits; /* raw-word view: integer stores of float bit patterns (0x3F800000 = 1.0f) compile as sw, keep them here */
        };
    };
    /* 0x058 */ union {
        f32 unk_058; /* f32: 62 f32 M2C_FIELD accesses on PLW * (D10 survey 2026-11-23); see unk_054 */
        struct {
            /* 0x058 */ s32 unk_058_bits; /* raw-word view: integer stores of float bit patterns (0x3F800000 = 1.0f) compile as sw, keep them here */
        };
    };
    /* 0x05C */ union {
        f32 unk_05C; /* M2C_FIELD on PLW *: f32 x41, s32 x1 in ex_model_002 0x1a8aa0, ge_model_003 0x157d00, ge_model_006 0x1582a0 +12 more; D10 2026-11-23, meaning UNVERIFIED */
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
        f32 scale_x; /* f32: 17 f32 M2C_FIELD accesses on PLW * (D10 survey 2026-11-23); = 0x3F800000 (1.0f bits) with 0x068/0x06C, 0 on spawn; UNVERIFIED */
        struct {
            /* 0x064 */ s32 scale_x_bits; /* raw-word view: integer stores of float bit patterns (0x3F800000 = 1.0f) compile as sw, keep them here */
        };
    };
    /* 0x068 */ union {
        f32 scale_y; /* f32: 16 f32 M2C_FIELD accesses on PLW * (D10 survey 2026-11-23); see scale_x; UNVERIFIED */
        struct {
            /* 0x068 */ s32 scale_y_bits; /* raw-word view: integer stores of float bit patterns (0x3F800000 = 1.0f) compile as sw, keep them here */
        };
    };
    /* 0x06C */ union {
        f32 scale_z; /* f32: 16 f32 M2C_FIELD accesses on PLW * (D10 survey 2026-11-23); see scale_x; UNVERIFIED */
        struct {
            /* 0x06C */ s32 scale_z_bits; /* raw-word view: integer stores of float bit patterns (0x3F800000 = 1.0f) compile as sw, keep them here */
        };
    };
    /* 0x070 */ union {
        f32 unk_070; /* dm09_01_0002 (0x16EF40): f32 on PLW wk; UNVERIFIED */
        struct {
            /* 0x070 */ s32 unk_070_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x074 */ union {
        f32 unk_074; /* dm02_move_016 (0x165700), dm09_01_0002 (0x16EF40): f32; UNVERIFIED */
        struct {
            /* 0x074 */ s32 unk_074_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x078 */ union {
        f32 unk_078; /* dm09_01_0000 (0x16EC40), dm09_01_0002 (0x16EF40): f32; UNVERIFIED */
        struct {
            /* 0x078 */ s32 unk_078_bits; /* raw-word view: integer stores of float bit patterns compile as sw (D10 2026-11-23) */
        };
    };
    /* 0x07C */ union {
        f32 unk_07C; /* M2C_FIELD on PLW *: f32 x49, u32 x2, s32 x1 in ex_model_002 0x1a8aa0, ge_model_003 0x157d00, ge_model_006 0x1582a0 +16 more; D10 2026-11-23, meaning UNVERIFIED */
        struct {
            /* 0x07C */ s32 unk_07C_bits; /* raw-word view of unk_07C (s32 stores of float bits) */
        };
    };
    /* 0x080 */ union {
        f32 unk_080; /* M2C_FIELD on PLW *: f32 x40, s32 x3, u32 x2 in ex_model_002 0x1a8aa0, ge_model_003 0x157d00, ge_model_006 0x1582a0 +12 more; D10 2026-11-23, meaning UNVERIFIED */
        struct {
            /* 0x080 */ s32 unk_080_bits; /* raw-word view of unk_080 (s32 stores of float bits) */
        };
    };
    /* 0x084 */ union {
        f32 unk_084; /* M2C_FIELD on PLW *: f32 x3, u32 x2, s32 x1 in st02_06_move 0x2cbd70, dm03_tbl_set 0x166850, dm06_tbl_set 0x168ca0 +2 more; D10 2026-11-23, meaning UNVERIFIED */
        struct {
            /* 0x084 */ s32 unk_084_bits; /* raw-word view of unk_084 (s32 stores of float bits) */
        };
    };
    /* 0x088 */ s16 unk_088; /* m2c s16 accesses (4) */
    /* 0x08A */ s8 unk_08A[0x1];
    /* 0x08B */ s8 unk_08B; /* byte */
    /* 0x08C */ s8 unk_08C; /* efct_180450: = parent unk_548 (owner player slot?) */
    /* 0x08D */ s8 unk_08D[0x1];
    /* 0x08E */ s8 unk_08E; /* efct_180450: cleared on spawn */
    /* 0x08F */ s8 unk_08F; /* pl24_sp60 (0x23EA80), pl24_sp6a (0x23F440): byte; UNVERIFIED */
    /* 0x090 */ s32 vel_x; /* x velocity, 16.16 (pos_fx_x += vel_x); dm_rate_set: dm_vector_tbl[.][0], negated when unk_185 == 0; UNVERIFIED */
    /* 0x094 */ s32 vel_y; /* y velocity, 16.16 (pos_fx_y += vel_y; launches 0x40000-0x70000); dm_rate_set: dm_vector_tbl[.][2]; UNVERIFIED */
    /* 0x098 */ s32 acc_x; /* x acceleration, 16.16 (vel_x += acc_x); dm_rate_set: dm_vector_tbl[.][1], negated with vel_x; UNVERIFIED */
    /* 0x09C */ s32 acc_y; /* y acceleration, 16.16 (vel_y += acc_y; gravity -0x4000..-0x8000); dm_rate_set: dm_vector_tbl[.][3]; UNVERIFIED */
    /* 0x0A0 */ CHAR_DATA *cd; /* &pl_table_bin[slot] (load_player, pl_local_work_init) */
    /* 0x0A4 */ s8 dir; /* non-zero mirrors box x offset (hit_range_ck); set from opp_dir (pl22_win0) */
    /* 0x0A5 */ s8 unk_0A5[0x1];
    /* 0x0A6 */ s16 disp_prio; /* pls0f/10/11 shells copy it from the parent PLW next to dir (draw priority/layer?); UNVERIFIED */
    /* 0x0A8 */ s8 unk_0A8[0x4];
    /* 0x0AC */ s16 unk_0AC; /* pls1b_int1 (0x2810C0): s16 M2C_FIELD on PLW wk; UNVERIFIED */
    /* 0x0AE */ s8 unk_0AE[0x1];
    /* 0x0AF */ s8 unk_0AF; /* damage_set: index into hit_keeper[] */
    /* 0x0B0 */ s8 frm_03; /* char_set3: frame->unk_03 */
    /* 0x0B1 */ s8 frm_02; /* char_set3: frame->unk_02 */
    /* 0x0B2 */ s8 frm_time; /* char_set3: frame->time; pl_char_move decrements, advances on 0 */
    /* 0x0B3 */ u8 frm_flags; /* char_set3: frame->flags; 0xFF when the animation ended (pl_char_move) */
    /* 0x0B4 */ s16 frm_sprite; /* char_set3: frame->sprite */
    /* 0x0B6 */ u8 frm_0E; /* char_set3: frame->unk_0E */
    /* 0x0B7 */ s8 unk_0B7[0x1];
    /* 0x0B8 */ PL_FRAME *frame; /* current animation frame data */
    /* 0x0BC */ s8 unk_0BC[0x84];
    /* 0x140 */ s8 unk_140; /* damage_set: set to 1 by counters */
    /* 0x141 */ s8 unk_141; /* damage_set: set to 2 on guard crush */
    /* 0x142 */ u8 strength; /* hit_check_sub: snapshotted into keep_p[3] */
    /* 0x143 */ u8 hit_parts; /* pl_ck_sub (attacker): +1 head, +2 body, +4 foot hurtbox touched */
    /* 0x144 */ s16 vital; /* pl_ck_sub: cleared on defender in the _isdip(0,6) debug hit; calc_main: < 0 => KO (vital? UNVERIFIED) */
    /* 0x146 */ s16 unk_146; /* calc_die_set (0x14BCE0), pshl1d_02_int (0x2ABD60), pshl26_04_int: s16 M2C_FIELD on PLW wk; UNVERIFIED */
    /* 0x148 */ s16 vital_max; /* def_calc: max of unk_144 (vital max? guts thresholds 15%/30%) */
    /* 0x14A */ s8 unk_14A[0x1];
    /* 0x14B */ s8 unk_14B; /* dm_set_poison: set to 1 */
    /* 0x14C */ u8 unk_14C; /* pl_ck_sub: attacker must have 0 */
    /* 0x14D */ s8 hitstop; /* hs_timer_set: freeze frames from hs_timer_tbl (both players) */
    /* 0x14E */ s8 unk_14E; /* damage_set: 16 (attacker) / 8 or 0 (defender) on some counters */
    /* 0x14F */ s8 unk_14F[0x4];
    /* 0x153 */ s8 unk_153; /* damage_set: attacker set to 1 when the hit/guard path runs */
    /* 0x154 */ s8 unk_154[0x1];
    /* 0x155 */ s8 unk_155; /* damage_set: case 6 needs attacker == 1 */
    /* 0x156 */ s8 unk_156; /* damage_set: case 11 needs attacker == 1 */
    /* 0x157 */ s8 unk_157; /* pl_ck_sub: defender gate (with unk_1CE, unk_183) */
    /* 0x158 */ s8 unk_158[0x1];
    /* 0x159 */ s8 unk_159; /* grd_enable_ck: != -1 (with unk_1D0 == 3) allows auto-guard */
    /* 0x15A */ s16 unk_15A; /* pl_ck_sub: attacker; non-zero bypasses the unk_157 gate; chg_ck_init 0x294730: non-zero sets the charge time to 1 frame instead of the table's first byte (0x3C); UNVERIFIED ; A-groove custom combo timer: pl_mv0F2 copies meter here, timer_dec_sub drains 1 per 3 frames into 0x1E2 (docs/mechanics.md Groove system) */
    /* 0x15C */ u8 unk_15C; /* atck_calc: attack level 0..3 => damage x82/100/117/130% (x80% more if opp also 3); UNVERIFIED */
    /* 0x15D */ s8 unk_15D; /* pl_ck_sub: attacker; non-zero ignores defender frame->unk_0D == -1 */
    /* 0x15E */ s8 unk_15E; /* pl_ck_sub: attacker must have 0 */
    /* 0x15F */ s8 counter_hit; /* calc_main: defender non-zero => damage x120/100 (counter hit?) */
    /* 0x160 */ HITBOX *hurt_tbl[3]; /* hurtbox tables: [0] head, [1] body, [2] foot (pl_ck_sub, hit_mark_*) */
    /* 0x16C */ HITBOX *box_tbl3; /* pl_type_set: 4th box table of the hit file (meaning unknown; hurt set byte 3?) */
    /* 0x170 */ ATKBOX *atk_tbl; /* attack box table, 32-byte entries, indexed by frame->atk_idx */
    /* 0x174 */ u8 *hurt_sets; /* pl_type_set: hit file 8-byte hurt sets; hurt_idx = hurt_sets + frame->hurt_set * 8 */
    /* 0x178 */ u8 *hurt_idx; /* current frame's index into hurt_tbl[0..2]; 0 = part absent */
    /* 0x17C */ s8 unk_17C[0x7];
    /* 0x183 */ u8 unk_183; /* pl_ck_sub: defender; compared with atk->unk_1F */
    /* 0x184 */ u8 combo_cnt; /* calc_main: defender combo scaling input (hit count?) */
    /* 0x185 */ u8 unk_185; /* hit_back_sub/dm_rate_set: 0 => pushback/launch x negated (side) */
    /* 0x186 */ s8 unk_186[0x1];
    /* 0x187 */ s8 unk_187; /* hs_timer_set: -1 on defender => use 2nd pair of hs_timer_tbl row (guard? UNVERIFIED) */
    /* 0x188 */ s8 unk_188; /* damage_set: = ATKBOX+0x09 */
    /* 0x189 */ s8 unk_189[0x2];
    /* 0x18B */ s8 unk_18B; /* damage_set: = ATKBOX+0x0A */
    /* 0x18C */ s8 unk_18C[0x2];
    /* 0x18E */ s8 unk_18E; /* damage_set: guard flag? 1 on guard, 0 on hit/crush */
    /* 0x18F */ s8 unk_18F; /* damage_set: cleared on hit */
    /* 0x190 */ s8 unk_190[0x4];
    /* 0x194 */ s8 unk_194; /* damage_set: cleared on hit */
    /* 0x195 */ s8 unk_195; /* byte */
    /* 0x196 */ s8 unk_196[0x4];
    /* 0x19A */ u8 unk_19A; /* damage_set: cleared on hit if set */
    /* 0x19B */ s8 unk_19B[0x2];
    /* 0x19D */ u8 unk_19D; /* pl_ck_sub: defender; equal to atk->unk_0E => no hit (unless at_shl_ck) */
    /* 0x19E */ s8 unk_19E[0x3];
    /* 0x1A1 */ u8 unk_1A1; /* hs_timer_set: defender non-zero => hitstop at least 16 */
    /* 0x1A2 */ s8 unk_1A2; /* damage_set: non-zero => cannot guard ; dm_grd_piyo: 60 after guard crush (UNVERIFIED crush stun) */
    /* 0x1A3 */ s8 unk_1A3[0x1];
    /* 0x1A4 */ s8 super_freeze; /* super freeze flag per docs/mechanics.md (sp_gauge_sub 0x271D60 skips on own/opp 0x1A4; player_move 0x193DF8 clears it for both players); 267 src uses e.g. game_move_sub (0x193D90), pl00_sp41 (0x1C4870); read as u8 in drafts; UNVERIFIED name */
    /* 0x1A5 */ s8 unk_1A5; /* M2C_FIELD on PLW *: s8 x2 in em_read4 0x186a20, em_read50 0x186b50; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x1A6 */ s8 unk_1A6; /* damage_set: cleared at start */
    /* 0x1A7 */ s8 guard_delay; /* damage_set: set to 120 on hit ; timer_dec_sub: guard bar regen delay (0x1A9 regen only at 0) */
    /* 0x1A8 */ s8 unk_1A8[0x1];
    /* 0x1A9 */ s8 guard_bar; /* damage_set: guard bar? reduced by guard-crush value; < 0 => crush ; guard bar current; max 0x1A8 = 48 (P 38, K 43, gc_init 0x267990); +1 per 0x1AA tick (gc_ctr_set) */
    /* 0x1AA */ s8 unk_1AA[0x4];
    /* 0x1AE */ u8 unk_1AE; /* damage_set: attacker non-zero => guard-crush /2 */
    /* 0x1AF */ u8 unk_1AF; /* cmd_sp_upper_ck: set to 1 on super ; pl_super_set 0x2745F0 and pl_oricom_set also set 1 */
    /* 0x1B0 */ s8 unk_1B0; /* damage_set: = ATKBOX+0x1C ; knockdown ground time: pl_dm43 adds 8 (+15 C/P/S two-punch option), pl_dm44 counts it down then getup */
    /* 0x1B1 */ s8 unk_1B1[0x2];
    /* 0x1B3 */ s8 hb_step; /* hit_back_sub: index into the hit_back_tbl list (stun frame counter) */
    /* 0x1B4 */ s8 unk_1B4[0x2];
    /* 0x1B6 */ u8 opp_dir; /* dm guard checks: dir == opp_dir means facing the opponent; pl_lever_set swaps lever2 L/R when != 0; direction toward opponent, UNVERIFIED */
    /* 0x1B7 */ u8 unk_1B7; /* grd_enable_ck: 0 = standing guard (pl_char_set 1,12), 1 = crouching (1,15) on auto-guard */
    /* 0x1B8 */ u8 unk_1B8; /* hit_mark_set: incremented per hit spark */
    /* 0x1B9 */ s8 unk_1B9[0x15];
    /* 0x1CE */ s8 unk_1CE; /* pl_ck_sub: defender gate */
    /* 0x1CF */ s8 unk_1CF; /* damage_set: = unk_005 (previous state snapshot) */
    /* 0x1D0 */ s8 unk_1D0; /* damage_set: = unk_006 */
    /* 0x1D1 */ s8 unk_1D1; /* damage_set: = step */
    /* 0x1D2 */ u8 unk_1D2; /* dm_set_down/vec/ashi: set to 1 (knockdown pending?); dm_set_tobi clears unless attacker unk_15A */
    /* 0x1D3 */ u8 unk_1D3; /* hit_back_sub: 1 while pushback runs */
    /* 0x1D4 */ s8 unk_1D4[0x2];
    /* 0x1D6 */ u8 unk_1D6; /* cmd_sp_upper_ck: must be 0 to allow super */
    /* 0x1D7 */ s8 unk_1D7[0x2];
    /* 0x1D9 */ u8 unk_1D9; /* pl22_win2: index into win_chr_tbl */
    /* 0x1DA */ s8 unk_1DA[0x3];
    /* 0x1DD */ u8 em_level; /* calc_main: column of atck_level_tbl (0..31) */
    /* 0x1DE */ s8 unk_1DE[0x2];
    /* 0x1E0 */ s8 unk_1E0; /* pl02_jatck00 (0x1C9A50), pl06_sp03 (0x1D52B0) and 22 other pl* uses; drafts read it as u8; UNVERIFIED */
    /* 0x1E1 */ s8 unk_1E1[0x1];
    /* 0x1E2 */ s16 sp_gauge; /* calc_main: gauge-like (56/112/168 thresholds) in group 0 ; = super meter (super_calc caps C168/A144/P192/S100/N216/K72, docs/mechanics.md Groove system) */
    /* 0x1E4 */ s8 unk_1E4[0x5];
    /* 0x1E9 */ s8 groove; /* calc_main: switch -1..5 (groove? UNVERIFIED) ; groove id 0 C 1 A 2 P 3 S 4 N 5 K (super_calc table index 0x1E9+1) ; super_ck/super3_ck/combo_calc super costs (docs/mechanics.md) */
    /* 0x1EA */ s8 unk_1EA[0x3];
    /* 0x1ED */ s8 unk_1ED; /* grd_enable_ck: 0 => cannot guard (auto-guard / frame attr 3) ; pl_ism_set: groove ability flag, C only (air guard, UNVERIFIED) */
    /* 0x1EE */ s8 unk_1EE[0x3];
    /* 0x1F1 */ s8 unk_1F1; /* cmd_gc00_ck (0x1C3860): == 1 enables guard-cancel check (arg0 is PLW: pl00_special_ck 0x1C37B0 passes it as PLW*; uses dir/opp_dir); UNVERIFIED */
    /* 0x1F2 */ s8 unk_1F2[0x5];
    /* 0x1F7 */ u8 unk_1F7; /* total_calc: both players 0 => low-vital announcer voice allowed */
    /* 0x1F8 */ s8 unk_1F8[0x1];
    /* 0x1F9 */ s8 unk_1F9; /* pl00_atck (0x1C3020), pl00_jatck_set (0x1C35D0) and 48 other pl* atck uses; UNVERIFIED */
    /* 0x1FA */ u8 unk_1FA; /* hit_back_sub: frames to skip moving x */
    /* 0x1FB */ u8 unk_1FB; /* damage_set: src non-zero skips the counter switch */
    /* 0x1FC */ s16 wait_timer; /* countdown (= 0xB4 = 180, 8, or pl_speech(wk, frm_03)); pl11/pl1f set it from unk_49A & 0xF; UNVERIFIED */
    /* 0x1FE */ u16 unk_1FE; /* player_move (0x266FC0): lhu/sh priority counter per player (+0x1FE, +0x7CE) */
    /* 0x200 */ s16 sp_id; /* cmd_sp_upper_ck: set to 3 */
    /* 0x202 */ s16 target_dist; /* m2c s16 accesses (5) */
    /* 0x204 */ u16 atck_btn; /* latched attack buttons: pl_atck_ck stores lever_trg when lever_trg & 0x770; pl_touroku ORs lever_trg in; cleared on landing/jatck; UNVERIFIED */
    /* 0x206 */ u16 lever_act; /* pl_lever_set: copy of lever (facing-adjusted hold), zeroed when pl_win_ck == 1; & 1 allows guard with unk_159; UNVERIFIED */
    /* 0x208 */ s16 max_timer; /* calc_main: groove-mode flag (max/rage?) for groups 3-5 ; MAX/rage timer: S MAX flag (drains meter 1 per 10f), K rage 1080f, N MAX countdown */
    /* 0x20A */ s16 unk_20A; /* damage_set: = pl_piyo_ctr_tbl[unk_001], then 180 (stun timer?) */
    /* 0x20C */ s16 unk_20C; /* M2C_FIELD on PLW *: s16 x5 in cptrans_player 0x13dd50, efct08_mask_mov 0x17bad0, efct08_nail_mov 0x17c2a0 +2 more; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x20E */ s16 ground_y; /* floor height: pl06/pl26/pl2a compare pos_y with it (landing, +8/+0x28 margins), pl2a sets pos_y = ground_y; UNVERIFIED */
    /* 0x210 */ s16 anim_kind; /* pl_char_set: kind (index into anim_kinds) */
    /* 0x212 */ s8 unk_212[0x2];
    /* 0x214 */ s16 hit_x_other; /* hit_range_ck: world x of the other box (written on the 2nd PLW arg) */
    /* 0x216 */ s16 hit_x_self;
    /* 0x218 */ s16 hit_y_other;
    /* 0x21A */ s16 hit_y_self;
    /* 0x21C */ HITPOS hit_pos[3]; /* per hurtbox part, saved by pl_ck_sub, restored by hit_mark_head/body/foot */
    /* 0x234 */ s16 hit_dist[3]; /* |dx|+|dy| per part (lh in pl_ck_sub); hit_mark_set compares with lhu, picks the smallest */
    /* 0x23A */ s16 unk_23A; /* M2C_FIELD on PLW *: s16 x4 in timer_dec_sub 0x268130, training_check 0x196180, pl_mv0F2 0x26c7a0; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x23C */ s32 anim_no; /* pl_char_set: animation number within kind */
    /* 0x240 */ s8 unk_240[0x6];
    /* 0x246 */ s16 unk_246; /* pl_type_set (0x272A14): = unk_148 * 30 / 100 (30% of vital), copied to unk_144 when Sys->unk_030 == 0x40; compared with unk_144 in pl_266FC0/pl_2960A0 (vital <= 30% checks); D21 2026-11-23, meaning UNVERIFIED */
    /* 0x248 */ s8 unk_248[0x4];
    /* 0x24C */ s16 hit_mark_x; /* hit_mark_sub: spark x = midpoint of hit_x_self/hit_x_other */
    /* 0x24E */ s16 hit_mark_y; /* hit_mark_sub: spark y = midpoint of hit_y_self/hit_y_other */
    /* 0x250 */ s8 unk_250; /* damage_set: 1 on counters */
    /* 0x251 */ s8 unk_251; /* damage_set: 1 / -1 on counters */
    /* 0x252 */ s8 unk_252[0x5];
    /* 0x257 */ s8 unk_257; /* grd_enable_ck: cleared */
    /* 0x258 */ s8 unk_258[0x80];
    /* 0x2D8 */ s8 unk_2D8[4]; /* cmd_sp_upper_ck: passed to cmd_236236p_check/combo_punch; size unknown */
    /* 0x2DC */ s8 unk_2DC[0xa8];
    /* 0x384 */ void *rate_tbl; /* velocity table: pl24 loads vel_x/vel_y/acc_x/acc_y from +0x10/+0x14/+0x18/+0x1C (s32, like dm_vector_tbl); UNVERIFIED */
    /* 0x388 */ void *unk_388; /* M2C_FIELD on PLW *: void* x2 in pl_walk_rate 0x2723b0; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x38C */ void *unk_38C; /* M2C_FIELD on PLW *: void* x8 in rate_dash1 0x2993d0; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x390 */ void *unk_390; /* M2C_FIELD on PLW *: void* x2 in rate_escape0 0x299a60; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x394 */ s32 *unk_394; /* M2C_FIELD on PLW *: s32* x2 in rate0e_run0 0x1f5ea0, rate_run0 0x299670; D10 2026-11-23, meaning UNVERIFIED */
    /* 0x398 */ ATKBOX *hit_atk; /* defender: attack entry that hit (pl_ck_sub); hit_checker -> dm_data_set if set */
    /* 0x39C */ struct PLW *hit_from; /* defender: attacking PLW (pl_ck_sub) */
    /* 0x3A0 */ u32 *anim_kinds; /* pl_type_set: anim file + u32[0]; offsets of per-kind frame-offset lists */
    /* 0x3A4 */ u8 *unk_3A4; /* char_set3: unk_3A8 + frame->unk_0A * 4 */
    /* 0x3A8 */ u8 *unk_3A8; /* pl_type_set: hit file + u32[0] (4-byte entries) */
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
    /* 0x490 */ s8 unk_490; /* em_yoke_set/em_eye_set (0x184F40) clear it; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x491 */ s8 unk_491; /* em_eye_set (0x184F40), em_move_exit (0x18B2B0) clear it; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x492 */ s8 unk_492; /* em_move/read06 (0x185790)/read1b (0x186320) store 0/1/3 (16 em_184520 fns); em_184520 CPU AI script state; UNVERIFIED */
    /* 0x493 */ s8 unk_493; /* em routine index: em_move_exit (0x18B2B0) etc. call a fn table with (u8) of it, stores 0/8; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x494 */ s8 unk_494; /* em_read (0x185060): == 0 => first read, then set 1; em_reset1 (0x18B730) clears; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x495 */ s8 unk_495[0x5];
    /* 0x49A */ s16 unk_49A; /* pl11/pl1f: wait_timer = unk_49A & 0xF when unk_549 != 0; UNVERIFIED */
    /* 0x49C */ s8 unk_49C[0x9];
    /* 0x4A5 */ u8 unk_4A5; /* em_read62 decrements (lbu); em_184520 compares as u8 */
    /* 0x4A6 */ s8 unk_4A6[0x2];
    /* 0x4A8 */ u16 unk_4A8; /* em_read70 (0x188270), em_reset1 (0x18B730): u16 store; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x4AA */ s16 unk_4AA; /* read06 (0x185790), read1b (0x186320): = a0_read(2) (script operand); em_184520 CPU AI script state; UNVERIFIED */
    /* 0x4AC */ s8 unk_4AC; /* eye_reset (0x184A90): copied into unk_4AD; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x4AD */ s8 unk_4AD; /* eye_reset (0x184A90): = unk_4AC, used as index (x4); em_184520 CPU AI script state; UNVERIFIED */
    /* 0x4AE */ s8 unk_4AE; /* em_move06 (0x18A300), read06 (0x185790): cleared; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x4AF */ s8 unk_4AF[0x2];
    /* 0x4B1 */ s8 unk_4B1; /* eye_reset (0x184A90), em_read92 (0x1884C0): store 0/1; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x4B2 */ u8 unk_4B2; /* em_reada0/a4 read with lbu */
    /* 0x4B3 */ s8 unk_4B3[0x1];
    /* 0x4B4 */ s32 unk_4B4; /* em_read (0x185060) saves the script pointer here (fa_wk_4B4); em_reset1/taiki_reset set it; em_184520 CPU AI script state; UNVERIFIED */
    /* 0x4B8 */ s32 unk_4B8; /* em_read (0x185060) saves a script pointer; next_read0 (0x1851F0) restores unk_4C4 from it; UNVERIFIED */
    /* 0x4BC */ s32 unk_4BC; /* em_read (0x185060) saves a script pointer (fa_wk_4BC); UNVERIFIED */
    /* 0x4C0 */ s32 unk_4C0; /* em_read (0x185060) saves a script pointer; eye_reset (0x184A90) = a0_adrs_ret(); UNVERIFIED */
    /* 0x4C4 */ s32 unk_4C4; /* em script read pointer: em_read (0x185060) a0 = it, then stores the advanced pointer; next_read0 (0x1851F0) = unk_4B8; UNVERIFIED */
    /* 0x4C8 */ s8 unk_4C8[0x8];
    /* 0x4D0 */ s16 unk_4D0; /* cont_player_id_return (0x150F80), continue_move (0x150AE0): player 1 value < player 0 value picks the continue side; UNVERIFIED meaning */
    /* 0x4D2 */ s8 unk_4D2[0x12];
    /* 0x4E4 */ s32 unk_4E4; /* stage_init (0x191220) sw zero %lo(player_work+0x4E4) / +0xAB4; UNVERIFIED meaning */
    /* 0x4E8 */ s32 unk_4E8; /* stage_init (0x191220): = unk_530 - 50000, clamped to >= -999999; UNVERIFIED meaning */
    /* 0x4EC */ u16 *unk_4EC; /* sel_stage (0x1B8B10), esel_sel_stg (0x2E5970): pointer to a u16 input block, [2] & 0x8770 tested; UNVERIFIED meaning */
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
        s8 unk_518[0x28]; /* byte table: unk_518[0x15], [0x22], [0x26] (body.c) etc. */
        struct {
            /* 0x518 */ s8 pad_518[0x18]; /* overlay padding */
            /* 0x530 */ s32 unk_530; /* stage_init (0x191220) lw %lo(player_work+0x530); UNVERIFIED meaning */
            /* 0x534 */ s8 unk_534[0xa];
            /* 0x53E */ s16 unk_53E; /* stage_init (0x191220) sh zero %lo(player_work+0x53E) / +0xB0E; body.c also reads it as *(s16 *)&unk_518[0x26] */
        };
    };
    /* 0x540 */ s16 unk_540; /* SerifuInit (0x3426B0) sets it to 180 (0xB4) on both players; UNVERIFIED meaning */
    /* 0x542 */ s8 unk_542; /* SerifuInit clears it on both players (was unk_518[0x2A]); UNVERIFIED meaning */
    /* 0x543 */ s8 unk_543[0x3];
    /* 0x546 */ s16 unk_546; /* M2C_FIELD on PLW *: s16 x2 in to_game_init 0x19f5f0, to_continue_init 0x19f690; D10 2026-11-23, meaning UNVERIFIED */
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
PLW_CHECK(PLW, unk_000, 0x0);
PLW_CHECK(PLW, char_id, 0x1);
PLW_CHECK(PLW, unk_002, 0x2);
PLW_CHECK(PLW, unk_003, 0x3);
PLW_CHECK(PLW, unk_004, 0x4);
PLW_CHECK(PLW, unk_005, 0x5);
PLW_CHECK(PLW, unk_006, 0x6);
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
PLW_CHECK(PLW, unk_024, 0x24);
PLW_CHECK(PLW, unk_025, 0x25);
PLW_CHECK(PLW, unk_026, 0x26);
PLW_CHECK(PLW, unk_027, 0x27);
PLW_CHECK(PLW, disp_flags, 0x28);
PLW_CHECK(PLW, unk_02C, 0x2c);
PLW_CHECK(PLW, unk_030, 0x30);
PLW_CHECK(PLW, unk_030_bits, 0x30);
PLW_CHECK(PLW, unk_034, 0x34);
PLW_CHECK(PLW, unk_034_bits, 0x34);
PLW_CHECK(PLW, unk_038, 0x38);
PLW_CHECK(PLW, unk_038_bits, 0x38);
PLW_CHECK(PLW, pos_fx_x, 0x3c);
PLW_CHECK(PLW, pos_x_frac, 0x3c);
PLW_CHECK(PLW, pos_x, 0x3e);
PLW_CHECK(PLW, pos_fx_y, 0x40);
PLW_CHECK(PLW, pos_y_frac, 0x40);
PLW_CHECK(PLW, pos_y, 0x42);
PLW_CHECK(PLW, unk_046, 0x46);
PLW_CHECK(PLW, unk_048, 0x48);
PLW_CHECK(PLW, unk_048_bits, 0x48);
PLW_CHECK(PLW, unk_04C, 0x4c);
PLW_CHECK(PLW, unk_04C_bits, 0x4c);
PLW_CHECK(PLW, unk_050, 0x50);
PLW_CHECK(PLW, unk_050_bits, 0x50);
PLW_CHECK(PLW, unk_054, 0x54);
PLW_CHECK(PLW, unk_054_bits, 0x54);
PLW_CHECK(PLW, unk_058, 0x58);
PLW_CHECK(PLW, unk_058_bits, 0x58);
PLW_CHECK(PLW, unk_05C, 0x5c);
PLW_CHECK(PLW, unk_05C_bits, 0x5c);
PLW_CHECK(PLW, alpha, 0x60);
PLW_CHECK(PLW, alpha_bits, 0x60);
PLW_CHECK(PLW, scale_x, 0x64);
PLW_CHECK(PLW, scale_x_bits, 0x64);
PLW_CHECK(PLW, scale_y, 0x68);
PLW_CHECK(PLW, scale_y_bits, 0x68);
PLW_CHECK(PLW, scale_z, 0x6c);
PLW_CHECK(PLW, scale_z_bits, 0x6c);
PLW_CHECK(PLW, unk_070, 0x70);
PLW_CHECK(PLW, unk_070_bits, 0x70);
PLW_CHECK(PLW, unk_074, 0x74);
PLW_CHECK(PLW, unk_074_bits, 0x74);
PLW_CHECK(PLW, unk_078, 0x78);
PLW_CHECK(PLW, unk_078_bits, 0x78);
PLW_CHECK(PLW, unk_07C, 0x7c);
PLW_CHECK(PLW, unk_07C_bits, 0x7c);
PLW_CHECK(PLW, unk_080, 0x80);
PLW_CHECK(PLW, unk_080_bits, 0x80);
PLW_CHECK(PLW, unk_084, 0x84);
PLW_CHECK(PLW, unk_084_bits, 0x84);
PLW_CHECK(PLW, unk_088, 0x88);
PLW_CHECK(PLW, unk_08B, 0x8b);
PLW_CHECK(PLW, unk_08C, 0x8c);
PLW_CHECK(PLW, unk_08E, 0x8e);
PLW_CHECK(PLW, unk_08F, 0x8f);
PLW_CHECK(PLW, vel_x, 0x90);
PLW_CHECK(PLW, vel_y, 0x94);
PLW_CHECK(PLW, acc_x, 0x98);
PLW_CHECK(PLW, acc_y, 0x9c);
PLW_CHECK(PLW, cd, 0xa0);
PLW_CHECK(PLW, dir, 0xa4);
PLW_CHECK(PLW, disp_prio, 0xa6);
PLW_CHECK(PLW, unk_0AC, 0xac);
PLW_CHECK(PLW, unk_0AF, 0xaf);
PLW_CHECK(PLW, frm_03, 0xb0);
PLW_CHECK(PLW, frm_02, 0xb1);
PLW_CHECK(PLW, frm_time, 0xb2);
PLW_CHECK(PLW, frm_flags, 0xb3);
PLW_CHECK(PLW, frm_sprite, 0xb4);
PLW_CHECK(PLW, frm_0E, 0xb6);
PLW_CHECK(PLW, frame, 0xb8);
PLW_CHECK(PLW, unk_140, 0x140);
PLW_CHECK(PLW, unk_141, 0x141);
PLW_CHECK(PLW, strength, 0x142);
PLW_CHECK(PLW, hit_parts, 0x143);
PLW_CHECK(PLW, vital, 0x144);
PLW_CHECK(PLW, unk_146, 0x146);
PLW_CHECK(PLW, vital_max, 0x148);
PLW_CHECK(PLW, unk_14B, 0x14b);
PLW_CHECK(PLW, unk_14C, 0x14c);
PLW_CHECK(PLW, hitstop, 0x14d);
PLW_CHECK(PLW, unk_14E, 0x14e);
PLW_CHECK(PLW, unk_153, 0x153);
PLW_CHECK(PLW, unk_155, 0x155);
PLW_CHECK(PLW, unk_156, 0x156);
PLW_CHECK(PLW, unk_157, 0x157);
PLW_CHECK(PLW, unk_159, 0x159);
PLW_CHECK(PLW, unk_15A, 0x15a);
PLW_CHECK(PLW, unk_15C, 0x15c);
PLW_CHECK(PLW, unk_15D, 0x15d);
PLW_CHECK(PLW, unk_15E, 0x15e);
PLW_CHECK(PLW, counter_hit, 0x15f);
PLW_CHECK(PLW, hurt_tbl, 0x160);
PLW_CHECK(PLW, box_tbl3, 0x16c);
PLW_CHECK(PLW, atk_tbl, 0x170);
PLW_CHECK(PLW, hurt_sets, 0x174);
PLW_CHECK(PLW, hurt_idx, 0x178);
PLW_CHECK(PLW, unk_183, 0x183);
PLW_CHECK(PLW, combo_cnt, 0x184);
PLW_CHECK(PLW, unk_185, 0x185);
PLW_CHECK(PLW, unk_187, 0x187);
PLW_CHECK(PLW, unk_188, 0x188);
PLW_CHECK(PLW, unk_18B, 0x18b);
PLW_CHECK(PLW, unk_18E, 0x18e);
PLW_CHECK(PLW, unk_18F, 0x18f);
PLW_CHECK(PLW, unk_194, 0x194);
PLW_CHECK(PLW, unk_195, 0x195);
PLW_CHECK(PLW, unk_19A, 0x19a);
PLW_CHECK(PLW, unk_19D, 0x19d);
PLW_CHECK(PLW, unk_1A1, 0x1a1);
PLW_CHECK(PLW, unk_1A2, 0x1a2);
PLW_CHECK(PLW, super_freeze, 0x1a4);
PLW_CHECK(PLW, unk_1A5, 0x1a5);
PLW_CHECK(PLW, unk_1A6, 0x1a6);
PLW_CHECK(PLW, guard_delay, 0x1a7);
PLW_CHECK(PLW, guard_bar, 0x1a9);
PLW_CHECK(PLW, unk_1AE, 0x1ae);
PLW_CHECK(PLW, unk_1AF, 0x1af);
PLW_CHECK(PLW, unk_1B0, 0x1b0);
PLW_CHECK(PLW, hb_step, 0x1b3);
PLW_CHECK(PLW, opp_dir, 0x1b6);
PLW_CHECK(PLW, unk_1B7, 0x1b7);
PLW_CHECK(PLW, unk_1B8, 0x1b8);
PLW_CHECK(PLW, unk_1CE, 0x1ce);
PLW_CHECK(PLW, unk_1CF, 0x1cf);
PLW_CHECK(PLW, unk_1D0, 0x1d0);
PLW_CHECK(PLW, unk_1D1, 0x1d1);
PLW_CHECK(PLW, unk_1D2, 0x1d2);
PLW_CHECK(PLW, unk_1D3, 0x1d3);
PLW_CHECK(PLW, unk_1D6, 0x1d6);
PLW_CHECK(PLW, unk_1D9, 0x1d9);
PLW_CHECK(PLW, em_level, 0x1dd);
PLW_CHECK(PLW, unk_1E0, 0x1e0);
PLW_CHECK(PLW, sp_gauge, 0x1e2);
PLW_CHECK(PLW, groove, 0x1e9);
PLW_CHECK(PLW, unk_1ED, 0x1ed);
PLW_CHECK(PLW, unk_1F1, 0x1f1);
PLW_CHECK(PLW, unk_1F7, 0x1f7);
PLW_CHECK(PLW, unk_1F9, 0x1f9);
PLW_CHECK(PLW, unk_1FA, 0x1fa);
PLW_CHECK(PLW, unk_1FB, 0x1fb);
PLW_CHECK(PLW, wait_timer, 0x1fc);
PLW_CHECK(PLW, unk_1FE, 0x1fe);
PLW_CHECK(PLW, sp_id, 0x200);
PLW_CHECK(PLW, target_dist, 0x202);
PLW_CHECK(PLW, atck_btn, 0x204);
PLW_CHECK(PLW, lever_act, 0x206);
PLW_CHECK(PLW, max_timer, 0x208);
PLW_CHECK(PLW, unk_20A, 0x20a);
PLW_CHECK(PLW, unk_20C, 0x20c);
PLW_CHECK(PLW, ground_y, 0x20e);
PLW_CHECK(PLW, anim_kind, 0x210);
PLW_CHECK(PLW, hit_x_other, 0x214);
PLW_CHECK(PLW, hit_x_self, 0x216);
PLW_CHECK(PLW, hit_y_other, 0x218);
PLW_CHECK(PLW, hit_y_self, 0x21a);
PLW_CHECK(PLW, hit_pos, 0x21c);
PLW_CHECK(PLW, hit_dist, 0x234);
PLW_CHECK(PLW, unk_23A, 0x23a);
PLW_CHECK(PLW, anim_no, 0x23c);
PLW_CHECK(PLW, unk_246, 0x246);
PLW_CHECK(PLW, hit_mark_x, 0x24c);
PLW_CHECK(PLW, hit_mark_y, 0x24e);
PLW_CHECK(PLW, unk_250, 0x250);
PLW_CHECK(PLW, unk_251, 0x251);
PLW_CHECK(PLW, unk_257, 0x257);
PLW_CHECK(PLW, unk_2D8, 0x2d8);
PLW_CHECK(PLW, rate_tbl, 0x384);
PLW_CHECK(PLW, unk_388, 0x388);
PLW_CHECK(PLW, unk_38C, 0x38c);
PLW_CHECK(PLW, unk_390, 0x390);
PLW_CHECK(PLW, unk_394, 0x394);
PLW_CHECK(PLW, hit_atk, 0x398);
PLW_CHECK(PLW, hit_from, 0x39c);
PLW_CHECK(PLW, anim_kinds, 0x3a0);
PLW_CHECK(PLW, unk_3A4, 0x3a4);
PLW_CHECK(PLW, unk_3A8, 0x3a8);
PLW_CHECK(PLW, shell, 0x3ac);
PLW_CHECK(PLW, opp, 0x3b0);
PLW_CHECK(PLW, unk_3C0, 0x3c0);
PLW_CHECK(PLW, unk_3C4, 0x3c4);
PLW_CHECK(PLW, unk_3C7, 0x3c7);
PLW_CHECK(PLW, unk_3C9, 0x3c9);
PLW_CHECK(PLW, unk_3D4, 0x3d4);
PLW_CHECK(PLW, unk_3D6, 0x3d6);
PLW_CHECK(PLW, unk_490, 0x490);
PLW_CHECK(PLW, unk_491, 0x491);
PLW_CHECK(PLW, unk_492, 0x492);
PLW_CHECK(PLW, unk_493, 0x493);
PLW_CHECK(PLW, unk_494, 0x494);
PLW_CHECK(PLW, unk_49A, 0x49a);
PLW_CHECK(PLW, unk_4A5, 0x4a5);
PLW_CHECK(PLW, unk_4A8, 0x4a8);
PLW_CHECK(PLW, unk_4AA, 0x4aa);
PLW_CHECK(PLW, unk_4AC, 0x4ac);
PLW_CHECK(PLW, unk_4AD, 0x4ad);
PLW_CHECK(PLW, unk_4AE, 0x4ae);
PLW_CHECK(PLW, unk_4B1, 0x4b1);
PLW_CHECK(PLW, unk_4B2, 0x4b2);
PLW_CHECK(PLW, unk_4B4, 0x4b4);
PLW_CHECK(PLW, unk_4B8, 0x4b8);
PLW_CHECK(PLW, unk_4BC, 0x4bc);
PLW_CHECK(PLW, unk_4C0, 0x4c0);
PLW_CHECK(PLW, unk_4C4, 0x4c4);
PLW_CHECK(PLW, unk_4D0, 0x4d0);
PLW_CHECK(PLW, unk_4E4, 0x4e4);
PLW_CHECK(PLW, unk_4E8, 0x4e8);
PLW_CHECK(PLW, unk_4EC, 0x4ec);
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
PLW_CHECK(PLW, unk_530, 0x530);
PLW_CHECK(PLW, unk_53E, 0x53e);
PLW_CHECK(PLW, unk_540, 0x540);
PLW_CHECK(PLW, unk_542, 0x542);
PLW_CHECK(PLW, unk_546, 0x546);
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
