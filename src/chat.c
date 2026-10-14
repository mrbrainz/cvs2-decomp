#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
extern s32 cd;
void chat_msg_clean();
void nfExit();
void CP_Fade_OUT();
void CP_Fade_IN();

void CP_Fade_IN(void) {

}

void CP_Fade_OUT(void) {

}

void nfExit(void) {

}

INCLUDE_ASM("asm/nonmatchings/chat", line_up);

INCLUDE_ASM("asm/nonmatchings/chat", chat_lever_up_ck);

INCLUDE_ASM("asm/nonmatchings/chat", chat_lever_down_ck);

INCLUDE_ASM("asm/nonmatchings/chat", chat_msg_add);

void chat_msg_clean(void) {
    memset(cd, 0, 0xDB8);
}

INCLUDE_ASM("asm/nonmatchings/chat", Set_ChatMessageColor);

INCLUDE_ASM("asm/nonmatchings/chat", chat_msg_disp);
