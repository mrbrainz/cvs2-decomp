#include "common.h"
#include "plw.h"
void pls1a_ers();
void pls1a_die();

void free_set_0027FF30(s32, s32);
void pls1a_set();
void pls1a_set(s32 arg0, s32 arg1) {
    u32 temp_s2;

    temp_s2 = arg1 & 0xFF;
    switch (temp_s2) {
    case 0:
        free_set_0027FF30(arg0, 1);
        break;
    case 1:
        free_set_0027FF30(arg0, 2);
        break;
    case 2:
        free_set_0027FF30(arg0, 3);
        break;
    case 3:
        free_set_0027FF30(arg0, 4);
        break;
    case 5:
        free_set_0027FF30(arg0, 5);
        break;
    case 6:
        free_set_0027FF30(arg0, 6);
        break;
    case 7:
        free_set_0027FF30(arg0, 7);
        break;
    case 8:
        free_set_0027FF30(arg0, 8);
        break;
    }
    if ((s32) temp_s2 >= 0x2B) {
        free_set_0027FF30(arg0, arg1);
    }
}

#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
static s32 pls1a_move(void *arg0, s32 arg1);

void free_set_0027FF30(s32 arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_v0;

    if ((temp_v0 = (void *) (Pull_work(0, 0, 0))) != 0) {
        M2C_FIELD(temp_v0, M2C_UNK (**)(void *, s32), 0x10) = pls1a_move;
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    temp_a1 = arg1 & 0xFF;
    if (temp_a1 == 5) {
        pls1a_move(temp_v0, temp_a1);
    }
}


extern void (*pls1a_jmp_tbl1__64[])();
extern void (*pls1a_jmp_tbl__63[])();
static s32 pls1a_move(void *arg0, s32 arg1) {
    struct pos3 { f32 x, y, z; };
    s8 temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(arg0, void **, 0x18);
    temp_a1 = M2C_FIELD(arg0, s8 *, 1);
    temp_a3 = M2C_FIELD(temp_a2, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        Push_work(arg0, temp_a1, temp_a2, temp_a3);
    } else if (M2C_FIELD(arg0, s8 *, 0x20) >= 0x2B) {
        M2C_FIELD(arg0, f32 *, 0x60) = M2C_FIELD(temp_a2, f32 *, 0x60);
        M2C_FIELD(arg0, s32 *, 0x28) = M2C_FIELD(temp_a2, s32 *, 0x28);
        M2C_FIELD(arg0, s32 *, 0x28) = M2C_FIELD(arg0, s32 *, 0x28) | 0x20;
        *(struct pos3 *)((u8 *)arg0 + 0x48) = *(struct pos3 *)((u8 *)temp_a2 + 0x48);
        if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
            pls1a_jmp_tbl1__64[M2C_FIELD(arg0, s8 *, 4)](arg0, temp_a1, temp_a2, temp_a3);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x60) = M2C_FIELD(temp_a2, f32 *, 0x60);
        M2C_FIELD(arg0, s32 *, 0x28) = M2C_FIELD(arg0, s32 *, 0x28) | 0x20;
        pls1a_jmp_tbl__63[M2C_FIELD(arg0, s8 *, 4)](arg0, temp_a1, temp_a2, temp_a3);
    }
}

s32 fptosi(f32);
void pls1a_mov(PLW *wk);
void pls1a_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;

    temp_s0 = wk->owner;
    if (wk->unk_020 == 5) {
        if (Sys->unk_13F[3] == 0) {
            if (screen_lr_ck(wk) == 0) {
                wk->routine_0 += 1;
                return;
            }
            if (temp_s0->routine_0 != ROUTINE_0_MOVE) {
                if (temp_s0->routine_1 != 1) {
                    wk->routine_0 += 1;
                    wk->disp_on = 0;
                }
            }
            ef_char_move(wk);
            if (wk->frm_03 != 0) {
                pl_rate_add(wk);
            }
        }
    } else {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
        } else {
            temp_v1 = wk->unk_020;
            switch (temp_v1) {                      /* irregular */
            case 3:
            case 6:
                wk->pos_y = wk->pos_y + fptosi(3.0f * temp_s0->scale_y);
                if (((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) || ((s8) wk->frm_flags < 0)) {
                    wk->routine_0 += 1;
                    wk->disp_on = 0;
                }
                break;
            case 4:
                wk->pos_y = wk->pos_y + fptosi(4.0f * temp_s0->scale_y);
                if (((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) || ((s8) wk->frm_flags < 0)) {
                    wk->routine_0 += 1;
                    wk->disp_on = 0;
                }
                break;
            default:
                wk->vel_x -= 1;
                if (wk->vel_x < 0x12) {
                    wk->scale_x *= 0.8f;
                }
                if (wk->vel_x < 0x1C) {
                    wk->scale_y *= 1.2f;
                }
                break;
            }
            if (((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) || (wk->vel_x == 0)) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
            }
        }
        ef_char_move(wk);
    }
}

