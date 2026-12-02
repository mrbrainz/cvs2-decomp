#ifndef STATES_H
#define STATES_H

/* PLW.work_status (+0x000, s8) */
#define WORK_STATUS_INACTIVE 0
#define WORK_STATUS_ACTIVE   1
#define WORK_STATUS_HIT      2

/* PLW.chain_id (+0x003, u8) */
#define CHAIN_ID_PLAYER 0xFF

/* PLW.routine_0 (+0x004, s8) */
#define ROUTINE_0_INIT  0
#define ROUTINE_0_MOVE  1
#define ROUTINE_0_DIE   2
#define ROUTINE_0_ERASE 3
#define PL_R0_INIT      0
#define PL_R0_ACTIVE    1

/* Player routine_1 (pl_move_tbl 0x392160) */
#define PL_R1_FREE      0
#define PL_R1_DAMAGE    1
#define PL_R1_THROW     2
#define PL_R1_THROWN    3
#define PL_R1_WIN       4
#define PL_R1_LOSE      5
#define PL_R1_KO        6
#define PL_R1_INTRO     7

/* Player routine_2 (pl_move0_tbl 0x392180) */
#define PL_R2_STAND     0
#define PL_R2_CROUCH    1
#define PL_R2_WALK      2
#define PL_R2_AIR       3
#define PL_R2_TURN      4
#define PL_R2_ATCK      5
#define PL_R2_GUARD     6
#define PL_R2_SP        7
#define PL_R2_SUPER     8
#define PL_R2_DASH      9
#define PL_R2_ESCAPE    10
#define PL_R2_CHARGE    11
#define PL_R2_DOWN_ESC  12
#define PL_R2_PARRY     13
#define PL_R2_DODGE     14
#define PL_R2_CC        15
#define PL_R2_RUN       16
#define PL_R2_MAX       17
#define PL_R2_JD        18
#define PL_R2_GC_ROLL   19

/* PLW.frm_flags (+0x0B3, u8) / PL_FRAME.flags (+0x01) */
#define FRAME_FLAG_HOLD 0x40
#define FRAME_FLAG_JUMP 0x80
#define FRAME_FLAG_END  0xFF

/* PLW.blend_src (+0x026, s8) / PLW.blend_dst (+0x027, s8) -> cpSetTrnslMode */
#define BLEND_ZERO        0
#define BLEND_ONE         1
#define BLEND_SRCALPHA    4
#define BLEND_INVSRCALPHA 5

/* PLW.hit_flag (+0x153, s8) */
#define HIT_NONE    0
#define HIT_LANDED  1
#define HIT_GUARDED (-1)
#define HIT_PARRIED (-2)
#define HIT_CLASH   (-3)

/* PLW.air_flag (+0x157, s8) */
#define AIR_GROUND   0
#define AIR_AIRBORNE 1
#define AIR_HIT      (-1)

/* PLW.jump_type (+0x159, s8) */
#define JUMP_SMALL  (-1)
#define JUMP_NORMAL 0
#define JUMP_SUPER  1

/* PLW.catch_state (+0x15E, s8) */
#define CATCH_NONE    0
#define CATCH_THROWER 1
#define CATCH_THROWN  (-1)

/* PLW.strength (+0x142, u8) */
#define STR_LIGHT  0
#define STR_MEDIUM 1
#define STR_HEAVY  2

/* PLW.dm_kind (+0x187, s8) / pl_dm_init0 table 0x3922E0 */
#define DM_KIND_GUARD     (-1)
#define DM_KIND_HEAD_L    3
#define DM_KIND_HEAD_M    4
#define DM_KIND_HEAD_H    5
#define DM_KIND_BODY_L    6
#define DM_KIND_BODY_M    7
#define DM_KIND_BODY_H    8
#define DM_KIND_CROUCH_L  9
#define DM_KIND_CROUCH_M  10
#define DM_KIND_CROUCH_H  11
#define DM_KIND_TOBI      12
#define DM_KIND_DOWN      13
#define DM_KIND_ASHI      14
#define DM_KIND_NAGE      15
#define DM_KIND_DOWN_18   18
#define DM_KIND_FIRE_DOWN 21
#define DM_KIND_PSY_DOWN  24
#define DM_KIND_GURU      26
#define DM_KIND_ELEC_DOWN 27
#define DM_KIND_SLEEP     30
#define DM_KIND_NE        32
#define DM_KIND_KUZURE    33
#define DM_KIND_KUZURE_KO 34
#define DM_KIND_POIS_DOWN 42
#define DM_KIND_VEC0      43
#define DM_KIND_VEC1      44
#define DM_KIND_VEC2      45
#define DM_KIND_VEC3      46
#define DM_KIND_VEC4      47
#define DM_KIND_LAND      48
#define DM_KIND_SEIOU     49

/* PLW.guard_flag (+0x18E, s8) */
#define GUARD_NONE   0
#define GUARD_ACTIVE 1

/* PLW.shl_hit (+0x194, s8) */
#define SHL_HIT_NONE          0
#define SHL_HIT_LANDED        1
#define SHL_HIT_SUPER         2
#define SHL_HIT_GUARDED       (-1)
#define SHL_HIT_SUPER_GUARDED (-2)

/* PLW.elem_kind (+0x195, s8) */
#define ELEM_NONE   0
#define ELEM_FIRE   1
#define ELEM_PSYCHO 2
#define ELEM_ELEC   3
#define ELEM_POISON 4

/* PLW.wall_edge (+0x1E0, s8) */
#define WALL_NONE  0
#define WALL_LEFT  1
#define WALL_RIGHT 2

/* PLW.ko_state (+0x1F7, u8) */
#define KO_ALIVE      0
#define KO_TRIGGERED  1
#define KO_GP_CHECKED 2
#define KO_SLOWMO     3
#define KO_VOICE_DONE 4

/* PL_FRAME.unk_0D / PLW.frame_attr[3] */
#define DEF_ATTR_INVULN           (-1)
#define DEF_ATTR_GUARD_STD        0
#define DEF_ATTR_GUARD_HIGH_LOW   1
#define DEF_ATTR_GUARD_EX         2
#define DEF_ATTR_GUARD_AIR        3
#define DEF_ATTR_CNTR_GRD_SP      4
#define DEF_ATTR_CNTR_PL17_SADO   5
#define DEF_ATTR_CNTR_PL17_KAESI  6
#define DEF_ATTR_CNTR_PL16_AIR_SP 7
#define DEF_ATTR_CNTR_PL16_HIGH   8
#define DEF_ATTR_CNTR_PL16_LOW    9
#define DEF_ATTR_CNTR_PL23_GATCK  10
#define DEF_ATTR_CNTR_PL23_GOLF   11
#define DEF_ATTR_CNTR_ARMOR_GRD   12
#define DEF_ATTR_CNTR_ARMOR_ATEMI 13
#define DEF_ATTR_CNTR_PL29_AIR_SP 14
#define DEF_ATTR_CNTR_PL29_HIGH   15
#define DEF_ATTR_CNTR_PL29_LOW    16
#define DEF_ATTR_CNTR_ARMOR_HIGH  17
#define DEF_ATTR_CNTR_ARMOR_LOW   18

#endif /* STATES_H */
