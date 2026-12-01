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

char *strcpy(char *, const char *);
s32 strlen(const char *);
s32 check_code(s32 arg0);
void chat_msg_add(char *name, char *head, char *msg, s32 c0, s32 c1, s32 c2, s32 c3);
void chat_msg_add(char *name, char *head, char *msg, s32 c0, s32 c1, s32 c2, s32 c3) {
    char buf[41];
    s32 len;
    s32 lim;
    s32 i;
    char *p;

    strcpy((char *)cd + *(s32 *)(cd + 0xCE4) * 8, name);
    strcpy((char *)cd + *(s32 *)(cd + 0xCE4) * 17 + 0x190, head);
    ((u8 *)(*(s32 *)(cd + 0xCE4) + cd))[0xCF0] = c0;
    ((u8 *)(*(s32 *)(cd + 0xCE4) + cd))[0xD22] = c1;
    ((u8 *)(*(s32 *)(cd + 0xCE4) + cd))[0xD54] = c2;
    ((u8 *)(*(s32 *)(cd + 0xCE4) + cd))[0xD86] = c3;
    if (*name != 0) {
        len = strlen(head) + 13;
        len += strlen(msg);
        lim = 64 - (strlen(head) + 13);
    } else {
        len = strlen(head) + 1;
        len += strlen(msg);
        lim = 64 - (strlen(head) + 1);
    }
    if (len > 64) {
        i = 0;
        do {
            if (check_code((u8)*msg) == 0) {
                if (i + 1 >= lim) {
                    break;
                }
                buf[i] = msg[0];
                buf[i + 1] = msg[1];
                i += 2;
                msg += 2;
            } else {
                buf[i] = *msg;
                i++;
                msg++;
            }
        } while (i < lim);
        buf[i] = 0;
        strcpy((char *)cd + *(s32 *)(cd + 0xCE4) * 41 + 0x4E2, buf);
        line_up();
        p = (char *)cd; p[*(s32 *)(p + 0xCE4) * 17 + 0x190] = 0;
        strcpy((char *)cd + *(s32 *)(cd + 0xCE4) * 41 + 0x4E2, msg);
        line_up();
        return;
    }
    strcpy((char *)cd + *(s32 *)(cd + 0xCE4) * 41 + 0x4E2, msg);
    line_up();
}

void chat_msg_clean(void) {
    memset(cd, 0, 0xDB8);
}

extern char capcom_id_tbl[7];
extern u8 color_tbl[8];
extern char USER_ID[8];
extern s8 _ctype_[];
s32 strcmp(const char *, const char *);
void nfSetColor(s32);
static void Set_ChatMessageColor(s32 line, u8 type);
static void Set_ChatMessageColor(s32 line, u8 type) {
    s32 cap;
    s32 c;

    cap = (u8)((strcmp((char *)(cd + line * 8), capcom_id_tbl) == 0) ? 1 : 0);
    switch (type) {
    case 0:
        c = *(u8 *)(line + cd + 0xD22);
        if (c == 0 || !((_ctype_ + 1)[(u8)c] & 4)) {
            if (cap == 0) {
                nfSetColor(4);
            } else {
                nfSetColor(0x1C);
            }
        } else {
            nfSetColor(color_tbl[((u8)c - 0x30) & 7]);
        }
        break;
    case 1:
        c = *(u8 *)(line + cd + 0xD54);
        if (c == 0 || !((_ctype_ + 1)[(u8)c] & 4)) {
            if (cap == 0) {
                if (strcmp((char *)(cd + line * 8), USER_ID) == 0) {
                    nfSetColor(0x1E);
                } else {
                    nfSetColor(0x18);
                }
            } else {
                nfSetColor(0x1C);
            }
        } else {
            nfSetColor(color_tbl[((u8)c - 0x30) & 7]);
        }
        break;
    case 2:
        c = *(u8 *)(line + cd + 0xD86);
        if (c == 0 || !((_ctype_ + 1)[(u8)c] & 4)) {
            if (cap == 0) {
                if (CHAT_LOG_VIEW == 0) {
                    nfSetColor(0);
                } else {
                    nfSetColor(3);
                }
            } else {
                nfSetColor(0x1C);
            }
        } else {
            nfSetColor(color_tbl[((u8)c - 0x30) & 7]);
        }
        break;
    }
}

