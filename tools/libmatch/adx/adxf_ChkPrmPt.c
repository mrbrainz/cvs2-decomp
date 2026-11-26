/* adxf_2EE5E8/adxf_ChkPrmPt — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;

void ADXERR_CallErrFunc1(const char *msg);
extern const char D_003D7468[];
extern const char D_003D74A0[];

s32 adxf_ChkPrmPt(s32 ptid, void *ptinfo) {
    if ((u32)ptid >= 0x100) {
        ADXERR_CallErrFunc1(D_003D7468);
        return -3;
    }
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1(D_003D74A0);
        return -3;
    }
    return 0;
}
