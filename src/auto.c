#include "common.h"
#include "plw.h"
#include "m2c.h"
void auto_load0f();
void auto_load0e();

extern void (*auto_load_jmp__121[])();
void auto_load(void);
void auto_load(void) {
    auto_load_jmp__121[Sys->unk_000[2]]();
}

static void next_auto_load(s8 arg0);
static void next_auto_load(s8 arg0) {
    Sys->unk_000[2] = arg0;
    Sys->unk_000[3] = 0;
}

M2C_UNK cpBeta(f32 *);
static void auto_load_window(void);
static void auto_load_window(void) {
    union {
        f32 f[12];
        s32 i[12];
    } u;

    u.f[0] = 64.0f;
    u.f[1] = 64.0f;
    u.f[6] = 576.0f;
    u.f[7] = 416.0f;
    u.f[8] = 11.92f;
    u.f[2] = 11.92f;
    u.i[11] = 0xFF000000;
    u.i[5] = 0xFF000000;
    cpBeta(u.f);
    u.f[0] = 62.0f;
    u.f[1] = 62.0f;
    u.f[6] = 578.0f;
    u.f[7] = 418.0f;
    u.f[8] = 11.93f;
    u.f[2] = 11.93f;
    u.i[11] = -1;
    u.i[5] = -1;
    cpBeta(u.f);
}

extern void nfSetColor(s32);
extern void nfDisp(char *, f32, f32, f32);
extern u32 strlen(const char *);
extern s32 sprintf(char *, const char *, ...);
extern s32 GTrPrint(s32, s16, s32, const char *, ...);
extern char anon_201_003E2F20[];
extern char anon_202_003E2F28[];
extern char anon_203_003E2F30[];
extern char anon_204_003E2F38[];
extern char anon_205_003E2F40[];
extern char anon_206_003E2F48[];
extern char anon_207_003E2F50[];
extern s8 auto_msg_cnt[];
extern char **auto_msg_tbl[];
static void auto_load_disp(s32 arg0);
static void auto_load_disp(s32 arg0) {
    char buf[0x20];
    s32 i;
    s32 cnt;
    s32 y;
    char *s;
    char **p;
    s32 w;
    s32 col;
    s32 row;
    s32 col2;
    s32 row2;
    s32 base;
    char **tbl;

    nfSetColor(0);
    tbl = auto_msg_tbl[arg0];
    cnt = auto_msg_cnt[arg0];
    base = (0x1E0 - cnt * 0x19) / 2;
    y = base;

    for (i = 0; i < cnt; i++) {
        s = tbl[i];
        nfDisp(s, (f32)(s32)((0x280 - strlen(s) * 10) >> 1), (f32)y, 11.91f);
        y += 0x19;
    }
    nfSetColor(4);
    switch (arg0) {
    case 5: row = 5; col = 0xF; goto p1;
    case 6: row = 4; col = 0xA; goto p1;
    case 7: row = 4; col = 0xA; goto p1;
    case 8: row = 2; col = 0xA; goto p1;
    case 0xA: row = 0; col = 0x13; goto p1;
    case 0x11: row = 2; col = 0xA; goto p1;
    case 0x13: row = 0; col = 0x13; goto p1;
    case 0x1D: row = 4; col = 0xA;
    p1:
        w = (0x280 - strlen(tbl[row]) * 10) >> 1;
        sprintf(buf, anon_201_003E2F20, 0x6E);
        nfDisp(buf, (f32)(w + col * 10), (f32)(base + row * 0x19), 11.91f);
    }
    switch (arg0) {
    case 1: row2 = 2; col2 = 0x14; goto p2;
    case 3: row2 = 3; col2 = 0x14; goto p2;
    case 6: row2 = 2; col2 = 0x14; goto p2;
    case 7: row2 = 2; col2 = 0xA; goto p2;
    case 0xA: row2 = 5; col2 = 0x14; goto p2;
    case 0xB: row2 = 3; col2 = 0x14; goto p2;
    case 0xC: row2 = 2; col2 = 0x14; goto p2;
    case 0x10: row2 = 2; col2 = 0x14;
    p2:
        w = (0x280 - strlen(tbl[row2]) * 10) >> 1;
        sprintf(buf, anon_202_003E2F28, Sys->unk_03B[0xF] == 0 ? 0x31 : 0x32);
        nfDisp(buf, (f32)(w + col2 * 10), (f32)(base + row2 * 0x19), 11.91f);
        break;
    case 0x1D:
        w = (0x280 - strlen(tbl[2]) * 10) >> 1;
        nfDisp(anon_203_003E2F30, (f32)(w + 0xAA), (f32)(base + 0x32), 11.91f);
        nfDisp(anon_204_003E2F38, (f32)(w + 0x10E), (f32)(base + 0x32), 11.91f);
        break;
    }
    switch (arg0) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 0xA:
    case 0xF:
    case 0x11:
    case 0x13:
    case 0x1D: {
        s32 a2;
        s32 b;
        if (M2C_FIELD(Sys, s16 *, 0xE) == 0) {
            a2 = 0x11;
            b = 0x14;
        } else {
            a2 = 0x14;
            b = 0x11;
        }
        GTrPrint(0x108, y - 0x1D, a2, anon_205_003E2F40);
        GTrPrint(0x15C, y - 0x1D, b, anon_206_003E2F48);
        GTrPrint(0x140, y - 0x1D, 0x10, anon_207_003E2F50);
    }
    }
    auto_load_window();
}

