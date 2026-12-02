#include "common.h"
#include "plw.h"
#include "m2c.h"

struct batch_v3 { f32 x,y,z; };
s32 fptosi(f32);
static void darkness_eff_main(PLW *wk);
void *darkness_eff_set(void *arg0, void *arg1, s8 arg2);
void *darkness_eff_set(void *arg0, void *arg1, s8 arg2) {
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x26]; s8 v; } *fa_temp_v0_26;
    struct { s8 p[0x27]; s8 v; } *fa_temp_v0_27;
    struct { s8 p[0x42]; s16 v; } *fa_temp_v0_42;
    struct { s8 p[0x8b]; s8 v; } *fa_temp_v0_8B;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0x8e]; s8 v; } *fa_temp_v0_8E;
    struct { s8 p[0xa0]; s32 v; } *fa_temp_v0_A0;
    struct { s8 p[0xa4]; s8 v; } *fa_temp_v0_A4;
    struct { s8 p[0xa5]; s8 v; } *fa_temp_v0_A5;
    struct { s8 p[0xa6]; s16 v; } *fa_temp_v0_A6;
    struct { s8 p[0xac]; u16 v; } *fa_temp_v0_AC;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    void *temp_v0;

    temp_v0 = 0;

    if ((temp_v0 = (void *)Pull_work(0, 0, 0)) != 0) {
        fa_temp_v0_1 = (void *)temp_v0;
        fa_temp_v0_AC = (void *)temp_v0;
        fa_temp_v0_A6 = (void *)temp_v0;
        fa_temp_v0_A5 = (void *)temp_v0;
        fa_temp_v0_A4 = (void *)temp_v0;
        fa_temp_v0_A0 = (void *)temp_v0;
        fa_temp_v0_8E = (void *)temp_v0;
        fa_temp_v0_8C = (void *)temp_v0;
        fa_temp_v0_8B = (void *)temp_v0;
        fa_temp_v0_42 = (void *)temp_v0;
        fa_temp_v0_27 = (void *)temp_v0;
        fa_temp_v0_26 = (void *)temp_v0;
        fa_temp_v0_24 = (void *)temp_v0;
        fa_temp_v0_23 = (void *)temp_v0;
        fa_temp_v0_20 = (void *)temp_v0;

        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)darkness_eff_main;
        M2C_FIELD(temp_v0, void **, 0x18) = arg1;
        fa_temp_v0_1->v = (s8) M2C_FIELD(arg1, s8 *, 1);
        fa_temp_v0_8C->v = (s8) M2C_FIELD(arg1, s8 *, 0x548);
        fa_temp_v0_8E->v = 1;
        fa_temp_v0_24->v = (s8) M2C_FIELD(arg1, s8 *, 0x24);
        fa_temp_v0_8B->v = (s8) (M2C_FIELD(arg1, s8 *, 0x8B) - 1);
        M2C_FIELD(temp_v0, void **, 0x14) = arg0;
        fa_temp_v0_20->v = arg2;
        fa_temp_v0_23->v = (s8) M2C_FIELD(arg1, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        *(struct batch_v3 *)((u8 *)temp_v0 + 0x3C) = *(struct batch_v3 *)((u8 *)arg0 + 0x3C);
        fa_temp_v0_A4->v = (s8) M2C_FIELD(arg0, s8 *, 0xA4);
        fa_temp_v0_A0->v = (s32) M2C_FIELD(arg0, s32 *, 0xA0);
        fa_temp_v0_AC->v = 0;
        if (fa_temp_v0_20->v != 0) {
            fa_temp_v0_AC->v = 0x8000;
            fa_temp_v0_42->v = (s16) (fa_temp_v0_42->v + fptosi(128.0f * M2C_FIELD(temp_v0, f32 *, 0x4C)));
        }
        fa_temp_v0_A5->v = 1;
        fa_temp_v0_A6->v = (s16) M2C_FIELD(arg0, s16 *, 0xA6);
        fa_temp_v0_26->v = 4;
        fa_temp_v0_27->v = 5;
    }
    return temp_v0;
}

struct darkness_v4 { f32 x, y, z, w; };
static void darkness_eff_main(PLW *wk) {
    PLW *lnk;
    PLW *own;
    s8 r;
    u8 *anim;

    own = wk->owner;
    lnk = wk->link;
    if (wk->char_id != own->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = own->obj_prio;
    wk->sort_prio = own->sort_prio - 1;
    wk->disp_flags = own->disp_flags;
    *(struct darkness_v4 *)&wk->alpha = *(struct darkness_v4 *)&own->alpha;
    *(struct batch_v3 *)&wk->scale_x = *(struct batch_v3 *)&own->scale_x;
    if (special_req_ck(wk) != 0) {
        return;
    }
    *(struct batch_v3 *)&wk->pos_fx_x = *(struct batch_v3 *)&lnk->pos_fx_x;
    if (wk->unk_020 != 0) {
        wk->pos_y = wk->pos_y + fptosi(128.0f * wk->scale_y);
    }
    r = wk->routine_0;
    switch (r) {
    case 0:
        wk->routine_0 = r + 1;
        wk->disp_on = 1;
        anim = wk->cd->anim;
        ef_char_set(wk, anim + *(s32 *)(anim + 0xC), 6);
        break;
    case 1:
        ef_char_move(wk);
        if ((s8)wk->frm_flags < 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        break;
    case 2:
        Push_work(wk);
        break;
    }
}
