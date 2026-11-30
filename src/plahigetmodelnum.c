#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 GetFileHeadAHI(s32 arg0);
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

void *GetDataHeadAHI(s32, s32);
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

M2C_UNK GetTreeModelNum();
extern s32 tree_model_num;
s32 plAHIGetTreeModelNum2(void);
s32 plAHIGetTreeModelNum2(void) {
    tree_model_num = 0;
    GetTreeModelNum();
    return tree_model_num;
}

INCLUDE_ASM("asm/nonmatchings/plahigetmodelnum", GetTreeModelNum);

s32 GetFileHeadAHI(s32 arg0) {
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/plahigetmodelnum", GetDataHeadAHI);

INCLUDE_ASM("asm/nonmatchings/plahigetmodelnum", GetModelDataHeadAHI);

s32 GetModelDataHeadAHI();
s32 GetModelDataAHI(void);
s32 GetModelDataAHI(void) {
    s32 temp_v0;

    temp_v0 = GetModelDataHeadAHI();
    if (temp_v0 != 0) {
        return temp_v0 + 0xC;
    }
    return 0;
}
