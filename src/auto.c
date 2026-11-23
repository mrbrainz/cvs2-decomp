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

INCLUDE_ASM("asm/nonmatchings/auto", auto_load_disp);

INCLUDE_ASM("asm/nonmatchings/auto", yes_no_check);

static void next_auto_load(s8 arg0);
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
s32 Vms_check_unit();
M2C_UNK auto_load_disp(M2C_UNK);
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

s32 yes_no_check(M2C_UNK);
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

s32 yes_no_check(M2C_UNK);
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

INCLUDE_ASM("asm/nonmatchings/auto", auto_load0a);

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

extern s8 CS_Option_Work[];
void auto_load10();
void auto_load10(void) {
    Sys->unk_000[1] = 0xB;
    Sys->unk_000[2] = 0;
    Sys->unk_03B[7] = 0;
    if (CS_Option_Work[0x6] == 0) {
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
