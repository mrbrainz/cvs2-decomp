typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK ADXERR_CallErrFunc1(M2C_UNK *);             /* extern */
extern char D_003D7A80[];

s8 ADXF_GetStat(void *arg0) {
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_003D7A80);
        return -3;
    }
    return M2C_FIELD(arg0, s8 *, 1);
}
