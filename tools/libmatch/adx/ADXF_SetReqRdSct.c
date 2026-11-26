/* adxf_2EE5E8/ADXF_SetReqRdSct */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK ADXERR_CallErrFunc1(M2C_UNK *);             /* extern */
extern char D_003D7AF8[];

void ADXF_SetReqRdSct(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s8 *, 1) == 2) {
        ADXERR_CallErrFunc1(D_003D7AF8);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x2C) = arg1;
}
