#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/plahigetmodelnum", plAHIGetModelNum);

INCLUDE_ASM("asm/nonmatchings/plahigetmodelnum", plAHIGetTreeNum);

INCLUDE_ASM("asm/nonmatchings/plahigetmodelnum", plAHIGetTreeRootModel);

s32 plAHIGetTreeModelNum2();
s32 plAHIGetTreeRootModel();

void plAHIGetTreeModelNum(s32 arg0) {
    plAHIGetTreeModelNum2(arg0, plAHIGetTreeRootModel());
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

s32 GetFileHeadAHI(s32 arg0);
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
