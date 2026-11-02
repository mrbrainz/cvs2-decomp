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

s32 pl_local_work_init(PLW *);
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
    return pl_local_work_init(temp_s0);
}

INCLUDE_ASM("asm/nonmatchings/work", pl_local_work_init);
