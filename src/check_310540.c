#include "common.h"
#include "plw.h"
#include "m2c.h"
static void entry_disp_dataN(PLW *arg0);

static void tk_eff0_mv(PLW *wk);
static void tk_eff_cursor1_mv(PLW *wk);
void *tk_eff_set(s32, s16, void *);
static void entry_init();
static void entry_init(arg0)
PLW *arg0;
{
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *var_v0;
    void *var_v0_2;

    (*(u8 *)&arg0->unk_002) += 1;
    Dcon_Work_Init();
    tk_bg_set();
    if (*(u8 *)&arg0->unk_006 == 0) {
        temp_v0 = (void *) (tk_eff_set(0, 0xE, tk_eff0_mv));
        M2C_FIELD(temp_v0, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = 0;
        var_v0 = (void *) (tk_eff_set(0, 0x1F, tk_eff0_mv));
        M2C_FIELD(var_v0, void **, 0x14) = arg0;
        M2C_FIELD(var_v0, s8 *, 0x8C) = 0;
        M2C_FIELD(var_v0, s32 *, 0x30) = 0x42898A3D;
        M2C_FIELD(var_v0, s32 *, 0x34) = 0xBF000000;
        M2C_FIELD(var_v0, s32 *, 0x38) = 0x3DCCCCCD;
    } else {
        temp_v0_2 = (void *) (tk_eff_set(0, 0x11, tk_eff0_mv));
        M2C_FIELD(temp_v0_2, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0_2, s8 *, 0x8C) = 0;
        var_v0 = (void *) (tk_eff_set(0, 0x21, tk_eff0_mv));
        M2C_FIELD(var_v0, void **, 0x14) = arg0;
        M2C_FIELD(var_v0, s8 *, 0x8C) = 0;
        M2C_FIELD(var_v0, s32 *, 0x30) = 0x42898A3D;
        M2C_FIELD(var_v0, s32 *, 0x34) = 0xBF000000;
        M2C_FIELD(var_v0, s32 *, 0x38) = 0x3DCCCCCD;
    }
    if (*(u8 *)&arg0->unk_006 == 0) {
        temp_v0_3 = (void *) (tk_eff_set(0, 0xF, tk_eff0_mv));
        M2C_FIELD(temp_v0_3, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0_3, s8 *, 0x8C) = 1;
        var_v0_2 = (void *) (tk_eff_set(0, 0x20, tk_eff0_mv));
        M2C_FIELD(var_v0_2, void **, 0x14) = arg0;
        M2C_FIELD(var_v0_2, s8 *, 0x8C) = 1;
        M2C_FIELD(var_v0_2, s32 *, 0x30) = 0xC2AE0000;
        M2C_FIELD(var_v0_2, s32 *, 0x34) = 0x3FA00000;
        M2C_FIELD(var_v0_2, s32 *, 0x38) = 0x3DCCCCCD;
    } else {
        temp_v0_4 = (void *) (tk_eff_set(0, 0x12, tk_eff0_mv));
        M2C_FIELD(temp_v0_4, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0_4, s8 *, 0x8C) = 1;
        var_v0_2 = (void *) (tk_eff_set(0, 0x22, tk_eff0_mv));
        M2C_FIELD(var_v0_2, void **, 0x14) = arg0;
        M2C_FIELD(var_v0_2, s8 *, 0x8C) = 1;
        M2C_FIELD(var_v0_2, s32 *, 0x30) = 0xC2DB0000;
        M2C_FIELD(var_v0_2, s32 *, 0x34) = 0x3FA00000;
        M2C_FIELD(var_v0_2, s32 *, 0x38) = 0x3DCCCCCD;
    }
    M2C_FIELD(tk_eff_set(0, 0x1B, tk_eff_cursor1_mv), void **, 0x14) = arg0;
    screen_fade_set(-1, 0x3C, 0);
}

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_move);

static void entry_exit();
static void entry_exit(PLW *wk) {
    s16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = wk->unk_003;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->unk_003 = temp_v1 + 1;
        M2C_FIELD(wk, s16 *, 0) = 0x28;
        screen_fade_set(-1, 0x28, 1);
        /* fallthrough */
    case 1:
        temp_v1_2 = M2C_FIELD(wk, s16 *, 0) - 1;
        M2C_FIELD(wk, s16 *, 0) = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            (*(u8 *)&wk->unk_002) += 1;
        }
        break;
    }
}

