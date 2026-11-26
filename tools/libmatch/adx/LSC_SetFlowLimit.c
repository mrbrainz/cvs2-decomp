/* lsc_2FBDE0/LSC_SetFlowLimit */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK LSC_CallErrFunc(M2C_UNK *);                 /* extern */
extern char D_003D9C60[];
extern char D_003D9CF8[];

void LSC_SetFlowLimit(void *arg0, s32 arg1) {
    if (arg0 == NULL) {
        LSC_CallErrFunc(D_003D9C60);
        return;
    }
    if ((arg1 < 0) || (M2C_FIELD(arg0, s32 *, 0x18) < arg1)) {
        LSC_CallErrFunc(D_003D9CF8);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x14) = arg1;
}
