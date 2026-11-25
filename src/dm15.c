#include "common.h"
#include "plw.h"
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"

typedef struct {
    s32 unk0;
    s32 count;
} KanaBufEntry;
extern KanaBufEntry kana_buf[];
s32 count_byte_kana_buf(s32 idx, s32 n);
s32 count_byte_kana_buf(s32 idx, s32 n) {
    s32 sum;
    KanaBufEntry *entry;

    sum = 0;
    entry = &kana_buf[idx];
    while (n > 0) {
        sum += entry->count;
        n--;
        entry++;
    }
    return sum;
}

INCLUDE_ASM("asm/nonmatchings/dm15", TitleLogoDispInit);

f32 flCos(f32);
extern f32 cam_w[];
void TitleLogoCamMove(void);
void TitleLogoCamMove(void) {
    cam_w[6] += 0.6f;
    if (cam_w[6] >= 360.0f) {
        cam_w[6] -= 360.0f;
    }
    cam_w[1] = 860.0f + 250.0f * flCos((cam_w[6] * 3.1415927f) / 180.0f);
    cam_w[1] *= 10.0f;
}

void dm15_00_00();
extern u8 model_work[];
extern u8 dm15_00_data[];
void dm15_00_set(PLW *wk);
void dm15_00_set(PLW *wk) {
    s32 var_s0;
    u8 *var_s1;
    void *var_v0;

    var_s1 = dm15_00_data;
    var_s0 = 0;
loop_1:
    if (var_s1[7] == 0) {
        var_v0 = (void *) (Pull_work(0, 1, 1));
        if (var_v0 == 0) {
            return;
        }
    } else {
        var_v0 = (void *) (Pull_work(0, 0, 1));
        if (var_v0 == 0) {
            return;
        }
    }
    M2C_FIELD(var_v0, void (**)(PLW *), 0x10) = dm15_00_00;
    var_s0 += 1;
    M2C_FIELD(var_v0, u8 *, 0x22) = var_s1[0];
    M2C_FIELD(var_v0, s16 *, 0x88) = (s16) (s8) M2C_FIELD(var_v0, u8 *, 0x22);
    M2C_FIELD(var_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    M2C_FIELD(var_v0, u8 *, 0x20) = var_s1[1];
    M2C_FIELD(var_v0, u8 *, 0x21) = var_s1[2];
    M2C_FIELD(var_v0, u8 *, 0x23) = var_s1[3];
    M2C_FIELD(var_v0, u8 *, 1) = var_s1[4];
    M2C_FIELD(var_v0, s32 *, 0x90) = (s32) var_s1[5];
    M2C_FIELD(var_v0, s32 *, 0x94) = (s32) var_s1[6];
    M2C_FIELD(var_v0, s32 *, 0x98) = (s32) var_s1[7];
    var_s1 += 8;
    if (var_s0 < 8) {
        goto loop_1;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm15", dm15_00_00);
