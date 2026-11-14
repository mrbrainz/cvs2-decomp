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

extern s16 CHAT_LOG_VIEW;
static void line_up(void);
static void line_up(void) {
    s32 temp_a0;
    s32 *p;
    s32 c;

    M2C_FIELD(cd, s32 *, 0xCE4) = (s32) (M2C_FIELD(cd, s32 *, 0xCE4) + 1);
    if (!(M2C_FIELD(cd, s32 *, 0xCE4) & 7)) {
        nfInit(3);
    }
    p = &M2C_FIELD(cd, s32 *, 0xCE4);
    c = M2C_FIELD(cd, s32 *, 0xCE4) < 0x32;
    if (!c) {
        *p = *p - 0x32;
    }
    temp_a0 = M2C_FIELD(cd, s32 *, 0xCEC);
    p = &M2C_FIELD(cd, s32 *, 0xCEC);
    c = (M2C_FIELD(cd, s32 *, 0xCE4) == temp_a0);
    if (c) {
        *p = *p + 1;
        p = &M2C_FIELD(cd, s32 *, 0xCEC);
        c = M2C_FIELD(cd, s32 *, 0xCEC) < 0x32;
        if (!c) {
            *p = *p - 0x32;
        }
        if ((CHAT_LOG_VIEW != 0) && (temp_a0 == M2C_FIELD(cd, s32 *, 0xCE8))) {
            M2C_FIELD(cd, s32 *, 0xCE8) = (s32) M2C_FIELD(cd, s32 *, 0xCEC);
        }
    }
}

extern u16 tk_dc_sw[];
extern u8 kbd[8];
extern u8 wait__78;
static s32 chat_lever_up_ck(void);
static s32 chat_lever_up_ck(void) {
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
static s32 chat_lever_down_ck(void);
static s32 chat_lever_down_ck(void) {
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