static void next_auto_load(s8 arg0);
s32 Vms_check_unit();
static void auto_load_disp(s32 arg0);
extern s32 vms_routine;
extern s16 Psw[];
static s32 yes_no_check(s32 arg0);
static s32 yes_no_check(s32 arg0) {
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s0;
    s16 *tm;

    var_s0 = 0;
    switch (Sys->unk_000[3]) {
    case 0:
    default:
        Sys->unk_000[3] += 1;
        M2C_FIELD(Sys, s16 *, 0xE) = 1;
        M2C_FIELD(Sys, s16 *, 0x12) = 0x3C;
        vms_routine = 0;
        break;
    case 1:
        break;
    }
    temp_s2 = (u16)(Psw[2] | Psw[12]);
    if (joy_ok_ck() != 0) {
        var_s0 = M2C_FIELD(Sys, s16 *, 0xE) + 1;
    } else if (joy_cancel_ck() != 0) {
        var_s0 = 2;
    } else {
        if ((u16)temp_s2 & 0xC) {
            M2C_FIELD(Sys, s16 *, 0xE) = (s16) (M2C_FIELD(Sys, s16 *, 0xE) ^ 1);
        }
        tm = (s16 *)((u8 *)Sys + 0x12);
        if (M2C_FIELD(Sys, s16 *, 0x12) != 0) {
            *tm = (s16) (*tm - 1);
        } else {
            temp_v0 = Vms_check_unit();
            if (temp_v0 >= 0) {
                if ((arg0 != 5) && !(temp_v0 & 3)) {
                    M2C_FIELD(Sys, s32 *, 0x50) = 0;
                    next_auto_load(8);
                } else if ((temp_v0 & 3) != M2C_FIELD(Sys, s32 *, 0x50)) {
                    next_auto_load(1);
                } else {
                    vms_routine = 0;
                    M2C_FIELD(Sys, s16 *, 0x12) = 0;
                }
            }
        }
    }
    auto_load_disp(arg0);
    return var_s0;
}

extern s32 msg_no_003F2860;
void auto_load00();
void auto_load00(void) {
    Sys->unk_03B[0x11] = 0;
    Sys->unk_03B[0x10] = 0;
    Sys->unk_03B[7] = 1;
    msg_no_003F2860 = 0;
    nfInit(0);
    next_auto_load(0x14);
    M2C_FIELD(Sys, s16 *, 0xC) = 0x3C;
}

extern s32 vms_routine;
void auto_load01();
void auto_load01(void) {
    s32 temp_v0;
    s32 temp_v1;

    if (Sys->unk_000[3] != 1) {
        Sys->unk_000[3] += 1;
        vms_routine = 0;
    }
    temp_v0 = Vms_check_unit();
    if (temp_v0 >= 0) {
        temp_v1 = temp_v0 & 3;
        M2C_FIELD(Sys, s32 *, 0x50) = temp_v1;
        if (temp_v1 != 0) {
            next_auto_load(2);
        } else {
            next_auto_load(8);
        }
    }
    auto_load_disp(0);
}

void auto_load02(void);
void auto_load02(void) {
    s32 uninit_v0;
    if (Sys->unk_000[3] != 1) {
        Sys->unk_000[3] += 1;
        vms_routine = 0;
    }
    uninit_v0 = bupCheckDatafile();
    if (uninit_v0 >= 0) {
        switch (uninit_v0 & 3) {
        default:
            if (uninit_v0 & 2) {
                Sys->unk_03B[0xF] = 1;
            }
            if (uninit_v0 & 1) {
                Sys->unk_03B[0xF] = 0;
            }
            next_auto_load(4);
            break;
        case 0:
            next_auto_load(3);
            break;
        }
    }
    auto_load_disp(0);
}

void auto_load03(void);
void auto_load03(void) {
    s32 temp_v0;
    s32 temp_a1;

    if (Sys->unk_000[3] != 1) {
        Sys->unk_000[3] += 1;
        vms_routine = 0;
    }
    temp_v0 = bupCheckFreeData();
    if (temp_v0 >= 0) {
        M2C_FIELD(Sys, s32 *, 0x50) = (s32) (((s32) temp_v0 >> 4) & 3);
        if (M2C_FIELD(Sys, s32 *, 0x50) == 0) {
            next_auto_load(8);
        } else {
            switch (temp_v0 & 3) {
            default:
                if (temp_v0 & 2) {
                    Sys->unk_03B[0xF] = 1;
                }
                if (temp_v0 & 1) {
                    Sys->unk_03B[0xF] = 0;
                }
                next_auto_load(7);
                break;
            case 0:
                temp_a1 = M2C_FIELD(Sys, s32 *, 0x50);
                if (temp_a1 != 3) {
                    if (temp_a1 & 1) {
                        Sys->unk_03B[0xF] = 0;
                    }
                    if (temp_a1 & 2) {
                        Sys->unk_03B[0xF] = 1;
                    }
                    next_auto_load(9);
                } else {
                    next_auto_load(0xD);
                }
                break;
            }
        }
    }
    auto_load_disp(0);
}

