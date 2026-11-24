#include "common.h"
#include "plw.h"
#include "m2c.h"
void ratio_sub_end();

extern struct {
    u8 pad[4];
    u8 state[6];
    u16 timer;
    u16 cnt;  /* names UNVERIFIED; offsets from ratio_ratio_adjust */
    u8 pad2[8];
    s8 sel[3];
    u8 hold[3];
} SelectWork;
static void ratio_sel_sub(void *arg0);
static void ratio_ratio_adjust(PLW *arg0);
M2C_UNK dm02_00_set();
M2C_UNK dm02_00_set2();
void ratio_select(void);
void ratio_select(void) {
    s32 var_s0;
    PLW *var_s1;

    switch (SelectWork.pad[2]) {
    case 0:
        SelectWork.pad[2]++;
        SelectWork.cnt = 0x4B0U;
        ratio_ratio_adjust(player_work);
        ratio_ratio_adjust(&player_work[1]);
        sel_item00_set();
        dm02_00_set();
        dm02_00_set2();
        break;
    case 1:
        if (SelectWork.timer > 0x78) {
            SelectWork.cnt--;
            if (SelectWork.cnt <= 0) {
                SelectWork.cnt = 0U;
            }
        }
        var_s1 = player_work;
        var_s0 = 0;
        do {
            ratio_sel_sub(var_s1);
            var_s0 += 1;
            var_s1 += 1;
        } while (var_s0 < 2);
        if (SelectWork.sel[2] == 3) {
            SelectWork.pad[2]++;
            if (SelectWork.timer < 0x78) {
                SelectWork.cnt = 0xA0 - SelectWork.timer;
            } else {
                SelectWork.cnt = 0x28U;
            }
        }
        break;
    case 2:
        SelectWork.cnt--;
        if ((s16)SelectWork.cnt <= 0) {
            SelectWork.pad[2]++;
            screen_fade_set(0, 0x28, 6);
        }
        break;
    case 3:
        if (screen_fade_ck() == 0) {
            SelectWork.cnt = 0U;
            SelectWork.sel[2] = 0x30;
        }
        break;
    }
}

extern void (*ratio_sel_sub_jp__69[])();
static void ratio_sel_sub(void *arg0) {
    s8 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s8 *, 0x548);
    ratio_sel_sub_jp__69[SelectWork.state[temp_a1]](arg0);
}

void dm02_00_set4();
s32 ratio_sel_team_check(void *arg0);
s32 ratio_sel_pl_check(void *arg0);
void ratio_sub_init(PLW *arg0);
void ratio_sub_init(PLW *arg0) {
    SelectWork.state[arg0->unk_548] += 1;
    if (ratio_sel_pl_check(arg0) == 0 || ratio_sel_team_check(arg0) == 0) {
        SelectWork.state[arg0->unk_548] = 3;
        dm02_00_set4(arg0);
        return;
    }
    SelectWork.sel[arg0->unk_548] = 0;
}

void ratio_sub_wait(void *arg0);
void ratio_sub_wait(void *arg0) {
    if (SelectWork.timer > 0x78) {
        SelectWork.state[M2C_FIELD(arg0, s8 *, 0x548)]++;
    }
}

