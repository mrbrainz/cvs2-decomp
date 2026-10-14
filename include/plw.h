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
    /* 0x09 */ u8 unk_09[5];
    /* 0x0E */ u8 unk_0E;      /* pl_ck_sub: compared with defender PLW+0x19D (skip if equal, unless at_shl_ck) */
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ s8 hitstop_lv;  /* hs_timer_set: row of hs_timer_tbl; < 0 = no hitstop */
    /* 0x11 */ u8 unk_11[2];
    /* 0x13 */ s8 kind;        /* calc_main: 0/1/2; 2 = no combo scaling (+ K-groove 110%); UNVERIFIED meaning */
    /* 0x14 */ u8 unk_14[0x1F - 0x14];
    /* 0x1F */ s8 unk_1F;      /* pl_ck_sub: compared with defender PLW+0x183 */
} ATKBOX;

/* Per-frame animation data pointed to by PLW.frame. PARTIAL. */
typedef struct PL_FRAME {
    /* 0x00 */ u8 unk_00[9];
    /* 0x09 */ u8 atk_idx;     /* index into PLW.atk_tbl; 0 = no active attack box (pl_ck_sub) */
    /* 0x0A */ u8 unk_0A[3];
    /* 0x0D */ s8 unk_0D;      /* pl_ck_sub: -1 on defender = not hittable (when attacker +0x15D == 0) */
} PL_FRAME;

/* Player work struct. Layout is PARTIAL; see NOTES.md "PLW evidence log".
 * Unknown regions are padding; field names marked UNVERIFIED are guesses. */
