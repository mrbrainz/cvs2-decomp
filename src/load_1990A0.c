#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK LoadBinReq(M2C_UNK, s32);
extern s32 RAM_FREE_WORK_START;
void load_req_win_message();

INCLUDE_ASM("asm/nonmatchings/load_1990A0", light_set_stage);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_player);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_req_player);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_cpy_player);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_feplib);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_win_message);

void load_req_win_message(void) {
    LoadBinReq(7, RAM_FREE_WORK_START);
}

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_demo_message);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_player_edit);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", demo_face_lr_check);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", sort_player_face);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_player_face);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_req_player_face);

INCLUDE_ASM("asm/nonmatchings/load_1990A0", load_req_player_face_once);
