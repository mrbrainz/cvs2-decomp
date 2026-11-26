#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s32 dic_fd;
extern s32 dic_rw;
s32 dic_open(s8 *arg0);
s32 dic_open(s8 *arg0) {
    s32 temp_v0;
    s32 var_v0;
    s32 var_v0_2;

    if (dic_fd != -1) {
        return -4;
    }
    if (*arg0 == 0) {
        return -1;
    }
    set_dicname((s32) arg0);
    temp_v0 = open_dic();
    if (temp_v0 != 0) {
        if (temp_v0 == -1) {
            var_v0_2 = -7;
        } else {
            var_v0_2 = -8;
        }
        return var_v0_2;
    }
    if (read_head() == -1) {
        close_dic();
        return -2;
    }
    if (read_index() == -1) {
        close_dic();
        return -2;
    }
    init_page();
    init_temp();
    if (dic_rw == 0x8000) {
        var_v0 = -6;
    } else {
        var_v0 = 3;
    }
    return var_v0;
}

extern s32 dic_fd;
s32 dic_close(void);
s32 dic_close(void) {
    s32 var_v0;

    if (dic_fd == -1) {
        return -3;
    }
    flush_head();
    flush_temp();
    flush_pages();
    if (close_dic() == -1) {
        var_v0 = -2;
    } else {
        var_v0 = 3;
    }
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/dic", dic_snssyn);

INCLUDE_ASM("asm/nonmatchings/dic", main_snssyn);

INCLUDE_ASM("asm/nonmatchings/dic", set_synref);

INCLUDE_ASM("asm/nonmatchings/dic", exist_synref);

INCLUDE_ASM("asm/nonmatchings/dic", next_wd);

INCLUDE_ASM("asm/nonmatchings/dic", dic_getsyn);

INCLUDE_ASM("asm/nonmatchings/dic", main_getsyn);

INCLUDE_ASM("asm/nonmatchings/dic", dic_get1wd);

INCLUDE_ASM("asm/nonmatchings/dic", get1wd);

void getkbuf(void *, void *);
void set_wds(void *arg0, u8 *arg1, void *arg2, s16 arg3);
void set_wds(void *arg0, u8 *arg1, void *arg2, s16 arg3) {
    M2C_FIELD(arg0, s16 *, 0) = arg3;
    M2C_FIELD(arg0, s16 *, 2) = arg1[1];
    arg1 += 2;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    if (arg1[0] < 0xC) {
        arg1 += 1;
    }
    getkbuf((u8 *)arg0 + 5, arg1);
}

INCLUDE_ASM("asm/nonmatchings/dic", dic_getallwd);

INCLUDE_ASM("asm/nonmatchings/dic", getallwd);

INCLUDE_ASM("asm/nonmatchings/dic", ins_wds);

INCLUDE_ASM("asm/nonmatchings/dic", dic_learn);

INCLUDE_ASM("asm/nonmatchings/dic", clear_rtime);

INCLUDE_ASM("asm/nonmatchings/dic", clear_allrtime);

INCLUDE_ASM("asm/nonmatchings/dic", max_rtime);

INCLUDE_ASM("asm/nonmatchings/dic", dic_touroku);

u8 *end_page(u8 *arg0);
u8 *end_page(u8 *arg0) {
    s32 len;

    while ((len = (u16)(arg0[0] + (arg0[1] << 8))) != 0) {
        arg0 += len;
    }
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/dic", shiftpage);

INCLUDE_ASM("asm/nonmatchings/dic", dic_delete);

INCLUDE_ASM("asm/nonmatchings/dic", delwd);

INCLUDE_ASM("asm/nonmatchings/dic", dic_tmptouroku);

INCLUDE_ASM("asm/nonmatchings/dic", dic_newlearn);

INCLUDE_ASM("asm/nonmatchings/dic", isnum);

s32 dic_freeentid(s32 arg0, M2C_UNK arg1);
s32 dic_freeentid(s32 arg0, M2C_UNK arg1) {
    free_entid_tab(/* u64+0x0 */ arg0, /* u64+0x4 */ arg1);
    return 3;
}

extern s32 gaku_mode;
s32 dic_getgaku(void);
s32 dic_getgaku(void) {
    return gaku_mode;
}

extern s32 suji_mode;
s32 dic_get1num(s32 arg0, s32 arg1, s32 arg2);
s32 dic_get1num(s32 arg0, s32 arg1, s32 arg2) {
    if (dic_fd == -1) {
        return -3;
    }
    if (set_num(arg0, arg1, arg2, suji_mode) == 0) {
        set_num(arg0, arg1, arg2, 0);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/dic", set_num);
