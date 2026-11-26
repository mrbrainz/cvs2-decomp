/* cvfscallusrerrfn/addDevName */
typedef int s32;
typedef s32 M2C_UNK;

s32 cvFsGetDefDev();                                /* extern */
s32 isNeedDevName(s32);                             /* extern */
M2C_UNK sprintf(s32, M2C_UNK *, s32, M2C_UNK *);    /* extern */
M2C_UNK strcpy(M2C_UNK *, s32);                     /* extern */
extern char D_003D9220[];
extern char D_0054FEE0[];

void addDevName(s32 arg0, s32 arg1) {
    s32 var_s1;

    var_s1 = arg0;
    if (var_s1 == 0) {
        var_s1 = cvFsGetDefDev();
    }
    if (isNeedDevName(var_s1) == 1) {
        strcpy(D_0054FEE0, arg1);
        sprintf(arg1, D_003D9220, var_s1, D_0054FEE0);
    }
}
