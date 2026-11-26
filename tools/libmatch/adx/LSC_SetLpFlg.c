typedef signed char s8;
typedef int s32;

typedef struct {
    s8 used;
    s8 stat;
    s8 rd_stat;
    s8 lp_flg;
    s8 pause_flg;
} LSC_OBJ;

void LSC_CallErrFunc(const char *msg);
extern const char D_003D9C60[];

void LSC_SetLpFlg(LSC_OBJ *lsc, s32 flg) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_003D9C60);
        return;
    }
    lsc->lp_flg = flg;
}
