#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Vms_check_block2(s32 arg0, s32 arg1);
extern s32 current_drive;
extern s32 edit_grv_type;
extern s32 edit_pl_type;
extern s32 vms_busy_control;
extern s32 vms_busy_flag;
extern s32 vms_routine;
void Vms_init();
s32 bupCheckNetfile();
void bupCheckFreeReplay2();
s32 bupCheckFreeNetfile2();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
static s32 vms_file_exist_ck(s32 arg0);
typedef struct {
    u8 Resv2;
    u8 Sec;
    u8 Min;
    u8 Hour;
    u8 Day;
    u8 Month;
    u16 Year;
} sceMcStDateTime;
typedef struct {
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify;
    u32 FileSizeByte;
    u16 AttrFile;
    u16 Reserve1;
    u32 Reserve2;
    u32 PdaAplNo;
    u8 EntryName[32];
} sceMcTblGetDir;
extern sceMcTblGetDir table[];
s32 ps2McGetDir(s32, s32, char *, s32, sceMcTblGetDir *);
s32 bupCheckDatafile();

static void check_out_ck();
s32 ps2McGetInfo(s32, M2C_UNK);
s32 ps2McSync(M2C_UNK);
static void file_name_set(s32 arg0);
static void file_name_set(s32 arg0);
typedef struct {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 week;
} VMS_DATE;
extern s32 Ps2_card_work[];
extern u8 Ps2_slot_work[];
extern char target_name[];
s32 bupGetTimestamp2(s32 arg0, s32 arg1, VMS_DATE *date);
s32 bupGetTimestamp2(s32 arg0, s32 arg1, VMS_DATE *date) {
    s32 *slot;

    slot = (s32 *)(Ps2_slot_work + arg1 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg1, 0) < 0) {
    default:
fail:
            vms_routine = 0;
            return 1;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
c0:
            if (slot[0] != 2) {
                goto fail;
            }
            file_name_set(arg0);
            if (ps2McGetDir(arg1, 0, target_name, 1, table) < 0) {
                goto fail;
            }
            vms_routine += 1;
            goto m1;
        case 1:
            if (slot[0] != 2) {
                goto fail;
            }
            check_out_ck(arg1);
            if (Ps2_card_work[2] == -1) {
                goto c0;
            }
            goto fail;
        default:
            goto m1;
        }
    case 2:
        switch (ps2McSync(0)) {
        case 0:
            if (Ps2_card_work[2] != 1) {
                goto fail;
            }
            date->year = table[0]._Modify.Year;
            date->month = table[0]._Modify.Month;
            date->day = table[0]._Modify.Day;
            date->hour = table[0]._Modify.Hour;
            date->minute = table[0]._Modify.Min;
            date->second = table[0]._Modify.Sec;
            date->week = (date->day + (date->year + date->year / 4 - date->year / 100 + date->year / 400 + (date->month * 13 + 8) / 5)) % 7;
            vms_routine = 0;
            return 0;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    }
m1:
    return -1;
}

s32 bupCheckDatafile(void) {
    return vms_file_exist_ck(0);
}

static s32 vms_file_exist_ck2(s32 arg0, s32 arg1);
s32 bupCheckDatafile2();
s32 bupCheckDatafile2(s32 arg0) {
    return vms_file_exist_ck2(0, arg0);
}

s32 bupCheckNetfile(void) {
    return vms_file_exist_ck(1);
}

s32 bupCheckNetfile2();
s32 bupCheckNetfile2(s32 arg0) {
    return vms_file_exist_ck2(1, arg0);
}

s32 Vms_check_block(s32 arg0);
s32 bupCheckFreeData();
s32 bupCheckFreeData(void) {
    return Vms_check_block(0);
}

 Vms_check_block2();
#include "common.h"
#include "plw.h"
s32 bupCheckFreeData2(s32 a0) {
    return Vms_check_block2(a0, 0);
}

s32 bupCheckFreeNetfile2(void *a0) {
    return Vms_check_block2(a0, (void *)1);
}

void bupCheckFreeReplay2(void *a0) {
    Vms_check_block2(a0, (void *)0xC);
}

