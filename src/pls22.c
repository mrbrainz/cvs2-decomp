#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void pls22_ers();

INCLUDE_ASM("asm/nonmatchings/pls22", pls22_set);

INCLUDE_ASM("asm/nonmatchings/pls22", pls22_set2);

INCLUDE_ASM("asm/nonmatchings/pls22", pls22_cyc_set);

s32 special_req_ck();
extern void (*pls22_jmp_tbl__56[])();
void pls22_move();
void pls22_move(PLW *wk) {
    if (wk->unk_001 != wk->owner->unk_001) {
        Push_work();
        return;
    }
    if (special_req_ck() == 0) {
        pls22_jmp_tbl__56[wk->unk_01C[4]](wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls22", type00_move_00285EB0);

INCLUDE_ASM("asm/nonmatchings/pls22", type00_int_00285F30);

INCLUDE_ASM("asm/nonmatchings/pls22", type00_mov_00285FC0);

INCLUDE_ASM("asm/nonmatchings/pls22", type01_move_00286030);

INCLUDE_ASM("asm/nonmatchings/pls22", type01_int_002860B0);

INCLUDE_ASM("asm/nonmatchings/pls22", type01_mov_00286140);

INCLUDE_ASM("asm/nonmatchings/pls22", type01_die);

INCLUDE_ASM("asm/nonmatchings/pls22", type02_move_002862D0);

INCLUDE_ASM("asm/nonmatchings/pls22", type02_int_00286350);

INCLUDE_ASM("asm/nonmatchings/pls22", type02_mov_00286430);

INCLUDE_ASM("asm/nonmatchings/pls22", type03_move_002864F0);

INCLUDE_ASM("asm/nonmatchings/pls22", type03_int_00286570);

INCLUDE_ASM("asm/nonmatchings/pls22", type03_mov_002866C0);

INCLUDE_ASM("asm/nonmatchings/pls22", type04_move_00286730);

INCLUDE_ASM("asm/nonmatchings/pls22", type04_int_002867B0);

INCLUDE_ASM("asm/nonmatchings/pls22", type04_mov_00286830);

INCLUDE_ASM("asm/nonmatchings/pls22", type05_move_002868B0);

INCLUDE_ASM("asm/nonmatchings/pls22", type05_int_00286920);

INCLUDE_ASM("asm/nonmatchings/pls22", type05_mov_00286A60);

INCLUDE_ASM("asm/nonmatchings/pls22", type05_die);

INCLUDE_ASM("asm/nonmatchings/pls22", pls22_die);

void pls22_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls22", pls22_move2);

INCLUDE_ASM("asm/nonmatchings/pls22", pls22_int2);

void pls22_mov2();
void pls22_mov2(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls22", pls22_init_comn);

void pls22_char_set();
void pls22_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
