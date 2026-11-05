#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void ge_model_020_sub();
extern void (*gr_mode_move_jp__751[])();
void gr_edit_move();
#include "m2c.h"
s32 ex_usable_check();

INCLUDE_ASM("asm/nonmatchings/ge", spr_window_set);

extern s32 draw_dm23[];
extern void (*groove_main_jp__75[])();
void GrooveEditMain();
void GrooveEditMain(void) {
    groove_main_jp__75[Sys->unk_000[3]]();
    Work_move(5);
    Work_move(3);
    GameTransSet(draw_dm23);
}

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit00);

void groove_edit00_sub();
void groove_edit00_sub(void) {
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(3);
    bg_set(0);
    fog_init(0);
    light_set(0);
    nfInit(0);
    load(0x32);
    load(7);
}

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit01);

extern void (*groove_mode_jp__190[])();
void groove_edit02();
void groove_edit02(void) {
    groove_mode_jp__190[Sys->unk_000[5]]();
}

extern void (*mode_edit__195[])();
void mode_edit();
void mode_edit(void) {
    mode_edit__195[Sys->unk_000[4]]();
}

extern s8 ge_no;
M2C_UNK gr_menu_set02();
extern s8 ge_gauge[2];
extern s8 mc_id;
void mode_edit_0000(void);
void mode_edit_0000(void) {
    s8 *temp_v1;

    Sys->unk_000[6] = mc_id;
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0xA), 0);
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    temp_v1 = ge_gauge + mc_id;
    if (*temp_v1 < 0) {
        *temp_v1 = 6;
    }
    ge_no = 0;
    gr_menu_set02();
}

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0001);

M2C_UNK gr_menu_set03();
extern s8 ge_no;
void mode_edit_0002();
void mode_edit_0002(void) {
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0xA), 0);
    ge_no = 0;
    gr_menu_set03();
}

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0003);

M2C_UNK gr_menu_set04();
void mode_edit_0004();
void mode_edit_0004(void) {
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0xA), 0);
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    ge_no = 0;
    gr_menu_set04();
}

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0005);

INCLUDE_ASM("asm/nonmatchings/ge", subsystem_check);

extern M2C_UNK ge_money;
extern u8 CS_Groove_Work[];
extern s8 ge_yn_f;
extern s8 mc_id;
void mode_edit_0006(void);
void mode_edit_0006(void) {
    if (((s16 *) &ge_money)[mc_id] > 0xFA0) {
        if ((s8)CS_Groove_Work[mc_id * 0x14 + 2] != 0) {
            Sys->unk_000[4] = 8;
        } else {
            ge_yn_f = 1;
            Sys->unk_000[4] = 7;
        }
    } else {
        Sys->unk_000[4] = 8;
    }
}

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0007);

typedef struct {
    float x;
    float y;
    float z;
} GeWinV3;
typedef struct {
    float x;
    float y;
} GeWinV2;
M2C_UNK spr_window_set(GeWinV3 *, GeWinV2);
void ge_window_set(void);
void ge_window_set(void) {
    GeWinV3 pos;
    GeWinV2 size;

    pos.x = 110.0f;
    pos.y = 110.0f;
    pos.z = 9.6999998f;
    size.x = 320.0f;
    size.y = 240.0f;
    spr_window_set(&pos, size);
}

INCLUDE_ASM("asm/nonmatchings/ge", ge_warning_disp);

void mode_edit_0008();
void mode_edit_0008(void) {
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, 0x14, 1);
}

void mode_edit_0009();
void mode_edit_0009(void) {
    M2C_FIELD(Sys, s16 *, 0xA) = (s16) (M2C_FIELD(Sys, s16 *, 0xA) - 1);
    if (M2C_FIELD(Sys, s16 *, 0xA) <= 0) {
        Sys->unk_000[3] = 1;
        M2C_FIELD(Sys, s16 *, 0xE) = 1;
        Sys->unk_000[4] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/ge", mode_save);

INCLUDE_ASM("asm/nonmatchings/ge", mode_load);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit03);

void groove_edit04();
void groove_edit04(void) {
    if (M2C_FIELD(Sys, s16 *, 8) == 0x1F) {
        screen_fade_set(-1, 0x1E, 1);
        Sys->unk_000[3] = 5;
    }
    M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
}

M2C_UNK Work_chain_init(M2C_UNK);
M2C_UNK demo_exit_sub();
M2C_UNK restore_groove_work(M2C_UNK);
void groove_edit05();
void groove_edit05(void) {
    M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
    if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
        Sys->unk_000[1] = 0;
        Work_chain_init(5);
        restore_groove_work(2);
        demo_exit_sub();
    }
}

INCLUDE_ASM("asm/nonmatchings/ge", copy_gr_sub);

INCLUDE_ASM("asm/nonmatchings/ge", copy_groove_work);

INCLUDE_ASM("asm/nonmatchings/ge", restore_gr_sub);

INCLUDE_ASM("asm/nonmatchings/ge", restore_groove_work);

INCLUDE_ASM("asm/nonmatchings/ge", restore_groove_work2);

INCLUDE_ASM("asm/nonmatchings/ge", copy_buff_to_buff);

INCLUDE_ASM("asm/nonmatchings/ge", possibility_buy_goods);

extern s8 mc_id;
extern M2C_UNK ge_money;
void groove_money_limit_ck(void);
void groove_money_limit_ck(void) {
    s16 *temp_a0;
    s16 temp_v1;

    temp_a0 = (s16 *) &ge_money + mc_id;
    temp_v1 = *temp_a0;
    if (temp_v1 > 0x7530) {
        *temp_a0 = 0x752F;
        return;
    }
    if (temp_v1 < 0) {
        *temp_a0 = 0;
    }
}

s32 ex_usable_check(s16 *arg0) {
    return *arg0 < 0xFA1;
}

void gr_edit_move(void *arg0) {
    gr_mode_move_jp__751[M2C_FIELD(arg0, s8 *, 0x23)]();
}

void op_dead_check(s32);
void ge_model_000();
void ge_model_000(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_001);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_002);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_003);

s32 ex_sel_dead_check(s32 arg0);
s32 ex_sel_dead_check(s32 arg0) {
    if (Sys->unk_000[4] != 3) {
        M2C_FIELD(arg0, s8 *, 4) = 0x63;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_004);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_005);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_006);

s32 ex_sel_dead_check(s32 arg0);
void ge_model_007();
void ge_model_007(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        ex_sel_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ge", edit_dead_check);

void edit_dead_check(s32);
void ge_model_008();
void ge_model_008(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        edit_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_009);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_009_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_009_flash);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_010);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_011);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_012_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_012);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_013_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_013);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_014);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_015);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_016);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_017_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_018);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_019);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_020);

void ge_model_020_sub(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F48B439;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
}

INCLUDE_ASM("asm/nonmatchings/ge", ge_mes_disp);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set00);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set01);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set02);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set03);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set04);
