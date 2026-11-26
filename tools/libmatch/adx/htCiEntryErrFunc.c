typedef int s32;

extern s32 htg_ci_err_func;
extern s32 htg_ci_err_obj;

void htCiEntryErrFunc(s32 arg0, s32 arg1) {
    htg_ci_err_func = arg0;
    htg_ci_err_obj = arg1;
}
