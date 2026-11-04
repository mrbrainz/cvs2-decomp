#include "common.h"
#include "plw.h"
#include "m2c.h"
extern s8 stage_type;
extern void (*stage_wk_jmp_tbl__170[])();
void stage_wk_move();
void st0a_move();
void st06_move();
void st04_move();
void st02_move();
void st00_move();

INCLUDE_ASM("asm/nonmatchings/stg", stage_set_init);

/* TU-local view of scroll_work (stores at 0x2D5410..); names UNVERIFIED.
 * Jump-table callees take &scroll_work in a0 (jalr at 0x2D5464). */
typedef struct {
    s8 pad[0x3C];
    s8 r_no_0;  /* 0x3C */
    s8 r_no_1;
    s8 r_no_2;
    s8 r_no_3;
    s16 unk_40;
    s16 unk_42;
    s32 unk_44;
    s32 unk_48;
} ScrollWorkStg;
extern ScrollWorkStg scroll_work;
extern void (*stage_mv_jmp_tbl__58[])(ScrollWorkStg *);
void stage_set_move(void) {
    ScrollWorkStg *sw = &scroll_work;
    switch (scroll_work.r_no_0) {
    case 0:
        sw->r_no_0++;
        sw->r_no_1 = 0;
        sw->r_no_2 = 0;
        sw->r_no_3 = 0;
        sw->unk_40 = 0;
        sw->unk_42 = 0;
        sw->unk_44 = 0;
        sw->unk_48 = 0;
        break;
    case 1:
        sw->r_no_0++;
        break;
    case 2:
        stage_mv_jmp_tbl__58[stage_type](sw);
        break;
    }
}

void st00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/stg", st01_move);

void st02_move(void) {

}

s32 fptodp(f32);
extern u8 st03_mov_timer_tbl__82[];
void st03_move(void *arg0);
void st03_move(void *arg0) {
    u8 *p = (u8 *)arg0;
    f32 temp_f20;
    u32 temp_v0;
    s16 temp_v0_2;

    temp_v0 = *(u32 *)(p + 0x44) + 1;
    *(u32 *)(p + 0x44) = temp_v0;
    if (temp_v0 >= 0x5AU) {
        *(u32 *)(p + 0x44) = 0;
        temp_v0_2 = *(s16 *)(p + 0x40) + 1;
        *(s16 *)(p + 0x40) = temp_v0_2;
        if (temp_v0_2 >= 0x20) {
            *(s16 *)(p + 0x40) = 0;
        }
    }
    *(s16 *)(p + 0x42) = ((s8 *)st03_mov_timer_tbl__82)[*(s16 *)(p + 0x40)];
    temp_f20 = *(f32 *)(p + 0x48) + (f32)*(s16 *)(p + 0x42);
    *(f32 *)(p + 0x48) = temp_f20;
    if (temp_f20 >= 21600.0) {
        *(f32 *)(p + 0x48) = temp_f20 - 21600.0f;
    }
}

void st04_move(void) {

}

void st05_move();
void st05_move(void *arg0) {
    struct { s8 p[0x3d]; s8 v; } *fa_arg0_3D;
    struct { s8 p[0x40]; s16 v; } *fa_arg0_40;
    s8 temp_a1;

    fa_arg0_40 = (void *)arg0;
    fa_arg0_3D = (void *)arg0;
    temp_a1 = fa_arg0_3D->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_3D->v = (s8) (temp_a1 + 1);
        fa_arg0_40->v = 0x4B0;
        break;
    case 1:
        fa_arg0_40->v = (s16) (fa_arg0_40->v - 1);
        if (fa_arg0_40->v < 0) {
            fa_arg0_3D->v = (s8) (fa_arg0_3D->v + 1);
            cam_shake_set(4U);
        }
        /* fallthrough */
    case 2:
        break;
    }
}

void st06_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/stg", st07_move);

void st08_move(void *arg0);
void st08_move(void *arg0) {
    s16 temp_v1;
    s8 temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x40) + 1;
    M2C_FIELD(arg0, s16 *, 0x40) = temp_v1;
    if ((s16) temp_v1 >= 0x168) {
        ((struct { s8 p[0x40]; s16 v; } *)arg0)->v = 0;
        ((struct { s8 p[0x3d]; s8 v; } *)arg0)->v = 0x10;
    }
    temp_v1_2 = M2C_FIELD(arg0, s8 *, 0x3D);
    if (temp_v1_2 != 0) {
        ((struct { s8 p[0x3d]; s8 v; } *)arg0)->v = (s8)(temp_v1_2 - 1);
    }
}

INCLUDE_ASM("asm/nonmatchings/stg", st09_move);

void st0a_move(void) {

}

void stage_wk_move(void) {
    stage_wk_jmp_tbl__170[stage_type]();
}

INCLUDE_ASM("asm/nonmatchings/stg", stg_tblmove_calc);

INCLUDE_ASM("asm/nonmatchings/stg", stg_tblrevs_calc);

s16 stg_mdlmove_calc(s16 *a0, s32 a1, s32 a2, s32 a3);
s16 stg_mdlmove_calc(s16 *a0, s32 a1, s32 a2, s32 a3) {
#pragma divbyzerocheck on
    return a0[(a2 / (a1 / a3)) % a3];
}
#pragma divbyzerocheck off

INCLUDE_ASM("asm/nonmatchings/stg", stg_mtnmove_calc_l);

INCLUDE_ASM("asm/nonmatchings/stg", stg_get_initpos);