s32 Vms_save_data(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 bupSaveData();
s32 bupSaveData(s32 arg0) {
    return Vms_save_data(0, arg0, 0, 0);
}

s32 bupSaveNetfile();
s32 bupSaveNetfile(s32 arg0) {
    return Vms_save_data(1, arg0, 0, 0);
}

s32 bupSaveReplay();
s32 bupSaveReplay(s32 arg0, s32 arg1) {
    return Vms_save_data(arg1 + 2, arg0, 0, 0);
}

s32 bupSaveEditColor();
s32 bupSaveEditColor(s32 arg0, s32 arg1) {
    edit_pl_type = arg1;
    return Vms_save_data(0x16, arg0, 0, 0);
}

s32 bupSaveEditGroove();
s32 bupSaveEditGroove(s32 arg0, s32 arg1) {
    edit_grv_type = arg1;
    return Vms_save_data(0x18, arg0, 0, 0);
}

s32 Vms_load_data(s32 arg0, s32 arg1, s32 arg2);
s32 bupLoadData();
s32 bupLoadData(s32 arg0) {
    return Vms_load_data(0, arg0, 0);
}

void bupLoadNetfile();
void bupLoadNetfile(s32 arg0) {
    Vms_load_data(1, arg0, 0);
}

s32 bupLoadReplay();
s32 bupLoadReplay(s32 arg0, s32 arg1) {
    return Vms_load_data(arg1 + 2, arg0, 0);
}

s32 bupLoadReplayInfo();
s32 bupLoadReplayInfo(s32 arg0, s32 arg1) {
    return Vms_load_data(arg1 + 0xC, arg0, 0);
}

void bupLoadEditColor();
void bupLoadEditColor(s32 arg0, s32 arg1) {
    edit_pl_type = arg1;
    Vms_load_data(0x16, arg0, 0);
}

s32 bupLoadEditColorBuff();
s32 bupLoadEditColorBuff(s32 arg0, s32 arg1) {
    edit_pl_type = arg1;
    return Vms_load_data(0x17, arg0, 0);
}

void bupLoadEditGroove();
void bupLoadEditGroove(s32 arg0, s32 arg1) {
    edit_grv_type = arg1;
    Vms_load_data(0x18, arg0, 0);
}

s32 bupLoadEditGrooveBuff();
s32 bupLoadEditGrooveBuff(s32 arg0, s32 arg1) {
    edit_grv_type = arg1;
    return Vms_load_data(0x19, arg0, 0);
}

void Vms_init(void) {
    vms_busy_flag = 0;
    vms_busy_control = 0;
    vms_routine = 0;
    edit_pl_type = 0;
    edit_grv_type = 0;
    current_drive = -1;
}

extern s32 vms_keep;
extern s32 Ps2_card_work[];
extern u8 Ps2_slot_work[];
extern s32 target_drive;
extern char target_name[];
extern u8 mc_block_size[];
s32 Vms_check_unit(void);
s32 Vms_check_unit(void) {
    s32 *temp_s0;

    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        target_drive = 0;
        vms_keep = 0;
    case 10:
        if (ps2McGetInfo(target_drive, 0) < 0) {
fail:
            if (target_drive == 0) {
                vms_routine = 10;
                target_drive = 1;
                goto m1;
            }
tail:
            vms_routine = 0;
            return vms_keep;
        }
        vms_routine += 1;
    case 1:
    case 11:
        temp_s0 = (s32 *)(Ps2_slot_work + target_drive * 0xC);
        switch (ps2McSync(0)) {
        case 0:
c0:
            if (*temp_s0 == 2) {
                vms_keep |= 1 << target_drive;
            }
            goto fail;
        case 1:
            if (*temp_s0 != 2) {
                goto fail;
            }
            check_out_ck(target_drive);
            if (Ps2_card_work[2] >= -2) {
                goto c0;
            }
            goto fail;
        default:
            goto m1;
        }
    default:
        goto tail;
    }
m1:
    return -1;
}

s32 Vms_drive_check_unit(s32 arg0);
s32 Vms_drive_check_unit(s32 arg0) {
    s32 *slot;

    slot = (s32 *)(Ps2_slot_work + arg0 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg0, 0) < 0) {
            return 0;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
c0:
            if (*slot == 2) {
                return 1;
            }
        case 1:
            if (*slot != 2) {
                return 0;
            }
            check_out_ck(arg0);
            if (Ps2_card_work[2] >= -2) {
                goto c0;
            }
            return 0;
        default:
            goto m1;
        }
    default:
        return 0;
    }
m1:
    return -1;
}

s32 Vms_drive_check_unit2(s32 arg0);
s32 Vms_drive_check_unit2(s32 arg0) {
    s32 *slot;

    slot = (s32 *)(Ps2_slot_work + arg0 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg0, 0) < 0) {
            return 0;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
            if (*slot == 2) {
                return 1;
            }
        case 1:
            return 0;
        default:
            goto m1;
        }
    default:
        return 0;
    }
m1:
    return -1;
}

s32 Vms_exist_check(s32 arg0, s32 arg1);
s32 Vms_exist_check(s32 arg0, s32 arg1) {
    s32 *slot;
    s32 r;

    slot = (s32 *)(Ps2_slot_work + arg1 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg1, 0) < 0) {
    default:
fail:
            vms_routine = 0;
            return 0xFFFF0000;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
c0:
            if (slot[0] != 2) {
ff:
                vms_routine = 0;
                return -0xFF;
            }
            if (slot[2] == 0) {
fd:
                vms_routine = 0;
                return -0xFD;
            }
            file_name_set(arg0);
            if (ps2McGetDir(arg1, 0, target_name, 1, table) < 0) {
                goto fail;
            }
            vms_routine += 1;
            goto m1;
        case 1:
            if (slot[0] != 2) {
                goto ff;
            }
            check_out_ck(arg1);
            r = Ps2_card_work[2];
            if (r == -2) {
                goto fd;
            }
            if (r == -1) {
                goto c0;
            }
            goto ff;
        default:
            goto m1;
        }
    case 2:
        switch (ps2McSync(0)) {
        case 0:
            if (Ps2_card_work[2] == 1) {
                vms_routine = 0;
                return 0;
            }
        case 1:
            vms_routine = 0;
            if (slot[1] >= *(u16 *)(mc_block_size + arg0 * 2)) {
                return -0xFB;
            }
            return -0xFC;
        default:
            goto m1;
        }
    }
m1:
    return -1;
}