typedef struct PLW {
    /* @fields PLW */
    /* 0x000 */ s8 unk_000; /* pl_ck_sub: must be 1 for attacker (active?) */
    /* 0x001 */ s8 unk_001[0x2];
    /* 0x003 */ u8 unk_003; /* at_shl_ck: != 0xFF => true (shell/projectile owner?) */
    /* 0x004 */ s8 unk_004[0x1];
    /* 0x005 */ s8 unk_005; /* hit_check_sub: 1 or 3 => do not snapshot (keep_p1/2) */
    /* 0x006 */ s8 unk_006;
    /* 0x007 */ s8 step; /* sub-state index, pl22_win switches on it */
    /* 0x008 */ s8 unk_008[0x10];
    /* 0x018 */ struct PLW *owner; /* calc_main: damage source when at_shl_ck(wk) (projectile's owner) */
    /* 0x01C */ s8 unk_01C[0x22];
    /* 0x03E */ s16 pos_x; /* hit_range_ck adds box x offset */
    /* 0x040 */ s8 unk_040[0x2];
    /* 0x042 */ s16 pos_y; /* hit_range_ck adds box y offset */
    /* 0x044 */ s8 unk_044[0x60];
    /* 0x0A4 */ s8 dir; /* non-zero mirrors box x offset (hit_range_ck); set from unk_1B6 (pl22_win0) */
    /* 0x0A5 */ s8 unk_0A5[0x13];
    /* 0x0B8 */ PL_FRAME *frame; /* current animation frame data */
    /* 0x0BC */ s8 unk_0BC[0x86];
    /* 0x142 */ u8 unk_142; /* hit_check_sub: snapshotted into keep_p[3] */
    /* 0x143 */ u8 hit_parts; /* pl_ck_sub (attacker): +1 head, +2 body, +4 foot hurtbox touched */
    /* 0x144 */ s16 unk_144; /* pl_ck_sub: cleared on defender in the _isdip(0,6) debug hit */
    /* 0x146 */ s8 unk_146[0x6];
    /* 0x14C */ u8 unk_14C; /* pl_ck_sub: attacker must have 0 */
    /* 0x14D */ s8 hitstop; /* hs_timer_set: freeze frames from hs_timer_tbl (both players) */
    /* 0x14E */ s8 unk_14E[0x9];
    /* 0x157 */ s8 unk_157; /* pl_ck_sub: defender gate (with unk_1CE, unk_183) */
    /* 0x158 */ s8 unk_158[0x2];
    /* 0x15A */ s16 unk_15A; /* pl_ck_sub: attacker; non-zero bypasses the unk_157 gate */
    /* 0x15C */ s8 unk_15C[0x1];
    /* 0x15D */ s8 unk_15D; /* pl_ck_sub: attacker; non-zero ignores defender frame->unk_0D == -1 */
    /* 0x15E */ s8 unk_15E; /* pl_ck_sub: attacker must have 0 */
    /* 0x15F */ s8 unk_15F; /* calc_main: defender non-zero => damage x120/100 (counter hit?) */
    /* 0x160 */ HITBOX *hurt_tbl[3]; /* hurtbox tables: [0] head, [1] body, [2] foot (pl_ck_sub, hit_mark_*) */
    /* 0x16C */ s8 unk_16C[0x4];
    /* 0x170 */ ATKBOX *atk_tbl; /* attack box table, 32-byte entries, indexed by frame->atk_idx */
    /* 0x174 */ s8 unk_174[0x4];
    /* 0x178 */ u8 *hurt_idx; /* current frame's index into hurt_tbl[0..2]; 0 = part absent */
    /* 0x17C */ s8 unk_17C[0x7];
    /* 0x183 */ u8 unk_183; /* pl_ck_sub: defender; compared with atk->unk_1F */
    /* 0x184 */ u8 unk_184; /* calc_main: defender combo scaling input (hit count?) */
    /* 0x185 */ s8 unk_185[0x2];
    /* 0x187 */ s8 unk_187; /* hs_timer_set: -1 on defender => use 2nd pair of hs_timer_tbl row (guard? UNVERIFIED) */
    /* 0x188 */ s8 unk_188[0x15];
    /* 0x19D */ u8 unk_19D; /* pl_ck_sub: defender; equal to atk->unk_0E => no hit (unless at_shl_ck) */
    /* 0x19E */ s8 unk_19E[0x3];
    /* 0x1A1 */ u8 unk_1A1; /* hs_timer_set: defender non-zero => hitstop at least 16 */
    /* 0x1A2 */ s8 unk_1A2[0xd];
    /* 0x1AF */ u8 unk_1AF; /* cmd_sp_upper_ck: set to 1 on super */
    /* 0x1B0 */ s8 unk_1B0[0x6];
    /* 0x1B6 */ u8 unk_1B6;
    /* 0x1B7 */ s8 unk_1B7[0x17];
    /* 0x1CE */ s8 unk_1CE; /* pl_ck_sub: defender gate */
    /* 0x1CF */ s8 unk_1CF[0x7];
    /* 0x1D6 */ u8 unk_1D6; /* cmd_sp_upper_ck: must be 0 to allow super */
    /* 0x1D7 */ s8 unk_1D7[0x2];
    /* 0x1D9 */ u8 unk_1D9; /* pl22_win2: index into win_chr_tbl */
    /* 0x1DA */ s8 unk_1DA[0x3];
    /* 0x1DD */ u8 unk_1DD; /* calc_main: column of atck_level_tbl (0..31) */
    /* 0x1DE */ s8 unk_1DE[0x4];
    /* 0x1E2 */ s16 unk_1E2; /* calc_main: gauge-like (56/112/168 thresholds) in group 0 */
    /* 0x1E4 */ s8 unk_1E4[0x5];
    /* 0x1E9 */ s8 unk_1E9; /* calc_main: switch -1..5 (groove? UNVERIFIED) */
    /* 0x1EA */ s8 unk_1EA[0x16];
    /* 0x200 */ s16 unk_200; /* cmd_sp_upper_ck: set to 3 */
    /* 0x202 */ s8 unk_202[0x6];
    /* 0x208 */ s16 unk_208; /* calc_main: groove-mode flag (max/rage?) for groups 3-5 */
    /* 0x20A */ s8 unk_20A[0xa];
    /* 0x214 */ s16 hit_x_other; /* hit_range_ck: world x of the other box (written on the 2nd PLW arg) */
    /* 0x216 */ s16 hit_x_self;
    /* 0x218 */ s16 hit_y_other;
    /* 0x21A */ s16 hit_y_self;
    /* 0x21C */ HITPOS hit_pos[3]; /* per hurtbox part, saved by pl_ck_sub, restored by hit_mark_head/body/foot */
    /* 0x234 */ s16 hit_dist[3]; /* |dx|+|dy| per part (lh in pl_ck_sub); hit_mark_set compares with lhu, picks the smallest */
    /* 0x23A */ s8 unk_23A[0x9e];
    /* 0x2D8 */ s8 unk_2D8[4]; /* cmd_sp_upper_ck: passed to cmd_236236p_check/combo_punch; size unknown */
    /* 0x2DC */ s8 unk_2DC[0xbc];
    /* 0x398 */ ATKBOX *hit_atk; /* defender: attack entry that hit (pl_ck_sub); hit_checker -> dm_data_set if set */
    /* 0x39C */ struct PLW *hit_from; /* defender: attacking PLW (pl_ck_sub) */
    /* 0x3A0 */ s8 unk_3A0[0x1a8];
    /* 0x548 */ s8 unk_548; /* calc_main: index into vital_buff0 (player slot?) */
    /* @end PLW */
} PLW;