void ratio_sub_sel(PLW *arg0);
void ratio_sub_sel(PLW *arg0) {
    s32 temp_a0;
    s32 var_v1;
    s8 *var_a1;
    s8 temp_a2;
    u16 temp_a1;
    u8 *temp_a3;
    u8 temp_v1_2;

    if (SelectWork.cnt <= 0) {
        SelectWork.state[arg0->unk_548] += 1;
        dm02_00_set4(arg0);
        return;
    }
    temp_a2 = arg0->unk_548;
    var_a1 = (s8 *)SelectWork.hold + temp_a2;
    temp_v1_2 = *var_a1;
    if (temp_v1_2 == 0) {
        temp_a3 = *(u8 **)((u8 *)arg0 + 0x4EC);
        temp_a1 = *(u16 *)(temp_a3 + 4);
        if (temp_a1 & 0x8770) {
            SelectWork.state[temp_a2] += 1;
            dm02_00_set4(arg0);
        } else {
            temp_a0 = temp_a1 | *(u16 *)(temp_a3 + 0x10);
            if (temp_a0 & 4) {
                SelectWork.sel[temp_a2] -= 1;
                SelectWork.hold[arg0->unk_548] = 1;
                CpSnd_sl_vo_Req((arg0->unk_548 * 4) & 0xFF, 8, 0);
            } else if (temp_a0 & 8) {
                SelectWork.sel[temp_a2] += 1;
                SelectWork.hold[arg0->unk_548] = 1;
                CpSnd_sl_vo_Req((arg0->unk_548 * 4) & 0xFF, 8, 0);
            }
        }
        SelectWork.sel[arg0->unk_548] = (SelectWork.sel[arg0->unk_548] + 3) % 3;
    } else {
        *var_a1 = temp_v1_2 - 1;
    }
}

extern s8 sel_ratio_level_tbl[3][3][3];
void ratio_sub_dec(PLW *arg0);
void ratio_sub_dec(PLW *arg0) {
    s32 i;

    SelectWork.state[arg0->unk_548] += 1;
    SelectWork.sel[2] |= 1 << arg0->unk_548;
    if (Sys->unk_03B[0xC8] & arg0->unk_4D2[6]) {
        return;
    }
    for (i = 0; i < 3; i++) {
        arg0->unk_518[0x10 + i] = sel_ratio_level_tbl[arg0->unk_518[0x15] - 1][SelectWork.sel[arg0->unk_548]][i];
    }
}

void ratio_sub_end(void) {

}

static void ratio_ratio_adjust(PLW *arg0) {
    s8 temp_v1;

    if ((s8) ratio_sel_team_check(arg0) == 0) {
        SelectWork.sel[arg0->unk_548] = 0;
    }
    if (!(Sys->unk_03B[0xC8] & M2C_FIELD(arg0, s8 *, 0x4D8)) && ((Sys->unk_03B[0xC9] & (1 << arg0->unk_548)) == 0)) {
        switch (M2C_FIELD(arg0, s8 *, 0x52D)) {
        case 1:
            SelectWork.sel[arg0->unk_548] = 0;
            break;
        case 2:
            switch (M2C_FIELD(arg0, s8 *, 0x528)) {
            case 2:
                SelectWork.sel[arg0->unk_548] = 1;
                return;
            case 0:
                SelectWork.sel[arg0->unk_548] = 2;
                return;
            case 1:
            default:
                SelectWork.sel[arg0->unk_548] = 0;
                break;
            }
            break;
        case 3:
            switch (M2C_FIELD(arg0, s8 *, 0x528)) {
            case 0:
                if (M2C_FIELD(arg0, s8 *, 0x529) == 1) {
                    SelectWork.sel[arg0->unk_548] = 1;
                    return;
                }
                SelectWork.sel[arg0->unk_548] = 2;
                return;
            case 1:
            default:
                SelectWork.sel[arg0->unk_548] = 0;
                break;
            }
            break;
        default:
            ((struct { s8 p[0x52d]; s8 v; } *)arg0)->v = 1;
            ((struct { s8 p[0x51c]; s8 v; } *)arg0)->v = 0;
            SelectWork.sel[arg0->unk_548] = 0;
            break;
        }
    }
}

s32 ratio_sel_pl_check(void *arg0) {
    s32 player_bit = 1 << M2C_FIELD(arg0, s8 *, 0x548);
    return (M2C_FIELD(Sys, s8 *, 0x104) & player_bit) != 0;
}

s32 ratio_sel_team_check(void *arg0) {
    return (M2C_FIELD(arg0, s8 *, 0x52D) == 1) ^ 1;
}
