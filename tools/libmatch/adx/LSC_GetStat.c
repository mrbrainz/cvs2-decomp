typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK LSC_CallErrFunc(M2C_UNK *);                 /* extern */
extern char D_003D9C60[];

s8 LSC_GetStat(void *arg0) {
    if (arg0 == NULL) {
        LSC_CallErrFunc(D_003D9C60);
        return -1;
    }
    return M2C_FIELD(arg0, s8 *, 1);
}