extern s8 Play_Junle;
extern s8 TASK_ACT_FLAG;
extern char anon_303_003DF878[];
void nfSetScale(f32, f32);
void nfDisp(f32, f32, void *, f32);
void han2zen(void *, void *);
void chat_msg_disp(void);
void chat_msg_disp(void) {
    char buf[128];
    f32 fs;
    f32 x;
    f32 base;
    f32 lh;
    s32 idx;
    s32 i;
    s32 lines;
    s32 c;
    s32 d;
    s32 up;
    s32 j;

    nfSetScale(0.75f, 0.75f);
    lh = fs = 18.0f;
    fs -= 0.2f;
    lh += 0.2f;
    if (Play_Junle == 0) {
        base = 103.0f;
        lines = 10;
    } else {
        lines = 13;
        base = 91.0f;
    }
    if (CHAT_LOG_VIEW != 0) {
        if (TASK_ACT_FLAG == 0) {
            up = (s16)chat_lever_up_ck();
            if (up != 0) {
                j = 0;
                if (j < up) do {
                    if ((u8)(M2C_FIELD(cd, s32 *, 0xCEC) != M2C_FIELD(cd, s32 *, 0xCE8))) {
                        c = M2C_FIELD(cd, s32 *, 0xCE8) - 1;
                        if (c < 0) {
                            c += 0x32;
                        }
                        M2C_FIELD(cd, s32 *, 0xCE8) = c;
                    }
                    j++;
                } while (j < up);
            } else {
                up = (s16)chat_lever_down_ck();
                if (up != 0) {
                    j = 0;
                    if (j < up) do {
                        d = M2C_FIELD(cd, s32 *, 0xCE4) - M2C_FIELD(cd, s32 *, 0xCE8);
                        if (d < 0) {
                            d += 0x32;
                        }
                        if (lines < d) {
                            M2C_FIELD(cd, s32 *, 0xCE8)++;
                            if (M2C_FIELD(cd, s32 *, 0xCE8) == 0x32) {
                                M2C_FIELD(cd, s32 *, 0xCE8) = 0;
                            }
                        }
                        j++;
                    } while (j < up);
                }
            }
        }
        idx = M2C_FIELD(cd, s32 *, 0xCE8);
        i = 0;
    } else {
        d = M2C_FIELD(cd, s32 *, 0xCE4) - M2C_FIELD(cd, s32 *, 0xCEC);
        if (d < 0) {
            d += 0x32;
        }
        if (d < lines) {
            M2C_FIELD(cd, s32 *, 0xCE8) = M2C_FIELD(cd, s32 *, 0xCEC);
        } else {
            d = M2C_FIELD(cd, s32 *, 0xCE4) - lines;
            if (d < 0) {
                d += 0x32;
            }
            M2C_FIELD(cd, s32 *, 0xCE8) = d;
        }
        i = 0;
        idx = M2C_FIELD(cd, s32 *, 0xCE8);
    }
    while (i < lines) {
        x = 40.0f;
        if (*(s8 *)(cd + idx * 17 + 0x190) != 0 && *(s8 *)(cd + idx * 8) != 0) {
            Set_ChatMessageColor(idx, 0);
            han2zen((void *)(cd + idx * 8), buf);
            nfDisp(x, base + lh * (f32)i, buf, 1243.0f);
            x += (f32)(6.0 * fs);
            Set_ChatMessageColor(idx, 1);
            nfDisp(x, base + lh * (f32)i, (void *)(cd + idx * 17 + 0x190), 1243.0f);
            { f32 l = (f32)(u32)strlen((char *)(cd + idx * 17 + 0x190)); x += (f32)(l / 2.0 * fs); }
        }
        nfSetColor(0);
        nfDisp(x, base + lh * (f32)i, anon_303_003DF878, 1243.0f);
        x += (f32)(fs / 2.0);
        *(s8 *)(cd + idx * 41 + 0x50A) = 0;
        Set_ChatMessageColor(idx, 2);
        nfDisp(x, base + lh * (f32)i, (void *)(cd + idx * 41 + 0x4E2), 1243.0f);
        idx++;
        if (idx >= 0x32) {
            idx = 0;
        }
        i++;
    }
    nfSetScale(1.0f, 1.0f);
}
