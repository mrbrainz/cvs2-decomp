#include "common.h"
#include "plw.h"
#include "m2c.h"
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

extern u16 tk_dc_sw[];
extern u8 kbd[8];
extern u8 wait__78;
s32 chat_lever_up_ck(void);
s32 chat_lever_up_ck(void) {
    if (tk_dc_sw[0x2] & 1) {
        wait__78 = 0x14;
        return 1;
    }
    if (kbd[2] == 0x52) {
        wait__78 = 0x14;
        return 1;
    }
    if (kbd[2] == 0x4B) {
        wait__78 = 0x14;
        return 5;
    }
    if (wait__78 != 0) {
        wait__78 -= 1;
        return 0;
    }
    if (tk_dc_sw[0x0] & 1) {
        wait__78 = 4;
        return 1;
    }
    if (kbd[0] == 0x52) {
        wait__78 = 4;
        return 1;
    }
    if (kbd[0] == 0x4B) {
        wait__78 = 4;
        return 5;
    }
    return 0;
}

extern u8 wait__99;
s32 chat_lever_down_ck(void);
s32 chat_lever_down_ck(void) {
    if (tk_dc_sw[0x2] & 2) {
        wait__99 = 0x14;
        return 1;
    }
    if (kbd[2] == 0x51) {
        wait__99 = 0x14;
        return 1;
    }
    if (kbd[2] == 0x4E) {
        wait__99 = 0x14;
        return 5;
    }
    if (wait__99 != 0) {
        wait__99 -= 1;
        return 0;
    }
    if (tk_dc_sw[0x0] & 2) {
        wait__99 = 4;
        return 1;
    }
    if (kbd[0] == 0x51) {
        wait__99 = 4;
        return 1;
    }
    if (kbd[0] == 0x4E) {
        wait__99 = 4;
        return 5;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/chat", chat_msg_add);

void chat_msg_clean(void) {
    memset(cd, 0, 0xDB8);
}

INCLUDE_ASM("asm/nonmatchings/chat", Set_ChatMessageColor);

INCLUDE_ASM("asm/nonmatchings/chat", chat_msg_disp);
