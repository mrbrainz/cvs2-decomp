#include "common.h"
#include "plw.h"
#include "m2c.h"

static s32 GetFileHeadAHI(s32 arg0);
s32 plAHIGetModelNum(s32 arg0);
s32 plAHIGetModelNum(s32 arg0) {
    s32 *head;
    s32 num;

    head = (s32 *)GetFileHeadAHI(arg0);
    num = head[1];
    if (head[0] & 0x80000000) {
        num -= 1;
    }
    return num;
}

void *GetDataHeadAHI(s32 arg0, s32 arg1);
s32 plAHIGetTreeNum(s32 arg0);
s32 plAHIGetTreeNum(s32 arg0) {
    void *temp_v0;

    temp_v0 = GetDataHeadAHI(arg0, 0);
    if (temp_v0 != 0) {
        return M2C_FIELD(temp_v0, s32 *, 4);
    }
    return 0;
}

s32 plAHIGetTreeRootModel();
s32 plAHIGetTreeRootModel();
s32 plAHIGetTreeRootModel(arg0, arg1)
    s32 arg0;
    u32 arg1;
{
    u32 *head;

    head = (u32 *)GetDataHeadAHI(arg0, 0);
    if (head != 0 && arg1 < head[1]) {
        return *(s32 *)((s32)head + 0xC + (arg1 << 2));
    }
    return -1;
}

s32 plAHIGetTreeModelNum2();
s32 plAHIGetTreeRootModel();

s32 plAHIGetTreeModelNum(s32 arg0) {
    return plAHIGetTreeModelNum2(arg0, plAHIGetTreeRootModel());
}

M2C_UNK GetTreeModelNum(s32 arg0, s32 arg1);
extern s32 tree_model_num;
s32 plAHIGetTreeModelNum2(s32 arg0, s32 arg1);
s32 plAHIGetTreeModelNum2(s32 arg0, s32 arg1) {
    tree_model_num = 0;
    GetTreeModelNum(arg0, arg1);
    return tree_model_num;
}

s32 GetModelDataAHI(s32 arg0, s32 arg1);
M2C_UNK GetTreeModelNum(s32 arg0, s32 arg1) {
    s32 *model;

    tree_model_num += 1;
    model = (s32 *)GetModelDataAHI(arg0, arg1);
    if (model[2] != -1) {
        GetTreeModelNum(arg0, model[2]);
    }
    if (model[3] != -1) {
        GetTreeModelNum(arg0, model[3]);
    }
}

static s32 GetFileHeadAHI(s32 arg0) {
    return arg0;
}

void *GetDataHeadAHI(s32 arg0, s32 arg1) {
    u32 i;
    u32 *head;

    head = (u32 *)GetFileHeadAHI(arg0);
    arg0 += 0xC;
    for (i = 0; i < head[1]; i++) {
        if (*(u8 *)arg0 == arg1) {
            return (void *)arg0;
        }
        arg0 += ((s32 *)arg0)[2];
    }
    return 0;
}

s32 GetModelDataHeadAHI(s32 arg0, u32 arg1);
s32 GetModelDataHeadAHI(s32 arg0, u32 arg1) {
    u32 cnt;
    u32 i;
    u32 *head;

    cnt = 0;
    head = (u32 *)GetFileHeadAHI(arg0);
    if (arg1 < head[1]) {
        arg0 += 0xC;
        for (i = 0; i < head[1]; i++) {
            if (*(u8 *)arg0 != 0) {
                if (cnt == arg1) {
                    return arg0;
                }
                cnt++;
            }
            arg0 += ((s32 *)arg0)[2];
        }
    }
    return 0;
}

s32 GetModelDataHeadAHI(s32 arg0, u32 arg1);
s32 GetModelDataAHI(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = GetModelDataHeadAHI(arg0, arg1);
    if (temp_v0 != 0) {
        return temp_v0 + 0xC;
    }
    return 0;
}
