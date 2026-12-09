#include "common.h"
#include "plw.h"
#include "m2c.h"
extern struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; s32 f5; s32 f6; } hchar[];

INCLUDE_ASM("asm/nonmatchings/api", api_Rstrconv);

void get_kouhostr(s8 *arg0, s8 *arg1);
M2C_UNK init_edit0();
M2C_UNK henkan(s32, s32, M2C_UNK, s32);
extern s32 func_mode;
extern s32 kana_len;
extern s32 cur_pos;
extern s32 cur_len;
s32 api_henkan(void *arg0);
s32 api_henkan(void *arg0) {
    s32 temp_s0;
    s8 *temp_s1;
    s8 *temp_s2;

    if (func_mode == 0) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s8 **, 4);
    temp_s2 = M2C_FIELD(arg0, s8 **, 8);
    if (temp_s0 != 0) {
        if (func_mode >= 2) {
            init_edit0();
        }
        if (add_kana_buf((u8 *) temp_s0) < 0) {
            return -1;
        }
    }
    if (kana_len <= 0) {
        *temp_s1 = 0;
        *temp_s2 = 0;
        return 0;
    }
    henkan(0, kana_len, 0, -1);
    cur_pos = 0;
    cur_len = bunsetu_len(0);
    init_kouho(0, 1);
    get_kouhostr(temp_s1, temp_s2);
    func_mode = 3;
    return kh_count(hchar[0].f3);
}

extern s32 cur_pos;
extern s32 cur_len;
extern s32 kana_len;
void get_kouhostr(s8 *arg0, s8 *arg1) {
    strcpy(arg0, select_subtostr(cur_pos, cur_len));
    strcpy(arg1, select_subtostr(cur_pos + cur_len, (kana_len - cur_pos) - cur_len));
}

INCLUDE_ASM("asm/nonmatchings/api", api_movekh);

extern s32 func_mode;
extern s32 gun_num;
s32 api_moveblk(void *arg0);
s32 api_moveblk(void *arg0) {
    s32 var_s0;
    s32 temp_s1;
    s32 temp_s2;

    var_s0 = 0;
    if (func_mode != 3) {
        return 0;
    }
    temp_s1 = M2C_FIELD(arg0, s32 *, 0);
    temp_s2 = M2C_FIELD(arg0, s32 *, 4);
    switch (M2C_FIELD(arg0, s32 *, -4)) {
    case 22:
        if (back_gun(0, 0) == 0) {
            var_s0 = 1;
        }
        break;
    case 23:
        if (next_gun(0, 0) == 0) {
            var_s0 = 1;
        }
        break;
    }
    get_kouhostr((s8 *) temp_s1, (s8 *) temp_s2);
    if (var_s0 != 0) {
        return 0;
    }
    return gun_num;
}

extern s32 func_mode;
extern s32 kana_len;
s32 api_allfix(s8 **arg0);
s32 api_allfix(s8 **arg0) {
    s8 *temp_s0;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = *arg0;
    wd_learn(0, kana_len);
    strcpy(temp_s0, select_tostr());
    init_edit0();
    func_mode = 1;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/api", api_select);

extern s32 func_mode;
s32 dic_open(M2C_UNK *);
M2C_UNK into_editing(M2C_UNK);
extern u8 dic_name[];
extern s32 lock_mode;
s32 api_dicopen(void);
s32 api_dicopen(void) {
    if (lock_mode == 0) {
        return -1;
    }
    if (dic_open((void *)dic_name) == -7) {
        return 1;
    }
    into_editing(0);
    func_mode = 1;
    return 0;
}

extern s32 func_mode;
M2C_UNK dic_close();
extern s32 lock_mode;
s32 api_dicclose(void);
s32 api_dicclose(void) {
    if (lock_mode == 0) {
        return -1;
    }
    init_edit0();
    dic_close();
    func_mode = 0;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/api", api_touroku);

extern u8 tab_2to3[];
s32 syn_2to3(s32 arg0);
s32 syn_2to3(s32 arg0) {
    arg0 -= 1;
    if (arg0 < 0 || arg0 >= 0x1E) {
        return -1;
    }
    return tab_2to3[arg0];
}

INCLUDE_ASM("asm/nonmatchings/api", apis_dicname);

M2C_UNK free_hchar(s32, s32, M2C_UNK);
M2C_UNK save_fst_bslen(s32);
s32 api_khlong(void *arg0);
s32 api_khlong(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if ((cur_pos + cur_len) >= kana_len) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len += 1;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_khshort(void *arg0);
s32 api_khshort(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if (cur_len < 2) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len -= 1;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_backbunsetu(void *arg0);
s32 api_backbunsetu(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 pos;
    s32 len;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if (cur_pos == 0) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    for (pos = 0; pos < cur_pos; pos += len) {
        len = bunsetu_len(pos);
        if (pos + len >= cur_pos) {
            break;
        }
    }
    cur_pos = pos;
    cur_len = len;
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_nextbunsetu(void *arg0);
s32 api_nextbunsetu(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if ((cur_pos + cur_len) >= kana_len) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    cur_pos += cur_len;
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr((s8 *) temp_s0, (s8 *) temp_s1);
    return kh_count(hchar[cur_pos].f3);
}

s32 api_khhenkan(void *arg0);
s32 api_khhenkan(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v1;
    s32 mode;

    if (func_mode != 3) {
        return -1;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    temp_v1 = M2C_FIELD(arg0, s32 *, -4);
    switch (temp_v1) {
    case 37:
        mode = 2;
        break;
    case 38:
        mode = 1;
        break;
    case 39:
        mode = 3;
        break;
    case 40:
        mode = 4;
        break;
    }
    khmem_raw(mode);
    init_kouho(0, 1);
    get_kouhostr((s8 *)temp_s0, (s8 *)temp_s1);
    return 0;
}

s32 api_none(void);
s32 api_none(void)
{
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/api", first_kouho);

INCLUDE_ASM("asm/nonmatchings/api", init_kouho);

INCLUDE_ASM("asm/nonmatchings/api", all_kouho);

INCLUDE_ASM("asm/nonmatchings/api", get_kouholist);