void pls1a_int1(PLW *wk);
void pls1a_int1(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a2 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_a2->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    wk->obj_prio = 3;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_a2->disp_prio;
    wk->dir = temp_a2->dir;
    temp_v1 = temp_a2->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
}

void pls1a_mov1(PLW *wk) {
    struct vec3 { f32 v[3]; };
    u8 *temp_s1;
    PLW *temp_s2;

    temp_s2 = wk->owner;
    *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)((u8 *)temp_s2 + 0x3C);
    temp_s1 = (u8 *)temp_s2 + 0x110;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
    } else if ((s8)wk->unk_020 != temp_s1[2]) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    } else if (temp_s2->routine_0 != ROUTINE_0_MOVE && temp_s2->routine_1 != 1) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls1a_int(PLW *wk);
void pls1a_int(PLW *wk) {
    PLW *ow;
    u8 *ch;
    PLW *opp;
    s32 ofs;
    u8 *anim;
    s16 dx;

    ow = wk->owner;
    opp = ow->opp;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    ofs = 0;
    wk->cd = ow->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&ow->pos_fx_x;
    wk->alpha = 1.0f;
    wk->disp_flags = ow->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)&wk->scale_x = *(V3f *)&ow->scale_x;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = ow->disp_prio;
    wk->dir = ow->dir;
    anim = ow->cd->anim;
    ch = &anim[M2C_FIELD(anim, s32 *, 0xC)];
    switch (wk->unk_020) {
    case 0:
        ofs = 0x10;
        ef_char_set(wk, ch, ow->strength + 0x28);
        wk->vel_x = 0x1E;
        break;
    case 1:
        ofs = 0x10;
        ef_char_set(wk, ch, 0x20);
        wk->vel_x = 0x58;
        wk->scale_x *= 1.5f;
        wk->scale_y *= 1.5f;
        break;
    case 2:
        ofs = 0x10;
        if (ow->strength == 1) {
            ef_char_set(wk, ch, 0x20);
        } else {
            ef_char_set(wk, ch, 0x24);
        }
        wk->vel_x = 0x62;
        wk->scale_x *= 1.5f;
        wk->scale_y *= 1.5f;
        break;
    case 3:
        ofs = 0x28;
        wk->pos_y = wk->pos_y + fptosi(16.0f * ow->scale_y);
        ef_char_set(wk, ch, 0x29);
        wk->vel_x = 0x1E;
        break;
    case 4:
        ofs = -0x24;
        wk->pos_y = wk->pos_y - fptosi(16.0f * ow->scale_y);
        ef_char_set(wk, ch, ow->strength + 0x28);
        wk->vel_x = 0x1E;
        break;
    case 5:
        dx = (s32)(-58.0f * ow->scale_x);
        wk->vel_x = 0x70000;
        wk->acc_x = 0;
        wk->vel_y = 0x58000;
        wk->acc_y = -0x4000;
        wk->obj_prio = 2;
        wk->blend_dst = BLEND_INVSRCALPHA;
        if (ow->dir != 0) {
            wk->vel_x = -wk->vel_x;
            dx = -dx;
        }
        wk->pos_x = wk->pos_x + dx;
        ef_char_set(wk, ch, 0x36);
        return;
    case 6:
        ofs = -0x24;
        wk->pos_y = wk->pos_y - fptosi(16.0f * ow->scale_y);
        ef_char_set(wk, ch, 0x29);
        wk->vel_x = 0x1E;
        break;
    case 7:
        ofs = 0x10;
        ef_char_set(wk, ch, 0x20);
        wk->vel_x = 0x58;
        wk->scale_x *= 1.2f;
        wk->scale_y *= 1.2f;
        break;
    case 8:
        ofs = 0x10;
        if (ow->strength == 1) {
            ef_char_set(wk, ch, 0x20);
        } else {
            ef_char_set(wk, ch, 0x24);
        }
        wk->vel_x = 0x62;
        wk->scale_x *= 1.2f;
        wk->scale_y *= 1.2f;
        break;
    }
    if (wk->dir == 0) {
        wk->pos_x = (s32)((f32)opp->pos_x - (f32)ofs * ow->scale_x);
    } else {
        wk->pos_x = (s32)((f32)opp->pos_x + (f32)ofs * ow->scale_x);
    }
}

void pls1a_die(PLW *wk) {
    wk->routine_0 += 1;
    pls1a_ers(wk);
}

void pls1a_ers(PLW *wk) {
    Push_work();
}