extern u8 mc_block_size[];
s32 Vms_check_block(s32 arg0) {
    s32 *slot;
    s32 r;

    switch (vms_routine) {
    default:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        target_drive = 0;
        vms_keep = 0;
        vms_routine += 1;
    case 1:
        if (ps2McGetInfo(target_drive, 0) < 0) {
fail:
            if (target_drive == 0) {
                vms_routine = 1;
                target_drive = 1;
                goto m1;
            }
            vms_routine = 0;
            return vms_keep;
        }
        vms_routine += 1;
    case 2:
        slot = (s32 *)(Ps2_slot_work + target_drive * 0xC);
    switch (ps2McSync(0)) {
    case 0:
c0:
        if (slot[0] == 2) {
            vms_keep |= 0x10 << target_drive;
            if (slot[2] == 0 || slot[1] >= *(u16 *)(mc_block_size + arg0 * 2)) {
both:
                vms_keep |= 0x11 << target_drive;
            }
        }
        goto fail;
    case 1:
        if (slot[0] != 2) {
            goto fail;
        }
        check_out_ck(target_drive);
        r = Ps2_card_work[2];
        if (r == -2) {
            goto both;
        }
        if (r == -1) {
            goto c0;
        }
        goto fail;
    default:
        goto m1;
    }
    }
m1:
    return -1;
}

s32 Vms_check_block2(s32 arg0, s32 arg1) {
    s32 *slot;
    s32 r;

    slot = (s32 *)(Ps2_slot_work + arg0 * 0xC);
    switch (vms_routine) {
    default:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg0, 0) < 0) {
            vms_routine = 0;
            return 0xFFFF0000;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
c0:
            vms_routine = 0;
            if (slot[0] != 2) {
ff:
                return -0xFF;
            }
            if (slot[2] == 0) {
fd:
                return -0xFD;
            }
            if (slot[1] >= *(u16 *)(mc_block_size + arg1 * 2)) {
                r = 0;
            } else {
                r = -0xFC;
            }
            return r;
        case 1:
            if (slot[0] != 2) {
                goto ff;
            }
            check_out_ck(arg0);
            r = Ps2_card_work[2];
            vms_routine = 0;
            if (r == -2) {
                goto fd;
            }
            if (r == -1) {
                goto c0;
            }
            goto ff;
        default:
            goto m1;
        }
    }
m1:
    return -1;
}

s32 ps2McFormat(s32 arg0, s32 arg1);
s32 Vms_format(s32 arg0);
s32 Vms_format(s32 arg0) {
    s32 *slot;
    s32 r;

    slot = (s32 *)(Ps2_slot_work + arg0 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg0, 0) < 0) {
    default:
fail:
            vms_routine = 0;
            return 0xFFFF0000;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
            if (slot[0] != 2) {
ff:
                vms_routine = 0;
                return -0xFF;
            }
            if (slot[2] != 0) {
                goto fail;
            }
fmt:
            if (ps2McFormat(arg0, 0) < 0) {
                goto fail;
            }
            vms_routine += 1;
            goto m1;
        case 1:
            if (slot[0] != 2) {
                goto ff;
            }
            check_out_ck(arg0);
            r = Ps2_card_work[2];
            if (r == -2) {
                goto fmt;
            }
            if (r == -1) {
                goto fail;
            }
            goto ff;
        default:
            goto m1;
        }
    case 2:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine = 0;
            return 0;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    }
m1:
    return -1;
}

s32 ps2McOpen(s32, s32, char *, s32);
s32 ps2McClose(s32);
void make_savedata();
void icon_load_req();
static void dir_name_set(s32 arg0);
static void icon_name_set(s32 arg0, s32 arg1);
extern s32 mc_data_size[];
extern s32 target_fd;
extern s32 target_ptr;
extern s32 target_size;
extern u8 *RAM_FREE_WORK_START;
extern u8 mc_icon_idx[];
extern u16 mc_icon_size[][4];
s32 ps2McWrite(s32, s32, u32);
s32 ps2McMkdir(s32, s32, char *);
s32 LoadBusyCheck(void);
void icon_title_set(u32 arg0);
s32 Vms_save_data(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *slot;
    s32 r;

    slot = (s32 *)(Ps2_slot_work + arg1 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg1, 0) < 0) {
    default:
fail:
            vms_routine = 0;
            return 0xFFFF0000;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
c0:
            if (slot[0] != 2) {
ff:
                vms_routine = 0;
                return -0xFF;
            }
            if (slot[2] == 0) {
fd:
                vms_routine = 0;
                return -0xFD;
            }
            file_name_set(arg0);
            if (ps2McGetDir(arg1, 0, target_name, 1, table) < 0) {
                goto fail;
            }
            vms_routine += 1;
            goto m1;
        case 1:
            if (slot[0] != 2) {
                goto ff;
            }
            check_out_ck(arg1);
            r = Ps2_card_work[2];
            if (r == -2) {
                goto fd;
            }
            if (r == -1) {
                goto c0;
            }
            goto ff;
        default:
            goto m1;
        }
    case 2:
        switch (ps2McSync(0)) {
        case 0:
            if (Ps2_card_work[2] == 1) {
                vms_routine = 10;
                goto c10;
            }
        case 1:
            if (slot[1] < *(u16 *)(mc_block_size + arg0 * 2)) {
                vms_routine = 0;
                return -0xFC;
            }
            dir_name_set(arg0);
            if (ps2McMkdir(arg1, 0, target_name) < 0) {
                goto fail;
            }
            vms_routine = 0x14;
            goto m1;
        default:
            goto m1;
        }
    case 10:
