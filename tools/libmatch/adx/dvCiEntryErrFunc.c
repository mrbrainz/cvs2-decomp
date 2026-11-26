typedef int s32;

extern s32 dvg_ci_err_func;
extern s32 dvg_ci_err_obj;

void dvCiEntryErrFunc(s32 arg0, s32 arg1) {
    dvg_ci_err_func = arg0;
    dvg_ci_err_obj = arg1;
}
