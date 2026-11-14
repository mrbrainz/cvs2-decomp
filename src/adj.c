#include "common.h"
#include "plw.h"
extern void (*adj_mode_move_jp__118[])();
static void adj_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/adj", display_adjust_move);

extern f32 CS_Option_Work[];
extern s8 display_adjust_buff[8];
static void restore_display_adjust();
static void restore_display_adjust(void) {
    CS_Option_Work[0x4] = (f32) display_adjust_buff[0];
    CS_Option_Work[0x5] = (f32) display_adjust_buff[1];
}

static void adj_mode_move(void *arg0) {
    adj_mode_move_jp__118[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_000);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_001);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_002);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_003);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_004);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_005);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_006);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_007);

INCLUDE_ASM("asm/nonmatchings/adj", display_set00);

typedef struct { f32 x, y, z; } Vec3;
extern u8 model_work[];
extern u8 op_p3_tbl[];
static void display_set01(void *arg0);
static void display_set01(void *arg0) {
    s32 var_s0;
    s8 temp_a1;
    void *temp_v0;
    u8 *src;

    src = (u8 *)arg0;
    var_s0 = 0;
    do {
        temp_v0 = (void *) (Pull_work(0, 3, 0));
        if (temp_v0 == 0) {
            break;
        }
        *(void (**)())((u8 *)temp_v0 + 0x10) = adj_mode_move;
        *(s32 *)((u8 *)temp_v0 + 0x28) = 0x421;
        *(s8 *)((u8 *)temp_v0 + 2) = 0;
        *(s32 *)((u8 *)temp_v0 + 0x90) = (s32)(*(s8 *)(src + 0x20) + 5);
        *(s8 *)((u8 *)temp_v0 + 0x23) = 7;
        *(s16 *)((u8 *)temp_v0 + 0x88) = *(s16 *)((u8 *)temp_v0 + 0x90);
        *(u8 **)((u8 *)temp_v0 + 0x2C) = model_work + 0x40;
        *(Vec3 *)((u8 *)temp_v0 + 0x54) = *(Vec3 *)(src + 0x70);
        *(s8 *)((u8 *)temp_v0 + 0x20) = *(s8 *)(src + 0x20);
        temp_a1 = (s8)((u8)var_s0) + 1;
        var_s0 += 1;
        *(s8 *)((u8 *)temp_v0 + 0x21) = temp_a1;
        *(Vec3 *)((u8 *)temp_v0 + 0x30) = *(Vec3 *)(op_p3_tbl + 0x24);
        *(s16 *)((u8 *)temp_v0 + 0x1C) = 0;
        *(s16 *)((u8 *)temp_v0 + 0x1E) = 0;
    } while (var_s0 < 2);
}
