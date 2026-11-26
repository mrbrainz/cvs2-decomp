typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK ADXERR_CallErrFunc1(M2C_UNK *);             /* extern */
extern char D_003D7A20[];

s32 ADXF_GetNumReqSct(void *arg0, s32 *arg1) {
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_003D7A20);
        *arg1 = 0;
        return -3;
    }
    *arg1 = M2C_FIELD(arg0, s32 *, 0x18);
    return M2C_FIELD(arg0, s32 *, 0x1C);
}
