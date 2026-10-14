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
    /* 0x08 */ u8 unk_08[6];
    /* 0x0E */ u8 unk_0E;      /* pl_ck_sub: compared with defender PLW+0x19D (skip if equal, unless at_shl_ck) */
    /* 0x0F */ u8 unk_0F[0x1F - 0x0F];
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
    /* 0x000 */ s8 unk_000[7];
    /* 0x007 */ s8 step; /* UNVERIFIED name: sub-state index, pl22_win switches on it */
    /* 0x008 */ s8 unk_008[0x3E - 0x8];
    /* 0x03E */ s16 pos_x; /* UNVERIFIED name: hit_range_ck adds box x offset */
    /* 0x040 */ s8 unk_040[2];
    /* 0x042 */ s16 pos_y; /* UNVERIFIED name: hit_range_ck adds box y offset */
    /* 0x044 */ s8 unk_044[0xA4 - 0x44];
    /* 0x0A4 */ s8 dir; /* UNVERIFIED name: non-zero mirrors box x offset (hit_range_ck); set from unk_1B6 (pl22_win0) */
    /* 0x0A5 */ s8 unk_0A5[0xB8 - 0xA5];
    /* 0x0B8 */ struct PL_FRAME *frame; /* UNVERIFIED name: current animation frame data; see PL_FRAME */
    /* 0x0BC */ s8 unk_0BC[0x143 - 0xBC];
    /* 0x143 */ u8 hit_parts; /* pl_ck_sub (attacker side): +1 head, +2 body, +4 foot hurtbox touched */
    /* 0x144 */ s8 unk_144[0x160 - 0x144];
    /* 0x160 */ HITBOX *hurt_tbl[3]; /* hurtbox tables: [0] head, [1] body, [2] foot (pl_ck_sub, hit_mark_*) */
    /* 0x16C */ s8 unk_16C[4];
    /* 0x170 */ struct ATKBOX *atk_tbl; /* attack box table, 32-byte entries, indexed by frame->atk_idx */
    /* 0x174 */ s8 unk_174[4];
    /* 0x178 */ u8 *hurt_idx; /* current frame's index into hurt_tbl[0..2]; 0 = part absent */
    /* 0x17C */ s8 unk_17C[0x1AF - 0x17C];
    /* 0x1AF */ u8 unk_1AF; /* cmd_sp_upper_ck: set to 1 on super */
    /* 0x1B0 */ s8 unk_1B0[0x1B6 - 0x1B0];
    /* 0x1B6 */ u8 unk_1B6;
    /* 0x1B7 */ s8 unk_1B7[0x1D6 - 0x1B7];
    /* 0x1D6 */ u8 unk_1D6; /* cmd_sp_upper_ck: must be 0 to allow super */
    /* 0x1D7 */ s8 unk_1D7[0x1D9 - 0x1D7];
    /* 0x1D9 */ u8 unk_1D9; /* pl22_win2: index into win_chr_tbl */
    /* 0x1DA */ s8 unk_1DA[0x200 - 0x1DA];
    /* 0x200 */ s16 unk_200; /* cmd_sp_upper_ck: set to 3 (sh) */
    /* 0x202 */ s8 unk_202[0x214 - 0x202];
    /* 0x214 */ s16 hit_x_other; /* hit_range_ck: world x of the other box (written on the 2nd PLW arg) */
    /* 0x216 */ s16 hit_x_self;
    /* 0x218 */ s16 hit_y_other;
    /* 0x21A */ s16 hit_y_self;
    /* 0x21C */ HITPOS hit_pos[3]; /* per hurtbox part, saved by pl_ck_sub, restored by hit_mark_head/body/foot */
    /* 0x234 */ u16 hit_dist[3]; /* |dx|+|dy| per part; hit_mark_set picks the smallest */
    /* 0x23A */ s8 unk_23A[0x2D8 - 0x23A];
    /* 0x2D8 */ s8 unk_2D8[4]; /* cmd_sp_upper_ck: passed to cmd_236236p_check/combo_punch; size unknown */
} PLW;

/* Layout checks: a wrong padding size makes an array of size -1 and fails the build. */
#define PLW_OFFSETOF(t, f) ((unsigned)&((t *)0)->f)
#define PLW_CHECK(t, f, off) typedef char check_##t##_##f[(PLW_OFFSETOF(t, f) == (off)) ? 1 : -1]
PLW_CHECK(PLW, pos_x, 0x3E);
PLW_CHECK(PLW, dir, 0xA4);
PLW_CHECK(PLW, frame, 0xB8);
PLW_CHECK(PLW, hit_parts, 0x143);
PLW_CHECK(PLW, hurt_tbl, 0x160);
PLW_CHECK(PLW, atk_tbl, 0x170);
PLW_CHECK(PLW, hurt_idx, 0x178);
PLW_CHECK(PLW, unk_200, 0x200);
PLW_CHECK(PLW, hit_x_other, 0x214);
PLW_CHECK(PLW, hit_pos, 0x21C);
PLW_CHECK(PLW, hit_dist, 0x234);
PLW_CHECK(PLW, unk_2D8, 0x2D8);
PLW_CHECK(ATKBOX, unk_1F, 0x1F);
PLW_CHECK(PL_FRAME, atk_idx, 0x9);

/* System work. PARTIAL. */
typedef struct SYS {
    /* 0x000 */ s8 unk_000[0x125];
    /* 0x125 */ s8 unk_125; /* non-zero blocks pl22_win1 step advance; meaning unknown */
} SYS;

extern SYS *Sys; /* 0x3F2570, gp-relative */

void pl_char_move(PLW *wk);
void hit_mark_sub(PLW *wk);
s32 cmd_236236p_check(PLW *wk, s8 *cmd); /* UNVERIFIED signatures below */
s32 super_ck(PLW *wk);
s32 super_ok_ck(PLW *wk);
void pl_super_set(PLW *wk);
void combo_punch(PLW *wk, s8 *cmd);
void pl_char_set(PLW *wk, s32 a1, s32 a2); /* UNVERIFIED arg types */

#endif
