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

    (*(u8 *)&arg0->disp_on) += 1;
    Dcon_Work_Init();
    tk_bg_set();
    if (*(u8 *)&arg0->routine_2 == 0) {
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
    if (*(u8 *)&arg0->routine_2 == 0) {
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

s32 str2money(s8 *s);
static void tk_effd_mv();
M2C_UNK Sound_Heart_SYSTEM(M2C_UNK, M2C_UNK);
static u8 Check_InputLever(s32 arg0);
static s32 Check_NecessaryInput(void);
static void Check_AttoMark();
s32 sprintf(void *, const char *, ...);
static void tk_eff_cursor5_mv(PLW *wk);static void entry_move(PLW *wk);
static void entry_move(PLW *wk);
static void entry_move(PLW *wk) {
    typedef struct {
        s16 timer;
        u8 mode;
        u8 st;
        u8 sub;
        u8 res;
        u8 b6;
        u8 flag;
        u8 cur;
        u8 b9;
        u8 bA;
        u8 bB;
        u8 bC;
        u8 bD;
    } ENTRY_W;
    extern s8 user_prof[];
    extern s32 tmp_age;
    extern s8 dialog_signal;
    extern char anon_184_003DF3C8[];
    extern char anon_185_003DF3D0[];
    ENTRY_W *ew = (ENTRY_W *)wk;
    PLW *e;
    s32 r;
    s32 i;

    switch (ew->st) {
    case 0:
        switch (ew->sub) {
        case 0:
            ew->sub++;
            ew->bC = 0;
            break;
        case 1:
            if (tk_sw_OK_ck()) {
                ew->sub++;
                ew->bC = 1;
                ew->timer = 16;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_CANCEL_ck()) {
                Sound_Heart_SYSTEM(0, 0x93);
                if (ew->flag == 0) {
                    ew->res = 1;
                    ew->mode = 2;
                    ew->st = 0;
                    ew->sub = 0;
                } else {
                    ew->cur = 0;
                    ew->flag = 0;
                }
            } else {
                ew->cur = Check_InputLever(ew->cur);
            }
            break;
        case 2:
            ew->timer--;
            if (ew->timer < 0) {
                ew->st++;
                ew->sub = 0;
                ew->bC = 2;
            }
            break;
        }
        break;
    case 1:
        switch (ew->cur) {
        case 0:
            ew->st = 3;
            kb_input_init(0, 0, user_prof, 0xB, 4);
            kb_input_sub();
            break;
        case 1:
            ew->st = 3;
            kb_input_init(0, 0, user_prof + 0x180, 0x3E, 0);
            kb_input_sub();
            break;
        case 2:
            ew->st = 3;
            r = str2money((s8 *)&tmp_age);
            memset(&tmp_age, 0, 4);
            if (r >= 10) {
                sprintf(&tmp_age, anon_184_003DF3C8, r);
            } else {
                sprintf(&tmp_age, anon_185_003DF3D0, r);
            }
            kb_input_init(0, 0, &tmp_age, 2, 4);
            kb_input_sub();
            break;
        case 3:
            ew->st = 3;
            kb_input_init(0, 0, user_prof + 0x200, 7, 4);
            kb_input_sub();
            break;
        case 4:
            ew->st = 3;
            kb_input_init(0, 0, user_prof + 0x20A, 0x6E, 0);
            kb_input_sub();
            break;
        case 5:
            if (Check_NecessaryInput() == 1) {
                ew->st++;
                ew->sub = 0;
            } else {
                ew->st = 5;
                ew->sub = 0;
            }
            break;
        case 6:
            ew->st = 3;
            kb_input_init(0, 0, user_prof + 0x1C0, 0x20, 0);
            kb_input_sub();
            break;
        case 7:
            ew->st = 3;
            kb_input_init(0, 0, user_prof + 0x100, 0x7F, 1);
            kb_input_sub();
            break;
        case 8:
            ew->st = 3;
            kb_input_init(0, 0, user_prof + 0x80, 0xB, 4);
            kb_input_sub();
            break;
        case 9:
            ew->st = 4;
            ew->sub = 0;
            break;
        case 10:
            ew->st++;
            ew->sub = 0;
            break;
        case 11:
            ew->st = 6;
            ew->sub = 0;
            break;
        }
        break;
    case 2:
        ew->st = 0;
        if (ew->flag == 0) {
            ew->cur = 6;
        } else {
            ew->cur = 0;
        }
        ew->flag++;
        ew->flag &= 1;
        break;
    case 3:
        r = kb_input_sub();
        if (r == 1) {
            switch (ew->cur) {
            case 0:
            case 1:
                break;
            case 2:
                user_prof[0x28A] = str2money((s8 *)&tmp_age);
                memset(&tmp_age, 0, 4);
                if (user_prof[0x28A] >= 10) {
                    sprintf(&tmp_age, anon_184_003DF3C8, user_prof[0x28A]);
                } else {
                    sprintf(&tmp_age, anon_185_003DF3D0, user_prof[0x28A]);
                }
                break;
            case 7:
                Check_AttoMark();
                break;
            case 4:
            case 5:
            case 6:
            case 8:
            case 9:
            case 10:
            case 11:
                break;
            case 3:
                i = (u8)strlen(user_prof + 0x200);
                goto lt;
            lb:
                user_prof[0x200 + i] = 0;
                i++;
            lt:
                if ((u32)i < 10) goto lb;
                break;
            }
            ew->st = 0;
            ew->sub = 0;
        } else if (r == -1) {
            ew->st = 0;
            ew->sub = 0;
        }
        break;
    case 4:
        switch (ew->sub) {
        case 0:
            ew->sub++;
            ew->b9 = user_prof[0x28B];
            ew->bD = 0;
            e = tk_eff_set(0, 0x16, tk_effd_mv);
            e->link = (PLW *)ew;
            e->pos3d_z_bits = 0x3F000000;
            e = tk_eff_set(0, 0x23, tk_effd_mv);
            e->link = (PLW *)ew;
            e->pos3d_x_bits = 0x43160000;
            e->pos3d_y_bits = 0xC2BD8000;
            e->pos3d_z_bits = 0x3F4CCCCD;
            e = tk_eff_set(0, 0x1B, tk_eff_cursor5_mv);
            e->link = (PLW *)ew;
            e->pos3d_z_bits = 0x3F400000;
            break;
        case 1:
            tk_lever_ck3(&ew->b9, 1, 2);
            if (tk_sw_OK_ck()) {
                ew->sub++;
                ew->bD = 1;
                ew->timer = 16;
                Sound_Heart_SYSTEM(0, 0x92);
            }
            break;
        case 2:
            ew->timer--;
            if (ew->timer < 0) {
                ew->st = 0;
                ew->sub = 0;
                ew->bD = 2;
                user_prof[0x28B] = ew->b9;
            }
            break;
        }
        break;
    case 5:
        switch (ew->sub) {
        case 0:
            ew->sub++;
            ew->timer = 0x14C;
            tk_disp_dialog(1);
            break;
        case 1:
            ew->timer--;
            if (ew->timer < 0 || (ew->timer < 240 && tk_sw_on_ck(0x20))) {
                ew->sub++;
                ew->timer = 12;
                tk_erase_dialog(1);
            }
            break;
        case 2:
            ew->timer--;
            if (ew->timer < 0) {
                ew->st = 0;
                ew->sub = 0;
            }
            break;
        }
        break;
    case 6:
        switch (ew->sub) {
        case 0:
            ew->sub++;
            ew->bB = 1;
            ew->timer = 0x20;
            tk_disp_dialog2(2, &ew->bB);
            break;
        case 1:
            ew->timer--;
            if (ew->timer < 0) {
                ew->sub++;
            }
            break;
        case 2:
            tk_lever_ck3(&ew->bB, 1, 2);
            if (tk_sw_OK_ck()) {
                dialog_signal = 1;
                ew->sub++;
                ew->timer = 16;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_CANCEL_ck()) {
                ew->st = 0;
                ew->sub = 0;
                tk_erase_dialog(2);
                Sound_Heart_SYSTEM(0, 0x93);
            }
            break;
        case 3:
            ew->timer--;
            if (ew->timer < 0) {
                ew->sub++;
                ew->timer = 12;
                tk_erase_dialog(2);
            }
            break;
        case 4:
            ew->timer--;
            if (ew->timer < 0) {
                if (ew->bB == 0) {
                    ew->res = 0;
                    ew->mode = 2;
                    ew->st = 0;
                    ew->sub = 0;
                } else {
                    ew->st = 0;
                    ew->sub = 0;
                }
            }
            break;
        }
        break;
    }
}

static void entry_exit();
static void entry_exit(PLW *wk) {
    s16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = wk->chain_id;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->chain_id = temp_v1 + 1;
        M2C_FIELD(wk, s16 *, 0) = 0x28;
        screen_fade_set(-1, 0x28, 1);
        /* fallthrough */
    case 1:
        temp_v1_2 = M2C_FIELD(wk, s16 *, 0) - 1;
        M2C_FIELD(wk, s16 *, 0) = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            (*(u8 *)&wk->disp_on) += 1;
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

void check_kinsi(s32 arg0);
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

u8 *strstr(s32, u8 *);
extern u8 kigou_zen_dat[];
extern u8 *kinsoku_tbl[];
void check_kinsi(s32 arg0) {
    u8 *s0;
    u8 *s1;
    u8 *a1;
    s32 i;
    s32 n;
    s32 k;
    s32 l;
    s32 j;
    u8 *b;

    s0 = kinsoku_tbl[0];
    i = 0;
    while (*s0 != 0) {
        while ((s1 = strstr(arg0, s0)) != 0) {
            k = 0;
            if (s1 == (u8 *)arg0) {
                k = 2;
            } else {
                for (a1 = kigou_zen_dat; *a1 != 0; a1 += 2) {
                    if (s1[-2] == a1[0] && s1[-1] == a1[1]) {
                        k = 1;
                        break;
                    }
                }
            }
            if (k == 0) break;
            n = strlen(s0);
            l = strlen((u8 *)arg0);
            if (k != 2) {
                u8 *p = s1 + n;
                k = 0;
                if (p == (u8 *)arg0 + l) {
                    k = 1;
                } else {
                    for (b = kigou_zen_dat; *b != 0; b += 2) {
                        if (b[0] == p[0] && b[1] == p[1]) {
                            k = 1;
                            break;
                        }
                    }
                }
            }
            if (k == 0) break;
            for (j = 0; j < n / 2; j++) {
                s1[0] = 0x81;
                s1[1] = 0x96;
                s1 += 2;
            }
        }
        s0 = kinsoku_tbl[++i];
    }
}

static void tk_eff0_mv(PLW *wk) {
    PLW *temp_a2;
    s8 temp_v1;

    temp_v1 = wk->routine_0;
    temp_a2 = wk->link;
    switch (temp_v1) {
    case 0:
        wk->routine_0 = temp_v1 + 1;
        break;
    default:
        break;
    }
    if (wk->pl_slot == (u8) temp_a2->step) {
        wk->disp_on = 1;
        entry_disp_dataN((PLW *) (u8) temp_a2->step);
        return;
    }
    wk->disp_on = 0;
}

extern f32 cursor_sx_tbl[];
extern f32 cursor_x_tbl[];
extern f32 cursor_y_tbl[];
static void tk_eff_cursor1_mv(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_a1 = wk->routine_0;
    temp_s0 = wk->link;
    switch (temp_a1) {
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_flags |= 0x10;
        wk->pos3d_z_bits = 0x3D4CCCCD;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        wk->pos3d_x = cursor_x_tbl[(u8) temp_s0->unk_008[0]];
        wk->pos3d_y = cursor_y_tbl[(u8) temp_s0->unk_008[0]];
        wk->scale_x = cursor_sx_tbl[(u8) temp_s0->unk_008[0]];
        if ((u8) temp_s0->unk_008[0] == 5 || (u32) ((u8) temp_s0->unk_008[0] - 0xA) < 2U) {
            wk->scale_y = 1.3f;
        } else {
            wk->scale_y = 1.0f;
        }
        if ((u8) temp_s0->unk_008[4] == 1) {
            wk->routine_0 += 1;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if ((u8) temp_s0->unk_008[4] == 2) {
            wk->routine_0 = 0;
            temp_s0->unk_008[4] = 0;
        }
        tk_kettei_sub(wk);
        break;
    }
}

static void tk_effd_mv(PLW *wk) {
    s8 temp_a1;
    u8 temp_a1_2;
    void *temp_a2;

    temp_a1 = wk->routine_0;
    temp_a2 = M2C_FIELD(wk, void **, 0x14);
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a1 + 1;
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

    temp_a1 = wk->routine_0;
    temp_s0 = wk->link;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_on = 1;
        wk->pos3d_x_bits = 0x43160000;
        wk->pos3d_z_bits = 0x3F400000;
        wk->scale_x = 0.7f;
        wk->scale_y = 0.7f;
        wk->scale_y = 1.0f;
        netInit_Cursor();
        /* fallthrough */
    case 1:
        if ((u8) temp_s0->unk_008[1] == 0) {
            wk->pos3d_y_bits = 0xC2700000;
        } else {
            wk->pos3d_y_bits = 0xC3020000;
        }
        if ((u8) temp_s0->unk_008[5] == 0) {
            tk_bright_sub(wk);
            return;
        }
        wk->routine_0 += 1;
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

extern u8 kbd[8];
extern u8 cursor_number_tbl[];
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
static void Check_AttoMark(void) {
    if (mail_check(user_prof + 0x100) != 0) {
        memset((s32) (user_prof + 0x100), 0, 0x80);
        Sound_Heart_SYSTEM(0, 0x93);
    }
}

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
