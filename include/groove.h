#ifndef GROOVE_H
#define GROOVE_H

/* Groove IDs (PLW.groove / +0x1E9, Sys+0x1D6) */
#define GROOVE_NONE        (-1)
#define GROOVE_C           0
#define GROOVE_A           1
#define GROOVE_P           2
#define GROOVE_S           3
#define GROOVE_N           4
#define GROOVE_K           5
#define GROOVE_CUSTOM_1    6
#define GROOVE_CUSTOM_2    7
#define GROOVE_CUSTOM_NONE 6 /* Sys+0x1D6 value meaning no meter -> GROOVE_NONE */

/* Super gauge caps (PLW.sp_gauge / +0x1E2) */
#define GROOVE_C_MAX    168 /* 0xA8: 3 stocks * 56 */
#define GROOVE_A_MAX    144 /* 0x90: 2 stocks * 72 */
#define GROOVE_P_MAX    192 /* 0xC0: 1 stock */
#define GROOVE_S_MAX    100 /* 0x64: MAX threshold */
#define GROOVE_N_MAX    216 /* 0xD8: 3 stocks * 72 */
#define GROOVE_K_MAX    72  /* 0x48: Rage threshold */

/* Stock / level thresholds and costs */
#define GROOVE_C_LV1     56  /* 0x38: 1 C-Groove stock */
#define GROOVE_C_LV2     112 /* 0x70: 2 C-Groove stocks */
#define GROOVE_A_LV1     72  /* 0x48: 1 A-Groove stock */
#define GROOVE_N_LV1     72  /* 0x48: 1 N-Groove stock */
#define GROOVE_N_LV2     144 /* 0x90: 2 N-Groove stocks */
#define GROOVE_K_GC_COST 36  /* 0x24: K-Groove guard cancel cost (half bar) */

/* MAX / Rage durations (PLW.max_timer / +0x208) */
#define GROOVE_S_MAX_DRAIN_INT 10   /* 0xA: frames per 1-point S MAX drain */
#define GROOVE_N_MAX_FRAMES    900  /* 0x384: N-Groove MAX duration */
#define GROOVE_K_RAGE_FRAMES   1080 /* 0x438: K-Groove rage duration */

/* Groove ability flag values (pl_ism_set) */
#define GROOVE_ABILITY_OFF 0
#define GROOVE_ABILITY_ON  1
#define GROOVE_DASH        1
#define GROOVE_RUN         (-1)
#define GROOVE_ROLL        1
#define GROOVE_DODGE       (-1)

/* Custom groove edit bitmasks (Sys+0x1C8 in pl_ism_set) */
#define GROOVE_BIT_PARRY        0x0001
#define GROOVE_BIT_JUST_DEF     0x0002
#define GROOVE_BIT_CHAIN_GND    0x0004
#define GROOVE_BIT_CHAIN_AIR    0x0008
#define GROOVE_BIT_CANCEL_1F0   0x0010
#define GROOVE_BIT_CANCEL_1EF   0x0020
#define GROOVE_BIT_DASH         0x0040
#define GROOVE_BIT_RUN          0x0080
#define GROOVE_BIT_ROLL         0x0100
#define GROOVE_BIT_DODGE        0x0200
#define GROOVE_BIT_GC_ATCK      0x0400
#define GROOVE_BIT_GC_ROLL      0x0800
#define GROOVE_BIT_AIR_GUARD    0x1000
#define GROOVE_BIT_SMALL_JUMP   0x2000
#define GROOVE_BIT_TACTICAL_REC 0x4000
#define GROOVE_BIT_SAFE_FALL    0x8000

#endif /* GROOVE_H */