c10:
        file_name_set(arg0);
        if (ps2McOpen(arg1, 0, target_name, 0x203) < 0) {
            goto fail;
        }
        vms_routine += 1;
    case 11:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine += 1;
            target_fd = Ps2_card_work[2];
            target_ptr = (s32)RAM_FREE_WORK_START;
            target_size = mc_data_size[arg0];
            make_savedata(arg0, arg2, arg3);
            if (ps2McWrite(target_fd, target_ptr, target_size) < 0) {
                goto fail;
            }
            goto m1;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    case 12:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine += 1;
            if (ps2McClose(target_fd) < 0) {
                goto fail;
            }
            goto m1;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    case 13:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine = 0;
            return 0;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    case 20:
        switch (ps2McSync(0)) {
        case 0:
c20:
            vms_keep = 0;
            vms_routine += 1;
            target_ptr = (s32)RAM_FREE_WORK_START;
            goto m1;
        case 1:
            if (Ps2_card_work[2] == -4) {
                goto c20;
            }
            goto fail;
        default:
            goto m1;
        }
    case 21:
        icon_load_req(arg0);
        vms_routine += 1;
        goto m1;
    case 22:
        if (LoadBusyCheck() != 0) {
            goto m1;
        }
        if (vms_keep == 0) {
            icon_title_set(arg0);
        }
        icon_name_set(arg0, vms_keep);
        if (ps2McOpen(arg1, 0, target_name, 0x203) < 0) {
            goto fail;
        }
        vms_routine += 1;
    case 23:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine += 1;
            target_fd = Ps2_card_work[2];
            target_size = mc_icon_size[mc_icon_idx[arg0]][vms_keep];
            if (ps2McWrite(target_fd, target_ptr, target_size) < 0) {
                goto fail;
            }
            goto m1;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    case 24:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine += 1;
            if (ps2McClose(target_fd) < 0) {
                goto fail;
            }
            goto m1;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    case 25:
        switch (ps2McSync(0)) {
        case 0:
            r = vms_keep + 1;
            vms_keep = r;
            if (r >= (mc_icon_idx[arg0] < 3 ? 4 : 3)) {
                vms_routine = 10;
                goto c10;
            }
            vms_routine = 0x15;
            goto m1;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    }
m1:
    return -1;
}

extern u8 ReplayInfo[];
extern s32 mc_data_size[];
extern s32 target_fd;
extern s32 target_ptr;
extern s32 target_size;
extern u8 *RAM_FREE_WORK_START;
s32 ps2McRead(s32, s32, s32);
s32 anal_vms_image(s32 arg0, s32 arg1);
s32 Vms_load_data(s32 arg0, s32 arg1, s32 arg2) {
    s32 *slot;
    s32 r;

    slot = (s32 *)(Ps2_slot_work + arg1 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (arg0 >= 0xC && arg0 < 0x16) {
            memset(ReplayInfo + (arg0 - 0xC) * 0x14, 0, 0x14);
        }
        if (ps2McGetInfo(arg1, 0) < 0) {
    default:
fail:
            vms_routine = 0;
            return 0xFFFF0000;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
c0:
            if (slot[0] != 2) {
ff:
                vms_routine = 0;
                return -0xFF;
            }
            if (slot[2] == 0) {
fd:
                vms_routine = 0;
                return -0xFD;
            }
            file_name_set(arg0);
            if (ps2McOpen(arg1, 0, target_name, 1) < 0) {
                goto fail;
            }
            vms_routine += 1;
            goto m1;
        case 1:
            if (slot[0] != 2) {
                goto ff;
            }
            check_out_ck(arg1);
            r = Ps2_card_work[2];
            if (r == -2) {
                goto fd;
            }
            if (r == -1) {
                goto c0;
            }
            goto ff;
        default:
            goto m1;
        }
    case 2:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine += 1;
            target_fd = Ps2_card_work[2];
            target_ptr = (s32)RAM_FREE_WORK_START;
            target_size = mc_data_size[arg0];
            if (ps2McRead(target_fd, target_ptr, target_size) < 0) {
                goto fail;
            }
            goto m1;
        case 1:
            vms_routine = 0;
            return -0xFB;
        default:
            goto m1;
        }
    case 3:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine += 1;
            if (ps2McClose(target_fd) < 0) {
                goto fail;
            }
            goto m1;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    case 4:
        switch (ps2McSync(0)) {
        case 0:
            if (anal_vms_image(arg0, arg2) < 0) {
                goto fail;
            }
            vms_routine = 0;
            return 0;
        case 1:
            goto fail;
        default:
            goto m1;
        }
    }
m1:
    return -1;
}

extern char target_name[];
static s32 vms_file_exist_ck(s32 arg0) {
    s32 r;
    s32 *slot;

    switch (vms_routine) {
    case 0:
        r = ps2McSync(0);
        if (r >= 0) {
            vms_keep = 0;
            target_drive = 0;
    case 1:
            r = ps2McGetInfo(target_drive, 0);
            if (r < 0) {
block_10:
                if (target_drive == 0) {
                    vms_routine = 1;
                    target_drive = 1;
                    goto block_32;
                }
                vms_routine = 0;
                return vms_keep;
            }
            {
                vms_routine = 2;
    case 2:
                slot = (s32 *)(Ps2_slot_work + target_drive * 0xC);
                switch (ps2McSync(0)) {
                case 0:
                    goto block_18;
                case 1:
                    goto chk;
                default:
                    goto block_32;
                }
block_18:
                if (slot[0] == 2 && slot[2] != 0) {
                    vms_routine += 1;
                    goto block_32;
                }
                goto block_10;
chk:
                if (slot[0] != 2) {
                    goto block_10;
                }
                check_out_ck(target_drive);
                if (Ps2_card_work[2] == -2) {
                    goto block_10;
                }
                if (Ps2_card_work[2] == -1) {
                    goto block_18;
                }
                goto block_10;
            }
        }
        goto block_32;
    case 3:
        file_name_set(arg0);
        r = ps2McGetDir(target_drive, 0, target_name, 1, table);
        if (r < 0) {
            goto block_10;
        }
        vms_routine += 1;
    case 4:
        switch (ps2McSync(0)) {
        case 0:
            if (Ps2_card_work[2] == 1) {
                vms_keep |= 1 << target_drive;
            }
        case 1:
            goto block_10;
        default:
            goto block_32;
        }
    default:
block_32:
        return -1;
    }
}