void auto_load04(void);
void auto_load04(void) {
    s32 temp_v0;

    if (Sys->unk_000[3] != 1) {
        Sys->unk_000[3] += 1;
        vms_routine = 0;
    }

    temp_v0 = bupLoadData(Sys->unk_03B[0xF]);
    switch (temp_v0) {
    case -1:
        if (temp_v0) break;
        break;
    case 0:
        M2C_FIELD(Sys, s16 *, 8) = 0xB4;
        msg_no_003F2860 = 3;
        next_auto_load(5);
        break;
    default:
        next_auto_load(6);
        break;
    }

    auto_load_disp(1);
}

extern s16 Psw[];
void auto_load05(void);
void auto_load05(void) {
    s16 temp_v0;
    s32 temp_a0;

    temp_a0 = (Psw[0x2] | Psw[0xc]) & 0xFFFF;
    temp_v0 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v0;
    if (((s16) temp_v0 == 0) || ((u16) temp_a0 & 0xCFF0)) {
        Sys->unk_03B[0x11] = 1;
        CS_ConfigSet(temp_a0);
        next_auto_load(0x10);
    }
    auto_load_disp(msg_no_003F2860);
}

static s32 yes_no_check(s32 arg0);
void auto_load06();
void auto_load06(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(8);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

static s32 yes_no_check(s32 arg0);
void auto_load07();
void auto_load07(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0xA);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0xA);
        break;
    case 2:
        next_auto_load(0x10);
        break;
    }
}

void auto_load08();
void auto_load08(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(5);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load09();
void auto_load09(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(6);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load0a(void);
void auto_load0a(void) {
    s32 r;
    if (Sys->unk_000[3] != 1) {
        Sys->unk_000[3] += 1;
        vms_routine = 0;
    }
    r = bupSaveData(Sys->unk_03B[0xF]);
    switch (r) {
    case -1:
        if (r) break;
        break;
    case 0:
        M2C_FIELD(Sys, s16 *, 8) = 0xB4;
        msg_no_003F2860 = 0xB;
        next_auto_load(0xB);
        break;
    case -0xFD:
        next_auto_load(0x11);
        break;
    default:
        next_auto_load(0xC);
        break;
    }
    auto_load_disp(0xC);
}

void auto_load0b(void);
void auto_load0b(void) {
    u16 temp_a0 = (u16)(Psw[2] | Psw[12]);
    s16 temp_v0;

    temp_v0 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v0;
    if ((temp_v0 == 0) || ((u16)temp_a0 & 0xCFF0)) {
        Sys->unk_03B[0x11] = 1;
        next_auto_load(0x10);
    }
    auto_load_disp(msg_no_003F2860);
}

void auto_load0c();
void auto_load0c(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0xF);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load0d();
void auto_load0d(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0x1D);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load0e(void) {

}

void auto_load0f(void) {

}

extern CS_OPTION_WORK CS_Option_Work;
void auto_load10();
void auto_load10(void) {
    Sys->unk_000[1] = 0xB;
    Sys->unk_000[2] = 0;
    Sys->unk_03B[7] = 0;
    if (CS_Option_Work.unk_00[0x6] == 0) {
        Sys->unk_03B[0xF] = 3;
    }
}

void auto_load11();
void auto_load11(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(7);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x12);
        break;
    case 2:
        next_auto_load(0x10);
        break;
    }
}

s32 Vms_format(s8, M2C_UNK);
void auto_load12(void);
void auto_load12(void) {
    s32 temp_v0;

    if (Sys->unk_000[3] != 1) {
        Sys->unk_000[3] += 1;
        vms_routine = 0;
    }
    temp_v0 = Vms_format(Sys->unk_03B[0xF], 0);
    switch (temp_v0) {                              /* irregular */
    case -1:
        if (temp_v0) break;
        break;
    case 0:
        next_auto_load(0xA);
        break;
    default:
        next_auto_load(0x13);
        break;
    }
    auto_load_disp(0x10);
}

void auto_load13();
void auto_load13(void) {
    s32 temp_v0;

    temp_v0 = yes_no_check(0x11);
    switch (temp_v0) {                              /* irregular */
    case 1:
        next_auto_load(0x10);
        break;
    case 2:
        next_auto_load(1);
        break;
    }
}

void auto_load14();
void auto_load14(void) {
    if (M2C_FIELD(Sys, s16 *, 0xC) > 0) {
        M2C_FIELD(Sys, s16 *, 0xC) -= 1;
        return;
    }
    next_auto_load(1);
}