s32 netEnter_UserInfomarion(PLW *arg0);
s32 netEnter_UserInfomarion(PLW *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 2);
    switch (temp_v1) {
    case 0:
        entry_init(arg0);
block_9:
        break;
    case 1:
        entry_move(arg0);
        goto block_9;
    case 2:
        entry_exit(arg0);
        goto block_9;
    case 3:
        return M2C_FIELD(arg0, u8 *, 5);
    }
    return -1;
}

static s32 CpPow(s32 arg0, s32 arg1);
static s32 CpPow(s32 arg0, s32 arg1) {
    s32 i;
    s32 r;

    if (arg1 == 0) {
        return 1;
    }
    if (arg1 < 0) {
        return 0;
    }
    r = arg0;
    for (i = 0; i < arg1 - 1; i++) {
        r *= arg0;
    }
    return r;
}

s32 str2money(s8 *s);
s32 str2money(s8 *s) {
    s32 len;
    s32 i;
    s32 n;
    s32 c;
    s32 val;
    s8 *p;

    len = strlen(s);
    p = s + len - 1;
    i = 0;
    val = 0;
    n = 0;
    for (; i < len; i++) {
        c = *p--;
        if (c & 0x80) {
            goto err;
        }
        if (c == ',') {
            continue;
        }
        if (c == ' ') {
            c = '0';
        } else if (c < '0' || c > '9') {
            goto err;
        }
        if (n == 0) {
            val += c - '0';
        } else {
            val += (c - '0') * CpPow(10, n);
        }
        n++;
    }
    return val;
err:
    return -1;
}

s32 check_code(u8);
static void disp_buff_copy(u8 *dst, s8 *src, s32 len);
static void disp_buff_copy(u8 *dst, s8 *src, s32 len) {
    s32 i = 0;

    do {
        if (check_code((u8)*src) == 0) {
            if (i + 1 >= len) {
                break;
            }
            dst[i] = src[0];
            dst[i + 1] = src[1];
            i += 2;
            src += 2;
        } else {
            dst[i] = src[0];
            i += 1;
            src += 1;
        }
    } while (i < len);

    dst[i] = 0;
}

M2C_UNK check_kinsi(s32);
void check_kinsoku(u16 *arg0, s32 arg1);
void check_kinsoku(u16 *arg0, s32 arg1) {
    if (*arg0 == 0x4081) {
        memset((s32) arg0, 0, arg1);
        return;
    }
    check_kinsi((s32) arg0);
}

s32 check_chat_kinsoku(u8 *arg0);
s32 check_chat_kinsoku(u8 *arg0) {
    s32 temp_v0;
    s32 var_a0;
    s32 var_a1;
    u16 *var_a2;

    temp_v0 = strlen(arg0);
    var_a1 = 0;
    var_a0 = 0;
    var_a2 = (u16 *)arg0;
    for (; var_a0 < temp_v0 / 2; var_a0++) {
        if (*var_a2 != 0x4081) {
            var_a1 |= 1;
        }
        var_a2++;
    }
    if (var_a1 == 0) {
        return 0;
    }
    check_kinsi((s32)arg0);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/check_310540", check_kinsi);

static void tk_eff0_mv(PLW *wk) {
    PLW *temp_a2;
    s8 temp_v1;

    temp_v1 = wk->unk_004;
    temp_a2 = wk->link;
    switch (temp_v1) {
    case 0:
        wk->unk_004 = temp_v1 + 1;
        break;
    default:
        break;
    }
    if (wk->unk_08C == (u8) temp_a2->step) {
        wk->unk_002 = 1;
        entry_disp_dataN((PLW *) (u8) temp_a2->step);
        return;
    }
    wk->unk_002 = 0;
}

extern f32 cursor_sx_tbl[];
extern f32 cursor_x_tbl[];
extern f32 cursor_y_tbl[];
static void tk_eff_cursor1_mv(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_a1 = wk->unk_004;
    temp_s0 = wk->link;
    switch (temp_a1) {
    case 0:
        wk->unk_004 = temp_a1 + 1;
        wk->disp_flags |= 0x10;
        wk->unk_038_bits = 0x3D4CCCCD;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        wk->unk_030 = cursor_x_tbl[(u8) temp_s0->unk_008[0]];
        wk->unk_034 = cursor_y_tbl[(u8) temp_s0->unk_008[0]];
        wk->unk_048 = cursor_sx_tbl[(u8) temp_s0->unk_008[0]];
        if ((u8) temp_s0->unk_008[0] == 5 || (u32) ((u8) temp_s0->unk_008[0] - 0xA) < 2U) {
            wk->unk_04C = 1.3f;
        } else {
            wk->unk_04C = 1.0f;
        }
        if ((u8) temp_s0->unk_008[4] == 1) {
            wk->unk_004 += 1;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if ((u8) temp_s0->unk_008[4] == 2) {
            wk->unk_004 = 0;
            temp_s0->unk_008[4] = 0;
        }
        tk_kettei_sub(wk);
        break;
    }
}

static void tk_effd_mv();
static void tk_effd_mv(PLW *wk) {
    s8 temp_a1;
    u8 temp_a1_2;
    void *temp_a2;

    temp_a1 = wk->unk_004;
    temp_a2 = M2C_FIELD(wk, void **, 0x14);
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a1 + 1;
        /* fallthrough */
    case 1:
        temp_a1_2 = M2C_FIELD(temp_a2, u8 *, 0xD);
        if (temp_a1_2 == 2) {
            tk_eff_release(wk);
        }
        break;
    }
}

static void tk_eff_cursor5_mv(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_a1 = wk->unk_004;
    temp_s0 = wk->link;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a1 + 1;
        wk->unk_002 = 1;
        wk->unk_030_bits = 0x43160000;
        wk->unk_038_bits = 0x3F400000;
        wk->unk_048 = 0.7f;
        wk->unk_04C = 0.7f;
        wk->unk_04C = 1.0f;
        netInit_Cursor();
        /* fallthrough */
    case 1:
        if ((u8) temp_s0->unk_008[1] == 0) {
            wk->unk_034_bits = 0xC2700000;
        } else {
            wk->unk_034_bits = 0xC3020000;
        }
        if ((u8) temp_s0->unk_008[5] == 0) {
            tk_bright_sub(wk);
            return;
        }
        wk->unk_004 += 1;
        netInit_Cursor(wk);
        return;
    case 2:
        tk_kettei_sub(wk);
        if ((u8) temp_s0->unk_008[5] == 2) {
            tk_eff_release(wk);
        }
    }
}