static s32 vms_file_exist_ck2(s32 arg0, s32 arg1) {
    s32 *slot;
    s32 r;

    slot = (s32 *)(Ps2_slot_work + arg1 * 0xC);
    switch (vms_routine) {
    case 0:
        if (ps2McSync(0) < 0) {
            goto m1;
        }
        if (ps2McGetInfo(arg1, 0) < 0) {
    default:
fail:
            vms_routine = 0;
            return 0xFFFF0000;
        }
        vms_routine += 1;
    case 1:
        switch (ps2McSync(0)) {
        case 0:
c0:
            if (slot[0] != 2) {
ff:
                vms_routine = 0;
                return -0xFF;
            }
            if (slot[2] == 0) {
fd:
                vms_routine = 0;
                return -0xFD;
            }
            vms_routine += 1;
            file_name_set(arg0);
            if (ps2McGetDir(arg1, 0, target_name, 1, table) < 0) {
                goto fail;
            }
            goto m1;
        case 1:
            if (slot[0] != 2) {
                goto ff;
            }
            check_out_ck(arg1);
            r = Ps2_card_work[2];
            if (r == -2) {
                goto fd;
            }
            if (r == -1) {
                goto c0;
            }
            goto ff;
        default:
            goto m1;
        }
    case 2:
        switch (ps2McSync(0)) {
        case 0:
            vms_routine = 0;
            return !(Ps2_card_work[2] != 1);
        case 1:
            return 0;
        default:
            goto m1;
        }
    }
m1:
    return -1;
}

