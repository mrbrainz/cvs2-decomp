#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 Work_init_all();
s32 Work_init_all(void) {
    Work_chain_init(0);
    Work_chain_init(1);
    Work_chain_init(2);
    Work_chain_init(3);
    Work_chain_init(4);
    Work_chain_init(5);
    Work_chain_init(6);
    Work_chain_init(7);
    Work_chain_init(8);
    Hitck_init();
    Player_work_init(0);
    Player_work_init(1);
    return WorkStackClear();
}

M2C_UNK Hitck_init();
M2C_UNK Player_work_init(M2C_UNK);
M2C_UNK WorkStackClear();
M2C_UNK Work_init();
void Work_init_all_all();
void Work_init_all_all(void) {
    Work_init();
    Hitck_init();
    Player_work_init(0);
    Player_work_init(1);
    WorkStackClear();
}

static void pl_local_work_init(PLW *arg0);
void Player_work_init_sys(s32 arg0);
void Player_work_init_sys(s32 arg0) {
    PLW *temp_s1;

    temp_s1 = &player_work[arg0];
    memset((s32) temp_s1, 0, 0x5D0);
    temp_s1->unk_548 = arg0;
    pl_local_work_init(temp_s1);
}

s32 Player_work_init(s32 arg0) {
    PLW *temp_s0;

    temp_s0 = &player_work[arg0];
    memset((s32) temp_s0, 0, 0x4CC);
    pl_local_work_init(temp_s0);
}

extern u8 pl_table_bin[];
static void pl_local_work_init(PLW *arg0) {
    arg0->unk_001 = arg0->chr_id;
    arg0->unk_025 = arg0->unk_558[0xC];
    arg0->unk_003 = 0xFF;
    arg0->cd = (void *) ((u8 *)pl_table_bin + (arg0->unk_548 << 6));
    arg0->disp_prio = (arg0->unk_548 != 0) ? 8 : 0;
    arg0->opp = &player_work[1 - arg0->unk_548];
}