extern u8 user_prof[];
extern s32 tmp_age;
extern f32 string_x_tbl[12];
extern f32 string_y_tbl[12];
extern u8 dummy_d_mail_yes[];
extern u8 dummy_d_mail_no[];
void nfSetColor(s32);
void nfDisp(u8 *, f32, f32, f32);
static void entry_disp_dataN(PLW *arg0) {
    u8 buf[256];

    nfSetColor(1);
    if (arg0 == 0) {
        nfDisp(user_prof, string_x_tbl[0], string_y_tbl[0], 1245.0f);
        if ((u32)strlen(user_prof + 0x180) >= 0x18) {
            disp_buff_copy((u8 *)buf, (s8 *)(user_prof + 0x180), 0x18);
            nfDisp(buf, string_x_tbl[1], string_y_tbl[1], 1245.0f);
        } else {
            nfDisp(user_prof + 0x180, string_x_tbl[1], string_y_tbl[1], 1245.0f);
        }
        if ((u32)strlen((u8 *)&tmp_age) > 1) {
            nfDisp((u8 *)&tmp_age, string_x_tbl[2], string_y_tbl[2], 1245.0f);
        } else {
            nfDisp((u8 *)&tmp_age, 12.0f + string_x_tbl[2], string_y_tbl[2], 1245.0f);
        }
        strncpy(buf, user_prof + 0x200, 3);
        buf[3] = 0;
        nfDisp(buf, string_x_tbl[3], string_y_tbl[3], 1245.0f);
        strncpy(buf, user_prof + 0x203, 4);
        buf[4] = 0;
        nfDisp(buf, 200.0f, string_y_tbl[3], 1245.0f);
        if ((u32)strlen(user_prof + 0x20A) >= 0x2C) {
            disp_buff_copy((u8 *)buf, (s8 *)(user_prof + 0x20A), 0x2C);
            nfDisp(buf, string_x_tbl[4], string_y_tbl[4], 1245.0f);
        } else {
            nfDisp(user_prof + 0x20A, string_x_tbl[4], string_y_tbl[4], 1245.0f);
        }
    } else {
        if ((u32)strlen(user_prof + 0x1C0) >= 0x10) {
            disp_buff_copy((u8 *)buf, (s8 *)(user_prof + 0x1C0), 0x10);
            nfDisp(buf, string_x_tbl[6], string_y_tbl[6], 1245.0f);
        } else {
            nfDisp(user_prof + 0x1C0, string_x_tbl[6], string_y_tbl[6], 1245.0f);
        }
        if ((u32)strlen(user_prof + 0x100) >= 0x1A) {
            disp_buff_copy((u8 *)buf, (s8 *)(user_prof + 0x100), 0x1A);
            nfDisp(buf, string_x_tbl[7], string_y_tbl[7], 1245.0f);
        } else {
            nfDisp(user_prof + 0x100, string_x_tbl[7], string_y_tbl[7], 1245.0f);
        }
        nfDisp(user_prof + 0x80, string_x_tbl[8], string_y_tbl[8], 1245.0f);
        if ((s8)user_prof[0x28B] == 0) {
            nfDisp(dummy_d_mail_yes, string_x_tbl[9], string_y_tbl[9], 1245.0f);
        } else {
            nfDisp(dummy_d_mail_no, string_x_tbl[9], string_y_tbl[9], 1245.0f);
        }
    }
}