static u32 check_sum(u8 *arg0, u32 arg1);
static u8 check_sum2(u8 *arg0, u8 *arg1);
static void scramble_reset(void);
extern CS_OPTION_WORK CS_Option_Work;
extern u8 RankingWork[];
extern u8 EditColor[];
extern u8 PlayerName[];
extern u8 SerifuWork[];
extern u8 CS_Groove_Work[];
extern s32 UsePlayer[2];
extern s32 ColPlayer[2];
extern u8 ReplayWork[];
extern u8 CS_net_Tomodachi[];
extern u8 CS_net_BlackList[];
extern u8 CS_net_BlackList2[];
extern u8 CS_tone_pulse;
extern u8 CS_outside_flag;
extern u8 CS_outside_number[];
s32 anal_vms_image(s32 arg0, s32 arg1) {
    s32 off;
    u32 i;
    s8 *src;
    u8 *w;
    s8 *dst;
    u8 *p;
    s32 k;
    s32 j;
    s8 keep;
    s32 n;
    s32 m;
    s32 q;

    switch (arg0) {
    case 0:
    case 22:
    case 23:
    case 24:
    case 25:
        if ((w = RAM_FREE_WORK_START)[0x139E] != check_sum2(w, w + 0x139D)) {
            return -1;
        }
        scramble_reset();
        if (RAM_FREE_WORK_START[0x139C] != (u8)check_sum(w, (u32)(RAM_FREE_WORK_START + 0x139E))) {
            return -1;
        }
        if (*(s32 *)(RAM_FREE_WORK_START + 0x1398) != 5) {
            return -1;
        }
        break;
    }
    switch (arg0) {
    case 0:
        keep = CS_Option_Work.unk_00[5];
        src = (s8 *)RAM_FREE_WORK_START;
        dst = (s8 *)&CS_Option_Work;
        i = 0;
        do {
            i += 2;
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } while (i < 0x80U);
        CS_Option_Work.unk_00[5] = keep;
        p = RankingWork;
        for (n = 0, off = 0; n < 8; n++) {
            memcpy(p, RAM_FREE_WORK_START + off + 0x80, 0x160);
            off += 0x160;
            p += 0x160;
        }
        for (n = 0; n < 0x30; n++) {
            memcpy(&EditColor[n * 0x20], RAM_FREE_WORK_START + n * 0x20 + 0xBB8, 0x20);
        }
        for (n = 0; n < 0x30; n++) {
            memcpy(&PlayerName[n * 8], RAM_FREE_WORK_START + n * 8 + 0x11B8, 8);
        }
        for (n = 0; n < 6; n++) {
            memcpy(&SerifuWork[n * 0x10], RAM_FREE_WORK_START + n * 0x10 + 0x1338, 0x10);
        }
        for (n = 0; n < 2; n++) {
            memcpy(&CS_Groove_Work[n * 0x14], RAM_FREE_WORK_START + n * 0x14 + 0xB80, 0x14);
        }
        UsePlayer[0] = *(s32 *)(RAM_FREE_WORK_START + 0xBA8);
        UsePlayer[1] = *(s32 *)(RAM_FREE_WORK_START + 0xBAC);
        ColPlayer[0] = *(s32 *)(RAM_FREE_WORK_START + 0xBB0);
        ColPlayer[1] = *(s32 *)(RAM_FREE_WORK_START + 0xBB4);
        break;
    case 1:
        memcpy(CS_net_Tomodachi, RAM_FREE_WORK_START, 0x640);
        memcpy((void *)CS_net_BlackList, RAM_FREE_WORK_START + 0x640, 0x3C0);
        memcpy((void *)CS_net_BlackList2, RAM_FREE_WORK_START + 0xA00, 0x3C0);
        CS_tone_pulse = RAM_FREE_WORK_START[0xDC0];
        CS_outside_flag = RAM_FREE_WORK_START[0xDC1];
        memcpy(CS_outside_number, RAM_FREE_WORK_START + 0xDC2, 0x10);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        memcpy(ReplayWork, RAM_FREE_WORK_START, 0x3980);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        memcpy(ReplayInfo + (arg0 - 0xC) * 0x14, RAM_FREE_WORK_START, 0x14);
        break;
    case 22:
        if (edit_pl_type < 0) {
            for (k = 0; k < 0x30; k++) {
                memcpy(&EditColor[k * 0x20], RAM_FREE_WORK_START + k * 0x20 + 0xBB8, 0x20);
            }
            for (n = 0; n < 0x30; n++) {
                memcpy(&PlayerName[n * 8], RAM_FREE_WORK_START + n * 8 + 0x11B8, 8);
            }
            ColPlayer[0] = *(s32 *)(RAM_FREE_WORK_START + 0xBB0);
            ColPlayer[1] = *(s32 *)(RAM_FREE_WORK_START + 0xBB4);
        } else {
            memcpy(&EditColor[edit_pl_type * 0x20], RAM_FREE_WORK_START + edit_pl_type * 0x20 + 0xBB8, 0x20);
            memcpy(&PlayerName[edit_pl_type * 8], RAM_FREE_WORK_START + edit_pl_type * 8 + 0x11B8, 8);
            if (edit_pl_type < 0x20) {
                ColPlayer[0] |= *(s32 *)(RAM_FREE_WORK_START + 0xBB0) & (1 << edit_pl_type);
            } else {
                ColPlayer[1] |= *(s32 *)(RAM_FREE_WORK_START + 0xBB4) & (1 << (edit_pl_type - 0x20));
            }
        }
        break;
    case 23:
        if (edit_pl_type < 0) {
            for (m = 0; m < 0x30; m++) {
                memcpy(RAM_FREE_WORK_START + m * 0x20 + 0xBB8, &EditColor[m * 0x20], 0x20);
            }
            for (n = 0; n < 0x30; n++) {
                memcpy(RAM_FREE_WORK_START + n * 8 + 0x11B8, &PlayerName[n * 8], 8);
            }
            *(s32 *)(RAM_FREE_WORK_START + 0xBB0) = ColPlayer[0];
            *(s32 *)(RAM_FREE_WORK_START + 0xBB4) = ColPlayer[1];
            *(s32 *)(RAM_FREE_WORK_START + 0x1398) = 5;
        } else {
            memcpy(RAM_FREE_WORK_START + edit_pl_type * 0x20 + 0xBB8, &EditColor[edit_pl_type * 0x20], 0x20);
            memcpy(RAM_FREE_WORK_START + edit_pl_type * 8 + 0x11B8, &PlayerName[edit_pl_type * 8], 8);
            if (edit_pl_type < 0x20) {
                *(s32 *)(RAM_FREE_WORK_START + 0xBB0) |= 1 << edit_pl_type;
            } else {
                *(s32 *)(RAM_FREE_WORK_START + 0xBB4) |= 1 << (edit_pl_type - 0x20);
            }
            *(s32 *)(RAM_FREE_WORK_START + 0x1398) = 5;
        }
        break;
    case 24:
        if (edit_grv_type < 0) {
            for (j = 0; j < 2; j++) {
                memcpy(&CS_Groove_Work[j * 0x14], RAM_FREE_WORK_START + j * 0x14 + 0xB80, 0x14);
            }
        } else {
            memcpy(&CS_Groove_Work[edit_grv_type * 0x14], RAM_FREE_WORK_START + edit_grv_type * 0x14 + 0xB80, 0x14);
        }
        break;
    case 25:
        if (edit_grv_type < 0) {
            for (q = 0; q < 2; q++) {
                memcpy(RAM_FREE_WORK_START + q * 0x14 + 0xB80, &CS_Groove_Work[q * 0x14], 0x14);
            }
            *(s32 *)(RAM_FREE_WORK_START + 0x1398) = 5;
        } else {
            memcpy(RAM_FREE_WORK_START + edit_grv_type * 0x14 + 0xB80, &CS_Groove_Work[edit_grv_type * 0x14], 0x14);
            *(s32 *)(RAM_FREE_WORK_START + 0x1398) = 5;
        }
        break;
    }
    return 0;
}

