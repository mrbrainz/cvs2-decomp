#ifndef INPUT_H
#define INPUT_H

/* Lever direction bits (PLW.lever / PLW.lever2 low nibble) */
#define LEVER_UP         0x001
#define LEVER_DOWN       0x002
#define LEVER_FWD        0x004
#define LEVER_BACK       0x008
#define LEVER_UP_FWD     0x005 /* LEVER_UP | LEVER_FWD */
#define LEVER_DOWN_FWD   0x006 /* LEVER_DOWN | LEVER_FWD */
#define LEVER_UP_BACK    0x009 /* LEVER_UP | LEVER_BACK */
#define LEVER_DOWN_BACK  0x00A /* LEVER_DOWN | LEVER_BACK */

#define LEVER_VERT_MASK  0x003 /* LEVER_UP | LEVER_DOWN */
#define LEVER_HORIZ_MASK 0x00C /* LEVER_FWD | LEVER_BACK */
#define LEVER_DIR_MASK   0x00F /* LEVER_UP | LEVER_DOWN | LEVER_FWD | LEVER_BACK */

/* Button bits */
#define BTN_LK           0x010
#define BTN_MK           0x020
#define BTN_HK           0x040
#define BTN_KICK         0x070 /* BTN_LK | BTN_MK | BTN_HK */
#define BTN_LP           0x100
#define BTN_MP           0x200
#define BTN_HP           0x400
#define BTN_PUNCH        0x700 /* BTN_LP | BTN_MP | BTN_HP */
#define BTN_ALL          0x770 /* BTN_PUNCH | BTN_KICK */

/* Common button combinations */
#define BTN_LL           0x110 /* BTN_LP | BTN_LK (roll / dodge / GC roll) */
#define BTN_MM           0x220 /* BTN_MP | BTN_MK (guard cancel attack) */
#define BTN_HH           0x440 /* BTN_HP | BTN_HK (S charge / N MAX / A CC) */
#define BTN_LP_MP        0x300 /* BTN_LP | BTN_MP */
#define BTN_LP_HP        0x500 /* BTN_LP | BTN_HP */
#define BTN_MP_HP        0x600 /* BTN_MP | BTN_HP */

#define BTN_DIR_BTN_MASK 0x77F /* LEVER_DIR_MASK | BTN_ALL */

/* Command table step flags (cmd_*_tbl, chg_*_tbl, button*_ck_*) */
#define CMD_STEP_ANY      0x1000
#define CMD_STEP_LAST     0x2000
#define CMD_STEP_ANY_LAST 0x3000 /* CMD_STEP_ANY | CMD_STEP_LAST */

#endif /* INPUT_H */
