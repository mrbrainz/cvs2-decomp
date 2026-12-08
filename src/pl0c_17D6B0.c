#include "common.h"
#include "plw.h"
#include "m2c.h"

void pl0c_eff_main(PLW *a0);
void pl0c_eff_set(PLW *arg0, s8 arg1);
void pl0c_eff_set(PLW *arg0, s8 arg1) {
    PLW *temp_v0;

    temp_v0 = (PLW *) Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pl0c_eff_main;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 1;
        temp_v0->work_status = 1;
        temp_v0->unk_020 = arg1;
    }
}

void Push_work(void *);
s32 special_req_ck(void *);
extern void (*eff_jmp_tbl__44[])(void *);
void pl0c_eff_main(PLW *a0) {
    struct pos3 { f32 x, y, z; };
    signed char *p = (signed char *)a0;
    signed char *q = *(signed char **)((char *)a0 + 0x18);

    if (p[1] != q[1]) {
        Push_work(a0);
        return;
    }

    p[0x24] = q[0x24];
    p[0x8B] = q[0x8B] - 1;
    *(struct pos3 *)((u8 *)p + 0x48) = *(struct pos3 *)((u8 *)q + 0x48);

    if (special_req_ck(a0) == 0) {
        eff_jmp_tbl__44[p[4]](a0);
    }
}

void pl0c_eff_move();
void pl0c_eff_init();
void pl0c_eff_init(PLW *wk) {
    PLW *temp_a3;
    s16 temp_a1;
    u8 *temp_a2;
    u8 *temp_t0;

    wk->routine_0 += 1;
    temp_a3 = wk->owner;
    wk->cd = temp_a3->cd;
    temp_t0 = temp_a3->cd->anim;
    temp_a2 = &temp_t0[M2C_FIELD(temp_t0, s32 *, 0xC)];
    M2C_FIELD(wk, u8 **, 0xC0) = temp_a2;
    wk->unk_0A5[0] = 1;
    temp_a1 = temp_a3->disp_prio;
    wk->disp_prio = temp_a1;
    wk->disp_on = 0;
    wk->blend_src = 4;
    wk->blend_dst = 5;
    pl0c_eff_move();
}

extern void (*eff_move_tbl__58[2])();
void pl0c_eff_move();
void pl0c_eff_move(PLW *wk) {
    eff_move_tbl__58[wk->unk_020]();
}