static void scramble_set(void);
extern CS_OPTION_WORK CS_Option_Work;
extern u8 *RAM_FREE_WORK_START;
extern u8 RankingWork[];
extern u8 EditColor[];
extern u8 PlayerName[];
extern u8 SerifuWork[];
extern u8 CS_Groove_Work[];
extern s32 UsePlayer[2];
extern s32 ColPlayer[2];
extern u8 ReplayWork[];
extern u8 CS_net_Tomodachi[];
extern u8 CS_net_BlackList[];
extern u8 CS_net_BlackList2[];
extern u8 CS_tone_pulse;
extern u8 CS_outside_flag;
extern u8 CS_outside_number[];
void make_savedata(s32 arg0) {
    u32 i;
    s8 *src;
    s8 *dst;
    u8 *p;
    s32 off;
    s32 n;

    switch (arg0) {
    case 0:
        memset(RAM_FREE_WORK_START, 0, 0x13A0);
        dst = (s8 *)RAM_FREE_WORK_START;
        src = (s8 *)&CS_Option_Work;
        i = 0;
        do {
            i += 2;
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } while (i < 0x80U);
        p = RankingWork;
        for (n = 0, off = 0; n < 8; n++) {
            memcpy(RAM_FREE_WORK_START + off + 0x80, p, 0x160);
            p += 0x160;
            off += 0x160;
        }
        for (n = 0; n < 0x30; n++) {
            memcpy(RAM_FREE_WORK_START + n * 0x20 + 0xBB8, &EditColor[n * 0x20], 0x20);
        }
        for (n = 0; n < 0x30; n++) {
            memcpy(RAM_FREE_WORK_START + n * 8 + 0x11B8, &PlayerName[n * 8], 8);
        }
        for (n = 0; n < 6; n++) {
            memcpy(RAM_FREE_WORK_START + n * 0x10 + 0x1338, &SerifuWork[n * 0x10], 0x10);
        }
        for (n = 0; n < 2; n++) {
            memcpy(RAM_FREE_WORK_START + n * 0x14 + 0xB80, &CS_Groove_Work[n * 0x14], 0x14);
        }
        *(s32 *)(RAM_FREE_WORK_START + 0xBA8) = UsePlayer[0];
        *(s32 *)(RAM_FREE_WORK_START + 0xBAC) = UsePlayer[1];
        *(s32 *)(RAM_FREE_WORK_START + 0xBB0) = ColPlayer[0];
        *(s32 *)(RAM_FREE_WORK_START + 0xBB4) = ColPlayer[1];
        *(s32 *)(RAM_FREE_WORK_START + 0x1398) = 5;
    case 22:
    case 24:
        RAM_FREE_WORK_START[0x139C] = 0;
        RAM_FREE_WORK_START[0x139D] = 0xFF;
        RAM_FREE_WORK_START[0x139E] = 0;
        RAM_FREE_WORK_START[0x139F] = 0xFF;
        RAM_FREE_WORK_START[0x139C] = check_sum(RAM_FREE_WORK_START, (u32)(RAM_FREE_WORK_START + 0x139E));
        RAM_FREE_WORK_START[0x139D] = ~(s8)RAM_FREE_WORK_START[0x139C];
        scramble_set();
        RAM_FREE_WORK_START[0x139E] = check_sum2(RAM_FREE_WORK_START, RAM_FREE_WORK_START + 0x139D);
        RAM_FREE_WORK_START[0x139F] = ~(s8)RAM_FREE_WORK_START[0x139E];
        break;
    case 1:
        memset(RAM_FREE_WORK_START, 0, 0xDD4);
        memcpy(RAM_FREE_WORK_START, CS_net_Tomodachi, 0x640);
        memcpy(RAM_FREE_WORK_START + 0x640, CS_net_BlackList, 0x3C0);
        memcpy(RAM_FREE_WORK_START + 0xA00, CS_net_BlackList2, 0x3C0);
        RAM_FREE_WORK_START[0xDC0] = CS_tone_pulse;
        RAM_FREE_WORK_START[0xDC1] = CS_outside_flag;
        memcpy(RAM_FREE_WORK_START + 0xDC2, CS_outside_number, 0x10);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        memset(RAM_FREE_WORK_START, 0, 0x3980);
        memcpy(RAM_FREE_WORK_START, ReplayWork, 0x3980);
        RAM_FREE_WORK_START[0x3976] = 0;
        RAM_FREE_WORK_START[0x3977] = 0xFF;
        RAM_FREE_WORK_START[0x3978] = 0;
        RAM_FREE_WORK_START[0x3979] = 0xFF;
        RAM_FREE_WORK_START[0x3976] = check_sum(RAM_FREE_WORK_START, (u32)(RAM_FREE_WORK_START + 0x3978));
        RAM_FREE_WORK_START[0x3977] = ~(s8)RAM_FREE_WORK_START[0x3976];
        RAM_FREE_WORK_START[0x3978] = check_sum2(RAM_FREE_WORK_START, RAM_FREE_WORK_START + 0x3976);
        RAM_FREE_WORK_START[0x3979] = ~(s8)RAM_FREE_WORK_START[0x3978];
        break;
    }
}

static u32 check_sum(u8 *arg0, u32 arg1) {
    u32 sum = 0;

    do {
        sum += *arg0;
        arg0++;
        sum &= 0xFF;
    } while ((u32)arg0 < arg1);

    return sum;
}

static u8 check_sum2(u8 *arg0, u8 *arg1) {
    u8 sum;
    u8 *p;

    p = arg0;
    sum = 0;
    while (1) {
        if (p > arg1) {
            break;
        }
        sum += p[0];
        if (p + 1 > arg1) {
            break;
        }
        sum += (u8) (((s8 *) p)[1] * 2);
        p += 2;
    }
    return sum;
}