M2C_UNK Sound_Heart_SYSTEM(M2C_UNK, M2C_UNK);
extern u8 kbd[8];
extern u8 cursor_number_tbl[];
static u8 Check_InputLever(s32 arg0);
static u8 Check_InputLever(s32 arg0) {
    u8 var_s0;

    var_s0 = 0;
    if (tk_sw_on_ck(1) != 0 || kbd[2] == 0x52) {
        var_s0 = 1;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (tk_sw_on_ck(2) != 0 || kbd[2] == 0x51) {
        var_s0 = 2;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (tk_sw_on_ck(4) != 0 || kbd[2] == 0x50) {
        var_s0 = 3;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (tk_sw_on_ck(8) != 0 || kbd[2] == 0x4F) {
        var_s0 = 4;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (kbd[2] == 0x2B && (kbd[3] & 0x22)) {
        var_s0 = 6;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (kbd[2] == 0x2B) {
        var_s0 = 5;
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return *(((arg0 & 0xFF) * 7) + (cursor_number_tbl + (var_s0 & 0xFF)));
}

extern u8 user_prof[];
static s32 Check_NecessaryInput(void);
static s32 Check_NecessaryInput(void) {
    if ((s8)user_prof[0] != 0) {
        if (((s8)user_prof[0x180] != 0) &&
            ((s8)user_prof[0x200] != 0) &&
            ((s8)user_prof[0x20A] != 0) &&
            ((s8)user_prof[0x28A] != 0)) {
            return 1;
        }
    }
    return 0;
}

char *strcpy(char *, const char *);
char *strchr(const char *, int);
extern s8 mail_check_tbl[0x60];
static s32 mail_check(u8 *arg0);
static s32 mail_check(u8 *arg0) {
    s8 buf[128];
    s8 len;
    s8 i;
    s32 c;
    s8 *s;
    char *p;

    strcpy((char *)buf, (char *)arg0);
    s = buf;
    len = strlen(s);
    for (i = 0; i < len; i++) {
        c = s[i];
        if (c < 0x20) {
            return 1;
        }
        if (c > 0x7F) {
            return 1;
        }
        if (mail_check_tbl[c - 0x20] < 0) {
            return 1;
        }
    }
    p = strchr((char *)buf, '@');
    if (p == 0 || p == (char *)buf) {
        return 1;
    }
    return !strchr(p, '.');
}

extern u8 user_prof[];
static s32 mail_check(u8 *arg0);
static void Check_AttoMark();
static void Check_AttoMark(void) {
    if (mail_check(user_prof + 0x100) != 0) {
        memset((s32) (user_prof + 0x100), 0, 0x80);
        Sound_Heart_SYSTEM(0, 0x93);
    }
}

s32 sprintf(void *, const char *, ...);
extern u8 anon_185_003DF3D0[];
extern M2C_UNK tmp_age;
s32 nwInit_UserProfile(void);
s32 nwInit_UserProfile(void) {
    memset((s32) user_prof, 0, 0x80);
    memset((s32) (user_prof + 0x80), 0, 0x80);
    memset((s32) (user_prof + 0x100), 0, 0x80);
    memset((s32) (user_prof + 0x180), 0, 0x40);
    memset((s32) (user_prof + 0x1C0), 0, 0x40);
    memset((s32) (user_prof + 0x200), 0, 0xA);
    memset((s32) (user_prof + 0x20A), 0, 0x80);
    memset((s32) &tmp_age, 0, 4);
    user_prof[0x28A] = 0;
    user_prof[0x28B] = 0;
    return sprintf(&tmp_age, (const char *)anon_185_003DF3D0, (s8)user_prof[0x28A]);
}
