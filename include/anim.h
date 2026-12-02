#ifndef ANIM_H
#define ANIM_H

/* Animation kinds (pl_char_set arg 1 / PLW.anim_kind) */
#define ANIM_KIND_SYS 0
#define ANIM_KIND_DM  1
#define ANIM_KIND_SP  2
#define ANIM_KIND_NML 3

/* Shared system/movement animation numbers (kind 0 = ANIM_KIND_SYS) */
#define SYS_ANIM_STAND             0
#define SYS_ANIM_CROUCH            1
#define SYS_ANIM_WALK_F            2
#define SYS_ANIM_WALK_B            3
#define SYS_ANIM_STAND_UP          4
#define SYS_ANIM_CROUCH_DOWN       7
#define SYS_ANIM_TURN_STAND        0x0A
#define SYS_ANIM_TURN_CROUCH       0x0D
#define SYS_ANIM_JUMP_START        0x10
#define SYS_ANIM_LAND              0x11
#define SYS_ANIM_JUMP_N            0x12
#define SYS_ANIM_JUMP_F            0x13
#define SYS_ANIM_JUMP_B            0x14
#define SYS_ANIM_GUARD_STAND       0x15
#define SYS_ANIM_GUARD_STAND_HOLD  0x16
#define SYS_ANIM_GUARD_STAND_END   0x17
#define SYS_ANIM_GUARD_CROUCH      0x18
#define SYS_ANIM_GUARD_CROUCH_HOLD 0x19
#define SYS_ANIM_GUARD_CROUCH_END  0x1A
#define SYS_ANIM_GUARD_AIR         0x1B
#define SYS_ANIM_ESCAPE            0x1E
#define SYS_ANIM_FDASH             0x20
#define SYS_ANIM_BDASH             0x21
#define SYS_ANIM_FDASH_END         0x22
#define SYS_ANIM_BDASH_END         0x23
#define SYS_ANIM_RUN               0x25
#define SYS_ANIM_RUN_END           0x26
#define SYS_ANIM_CHARGE            0x27
#define SYS_ANIM_CHARGE_END        0x28
#define SYS_ANIM_CROUCH_WALK       0x29
#define SYS_ANIM_TIME_LOSE         0x2A
#define SYS_ANIM_TIME_LOSE_ALT     0x2B
#define SYS_ANIM_FALL              0x33
#define SYS_ANIM_UKEMI_DEF         0x34
#define SYS_ANIM_UKEMI_ATK         0x35
#define SYS_ANIM_THROW_P_START     0x36
#define SYS_ANIM_THROW_K_START     0x37
#define SYS_ANIM_THROW_P_WHIFF     0x38
#define SYS_ANIM_THROW_K_WHIFF     0x39
#define SYS_ANIM_THROW_P_HIT       0x3A
#define SYS_ANIM_THROW_K_HIT       0x3B
#define SYS_ANIM_DELTA_JUMP        0x3C
#define SYS_ANIM_DODGE             0x3D
#define SYS_ANIM_SAFE_FALL         0x3E
#define SYS_ANIM_PARRY_BASE        0x3F
#define SYS_ANIM_CC_START          0x43
#define SYS_ANIM_CC_AIR_START      0x44
#define SYS_ANIM_MAX_START         0x45
#define SYS_ANIM_MAX_END           0x46
#define SYS_ANIM_DODGE_ATCK_P      0x47
#define SYS_ANIM_DODGE_ATCK_K      0x48

/* Shared normal attack animation numbers (kind 3 = ANIM_KIND_NML, pl_atck_nml) */
#define NML_ANIM_CLOSE_LP  0
#define NML_ANIM_FAR_LP    1
#define NML_ANIM_CLOSE_MP  2
#define NML_ANIM_FAR_MP    3
#define NML_ANIM_CLOSE_HP  4
#define NML_ANIM_FAR_HP    5
#define NML_ANIM_CLOSE_LK  6
#define NML_ANIM_FAR_LK    7
#define NML_ANIM_CLOSE_MK  8
#define NML_ANIM_FAR_MK    9
#define NML_ANIM_CLOSE_HK  10
#define NML_ANIM_FAR_HK    11
#define NML_ANIM_CROUCH_LP 12
#define NML_ANIM_CROUCH_MP 13
#define NML_ANIM_CROUCH_HP 14
#define NML_ANIM_CROUCH_LK 15
#define NML_ANIM_CROUCH_MK 16
#define NML_ANIM_CROUCH_HK 17
#define NML_ANIM_NJUMP_LP  18
#define NML_ANIM_NJUMP_MP  19
#define NML_ANIM_NJUMP_HP  20
#define NML_ANIM_NJUMP_LK  21
#define NML_ANIM_NJUMP_MK  22
#define NML_ANIM_NJUMP_HK  23
#define NML_ANIM_DJUMP_LP  24
#define NML_ANIM_DJUMP_MP  25
#define NML_ANIM_DJUMP_HP  26
#define NML_ANIM_DJUMP_LK  27
#define NML_ANIM_DJUMP_MK  28
#define NML_ANIM_DJUMP_HK  29

/* Damage / guard reaction animation numbers (kind 1 = ANIM_KIND_DM) */
#define DM_ANIM_HEAD_L        3
#define DM_ANIM_BODY_L        6
#define DM_ANIM_GUARD_STAND   0x0C
#define DM_ANIM_GUARD_CROUCH  0x0F
#define DM_ANIM_GUARD_AIR     0x12
#define DM_ANIM_DOWN_BOUND    0x14
#define DM_ANIM_DOWN_BOUNCE   0x15
#define DM_ANIM_DOWN_LIE      0x16
#define DM_ANIM_GETUP         0x19
#define DM_ANIM_DIZZY         0x1A
#define DM_ANIM_KO_LIE        0x1B
#define DM_ANIM_ROLL_LAND     0x1F
#define DM_ANIM_GCRUSH_LAND   0x23
#define DM_ANIM_VEC0          0x24
#define DM_ANIM_VEC1          0x25
#define DM_ANIM_VEC2          0x27
#define DM_ANIM_VEC3          0x29
#define DM_ANIM_VEC4          0x2A
#define DM_ANIM_GCRUSH_STAND  0x2B
#define DM_ANIM_GCRUSH_CROUCH 0x2C
#define DM_ANIM_AIR_GCRUSH    0x2D
#define DM_ANIM_KUZURE        0x2F
#define DM_ANIM_KO_FALL       0x30

#endif /* ANIM_H */
