#include "common.h"
#include "plw.h"
#include "m2c.h"

static void tk_eff_mv_003126B0(void);
static void tk_eff0_mv_00312740(u8 *wk);
void tk_eff_dummy();
extern u8 COM_R_No_0;
extern s16 dcon_tk_w[];
void tk_bg_set(void);
s32 Task_bar_ck(void);
void tk_lever_ck_tou(u8 *, u8 *, s32, s32, u8 *);
void Sound_Heart_SYSTEM(s32, s32);
void kb_input_init(s32, s32, u8 *, s32, s32);
s32 kb_input_sub(void);
void check_kinsi(u8 *);
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
void screen_fade_set(s32, s32, s32);
void *tk_eff_set(s32, s32, void *);
void *tk_eff_set2(s16, s32);
s32 tk_sw_OK_ck(void);
s32 tk_sw_CANCEL_ck(void);
void net_time_disp(void);
void Dcon_Work_Init(void);
extern u8 SerifuWork[];
extern u8 edit_serifu_work[];
extern u8 mess_in_ok_tbl__52[8];
extern u8 mess_cur_x;
extern u8 mess_cur_y;
s32 nwSetMenu_BalloonMessage(u8 *p);
s32 nwSetMenu_BalloonMessage(u8 *p) {
    s32 i;
    u8 *src;
    u8 *dst;
    s16 t;
    s32 r;
    s32 *q;

    switch (p[2]) {
    case 0:
        memset(edit_serifu_work, 0, 0x6C);
        src = SerifuWork;
        dst = edit_serifu_work;
        i = 0;
        do {
            memcpy(dst, src, 0x10);
            i += 1;
            src += 0x10;
            dst += 0x12;
        } while (i < 6);
        if (COM_R_No_0 != 3) {
            p[2] += 1;
            p[3] = 0;
            *(s16 *)p = 0x14;
            screen_fade_set(-1, 0x14, 0);
        } else {
            p[2] += 1;
            p[3] = 1;
        }
        tk_bg_set();
        p[0xC] = 0;
        p[4] = 0;
        p[5] = 0;
        mess_cur_y = 0;
        mess_cur_x = 0;
        tk_eff_set2(0, (s32)tk_eff_mv_003126B0);
        q = tk_eff_set2(1, (s32)tk_eff_dummy);
        q[0x38 / 4] = 0x3DCCCCCD;
        *(u8 **)((u8 *)tk_eff_set(1, 0x1A, tk_eff0_mv_00312740) + 0x14) = p;
        net_time_disp();
        /* fallthrough */
    case 1:
        switch (p[3]) {
        case 0:
            t = *(s16 *)p - 1;
            *(s16 *)p = t;
            if (t != 0) {
                break;
            }
            p[3] += 1;
            p[5] = 0;
            p[4] = 0;
            /* fallthrough */
        case 1:
            if (Task_bar_ck() != 0) {
                break;
            }
            tk_lever_ck_tou(&mess_cur_x, &mess_cur_y, 2, 4, mess_in_ok_tbl__52);
            if (tk_sw_OK_ck() != 0) {
                p[3] += 1;
                p[4] = 0;
                p[0xC] = 1;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_CANCEL_ck() != 0) {
                Sound_Heart_SYSTEM(0, 0x93);
                p[2] = 3;
                p[3] = 0;
            }
            break;
        case 2:
            switch (p[4]) {
            case 0:
                p[4] = 1;
                *(s16 *)p = 0x10;
                break;
            case 1:
                *(s16 *)p -= 1;
                if (*(s16 *)p < 0) {
                    p[0xC] = 0;
                    if (mess_cur_y == 3) {
                        p[2] += 1;
                        p[3] = 0;
                        p[4] = 0;
                    } else {
                        p[3] = 3;
                        p[4] = 0;
                    }
                }
                break;
            }
            break;
        case 3:
            switch (p[4]) {
            case 0:
                p[4] = 1;
                kb_input_init(0, 0, edit_serifu_work + (mess_cur_x + mess_cur_y * 2) * 0x12, 0x10, 3);
                kb_input_sub();
                break;
            case 1:
                r = kb_input_sub();
                if (r == 1) {
                    check_kinsi(edit_serifu_work + (mess_cur_x + mess_cur_y * 2) * 0x12);
                    p[3] = 1;
                    p[4] = 0;
                } else if (r == -1) {
                    p[3] = 1;
                    p[4] = 0;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        switch (p[3]) {
        case 0:
            p[3] += 1;
            *(s16 *)p = 0x10;
            src = edit_serifu_work;
            dst = SerifuWork;
            i = 0;
            do {
                memcpy(dst, src, 0x10);
                i += 1;
                src += 0x12;
                dst += 0x10;
            } while (i < 6);
            break;
        case 1:
            *(s16 *)p -= 1;
            if (*(s16 *)p < 0) {
                p[0xC] = 0;
                if (COM_R_No_0 != 3) {
                    p[3] += 1;
                    dcon_tk_w[4] = 0x14;
                    screen_fade_set(-1, 0x14, 1);
                } else {
                    p[3] = 3;
                }
            }
            break;
        case 2:
            t = dcon_tk_w[4] - 1;
            dcon_tk_w[4] = t;
            if (t <= 0) {
                p[3] += 1;
            }
            break;
        default:
            return 1;
        }
        break;
    case 3:
        switch (p[3]) {
        case 0:
            if (COM_R_No_0 != 3) {
                p[3] = 1;
                *(s16 *)p = 0x14;
                screen_fade_set(-1, 0x14, 1);
            } else {
                p[3] = 2;
            }
            break;
        case 1:
            t = *(s16 *)p - 1;
            *(s16 *)p = t;
            if (t == 0) {
                p[3] = 2;
                Dcon_Work_Init();
            }
            break;
        case 2:
            return -2;
        }
        break;
    }
    return -1;
}

void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, void *);
extern u8 edit_serifu_work[];
extern f32 net_mess_pos_tbl[];
static void tk_eff_mv_003126B0(void) {
    s32 i;
    u8 *work;
    f32 *pos;

    nfSetColor(1);
    nfSetScale(1.0f, 1.0f);
    i = 0;
    work = edit_serifu_work;
    pos = net_mess_pos_tbl;
    do {
        nfDisp(pos[0], pos[1], 1245.0f, work);
        i += 1;
        work += 0x12;
        pos += 2;
    } while (i < 6);
}

M2C_UNK tk_bright_sub(void *);
s32 tk_kettei_sub(void *);
extern u8 mess_cur_x;
extern u8 mess_cur_y;
extern f32 mess_in_pos_tbl[16];
static void tk_eff0_mv_00312740(u8 *wk) {
    u8 *sub;
    s8 r;

    r = *(s8 *)(wk + 4);
    sub = *(u8 **)(wk + 0x14);
    switch (r) {
    case 0:
        *(s8 *)(wk + 4) = r + 1;
        *(s8 *)(wk + 2) = 1;
        /* fallthrough */
    case 1:
        *(f32 *)(wk + 0x30) = mess_in_pos_tbl[mess_cur_y * 4 + mess_cur_x * 2];
        *(f32 *)(wk + 0x34) = mess_in_pos_tbl[mess_cur_y * 4 + mess_cur_x * 2 + 1];
        *(f32 *)(wk + 0x38) = 0.05f;
        if (sub[0xC] != 0) {
            *(s8 *)(wk + 4) += 1;
            break;
        }
        tk_bright_sub(wk);
        break;
    case 2:
        if (sub[0xC] == 0) {
            *(s8 *)(wk + 4) = 0;
            break;
        }
        tk_kettei_sub(wk);
        break;
    }
}