extern u8 *RAM_FREE_WORK_START;
extern u8 xor_tbl00[];
extern u8 xor_tbl01[];
static void scramble_set(void) {
    u8 *var_t0;
    u32 var_a3;
    u32 temp_a1;
    u32 temp_a2;

    var_t0 = RAM_FREE_WORK_START;
    var_a3 = 0;
    temp_a1 = *((u8 *)xor_tbl00 + M2C_FIELD(var_t0, u8 *, 0x139C));
    temp_a2 = *((u8 *)xor_tbl01 + M2C_FIELD(var_t0, u8 *, 0x139D));
    do {
        var_a3 += 2;
        M2C_FIELD(var_t0, u8 *, 0) = (u8) (M2C_FIELD(var_t0, u8 *, 0) ^ temp_a1);
        M2C_FIELD(var_t0, u8 *, 1) = (u8) (M2C_FIELD(var_t0, u8 *, 1) ^ temp_a1);
        var_t0 += 2;
    } while (var_a3 < 0x139CU);
    var_t0 = RAM_FREE_WORK_START;
    var_a3 = 0;
    do {
        var_a3 += 2;
        M2C_FIELD(var_t0, u8 *, 0) = (u8) (M2C_FIELD(var_t0, u8 *, 0) ^ temp_a2);
        M2C_FIELD(var_t0, u8 *, 1) = (u8) (M2C_FIELD(var_t0, u8 *, 1) ^ temp_a2);
        var_t0 += 2;
    } while (var_a3 < 0x139CU);
}

static void scramble_reset(void) {
    u8 *var_t0;
    u32 var_a3;
    u32 temp_a1;
    u32 temp_a2;

    var_t0 = RAM_FREE_WORK_START;
    var_a3 = 0;
    temp_a1 = *((u8 *)xor_tbl00 + M2C_FIELD(var_t0, u8 *, 0x139C));
    temp_a2 = *((u8 *)xor_tbl01 + M2C_FIELD(var_t0, u8 *, 0x139D));
    do {
        var_a3 += 2;
        M2C_FIELD(var_t0, u8 *, 0) = (u8) (M2C_FIELD(var_t0, u8 *, 0) ^ temp_a2);
        M2C_FIELD(var_t0, u8 *, 1) = (u8) (M2C_FIELD(var_t0, u8 *, 1) ^ temp_a2);
        var_t0 += 2;
    } while (var_a3 < 0x139CU);
    var_t0 = RAM_FREE_WORK_START;
    var_a3 = 0;
    do {
        var_a3 += 2;
        M2C_FIELD(var_t0, u8 *, 0) = (u8) (M2C_FIELD(var_t0, u8 *, 0) ^ temp_a1);
        M2C_FIELD(var_t0, u8 *, 1) = (u8) (M2C_FIELD(var_t0, u8 *, 1) ^ temp_a1);
        var_t0 += 2;
    } while (var_a3 < 0x139CU);
}

extern u8 mc_icon_idx[];
extern s32 target_ptr;
extern s32 vms_keep;
void icon_load_req(s32 arg0) {
    LoadBinReq((vms_keep + (*(mc_icon_idx + arg0) * 4)) | 0x30000, target_ptr);
}

extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern char *rep_ttl[];
extern char anon_1121[];
extern char anon_1122[];
extern char anon_1123[];
extern char anon_1124[];
extern u8 bgcolor[];
extern u8 lightdir[];
extern u8 lightcol[];
extern u8 ambient[];
void icon_title_set(u32 arg0) {
    char title[0x30];
    char name[0x30];
    u8 *p;

    p = (u8 *)target_ptr;
    strcpy(title, anon_1121);
    *(s16 *)(p + 6) = 0x20;
    switch (arg0) {
    default:
        strcpy(name, anon_1122);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        sprintf(name, anon_1123, rep_ttl[arg0 - 2]);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        sprintf(name, anon_1123, rep_ttl[arg0 - 12]);
        break;
    }
    sprintf((char *)(p + 0xC0), anon_1124, title, name);
    *(s32 *)(p + 0xC) = 0x40;
    memcpy(p + 0x10, bgcolor, 0x40);
    memcpy(p + 0x50, lightdir, 0x30);
    memcpy(p + 0x80, lightcol, 0x30);
    memcpy(p + 0xB0, ambient, 0x10);
}

extern char anon_1124[];
extern char anon_1130_003E3228[];
extern char *mc_data_name[];
extern char target_name[];
static void dir_name_set(s32 arg0) {
    sprintf(target_name, anon_1124, anon_1130_003E3228, mc_data_name[arg0]);
}

extern char anon_1130_003E3228[];
extern char anon_1136_003E3238[];
extern char *mc_data_name[];
extern char target_name[];
static void file_name_set(s32 arg0) {
    char *v = mc_data_name[arg0];
    sprintf(target_name, anon_1136_003E3238, anon_1130_003E3228, v, anon_1130_003E3228, v);
}

extern char *mc_icon_name[][4];
extern char anon_1141[];
static void icon_name_set(s32 arg0, s32 arg1) {
    sprintf(target_name, anon_1141, anon_1130_003E3228, mc_data_name[arg0], mc_icon_name[mc_icon_idx[arg0]][arg1]);
}

extern CS_OPTION_WORK CS_Option_Work;
extern s32 Ps2_card_work[];
static void check_out_ck(s32 arg0) {
    if ((CS_Option_Work.unk_00[0x6] != 0) && (Sys->unk_03B[0xF] == arg0) && (Ps2_card_work[2] == -1)) {
        Sys->unk_03B[0x10] = 1;
    }
}
