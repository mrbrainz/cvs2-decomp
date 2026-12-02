#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_mov_jp__62_0039B940[])();
void type00_mov_002DABD0();
void pshl15_die();
void move_damg_002DAC90();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl15_ers();

extern s32 Ps2_card_work[];
s32 sceMcGetInfo(s32, s32, void *, void *, void *);
extern u8 Ps2_slot_work[];

s32 ps2McGetInfo(s32 arg0, s32 arg1) {
    u8 *temp_s2;
    s32 var_s3;

    if (Ps2_card_work[0x1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    temp_s2 = (u8 *)Ps2_slot_work + ((arg0 + arg1) * 0xC);
    var_s3 = 0;
    do {
        if (sceMcGetInfo(arg0, arg1, temp_s2, temp_s2 + 4, temp_s2 + 8) == 0) {
            Ps2_card_work[0x1] = 1;
            Ps2_card_work[0x3] = arg0;
            Ps2_card_work[0x4] = arg1;
            if (Ps2_card_work[0x0] == 0) {
                Ps2_card_work[0x0] = 5;
            }
            return 0;
        }
        var_s3 += 1;
    } while (var_s3 < 5);
    return -1;
}


s32 sceMcChdir(s32, s32, s32, void *);
s32 ps2McChdir(s32 arg0, s32 arg1, s32 arg2);
s32 ps2McChdir(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    i = 0;
    do {
        if (sceMcChdir(arg0, arg1, arg2, &Ps2_card_work[0xE]) == 0) {
            Ps2_card_work[1] = 0xC;
            Ps2_card_work[3] = arg0;
            Ps2_card_work[4] = arg1;
            Ps2_card_work[5] = arg2;
            if (Ps2_card_work[0] == 0) {
                Ps2_card_work[0] = 5;
            }
            return 0;
        }
        i += 1;
    } while (i < 5);
    return -1;
}

extern s32 Ps2_card_work[];
s32 sceMcMkdir(s32, s32, s32);
s32 ps2McMkdir(s32 arg0, s32 arg1, s32 arg2);
s32 ps2McMkdir(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    if (Ps2_card_work[0x1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    for (var_s0 = 0; var_s0 < 5; var_s0++) {
        if (sceMcMkdir(arg0, arg1, arg2) == 0) {
            Ps2_card_work[0x1] = 0xB;
            Ps2_card_work[0x3] = arg0;
            Ps2_card_work[0x4] = arg1;
            Ps2_card_work[0x5] = arg2;
            if (Ps2_card_work[0x0] == 0) {
                Ps2_card_work[0x0] = 5;
            }
            return 0;
        }
    }
    return -1;
}

s32 sceMcGetDir(s32, s32, s32, s32, s32, s32);
s32 ps2McGetDir(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 ps2McGetDir(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    i = 0;
    do {
        if (sceMcGetDir(arg0, arg1, arg2, 0, arg3, arg4) == 0) {
            Ps2_card_work[1] = 0xD;
            Ps2_card_work[3] = arg0;
            Ps2_card_work[4] = arg1;
            Ps2_card_work[5] = arg2;
            Ps2_card_work[6] = arg3;
            Ps2_card_work[7] = arg4;
            if (Ps2_card_work[0] == 0) {
                Ps2_card_work[0] = 5;
            }
            return 0;
        }
        i += 1;
    } while (i < 5);
    return -1;
}

s32 sceMcFormat(s32, s32);
s32 ps2McFormat(s32 arg0, s32 arg1);
s32 ps2McFormat(s32 arg0, s32 arg1) {
    s32 i;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    if (*(s32 *)((u8 *)Ps2_slot_work + ((arg0 + arg1) * 0xC) + 8) == 1) {
        return -1;
    }
    i = 0;
    do {
        if (sceMcFormat(arg0, arg1) == 0) {
            Ps2_card_work[1] = 0x10;
            Ps2_card_work[3] = arg0;
            Ps2_card_work[4] = arg1;
            if (Ps2_card_work[0] == 0) {
                Ps2_card_work[0] = 5;
            }
            return 0;
        }
        i += 1;
    } while (i < 5);
    return -1;
}

s32 sceMcOpen(s32, s32, s32, s32);
s32 ps2McOpen(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 ps2McOpen(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    i = 0;
    do {
        if (sceMcOpen(arg0, arg1, arg2, arg3) == 0) {
            Ps2_card_work[1] = 2;
            Ps2_card_work[3] = arg0;
            Ps2_card_work[4] = arg1;
            Ps2_card_work[5] = arg2;
            Ps2_card_work[8] = arg3;
            if (Ps2_card_work[0] == 0) {
                Ps2_card_work[0] = 5;
            }
            return 0;
        }
        i += 1;
    } while (i < 5);
    return -1;
}

s32 sceMcClose(s32);
extern s32 Ps2_card_work[];
s32 ps2McClose();
s32 ps2McClose(s32 arg0) {
    s32 var_s0;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    var_s0 = 0;
loop_3:
    if (sceMcClose(arg0) == 0) {
        Ps2_card_work[1] = 3;
        Ps2_card_work[9] = arg0;
        if (Ps2_card_work[0] == 0) {
            Ps2_card_work[0] = 5;
        }
        return 0;
    }
    var_s0 += 1;
    if (var_s0 >= 5) {
        return -1;
    }
    goto loop_3;
}

s32 sceMcSeek(s32, s32, s32);
s32 ps2McSeek();
s32 ps2McSeek(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    var_s0 = 0;
loop_3:
    if (sceMcSeek(arg0, arg1, arg2) == 0) {
        Ps2_card_work[1] = 4;
        Ps2_card_work[9] = arg0;
        Ps2_card_work[10] = arg1;
        Ps2_card_work[11] = arg2;
        if (Ps2_card_work[0] == 0) {
            Ps2_card_work[0] = 5;
        }
        return 0;
    }
    var_s0 += 1;
    if (var_s0 >= 5) {
        return -1;
    }
    goto loop_3;
}

s32 sceMcRead(s32, s32, s32);
s32 ps2McRead();
s32 ps2McRead(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    var_s0 = 0;
loop_3:
    if (sceMcRead(arg0, arg1, arg2) == 0) {
        Ps2_card_work[1] = 5;
        Ps2_card_work[9] = arg0;
        Ps2_card_work[12] = arg1;
        Ps2_card_work[13] = arg2;
        if (Ps2_card_work[0] == 0) {
            Ps2_card_work[0] = 5;
        }
        return 0;
    }
    var_s0 += 1;
    if (var_s0 >= 5) {
        return -1;
    }
    goto loop_3;
}

s32 sceMcWrite(s32, s32, s32);
s32 ps2McWrite();
s32 ps2McWrite(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    var_s0 = 0;
loop_3:
    if (sceMcWrite(arg0, arg1, arg2) == 0) {
        Ps2_card_work[1] = 6;
        Ps2_card_work[9] = arg0;
        Ps2_card_work[12] = arg1;
        Ps2_card_work[13] = arg2;
        if (Ps2_card_work[0] == 0) {
            Ps2_card_work[0] = 5;
        }
        return 0;
    }
    var_s0 += 1;
    if (var_s0 >= 5) {
        return -1;
    }
    goto loop_3;
}

s32 sceMcFlush(s32);
s32 ps2McFlush();
s32 ps2McFlush(s32 arg0) {
    s32 var_s0;

    if (Ps2_card_work[1] != 0) {
        return -1;
    }
    var_s0 = 0;
loop_3:
    if (sceMcFlush(arg0) == 0) {
        Ps2_card_work[1] = 0xA;
        Ps2_card_work[9] = arg0;
        if (Ps2_card_work[0] == 0) {
            Ps2_card_work[0] = 5;
        }
        return 0;
    }
    var_s0 += 1;
    if (var_s0 >= 5) {
        return -1;
    }
    goto loop_3;
}

s32 ps2McDelete(s32 arg0, s32 arg1, s32 arg2);
s32 ps2McDelete(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    if (Ps2_card_work[0x1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    for (var_s0 = 0; var_s0 < 5; var_s0++) {
        if (sceMcDelete(arg0, arg1, arg2) == 0) {
            Ps2_card_work[0x1] = 0xF;
            Ps2_card_work[0x3] = arg0;
            Ps2_card_work[0x4] = arg1;
            Ps2_card_work[0x5] = arg2;
            if (Ps2_card_work[0x0] == 0) {
                Ps2_card_work[0x0] = 5;
            }
            return 0;
        }
    }
    return -1;
}

s32 ps2McGetEntSpace(s32 arg0, s32 arg1, s32 arg2);
s32 ps2McGetEntSpace(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    if (Ps2_card_work[0x1] != 0) {
        return -1;
    }
    if (arg0 >= 2) {
        return -1;
    }
    if (arg1 > 0) {
        return -1;
    }
    for (var_s0 = 0; var_s0 < 5; var_s0++) {
        if (sceMcGetEntSpace(arg0, arg1, arg2) == 0) {
            Ps2_card_work[0x1] = 0x12;
            Ps2_card_work[0x3] = arg0;
            Ps2_card_work[0x4] = arg1;
            Ps2_card_work[0x5] = arg2;
            if (Ps2_card_work[0x0] == 0) {
                Ps2_card_work[0x0] = 5;
            }
            return 0;
        }
    }
    return -1;
}

static void pshl15_move();
void pshl15_set();
void pshl15_set(PLW *wk) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl15_move;
        temp_v0->unk_020 = 0;
        temp_v0->unk_021 = 0;
        temp_v0->strength = (u8) wk->strength;
        temp_v0->is_square = 0;
        temp_v0->owner = wk;
        temp_v0->ratio = (u8) wk->ratio;
        temp_v0->side = (s8) wk->side;
        temp_v0->oricom_timer = (s16) wk->oricom_timer;
        temp_v0->pl_slot = (s8) wk->slot;
        temp_v0->char_id = (s8) wk->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    wk->shell = temp_v0;
}

extern void (*pshl15_move_jmp_tbl__44[2])();
static void pshl15_move();
static void pshl15_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl15_move_jmp_tbl__44[wk->unk_020]();
}

extern void (*type00_move_jmp_tbl__52_0039B930[])();
void type00_move_002DAAB0();
void type00_move_002DAAB0(PLW *wk) {
    type00_move_jmp_tbl__52_0039B930[wk->routine_0]();
}

void type00_int_002DAAD0(PLW *wk);
void type00_int_002DAAD0(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->vital = 0xFF;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a1 = temp_s0->dir;
    wk->dir = temp_a1;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0;
    wk->unk_0A8[0] = 0;
    wk->unk_0A8[3] = 0;
    wk->unk_0A8[2] = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer = 4;
    type00_mov_002DABD0(wk, temp_a1, 1);
}

void type00_mov_002DABD0(PLW *wk) {
    type00_mov_jp__62_0039B940[wk->routine_1]();
}

void move_free_002DABF0(void *arg0);
void move_free_002DABF0(void *arg0) {
    struct pos3 { f32 x, y, z; };
    s16 temp_v1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, void **, 0x18);
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
    M2C_FIELD(arg0, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 0) = 2;
    } else if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (M2C_FIELD(temp_a2, s8 *, 6) != 7)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 0) = 2;
    }
    *(struct pos3 *)((u8 *)arg0 + 0x3C) = *(struct pos3 *)((u8 *)temp_a2 + 0x3C);
}

void move_damg_002DAC90(PLW *wk) {
    wk->work_status = WORK_STATUS_ACTIVE;
    wk->vital = 0xFF;
    wk->routine_1 = 0;
}

void pshl15_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pshl15_ers(PLW *wk) {
    Push_hitck();
}
