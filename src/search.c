#include "common.h"
#include "plw.h"
void search_move_00();
extern s8 SearchErrorNo;
s8 rival_answer_wait();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Input_UserId(M2C_UNK);
void message_move_00();

INCLUDE_ASM("asm/nonmatchings/search", search_init);

INCLUDE_ASM("asm/nonmatchings/search", tk_eff_mv8);

INCLUDE_ASM("asm/nonmatchings/search", tk_eff_mv9);

INCLUDE_ASM("asm/nonmatchings/search", tk_eff_mv7_0032BDA0);

INCLUDE_ASM("asm/nonmatchings/search", Input_UserId);

INCLUDE_ASM("asm/nonmatchings/search", Input_UserComment);

INCLUDE_ASM("asm/nonmatchings/search", Move_SaveDataEdit);

void search_move_00(void) {
    Input_UserId(0);
}

M2C_UNK Input_UserComment(M2C_UNK);
void search_move_10();
void search_move_10(void) {
    Input_UserComment(0);
}

INCLUDE_ASM("asm/nonmatchings/search", search_move_20);

INCLUDE_ASM("asm/nonmatchings/search", search_move_30);

INCLUDE_ASM("asm/nonmatchings/search", search_move_40);

M2C_UNK Move_SaveDataEdit(M2C_UNK);
void search_move_50();
void search_move_50(void) {
    Move_SaveDataEdit(0);
}

INCLUDE_ASM("asm/nonmatchings/search", search_move_60);

INCLUDE_ASM("asm/nonmatchings/search", search_move_70);

INCLUDE_ASM("asm/nonmatchings/search", SearchResult);

INCLUDE_ASM("asm/nonmatchings/search", search_move);

s8 rival_answer_wait(void) {
    return SearchErrorNo;
}

void message_move_00(void) {
    Input_UserId(1);
}

M2C_UNK Input_UserComment(M2C_UNK);
void message_move_10();
void message_move_10(void) {
    Input_UserComment(1);
}

INCLUDE_ASM("asm/nonmatchings/search", message_move_20);

INCLUDE_ASM("asm/nonmatchings/search", message_move_30);

M2C_UNK Move_SaveDataEdit(M2C_UNK);
void message_move_50();
void message_move_50(void) {
    Move_SaveDataEdit(1);
}

INCLUDE_ASM("asm/nonmatchings/search", message_move_40);

INCLUDE_ASM("asm/nonmatchings/search", message_move);

INCLUDE_ASM("asm/nonmatchings/search", Check_InputLever_0032DF60);