/* Layout checks: a wrong padding size makes an array of size -1 and fails the build. */
#define PLW_OFFSETOF(t, f) ((unsigned)&((t *)0)->f)
#define PLW_CHECK(t, f, off) typedef char check_##t##_##f[(PLW_OFFSETOF(t, f) == (off)) ? 1 : -1]
/* @checks PLW */
PLW_CHECK(PLW, unk_000, 0x0);
PLW_CHECK(PLW, unk_003, 0x3);
PLW_CHECK(PLW, unk_005, 0x5);
PLW_CHECK(PLW, unk_006, 0x6);
PLW_CHECK(PLW, step, 0x7);
PLW_CHECK(PLW, owner, 0x18);
PLW_CHECK(PLW, pos_x, 0x3e);
PLW_CHECK(PLW, pos_y, 0x42);
PLW_CHECK(PLW, dir, 0xa4);
PLW_CHECK(PLW, frame, 0xb8);
PLW_CHECK(PLW, unk_142, 0x142);
PLW_CHECK(PLW, hit_parts, 0x143);
PLW_CHECK(PLW, unk_144, 0x144);
PLW_CHECK(PLW, unk_14C, 0x14c);
PLW_CHECK(PLW, hitstop, 0x14d);
PLW_CHECK(PLW, unk_157, 0x157);
PLW_CHECK(PLW, unk_15A, 0x15a);
PLW_CHECK(PLW, unk_15D, 0x15d);
PLW_CHECK(PLW, unk_15E, 0x15e);
PLW_CHECK(PLW, unk_15F, 0x15f);
PLW_CHECK(PLW, hurt_tbl, 0x160);
PLW_CHECK(PLW, atk_tbl, 0x170);
PLW_CHECK(PLW, hurt_idx, 0x178);
PLW_CHECK(PLW, unk_183, 0x183);
PLW_CHECK(PLW, unk_184, 0x184);
PLW_CHECK(PLW, unk_187, 0x187);
PLW_CHECK(PLW, unk_19D, 0x19d);
PLW_CHECK(PLW, unk_1A1, 0x1a1);
PLW_CHECK(PLW, unk_1AF, 0x1af);
PLW_CHECK(PLW, unk_1B6, 0x1b6);
PLW_CHECK(PLW, unk_1CE, 0x1ce);
PLW_CHECK(PLW, unk_1D6, 0x1d6);
PLW_CHECK(PLW, unk_1D9, 0x1d9);
PLW_CHECK(PLW, unk_1DD, 0x1dd);
PLW_CHECK(PLW, unk_1E2, 0x1e2);
PLW_CHECK(PLW, unk_1E9, 0x1e9);
PLW_CHECK(PLW, unk_200, 0x200);
PLW_CHECK(PLW, unk_208, 0x208);
PLW_CHECK(PLW, hit_x_other, 0x214);
PLW_CHECK(PLW, hit_x_self, 0x216);
PLW_CHECK(PLW, hit_y_other, 0x218);
PLW_CHECK(PLW, hit_y_self, 0x21a);
PLW_CHECK(PLW, hit_pos, 0x21c);
PLW_CHECK(PLW, hit_dist, 0x234);
PLW_CHECK(PLW, unk_2D8, 0x2d8);
PLW_CHECK(PLW, hit_atk, 0x398);
PLW_CHECK(PLW, hit_from, 0x39c);
PLW_CHECK(PLW, unk_548, 0x548);
/* @endchecks PLW */
PLW_CHECK(ATKBOX, unk_1F, 0x1F);
PLW_CHECK(PL_FRAME, atk_idx, 0x9);

/* System work. PARTIAL. */
typedef struct SYS {
    /* @fields SYS */
    /* 0x000 */ s8 unk_000[0x32];
    /* 0x032 */ s8 unk_032; /* calc_main: non-zero => no damage */
    /* 0x033 */ s8 unk_033[0xf2];
    /* 0x125 */ s8 unk_125; /* non-zero blocks pl22_win1 step advance */
    /* 0x126 */ s8 unk_126[0x15];
    /* 0x13B */ s8 unk_13B; /* calc_main: non-zero => no damage */
    /* 0x13C */ s8 unk_13C[0x2];
    /* 0x13E */ s8 unk_13E; /* calc_main: non-zero => no damage */
    /* @end SYS */
} SYS;

/* @checks SYS */
PLW_CHECK(SYS, unk_032, 0x32);
PLW_CHECK(SYS, unk_125, 0x125);
PLW_CHECK(SYS, unk_13B, 0x13b);
PLW_CHECK(SYS, unk_13E, 0x13e);
/* @endchecks SYS */

extern SYS *Sys; /* 0x3F2570, gp-relative */

void pl_char_move(PLW *wk);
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
