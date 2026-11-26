/* adxf_2EE5E8/ADXF_StopPtLd */
typedef int s32;
typedef s32 M2C_UNK;

s32 ADXF_GetStat(s32);                              /* extern */
M2C_UNK ADXF_Stop(s32);                             /* extern */
M2C_UNK adxf_CloseLdptnwHn();                       /* extern */
extern s32 adxf_ldptnw_hn;
extern s32 adxf_ldptnw_ptid;

void ADXF_StopPtLd(void) {
    if (adxf_ldptnw_hn != 0) {
        if (adxf_ldptnw_ptid >= 0) {
            if (ADXF_GetStat(adxf_ldptnw_hn) != 1) {
                ADXF_Stop(adxf_ldptnw_hn);
            }
            adxf_CloseLdptnwHn();
        }
    }
}
